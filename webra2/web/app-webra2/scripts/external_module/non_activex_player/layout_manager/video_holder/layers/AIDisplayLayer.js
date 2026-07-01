import AIDisplayLayerController from './layer_controller/AIDisplayLayerController.js'
import { AIDisplayLayerConfig } from '../../../config/ConfigOptions.js'
import { getViewportOffset } from '../../../../drawable/webgl.js'
import rule_draw_mode from '../../../../values/rule_draw_mode.js'
import { addClickEvent, hideElem, showElem } from '../../../../common/CommonFunc.js'


const LAYER_LOCATE_TYPE = {
  LOCATE_SAME_MAX_CAPA : 0,
  LOCATE_SAME_FRAME : 1
}


export default class AIDisplayLayer{
  #config 
  #metaLayerCanvasElem
  #recorderRuleLayerCanvasElem
  #aiDeviceRuleLayerCanvasElem

  updateVideoOption = ( videoOption ) => {
    this.#config.videoOption = videoOption
  }

  aiDisplayController

  nowRuleDrawMode = rule_draw_mode.NONE

  disable
  hided = false 

  constructor( conf = new AIDisplayLayerConfig() ){
    this.#config = conf
  
    this.#config.videoOption = this.#config.videoOption ? this.#config.videoOption : conf.videoOption

    this.#metaLayerCanvasElem         = this.#config.aiDisplayLayerElem.querySelector(".metadata-layer")
    this.#recorderRuleLayerCanvasElem = this.#config.aiDisplayLayerElem.querySelector(".recorder-ruledata-layer")
    this.#aiDeviceRuleLayerCanvasElem = this.#config.aiDisplayLayerElem.querySelector(".aidevice-ruledata-layer")
    
    let layerElems = [ this.#metaLayerCanvasElem ,this.#recorderRuleLayerCanvasElem ,this.#aiDeviceRuleLayerCanvasElem ]
    layerElems.forEach( ( canvas ) => {
      canvas.width = ( canvas.width != 0 ) ?  canvas.width : 1920*2 
      canvas.height = ( canvas.height != 0 ) ?  canvas.height : 1080*2 
    })

    this.aiDisplayController = new AIDisplayLayerController( {
      recorderRuleLayerCanvas  : this.#recorderRuleLayerCanvasElem,
      aiDeviceRuleLayerCanvas : this.#aiDeviceRuleLayerCanvasElem,
      metaLayerCanvas         : this.#metaLayerCanvasElem
    })

    this.setRuleLayerType( rule_draw_mode.NONE )
    
  }

  
  #relocateLayers = ( width, height ) => {

    const canvasList = [ this.#recorderRuleLayerCanvasElem, this.#metaLayerCanvasElem, this.#aiDeviceRuleLayerCanvasElem ]

    let containerWidth  = this.#config.aiDisplayLayerElem.offsetWidth
    let containerHeight = this.#config.aiDisplayLayerElem.offsetHeight

    // Make locate to center
    let canvasCenterPositionX = ( containerWidth  / 2 ) - ( width  / 2 ),
        canvasCenterPositionY = ( containerHeight / 2 ) - ( height / 2 )

    canvasList.forEach( ( layerCanvas ) => {
      layerCanvas.width = width
      layerCanvas.height = height
      layerCanvas.style.left = canvasCenterPositionX +"px"
      layerCanvas.style.top = canvasCenterPositionY+"px"
    })
    
    this.aiDisplayController.updateCanvas({
      recorderRuleLayerCanvas : this.#recorderRuleLayerCanvasElem,
      aiDeviceRuleLayerCanvas : this.#aiDeviceRuleLayerCanvasElem,
      metaLayerCanvas         : this.#metaLayerCanvasElem
    })
  }

  hide = () => {
    this.hided = true
    hideElem( this.#config.aiDisplayLayerElem )
  }

  show = () => {
    if( this.disable ) return
    this.hided = false
    showElem( this.#config.aiDisplayLayerElem )
  }

  isSizeChanged = ( ) => {
    return ( this.#metaLayerCanvasElem.width != this.#config.aiDisplayLayerElem.offsetWidth) 
        || ( this.#metaLayerCanvasElem.height != this.#config.aiDisplayLayerElem.offsetHeight );
  }
 
  resizing = ( width, height ) => {
    this.clear()
    this.#relocateLayers( width, height )
  }

  drawAiMetaBoxList = ( aiMetaDataList ) => {
    if( this.hided || this.disable ) return 
    this.aiDisplayController.setAiMetaBoxList( aiMetaDataList )
  }

  setActiveRecorderRule = ( activeRecorderRuleList ) => {
    if( this.hided || this.disable ) return 
    this.aiDisplayController.setActiveRecorderRule( activeRecorderRuleList )
  }
  
  setActiveAIDeviceRule = ( activeAIDeviceRuleList ) => {
    if( this.hided || this.disable ) return 
    this.aiDisplayController.setActiveAIDeviceRule( activeAIDeviceRuleList )
  }

  clear = () => {
    this.aiDisplayController.clear()
  }

  ready = () => {
    this.aiDisplayController.ready()
    this.setRuleLayerType( rule_draw_mode.NONE )
  }

  updateAIDeviceRuleData  = ( ruleData ) => {
    this.aiDisplayController.updateAIDeviceRuleData( ruleData )
  }
  
  setRecorderSetableRuleData = ( setableRuleObjectList ) => {
    this.aiDisplayController.setRecorderSetableRuleData( setableRuleObjectList )
  }
  
  setRecorderCounterValue = ( setableCounter, counterValue ) => {
    this.aiDisplayController.setRecorderCounterValue( setableCounter, counterValue )
  }

  setRuleLayerType = ( ruleDrawMode ) => {
    this.#recorderRuleLayerCanvasElem.style.display = "none"
    this.#aiDeviceRuleLayerCanvasElem.style.display = "none"
    this.#metaLayerCanvasElem.style.display = "none"

    switch ( ruleDrawMode ){
      case rule_draw_mode.RECORDER : 
      case rule_draw_mode.CAMERA : 
        this.#recorderRuleLayerCanvasElem.style.display = "block"
        this.#metaLayerCanvasElem.style.display = "block"
        break
      case rule_draw_mode.AI_DEVICE : 
        this.#aiDeviceRuleLayerCanvasElem.style.display = "block"
        this.#metaLayerCanvasElem.style.display = "block"
        break
      case rule_draw_mode.NONE : 
        break
    }
  }

  setAiRuleOptions = ( options ) => {
    this.aiDisplayController.setAiRuleOptions( options )
  }

  getRecorderRuleLayerController = ( ) => {
    return this.aiDisplayController.recorderRuleLayerController
  }

  setDisable = ( disable ) => {
    this.disable = disable
    if( disable ){
      this.hide()
    }
  }

  static elemQuery = ".ai-display-layer"

}