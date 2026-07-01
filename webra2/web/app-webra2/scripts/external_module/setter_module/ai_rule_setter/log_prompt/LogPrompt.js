import { addClass, addClickEvent, calcTextWidthPx, createElem, getFont, getParentDir, hideElem, loadTemplate, prependElem, removeClass, removeClickEvent, removeElem } from "../../../common/CommonFunc.js";
import { lang } from "../../../language/Language.js";
import { OsdDateTimeOption } from "../../../non_activex_player/options/OsdOption.js";
import SetterModule from "../../SetterModule.js";


let templateUrl = `${getParentDir( import.meta.url)}/template/log_prompt.html`
let moduleTemplate = ''
loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})

const logPromptTemplate = ( ) => {
  let template = ""
  eval( `template = \`${moduleTemplate}\`` )
  return template
}

const MAX_LOG_COUNT = 200
export default class LogPrompt extends SetterModule{
  
  headerElem
  logListElem

  logList = []

  dateTimeOption 

  constructor( elem = createElem( `<${LogPrompt.querySelector}/>`)[0], dateTimeOption = new OsdDateTimeOption() ){
    super( elem, logPromptTemplate() )

    this.headerElem = this.getElem( "log-header")
    this.logListElem = this.getElem( "log-list")

    this.dateTimeOption = dateTimeOption

  }

  addLog = ( log = { timestamp : 0 , message : "" } ) => {
    const newLogData = {
      elem : createElem(`
        <log-line>
          <cell class="time">${ this.dateTimeOption.formmater( log.timestamp , this.dateTimeOption.dateFormat+" "+this.dateTimeOption.timeFormat) }</cell>
          <cell class="message">${log.message}</cell>
        </log-line>
      `)[0],
      logData : log
    }

    this.logList.push( newLogData )
    prependElem( this.logListElem, newLogData.elem )

    if( this.logList.length > MAX_LOG_COUNT ){
      const deletedLog = this.logList.splice(0,1)
      if( deletedLog ){
        removeElem( deletedLog.elem ) 
      }
    }
  
  }

  clear = () => {
    this.logList = []
    this.logListElem.innerHTML = ""
  }

  static querySelector = "log-prompt"

}