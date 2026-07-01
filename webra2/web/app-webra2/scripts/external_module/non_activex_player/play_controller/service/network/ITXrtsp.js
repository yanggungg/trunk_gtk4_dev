
// NEED TO testKit.js for //_testlog
// 'OPTIONS rtsp://192.168.120.148:7571/live/main0 RTSP/1.0\r\nCSeq: 1\n\n\n\n'
// 'DESCRIBE rtsp://192.168.120.148:7571/live/main0 RTSP/1.0\r\nCSeq: 2\r\nAccept: application/sdp\n\n'

const le = '\r\n'; // Line End

var ITXRTSP = function() {

  this.addr = "127.0.0.1";
  this.port = 80;
  this.hostAddr = this.addr + ":" + this.port;

  this.ch = 0;
  this.stream = "main0"
  this.streamQuery = this.stream + this.ch.toString;
  this.streamVideoQuery = "/video0";

  this.itxVideoChanMask = "";
  this.itxMetaChanMask = "";
  this.itxAudioChanMask = "";

  this.playbackOption = {
    startTime         : 0, // Unixtimestamp
    endTime           : 0, // Unixtimestamp
    direction         : "Forward",
    speed             : 1
  }

  this.cSeq = 1;
}

ITXRTSP.prototype.init = function(addr, port, ch, stream, userId, userPw, sendFunc) {
  this.addr = addr;
  this.port = port;
  this.hostAddr = this.addr + ":" + this.port;

  this.ch = ch;
  this.stream = stream;

  this.urlPrefix = "/live";
  this.streamQuery = stream == 0 ? "/main"+this.ch : "/second"+this.ch;
  this.streamVideoQuery = "/track0";

  this.userId = userId;
  this.userPw = userPw;

  this.cSeq = 1;

  this.sendMsg = sendFunc;
};

ITXRTSP.prototype.update = function( connectOption ){
  if( connectOption.isPlayback ){
    this.urlPrefix                            = "/playback"
    this.playbackOption.startTime             = connectOption.playbackOption.startTime;
    this.playbackOption.endTime               = connectOption.playbackOption.endTime;
    this.playbackOption.direction             = connectOption.playbackOption.direction == 0 ? "Forward" : "Backward";
    this.playbackOption.speed                 = connectOption.playbackOption.speed;
  }else{
    this.urlPrefix = "/live"
  }
  
  this.IFrameOnly       = connectOption.isIFrameOnly ? 1 : 0;
  this.stream           = connectOption.stream;
  this.itxVideoChanMask = this.getActiveChannelMask( connectOption.itxVideoChannels );
  this.itxAudioChanMask = this.getActiveChannelMask( connectOption.itxAudioChannels );
  this.itxMetaChanMask = this.itxVideoChanMask;
};

ITXRTSP.prototype.startRTSP = function() {
  this.cSeq = 1;

  return this.sendOption();
};

ITXRTSP.prototype.sendOption = function() {
  var reqMsg = 'OPTIONS rtsp://'+ this.addr + this.urlPrefix +' RTSP/1.0'+ le
    +'CSeq: ' + this.cSeq + le 
    +'User-Agent: ITX Security ' + le
    + le;

  return reqMsg;
};

ITXRTSP.prototype.sendDescribe = function(reqType, realm, nonce, uri, response) {
  var reqMsg;

  this.cSeq += 1;

  if(reqType == 0) {
    reqMsg = 'DESCRIBE rtsp://'+ this.addr + this.urlPrefix
      +' RTSP/1.0\r\nCSeq: ' + this.cSeq +
      '\r\nAccept: application/sdp' + '\r\n' + 'User-Agent: ITX Security ' + '\r\n\r\n';
  }
  else if(reqType == 1) {
    reqMsg = 'DESCRIBE rtsp://'+ this.addr + this.urlPrefix
      +' RTSP/1.0\r\n';
    var secondLine ='CSeq: ' + this.cSeq + '\r\nAccept: application/sdp' + '\r\n';
    var thirdBase = "Authorization: Digest ";
    var thirdUserName = "username=\"" + this.userId + "\", ";
    var thirdRealm = "realm=\"" + realm + "\", ";
    var thirdNonce = "nonce=\"" + nonce + "\", ";
    var thirdUri = "uri=\"" + uri + "\", ";
    var thirdResponse = "response=\"" + response + "\"\r\n";
    var fourthUserAgent = "User-Agent: ITX Security "
    
    reqMsg += secondLine + thirdBase + thirdUserName + thirdRealm + thirdNonce + thirdUri + thirdResponse + fourthUserAgent + "\r\n\r\n";

    //_testlog(reqMsg);
  }

  return reqMsg;
};

