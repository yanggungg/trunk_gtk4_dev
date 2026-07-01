import SetableZone from "../model/setable_object/rule/zone/SetableZone.js"
import SetableArea from "../model/setable_object/rule/zone/area/SetableArea.js"
import SetableCounter from "../model/setable_object/rule/counter/SetableCounter.js"
import SetableLine from "../model/setable_object/rule/zone/line/SetableLine.js"
import Point from "../drawable/Point.js"
import zone_type from "../values/zone_type.js"
import { createElem } from "../common/CommonFunc.js"
import AIDeviceRuleObject from "../drawable/ai_object/ruleobject/AIDeviceRuleObject.js"
import SetableOsdOption from "../model/setable_object/option/SetableOsdOption.js"
import SetableEngineOption from "../model/setable_object/option/SetableEngineOption.js"
import SetableObject from "../model/setable_object/SetableObject.js"
import { DETECT_EVENT_KEY, DETECT_EVENT_TYPE } from "../model/setable_object/rule/ObjectDetectEvent.js"
import { lang } from "../language/Language.js"

const EVENT_SOURCE_TYPE = {
    AI_DEVICE : 0,
    RECORDER : 1
}

const completeRecorderRuleEvent = ( 
    ruleEvent, 
    eventData, 
    ruleObjectList,
    getLog = null,
    doWithAnnotation = ( ruleObject, annotation ) => {}
) => {
    let ruleObject = null
    eventData.metadata.annotations.forEach( ( annotation ) => {
        ruleObject = ruleObjectList.find( ( ruleObject ) => { return ( ruleObject instanceof SetableObject ) ? ( ruleObject.id == annotation.rule_id ) : false }) 
        doWithAnnotation( annotation )
        if( ruleObject ){
            ruleEvent.activeRuleList.push( ruleObject )
            if( getLog ){
                ruleEvent.logList.push(
                    {
                        timestamp : ruleEvent.timestamp,
                        message : getLog( ruleObject, annotation )
                    }
                )
            }
        }
        if( annotation.count != undefined ){
            ruleEvent.count = annotation.count
        }
    })
}

const makeRecursiveObjectXml = ( keyStr, obj, xmlArr  ) => {
    if( Array.isArray( obj ) ){
        for( let idx in obj ){
            if( obj[idx] != undefined ){
                makeRecursiveObjectXml( `${keyStr}${idx}` , obj[idx], xmlArr )
            }
        }
    }
    else if( typeof( obj ) === 'object' ){
        if( ( obj["type"] != undefined ) && ( obj["val"] != undefined ) ){
            // hit
            let val = obj["val"]
            switch( obj["type"] ){
                case 'BOOL' :
                    val = obj["val"] ? 1 : 0 
                    break
                default :
                    break
            }
            xmlArr.push( `<item key="${keyStr}" type="${obj.type}" val="${val}" />`)
            return 
        }else{
            Object.keys( obj ).forEach( ( key ) => {
                makeRecursiveObjectXml( `${keyStr === "" ? "" : `${keyStr}.`}${key}` , obj[key], xmlArr )
            })
        }
    }

}

export class CompareField{
    origField
    newValue

    constructor( origField , newValue ){
        this.origField = origField
        this.newValue = newValue
    }

    typeCheck = () => {
        let check = true 
        switch ( this.origField.type ) {
            case "BOOL" :
                check = ( this.newValue === true || this.newValue === false )
                break
            case "UINT" :
                check = ( typeof( this.newValue ) === 'number' && this.newValue >= 0 && Math.floor( this.newValue) ===  this.newValue )
                break
            case "INT" :
                check = ( typeof( this.newValue ) === 'number' && Math.floor( this.newValue) ===  this.newValue )
                break
            case "STRING" :
                check = ( typeof( this.newValue ) === 'string' )
                break
        }

        if( !check ){
            throw new Error( `${this.newValue} type is not matched`)
        }
    }

}

class AIDataHandler{

     cloneObject = (obj) => {
        return JSON.parse(JSON.stringify(obj));
      }
  
