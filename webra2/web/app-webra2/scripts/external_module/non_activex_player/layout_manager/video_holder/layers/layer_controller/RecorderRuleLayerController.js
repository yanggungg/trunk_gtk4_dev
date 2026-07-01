import { getMousePoint } from '../../../../../common/CommonFunc.js'
import DrawableObject from '../../../../../drawable/DrawableObject.js'
import Point from '../../../../../drawable/Point.js'
import SetableOsdOption from '../../../../../model/setable_object/option/SetableOsdOption.js'
import SetableRule from '../../../../../model/setable_object/rule/SetableRule.js'
import { AI_EVENT_TIMEOUT_MS } from '../../../../../values/ai_event_value.js'
import { EVENT_ACTION_RULE_COLOR, INACTIVE_RULE_COLOR } from '../../../../../values/rule_color.js'
import MessageListener from '../../../../common/MessageListener.js'
import debug from '../../../../../values/debug.js'

const MOUSE_BUTTON = {
  LEFT : 0,
  RIGHT :2
}

// Rule Controller
export default class RecorderRuleLayerController{
  'use strict'

  //private values 
  #isDebugMode = false
  #controllable = true
  #clickedButton = null
  
  #contextMenuEventMessageListener = new MessageListener()
  #selectEndEventMessageListener = new MessageListener()

