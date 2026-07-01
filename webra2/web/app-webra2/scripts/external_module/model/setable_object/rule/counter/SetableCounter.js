import SetableRule from "../SetableRule.js"
import ObjectDetectEvent, { DETECT_EVENT_KEY, DETECT_EVENT_TYPE } from "../ObjectDetectEvent.js"
import rule_type from "../../../../values/rule_type.js"
import { getCounterDrawableDefaultConf } from "../../../../values/drawable_default_conf.js"
import Counter from "../../../../drawable/ai_object/ruleobject/counter/Counter.js"
import { lang } from "../../../../language/Language.js"
import Point from "../../../../drawable/Point.js"

const IDX_VAL = {
  INCREASE : 0,
  DECREASE : 1
}

export const DISABLED_ZONE_ID = -1 

export const COUNT_LIMIT_RANGE = {
  MIN : 1,
  MAX : 32767
}
export default class SetableCounter extends SetableRule{
  type = "SetableCounter"

  ruleType = rule_type.COUNTER

  increaseZoneId                   = -1        
  decreaseZoneId                   = -1         // zid         : "0 -1" ( -1 mean disabled ) 
  eventNotificationTriggerValue    = 100        // e_value     : 100
  isResetCounterAfterNotification    = false      // reset_alert : 1/0
  isEventNotification              = true 


  constructor( counterInfo ){
    super( counterInfo )

    let parsedZid = counterInfo.zid.split(" ")
    this.increaseZoneId = parsedZid[IDX_VAL.INCREASE]
    this.decreaseZoneId = parsedZid[IDX_VAL.DECREASE]

    this.eventNotificationTriggerValue   = counterInfo.e_value
    this.isResetCounterAfterNotification = counterInfo.reset_alert
    
    this.eventMap.set(
      DETECT_EVENT_KEY.COUNTER,
      new ObjectDetectEvent({ 
        eventType : DETECT_EVENT_TYPE.get( DETECT_EVENT_KEY.COUNTER ),
        title : lang("COUNTER"),
        enable : true,
        interval : 0
      })
    ) 
    
    // Mapping with eventMap.COUNTER.enable
    this.setEventEnable( counterInfo.enabled )
    
    this.isEventNotification = this.eventMap.get( DETECT_EVENT_KEY.COUNTER ).enable

    this.updateListener.addListener( () => {
      this.eventMap.get( DETECT_EVENT_KEY.COUNTER ).enable = this.isEventNotification
    })

  }

  setCount = ( counterValue ) => {
    this.drawableObject.count = counterValue 
  }

  setIsEventNotification = ( _isEventNotification ) => {
    this.eventMap.get( DETECT_EVENT_KEY.COUNTER ).enable = this.isEventNotification = _isEventNotification
  }

  getDrawableObject = ( canvasWidth ,canvasHeight ) => {
    if( this.drawableObject ){
      this.drawableObject.vertexList = this.getBasedPointList( canvasWidth, canvasHeight )
    }else{

      const conf = getCounterDrawableDefaultConf()
      conf.title = this.name
      conf.style.color = this.displayColor 
      conf.controllable = true
      
      conf.rateVertexList = [...this.ratePointList]
      conf.vertexList = this.getBasedPointList( canvasWidth, canvasHeight )
      this.drawableObject = new Counter( conf )

    }

    return this.drawableObject

  }
  
  drawableObjectPositionChanged = ( canvasWidth, canvasHeight ) => {
    this.setRatePointList( this.drawableObject.vertexList, canvasWidth, canvasHeight )
  }

  setRatePointList = ( integerPointList, width, height ) => {
    this.ratePointList = []
    integerPointList.forEach( ( point ) => {
      this.ratePointList.push( new Point ( point.x / width, point.y / height ) )
    })
  }


  save = () => {

    this.origData["active"].val         = this.active 
    this.origData["name"].val           = this.name 
    this.origData["d_color"].val        = this.getColorValue()
    this.origData["e_value"].val        = this.eventNotificationTriggerValue
    this.origData["enabled"].val        = this.getEventEnableMask()  
    this.origData["pt"].val             = this.getCounterSetablePointString() 
    this.origData["reset_alert"].val    = this.isResetCounterAfterNotification
    this.origData["zid"].val            = `${this.increaseZoneId} ${this.decreaseZoneId}`

  }

  getCounterSetablePointString = ( ) => {
    let setablePointStringTokens = this.getSetablePointString().split(' ') 
    return `${setablePointStringTokens[0]} ${setablePointStringTokens[1]} 0 0 0 0 0 0`
  }

  static getSetableObject = ( colorValue, name, id, isCorridor ) => {
    
    let ptStr = "1620 1152 0 0 0 0 0 0";
    if(isCorridor) ptStr = "800 1982 0 0 0 0 0 0";
    
    let origData = {
      "active"     : {"type": "BOOL"  , "val": true},
      "d_color"    : {"type": "UINT"  , "val": colorValue},
      "e_value"    : {"type": "INT"   , "val": 100},
      "enabled"    : {"type": "UINT"  , "val": 16384},
      "id"         : {"type": "INT"   , "val": id},
      "name"       : {"type": "STRING", "val": name},
      "pt"         : {"type": "STRING", "val": ptStr},
      "reset_alert": {"type": "BOOL"  , "val": false},
      "zid"        : {"type": "STRING", "val": "-1 -1"}
  }

    let counterInfo = {
      origData    : origData,
      id          : origData["id"].val,
      active      : origData["active"].val,
      d_color     : origData["d_color"].val,
      enabled     : origData["enabled"].val,
      name        : origData["name"].val,
      pt          : origData["pt"].val,
      zid         : origData["zid"].val,
      e_value     : origData["e_value"].val,
      reset_alert : origData["reset_alert"].val
  }

  return new SetableCounter( counterInfo )
}

}