     parseAiSetupXmlToJSON = ( base64encodedXml ) => {
        // let xml         = Buffer.from( base64encodedXml, 'base64' ).toString();
        const dvabxObject = {}
        const arrItems    = atob( base64encodedXml ).split("\n")
        const charset     = XMLConverter.charsets["utf_8"]
        const codec       = XMLConverter.codecs["none"]
      
        function valToTypeVal(type, val){
          switch( type ){
            case "BOOL"  :
              return val=="1" 
            case "UINT"  :
            case "INT"   :
              return parseInt(val)
            case "STRING":
              return codec.decode(val, charset)
            default      :
              return val
          }
        }
        let regArrayFormmatField =/^\D+\d+$/
        for( let i = 1; i < arrItems.length - 2; i++ ){ // added "" item result of '\n' parsing 
          let tmpDom             = createElem( arrItems[i] )[0]
          let attrs              = tmpDom.attributes
          let keySepArr          = attrs["key"].value.split(".")
          let targetObject       = dvabxObject
          let isArrayFormatField = false
      
          for( let j in keySepArr ){
            let fieldName  = keySepArr[j]
            let fieldIndex = 0
            
            isArrayFormatField = regArrayFormmatField.test(keySepArr[j])
            if( isArrayFormatField ){
              fieldIndex = parseInt(fieldName.replace(/[^0-9]/g,''))
              fieldName  = fieldName.replace(/[0-9]/g,'')
            }
      
      
            if( j != keySepArr.length-1 ){
              if( isArrayFormatField ){
      
                if( targetObject[fieldName] == undefined ){
                  targetObject[fieldName] = new Array()
                }
                targetObject = targetObject[fieldName]
      
                if( targetObject[fieldIndex] != undefined ){
                  targetObject = targetObject[fieldIndex]
                }else{
                  targetObject[fieldIndex] = {}
                  targetObject = targetObject[fieldIndex]
                }
      
              }else{
      
                if( targetObject[fieldName] != undefined ){
                    targetObject = targetObject[fieldName]
                }else{
                    targetObject[fieldName] = {}
                    targetObject = targetObject[fieldName]
                }
      
              }
            }else{
              targetObject[fieldName] = {
                val : valToTypeVal(attrs["type"].value, attrs["val"].value),
                type : attrs["type"].value // For make xml 
              }
            }
          }
          
        }

        // DB save client fault defence code
        let ruleArr = dvabxObject.cam.dvabx.rule.R

        let rule = null
        
        for( let ruleIdx in ruleArr ){
            if( !ruleArr[ruleIdx] ){ continue }
            rule = ruleArr[ruleIdx]
            break
        }
        
        
        rule.Z.forEach( ( zoneData ) => {
            // BUG : Empty zone db field "all_detect_obj" diffrent each others( some true some false )
            // Treat : Make same all empty zones all_detect_obj field value to false
            if( zoneData.id === undefined ){
                zoneData.all_detect_obj.val = false
            }else{
                // BUG : pt string diffrent each others ( some add white space to end or not )
                // Treat : Make same all not
                zoneData.pt.val = zoneData.pt.val.trim()
            }  
        })

        rule.C?.forEach( ( counterData ) => {
            if( counterData.id ){
                // BUG : pt string diffrent each others ( some add white space to end or not )
                // Treat : Make same all not
                counterData.pt.val = counterData.pt.val.trim()
            }
        })

        

    
        return dvabxObject;
    }

     parseAiSetupJSONtoXml = ( json ) => {
        const xmlArr = []
        xmlArr.push( "<dvabx>")
        makeRecursiveObjectXml( "", json, xmlArr )
        xmlArr.push( "</dvabx>")
        
        return xmlArr.join("\r\n")
    }

     compareAIFieldList = ( compareFieldList = [ new CompareField() ] ) => {
        for( let field of compareFieldList ){
            field.typeCheck()
            if( field.origField.val != field.newValue ) return false
        }

        return true
    }

