import { ASPECT_RATIO_TYPE } from "../common/CommonConst.js"

export default class VideoOption{
  videoAspectRatioType
   
  constructor( displayOptionConfig = { videoAspectRatioType : ASPECT_RATIO_TYPE.ORIGIN } ){
    this.videoAspectRatioType = displayOptionConfig.videoAspectRatioType
  }
}