'use strict';

/* CREATE MODULE AND DEPENDENCY INJECTION  */
var setupCameraModule = angular.module('webra.setup.camera.motion', [
    'webra.module.http',
    'webra.widget.multipleselection',
    'webra.widget.player.jpeg',
    'webra.module.info'
  ]);
/* SERVICE */
setupCameraModule.factory( 'motionSetupService', function( httpModule ) {
  var motionSetupService  = {};

  var functionCall = function( paramFunction, parameter ){
    if( typeof( paramFunction ) == 'function' ) paramFunction( parameter );
  }


  motionSetupService.get24HourOptionList = function( formatString, isNotZeroStart ){
    var hourList = [],
       format = ( typeof(formatString) == "string" ) ? formatString : "%d:00",
       start = 0, end = 24;
    
    if( isNotZeroStart ) {
      start++;
      end++;
    }
    for( var hour = start ; hour < end; hour++ ){
      hourList.push( {
        name : sprintf( format, hour ),
        val : isNotZeroStart ? hour - 1 : hour
      })
    }

    return hourList ;
  }


  motionSetupService.getChannelMotionSetup = function( channel, successCallback ) {
    var url = "camera/motion"
    var params = { motion_info : { ch : channel } };

    httpModule.put( url, params )
    .then( function( data ) {
      var motion_info = data.data.data.motion_info;
      functionCall( successCallback, motion_info );
    })
  };

  return motionSetupService;
});

