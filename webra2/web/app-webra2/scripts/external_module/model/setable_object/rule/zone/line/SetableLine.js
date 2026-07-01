import SetableZone from "../SetableZone.js"
import ObejctDetectEvent, { DETECT_EVENT_KEY, DETECT_EVENT_TYPE } from "../../ObjectDetectEvent.js"
import zone_type from "../../../../../values/zone_type.js"
import rule_type from "../../../../../values/rule_type.js"
import { getLineDrawableDefaultConf } from "../../../../../values/drawable_default_conf.js"
import ArrowLine from "../../../../../drawable/ai_object/ruleobject/zone/ArrowLine.js"
import Point from "../../../../../drawable/Point.js"
import { lang } from "../../../../../language/Language.js"
import {getDeviceData} from "../../../../../non_activex_player/options/DeviceOption.js"

export default class SetableLine extends SetableZone{
  type = "SetableLine"

  ruleType = rule_type.LINE
  zoneType = zone_type.LINE

  
  
  constructor( lineInfo ){
    super( lineInfo )

    
    this.eventMap.set( DETECT_EVENT_KEY.DIR_POS,  new ObejctDetectEvent( { eventType : DETECT_EVENT_TYPE.get( DETECT_EVENT_KEY.DIR_POS ) , title : lang("FORWARD DIRECTION"), enable : false, interval : 5 } ) )
    this.eventMap.set( DETECT_EVENT_KEY.DIR_NEG,  new ObejctDetectEvent( { eventType : DETECT_EVENT_TYPE.get( DETECT_EVENT_KEY.DIR_NEG ) , title : lang("REVERSE DIRECTION"), enable : false, interval : 5 } ) )
    
  
    this.setEventEnable( lineInfo.enabled )
    this.setEventInterval( lineInfo.time_sarlf )
  }


  getDrawableObject = ( canvasWidth ,canvasHeight, isControllObject ) => {
    if( this.drawableObject ){
      let pointList = this.getBasedPointList( canvasWidth ,canvasHeight )
      this.drawableObject.startPoint = pointList[0]
      this.drawableObject.endPoint = pointList[1]
    }else{

      const conf = getLineDrawableDefaultConf()
      conf.title = this.name
      conf.style.color = this.displayColor 
  
      let pointlist = this.getBasedPointList( canvasWidth ,canvasHeight )
      conf.startPoint     = pointlist[0]
      conf.endPoint       = pointlist[1]
      conf.rateStartPoint = new Point( this.ratePointList[0].x, this.ratePointList[0].y )
      conf.rateEndPoint   = new Point( this.ratePointList[1].x, this.ratePointList[1].y )

      this.drawableObject = new ArrowLine( conf )
    }

    this.drawableObject.setControllable( isControllObject )

    return this.drawableObject
  }

  drawableObjectPositionChanged = ( canvasWidth, canvasHeight ) => {
    const pointList = [ this.drawableObject.startPoint , this.drawableObject.endPoint ]
    this.setRatePointList( pointList, canvasWidth, canvasHeight )
  }

  static getSetableObject = ( colorValue, name, id, isCorridor ) => {
    
    let deviceOption = getDeviceData()
    let ptStr = "1440 1260 2400 900";
		if (isCorridor) ptStr = "680 2150 1460 1690";

    let origData = {
      "active"        : {"type": "BOOL"  , "val": true},
      "d_color"       : {"type": "UINT"  , "val": colorValue},
      "enabled"       : {"type": "UINT"  , "val": 1},
      "f_class"       : {"type": "UINT"  , "val": 0},
      "f_colorsens"   : {"type": "UINT"  , "val": 16777471},
      "f_size"        : {"type": "STRING", "val": "0 0 0 0"},
      "f_speed"       : {"type": "STRING", "val": "0 0"},
      "id"            : {"type": "INT"   , "val": id},
      "name"          : {"type": "STRING", "val": name},
      "npts"          : {"type": "UINT"  , "val": 2},
      "pt"            : {"type": "STRING", "val": ptStr},
      "time_sarlf"    : {"type": "STRING", "val": "0 0 0 0 0"},   
      "type"          : {"type": "UINT"  , "val": 0},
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

  return new SetableLine( zoneInfo )
}
}