     convertAnnotationListToMetaBoxList = ( annotaionList , active, sourceType ) => {
        const metaBoxList = []
        if( !annotaionList ){ return metaBoxList }

        annotaionList.forEach( ( metaAnnotation ) => {
            let metaBoxInfo = null 
            switch( sourceType ){
                case EVENT_SOURCE_TYPE.AI_DEVICE : 
                    metaBoxInfo = {
                        id        : metaAnnotation["track_id"],
                        class     : lang( metaAnnotation.class ),
                        score     : metaAnnotation.score,
                        box       : { 
                            left   : metaAnnotation.bbox.x0, 
                            top    : metaAnnotation.bbox.y0, 
                            right  : metaAnnotation.bbox.x1, 
                            bottom : metaAnnotation.bbox.y1 
                        }
                    }
                break
                case EVENT_SOURCE_TYPE.RECORDER : 
                default :
                    metaBoxInfo = {
                        id        : metaAnnotation["track_id"],
                        class     : lang( metaAnnotation.class ),
                        score     : metaAnnotation.score,
                        box       : { 
                            left   : metaAnnotation.bbox[0], 
                            top    : metaAnnotation.bbox[1], 
                            right  : metaAnnotation.bbox[2], 
                            bottom : metaAnnotation.bbox[3] 
                        }
                    }
                break
            }
            metaBoxInfo.active = active 
            metaBoxList.push( metaBoxInfo )
          }
        )

        return metaBoxList
    }

     convertEventDataToAIDeviceRuleEvent = ( eventData, ruleObjectList ) => {
        
        const codec = XMLConverter.codecs["none"]
        const charset = XMLConverter.charsets["utf_8"]
        const brokenStringReallocation = ( object, key ) => {
            if( !( object && typeof( object[key] ) == 'string' ) ){ return false }

            const conveted = codec.decode( object[key], charset )
            if( conveted != "invalid input" ){
                object[key] = conveted
            }
        }
        
        const ruleEvent = {
            "_nvr_channel" : eventData["_nvr_channel"], // unknown 
            source : eventData.source, // unknown
            topic : eventData.topic,
            timestamp : eventData.timestamp,
            activeMetaBoxList : [],
            activeRuleList : [],
            logList : [],
            eventKeyList : []
        } 

        let aiDeviceEventData = eventData.eventdata 

        // preprocess for character encoding
        brokenStringReallocation( eventData.eventdata.event_info, "title" )
        brokenStringReallocation( eventData.eventdata.event_info, "description" )
        brokenStringReallocation( eventData.eventdata.trigger_info, "rule_name" )
        brokenStringReallocation( eventData.eventdata.trigger_info, "trigger_name" )
        
        switch( eventData.topic ){
            case "RuleEngine/Event/Intrusion":
            default :
                ruleEvent.activeMetaBoxList = this.convertAnnotationListToMetaBoxList( aiDeviceEventData.trigger_info.object_list, false/* No reason, just same width local UI */, EVENT_SOURCE_TYPE.AI_DEVICE )
                
                if( aiDeviceEventData.trigger_info.object_list ){
                    aiDeviceEventData.trigger_info.object_list.forEach( ( detectedObject ) => {
                        
                        if( detectedObject.direction ) { // usecase unknown 
                            parseInt( detectedObject.direction )
                        }
                        ruleEvent.logList.push( {
                            timestamp : ruleEvent.timestamp,
                            message : `${aiDeviceEventData.event_info.caption},${aiDeviceEventData.event_info.title}`
                        })
    
                    } )
                }

                let aiDeviceRule = ruleObjectList.find( ( aiDeviceRule ) => { 
                    return ( aiDeviceRule.name == aiDeviceEventData.trigger_info.trigger_name ) 
                    && ( aiDeviceRule.eventType == aiDeviceEventData.trigger_info.trigger_type )
                } )
                if( aiDeviceRule ){
                    ruleEvent.activeRuleList.push( aiDeviceRule )
                }

                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.GENERIC )
                
                break
        }