  #eventActionRuleStyle = {
    color : EVENT_ACTION_RULE_COLOR, 
    font : {
      size : '2vh',
      weight : 'bold',
      borderColor : 'white'
    }
  }

  #inactiveRuleStyle = {
    color : INACTIVE_RULE_COLOR, 
    font : {
      size : '2vh',
      weight : 'bold',
      borderColor : ''
    }
  }
  #activeTime = AI_EVENT_TIMEOUT_MS // ms 
  
  //public value
  canvas = null
  width = 640
  height = 480
  
  context = null
  ruleObjectList = []

  alpha = 0.7

  drawOption = {
    showRule : true,
    showTitle : true
  }


  //private function
  #debugLog = (paramMsg) => {
    if(console && console.log && this.#isDebugMode) {
      console.log(paramMsg);
    }
  }

  #clear = () => {
    this.context.clearRect(0, 0, this.canvas.width, this.canvas.height)
  }

  #redraw = () => {
    this.#clear()
    if( this.width == 0 || this.height == 0 ){
      // for prevent destory object box coordinations
      return 
    }

    for( const object of this.ruleObjectList ){
      object.show = this.drawOption.showRule   
      object.draw( this.context )
    }
  }

  #getMousePoint = ( nodeEvent ) => {
    /* Get mouse/touch coord on Canvas Elem */
    return getMousePoint( this.canvas, nodeEvent )
  }

  #openContextMenu = ( e = new Event() ) => { 
    // Event occuring step : mouseDown -> if right click -> open context menu
    e.preventDefault() 
    e.stopPropagation()
  }

    
  #mouseDown = ( e ) => {
    /* Restroke area lines and check area select and vertex clicked by left or right button then operating each event. */
    let mousePoint = this.#getMousePoint( e )

    // Get selectable rule 
    let selectableRuleList = this.ruleObjectList.filter( ( ruleObject ) => { 
      return ruleObject.isClicked( mousePoint, this.context )
    })

    
    if( selectableRuleList.length > 0 ){
      let minimum = Math.max( this.width, this.height ) 

      // Decide selected rule object in selectable rule object list 
      for( const ruleObject of selectableRuleList ){
        const distance = ruleObject.getMinimumDistance( mousePoint, this.context )
        if( distance < minimum ){
          minimum = distance
          this.selectedRuleObject = ruleObject
        }
      }

      if( this.selectedRuleObject == null ){
        console.log( selectableRuleList )
        throw new Error( " no selectable rule list ")
      }

      this.#clickedButton = e.button
      this.selectedRuleObject.highlight = true
      
      switch( this.#clickedButton ){
        case MOUSE_BUTTON.LEFT :
          this.selectedRuleObject.leftClick( mousePoint )
          this.selectedRuleObject.startSelect()
          break
        case MOUSE_BUTTON.RIGHT :
          this.selectedRuleObject.rightClick( mousePoint )
          e.stopPropagation()
          break
      }

    }

    if( e.button == MOUSE_BUTTON.RIGHT ){
      
      this.#contextMenuEventMessageListener.callback( {
        mousePoint               : mousePoint, 
        selectableRuleObjectList : selectableRuleList
       } )

    }

    this.#redraw()

  }

  #mouseMove = ( e ) => {
    let mousePoint      = this.#getMousePoint( e )

    if( this.selectedRuleObject && this.#clickedButton === MOUSE_BUTTON.LEFT ) {
      let boundOver = false
      let box = this.selectedRuleObject.box
      // let deltaX = e.movementX
      //    ,deltaY = e.movementY
      let deltaX = mousePoint.x - this.selectedRuleObject.clickedPoint.x 
         ,deltaY = mousePoint.y - this.selectedRuleObject.clickedPoint.y 

      if(  ( deltaX < 0 && ( box.left + deltaX ) <= 0 )
        || ( deltaX > 0 && ( box.right  + deltaX ) >= this.width ) ) {

        deltaX=0
        boundOver = true

      }
      if(  deltaY <= 0 && ( box.top + deltaY ) <= 0
        || deltaY >  0 && ( box.bottom + deltaY ) >= this.height ) {

        deltaY=0
        boundOver = true

      }
      
      if( this.selectedRuleObject.dragging( mousePoint, deltaX, deltaY ) ){
        this.selectedRuleObject.calcBox()
        this.#redraw()

      }
    } 
  }

  #endSelect = ( additionalCondition ) => {

    if( this.selectedRuleObject ){
      
      this.selectedRuleObject.highlight = false
      let selectEndState = null 

      if( this.#clickedButton === MOUSE_BUTTON.LEFT ){  
        selectEndState = this.selectedRuleObject.endSelect()
        additionalCondition( )
      }

      this.#selectEndEventMessageListener.callback({
        ruleObject     : this.selectedRuleObject,
        canvasWidth    : this.width,
        canvasHeight   : this.height,
        isChanged      : selectEndState?.isChanged
      })

      this.selectedRuleObject.updateRatePoint( this.context )
    }
    
    this.#redraw()
    this.selectedRuleObject = null
    this.#clickedButton = null
  }

  #mouseUp = ( e ) => {
    let mousePoint = this.#getMousePoint( e )
    this.#endSelect( () => {
      return this.selectedRuleObject.dragEnd( mousePoint )
    })
  }

  #mouseOut = ( e ) => {
    // Init area selected state 
    let mousePoint = this.#getMousePoint( e )
    this.#endSelect( () => {
      return this.selectedRuleObject.dragEnd( mousePoint )
    })
  }

  #doubleClick = ( e ) => {
    let mousePoint = this.#getMousePoint( e )

    this.#mouseDown( e )
    this.#endSelect( () => {
      return this.selectedRuleObject.doubleClick( mousePoint, this.context ) 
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

    this.setControllable( option.controllable != undefined ? option.controllable : this.#controllable )
    
  }

  #setableObjectUpdateListener = ( setableObject ) => {
    setableObject.drawableObject.title = setableObject.name
    
    if( !setableObject.active ) {
      setableObject.drawableObject.style.color = INACTIVE_RULE_COLOR 
    }else{
      setableObject.drawableObject.style.color = setableObject.displayColor 
    }

    this.#redraw() 
  }

  #applyObjectControllable = ( isControllable ) => {
    this.ruleObjectList.forEach( ( ruleObject ) => {
      ruleObject.setControllable( isControllable )
    })
  }
  
  //public
  
  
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

    this.#applyObjectControllable( this.#controllable )
    
    if( this.#controllable ){
      this.canvas.addEventListener( 'contextmenu', this.#openContextMenu )
      this.canvas.addEventListener( 'mousedown', this.#mouseDown )
      this.canvas.addEventListener( 'mousemove', this.#mouseMove )
      this.canvas.addEventListener( 'mouseup', this.#mouseUp )
      this.canvas.addEventListener( 'mouseout', this.#mouseOut )
      this.canvas.addEventListener( 'dblclick', this.#doubleClick )

      if( debug.isDebug ){
        this.canvas.addEventListener( 'contextmenu', ()=>{ console.log("contextmenu")})
        this.canvas.addEventListener( 'mousedown'  , ()=>{ console.log("mousedown")})
        // this.canvas.addEventListener( 'mousemove'  , ()=>{ console.log("mousemove")})
        this.canvas.addEventListener( 'mouseup'    , ()=>{ console.log("mouseup")})
        this.canvas.addEventListener( 'mouseout'   , ()=>{ console.log("mouseout")})
        this.canvas.addEventListener( 'dblclick'   , ()=>{ console.log("dblclick")})
      }
    }else{
      this.canvas.removeEventListener( 'contextmenu', this.#openContextMenu )
      this.canvas.removeEventListener( 'mousedown', this.#mouseDown )
      this.canvas.removeEventListener( 'mousemove', this.#mouseMove )
      this.canvas.removeEventListener( 'mouseup', this.#mouseUp )
      this.canvas.removeEventListener( 'mouseout', this.#mouseOut )
      this.canvas.removeEventListener( 'dblclick', this.#doubleClick )
    }

  }

  updateCanvas = ( canvas ) => {
    if( !( canvas && canvas instanceof HTMLCanvasElement ) ){
      throw new Error("Invalid canvas")
    }

    if(   this.width   != canvas.width
       || this.height  != canvas.height ){
         this.ruleObjectList.forEach( ( drawable ) => {
           drawable.updateDrawPointMatric( canvas.getContext('2d') )
         })
    } 

    this.canvas  = canvas 
    this.width   = this.canvas.width
    this.height  = this.canvas.height 
    this.context = this.canvas.getContext("2d");

    this.context.globalAlpha = this.alpha
    this.context.lineJoin = 'round'

    this.#redraw()
  }

  addSetableRuleObject = () => {
    
  }

  clearMouseEventMessageListener = () => {
    this.#contextMenuEventMessageListener.clear()
    this.#selectEndEventMessageListener.clear()
  }

  addContextMenuEventListener = ( callback ) => {
    this.#contextMenuEventMessageListener.addListener( callback )
  }

  addSelectEndEventListener = ( callback ) => {
    this.#selectEndEventMessageListener.addListener( callback )
  }

  setDrawableObjectListBySetableObjectList = ( setableRuleList = [ new SetableRule() ] ) => {
    this.ruleObjectList = []

    setableRuleList.forEach( ( setableObject ) => {
      this.ruleObjectList.push( setableObject.getDrawableObject( this.width, this.height ) )
      
      setableObject.updateListener.addListener( this.#setableObjectUpdateListener )

      if( !setableObject.active ) {
        setableObject.drawableObject.style.color = INACTIVE_RULE_COLOR 
      }else{
        setableObject.drawableObject.style.color = setableObject.displayColor 
      }
    })

    this.#applyObjectControllable( this.#controllable )
    this.#redraw()
  }

  turnActive = ( activeRuleList = [] ) => {
    activeRuleList.forEach( ( setableRule ) => { 
      this.ruleObjectList.find( ( drawable ) => { return drawable == setableRule.drawableObject })
      .activeTimeout( this.#eventActionRuleStyle, this.#activeTime, () => {
        this.#redraw()
      })
    } )

    this.#redraw()
  }

  setObjectMaintainHighlight = ( targetObject ) => {
    // todo : Make condition like maintain object count etc...
    this.ruleObjectList.forEach( ( drawableObject ) => {

      if ( drawableObject == targetObject ) {
        drawableObject.maintainHighlight = true
      }
        
    })
    this.#redraw()
  }

  unsetObjectMaintainHighlight = ( targetObject ) => {
    this.ruleObjectList.forEach( ( drawableObject ) => {

      if ( drawableObject == targetObject ) {
        drawableObject.maintainHighlight = false
      }
        
    })
    this.#redraw()
  }

  setCounterValue = ( setableCounter, value ) => {
    for( const drawableObject of this.ruleObjectList ){
      if( drawableObject == setableCounter.drawableObject ) {
        drawableObject.count = value
        break
      }
    }
    this.#redraw()
  }

  clear = () => {
    this.clearMouseEventMessageListener()
    this.ruleObjectList = []
    this.#redraw()
  }

  clearScreen = () => {
    this.#clear()
  }

  setConfig = ( osdOption = new SetableOsdOption() ) => {
    this.drawOption.showRule = osdOption.showRuleInfo

    this.#redraw()
  }

  getDrawableCenterPoint = ( setableRule ) => {
    return this.ruleObjectList.find( ( drawable ) => { return drawable  == setableRule.drawableObject })?.getCenterPoint()
  }
  
}
