import Point from "../drawable/Point.js"
import SetterModule from "../setter_module/SetterModule.js"

export const loadTemplate = async ( templateUrl, templateLoadDone ) => {
   /** Return Load Template Resource Async Function */
   let response = await fetch( templateUrl, { mode : 'same-origin', headers : { 'Content-Type' : 'text/html' } } )
   templateLoadDone(await response.text())
}

export const getParentDir = ( url ) => {
  const urlToken = url.split("/")
  if( urlToken.length > 3 ) {
    urlToken.splice( urlToken.length - 1, 1 )
  }
  return urlToken.join("/")
}

export const getStyleElem = ( url ) => {
  const css = document.createElement("link")
  css.setAttribute("rel","stylesheet")
  css.setAttribute("href", `${url}`)
  return css
}

export const addCss = ( elem = defaultElem() , url ) => {
  elem.append( getStyleElem(url) )
}

export const getElem = ( parentDom = defaultElem(),  selector ) => {
  return parentDom.querySelector( selector )
}

export const getElemAll = ( parentDom = defaultElem(),  selector ) => {
  return parentDom.querySelectorAll( selector )
}

export const showElem = ( elem = defaultElem() ) => {
  elem.classList.remove( "hide" )
}

export const hideElem = ( elem = defaultElem() ) => {
  elem.classList.add( "hide" )
}

export const toggleElem = ( elem = defaultElem() ) => {
  isShow( elem ) ? hideElem( elem ) : showElem( elem )
}

export const removeElem = ( elem = defaultElem() ) => {
  elem.remove()
}

export const createElem = ( elemString ) => {
  const tmp = document.createElement('div')
  tmp.innerHTML = elemString
  return [...tmp.querySelectorAll("*")]
}

const ADD_TYPE = { APPEND : 0, PREPEND : 1 }
const addElem = (  parent =  defaultElem() , elemStringOrChild , type = ADD_TYPE.APPEND ) => {
  let addMethod = null

  switch( type ){
    case ADD_TYPE.APPEND :
      addMethod = "appendChild"
      break
    case ADD_TYPE.PREPEND :
      addMethod = "prepend"
      break

  }
  
  const addedElemArray = []
  if( typeof( elemStringOrChild ) === 'string' ){
    createElem( elemStringOrChild ).forEach( 
      ( elem ) => { addedElemArray.push( parent[addMethod]( elem ) ) }
    )
    
  }else if( elemStringOrChild instanceof SetterModule ){
    addedElemArray.push( parent[addMethod]( elemStringOrChild.elem ) )
  }else if( elemStringOrChild instanceof Node ){
    addedElemArray.push( parent[addMethod]( elemStringOrChild ) )
  }

  return addedElemArray
}

export const appendElem = ( parent =  defaultElem() , elemStringOrChild ) => {
  return addElem( parent, elemStringOrChild, ADD_TYPE.APPEND )
}

export const prependElem = ( parent =  defaultElem() , elemStringOrChild ) => {
  return addElem( parent, elemStringOrChild, ADD_TYPE.PREPEND )
}

export const isShow = ( elem = defaultElem() ) => {
  return !hasClass( elem, "hide" )
}

export const selectElem = ( elem = defaultElem() ) => {
  elem.classList.add( "selected" )
}

export const deselectElem = ( elem = defaultElem() ) => {
  elem.classList.remove( "selected" )
}

export const isSelected = ( elem = defaultElem() ) => {
  return !hasClass( elem, "selected" )
}

export const disabledElem = ( elem = defaultElem( ), isDisabled ) => {
  elem.disabled = isDisabled 
}

