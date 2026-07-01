self.Module = {
  onRuntimeInitialized: function () {
  }
}

self.onmessage = function(evt) {
  var evtType = evt.data['type'];

  if(evtType == 'init') {
    this.init(evt.data.option['maxChannel']);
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
    //this.setCodecType(codecType);
    assemList[ch].setCodecType(codecType);
  }
}


let startBit = ['00', '00', '00', '01'];

class FrameAssembly {
  constructor(_ch) {
    this.ch = _ch;
    this.codec = '';
    this.timestamp = 0;
    this.width = 0;
    this.height = 0;
    this.iframeIdx = -1;
    this.gop = 0;

    this.needMoreData = 0;
    this.frameSize = 0;
    this.remainSize = 0;
    this.readIdx = 0;
    this.csrcArray = [];

    this.continuousHeader = null;
    this.extendedHeader = null;

    this.isSpsRecv = false;
    this.tmpSPS = null;
    this.isPpsRecv = false;
    this.tmpPPS = null;

    this.restData = [];

    this.beforeFrameData = [];
    this.currentFrameData = [];
  }

  releaseFrame() {
    this.beforeFrameData = [];
    this.currentFrameData = [];
  }

  setCodecType(_codecType) {
    this.codec = _codecType;
  }

  /*
   * internal parsing function
   */
  charHexAndCal(input1, input2) {
    return (parseInt('0x' + input1) & parseInt('0x' + input2)).toString(16);
  }

  insertArr(data, add) {
    if(add == null)
      return data;
    
    for(var i = add.length - 1; i >= 0; i--) {
      data.unshift(add[i]);
    }
    return data;
  }

  byteToHexString(uint8arr) {
    if (!uint8arr) {
      return '';
    }
    
    var hexArr = [];
    for (var i = 0; i < uint8arr.length; i++) {
      var hex = (uint8arr[i] & 0xff).toString(16);
      hex = (hex.length === 1) ? '0' + hex : hex;
      hexArr[i] = hex;
    }
    
    return hexArr;
  }

  parse2Hex( hexStr ){
    // without '0x' frefix hexStr
    return parseInt( '0x'+hexStr , 16 );
  }


  readData(data, start, length) {
    return data.slice(start, start+length);
  }

  /* 
   *  frame header function
   */
  parse2RTSPHeader(data) {
    var rtspHeader = {};

    if(data == null || data.length < 4) {
      return null;
    }

    if(data[0] == '24') {
      rtspHeader['delimiter'] = '24';
    }
    else {
      return null;
    }

    rtspHeader['channelID'] = data[1];
    rtspHeader['payloadLen'] = parseInt(data[2]+data[3], 16);

    // debugLog(kDebugLogLow, "[RTSP Header] delimiter : " + rtspHeader['delimiter']);
    // debugLog(kDebugLogLow, "[RTSP Header] channelID : " + rtspHeader['channelID']);
    // debugLog(kDebugLogLow,"[RTSP Header] payloadLen : " + rtspHeader['payloadLen']);

    return rtspHeader;
  }

  parse2RTPHeader(data) {
    var rtpHeader = {};

    if(data == null || data.length < 12) {
      return null;
    }

    rtpHeader['ve1'] = data[0];
    rtpHeader['ve2'] = data[1];
    rtpHeader['seqNum'] = parseInt(data[2]+data[3], 16);
    rtpHeader['timestamp'] = parseInt(data[4]+data[5]+data[6]+data[7], 16);
    rtpHeader['syncSoruceID'] = parseInt(data[8]+data[9]+data[10]+data[11], 16);

    this.timestamp = rtpHeader['timestamp'];
    // console.log("time : " + rtpHeader['timestamp']);
    // debugLog(kDebugLogLow, "[RTP Header ve1 : " + rtpHeader['ve1']);
    // debugLog(kDebugLogLow, "[RTP Header ve2 : " + rtpHeader['ve2'] + "(" + data[1] + ")");
    // debugLog(kDebugLogLow, "[RTP Header seqNum : " + rtpHeader['seqNum']);
    // debugLog(kDebugLogLow, "[RTP Header time : " + rtpHeader['timestamp']);
    // debugLog(kDebugLogLow, "[RTP Header syncSource : " + rtpHeader['syncSoruceID']);

    return rtpHeader;
  }

