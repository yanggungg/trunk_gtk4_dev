import VideoHolder from "./video_holder/VideoHolder.js"
import { SharedWebGLPlayer } from "../../drawable/webgl.js";
import TableLayoutManager from "./managers/TableLayoutManager.js"
import { VideoHolderConfig, VideoLayoutManagerConfig } from "../config/ConfigOptions.js"
import { EVENT_TYPE } from "../common/EventType.js"
import { LAYOUT_TYPE } from "./LayoutInfo.js"
import { PLAYMODE , PLAYER_TYPE, VIDEO_STATUS, PLAYBACK_DIRECTION } from "../common/CommonConst.js"
import { OsdValue, OsdValueFactory } from "./video_holder/layers/OsdLayer.js"
import { appendElem, createElem, getElem, hasClass, hideElem, showElem } from "../../common/CommonFunc.js"
import { OsdDateTimeOption } from "../options/OsdOption.js"
import PlaybackOption from "../options/PlaybackOption.js"
import SingleLayoutManager from "./managers/SingleLayoutManager.js"


const createStatusBar = () => {
  const statusBar = createElem(`
  <video-status-bar>
    <timestamp>1992.09.19 11:00:00</timestamp>
    <speed>▷1</speed>
  </video-status-bar>
  `)[0]
  let dateTimeOption = null
  const timestampElem = getElem( statusBar, 'timestamp' )
  const speedElem = getElem( statusBar, 'speed' )

  statusBar.setDateTimeOption = ( paramDateTimeOption = new OsdDateTimeOption() ) => {
    dateTimeOption = paramDateTimeOption
  }

  statusBar.setTimestamp = ( unixTimetamp ) => {
    if( unixTimetamp == 0 ){
      timestampElem.innerHTML = ""
    }else{
      // formmater function need SEC unit timestamp and date format string
      timestampElem.innerHTML = dateTimeOption.formmater(
          unixTimetamp/1000, 
          dateTimeOption.dateFormat+
          " "+
          dateTimeOption.timeFormat
        )
    }
  }
  
  statusBar.setSpeed = ( paramSpeed ) => {
    if( paramSpeed != 0 ){
      let arrow = paramSpeed > 0 ? '▶' : '◀'
      if( Math.abs( paramSpeed ) != 1 ){
        arrow = arrow+arrow
      }
  
      speedElem.innerHTML = `${arrow}${Math.abs( paramSpeed )}`
    }
    else{
      speedElem.innerHTML = `⏸`
    }
  }

  return statusBar 
}

/**
 * @description
 * Has VideoHolder array and  VideoHolder template , and managing VideoHolder with LayoutManager objects.
 * @param {VideoLayoutManagerConfig} config Configuration object for VideoLyaoutManager  
 */
