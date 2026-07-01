import { appendElem, createElem } from "../common/CommonFunc.js";
import { ASPECT_RATIO_TYPE } from "../non_activex_player/common/CommonConst.js"
import { agentChecker, agentCheckOption } from "../values/is_module_support_browser.js";

const MAX_WEBGL_AVAIALBLE_COUNT = agentChecker( agentCheckOption.firefox ) ? 32 : 16;
let __webglContextCreationCount = 0; // GLOBAL DEBUG COUNTER

const getCanvasIdString = () => {
  let _s4 = () => {
    return ((1 + Math.random()) * 0x10000 | 0).toString(16).substring(1);
  }
  return _s4() + _s4();
}
class Texture {

  gl
  texture 

  constructor( gl ){
    this.gl = gl;
    this.texture = gl.createTexture();
    
    gl.bindTexture(gl.TEXTURE_2D, this.texture);
  
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
  
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
  }
  
  bind =  (n, program, name) => {
    let gl = this.gl;
    gl.activeTexture([gl.TEXTURE0, gl.TEXTURE1, gl.TEXTURE2][n]);
    gl.bindTexture(gl.TEXTURE_2D, this.texture);
    gl.uniform1i(gl.getUniformLocation(program, name), n);
  }

  fill =  (width, height, data) => {
    let gl = this.gl;
    gl.bindTexture(gl.TEXTURE_2D, this.texture);
    gl.texImage2D(gl.TEXTURE_2D, 0, gl.LUMINANCE, width, height, 0, gl.LUMINANCE, gl.UNSIGNED_BYTE, data);
  }

}
const getGL = (canvas, contextAttributes) => {
  if (canvas == null) { return }

  __webglContextCreationCount++;
  // console.log(`[WebGL] Trying to create context. Count: ${__webglContextCreationCount}`);

  let gl = canvas.getContext("webgl", contextAttributes || { preserveDrawingBuffer: false }) || canvas.getContext("experimental-webgl", contextAttributes || { preserveDrawingBuffer: false })
  
  // Fallback: Try without attributes (e.g. without preserveDrawingBuffer)
  if (!gl && contextAttributes) {
    // console.log(`[WebGL] Retry creating context without attributes. Count: ${__webglContextCreationCount}`);
    gl = canvas.getContext("webgl") || canvas.getContext("experimental-webgl");
  }

  if (!gl) {
      // console.log(`[ER] WebGL not supported. Count: ${__webglContextCreationCount}, Canvas:`, canvas);
      return;
  }

  gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);

  // Make vertex shader
  let vertexShaderSource = `
      attribute highp vec4 aVertexPosition;
      attribute vec2 aTextureCoord;
      varying highp vec2 vTextureCoord;
      void main(void) {
       gl_Position = aVertexPosition;
       vTextureCoord = aTextureCoord;
      }
    `

  let vertexShader = gl.createShader(gl.VERTEX_SHADER);
  gl.shaderSource(vertexShader, vertexShaderSource);
  gl.compileShader(vertexShader);

  // Make fragment shader
  let fragmentShaderSource = `
      precision highp float;
      varying lowp vec2 vTextureCoord;
      uniform sampler2D YTexture;
      uniform sampler2D UTexture;
      uniform sampler2D VTexture;
      const mat4 YUV2RGB = mat4
      (
       1.1643828125, 0, 1.59602734375, -.87078515625,
       1.1643828125, -.39176171875, -.81296875, .52959375,
       1.1643828125, 2.017234375, 0, -1.081390625,
       0, 0, 0, 1
      );
      void main(void) {
       gl_FragColor = vec4( texture2D(YTexture, vTextureCoord).x, texture2D(UTexture, vTextureCoord).x, texture2D(VTexture, vTextureCoord).x, 1) * YUV2RGB;
      }
    `

  let fragmentShader = gl.createShader(gl.FRAGMENT_SHADER);
  gl.shaderSource(fragmentShader, fragmentShaderSource);
  gl.compileShader(fragmentShader);

  // Attach shaders to program
  let program = gl.createProgram();
  gl.attachShader(program, vertexShader);
  gl.attachShader(program, fragmentShader);

  // Use program
  gl.linkProgram(program);
  gl.useProgram(program);
  
  if (!gl.getProgramParameter(program, gl.LINK_STATUS)) {
      console.log("[ER] Shader link failed.");
  }

  // Set array config
  let vertexPositionAttribute = gl.getAttribLocation(program, "aVertexPosition");
  gl.enableVertexAttribArray(vertexPositionAttribute);

  let textureCoordAttribute = gl.getAttribLocation(program, "aTextureCoord");
  gl.enableVertexAttribArray(textureCoordAttribute);
  
  // Set buffer
  let verticesBuffer = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, verticesBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([1.0, 1.0, 0.0, -1.0, 1.0, 0.0, 1.0, -1.0, 0.0, -1.0, -1.0, 0.0]), gl.STATIC_DRAW);
  gl.vertexAttribPointer(vertexPositionAttribute, 3, gl.FLOAT, false, 0, 0);

  let texCoordBuffer = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, texCoordBuffer);
  gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 0.0, 1.0]), gl.STATIC_DRAW);
  gl.vertexAttribPointer(textureCoordAttribute, 2, gl.FLOAT, false, 0, 0);
  
  // Bind yuv texture
  gl.y = new Texture(gl);
  gl.u = new Texture(gl);
  gl.v = new Texture(gl);
  gl.y.bind(0, program, "YTexture");
  gl.u.bind(1, program, "UTexture");
  gl.v.bind(2, program, "VTexture");

  gl.program = program;
  gl.shaders = [vertexShader, fragmentShader];
  gl.buffers = [verticesBuffer, texCoordBuffer];
  return gl

}




