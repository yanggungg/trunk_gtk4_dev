import AiMetaModel from "../../model/ai_data/ai_meta_model.js"
import { VIDEO_STATUS, PLAYMODE, RTSP_TYPE } from "../common/CommonConst.js"
import { OPERATING, OperatingDoneState } from "../common/OperatingState.js"
import MessageListener from "../common/MessageListener.js"
import { EVENT_TYPE } from "../common/EventType.js"
import { NonActivexPlayControllerConfig } from "../config/ConfigOptions.js"
import PlaybackOption from "../options/PlaybackOption.js"
import { getParentDir } from "../../common/CommonFunc.js"
import PlayOption from "../options/PlayOption.js"

const nacModuleRoot = getParentDir( import.meta.url ) + "/"

/**
 * WAIT_COMPONENT_INIT →   INIT_DONE   
 *                              ↓              
 * TERMINATED          →  WAIT_COMPONENT_READY                     
 *     ↑                        ↓
 * TERMINATING                READY
 *     ↑                        ↓
 * WORKING             ←    WAIT_WORKING
 */
export const PLAY_CTRL_STATE = {
  WAIT_COMPONENT_INIT : 0, // NAC가 생성되고 각 component가 init되기 전 상태.
  INIT_DONE : 1, // 모든 컴포넌트가 init 된 상태.
  WAIT_COMPONENT_READY : 2, // init 상태에서 Working에 필요한 리소스를 준비하기 전, ready()를 호출한 상태.
  READY : 3, // Working에 필요한 리소스가 준비 된 상태. 
  WAIT_WORKING : 4, // startSession() 혹은 reconnect()가 호출된 상태
  WORKING : 5, // 스트림 연결/재연결 후 첫 번째 프레임을 수신한 상태.
  TERMINATING : 6, // terminate() 호출한 상태
  TERMINATED : 7 // 모든 컴포넌트가 terminate 된 상태.
}


const getStateName = ( state ) => {
  return Object.keys( PLAY_CTRL_STATE ).find( ( key ) => {
    return PLAY_CTRL_STATE[key] == state
  })
}


/**
 * @description
 * None Activex Controller 
 * Feature 
 * 1. Manage rtsp connect 
 * 2. Make frame and sync
 * 3. Decode frame 
 * 4. Manage player ui
 * 
 * @param {NacConfigOption} configOption 
 */
export default class NAC{
  frameObj

