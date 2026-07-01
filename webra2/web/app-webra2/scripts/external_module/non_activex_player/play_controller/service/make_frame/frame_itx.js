const HEX_TWO_CHAR_INITIALIZING_ARRAY = []
for( let hex = 0; hex <= 0xFF; hex++ ){
  if( hex < 0x10 ){
    HEX_TWO_CHAR_INITIALIZING_ARRAY.push( '0'+hex.toString(16) )
  }else{
    HEX_TWO_CHAR_INITIALIZING_ARRAY.push( hex.toString(16) )
  }
}

const HEX_TWO_CHAR_TO_INT_INITIALIZING_MAP = {}
for( let hex = 0; hex <= 0xFF; hex++ ){
  HEX_TWO_CHAR_TO_INT_INITIALIZING_MAP[ HEX_TWO_CHAR_INITIALIZING_ARRAY[hex] ] = hex
}

const parse2Hex = ( hexObj ) => {
  let hexStr = ""
  if( typeof( hexObj ) == 'object' && hexObj instanceof Array ){
    let idx = 0 
    while( idx < hexObj.length ){
      hexStr += hexObj[idx++]
    } 
  }else if( typeof( hexObj ) == 'string' ){
    hexStr = hexObj 
  }
  
  // without '0x' frefix hexStr
  return parseInt( '0x'+hexStr , 16 );
}

const byteToHexString = (uint8arr) => {
  if (!uint8arr) {
    return '';
  }
  
  var hexArr = [];
  for (var i = 0; i < uint8arr.length; i++) {
    hexArr[i] = HEX_TWO_CHAR_INITIALIZING_ARRAY[ uint8arr[i] & 0xff ]
  }
  
  return hexArr;
}

const spliceAndAllocAttr = ( obj, attr, dataArr, size ) => {
  if( dataArr.length > 0 && dataArr.length >= size && size != 0 ){
    let subArr = dataArr.splice( 0, size )
    if( subArr.length == 1 ){
      obj[ attr ] = parse2Hex( subArr [ 0 ] )
    }else{
      obj[ attr ] = parse2Hex( subArr )
    }
  }
}

class FrameITX {
  #frameBuffer = [];
  #frame = new AsemblyProcessingFrameInfo();
  #rtpSeqNum = -1;
  #nowRTSPPayloadSize = 0

  constructor() {}

  init = () => {
  }

