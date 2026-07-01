import { appendElem, createElem } from "../../../common/CommonFunc.js"

export default class 
TableLayoutManager{
  #videoLayoutElem
  #tableRowClassName = "player-layout-row"
  #layoutCols = 1
  #layoutRows = 1 
  #borderStyle = {
    "border-color" : "white",
    "border-width" : "1px"
  }

  #lastMultipleLayoutCols
  #lastMultipleLayoutRows

  isMultipleLayout = true

  constructor( videoLayoutElemParam ){
    this.#videoLayoutElem = videoLayoutElemParam;
  }

  setLayoutElem = ( videoLayoutElemParam ) => {
    this.#videoLayoutElem = videoLayoutElemParam
  }

  setLayoutParam = ( layoutParams ) => {
    this.#layoutCols = layoutParams.layoutCols;
    this.#layoutRows = layoutParams.layoutRows;
  }

  findHeadActiveChannelIdx = ( activeChannelList = [] ) => {
    const firstInactiveChannelIdx = activeChannelList.findIndex( ( activeValue ) => { return activeValue == 0 })

    if( firstInactiveChannelIdx == -1 ){
      return -1
    }else{
      for( let i = 0; i < activeChannelList.length; i++ ){
        const checkActiveIndex = ( firstInactiveChannelIdx + i ) % activeChannelList.length
        if( activeChannelList[ checkActiveIndex ] == 1 ){
          return checkActiveIndex
        }
      }
      return -1
    }
  }
  
  clear = () => {
    // Remove all rows
    Array.from( this.#videoLayoutElem.querySelectorAll("."+this.#tableRowClassName) ).forEach( ( rowElem ) => {
      this.#videoLayoutElem.removeChild( rowElem );
    });
  }

  getDummyElem = () => {
    return createElem(`<div class="dummy_holder video-holder"
      style="background-color:black"
    ></div>`)[0]
  }

  makeLayout = ( holderList ) => {
    // Generate manager.layoutRows x manager.layoutCols table
    this.clear();

    this.isMultipleLayout = ( this.#layoutCols * this.#layoutRows != 1 )

    if( this.isMultipleLayout ){
      this.#lastMultipleLayoutCols = this.#layoutCols;
      this.#lastMultipleLayoutRows = this.#layoutRows;
    }

    // Add new rows 
    let rows = "";
    for( let i = 0 ; i < this.#layoutRows; i ++ ){
      rows += "<div class='"+( this.#tableRowClassName )+"' "+"style='height:"+( 100 / this.#layoutRows )+"%'"+"></div>"
    }
    createElem(rows).forEach( ( rowElem ) => {
      appendElem( this.#videoLayoutElem, rowElem )
    })
    // this.#videoLayoutElem.innerHTML = rows;

    // Append holders to each new row
    
    let ch = 0 ;

    Array.from( this.#videoLayoutElem.querySelectorAll("."+this.#tableRowClassName) ).forEach( ( rowElem ) => {
      for( let j = 0 ; j < this.#layoutCols; j ++ ){
        // Sequentially approaching the holder list.
        let holderElem  = holderList[ch] ? holderList[ch].holderElem : this.getDummyElem() ;

        if( !holderElem ) continue;

        holderElem.style.width  = `${( 100/this.#layoutCols )}%`
        holderElem.style.height = `100%`
        rowElem.appendChild( holderElem ); // appendChild move childNode ( not clone )
        ch++;
      }
    });


  }

  setBorderStyle = ( borderStyleParam, holderList ) => {

    let Option = {
      "border-color" : "white",
      "border-width" : "1px",
      "background-color" : "black"
    }

    Object.assign( Option, borderStyleParam );

    if (Number.isInteger(Option["border-width"])) {
      Option["border-width"] = Option["border-width"] + "px"
    }

    this.#borderStyle = Option;

    if( this.#videoLayoutElem != null ){
      // Set background color
      this.#videoLayoutElem.style["background-color"] = Option["background-color"];

      // Set border style
      this.#videoLayoutElem.style.borderTop = `${Option["border-width"]} solid ${Option["border-color"]}`;
      this.#videoLayoutElem.style.borderLeft = `${Option["border-width"]} solid ${Option["border-color"]}`;

      
      for( let holder of holderList ){
        if( holder ){
          // Apply border to the holder element
          holder.holderElem.style.borderRight = `${Option["border-width"]} solid ${Option["border-color"]}`;
          holder.holderElem.style.borderBottom = `${Option["border-width"]} solid ${Option["border-color"]}`;
          
          holder.holderElem.style.boxSizing = 'border-box';
        }
      }
    }

  }

  holderDbClicked = ( dbClickedHolder ) => {

  }

  holderClicked = ( clickedHolder ) => {

  }

  refresh = ( holderList ) => {

    this.setBorderStyle( this.#borderStyle, holderList );

  }

  deactiveHolder = ( holder ) => {
    if( holder.holderElem.classList.contains('active') ){
      holder.holderElem.classList.remove('active')
    }
  }

  setActiveHolder = ( holderList, activeHolderIdx ) => {
  
    holderList.forEach( ( holder, idx ) => {
      if( holder.holderElem.classList.contains('active') ){
        holder.holderElem.classList.remove('active')
      }

      if( idx == activeHolderIdx ){
        holder.holderElem.classList.add('active')
      }
    })
  }
}