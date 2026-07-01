import { addClass, getParentDir, hideElem, removeClass, showElem } from "../../../../common/CommonFunc.js"
import { DETECT_EVENT_KEY, DETECT_EVENT_TYPE } from "../../../../model/setable_object/rule/ObjectDetectEvent.js"
import { AI_EVENT_TIMEOUT_MS } from "../../../../values/ai_event_value.js"
import imgPath from "../../../../values/imgPath.js"
import { VIDEO_STATUS, RECORD_REASON } from "../../../common/CommonConst.js"
import { OsdLayerConfig } from "../../../config/ConfigOptions.js"
import { forceShowFps } from "../../../NonActivexPlayer.js"
import OsdOption from "../../../options/OsdOption.js"

const osdIconPath = imgPath+"/osd_icon"
const motionIcon = osdIconPath+"/live_motion_sensing.png"
const alarmInIcon = osdIconPath+"/status_alarm_on.png"
const audioIcon = osdIconPath+"/live_speaker.png"
const micIcon = osdIconPath+"/live_mic.png"

const RECORD_REASON_CLASSNAME_MAP = new Map()
RECORD_REASON_CLASSNAME_MAP.set( RECORD_REASON.ALARM     , "alarm" )
RECORD_REASON_CLASSNAME_MAP.set( RECORD_REASON.SCHEDULE  , "continue" )
RECORD_REASON_CLASSNAME_MAP.set( RECORD_REASON.MOTION    , "motion" )
RECORD_REASON_CLASSNAME_MAP.set( RECORD_REASON.PANIC     , "panic" )
RECORD_REASON_CLASSNAME_MAP.set( RECORD_REASON.PRERECORD , "pre" )

const VIDEO_STATUS_IMAGE_STATE_MAP = new Map()
// todo : need to change path to webra image resource static path 
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.NONE              , { use : false , imgPath : `${imgPath}/osd_img/logo.png` } ) 
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.PLAYING           , { use : false , imgPath : `${imgPath}/osd_img/logo.png` } )
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.LIVE_NOVIDEO      , { use : true  , imgPath : `${imgPath}/osd_img/logo.png` } )
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.LIVE_COVERT       , { use : false , imgPath : `${imgPath}/osd_img/logo.png` } )
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.LIVE_VIDEO_LOSS   , { use : false , imgPath : `${imgPath}/osd_img/logo.png` } )
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.PLAYBACK_COVERT   , { use : false , imgPath : `${imgPath}/osd_img/logo.png` } )
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.PLAYBACK_END_VIDEO, { use : false , imgPath : `${imgPath}/osd_img/logo.png` } )
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.PLAYBACK_NORECORD , { use : false , imgPath : `${imgPath}/osd_img/logo.png` } )
VIDEO_STATUS_IMAGE_STATE_MAP.set( VIDEO_STATUS.PLAYBACK_OVERLAP  , { use : false , imgPath : `${imgPath}/osd_img/logo.png` } )

const showInit  = ( isShow, elem ) => { 
  isShow ? showElem( elem ) : hideElem( elem )
}

const showVideoStatus = ( option, videoStatus, textElem, imgElem ) => {
  if( option.isShow ){
    if( option.showImage && VIDEO_STATUS_IMAGE_STATE_MAP.get( videoStatus ).use ){
      hideElem( textElem );
      showElem( imgElem )

      imgElem.src = VIDEO_STATUS_IMAGE_STATE_MAP.get( videoStatus ).imgPath
    }else{
      showElem( textElem );
      hideElem( imgElem );
    }
  }else{
    hideElem( textElem );
    hideElem( imgElem );
  }
}

const initGroupIcon = ( groupElem, statusClassMap ) => {
  statusClassMap.forEach( ( className ) => {
    groupElem[`child_${className}`] = groupElem.querySelector( `.${className}` )
    hideElem( groupElem[`child_${className}`] ) 
  })
}

const clearGroup = ( groupElem, statusClassMap ) => {
  statusClassMap.forEach( ( className ) => {
    hideElem( groupElem[`child_${className}`] )
  })
}

