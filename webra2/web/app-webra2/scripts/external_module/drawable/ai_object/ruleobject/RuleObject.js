import Point from '../../Point.js'
import DrawableObject from "../../DrawableObject.js"

/* 
RuleObject
* 외부 이벤트에 반응
* 좌표
* mouse 이벤트 처리( 드래그 )
*/
export default class RuleObject extends DrawableObject{
  
  constructor( ){
    super() 
    if( new.target === RuleObject ) {
      throw new TypeError 
    }
  }

  type = "RuleObject"

  clickedPoint = new Point(0,0)
  controllable = true

  

  // Util : traverse vertex list by line
  traversePolygonLine = ( vertexList, isFinishTraverseOnMatchLine ) => {
    // Traverse all line when 
    let startPoint = null, endPoint = null

    for( let startIdx = 0; startIdx < vertexList.length; startIdx++ ){
      let endIdx = ( startIdx + 1 ) % vertexList.length

      startPoint = vertexList[ startIdx ]
      endPoint = vertexList[ endIdx ]

      if( isFinishTraverseOnMatchLine( {
            startPoint      : startPoint, 
            endPoint        : endPoint, 
            startPointIdx   : startIdx,
            endPointIdx     : endIdx
       } ) 
       ){ return }
    }
  }

  // Abstract
  // Object가 그려진 좌표 위에 마우스가 클릭되었는지 확인한다.
  isClicked = ( mousePoint, context ) => { throw new Error('isClicked(mousePoint, context) must be implement.') }
  calcBox = () => { throw new Error('calcBox() must be implement.') }
  // controllable 속성을 할당하고, controllable에 따라 obejct의 상태를 변경한다.( ex : area는 controllable이 false면 vertex를 보여주지 않는다 )
  setControllable = ( controllable ) => { throw new Error('setControllable( controllable ) must be implement.') }

  // 마우스 이벤트 처리를 위한 public 메서드
  // Mouse event listener must return draw change state 
  leftClick = ( mousePoint ) => { throw new Error('leftClick(mousePoint) must be implement.') }
  rightClick = ( mousePoint ) => { throw new Error('rightClick(mousePoint) must be implement.') }
  doubleClick = ( mousePoint, context ) => { throw new Error('doubleClick(mousePoint) must be implement.') }
  draging = ( mousePoint ) => { throw new Error('draging(mousePoint) must be implement.') }
  dragEnd = ( mousePoint ) => { throw new Error('dragEnd(mousePoint) must be implement.') }

  

}
