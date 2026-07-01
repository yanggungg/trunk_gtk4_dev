import { getViewportOffset } from "../../../../drawable/webgl.js";
import { ASPECT_RATIO_TYPE } from "../../../common/CommonConst.js";
import { VideoLayerConfig } from "../../../config/ConfigOptions.js";

/**
 * @description VideoLayer has Virtual Canvas state (rendered on Shared WebGL)
 */

 const ZOOM_MAX = 10
 const ZOOM_MIN = 1
 const ZOOM_STEP = 0.2

 const getMouseCoordOnEventElement = ( event ) => {
   let mouseDocumentX = event.clientX, mouseDocumentY = event.clientY
   let t = event.currentTarget
   let elemStartX = t.offsetLeft + t.clientLeft, 
       elemStartY = t.offsetTop + t.clientTop

   return {
     x : mouseDocumentX - elemStartX,
     y : mouseDocumentY - elemStartY
   }
 }

export default class 
VideoLayer{
  #config
  #zoomScale = 1
  #panX = 0
  #panY = 0
  #frameWidth
  #frameHeight
  #sharedWebGLPlayer
  #lastRenderedFrame

  constructor( conf = new VideoLayerConfig() ){
    this.#config = conf 
    this.#sharedWebGLPlayer = conf.sharedWebGLPlayer

    this.#frameWidth = this.#config.videoLayerElem.offsetWidth
    this.#frameHeight = this.#config.videoLayerElem.offsetHeight

    // Clean up template canvas if exists (it's not used anymore)
    const oldCanvas = this.#config.videoLayerElem.querySelector("canvas");
    if (oldCanvas) oldCanvas.remove();

    this.#config.videoLayerElem.style.background = 'transparent';
  }

 #setScale = ( tmpScale ) => {
  this.#zoomScale = tmpScale;
 }

 updateVideoOption = ( videoOption ) => {
  this.#config.videoOption = videoOption
 }

 #moveCanvas = ( coord ) => {
  this.#panX = coord.x
  this.#panY = coord.y
 }

 getRestrictedCoord( tmpX, tmpY, tmpScale ){

    let x = tmpX, y = tmpY 

    // left / top side restrict 
    if( tmpX > 0 ) x = 0
    if( tmpY > 0 ) y = 0 
    
    // right / bottom side restrict
    if( tmpX < -1*this.#frameWidth*(tmpScale - 1) )   x = -1*this.#frameWidth*(tmpScale - 1)
    if( tmpY < -1*this.#frameHeight*(tmpScale - 1) )  y = -1*this.#frameHeight*(tmpScale - 1)
    
    return { x : x , y : y }
  }

  ready = ( videoOption ) => {
    this.#lastRenderedFrame = null
    this.clear()
  }

  #getHolderRect = () => {
    if (!this.#sharedWebGLPlayer || !this.#sharedWebGLPlayer.canvas) return { x: 0, y: 0, width: 0, height: 0 }

    const elem = this.#config.videoLayerElem
    const canvas = this.#sharedWebGLPlayer.canvas

    const elemRect = elem.getBoundingClientRect()
    const canvasRect = canvas.getBoundingClientRect()

    return {
      x: elemRect.left - canvasRect.left,
      y: elemRect.top - canvasRect.top,
      width: elemRect.width,
      height: elemRect.height
    }
  }

  draw = ( frameData ) => {
    if (!this.#sharedWebGLPlayer) return

    const holderRect = this.#getHolderRect()

    // Calculate videoRect based on holderRect, zoom, pan
    const viewportOffset = getViewportOffset(
      frameData.width,
      frameData.height,
      holderRect.width,
      holderRect.height,
      { aspectRatioType : this.#config.videoOption.videoAspectRatioType }
    )

    const baseX = holderRect.x + viewportOffset.startX
    const baseY = holderRect.y + viewportOffset.startY
    const baseWidth = viewportOffset.viewPortWidth
    const baseHeight = viewportOffset.viewPortHeight

    const videoRect = {
      x: baseX + this.#panX,
      y: baseY + this.#panY,
      width: baseWidth * this.#zoomScale,
      height: baseHeight * this.#zoomScale
    }

    this.#sharedWebGLPlayer.renderFrame(
      frameData.data,
      frameData.width,
      frameData.height,
      frameData.width * frameData.height,
      (frameData.width / 2) * (frameData.height / 2),
      {
        holderRect,
        videoRect,
        aspectRatioType: this.#config.videoOption.videoAspectRatioType
      }
    )

    if (frameData.afterDraw) frameData.afterDraw()

    this.#lastRenderedFrame = frameData
  }

  redraw = () => {
    if( this.#lastRenderedFrame != null ){
      this.draw(this.#lastRenderedFrame)
    }
  }

  clear = ( ) => {
    this.#lastRenderedFrame = null
    if (this.#sharedWebGLPlayer) {
      this.#sharedWebGLPlayer.clear(this.#getHolderRect())
    }
  }

  resetControl = () =>{
    this.#zoomScale = 1 
    this.#panX = 0
    this.#panY = 0
    }

  isSizeChanged = ( ) => {
    return (this.#frameWidth != this.#config.videoLayerElem.offsetWidth) || (this.#frameHeight != this.#config.videoLayerElem.offsetHeight);
  }

  resizing = ( ) => {
    this.#frameWidth  = this.#config.videoLayerElem.offsetWidth;
    this.#frameHeight = this.#config.videoLayerElem.offsetHeight;

    this.resetControl();
  }

  isZoomMode = () => {
    return this.#zoomScale != 1 
  }

  getZoomScale = () => {
    return this.#zoomScale?.toFixed(1)
  }

  wheelZoom = ( wheelEvent ) => {
    let zoomDelta = ( wheelEvent.deltaY > 0 ) ? -ZOOM_STEP : ZOOM_STEP
    let tmpScale = this.#zoomScale + zoomDelta

    // Current logical offset relative to holder
    let currentLeft = this.#panX
    let currentTop = this.#panY

    if( tmpScale <= ZOOM_MAX && tmpScale >= ZOOM_MIN ){

      let eventCoord = getMouseCoordOnEventElement( wheelEvent )
      let deltaX = eventCoord.x * zoomDelta,
        deltaY = eventCoord.y * zoomDelta

      let restrictedCoord = this.getRestrictedCoord( currentLeft - deltaX, currentTop - deltaY, tmpScale )
      
      this.#setScale( tmpScale )
      this.#moveCanvas( restrictedCoord )

      if( zoomDelta < 0 && this.#zoomScale > ZOOM_MIN && this.#zoomScale < ZOOM_MIN+ZOOM_STEP ){
        this.resetControl()
      }

      this.redraw()
    }
  }

  dragScreen = ( mDeltaX, mDeltaY ) => {
      let currentLeft = this.#panX
      let currentTop = this.#panY
      let coord = this.getRestrictedCoord( currentLeft + mDeltaX, currentTop + mDeltaY, this.#zoomScale )
      this.#moveCanvas( coord )

      this.redraw()
  }

  getVideoDataURL = ( mime ) => {
    return this.#sharedWebGLPlayer?.getCanvasDataURL(mime)
  }

  getLastRenderedFrameData = () => {
    return this.#lastRenderedFrame
  }

  getFrameDisplaySize = ( frameWidth, frameHeight ) => {
    if( !( frameWidth && frameHeight && ( frameWidth * frameHeight > 0 ) ) ){
      if( this.#lastRenderedFrame ){
        frameWidth = this.#lastRenderedFrame.width
        frameHeight = this.#lastRenderedFrame.height
      }else{
        frameWidth = 1920
        frameHeight = 1080
      }
    }

    const canvasSize = { width: this.#frameWidth, height: this.#frameHeight }
    const aspectedDisplayViewPort = getViewportOffset( 
      frameWidth, 
      frameHeight,
      canvasSize.width,
      canvasSize.height, 
      { aspectRatioType : ASPECT_RATIO_TYPE.ORIGIN }
    )
    
    return {
      width : aspectedDisplayViewPort.viewPortWidth,
      height : aspectedDisplayViewPort.viewPortHeight
    }
  }

  getVideoLayerSize = () => {
    return {
      width : this.#frameWidth,
      height : this.#frameHeight
    }
  }

  refresh = () => {
    this.redraw()
  }

  invisible = () => {
    this.clear()
  }


  terminate = () => {
    this.#lastRenderedFrame = null
    this.#sharedWebGLPlayer = null
    this.#config = null
  }
  
  static elemQuery = ".video-layer"
 
}