  parse2IcodecHeader( data ){
    
    /*
      unsigned short index; // sizeof 2byte 
      unsigned short length; // sizeof 2byte
    */
    var icodecHeader = {
      chan : 0x00, codec : 0x00, flags : 0x00, version : 0x00, frameSize : 0x00000000,
      frameType : 0x00, subTimestamp : 0x00, resolution : 0x00, frameRate : 0x00, timestamp : 0x00000000,
      gstBuffer : 0x00000000, reserved : 0x00000000
    };

    icodecHeader.chan = parse2Hex ( data.splice(0, 1) );
    icodecHeader.codec = parse2Hex ( data.splice(0, 1) );
    icodecHeader.flags = parse2Hex ( data.splice(0, 1) );
    icodecHeader.version = parse2Hex ( data.splice(0, 1) );
    icodecHeader.frameSize = parse2Hex ( data.splice(0, 4) );

    icodecHeader.frameType = parse2Hex( data.splice(0, 1) );
    icodecHeader.subTimestamp = parse2Hex( data.splice(0, 1) );
    icodecHeader.resolution = parse2Hex( data.splice(0, 1) );
    icodecHeader.frameRate = parse2Hex( data.splice(0, 1) );
    icodecHeader.timestamp = parse2Hex( data.splice(0, 4) );

    icodecHeader.gstBuffer = parse2Hex( data.splice(0, 4) );
    icodecHeader.reserved = parse2Hex( data.splice(0, 4) );

    var result = { icodecHeader : null , frameData : null };

    result.icodecHeader = icodecHeader;
    result.frameData = data;
    
    return result;

  }


  // For Standard rtsp ( ex : vlc player )
  parse2RTPExtendedHeader( extendedHeader ){
    var extDataArr = this.readData(extendedHeader.data, 0, extendedHeader.data.length);
    /**
     * ID : indicator
     * Flags Comment : (b/B)(Meaningful bits)/(Reserved bits) , ex) 0/15-1 : 0 bit is meaningful, 1-15 bits reserved
     * Do not change order of below parsing code
     */
    extendedHeader.ararmInID = parse2Hex ( extDataArr.splice(0, 1) ); // 0x12
    extendedHeader.alarmInLength = parse2Hex ( extDataArr.splice(0, 1) );
    extendedHeader.alarmInFlags = parse2Hex ( extDataArr.splice(0, 2) ); // 0 / 15-1

    extendedHeader.alarmOutID = parse2Hex ( extDataArr.splice(0, 1) ); // 0x13
    extendedHeader.alarmOutLength = parse2Hex ( extDataArr.splice(0, 1) );
    extendedHeader.alarmOutFlags = parse2Hex ( extDataArr.splice(0, 2) ); // 0 / 15-1

    extendedHeader.MDID_unused = parse2Hex ( extDataArr.splice(0, 1) ); // 0x11
    extendedHeader.MDLength_unused = parse2Hex ( extDataArr.splice(0, 1) ); //BLOCK_W + BLOCK_W + SENS_MIN + SENS_MAX + MOTION RAW DATA

    extendedHeader.motionRawDataLength = parse2Hex ( extDataArr.splice(0, 2) ); 
    extendedHeader.motionBlockWidth = parse2Hex ( extDataArr.splice(0, 1) );
    extendedHeader.motionBlockHeight = parse2Hex ( extDataArr.splice(0, 1) );
    extendedHeader.motionSensitivityMin = parse2Hex ( extDataArr.splice(0, 1) );
    extendedHeader.motionSensitivityMax = parse2Hex ( extDataArr.splice(0, 1) );
    if( extendedHeader.motionRawDataLength != 0 ){
      extendedHeader.motionRawData = parse2Hex ( extDataArr.splice(0, extendedHeader.motionDataLength -  4) );
    }

    extendedHeader.motionAreaID = parse2Hex ( extDataArr.splice(0, 1) ); // 0x15
    extendedHeader.motionAreaLength = parse2Hex ( extDataArr.splice(0, 1) );
    extendedHeader.reserved_unused = parse2Hex ( extDataArr.splice(0, 2) );
    extendedHeader.motionAreaFlags = parse2Hex ( extDataArr.splice(0, 4) );// 3-0 / 31-4 , ex) 0x0(0000) : none, 0x1(0001) : area1, 0x5(0101) : area1 + area3, 0xF(1111) :  area1 + area2 + area3 + area4
    
    extendedHeader.timestampID = parse2Hex ( extDataArr.splice(0, 1) ); // 0x17
    extendedHeader.timestampLength = parse2Hex ( extDataArr.splice(0, 1) );
    extendedHeader.reserved_unused = parse2Hex ( extDataArr.splice(0, 2) );
    extendedHeader.timestamp = parse2Hex ( extDataArr.splice(0, 4) ); // GMT Timestamp

    extendedHeader.tamperDetectionID = parse2Hex ( extDataArr.splice(0, 1) ); // 0x14
    extendedHeader.tamperDetectionLength = parse2Hex ( extDataArr.splice(0, 1) );
    extendedHeader.tamperDetectionFlags = parse2Hex ( extDataArr.splice(0, 2) ); // 0 / 15-1

  }

