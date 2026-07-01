import SetableZone from "../SetableZone.js"
import ObejctDetectEvent, { DETECT_EVENT_KEY, DETECT_EVENT_TYPE } from "../../ObjectDetectEvent.js"
import zone_type from "../../../../../values/zone_type.js"
import Area from "../../../../../drawable/ai_object/ruleobject/zone/Area.js"
import { getAreaDrawableDefaultConf } from "../../../../../values/drawable_default_conf.js"
import rule_type from "../../../../../values/rule_type.js"
import SetableRule from "../../SetableRule.js"
import { lang } from "../../../../../language/Language.js"
import { jsonHardCopy } from "../../../../../common/CommonFunc.js"
import {getDeviceData} from "../../../../../non_activex_player/options/DeviceOption.js"

export default class SetableArea extends SetableZone{
  type = "SetableArea"

  ruleType = rule_type.AREA
  zoneType = zone_type.AREA

  constructor( areaInfo ){
    super( areaInfo )
    
    this.eventMap.set( DETECT_EVENT_KEY.LOITERED,  new ObejctDetectEvent({ eventType : DETECT_EVENT_TYPE.get( DETECT_EVENT_KEY.LOITERED  ), title : lang("VCA-LOITERING"), enable : false, interval : 5 } ) ) 
    this.eventMap.set( DETECT_EVENT_KEY.ENTER,     new ObejctDetectEvent({ eventType : DETECT_EVENT_TYPE.get( DETECT_EVENT_KEY.ENTER     ), title : lang("VCA-ENTER")    , enable : false, interval : 5 } ) )
    this.eventMap.set( DETECT_EVENT_KEY.EXIT,      new ObejctDetectEvent({ eventType : DETECT_EVENT_TYPE.get( DETECT_EVENT_KEY.EXIT      ), title : lang("VCA-EXIT")     , enable : false, interval : 5 } ) )
    this.eventMap.set( DETECT_EVENT_KEY.INTRUSION, new ObejctDetectEvent({ eventType : DETECT_EVENT_TYPE.get( DETECT_EVENT_KEY.INTRUSION ), title : lang("Intrusion"), enable : false, interval : 5 } ) )
    this.eventMap.set( DETECT_EVENT_KEY.STOPPED,   new ObejctDetectEvent({ eventType : DETECT_EVENT_TYPE.get( DETECT_EVENT_KEY.STOPPED   ), title : lang("VCA-STOPPED")  , enable : false, interval : 5 } ) )
    
    this.setEventEnable( areaInfo.enabled )
    this.setEventInterval( areaInfo.time_sarlf )
    
  }

  drawableChangedCallback = ( drawableEvent ) => {
    this.drawableObject.vertexList
  }

  getDrawableObject = ( canvasWidth ,canvasHeight, isControllObject ) => {
    if( this.drawableObject ){
      this.drawableObject.vertexList = this.getBasedPointList( canvasWidth ,canvasHeight )
    }else{
      const conf = getAreaDrawableDefaultConf()
      conf.title = this.name
      conf.style.color = this.displayColor 
      conf.vertexLimit = SetableArea.vertexLimit
      conf.ratedVertexList = jsonHardCopy( this.ratePointList )
      conf.vertexList = this.getBasedPointList( canvasWidth ,canvasHeight )
      this.drawableObject = new Area( conf )
    }
    this.drawableObject.setControllable( isControllObject )

    return this.drawableObject
  }

  drawableObjectPositionChanged = ( canvasWidth , canvasHeight ) => {
    
    this.setRatePointList( this.drawableObject.vertexList, canvasWidth ,canvasHeight )
    
  }


  static vertexLimit = 16

  static getSetableObject = ( colorValue, name, id, isCorridor ) => {
    
    let deviceOption = getDeviceData()
    let ptStr = "1440 1260 1440 900 2400 900 2400 1260 ";
    if(isCorridor) ptStr = "680 2150 680 1690 1460 1690 1460 2150";

    let origData = {
      "active"        : {"type": "BOOL"  , "val": true},
      "d_color"       : {"type": "UINT"  , "val": colorValue},
      "enabled"       : {"type": "UINT"  , "val": 1048576},
      "f_class"       : {"type": "UINT"  , "val": 0},
      "f_colorsens"   : {"type": "UINT"  , "val": 16777471},
      "f_size"        : {"type": "STRING", "val": "0 0 0 0"},
      "f_speed"       : {"type": "STRING", "val": "0 0"},
      "id"            : {"type": "INT"   , "val": id},
      "name"          : {"type": "STRING", "val": name},
      "npts"          : {"type": "UINT"  , "val": 4},
      "pt"            : {"type": "STRING", "val": ptStr},
      "time_sarlf"    : {"type": "STRING", "val": "30 0 5 30 0"},   
      "type"          : {"type": "UINT"  , "val": 1},
      "sensitivity"   : {"type": "UINT"  , "val": 0},
      "c_threshold"   : {"type": "UINT"  , "val": 1},
      "all_detect_obj": {"type": "BOOL"  , "val": true},
      "interest_obj"  : {"type": "STRING", "val": "person,car,bike"}
    }

    if( deviceOption?.type === "VIDECON" ){
      origData["c_threshold"].val = 50
    }

    let zoneInfo = {
      origData        : origData,
      id              : origData["id"].val,
      active          : origData["active"].val,
      d_color         : origData["d_color"].val,
      enabled         : origData["enabled"].val,
      name            : origData["name"].val,
      pt              : origData["pt"].val,
      type            : origData["type"].val,
      interest_obj    : origData["interest_obj"].val,
      all_detect_obj  : origData["all_detect_obj"].val,
      npts            : origData["npts"].val,
      time_sarlf      : origData["time_sarlf"].val,
      sensitivity     : origData["sensitivity"].val,
      c_threshold     : origData["c_threshold"].val,
      f_class         : origData["f_class"].val,
      f_colorsens     : origData["f_colorsens"].val,
      f_size          : origData["f_size"].val,
      f_speed         : origData["f_speed"].val
  }

  return new SetableArea( zoneInfo )
}
  

  
}
