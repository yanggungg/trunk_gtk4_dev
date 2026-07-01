import { addClass, addClickEvent, getParentDir, hideElem, loadTemplate, removeClass } from "../../../common/CommonFunc.js";
import SetterModule from "../../SetterModule.js";


let templateUrl = `${getParentDir( import.meta.url)}/template/context_menu_template.html`
let moduleTemplate = ''
loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})


const contextMenuTemplate = ( childTemplate ) => {
  let template = ""
  eval( `template = \`${moduleTemplate}\`` )
  return template
}


export default class ContextMenu extends SetterModule{
  selctionList
  closeElem
  pinElem
  movingBarElem 

  pinMode = true

  clickedPoint 
  moving

  setableModel 

  transX
  transY

  setPinMode = ( pinMode ) => {
    this.pinMode = pinMode
    if( this.pinMode ){
      this.addClass("drag")
      addClass( this.pinElem, "active")
      this.addDragEvent()
    }else{
      this.removeClass("drag")
      removeClass( this.pinElem, "active")
      this.removeDragEvent()
    }
  }

  setMovingState = ( isMoving ) => {
    this.moving = isMoving

    if( this.moving ){
      this.addClass( "moving" )
      let movingBarCenterX = this.movingBarElem.offsetWidth / 2, movingBarCenterY = this.movingBarElem.offsetHeight / 2
      this.movingBarElem.style.transform = `translate( ${ this.clickedPoint.x - movingBarCenterX }px, ${ this.clickedPoint.y - movingBarCenterY }px )`
    }
    else{
      this.removeClass( "moving" )
      this.movingBarElem.style.transform = ``
    }
  }

  updatePosition = ( x, y ) => {
    this.transX = x
    this.transY = y
    if( x * y != 0 ){
      this.elem.style.transform = `translate( ${ this.transX }px, ${ this.transY}px )`
    }else{
      this.elem.style.transform = ``
    }
  }

  dragMouseDown = ( evt = new MouseEvent() ) => {
    this.clickedPoint = this.getMousePoint( evt )
    this.setMovingState( true )

    this.updatePosition( 0, 0 )

    evt.stopPropagation()
    evt.preventDefault()
  }

  dragMouseMove = ( evt = new MouseEvent() ) => {
    if( this.moving ){
      let mousePoint = this.getMousePoint( evt )
      const deltaX = mousePoint.x - this.clickedPoint.x
      const deltaY = mousePoint.y - this.clickedPoint.y

      this.updatePosition( this.transX + deltaX, this.transY + deltaY )
      
      evt.stopPropagation()
      evt.preventDefault()
    }
  }

  dragEnd = ( evt ) => {
    this.setMovingState( false )

    this.elem.style.left = `${( this.elem.offsetLeft + this.transX  )}px`
    this.elem.style.top  = `${( this.elem.offsetTop + this.transY  )}px`

    this.updatePosition( 0, 0 )
  }

  addDragEvent = () => {
    this.movingBarElem = this.getElem( ".drag-bar" )
    this.movingBarElem.addEventListener( "mousedown", this.dragMouseDown )
    this.movingBarElem.addEventListener( "mousemove", this.dragMouseMove )
    this.movingBarElem.addEventListener( "mouseup", this.dragEnd )
    this.movingBarElem.addEventListener( "mouseout", this.dragEnd )
  }

  removeDragEvent = () => {
    this.movingBarElem.removeEventListener( "mousedown", this.dragMouseDown )
    this.movingBarElem.removeEventListener( "mousemove", this.dragMouseMove )
    this.movingBarElem.removeEventListener( "mouseup", this.dragEnd )
    this.movingBarElem.removeEventListener( "mouseout", this.dragEnd )
    this.movingBarElem = null
  }

  constructor( elem, childTemplate='<div></div>', setableModel, disablePopup, afterClose ){
    super( elem, contextMenuTemplate( childTemplate ) )

    this.setableModel = setableModel
    
    this.hide()

    this.closeElem = this.getElem( ".close" )
    this.pinElem    = this.getElem( ".pin" )

    
    addClickEvent( this.closeElem, () => {
      this.hide()
      afterClose()
    } )
    
    hideElem( this.pinElem ) // hide pin icon 
    this.setPinMode( this.pinMode ) // set default pinmode

    addClickEvent( this.pinElem, () => {
      this.setPinMode( !this.pinMode )
    })

    if( disablePopup ){
      
      hideElem(this.closeElem) 
      hideElem(this.pinElem  ) 
  
    }else{

      this.elem.classList.add("closable")
      this.elem.classList.add("popup")

    }

    this.addClick( ( mouseEvt ) => {
      mouseEvt.stopPropagation()
    })

    this.addRightClick( ( mouseEvt ) => {
      mouseEvt.preventDefault()
      mouseEvt.stopPropagation()
    })
  }
  
  
}