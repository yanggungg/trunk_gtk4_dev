import { addClass, addClickEvent, addMouseLeaveEvent, addMouseOverEvent, appendElem, createElem, getElem, getLongestTextSize, getParentDir, hideElem, loadTemplate, removeClass, showElem, toggleElem } from "../../../common/CommonFunc.js";
import { lang } from "../../../language/Language.js";
import SetableRule from "../../../model/setable_object/rule/SetableRule.js";
import rule_draw_mode from "../../../values/rule_draw_mode.js";
import rule_type from "../../../values/rule_type.js";
import { Active, Color, Type, RuleAddList } from "../AiRuleSetterItem.js";
import SidePannel from "./SidePannel.js";

let templateUrl = `${getParentDir( import.meta.url)}/template/rule_engine_option_template.html`
let moduleTemplate = ''
loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})

const optionPannelTemplate = (  ) => {
  let template = ""
  eval( `template = \`${moduleTemplate}\`` )
  return template
}

export default class RuleEngineOptionPannel extends SidePannel{
  longestTypeNameSize = 0

  ruleAddList

  ruleList = []
  selectedRule
  ruleEngineMessageElem  
  ruleListElem
  addBtn
  editBtn
  deleteBtn
  allDeleteBtn
  addSubmenuElem 

  addCallback
  editCallback
  deleteCallback
  selectCallback


  constructor( 
    elem, 
    activeCallback, 
    disabledChangeCallback,
    addCallback =  ( addedRuleType ) => {},
    editCallback =  ( editSetableRule ) => {},
    deleteCallback =  ( deletedSetableRule ) => {},
    deleteAllCallback =  ( ) => {},
    selectCallback =  ( selectedSetableRule, isSelected ) => {}
  ){
    super( elem, optionPannelTemplate( ), lang( "RULE ENGINE" ), activeCallback, disabledChangeCallback )
    
    this.ruleEngineMessageElem = this.getElem( "rule_engine_message" )
    this.ruleListElem    = this.getElem( "rule_list" )
    this.addBtn          = this.getElem( "button.add" )
    this.editBtn         = this.getElem( "button.edit" )
    this.deleteBtn       = this.getElem( "button.delete" )
    this.allDeleteBtn    = this.getElem( "button.all_delete" )

    this.addSubmenuElem = this.getElem(".submenu")
    hideElem( this.addSubmenuElem ) 

    this.addCallback = addCallback
    this.editCallback = editCallback
    this.deleteCallback = deleteCallback
    this.selectCallback = selectCallback
    
    const typeNameList = []
    Object.keys( rule_type ).forEach( ( key ) => { typeNameList.push( rule_type[key].typeName )} )
    this.longestTypeNameSize = getLongestTextSize( typeNameList, document.body )

    addClickEvent( this.addBtn, ( e ) => {
      toggleElem(this.addSubmenuElem)
    })
    addClickEvent( this.editBtn, ( e ) => {
      const selected = this.ruleList.find( ( ruleInfo ) => { return ruleInfo.selected })

      if( selected ){
        this.editCallback( selected.setableRule )
      }
    })
    addClickEvent( this.deleteBtn, ( e ) => {
      const selected = this.ruleList.find( ( ruleInfo ) => { return ruleInfo.selected })
      
      if( selected ){
        this.deleteCallback( selected.setableRule )
      }
    })
    addClickEvent( this.allDeleteBtn, ( e ) => {
      this.clear()
      deleteAllCallback()
    })

    this.checkAndShowMessage()
    this.selectCheck()
    
  }
  

  setDisableByRuleDrawMode = ( ruleDrawMode ) => {
    switch( ruleDrawMode ){
      case rule_draw_mode.AI_DEVICE :
        this.checkElemObjeckTrack.disabled = true
        this.checkElemObjectId.disabled = true
        break
      case rule_draw_mode.RECORDER :
        this.checkElemObjeckTrack.disabled  = false
        this.checkElemObjectId.disabled     = false
        break
      case rule_draw_mode.CAMERA :
        // todo : somthing hide attribute 
        this.checkElemObjeckTrack.disabled  = false
        this.checkElemObjectId.disabled     = false
        break
    } 
    
  }

  clear = ( ) => {
    this.ruleListElem.innerHTML = ""
    this.ruleList = []
  }

  selectCheck = () => {

    let selected = this.ruleList.find( ( ruleInfo ) => {  return  ruleInfo.selected })
    
    this.editBtn.disabled = selected ? false : true 
    this.deleteBtn.disabled = selected ? false : true
    
  }

