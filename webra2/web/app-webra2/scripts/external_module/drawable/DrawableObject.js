import Point from './Point.js'

let id = 1

// reference : https://stackoverflow.com/questions/849211/shortest-distance-between-a-point-and-a-line-segment
function sqr(x) { return x * x }
function dist2(v, w) { return sqr(v.x - w.x) + sqr(v.y - w.y) }
function distToSegmentSquared(p, v, w) {
  var l2 = dist2(v, w);
  if (l2 == 0) return dist2(p, v);
  var t = ((p.x - v.x) * (w.x - v.x) + (p.y - v.y) * (w.y - v.y)) / l2;
  t = Math.max(0, Math.min(1, t));
  return dist2(p, { x: v.x + t * (w.x - v.x),
                    y: v.y + t * (w.y - v.y) });
}
export function distToSegment(p, v, w) { return Math.sqrt(distToSegmentSquared(p, v, w)); }

export const DRAWABLE_PATH_TYPE = {
  VERTEX : 0 ,
  AREA : 1,
  TEXT : 2
}

/* 
RuleObject
* 외부 이벤트에 반응
* context에 자기 자신을 그리다
* title
* title 그리기
*/
export default class DrawableObject{
  objectId = 0

  showTitle = true
  style = {
    color : 'red', 
    font : {
      size : '2vh',
      weight : 'bold',
      borderColor : 'white'
    },
    lineWidth : 2,
    pointRadius : 3,
    alpha : 0.5
  }

  activeStyle = {
    color : 'red', 
    font : {
      size : '2vh',
      weight : 'bold',
      borderColor : 'white'
    },
    lineWidth : 2,
    pointRadius : 3,
    alpha : 0.5
  }

  highlightStyle = {
    color : 'white', 
    font : {
      size : '2vh',
      weight : 'bold',
      borderColor : 'white'
    },
    lineWidth : 5,
    pointRadius : 5,
    alpha : 0.5
  }

  #origStyle 
  
  constructor( ){
    if( new.target === DrawableObject ) {
      throw new TypeError 
    }

    this.objectId = id++

  }

  type = "DrawableObject"

  show  = true
  title = "Title"

  clickedPoint = new Point(0,0)
  // For each object add to this list for click checking manage path 
  path2DList = []
  // For drag bounding
  box = {
    top    : -1,
    left   : -1,
    right  : -1,
    bottom : -1
  }

  activeTimeoutId = null
  
  highlight = false
  maintainHighlight = false

  isActive = false


  beforeMoveCoordState = null 



  
  activeTimeout = ( activeStyle, activeTime, endTimeout ) => {
    
    if( this.activeTimeoutId ){ 
      // kick active state
      clearTimeout( this.activeTimeoutId ) 
      this.activeTimeoutId = null
    }else{
      // activate first time
      this.#origStyle = this.style
      this.style = activeStyle
    } 
    
    this.activeTimeoutId = setTimeout( () => {
      this.activeTimeoutId = null
      this.style = this.#origStyle
      endTimeout() // usally redraw
    }, activeTime )
  }

  drawTitle = ( context, drawPoint, style ) => {
    
    if( this.showTitle ){
      context.beginPath()
      context.save()
      context.font = `${style.font.size} "${style.font.weight}"`
      context.strokeStyle = style.font.borderColor
      context.strokeText( this.title, drawPoint.x, drawPoint.y )
      context.fillStyle = style.color;
      context.fillText( this.title, drawPoint.x, drawPoint.y )
      context.restore()
    }

  }

  addPath = ( completePath ) => { 
    let path = new Path2D()
    completePath( path )
    this.path2DList.push( path )

    return path
  }
  getBox = () => { return this.box }
  setBox = ( box ) => { this.box = box }
  
  draw = ( context ) => {
    if( !this.show ) return 
    
    if( this.highlight || this.maintainHighlight ){
      this.path2DList = []
      this.objectDraw( context, this.highlightStyle )
    }
    
    this.path2DList = []
    this.objectDraw(context,  this.isActive ? this.activeStyle : this.style )
    
    this.calcBox()
    
  }

  // Abstract
  // 주어지는 Context에 자신을 그린다 : context를 가지고있는 주체가 호출해야만 함
  calcBox = () => { throw new Error('calcBox() must be implement.') }
  objectDraw = ( context, style ) => { throw new Error('objectDraw( context, style ) must be implement.') }
  updateDrawPointMatric = ( ratePointList , drawPointList, context ) => {
    throw new Error('updatePointContext( ratePointList , drawPointList, context ) must be implement.')
  }

  updateRatePoint = ( context ) => {
    throw new Error('updateRatePoint( context ) must be implement.')
  }

  getMinimumDistance = ( point, context ) => {
    throw new Error('getMinimumDistance( point, context ) must be implement.')
  }

  saveBeforeMoveState = () => { throw new Error('saveBeforeMoveState( ) must be implement. Need to beforeMoveCoordState allocate.') }
  isPositionChanged = () => { throw new Error('isChanged( ) must be implement.') }

  startSelect = () => {
    this.saveBeforeMoveState()
  }

  endSelect = () => {
    // return changed state
    const changedState = {
      isChanged : this.isPositionChanged() 
    }

    this.beforeMoveCoordState = null 

    return changedState
  }

  getCenterPoint = ( ) => {
    return new Point( ( this.box.right + this.box.left ) / 2, ( this.box.top + this.box.bottom ) / 2 )
  }

  static updateDrawPointMatric = ( ratePointList , drawPointList, context ) => {
    let point = null
    for( let idx = 0 ; idx < drawPointList.length; idx++ ){
      point = drawPointList[ idx ]
      point.x = Math.floor( ratePointList[idx].x * context.canvas.width ) 
      point.y = Math.floor( ratePointList[idx].y * context.canvas.height )
    } 
  }
  static updateRatePoint = ( ratePointList , drawPointList, context ) => {
    let operCount = Math.abs( ratePointList.length - drawPointList.length )
    
    // make same length 
    while( operCount != 0 ){
      ( ratePointList.length > drawPointList.length ) ? ratePointList.pop() : ratePointList.push( new Point(0,0) )
      operCount--
    }
    // update points 
    let ratePoint = null
    for( let idx = 0 ; idx < ratePointList.length; idx++ ){
      ratePoint = ratePointList[ idx ]
      ratePoint.x = drawPointList[idx].x / context.canvas.width 
      ratePoint.y = drawPointList[idx].y / context.canvas.height
    } 
  }

  static getMinimumDistanceFromLineList = ( lineList, point, context ) => {
    let minimumDistance = Math.max( context.canvas.width, context.canvas.height ) 

    for( const line of lineList ){
      const distance = distToSegment( point, line.startPoint, line.endPoint ) 
      if( minimumDistance > distance ){
        minimumDistance = distance 
      }
    }

    return minimumDistance
  }
  
  
}
