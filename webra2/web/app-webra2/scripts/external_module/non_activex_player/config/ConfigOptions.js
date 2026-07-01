import OsdOption from "../options/OsdOption.js"
import LayoutOption from "../options/LayoutOption.js"
import VideoOption from "../options/VideoOption.js"
import AIDisplayOption from "../options/AIDisplayOption.js"
import { DEFAULT_LAYOUT } from "../layout_manager/LayoutInfo.js"
import { PLAYER_TYPE } from "../common/CommonConst.js"
import ConnectionOption from "../options/ConnectionOption.js"
import DeviceOption from "../options/DeviceOption.js"
import PlayOption from "../options/PlayOption.js"
import EnvOption from "../options/EnvOption.js"
import { defaultElem } from "../../common/CommonFunc.js"
import PlaybackOption from "../options/PlaybackOption.js"

export class NonActivexPlayerConfig{
  videoLayoutManagerConfig
  nonActivexPlayControllerConfig
  playType

  constructor(videoLayoutManagerConfig = new VideoLayoutManagerConfig() ,
    nonActivexPlayControllerConfig =  new NonActivexPlayControllerConfig(),
    playType = PLAYER_TYPE.LIVE_PLAYBACK_PLAYER ){
      this.videoLayoutManagerConfig = videoLayoutManagerConfig
      this.nonActivexPlayControllerConfig = nonActivexPlayControllerConfig
      this.playType = playType
  }
  
}

export class NonActivexPlayControllerConfig{
  connection 
  device
  play 
  playback
  env

  constructor( connection = new ConnectionOption(),
  device = new DeviceOption(),
  play = new PlayOption(),
  playback = new PlaybackOption(),
  env = new EnvOption()
   ){
    this.connection = connection
    this.device = device
    this.play = play
    this.env = env
    this.playback = playback 
  }
}

export class VideoLayoutManagerConfig{
  video // VideoOption
  osd // OsdOption
  layout // LayoutOption
  device // DeviceOption
  aiDisplayOption // AIDisplayOption
  
  constructor( 
    videoOption = new VideoOption(), 
    osdOption = new OsdOption(), 
    deviceOption = new DeviceOption(), 
    layoutOption = new LayoutOption(),
    ){
    this.video = videoOption
    this.osd = osdOption
    this.device = deviceOption
    this.layout = layoutOption
  }

  static getDefault = ( ) => {
    const defaultConfig = new VideoLayoutManagerConfig()

    defaultConfig.osd.camTitle.isShow = true
    defaultConfig.osd.dateTime.isShow = true
    defaultConfig.osd.fps.isShow = false
    defaultConfig.osd.record.isShow = true
    defaultConfig.osd.resolution.isShow = true
    defaultConfig.osd.videoStatus.isShow = true

    return defaultConfig
   }
}

export class VideoHolderConfig{
  holderElem = defaultElem()
  videoOption = new VideoOption()
  osdOption = new OsdOption()
  deviceOption = new DeviceOption()
  idx = -1

  constructor(
    holderElem = null,
    videoOption = new VideoOption(),
    osdOption = new OsdOption(),
    deviceOption = new DeviceOption(),
    idx = -1, 
  ){
    this.holderElem = holderElem
    this.videoOption = videoOption
    this.osdOption = osdOption
    this.deviceOption = deviceOption
    this.idx = idx
  }
}

export class VideoLayerConfig{
  videoLayerElem = defaultElem()
  videoOption = new VideoOption()
  id = null

  constructor( 
    videoLayerElem = null,
    videoOption = new VideoOption(),
    id = null
  ){
    this.videoLayerElem = videoLayerElem
    this.videoOption = videoOption
    this.id = id
  }
}

export class OsdLayerConfig{
  title = "CAM"
  osdLayerElem = defaultElem()
  osdOption = new OsdOption()
  constructor(
    title = "CAM",
    osdLayerElem = null,
    osdOption = new OsdOption()
  ){
    this.title = title
    this.osdLayerElem = osdLayerElem
    this.osdOption = osdOption
  }
}

export class AIDisplayLayerConfig{
  aiDisplayLayerElem = defaultElem()
  aiDisplayOption = new AIDisplayOption()
  videoOption = new VideoOption()
  constructor(
    aiDisplayLayerElem = null,
    aiDisplayOption = new AIDisplayOption(),
    videoOption = new VideoOption()
  ){
    this.aiDisplayLayerElem = aiDisplayLayerElem
    this.aiDisplayOption = aiDisplayOption
    this.videoOption = videoOption
  }
  
}
