import Point from '../../../../../drawable/Point.js'
import { AI_EVENT_TIMEOUT_MS } from '../../../../../values/ai_event_value.js'
import { EVENT_ACTION_RULE_COLOR } from '../../../../../values/rule_color.js'

// Rule Controller
export default class AIDeviceRuleLayerController{

  //private values 
  #isDebugMode = false
  #controllable = false
  
  //public value
  canvas = null
  width = 640
  height = 480
  
  context = null
  ruleObjectList = []
  
  #eventActionRuleStyle = {
    color : EVENT_ACTION_RULE_COLOR, 
    font : {
      size : '15pt',
      weight : 'bold',
      borderColor : 'white'
    }
  }
  
  #activeTime = AI_EVENT_TIMEOUT_MS // ms 

  alpha = 1

  drawOption = {
    showRule : true,
    showTitle : true
  }

  //private function

  #clear = () => {
    this.context.clearRect(0, 0, this.canvas.width, this.canvas.height)
  }

  #redraw = () => {
    this.#clear()
    this.ruleObjectList.forEach( ( object ) => {
      object.show = this.drawOption.showRule 
      object.draw( this.context )
    })
  }

  constructor( option ){
    
    if( !( option && option.canvas && option.canvas instanceof HTMLCanvasElement ) ){
      throw new Error("Invalid canvas")
    }

    Object.keys( option ).forEach( ( key ) => {
      if( option[key] ) this[key] = option[key]
    })

    this.width = this.canvas.width
    this.height = this.canvas.height 
    this.context = this.canvas.getContext("2d");

    this.context.globalAlpha = this.alpha

    this.setControllable( false )
    
  }
  
  //public
  
  onRuleObjectChangedCallback = () => {}
  
  clearRuleObjectList = ()=> {
    this.ruleObjectList = []
    this.#redraw()
  }

  addRuleObject = ( ruleObject ) => {
    this.ruleObjectList.push( ruleObject )
    this.#redraw()
  }

  draw = () => {
    this.#redraw()
  }

  setControllable = ( controllable ) => { 
    this.#controllable = controllable
    
    this.ruleObjectList.forEach( ( ruleObject ) => {
      ruleObject.setControllable( this.#controllable )
    })
  }

  turnActive = ( activeRuleList = [] ) => {
    activeRuleList.forEach( ( activeDrawable ) => { 
      activeDrawable.activeTimeout( this.#eventActionRuleStyle, this.#activeTime, () => {
        this.#redraw()
      })
    } )

    this.#redraw()
  }

  setDrawableObjectList = ( drawableObjectList ) => {
    this.ruleObjectList = drawableObjectList
    this.#redraw()
  }

  updateCanvas = ( canvas ) => {
    if( !( canvas && canvas instanceof HTMLCanvasElement ) ){
      throw new Error("Invalid canvas")
    }

    this.canvas = canvas
    this.width = this.canvas.width
    this.height = this.canvas.height
    this.context = this.canvas.getContext("2d");

    this.context.globalAlpha = this.alpha
    this.context.lineJoin = 'miter'

    this.#redraw()
  }

  clear = () => {
    this.ruleObjectList = []
    this.#redraw()
  }
  
  setConfig = ( osdOption = new SetableOsdOption() ) => {
    this.drawOption.showRule = osdOption.showRuleInfo

    this.#redraw()
  }
  
}