        return ruleEvent
        

    }

     convertEventDataToRecorderRuleEvent = ( eventData, setableRuleInfo ) => {
        
        const ruleEvent = {
            source : eventData.source, // unknown
            topic : eventData.topic,
            timestamp : eventData.timestamp,
            activeMetaBoxList : [],
            activeRuleList : [],
            logList : [],
            count : null,
            eventKeyList : []
        } 

        switch( eventData.topic ){
            case "RuleEngine/LoiteringDetector/ObjectIsStopped":
                ruleEvent.activeMetaBoxList = this.convertAnnotationListToMetaBoxList( eventData.metadata.annotations, true, EVENT_SOURCE_TYPE.RECORDER )
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableZoneList,
                    ( zone, annotation ) => { return `${ zone.name },${lang(" Event ")} : ${ zone.eventMap.get( DETECT_EVENT_KEY.STOPPED ).title }, ${lang( "OBJECT" )}:${ lang( annotation.class ) }` }
                )
                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.STOPPED )
                break
            case "RuleEngine/LoiteringDetector/ObjectIsRemoved":
                ruleEvent.activeMetaBoxList = this.convertAnnotationListToMetaBoxList( eventData.metadata.annotations, true, EVENT_SOURCE_TYPE.RECORDER )
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableZoneList,
                    ( zone, annotation ) => { return `${ zone.name },${lang(" Event ")} : ${ zone.eventMap.get( DETECT_EVENT_KEY.REMOVED ).title }, ${lang( "OBJECT" )}:${ lang( annotation.class ) }` }
                )
                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.REMOVED )
                break
            case "RuleEngine/LoiteringDetector/ObjectIsLoitering":
                ruleEvent.activeMetaBoxList = this.convertAnnotationListToMetaBoxList( eventData.metadata.annotations, true, EVENT_SOURCE_TYPE.RECORDER )
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableZoneList,
                    ( zone, annotation ) => { return `${ zone.name },${lang(" Event ")} : ${ zone.eventMap.get( DETECT_EVENT_KEY.LOITERED ).title }, ${lang( "OBJECT" )}:${ lang( annotation.class ) }` }
                )
                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.LOITERED )
                break
            case "RuleEngine/FieldDetector/IntrusionDetection":
                ruleEvent.activeMetaBoxList = this.convertAnnotationListToMetaBoxList( eventData.metadata.annotations, true, EVENT_SOURCE_TYPE.RECORDER )
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableZoneList,
                    ( zone, annotation ) => { return `${ zone.name },${lang(" Event ")} : ${ zone.eventMap.get( DETECT_EVENT_KEY.INTRUSION ).title }, ${lang( "OBJECT" )}:${ lang( annotation.class ) }` }
                )
                break
            case "RuleEngine/FieldDetector/IllegalParking":
                ruleEvent.activeMetaBoxList = this.convertAnnotationListToMetaBoxList( eventData.metadata.annotations, true, EVENT_SOURCE_TYPE.RECORDER )
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableZoneList,
                    ( zone, annotation ) => { return `${ zone.name },${lang(" Event ")} : ${ zone.eventMap.get( DETECT_EVENT_KEY.INTRUSION ).title }, ${lang( "OBJECT" )}:${ lang( annotation.class ) }` }
                )
                break
            case "RuleEngine/LineDetector/Crossed":
                ruleEvent.activeMetaBoxList = this.convertAnnotationListToMetaBoxList( eventData.metadata.annotations, true, EVENT_SOURCE_TYPE.RECORDER )
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableZoneList,
                    ( zone, annotation ) => { return `${ zone.name },${lang(" Event ")} : ${ zone.eventMap.get( annotation.direction == "Left" ? DETECT_EVENT_KEY.DIR_POS : DETECT_EVENT_KEY.DIR_NEG ).title  }, ${lang( "OBJECT" )}:${ lang( annotation.class ) }` },
                    ( annotation ) => {
                        switch( annotation.direction ){
                            case "Left" :  
                                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.DIR_POS )
                                break
                            default :
                                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.DIR_NEG )
                                break
                        }
                    }
                )
                break
            case "RuleEngine/FieldDetector/ObjectsInside":
                ruleEvent.activeMetaBoxList = this.convertAnnotationListToMetaBoxList( eventData.metadata.annotations, true, EVENT_SOURCE_TYPE.RECORDER )
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableZoneList,
                    ( zone, annotation ) => { 
                        let eventKey = null
                        switch( annotation.is_inside ){
                            case 0 : 
                                eventKey = DETECT_EVENT_KEY.EXIT
                                break
                            case 1 :
                                eventKey = DETECT_EVENT_KEY.ENTER
                                break
                            case 2 :
                                eventKey = DETECT_EVENT_KEY.INTRUSION
                                break
                        }
                        return `${ zone.name },${lang(" Event ")} : ${ zone.eventMap.get( eventKey ).title }, ${lang( "OBJECT" )}:${ lang( annotation.class ) }` 
                        
                        
                    },
                    ( annotation ) => {
                        switch( annotation.is_inside ){
                            case 0 : 
                                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.EXIT )
                                break
                            case 1 :
                                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.ENTER )
                                break
                            case 2 :
                                ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.INTRUSION )
                                break
                        }
                    }
                )
                break
              case "RuleEngine/CountAggregation/CounterEvent":
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableCounterList
                    ,( counter, annotation ) => { return `${ counter.name },${lang(" Event ")} : ${ counter.eventMap.get( DETECT_EVENT_KEY.COUNTER ).title }` }
                    ,( annotation ) => {
                        ruleEvent.eventKeyList.push( DETECT_EVENT_KEY.COUNTER )
                    }
                )
                break
                  
              case "RuleEngine/CountAggregation/Counter":
                completeRecorderRuleEvent(
                    ruleEvent, eventData, setableRuleInfo.setableCounterList
                    // ,( counter, annotation ) => { return `${ counter.name },${lang(" Event ")} : ${ "CounterAggregation" },${"Count"} : ${annotation.count}` }
                )
                break
        }

        return ruleEvent
         
    }

     getRecorderSetableRuleObjectList = ( base64EncodedSetupXmlString ) => {
        return this.getSetableRuleObjectList(
            this.parseAiSetupXmlToJSON( base64EncodedSetupXmlString )
        )
    }

     getAiDeviceDrawableRuleObjectList = ( aiDeviceRuleData ) => {
        /**
         {
            "0": {
                "event_type": "Intrusion",
                "name": "[채널 1]침입 감지-01",
                "points": {
                    "0": {
                        "x": 0.008750000037252903,
                        "y": 0.0022219999227672815
                    },
                    ... last point same first point
                }
            },
            "count": 1
        }
         */

        const aiDeviceRuleObjectList = []
        const style = {
            color : 'yellow', 
            font : {
                size : '2vh',
                weight : 'bold',
                borderColor : 'white'
            }
        }

        for( let i = 0 ; i < aiDeviceRuleData["count"]; i++ ){
            // aiDeviceRuleData[i]["event_type"]  // nothing
            let j = 0, point = null
            const rateVertexList = []
            while( point = aiDeviceRuleData[i]["points"][j++] ) {
                rateVertexList.push( new Point( point.x, point.y ) )
            }

            aiDeviceRuleObjectList.push ( new AIDeviceRuleObject({
                style : style,
                eventType : aiDeviceRuleData[i]["event_type"],
                name : aiDeviceRuleData[i]["name"],
                title : aiDeviceRuleData[i]["name"],
                rateVertexList : rateVertexList
            }) )
        }

        return aiDeviceRuleObjectList
    }

     updateRuleObjectList = ( ruleListInfo = {
        setableZoneList     : [], // rule id indexed rule object list
        setableCounterList  : [], // rule id indexed rule object list
        zoneLimit    : 16,
        counterLimit : 16,
        ruleData     : null
    }) => {

        
        let saveZoneList = []
        let saveCounterList = []

        // shift 
        ruleListInfo.setableZoneList.forEach( ( setableZone ) => {
            if( setableZone ){
                saveZoneList.push( setableZone.origData ) 
            }
        })

        // shift 
        ruleListInfo.setableCounterList.forEach( ( setableCounter ) => {
            if( setableCounter ){
                saveCounterList.push( setableCounter.origData )
            }
        })

        let ruleArr = ruleListInfo.ruleData.cam.dvabx.rule.R

        let rule = null
        
        for( let ruleIdx in ruleArr ){
            if( !ruleArr[ruleIdx] ){ continue }
            rule = ruleArr[ruleIdx]
            break
        }

        rule.nzones.val = saveZoneList.length
        rule.ncounters.val = saveCounterList.length

        // zone additional condition : maintain full array
        for( let idx = saveZoneList.length - 1 ; idx < ruleListInfo.zoneLimit; idx++ ){
            if( !saveZoneList[ idx ] ){
                // ADD EMPTY SAVE DB
                saveZoneList.push( {
                    all_detect_obj :{val:false, type:"BOOL"  },
                    interest_obj : { val:""   ,type:"STRING"   }
                })
            }
        }

        rule.Z = saveZoneList
        rule.C = saveCounterList

    }

     getSetableRuleObjectList = ( ruleData ) => {
        // Raw Rule Setup Object struct 
        /*
            cam {
                dvabx : {
                    cfg
                    rule [ * converting target ] : {
                        R : []
                    }
                    opt
                    calib
                    face
                    plateno
                }
            }
        */
        let ruleArr = ruleData.cam.dvabx.rule.R
        let setableRuleObjectList = []
        
        let rule = null
        
        for( let ruleIdx in ruleArr ){
            if( !ruleArr[ruleIdx] ){ continue }
            rule = ruleArr[ruleIdx]
            break
        }
             
        let zoneArray = rule.Z
        for ( let i in [ ...Array( rule.nzones.val ).keys() ] ){
            /**
                "id"            : int,
                "active"        : boolean,
                "d_color"       : uint, // (cntrlist[i].color[0]) |(cntrlist[i].color[1] << 8)|(cntrlist[i].color[2] << 16) 0xF00, 0x0F0, 0x00F  bitmasking
                "name"          : string,
                "enabled"       : enable,
                "pt"            : string,
                "type"          : uint,
                "interest_obj"  : string
                "all_detect_obj": boolean,
                "sensitivity"   : uint,
                "c_threshold"   : uint,
                "time_sarlf"    : string,
                "f_class"       : uint,
                "f_colorsens"   : uint,
                "f_size"        : string,
                "f_speed"       : string,
                "npts"          : uint,
                */
            let zoneInfo = {
                origData        : zoneArray[i],
                id              : zoneArray[i]["id"].val,
                active          : zoneArray[i]["active"].val,
                d_color         : zoneArray[i]["d_color"].val,
                enabled         : zoneArray[i]["enabled"].val,
                name            : zoneArray[i]["name"].val,
                pt              : zoneArray[i]["pt"].val,
                type            : zoneArray[i]["type"].val,
                interest_obj    : zoneArray[i]["interest_obj"].val,
                all_detect_obj  : zoneArray[i]["all_detect_obj"].val,
                npts            : zoneArray[i]["npts"].val,
                time_sarlf      : zoneArray[i]["time_sarlf"].val,
                sensitivity     : zoneArray[i]["sensitivity"].val,
                c_threshold     : zoneArray[i]["c_threshold"].val,
                f_class         : zoneArray[i]["f_class"].val,
                f_colorsens     : zoneArray[i]["f_colorsens"].val,
                f_size          : zoneArray[i]["f_size"].val,
                f_speed         : zoneArray[i]["f_speed"].val
            }
            
            let zone = null
            switch( zoneArray[i]["type"].val ){
                case zone_type.AREA :
                    zone = new SetableArea( zoneInfo )
                    break;
                case zone_type.LINE :
                    zone = new SetableLine( zoneInfo )
                    break;
            }

            setableRuleObjectList.push( zone )
            
        }

        
        let counterArray = rule.C
        for ( let i in [ ...Array( rule.ncounters.val ).keys() ] ){
            /**
                "id"         : int,
                "active"     : boolean,
                "d_color"    : uint,
                "enabled"    : uint,
                "pt"         : string,
                "e_value"    : int,
                "name"       : string,
                "reset_alert": boolean,
                "zid"        : string
                */
            let counter = new SetableCounter({
                origData    : counterArray[i],
                id          : counterArray[i]["id"].val,
                active      : counterArray[i]["active"].val,
                d_color     : counterArray[i]["d_color"].val,
                enabled     : counterArray[i]["enabled"].val,
                name        : counterArray[i]["name"].val,
                pt          : counterArray[i]["pt"].val,
                zid         : counterArray[i]["zid"].val,
                e_value     : counterArray[i]["e_value"].val,
                reset_alert : counterArray[i]["reset_alert"].val
            })
            setableRuleObjectList.push( counter )
        }

        return setableRuleObjectList
    }

     getSetableOptionObject = ( ruleData ) => {
        
        let ruleArr = ruleData.cam.dvabx.opt.R
        let setableOption = {
            osdOption : {},
            engineOption : {}
        }
        
        let option = null
        
        for( let ruleIdx in ruleArr ){
            if( !ruleArr[ruleIdx] ){ continue }
            option = ruleArr[ruleIdx]
            break
        }

        setableOption.osdOption = new SetableOsdOption( {
            origData  : option,
            sw_obj_bb : option["sw_obj_bb"].val,
            sw_obj_id : option["sw_obj_id"].val,
            sw_obj_tr : option["sw_obj_tr"].val,
            sw_rule   : option["sw_rule"].val,
        })

        setableOption.engineOption = new SetableEngineOption( {
            origData            : option,
            track_ref           : option["track_ref"].val,
            en_static_filter    : option["en_static_filter"].val,
            static_filter_sense : option["static_filter_sense"].val
        })

        return setableOption
    }

  }

  
