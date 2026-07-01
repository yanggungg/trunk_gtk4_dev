// Setter Module scope must has this variable.

import { getElem, getElemAll, defaultElem, hideElem, isShow, showElem, addCss, removeElem, appendElem, addClickEvent, addClass, hasClass, removeClass, deleteChild, deleteChildAll, addMouseOverEvent, addMouseLeaveEvent, addRightClickEvent, getMousePoint, moveChild, getElemCenterPoint, toggleElem, addKeyDownEvent, addEnterKeyEvent, addKeyUpEvent, addFocusOutEvent } from "../common/CommonFunc.js"

// let templateUrl = `${getParentDir( import.meta.url)}/template/xxx.html`
// let moduleTemplate = ''
// loadTemplate( templateUrl, ( loadedTemplate ) => {
  //   moduleTemplate = loadedTemplate
  // })
  
// Setter module parent class
export default class SetterModule{
  elem 
  template = ""

  constructor( elem = defaultElem(), childTemplate = "<div></div>" ){
    if( new.target === SetterModule ){
      throw new Error(" SetterModule didnt create ")
    }

    if( elem == null || !( elem instanceof Node ) ){
      throw new Error( " SetterModule elem is null or Not Node! ")
    }
    this.elem = elem
    this.template += childTemplate
    this.elem.innerHTML = this.template


    // Prevent submit occur
    this.getElemAll( "input[type='text'],input[type='number']" ).forEach( ( inputElem ) => {
      addEnterKeyEvent( inputElem, ( evt = new KeyboardEvent() ) => {
        evt.preventDefault()
        inputElem.blur()
      })
    })

    // Restrict number range
    this.getElemAll( "input[type='number']" ).forEach( ( numberInputElem ) => {
      addKeyUpEvent( numberInputElem, ( evt = new KeyboardEvent() )=>{
        if( parseInt( numberInputElem.value ) > parseInt( numberInputElem.max ) ){
          numberInputElem.value = numberInputElem.max
        }
      })
      addFocusOutEvent( numberInputElem, ( evt = new KeyboardEvent() )=>{
        if( numberInputElem.value == "" ){
          numberInputElem.value = 0
        }
        if( parseInt( numberInputElem.value ) < parseInt( numberInputElem.min ) ) {
          numberInputElem.value = numberInputElem.min
        }
        if( parseInt( numberInputElem.value ) > parseInt( numberInputElem.max ) ){
          numberInputElem.value = numberInputElem.max
        }
      })
    })
  }

  init = () => {
  }

  beforeApplyTemplate = ( template ) => {
    return template
  }

  afterApplyTemplate = ( template ) => {
    
  }

  getElem = ( querySelector ) => {
    return getElem( this.elem, querySelector )
  }

  getElemAll = ( querySelector ) => {
    return getElemAll( this.elem, querySelector )
  }

  isShow = ( ) => {
    return isShow( this.elem )
  } 

  show = ( ) => {
    showElem( this.elem )
  }

  hide = () => {
    hideElem( this.elem )
  }

  remove = () => {
    removeElem( this.elem )
  }
  
  toggle = () => {
    toggleElem( this.elem )
  }

  append = ( elemStringOrChild ) => {
    return appendElem( this.elem, elemStringOrChild )
  }

  addCss = ( url ) => {
    addCss( this.elem, url )
  }

  getMousePoint = ( mouseEvt = new MouseEvent() ) => {
    return getMousePoint( this.elem, mouseEvt )
  }

  moveElem = ( elem, point ) => {
    moveChild( this.elem, elem, point )
  }

  addClick = ( listener ) => {
    addClickEvent( this.elem, listener )
  }

  addRightClick = ( listener ) => {
    addRightClickEvent( this.elem, listener )
  }

  addMouseOver = ( listener ) => {
    addMouseOverEvent( this.elem, listener )
  }

  addMouseLeave = ( listener ) => {
    addMouseLeaveEvent( this.elem, listener )
  }

  hasClass    = ( className ) => {   hasClass( this.elem, className ) }
  addClass    = ( className ) => {   addClass( this.elem, className ) }
  removeClass = ( className ) => {   removeClass( this.elem, className ) }
  

  deleteChild    = ( child ) => {
    deleteChild( this.elem, child )
  }

  deleteChildAll = ( ) => {
    deleteChildAll( this.elem )
  }

  getCenterPoint = ( ) => {
    return getElemCenterPoint( this.elem ) 
  }


  static querySelector = ""
}