export const convertToHexRgb = ( rgb ) => {
  if( /#[0-9A-Fa-f]{6}/.test( rgb ) ){ return rgb } 
  
  let parts = rgb.match(/^rgb\((\d+),\s*(\d+),\s*(\d+)\)$/)

  parts.splice( 0 , 1 )

  for (let i = 0; i < 3; i++) {
      parts[i] = parseInt(parts[i]).toString(16);
      if (parts[i].length == 1) parts[i] = '0' + parts[i];
  } 

  return '#'+parts.join('').toUpperCase()
}

export const isSameBackgroundColor = ( elem = defaultElem(), shopHexString ) => {
  return convertToHexRgb( elem.style.backgroundColor )== shopHexString.toUpperCase()
}

export const deleteChild = ( parent = defaultElem(), child = defaultElem() ) => {
  let deleted = null 
  if( child instanceof SetterModule ){
    deleted = parent.removeChild( child.elem )
  }else if( child instanceof Node ){
    deleted = parent.removeChild( child )
  }else{
    throw new Error( "child not elem or SetterModule")
  }

  return  deleted != null 
}

export const deleteChildAll = ( parent = defaultElem() ) => {
  parent.innerHTML = ""
}

export const moveChild = ( parent = defaultElem(), childElem = defaultElem(), point ) => {
  // parent must relative
  if( !['absolute'].includes( getComputedStyle(childElem).position ) ){
    childElem.style.position = 'absolute'
  }
  childElem.style.left = point.x + 'px'
  childElem.style.top = point.y + 'px'
}

export const getMousePoint = ( elem = defaultElem(), mouseEvent = new MouseEvent() ) => {
  const rect = elem.getBoundingClientRect()
  return new Point(
    mouseEvent.clientX - rect.left,
    mouseEvent.clientY - rect.top
  )
}

export const addClickEvent = ( elem = defaultElem(), listener ) => {
  elem.addEventListener( "click" , listener )
}
export const removeClickEvent = ( elem = defaultElem(), listener ) => {
  elem.removeEventListener( "click" , listener )
}

export const addRightClickEvent = ( elem = defaultElem(), listener ) => {
  elem.addEventListener( "contextmenu", listener )
}

export const addMouseOverEvent = ( elem = defaultElem(), listener ) => {
  elem.addEventListener( "mouseover", listener )
}

export const addMouseLeaveEvent = ( elem = defaultElem(), listener ) => {
  elem.addEventListener( "mouseleave", listener )
}

export const addChangeEvent = ( elem = defaultElem(), listener ) => {
  elem.addEventListener( "change", listener )
}

export const addFocusOutEvent = ( elem = defaultElem(), listener ) => {
  elem.addEventListener( "focusout", listener )
}

export const addKeyDownEvent = ( elem = defaultElem(), listener ) => {
  elem.addEventListener( "keydown", listener )
}
export const addKeyUpEvent = ( elem = defaultElem(), listener ) => {
  elem.addEventListener( "keyup", listener )
}

export const addEnterKeyEvent = ( elem = defaultElem(), listener ) => {
  addKeyDownEvent( elem, ( evt = new KeyboardEvent() ) => {
    if( evt.key == "Enter" ){
      listener( evt )
    }
  })
}

export const hasClass = ( elem = defaultElem(), className ) => {
  return elem.classList.contains( className )
}

export const addClass = ( elem = defaultElem(), className ) => {
  if( !hasClass( elem, className ) ) elem.classList.add( className )
}

export const removeClass = ( elem = defaultElem(), className ) => {
  if( hasClass( elem, className ) ) elem.classList.remove( className )
}

export const setParentPopupable = ( elem = defaultElem() ) => {
  if( elem == null || elem.parentElement == null  ) return;
  // make if parent position 'static' then relative
  if( ['static',''].includes( elem.parentElement.style.position ) ){
    elem.parentElement.style.position = 'relative'
  } 

}

// For use IDE auto complete about Node element
export const defaultElem = () => {
  return document.createElement("div")
}

export const getUnique = () => {
  let _s4 = () => {
    return ((1 + Math.random()) * 0x10000 | 0).toString(16).substring(1);
  }
  return _s4() + _s4();
}

export const getFont = ( elem = defaultElem() ) => {
  return getComputedStyle(elem).font
}

const textCalcContext = document.createElement("canvas").getContext('2d')
export const calcTextWidthPx = ( text, font ) => {
  
  textCalcContext.save()
  textCalcContext.font = font
  const metrics = textCalcContext.measureText( text )
  textCalcContext.restore()

  return metrics.width // pixel
}


export const isValueIn = ( object, value ) => {
  if( typeof( object ) == "object" ) {
    for ( let key of Object.keys( object ) ){
      if( object[key] == value ) return true
    }
  }else if( object instanceof Array ){
    return object.includes( value )
  }
  
  return false
}

export const convertToArray = ( arrayType ) => {
  if ( typeof( arrayType ) == 'array' ){
    return arrayType 
  }
  else if ( arrayType["length"] && parseInt( arrayType["length"] ) >= 0 ){
    return Array.from( arrayType )
  }else{
    return null
  }
}

export const getElemCenterPoint = ( elem = defaultElem() ) => {
  return new Point( elem.clientWidth / 2 , elem.clientHeight / 2 )
}


const drillObject = ( obj, uniqueKeyString, serializeObject ) => {  
  if( obj instanceof Object ) {
    if( obj instanceof Array ){
      // For use indexed for loop because can't seperate empty or null(undefined) array element 
      for( let idx = 0 ; idx < obj.length; idx++ ){
        drillObject( obj[ idx ], uniqueKeyString + idx, serializeObject )  
      }
    }else{
      Object.keys( obj ).forEach( ( key ) => {
        drillObject( obj[ key ], uniqueKeyString + ( uniqueKeyString == "" ? "" : "." ) +key, serializeObject )
      })
    }
  }else{
    serializeObject[ uniqueKeyString ] = obj
    return 
  }
}

export const jsonEquals = ( a, b ) => {
  // Make same empty and null element in array attribute
  a = JSON.parse( JSON.stringify( a ) )
  b = JSON.parse( JSON.stringify( b ) )
  const aTarget = {}
  const bTarget = {}
  drillObject( a, "", aTarget )
  drillObject( b, "", bTarget )

  const aKeys = Object.keys( aTarget ), bKeys = Object.keys( bTarget )

  const logList = []

  bKeys.forEach( ( bKey ) => {
    if( aTarget[ bKey ] !== undefined ){
      if( aTarget[ bKey ] != bTarget[ bKey ] ){
        logList.push( `${bKey} is diffrent :: a : ${ aTarget[ bKey ] } and b : ${ bTarget[ bKey ] } `)
      }
    }else{
      logList.push( `${bKey} : ${ bTarget[ bKey ] } is not exist in a `)
    }  
  })

  aKeys.forEach( ( aKey ) => {
    if( bTarget[ aKey ] !== undefined ){
      if( bTarget[ aKey ] != bTarget[ aKey ] ){
        logList.push( `${aKey} is diffrent :: a : ${ aTarget[ aKey ] } and b : ${ bTarget[ aKey ] } `)
      }
    }else{
      logList.push( `${aKey} : ${ aTarget[ aKey ] } is not exist in b `)
    }  
  })
  
  let isChanged = ( logList.length > 0 )

  if( isChanged ){
    // console.log( logList.join( '\n'))
  }

  return isChanged
}

export const jsonHardCopy = ( origJson ) => {
  return JSON.parse( JSON.stringify( origJson ) )
}

export const turnImageGray = ( elem = defaultElem() ) => {
  elem.style.filter = 'grayscale(1)'
}
export const turnOffImageGray = ( elem = defaultElem() ) => {
  elem.style.filter = 'grayscale(0)'
}

export const getLongestTextSize = ( textList = [], textElem = defaultElem() ) => {
  const font = getFont( textElem )
  
  return calcTextWidthPx( 
    textList.sort( ( a, b ) => { return calcTextWidthPx( a, font ) < calcTextWidthPx( b, font ) ? 1 : -1 })[0] 
    , font 
  ) 
}

export const showInstance = ( elem ) => {
  if( elem.instanceTimeoutId ) {
    clearTimeout( elem.instanceTimeoutId )
  }
  showElem( elem )
  elem.instanceTimeoutId = setTimeout( () => {
    elem.instanceTimeoutId = null
    hideElem( elem )
  }, 2000 )
}

String.prototype.format = function() {
  return [...arguments].reduce((pattern,value) => pattern.replace(/%[dsfl]/,value), this);
};