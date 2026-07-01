import Metabox from "../../../../../drawable/ai_object/metaobject/MetaBoxObject.js"
import SetableEngineOption, { TRACKING_BASE, STATIC_FILTER_LEVEL } from "../../../../../model/setable_object/option/SetableEngineOption.js"
import SetableOsdOption from "../../../../../model/setable_object/option/SetableOsdOption.js"

export default class MetaLayerController {
  canvas = null
  context = null
  width = 640
  height = 360

  alpha = 1

  metaBoxMap = {}

  drawOption = {
    showBox : true,
    showId : true,
    showTrackLine : true
  }

  trackingOption = {
    basePoint : TRACKING_BASE.CENTER
  }

  staticObjectFilter = {
    enable : false,
    level : STATIC_FILTER_LEVEL.LOW
  }

  #clearTimeoutId = null


  constructor( option ){
    
    if( !( option && option.canvas && option.canvas instanceof HTMLCanvasElement ) ){
      throw new Error("Invalid canvas")
    }

    Object.keys( option ).forEach( ( key ) => {
      if( option[key] ) this[key] = option[key]
    })

    this.width = this.canvas.width
    this.height = this.canvas.height 
    this.context = this.canvas.getContext("2d");

    this.context.globalAlpha = this.alpha

    setTimeout( () => {
      this.context.clearRect( 0, 0, this.width, this.height )
    }, 1000)
    
  }

  // private
  #redraw = () => {
    this.context.clearRect( 0, 0, this.width, this.height )
    
    const keys = Object.keys( this.metaBoxMap )

    for( const key of keys ){
      const drawable = this.metaBoxMap[ key ] 

      if( drawable.updated ){
        drawable.showBox = this.drawOption.showBox
        drawable.showTitle = this.drawOption.showId
        drawable.showTrackingLine = this.drawOption.showTrackLine
        drawable.trackingBasePoint = this.trackingOption.basePoint
        drawable.enableStaticFilter = this.staticObjectFilter.enable
        drawable.staticFilterLevel = this.staticObjectFilter.level
  
        drawable.draw( this.context )
      }
    }
  }

  // Decide static object box
  #isStaticObject = ( metaInfo ) => {
    // Trun grey and turn off title and tracking
  }

  #kickClear = () => {
    if( this.#clearTimeoutId != null ){
      clearTimeout( this.#clearTimeoutId )
    }
    this.#clearTimeoutId = setTimeout( ( ) => {
      this.context.clearRect( 0, 0, this.width, this.height )
      this.#clearTimeoutId = null
    }, 500 )
  }

  // public
  redraw = () => {
    this.#redraw()
  }

  updateMetaBoxList = ( metaBoxInfoList ) => {
    this.#kickClear()
    // Add or update 
    for( let metaBoxInfo of metaBoxInfoList ){
      metaBoxInfo.box.left   = metaBoxInfo.box.left   * this.width
      metaBoxInfo.box.right  = metaBoxInfo.box.right  * this.width
      metaBoxInfo.box.top    = metaBoxInfo.box.top    * this.height
      metaBoxInfo.box.bottom = metaBoxInfo.box.bottom * this.height

      let metaBox = this.metaBoxMap[ metaBoxInfo.id ]
      if( metaBox ){
        metaBox.update( metaBoxInfo )
      }else{
        metaBox = this.metaBoxMap[ metaBoxInfo.id ] = new Metabox( metaBoxInfo )
      }
    }

    this.#redraw()

    // Delete or disapear or decide static object ?
    const keys = Object.keys( this.metaBoxMap )

    for( const key of keys ){
      const metaBox = this.metaBoxMap[ key ]

      if( this.#isStaticObject( metaBox ) ){
        // condition when metabox static object 
      }
      // metabox not updated then delete 
      if( !metaBox.updated ){ 
        metaBox.notUpdatedCount++
        if( metaBox.notUpdatedCount > 5 ){
          delete this.metaBoxMap[ key ]
        }
      }else{
        // Init update state
        metaBox.updated = false
      }
    }
    
  }

  clearMetaBoxList = () => {
    /* clear meta box drawable and list  */
    this.metaBoxMap = {}
    this.#redraw()
  }

  updateCanvas = ( canvas ) => {
    if( !( canvas && canvas instanceof HTMLCanvasElement ) ){
      throw new Error("Invalid canvas")
    }

    this.canvas = canvas 
    this.width = this.canvas.width
    this.height = this.canvas.height 
    this.context = this.canvas.getContext("2d");

    this.context.globalAlpha = this.alpha
    this.context.lineJoin = 'miter'

    this.#redraw()
  }

  setConfig = ( osdOption = new SetableOsdOption(), engineOption = new SetableEngineOption() ) => {

    this.drawOption.showBox = osdOption.showObjectBox
    this.drawOption.showId = osdOption.showObjectID
    this.drawOption.showTrackLine = osdOption.showObjectTrack

    if ( this.trackingOption.basePoint != engineOption.trackingBasePointType ){
      Object.keys( this.metaBoxMap ).forEach( ( key ) => {
        this.metaBoxMap[key].clearTrack()
      })
      this.trackingOption.basePoint = engineOption.trackingBasePointType
    }

    this.staticObjectFilter.enable = engineOption.enableStaticObjectFilter
    this.staticObjectFilter.level = engineOption.staticObjectFilterLevel

    this.#redraw()

  }

}