  getrtpseqNum = ()=>{return this.#rtpSeqNum}

  makeFrame = (packetData) => {
    const RESULT_FRAME_LIST = []
    const nowWSPayload = byteToHexString( packetData );
    
    this.#frameBuffer = this.#frameBuffer.concat( nowWSPayload )
    // this.#frameBuffer.push.apply(this.#frameBuffer, nowWSPayload);


    while(this.#frameBuffer.length > 0)  {
      if(this.#frame.rtspHeader == null) {
        const result = this.#parseHeader(new RTSPHeader())

        if(result.parsingResult == Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT) {
          break;
        } else if(result.parsingResult == Header.PARSING_RESULT.FAIL) {
          continue;
        }

        this.#frame.rtspHeader = result.header;
        
        this.#nowRTSPPayloadSize = this.#frame.rtspHeader.payloadLen
        
      }

      if(this.#frame.rtpHeader == null) {
        const result = this.#parseHeader(new RTPHeader());

        if(result.parsingResult == Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT) {
          break;
        } else if(result.parsingResult == Header.PARSING_RESULT.FAIL) {
          continue;
        }

        this.#frame.rtpHeader = result.header;

        if(this.#rtpSeqNum == -1 && this.#frame.rtpHeader.seqNum == 0) {
          this.#rtpSeqNum = 0;
        }
        else if( this.#rtpSeqNum == -1 && this.#frame.rtpHeader.seqNum > 0 ){
          this.#rtpSeqNum = this.#frame.rtpHeader.seqNum
        }
        else if( ( ( this.#rtpSeqNum + 1 ) % 0x10000 ) != this.#frame.rtpHeader.seqNum) {
          this.#rtpSeqNum = this.#frame.rtpHeader.seqNum
          this.#clearHeader(true);
          break;
        }
        this.#rtpSeqNum = this.#frame.rtpHeader.seqNum                

        this.#nowRTSPPayloadSize -= this.#frame.rtpHeader.length 
      }

      if( this.#frame.extendedRtpHeader == null && 
          this.#frame.rtpHeader != null && 
          this.#frame.rtpHeader.hasExtension != 0 ) {
        const result = this.#parseHeader(new ExtensionRTPHeader());

        if(result.parsingResult == Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT) {
          break;
        } else if(result.parsingResult == Header.PARSING_RESULT.FAIL) {
          continue;
        }

        this.#frame.extendedRtpHeader = result.header;
        this.#nowRTSPPayloadSize -= this.#frame.extendedRtpHeader.length        
      }

      if(this.#frame.itxRtspHeader == null) {
        const result = this.#parseHeader(new ITXRtspHeader());

        if(result.parsingResult == Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT) {
          break;
        } else if(result.parsingResult == Header.PARSING_RESULT.FAIL) {
          continue;
        }

        this.#frame.itxRtspHeader = result.header;

        this.#frame.frameDataLength = this.#frame.itxRtspHeader.frameSize;

        this.#nowRTSPPayloadSize -= this.#frame.itxRtspHeader.length
        
      }

      if(this.#frame.data.length < this.#frame.itxRtspHeader.frameSize) {

        if(this.#frameBuffer.length < this.#nowRTSPPayloadSize ) {
          break;
        }else{
          this.#frame.data.push.apply( this.#frame.data, this.#removeData( this.#frameBuffer, 0, this.#nowRTSPPayloadSize ) )
          this.#nowRTSPPayloadSize = 0
          this.#clearHeader(false);
        }
        
      }
      
      if(this.#frame.data.length == this.#frame.itxRtspHeader.frameSize) {
        
        const uint8FrameDataArray = new Uint8Array( this.#frame.data.length )
        for( let i = 0 ; i < this.#frame.data.length; i++ ){
          uint8FrameDataArray[ i ] = HEX_TWO_CHAR_TO_INT_INITIALIZING_MAP[ this.#frame.data[i] ]
        }
        const resultFrame = {
          frame      : uint8FrameDataArray,
          codec      : this.#frame.itxRtspHeader.getCodec(),
          timestamp  : this.#frame.itxRtspHeader.timestamp * 1000 + this.#frame.itxRtspHeader.subTimestamp * 5 ,
          ch         : this.#frame.itxRtspHeader.chan,
          iframeIdx  : this.#frame.itxRtspHeader.iframeIdx,
          gop        : this.#frame.itxRtspHeader.gop,
          frameRate  : this.#frame.itxRtspHeader.frameRate,
          frameType  : this.#frame.itxRtspHeader.frameType,
          resolution : this.#frame.itxRtspHeader.resolution,
          recFlag    : this.#frame.itxRtspHeader.flags,
          recReason  : this.#frame.itxRtspHeader.recReason,
          motionFlag : false,
          alarmFlag  : false
        };

        if( this.#frame.extendedRtpHeader != null ){
          resultFrame.motionFlag = this.#frame.extendedRtpHeader.isMotionOn
          resultFrame.alarmFlag  = this.#frame.extendedRtpHeader.isAlarmOn
        }

        this.#clearHeader(true);

        RESULT_FRAME_LIST.push( resultFrame )
      }

    }

    return RESULT_FRAME_LIST;
  }

  #clearHeader = ( isClearTotalFrame ) => {
    this.#frame.rtspHeader = null;
    this.#frame.rtpHeader = null;
    if( isClearTotalFrame ) {
      this.#frame.extendedRtpHeader = null;
      this.#frame.itxRtspHeader = null;
      this.#frame = null;
      this.#frame = new AsemblyProcessingFrameInfo();
    }
  }

  #parseHeader = ( header ) => {
    const result = {
      header : null,
      parsingResult : Header.PARSING_RESULT.SUCCESS
    }

    result.parsingResult = header.parsing( this.#frameBuffer )
    
    switch( result.parsingResult ){
      case Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT :
        break
      case Header.PARSING_RESULT.FAIL :
        this.#removeData( this.#frameBuffer, 0, 1 )
        this.#clearHeader(true);
        break
      case Header.PARSING_RESULT.SUCCESS :
        this.#removeData( this.#frameBuffer, 0, header.length )
        result.header = header 
        break
    }

    return result
  }

  #readData = (data, start, length) => {
    return data.slice(start, start+length);
  }

  #removeData = (data, start, length) => {
    return data.splice(start, start+length);
  }
}


class AsemblyProcessingFrameInfo {
  codec = ''
  rtspHeader = null//new RTSPHeader()
  rtpHeader = null//new RTPHeader()
  ccidList = null
  extendedRtpHeader = null//new ExtensionRTPHeader()
  itxRtspHeader = null//new ITXRtspHeader() // icodec header
  timestamp = ''
  size = 0
  data = []
  frameDataLength = 0
}

class Header {
  length = 0

  constructor() {
    if (new.target == Header) {
      throw new Error(" Header is interface ")
    }
  }

  parsing = (data) => {
    let parsingResult = this.doParsing( data )
    return parsingResult
  }

  doParsing = ( data ) => {
    throw new Error(" Parsing must be implemented ")
  }

  getHeaderData = ( data ) => {
    return data.slice( 0, this.length ) 
  }

  static PARSING_RESULT = {
    FAIL: -1,
    REMAIN_DATA_TOO_SHORT: -2,
    SUCCESS: 0,
  }
}

class RTSPHeader extends Header {
  constructor() {
    super()
  }
  // 4 BYTE
  length = 4

  delimiter = 0x00
  channelID = 0x00
  payloadLen = 0x0000

  doParsing = (data) => {
    if (data == null || data.length < this.length) {
      return Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT;
    }

    const headerData = this.getHeaderData( data )

    if ( headerData[0] == '24' ) {
      this.delimiter = '24';
    } else {
      return Header.PARSING_RESULT.FAIL;
    }

    this.channelID = parse2Hex( headerData[1] );
    this.payloadLen = parse2Hex( headerData[2] + headerData[3] );

    return Header.PARSING_RESULT.SUCCESS;
  }
}

class RTPHeader extends Header {
  constructor() {
    super()
  }
  // 12 ~ n BYTE
  length = 12

  ve1 = 0x00
  hasExtension = 0x00 // forth bit of ve1
  cc = 0x00 // bellow 4bit of ve1 / Contribute Source ID Count

  ve2 = 0x00
  marker = 0x00 // first bit of ve2

  seqNum = 0x0000
  timestamp = 0x00000000
  syncSoruceID = 0x00000000
  csrcIdArray = []

  doParsing = (data) => {
    if (data.length < 1) return Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT

    this.ve1 = parse2Hex(data[0])
    this.hasExtension = this.ve1 & 0x10
    this.cc = this.ve1 & 0x0F

    if (this.cc > 1) {
      this.length = this.length + ((this.cc - 1) * 4)
    }
    if (data.length < this.length) return Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT
    const headerData = this.getHeaderData( data )

    this.ve2 = parse2Hex(headerData[1])
    this.marker = this.ve2 & 0x80
    this.seqNum = parse2Hex(headerData[2] + headerData[3])
    this.timestamp = parse2Hex(headerData[4] + headerData[5] + headerData[6] + headerData[7])
    this.syncSoruceID = parse2Hex(headerData[8] + headerData[9] + headerData[10] + headerData[11])

    let cursor = 12
    for (let i = 0; i < this.cc - 1; i++) {
      this.csrcIdArray.push( headerData.slice( cursor + (i * 4), cursor + (i * 4) + 4 ) );
    }

    return Header.PARSING_RESULT.SUCCESS
  }
}

class ExtensionRTPHeader extends Header {
  constructor() {
    super()
  }
  // 0 ~ RTP_X_LEN * 4 + 4 BYTE
  length = 0

  defApp = 0x0000
  headerLength = 0x0000

  alarmInFlags = 0x0000
  alarmOutFlags = 0x0000

  motionRawDataLength = 0x0000
  motionBlockWidth = 0x00
  motionBlockHeight = 0x00
  motionSensitivityMin = 0x00
  motionSensitivityMax = 0x00
  motionRawData = null // Variable length decided by motionRawDataLength

  motionAreaReserved = 0x0000
  motionAreaFlags = 0x00000000

  timestampReserved = 0x0000
  timestamp = 0x000000

  tamperDetectionFlags = 0x0000

  isAlarmOn = false
  isMotionOn = false

  #completeAlarmInPart = (partArr) => {

    if (partArr.length < 2) return
    spliceAndAllocAttr(this, "alarmInFlags", partArr, 2)
    this.isAlarmOn = this.isAlarmOn || ((this.alarmInFlags & 0x01) > 0)

  }

  #completeAlarmOutPart = (partArr) => {
    if (partArr.length < 2) return
    spliceAndAllocAttr(this, "alarmOutFlags", partArr, 2)
    this.isAlarmOn = this.isAlarmOn || ((this.alarmOutFlags & 0x01) > 0)

  }

