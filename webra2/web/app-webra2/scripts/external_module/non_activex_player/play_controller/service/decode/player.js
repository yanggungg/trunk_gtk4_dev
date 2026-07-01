var playerModuleRoot = "";

var isInit = false;

var enqueueIframeOnly = false;
var isDecoding = false;
var decodingTimer = null;
var decoderQueue = [];

var nowFrameInfo = null;

var decodeSleepCnt = 0;


self.Module = {
  // libffmpeg.js loaded callback.
  onRuntimeInitialized: function () {
    isInit = true;
    initDecoder();
    self.postMessage({type : "initDone"});
  }
}

self.onmessage = function (evt) {
  var objEvt = evt.data
  switch (objEvt.type) {
  case "init": // INIT
    if(!isInit) {
      
      self.playerModuleRoot = objEvt.option.moduleRoot+"lib/";
      
      self.importScripts(self.playerModuleRoot+"libffmpeg.js");
      
      /**
       * Real init is Module.onRuntimeInitialized
       */

      
    }else{
      self.postMessage({type : "initDone"});
    }
    break;
  case "ready":
    startTimer();
    self.postMessage({ type : "readyDone" });
    break;
  case "clear" :
    this.clearDecodingState();
    break;
  case "terminate":
    this.releaseDecoder();
    this.clearDecodingState();
    self.postMessage({type:"terminateDone"});
    break;
  case "decode":
    if( enqueueIframeOnly && ( objEvt["frameType"] != "1" ) ){
      return false;
    }

    decoderQueue.push(objEvt);
    break;
  default :
    break;
  }
}

function initDecoder() {
  // Global variable 'Module' mean is libffmpeg.js
  this.videoCallback = Module.addFunction(function (ch, buff, size, width, height) {
    if(size == -1) {
      isDecoding = false;
      return;
    } 

    var outArray = Module.HEAPU8.subarray(buff, buff + size);
    var data = new Uint8Array(outArray);
    var objData = {
      type        : "video",
      ch          : ch,
      data        : data,
      size        : size,
      width       : width,
      height      : height,
      frameRate   : nowFrameInfo.frameRate,
      timestamp   : nowFrameInfo.timestamp,
      recFlag     : nowFrameInfo.recFlag,
      recReason   : nowFrameInfo.recReason,
      motionFlag  : nowFrameInfo.motionFlag,
      alarmFlag   : nowFrameInfo.alarmFlag,
    };
    // osd option
    self.postMessage(objData, [objData.data.buffer]);
    
    isDecoding = false;
  }, 'viiiii');

  Module._initDecoder(0, this.videoCallback);

}

function releaseDecoder() {
  if(decodingTimer != null) {
    clearInterval(decodingTimer);
    decodingTimer = null;
  }

  decoderQueue = [];
}

function clearDecodingState(){
  decoderQueue = [];
  nowFrameInfo = null;
  isDecoding = false;
  enqueueIframeOnly = false;
}

function popPFrames(){
  var idxArr = [];
  for( var i in decoderQueue ){
    if( decoderQueue[i].frameType != 1 ){
      idxArr.push(i)
    }
  }
  
  for( var i=idxArr[idxArr.length]; i >= 0; i--  ){
    decoderQueue.splice(i,1)
  }
}

function startTimer() {

  decodingTimer = setInterval(function() {
    if(decoderQueue.length > 60) {
      clearDecodingState();
    }else if( decoderQueue.length > 30 ){
      // popPFrames();
      enqueueIframeOnly = true;
    }else{
      enqueueIframeOnly = false;
    }

    if(isDecoding) {
      if(decodeSleepCnt >= 2 * 1000 * 10) {
        decodeSleepCnt = 0;
      }
      else {
        decodeSleepCnt++;
        return;
      }
    }
    
    
    if(decoderQueue.length > 0) {
      nowFrameInfo = decoderQueue.splice(0,1)[0];
      if( enqueueIframeOnly && ( nowFrameInfo.frameType != 1 ) ){
        return;
      }

      this.openDecoder(
        nowFrameInfo.ch, 
        nowFrameInfo.data, 
        nowFrameInfo.length, 
        nowFrameInfo.codecType, 
        nowFrameInfo.iframeIdx, 
        nowFrameInfo.gop
        );
    }
  }, 2);
}

function openDecoder(ch, data, size, codecType, iframeIdx, gop) {
  decodeSleepCnt = 0;
  gop -= 1;
  var typeArray = new Uint8Array(data);
  var buffer = Module._malloc(size);
  Module.HEAPU8.set(typeArray, buffer);

  isDecoding = true;
  Module._openDecoder(ch, buffer, size, codecType, iframeIdx, gop);
  Module._free(buffer);

}


