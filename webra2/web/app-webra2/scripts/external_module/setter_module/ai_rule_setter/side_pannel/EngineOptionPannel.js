import { addChangeEvent, getParentDir, loadTemplate } from "../../../common/CommonFunc.js";
import { lang } from "../../../language/Language.js";
import SetableEngineOption, { STATIC_FILTER_LEVEL, TRACKING_BASE } from "../../../model/setable_object/option/SetableEngineOption.js";
import rule_draw_mode from "../../../values/rule_draw_mode.js";
import SidePannel from "./SidePannel.js";

let templateUrl = `${getParentDir( import.meta.url)}/template/engine_option_template.html`
let moduleTemplate = ''
loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})

const optionPannelTemplate = ( childTemplate ) => {
  let template = ""
  eval( `template = \`${moduleTemplate}\`` )
  return template
}

export default class EgineOptionPannel extends SidePannel{

  setableEngineOption
  
  radioElemListTrackingBase
  checkElemEnableStaticFilter
  selectElemStaticFilterLevel

  constructor( elem ){
    super( elem, optionPannelTemplate( ), lang("ENGINE OPTION") )
    
    this.radioElemListTrackingBase   = this.getElemAll("input[name='track_reference']")
    this.checkElemEnableStaticFilter = this.getElem( ".enable_static_filter")
    this.selectElemStaticFilterLevel = this.getElem( ".static_filter_level")


    for( const radio of this.radioElemListTrackingBase ){
      addChangeEvent( radio, () => {
        for( const changedRadio of this.radioElemListTrackingBase ){
          if( changedRadio.checked ){
            this.setableEngineOption.trackingBasePointType = parseInt( changedRadio.value )
            break 
          }
        }
        this.setableEngineOption.update()
      })
    }

    addChangeEvent( this.checkElemEnableStaticFilter, ( e ) => {
      this.setableEngineOption.enableStaticObjectFilter = e.target.checked
      this.selectElemStaticFilterLevel.disabled = !e.target.checked
      this.setableEngineOption.update()
    })

    
    addChangeEvent( this.selectElemStaticFilterLevel, ( e ) => {
      this.setableEngineOption.staticObjectFilterLevel = parseInt( this.selectElemStaticFilterLevel.options[ e.target.selectedIndex ].value ) 
      this.setableEngineOption.update()
    } )
  }

  update = ( setableEngineOption = new SetableEngineOption() ) => {
    this.setableEngineOption = setableEngineOption

    this.checkElemEnableStaticFilter.checked = setableEngineOption.enableStaticObjectFilter
    this.selectElemStaticFilterLevel.disabled = !setableEngineOption.enableStaticObjectFilter
    
    for( const radio of this.radioElemListTrackingBase ){
      if( parseInt( radio.value ) == setableEngineOption.trackingBasePointType ){
        radio.checked = true
        break
      }
    }
    
    for( const option of this.selectElemStaticFilterLevel.options ){
      if( setableEngineOption.staticObjectFilterLevel == parseInt( option.value ) ){
        option.selected = true
        break
      }
    }

  }

  
  setDisableByRuleDrawMode = ( ruleDrawMode ) => {
    switch( ruleDrawMode ){
      case rule_draw_mode.AI_DEVICE :
        break
      case rule_draw_mode.RECORDER :
        break
      case rule_draw_mode.CAMERA :
        break
    } 
    
  }


  static querySelector = `engine_option`
  
  
}