  #config
  #eventCallback
  #codec               = ""
  #playCtrlState       = PLAY_CTRL_STATE.WAIT_COMPONENT_INIT
  #wsWorker            = null
  #frameWorker         = null
  #decoderWorker       = null
  #drawWorker          = null
  #wsPauseDoneMessageListener = new MessageListener()
  #wsSocketOpenedMessageListener = new MessageListener()
  #wsDisconnectDoneMessageListener = new MessageListener()
  #nacStateChangeOperatingState = { // Init, Ready, Terminate
    wsWorker            : new OperatingDoneState(),
    frameWorker         : new OperatingDoneState(),
    playerWorker        : new OperatingDoneState(),
    drawerWorker        : new OperatingDoneState()
  }

  #hasSession = false

  constructor( 
    conf = new NonActivexPlayControllerConfig(), 
    playerControllerEventCallback = ( type, data ) => { console.log( "playerControllerEventCallback call")} 
    ){

    this.#config = conf
    this.#eventCallback = playerControllerEventCallback
    
    // Use Worker as singleton
    this.#wsWorker          = NAC.workers.ws           = ( NAC.workers.ws           != null )  ? NAC.workers.ws           : new Worker(nacModuleRoot+"service/network/ws.js")
    this.#frameWorker       = NAC.workers.frame        = ( NAC.workers.frame        != null )  ? NAC.workers.frame        : new Worker(nacModuleRoot+"service/make_frame/frame_worker.js")
    this.#decoderWorker     = NAC.workers.decoder      = ( NAC.workers.decoder      != null )  ? NAC.workers.decoder      : new Worker(nacModuleRoot+"service/decode/player.js")
    this.#drawWorker        = NAC.workers.draw         = ( NAC.workers.draw         != null )  ? NAC.workers.draw         : new Worker(nacModuleRoot+"service/draw/draw_controller.js")
    
    this.#frameInit()
    this.#websocketInit()
    this.#decoderInit()
    this.#drawControllerInit() 
    
  }

  // Helper to re-create Worker (Hard Reset)
  #regenerateWsWorker = () => {
    if(this.#wsWorker) this.#wsWorker.terminate();
    NAC.workers.ws = null;
    this.#wsWorker = NAC.workers.ws = new Worker(nacModuleRoot+"service/network/ws.js");
    
    this.#websocketInit();
    
    let protocol = ( import.meta.url.indexOf("https://") == 0 ? "wss" : "ws" ) 
    let readyOption = {
      url: `${protocol}://${this.#config.connection.addr}:${this.#config.connection.httpPort}/websocket`,
      addr: this.#config.connection.addr,
      port: this.#config.connection.rtspPort,
      maxChannel: this.#config.device.maxChannel,
      userId: this.#config.connection.userId,
      userPw: this.#config.connection.userPwd,
      stream: this.#config.play.stream,
      isItxRtsp: this.#config.play.rtspType == RTSP_TYPE.CUSTOM
    }
    this.#wsWorker.postMessage({ type:"ready", option: readyOption });

    this.#hasSession = false; 
    
    // console.log("[NAC_DEBUG] Worker Hard Reset Complete (Init + Ready sent).");
  }

  /* Module public interface Start */
  isReady = ( ) => {
    return [ PLAY_CTRL_STATE.READY, PLAY_CTRL_STATE.WORKING ].includes( this.#playCtrlState )
  }

  startSession = ( playOption = this.#config.play, playbackOption = this.#config.playback ) => {
    // Realloc when start session.
    this.#updateChannelList( playOption.activeChList )

    if( this.#playCtrlState != PLAY_CTRL_STATE.READY ) {
      return this.#playCtrlState
    }

    this.#config.play = playOption
    this.#config.playback = playbackOption

    this.#drawWorker.postMessage( {
      type : "start"
    })

    this.#wsWorker.postMessage({
      type:"connect", 
      chList: playOption.activeChList, 
      connectOption : {
        itxVideoChannels  : playOption.activeChList ,
        itxAudioChannels  : playOption.activeAudioChList,  // Not yet complete
        isIFrameOnly      : playOption.isIFrameOnly,
        stream            : playOption.stream,   // 0 : main, 1: second 
        isPlayback        : playbackOption.isPlayback, // true : playback, false : live
        playbackOption    : {
          startTime         : playbackOption.startTime, // Unixtimestamp
          endTime           : playbackOption.endTime, // Unixtimestamp
          direction         : playbackOption.direction, // 1 : forward , 0 : backward 
          speed             : playbackOption.speed,
        }
      }
    }) 
    // console.log(`[NAC_DEBUG] startSession: Posted 'connect' message to worker. ChList len: ${playOption.activeChList.length}`);

    this.#playCtrlState = PLAY_CTRL_STATE.WAIT_WORKING
  }

  restartSession = ( playOption = this.#config.play, playbackOption = this.#config.playback ) => {
    // console.log(`[NAC_DEBUG] restartSession called. Redirecting to executeHardReconnect.`);
    this.#executeHardReconnect( playOption, playbackOption );
  }

  pause = () => {
    const _callback = () => {
      this.#playCtrlState = PLAY_CTRL_STATE.READY
      this.#wsPauseDoneMessageListener.removeListener( _callback )
    }
    this.#wsPauseDoneMessageListener.addListener( _callback )

    this.#wsWorker.postMessage( { type:"pause", chList : this.#config.play.activeChList } )
    this.#drawWorker.postMessage( {type : "pause" } )
    this.#decoderWorker.postMessage( { type:"clear" } )
  }

  reconnect = ( playOption = new PlayOption(), playbackOption = new PlaybackOption() ) => {
    // console.log(`[NAC_DEBUG] reconnect called. hasSession:${this.#hasSession} Stream:${playOption.stream} Ch:${playOption.activeChList} `)
    //_testlog("reconnect")
    if( !this.#hasSession ){
      this.startSession( playOption, playbackOption )
      return
    }
    this.#playCtrlState = PLAY_CTRL_STATE.WAIT_WORKING

    // Debounce: Clear previous pending reconnects
    if (this._activeWatchdogTimer) {
        clearTimeout(this._activeWatchdogTimer);
        this._activeWatchdogTimer = null;
        // console.log(`[NAC_DEBUG] reconnect: Cancelled previous watchdog timer.`);
    }
    if (this._activeReconnectCallback) {
        this.#wsPauseDoneMessageListener.removeListener(this._activeReconnectCallback);
        this._activeReconnectCallback = null;
        // console.log(`[NAC_DEBUG] reconnect: Removed previous callback.`);
    }
    
    // Check if switching to Playback (or unexpected stream change), use Hard Disconnect -> StartSession
    // 1. If switching FROM Live TO Playback (Mode Change) -> Hard Reconnect (URI changes)
    // 2. If switching FROM Playback TO Playback (Seeking) -> Soft Reconnect (URI same, Range changes)
    if ( playbackOption.isPlayback ) {
        // Optimization: If already in Playback mode, use Soft Reconnect for seeking
        if( this.#config.playback.isPlayback ){
             // console.log(`[NAC_DEBUG] reconnect: Playback -> Playback (Seeking). Using Soft Reconnect.`);
             this.#executeSoftReconnect( playOption, playbackOption );
             return;
        }

        // console.log(`[NAC_DEBUG] reconnect: Live -> Playback (Mode Change). Using Hard Reconnect.`);
        this.#executeHardReconnect( playOption, playbackOption );
        return;
    }

    this.#executeSoftReconnect( playOption, playbackOption );
  }

  #executeHardReconnect = ( playOption, playbackOption ) => {
        // console.log(`[NAC_DEBUG] executeHardReconnect: Switching to Playback. Using Hard Disconnect flow. ChListLen: ${playOption.activeChList.length}`);
        
        const _disconnectCallback = () => {
             // console.log(`[NAC_DEBUG] executeHardReconnect: Disconnect Done. Starting new session.`);
             this.#wsDisconnectDoneMessageListener.removeListener(_disconnectCallback);
             
             // Force state reset so startSession accepts the request
             this.#playCtrlState = PLAY_CTRL_STATE.READY;
             
             this.startSession(playOption, playbackOption);
        }
        this.#wsDisconnectDoneMessageListener.addListener(_disconnectCallback);
        // console.log(`[NAC_DEBUG] executeHardReconnect: Listener added. QueueLen: ${this.#wsDisconnectDoneMessageListener.callbackQueue.length}`);

        this.#wsWorker.postMessage({ type:"disconnect", chList : this.#config.connection.chList });
        this.#drawWorker.postMessage( {type : "pause" } ) 
        this.#frameWorker.postMessage( {type : "clear" } ) 
        this.#decoderWorker.postMessage( { type:"clear" } )
  }

  #executeSoftReconnect = ( playOption, playbackOption ) => {
    let watchdogTimer = null;

    const _callback = ( ch ) => {
      if( watchdogTimer ) { clearTimeout( watchdogTimer ); watchdogTimer = null; }
      
      // console.log(`[NAC_DEBUG] executeSoftReconnect _callback triggered (Pause Done). Sending 'reconnect' to worker.`)
      this.#wsWorker.postMessage({
        type:"reconnect", 
        chList : playOption.activeChList,
        connectOption: {
          itxVideoChannels  : playOption.activeChList ,
          itxAudioChannels  : playOption.activeAudioChList,  // Not yet complete
          isIFrameOnly      : playOption.isIFrameOnly,
          stream            : playOption.stream,   // 0 : main, 1: second 
          isPlayback        : playbackOption.isPlayback, // true : playback, false : live
          playbackOption    : {
            startTime         : playbackOption.startTime, // Unixtimestamp
            endTime           : playbackOption.endTime, // Unixtimestamp
            direction         : playbackOption.direction, // 1 : forward , 0 : backward 
            speed             : playbackOption.speed,
          }
        } 
      })
      this.#updateChannelList( playOption.activeChList )
      this.#wsPauseDoneMessageListener.removeListener( _callback )
      this._activeReconnectCallback = null;
    }
    this._activeReconnectCallback = _callback;
    this.#wsPauseDoneMessageListener.addListener( _callback )

    // Watchdog: Hard Reset if worker hangs
    watchdogTimer = setTimeout(() => {
        // console.log(`[NAC_DEBUG] Watchdog Timer: Worker failed to reply. Hard Resetting Worker.`);
        this._activeWatchdogTimer = null;
        this.#wsPauseDoneMessageListener.removeListener( _callback );
        this._activeReconnectCallback = null;

        // Hard Reset Flow
        // console.log("[NAC_DEBUG] Watchdog: Executing regenerateWsWorker...");
        this.#regenerateWsWorker();
        this.#playCtrlState = PLAY_CTRL_STATE.READY; // Force Ready State so startSession works
        // console.log("[NAC_DEBUG] Watchdog: Calling startSession...");
        this.startSession( playOption, playbackOption );
    }, 200);
    this._activeWatchdogTimer = watchdogTimer;
    
    this.#wsWorker.postMessage( {type : "pause", chList : this.#config.play.activeChList } ) 
    this.#drawWorker.postMessage( {type : "pause" } ) 
    this.#frameWorker.postMessage( {type : "clear" } ) 
    this.#decoderWorker.postMessage( { type:"clear" } )
    
    this.#config.play = playOption 
  }

  terminate = () => {
    if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATING || this.#playCtrlState == PLAY_CTRL_STATE.TERMINATED ) return false 
  
    this.#playCtrlState =  PLAY_CTRL_STATE.TERMINATED

    if( this.#wsWorker ) this.#wsWorker.terminate();
    if( this.#frameWorker ) this.#frameWorker.terminate();
    if( this.#decoderWorker ) this.#decoderWorker.terminate();
    if( this.#drawWorker ) this.#drawWorker.terminate();
    
    this.#wsWorker = null
    this.#frameWorker = null
    this.#decoderWorker = null
    this.#drawWorker = null

    // Clear static references
    NAC.workers.ws = null;
    NAC.workers.frame = null;
    NAC.workers.decoder = null;
    NAC.workers.draw = null;

    this.latestTimestamp = 0
    this.#hasSession = false
    
    this.#eventCallback( EVENT_TYPE.PLAY_CTRL.TERMINATE_DONE )
  }

  #updateChannelList = ( chListParam ) => {
    this.#drawWorker.postMessage( {type:"update_channel_list", chList : chListParam } )
  }

  // Private Worker Control
  #websocketInit = () => {
    this.#wsWorker.onmessage = this.#wsOnMessage
    
    let option = {
      moduleRoot    : nacModuleRoot
    }

    this.#wsWorker.postMessage({
      type:"init",
      option:option
    })

  }

  #frameInit = () => {
    this.#frameWorker.onmessage = this.#frameOnMessage
    let option = {
      moduleRoot  : nacModuleRoot,
      env         : this.#config.env,
      maxChannel  : this.#config.device.maxChannel
    }
    this.#frameWorker.postMessage({type:"init", option:option})
  }

  #decoderInit = () => {
    this.#decoderWorker.onmessage = this.#decoderOnMessage

    let option = {
      moduleRoot  : nacModuleRoot,
      env         : this.#config.env
    }

    this.#decoderWorker.postMessage({type:"init", option:option})
  }

  #drawControllerInit = () => {
    this.#drawWorker.onmessage = this.#drawControllerOnMessage 

    let option = {
      moduleRoot  : nacModuleRoot
    }

    this.#drawWorker.postMessage({type:"init", option:option})
    
  }
  
  #wsOnMessage = (msg) => {
    let operatingChecker = this.#nacStateChangeOperatingState.wsWorker

    if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATED ){
      return false
    }else if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATING ){
      
      if(msg.data.type == "terminateDone") {
        this.#stateOperationDone( operatingChecker, OPERATING.TERMINATE )
      }

    } else{
      switch( msg.data.type ){
        case "ws" :
          this.#eventCallback("ws", msg.data.connect)
          break
        case "initDone" :
          this.#stateOperationDone( operatingChecker, OPERATING.INIT )
          break
        case "readyDone" :
          this.#stateOperationDone( operatingChecker, OPERATING.READY )
          break
        case "rtspConnect" :
          // This message receive after live or playback( startSession or reconnect ) request success.
          this.#hasSession = true
          switch( msg.data.connect ){
            case 1 :
              // RTSP play request success 
              this.#playCtrlState = PLAY_CTRL_STATE.WORKING 
              break
            case -1 :
              // RTSP play request fail
              // Coverted or no permitted resource request
              this.#playCtrlState = PLAY_CTRL_STATE.READY
              break
          }
          break
        case "vFrame" :
          if( this.#playCtrlState != PLAY_CTRL_STATE.WORKING ){ return }

          let option = {
            type : "inputPacket",
            ch : msg.data.ch,
            frameData : msg.data.videoData
          }
          this.#frameWorker.postMessage(option, [option.frameData.buffer])
          break
        case "codec" :
          if( this.#playCtrlState != PLAY_CTRL_STATE.WORKING ){ return }

          if(msg.data.codec == "H264") {
            this.#codec = "H264"
          }
          else if(msg.data.codec == "H265") {
            this.#codec = "H265"
          }
          else {
            this.#codec = null
          }

          this.#frameWorker.postMessage({type:'codec', codec:this.#codec, ch:msg.data.ch})
          break
        case "pauseDone" :
          // console.log(`[NAC_DEBUG] Msg received: pauseDone ch:${msg.data.ch}`)
          this.#wsPauseDoneMessageListener.callback()
          break
        case "socketOpened" :
          // console.log(`[NAC_DEBUG] Msg received: socketOpened ch:${msg.data.ch}`)
          this.#wsSocketOpenedMessageListener.callback( msg.data.ch )
          break
        case "wsServerCheck" :
            let protocol = import.meta.url.indexOf("https://") == 0 ? "https" : "http"
            fetch( `${protocol}://${this.#config.connection.addr}:${this.#config.connection.httpPort}/websocket/check`, { method:"GET"} )
            .then( ( response ) => {
              return response.json()
            }, ( err ) => {
              console.log( " restart websocket server http network fail this situation control by webra http try fail")  
              this.terminate()
            })
            .then( responseJson => {
              // When sending rtsp over ws restart request success 
            })
            break
        case "socketClosed" : 
          // Try reconnecting when socket closed on streaming working
          if( !( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATING || this.#playCtrlState == PLAY_CTRL_STATE.TERMINATED ) ){
            // console.log( "socket closed when not terminating or terminated ")
            // console.log( `state is ${getStateName( this.#playCtrlState )}`)
            switch( this.#config.play.rtspType ){
              case RTSP_TYPE.CUSTOM :
                this.#playCtrlState = PLAY_CTRL_STATE.READY
                this.#hasSession = false
                this.#frameWorker.postMessage( {type : "clear" } ) 
                this.#decoderWorker.postMessage( { type:"clear" } )
                setTimeout( () => {
                  this.#wsWorker.postMessage( { type : "regenerateRtspSocket", ch : msg.data.ch } )
  
                  let _socketOpenCallback = ( ch ) => {
                    this.startSession()// reconnect 
                    this.#wsSocketOpenedMessageListener.removeListener( _socketOpenCallback )
                  }
                  this.#wsSocketOpenedMessageListener.addListener( _socketOpenCallback )
                }, 1000 )
                break
              case RTSP_TYPE.STANDARD : 
                // todo : Manage each socket onclose state
                // msg.data.ch
                break
            }
          }
          break
        case "disconnectDone" : 
          // console.log(`[NAC_DEBUG] Msg received: disconnectDone. ListenerQueueLen: ${this.#wsDisconnectDoneMessageListener.callbackQueue.length}`)
          this.#hasSession = false
          this.#wsDisconnectDoneMessageListener.callback()
          break
        case "initRange" :
          // //_testlog( `initRange CH:${msg.data.range.ch} , START : ${msg.data.range.start["yyyyMMdd"]+" "+msg.data.range.start["HHmmss.sss"]}` )
          break
        case "initRtptime" :
          // //_testlog( `initRtptime CH:${msg.data.ch} , rtpTime : ${msg.data.rtptime}` )
          this.#eventCallback( EVENT_TYPE.PLAY_CTRL.INIT_RTP_TIME, msg.data.rtptime)
          break
      }

    }
    
  }
  
  #frameOnMessage = (msg) => {
    let operatingChecker = this.#nacStateChangeOperatingState.frameWorker

    if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATED ){
      return false
    }else if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATING ){
      
      if(msg.data.type == "terminateDone") {
        this.#stateOperationDone( operatingChecker, OPERATING.TERMINATE )
      }

    } else{
      switch( msg.data.type ){
        case "initDone" :
          this.#stateOperationDone( operatingChecker, OPERATING.INIT )
          break
        case "readyDone" :
          this.#stateOperationDone( operatingChecker, OPERATING.READY )
          break
        default : 
          if( this.#playCtrlState != PLAY_CTRL_STATE.WORKING ){ return }
          let video = msg.data["frame"]

          if(video == null) {
            return
          }

          let typedArray = video

          if(msg.data["codec"] == "audio") {
            this.#drawWorker.postMessage( {
              type  : "audio_push",
              data : {
                ch : msg.data['ch'],
                timestamp : msg.data['timestamp'],
                data : typedArray
              }
            })
          }
          else if(msg.data["codec"] == "meta") {
            const byteArrayString = String.fromCharCode(...typedArray)

            let aiMetaData = new AiMetaModel( msg.data['ch'])
            aiMetaData.parseAIXML(byteArrayString)

            if( aiMetaData.event && Object.keys( aiMetaData.event ).length == 0 ){
              return 
            }
            
            this.#drawWorker.postMessage( {
              type  : "ai_push",
              data : {
                ch : aiMetaData.ch,
                timestamp : msg.data['timestamp'],
                event : aiMetaData.event
              }
            })
          }
          else {
            if(video[0] != '00') {
              return
            }
        
            let decodeObj = {
              type        : "decode",
              data        : typedArray,//video[i],
              ch          : msg.data['ch'],
              length      : typedArray.byteLength,// video[i].length//msg.data.videoData
              iframeIdx   : msg.data['iframeIdx'],
              frameType   : msg.data['frameType'],
              frameRate   : msg.data['frameRate'],
              gop         : msg.data['gop'],
              codecType   : msg.data['codec'] == 'H264'? 0 : 1,
              timestamp   : msg.data['timestamp'],
              recFlag     : msg.data['recFlag'],
              recReason   : msg.data['recReason'],
              motionFlag  : msg.data['motionFlag'],
              alarmFlag   : msg.data['alarmFlag']
            }

            this.#decoderWorker.postMessage(decodeObj, [decodeObj.data.buffer])

            let drawObj = {
              type      : "frameInfo",
              ch        : msg.data['ch'],
              iframeIdx : msg.data['iframeIdx'],
              gop       : msg.data['gop'],
              timestamp : msg.data['timestamp'],
            }

            this.#drawWorker.postMessage(drawObj)
          }
  
          break
      }
    }
    
  }

  #decoderOnMessage = (msg) => {
    let obj = msg.data
    let operatingChecker = this.#nacStateChangeOperatingState.playerWorker

    if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATED ){
      return false
    }else if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATING ){
      
      if(msg.data.type == "terminateDone") {
        this.#stateOperationDone( operatingChecker, OPERATING.TERMINATE )
      }

    } else{
      
      switch( obj.type ) {
        case "initDone":
          this.#stateOperationDone( operatingChecker, OPERATING.INIT )
          break
        case "readyDone" :
          this.#stateOperationDone( operatingChecker, OPERATING.READY )
          break
        case "video":
          if( this.#playCtrlState != PLAY_CTRL_STATE.WORKING ){ return }

          this.#drawWorker.postMessage( {
            type  : "video_push",
            fData : obj
          })
          
          break
        default:
          break
      }

    }

  }

  #drawControllerOnMessage = (msg) => {
    let obj = msg.data
    let operatingChecker = this.#nacStateChangeOperatingState.drawerWorker

    if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATED ){
      return false
    }else if( this.#playCtrlState == PLAY_CTRL_STATE.TERMINATING ){
      
      if(msg.data.type == "terminateDone") {
        this.#stateOperationDone( operatingChecker, OPERATING.TERMINATE )
      }

    } else{

      switch(obj.type) {
        case "initDone":
          this.#stateOperationDone( operatingChecker, OPERATING.INIT )
          break
        case "readyDone":
          this.#stateOperationDone( operatingChecker, OPERATING.READY )
          break
        case "terminateDone":
          this.#stateOperationDone( operatingChecker, OPERATING.TERMINATE )
          break
        case "firstFrame" :
          this.#eventCallback( 
            EVENT_TYPE.PLAY_CTRL.FIRST_FRAME_RECEIVED,
            {
              ch : obj.frameInfo.ch,
              frameInfo : obj.frameInfo
            }
          )
          break
        case "draw":
          if( this.#playCtrlState != PLAY_CTRL_STATE.WORKING ){ return }
          
          let fData = obj.drawData.frameData
          
          this.#eventCallback(
              EVENT_TYPE.PLAY_CTRL.DECODED_FRAME_SEND,
              {
                ch : obj.drawData.ch,
                data : new Uint8Array(fData.data),
                width : fData.width,
                height : fData.height,
                timestamp : fData.timestamp,
                recReason : fData.recReason,
                motionFlag : fData.motionFlag,
                alarmFlag : fData.alarmFlag,
                metaDataList : obj.drawData.metaDataList,
                audioData : obj.drawData.audioData == null? null : obj.drawData.audioData.data
              }
          )


          break
        default:
          break
      }
    }
  }

  ready = () => {
    const _ready = () => {
      if( !this.#wsWorker || !this.#frameWorker || !this.#decoderWorker || !this.#drawWorker ) return;

      this.#playCtrlState = PLAY_CTRL_STATE.WAIT_COMPONENT_READY
  
      // HTTP : ws / HTTPS : wss
      
      let protocol = ( import.meta.url.indexOf("https://") == 0 ? "wss" : "ws" ) 
      this.#wsWorker.postMessage({ type : "ready", option : {
        url           : `${protocol}://${this.#config.connection.addr}:${this.#config.connection.httpPort}/websocket`,
        addr          : this.#config.connection.addr,
        port          : this.#config.connection.rtspPort,
        userId        : this.#config.connection.userId,
        userPw        : this.#config.connection.userPwd,
        stream        : this.#config.play.stream,
        isItxRtsp     : this.#config.play.rtspType == RTSP_TYPE.CUSTOM,
        maxChannel    : this.#config.device.maxChannel
      }} )
  
      this.#frameWorker.postMessage({ type : "ready"} )
  
      this.#decoderWorker.postMessage({ type : "ready"} )
  
      this.#drawWorker.postMessage( {
        type: "ready", 
        option:{
          chList      : this.#config.play.activeChList
        }
      })
    }

    if( [ PLAY_CTRL_STATE.TERMINATING, PLAY_CTRL_STATE.TERMINATED ].includes( this.#playCtrlState ) ) return; 
    
    if( [ PLAY_CTRL_STATE.INIT_DONE ].includes( this.#playCtrlState ) ){
      _ready()
    }else{
      setTimeout( this.ready, 50 )
    }

  }

  updateConf = ( conf = new NonActivexPlayControllerConfig() ) => {
    this.#config = conf
  }

  #stateOperationDone = ( stateChecker, operation ) => {
    stateChecker[operation] = true
    this.#checkNacStateDone( operation )
  }

  #checkNacStateDone = ( operation ) => {
    let done = true
    Object.keys( this.#nacStateChangeOperatingState ).forEach( ( key ) => {
      done = done && this.#nacStateChangeOperatingState[key][operation]
    })
    if( operation == OPERATING.TERMINATE ) console.log(  )

    if( done ){

      switch( operation ){
        case OPERATING.INIT : 
          this.#playCtrlState = PLAY_CTRL_STATE.INIT_DONE
          this.#eventCallback( EVENT_TYPE.PLAY_CTRL.INIT_DONE )
        break
        case OPERATING.READY : 
          this.#playCtrlState = PLAY_CTRL_STATE.READY
          this.#eventCallback( EVENT_TYPE.PLAY_CTRL.READY_DONE )
        break
        case OPERATING.TERMINATE : 
          this.#playCtrlState = PLAY_CTRL_STATE.TERMINATED
          
          if( this.#wsWorker ) this.#wsWorker.terminate();
          if( this.#frameWorker ) this.#frameWorker.terminate();
          if( this.#decoderWorker ) this.#decoderWorker.terminate();
          if( this.#drawWorker ) this.#drawWorker.terminate();
          
          this.#wsWorker = null
          this.#frameWorker = null
          this.#decoderWorker = null
          this.#drawWorker = null

          NAC.workers.ws = null;
          NAC.workers.frame = null;
          NAC.workers.decoder = null;
          NAC.workers.draw = null;

          this.#eventCallback( EVENT_TYPE.PLAY_CTRL.TERMINATE_DONE )
        break
      }
      
      // If operating state done then state turn false 
      Object.keys( this.#nacStateChangeOperatingState ).forEach( ( key ) => {
        this.#nacStateChangeOperatingState[key][ operation ] = false
      })

    }
  }

  #terminateWorker = ( worker ) => {
    if( worker != null && worker != undefined && worker instanceof Worker){
      worker.postMessage({
        type:"terminate"
      })
    }
  }

  #doConnectTypeState = ( liveState, playbackState ) => {
 
    switch( this.#config.playType ){
      case 'live' :
        liveState()
        break
      case 'playback' :
        playbackState()
        break
    }
  }

  static workers = {
    ws          : null,
    frame       : null,
    decoder     : null,
    draw        : null,
    dataControl : null
  }

}


