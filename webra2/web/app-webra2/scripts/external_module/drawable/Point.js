export default class Point {  
  x
  y

  constructor(defaultX, defaultY){
    this.x = defaultX
    this.y = defaultY
  }

  getX = () => {
    return this.x;
  }
  getY = () => {
    return this.y;
  }
  setX = (paramX)  => {
    if(paramX) {this.x=paramX;}
  }
  setY = (paramY)  => {
    if(paramY) {this.y=paramY;}
  }
  get = () => {
    return this;
  }
  getPoint = () =>{
    return {"x":this.x, "y":this.y};
  }
  setPoint = (paramX, paramY)  => {
    if (paramX) {this.x=paramX;}
    if (paramY) {this.y=paramY;}
  }
  compareTo = ( point ) => {
    return ( this.getX() == point.getX() ) && (this.getY() == point.getY());
  }
  toString = () =>{
    return this.getX() + ":" +this.getY();
  }
}

