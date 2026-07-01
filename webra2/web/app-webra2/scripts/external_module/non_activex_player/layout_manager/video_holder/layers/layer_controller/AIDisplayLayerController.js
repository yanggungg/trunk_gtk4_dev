import RecorderRuleLayerController from "./RecorderRuleLayerController.js"
import MetaLayerController from "./MetaLayerController.js"
import AIDeviceRuleLayerController from "./AIDeviceRuleLayerController.js"
import SetableOsdOption from "../../../../../model/setable_object/option/SetableOsdOption.js"
import SetableEngineOption from "../../../../../model/setable_object/option/SetableEngineOption.js"

export default class AIDisplayLayerController{
  recorderRuleLayerController
  aiDeviceRuleLayerController
  metaLayerController
  #recorderRuleCanvas
  #aiDeviceRuleCanvas
  #metaCanvas

  constructor( conf ){

    this.#recorderRuleCanvas  = conf.recorderRuleLayerCanvas
    this.#aiDeviceRuleCanvas = conf.aiDeviceRuleLayerCanvas
  this.#metaCanvas         = conf.metaLayerCanvas

    this.recorderRuleLayerController = new RecorderRuleLayerController( {
      canvas          : this.#recorderRuleCanvas,
      alpha           : 0.5,
      ruleObjectList  : conf.recorderRuleObjectList,
      controllable    : false
    })

    this.aiDeviceRuleLayerController = new AIDeviceRuleLayerController({
      canvas         : this.#aiDeviceRuleCanvas,
      alpha          : 0.5,
      ruleObjectList : conf.aiDeviceRuleObjectList,
      controllable   : false
    })

    this.metaLayerController = new MetaLayerController({
      canvas : this.#metaCanvas,
      alpha  : 0.5
    })


  }

  updateCanvas = ( canvasConf ) => {
    this.#recorderRuleCanvas = canvasConf.recorderRuleLayerCanvas
    this.#aiDeviceRuleCanvas = canvasConf.aiDeviceRuleLayerCanvas
    this.#metaCanvas        = canvasConf.metaLayerCanvas

    this.recorderRuleLayerController.updateCanvas( canvasConf.recorderRuleLayerCanvas )
    this.aiDeviceRuleLayerController.updateCanvas( canvasConf.aiDeviceRuleLayerCanvas )
    this.metaLayerController.updateCanvas( canvasConf.metaLayerCanvas )
  }

  // Receive rule data
  setRecorderRuleConfiguration = ( ruleConf ) => {
    // convert to rule conf to rule object list

    // this.#recorderRuleLayerController
  }

  setAiMetaBoxList = ( metaBoxList ) => {
    this.metaLayerController.updateMetaBoxList( metaBoxList )
  }

  setActiveRecorderRule = ( activeRuleList = [] ) => {
    this.recorderRuleLayerController.turnActive( activeRuleList )
  }

  setActiveAIDeviceRule = ( activeRuleList ) => {
    this.aiDeviceRuleLayerController.turnActive( activeRuleList )
  }

  updateAIDeviceRuleData = ( drawableRuleList ) => {
    this.aiDeviceRuleLayerController.setDrawableObjectList( drawableRuleList, this.#aiDeviceRuleCanvas.width, this.#aiDeviceRuleCanvas.height )
    // set to aidevice rule draw layer controller
  }

  setRecorderSetableRuleData = ( setableRuleObjectList ) => {
    this.recorderRuleLayerController.setDrawableObjectListBySetableObjectList( setableRuleObjectList )
  }
  
  setRecorderCounterValue = ( setableCounter, counterValue ) => {
    this.recorderRuleLayerController.setCounterValue( setableCounter, counterValue )
  }

  setMetaLayerConfig = ( osdOption = new SetableOsdOption(), engineOption = new SetableEngineOption()) => {
    this.metaLayerController.setConfig( osdOption, engineOption ) 
  }

  setRuleLayerConfig = ( osdOption ) => {
    this.recorderRuleLayerController.setConfig( osdOption )
    this.aiDeviceRuleLayerController.setConfig( osdOption )
  }

  setAiRuleOptions = ( options = { 
    osdOption : new SetableOsdOption(),
    engineOption : new SetableEngineOption()
  }) => {
    this.setMetaLayerConfig( options.osdOption, options.engineOption )
    this.setRuleLayerConfig( options.osdOption )

  }

  clear = () => {
    this.metaLayerController.clearMetaBoxList()
    this.recorderRuleLayerController.clearScreen()
  }

  ready = () => {
    this.recorderRuleLayerController.setControllable( false )
    
    this.metaLayerController.clearMetaBoxList()
    this.recorderRuleLayerController.clear()
    this.aiDeviceRuleLayerController.clear()
  }
}