import { PLAYBACK_DIRECTION } from "../common/CommonConst.js"

export default class PlaybackOption{
  isPlayback
  startTime
  endTime
  direction
  speed

  constructor( 
    isPlayback = false,
    startTime = null,
    endTime = null,
    direction = PLAYBACK_DIRECTION.FORWARD,
    speed = 1
  ){
    this.isPlayback = isPlayback
    this.startTime = startTime
    this.endTime = endTime
    this.direction = direction
    this.speed = speed
  }

}