  #completeMotionPart = (partArr) => {
    if (partArr.length < 6) return
    spliceAndAllocAttr(this, "motionRawDataLength", partArr, 2)
    spliceAndAllocAttr(this, "motionBlockWidth", partArr, 1)
    spliceAndAllocAttr(this, "motionBlockHeight", partArr, 1)
    spliceAndAllocAttr(this, "motionSensitivityMin", partArr, 1)
    spliceAndAllocAttr(this, "motionSensitivityMax", partArr, 1)

    if (this.motionRawDataLength > 0) {
      this.motionRawData = partArr // Allocate all remain data
    }
  }

  #completeMotionAreaPart = (partArr) => {
    if (partArr.length < 6) return
    spliceAndAllocAttr(this, "motionAreaReserved", partArr, 2)
    spliceAndAllocAttr(this, "motionAreaFlags", partArr, 4)

    this.isMotionOn = (this.motionAreaFlags & 0x0f) > 0
  }

  #completeTimestampPart = (partArr) => {
    if (partArr.length < 6) return
    spliceAndAllocAttr(this, "timestampReserved", partArr, 2)
    spliceAndAllocAttr(this, "timestamp", partArr, 4)
  }

  #completeTamperDetectionPart = (partArr) => {
    if (partArr.length < 2) return
    spliceAndAllocAttr(this, "tamperDetectionFlags", partArr, 2)
  }

  doParsing = (data) => {

    if (data.length < 4) return Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT

    this.defApp = parse2Hex(data[0] + data[1])
    this.length = parse2Hex(data[2] + data[3]) * 4 // Unit is 4byte 
    this.length += 4 // Add defApp and length size to header length 
    if (data.length < this.length) return Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT

    /**
     * ID : indicator
     * Flags Comment : (b/B)(Meaningful bits)/(Reserved bits) , ex) 0/15-1 : 0 bit is meaningful, 1-15 bits reserved
     */

    let headerData = this.getHeaderData( data )

    let extDataArr = headerData.slice(4, this.length);
    while (extDataArr.length != 0) {
      const partId = parse2Hex(extDataArr.splice(0, 1))
      const partLength = parse2Hex(extDataArr.splice(0, 1))

      switch (partId) {
        case ExtensionRTPHeader.ALARM_IN_ID:
          this.#completeAlarmInPart(extDataArr.splice(0, partLength))
          continue
        case ExtensionRTPHeader.ALARM_OUT_ID:
          this.#completeAlarmOutPart(extDataArr.splice(0, partLength))
          continue
        case ExtensionRTPHeader.MOTION_ID:
          this.#completeMotionPart(extDataArr.splice(0, partLength))
          continue
        case ExtensionRTPHeader.MOTION_AREA_ID:
          this.#completeMotionAreaPart(extDataArr.splice(0, partLength))
          continue
        case ExtensionRTPHeader.TIMESTAMP_ID:
          this.#completeTimestampPart(extDataArr.splice(0, partLength))
          continue
        case ExtensionRTPHeader.TAMPER_DETECTION_ID:
          this.#completeTamperDetectionPart(extDataArr.splice(0, partLength))
          continue
        default:
          extDataArr = []
      }
    }

    return Header.PARSING_RESULT.SUCCESS
  }

  static ALARM_IN_ID = 0x12
  static ALARM_OUT_ID = 0x13
  static MOTION_ID = 0x11
  static MOTION_AREA_ID = 0x15
  static TIMESTAMP_ID = 0x17
  static TAMPER_DETECTION_ID = 0x14

}

