var isInit = false;
var maxChannel = 0;
var assemTimer = null;
var frameQueue = [];
var frameMakerList = [];

self.Module = {
  onRuntimeInitialized: function () { 
  }
}

self.onmessage = function(evt) {
  var evtType = evt.data['type'];

  if(evtType == 'init') {
    if( !isInit ){
      self.importScripts( evt.data.option.moduleRoot+"service/make_frame/frame_itx.js" )
      isInit = true;
      this.init(evt.data.option['maxChannel']);
    }
    self.postMessage({type:"initDone"});
  }
  else if(evtType == 'ready') {
    self.ready();
    self.postMessage({type:"readyDone"});
  }
  else if( evtType =="terminate" ){
    this.stopAssemTimer();
    frameMakerList = [];
    frameQueue = [];
    self.postMessage({type:"terminateDone"});
  }
  else if(evtType == 'inputPacket') {
    var packetData = evt.data;
    frameQueue.push(packetData);
  }
  else if(evtType == 'reslse') {
    //this.reslseFrame();
  }
  else if(evtType == 'codec') {
    var codecType = evt.data['codec'];
    var ch = evt.data['ch'];
  }
  else if(evtType == 'clear') {
    this.stopAssemTimer();
    frameMakerList = [];
    frameQueue = [];
    ready();
  }
}

function init( _maxChannel ){
  maxChannel = _maxChannel;
}

function ready() {
  startAssemTimer();
  //FrameAssembly
  for(var i = 0; i < maxChannel; i++) {
    frameMakerList.push( new FrameITX() );
  }
}

function startAssemTimer() {
  if(assemTimer != null) {
    return false;
  }

  assemTimer = setInterval(function() {
    
    if(frameQueue.length > 0) {
      var frame = frameQueue.splice(0,1);
      let frameResultList = frameMakerList[frame[0].ch].makeFrame(frame[0].frameData)
      frameResultList.forEach( ( frameResult ) => {
        const message = { type : 'frame' }
        Object.assign( message, frameResult )
        
        if( message.frame && message.frame.buffer ){
          self.postMessage( message, [message.frame.buffer] )
        }else{
          self.postMessage( message )
        }
      })
    }
  }, 1);

  return true;
}

function stopAssemTimer() {
  if(assemTimer == null) {
    return false;
  }

  clearInterval(assemTimer);

  assemTimer = null;

  return true;
}