export const getViewportOffset = (fWidth, fHeight, canvasWidth, canvasHeight, options ) => {
  let viewPortHeight = canvasHeight,
      viewPortWidth = canvasWidth;
  let startX = 0, startY = 0;
  let frameRatio = fWidth / fHeight;
  let canvasRatio = canvasWidth / canvasHeight;

  if( fWidth * fHeight <= 0 ){
    return {
      startX : 0,
      startY : 0,
      viewPortWidth : 0,
      viewPortHeight : 0
    }
  }
  
  // Decide video draw ratio by session setup
  switch( options.aspectRatioType ){
      case ASPECT_RATIO_TYPE.HOLDER : 
          // Adjust the aspect ratio to window size
          // return default offset
          break;
      case ASPECT_RATIO_TYPE.ORIGIN :    
          // Keep the aspect ratio of the original video
          if( canvasRatio >= frameRatio ){
              // Height based draw
              viewPortHeight = fHeight * ( canvasHeight / fHeight );
              viewPortWidth = viewPortHeight * frameRatio;
              startX = ( canvasWidth - viewPortWidth ) / 2;
          }else {// if( canvasRatio < frameRatio  )
              // Width based draw
              viewPortWidth = fWidth * ( canvasWidth / fWidth );
              viewPortHeight = viewPortWidth / frameRatio ;
              startY = ( canvasHeight - viewPortHeight ) / 2;
          }
          break;
  }

  return {
      startX : startX,
      startY : startY,
      viewPortWidth : viewPortWidth,
      viewPortHeight : viewPortHeight
  }
}

export default class WebGLPlayer {
  // Legacy class removed. Use SharedWebGLPlayer.
  // Kept for signature compatibility if needed but throwing error is better or dummy.
  // Since we know we removed usage in VideoLayer, we can remove it.
  constructor() {
    console.error("WebGLPlayer is deprecated. Use SharedWebGLPlayer.")
  }
}


export class SharedWebGLPlayer {
  canvas
  gl

  constructor(wrapper) {
    // console.log("%c [SharedWebGLPlayer] Created Shared Context", "color: #bada55; font-weight: bold; font-size: 14px;")
    this.canvas = createElem('<canvas class="shared-webgl-canvas" style="position: absolute; top: 0; left: 0; pointer-events: none; z-index: 0;"></canvas>')[0]
    this.gl = getGL(this.canvas, { preserveDrawingBuffer: true })
    
    if (!this.gl) {
        console.warn("[SharedWebGLPlayer] WebGL failed. Initializing 2D Canvas Fallback.");
        this.ctx = this.canvas.getContext('2d', { willReadFrequently: false });
        // Temp canvas for YUV->RGB rendering before scaling
        this.tempCanvas = document.createElement('canvas');
        this.tempCtx = this.tempCanvas.getContext('2d', { willReadFrequently: true });
        this.imgData = null;
    }

    appendElem(wrapper, this.canvas)
  }

  clear = (rectOrNull) => {
    if (this.gl) {
        this.gl.enable(this.gl.SCISSOR_TEST)

        if (rectOrNull) {
        const canvasHeight = this.canvas.height
        this.gl.scissor(rectOrNull.x, canvasHeight - rectOrNull.y - rectOrNull.height, rectOrNull.width, rectOrNull.height)
        } else {
        this.gl.scissor(0, 0, this.canvas.width, this.canvas.height)
        }

        this.gl.clearColor(0, 0, 0, 1);
        this.gl.clear(this.gl.COLOR_BUFFER_BIT);

        this.gl.disable(this.gl.SCISSOR_TEST)
    } else if (this.ctx) {
        if (rectOrNull) {
            this.ctx.clearRect(rectOrNull.x, rectOrNull.y, rectOrNull.width, rectOrNull.height);
            this.ctx.fillStyle = "black";
            this.ctx.fillRect(rectOrNull.x, rectOrNull.y, rectOrNull.width, rectOrNull.height);
        } else {
            this.ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
            this.ctx.fillStyle = "black";
            this.ctx.fillRect(0, 0, this.canvas.width, this.canvas.height);
        }
    }
  }

