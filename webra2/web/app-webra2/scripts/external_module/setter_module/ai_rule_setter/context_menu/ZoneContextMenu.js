import { addChangeEvent, addClickEvent, addFocusOutEvent, addKeyDownEvent, addKeyUpEvent, appendElem, createElem, getParentDir, hideElem, loadTemplate, showElem, showInstance } from "../../../common/CommonFunc.js"
import ContextMenu from "./ContextMenu.js"
import SetableZone from "../../../model/setable_object/rule/zone/SetableZone.js"
import non_editable_object_list from "../../../values/non_editable_object_list.js"
import { DETECT_EVENT_KEY } from "../../../model/setable_object/rule/ObjectDetectEvent.js"
import rule_type from "../../../values/rule_type.js"
import { lang } from "../../../language/Language.js"
import { Active, Color, Type ,Name ,DetectEventItem ,DetectObjectList } from "../AiRuleSetterItem.js"

let templateUrl = `${getParentDir( import.meta.url)}/template/zone_menu_template.html`
let moduleTemplate = ''
loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})

const zoneContextMenuTemplate = ( ) => {
  let template = ""
  eval( `template = \`${moduleTemplate}\`` )
  return template
}

export default class ZoneContextMenu extends ContextMenu{

  type
  color
  name
  active
  detectObjectList
  thresholdValue

  removeBtn
  closeBtn

  constructor( setableZone = new SetableZone(), removeBtnCallback, afterClose  ){
    super( createElem( `<${ZoneContextMenu.querySelector}/>`)[0], zoneContextMenuTemplate( ), setableZone, false, afterClose )

    this.type = new Type( this.getElem( Type.querySelector ), "TYPE", setableZone.ruleType )

    this.color = new Color( 
      this.getElem( Color.querySelector ),
      lang("COLOR"), 
      setableZone.displayColor, 
      ( selectedColor ) => {
        setableZone.displayColor = selectedColor
        setableZone.update()
      }
    )

    this.active = new Active( 
      this.getElem( Active.querySelector ), 
      lang("ACTIVE"), 
      setableZone.active,
      ( activation ) => {
        setableZone.active = activation
        setableZone.update()
      }
    )

    this.name = new Name( 
      this.getElem( Name.querySelector ), 
      lang("NAME"), 
      false,
      setableZone.name,
      lang("ZONE")+"/"+lang("LINE")+1,
      ( name ) => {
        setableZone.name = name
        setableZone.update()
      }
    )
    
    let detectEventSectionContentsElem = this.getElem( `section[data-type="event"]>.item_contents>.detect_event_list`)
    let detectEventList = []
    if( setableZone.ruleType == rule_type.AREA ){
      
      setableZone.eventMap.forEach( ( detectEvent, key ) => {
        switch( key ){
          case DETECT_EVENT_KEY.INTRUSION :
            detectEvent.uiOrder = 0
            break
          case DETECT_EVENT_KEY.ENTER :
            detectEvent.uiOrder = 1
            break
          case DETECT_EVENT_KEY.EXIT :
            detectEvent.uiOrder = 2
            break
          case DETECT_EVENT_KEY.LOITERED :
            detectEvent.uiOrder = 3
            break
          case DETECT_EVENT_KEY.STOPPED :
            detectEvent.uiOrder = 4
            break
        }
        detectEventList.push( detectEvent )
      })

    }else if( setableZone.ruleType == rule_type.LINE ){

      setableZone.eventMap.forEach( ( detectEvent, key ) => {
        switch( key ){
          case DETECT_EVENT_KEY.DIR_POS : 
            detectEvent.uiOrder = 0
            break
          case DETECT_EVENT_KEY.DIR_NEG : 
            detectEvent.uiOrder = 1
            break
        }
        detectEventList.push( detectEvent )
      })

    }
    // Detect Event
    const detecEventItemList = []
    const detectEventSelectMsgElem = this.getElem( `section[data-type="event"]>.item_contents>.warnning_msg`)
    
    detectEventList.sort( ( a, b ) => { return a.uiOrder > b.uiOrder ? 1 : -1 } ).forEach(
      ( detectEvent ) => {
        const detectItem = new DetectEventItem( 
          createElem( `<${DetectEventItem.querySelector}/>` )[ 0 ] , 
          detectEvent.eventType.name, 
          detectEvent.eventType.imgSrc,
          detectEvent.eventType.useInterval,
          detectEvent.title, 
          detectEvent.enable,  // changed 
          detectEvent.interval, // changed 
          ( enable, interval ) => {

            detectEvent.enable = enable

            if( detectEventList.find( ( detectEvent ) => { return detectEvent.enable }) == null ){
              showInstance( detectEventSelectMsgElem )
              detectEvent.enable = true
              detectItem.setEnable( true )
              return
            }
            detectEvent.interval = interval
            setableZone.update()
          }
        )

        detecEventItemList.push( detectItem )
        appendElem( detectEventSectionContentsElem, detectItem ) 
      }
    )
    
    // Detect Object
    const detectObjectSelectMsgElem = this.getElem( `section[data-type="object"]>.item_contents>.warnning_msg`)
    let nonEditableObjectList = [ ...non_editable_object_list ]
      
    nonEditableObjectList.forEach( ( nonEditObj ) => {
      nonEditObj.selected = false

      if ( setableZone.interestObjectList.includes( nonEditObj.type ) ) {
        nonEditObj.selected = true
      }
    })
    
    let interestObjetList = [ ...setableZone.interestObjectList ]
    let editableObjectList = []

    non_editable_object_list.forEach( ( nonEditObject ) => {
      let idx = interestObjetList.findIndex( ( objName ) => { return objName === nonEditObject.type } )
      if( idx > -1 ){
        interestObjetList.splice( idx , 1 ) 
      }
    })

    interestObjetList.forEach( ( objName ) => {
      editableObjectList.push( { name : objName } )
    })

    this.detectObjectList = new DetectObjectList( 
      this.getElem( DetectObjectList.querySelector ), 
      "", 
      nonEditableObjectList,
      editableObjectList,
      ( ) => {
        let interestObjectList = []
        let isCheckAllDetectObj = true
        nonEditableObjectList.forEach( ( obj ) => { 
          isCheckAllDetectObj = isCheckAllDetectObj && obj.selected
          if( obj.selected ) interestObjectList.push( obj.type )
        })
        editableObjectList.forEach( ( obj ) =>{ interestObjectList.push( obj.name ) } )

        if( interestObjectList.length > 0 ){
          setableZone.interestObjectList = interestObjectList
          setableZone.isCheckAllDetectObj = isCheckAllDetectObj
          return true 
        }
        showInstance( detectObjectSelectMsgElem )
        return false
      }
    )

    this.thresholdValue = this.getElem(`.threshold_value`)
    this.thresholdValue.value = setableZone.threshold
    
    addKeyUpEvent( this.thresholdValue, ( event = new KeyboardEvent() ) => {
      setableZone.threshold = this.thresholdValue.value 
      setableZone.update()
    })
    addFocusOutEvent( this.thresholdValue, ( event = new KeyboardEvent() ) => {
      setableZone.threshold = this.thresholdValue.value 
      setableZone.update()
    })

    this.removeBtn = this.getElem( ".rule_remove" )
    addClickEvent( this.removeBtn, () => {
      removeBtnCallback( setableZone )
    }) 

    
    this.closeBtn = this.getElem( ".menu_close" )
    addClickEvent( this.closeBtn, () => {
      this.hide()
      afterClose()
    })

  }


  static querySelector = "zone_context_menu"
}
