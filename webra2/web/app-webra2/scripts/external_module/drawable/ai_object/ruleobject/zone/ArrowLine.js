import Zone from './Zone.js'
import Point from '../../../Point.js'
import DrawableObject, { DRAWABLE_PATH_TYPE } from '../../../DrawableObject.js'
import { jsonHardCopy } from '../../../../common/CommonFunc.js'


  // 라인 그리기
  // end point 방향 기준으로 아래로 화살표 그리기
export default class ArrowLine extends Zone{
  // Override type
  type = "ArrowLine"

  // ArrowLine attribute

  startPoint = new Point( 0, 0 )
  endPoint = new Point( 0, 0 )
  rateStartPoint = new Point( 0, 0 )
  rateEndPoint = new Point( 0, 0 )
  selectedPoint = null

  arrowHeight = 20
  arrowWidth = 20
  arrowVertexList = []
  
  constructor( arrowLineConf ){
    super()

    Object.keys( arrowLineConf ).forEach( ( key ) => {
      this[key] = arrowLineConf[key]
    } )
  }

  // private 
  #drawArrow = ( context, style ) => {
    if( !style ) style = this.style

    this.addPath( ( path ) => {
      path.pathType = DRAWABLE_PATH_TYPE.AREA

      // 1 . find middle of line
      let middlePoint = new Point ( ( this.startPoint.x + this.endPoint.x )  / 2 , ( this.startPoint.y + this.endPoint.y )  / 2 )

      // 2. make 7 point for draw arrow shape based middlePoint
      /** Arrow shape
       *    4-5                       | 
       *    |m|(<- middlePoint)  |    |
       *  2-3 6-7   |            |  height
       *   \   /   1/3          1/2   |
       *    \ /     |            |    |
       *     1      |            |    |
       *     --1/2-- 
       * 
       * ---width---
       */
      
      this.arrowVertexList = []
      // middlePoint 를 기준으로 수직 아래 방향으로 화살표를 그린 다음 startPoint에서 middlePoint가 그리는 선의 기울기만큼 context.translate / context.rotate( angle ) 로 돌려줌.
      // 2-1. calc arrow shape point no1 : Right or left perpendicular to the midpoint from the starting point and a half point to the height.
        /*                    middle point 
        *                           ↓ ( Perdendicular canvas bottom )
        *               1/2 height distance point( point 1 )
        */
      this.arrowVertexList[0] = ( new Point( middlePoint.x , middlePoint.y + ( this.arrowHeight / 2 ) ) ) // point 1

      // horizontal
      let horizenY = middlePoint.y + ( this.arrowHeight / 2 ) - ( this.arrowHeight / 3 )
      this.arrowVertexList[1] = ( new Point( middlePoint.x - this.arrowWidth / 2 , horizenY ) ) // point 2 
      this.arrowVertexList[2] = ( new Point( middlePoint.x - ( this.arrowWidth / 2 ) + ( this.arrowWidth / 4 ) , horizenY ) ) // point 3
      this.arrowVertexList[5] = ( new Point( middlePoint.x + ( this.arrowWidth / 4 ) , horizenY ) ) // point 6
      this.arrowVertexList[6] = ( new Point( middlePoint.x + ( this.arrowWidth / 2 ) , horizenY ) ) // point 7

      // tail
      let tailY =  middlePoint.y - ( this.arrowHeight / 2 )
      this.arrowVertexList[3] = ( new Point( middlePoint.x - ( this.arrowWidth / 2 ) + ( this.arrowWidth / 4 ) , tailY ) ) // point 4
      this.arrowVertexList[4] = ( new Point( middlePoint.x + ( this.arrowWidth / 4 ) , tailY ) ) // point 5
      
      // draw arrow shape 
      path.moveTo( this.arrowVertexList[0].x, this.arrowVertexList[0].y )

      this.traversePolygonLine( this.arrowVertexList, ( line ) => {
        path.lineTo( line.endPoint.x, line.endPoint.y )
      } )

      context.save()
      context.translate( middlePoint.x, middlePoint.y )
      let radian = Math.atan2( ( middlePoint.y - this.startPoint.y ) , ( middlePoint.x - this.startPoint.x ) )
      context.rotate( radian );
      context.translate( -1*middlePoint.x, -1*middlePoint.y )
      context.strokeStyle = style.color
      context.lineWidth = style.lineWidth
      context.stroke( path )
      context.restore()

    })

  }

  // public 

  objectDraw = ( context, style ) => {
    // clear 2Dpath list 
    this.path2DList = []

    // draw line : stroke or square
    this.addPath( ( path ) => {
      path.pathType = DRAWABLE_PATH_TYPE.AREA
      path.moveTo( this.startPoint.x, this.startPoint.y )
      path.lineTo( this.endPoint.x, this.endPoint.y )
      context.save()
      context.strokeStyle = style.color
      context.lineWidth = style.lineWidth
      context.stroke(path)
      context.restore()
    } )

    // draw arrow 
    this.#drawArrow( context, style )

    
    // draw vertex 
    this.drawVertex( context, this.startPoint, style )
    this.drawVertex( context, this.endPoint, style )

    // default
    this.drawTitle( context, new Point( this.endPoint.x + 5, this.endPoint.y - 10 ), style )
  }


  isClicked = ( mousePoint, context ) => {
    if( !this.show ) return 
    // check line or vertex clicked
    let isClicked = false

    if( this.isPointOnTheLine( this.startPoint, this.endPoint, mousePoint  )) {
      isClicked = true
      return true
    }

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

    let vertexList = [ this.startPoint, this.endPoint ]

    for( const vertex of this.arrowVertexList.concat( vertexList ) ){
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
    let vertex = null

    let vertexList = [ this.startPoint, this.endPoint ]
    for( let i = 0; i < vertexList.length; i++ ){
      vertex = vertexList[ i ]

      if( this.isVertexClicked( mousePoint, vertex )  ) {
        this.selectedPoint = vertex
        break
      }
    }

    return true
   
  }

  rightClick = ( mousePoint ) => {
    return false
  }

  
  doubleClick = ( mousePoint ) => {
    return false
  }

  dragging = ( mousePoint, deltaX, deltaY ) => {

      if( this.selectedPoint ) {
        // Drag vertex
        this.selectedPoint.setPoint( mousePoint.x, mousePoint.y )
        return true

      } else if( this.clickedPoint.x >= 0 && this.clickedPoint.y >= 0 ) {
        
        // Move line
        this.startPoint.setPoint( this.startPoint.x + deltaX , this.startPoint.y + deltaY )
        this.endPoint.setPoint( this.endPoint.x + deltaX , this.endPoint.y + deltaY )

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
    this.selectedPoint = null

    return true
  }

  setControllable = ( controllable ) => {
    this.controllable = controllable

    if( this.controllable ){
      this.showVertex = true
    }else{
      this.showVertex = false
    }
  }

  updateDrawPointMatric = ( context ) => {
    const ratePointList = [ this.rateStartPoint, this.rateEndPoint ]
    const drawPointList = [ this.startPoint, this.endPoint ]
    DrawableObject.updateDrawPointMatric( ratePointList, drawPointList, context )
  }

  
  updateRatePoint = ( context ) => {
    const ratePointList = [ this.rateStartPoint, this.rateEndPoint ]
    const drawPointList = [ this.startPoint, this.endPoint ]
    DrawableObject.updateRatePoint( ratePointList, drawPointList,  context )
  }

  getMinimumDistance = ( point, context  ) => {
    const lineList = []

    lineList.push( { startPoint : this.startPoint, endPoint : this.endPoint })
    this.traversePolygonLine( this.arrowVertexList, ( line ) => {
      lineList.push( line )
    })

    return DrawableObject.getMinimumDistanceFromLineList( lineList, point, context )
  }

  
  saveBeforeMoveState = () => {
    this.beforeMoveCoordState = jsonHardCopy( [ this.startPoint, this.endPoint ] )
  }

  isPositionChanged = () => {
    if( 
      ( this.startPoint.x != this.beforeMoveCoordState[0].x || this.startPoint.y != this.beforeMoveCoordState[0].y ) ||
      ( this.endPoint.x != this.beforeMoveCoordState[1].x || this.endPoint.y != this.beforeMoveCoordState[1].y ) 
    ) return true 
    
    return false
  }
}