class XMLConverter{
  static charsets = {
    none : {
        name : 'none',
        containsChar : function(c) {
            return false;
        }
    },
    us_ascii : {
        name : 'US-ASCII',
        containsChar : function(c) {
            return c.charCodeAt(0) < 128;
        }
    },
    iso_8859_1 : {
        name : 'ISO-8859-1',
        containsChar : function(c) {
            return c.charCodeAt(0) < 256;
        }
    },
    utf_8 : {
        name : 'UTF-8',
        containsChar : function(c) {
            return true;
        }
    }
  }
  
  static codecs = {
    base64 : {
        printable : 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/',
        supportsNone : false,
        encode : function(input, charset) {
            input = XMLConverter.codecs.none.encode(input, charset);
  
            if (typeof btoa == 'function') {
                let s = btoa(input);
                let output = new Array(Math.ceil(s.length / 76));
                for (let p = 0, k = 0; p < s.length; p += 76) {
                    output[k++] = s.substr(p, 76);
                }
                return output.join('\n');
            }
            let iterations = Math.ceil(input.length * 4 / 3);
            let output = new Array(iterations + Math.ceil(iterations / 76) + 1);
            input += '\0';
            let j = 8, b = input.charCodeAt(0), p = 0, k = 0;
            for (let i = 0; i < iterations; i++) {
                if (j < 6) {
                    b = (input.charCodeAt(p) << 8) + input.charCodeAt(p + 1);
                    p++;
                    j += 2;
                } else {
                    j -= 6;
                }
                output[k++] = this.printable.substr((b >> j) & 0x3F, 1);
                if (i % 76 == 75) {
                    output[k++] = '\n';
                }
            }
            output[k++] = '=='.substr((1 + input.length) % 3);
            return output.join('');
        },
        decode : function(input, charset) {
            let equalCount = input.length - input.search(/={0,2}$/);
            input = input.replace(/(\s|={1,2}$)/g, '');
            let iterations = Math.floor(input.length * 3 / 4);
            let output = new Array(iterations);
            input += '\0';
            let j = 2, d = '', p = 0, k = 0, error = false;
            for (let i = 0; i < iterations; i++) {
                let b1 = this.printable.indexOf(input.charAt(p)) << j;
                let b2 = this.printable.indexOf(input.charAt(p + 1)) >> (6 - j);
                if (b1 == -1 || b2 == -1) {
                  error = 'invalid input at character ' + (b1 == -1 ? p : p + 1);
                }
                output[k++] = String.fromCharCode((b1 + b2) & 0xFF);
                j = j % 6 + 2;
                p += (j == 2 ? 2 : 1);
            }
            // Look for trailing non-zero bits.
            if (!error && p < input.length - 1 && (this.printable.indexOf(input.charAt(p)) << j) & 0xFF) {
              error = 'invalid input (trailing non-zero bits)';
            }
            let expectedEqualCount = (3 - (iterations % 3)) % 3;
            if (!error & equalCount != expectedEqualCount) {
                error = 'invalid input (' + (expectedEqualCount == 0 ? 'no' : expectedEqualCount) + ' trailing "=" expected)';
            }
            if (error) {
              output[k++] = '\n' + error;
            }
            return XMLConverter.codecs.none.decode(output.join(''), charset);
        }
    },
    xml : {
        supportsNone : true,
        encode : function(input, charset) {
            let output = '';
            for (let i = 0; i < input.length; i++) {
                let j = '<>"&\''.indexOf(input.charAt(i));
                if (j != -1) {
                    output += '&' + ['lt', 'gt', 'quot', 'amp', '#39'][j] + ';';
                } else if (!charset.containsChar(input.charAt(i))) {
                    output += '&#' + input.charCodeAt(i) + ';';
                } else {
                    output += input.charAt(i);
                }
            }
            return output;
        },
        decode : function(input, charset) {
          document.createElement("pre").innerHTML = input.replace(/</g, '&lt;')
          return document.createElement("pre").innerText;
        }
    },
    url : {
        supportsNone : true,
        encode : function(input, charset) {
            return charset.name == 'UTF-8' ? encodeURIComponent(input) : escape(input).replace(/\+/g, '%2B');
        },
        decode : function(input, charset) {
            input = input.replace(/\+/g, ' ');
            return charset.name == 'UTF-8' ? decodeURIComponent(input) : unescape(input);
        }
    },
    js : {
        supportsNone : true,
        encode : function(input, charset) {
            let output = '';
            for (let i = 0; i < input.length; i++) {
                let j = '\b\t\n\v\f\r"\'\\'.indexOf(input.charAt(i));
                if (j != -1) {
                    output += '\\' + 'btnvfr"\'\\'.substr(j, 1);
                } else if (input.substr(i, 2) == '</') {
                    output += '<\\/';
                    i++;
                } else if (!charset.containsChar(input.charAt(i))) {
                    if (input.charCodeAt(i) > 255) {
                        output += '\\u' + ('000' + input.charCodeAt(i).toString(16)).right(4);
                    } else {
                        output += '\\x' + ('0' + input.charCodeAt(i).toString(16)).right(2);
                    }
                } else {
                    output += input.charAt(i);
                }
            }
            return output;
        },
        decode : function(input, charset) {
            try {
                return !/([^\\]'|\r|\n)/.test(input)? eval("'" + input + "'") : false;
            } catch(e) {
                return false;
            }
        }
    },
    none : {
        supportsNone : false,
        encode : function(input, charset) {
            let output = [];
            if (charset.name == 'UTF-8') {
                let bytes = 0//string2utf8bytearray(input);
                for (let i = 0; i < bytes.length; i++) {
                    output.push(String.fromCharCode(bytes[i]));
                } 
                return output.join('');
            } else {
                return input.replace(/[^\x00-\xFF]/, '?');
            }
        },
        decode : function(input, charset) {
            if (charset.name != 'UTF-8') {
                return input;
            }
            let output = [];
            for (let i = 0; i < input.length; i++) {
                let c = input.charCodeAt(i);
                if (c <= 0x7F) {
                    output.push(input.substr(i, 1));
                } else if (0xC0 <= c && c <= 0xDF) {
                    let c2 = input.charCodeAt(++i);
                    if (0x80 <= c2 && c2 <= 0xBF) {
                        let o = ((c & 0x1F) << 6) + (c2 & 0x3F);
                        output.push(String.fromCharCode(o));
                    } else {
                        return 'invalid input';
                    }
                } else if (0xE0 <= c && c <= 0xEF) {
                    let c2 = input.charCodeAt(++i);
                    let c3 = input.charCodeAt(++i);
                    if (0x80 <= c2 && c2 <= 0xBF &&
                        0x80 <= c3 && c3 <= 0xBF) {
                        let o = ((c & 0xF) << 12) + ((c2 & 0x3F) << 6) + (c3 & 0x3F);
                        output.push(String.fromCharCode(o));
                    } else {
                        return 'invalid input';
                    }
                } else if (0xE0 <= c && c <= 0xEF) {
                    let c2 = input.charCodeAt(++i);
                    let c3 = input.charCodeAt(++i);
                    let c4 = input.charCodeAt(++i);
                    if (0x80 <= c2 && c2 <= 0xBF &&
                        0x80 <= c3 && c3 <= 0xBF &&
                        0x80 <= c4 && c4 <= 0xBF) {
                        let o = ((c & 7) << 18) + ((c2 & 0x3F) << 12) + ((c2 & 0x3F) << 6) + (c4 & 0x3F);
                        output.push(String.fromCharCode(o));
                    } else {
                        return 'invalid input';
                    }
                } else {
                    return 'invalid input';
                }
            }
            return output.join('');
        }
    }
  }
}

export const aiDataHandler = new AIDataHandler()