export default class
 VideoLayoutManager{
  
  #config
  #videoLayoutElem       
  #videoHolderTemplate    = ""
  #templateLoadedCallbackQueue = []
  #isCreateReady    
  #isReadyState
  #borderColor      = "white"  // Todo : move to LayoutOption  
  #borderWidth      = "1px" // Todo : move to LayoutOption
  #LAYOUT_MANAGER_MAP   
  #nowLayoutManager   
  
  #videoEventCallback
  #resizingObserver = new ResizeObserver( entries => { 
    for( let entry of entries ){
    if( entry.target.handleResize ) entry.target.handleResize( entry )
    }
  })

  #disableDrawActiveLine = false
  #disableAiDisplay 
  #disableOsd

  playerType = PLAYER_TYPE.LIVE_PLAYBACK_PLAYER 
  playMode = PLAYMODE.LIVE

  videoHolderList  = [  ]
  sharedWebGLPlayer
  #statusBar

  constructor( config = new VideoLayoutManagerConfig(), videoLayoutEventCallback = ( type, data ) => { _testlog("Video Layout Event Callback") } ){
    this.#config = config
    this.#videoEventCallback      = videoLayoutEventCallback

    this.videoHolderList         = Array( this.#config.layout.maxHolderSize )  
    this.#videoLayoutElem          = document.querySelector( VideoLayoutManager.elemQuery )
    if( this.#videoLayoutElem == null ){
      throw new Error(`Not exist video layout(${VideoLayoutManager.elemQuery}) node element!!`)
    }

    // Key name sync with LAYOUT_TYPE
    this.#nowLayoutManager          = null
    this.#LAYOUT_MANAGER_MAP            = new Map()
    this.#LAYOUT_MANAGER_MAP.set( LAYOUT_TYPE.TABLE , new TableLayoutManager( this.#videoLayoutElem ) )
    this.#LAYOUT_MANAGER_MAP.set( LAYOUT_TYPE.SINGLE , new SingleLayoutManager( this.#videoLayoutElem ) )
    
    this.#isCreateReady         = false
    this.#loadVideoHolderTemplate( this.#config.layout.holderTemplateUrl )
    
    
    this.#isReadyState = false

    this.sharedWebGLPlayer = new SharedWebGLPlayer(this.#videoLayoutElem)
    this.#statusBar = createStatusBar()
  }

  showStatusBar = () => {
    showElem( this.#statusBar )
  }

  hideStatusBar = () => {
    hideElem( this.#statusBar )
  }

  #onTemplateLoadedCallback = () => {
    this.#templateLoadedCallbackQueue.forEach( ( callback ) => {
      callback()
    })
    this.#templateLoadedCallbackQueue = []
  }

   #loadVideoHolderTemplate = ( templateUrl ) => {
    this.#isCreateReady = false
    
    /** Load Template Resource */
    fetch( templateUrl, { mode : 'same-origin', headers : { 'Content-Type' : 'text/html' } } )
    .then( ( response ) => {
      return response.text()
    }, ( err ) => {
      this.#isCreateReady = false
      console.log( " Incorrect VideoHolderTemplate Url !! ")  
    })
    .then( template => {
      this.#isCreateReady = true
      this.#videoHolderTemplate = template
      this.#onTemplateLoadedCallback()
    })
    
   }

   #addVideoLayoutResizingEventListener = () => {
      this.#videoLayoutElem.handleResize = entry => { this.resizing(); }
      this.#resizingObserver.observe( this.#videoLayoutElem )
   }
 
   #makeHolderList = () => {
     let ch = 0 
     // Make maximum video holder elems and VideoHolder object.
     for (ch; ch < this.#config.layout.maxHolderSize; ch++) {
      const videoHolderConfig = new VideoHolderConfig(
        createElem(this.#videoHolderTemplate)[0],
        this.#config.video,
        this.#config.osd,
        this.#config.device,
        ch
      );
      videoHolderConfig.sharedWebGLPlayer = this.sharedWebGLPlayer;

      this.videoHolderList[ch] = new VideoHolder(
        videoHolderConfig, this.#holderEventListener
      )
    }
  }

   #reloadLayoutElem = () => {
    this.#videoLayoutElem = document.querySelector( VideoLayoutManager.elemQuery )

    if( !this.#videoLayoutElem ){
      // console.log("VideoLayoutElem missing, likely navigated away.")
      return
    }

    if( this.#nowLayoutManager ){
      this.#nowLayoutManager.setLayoutElem( this.#videoLayoutElem )
    } else {
      // console.warn("nowLayoutManager not initialized in reloadLayoutElem")
      return; 
    }

    // Re-attach the shared canvas to the new layout element if it exists
    if (this.sharedWebGLPlayer && this.sharedWebGLPlayer.canvas) {
      appendElem(this.#videoLayoutElem, this.sharedWebGLPlayer.canvas)
    }
   }

   
   #holderEventListener = ( eventType, holderEvent ) => {
    switch( eventType ){
      case EVENT_TYPE.MOUSE_EVENT.CLICK :
        /* Do Somthing ... */
        this.#videoEventCallback( eventType, { idx : holderEvent.holder.idx } )
        break
      case EVENT_TYPE.MOUSE_EVENT.DBCLICK :
        this.#videoEventCallback( eventType, { idx : holderEvent.holder.idx }  )
        break
      case EVENT_TYPE.MOUSE_EVENT.ZOOM :
        this.#videoEventCallback( eventType, { idx : holderEvent.holder.idx }  )
        this.updateVideoHolderUIStatus( holderEvent.holder )
        break
    }
   }
 
   init = ( initCallback ) => {
     let _init = () => {
       if( !this.#isCreateReady  ) {
          this.#templateLoadedCallbackQueue.push( _init )
          return
       }
       
       this.#makeHolderList()
       this.setLayout( 
         this.#config.layout.layoutType,
         this.#config.layout.layoutParams
         )
 
       this.#addVideoLayoutResizingEventListener()
 
       initCallback()
     }

     _init()
   }

   isReady = () => {
    return this.#isReadyState
   }

   ready = (  videoOption ,osdOption , layoutType , layoutParams, playerType = PLAYER_TYPE.LIVE_PLAYBACK_PLAYER  ) => {
      this.playerType = playerType

      this.#reloadLayoutElem()
      this.#addVideoLayoutResizingEventListener()
      this.#config.layout.layoutType = layoutType
      this.#config.layout.layoutParams = layoutParams

      switch( this.playerType ){
        case PLAYER_TYPE.LIVE_PLAYBACK_PLAYER : 
          this.setDisableActiveLine( false )
          this.setDisableMouseEvent( false )
          this.setDisableAiDisplayLayer( false )
          break
        case PLAYER_TYPE.SETUP : 
        case PLAYER_TYPE.AI_SETUP :
          this.setDisableActiveLine( true )
          this.setDisableMouseEvent( true ) 
          this.setDisableAiDisplayLayer( false )
          break
        case PLAYER_TYPE.PREVIEW_OPENMODE :
          this.setDisableActiveLine( true )
          this.setDisableMouseEvent( true )
          this.setDisableAiDisplayLayer( false )
          this.hideOSDAll()
          break
      }

      this.videoHolderList.forEach( ( holder ) => {
        holder.ready( osdOption, videoOption )
      } )

      this.setLayout( 
        this.#config.layout.layoutType,
        this.#config.layout.layoutParams
      )

      this.#statusBar.setDateTimeOption( this.#config.osd.dateTime )
      this.#statusBar.setTimestamp( 0 )
      appendElem( this.#videoLayoutElem, this.#statusBar )
      if( this.#config.osd.videoStatusBar.isShow ){
        this.showStatusBar()
      }else{
        this.hideStatusBar()
      }
      
      this.#isReadyState = true
   }

   setPlayMode = ( playMode, playbackOption = new PlaybackOption() ) => {
    this.playMode = playMode

    if( this.playerType == PLAYER_TYPE.LIVE_PLAYBACK_PLAYER ){
      switch( this.playMode ){
        case PLAYMODE.LIVE : 
          this.setDisableAiDisplayLayer( false )
          this.setPlaybackMode( false, playbackOption )
          break
        case PLAYMODE.PLAYBACK :
          this.setDisableAiDisplayLayer( true )
          this.setPlaybackMode( true, playbackOption )
          
          this.#statusBar.setSpeed( 
            playbackOption.direction == PLAYBACK_DIRECTION.FORWARD ? playbackOption.speed : -playbackOption.speed
          )
          
          break
      }
    }

    this.videoHolderList?.forEach( ( holder ) => {
      this.updateVideoHolderUIStatus( holder )
    })
   }

   terminate = () => {
    
    this.#LAYOUT_MANAGER_MAP.forEach( ( manager ) => {
      manager.clear()
    })

    if( this.#videoLayoutElem ){
      this.#resizingObserver.unobserve( this.#videoLayoutElem )
      this.#videoLayoutElem.handleResize = null
      this.#videoLayoutElem = null
    }
    
    if( this.#resizingObserver ){
      this.#resizingObserver.disconnect()
      this.#resizingObserver = null
    }

    this.videoHolderList.forEach( ( videoHolder ) => {
      videoHolder.clearLayers()
      videoHolder.terminate()
    })
    
    this.videoHolderList = []

    if( this.sharedWebGLPlayer ){
      this.sharedWebGLPlayer.terminate()
      this.sharedWebGLPlayer = null
    }
   }
 
   redraw = ( holderList ) => {
     this.sharedWebGLPlayer?.clear(null)
     this.#nowLayoutManager.clear()
     this.#nowLayoutManager.makeLayout( holderList )
     this.#nowLayoutManager.refresh( holderList )

     this.resizing()
   }
 
   resizing = () => {
     // Resize shared canvas
     if (this.sharedWebGLPlayer) {
       const { offsetWidth, offsetHeight } = this.#videoLayoutElem
       this.sharedWebGLPlayer.resize(offsetWidth, offsetHeight)
     }

     // holder resizing
     for( let holder of this.videoHolderList ){
        if( holder ) holder.resize()
     }
     this.#config.layout.resizeCallback( this )
   }
 
   setLayoutBorderStyle = ( borderStyleParam ) => {
     let Option = {
       "border-color" : this.#borderColor,
       "border-width" : this.#borderWidth
     }
 
     Object.assign( Option, borderStyleParam )
 
     this.#borderWidth = Option["border-width"]
     this.#borderColor = Option["border-color"]
 
     this.#nowLayoutManager.setBorderStyle( Option, this.videoHolderList )
     
   }
 
   setLayout = ( 
     layoutType = this.#config.layout.layoutType, 
     layoutParams = this.#config.layout.layoutParams,
     activeChannelList = []
     ) => {

    // console.log(`[LAYOUT_DEBUG] setLayout called. Type:${layoutType}. ActiveCh:${activeChannelList}`)

    this.#config.layout.layoutType              = layoutType
    this.#config.layout.layoutParams            = layoutParams

    this.#nowLayoutManager = this.#LAYOUT_MANAGER_MAP.get( layoutType )
    this.#nowLayoutManager.setLayoutParam( layoutParams )

    let holderList = []
    let headActiveChannelIdx = this.#nowLayoutManager.findHeadActiveChannelIdx( activeChannelList )
    
    // console.log( "setLayout ")

    this.videoHolderList.forEach( ( videoHolder )=>{
      videoHolder.invisible()
    })

    if( activeChannelList.length != 0 ){
      // console.log( activeChannelList );
      for( let ch = 0 ; ch < activeChannelList.length; ch++ ){
        let chIdx = ch

        if( headActiveChannelIdx != -1 ){
          chIdx = ( ch + headActiveChannelIdx ) % activeChannelList.length
        }

        if( activeChannelList [ chIdx ]  ){
          holderList.push( this.videoHolderList[ chIdx ] ) 
          this.videoHolderList[ chIdx ]?.videoLayer.refresh()
          this.videoHolderList[ chIdx ]?.osdLayer.clear()
        }
      }
    }else{
      holderList = this.videoHolderList
      holderList.forEach( ( videoHolder ) => {
        videoHolder?.videoLayer.refresh()
        videoHolder?.osdLayer.clear()
      })
    }
    this.redraw( holderList )

    this.videoHolderList.forEach( ( holder ) => {
      this.updateVideoHolderUIStatus( holder ) 
    })
   }

   setDisableActiveLine = ( disable ) => {
    this.#disableDrawActiveLine = disable

    if( disable ){
      this.videoHolderList.forEach( ( holder ) => {
        this.#nowLayoutManager.deactiveHolder( holder )
      })
    }
   }

   setDisableMouseEvent = ( disable ) => {
    this.videoHolderList.forEach( ( holder ) => {
      holder.setDisableMouseEvent( disable )
    })

   }

   setDisableAiDisplayLayer = ( disable ) => {
    this.#disableAiDisplay = disable

    this.videoHolderList.forEach( ( holder ) => {
      holder.setDisableAiDisplayLayer( disable )
    })
   }

   setPlaybackMode = ( playbackMode, playbackOption ) => {
    this.videoHolderList.forEach( ( holder ) => {
      holder.setPlaybackMode( playbackMode, playbackOption )
    })
   }

   setSelectedVideoHolder = ( ch ) => {
     this.videoHolderList.forEach( ( holder, idx ) => holder.selected = ( ch == idx ) )
   }

   setActiveChannel = ( ch ) => {
      this.setSelectedVideoHolder( ch )
      if( !this.#disableDrawActiveLine ){
        this.#nowLayoutManager.setActiveHolder( this.videoHolderList , ch  )
      }
   }

   eventLockAll = ( eventType ) => {
      this.videoHolderList.forEach( ( holder ) => {
        holder.eventLock( eventType )
      })
   }

   eventReleaseAll = ( eventType ) => {
    this.videoHolderList.forEach( ( holder ) => {
      holder.eventRelease( eventType )
    })
  }

  setOsd = ( ch, osdValue = new OsdValue() ) => {
    if( osdValue.timestamp != undefined ){
      this.#statusBar.setTimestamp( osdValue.timestamp )
    }
    this.videoHolderList[ch]?.setOsd( osdValue )
  }

  setFirstFrameInfo = ( ch, frameInfo ) => {
    this.videoHolderList[ch]?.setFirstFrameInfo( frameInfo )
  } 

  drawFrame = ( ch, frameData ) => {
    const holder = this.videoHolderList[ ch ]
    if( holder ){
      let previousVideoState = holder.videoStatus
      holder.drawFrame( frameData )
      if( previousVideoState != holder.videoStatus ){
        this.updateVideoHolderUIStatus( holder ) 
      }
    }
  }

  drawAiMetaBoxList = ( ch, aiMetaDataList ) => {
    this.videoHolderList[ ch ]?.aiDisplayLayer.drawAiMetaBoxList( aiMetaDataList )
  }
  
  setActiveAIDeviceRule = ( ch, activeAIDeviceRuleList ) => {
    this.videoHolderList[ ch ]?.aiDisplayLayer.setActiveAIDeviceRule( activeAIDeviceRuleList )
  }

  setActiveRecorderRule = ( ch, activeRecorderRuleList ) => {
    this.videoHolderList[ ch ]?.aiDisplayLayer.setActiveRecorderRule( activeRecorderRuleList )
  }

  updateAIDeviceDrawableRuleList = ( ch, drawableRuleList  ) => {
    this.videoHolderList[ ch ]?.aiDisplayLayer.updateAIDeviceRuleData( drawableRuleList ) 
  }
  
  setRuleLayerType = ( ch, ruleDrawMode ) => {
    this.videoHolderList[ ch ]?.setRuleLayerType( ruleDrawMode )
  }

  setAiRuleOptions = ( ch, aiRuleOption ) => {
    this.videoHolderList[ ch ]?.aiDisplayLayer.setAiRuleOptions( aiRuleOption )
  }

  setRecorderSetableRuleData = ( ch, setableRuleObjectList ) => {
    this.videoHolderList[ ch ]?.aiDisplayLayer.setRecorderSetableRuleData( setableRuleObjectList )
  }

  setRecorderCounterValue = ( ch, setableCounter, counterValue ) => {
    this.videoHolderList[ ch ]?.aiDisplayLayer.setRecorderCounterValue( setableCounter, counterValue )
  }

  getRecorderRuleLayerController = ( ch ) => {
    return this.videoHolderList[ ch ]?.aiDisplayLayer.getRecorderRuleLayerController()
  }

  hideOSDAll = () => {
    this.videoHolderList?.forEach( ( videoHolder ) => {
      videoHolder?.osdLayer.hide()
    })
  }

  showOSDAll = () => {
    this.videoHolderList?.forEach( ( videoHolder ) => {
      videoHolder?.osdLayer.show()
    })
  }

  hideAiDisplayAll = () => {
    this.videoHolderList?.forEach( ( videoHolder ) => {
      videoHolder?.aiDisplayLayer.hide()
    })
  }
  
  hideAiDisplay = ( ch ) => {
    this.videoHolderList[ ch ]?.aiDisplayLayer.hide()
  }

  showAiDisplay = ( ch ) => {
    this.videoHolderList[ch]?.aiDisplayLayer.show()
  }

  updateConf = ( conf = new VideoLayoutManagerConfig() ) => {
    this.#config = conf
    
    this.videoHolderList?.forEach( ( holder ) => {
      holder.updateVideoOption( this.#config.video )
      holder.updateOsdOption( this.#config.osd )
    })
  }

  getElem = ( ) => {
    return this.#videoLayoutElem
  }

  setVideoStatus = ( ch, videoStatus ) => {
    if( this.videoHolderList[ ch ] ){
      this.videoHolderList[ ch ].setVideoStatus( videoStatus )
      this.updateVideoHolderUIStatus( this.videoHolderList[ ch ] )
    }
  }

  clear = ( ch ) => {
    this.videoHolderList[ ch ]?.clear() 
  }


  playAudio = ( ch, audioData ) => {
    this.videoHolderList[ ch ]?.playAudio( audioData )
  }

  turnAudio = ( ch, turnOnOff ) => {
    this.videoHolderList[ ch ]?.setAudioOnOff( turnOnOff )
  }

  setCovert = ( ch, isCoverted, covertStatus  ) => {
    this.videoHolderList[ ch ]?.setCovert( isCoverted, covertStatus )
  }

  updateOsdOption = ( osdOption ) => {
    this.#config.osd = osdOption 
    
    this.videoHolderList?.forEach( ( holder ) => {
      holder.updateOsdOption( this.#config.osd )
    })
  }

  pause = () => {
    this.#statusBar.setSpeed( 0 )

    this.videoHolderList?.forEach( ( holder ) => {
      holder.pause()
    })
  }
  release = () => {
    this.videoHolderList?.forEach( ( holder ) => {
      holder.release()
    })
  }

  updateVideoHolderUIStatus = ( holder ) => {

    // 0 . ready 및 setPlaymode 에서 지정한 playType에 따라 disabled 된 기능 및 UI는 활성화 하지 못함.

    if( this.#nowLayoutManager.isMultipleLayout ){ // 1. layout 상태에 따라 기능 및 UI 활성화 , 현재는 multiLayout일때 제한
      holder.resetControl()
      holder.eventLock( EVENT_TYPE.MOUSE_EVENT.ZOOM )
      holder.aiDisplayLayer.hide()
    }else{
      switch( holder.videoStatus ){ // 2. video statue에따라 기능 및 UI 활성화 
        case VIDEO_STATUS.LIVE_NOVIDEO : 
        case VIDEO_STATUS.LIVE_VIDEO_LOSS :
          holder.resetControl()
          holder.eventLock( EVENT_TYPE.MOUSE_EVENT.ZOOM )
          holder.aiDisplayLayer.hide()
          break
        case VIDEO_STATUS.PLAYING :
          holder.eventRelease( EVENT_TYPE.MOUSE_EVENT.ZOOM ) // 3. holder control 상태에 따라 기능 및 UI 활성화
          
          if( holder.isZoomMode ){
            holder.aiDisplayLayer.hide()
          }else{
            holder.aiDisplayLayer.show()
            holder.resize()
          }
          break
      }
    }
  }

  getSelectedVideoHolder = () => {
    for( const holder of this.videoHolderList ){
      if( holder.selected ) return holder 
    }
    return null
  }

  showFps = () => {
    this.videoHolderList.forEach( ( holder ) => { 
      holder?.startFpsProfile()
      holder?.osdLayer.updateConfig()
    })
  }

  setChannelMaxResolutionCapa = ( ch, maxWidth, maxHeight ) => {
    this.videoHolderList[ ch ].setChannelMaxResolutionCapa( maxWidth, maxHeight )
  }

    


  static elemQuery = ".video-layout"

 }
 
 
