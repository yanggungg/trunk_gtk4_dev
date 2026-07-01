var moduleRoot = "";
var isInit = false;
var drawController = null;

self.sendDraw = function( drawData ){
  self.postMessage( {
    type : "draw",
    drawData : drawData
  });
}

self.alertFirstFrameInfo = function( frameInfo ){
  self.postMessage( {
    type : "firstFrame",
    frameInfo : frameInfo
  });
}

self.onmessage = function( evt ){
  var objEvt = evt.data;

  switch( objEvt.type ){
    case "init" :
      if( !isInit ){
        moduleRoot = objEvt.option.moduleRoot;

        // self.importScripts(moduleRoot+"test/testKit.js");
        self.importScripts(moduleRoot+"service/draw/draw_job.js")
        // self.importScripts(moduleRoot+"../../model/ai_data/ai_meta_model.js")
        
        drawController = new DrawController();
        isInit = true;
        //runPerformanceTimer("draw_controller");
      } 
       self.postMessage( {type:"initDone"} )
      break;
    case "ready" :
      drawController.init( {
        chList        : objEvt.option.chList , 
        sendDrawFunc  : self.sendDraw,
        alertFirstFrameInfo : self.alertFirstFrameInfo
       } );
      self.postMessage( {type:"readyDone"})
      break;
    case "terminate" :
      drawController.terminate();
      self.postMessage({type:"terminateDone"})
      break;
    case "start" :
      drawController.startDrawJob( );
      break;
    case "stop" :
      drawController.stopDrawJob( );
      break;
    case "pause" :
      drawController.stopDrawJob( );
      break;
    case "video_push" :
      drawController.pushFrameData( objEvt.fData );
      break;
    case "ai_push" :
      drawController.pushAiDetetctedFrameData( objEvt.data );
      //_testlog("ai_push");
      break;
    case "audio_push" :
      drawController.pushAudioFrameData( objEvt.data );
      break;
    case "update_channel_list" :
      drawController.terminate();
      drawController.init( {
        chList        : objEvt.chList , 
        sendDrawFunc  : self.sendDraw,
        alertFirstFrameInfo : self.alertFirstFrameInfo
       } );
       drawController.startDrawJob();
      break;
    case "frameInfo" :
      drawController.setVideoTimeIntervalTime( objEvt.ch, objEvt.iframeIdx, objEvt.gop, objEvt.timestamp );
      break;
  }
}  

class DrawController{
  drawJobList           = null
  drawControlInterval   = null

  constructor(){}

  
  runDraw( ){
    this.drawJobList.forEach( ( job, idx ) => {
      job?.run( );
    })
  }

  init = ( initOptions ) => {
    this.drawJobList     = [];
    let activeChannelCount = 0 

    initOptions.chList.forEach( ( activeState, idx ) => { 
      let isActive = ( activeState == 1 );

      if( isActive ){
        this.drawJobList.push( new DrawJob( idx , initOptions.sendDrawFunc, initOptions.alertFirstFrameInfo ) );
        activeChannelCount++
      }else{
        this.drawJobList.push( null );
      }
      
    });

    this.drawJobList.forEach( ( drawJob ) => {
      if( drawJob instanceof DrawJob ){
        drawJob.setNowConnectInfo( {
          isMultiChannelConnected : activeChannelCount > 1
        })
      }
    })
    

  }

  terminate = () => {
    this.stopDrawJob();

    this.drawJobList.forEach( ( job, idx ) => {
      job?.terminate();
    })
    this.drawJobList = [];

  }

  pushFrameData = ( fData ) => {
    /**
     * fData : { ch, yuvFrame, width, height, frameRate, osdOptions, drawCallback }
     */
    this.drawJobList[ fData.ch ]?.videoEnqueue( fData );
  }

  pushAiDetetctedFrameData = ( detectedData ) => {
    /**
     * detectedData : string
     */
    this.drawJobList[ detectedData.ch ]?.aiDetectedEnqueue( detectedData );
  }

  pushAudioFrameData = ( audioData ) => {
    this.drawJobList[ audioData.ch ]?.audioEnqueue( audioData );
  }

  startDrawJob = (  ) => {
    this.runDraw( );
  }

  stopDrawJob = () => {
    if( this.drawControlInterval != null ) clearInterval(this.drawControlInterval);

    this.drawJobList.forEach( ( job ) => {
      job?.stop();
    } )
  }

  setVideoTimeIntervalTime = ( ch, iframeIdx, gopIdx, lastVideoTime ) => {
    this.drawJobList[ch].setVideoTimeIntervalTime( iframeIdx, gopIdx, lastVideoTime );
  }

  #drawControl = () => {
    return setInterval( () => {
      var lengthSum = 0;

      this.drawJobList.forEach ( ( job ) => {
        lengthSum += ( job ? job.queue.length : 0 );
      } );

      if( lengthSum > 500 ){
        this.#sendHolding()
      }else if( lengthSum < 100 ){
        this.#sendRelease();
      }
    } , 2 )
  }
  
  #sendHolding = () => {
    // console.log("post holding signal");
    self.postMessage({ type : "hold" });
  }

  #sendRelease = () => {
    // console.log("post release signal");
    self.postMessage({ type : "release" });
  }

}


