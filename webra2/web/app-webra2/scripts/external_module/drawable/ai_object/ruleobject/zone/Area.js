import Zone from './Zone.js'
import Point from '../../../Point.js'
import DrawableObject, { DRAWABLE_PATH_TYPE } from '../../../DrawableObject.js'
import { jsonHardCopy } from '../../../../common/CommonFunc.js'

// vertex 리스트 추가/삭제
// 라인 순회 그리기
export default class Area extends Zone{
  // Override type
  type = "Area"

  // Area attribute
  #LEAST_VERTEX = 3

  vertexList = []
  ratedVertexList = []
  vertexLimit = 16

  selectedVertexIdx = -1
  
  constructor( areaConf ){
    super()

    Object.keys( areaConf ).forEach( ( key ) => {
      this[key] = areaConf[key]
    } )
  }
  
  // private 
  #isVertexAddable = () => {
    return this.vertexList.length < this.vertexLimit
  }

  // public 
  addVertex = ( newVertex )  => {
    if( this.#isVertexAddable() ){
       if( newVertex.x && newVertex.y ) {
        this.vertexList.push( new Point( newVertex.x, newVertex.y ) );
      }
    }
  }

  objectDraw = ( context, style ) => {
    
    context.save()
    context.strokeStyle =  style.color
    context.lineWidth   =  style.lineWidth

    this.addPath( ( path ) => {
      path.pathType = DRAWABLE_PATH_TYPE.AREA
      path.moveTo( this.vertexList[ 0 ].x, this.vertexList[ 0 ].y )
      this.traversePolygonLine( this.vertexList, ( line ) => {
        path.lineTo( line.endPoint.x, line.endPoint.y )
      })
      
      context.stroke(path)
    } )
    context.restore()

    let vertex = null
    for( let idx = 0 ; idx < this.vertexList.length; idx++ ){
      vertex = this.vertexList[ idx ]
      
      this.drawVertex( context, vertex, style )
  
      if( idx === 1 ) {
        this.drawTitle( context, new Point( vertex.x + 5, vertex.y - 10 ), style )
      }
    }

  }

  
  isClicked = ( mousePoint, context ) => {
    if( !this.show ) return 
    // check line or vertex clicked
    let isClicked = false
    this.traversePolygonLine( this.vertexList, ( line ) => {
      if( this.isPointOnTheLine( line.startPoint, line.endPoint, mousePoint  )) {
        isClicked = true
        return true
      }
    } )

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
    // Area의 box 계산법 : 가장 왼쪽,오른쪽,위,아래에 있는 좌표값의 각각 x,y값을 찾아서 할당함.
    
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
    let vertex = null

    for( let i = 0; i < this.vertexList.length; i++ ){
      vertex = this.vertexList[ i ]

      if( this.isVertexClicked( mousePoint, vertex )  ) {
        this.selectedVertexIdx = i
        break
      }
    }

    return true
   
  }

  rightClick = ( mousePoint ) => {
    let vertexIdx = 0, vertex = this.vertexList[ 0 ]

    while( vertex ){

      if( this.isVertexClicked( mousePoint, vertex )  ) {
        if( this.vertexList.length > this.#LEAST_VERTEX ){
          //right-click on the vertex
          this.vertexList.splice( vertexIdx , 1 )
        }
        break;
      }

      vertex = this.vertexList[ ++vertexIdx ]
    }
    return true
  }

  
  doubleClick = ( mousePoint, context ) => {

    const doubleClickedVertexIdx = this.path2DList.filter( ( path2D ) => { return path2D.pathType == DRAWABLE_PATH_TYPE.VERTEX })
                                   .findIndex( ( vertex2DPath ) => { return ( context.isPointInPath( vertex2DPath, mousePoint.x, mousePoint.y ) ) } )
    

    if( doubleClickedVertexIdx >= 0 ){
      if( this.vertexList.length > this.#LEAST_VERTEX ){

        this.vertexList.splice( doubleClickedVertexIdx, 1 )
      }
      return true
    }else{
      if( this.vertexList.length < this.vertexLimit ) {
        this.traversePolygonLine( this.vertexList, ( line ) => {
          if( this.isPointOnTheLine( line.startPoint, line.endPoint, mousePoint  )) {
            this.vertexList.splice(line.endPointIdx, 0, mousePoint )
            return true
          }
        } )
      }
    }
    return false
  }

  dragging = ( mousePoint, deltaX, deltaY ) => {
    /* Drag area or vertex that decided when mouse down event  */
    
      let selectedVertex   = this.vertexList[ this.selectedVertexIdx ]
      
      if( selectedVertex ) {
        // Drag vertex
        selectedVertex.setPoint( mousePoint.x, mousePoint.y )
        return true

      } else if( this.clickedPoint.x >= 0 && this.clickedPoint.y >= 0 ) {
        
        // Move area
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
    this.selectedVertexIdx = -1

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

  getMinimumDistance = ( point, context ) => {
    const lineList = []

    this.traversePolygonLine( this.vertexList, ( line ) => {
      lineList.push( line )
    }  )

    return DrawableObject.getMinimumDistanceFromLineList( lineList, point, context )
  }

  updateDrawPointMatric = ( context ) => {
    DrawableObject.updateDrawPointMatric( this.ratedVertexList, this.vertexList, context )
  }

  updateRatePoint = ( context ) => {
    DrawableObject.updateRatePoint( this.ratedVertexList, this.vertexList, context )
  }

  saveBeforeMoveState = () => {
    this.beforeMoveCoordState = jsonHardCopy( this.vertexList )
  }

  isPositionChanged = () => {
    for( let idx in this.vertexList ){
      const nowVertex = this.vertexList[ idx ], movedVertex = this.beforeMoveCoordState[ idx ]
      if( nowVertex.x != movedVertex.x || nowVertex.y != movedVertex.y ) return true 
    }
    return this.beforeMoveCoordState.length != this.vertexList.length
  }

}