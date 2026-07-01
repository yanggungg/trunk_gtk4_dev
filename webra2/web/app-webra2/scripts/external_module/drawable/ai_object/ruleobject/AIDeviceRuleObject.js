import Point from '../../Point.js'
import DrawableObject from '../../DrawableObject.js'
import RuleObject from './RuleObject.js'

// vertex 리스트 추가/삭제
// 라인 순회 그리기
export default class AIDeviceRuleObject extends RuleObject{
  // Override type
  type = "AIDeviceRuleObject"

  rateVertexList = []
  vertexList = []
  name = ""      // Combination key string
  eventType = "" // Combination key string
  
  constructor( AIDeviceRuleConf ){
    super()

    Object.keys( AIDeviceRuleConf ).forEach( ( key ) => {
      this[key] = AIDeviceRuleConf[key]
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
    context.strokeStyle = style.color
    this.addPath( ( path ) => {
      path.moveTo( this.rateVertexList[ 0 ].x * context.canvas.width , this.rateVertexList[ 0 ].y * context.canvas.height )
      this.traversePolygonLine( this.rateVertexList, ( line ) => {
        path.lineTo( line.endPoint.x * context.canvas.width , line.endPoint.y * context.canvas.height )
      })
      context.stroke(path)
    } )
    context.restore()

    this.drawTitle( context, new Point( this.rateVertexList[ 0 ].x * context.canvas.width  + 5, this.rateVertexList[ 0 ].y * context.canvas.height - 10 ), style )
    
  }

  isClicked = ( mousePoint, context ) => {
    return false
  }

  calcBox = () => {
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
    return false
  }

  dragEnd = ( mousePoint ) => {
    return false
  }

  setControllable = ( controllable ) => {
    this.controllable = controllable
  }

  updatePointMatric = ( previous2DContext, new2DContext ) => {
    DrawableObject.updatePointMatric( this.vertexList, previous2DContext, new2DContext )
  }
  
}