/* CONTROLLER */
setupCameraModule.controller('SetupCameraMotionCtrl', function ($scope, $rootScope, $timeout, infoModule, languageModule, confirmModal, waitModal, noticeModal, motionSetupService) {
    
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    
    var RESERVED_PIXEL_STATE = {
      CLEAR : "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000",
      SELECT_ALL : "11111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111"
    };
    var pixelData = "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";
    var _timerSmartMotionFilterInfo=null; // AI filter notice timer object
    $scope.isCheckedAiFilterHuman=true;
    $scope.isCheckedUseSmartAlarmEvent=true;
    $scope.isShowSmartMotionInfo=false;
    $scope.dev_block = false;

    $scope.HOUR_LIST = motionSetupService.get24HourOptionList();

    $scope.capa = {
      smartMotion : {
        threshold : {
          min : 0,
          max : 100
        }
      }
    }

    $scope.camMotionProfile = {
      connected : false,
      isSmartMotionSupport : false,
      useSmartAlarmEvent : false,
      sensitivity_min : 0,
      sensitivity_max : 0,
      block_width : 0,
      block_height : 0,
      min_block : 0,
      num_blocks : 0,
      area_method : 0,
      rect_num : 0,
      is_itx_cam : 0,
    }

    $scope.motion = {
      area : RESERVED_PIXEL_STATE.CLEAR,
      sense_d : 0,   
      sense_n : 0,   
      mini_d : 0,    
      mini_n : 0,    
      interval : 0,       
      time_start : 0,
      time_end : 0
    }
    
    $scope.smartMotion = {
      isSupport : false,
      analasysType : 0,
      useSmartAlarmEvent : "person",
      // init after changeChannel success 
      useSmartMotion : 0,
      smartMotionObjList : []
    }

    $scope.corridor = {
      value : 0,
      isSupport : 0
    }
    
    $scope.sens_array = new Array();
    $scope.block_array = new Array();
    $scope.selChannel = -1;

    var updateView = function() {

      pixelData = $scope.motion.area;

      setTimeout(function(){
        $scope.$apply(function(){
          update_motion_pixel();
        });
        
        $scope.$broadcast("rangeslider:updateDom", true);
      },2000);

      
    };

    var update_motion_pixel = function() {
      var data = {
        "width" : $scope.w,
        "height" : $scope.h,
        "data" : pixelData
      }
      $scope.$broadcast("selectable:pixel_update:motion", data);
    }
    
    var doChangeChannel = function(){
      motionSetupService.getChannelMotionSetup( $scope.selChannel, function( motionInfo ) {
        $scope.$broadcast("player:changeChannel", $scope.selChannel);
        exposureController( motionInfo );
      });
    }

    var convertInterestObjString = function( objList ){
      var objString = "";
      // Format : "person:100:1,car:050:0,bike:001:1"
      objList.forEach( function( obj , idx ){
        objString += obj.name+":"+obj.threshold+":"+( obj.enable ? 1 : 0 )+",";
      });

      if( objString.length > 0 ) objString = objString.substr(0, objString.length - 1 );
      
      return objString;
    }

    var completeRangeOptionModel = function( array, min, max ){
      if( max - min == 0 ){
        array.push( { "name" : 0, "val" : 0 } );
      }else{
        for( var cnt = min ; cnt <= max ; cnt ++ ) {
          array.push( { "name" : cnt, "val" : cnt } );
        }
      }
    }

    var exposureController = function( motionInfo ) {

      $scope.camMotionProfile = {
        connected               : motionInfo.profile.connected           ,
        isSmartMotionSupport    : motionInfo.profile.isSmartMotionSupport,
        useSmartAlarmEvent      : motionInfo.profile.useSmartAlarmEvent  ,
        sensitivity_min         : motionInfo.profile.sensitivity_min     ,
        sensitivity_max         : motionInfo.profile.sensitivity_max     ,
        block_width             : motionInfo.profile.block_width         ,
        block_height            : motionInfo.profile.block_height        ,
        min_block               : motionInfo.profile.min_block           ,
        num_blocks              : motionInfo.profile.num_blocks          ,
        area_method             : motionInfo.profile.area_method         ,
        rect_num                : motionInfo.profile.rect_num            ,
        is_itx_cam              : motionInfo.profile.is_itx_cam          ,
      }
      
      $scope.smartMotion            = {
        useSmartAlarmEvent      : motionInfo.smart_motion.useSmartAlarmEvent,
        // diffrent with model
        useSmartMotion          : motionInfo.smart_motion.useSmartMotion,
        smartMotionObjList      : [],
      }

      $scope.motion  = {
        area        : motionInfo.motion.area      ,
        sense_d     : motionInfo.motion.sense_d   ,   
        sense_n     : motionInfo.motion.sense_n   ,   
        mini_d      : motionInfo.motion.mini_d    ,    
        mini_n      : motionInfo.motion.mini_n    ,    
        interval    : motionInfo.motion.interval  ,    
        time_start  : motionInfo.motion.time_start,
        time_end    : motionInfo.motion.time_end  
      }

      $scope.corridor = {
        value : motionInfo.corridor.value,
        isSupport : motionInfo.corridor.support
      }

      for( var optionIdx = 0 ; optionIdx < motionInfo.smart_motion.smart_obj_option_size ; optionIdx++ ){
        // { name, enable, threshold }
        $scope.smartMotion.smartMotionObjList.push( motionInfo.smart_motion.smart_obj_option[ optionIdx ] );
      }

      // Update smart motion Orig Data 
      $scope.orig_data.smart_motion = {} ;
      $scope.orig_data.motion = {} ;
      
      angular.extend( $scope.orig_data.smart_motion , {
        useSmartMotion      : $scope.smartMotion.useSmartMotion,
        useSmartAlarmEvent  : $scope.smartMotion.useSmartAlarmEvent,
        smartInterestObj    : convertInterestObjString( $scope.smartMotion.smartMotionObjList ),
      });

      angular.extend( $scope.orig_data.motion , $scope.motion );

      // motion ?�판 ?� 좌우 조정.
      $scope.w = $scope.camMotionProfile.block_width;
      $scope.h = $scope.camMotionProfile.block_height;

      $scope.connected = $scope.camMotionProfile.connected;

      $scope.sens_array = [];
      $scope.block_array = [];
      completeRangeOptionModel( $scope.sens_array , $scope.camMotionProfile.sensitivity_min, $scope.camMotionProfile.sensitivity_max );
      completeRangeOptionModel( $scope.block_array , $scope.camMotionProfile.min_block, $scope.camMotionProfile.num_blocks );
      
      $scope.updateTime();
      $scope.updateMotion();

      if($scope.smartMotion.useSmartAlarmEvent == 1) {
        $scope.isCheckedUseSmartAlarmEvent=1;
      } else {
        $scope.isCheckedUseSmartAlarmEvent=0;
      }

      updateView();

    };

    
    $scope.getSmartMotionData = function( ch ){
      return {
        ch                  : ch,
        useSmartMotion      : $scope.smartMotion.useSmartMotion,
        useSmartAlarmEvent  : $scope.smartMotion.useSmartAlarmEvent,
        smartInterestObj    : convertInterestObjString( $scope.smartMotion.smartMotionObjList )
      }
    }

    $scope.getMotionData = function( ch ){
      var motion = { ch : ch }

      angular.extend( motion, $scope.motion );
      return motion;
    }

    $scope.$on( "setup:save:complete", function(){
      waitModal.hide();
    });
    $scope.initController = function(data) {
      $scope.activation = new Array();

      for(var i = 0; i < $scope.MaxChannel; i++) {
        if($scope.data[i] != undefined)
        $scope.activation.push($scope.data[i]);
        $scope.activation[i].title = infoModule.getCameraTitle()["name"+i];
        $scope.activation[i].value = i;
      }
      
      if($scope.selChannel < 0) { //if selChannel is not init.
        $scope.selChannel = 0;
      }

      if($scope.activation[$scope.selChannel] == undefined)
        return;
      updateView();
      $scope.updateTime();

      $scope.activeAll = -1;
      $scope.motionAll = -1;

      $scope.option_onoff = new Array();
      $scope.option_onoff.push({ "val" : 0, "name":languageModule.getString("OFF")});
      $scope.option_onoff.push({ "val" : 1, "name":languageModule.getString("ON")});

      $scope.option_onoff_all = new Array();
      $scope.option_onoff_all.push({ "val" : -1, "name":languageModule.getString("---")});
      $scope.option_onoff_all.push({ "val" : 0, "name":languageModule.getString("OFF")});
      $scope.option_onoff_all.push({ "val" : 1, "name":languageModule.getString("ON")});

      if(infoModule.getDevBlock()) {
        $scope.dev_block = true;
      }

      $scope.pageInit($scope.data);

      // Need to reference orig_data
      $scope.changeChannel();
    };



    $scope.updateMotion = function(){

      if($scope.sense_n > 0 ){
        $scope.motion.sense_n  = $scope.sense_n;
      }
      if($scope.sense_d > 0 ){
        $scope.motion.sense_d  = $scope.sense_d;
      }
      if($scope.mini_n > 0 ){
        $scope.motion.mini_n  = $scope.mini_n;
      }
      if($scope.mini_d > 0 ){
        $scope.motion.mini_d  = $scope.mini_d;
      }
      $scope.motion.time_end  = $scope.endtime;
      $scope.motion.interval  = $scope.interval;
      $scope.motion.time_start  = $scope.starttime;
    };

    $scope.changeAll = function(type, val){
      switch(type){
        case 'active':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.activation[i].act = val;
          }
        break;
        case 'motion':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.activation[i].detect = val;
          }
        break;
      }
    }

    $scope.select_all = function() {
      $scope.motion.area = angular.copy(RESERVED_PIXEL_STATE.SELECT_ALL);
      $scope.updateMotion();
      updateView();
    };

    $scope.deselect_all = function() {
      $scope.motion.area = angular.copy(RESERVED_PIXEL_STATE.CLEAR);
      $scope.updateMotion();
      updateView();
    };

    $scope.show_warning_not_itxcam = function() {
      if($scope.camMotionProfile != null 
        && $scope.camMotionProfile.is_itx_cam == 0  //non-itx camera
        && infoModule.camera_status[$scope.selChannel] == 0  //camera is connected
        && infoModule.getVendorName().indexOf("VIDECON") < 0 ) {
        return true;
      }

      return false;
    }

    $scope.pixel_callback_func = function(data) {
      pixelData = data;
      $scope.motion.area = angular.copy(pixelData);
      $scope.updateMotion();
    };

    $scope.changeChannel = function( prevChannel ) {
      if( $scope.isChanged() ){
        confirmModal.show('Configuration has been changed.\nDo you want to save?', "sm", 
        function(){ 
          waitModal.show();
          $scope.data.smart_motion = $scope.getSmartMotionData( prevChannel );
          $scope.data.motion = $scope.getMotionData( prevChannel );
          $rootScope.$broadcast('setup:set:data', $scope.data);
          // channel data reload in initController()
          doChangeChannel();
        }, 
        function(){ 
          $scope.selChannel = prevChannel;
        });
      }else{
        doChangeChannel( );
      }


    };

    $scope.updateTime = function() {
      if($scope.sens_array.length <= 1) {
        $scope.sense_n = 0;
        $scope.sense_d = 0;
      } else {
        $scope.sense_n    = $scope.motion.sense_n;
        $scope.sense_d    = $scope.motion.sense_d;
      }

      if($scope.block_array.length <= 1) {
        $scope.mini_n = 0;
        $scope.mini_d = 0;
      } else {
        $scope.mini_n     = $scope.motion.mini_n;
        $scope.mini_d     = $scope.motion.mini_d;
      }

      $scope.endtime    = $scope.motion.time_end;
      $scope.interval   = $scope.motion.interval;
      $scope.starttime  = $scope.motion.time_start;
    };

    $scope.clickedAiFilter = function(paramCategory) {
      $timeout(function(){
        $scope.isCheckedAiFilterHuman = true;
        document.getElementById("useSmartMotion").checked = true;
        $scope.isShowSmartMotionInfo = true;
        $scope.data.smart_motion[$scope.selChannel].useSmartMotion = 1;
        
        //Showing AI filter information message for 10 sec.
        if(_timerSmartMotionFilterInfo !== null) {
          $timeout.cancel(_timerSmartMotionFilterInfo);
        }

        _timerSmartMotionFilterInfo = $timeout(function(){
          $scope.isShowSmartMotionInfo = false;
        }, 1000*10);

      }, 100);

    };

    $scope.changeUseSmartAlarmEvent = function(event) {
      if($scope.smartMotion.useSmartAlarmEvent = 0) {
        $scope.smartMotion.useSmartAlarmEvent = 1;
      } else {
        $scope.smartMotion.useSmartAlarmEvent = 0;
      }
    }
    $scope.isChanged = function(){
      if( $scope.orig_data && !$scope.orig_data.smart_motion ) return false
      if( $scope.orig_data && !$scope.orig_data.motion ) return false

      return !angular.equals( 
        $scope.orig_data.smart_motion , 
        {
          useSmartMotion      : $scope.smartMotion.useSmartMotion,
          useSmartAlarmEvent  : $scope.smartMotion.useSmartAlarmEvent,
          smartInterestObj    : convertInterestObjString( $scope.smartMotion.smartMotionObjList )
        }) 
      || !angular.equals( $scope.orig_data.motion , $scope.motion );
    }

    $scope.checkAllSmartMotionListDisabled = function( smartObj ){
      
      var isAtLeastChecked = false;
      $scope.smartMotion.smartMotionObjList.forEach( function( smartOption ){
        isAtLeastChecked = isAtLeastChecked || smartOption.enable;
      });

      if( !isAtLeastChecked ){
        smartObj.enable = true;

        noticeModal.show( "NOTICE", "You must select at least one object to detect. To disable this option, activate the Default Motion mode.", "sm" );
      }
    }

    $scope.getCorridor = function() {
      return $scope.corridor.value;
    }
  });
