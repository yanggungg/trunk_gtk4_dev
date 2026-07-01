self.Module = {
  onRuntimeInitialized: function () {

  }
}



const kRtspNone             = 0;
const kRtspSendOption       = 1;
const kRtspSendDescribe     = 2;
const kRtspSendSetup        = 3;
const kRtspSendSetupSession = 4; // Set rtsp data (ex : meta, audio etc...?)
const kRtspSendLive         = 5;
const kRtspSendPlayback     = 6;
const kRtspSendPause        = 7;
const kRtspSendPaused       = 8;
const kRtspSendTeardown     = 9;
const kRtspStreaming        = 11;

let socketList  = [];
let isInit      = false;
let isReady     = false;
let isTerminating = false;


let packetSum = 0;
let packetCount = 0;

let isPacketReceiveCheckingIntervalRunning = false;
let packetReceiveCheckInterval = null;

class RTSPSocket {
  static WS_SERVER_CHECK_TIMEOUT = 30
  isCheckAlive = false
  isFrameDataReceived = false
  wsServerTimeoutCount = 0 
  wsServerDelayCheckerIntervalId = 0

  fetchCheckWebsocketServer = () => {
    self.postMessage( { type : "wsServerCheck" })
    this.socket.close() // Not terminating && socket close then nac try regenerateSocket
  }

  frameReceiveDelayInterval = () => {
    this.wsServerDelayCheckerIntervalId = setTimeout( () => {
      if( this.isFrameDataReceived ){
        this.isFrameDataReceived = false
        this.wsServerTimeoutCount = 0
      }else{
        this.wsServerTimeoutCount++

        if( this.wsServerTimeoutCount > RTSPSocket.WS_SERVER_CHECK_TIMEOUT ){ // 5 sec...
          this.fetchCheckWebsocketServer()
          this.stopWsServerDelayChecker( () => { 
            this.isFrameDataReceived = false 
          })
          return 
        }
      }
      this.frameReceiveDelayInterval()
    }, 1000 )
  }
  
  wsResponseDelayCheckInterval = () => {

    this.wsServerDelayCheckerIntervalId = setTimeout( () => {
      this.wsServerTimeoutCount++

      if( this.wsServerTimeoutCount > RTSPSocket.WS_SERVER_CHECK_TIMEOUT ){ // 5 sec...
        this.fetchCheckWebsocketServer()
        this.stopWsServerDelayChecker()
        return 
      }

      this.wsResponseDelayCheckInterval()
    }, 1000 )

  }

  startWsServerDelayChecker = ( startIntervalFunc ) => {
    this.wsServerTimeoutCount  = 0
    if( startIntervalFunc ){
      startIntervalFunc()
    }
  }

  stopWsServerDelayChecker = ( stopIntervalFunc ) => {
    if( this.wsServerDelayCheckerIntervalId != 0 ){
      clearTimeout( this.wsServerDelayCheckerIntervalId )
      this.wsServerDelayCheckerIntervalId = 0 
    }
    this.wsServerTimeoutCount  = 0
    if( stopIntervalFunc ){
      stopIntervalFunc()
    }
  }


  constructor(_url, _addr, _port, _ch, _userID, _userPW, _stream, _isItxRtsp) {
    this.url = _url;
    this.addr = _addr;
    this.port = _port;
    this.ch = _ch;
    this.userID = _userID;
    this.userPW = _userPW;
    this.stream = _stream;

    this.isItxRtsp = _isItxRtsp;
    this.isPlayback   = false;

    this.rtsp = _isItxRtsp ? new ITXRTSP() : new RTSP();
    this.rtsp.init(_addr, _port, _ch, _stream, _userID, _userPW, this.sendMsg);

    this.rtspStatus = kRtspNone;

    this.wait = false;

    this.readyState = false;
    this.terminateState = false;

    this.option = {};
    
    this.msgQueue = []; // Queue for messages sent before socket open
  }

  ready() {
    // Create WebSocket
    this.websocketInit(); // => onOpen
  }

