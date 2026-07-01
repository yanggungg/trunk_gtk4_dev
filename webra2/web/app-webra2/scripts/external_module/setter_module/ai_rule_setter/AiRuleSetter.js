
import ZoneContextMenu from "./context_menu/ZoneContextMenu.js"
import CounterContextMenu from "./context_menu/CounterContextMenu.js"
import SetterModule from "../SetterModule.js"
import { addClickEvent, addCss, appendElem, createElem, getElem, getParentDir, jsonEquals, loadTemplate, getElemCenterPoint, moveChild, removeClass, addClass, jsonHardCopy, hasClass } from "../../common/CommonFunc.js"
import rule_type from "../../values/rule_type.js"
import { aiDataHandler } from "../../ai_data_handler/AIDataHandler.js"
import NonActivexPlayer from "../../non_activex_player/NonActivexPlayer.js"
import rule_draw_mode from "../../values/rule_draw_mode.js"
import SetableArea from "../../model/setable_object/rule/zone/area/SetableArea.js"
import SetableRule from "../../model/setable_object/rule/SetableRule.js"
import SelectContextMenu from "./context_menu/SelectContextMenu.js"
import SetableLine from "../../model/setable_object/rule/zone/line/SetableLine.js"
import SetableCounter, { DISABLED_ZONE_ID } from "../../model/setable_object/rule/counter/SetableCounter.js"
import { SELECTABLE_RULE_COLOR_LIST } from "../../values/rule_color.js"
import OsdOptionPannel from "./side_pannel/OsdOptionPannel.js"
import EgineOptionPannel from "./side_pannel/EngineOptionPannel.js"
import SetableOsdOption from "../../model/setable_object/option/SetableOsdOption.js"
import SetableEngineOption from "../../model/setable_object/option/SetableEngineOption.js"
import RuleEngineOptionPannel from "./side_pannel/RuleEngineOptionPannel.js"
import LogPrompt from "./log_prompt/LogPrompt.js"
import { SidePannelList } from "./side_pannel/SidePannel.js"
import { addExternalModuleInterface } from "../../common/external_interface.js"
import VideoHolder from "../../non_activex_player/layout_manager/video_holder/VideoHolder.js"

let templateUrl = `${getParentDir( import.meta.url)}/template/ai_rule_setter_template.html`
let moduleTemplate = ''
  loadTemplate( templateUrl, ( loadedTemplate ) => {
  moduleTemplate = loadedTemplate
})

addCss( document.body, `${getParentDir( import.meta.url )}/style/rule_setter.css` )
export default class AiRuleSetter extends SetterModule{

  #nowSetCh = -1 
  
  #origAiSetupData 
  #nowAiSetupData // convertable to ai db xml

  #player
  #contextClickableLayerElem 
  #nowMenu 
  #ruleDrawController 
  
  #counterLimit
  #zoneLimit 

  #setableZoneList = []
  #setableCounterList = []

  #sidePannelList 
  ruleEngineOptionPannel
  osdOptionPannel
  engineOptionPannel 

  #logPrompt

  #isPannelOpendByCall = false

  
  constructor( playerModule = new NonActivexPlayer() ){
    super( getElem( document, AiRuleSetter.querySelector ), moduleTemplate  )

    this.#contextClickableLayerElem = this.getElem( ".context_menu_clickable_layer" )

    this.#player = playerModule
    this.#player.setDisableActiveLine( true )

    this.#contextClickableLayerElem.appendChild( this.#player.getPlayerElem() )

    this.#logPrompt = new LogPrompt( this.getElem( LogPrompt.querySelector ), this.#player.getOsdDateTimeOption() )
    this.#player.metaLogListListener.addListener( 
      ( logList = [] ) => {
        for( const log of logList ){
          this.#logPrompt.addLog( log )
        }
        
      }
    )