class ITXRtspHeader extends Header {
  constructor() {
    super()
  }
  // 24 BYTE
  length = 24

  chan = 0x00
  codec = 0x00
  flags = 0x00 /* upper 2bit of 3rd byte */
  recReason = 0x00 /* upper 6bit of 3rd byte */
  version = 0x00
  frameSize = 0x00000000
  frameType = 0x00
  subTimestamp = 0x00
  resolution = 0x00
  frameRate = 0x00
  timestamp = 0x00000000
  gstBuffer = 0x00000000
  reserved = 0x00000000
  gop = 0x0000 /* below 16bit of reserved */
  iframeIdx = 0x0000 /* upper 16bit of reserved */

  doParsing = (data) => {

    if (data.length < this.length) return Header.PARSING_RESULT.REMAIN_DATA_TOO_SHORT

    let headerData = this.getHeaderData( data )

    this.chan = parse2Hex(headerData[0])
    this.codec = parse2Hex(headerData[1])
    const recFlagAndReason = parse2Hex(headerData[2])
    this.flags = recFlagAndReason & 0xC0 // 2bit
    this.recReason = recFlagAndReason & 0x3F // 6bit
    this.version = parse2Hex(headerData[3])
    headerData.splice(0, 4)

    this.frameSize = parse2Hex(headerData[3] + headerData[2] + headerData[1] + headerData[0])
    headerData.splice(0, 4)

    this.frameType = parse2Hex(headerData[0])
    this.subTimestamp = parse2Hex(headerData[1])
    this.resolution = parse2Hex(headerData[2])
    this.frameRate = parse2Hex(headerData[3])
    headerData.splice(0, 4)
    
    this.timestamp = parse2Hex(headerData[3] + headerData[2] + headerData[1] + headerData[0])
    headerData.splice(0, 4)

    this.gstBuffer = parse2Hex(headerData[0] + headerData[1] + headerData[2] + headerData[3])
    headerData.splice(0, 4)

    this.reserved = parse2Hex(headerData[3] + headerData[2] + headerData[1] + headerData[0])
    headerData.splice(0, 4)
    this.gop = (this.reserved & 0xFF) + 1
    this.iframeIdx = this.reserved >> 16


    return Header.PARSING_RESULT.SUCCESS
  }