  websocketInit( ){
    this.startWsServerDelayChecker( this.wsResponseDelayCheckInterval )
    this.socket = new WebSocket(this.url, "binary");
    this.socket.binaryType = 'arraybuffer';
    this.socket.onmessage = this.onMessage.bind(this);
    this.socket.onopen = this.onOpen.bind(this);
    this.socket.onerror = this.onError.bind(this);
    this.socket.onclose = this.onClose.bind(this);
  }

  connectRTSP( connectOption ) {
    // console.log("connectRTSP");

    if( connectOption ){
      this.isPlayback   = connectOption.isPlayback;
      this.rtsp.update( connectOption );
    }

    if(this.rtspStatus == kRtspNone) {
      let msg = this.rtsp.startRTSP();

      this.rtspStatus = kRtspSendOption;
      this.sendMsg(msg);
    }
    else if(this.rtspStatus == kRtspSendOption) {
      let msg = this.rtsp.sendDescribe(0, null, null, null, null);

      this.rtspStatus = kRtspSendDescribe;
      this.sendMsg(msg);
    }
    else if(this.rtspStatus == kRtspSendSetup) {
      let msg = this.rtsp.sendSetup(0,
                                    this.option["realm"],
                                    this.option["nonce"],
                                    this.option["uri"],
                                    this.option["response"],
                                    null);

      this.rtspStatus = kRtspSendSetup;
      this.sendMsg(msg);
    }
    else if(this.rtspStatus == kRtspSendSetupSession) {
      let msg = this.rtsp.sendSetup(0,
                                    this.option["realm"],
                                    this.option["nonce"],
                                    this.option["uri"],
                                    this.option["response"],
                                    this.option["session"]);
      

      if( !this.isPlayback ){
        this.rtspStatus = kRtspSendLive;
      }else{
        this.rtspStatus = kRtspSendPlayback;
      }
      this.sendMsg(msg);
    }
    else if(this.rtspStatus == kRtspSendLive ) {
      let msg = this.rtsp.sendLive(this.option);

      this.rtspStatus = kRtspStreaming;
      this.sendMsg(msg);
    }
    else if(this.rtspStatus == kRtspSendPlayback){
      let msg = this.rtsp.sendPlayback(this.option);

      this.rtspStatus = kRtspStreaming;
      this.sendMsg(msg);
    }
    else if( this.rtspStatus == kRtspSendPaused ){
      if( !this.isPlayback ){
        this.rtspStatus = kRtspSendLive;
      }else{
        this.rtspStatus = kRtspSendPlayback;
      }
      this.connectRTSP();
    }
  }
  
  reconnectRTSP( connectOption ) {

    if( connectOption ){
      this.isPlayback   = connectOption.isPlayback;
      this.rtsp.update( connectOption );
    }
    
    let msg = this.isPlayback ? this.rtsp.sendPlayback(this.option)  : this.rtsp.sendLive(this.option) 

    this.rtspStatus = kRtspStreaming;
    // console.log(`[WS_DEBUG] reconnectRTSP sent. status set to kRtspStreaming. msg length: ${msg.length}`)
    this.sendMsg(msg);
  }

  disconnectRTSP(){
    // console.log("disconnectRTSP");

    if( this.rtspStatus != kRtspNone ){
      // let msg = this.rtsp.sendTeardown( this.option );
      let msg = this.rtsp.sendPause( this.option );
      this.rtspStatus = kRtspSendTeardown;
      // console.log(`[WS_DEBUG] disconnectRTSP: Sending PAUSE (soft disconnect). status: kRtspSendTeardown`)
      this.sendMsg(msg);
      
      if(this.disconnectTimeoutId) clearTimeout(this.disconnectTimeoutId);
      this.disconnectTimeoutId = setTimeout(() => {
          // console.log(`[WS_DEBUG] disconnectRTSP: Timeout waiting for Teardown OK. Force triggering disconnectDone.`);
          self.postMessage({type:"disconnectDone", ch:this.ch});
          this.rtspStatus = kRtspNone;
          this.disconnectTimeoutId = null; 
      }, 500);
    }else{
      // console.log(`[WS_DEBUG] disconnectRTSP: No active RTSP session. Closing socket directly.`)
      
      // If no session, wait for socket close event is slow. Send event directly.
      self.postMessage({type:"disconnectDone", ch:this.ch}); 
      this.socket?.close();
    }

  }