    this.ruleEngineOptionPannel = this.#getRuleEngineOptionPannel()
    this.engineOptionPannel = new EgineOptionPannel( createElem( `<${EgineOptionPannel.querySelector}/>`)[0] )
    this.osdOptionPannel    = new OsdOptionPannel( createElem( `<${OsdOptionPannel.querySelector}/>`)[0] )
    
    this.#sidePannelList = new SidePannelList( this.getElem(SidePannelList.querySelector), [ this.ruleEngineOptionPannel, this.osdOptionPannel, this.engineOptionPannel ])
    
    // Add for menu show/hide controll event listener 
    addClickEvent( document.body, () => {
      this.#terminateMenu()
      if( !this.#isPannelOpendByCall ){
        this.#sidePannelList.deactiveAll()
      }
      this.#isPannelOpendByCall = false
    })

    addClickEvent( this.#contextClickableLayerElem, ( evt ) => {
      if( this.#nowMenu && !this.#nowMenu.pinMode ){
        this.#terminateMenu()
      }
      evt.stopPropagation()
    })

    addClickEvent( this.ruleEngineOptionPannel.elem, ( e ) => {
      e.stopPropagation()
    })

  }

  #getRuleEngineOptionPannel = () => {
    // RuleEngineOptionPannel is interact alot so seperate create code 
    return new RuleEngineOptionPannel( 
      createElem( `<${RuleEngineOptionPannel.querySelector}/>`)[0] ,
      ( pannelActive ) => {
        this.ruleEngineOptionPannel.updateRuleList( {
          nowRuleList : this.#getRuleObjectList(),
          zoneLimit : this.#zoneLimit,
          counterLimit : this.#counterLimit
         } )
      },
      ( pannelDisabled ) => {
        this.ruleEngineOptionPannel.clear()
      },
      ( addedRuleType ) => {
        const addedRule = this.#addRule( addedRuleType )

        this.ruleEngineOptionPannel.updateRuleList( {
          nowRuleList : this.#getRuleObjectList(),
          zoneLimit : this.#zoneLimit,
          counterLimit : this.#counterLimit
         } )

         this.ruleEngineOptionPannel.selectSetableRule( addedRule )
        
      },
      ( editSetableRule ) => {
        const point = this.#convertContextMenuPoint( 
            this.#ruleDrawController.getDrawableCenterPoint( editSetableRule )
        )

        let contextMenu = null 
        switch( editSetableRule.ruleType ){
          case rule_type.AREA :
          case rule_type.LINE :
            contextMenu = new ZoneContextMenu( editSetableRule, this.#deleteRule, () => {this.#terminateMenu()} )
            break
          case rule_type.COUNTER :
            contextMenu = new CounterContextMenu( editSetableRule, this.#deleteRule, this.#getExistZoneList(), () => {this.#terminateMenu()} )
            break
        } 
        
        
        this.#showMenu( contextMenu, point )
      },
      ( deletedSetableRule ) => {

        this.#deleteRule( deletedSetableRule )
        this.ruleEngineOptionPannel.updateRuleList( {
          nowRuleList : this.#getRuleObjectList(),
          zoneLimit : this.#zoneLimit,
          counterLimit : this.#counterLimit
         }  )

      },
      ( ) => {
        this.#getRuleObjectList().forEach( ( deletedSetableRule ) => {
          this.#deleteRule( deletedSetableRule )
        })
      },
      ( selectedSetableRule, isSelected ) => {
        
        if( isSelected ){
          this.#ruleDrawController.setObjectMaintainHighlight( selectedSetableRule.drawableObject )
        }else if( 
          ( this.#nowMenu?.setableModel != selectedSetableRule ) // check now opend contextmenu is not selectedSetableRule
          && !isSelected
        ){
          this.#ruleDrawController.unsetObjectMaintainHighlight( selectedSetableRule.drawableObject )
        }
      }
    )

  }

  #convertContextMenuPoint = ( ruleDrawLayerPoint ) => {
    ruleDrawLayerPoint.x += parseInt( this.#ruleDrawController.canvas.style.left )
    ruleDrawLayerPoint.y += parseInt( this.#ruleDrawController.canvas.style.top )

    return ruleDrawLayerPoint
  }

  #showMenu = ( contextMenu , point ) => {
    
    if( this.#nowMenu ){
      this.#terminateMenu() 
    }

    this.#nowMenu = contextMenu
    
    appendElem( this.#contextClickableLayerElem, this.#nowMenu )
    moveChild( this.#contextClickableLayerElem, this.#nowMenu.elem, point )

    if( this.#nowMenu.setableModel && this.#nowMenu.setableModel.drawableObject ){
      this.#ruleDrawController.setObjectMaintainHighlight( this.#nowMenu.setableModel.drawableObject )
    }
    this.#nowMenu.show()
    
  }
  
  #terminateMenu = () => {
    if( this.#nowMenu ) {
      if( this.#nowMenu.setableModel && this.#nowMenu.setableModel.drawableObject ){
        this.#ruleDrawController.unsetObjectMaintainHighlight( this.#nowMenu.setableModel.drawableObject )
      }
      this.#nowMenu.remove()

      this.ruleEngineOptionPannel.selectSetableRule( null )
    }

    this.#nowMenu = null
  }

  #getRuleObjectList = () => {
    let setableList = []
    
    this.#setableZoneList.forEach( ( zone ) => {
      if( zone ) setableList.push( zone )
    })
    this.#setableCounterList.forEach( ( counter ) => {
      if( counter ) setableList.push( counter )
    })

    return setableList
  }

  #getExistZoneList = () => {
    let existZoneList = []
    for( let zone of this.#setableZoneList ){
      if( zone ) existZoneList.push( zone )
    }
    return existZoneList
  }

  #getNewSetableObject = ( ruleType ) => {
    let setableList = []
    switch( ruleType ){
      case rule_type.AREA :
      case rule_type.LINE :
        setableList = this.#setableZoneList
        break
      case rule_type.COUNTER :
        setableList = this.#setableCounterList
        break
    }

    let newId = 0 
    for( newId = 0; newId < setableList.length; newId++ ){
      if( !setableList[ newId ] ){
        break
      }  
    }
    
    let isCorridor = false;
    let baseArea = SetableRule.getBaseArea();
    if (baseArea.baseWidth < baseArea.baseHeight) {
			isCorridor = true;
		}

    let newName = "" 
    let newColor =  SetableRule.convertColorCodeVal( SELECTABLE_RULE_COLOR_LIST[newId] )
    switch( ruleType ){
      case rule_type.AREA :
        newName = "ZONE "+(newId+1)
        return SetableArea.getSetableObject( newColor, newName, newId, isCorridor )
      case rule_type.LINE :
        newName = "ZONE "+(newId+1)
        return SetableLine.getSetableObject( newColor, newName, newId, isCorridor )
      case rule_type.COUNTER :
        newName = "COUNTER "+(newId+1)
        return SetableCounter.getSetableObject( newColor, newName, newId, isCorridor )
    }
  }
  
  #addRule = ( ruleType ) => {

    let contextMenu = null  
    let ruleList = null
    let newRule = this.#getNewSetableObject( ruleType )

    switch( ruleType ){
      case rule_type.AREA :
      case rule_type.LINE :
        ruleList = this.#setableZoneList
        contextMenu = new ZoneContextMenu( newRule, this.#deleteRule, () => {this.#terminateMenu()} )
        break 
      case rule_type.COUNTER :
        ruleList = this.#setableCounterList
        contextMenu = new CounterContextMenu( newRule, this.#deleteRule, this.#getExistZoneList(), () => {this.#terminateMenu()} )
        break
    }
    
    ruleList[ newRule.id ] = newRule

    this.#ruleDrawController.setDrawableObjectListBySetableObjectList( this.#getRuleObjectList() )
    this.#showMenu( contextMenu, getElemCenterPoint( this.#contextClickableLayerElem ) )
    this.#updateRuleListData()

    return newRule
  }

  #unsetDeletedCounterSource = ( deletedRuleId ) => {
    this.#setableCounterList.forEach( ( counter ) => {
      if( counter ){
        if( counter.increaseZoneId == deletedRuleId ){
          counter.increaseZoneId = DISABLED_ZONE_ID
        }
        if( counter.decreaseZoneId == deletedRuleId ){
          counter.decreaseZoneId = DISABLED_ZONE_ID
        }

        if( counter.decreaseZoneId == deletedRuleId || counter.increaseZoneId == deletedRuleId ){
          counter.update()
        }
      }
    })
  }

  #deleteRule = ( deleteSetableObject ) => {

    let ruleList = null
    switch( deleteSetableObject.ruleType ){
      case rule_type.COUNTER : 
        ruleList = this.#setableCounterList 
        break
      case rule_type.AREA : 
      case rule_type.LINE : 
        ruleList = this.#setableZoneList
        this.#unsetDeletedCounterSource( deleteSetableObject.id )
        break
    }

    for( let idx in ruleList ) {
      if( ruleList[idx] == deleteSetableObject ) {
        ruleList[idx] = null
        break
      }
    }

    this.#ruleDrawController.setDrawableObjectListBySetableObjectList( this.#getRuleObjectList() )
    this.#terminateMenu()
    this.#updateRuleListData()

    return deleteSetableObject
  }

  #updateRuleListData = () => {
    
    aiDataHandler.updateRuleObjectList( {
      setableZoneList     : this.#setableZoneList,
      setableCounterList  : this.#setableCounterList,
      zoneLimit           : this.#zoneLimit,
      counterLimit        : this.#counterLimit,
      ruleData            : this.#nowAiSetupData
    })

    if( this.ruleEngineOptionPannel.active ){
      this.ruleEngineOptionPannel.updateRuleList( {
        nowRuleList : this.#getRuleObjectList(),
        zoneLimit : this.#zoneLimit,
        counterLimit : this.#counterLimit
       }  )
    }

  }

  findSetableRuleObject = ( drawableRuleObject ) => {

    return this.#getRuleObjectList().find( ( setableRule ) => {
      return setableRule.drawableObject == drawableRuleObject 
    })

  }

  setRuleDrawMode = ( ch, ruleDrawMode, enableAlgorithm ) => {
    
    if( this.#nowSetCh != ch ){
      this.#resetUI()
      this.#nowSetCh = ch
    }

    this.#player.setRuleLayerType( ch, ruleDrawMode )
    this.#sidePannelList.deactiveAll()

    this.engineOptionPannel.setDisableByRuleDrawMode( ruleDrawMode )
    this.osdOptionPannel.setDisableByRuleDrawMode( ruleDrawMode )
    this.ruleEngineOptionPannel.setDisableByRuleDrawMode( ruleDrawMode )

    this.#sidePannelList.enablePannel( this.engineOptionPannel )
    this.#sidePannelList.enablePannel( this.osdOptionPannel )
    this.#sidePannelList.enablePannel( this.ruleEngineOptionPannel )

    switch( ruleDrawMode ){
      case rule_draw_mode.RECORDER : 
      case rule_draw_mode.CAMERA : 
      this.#sidePannelList.disablePannel( this.osdOptionPannel )
        if( !enableAlgorithm ){
          this.#sidePannelList.disablePannel( this.engineOptionPannel )
          this.#sidePannelList.disablePannel( this.ruleEngineOptionPannel )
        }
        break
      case rule_draw_mode.AI_DEVICE : 
      case rule_draw_mode.NONE : 
        this.#sidePannelList.disablePannel( this.engineOptionPannel )
        this.#sidePannelList.disablePannel( this.osdOptionPannel )
        this.#sidePannelList.disablePannel( this.ruleEngineOptionPannel )
        break
    }
  }

  setSetterContentSize = ( width, height ) => {
    let setterContentElem = this.getElem( ".setter_content" )

    // setterContentElem.style.width = "100%"
    setterContentElem.style.height = `${setterContentElem.offsetWidth * ( height / width )}px` // for aspect-ratio not support browser
    setterContentElem.style.aspectRatio = `${width} / ${height}`

  } 

  setObjectDetectInfo = ( ch, objectDetectSetupInfo = {
    recorderDetectSetupBase64EncodedXml : "",
    aiDeviceRuleData : null,
    nowCountList : [],
    setableCounterLimit : 16,
    setableZoneLimit : 16,
    setableAreaPointLimit : 16,
    baseWidth : 1920*2,
    baseHeight : 1080*2,
    capaMaxWidth : 1920,
    capaMaxHeight : 1080
   } ) => {
     
    this.#counterLimit      = objectDetectSetupInfo.setableCounterLimit
    this.#zoneLimit         = objectDetectSetupInfo.setableZoneLimit
    SetableArea.vertexLimit = objectDetectSetupInfo.setableAreaPointLimit
    SetableRule.setBaseArea( objectDetectSetupInfo.baseWidth, objectDetectSetupInfo.baseHeight )

    let setableContentElem = this.getElem( ".setter_content")
    if( SetableRule.baseWidth < SetableRule.baseHeight ){
      addClass( setableContentElem, "narrow" )
    }

    this.#sidePannelList.deactiveAll()

    if( objectDetectSetupInfo.aiDeviceRuleData != null ){
      this.#player.setAIDeviceAnalyticsRuleData( ch, objectDetectSetupInfo.aiDeviceRuleData )
    }

    this.#origAiSetupData = aiDataHandler.parseAiSetupXmlToJSON( objectDetectSetupInfo.recorderDetectSetupBase64EncodedXml ) 
    this.#nowAiSetupData = this.#player.setRecorderAnalyticsRuleData( ch, {
      base64EncodedRuleXml  : objectDetectSetupInfo.recorderDetectSetupBase64EncodedXml, 
      nowCounterList        : objectDetectSetupInfo.nowCountList,
      setableCounterLimit   : objectDetectSetupInfo.setableCounterLimit,
      setableZoneLimit      : objectDetectSetupInfo.setableZoneLimit,
      setableAreaPointLimit : objectDetectSetupInfo.setableAreaPointLimit,
      baseWidth             : objectDetectSetupInfo.baseWidth, 
      baseHeight            : objectDetectSetupInfo.baseHeight,
      capaMaxWidth          : objectDetectSetupInfo.capaMaxWidth,
      capaMaxHeight         : objectDetectSetupInfo.capaMaxHeight
    
    })

    this.#setableCounterList = this.#player.recorderRuleInfoList[ ch ].setableCounterList
    this.#setableZoneList = this.#player.recorderRuleInfoList[ ch ].setableZoneList
    
    this.setRuleDrawController( ch )
    this.initOptionPannel( ch, aiDataHandler.getSetableOptionObject( this.#nowAiSetupData ) )

  }

  initOptionPannel = ( ch, setableOption = {
      osdOption : new SetableOsdOption(),
      engineOption : new SetableEngineOption()
  } ) => {
    
    // this.osdOptionPannel.hide()
    // this.engineOptionPannel.hide()
    
    this.osdOptionPannel.update( setableOption.osdOption )
    this.engineOptionPannel.update( setableOption.engineOption )

    this.#player.setAiRuleOptions( ch, setableOption )

    setableOption.osdOption.updateListener.addListener( () => {
      this.#player.setAiRuleOptions( ch, setableOption )
    })

    setableOption.engineOption.updateListener.addListener( () => {
      this.#player.setAiRuleOptions( ch, setableOption )
    })

  }

  getSaveData = () => {
    this.#updateRuleListData()

    return btoa( aiDataHandler.parseAiSetupJSONtoXml( this.#nowAiSetupData ) ) 
  }


  isChanged = () => {
    this.#getRuleObjectList().forEach( ( setableObject ) => { setableObject.save()} )

    return jsonEquals( this.#origAiSetupData, this.#nowAiSetupData )
    
  }

  saveDone = () => {
    this.#origAiSetupData = jsonHardCopy( this.#nowAiSetupData )
  }

  setRuleDrawController = ( ch ) => {
    
    this.#ruleDrawController = this.#player.getRecordRuleDrawController( ch )
    this.#ruleDrawController.clear()
    this.#ruleDrawController.setDrawableObjectListBySetableObjectList( this.#getRuleObjectList() )
    this.#ruleDrawController.setControllable( true )
    this.#ruleDrawController.addContextMenuEventListener( ( data ) => {
      const setableRuleList = []

      data.selectableRuleObjectList.forEach( ( drawableObject ) => {
        setableRuleList.push( this.findSetableRuleObject( drawableObject ) )
      })
      
      this.#terminateMenu()
      
      data.mousePoint = this.#convertContextMenuPoint( data.mousePoint )

      let selectRuleList = [ ]
      if( setableRuleList.length > 0 ){
        setableRuleList.forEach( ( setableRule ) => {
          switch( setableRule.ruleType ){
            case rule_type.AREA :
            case rule_type.LINE :
              selectRuleList.push( {
                rule : setableRule,
                contextMenu : new ZoneContextMenu( setableRule, this.#deleteRule, () => {this.#terminateMenu()} )
              } )
              break
            case rule_type.COUNTER :
              selectRuleList.push( {
                rule : setableRule,
                contextMenu : new CounterContextMenu( setableRule, this.#deleteRule, this.#getExistZoneList(), () => {this.#terminateMenu()} )
              } )
              break
          } 
        })
      }

      let selectMenu = new SelectContextMenu(  
        selectRuleList, 
        {
          nowRuleList : this.#getRuleObjectList(),
          zoneLimit : this.#counterLimit,
          counterLimit : this.#zoneLimit
        },
        ( ruleContextMenu ) => {

          this.#showMenu( ruleContextMenu, data.mousePoint )

        }, ( ruleType ) => {
          this.#addRule( ruleType )
        },
        () => {this.#terminateMenu()}
      )


      this.#showMenu( selectMenu, data.mousePoint )
      

    })

    this.#ruleDrawController.addSelectEndEventListener( ( data ) => {
      
      const setableRule = this.findSetableRuleObject( data.ruleObject )
      if( data.isChanged ){
        setableRule.drawableObjectPositionChanged( this.#ruleDrawController.width, this.#ruleDrawController.height )
        setableRule.update()
      }

    })
  }

  #resetUI = () => {
    let setableContentElem = this.getElem( ".setter_content")
    removeClass( setableContentElem, "narrow" )
  }

  #showOption = ( showPannel ) => {
    this.#isPannelOpendByCall = true
    this.#sidePannelList.setActive( showPannel )
  }

  showEngineOption = ( ) => {
    this.#showOption( this.engineOptionPannel )
  }
  showRuleOsdOption = ( ) => {
    this.#showOption( this.osdOptionPannel )
  }
  showRuleEngineOption = () => {
    this.#showOption( this.ruleEngineOptionPannel )
  }

  clear = () => {
    this.#logPrompt.clear()
  }

  static querySelector = "ai_rule_setter"
}

// Add external interface 
addExternalModuleInterface( {
  getAiRuleSetter : ( nonActivexPlayer ) => {
    return new AiRuleSetter( nonActivexPlayer )
  },
  getAiSetterValue : () => {
    return {
      RULE_MODE : rule_draw_mode
    }
  }
})

