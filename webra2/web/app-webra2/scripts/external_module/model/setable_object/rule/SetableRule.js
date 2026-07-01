import SetableObject from "../SetableObject.js"
import { DETECT_EVENT_KEY, DETECT_EVENT_TYPE } from "./ObjectDetectEvent.js"
import Point from "../../../drawable/Point.js"

export default class SetableRule extends SetableObject{
  type = "SetableRule"
  
  ruleType
  
  // Counter, Zone Object common attributes 
  id          = 0                                     // id      : 0
  active      = false                                 // active  : 1/0    
  displayColor= "#FFFFFF"                           // d_color : 0xFFFFFF       
  name        = "Zone/Counter"                        // name    : "Zone/Counter"           
  ratePointList   = [ new Point(0.0,0.0), new Point(0.2,0.2) ]  // pt      : "0 0 20 20"      
  // enabled ( total each event enabled mask )   
  
  // Event Map : Each extended object has own eventMap
  // Map key name must same ObjectDetectEvent.EVENT_TYPE key
  eventMap = new Map() // enabled : event mask appended value

  drawableObject = null
  
  constructor( ruleInfo ){
    super( ruleInfo )

    this.id = ruleInfo.id
    this.active = ruleInfo.active
    this.displayColor = SetableRule.convertColorValueToCode( ruleInfo.d_color )
    this.name = ruleInfo.name
    this.ratePointList = SetableRule.parseToRatePointList( ruleInfo.pt )

    this.updateListener.addListener( () => {
      this.save()
    })

  }

  printRatePoint = ( title ) => {

    console.log( title )
    this.ratePointList.forEach( ( point ) => {
      console.log( `x : ${point.x}, y : ${point.y}`)
    })
  }

  drawableChangedCallback = ( drawableEvent ) => { 
    throw new Error('drawableChangedCallback( drawableEvent ) must be implement.')
  } 

  setEventEnable = ( enableEventMask ) => {
    // reverse mask and set enable
    DETECT_EVENT_TYPE.forEach( ( eventType, key ) => {
      if( this.eventMap.get( key ) ){
        this.eventMap.get( key ).enable = ( ( enableEventMask & eventType.mask ) > 0 )
      }
    })
  }

  getEventEnableMask = () => {
    let enableMask = 0
    this.eventMap.forEach( ( event ) => {
      if( event.enable ){
        enableMask += event.eventType.mask
      }
    })

    return enableMask
  }

  
  setRatePointList = ( integerPointList, width, height ) => {
    this.ratePointList = []
    integerPointList.forEach( ( point ) => {
      this.ratePointList.push( new Point ( point.x / width, point.y / height ) )
    })
  }


  getSetablePointString = ( ) => {
    // "x y x1 y1 x2 y2 ..." <- string point array formmat
    let pointStr = ""
    let pointList = this.getBasedPointList( SetableRule.baseWidth, SetableRule.baseHeight )
    for( let point of pointList ){
      pointStr += `${point.x} ${point.y} `
    }

    return pointStr.trim()
  }

  getBasedPointList = ( width, height ) => {
  
    let convertedPointList = new Array();
  
    for( let point of this.ratePointList ){
      convertedPointList.push( new Point(
        Math.floor( point.x *  width ),
        Math.floor( point.y * height )
      ));
    }
  
    return convertedPointList;
  }

  getDrawableObject = ( canvasWidth, canvasHeight ) => {
    throw new Error('setDrawableObject() must be implement.')
  }

  drawableObjectPositionChanged = ( canvasWidth, canvasHeight ) => {
    throw new Error('updateDrawableObjectPosition() must be implement.')
  }

  getColorValue = ( ) => {
    return SetableRule.convertColorCodeVal( this.displayColor )
  }

  static baseWidth = 1920 * 2  // DB saved base frame width
  static baseHeight = 1080 * 2 // DB saved base frame height

  static setBaseArea = ( baseWidth, baseHeight ) => {
    this.baseWidth = baseWidth ? baseWidth : this.baseWidth ;
    this.baseHeight = baseHeight ? baseHeight : this.baseHeight ;
  }

  static getBaseArea = () => {
    return {
      baseWidth: this.baseWidth,
      baseHeight: this.baseHeight
    }
  }

  static parseToRatePointList = ( pointListStr ) => {
    // "x y x1 y1 x2 y2 ..." <- string point array formmat
    let arr = new Array();
    let tmparr = pointListStr.trim().split(" ");
  
    for ( let i = 0; i < tmparr.length; i=i+2 ){ arr.push( new Point( tmparr[i] / this.baseWidth , tmparr[i+1] / this.baseHeight ) ) }
  
    return arr;
  }

  static convertColorCodeVal = ( showColorCode ) => {
    if( /^[^#]/.test( showColorCode ) ){
      throw new Error("Invalid color format")
    }

    let rgbStr = showColorCode.split("#")[1]
    let r = ""+rgbStr[4]+rgbStr[5]
    let g = ""+rgbStr[2]+rgbStr[3]
    let b = ""+rgbStr[0]+rgbStr[1]

    let colorVal = parseInt( "0x"+r+g+b )
    if( colorVal == NaN ) throw new Error("Invalid color format")
  
    return colorVal;
  }


  static convertColorValueToCode = (colorVal) => {
    if( /^#/.test(colorVal) ){
      throw new Error("Invalid colorValue format")
    }
  
    let colorCode = "#"
  
    let tmp = (colorVal).toString(16) // B,G,R
    if( !/[0-9a-fA-F]{1,6}/.test(tmp) ) throw new Error("Invalid colorValue format")
    
    // complete place
    if( tmp.length < 6 ){
      let length = tmp.length
      for( let i = 0 ; i < ( 6 - length ); i++ ){
        tmp = "0"+tmp
      }
    }

    colorCode += ""+tmp[4]+tmp[5]+tmp[2]+tmp[3]+tmp[0]+tmp[1] // R(4,5),G(2,3),B(0,1)
    colorCode = colorCode.toUpperCase()
  
    return colorCode;
  }

}

