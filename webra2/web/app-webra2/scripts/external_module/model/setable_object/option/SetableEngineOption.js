import SetableObject from "../SetableObject.js"


export const TRACKING_BASE = {
  NONE : -1,
  CENTER : 0,
  BOTTOM : 1
}

export const STATIC_FILTER_LEVEL = {
  LOW    : 0,
  MID    : 1,
  HIGH   : 2
}

export default class SetableEngineOption extends SetableObject{
  type = "SetableOsdOption"
  
  // Counter, Zone Object common attributes 
  trackingBasePointType    = TRACKING_BASE.CENTER    // track_ref : UINT
  enableStaticObjectFilter = false                   // en_static_filter : BOOL
  staticObjectFilterLevel  = STATIC_FILTER_LEVEL.HIGH// static_filter_sense : UINT
  
  constructor( engineOptionInfo ){
    super( engineOptionInfo )

    this.trackingBasePointType    = engineOptionInfo["track_ref"]           
    this.enableStaticObjectFilter = engineOptionInfo["en_static_filter"]    
    this.staticObjectFilterLevel  = engineOptionInfo["static_filter_sense"] 

    this.updateListener.addListener( () => {
      this.save()
    })

  }

  save = () => {
    this.origData["track_ref"].val = this.trackingBasePointType   
    this.origData["en_static_filter"].val = this.enableStaticObjectFilter  
    this.origData["static_filter_sense"].val = this.staticObjectFilterLevel
  }

}