  parse2NoneExtendedRtpData( data ){
    
    /*
      unsigned short index; // sizeof 2byte 
      unsigned short length; // sizeof 2byte
    */

    var result = { extendedHeader : null , frameData : null };
    
    var defApp = ( ( parseInt(data[0],16) & parseInt('0xff', 16) ) << 8 ) 
        | ( ( parseInt(data[1],16) & parseInt('0xff', 16) )  );
    var length = ( ( parseInt(data[2],16) & parseInt('0xff', 16) ) << 8 ) 
        | ( ( parseInt(data[3],16) & parseInt('0xff', 16) )  );

    length *= 4;

    data.splice( 0,  4 ); // delete index and length

    result.extendedHeader = {
      defApp : defApp, //timestamp and Event Status indicator
      data : data.splice( 0, length ),
      dataLength : length,
      length : length + 4
    };

    result.extendedHeader.remainSize = length - result.extendedHeader.data.length;
    result.frameData = data;
    
    return result;

  }

  isH264Iframe(data) {
    var fragmentType = parseInt(data[0], 16) & parseInt('1f', 16);
    var nalType = parseInt(data[1], 16) & parseInt('1f', 16);
    var startBit = parseInt(data[1], 16) & parseInt('80', 16);

    if(((fragmentType == 28 || fragmentType == 29) && nalType == 5 && startBit == 128)
       || fragmentType == 5) {
      return true;
    }

    return false;
  }

  isH265Iframe(data) {

    return false;
  }

  /*
   * Create Frame function
   */
  createH265Frame(data, rtpHeader) {
    if(data == null || rtpHeader == null) {
      return null;
    }

    var nal_unit_type = (parseInt('0x'+data[0]) >> 1) & parseInt('0x3f');

    switch(nal_unit_type) {
    case 0:		// NAL_TRAIL_N
	  case 1:		// NAL_TRAIL_R
	  case 2:		// NAL_TSA_N
	  case 3:		// NAL_TSA_R
	  case 4:		// NAL_STSA_N
	  case 5:		// NAL_STSA_R
	  case 6:		// NAL_RADL_N
	  case 7:		// NAL_RADL_R
	  case 8:		// NAL_RASL_N
	  case 9:		// NAL_RASL_R
	  case 16:	// NAL_BLA_W_LP
	  case 17:	// NAL_BLA_W_RADL
	  case 18:	// NAL_BLA_N_LP
	  case 19:	// NAL_IDR_W_RADL
	  case 20:	// NAL_IDR_N_LP
	  case 21:	// NAL_CRA_NUT
	  case 32:	// NAL_VPS
	  case 33:	// NAL_SPS
	  case 34:	// NAL_PPS
	  case 35:	// NAL_AUD
	  case 36:	// NAL_EOS_NUT
	  case 37:	// NAL_EOB_NUT
	  case 38:	// NAL_FD_NUT
	  case 39:	// NAL_SEI_PREFIX
	  case 40:	// NAL_SEI_SUFFIX

      if(nal_unit_type == 33) {
        this.iframeIdx++;
        this.gop = 0;
      }
      
      data = this.insertArr(data, startBit);

      break;
    case 49:
      var fua_order = parseInt(('0x'+data[2]) & 0xc0);
      var fua_nal_unit_type = parseInt(('0x'+data[2]) & 0x3f);

      var data0 = data[0];
      var data1 = data[1];

      var idx = 0;

      if(parseInt(fua_order) & parseInt('80', 16)) {
        var tmp = fua_nal_unit_type.toString(16);
        var nal_unit = parseInt((('0x' + data0) & 0x81).toString(16) | ('0x'+tmp << 1));

        var convert_nal_unit = nal_unit.toString(16);

        if(convert_nal_unit.length == 1) {
          convert_nal_unit = "0" + convert_nal_unit;
        }
        
        data = this.insertArr(data, ['00', '00', '00', '01', convert_nal_unit, data1]);

        idx += 6;

        this.gop++;
      }

      data.splice(idx, 3);
      
      break;
    default:
      break;
    }
    
    return data;
  }

