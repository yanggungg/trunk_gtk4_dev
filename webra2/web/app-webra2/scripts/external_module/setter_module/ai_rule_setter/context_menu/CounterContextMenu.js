import { addChangeEvent, addClickEvent, addKeyDownEvent, addKeyUpEvent, appendElem, createElem, disabledElem, getParentDir, loadTemplate } from "../../../common/CommonFunc.js"
import { lang } from "../../../language/Language.js"
import SetableCounter, { COUNT_LIMIT_RANGE, DISABLED_ZONE_ID } from "../../../model/setable_object/rule/counter/SetableCounter.js"
import ContextMenu from "./ContextMenu.js"
import { Active, Color, Name, Type } from "../AiRuleSetterItem.js"

let templateUrl = `${getParentDir( import.meta.url)}/template/counter_menu_template.html`
let moduleTemplate = ''
loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})

const counterContextMenuTemplate = ( ) => {
  let template = ""
  eval( `template = \`${moduleTemplate}\`` )
  return template
}

export default class CounterContextMenu extends ContextMenu{

  type
  color
  name
  active

  counterEventEnableElem
  counterLimitElem
  counterResetEnableElem

  ruleIncreaseSelectElem
  ruleDecreaseSelectElem

  removeBtn 
  closeBtn

  constructor( setableCounter = new SetableCounter(), removeBtnCallback, setableZoneList, afterClose ){
    super( createElem( `<${CounterContextMenu.querySelector}/>`)[0], counterContextMenuTemplate(), setableCounter, false, afterClose )
    
    this.type = new Type( this.getElem( Type.querySelector ), "TYPE", setableCounter.ruleType )

    this.color = new Color( 
      this.getElem( Color.querySelector ),
      "COLOR", 
      setableCounter.displayColor, 
      ( selectedColor ) => {
        setableCounter.displayColor = selectedColor
        setableCounter.update()
      }
    )

    this.active = new Active( 
      this.getElem( Active.querySelector ), 
      "ACTIVE", 
      setableCounter.active,
      ( activation ) => {
        setableCounter.active = activation
        setableCounter.update()
      }
    )

    this.name = new Name( 
      this.getElem( Name.querySelector ), 
      "NAME", 
      false,
      setableCounter.name,
      lang("COUNTER")+1,
      ( name ) => {
        setableCounter.name = name
        setableCounter.update()
      }
    )
    
    this.counterEventEnableElem = this.getElem(".counter_event")
    this.counterLimitElem       = this.getElem(".counter_limit")
    this.counterResetEnableElem = this.getElem(".counter_reset")

    this.counterEventEnableElem.checked = setableCounter.isEventNotification
    this.counterLimitElem.value         = setableCounter.eventNotificationTriggerValue
    this.counterResetEnableElem.checked = setableCounter.isResetCounterAfterNotification

    disabledElem( this.counterLimitElem, !setableCounter.isEventNotification )
    disabledElem( this.counterResetEnableElem, !setableCounter.isEventNotification )

    addChangeEvent( this.counterEventEnableElem , ( e ) => {
      setableCounter.isEventNotification =  e.target.checked

      disabledElem( this.counterLimitElem, !setableCounter.isEventNotification )
      disabledElem( this.counterResetEnableElem, !setableCounter.isEventNotification )
      
      setableCounter.update()
    })
    
    addKeyUpEvent( this.counterLimitElem, ( e = new KeyboardEvent() ) => {
      setableCounter.eventNotificationTriggerValue = parseInt( e.target.value )
      setableCounter.update()
    })
    

    addChangeEvent( this.counterResetEnableElem, ( e ) => {
      setableCounter.isResetCounterAfterNotification = e.target.checked
      setableCounter.update()
    })
    
    let optionList = []
    optionList.push( { optionText : `<option value="${DISABLED_ZONE_ID}">${lang("Disabled")}</option>`, ruleId : DISABLED_ZONE_ID } )
    setableZoneList.forEach( ( zone ) => {
      optionList.push( { optionText : `<option value="${zone.id}">${lang("ZONE")}[${zone.id}] ${zone.name}</option>`, ruleId : zone.id }) 
    })

    this.ruleIncreaseSelectElem = this.getElem(".rule_increase>.rule_select")
    this.ruleDecreaseSelectElem = this.getElem(".rule_decrease>.rule_select")
    
    let optionText = ""
    for( let option of optionList ){ optionText += option.optionText }

    appendElem( this.ruleIncreaseSelectElem , optionText )

    if( setableCounter.increaseZoneId == DISABLED_ZONE_ID ){
      this.ruleIncreaseSelectElem.selectedIndex = 0 // Disabled 
    }else{
      this.ruleIncreaseSelectElem.selectedIndex = optionList.findIndex( ( option ) => { return option.ruleId == setableCounter.increaseZoneId })
    }
    
    addChangeEvent( this.ruleIncreaseSelectElem, ( e ) => {
      setableCounter.increaseZoneId = optionList[ e.target.selectedIndex ].ruleId 
      setableCounter.update()
    })

    
    appendElem( this.ruleDecreaseSelectElem , optionText )

    if( setableCounter.decreaseZoneId == DISABLED_ZONE_ID ){
      this.ruleDecreaseSelectElem.selectedIndex = 0 // Disabled
    }else{
      this.ruleDecreaseSelectElem.selectedIndex = optionList.findIndex( ( option ) => { return option.ruleId == setableCounter.decreaseZoneId })
    }

    addChangeEvent( this.ruleDecreaseSelectElem, ( e ) => {
      setableCounter.decreaseZoneId = optionList[ e.target.selectedIndex ].ruleId 
      setableCounter.update()
    })


    this.removeBtn = this.getElem( ".rule_remove" )
    addClickEvent( this.removeBtn, () => {
      removeBtnCallback( setableCounter )
    }) 

    
    this.closeBtn = this.getElem( ".menu_close" )
    addClickEvent( this.closeBtn, () => {
      this.hide()
      afterClose()
    }) 

  } 


  static querySelector = "counter_context_menu"
}