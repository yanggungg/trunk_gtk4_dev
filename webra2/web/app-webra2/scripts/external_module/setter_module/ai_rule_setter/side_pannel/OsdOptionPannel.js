import { addChangeEvent, getParentDir, loadTemplate } from "../../../common/CommonFunc.js";
import { lang } from "../../../language/Language.js";
import SetableOsdOption from "../../../model/setable_object/option/SetableOsdOption.js";
import rule_draw_mode from "../../../values/rule_draw_mode.js";
import SidePannel from "./SidePannel.js";

let templateUrl = `${getParentDir( import.meta.url)}/template/osd_option_template.html`
let moduleTemplate = ''
loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})

const optionPannelTemplate = (  ) => {
  let template = ""
  eval( `template = \`${moduleTemplate}\`` )
  return template
}

export default class OsdOptionPannel extends SidePannel{
  setableOsdOption

  checkElemRule
  checkElemObjectBox
  checkElemObjeckTrack
  checkElemObjectId

  constructor( elem ){
    super( elem, optionPannelTemplate( ), lang( "OSD OPTION" ) )
    
    this.checkElemRule        = this.getElem( ".show_rule" )
    this.checkElemObjectBox   = this.getElem( ".show_object_box" )
    this.checkElemObjeckTrack = this.getElem( ".show_objeck_track" )
    this.checkElemObjectId    = this.getElem( ".show_object_id" )

    addChangeEvent( this.checkElemRule, ( e ) => {
      this.setableOsdOption.showRuleInfo = e.target.checked
      this.setableOsdOption.update()
    })
    addChangeEvent( this.checkElemObjectBox, ( e ) => {
      this.setableOsdOption.showObjectBox = e.target.checked
      this.setableOsdOption.update()
    })
    addChangeEvent( this.checkElemObjeckTrack, ( e ) => {
      this.setableOsdOption.showObjectTrack = e.target.checked
      this.setableOsdOption.update()
    })
    addChangeEvent( this.checkElemObjectId, ( e ) => {
      this.setableOsdOption.showObjectID = e.target.checked
      this.setableOsdOption.update()
    })
    
  }

  update = ( setableOsdOption = new SetableOsdOption() ) => {
    this.setableOsdOption = setableOsdOption

    this.checkElemRule.checked        = this.setableOsdOption.showRuleInfo       
    this.checkElemObjectBox.checked   = this.setableOsdOption.showObjectBox  
    this.checkElemObjeckTrack.checked = this.setableOsdOption.showObjectTrack
    this.checkElemObjectId.checked    = this.setableOsdOption.showObjectID   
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


  static querySelector = `osd_option`
  
  
}