  createH264Frame(data, rtpHeader) {
    if(data == null || rtpHeader == null) {
      return null;
    }

    var payloadType = parseInt(data[0], 16) & parseInt('1f', 16);

    if(this.isH264Iframe(data)) {
      this.isSpsRecv = this.isPpsRecv = false;
    }

    switch (payloadType) {
    case 1:
    case 5:
    case 6:
    case 7: // sps
    case 8: // pps
    case 9:

      // todo: Seed encrypt 처리해야함

      
      if(payloadType == 7) { // sps
        this.iframeIdx++;
        this.gop = 0;
        
        data = this.insertArr(data, startBit);

        this.isSpsRecv = true;
        this.tmpSPS = data;
      }

      if(payloadType == 8) { //pps
        data = this.insertArr(data, startBit);

        this.isPpsRecv = true;
        this.tmpPPS = data;
      }
      break;
    case 28:
      var fua_order = parseInt(data[1], 16) & parseInt('c0', 16);
      var fua_pt = parseInt(data[1], 16) & parseInt('1f', 16);
      payloadType = fua_pt;

      var tmpDataBit = data[0];

      var idx = 0;
      if(fua_order & parseInt('80', 16)) {
        var tmp = (parseInt(tmpDataBit, 16) & parseInt('e0', 16) | fua_pt);
        data = this.insertArr(data, ['00', '00', '00', '01', tmp.toString(16)]);
        idx += 5;

        this.gop++;
      }

      data.splice(idx, 2);
      break;
    default:
      break;
    }

    if(parseInt(rtpHeader['ve2'], 16) & parseInt('80', 16)) {
      if(payloadType == 5) {
        if(this.isSpsRecv) {
          data = this.insertArr(data, tmpSPS);
        }

        if(this.isPpsRecv) {
          data = this.insertArr(data, tmpPPS);
        }
      }
    }
    
    
    return data;
  }

