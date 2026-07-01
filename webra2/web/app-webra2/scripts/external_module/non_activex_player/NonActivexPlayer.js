import { NonActivexPlayerConfig } from "./config/ConfigOptions.js"
import VideoLayoutManager from "./layout_manager/VideoLayoutManager.js"
import NAC,{ PLAY_CTRL_STATE } from "./play_controller/nac.js"
import { EVENT_TYPE } from "./common/EventType.js"
import { DEFAULT_LAYOUT } from "./layout_manager/LayoutInfo.js"
import { convertConfig, convertConnectOption, convertOsdOption } from "./config/ConfigConverter.js"
import { OsdValueFactory } from "./layout_manager/video_holder/layers/OsdLayer.js"
import { ASPECT_RATIO_TYPE, PLAYBACK_DIRECTION, PLAYER_TYPE, PLAYMODE, RTSP_TYPE, VIDEO_STATUS } from "./common/CommonConst.js"
import PlayOption from "./options/PlayOption.js"
import PlaybackOption from "./options/PlaybackOption.js"
import { addCss, convertToArray, getParentDir, createElem, addClickEvent, getElem, appendElem } from "../common/CommonFunc.js"
import { aiDataHandler } from "../ai_data_handler/AIDataHandler.js"
import MessageListener from "./common/MessageListener.js"
import { lang, setLanguageData } from "../language/Language.js"
import rule_type from "../values/rule_type.js"
import SetableCounter from "../model/setable_object/rule/counter/SetableCounter.js"
import SetableRule from "../model/setable_object/rule/SetableRule.js"
import { addExternalModuleInterface } from "../common/external_interface.js"


export let forceShowFps = false
window.forceShowFps = ( forceShow ) => {
  forceShowFps = forceShow
  nonActivexPlayer?.showFps()
}

const CHANNEL_SHIFT_TYPE = {
  POSITIVE : 1,
  NEGATIVE : -1 
}

let nonActivexPlayer = null
let deviceType = "NVR"
addCss( document.body, `${getParentDir( import.meta.url )}/style/player.css`)


addExternalModuleInterface({
  getPlayerValue : () => {
    return {
      VIDEO_STATUS : VIDEO_STATUS,
      DEFAULT_LAYOUT : DEFAULT_LAYOUT,
      RTSP_TYPE : RTSP_TYPE,
      EVENT_TYPE : EVENT_TYPE,
      CHANNEL_SHIFT_TYPE : CHANNEL_SHIFT_TYPE,
      PLAYBACK_DIRECTION : PLAYBACK_DIRECTION
    }
  },
  getNonActivexPlayer : ( deviceType , nonActivexPlayerConf, languageData, playerEventCallback ) => {
    deviceType = deviceType
    const nonActivexPlayerConfig = convertConfig( deviceType, nonActivexPlayerConf )
    setLanguageData( languageData )
  
    if( nonActivexPlayer ){
      nonActivexPlayer.refresh( nonActivexPlayerConfig, playerEventCallback )
    }else{
      nonActivexPlayer = new NonActivexPlayer( nonActivexPlayerConfig, playerEventCallback )
    }
  
    return nonActivexPlayer
  
  }
})


export default class NonActivexPlayer{

  metaLogListListener = new MessageListener()

  #videoLayoutManager 
  #nonActivexPlayController 
  
  #playerCallback
  #config
  #isPaused = false
  #isSuspended = false

  recorderRuleInfoList = [
    {setableZoneList:[],setableCounterList:[]}
  ] 
  aiDeviceRuleInfoList = [[]] 

  #zoneLimit = 16 
  #counterLimit = 16 

  #playMode = PLAYMODE.NO_STATE

  #latestTimestamp = 0

