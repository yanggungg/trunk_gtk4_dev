import Point from "../../Point.js"
import DrawableObject from '../../DrawableObject.js'
import { STATIC_FILTER_LEVEL, TRACKING_BASE } from "../../../model/setable_object/option/SetableEngineOption.js"

 const MAX_TRACK_POINT_LIST = 30

 export const STATIC_OBJECT_COLOR = "#DDDDDDAA"

 export default class Metabox extends DrawableObject{
  id = 0
  class = "person"
  score = 0.00
  #trackPointList = new Array()
  #totalTrackPointCount = 0
  #width = 50
  #height = 50 

  updated = false

  showBox = true 
  showTrackingLine = true
  trackingBasePoint = TRACKING_BASE.NONE
  enableStaticFilter = false
  staticFilterLevel = STATIC_FILTER_LEVEL.LOW

  notUpdatedCount = 0

  style = {
    color : '#0000FF', 
    font : {
      size : '10pt',
      weight : '',
      borderColor : ''
    },
    lineWidth : 1,
    pointRadius : 3,
    alpha : 1
   }

   activeStyle = {
    color : '#FF0000', 
    font : {
      size : '10pt',
      weight : '',
      borderColor : ''
    },
    lineWidth : 1,
    pointRadius : 3,
    alpha : 1
   }
  
  constructor( metaBoxConf ){
    super()

    Object.keys( metaBoxConf ).forEach( ( key ) => {
      this[key] = metaBoxConf[key]
    } )
    this.update( metaBoxConf )
  }

  // private

  #addTrackPoint = () => {
    if( this.#trackPointList.length > MAX_TRACK_POINT_LIST ){
      this.#trackPointList.splice( 0 , 1 )
    }
    
    // Add center point of box
    let trackingPoint = new Point(0, 0)

    switch( this.trackingBasePoint ){
      case TRACKING_BASE.NONE : 
        return
      case TRACKING_BASE.BOTTOM :
        trackingPoint.x = ( this.box.left + this.box.right ) / 2 
        trackingPoint.y = this.box.bottom
        break
      case TRACKING_BASE.CENTER :
        trackingPoint.x = ( this.box.left + this.box.right ) / 2 
        trackingPoint.y = ( this.box.top + this.box.bottom )  / 2  
        break
    }
    this.#trackPointList.push( trackingPoint )
    this.#totalTrackPointCount++
  }
  
  #calcSize = () => {
    this.#width  = this.box.right - this.box.left
    this.#height = this.box.bottom - this.box.top
  }

  #staticCondition = ( level, trackingList ) => {
    
    // todo : Add static object conditon by tracking point list and level
    let isStatic = false

    switch( level ) {
      case STATIC_FILTER_LEVEL.LOW :
        break
      case STATIC_FILTER_LEVEL.MID :
        break
      case STATIC_FILTER_LEVEL.HIGH :
        break
    }

    return isStatic
  }

  // public 

  objectDraw = ( context, style ) => {
    if( this.enableStaticFilter ){
      if( this.#staticCondition( this.staticFilterLevel, this.#trackPointList ) ){
        
        this.showTrackingLine = false
        this.showTitle = false
        this.style.color = STATIC_OBJECT_COLOR
        
      }

    }
    // Draw rect 
    if( this.showBox ){
      this.addPath( ( path ) => {
        path.rect( this.box.left, this.box.top, this.#width, this.#height )
  
        context.save()
        context.strokeStyle = style.color
        context.stroke(path)
        context.restore()
      } )
    }

    // Draw track
    if( this.showTrackingLine && this.#trackPointList.length > 0 ){

      this.addPath( ( path ) => {
        
        context.save()
        context.strokeStyle = style.color
  
        path.moveTo( this.#trackPointList[ 0 ].x, this.#trackPointList[ 0 ].y )
        for( let point of this.#trackPointList ){
          path.lineTo( point.x, point.y )
        }
        context.stroke( path )
      })
      
      context.restore()
    }

    // Draw title
    if( this.showBox && this.showTitle ){
      let titlePointX = this.box.left - 5, titlePointY = this.box.top - 5 
  
      titlePointX = titlePointX < 0 ? 0 : titlePointX
      titlePointY = titlePointY < 0 ? 10 : titlePointY
      this.drawTitle( context, new Point( titlePointX , titlePointY ), style )
    }

  }

  calcBox = () => {}

  clearTrack = () => {
    this.#trackPointList = []
  }


  update = ( metaBoxConf ) => {
    this.title = `${ this.class } id:${ this.id } (${ Math.round( this.score * 100 ) }%)`
    this.setBox( metaBoxConf.box )
    if( !this.isActive ){
      this.isActive = metaBoxConf.active 
    }
    this.#calcSize()
    this.#addTrackPoint()

    this.notUpdatedCount = 0

    this.updated = true
  }
}