  terminate = () => {
    if( this.gl ){
      const gl = this.gl;
      
      // Delete Textures
      if( gl.y && gl.y.texture ) gl.deleteTexture(gl.y.texture);
      if( gl.u && gl.u.texture ) gl.deleteTexture(gl.u.texture);
      if( gl.v && gl.v.texture ) gl.deleteTexture(gl.v.texture);
      
      // Delete Buffers
      if( gl.buffers ){
        gl.buffers.forEach( buf => gl.deleteBuffer(buf) );
      }
      
      // Delete Shaders & Program
      if( gl.shaders ){
        gl.shaders.forEach( shader => gl.deleteShader(shader) );
      }
      if( gl.program ){
        gl.deleteProgram(gl.program);
      }

      const extension = gl.getExtension('WEBGL_lose_context');
      if( extension ) extension.loseContext();
      this.gl = null;
    }
    if( this.ctx ){
      this.ctx = null;
    }
    
    if( this.canvas ){
      this.canvas.remove()
      this.canvas = null; 
    }
    
    this.tempCanvas = null;
    this.tempCtx = null;
    this.imgData = null;
  }

  resize = (width, height) => {
    this.canvas.width = width
    this.canvas.height = height
    if (this.gl) {
      this.gl.viewport(0, 0, width, height)
    }
  }

  /**
   * YUV to RGB Conversion and 2D Draw
   */
  renderFrame2D = (videoFrame, width, height, uOffset, vOffset, renderInfo) => {
    if (!this.ctx || !this.tempCtx) return;

    // 1. Prepare temp canvas size
    if (this.tempCanvas.width !== width || this.tempCanvas.height !== height) {
        this.tempCanvas.width = width;
        this.tempCanvas.height = height;
        this.imgData = this.tempCtx.createImageData(width, height);
    }

    const yData = videoFrame.subarray(0, uOffset);
    const uData = videoFrame.subarray(uOffset, uOffset + vOffset);
    const vData = videoFrame.subarray(uOffset + vOffset, videoFrame.length);
    const rgbData = this.imgData.data;

    // 2. Color Conversion Loop (Integer Math for performance)
    let yIndex = 0;
    let uIndex = 0;
    let vIndex = 0;
    let rgbIndex = 0;
             
    const w = width;
    const h = height;
    
    for (let r = 0; r < h; r++) {
        for (let c = 0; c < w; c++) {
            const y = yData[yIndex++];
            const uvIndex = (Math.floor(r / 2) * (w / 2)) + Math.floor(c / 2);
            const u = uData[uvIndex] - 128;
            const v = vData[uvIndex] - 128;
            
            const rVal = y + (1.402 * v);
            const gVal = y - (0.344 * u) - (0.714 * v);
            const bVal = y + (1.772 * u);

            rgbData[rgbIndex++] = rVal; // R
            rgbData[rgbIndex++] = gVal; // G
            rgbData[rgbIndex++] = bVal; // B
            rgbData[rgbIndex++] = 255;  // A
        }
    }

    // 3. Put data to temp canvas
    this.tempCtx.putImageData(this.imgData, 0, 0);

    // 4. Draw temp canvas to main canvas with scaling
    const { videoRect } = renderInfo;
    
    this.ctx.drawImage(this.tempCanvas, videoRect.x, videoRect.y, videoRect.width, videoRect.height);
  }

  renderFrame = (videoFrame, width, height, uOffset, vOffset, renderInfo) => {
    if (this.gl) {
        const gl = this.gl
        const { holderRect, videoRect } = renderInfo
        const canvasHeight = this.canvas.height
    
        gl.enable(gl.SCISSOR_TEST)
        gl.scissor(holderRect.x, canvasHeight - holderRect.y - holderRect.height, holderRect.width, holderRect.height)
    
        gl.viewport(videoRect.x, canvasHeight - videoRect.y - videoRect.height, videoRect.width, videoRect.height)
    
        gl.clearColor(0.0, 0.0, 0.0, 1);
        gl.clear(gl.COLOR_BUFFER_BIT);
    
        gl.y.fill(width, height, videoFrame.subarray(0, uOffset));
        gl.u.fill(width >> 1, height >> 1, videoFrame.subarray(uOffset, uOffset + vOffset));
        gl.v.fill(width >> 1, height >> 1, videoFrame.subarray(uOffset + vOffset, videoFrame.length));
    
        gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
    
        gl.disable(gl.SCISSOR_TEST)
    } else if (this.ctx) {
        this.renderFrame2D(videoFrame, width, height, uOffset, vOffset, renderInfo);
    }
  }

  getCanvasDataURL = (mime) => {
    return this.canvas.toDataURL(mime, 1)
  }

  getCanvasSize = () => {
    return {
      width: this.canvas.width,
      height: this.canvas.height
    }
  }
}