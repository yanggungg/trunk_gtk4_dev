
// NEED TO testKit.js for //_testlog
// 'OPTIONS rtsp://192.168.120.148:7571/live/main0 RTSP/1.0\r\nCSeq: 1\n\n\n\n'
// 'DESCRIBE rtsp://192.168.120.148:7571/live/main0 RTSP/1.0\r\nCSeq: 2\r\nAccept: application/sdp\n\n'

var RTSP = function() {

  this.addr = "127.0.0.1";
  this.port = 80;
  this.hostAddr = this.addr + ":" + this.port;

  this.ch = 0;
  this.stream = "main0"
  this.streamQuery = this.stream + this.ch.toString;
  this.streamVideoQuery = "/video0";

  this.cSeq = 1;
}

RTSP.prototype.init = function(addr, port, ch, stream, userId, userPw, sendFunc) {
  this.addr = addr;
  this.port = port;
  this.hostAddr = this.addr + ":" + this.port;

  this.ch = ch;
  this.stream = stream == 0? "main"+this.ch : "second"+this.ch;

  this.urlPrefix = "/live/";
  this.streamQuery = this.stream;// + this.ch.toString();
  this.streamVideoQuery = "/video0";

  this.userId = userId;
  this.userPw = userPw;

  this.cSeq = 1;

  this.sendMsg = sendFunc;
};

RTSP.prototype.update = function( connectOption ){
  this.stream = connectOption.stream == 0 ? "main"+this.ch : "second"+this.ch;
  this.streamQuery = this.stream; 
};


RTSP.prototype.startRTSP = function() {
  this.cSeq = 1;

  return this.sendOption();
};

RTSP.prototype.sendOption = function() {
  var reqMsg = 'OPTIONS rtsp://'+ this.hostAddr + this.urlPrefix + this.streamQuery
    +' RTSP/1.0\r\nCSeq: ' + this.cSeq + '\r\n\r\n';
  return reqMsg;
};

RTSP.prototype.sendDescribe = function(reqType, realm, nonce, uri, response) {
  var reqMsg;

  this.cSeq += 1;

  if(reqType == 0) {
    reqMsg = 'DESCRIBE rtsp://'+ this.hostAddr + this.urlPrefix + this.streamQuery
      +' RTSP/1.0\r\nCSeq: ' + this.cSeq +
      '\r\nAccept: application/sdp' + '\r\n\r\n';
  }
  else if(reqType == 1) {
    reqMsg = 'DESCRIBE rtsp://'+ this.hostAddr + this.urlPrefix + this.streamQuery
      +' RTSP/1.0\r\n';
    var secondLine ='CSeq: ' + this.cSeq + '\r\nAccept: application/sdp' + '\r\n';
    var thirdBase = "Authorization: Digest ";
    var thirdUserName = "username=\"" + this.userId + "\", ";
    var thirdRealm = "realm=\"" + realm + "\", ";
    var thirdNonce = "nonce=\"" + nonce + "\", ";
    var thirdUri = "uri=\"" + uri + "\", ";
    var thirdResponse = "response=\"" + response + "\"";

    reqMsg += secondLine + thirdBase + thirdUserName + thirdRealm + thirdNonce + thirdUri + thirdResponse + "\r\n\r\n";

    //_testlog(reqMsg);
  }

  return reqMsg;
};

RTSP.prototype.sendSetup = function(reqType, realm, nonce, uri, response, session) {
  var reqMsg;

  this.cSeq += 1;

  reqMsg = 'SETUP rtsp://'+ this.hostAddr + this.urlPrefix + this.streamQuery + this.streamVideoQuery +' RTSP/1.0\r\n';
  reqMsg += 'CSeq: ' + this.cSeq + '\r\n';
  reqMsg += 'Blocksize: 64000\r\n'
  

  if(session == null) {
    reqMsg += 'Transport: RTP/AVP/TCP;unicast;interleaved=0-1\r\n'
  }
  else {
    reqMsg += 'Transport: RTP/AVP/TCP;unicast;interleaved=4-5\r\n'
    reqMsg += 'Session: ' + session + '\r\n'
  }
  
  reqMsg += "Authorization: Digest ";
  reqMsg += "username=\"" + this.userId + "\", ";
  reqMsg += "realm=\"" + realm + "\", ";
  reqMsg += "nonce=\"" + nonce + "\", ";
  reqMsg += "uri=\"" + uri + "\", ";
  reqMsg += "response=\"" + response + "\"\r\n\r\n";

  //_testlog(reqMsg);

  return reqMsg;
};

RTSP.prototype.sendLive = function(option) {
  var reqMsg;

  this.cSeq += 1;

  reqMsg = 'PLAY rtsp://'+ this.hostAddr + this.urlPrefix + this.streamQuery +' RTSP/1.0\r\n';
  reqMsg += 'CSeq: ' + this.cSeq + '\r\n';
  reqMsg += 'Range: npt=1-\r\n'
  reqMsg += 'Session: ' + option["session"] + '\r\n'
  reqMsg += "Authorization: Digest ";
  reqMsg += "username=\"" + this.userId + "\", ";
  reqMsg += "realm=\"" + option["realm"] + "\", ";
  reqMsg += "nonce=\"" + option["nonce"] + "\", ";
  reqMsg += "uri=\"" + option["uri"] + "\", ";
  reqMsg += "response=\"" + option["response"] + "\"\r\n\r\n";

  //_testlog(reqMsg);

  return reqMsg;
};

RTSP.prototype.sendPause = function(option) {
  var rqMsg;

  this.cSeq += 1;

  reqMsg = 'PAUSE rtsp://'+ this.hostAddr + this.urlPrefix + this.streamQuery +' RTSP/1.0\r\n';
  reqMsg += 'CSeq: ' + this.cSeq + '\r\n';
  reqMsg += 'Session: ' + option["session"] + '\r\n\r\n';

  return reqMsg;
  
};

// RTSP.prototype.receiveMsg = function(msg) {
//   //_testlog("rtsp : " + msg);
//   this.sendDescribe(0);
// };