  getCodec = () => {
    switch (this.frameType) {
      case ITXRtspHeader.FRAME_TYPE.AUDIO:
        return 'audio'
      case ITXRtspHeader.FRAME_TYPE.META:
        return 'meta'
      default: // VIDEO FRAME TYPE
        switch (this.codec) {
          case ITXRtspHeader.VIDEO_CODEC.H265_1:
          case ITXRtspHeader.VIDEO_CODEC.H265_2:
            return "H265"
          default:
            return "H264"
        }
    }

  }

  static VIDEO_CODEC = {
    H264_P: 1,
    H264_I: 2,
    JPEG: 3,
    MJPEG_I: 4,
    MJPEG_P: 5,
    H264_MP: 6,
    H264_MI: 7,
    H264_HP: 7,
    H264_HI: 9,
    H265_1: 10,
    H265_2: 11,
  }

  static AUDIO_CODEC = {
    URAW: 0,
    ARAW: 1,
    G723: 2
  }

  static META_CODEC = {
    META_1: 10,
    META_2: 12
  }

  static FRAME_TYPE = {
    P: 0,
    I: 1,
    N: 2, // NULL FRAME
    START: 3,
    END: 4,
    REVERSE_I: 5,
    END_DATA: 8,
    START_DATA: 9,
    AUDIO: 10,
    AUDIO_MUTE: 11,
    OVERLAPPED: 14, // DISK OVERRLAPPED NOW PLAYBACK FRAME
    META: 20
  }
}
