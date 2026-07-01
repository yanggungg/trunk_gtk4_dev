import RuleObject from '../RuleObject.js'
import Point from '../../../Point.js'
import { distToSegment, DRAWABLE_PATH_TYPE } from '../../../DrawableObject.js';

/* 
Zone
* 라인 그리기 [ o ]
* radius point( 꼭지점 표시 )  [ o ]
* 꼭지점 mouse 이벤트 처리 [ o ]
* Detect Object 영역과 겹치면 색깔변경 [ x ]
*/
export default class Zone extends RuleObject{

  // Zone Common attribute
  showVertex = true

  constructor( zoneConf ){
    super() 
  }

  isVertexClicked = ( clickPoint, areaPoint ) => {
    return ( ( areaPoint.x - this.style.pointRadius ) < clickPoint.x && clickPoint.x < ( areaPoint.x + this.style.pointRadius ) ) &&
           ( ( areaPoint.y - this.style.pointRadius ) < clickPoint.y && clickPoint.y < ( areaPoint.y + this.style.pointRadius ) )
  }

  drawVertex = ( context, point, style ) => {

    if( !this.showVertex ) return 
    if( !style ) style = this.style
    
    context.save()

    this.addPath(
      ( path ) => {
        path.pathType = DRAWABLE_PATH_TYPE.VERTEX
        path.arc( point.x, point.y, style.pointRadius, 0, 2*Math.PI, true )
        context.fillStyle = style.color
        context.fill( path )
      }
    )
    context.restore()
    
    
  }

  drawLine =  ( context, line = { startPiont : new Point(0,0), endPoint : new Point(0,0) }, style ) => {
    
  }
  
  isPointOnTheLine = ( startPoint, endPoint, targetPoint)  => {
    if(!startPoint instanceof Point) {return false;}
    if(!endPoint instanceof Point) {return false;}
    if(!targetPoint instanceof Point) {return false;}

    if( distToSegment( targetPoint, startPoint, endPoint ) < ( this.style.lineWidth ) ){
      return true;
    }

    return false;
  }

}