import { 
  VIDEO_STATUS, 
  RECORD_REASON, 
  DATE_FORMAT, 
  DATE_FORMAT_IDX, 
  TIME_FORMAT, 
  TIME_FORMAT_IDX 
} from "../common/CommonConst.js"

export class VideoStatusText{

  constructor( videoStatusTextMap = VideoStatusText.getDefaultTextMap() ){
    videoStatusTextMap.forEach( ( text, videostatus ) => {
      this[ videostatus ] = text
      // Like a `this[ VIDEO_STATUS.PLAYING ] = videoStatusTextMap.get( VIDEO_STATUS.PLAYING )` 
    })
  }

  static getDefaultTextMap = () => {
    const textMap = new Map()
    textMap.set( VIDEO_STATUS.PLAYING, "" )
    textMap.set( VIDEO_STATUS.LIVE_COVERT, "COVERT" )
    textMap.set( VIDEO_STATUS.LIVE_VIDEO_LOSS, "VIDEO LOSS" )
    textMap.set( VIDEO_STATUS.LIVE_NOVIDEO, "NO VIDEO" )
    textMap.set( VIDEO_STATUS.PLAYBACK_COVERT, "COVERT" )
    textMap.set( VIDEO_STATUS.PLAYBACK_END_VIDEO, "NO RECORD" )
    textMap.set( VIDEO_STATUS.PLAYBACK_NORECORD, "END VIDEO" )
    textMap.set( VIDEO_STATUS.PLAYBACK_OVERLAP, "OVERLAPPED" )
    return textMap 
  }
}

export default class OsdOption{
  
  camTitle 
  dateTime 
  fps     
  resolution 
  record 
  videoStatus 
  audio
  mic
  aiEvent
  speed
  videoStatusBar
  motion
  alarm

  constructor( osdOptionConfig = {
    camTitle       : new OsdTitleOption(),
    dateTime       : new OsdDateTimeOption(),
    fps            : new OsdFpsOption(),
    resolution     : new OsdResolutionOption(),
    record         : new OsdRecordOption(),
    videoStatus    : new OsdVideoStatusOption(),
    audio          : new OsdAudioOption(),
    mic            : new OsdMicOption(),
    aiEvent        : new OsdAiEventOption(),
    speed          : new OsdSpeedOption(),
    motion         : new OsdMotionOption(),
    alarm          : new OsdAlarmOption(),
    videoStatusBar : new OsdVideoStatusBarOption(),
  } ){
    this.camTitle       = osdOptionConfig.camTitle
    this.dateTime       = osdOptionConfig.dateTime
    this.fps            = osdOptionConfig.fps
    this.resolution     = osdOptionConfig.resolution
    this.record         = osdOptionConfig.record
    this.videoStatus    = osdOptionConfig.videoStatus
    this.audio          = osdOptionConfig.audio
    this.mic            = osdOptionConfig.mic
    this.aiEvent        = osdOptionConfig.aiEvent
    this.speed          = osdOptionConfig.speed
    this.motion         = osdOptionConfig.motion
    this.alarm          = osdOptionConfig.alarm
    this.videoStatusBar = osdOptionConfig.videoStatusBar
  }
  
}

class OsdSubOption{
  isShow = false
  
  constructor( subOption = { isShow : true } ){
    if( new.target === OsdSubOption ) {
      throw new TypeError 
    }
    this.isShow = subOption.isShow
  }
}

export class OsdDateTimeOption extends OsdSubOption{
  timeFormat  
  dateFormat  
  formmater   

  constructor( 
    subOption, 
    timeFormat = TIME_FORMAT.get( TIME_FORMAT_IDX.HH24_MM_SS ), 
    dateFormat= DATE_FORMAT.get( DATE_FORMAT_IDX.YYYY_MM_DD ), 
    formmater = ( milisecond ) => { return new Date( milisecond ).toDateString() } 
  ){
    super( subOption )
    this.timeFormat = timeFormat
    this.dateFormat = dateFormat
    this.formmater = formmater
  }
}


export class OsdTitleOption extends OsdSubOption{
  titles
  constructor( subOption, 
    titleArr = [ 
      "CAM1", "CAM2", "CAM3", "CAM4",
      "CAM5", "CAM6", "CAM7", "CAM8",
      "CAM9", "CAM10", "CAM11", "CAM12",
      "CAM13", "CAM14", "CAM15", "CAM16"
    ] ){
    super( subOption )
    this.titles = titleArr
  }
}

export class OsdFpsOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}

export class OsdResolutionOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}

export class OsdRecordOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}

export class OsdAudioOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}
export class OsdMicOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}

export class OsdVideoStatusOption extends OsdSubOption{
  text
  showImage
  constructor( 
    subOption, 
    text = new VideoStatusText(), 
    showImage = false ){
    super( subOption )
    
    this.text = text
    this.showImage = showImage
  }
}


export class OsdAiEventOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}

export class OsdSpeedOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}
export class OsdMotionOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}
export class OsdAlarmOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}
export class OsdVideoStatusBarOption extends OsdSubOption{
  constructor( subOption ){
    super( subOption )
  }
}