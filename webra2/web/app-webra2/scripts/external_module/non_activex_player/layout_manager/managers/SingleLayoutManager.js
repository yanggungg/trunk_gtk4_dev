import { appendElem, createElem } from "../../../common/CommonFunc.js"

export default class 
SingleLayoutManager{
  #videoLayoutElem
  #borderStyle = {
    "border-color" : "white",
    "border-width" : "1px"
  }

  isMultipleLayout = false

  constructor( videoLayoutElemParam ){
    this.#videoLayoutElem = videoLayoutElemParam;
  }

  setLayoutElem = ( videoLayoutElemParam ) => {
    this.#videoLayoutElem = videoLayoutElemParam
  }

  setLayoutParam = ( layoutParams ) => {
  }

  findHeadActiveChannelIdx = ( activeChannelList = [] ) => {
    return -1
  }
  
  clear = () => {
    this.#videoLayoutElem.querySelector(".video-holder")?.remove()
  }

  makeLayout = ( holderList ) => {
    // Generate manager.layoutRows x manager.layoutCols table
    this.clear();
    
    let ch = 0 ;
    let holderElem  = holderList[ch] ? holderList[ch].holderElem : this.getDummyElem() ;
    holderElem.style.width  = `100%`
    holderElem.style.height = `100%`
    this.#videoLayoutElem.appendChild( holderElem ); // appendChild move childNode ( not clone )

  }

  setBorderStyle = ( borderStyleParam, holderList ) => {

    let Option = {
      "border-color" : "white",
      "border-width" : "1px"
    }

    Object.assign( Option, borderStyleParam );

    this.#borderStyle = Option;
  }

  holderDbClicked = ( dbClickedHolder ) => {

  }

  holderClicked = ( clickedHolder ) => {

  }

  refresh = ( holderList ) => {

    this.setBorderStyle( this.#borderStyle, holderList );

  }

  deactiveHolder = ( holder ) => {
    
  }

  setActiveHolder = ( holderList, activeHolderIdx ) => {
  
  }
}