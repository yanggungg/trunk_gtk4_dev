import RuleObejct from '../RuleObject.js'
import Point from '../../../Point.js'
import DrawableObject from '../../../DrawableObject.js'
import { jsonHardCopy } from '../../../../common/CommonFunc.js'

// 고정크기 
// 카운터가 변경되면 색깔변경
export default class Counter extends RuleObejct{

  static CANVAS_WIDTH = 100 // px
  static CANVAS_HEIGHT = 30 // px

  // Override type
  type = "Counter"

  // Counter attribute

  constructor( counterConf ){
    super()

    Object.keys( counterConf ).forEach( ( key ) => {
      this[key] = counterConf[key]
    } )
    this.relocateCounterCoord()
  }
  
  // private 

  // public 
  count = 0
  vertexList = [ ]
  rateVertexList = []

  countFont = `15pt "bold"`

  relocateCounterCoord = () => {
    /**
     * 1 -------- 2
     * |          |
     * 0 -------- 3
     */
    // for sync legacy db
    let left = this.vertexList[0].x
    let bottom = this.vertexList[0].y
    let right = left + Counter.CANVAS_WIDTH
    let top = this.vertexList[0].y - Counter.CANVAS_HEIGHT

    this.vertexList[0] = new Point( left, bottom )
    this.vertexList[1] = new Point( left, top )
    this.vertexList[2] = new Point( right, top )
    this.vertexList[3] = new Point( right, bottom )
  }
  

  objectDraw = ( context, style ) => {

    this.relocateCounterCoord()
    
    // draw box
    context.save()
    context.strokeStyle = style.color
    context.lineWidth = style.lineWidth
    this.addPath( ( path ) => {
      path.moveTo( this.vertexList[ 0 ].x, this.vertexList[ 0 ].y )
      this.traversePolygonLine( this.vertexList, ( line ) => {
        path.lineTo( line.endPoint.x, line.endPoint.y )
      })
      context.stroke(path)
    } )

    context.restore()
    

    let titlePoint = this.vertexList[ 1 ]
    // draw title
    this.drawTitle( context, new Point( titlePoint.x, titlePoint.y - 5 ), style )
        
    // draw count
    context.save()
    context.beginPath()
    context.font = this.countFont
    let fontSize = parseInt( context.font.split(' ')[0] )
    let countTextDrawOffset = ( ( this.vertexList[ 0 ].y - titlePoint.y ) / 2 ) + ( fontSize / 2 ) - 3 /* baseline shift */

    context.strokeStyle = style.font.borderColor
    context.strokeText( this.count, titlePoint.x + 3 , titlePoint.y + countTextDrawOffset )
    context.fillStyle = style.color
    context.fillText( this.count, titlePoint.x + 3 , titlePoint.y + countTextDrawOffset )
    context.restore()
  }

  isClicked = ( mousePoint, context ) => {
    if( !this.show ) return 
    let isClicked = false
    
    let isClickedInPath = false
    for( let path of this.path2DList ){
      isClickedInPath = context.isPointInPath( path, mousePoint.x, mousePoint.y )
      if( isClickedInPath ) { break }
    }
    if( isClickedInPath || isClicked ){
      this.clickedPoint.setPoint( mousePoint.x, mousePoint.y )
      return true 
    }else{
      return false
    }
  }

  calcBox = () => {

    this.box = {
      top : -1,
      left : -1,
      right : -1,
      bottom : -1
    }
    
    for( const vertex of this.vertexList ){
      if( this.box.left == -1 || this.box.left > vertex.x ) {
        this.box.left = vertex.x;
      }
      if(this.box.top==-1 || this.box.top > vertex.y ) {
        this.box.top = vertex.y;
      }
      if( this.box.right == -1 || this.box.right < vertex.x ) {
        this.box.right  = vertex.x;
      }
      if( this.box.bottom == -1 || this.box.bottom < vertex.y ) {
        this.box.bottom = vertex.y;
      }
    }
  }

  leftClick = ( mousePoint ) => {
   return false
  }

  rightClick = ( mousePoint ) => {
    return false
  }
  
  doubleClick = ( mousePoint ) => {
    return false
  }

  dragging = ( mousePoint, deltaX, deltaY ) => {

    if( this.clickedPoint.x >= 0 && this.clickedPoint.y >= 0 ) {
      
      for( const vertex of this.vertexList ){
        vertex.setPoint( vertex.x + deltaX , vertex.y + deltaY )
      }

      this.calcBox()
      this.clickedPoint.x = mousePoint.x
      this.clickedPoint.y = mousePoint.y

      return true

    }
    
  }

  dragEnd = ( mousePoint ) => {
    // Init area selected state
    this.box = {
      top : -1,
      left : -1,
      right : -1,
      bottom : -1
    }

    this.clickedPoint = new Point( -1, -1 )

    return true
  }

  setControllable = ( controllable ) => {
    this.controllable = controllable
  }

  updateDrawPointMatric = ( context ) => {
    DrawableObject.updateDrawPointMatric( this.rateVertexList,  this.vertexList, context )

    this.relocateCounterCoord()
    // if( context.canvas.width != 0 && context.canvas.height != 0 ){
    //   this.updateRatePoint( context )
    // }
  }

  
  updateRatePoint = ( context ) => {
    DrawableObject.updateRatePoint( this.rateVertexList, this.vertexList, context )
  }

  getMinimumDistance = ( point, context ) => {
    const lineList = []

    this.traversePolygonLine( this.vertexList , ( line ) => {
      lineList.push( line )
    })

    return DrawableObject.getMinimumDistanceFromLineList( lineList, point, context )
  }

  saveBeforeMoveState = () => {
    this.beforeMoveCoordState = jsonHardCopy( this.vertexList )
  }

  isPositionChanged = () => {
    for( let idx in this.vertexList ){
      const nowVertex = this.vertexList[ idx ], movedVertex = this.beforeMoveCoordState[ idx ]
      if( nowVertex.x != movedVertex.x || nowVertex.y != movedVertex.y ) return true 
    }
    return false
  }
  
}