const showGroupIcon = ( groupElem, className ) => {
  showElem( groupElem[`child_${className}`])
}

/**
 * @description OsdLayer has Osd text holder
 * @param {Object} paramOption 
 */
export default class 
OsdLayer{

  #playPannelElem

  #config
  #txtTimestampElem 
  #txtResolutionElem 
  #txtFpsElem 
  #txtTitleElem 
  #txtZoomScaleElem
  #txtSpeedElem
  #txtVideoStatusElem
  #imgGroupRecordElem 
  #imgVideoStatusElem 
  #imgAudioElem
  #imgMicElem
  #imgMotionElem
  #imgAlarmElem 
  #aiEventElemMap = new Map()

  // Adjusted minimums for better visibility on 4/9/16 split views
  #minTextSize = 14
  #minImgSize = { width : '30px', height : '30px' }
  #textSize = '14px'
  #imgSize = { width : '4vh', height : '4vh' }
  #imgTextSize = '14px'

  zoomHideElemList = []
  zoomShowElemList = []
  playbackHideElemList = []
  playbackShowElemList = []

  latestOsdValue = new OsdValue()
  
  constructor( conf = new OsdLayerConfig() ){
    this.#config = conf 
    let osdLayerElem = this.#config.osdLayerElem

    this.#txtTimestampElem   = osdLayerElem.querySelector(".timestamp")
    this.#txtResolutionElem  = osdLayerElem.querySelector(".resolution")
    this.#txtFpsElem         = osdLayerElem.querySelector(".fps")
    this.#txtTitleElem       = osdLayerElem.querySelector(".title")
    this.#imgGroupRecordElem = osdLayerElem.querySelector(".record")
    this.#txtVideoStatusElem = osdLayerElem.querySelector(".osd-text.video-status")
    this.#imgVideoStatusElem = osdLayerElem.querySelector(".osd-img.video-status")
    this.#imgAudioElem       = osdLayerElem.querySelector(".osd-img.audio")
    this.#imgMicElem         = osdLayerElem.querySelector(".osd-img.mic")
    this.#txtZoomScaleElem   = osdLayerElem.querySelector(".zoom-scale")
    this.#txtSpeedElem       = osdLayerElem.querySelector(".speed")
    this.#imgMotionElem      = osdLayerElem.querySelector(".osd-img.motion")
    this.#imgAlarmElem       = osdLayerElem.querySelector(".osd-img.alarm")

    this.#aiEventElemMap.set( DETECT_EVENT_KEY.DIR_POS  , osdLayerElem.querySelector(".ai-event.dir-positive" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.DIR_NEG  , osdLayerElem.querySelector(".ai-event.dir-negative" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.ENTER    , osdLayerElem.querySelector(".ai-event.enter" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.EXIT     , osdLayerElem.querySelector(".ai-event.exit" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.STOPPED  , osdLayerElem.querySelector(".ai-event.stop" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.ABANDONED, osdLayerElem.querySelector(".ai-event.abandon" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.REMOVED  , osdLayerElem.querySelector(".ai-event.remove" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.LOITERED , osdLayerElem.querySelector(".ai-event.loitering" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.FALL     , osdLayerElem.querySelector(".ai-event.fall" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.COUNTER  , osdLayerElem.querySelector(".ai-event.count" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.TAMPER   , osdLayerElem.querySelector(".ai-event.temper" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.INTRUSION, osdLayerElem.querySelector(".ai-event.intrusion" ) )
    this.#aiEventElemMap.set( DETECT_EVENT_KEY.GENERIC  , osdLayerElem.querySelector(".ai-event.generic" ) )
    this.#aiEventElemMap.forEach( ( elem , key ) => {
      elem.style.backgroundImage = `url(${DETECT_EVENT_TYPE.get( key ).imgSrc})`
      hideElem( elem )
    })
    
    this.#imgAudioElem.style.backgroundImage = `url(${audioIcon})`
    this.#imgMicElem.style.backgroundImage = `url(${micIcon})`
    this.#imgMotionElem.style.backgroundImage = `url(${motionIcon})`  
    this.#imgAlarmElem.style.backgroundImage = `url(${alarmInIcon})`  

    this.#playPannelElem = osdLayerElem.querySelector(".pannel.play")

    this.zoomShowElemList = [ this.#txtZoomScaleElem ]
    this.playbackShowElemList = [ this.#txtSpeedElem ]

    initGroupIcon( this.#imgGroupRecordElem, RECORD_REASON_CLASSNAME_MAP )

    this.ready( this.#config.osdOption );

  }

  updateConfig = ( config = this.#config ) => {
    this.#config = config
    
    showInit( ( config.osdOption.fps.isShow || forceShowFps ) , this.#txtFpsElem ); 
    showInit( config.osdOption.resolution.isShow       , this.#txtResolutionElem ); 
    showInit( config.osdOption.dateTime.isShow         , this.#txtTimestampElem ); 
    showInit( config.osdOption.camTitle.isShow         , this.#txtTitleElem );
    showInit( config.osdOption.record.isShow           , this.#imgGroupRecordElem );
    // showInit( config.osdOption.audio.isShow      , this.#imgAudioElem );
    // showInit( config.osdOption.mic.isShow        , this.#imgMicElem );
    
    this.setOsd( OsdValueFactory.setTitle( config.title ).create() )
  }

  ready = ( osdOption = new OsdOption() ) => {
    
    this.#config.osdOption = osdOption
    
    showInit( ( osdOption.fps.isShow || forceShowFps ) , this.#txtFpsElem ); 
    showInit( osdOption.resolution.isShow              , this.#txtResolutionElem ); 
    showInit( osdOption.dateTime.isShow                , this.#txtTimestampElem ); 
    showInit( osdOption.camTitle.isShow                , this.#txtTitleElem );
    showInit( osdOption.record.isShow                  , this.#imgGroupRecordElem );
    showInit( osdOption.audio.isShow                   , this.#imgAudioElem );
    showInit( osdOption.mic.isShow                     , this.#imgMicElem );
    showInit( osdOption.speed.isShow                   , this.#txtSpeedElem );
    showInit( osdOption.motion.isShow                   , this.#imgMotionElem );
    showInit( osdOption.alarm.isShow                   , this.#imgAlarmElem );
    showVideoStatus( osdOption.videoStatus , VIDEO_STATUS.LIVE_NOVIDEO, this.#txtVideoStatusElem, this.#imgVideoStatusElem );
    this.#aiEventElemMap.forEach( ( elem ) => {
      hideElem( elem )
    })

    this.setOsd(
      OsdValueFactory.setTitle( this.#config.title )
      .setTimestamp( 0 )
      .setRecord( RECORD_REASON.NONE )
      .setAudio( { show : false })
      .setMic( { show : false })
      .setMotion( false )
      .setAlarm( false )
      .create()
    )

    this.setPlaybackMode( false )
    this.setZoomMode( false )
  }

  resetControl = () =>{}

  clear = () => {
    this.setOsd(
      OsdValueFactory.setTitle( this.#config.title )
      .setTimestamp( 0 )
      .setRecord( RECORD_REASON.NONE )
      .setResolution( {width:"", height: ""} )
      .setAudio( { show : false })
      .setMic( { show : false })
      .setMotion( false )
      .setAlarm( false )
      .create()
    )

    this.setZoomMode( false )

    this.#aiEventElemMap.forEach( ( elem, key ) => {
      hideElem(elem)
    })
  }

  // Public method

  setZoomMode = ( isZoomMode ) => {
    if( isZoomMode ){
      this.zoomShowElemList.forEach( ( elem ) => { showElem( elem )})
    }else{
      this.zoomShowElemList.forEach( ( elem ) => { hideElem( elem )})
    }
  }

  setPlaybackMode = ( isPlaybackMode ) => {
    if( isPlaybackMode ){
      if( this.#config.osdOption.speed.isShow ){
        this.playbackShowElemList.forEach( ( elem ) => { showElem( elem )})
      }
    }else{
      this.playbackShowElemList.forEach( ( elem ) => { hideElem( elem )})
    }
  }

  

  setOsd = ( osdValue = new OsdValue() ) => {
    if ( !osdValue ) return;

    this.#updateLatestOsdValue( osdValue )

    if( osdValue.title != undefined && this.#config.osdOption.camTitle.isShow ){
      this.#printCamTitle( osdValue.title )
    }

    if( osdValue.timestamp != undefined && this.#config.osdOption.dateTime.isShow ){
      this.#printTimestamp( osdValue.timestamp )
    }

    if( osdValue.fps && ( this.#config.osdOption.fps.isShow || forceShowFps ) ){
      this.#printFps( osdValue.fps )
    }

    if( osdValue.resolution != undefined && this.#config.osdOption.resolution.isShow ){
      this.#printResolution( osdValue.resolution )
    }

    if( osdValue.videoStatus != undefined && this.#config.osdOption.videoStatus.isShow ){
      this.#printVideoStatus( osdValue.videoStatus )
    }

    if( osdValue.record != undefined && this.#config.osdOption.record.isShow ){
      this.#printRecord( osdValue.record )
    }

    if( osdValue.audio != undefined && this.#config.osdOption.audio.isShow ){
      this.#printAudio( osdValue.audio )
    }
    if( osdValue.mic != undefined && this.#config.osdOption.mic.isShow ){
      this.#printMic( osdValue.mic )
    }

    if( osdValue.aiEventKeyList != undefined && this.#config.osdOption.aiEvent.isShow ){
      this.#printAiEventList ( osdValue.aiEventKeyList )
    }

    if( osdValue.zoomScale != undefined ){
      this.#printZoomScale( osdValue.zoomScale )
    }
    
    if( osdValue.speed != undefined && this.#config.osdOption.speed.isShow ){
      this.#printSpeed( osdValue.speed )
    }

    if( osdValue.motion != undefined && this.#config.osdOption.motion.isShow ){
      this.#printMotion( osdValue.motion )
    }

    if( osdValue.alarm != undefined && this.#config.osdOption.alarm.isShow ){
      this.#printAlarm( osdValue.alarm )
    }
  }

  hide = () => {
    hideElem( this.#config.osdLayerElem )
  }
  show = () => {
    showElem( this.#config.osdLayerElem )
  }

  isSizeChanged = () => {
    return true
  }

  resizing = () => {
    let textSize = this.#minTextSize, imgSize = {width:'4vh', height:'4vh'}, imgTextSize = 14

    let width = this.#config.osdLayerElem.offsetWidth
    let height = this.#config.osdLayerElem.offsetHeight

    /**
     * calc textSize,imgSize,height 
     */

    // width에 비례하고
    // height/2에 반비례한다

    textSize = width * 0.03 

    if( textSize < this.#minTextSize ){
      textSize = this.#minTextSize
    }
    if( textSize > ( height / 2 ) ){
      if( textSize - ( height / 4 ) > 0 ){
        textSize = textSize - ( height / 4 )
      }
      textSize = this.#minTextSize 
    } 

    imgSize.width = width * 0.06 + 'px'
    imgSize.height = imgSize.width

    if( parseInt( imgSize.width ) < parseInt( this.#minImgSize.width ) ){
      imgSize.width = this.#minImgSize.width
    }
    if( parseInt( imgSize.height ) < parseInt( this.#minImgSize.height ) ){
      imgSize.height = this.#minImgSize.height
    }
    
    imgTextSize = parseInt( imgSize.width ) * 0.8

    this.#textSize = `${textSize}px`
    this.#imgSize = imgSize
    this.#imgTextSize = `${imgTextSize}px`

    this.#applyOsdSize()
  }

  #updateLatestOsdValue = ( newValue = new OsdValue() ) => {
    Object.keys( newValue ).forEach( ( key ) => {
      if( newValue[key] ){
        this.latestOsdValue[ key ] = newValue[ key ]
      }
    })
  }

  #printTimestamp = ( unixTimetamp ) => {
    if( unixTimetamp == 0 ){
      this.#txtTimestampElem.innerHTML = ""
    }else{
      // formmater function need SEC unit timestamp and date format string
      this.#txtTimestampElem.innerHTML = this.#config.osdOption.dateTime.formmater(
          unixTimetamp/1000, 
          this.#config.osdOption.dateTime.dateFormat+
          " "+
          this.#config.osdOption.dateTime.timeFormat
        )
    }
  }
  
  #printFps = ( fps ) => {
    let fpsStr = fps+"fps";
    // fps로 n fps 형식으로 만들기
    this.#txtFpsElem.innerHTML = fpsStr;
  }
  
  #printResolution = ( resolution ) => {
    let resolutionStr = ""
    if( resolution.width != "" && resolution.height != "" ){
      resolutionStr = resolution.width +"x"+ resolution.height
    }
    this.#txtResolutionElem.innerHTML = resolutionStr;
  }

  #printCamTitle = ( camTitle ) => {
    this.#txtTitleElem.innerHTML = camTitle
  }

  #printVideoStatus = ( videoStatus ) => {
    showVideoStatus( this.#config.osdOption.videoStatus, videoStatus, this.#txtVideoStatusElem, this.#imgVideoStatusElem );
    
    switch( videoStatus ) {
      case VIDEO_STATUS.PLAYING :
        showVideoStatus( { isShow : false }, videoStatus, this.#txtVideoStatusElem, this.#imgVideoStatusElem );
        break;
      default : 
        this.#txtVideoStatusElem.innerHTML = this.#config.osdOption.videoStatus.text[videoStatus]
        break
    }
  }

  #printRecord = ( recordStatus ) => {
    
    clearGroup( this.#imgGroupRecordElem, RECORD_REASON_CLASSNAME_MAP )

    switch( recordStatus ) {
      case RECORD_REASON.EVENT   : 
      case RECORD_REASON.NONE    : 
        return
      default :
        showGroupIcon( 
          this.#imgGroupRecordElem, 
          RECORD_REASON_CLASSNAME_MAP.get( recordStatus )
        )
        break
    }

  }

  #printAiEventList = ( aiEventKeyList = [] ) => {
    this.#aiEventElemMap.forEach( ( elem, key ) => {
      if( aiEventKeyList.includes( key ) ){
        showElem( elem )

        if( elem.hideTimeoutId != null ){ // hideTimeoutId is dynamic attribute
          clearTimeout( elem.hideTimeoutId ) // kick
        }
        elem.hideTimeoutId = setTimeout( ( ) => {
          hideElem( elem )
        }, AI_EVENT_TIMEOUT_MS)
      }
    })
  }

  #printMotion = ( motion ) => {
    motion ? showElem( this.#imgMotionElem ) : hideElem( this.#imgMotionElem )
    // if( motion ){
    //   showElem( this.#imgMotionElem )
  
    //   if( this.#imgMotionElem.hideTimeoutId != null ){ // hideTimeoutId is dynamic attribute
    //     clearTimeout( this.#imgMotionElem.hideTimeoutId ) // kick
    //   }
    //   this.#imgMotionElem.hideTimeoutId = setTimeout( ( ) => {
    //     hideElem( this.#imgMotionElem )
    //   }, AI_EVENT_TIMEOUT_MS)
    // }
  }

  #printAlarm = ( alarm ) => {
    alarm ? showElem( this.#imgAlarmElem ) : hideElem( this.#imgAlarmElem )
    // if( alarm ){
    //   showElem( this.#imgAlarmElem )
  
    //   if( elem.hideTimeoutId != null ){ // hideTimeoutId is dynamic attribute
    //     clearTimeout( elem.hideTimeoutId ) // kick
    //   }
    //   elem.hideTimeoutId = setTimeout( ( ) => {
    //     hideElem( elem )
    //   }, AI_EVENT_TIMEOUT_MS)
    // }
  }

  #printZoomScale = ( zoomScale ) => {
    this.#txtZoomScaleElem.innerHTML = `x${zoomScale}`
  }

  #printSpeed = ( speed ) => {
    if( speed != 0 ){
      let arrow = speed > 0 ? '▶' : '◀'
      if( Math.abs( speed ) != 1 ){
        arrow = arrow+arrow
      }
  
      this.#txtSpeedElem.innerHTML = `${arrow}${Math.abs( speed )}`
    }
    else{
      this.#txtSpeedElem.innerHTML = `⏸`
    }
  }

  #printAudio = ( audio ) => {
    audio.show ? showElem( this.#imgAudioElem ) : hideElem( this.#imgAudioElem )
  }
  #printMic = ( mic ) => {
    mic.show ? showElem( this.#imgMicElem ) : hideElem( this.#imgMicElem )
  }

  #applyOsdSize = () => {

    this.#config.osdLayerElem.querySelectorAll(".osd-text").forEach( ( textElem ) => {
      if( textElem == null ) return 
      textElem.style.fontSize = this.#textSize 
    })

    this.#config.osdLayerElem.querySelectorAll(".osd-img").forEach( ( imgElem ) => {
      if( imgElem == null ) return 
      imgElem.style.width = this.#imgSize.width
      imgElem.style.height = this.#imgSize.height
    })

    this.#config.osdLayerElem.querySelectorAll(".img-text").forEach( ( imgTextElem ) => {
      if( imgTextElem == null ) return 
      imgTextElem.style.fontSize = this.#imgTextSize
    })
    
    //Extra imgText
    let preRecordImgElem = this.#config.osdLayerElem.querySelector(".osd-layer .record .pre")
    preRecordImgElem.style.width = ( parseInt( this.#imgSize.width  ) * 0.9 ) + 'px'
    preRecordImgElem.style.height = ( parseInt( this.#imgSize.height ) * 0.9 ) + 'px'
  }
  

  static elemQuery = ".osd-layer"
  
}

export class OsdValue{
  title 
  timestamp
  fps
  resolution
  videoStatus
  record
  audio
  mic
  aiEventKeyList
  zoomScale
  speed
  motion
  alarm
}

export class OsdValueFactory{
  static osdValue = null
  
  static checkValue = () => { if( this.osdValue == null ) this.osdValue = new OsdValue() }
  static setTitle = ( title ) => {
    this.checkValue()
    this.osdValue.title = title
    return this
  }
  static setTimestamp = ( timestamp ) => {
    this.checkValue()
    this.osdValue.timestamp = timestamp
    return this
  }
  static setFps = ( fps ) => {
    this.checkValue()
    this.osdValue.fps = fps
    return this
  }
  static setResolution = ( resolution ) => {
    this.checkValue()
    this.osdValue.resolution = resolution
    return this
  }
  static setVideoStatus = ( videoStatus ) => {
    this.checkValue()
    this.osdValue.videoStatus = videoStatus
    return this
  }

  static setRecord = ( record ) => {
    this.checkValue()
    this.osdValue.record = record
    return this
  }
  static setAudio = ( audio ) => {
    this.checkValue()
    this.osdValue.audio = audio
    return this
  }
  static setMic = ( mic ) => {
    this.checkValue()
    this.osdValue.mic = mic
    return this
  }

  static setAiEventList = ( aiEventKeyList ) => {
    this.checkValue()
    this.osdValue.aiEventKeyList = aiEventKeyList
    return this
  }

  static setZoomScale = ( zoomScale ) => {
    this.checkValue()
    this.osdValue.zoomScale = zoomScale
    return this
  }
  static setSpeed = ( speed ) => {
    this.checkValue()
    this.osdValue.speed = speed
    return this
  }
  static setMotion = ( motion ) => {
    this.checkValue()
    this.osdValue.motion = motion
    return this
  }
  static setAlarm = ( alarm ) => {
    this.checkValue()
    this.osdValue.alarm = alarm
    return this
  }

  static create = () => {
    this.checkValue()
    const returnVal = Object.assign( {}, this.osdValue )
    this.osdValue = null
    return returnVal
  }
}


