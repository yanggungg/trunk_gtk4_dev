import { addClickEvent, appendElem, createElem, getParentDir, hideElem, loadTemplate, toggleElem } from "../../../common/CommonFunc.js"
import ContextMenu from "./ContextMenu.js"
import SetableZone from "../../../model/setable_object/rule/zone/SetableZone.js"
import { lang } from "../../../language/Language.js"
import { RuleAddList } from "../AiRuleSetterItem.js"

let templateUrl = `${getParentDir( import.meta.url)}/template/select_menu_template.html`
let moduleTemplate = ''
loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})

const selectContextMenuTemplate = ( ) => {
  let template = ""
  eval( `template = \`${moduleTemplate}\`` )
  return template
}

export default class SelectContextMenu extends ContextMenu{
  selectRuleListElem
  submenuElem 
  ruleAddList
  selectAreaTypeElem
  selectLineTypeElem
  selectCounterTypeElem 
  addBtn

  ruleSelectCallback
  addSelectCallback

  constructor( 
    setableRuleList = [ { rule : new SetableZone(), contextMenu : null } ],
    nowRuleInfo = {
      nowRuleList : [],
      zoneLimit : 0,
      counterLimit : 0
    },
    ruleSelectCallback, 
    addSelectCallback, 
    afterClose 
   ){
    super( createElem( `<${SelectContextMenu.querySelector}/>`)[0], selectContextMenuTemplate(), null,true, afterClose )

    this.ruleSelectCallback = ruleSelectCallback
    this.addSelectCallback = addSelectCallback

    this.submenuElem = this.getElem(".submenu")
    this.selectRuleListElem = this.getElem( ".select_rule_list" )
    this.ruleAddList = new RuleAddList( this.getElem( RuleAddList.querySelector ), "", nowRuleInfo, addSelectCallback )

    hideElem( this.submenuElem )

    setableRuleList.forEach( ( ruleMenuPair ) => {
      appendElem( this.selectRuleListElem, this.makeRuleLineElem( ruleMenuPair ) ) 
    })
    this.addBtn = this.getElem( ".add" )
    addClickEvent( this.addBtn, () => {
      toggleElem( this.submenuElem )
    }) 
    
    this.pinMode = false

  }

  makeRuleLineElem = ( ruleMenuPair = { rule : new SetableZone(), contextMenu : null } ) => {
    
    let lineElem = createElem( `
      <div class="menu_line rule_item" >
      <div>${lang(ruleMenuPair.rule.ruleType.typeName)}</div>
        <div class="rule_color" style="background-color:${ruleMenuPair.rule.displayColor}"></div>
        <div>${ruleMenuPair.rule.name}</div>
      </div>
    `)[0]

    addClickEvent( lineElem, () => { this.ruleSelectCallback(  ruleMenuPair.contextMenu )})

    return lineElem
  }


  static querySelector = "select_context_menu"
}