
export const VIDEO_STATUS = {
  NONE                : -2,
  PLAYING             : -1,
  LIVE_NOVIDEO        : 0,
  LIVE_COVERT         : 1,
  LIVE_VIDEO_LOSS     : 2,
  PLAYBACK_COVERT     : 3,
  PLAYBACK_NORECORD   : 4,
  PLAYBACK_END_VIDEO  : 5,
  PLAYBACK_OVERLAP    : 6
}

// Value must be same with icodec header reasons and flags
export const RECORD_FLAG = {
  NONE : 0x00,
  HIDE : 0x01,
  START_REC : 0x02
}

export const RECORD_REASON = {
  NONE : 0x00,
  SCHEDULE : 0x01,
  ALARM : 0x02,
  MOTION : 0x03,
  EVENT : 0x04,
  PANIC : 0x05,
  PRERECORD : 0x06
}

export const PLAYMODE = {
  NO_STATE : -1,
  LIVE : 0,
  PLAYBACK : 1 
}

export const PLAYER_TYPE = {
  LIVE_PLAYBACK_PLAYER : 0,
  SETUP : 2,
  AI_SETUP : 3,
  PREVIEW_OPENMODE : 4
}

export const PLAYBACK_DIRECTION = {
  FORWARD : 0,
  BACKWARD : 1 
}

export const RTSP_TYPE = {
  STANDARD : 0,
  CUSTOM : 1
}

export const STREAM_TYPE = {
  MAIN : 0,
  SECOND : 1 
}

export const ASPECT_RATIO_TYPE = {
  ORIGIN : 1 ,
  HOLDER : 0
}

export const DATE_FORMAT_IDX = {
  YYYY_MM_DD : 0,
  MM_DD_YYYY : 1,
  DD_MM_YYYY : 2
}

export const DATE_FORMAT = new Map()
DATE_FORMAT.set(DATE_FORMAT_IDX.YYYY_MM_DD, 'yyyy/MM/dd')
DATE_FORMAT.set(DATE_FORMAT_IDX.MM_DD_YYYY, 'MM/dd/yyyy')
DATE_FORMAT.set(DATE_FORMAT_IDX.DD_MM_YYYY, 'dd/MM/yyyy')

export const TIME_FORMAT_IDX = {
  HH24_MM_SS : 0,
  HH12_MM_SS_AMPM : 1
}

export const TIME_FORMAT = new Map()
TIME_FORMAT.set(TIME_FORMAT_IDX.HH24_MM_SS, 'HH:mm:ss')
TIME_FORMAT.set(TIME_FORMAT_IDX.HH12_MM_SS_AMPM, 'hh:mm:ss a')