  checkAndShowMessage = () => {
    if( this.ruleList.length > 0 ){
      hideElem( this.ruleEngineMessageElem )
      showElem( this.ruleListElem )
    }else{
      showElem( this.ruleEngineMessageElem )
      hideElem( this.ruleListElem )
    }
  }

  updateRuleList = ( 
    nowRuleInfo = {
      nowRuleList  : [],
      zoneLimit    : 0,
      counterLimit : 0
    } ) => {
    if( this.disable || !this.active ) return 
    
    this.clear()

    nowRuleInfo.nowRuleList.forEach( ( setableRule ) => {
      this.addRuleInfo( {
        elem : this.getRuleItemElem( setableRule ),
        setableRule : setableRule,
        selected : false
      } )
    })

    this.ruleAddList?.remove()
    this.ruleAddList = new RuleAddList( createElem( `<${RuleAddList.querySelector}/>`)[0], "", nowRuleInfo, ( ruleType ) => {
      let selectedRuleInfo = this.ruleList.find( ( ruleInfo ) => {  return  ruleInfo.selected })
      if( selectedRuleInfo ) { 
        this.unselectRuleInfo( selectedRuleInfo )
      }

      hideElem( this.addSubmenuElem )
      this.addCallback( ruleType )
      
    }  )
    appendElem( this.addSubmenuElem, this.ruleAddList )

    this.checkAndShowMessage() 
    this.selectCheck()
  }

  selectRuleInfo = ( ruleInfo ) => {
    ruleInfo.selected = true
    addClass( ruleInfo.elem , "item_selected" ) 
    this.selectCallback( ruleInfo.setableRule, true )
  }

  unselectRuleInfo = ( ruleInfo ) => {
    removeClass( ruleInfo.elem, "item_selected" )
    ruleInfo.selected = false
    this.selectCallback( ruleInfo.setableRule, false )
  }

  addRuleInfo = ( addedRuleInfo ) => {
    this.ruleList.push( addedRuleInfo )

    appendElem( this.ruleListElem, addedRuleInfo.elem )
      
    addClickEvent( addedRuleInfo.elem, () => {
      let selectedRuleInfo = this.ruleList.find( ( ruleInfo ) => {  return  ruleInfo.selected })
      if( selectedRuleInfo ) { 
        this.unselectRuleInfo( selectedRuleInfo )
      }
      
      if( selectedRuleInfo != addedRuleInfo ){
        this.selectRuleInfo( addedRuleInfo )
      }

      this.selectCheck()
    })

    addMouseOverEvent( addedRuleInfo.elem, () => {
      if( !addedRuleInfo.selected ){
        this.selectCallback( addedRuleInfo.setableRule, true )
      }
    })

    addMouseLeaveEvent( addedRuleInfo.elem, () => {
      if( !addedRuleInfo.selected ){
        this.selectCallback( addedRuleInfo.setableRule, false )
      }
    })
  }

  selectSetableRule = ( setableRule ) => {
    if( this.disable || !this.active ) return 

    let selectedRuleInfo = this.ruleList.find( ( ruleInfo ) => {  return  ruleInfo.selected })
    if( selectedRuleInfo ) { 
      this.unselectRuleInfo( selectedRuleInfo )
    }
    
    if( setableRule != null ){
      let addedRuleInfo = this.ruleList.find( ( ruleInfo ) => { return ruleInfo.setableRule == setableRule })
      if( selectedRuleInfo != addedRuleInfo ){
        this.selectRuleInfo( addedRuleInfo )
      }
    }

    this.selectCheck()
  }

  getRuleItemElem = ( setableRule = new SetableRule() ) => {
    const ruleLineElem = createElem( `
        <rule_item class="plat_shadow">
          <${Type.querySelector} class="type"></${Type.querySelector}>
          <${Color.querySelector} class="color"></${Color.querySelector}>
          <span class="name">${setableRule.name}</span>
          <${Active.querySelector} class="active"></${Active.querySelector}>
        </rule_item>
      `)[0]
      
      
      const type = new Type( getElem( ruleLineElem, Type.querySelector ), null, setableRule.ruleType )

      type.elem.style.width = this.longestTypeNameSize + 'px'

      const color = new Color( getElem( ruleLineElem, Color.querySelector ), null, setableRule.displayColor, ( color ) => {
        setableRule.displayColor = color
        setableRule.update()
      } )
      const active = new Active( getElem( ruleLineElem, Active.querySelector ), null, setableRule.active, ( activation ) => {
        setableRule.active = activation
        setableRule.update()
      } )

    return ruleLineElem
  }

  setDisableByRuleDrawMode = ( ruleDrawMode ) => {
    
  }


  static querySelector = `rule_engine_option`
  
  
}