ITXRTSP.prototype.sendSetup = function(reqType, realm, nonce, uri, response, session) {
  var reqMsg;

  this.cSeq += 1;

  reqMsg = 'SETUP rtsp://'+ this.addr + this.urlPrefix + this.streamVideoQuery +' RTSP/1.0\r\n';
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
  reqMsg += "response=\"" + response + "\"\r\n";
  reqMsg += 'User-Agent: ITX Security ' + "\r\n\r\n";

  //_testlog(reqMsg);

  return reqMsg;
};

ITXRTSP.prototype.sendLive = function(option) {
  var reqMsg;

  this.cSeq += 1;

  var streamIdx = this.stream == 0? 1:2;

  reqMsg = 'PLAY rtsp://'+ this.addr + this.urlPrefix + 
                      '?Live_stream_index='       + streamIdx + 
                      '&Iframe_only='             + this.IFrameOnly+
                      '&Live_video_channel_mask=' + this.itxVideoChanMask + 
                      '&Live_audio_channel_mask=' + this.itxAudioChanMask +
                      '&Live_meta_channel_mask='  + this.itxMetaChanMask + 
                      '/' +' RTSP/1.0' + le;

  reqMsg += 'CSeq: ' + this.cSeq + le;
  reqMsg += 'Session: ' + option["session"].replace("\r","") + le;
  reqMsg += 'Range: npt=0.000-' + le;
  reqMsg += 'User-Agent: ITX Security ' + le;
  reqMsg += le;

  //_testlog(reqMsg);

  return reqMsg;
};

ITXRTSP.prototype.sendPlayback = function(option) {
  var reqMsg;

  this.cSeq += 1;

  var streamIdx = this.stream == 0? 1:2;

  reqMsg = 'PLAY rtsp://'+ this.addr + this.urlPrefix + 
                      '?Stream_index='          + streamIdx +
                      '&Iframe_only='           + this.IFrameOnly +
                      '&Pb_video_channel_mask=' + this.itxVideoChanMask +
                      '&Pb_start_time='         + this.playbackOption.startTime +
                      '&Pb_end_time='           + this.playbackOption.endTime +
                      '&Pb_direction='          + this.playbackOption.direction +
                      '&Pb_speed='              + this.playbackOption.speed +
                      '&Pb_audio_channel_mask=' + '0x00000000' + 
                      '&Pb_rate_ctl=1'+'/' +' RTSP/1.0' + le; // Pb_rate_ctl = 1 : playback stream sending per second,  0 : sending bulk

  reqMsg += 'CSeq: ' + this.cSeq + le;
  reqMsg += 'Session: ' + option["session"].replace("\r","") + le;
  reqMsg += 'Range: npt=0.000-' + le;
  reqMsg += 'User-Agent: ITX Security ' + le;
  reqMsg += le;

  //_testlog(reqMsg);

  return reqMsg;
};

ITXRTSP.prototype.sendPause = function(option) {
  var reqMsg;

  this.cSeq += 1;

  reqMsg = 'PAUSE rtsp://'+ this.addr + this.urlPrefix +' RTSP/1.0 ' + le;
  reqMsg += 'CSeq: ' + this.cSeq + le;
  reqMsg += 'Session: ' + option["session"] + le;
  reqMsg += 'User-Agent: ITX Security ' + le;
  reqMsg += le;

  return reqMsg;
  
};

ITXRTSP.prototype.sendTeardown = function(option) {
  var reqMsg;

  this.cSeq += 1;

  reqMsg = 'TEARDOWN rtsp://'+ this.addr + this.urlPrefix + ' RTSP/1.0' + le;
  reqMsg += 'CSeq: ' + this.cSeq + le;
  reqMsg += 'Session: ' + option["session"] + le;
  reqMsg += 'User-Agent: ITX Security ' + le;
  reqMsg += le;

  return reqMsg;
  
};

ITXRTSP.prototype.getActiveChannelMask = function(_chList) {
  let result = 0;

  _chList.forEach( ( chActive, index ) => {
    if( chActive == 1 ){
      result += Math.pow( 2, index )
    }
  })

  return `0x${result.toString(16)}`;
}