  assemblyPacket(frameData) {
    if(this.remainSize < 0) {
      this.beforeFrameData = [];
      this.currentFrameData = [];
      this.frameSize = 0;

      this.testStr = "";
    }

    var arrayBuffer = new Uint8Array(frameData);
    var hexArr = this.byteToHexString(arrayBuffer);
    
    // Try complete extendedHeader data
    if ( this.extendedHeader != null && this.extendedHeader.remainSize > 0 ){
      var tmpData = hexArr.splice(0, this.extendedHeader.remainSize);

      this.extendedHeader.data = this.extendedHeader.data.concat(tmpData);
      this.extendedHeader.remainSize = this.extendedHeader.dataLength - this.extendedHeader.data.length;

      // Wait next packet data when not completed extendedHeader data this packet
      if( this.extendedHeader.remainSize > 0 ){
        return;
      }
    }

    if(this.restData.length > 0) {
      hexArr = this.insertArr(hexArr, this.restData);
      this.restData = [];
    }
    

    var hexLength = hexArr.length;
    for(this.readIdx = 0; this.readIdx < hexArr.length; ) {

      if(this.remainSize > 0) {
        var tmpData = this.readData(hexArr, this.readIdx, this.remainSize);
        this.readIdx += this.remainSize;

        if(this.needMoreData) {
          this.beforeFrameData = this.beforeFrameData.concat(tmpData);
          //this.currentFrameData.push(this.beforeFrameData);


          //self.postMessage({type:"frame", frame:this.beforeFrameData});
          var option = {
            type : 'frame',
            ch : this.ch,
            frame : this.beforeFrameData,
            codec : this.codec,
            timestamp : this.timestamp,
            width : this.width,
            height : this.height,
            iframeIdx : this.iframeIdx,
            gop : this.gop
          }

          self.postMessage(option);

          this.beforeFrameData = [];
        }
        else {
          this.beforeFrameData = this.beforeFrameData.concat(tmpData);
        }
        
        this.remainSize = 0;

        continue;
      }

      if(this.readIdx + 16 >= hexArr.length) {
        this.restData = this.readData(hexArr, this.readIdx, hexArr.length - this.readIdx);
        break;
      }

      var rtspHeader = {};
      var rtpHeader = {};
      var icodecHeader = {};
      var tmpData = hexArr;

      if( this.continuousHeader == null ){
        rtspHeader = this.parse2RTSPHeader(this.readData(hexArr, this.readIdx, 4));
        if(rtspHeader != null) {
          this.readIdx += 4;
        }
        else {
          this.readIdx += 1;
          continue;
        }

        rtpHeader = this.parse2RTPHeader(this.readData(hexArr, this.readIdx, 12));
        if(rtpHeader != null) {
          this.readIdx += 12;
        }

        this.needMoreData = ('0x'+rtpHeader['ve2']) & 0x80;

        tmpData = this.readData(hexArr, this.readIdx, rtspHeader['payloadLen'] - 12);
        this.readIdx += rtspHeader['payloadLen'] - 12;

        var cc = (parseInt('0x'+rtpHeader['ve1'],16)) & parseInt('0x0F', 16);
        if( cc != 0 ) { 
          csrcArray = new Array();
          for( var i = 0; i < cc; i++ ){
            csrcArray.push(tmpData.splice(0,4).join(''));
          }
        } 

        if((parseInt('0x'+rtpHeader['ve1'],16)) & parseInt('0x10', 16)) {
          
          var result = parse2NoneExtendedRtpData( tmpData );
          this.extendedHeader = result.extendedHeader;
          tmpData = result.frameData;

          // Wait next packet data when not completed extendedHeader data this packet
          if( this.extendedHeader.remainSize > 0 ){
            // Throw frame header info for next packet
            this.continuousHeader = {
              rtpHeader : rtpHeader,
              rtspHeader : rtspHeader
            };
            this.remainSize = 0;

            return;
          }else{
            parse2RTPExtendedHeader( this.extendedHeader );
          }

          /* 
             extendedHeader.data complete timing
          */
        }

      }else{
        rtspHeader = this.continuousHeader.rtspHeader;
        rtpHeader = this.continuousHeader.rtpHeader;
        tmpData = this.readData( hexArr, this.readIdx, rtspHeader['payloadLen'] - this.extendedHeader.length - 12 );
        
        parse2RTPExtendedHeader( this.extendedHeader );
        /* 
           extendedHeader.data complete timing
        */

        // init
        this.extendedHeader = null;
        this.continuousHeader = null;
      }

      if(this.codec == 'H265') {
        tmpData = this.createH265Frame(tmpData, rtpHeader);
      }
      else {
        tmpData = this.createH264Frame(tmpData, rtpHeader);
      }

      this.frameSize += tmpData.length;

      if(this.needMoreData && (this.readIdx <= hexArr.length)) {
        this.beforeFrameData = this.beforeFrameData.concat(tmpData);
        //this.currentFrameData.push(this.beforeFrameData);


        var option = {
          type : 'frame',
          ch : this.ch,
          frame : this.beforeFrameData,
          codec : this.codec,
          timestamp : this.timestamp,
          width : this.width,
          height : this.height,
          iframeIdx : this.iframeIdx,
          gop : this.gop
        }
        
  
        self.postMessage(option);
        //self.postMessage({type:"frame", frame:this.beforeFrameData});

        this.beforeFrameData = [];
      }
      else {
        this.beforeFrameData = this.beforeFrameData.concat(tmpData);
      }
    }

    this.remainSize = this.readIdx - hexArr.length;
    
    return null;
  };


}

var assemTimer = null;
var frameQueue = [];
var assemList = [];

function init(_maxChannel) {
  startAssemTimer();
  //FrameAssembly
  for(var i = 0; i < _maxChannel; i++) {
    var frameObj = new FrameAssembly(i);
    assemList.push(frameObj);
  }
}

function startAssemTimer() {
  if(assemTimer != null) {
    return false;
  }

  assemTimer = setInterval(function() {
    if(frameQueue.length > 0) {
      var frame = frameQueue.splice(0,1);
      //this.assemblyPacket(frame[0]);
      assemList[frame[0].ch].assemblyPacket(frame[0].frameData);
    }
  }, 1);

  return true;
}

function stopAssemTimer() {
  if(assemTimer == null) {
    return false;
  }

  clearInterval(assemTimer);

  return true;
}

