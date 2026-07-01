import { RTSP_TYPE, STREAM_TYPE } from "../common/CommonConst.js"

export default class PlayOption{
  activeChList
  activeAudioChList
  rtspType
  isIFrameOnly
  stream
  bufferTime
  audioSync

  constructor( 
    activeChList = [0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0],
    activeAudioChList = [0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0],
    rtspType = RTSP_TYPE.CUSTOM,
    isIFrameOnly = false,
    stream = STREAM_TYPE.MAIN,
    bufferTime = 0,
    audioSync = false
  ){
    this.activeChList = activeChList
    this.activeAudioChList = activeAudioChList
    this.rtspType = rtspType
    this.isIFrameOnly = isIFrameOnly
    this.stream = stream
    this.bufferTime = bufferTime
    this.audioSync = audioSync
  }

}