import { NonActivexPlayerConfig, VideoLayoutManagerConfig, NonActivexPlayControllerConfig } from "../config/ConfigOptions.js";
import { ASPECT_RATIO_TYPE,
  DATE_FORMAT,
  DATE_FORMAT_IDX,
  PLAYER_TYPE,
  RTSP_TYPE,
  STREAM_TYPE,
  TIME_FORMAT,
  TIME_FORMAT_IDX,
  VIDEO_STATUS
} from "../common/CommonConst.js"
import OsdOption, { VideoStatusText } from "../options/OsdOption.js";
import PlayOption from "../options/PlayOption.js";
import PlaybackOption from "../options/PlaybackOption.js";
import DeviceOption, {setDeviceData} from "../options/DeviceOption.js";
  
  export const convertConfig = ( deviceType , origConfig ) => {
   
    const videoLayoutManagerConfig = new VideoLayoutManagerConfig()

    switch( deviceType ){
      case "CAMERA" :
      case "NVR" : {
        let nvrConfig = origConfig;

        // Set AIDisplayOption
        videoLayoutManagerConfig.aiDisplayOption

        // Set VideoOption
        const video = videoLayoutManagerConfig.video
        switch( nvrConfig.connection.AspectRatio ){
          case 1 :
            video.videoAspectRatioType = ASPECT_RATIO_TYPE.ORIGIN
            break
          default :
            video.videoAspectRatioType =  ASPECT_RATIO_TYPE.HOLDER
            break
        }

        // Set LayoutOption
        const layout = videoLayoutManagerConfig.layout
        layout.holderTemplateUrl = nvrConfig.layout.holderTemplateUrl
        layout.layoutType = nvrConfig.layout.layoutType
        layout.layoutParams = nvrConfig.layout.layoutParams
        layout.resizeCallback = nvrConfig.layout.resizeCallback
        layout.maxHolderSize = nvrConfig.connection.maxchannel


        // Set OsdOption
        videoLayoutManagerConfig.osd = convertOsdOption( deviceType, nvrConfig.osdOption, nvrConfig.connection.maxchannel )

        const nonActivexPlayControllerConfig = new NonActivexPlayControllerConfig()

        const connection = nonActivexPlayControllerConfig.connection
        connection.addr = window.location.hostname
        connection.httpPort = nvrConfig.connection.httpPort
        connection.rtspPort = nvrConfig.connection.rtspPort
        connection.userId = nvrConfig.connection.userid
        connection.userPwd = nvrConfig.connection.userpw

        const play = nonActivexPlayControllerConfig.play
        play.activeChList = [
          0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0, 
          0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        ]
        switch( nvrConfig.connection.protocol ){
          case 0 :
            play.rtspType = RTSP_TYPE.STANDARD
            break
          case 1 :
            play.rtspType = RTSP_TYPE.CUSTOM
        }
        play.isIFrameOnly = nvrConfig.connection.StreamIFrame == 1 ? true : false
        
        switch( nvrConfig.connection.stream ){
          case 0 :
            play.stream = STREAM_TYPE.MAIN
            break
          case 1 : 
            play.stream = STREAM_TYPE.SECOND
            break
        }
        play.bufferTime = nvrConfig.connection.bufferTime

        const env = nonActivexPlayControllerConfig.env
        env.resolution = nvrConfig.connection.resolution  
        
        const device = new DeviceOption()
        device.mac = nvrConfig.connection.mac
        device.maxChannel = nvrConfig.connection.maxchannel
        device.model = nvrConfig.connection.model
        device.type = nvrConfig.connection.type

        nonActivexPlayControllerConfig.device = device 
        videoLayoutManagerConfig.device = device

        setDeviceData(device)

        let playerType = PLAYER_TYPE.LIVE_PLAYBACK_PLAYER

        if( nvrConfig.connectType == "live_playback_player" ){
          playerType = PLAYER_TYPE.LIVE_PLAYBACK_PLAYER
        }
        else if( nvrConfig.connectType == "setup" ){
          playerType = PLAYER_TYPE.SETUP
        }
        else if( nvrConfig.connectType == "ai_setup" ){
          playerType = PLAYER_TYPE.AI_SETUP
        }
        else if( nvrConfig.connectType == "preview_openmode" ){
          playerType = PLAYER_TYPE.PREVIEW_OPENMODE
        }
    
        return new NonActivexPlayerConfig( videoLayoutManagerConfig, nonActivexPlayControllerConfig, playerType  )
      }
      case "DVR" :
        break
    }

  }

  export const convertConnectOption = ( deviceType , deviceConnectOption ) => {
    const playerConnectOption = {
      playOption : new PlayOption(),
      playBackOption : new PlaybackOption()
    }
    switch( deviceType ){
      case "CAMERA" : 
        break
      case "DVR" : 
        break
      case "NVR" : 
        playerConnectOption.playOption =  new PlayOption( 
          deviceConnectOption.itxVideoChannels, 
          deviceConnectOption.itxAudioChannels, 
          RTSP_TYPE.CUSTOM, 
          deviceConnectOption.isIFrameOnly, 
          deviceConnectOption.stream, 
          0, 
          deviceConnectOption.audioSync 
        )
        playerConnectOption.playBackOption = new PlaybackOption( 
          deviceConnectOption.isPlayback, 
          deviceConnectOption.playbackOption.startTime,
          deviceConnectOption.playbackOption.endTime, 
          deviceConnectOption.playbackOption.direction, 
          deviceConnectOption.playbackOption.speed 
        )
        break
    }

    return playerConnectOption
  }

  export const convertOsdOption = ( deviceType, deviceOsdOption, maxChannel ) => {
    const osd = new OsdOption()

    switch( deviceType ){
      case "CAMERA" :
      case "NVR" :
        {
          // Osd -> cam title
          osd.camTitle.isShow = deviceOsdOption.enableCamTitle
          // titleObj -> array
          const titleArray = []
          for( let i = 0 ; i < maxChannel; i++ ){
            titleArray.push( deviceOsdOption.camTitle["name"+i] )
          }
          osd.camTitle.titles = titleArray

          // Osd -> date time
          osd.dateTime.isShow = deviceOsdOption.enableDateTime
          switch( deviceOsdOption.dateFormat ){
            case 0 : 
              osd.dateTime.dateFormat = DATE_FORMAT.get( DATE_FORMAT_IDX.YYYY_MM_DD )
              break
            case 1 :
              osd.dateTime.dateFormat = DATE_FORMAT.get( DATE_FORMAT_IDX.MM_DD_YYYY )
              break
            case 2 :
              osd.dateTime.dateFormat = DATE_FORMAT.get( DATE_FORMAT_IDX.DD_MM_YYYY )
              break
          }
          
          switch( deviceOsdOption.timeFormat ){
            case 0 : 
              osd.dateTime.timeFormat = TIME_FORMAT.get( TIME_FORMAT_IDX.HH24_MM_SS )
              break
            case 1 :
              osd.dateTime.timeFormat = TIME_FORMAT.get( TIME_FORMAT_IDX.HH12_MM_SS_AMPM )
              break
          }
          
          osd.dateTime.formmater = deviceOsdOption.dateTimeFormmater

          // Osd -> fps
          osd.fps.isShow = deviceOsdOption.enableFps
          // Osd -> resolution
          osd.resolution.isShow = deviceOsdOption.enableResolution
          // Osd -> record status
          osd.record.isShow = deviceOsdOption.enableRecord

          // Osd -> Video Status
          osd.videoStatus.isShow = deviceOsdOption.enableVideoStatus
          osd.videoStatus.showImage = deviceOsdOption.enableImageVideoStatus

          // Osd -> Audio
          osd.audio.isShow = deviceOsdOption.enableAudio
          // Osd -> Mic
          osd.mic.isShow = deviceOsdOption.enableMic


          const nvrStatusText = deviceOsdOption.videoStatusText
          const nvrStatusTextMap = new Map()
          nvrStatusTextMap.set( VIDEO_STATUS.LIVE_COVERT       , nvrStatusText.live.covert )  
          nvrStatusTextMap.set( VIDEO_STATUS.LIVE_NOVIDEO      , nvrStatusText.live.noVideo )  
          nvrStatusTextMap.set( VIDEO_STATUS.LIVE_VIDEO_LOSS   , nvrStatusText.live.videoLoss )  
          nvrStatusTextMap.set( VIDEO_STATUS.PLAYBACK_COVERT   , nvrStatusText.playback.covert )  
          nvrStatusTextMap.set( VIDEO_STATUS.PLAYBACK_END_VIDEO, nvrStatusText.playback.endVideo )  
          nvrStatusTextMap.set( VIDEO_STATUS.PLAYBACK_NORECORD , nvrStatusText.playback.noRecord )  
          nvrStatusTextMap.set( VIDEO_STATUS.PLAYBACK_OVERLAP  , nvrStatusText.playback.overlap )  

          osd.videoStatus.text = new VideoStatusText( nvrStatusTextMap ) 

          // Osd -> Ai Event
          osd.aiEvent.isShow = deviceOsdOption.enableAiEvent

          // Osd -> Speed
          osd.speed.isShow = deviceOsdOption.enableSpeed

          // Osd -> Video Status Bar show
          osd.videoStatusBar.isShow = deviceOsdOption.enableVideoStatusBar

          // Osd -> Motion
          osd.motion.isShow = deviceOsdOption.enableMotion
          // Osd -> Alarm
          osd.alarm.isShow = deviceOsdOption.enableAlarm
        }
        break
      case "DVR" :
        break
    }


    return osd

  }