  sendMsg(_msg) {
    // console.log("SendMsg : " + _msg);
    let buf = new ArrayBuffer(_msg.length);
    let bufView = new Uint8Array(buf);
    
    for (let i=0; i < _msg.length; i++) {
      bufView[i] = _msg.charCodeAt(i);
    }

    if( this.socket.readyState === WebSocket.OPEN ){
      this.socket.send(bufView);
    } else if ( this.socket.readyState === WebSocket.CONNECTING ) {
      // console.log(`[WS_DEBUG] Socket connecting. Queuing message length: ${_msg.length}`);
      this.msgQueue.push(bufView);
    } else {
      // console.log(`[WS_DEBUG] Socket not open (State: ${this.socket.readyState}). Message dropped.`);
    }

    if( this.rtspStatus == kRtspStreaming ){
      this.startWsServerDelayChecker( () => {
        this.isFrameDataReceived = false
        this.frameReceiveDelayInterval()
      })
    }else{
      this.stopWsServerDelayChecker( () => {
        this.isFrameDataReceived = false
      })
      this.startWsServerDelayChecker( this.wsResponseDelayCheckInterval() )
    }
  }

  onOpen() {
    // console.log(`[WS_DEBUG] socketOpened ch:${this.ch}`);
    self.postMessage({type:"socketOpened", ch:this.ch});
    this.readyState = true;
    
    // Flush queue
    while(this.msgQueue.length > 0){
        let buf = this.msgQueue.shift();
        // console.log(`[WS_DEBUG] onOpen: Flushing queued message length: ${buf.byteLength}`);
        this.socket.send(buf);
    }
    this.stopWsServerDelayChecker()
    this.isCheckAlive = true // start check alive 
    this.runSessionMaintainInterval()

    if( !this.readyState ){
      this.readyState = true
      checkWsReadyState()
    }
  }