  constructor( nonActivexPlayerConf = new NonActivexPlayerConfig() , nonActivexPlayerEventListener ){

    this.#config = nonActivexPlayerConf
    this.#playerCallback = nonActivexPlayerEventListener

  this.#videoLayoutManager = new VideoLayoutManager( this.#config.videoLayoutManagerConfig, this.#videoLayoutManagerEventListener )
    this.#nonActivexPlayController = new NAC( this.#config.nonActivexPlayControllerConfig, this.#nonActivexControllerEventListener )

    this.#videoLayoutManager.init( () => {
      this.#videoLayoutManager.setLayoutBorderStyle( {
        "border-width" : "1px"
      });
    }) 

    this.#init()
    
  }

  refresh = ( nonActivexPlayerConf = new NonActivexPlayerConfig(), nonActivexPlayerEventListener ) => {
    
    if( this.#nonActivexPlayController ) this.#nonActivexPlayController.terminate()
    if( this.#videoLayoutManager ) this.#videoLayoutManager.terminate()

    this.#init()

    this.#config = nonActivexPlayerConf
    this.#playerCallback = nonActivexPlayerEventListener

    this.#videoLayoutManager = new VideoLayoutManager( this.#config.videoLayoutManagerConfig, this.#videoLayoutManagerEventListener )
    this.#nonActivexPlayController = new NAC( this.#config.nonActivexPlayControllerConfig, this.#nonActivexControllerEventListener )

    this.#videoLayoutManager.init( () => {
      this.#videoLayoutManager.setLayoutBorderStyle( {
        "border-width" : "1px"
      });
      this.ready()
    })
  }

  startSession = ( deviceConnectOption ) => {

    let playerConnectOption = convertConnectOption( deviceType, deviceConnectOption )

    this.#setLastestTiemstampAtMakePlaybackConnection( playerConnectOption.playBackOption )
    
    this.#playMode = playerConnectOption.playBackOption.isPlayback ? PLAYMODE.PLAYBACK : PLAYMODE.LIVE
    
    this.#nonActivexPlayController.startSession(
      playerConnectOption.playOption,
      playerConnectOption.playBackOption
    )
    
    // Set default video status : NO VIDEO
    this.#videoLayoutManager.setPlayMode( this.#playMode, playerConnectOption.playBackOption )
    this.#searchActiveChannel( ( ch ) => {
      this.setVideoStatus( ch, this.#getConnectTypeState( 
        VIDEO_STATUS.LIVE_NOVIDEO, 
        VIDEO_STATUS.PLAYBACK_NORECORD 
      ) )
    }, playerConnectOption.playOption.activeChList )

    this.#videoLayoutManager.release()
  }
  
  reconnect = ( deviceConnectOption ) => {
    this.#isSuspended = false
    let playerConnectOption = 
      deviceConnectOption != null ? 
      convertConnectOption( deviceType, deviceConnectOption ) : 
      { 
        playOption : this.#config.nonActivexPlayControllerConfig.play,
        playBackOption : this.#config.nonActivexPlayControllerConfig.playback 
      }
    
    // Update internal config so subsequent calls (like changeLayout) use the new options
    if( deviceConnectOption != null ){
        this.#config.nonActivexPlayControllerConfig.play = playerConnectOption.playOption;
        this.#config.nonActivexPlayControllerConfig.playback = playerConnectOption.playBackOption;
    }
    
    if( playerConnectOption.playBackOption.isPlayback && 
        playerConnectOption.playBackOption.startTime == null &&
        playerConnectOption.playBackOption.endTime == null
       ){

      switch( playerConnectOption.playBackOption.direction ){
        case PLAYBACK_DIRECTION.FORWARD :
          playerConnectOption.playBackOption.startTime = Math.ceil( this.#latestTimestamp / 1000 )
          playerConnectOption.playBackOption.endTime = 0
          break
        case PLAYBACK_DIRECTION.BACKWARD :
          playerConnectOption.playBackOption.startTime = 0
          playerConnectOption.playBackOption.endTime = Math.ceil( this.#latestTimestamp / 1000 )
          break
      }
    }else if ( playerConnectOption.playBackOption.isPlayback ){
      this.#setLastestTiemstampAtMakePlaybackConnection( playerConnectOption.playBackOption )
    }
    
    // If switch play mode live or playback then session close and reconnect with last setted play and playback option
    // because same session did't switch playback and live.
    let playModeOption = playerConnectOption.playBackOption.isPlayback ? PLAYMODE.PLAYBACK : PLAYMODE.LIVE

    if( this.#playMode != PLAYMODE.NO_STATE ){
      if( this.#playMode != playModeOption ){
        this.#nonActivexPlayController.restartSession( 
          playerConnectOption.playOption,
          playerConnectOption.playBackOption
        )
      }else{
        this.#nonActivexPlayController.reconnect( 
          playerConnectOption.playOption,
          playerConnectOption.playBackOption
        )
      }
    }else{
      this.#playMode = playModeOption
      this.startSession( deviceConnectOption )
    }

    this.#playMode = playModeOption
    this.#videoLayoutManager.setPlayMode( this.#playMode, playerConnectOption.playBackOption )
    this.#videoLayoutManager.release()
  }

  togglePauseAndPlay = () => {
    if( this.#isPaused ){
      // play 
      this.reconnect()
    }else{
      // pause
      this.pause()
    }
  }
  pause = ( ) => {
    this.#nonActivexPlayController.pause()
    this.#videoLayoutManager.pause()
    this.#isPaused = true
  }

  ready = () => {
    this.#isPaused = false 
    this.#isSuspended = false
    this.#nonActivexPlayController.ready()
    
    this.#videoLayoutManager.ready( 
      this.#config.videoLayoutManagerConfig.video
      ,this.#config.videoLayoutManagerConfig.osd
      ,this.#config.videoLayoutManagerConfig.layout.layoutType
      ,this.#config.videoLayoutManagerConfig.layout.layoutParams
      ,this.#config.playType
    )

  }

  showFps = () => {
    this.#videoLayoutManager.showFps()
  }

  isReady = ( ) => {
    return this.#nonActivexPlayController.isReady() && this.#videoLayoutManager.isReady()
  }

  turnAudio = ( isTurnOnAudio, audioChannelList ) => {
    audioChannelList.forEach( ( chActive, ch ) => {
      if( chActive == 1 ){
        this.#videoLayoutManager.turnAudio( ch, isTurnOnAudio )
      }else{
        this.#videoLayoutManager.turnAudio( ch, false )
      }
    })
  }

  turnMic = ( isTurnOnMic ) => {
    // todo : something mic module on/off
  }
  
  changeLayout = ( layout, deviceConnectOption ) => {
    this.reconnect( deviceConnectOption )
    
    this.#config.videoLayoutManagerConfig.layout.layoutType   = layout.layoutType;
    this.#config.videoLayoutManagerConfig.layout.layoutParams = layout.layoutParams;
    
    this.#videoLayoutManager.setLayout( 
      layout.layoutType,
      layout.layoutParams,
      this.#config.nonActivexPlayControllerConfig.play.activeChList
    )

    this.#videoLayoutManager.release()

  }
  
  shiftChannels = ( shiftType, shiftCount ) => {
    
    const playOption = this.#config.nonActivexPlayControllerConfig.play
    const playbackOption = this.#config.nonActivexPlayControllerConfig.playback

    const shiftedChList = [ ...playOption.activeChList ]
    const maxChannel = this.#config.nonActivexPlayControllerConfig.device.maxChannel
    
    switch( shiftType ){
      case CHANNEL_SHIFT_TYPE.POSITIVE : 
        for( let chIdx = 0; chIdx < maxChannel; chIdx++ ){
          shiftedChList[ ( chIdx + shiftCount ) % maxChannel ] = playOption.activeChList[ chIdx ]
        }
        break
      case CHANNEL_SHIFT_TYPE.NEGATIVE : 
        for( let chIdx = 0; chIdx < maxChannel; chIdx++ ){
          shiftedChList[ ( maxChannel + ( chIdx - shiftCount ) ) % maxChannel  ] = playOption.activeChList[ chIdx ]
        }
        break
    }
    
    playOption.activeChList = shiftedChList

    if( playbackOption.isPlayback ){
      switch( playbackOption.direction ){
        case PLAYBACK_DIRECTION.FORWARD :
          playbackOption.startTime = Math.ceil( this.#latestTimestamp / 1000 )
          playbackOption.endTime = 0
          break
        case PLAYBACK_DIRECTION.BACKWARD :
          playbackOption.startTime = 0
          playbackOption.endTime = Math.ceil( this.#latestTimestamp / 1000 )
          break
      }

      this.#videoLayoutManager.setPlayback

    }
    
    this.#nonActivexPlayController.reconnect( playOption, playbackOption )

    
    this.#videoLayoutManager.setLayout( 
      this.#config.videoLayoutManagerConfig.layout.layoutType,
      this.#config.videoLayoutManagerConfig.layout.layoutParams,
      shiftedChList
    )

    return  [ ...shiftedChList ]
    
  }
  
  setActiveChannel = ( ch ) =>{
    this.#videoLayoutManager.setActiveChannel( ch );
  }

  setDisableActiveLine = ( disable ) => {
    this.#videoLayoutManager.setDisableActiveLine( disable )
  }

  clickLockAll = () => {
    this.#videoLayoutManager.eventLockAll( EVENT_TYPE.MOUSE_EVENT.CLICK );
  }

  clickReleaseAll = () => {
    this.#videoLayoutManager.eventReleaseAll( EVENT_TYPE.MOUSE_EVENT.CLICK );
  }

  zoomLockAll = () => {
    this.#videoLayoutManager.eventLockAll( EVENT_TYPE.MOUSE_EVENT.ZOOM );
  }

  zoomReleaseAll = () => {
    this.#videoLayoutManager.eventReleaseAll( EVENT_TYPE.MOUSE_EVENT.ZOOM  );
  }
  dbClickLockAll = () => {
    this.#videoLayoutManager.eventLockAll( EVENT_TYPE.MOUSE_EVENT.DBCLICK );
  }

  dbClickReleaseAll = () => {
    this.#videoLayoutManager.eventReleaseAll( EVENT_TYPE.MOUSE_EVENT.DBCLICK  );
  }

  setDisableMouseEvent = ( disable ) => {
    this.#videoLayoutManager.setDisableMouseEvent( disable )
  }

  hideOSDAll = () => {
    this.#videoLayoutManager.hideOSDAll()
  }

  showOSDAll = () => {
    this.#videoLayoutManager.showOSDAll()
  }

  hideAiDisplayAll = () => {
    this.#videoLayoutManager.hideAiDisplayAll()
  }

  showAiDisplay = ( ch ) => {
    this.#videoLayoutManager.showAiDisplay( ch )
  }

  setAIDeviceAnalyticsRuleData = ( ch, aiDeviceRuleData ) => {
    const aiDeviceRuleDataList = aiDataHandler.getAiDeviceDrawableRuleObjectList( aiDeviceRuleData ) 
    this.aiDeviceRuleInfoList[ch] = aiDeviceRuleDataList

    this.#videoLayoutManager.updateAIDeviceDrawableRuleList( ch, aiDeviceRuleDataList )
  }
  
  setRecorderAnalyticsRuleData = ( ch, recorderRuleData ) => {
    
    this.#videoLayoutManager.setChannelMaxResolutionCapa(
      ch,
      recorderRuleData.capaMaxWidth,
      recorderRuleData.capaMaxHeight
     )

    this.#zoneLimit = recorderRuleData.setableZoneLimit
    this.#counterLimit = recorderRuleData.setableCounterLimit
    SetableRule.setBaseArea( recorderRuleData.baseWidth, recorderRuleData.baseHeight )

    let ruleData =  aiDataHandler.parseAiSetupXmlToJSON( recorderRuleData.base64EncodedRuleXml )
    
    let option = aiDataHandler.getSetableOptionObject( ruleData )
    this.#videoLayoutManager.setAiRuleOptions( ch, option )
    
    let setableRuleObjectList = aiDataHandler.getSetableRuleObjectList( ruleData )
    
    this.recorderRuleInfoList[ ch ].setableCounterList = new Array( recorderRuleData.setableCounterLimit )
    this.recorderRuleInfoList[ ch ].setableZoneList = new Array( recorderRuleData.setableZoneLimit )
    setableRuleObjectList.forEach( ( setableRule ) => {
      if( this.#config.playType != PLAYER_TYPE.AI_SETUP && !setableRule.active ){ return }

      switch( setableRule.ruleType ){
        case rule_type.AREA : 
        case rule_type.LINE :
          this.recorderRuleInfoList[ ch ].setableZoneList[ setableRule.id ] = setableRule
          break
        case rule_type.COUNTER :
          this.recorderRuleInfoList[ ch ].setableCounterList[ setableRule.id ] = setableRule
          break
      }

    } ) 

    this.#videoLayoutManager.setRecorderSetableRuleData( 
      ch, 
      [...this.recorderRuleInfoList[ ch ].setableZoneList, ...this.recorderRuleInfoList[ ch ].setableCounterList]
      .filter( ( setable ) => { return setable} )
    )

    let counterValueList = convertToArray( recorderRuleData.nowCounterList ) // DB index sorted counter value list : index 0 mean counter db index 0
    counterValueList.forEach( ( value, idx ) => {
      this.setRecorderCounterValueByIndex( ch, idx, value )
    })

    this.#videoLayoutManager.resizing()

    return ruleData
  }

  setRecorderCounterValueByIndex = ( ch, counterIndex, counterValue ) => {
    let indexedCounterList = []
    this.recorderRuleInfoList[ ch ].setableCounterList.forEach( ( setableCounter ) => {
      if ( setableCounter ) {
        indexedCounterList.push( setableCounter )
      }
    } )

    if( indexedCounterList[ counterIndex ] ) {
      this.#videoLayoutManager.setRecorderCounterValue( ch , indexedCounterList[ counterIndex ], counterValue )
    }
  }

  setRecorderCounterValueById = ( ch, counterId, counterValue ) => {
    let setableCounter = this.recorderRuleInfoList[ ch ].setableCounterList[ counterId ]

    if( setableCounter ){
      this.#videoLayoutManager.setRecorderCounterValue( ch, setableCounter, counterValue )
    }
    
  }

  getRecordRuleDrawController = ( ch ) => {
    return this.#videoLayoutManager.getRecorderRuleLayerController( ch )
  }

  setVideoStatus = ( ch, videoStatus ) => {
    if( this.#isSuspended ) return
    this.#videoLayoutManager.setVideoStatus( ch , videoStatus )
  }

  clear = ( ch ) => {
    this.#videoLayoutManager.clear( ch )
  }

  
  onVideoClickListener = ( chIdx ) => {
    //_testlog( "NAC: VideoClickListener" +chIdx );
    this.#config.nacCallback("videoClicked", {
      selectedCh : chIdx
    } );
  }

  onVideoDbClickListener = ( chIdx ) => {
    //_testlog( "NAC: VideoDbClickListener" +chIdx );
    this.#config.nacCallback("videoDbClicked", {
      selectedCh : chIdx
    } );
  }

  terminate = () => {
    this.#init()
    this.#latestTimestamp = 0
    this.#playMode = PLAYMODE.NO_STATE
    this.#nonActivexPlayController.terminate()
    this.#videoLayoutManager.terminate()
  }

  stop = () => {
    const maxChannel = this.#config.nonActivexPlayControllerConfig.device.maxChannel

    this.#isSuspended = true
    this.pause()
    this.hideOSDAll()
    
    for(let ch = 0; ch < maxChannel; ch++ ) {
      this.clear(ch)
    }
  }

  getPlayerElem = () => {
    return this.#videoLayoutManager.getElem()
  }

  setRuleLayerType = ( ch, ruleDrawMode ) => {
    this.#videoLayoutManager.setRuleLayerType( ch, ruleDrawMode )
  }

  setAiRuleOptions = ( ch, options ) => {
    this.#videoLayoutManager.videoHolderList[ch].aiDisplayLayer
    .setAiRuleOptions( options )
  }

  getOsdDateTimeOption = () => {
    return this.#config.videoLayoutManagerConfig.osd.dateTime
  }

  setCovert = ( ch, isCoverted, covertStatus ) => {
    if( this.#isSuspended ) return
    this.#videoLayoutManager.setCovert( ch, isCoverted, covertStatus )
  }

  setOsdOption = ( deviceOsdOption ) => {
    if( this.#isSuspended ) return
    this.showOSDAll()
    this.#videoLayoutManager.updateOsdOption( 
      convertOsdOption(deviceType, deviceOsdOption, this.#config.nonActivexPlayControllerConfig.device.maxChannel )
    )
  }

  videoSnapshotDownload = ( ) => {
    // Not yet prepared
    const selected = this.#videoLayoutManager.getSelectedVideoHolder()

    if( selected && ( selected.videoStatus == VIDEO_STATUS.PLAYING ) ){
      const videoData = selected.getNowVideoData("image/jpeg")

      const datetime = new Date( videoData.timestamp )
      const year = datetime.getFullYear()
      const month = datetime.getMonth()
      const day = datetime.getDay()
      const minutes = "0" + datetime.getMinutes()
      const seconds = "0" + datetime.getSeconds()
      
      const filename = `capture_${videoData.ch+1}ch_${year}${month}${day}${minutes}${seconds}.jpg`

      const anker = createElem(`<a download="${filename}" href=""></a>`)[0]
      anker.href = videoData.dataURL

      let tester = getElem( document.body, "#snapshotTester" )
      if( !tester ){
        tester = createElem( `<img id="snapshotTester" style="width:480px; height:360px; position:fixed; right:0px; bottom:0px; z-index:9999"/>`)[0]
        appendElem( document.body , tester )
      }
      tester.src = videoData.dataURL

      // anker.click()
    }
  }

  #aiAnalyticsResourceInit = () => {
    this.recorderRuleInfoList = []
    this.aiDeviceRuleInfoList = []
    for( let ch = 0; ch < this.#config.nonActivexPlayControllerConfig.device.maxChannel; ch++ ){
      this.recorderRuleInfoList.push( {setableZoneList:[],setableCounterList:[]} )
      this.aiDeviceRuleInfoList.push( [] )
    }
  }

  #init = () => {
    this.#aiAnalyticsResourceInit()
  }


  #videoLayoutManagerEventListener = ( type, data ) => {
    switch( type ){
      case EVENT_TYPE.MOUSE_EVENT.CLICK :
        this.#playerCallback( "videoClicked", { selectedCh : data.idx } )
        break
      case EVENT_TYPE.MOUSE_EVENT.DBCLICK :
        this.#playerCallback( "videoDbClicked", { selectedCh : data.idx } )
        break
    }

  }


  #setLastestTiemstampAtMakePlaybackConnection = ( playbackOption = new PlaybackOption() ) => {
    if( playbackOption.isPlayback ){
      switch( playbackOption.direction ){
        case PLAYBACK_DIRECTION.FORWARD :
          this.#latestTimestamp = playbackOption.startTime
          break
        case PLAYBACK_DIRECTION.BACKWARD :
          this.#latestTimestamp = playbackOption.endTime
          break
      }
      if( ( ""+this.#latestTimestamp ).length < 13  ){
        this.#latestTimestamp = this.#latestTimestamp * 1000
      }
    }
  }

  #nonActivexControllerEventListener = ( type, data ) => {
    switch( type ){
      case EVENT_TYPE.PLAY_CTRL.INIT_DONE : 
        this.#playerCallback( "initDone", data )
        this.ready()
        break
      case EVENT_TYPE.PLAY_CTRL.READY_DONE : 
        this.#playerCallback( "readyDone", data )
        break
      case EVENT_TYPE.PLAY_CTRL.TERMINATE_DONE :
        break
      case EVENT_TYPE.PLAY_CTRL.FIRST_FRAME_RECEIVED :
        this.#playerCallback( "ws", data )
        this.#videoLayoutManager.setFirstFrameInfo( data.ch, data.frameInfo )
        break
      case EVENT_TYPE.PLAY_CTRL.DECODED_FRAME_SEND : 
        this.#playerCallback( "draw", data )
        this.#isPaused = false 
        this.#videoLayoutManager.drawFrame( data.ch , {
          data  : data.data,
          width : data.width,
          height : data.height,
          afterDraw : () => {
            this.#videoLayoutManager.setOsd( data.ch, 
              OsdValueFactory.setResolution( { width : data.width, height: data.height } )
              .setTimestamp( data.timestamp )
              .setVideoStatus( VIDEO_STATUS.PLAYING )
              .setRecord( data.recReason )
              .setMotion( data.motionFlag )
              .setAlarm( data.alarmFlag )
              .create()
            )
            this.#latestTimestamp = data.timestamp
            
            if( data.metaDataList && data.metaDataList.length > 0 ){
              this.#setAiEventData( data.ch, data.metaDataList )
            }

            if(data.audioData){
              this.#videoLayoutManager.playAudio( data.ch, data.audioData )
            }

            this.#playerCallback("draw", { drawTimestamp : data.timestamp })
          }
        })
        break
      case EVENT_TYPE.PLAY_CTRL.INIT_RTP_TIME :
        this.#playerCallback( "initRtpTime" , data )
        break
    }
  }

  #searchActiveChannel = ( callback, chList ) => {
    chList = chList ? chList : this.#config.play.chList
    for(let i = 0; i < chList.length; i++) {
      if(chList[i] == 1) {
        callback(i)
      }
    }
  }

  #getConnectTypeState = ( liveState, playbackState ) => {
    switch( this.#playMode ){
      case PLAYMODE.LIVE : 
        return liveState
        break
      case PLAYMODE.PLAYBACK :
        return playbackState
        break
    }
  }

  #printAiEventLog = ( logList = [] ) => {

    if( logList.length > 0 ){
      
    // Remove same time and message log 
    const logMap = new Map()
    let order = 0
    logList.forEach( ( log ) => {
      log.order = order++ // todo : Now Recorder Event timestamp is 0, will chagne to timestamp sort 
      logMap.set( log.message+""+log.timestamp , log )
    })

    this.metaLogListListener.callback( Array.from( logMap.values() ).sort( ( a, b ) => { return a.order > b.order ? 1 : -1 }) )
    }
  }

  #setAiEventData = ( ch, aiMetaInfoList ) => {
    // aiMetaInfo is AI Event meta infomation
    const aiEventData = {
      metaBoxList : [],
      activeRecorderRuleList : [],
      activeAiDeviceRuleList : [],
      logList : [], // All objects event occured
      aiEventKeyList : []
    }
    
    for( let aiMetaInfo of aiMetaInfoList ) {
      
      const eventData = aiMetaInfo.event
      let topicTokens = []

      // Some process use meta info ( Occuring hit event or etc... )
      if( eventData.topic && ( topicTokens = eventData.topic.split('/') ).length == 3 ){
        switch( topicTokens[0] ){
          case "Analytics" :
            // Just detecte objects => Convert to drawable metabox list
            aiEventData.metaBoxList = [ ...aiEventData.metaBoxList, ...aiDataHandler.convertAnnotationListToMetaBoxList( eventData.metadata.annotations, false )]
            break
          case "RuleEngine" :
            // AI Event Occured
              switch( topicTokens[1] ){
                case "Event" :
                  // AI Device Rule Event
                  let aiDeviceRuleEvent = aiDataHandler.convertEventDataToAIDeviceRuleEvent( eventData, this.aiDeviceRuleInfoList[ ch ] )
                  aiEventData.activeAiDeviceRuleList = [ ...aiEventData.activeAiDeviceRuleList, ...aiDeviceRuleEvent.activeRuleList ]
                  aiEventData.metaBoxList            = [ ...aiEventData.metaBoxList           , ...aiDeviceRuleEvent.activeMetaBoxList ]
                  aiEventData.logList                = [ ...aiEventData.logList               , ...aiDeviceRuleEvent.logList ]
                  aiEventData.aiEventKeyList         = [ ...aiEventData.aiEventKeyList        , ...aiDeviceRuleEvent.eventKeyList ]
                  break
                default :
                  // Recorder Rule Event 
                  // Preprocess eventData
                  eventData.metadata.annotations.forEach( ( annotation ) => {
                    if( annotation.rule_id != undefined ){
                      // Rules id setted bound 0 to zoneLimit or counterLimit when saving , but counter event rule_id start counterLimit+rule_id
                      annotation.rule_id = annotation.rule_id % this.#zoneLimit
                    }
                  })
                  let recorderRuleEvent = aiDataHandler.convertEventDataToRecorderRuleEvent( eventData, this.recorderRuleInfoList[ ch ] )
                  aiEventData.activeRecorderRuleList = [ ...aiEventData.activeRecorderRuleList, ...recorderRuleEvent.activeRuleList ]
                  aiEventData.metaBoxList            = [ ...aiEventData.metaBoxList           , ...recorderRuleEvent.activeMetaBoxList ]
                  aiEventData.logList                = [ ...aiEventData.logList               , ...recorderRuleEvent.logList ]
                  aiEventData.aiEventKeyList         = [ ...aiEventData.aiEventKeyList        , ...recorderRuleEvent.eventKeyList ]

                  if( recorderRuleEvent.count != null ){
                    recorderRuleEvent.activeRuleList.forEach( ( setableRule ) => {
                      if( setableRule instanceof SetableCounter ){
                        this.setRecorderCounterValueById( ch, setableRule.id, recorderRuleEvent.count )
                      }
                    })
                  }

                  break
            }
            break
        }
      }

    }
    this.#printAiEventLog( aiEventData.logList )
    if( aiEventData.activeAiDeviceRuleList.length > 0 ){
      this.#videoLayoutManager.setActiveAIDeviceRule( ch, aiEventData.activeAiDeviceRuleList )
    }
    if( aiEventData.activeRecorderRuleList.length > 0 ){
      this.#videoLayoutManager.setActiveRecorderRule( ch, aiEventData.activeRecorderRuleList )
    }
    if( aiEventData.metaBoxList.length > 0 ){
      this.#videoLayoutManager.drawAiMetaBoxList( ch, aiEventData.metaBoxList )
    }
    if( aiEventData.aiEventKeyList.length > 0 ){
      this.#videoLayoutManager.setOsd( 
        ch, OsdValueFactory.setAiEventList( aiEventData.aiEventKeyList ).create()
      )
    }

  }


}
