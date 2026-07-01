import { addClass, addClickEvent, addMouseLeaveEvent, addMouseOverEvent, appendElem, calcTextWidthPx, createElem, defaultElem, getElem, getElemAll, getFont, getParentDir, hideElem, loadTemplate, removeClass, removeClickEvent, removeElem, showElem } from "../../../common/CommonFunc.js";
import SetterModule from "../../SetterModule.js";

export default class SidePannel extends SetterModule{

  static template = ( childTemplate ) => {
    return `
    <side_pannel>
    ${childTemplate}
    </side_pannel>  
    `
  }

  active
  disable
  pannelName 

  activeChangeCallback
  disabledChangeCallback

  constructor( elem, childTemplate='<div></div>', pannelName, activeChangeCallback, disabledChangeCallback ){
    super( elem, SidePannel.template( childTemplate ) )
    this.pannelName = pannelName
    this.setActive( false )
    
    this.activeChangeCallback =  activeChangeCallback
    this.disabledChangeCallback =  disabledChangeCallback

  }

  handleClick = ( e ) => {
    this.activePannel()

    e.stopPropagation()
  }

  setDisabled = ( disabled ) => {
    this.disable = disabled
    // something disalbed condition
    this.disabledChangeCallback?.call(null, disabled )
  }
  
  setActive = ( active ) => {
    this.active = active 
    this.activeChangeCallback?.call( null, active )
  }

}

export class SidePannelList extends SetterModule{

  static querySelector="side_pannel_list"
  static template = () => {
    return `
    <side_pannel_content_list></side_pannel_content_list>
    <side_pannel_handle_list></side_pannel_handle_list>
    `
  }
  
  isPannelShow = false

  sidePannelInfoList = [ { pannel : new SidePannel(), handle : defaultElem() }]
  pannelHandleListElem
  pannelContentElem

  maxHandleWidth = 0

  constructor( elem = createElem(`<${SidePannelList.querySelector}/>`)[0], sidePannelList ){
    super( elem, SidePannelList.template() )

    this.sidePannelInfoList = []
    this.pannelHandleListElem = this.getElem( "side_pannel_handle_list")
    this.pannelContentElem = this.getElem( "side_pannel_content_list" )

    sidePannelList.forEach( ( sidePannel ) => {
      this.appendSidePannel( sidePannel )
    })

    this.sidePannelInfoList.forEach( ( info ) => {
      info.handle.style.width = this.maxHandleWidth + 'px'
    })

    addMouseOverEvent( this.pannelHandleListElem, () => {
      if( !this.isPannelShow ){
        this.showHandle()
      }
    })

    addMouseLeaveEvent( this.pannelHandleListElem, () => {
      if( !this.isPannelShow ){
        this.hideSidePannel()
      }
    })

    this.hideSidePannel()

    
    this.addClick( ( evt ) => {
      evt.stopPropagation()
    })

  }

  
  showSidePannel = () => {
    let right = this.elem.offsetWidth
    this.elem.style.right = -right+"px"
  }
  showHandle = () => {
    this.elem.style.right = -this.maxHandleWidth+"px"

    this.sidePannelInfoList.forEach( ( info ) => {
      hideElem( getElem( info.handle, "arrow" ) )
      showElem( getElem( info.handle, "handle_name" ) )
      info.handle.style.justifyContent = "center"
    })
  }
  hideSidePannel = () => {
    this.elem.style.right = -15+"px"

    this.sidePannelInfoList.forEach( ( info ) => {
      showElem( getElem( info.handle, "arrow" ) )
      hideElem( getElem( info.handle, "handle_name" ) )
      info.handle.style.justifyContent = "right"
    })
  }

  handleClick = ( e ) => {
    let target = e.target
    if( e.target.localName == 'handle_name' ){
      target = e.target.parentElement
    }
    let targetPannelInfo = this.sidePannelInfoList.find( ( info ) => { return info.handle == target } )
    this.setActive( targetPannelInfo.pannel )

    e.stopPropagation()
    
  }

  setActive = ( targetPannel ) => {
    let targetPannelInfo = this.sidePannelInfoList.find( ( info ) => { return info.pannel == targetPannel })
    let nowActivePannelInfo  = this.sidePannelInfoList.find( ( info ) => { return info.pannel.active })

    if( targetPannelInfo.pannel.disable ) return

    
    if( !nowActivePannelInfo ){
      this.showHandle()
      targetPannelInfo.pannel.setActive( true )
      this.isPannelShow = true
      this.showSidePannel()
    }else{
      nowActivePannelInfo.pannel.setActive( false )
      if( nowActivePannelInfo == targetPannelInfo ){
        this.isPannelShow = false
        this.hideSidePannel()
      }else{
        targetPannelInfo.pannel.setActive( true )
      }
    }
    
    this.sidePannelInfoList.forEach( ( info ) => {
      if( info.pannel.active ){
        info.pannel.show()
        addClass( info.handle, "active" )
      }else{
        info.pannel.hide()
        removeClass( info.handle, "active" )
      }
    })
  }

  deactiveAll = () => {
    this.hideSidePannel()
    this.isPannelShow = false 
    this.sidePannelInfoList.forEach( ( info ) => {
      info.pannel.setActive( false )
      info.pannel.hide()
      removeClass( info.handle, "active" )
    })
  }
  
  appendSidePannel = ( sidePannel ) => {   
    let sidePannelInfo  = {
      handle : createElem( `<pannel_handle><handle_name>${sidePannel.pannelName}</handle_name><arrow>▶</arrow></pannel_handle>`)[0],
      pannel : sidePannel
    } 

    this.sidePannelInfoList.push( sidePannelInfo )
    
    addClickEvent( sidePannelInfo.handle, this.handleClick )
    appendElem( this.pannelHandleListElem, sidePannelInfo.handle )
    appendElem( this.pannelContentElem, sidePannelInfo.pannel )
    sidePannelInfo.pannel.hide()

    // DOM getComputedStyle or style offset,client,box attribute not calculated until show( Not display none ) in chrome(?)
    // So calculate by calcTextWidthPx 
    if( this.maxHandleWidth < calcTextWidthPx( sidePannel.pannelName+"▶", getFont( sidePannelInfo.handle ) ) ) {
      this.maxHandleWidth = calcTextWidthPx( sidePannel.pannelName+"▶", getFont( sidePannelInfo.handle ) )
    }
  }

  removeSidePannel = ( sidePannel ) => {
    let index = this.sidePannelInfoList.findIndex( ( info ) => { return info.pannel == sidePannel })
    if( index > -1 ){
      let pannelInfo = this.sidePannelInfoList.splice( index , 1 )
      removeElem( pannelInfo.handle )
      pannelInfo.pannel.remove()
    }

  }

  disablePannel = ( sidePannel ) => {
    let info = this.sidePannelInfoList.find( ( info ) => { return info.pannel == sidePannel })
    info.pannel.setDisabled( true )
    removeClass( info.handle, "active" )
    addClass( info.handle, "disabled" )
    info.pannel.hide()
    hideElem( info.handle )
    removeClickEvent( info.handle, this.handleClick )

    if( !this.sidePannelInfoList.find( ( pannelInfo ) => { return !pannelInfo.pannel.disable } ) ){
      this.hide()
      
    }
  }
  
  enablePannel = ( sidePannel ) => {
    let info = this.sidePannelInfoList.find( ( info ) => { return info.pannel == sidePannel })
    info.pannel.setDisabled( false )
    removeClass( info.handle, "disabled" )
    addClickEvent( info.handle, this.handleClick )
    showElem( info.handle )

    this.show()
  }


}
