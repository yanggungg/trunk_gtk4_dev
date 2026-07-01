import { aiDataHandler, CompareField } from "../../../../ai_data_handler/AIDataHandler.js"
import zone_type from "../../../../values/zone_type.js"
import { DETECT_EVENT_KEY } from "../ObjectDetectEvent.js"
import SetableRule from "../SetableRule.js"

export default class SetableZone extends SetableRule{
  type = "SetableZone"

  // Area, Counter comon attribute
  zoneType           = zone_type.AREA          // type            : 1
  interestObjectList = ["person","car","bike"] // interest_obj    : "person,car,bike"
  isCheckAllDetectObj= false                   // all_detect_obj  : 1/0
  sensitivity        = 0                       // sensitivity     : 0
  threshold          = 100                     // c_threshold     : 100
  
  filter = null

  // Has interval attribute event key list
  #HAVING_TIME_INTERVAL_EVENT_KEY = [
    DETECT_EVENT_KEY.STOPPED,
    DETECT_EVENT_KEY.ABANDONED,
    DETECT_EVENT_KEY.REMOVED,
    DETECT_EVENT_KEY.LOITERED,
    DETECT_EVENT_KEY.FALL
  ]

  // npts ( point count )
  // time_sarlf( each event interval time )

  constructor( zoneInfo ){
    super( zoneInfo )

    this.interestObjectList = zoneInfo.interest_obj.split(",")
    this.isCheckAllDetectObj = zoneInfo.all_detect_obj
    this.sensitivity      = zoneInfo.sensitivity
    this.threshold        = zoneInfo.c_threshold

    this.filter = new Filter({
      filterClass: zoneInfo.f_class,   
      colorsens  : zoneInfo.f_colorsens,     
      speed      : zoneInfo.f_size, 
      size       : zoneInfo.f_speed 
    })
  }

  setEventInterval = ( intervalListStr/* time_sarlf : stop, abandon, removed, loitering, fall */ ) => {

    // parse interval list ans set interval 
    let timeIntervalList = ( intervalListStr && intervalListStr != "" ) ? intervalListStr.split(" ") : []
    
    this.#HAVING_TIME_INTERVAL_EVENT_KEY.forEach( ( key ) => {
      if( this.eventMap.get( key ) ){
        let interval = 0
        switch( key ){
          case DETECT_EVENT_KEY.STOPPED :
            interval = timeIntervalList[ 0 ]
            break
          case DETECT_EVENT_KEY.ABANDONED :
            interval = timeIntervalList[ 1 ]
            break
          case DETECT_EVENT_KEY.REMOVED :
            interval = timeIntervalList[ 2 ]
            break
          case DETECT_EVENT_KEY.LOITERED :
            interval = timeIntervalList[ 3 ]
            break
          case DETECT_EVENT_KEY.FALL :
            interval = timeIntervalList[ 4 ]
            break
        }
        this.eventMap.get( key ).interval = parseInt( interval )
      }
    })

  }

  getEventIntervalStr = ( ) => {
    let timeIntervalStr = this.origData["time_sarlf"].val
    let timeIntervalList = ( timeIntervalStr && timeIntervalStr != "" ) ? timeIntervalStr.split(" ") : []
    
    this.#HAVING_TIME_INTERVAL_EVENT_KEY.forEach( ( key ) => {
      if( this.eventMap.get( key ) ){
        switch( key ){
          case DETECT_EVENT_KEY.STOPPED :
            timeIntervalList[ 0 ] = this.eventMap.get( key ).interval
            break
          case DETECT_EVENT_KEY.ABANDONED :
            timeIntervalList[ 1 ] = this.eventMap.get( key ).interval
            break
          case DETECT_EVENT_KEY.REMOVED :
            timeIntervalList[ 2 ] = this.eventMap.get( key ).interval
            break
          case DETECT_EVENT_KEY.LOITERED :
            timeIntervalList[ 3 ] = this.eventMap.get( key ).interval
            break
          case DETECT_EVENT_KEY.FALL :
            timeIntervalList[ 4 ] = this.eventMap.get( key ).interval
            break
        }

      }
    })

    return timeIntervalList.join(" ")
  }

  
  compare = () => {
    return aiDataHandler.compareAIFieldList(
      [
        new CompareField( this.origData["active"]        , this.active ),
        new CompareField( this.origData["name"]          , this.name ),
        new CompareField( this.origData["d_color"]       , this.getColorValue() ) ,
        new CompareField( this.origData["enabled"]       , this.getEventEnableMask() ),
        new CompareField( this.origData["time_sarlf"]    , this.getEventIntervalStr() ),
        new CompareField( this.origData["pt"]            , this.getSetablePointString() ),
        new CompareField( this.origData["npts"]          , this.ratePointList.length ),
        new CompareField( this.origData["interest_obj"]  , this.interestObjectList.join(",") ),
        new CompareField( this.origData["all_detect_obj"], this.isCheckAllDetectObj ),
        new CompareField( this.origData["c_threshold"]   , this.threshold ),
        // new CompareField( this.origData["type"] ),
        // new CompareField( this.origData["sensitivity"] ),
        // this.origData["f_class"]
        // this.origData["f_colorsens"]
        // this.origData["f_size"]
        // this.origData["f_speed"]
      ]
    )
    
  }

  save = () => {
    this.origData["active"].val         = this.active 
    this.origData["name"].val           = this.name 
    this.origData["d_color"].val        = this.getColorValue()
    this.origData["enabled"].val        = this.getEventEnableMask() 
    this.origData["time_sarlf"].val     = this.getEventIntervalStr() 
    this.origData["pt"].val             = this.getSetablePointString() 
    this.origData["npts"].val           = this.ratePointList.length 
    this.origData["interest_obj"].val   = this.interestObjectList.join(",") 
    this.origData["all_detect_obj"].val = this.isCheckAllDetectObj 
    this.origData["c_threshold"].val    = this.threshold 

  }

  static ZONE_TYPE = {
    LINE : 0,
    AREA : 1 
  }

}

class Filter{
  filterClass
  colorsens = 2
  color = "#AABBCC"
  speed = { min : 0 , max : 0 }
  size = { 
    min : { width : 0, height : 0 },
    max : { width : 10, height : 10 }
  }

  constructor( filterInfo ){
    // Late work : Parse and allocate

    this.filterClass = filterInfo.fclass
    // ivca_u08_t eclass;		/**< Class type for class filter. */
    this.colorsens = filterInfo.colorsens // 0xFFFFFFFF : 0x[colorsens][R][G][B]
    // ivca_u08_t ecolor[3];	/**< Color value for the color filter, RGB. */
    // ivca_u08_t ecolor_sens;	/**< Sensitivity for the color filter. 0 ~ 2 */
    this.size = filterInfo.size // "size_min.width size_min.height size_max.width size_max.width"
    // ivca_u16_t size_min[2];	/**< Min for size filter. [0]:width, [1]:height. */
    // ivca_u16_t size_max[2];	/**< Max for size filter. [0]:width, [1]:height. */
    this.speed = filterInfo.speed // "min max"
    // ivca_u16_t speed_min;	/**< Min for speed filter. */
    // ivca_u16_t speed_max;	/**< Max for speed filter. */
  }
	
	
}