  onMessage(ev) {
    let arrayBuffer = new Uint8Array(ev.data);
    let str = "";
    let respSplit = [];

    // Optimize: Only convert to string if it looks like an RTSP text message (starts with 'R' = 0x52)
    // Interleaved binary data (RTP) usually starts with '$' (0x24).
    if (arrayBuffer[0] === 0x52 ) { 
      // Safety cap: RTSP headers shouldn't be huge. Convert at most 4KB to avoid stack overflow or slowness.
      const maxHeaderSize = 4096;
      const lengthToConvert = Math.min(arrayBuffer.length, maxHeaderSize);
      // Use TextDecoder if available for better performance, falling back to fromCharCode
      if (typeof TextDecoder !== 'undefined') {
        str = new TextDecoder().decode(arrayBuffer.subarray(0, lengthToConvert));
      } else {
        str = String.fromCharCode.apply(null, arrayBuffer.subarray(0, lengthToConvert));
      }
      respSplit = str.split('\n');
      
      if(respSplit[0].indexOf("RTSP/1.0") >= 0) {
        // console.log(str);
      }
    }
    
    if(this.rtspStatus == kRtspStreaming) {
      if(respSplit.length > 0 && respSplit[0].indexOf("RTSP/1.0 200 OK") >= 0) {
        // console.log(`[WS_DEBUG] Received 200 OK for Streaming. Ch:${this.ch}`)
        self.postMessage({type:"rtspConnect", connect:1, ch:this.ch});
      }else if( respSplit.length > 0 && respSplit[0].indexOf("RTSP/1.0 403 Forbidden") >= 0 ){
        self.postMessage({type:"rtspConnect", connect:-1, ch:this.ch});
      }
    }else{
      this.stopWsServerDelayChecker()
    }

    if(this.rtspStatus == kRtspSendTeardown ){
      if(respSplit.length > 0 && respSplit[0].indexOf("RTSP/1.0 200 OK") >= 0) {
        // console.log(`[WS_DEBUG] Received 200 OK for Teardown(Pause). Closing Socket. Ch:${this.ch}`)
        this.socket.close();
        self.postMessage({type:"disconnectDone", ch:this.ch});
        this.rtspStatus = kRtspNone;
        return;
      }
    }

    if(this.rtspStatus == kRtspSendPause ){
      if(this.pauseTimeoutId) {
        clearTimeout(this.pauseTimeoutId);
        this.pauseTimeoutId = null; 
      }
      if(respSplit.length > 0 && respSplit[0].indexOf("RTSP/1.0 200 OK") >= 0) {
        // console.log(`[WS_DEBUG] Received 200 OK for Pause. Ch:${this.ch}`)
        self.postMessage({type:"pauseDone", ch:this.ch});
        this.rtspStatus = kRtspSendPaused;
        this.isCheckAlive = true // start check alive 
        this.runSessionMaintainInterval()
        return;
      }
    }

    if( this.rtspStatus == kRtspSendPaused // puased state 
      || this.rtspStatus == kRtspNone  // ready state
      || this.rtspStatus == kRtspSendTeardown )
    {
      if(respSplit.length > 0 && respSplit[0].indexOf("RTSP/1.0 200 OK") >= 0) {
        
        if( this.rtspStatus == kRtspSendTeardown ){
          // console.log(`[WS_DEBUG] Received 200 OK for Teardown (Pause). Triggering disconnectDone.`);
          
          if(this.disconnectTimeoutId) clearTimeout(this.disconnectTimeoutId);
          this.disconnectTimeoutId = null;

          self.postMessage({type:"disconnectDone", ch:this.ch});
          this.rtspStatus = kRtspNone;
          return;
        }

        // console.log( str )
        this.isCheckAlive = true // kick check alive 
        this.runSessionMaintainInterval()

        return;
      }
    }else{
      // when receviced response another request status 
      this.isCheckAlive = false // disable check alive 
      if( this.sessionMaintainId != null ){ clearTimeout( this.sessionMaintainId ) }
    }
    
    if( this.rtspStatus != kRtspStreaming || (respSplit.length > 0 && respSplit[0].indexOf("RTSP/1.0") >= 0)) {
      if(respSplit.length > 0 && respSplit[0].indexOf("RTSP/1.0 200 OK") >= 0) {
        if(this.rtspStatus == kRtspSendSetup) {
          for(let i = 0; i < respSplit.length; i++) {
            if(respSplit[i].indexOf("H264/90000") >= 0) {
              self.postMessage({type:"codec", codec:"H264", ch:this.ch});
              break;
            }
            else if(respSplit[i].indexOf("H265/90000") >= 0) {
              self.postMessage({type:"codec", codec:"H265", ch:this.ch});
              break;
            }
          }
        }
        
        if(this.rtspStatus >= kRtspSendSetupSession) {
          for(let i = 0; i < respSplit.length; i++) {
            if(respSplit[i].indexOf("Session") >= 0) {
              let subSplit = respSplit[i].split(";");

              for(let j = 0; j < subSplit.length; j++) {
                if(subSplit[j].indexOf("Session") >= 0) {
                  let tmp = subSplit[j].split(":");

                  if(tmp.length >= 2) {
                    this.option["session"] = tmp[1].replace(/ /gi, "");
                  }
                }
              }

            }
            else if( respSplit[i].indexOf("rtptime=") >= 0 ){
              let urlParam = respSplit[i].split(";").splice(1);
              let rtptime = 0;
              for( let j = 0 ; j < urlParam.length; j++ ){
                if( urlParam[j].indexOf("rtptime=") >= 0 ){
                  rtptime = parseInt(urlParam[j].split("=")[1]);
                }
              }
              self.postMessage({type:"initRtptime", rtptime:rtptime, ch:this.ch});
            }
            else if( respSplit[i].indexOf("clock=") >= 0 ){
              function getTimeFormat( str ){
                if( str == null || str == "" ) return null;

                return {
                  "yyyyMMdd" : str.split("T")[0],
                  "HHmmss.sss": str.split("T")[1].split("Z")[0]
                }
              }
              let range = respSplit[i].replace(/\r/gi, "").split("clock=")[1].split("-");
              let start = getTimeFormat(range[0]); 
              let end = getTimeFormat(range[1]);

              self.postMessage({type:"initRange", range:{start : start, end : end, ch:this.ch}});
            }
          }
        }

        this.connectRTSP();
      }
      else if(respSplit.length > 0 && respSplit[0].indexOf("RTSP/1.0 401 Unauthorized") >= 0) {
        let splitWWW = respSplit[2].split(' ');
        
        let realm = "";
        let nonce = "";

        for(let i = 0; i < splitWWW.length; i++) {
          let tmp = splitWWW[i].split('=');
          if(tmp.length == 2) {
            if(tmp[0] == "realm") {
              realm = (tmp[1].replace(/[\", \r, \s, ]/gi, ""));
            }
            else if(tmp[0] == "nonce") {
              nonce = ((tmp[1].replace(/[\", \r, \s, ]/gi, "")));
            }
          }
        }

        let method = "";
        let uri = "";

        if(this.rtspStatus == kRtspSendDescribe) {
          method = "DESCRIBE";
          if(this.isItxRtsp) {
            uri = "rtsp://" + this.rtsp.addr + "/live";
          }
          else {
            uri = "rtsp://" + this.rtsp.hostAddr + "/live/" + this.rtsp.streamQuery;
          }
        }
        else {
          method = "SETUP";
          if(this.isItxRtsp) {
            uri = "rtsp://" + this.rtsp.addr + "/live";
          }
          else {
            uri = "rtsp://" + this.rtsp.hostAddr + "/live/" + this.rtsp.streamQuery + this.rtsp.streamVideoQuery;
          }
        }
        
        let response = this._makeDigest(method, realm, uri, nonce);

        if(this.rtspStatus == kRtspSendDescribe) {
          this.rtspStatus = kRtspSendSetup;
          let msg = this.rtsp.sendDescribe(1, realm, nonce, uri, response);
          this.sendMsg(msg);

          this.option["realm"] = realm;
          this.option["nonce"] = nonce;
          this.option["uri"] = uri;
          this.option["response"] = response;
        }
        else if(this.rtspStatus == kRtspSendSetup) {
          if( !this.isPlayback ){
            this.rtspStatus = kRtspSendLive;
          }else{
            this.rtspStatus = kRtspSendPlayback;
          }
          let msg = this.rtsp.sendSetup(0, realm, nonce, uri, response, null);
          this.sendMsg(msg);

          this.option["realm"] = realm;
          this.option["nonce"] = nonce;
          this.option["uri"] = uri;
          this.option["response"] = response;
        }
        else if(this.rtspStatus == kRtspSendSetupSession) {
          // this.rtspStatus = kRtspSendSetupSession;
          // let msg = this.rtsp.sendSetup(0, realm, nonce, uri, response);
          // this.sendMsg(msg);
        }
      }
    }
    else {

      this.isFrameDataReceived = true
      if( !isPacketReceiveCheckingIntervalRunning ){
        //_testlog(` Data packet recevice start `)
        isPacketReceiveCheckingIntervalRunning = true;
        packetReceiveCheckInterval = setInterval( () => {
          //_testlog(` Received packet size per second : ${packetSum / 1024 / 1024} MB/s ` );
          //_testlog(` Received packet count per second : ${packetCount} packet/s ` );
          packetSum = 0;
          packetCount = 0;
        }, 1000)
      }

      packetSum += ev.data.byteLength;
      packetCount++;

      let objData = {
        type: "vFrame",
        videoData: arrayBuffer,//arrayBuffer
        ch:this.ch
      }
      self.postMessage(objData, [objData.videoData.buffer]);
      
    }
  }

  onError() {
    // console.log("onError");
    this.stopWsServerDelayChecker()
  }
  onClose() {
// console.log("onClose");
this.stopWsServerDelayChecker()

this.rtspStatus = kRtspNone;
self.postMessage({ type:"socketClosed", ch:this.ch });
    if( isTerminating ){
      this.terminateState = true
      checkWsTerminateState();
    }
  }

  onPause() {
    // console.log(`[WS_DEBUG] onPause (Original) called. Current Status: ${this.rtspStatus}, Socket Ready: ${this.socket?.readyState}`)
    
    // Safety Force Reply: If no session or socket not open, just say done.
    if( this.rtspStatus == kRtspNone || !this.socket || this.socket.readyState !== WebSocket.OPEN ){
       // console.log(`[WS_DEBUG] onPause: No active session/socket to pause. Force triggering pauseDone.`)
       self.postMessage({type:"pauseDone", ch:this.ch});
       return;
    }

    if( this.rtspStatus == kRtspSendPaused ){
      // Already paused
      // console.log(`[WS_DEBUG] onPause: Already paused. Triggering pauseDone.`)
      self.postMessage({type:"pauseDone", ch:this.ch});

    } else if ( this.rtspStatus == kRtspSendPause ) {
      // console.log(`[WS_DEBUG] onPause: Already waiting for PAUSE response. Ignoring duplicate request.`);
      return;
    } else{
      let msg = this.rtsp.sendPause(this.option);
  
      this.rtspStatus = kRtspSendPause;
      // console.log(`[WS_DEBUG] onPause: Sending PAUSE command.`)
      this.sendMsg(msg);
      
      if(this.pauseTimeoutId) clearTimeout(this.pauseTimeoutId);
      this.pauseTimeoutId = setTimeout(() => {
          // console.log(`[WS_DEBUG] onPause: Timeout waiting for 200 OK. Force triggering pauseDone.`);
          self.postMessage({type:"pauseDone", ch:this.ch});
          this.pauseTimeoutId = null;
      }, 500);
    }
  }

  sessionMaintainId = null
  runSessionMaintainInterval = ( ) => {
    
    this.sessionMaintainId = setTimeout( () => {
      if( this.isCheckAlive ){
        let msg = this.rtsp.sendPause( this.option ) // select heartbeat message
        
        this.sendMsg(msg);
      }
      this.sessionMaintainId = null
    }, 10000 )
  }


  /* digest */
  _encryptMd5(plainText) {
    let hash = CryptoJS.MD5(plainText).toString();

    return hash;
  }

  _makeDigest(method, realm, uri, nonce) {
    let h1 = this.userID + ":" + realm + ":" + this.userPW;
    let h2 = method + ":" + uri;
    let md5_h1 = this._encryptMd5(h1);
    let md5_h2 = this._encryptMd5(h2);

    let response = this._encryptMd5(md5_h1 + ":" + nonce + ":" + md5_h2);

    return response;
  }
}

// ws.js interface
self.onmessage = function(evt) {
  let evtType = evt.data["type"];
  let option = evt.data["option"];

  if(evtType == "init") {
    if( !isInit ){
      let moduleRoot = evt.data.option.moduleRoot;
      // self.importScripts(moduleRoot + "test/testKit.js");
      self.importScripts(moduleRoot + "lib/crypto-js.js");
      self.importScripts(moduleRoot + "service/network/ITXrtsp.js")
      self.importScripts(moduleRoot + "service/network/rtsp.js") ;
      isInit = true;
      //_testlog( " ws init ");
      //runPerformanceTimer("ws");
    }
    self.postMessage( {type:"initDone"} )
  }
  else if(evtType =="ready") {
    
    this.ready( 
            option["url"],
            option['addr'],
            option['port'],
            option['maxChannel'],
            option['userId'],
            option['userPw'],
            option['stream'],
            option["isItxRtsp"]
    );
    socketList.forEach( ( socket ) => {
      socket.ready()
    })
    self.postMessage({type:"readyDone"})
  }
  else if( evtType =="terminate" ){
    //_testlog("ws worker onTerminate")
    if( isPacketReceiveCheckingIntervalRunning ){
      isPacketReceiveCheckingIntervalRunning = false;
      if( packetReceiveCheckInterval != null ){
        clearInterval( packetReceiveCheckInterval ); 
        packetReceiveCheckInterval = null;
      }
    }
    isTerminating = true;

    socketList.forEach(( socket ) => {
      socket.disconnectRTSP()
      socket.readyState = false
    })

  }
  else if(evtType == "connect") {
    this.connect(evt.data['chList'], evt.data["connectOption"]);
  }
  else if(evtType == "disconnect") {
    this.disconnect( evt.data['chList'] );
  }
  else if(evtType == "pause") {
    this.pause( evt.data['chList'] ) ;
  }
  else if(evtType == "reconnect") {
    this.reconnect( evt.data['chList'], evt.data['connectOption'] ) ;
  }
  else if(evtType == "lock" ){
    for(let ch = 0; ch < this.maxSocket; ch++) {
      socketList[ch].wait = true;
    }
  }
  else if(evtType == "unlock" ){
    for(let ch = 0; ch < this.maxSocket; ch++) {
      socketList[ch].wait = false;
    }
  }
  else if(evtType == "hold" ){
    console.log("ws : hold signal received")
  }
  
  else if( evtType =="regenerateRtspSocket" ){
    socketList[ evt.data['ch'] ].websocketInit();
  }
  
}

function ready(_url, _addr, _port, _maxChannel, _userID, _userPW, _stream, _isItxRtsp) {
  // Create RTSPSocket list
  this.url = _url;
  this.isItxRtsp = _isItxRtsp;
  
  if( _isItxRtsp ){

    this.maxSocket = 1;

  }else{

    if(_maxChannel < 4 || _maxChannel > 16) {
      this.maxSocket = 16;
    }else{
      this.maxSocket = _maxChannel;
    }

  }

  for(let i = 0; i < this.maxSocket; i++) {
    let socket = new RTSPSocket(this.url, _addr, _port, i, _userID, _userPW, _stream, _isItxRtsp);
    socketList.push(socket);
  }
}

function checkWsReadyState(){
  let allReady = true

  socketList.forEach( (socket) => {
    allReady = allReady && socket.readyState
  })

  if( allReady ) {
    self.postMessage( {type:"readyDone"} );
  }
}

function checkWsTerminateState(){
  let allTerminated = true

  socketList.forEach( (socket) => {
    allTerminated = allTerminated && socket.terminateState
  })

  if( allTerminated ) {
    self.postMessage( {type:"terminateDone"} )
    socketList = [];
  }

  isTerminating = false
}

function searchActiveChannel( callback, chList ){
  for(let i = 0; i < chList.length; i++) {
    if(chList[i] == 1) {
      callback(i);
    }
  }
}

// _chList for RtspSocket created each for channel
function doRtspOperation( operation, _chList, additionalParam ){
  // console.log(`[WS_DEBUG_INTERNAL] doRtspOperation called. Op:${operation} isItxRtsp:${this.isItxRtsp} ChList:${_chList}`);
  if( this.isItxRtsp ){
    additionalParam ? socketList[0][operation]( additionalParam ) : socketList[0][operation]( )
  }else{
    searchActiveChannel( function( ch ){
      // console.log(`[WS_DEBUG_INTERNAL] searchActiveChannel found ch:${ch}. Executing ${operation}`);
      additionalParam ? socketList[ch][operation]( additionalParam ) : socketList[ch][operation]( )
    }, _chList  )
  } 
}

function connect(_chList, _connectOption ) {
  doRtspOperation( "connectRTSP", _chList, _connectOption );
}

function disconnect( _chList ){
  doRtspOperation( "disconnectRTSP", _chList );
}

function pause( _chList ){
  doRtspOperation( "onPause", _chList );
}

function reconnect( _chList, _connectOption ){
  doRtspOperation( "reconnectRTSP", _chList, _connectOption );
}
