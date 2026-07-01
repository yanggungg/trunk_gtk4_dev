class DrawJob{
  
  ch                = 0
  isFirstFrame      = true
  intervalTime      = 33
  intervalId        = null
  videoQueue        = []
  aiDetectedQeueue  = []
  audioQueue        = []
  sendDrawFunc      = () => { console.log("sendDrawFunc not implemented!!")}
  alertFirstFrameInfo = () => { console.log("alertFirstFrameInfo not implemented!!")}

  previousTime       = 0
  previousIframeIdx  = 0
  previousGop        = 0

  nowConnInfo = { isMultiChannelConnected : false }

  

  constructor( ch, sendDrawFunc, alertFirstFrameInfo  ){
    this.ch             = ch;
    this.sendDrawFunc   = sendDrawFunc;
    this.alertFirstFrameInfo  = alertFirstFrameInfo
  }

  draw( fData ){
    this.sendDrawFunc( fData )
  }

  startDrawTimeout(){
    this.intervalId = setTimeout( 
        () => {
          var fData = this.videoDequeue();
          if( fData != null ){
            // this.intervalTime = this.calcIntervalTime ( fData.frameRate ) ;
            this.draw( fData );
          }
          this.startDrawTimeout();
        }, 
        this.intervalTime 
    )
  }

  startDrawInterval() {
    this.intervalId = setTimeout( () => {
      var fData = this.videoDequeue();
      if (fData != null) {

        let mDataListAtFrame = []
        for (var mData = this.aiDetectedDequeue(fData.timestamp); mData != null; mData = this.aiDetectedDequeue(fData.timestamp)) {
          mDataListAtFrame.push( mData )
        }

        let aDatatAtFrame = this.audioDequeue( fData.timestamp )
        
        if( this.isFirstFrame ){
          this.alertFirstFrameInfo( {
            ch        : fData.ch,
            width     : fData.width,
            height    : fData.height
          })
          this.isFirstFrame = false
        }
        
        this.draw({
          ch        : fData.ch,
          frameData : fData,
          metaDataList : mDataListAtFrame,
          audioData : aDatatAtFrame
        });

        
      }
      this.startDrawInterval();
    }, this.intervalTime  );
  }

  run(  ) {
    this.startDrawInterval();

  }

  pause() {
    if( this.intervalId != null ) {
      clearInterval( this.intervalId );
      clearTimeout( this.intervalId );
    };
  }

  clear () {
    this.videoQueue       = [];
    this.aiDetectedQeueue = [];
    this.audioQueue      = [];
  }

  stop() {
    this.pause();
    this.clear();
    this.isFirstFrame = true;
  }

  
  terminate() {
    this.stop();
  }

  videoEnqueue( fData ) {
    this.videoQueue.push(fData);
  }

  videoDequeue(){
    if( this.videoQueue.length > 0 ){
     return this.videoQueue.splice(0, 1)[0]
    }else{
     return null 
    }
  }

  aiDetectedEnqueue( detectedData ) {
    this.aiDetectedQeueue.push(detectedData);
  }

  aiDetectedDequeue( timestamp ){
    if( this.aiDetectedQeueue.length > 0 ){
      var mEntry = this.aiDetectedQeueue[0]
      var gap = timestamp - mEntry.timestamp

      while(gap > 1000) {
        this.aiDetectedQeueue.splice(0, 1);

        mEntry = this.aiDetectedQeueue[0]

        if(mEntry == null) {
          return
        }
        gap = timestamp - mEntry.timestamp  
      }

      if(gap < -30) {
        return null
      }
      else {
        return this.aiDetectedQeueue.splice(0, 1)[0]
      }
     }else{
      return null 
     }
  }

  audioEnqueue( audioData ) {
    this.audioQueue.push(audioData);
  }

  audioDequeue( timestamp ){
    if(this.audioQueue.length > 0){
      // console.log(timestamp - this.audioQueue[0].timestamp) 

      if( this.nowConnInfo.isMultiChannelConnected ){
        return this.audioQueue.splice(0, 1)[0];
      }

      var aEntry = this.audioQueue.splice(0, 1)[0]
      var gap = timestamp - aEntry.timestamp
      return aEntry ? aEntry : null 

      while(gap > 1000) {
        aEntry = this.audioQueue.splice(0, 1)[0]

        if(aEntry == undefined) {
          return
        }
        gap = timestamp - aEntry.timestamp  
      }

      if(gap < -100) {
        return null
      }

      if(gap > 50) {
        var reviceStartPoint = parseInt(aEntry.data.length * gap / 1000)
        aEntry.data = aEntry.data.slice(reviceStartPoint, aEntry.data.length)
      }

      return aEntry;
    }
    else {
      return null
    }
  }

  calcIntervalTime( frameRateFlag ){
    var dropframe = 0 ;
    frameRateFlag = 16;
    switch( frameRateFlag ){
      case 0 : // 0000 0000 
        break;
      case 1 : // 0000 0001
        dropframe = 1000 / 1;
        break;
      case 2 : // 0000 0010
        dropframe = 1000 / 2;
        break;
      case 4 : // 0000 0100
        dropframe = 1000 / 3;
        break;
      case 8 : // 0000 1000
        dropframe = 1000 / 7;
        break;
      case 16: // 0001 0000
        dropframe = 1000 / 15;
        break;
      case 32: // 0010 0000
        dropframe = 1000 / 30;
        break;
    }

    return dropframe;
  }

  setNowConnectInfo = ( nowConnInfo = { isMultiChannelConnected : false } ) => {

    this.nowConnInfo = nowConnInfo 

    if( this.nowConnInfo.isMultiChannelConnected ){
      this.intervalTime = 2 
    }
  }

  setVideoTimeIntervalTime(iframeIdx, gop, lastVideoTime) {
    if( this.nowConnInfo.isMultiChannelConnected ){
      this.intervalTime = 2
      return;
    }

    if(this.previousTime == 0) {
      this.previousTime = lastVideoTime;
      this.intervalTime = 33;
      this.previousIframeIdx = iframeIdx;
      this.previousGop = gop;
      return;
    }

    if(this.previousIframeIdx != iframeIdx || this.previousGop != (gop - 1)) {
      this.previousIframeIdx = iframeIdx;
      this.previousGop = gop;
      return;
    }

    var gap = lastVideoTime - this.previousTime;
    this.previousTime = lastVideoTime;
    this.previousIframeIdx = iframeIdx;
    this.previousGop = gop;

    var waitTime = 33;
    if(gap >= 0 && gap < 50) {
      waitTime = 33;
    }
    else if(gap >= 50 && gap < 110) {
      waitTime = 66;
    }
    else if(gap >= 110 && gap < 300) {
      waitTime = 142;
    }
    else if(gap >= 300 && gap < 450) {
      waitTime = 333;
    }
    else if(gap >= 450 && gap < 850) {
      waitTime = 500;
    }
    else if(gap >= 850 && gap < 2000) {
      waitTime = 1000;
    }

    if(this.videoQueue.length < 20) {
      this.intervalTime = parseInt(waitTime * 6 / 5);
    }
    else if(this.videoQueue.length > 40) {
      this.intervalTime = parseInt(waitTime * 2 / 3);
    }
    else {
      this.intervalTime = waitTime 
    }
  }
}
