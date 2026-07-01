import VideoLayer from "./layers/VideoLayer.js"
import OsdLayer,{OsdValueFactory} from "./layers/OsdLayer.js"
import AIDisplayLayer from "./layers/AIDisplayLayer.js"
import { EVENT_TYPE } from "../../common/EventType.js"
import { VideoHolderConfig, VideoLayerConfig, OsdLayerConfig, AIDisplayLayerConfig } from "../../config/ConfigOptions.js"
import { ASPECT_RATIO_TYPE, PLAYBACK_DIRECTION, RECORD_REASON, VIDEO_STATUS } from "../../common/CommonConst.js"
import OsdOption from "../../options/OsdOption.js"
import PlaybackOption from "../../options/PlaybackOption.js"
import { forceShowFps } from "../../NonActivexPlayer.js"
import rule_draw_mode from "../../../values/rule_draw_mode.js"

const audioCtx      = new (window.AudioContext || window.webkitAudioContext)()

/**
 * @description VideoHolder has Canvas( Video Frame ) and Osd layer
 * @typedef {Object} VideoHolderConfiguration
 */
export default class 
VideoHolder{

  #config 

  videoLayer       
  osdLayer         
  aiDisplayLayer   
  disableMouseEvent = false
  disableAiDisplayLayer = false

  videoStatus = VIDEO_STATUS.LIVE_NOVIDEO

  #eventLockState   = {
    click     : false,
    dbclick   : false,
    mousedown : false,
    mousemove : false,
    mouseout  : false,
    mouseup   : false,
    wheel     : false
  }
  #videoLayerMoving = false
  #holderEventCallback 

  holderElem
  idx

  isZoomMode = false
  selected = false

  isAudioOn = false
  isCoverted = false
  covertStatus = VIDEO_STATUS.LIVE_COVERT
  isPaused = false

  fps = 0
  fpsTimeout = null

  latestTimestamp = null

  capaMaxWidth = 0
  capaMaxHeight = 0
  frameWidth = 0
  frameHeight = 0

  nowRuleDrawMode = rule_draw_mode.NONE

  isPlaybackMode = false
  noRecordTimeout = null
  
  constructor( 
    config = new VideoHolderConfig(), 
    holderEventCallback = ( type, data ) =>  { /*_testlog(" holder event callback ")*/}
  ){
    this.#config = config  

    this.#holderEventCallback = holderEventCallback

    if( this.#config.holderElem != undefined ){
      this.holderElem = this.#config.holderElem
      this.holderElem.style.backgroundColor = 'transparent';
      this.idx = this.#config.idx

      const videoLayerConfig = new VideoLayerConfig(
        this.#config.holderElem.querySelector(VideoLayer.elemQuery),
        this.#config.videoOption,
        "canvas" + this.#config.idx + "_" + getCanvasIdString()
      );
      videoLayerConfig.sharedWebGLPlayer = this.#config.sharedWebGLPlayer;

      this.videoLayer = new VideoLayer(
        videoLayerConfig
      )

      this.aiDisplayLayer = new AIDisplayLayer( 
        new AIDisplayLayerConfig(
          this.#config.holderElem.querySelector( AIDisplayLayer.elemQuery ),
          this.#config.aiDisplayOption,
          this.#config.videoOption
      ))

      this.osdLayer = new OsdLayer( 
        new OsdLayerConfig(
          this.#config.osdOption.camTitle.titles[ this.#config.idx ],
          this.#config.holderElem.querySelector( OsdLayer.elemQuery ), 
          this.#config.osdOption 
        )
      )
      
    }

    this.#addEventListener()
  }

  #addEventListener = () => {
    
    this.#config.holderElem.addEventListener('dblclick', ( e ) => {
      if( this.disableMouseEvent ) return 
      if( !this.#eventLockState.dbclick ) {
        this.#holderEventCallback( 
          EVENT_TYPE.MOUSE_EVENT.DBCLICK, 
          {
            holder  : this,
            msg     : "holder double clicked",
            evt     : e
          })
      }
    } );

    this.#config.holderElem.addEventListener('click', ( e ) => {
      if( this.disableMouseEvent ) return 
      if( !this.#eventLockState.click ){
        this.#holderEventCallback( 
          EVENT_TYPE.MOUSE_EVENT.CLICK, 
          {
            holder  : this,
            msg     : "holder clicked",
            evt     : e
          })
      }
    } );

    this.#config.holderElem.addEventListener('mousedown', ( e ) => {
      if( this.disableMouseEvent ) return 
      if( !this.#eventLockState.mousedown ){
        this.#holderEventCallback( 
          EVENT_TYPE.MOUSE_EVENT.MOUSEDOWN, 
          {
            holder  : this,
            msg     : "holder mousedown",
            evt     : e
          })
        this.#videoLayerMoving = true
      }
    })
    this.#config.holderElem.addEventListener('mousemove', ( e ) => {
      if( this.disableMouseEvent ) return 
      if( !this.#eventLockState.mousemove ){
        this.#holderEventCallback( 
          EVENT_TYPE.MOUSE_EVENT.MOUSEMOVE, 
          {
            holder  : this,
            msg     : "holder mouseMove",
            evt     : e
          })
        
        if( this.#videoLayerMoving ){
          this.videoLayer.dragScreen( e.movementX, e.movementY )
        }
      }
    })
    this.#config.holderElem.addEventListener('mouseup', ( e ) => {
      if( this.disableMouseEvent ) return 
      if( !this.#eventLockState.mouseup ){
        this.#holderEventCallback( 
          EVENT_TYPE.MOUSE_EVENT.MOUSEUP, 
          {
            holder  : this,
            msg     : "holder mouseup",
            evt     : e
          })

        this.#videoLayerMoving = false
      }
    })
    this.#config.holderElem.addEventListener('mouseout', ( e ) => {
      if( this.disableMouseEvent ) return 
      if( !this.#eventLockState.mouseout ){
        this.#holderEventCallback( 
          EVENT_TYPE.MOUSE_EVENT.MOUSEOUT, 
          {
            holder  : this,
            msg     : "holder mouseOut",
            evt     : e
          })

        this.#videoLayerMoving = false
      }
    })

    this.#config.holderElem.addEventListener('wheel', ( e ) => {
      if( this.disableMouseEvent ) return 
      if( !this.#eventLockState.wheel ){
        e.preventDefault();
        this.videoLayer.wheelZoom( e )

        this.isZoomMode = this.videoLayer.isZoomMode()
        
        this.osdLayer.setZoomMode( this.isZoomMode )
        this.osdLayer.setOsd( OsdValueFactory.setZoomScale( this.videoLayer.getZoomScale() ).create() )

        

        this.#holderEventCallback( 
          EVENT_TYPE.MOUSE_EVENT.ZOOM, 
          {
            holder  : this,
            msg     : "holder mouse wheel",
            evt     : e
          })
      }
    } );

  }

  #setEventLock = ( eventType, lockOnOFF ) => {
    let settingObj = null;
    switch( eventType ){
      case EVENT_TYPE.MOUSE_EVENT.ZOOM : 
        settingObj = { 
          mousedown : lockOnOFF,
          mousemove : lockOnOFF,
          mouseup   : lockOnOFF,
          mouseout  : lockOnOFF,
          wheel     : lockOnOFF
        }
        break;
      case EVENT_TYPE.MOUSE_EVENT.CLICK : 
        settingObj = { 
          click : lockOnOFF
        }
        break;
      case EVENT_TYPE.MOUSE_EVENT.DBCLICK :
        settingObj = { 
          dbclick : lockOnOFF
        }
        break;
    }

    if( settingObj )  Object.assign( this.#eventLockState, settingObj ) 
  }

  eventLock = ( eventType ) => {
    this.#setEventLock( eventType, true )
  }

  eventRelease = ( eventType ) => {
    this.#setEventLock( eventType, false )
  }

  aiDisplayLayerResize = () => {
    let frameDisplaySize = this.videoLayer.getFrameDisplaySize( this.frameWidth, this.frameHeight )
    let frameDisplayHorizontalRatio = frameDisplaySize.width / frameDisplaySize.height,
        capaMaxHorizontalRatio = this.capaMaxWidth / this.capaMaxHeight
    
    let aiDisplayLayerWidth = 0, aiDisplayLayerHeight = 0

    switch( this.nowRuleDrawMode ){
      case rule_draw_mode.CAMERA :
      case rule_draw_mode.RECORDER :
        // Frame ratio narrow then orig
        if( capaMaxHorizontalRatio > frameDisplayHorizontalRatio  ){
          aiDisplayLayerHeight = frameDisplaySize.height
          aiDisplayLayerWidth = aiDisplayLayerHeight * capaMaxHorizontalRatio
        }
        // Frame ratio wide then orig
        else if( capaMaxHorizontalRatio < frameDisplayHorizontalRatio ){
          aiDisplayLayerWidth = frameDisplaySize.width
          aiDisplayLayerHeight = aiDisplayLayerWidth * ( 1 / capaMaxHorizontalRatio )
        }
        // Same ratio
        else{
          aiDisplayLayerHeight = frameDisplaySize.height
          aiDisplayLayerWidth = frameDisplaySize.width
        }
        break
      case rule_draw_mode.AI_DEVICE :
        aiDisplayLayerHeight = frameDisplaySize.height
        aiDisplayLayerWidth = frameDisplaySize.width
        break
      case rule_draw_mode.NONE :
        break
    }

    // When expand fit to holder size then aiDisplayLayer make same
    if( this.#config.videoOption.videoAspectRatioType == ASPECT_RATIO_TYPE.HOLDER ){
      
      let videoLayerSize = this.videoLayer.getVideoLayerSize()          
      let videoLayerHorizontalRatio   = videoLayerSize.width  / videoLayerSize.height

      // Frame vertical expanded state 
      if( frameDisplayHorizontalRatio > videoLayerHorizontalRatio ){
        aiDisplayLayerHeight *= ( videoLayerSize.height / frameDisplaySize.height )
      }
      // Frame horizontal expanded state 
      else if( frameDisplayHorizontalRatio < videoLayerHorizontalRatio ){
        aiDisplayLayerWidth *= ( videoLayerSize.width / frameDisplaySize.width )
      }

    }
    
    this.aiDisplayLayer.resizing( aiDisplayLayerWidth, aiDisplayLayerHeight )
  }
  
  resize = () =>  {
    if( this.osdLayer.isSizeChanged() ){
      this.osdLayer.resizing()
    }

    if( this.videoLayer.isSizeChanged() ){
      this.videoLayer.resizing()
      // Draw same frame at resized canvas
      this.videoLayer.redraw()
    }

    if( ( this.capaMaxHeight * this.capaMaxWidth > 0 ) && ( this.frameWidth * this.frameHeight > 0 ) ){
      this.aiDisplayLayerResize()
    }
  }

  ready = ( osdOption , videoOption ) => {
    this.isPaused   = false
    this.isAudioOn  = false
    this.isCoverted = false

    this.#config.osdOption = osdOption
    this.#config.videoOption = videoOption

    this.osdLayer.ready( osdOption )
    this.osdLayer.setOsd( 
      OsdValueFactory.setTitle( osdOption.camTitle.titles[ this.#config.idx ] )
      .create()
    )
    this.videoLayer.ready( videoOption )
    this.aiDisplayLayer.ready()

    this.startFpsProfile()
  }

  startFpsProfile = ( ) => {
    // Prepare fps profile
    this.fps = 0
    if( this.fpsTimeout ){
      clearTimeout( this.fpsTimeout )
      this.fpsTimeout = null
    }
    if( this.#config.osdOption.fps.isShow || forceShowFps ){
      this.fpsTimeout = setInterval( () => {
        this.osdLayer?.setOsd( OsdValueFactory.setFps( this.fps ).create() )
        this.fps = 0
      }, 1000 )
    }
  }

  refresh = () => {
    this.videoLayer.clear()
    this.osdLayer.clear()
  }

  
  setOsd = ( osdValue ) => {
    this.osdLayer.setOsd( osdValue )
  }

  resetControl = () => {
    this.osdLayer.resetControl()
    this.videoLayer.resetControl()
  }

  drawFrame = ( frameData ) => {
    if( this.isPaused ){ return }
    if( !this.isCoverted ){
      this.videoStatus = VIDEO_STATUS.PLAYING
      this.videoLayer.draw( frameData )
      this.fps++
      this.resetNoRecordTimeout()
    }
  }

  resetNoRecordTimeout = () => {
    if( this.noRecordTimeout ){
      clearTimeout( this.noRecordTimeout )
      this.noRecordTimeout = null
    }

    if( this.isPlaybackMode && !this.isPaused ){
      this.noRecordTimeout = setTimeout( () => {
        this.clearLayers()
        this.setVideoStatus( VIDEO_STATUS.PLAYBACK_NORECORD )
      }, 5000 )
    }
  }

  setFirstFrameInfo = ( frameInfo ) => {
    this.frameWidth = frameInfo.width
    this.frameHeight = frameInfo.height
    this.resize()
  }

  clearLayers = () => {
    this.osdLayer.clear()
    this.videoLayer.clear()
    this.aiDisplayLayer.clear()
  }

  setVideoStatus = ( videoStatus ) => {
    this.videoStatus = videoStatus
    
    switch( videoStatus ){
      case VIDEO_STATUS.LIVE_COVERT :
      case VIDEO_STATUS.LIVE_NOVIDEO : 
      case VIDEO_STATUS.LIVE_VIDEO_LOSS :
        this.clearLayers()
        break
      case VIDEO_STATUS.PLAYING :
        if( this.isCoverted ){
          return 
        }
        break
    }

    // Coverted channel not change video status 
    this.osdLayer.setOsd( OsdValueFactory.setVideoStatus( this.isCoverted ? this.covertStatus : videoStatus ).create() )
    
  }

  setDisableMouseEvent = ( disable ) => {
    this.resetControl()
    this.disableMouseEvent = disable
  }

  setDisableAiDisplayLayer = ( disable ) => {
    this.disableAiDisplayLayer = disable
    this.aiDisplayLayer.setDisable( disable )
  }

  setCovert = ( isCoverted, covertStatus ) => {
    this.isCoverted = isCoverted 
    this.covertStatus = covertStatus

    if( isCoverted ){
      this.videoLayer.clear()
      this.osdLayer.clear()

      this.setVideoStatus( covertStatus )
    }
  }

  setPlaybackMode = ( isPlaybackMode, playbackOption = new PlaybackOption() ) => {
    this.isPlaybackMode = isPlaybackMode
    
    if( !isPlaybackMode && this.noRecordTimeout ){
      clearTimeout( this.noRecordTimeout )
      this.noRecordTimeout = null
    }

    this.osdLayer.setPlaybackMode( isPlaybackMode )
    
    if( isPlaybackMode ){
      this.videoLayer.clear()
      this.osdLayer.clear()
      this.setVideoStatus( VIDEO_STATUS.PLAYBACK_NORECORD )

      this.osdLayer.setOsd( OsdValueFactory.setSpeed( 
        ( playbackOption.direction == PLAYBACK_DIRECTION.FORWARD ) ? playbackOption.speed : -playbackOption.speed 
      ).create() )
    }
  }

  updateOsdOption = ( osdOption = this.#config.osdOption ) => {

    this.#config.osdOption = osdOption 

    this.osdLayer.updateConfig( 
      new OsdLayerConfig(
        this.#config.osdOption.camTitle.titles[ this.#config.idx ],
        this.#config.holderElem.querySelector( OsdLayer.elemQuery ), 
        this.#config.osdOption 
      ) 
    )
    
  }

  updateVideoOption = ( videoOption ) => {
    this.#config.videoOption = videoOption
    
    this.videoLayer.updateVideoOption( videoOption )
    this.aiDisplayLayer.updateVideoOption( videoOption ) 

    this.resize()
  }

  pause = () => {
    this.isPaused = true
    if( this.noRecordTimeout ){
      clearTimeout( this.noRecordTimeout )
      this.noRecordTimeout = null
    }
    this.osdLayer.setOsd( OsdValueFactory.setSpeed( 0 ).create() )
  }

  release = () => {
    this.isPaused = false
  }

  setAudioOnOff = ( isAudioOn ) => {
    this.isAudioOn = isAudioOn 

    this.setOsd( OsdValueFactory.setAudio( { show : this.isAudioOn } ).create() )

    if( !this.isAudioOn ){
      this.source?.stop()
      this.source = null
    }
  }

  playAudio( byteArray = [] ) {
    if( !this.isAudioOn ){ return false }

    const myAudioBuffer = audioCtx.createBuffer( 1, byteArray.length * 2, 8000 );
    const nowBuffering  = myAudioBuffer.getChannelData( 0 );
    
    let j = 0
    for ( const byte of byteArray ) {
      nowBuffering[j++] = ulaw2Linear( byte ) / 32124;
    }
    
    this.source = audioCtx.createBufferSource()
    this.source.buffer = myAudioBuffer;
    this.source.connect(audioCtx.destination);
    this.source.start();
    
  }

  getNowVideoData = ( mime ) => {
    return {
      ch : this.idx ,
      dataURL : this.videoLayer.getVideoDataURL( mime ),
      timestamp : this.osdLayer.latestOsdValue.timestamp
    }
  }

  terminate = () => {
    
    this.capaMaxWidth = 0
    this.capaMaxHeight = 0
    this.frameWidth = 0
    this.frameHeight = 0

    if( this.videoLayer ) this.videoLayer.terminate();
    if( this.osdLayer && this.osdLayer.terminate ) this.osdLayer.terminate();
    if( this.aiDisplayLayer && this.aiDisplayLayer.terminate ) this.aiDisplayLayer.terminate();

    this.videoLayer = null
    this.osdLayer = null
    this.aiDisplayLayer = null
    this.holderElem = null
    this.#config = null

    if( this.noRecordTimeout ){
      clearTimeout( this.noRecordTimeout )
      this.noRecordTimeout = null
    }
  }

  setChannelMaxResolutionCapa = ( capaMaxWidth, capaMaxHeight ) => {
    
    this.capaMaxWidth = capaMaxWidth 
    this.capaMaxHeight = capaMaxHeight

    this.resize()

  }

  setRuleLayerType = ( ruleDrawMode = rule_draw_mode.NONE ) => {
    this.nowRuleDrawMode = ruleDrawMode
    this.aiDisplayLayer.setRuleLayerType( ruleDrawMode )
    this.resize()
  }

  invisible = () => {
    this.videoLayer.invisible()
  }

  clear = () => {
    this.clearLayers()
  }

}

const getCanvasIdString = () => {
  let _s4 = () => {
    return ((1 + Math.random()) * 0x10000 | 0).toString(16).substring(1);
  }
  return _s4() + _s4();
}


const u2l = [//8*32
  -32124, -31100, -30076, -29052, -28028, -27004, -25980, -24956,
  -23932, -22908, -21884, -20860, -19836, -18812, -17788, -16764,
  -15996, -15484, -14972, -14460, -13948, -13436, -12924, -12412,
  -11900, -11388, -10876, -10364, -9852,  -9340,  -8828,  -8316, 
  -7932,  -7676,  -7420,  -7164,  -6908,  -6652,  -6396,  -6140, 
  -5884,  -5628,  -5372,  -5116,  -4860,  -4604,  -4348,  -4092, 
  -3900,  -3772,  -3644,  -3516,  -3388,  -3260,  -3132,  -3004, 
  -2876,  -2748,  -2620,  -2492,  -2364,  -2236,  -2108,  -1980, 
  -1884,  -1820,  -1756,  -1692,  -1628,  -1564,  -1500,  -1436, 
  -1372,  -1308,  -1244,  -1180,  -1116,  -1052,  -988,   -924,  
  -876,   -844,   -812,   -780,   -748,   -716,   -684,   -652,  
  -620,   -588,   -556,   -524,   -492,   -460,   -428,   -396,  
  -372,   -356,   -340,   -324,   -308,   -292,   -276,   -260,  
  -244,   -228,   -212,   -196,   -180,   -164,   -148,   -132,  
  -120,   -112,   -104,   -96,    -88,    -80,    -72,    -64,   
  -56,    -48,    -40,    -32,    -24,    -16,    -8,     0,     
  32124,  31100,  30076,  29052,  28028,  27004,  25980,  24956, 
  23932,  22908,  21884,  20860,  19836,  18812,  17788,  16764, 
  15996,  15484,  14972,  14460,  13948,  13436,  12924,  12412, 
  11900,  11388,  10876,  10364,  9852,   9340,   8828,   8316,  
  7932,   7676,   7420,   7164,   6908,   6652,   6396,   6140,  
  5884,   5628,   5372,   5116,   4860,   4604,   4348,   4092,  
  3900,   3772,   3644,   3516,   3388,   3260,   3132,   3004,  
  2876,   2748,   2620,   2492,   2364,   2236,   2108,   1980,  
  1884,   1820,   1756,   1692,   1628,   1564,   1500,   1436,  
  1372,   1308,   1244,   1180,   1116,   1052,   988,    924,   
  876,    844,    812,    780,    748,    716,    684,    652,   
  620,    588,    556,    524,    492,    460,    428,    396,   
  372,    356,    340,    324,    308,    292,    276,    260,   
  244,    228,    212,    196,    180,    164,    148,    132,   
  120,    112,    104,    96,     88,     80,     72,     64,    
  56,     48,     40,     32,     24,     16,     8,      0
]                                                                

const ulaw2Linear = (byte) => {
  return u2l[(byte & 0xff)]
}


