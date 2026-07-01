'use strict';

angular.module('webra.setup.camera.setup', ['webra.module.ipcam', 'webra.module.info', 'webra.modal.notice','webra.modal.notice2', 'angularRangeSlider', 'webra.module.recordparser', 'webra.module.browser'])
  .controller('SetupCameraSetupCtrl', function ($scope, $modal, $log, httpModule, infoModule, IpCamModule, noticeModal, noticeModal2, waitModal, cookieModule, $rootScope, recordParserModule, browserModule, languageModule) {

    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.$on('setup:cancel:camerasetup', function(event, data) {
      $scope.changeChannel();
    });

    $scope.dayNightSectionTitles = {
      section     : "DAY(COLOR) / NIGHT(BW)",
      ircut       : "IR CUT FILTER",
      dnnToggle   : "DNN TOGGLE",
      adaptiveIr  : "ADAPTIVE IR",
      dayToNight  : "DAY TO NIGHT",
      nightToDay  : "NIGHT TO DAY",
      daytime     : "DAYTIME"
    }

    $scope.isSupportColorvu = function(){
      return $scope.data.colorvu && $scope.data.colorvu.isSupport
    }

    $scope.getColorvuCtrlOptions = function(){
      return $scope.data.colorvu && $scope.data.colorvu.colovuCtrlOptions
    }

    $scope.checkIlluminationDisabled = function( type ){
      switch( type ){
        case "level" : 
          break;
        case "ctrl" : 
          break;
      }
      // Disable when
      // ( IR CUT FILTER : Illumination Mode ) is ( DAYTIME : Off )
      return $scope.data.comp && $scope.data.comp.ircut == 1<<1  /* ITX_DAYTIME value */ 

    }

    $scope.checkExtraConditionForIrcutDisabled = function(){
      return $scope.data.comp && $scope.data.comp.illumination_ctrl == 1<<1 /* COLORVU_CTRL_MANUAL */
    }
    
    var setColorvuUIDependency = function( isColorvuSupport ){
      var irCutOptionList = $scope.getOptionsById('ircut', 'exposure');
      var daytimeOption = null;
      var nighttimeOption = null;

      irCutOptionList.forEach( function( option ){
        if( option.value == 1<<1 /* ITX_DAYTIME value */ ){
          daytimeOption = option;
        }
        if( option.value == 1<<2 /* ITX_NIGHTTIME value */ ){
          nighttimeOption = option;
        }
      });

      if( isColorvuSupport ){
        // change select option title
        $scope.dayNightSectionTitles.section    = "Illumination Control";
        $scope.dayNightSectionTitles.ircut      = "Illumination Mode";
        $scope.dayNightSectionTitles.adaptiveIr = "Anti-Overexposure Mode";
        
        if( daytimeOption && nighttimeOption ){
          daytimeOption.caption = "OFF";
          nighttimeOption.caption = "ON";
        }
      }else{
        $scope.dayNightSectionTitles.section    = "DAY(COLOR) / NIGHT(BW)";
        $scope.dayNightSectionTitles.ircut      = "IR CUT FILTER";
        $scope.dayNightSectionTitles.adaptiveIr = "ADAPTIVE IR";
        
        if( daytimeOption && nighttimeOption ){
          daytimeOption.caption = "DAYTIME";
          nighttimeOption.caption = "NGIHTTIME";
        }
      }
    }

    var completeColovuComponentModel = function( colovuData ){
      
      // Set colovu data model : level
      $scope.data.comp.illumination_level = colovuData.level.value;
      $scope.data.comp.illumination_ctrl  = null;
      
      // Make option component 
      colovuData.colovuCtrlOptions = [];
      for( var i  = 0; i < colovuData.controlCnt ; i++ ){
        var controlOption = colovuData.control[i];
        if( controlOption.selected ){
          // Set colovu data model : selected ctrl
          $scope.data.comp.illumination_ctrl = controlOption.value;
        }
        colovuData.colovuCtrlOptions.push( controlOption );
      }
      
      setTimeout(function(){$scope.$broadcast("rangeslider:updateDom", true);}, 500);

  }


    $scope.tapchanger = function(param_tap) {
      if(param_tap == 'image' || param_tap == 'exposure') {
        if(browserModule.isIE() && browserModule.getInternetExplorerVersion() != 9) {
          $rootScope.$broadcast('player:show', 1);
        }
      } else {
        $rootScope.$broadcast('player:hide');
      }
      $scope.$broadcast("rangeslider:updateDom", true);
      $scope.tap_location = param_tap;
    }

    var initPlayer = function() {
      if(infoModule.getDevBlock()) {
        $scope.show_player = 2;
      } else {
        $scope.show_player = parseInt(cookieModule.getCookie('player'));
        if(browserModule.isIE() && browserModule.getInternetExplorerVersion() == 9) {
          $scope.show_player = 1;
        }
      }
      $scope.tap_location = 'image';
      $scope.$broadcast('player:changeChannel', 0);
    };

    initPlayer();

    var generateTimeOption = function(param_limit)
    {
      var option = [];

      if(isNaN(param_limit))
      {
        param_limit = 0;
      }

      for(var i=0; i<param_limit; i++)
      {
        option.push(parseInt(i));
      }

      return option;
    }

    $scope.initController = function(data) {
      //console.log("init View Controller - Camera Setup");

      $scope.model_name = 'Not connected';
      $scope.flag_disable_bitrate_ctrl = false;

      $scope.data = data;
      $scope.cams = new Array($scope.MaxChannel);
      $scope.flag_disable_stream = true;
      $scope.watchStack = {};
      $scope.present_base_shutter = 0;

      $scope.hour_options = generateTimeOption(24);
      $scope.min_options = generateTimeOption(60);

      $scope.isSupportColovu = false;
      $scope.support_codec_select = true;
      if (infoModule.getModelName().indexOf('P3') >= 0 || infoModule.getModelName().indexOf('L3') >= 0) {
        $scope.support_codec_select = false;
      }

      //camera title init start
      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.cams[i] = {
          value: i,
          label: 'CH'+(i+1)+' - '+infoModule.getCameraTitle()["name"+i]
        };
      }

      if($scope.current_ch == null) {
        $scope.current_ch = $scope.cams[0].value;
      }

      $scope.data.comp = {
        "ch": $scope.current_ch
      };

      setTimeout(function(){$scope.changeChannel();}, 500);
      //camera title init end

      // $scope.pageInit($scope.data); 기능을 채널 바꿀때마다 실행해줘야한다.
    };

    var watchDelegate = function(param_key, param_index, param_tap)
    {
      $scope.checkSliderValidById($scope.data[param_tap][param_index][param_key].getId(), param_tap, 'init');
      $scope.watchStack[param_key] =  $scope.$watch(
        function(scope) {
          if(scope.data[param_tap] != undefined && scope.data[param_tap][param_index] != undefined && scope.data[param_tap][param_index][param_key] != undefined && scope.data[param_tap][param_index][param_key].object != null)
          {
            return scope.data[param_tap][param_index][param_key].object.value;
          }
        },
        function() {
          if($scope.data[param_tap] != undefined && $scope.data[param_tap][param_index] != undefined && $scope.data[param_tap][param_index][param_key] != undefined) {
            $scope.checkSliderValidById($scope.data[param_tap][param_index][param_key].getId(), param_tap);
          }
        }
      );
    }
    $scope.isFocusTitleVisible = function()
    {
      return $scope.isFocusLabelVisible() || $scope.isAutoFocusLabelVisible();
    }

    $scope.isFocusLabelVisible = function()
    {
      return $scope.checkVisibleById('focusnear', 'image') || $scope.checkVisibleById('focusfar', 'image');
    }

    $scope.isAutoFocusLabelVisible = function()
    {
      return $scope.checkVisibleById('focus', 'image') || $scope.checkVisibleById('onepush', 'image') || $scope.checkVisibleById('home', 'image');
    }

    $scope.isWhiteBalanceLabelVisible = function()
    {
      return $scope.checkVisibleById('wb', 'image')
             || $scope.checkVisibleById('crgain', 'image')
             || $scope.checkVisibleById('cbgain', 'image')
             || $scope.checkVisibleById('mwb', 'image');
    }

    $scope.isExposureTimeLableVisible = function()
    {
      return $scope.checkVisibleById('minetime', 'exposure')
             || $scope.checkVisibleById('maxetime', 'exposure')
             || $scope.checkVisibleById('etime', 'exposure')
             || $scope.checkVisibleById('slowshutter', 'exposure');
    }

    $scope.isGainLabelVisible = function()
    {
      return $scope.checkVisibleById('mingain', 'exposure')
             || $scope.checkVisibleById('maxgain', 'exposure')
             || $scope.checkVisibleById('gain', 'exposure')
             || $scope.checkVisibleById('maxagc', 'exposure');
    }

    $scope.isIrisLabelVisible = function()
    {
      return $scope.checkVisibleById('maxiris', 'exposure')
            || $scope.checkVisibleById('miniris', 'exposure')
            || $scope.checkVisibleById('dc_iris', 'exposure')
            || $scope.checkVisibleById('dc_iris_motion', 'exposure')
            || $scope.checkVisibleById('iris', 'exposure')
    }

    $scope.isWdrLabelVisible = function()
    {
      return $scope.checkVisibleById('wdr', 'exposure')
            || $scope.checkVisibleById('wdrlevel', 'exposure')
    }

    $scope.isDayNightLableVisible = function()
    {
      return $scope.checkVisibleById('ircut', 'exposure')
             || $scope.checkVisibleById('ircutm', 'exposure')
             || $scope.checkVisibleById('dnn_toggle', 'exposure')
             || $scope.checkVisibleById('adaptive_ir', 'exposure')
             || $scope.checkVisibleById('dnn_sense_dton', 'exposure')
             || $scope.checkVisibleById('dnn_sense_ntod', 'exposure')
             || $scope.checkVisibleById('dnn_schedule', 'exposure')
    }

    $scope.getPoeOnOff = function()
    {
      if(IpCamModule.getPoeOnOff() == true)
      {
        return "POE POWER OFF";
      }
      else
      {
        return "POE POWER ON";
      }
    }

    $scope.isVisiblePoeOnOff = function() {
      var capability = infoModule.getDeviceCapability();
      return !capability.openmode.status;
    }

    $scope.changeChannel = function()
    {
      //deallocate watch.
      for(var key in $scope.watchStack)
      {
        $scope.watchStack[key]();
      }

      //make parameters
      $scope.InfoParams = {
        "param": {
          "ch": $scope.current_ch
        }
      }

      //init roi data
      $scope.support_roi_options = [];
      var AREA_LENGTH = 8;

      $scope.roi_areaData = $scope.data[$scope.current_ch];
      $scope.roi_selectarea = -1;

      $scope.roi_w = 0;//$scope.areaProfile.block_width;
      $scope.roi_h = 0;//$scope.areaProfile.block_height;

      var tmp= {};
      tmp.width = $scope.roi_w;
      tmp.height = $scope.roi_h;
      tmp.area = $scope.roi_selectarea;
      tmp.data = new Array();

      for(var i = 0; i < AREA_LENGTH; i++) {
        if($scope.roi_areaData == null) {continue;}
        tmp.data.push($scope.roi_areaData[i]);
      }

      $scope.updateView(tmp);
      $scope.$broadcast("player:changeChannel", $scope.current_ch);
      //init roi data done.

      $scope.model_name = 'Not connected';
      $scope.data.comp.ch = $scope.current_ch;

      $rootScope.$broadcast("player:changeChannel", $scope.data.comp.ch);

      IpCamModule.initObjects($scope.data.image, $scope.data.exposure, $scope.data.focus);

      $scope.getImageInfo();  
      $scope.getExposureInfo();
      $scope.getFocusInfo();  
      $scope.getStreamInfo($scope.getRoiInfo);
    }

    $scope.getImageInfo = function() {
      httpModule.post("camera/setup/image", $scope.InfoParams).then(function(result) {
        $scope.data.image = result.data.data.param;
        $scope.data.image = IpCamModule.updateImageView($scope.data.image);
        //$scope.origData.image = angular.copy($scope.data.image);
        $scope.model_name = IpCamModule.getModelName();

        for(var index = 0; index < $scope.data.image.length; index++)
        {
          for(var key in $scope.data.image[index])
          {
            if($scope.data.image[index][key] != null && $scope.data.image[index][key].getType() == 'dropdownbox')
            {
              $scope.callbackDropboxChange($scope.data.image[index][key].getId(), 'image', 'init');
            }
            else if($scope.data.image[index][key] != null && $scope.data.image[index][key].isSupport() && $scope.data.image[index][key].getType() == 'sliderspinner')
            {
              watchDelegate(key, index, 'image');
            }
          }
        }

        $scope.pageInit($scope.data);
      });
    };

    $scope.getExposureInfo = function() {
      httpModule.post("camera/setup/exposure", $scope.InfoParams).then(function(result) {
        $scope.data.exposure = result.data.data.param;
        $scope.data.exposure = IpCamModule.updateExposureView($scope.data.exposure);  //get data.
        //$scope.origData.exposure = angular.copy($scope.data.exposure);


        for(var index=0; index < $scope.data.exposure.length; index++)
        {
          for(var key in $scope.data.exposure[index])
          {
            if($scope.data.exposure[index][key] != null && $scope.data.exposure[index][key].getType() == 'dropdownbox')
            {
              if(key.indexOf('EXPOSURE_ONVIF_MODE') >= 0)
              {
                $scope.callbackDropboxChange_mode($scope.data.exposure[index][key].getId(), 'init');
              }
              else if(key.indexOf('EXPOSURE_ANTI_FLICKER') >= 0)
              {
                $scope.callbackDropboxChange_antiflicker($scope.data.exposure[index][key].getId(), 'init');
              }
              else if(key.indexOf('EXPOSURE_ONVIF_WDR_MODE') >= 0)
              {
                $scope.callbackDropboxChange_wdr($scope.data.exposure[index][key].getId(), 'init');
              }
              else if(key.indexOf('EXPOSURE_MAX_SHUTTER') >= 0)
              {
                $scope.callbackDropboxChange_maxshutter($scope.data.exposure[index][key].getId(), 'init');
              }
              else if(key.indexOf('EXPOSURE_BASE_SHUTTER') >= 0)
              {
                $scope.callbackDropboxChange_baseshutter($scope.data.exposure[index][key].getId(), 'init');
              }
              else
              {
                $scope.callbackDropboxChange($scope.data.exposure[index][key].getId(), 'exposure', 'init');
              }
            }
            else if($scope.data.exposure[index][key] != null && $scope.data.exposure[index][key].isSupport() && $scope.data.exposure[index][key].getType() == 'sliderspinner')
            {
              watchDelegate(key, index, 'exposure');
            }
          }
        }

        
        $scope.data.colorvu = {
          isSupport   : result.data.data.param["is_support_colorvu"],
          level       : result.data.data.param["colorvu_level"],
          controlCnt  : result.data.data.param["colorvu_ctrl_cnt"],
          control     : result.data.data.param["colorvu_ctrl"]
        };

        completeColovuComponentModel( $scope.data.colorvu );
        setColorvuUIDependency( $scope.data.colorvu.isSupport );

        $scope.pageInit($scope.data);
      });
    }

    $scope.getFocusInfo = function () {
      httpModule.post("camera/setup/focus", $scope.InfoParams).then(function(result) {
        $scope.data.focus = result.data.data.param;
        $scope.data.focus = IpCamModule.updateFocusView($scope.data.focus);

        for(var index=0; index < $scope.data.focus.length; index++)
        {
          for(var key in $scope.data.focus[index])
          {
            if($scope.data.focus[index][key] != null && $scope.data.focus[index][key].getType() == 'dropdownbox')
            {
              $scope.callbackDropboxChange_focus($scope.data.focus[index][key].getId(), 'init');
            }
            //else if($scope.data.focus[index][key] != null && $scope.data.focus[index][key].isSupport() && $scope.data.focus[index][key].getType() == 'sliderspinner')
            //{
            //  watchDelegate(key, index, 'focus');
            //}
          }
        }

        //$scope.origData.focus = angular.copy($scope.data.focus);

        $scope.pageInit($scope.data);
      });
    }

    $scope.getStreamInfo = function(callback) {
      httpModule.post("camera/setup/stream_get", $scope.InfoParams).then(function(result) {
        var CorridorViewOptionList = ['OFF', '90 DEGREE', '270 DEGREE'];

        $scope.data.stream = result.data.data.param;
        $scope.streamCodecOption = new Array($scope.data.stream.encoder_cnt);
        $scope.streamResolutionOption = new Array($scope.data.stream.encoder_cnt);
        $scope.streamBitrateCtrlOption = new Array($scope.data.stream.encoder_cnt);
        $scope.streamCorridorViewOption = new Array(1);

        if($scope.data.stream == undefined || $scope.data.stream.encoder_cnt == 0)
        {
          $scope.flag_disable_stream = true;
        }
        else
        {
          $scope.flag_disable_stream = false;
        }

        //make resolution option list.
        for(var i=0; i<$scope.data.stream.encoder_cnt; i++)
        {
          $scope.streamResolutionOption[i] = new Array($scope.data.stream.resolution.support[i].length);
          $scope.streamCodecOption[i] = new Array();
          $scope.streamBitrateCtrlOption[i] = new Array();

          if ($scope.data.stream.fps.current[i] == undefined) {
            $scope.data.stream.fps.current[i] = 30;
          }

          if ($scope.data.stream.bitrate.max.current[i] == undefined) {
            switch(i) {
              case 0:
                $scope.data.stream.bitrate.max.current[i] = 4000;
              case 1:
              default:
                $scope.data.stream.bitrate.max.current[i] = 1500;
              break;
            }
          }

          if ($scope.data.stream.bitrate.min.current[i] == undefined) {
            switch(i) {
              case 0:
                $scope.data.stream.bitrate.min.current[i] = 2000;
              case 1:
              default:
                $scope.data.stream.bitrate.min.current[i] = 800;
              break;
            }
          }

          var BitrateCtrlOptionList = [languageModule.getString('CBR'), languageModule.getString('VBR'), languageModule.getString('MBR'), languageModule.getString('VBR+')];
          var BitrateCtrlOptionValueList = ['CBR', 'VBR', 'MBR', 'IDNR'];
          var VcodecOptionList = ['', 'H.264', 'H.265'];

          for(var j=0; j<$scope.data.stream.resolution.support[i].length; j++)
          {
            $scope.streamResolutionOption[i][j] = {
              val: $scope.data.stream.resolution.support[i].charAt(j),
              name: recordParserModule.parseResol($scope.data.stream.resolution.support[i].charAt(j))
            }
          }

          for(var j=0; j<BitrateCtrlOptionList.length; j++) {
            if(($scope.data.stream.bitrate_ctrl.support[i] & (1<<j)) != 0)
            {
              $scope.streamBitrateCtrlOption[i].push({
                val: BitrateCtrlOptionValueList[j],
                name: BitrateCtrlOptionList[j]
              });
            }

            if(($scope.data.stream.bitrate_ctrl.current[i] & (1<<j)) != 0)
            {
              $scope.data.stream.bitrate_ctrl.current[i] = BitrateCtrlOptionValueList[j];
            }
          }

          if($scope.data.stream.vcodec != undefined) {
            for(var j=0; j<VcodecOptionList.length; j++) {
              if(($scope.data.stream.vcodec.support[i] & (1<<j)) != 0) {
                $scope.streamCodecOption[i].push({
                  val: VcodecOptionList[j],
                  name: VcodecOptionList[j]
                });
              }

              if(($scope.data.stream.vcodec.current[i] & (1<<j)) != 0)
              {
                $scope.data.stream.vcodec.current[i] = VcodecOptionList[j];
              }

            }
            $scope.changeMaxBitrate(0);
            $scope.changeMaxBitrate(1);
            $scope.changeMinBitrate(0);
            $scope.changeMinBitrate(1);
          }

          if($scope.streamBitrateCtrlOption[i].length <= 1 && $scope.data.stream.bitrate_ctrl.current[i] == 'CBR') {
            $scope.flag_disable_bitrate_ctrl = true;
          }

        }

        //make corridor view option.
        for(var i = 0; i < CorridorViewOptionList.length; i++)
        {
          $scope.streamCorridorViewOption[i] = {
            val : parseInt(i),
            name : CorridorViewOptionList[i]
          };
        }

        setTimeout(function(){
          $scope.changeStreamResolution(0);
          $scope.pageInit($scope.data);
        }, 500);

        callback();
      });
    }

    $scope.getRoiInfo = function() {
      httpModule.post("camera/setup/roi_get", $scope.InfoParams).then(function(result) {
        $scope.data.roi = result.data.data.param;

        //corridor view
        $scope.data.roi.corridor_view = $scope.data.stream.corridor.value;

        // Clear error log before getting roi information
        // console.clear();

        // Manual Only
        $scope.manual_only = $scope.data.roi.isSupport == 1 && $scope.data.roi.isOption == 0;

        $scope.roi_areaData = $scope.data.roi.area;
        $scope.roi_selectarea = -1;

        var tmp= {};
        var width = $scope.data.roi.block_width;
        var height = $scope.data.roi.block_height;
        tmp.width = width,
        tmp.height = height,
        tmp.area = $scope.roi_selectarea;
        tmp.data = new Array();

        for(var i = 0; i < $scope.data.roi.area_num; i++) {
          tmp.data.push($scope.roi_areaData[i]);
        }

        $scope.updateView(tmp);
        $scope.$broadcast("player:changeChannel", $scope.current_ch);

        $scope.pageInit($scope.data);
      });
    }

    $scope.getRoiSupportMode = function( mask ){
      var isOption = 0;
      if($scope.data.roi != undefined && $scope.data.roi != null) {
        isOption = $scope.data.roi.isOption;
      }
      return isOption & mask
    }

    $scope.roiAreaDisabled = function () {
      var isSupport = 0;
      var mode = 0;

      if( $scope.manual_only ){
        return false;
      }

      if($scope.data.roi != undefined && $scope.data.roi != null) {
        isSupport = $scope.data.roi.isSupport;
        mode = $scope.data.roi.mode;
      }

      if( isSupport == 0 || mode != 4 ) {
        return true;
      } 
    }


    $scope.changeMaxBitrate = function(param_index)
    {
      if($scope.data.stream.encoder_cnt >= param_index) {return false;};

      if(isNaN(parseInt($scope.data.stream.bitrate.max.current[param_index]))) {
        $scope.$emit('setup:validate', true, "Invalid number has detected!");
        return false;
      }

      if($scope.data.stream.bitrate.max.current[param_index] > $scope.data.stream.bitrate.max[param_index])
      {
        $scope.$emit('setup:validate', true, sprintf("Invalid number has detected! [%d~%d]", $scope.data.stream.bitrate.min.current[param_index], $scope.data.stream.bitrate.max[param_index]));
        return false;
      }

      if($scope.data.stream.bitrate.max.current[param_index] < $scope.data.stream.bitrate.min.current[param_index])
      {
        $scope.$emit('setup:validate', true, sprintf("Invalid number has detected! [%d~%d]", $scope.data.stream.bitrate.min.current[param_index], $scope.data.stream.bitrate.max[param_index]));
        return false;
      }

      $scope.$emit('setup:validate', false, "");
      return true;
    }

    $scope.changeMinBitrate = function(param_index)
    {
      if($scope.data.stream.encoder_cnt >= param_index) {return false;};
      
      if(isNaN(parseInt($scope.data.stream.bitrate.min.current[param_index]))) {
        $scope.$emit('setup:validate', true, "Invalid number has detected!");
        return false;
      }

      if($scope.data.stream.bitrate.min.current[param_index] > $scope.data.stream.bitrate.max.current[param_index])
      {
        $scope.$emit('setup:validate', true, sprintf("Invalid number has detected! [%d~%d]", $scope.data.stream.bitrate.min[param_index], $scope.data.stream.bitrate.max.current[param_index]));
        return false;
      }

      if($scope.data.stream.bitrate.min.current[param_index] < $scope.data.stream.bitrate.min[param_index])
      {
        $scope.$emit('setup:validate', true, sprintf("Invalid number has detected! [%d~%d]", $scope.data.stream.bitrate.min[param_index], $scope.data.stream.bitrate.max.current[param_index]));
        return false;
      }

      $scope.$emit('setup:validate', false, "");
      return true;
    }

    $scope.changeStreamResolution = function(param_index) 
    {
      var tmp_max_fps = 30;

      //param_index only 1, so it is useless value.
      if($scope.data == null || $scope.data.stream == null || $scope.data.stream.resolution == null) {return false; /*not initialized.*/};
      if($scope.orig_data.stream == null) {return false /*not exist orig_data.*/};

      if(param_index==0 
         && $scope.data.stream.resolution.current[0] == $scope.data.stream.resolution.support[0].charAt(0)
         && $scope.data.stream.fps.first_resol_maxfps != 0) {
        // 1st stream && 1st resolution is selected && first resolution maxfps is limited.
        tmp_max_fps = tmp_max_fps=$scope.data.stream.fps.first_resol_maxfps;
      } else {
        tmp_max_fps = $scope.data.stream.fps.max[0];
      }

      if($scope.data.stream.fps.current[0] > tmp_max_fps) {
        $scope.data.stream.fps.current[0] = tmp_max_fps;
      }

    }

    $scope.getOptionsById = function(param_id, param_tap)
    {
      for(var index in $scope.data[param_tap])
      {
        for(var key in $scope.data[param_tap][index])
        {
          if(($scope.data[param_tap][index][key] != null) && $scope.data[param_tap][index][key].getId != null && ($scope.data[param_tap][index][key].getId() == param_id))
          {
            return $scope.data[param_tap][index][key].getOptions();
          }
        }
      }

      return null;
    }

    $scope.getOptionById_caption = function(param_id, param_tap, param_caption)
    {
      var options = [];

      for(var index in $scope.data[param_tap])
      {
        for(var key in $scope.data[param_tap][index])
        {
          if(($scope.data[param_tap][index][key] != null) && $scope.data[param_tap][index][key].getId != null && ($scope.data[param_tap][index][key].getId() == param_id))
          {
            options = $scope.data[param_tap][index][key].getOptions();

            for(var index_option in options) {
              if(param_caption === options[index_option].getCaption()) {
                return options[index_option];
              }
            }
          }
        }
      }

      return null;
    }

    $scope.getSelectedOptionById = function(param_id, param_tap)
    {
      for(var index in $scope.data[param_tap])
      {
        for(var key in $scope.data[param_tap][index])
        {
          if(($scope.data[param_tap][index][key] != null) && ($scope.data[param_tap][index][key].getObject != null) && ($scope.data[param_tap][index][key].getObject() != null) && ($scope.data[param_tap][index][key].getId() == param_id))
          {
            return $scope.data[param_tap][index][key].getObject();
          }
        }
      }
      //return dummy data
      return {
        "value": 0,
        "max": 0,
        "min": 0
      };
    }

    $scope.setPlusValueById = function(param_id, param_tap)
    {
      var selected_option = $scope.getSelectedOptionById(param_id, param_tap);
      if(selected_option != null && selected_option.value != null)
      {
        var target_value = selected_option.value + 5;

        if(target_value < selected_option.min) {
          target_value = selected_option.min;
        }

        if(target_value > selected_option.max) {
          target_value = selected_option.max;
        }

        selected_option.value = target_value;
      }
    }

    $scope.setMinusValueById = function(param_id, param_tap)
    {
      var selected_option = $scope.getSelectedOptionById(param_id, param_tap);
      if(selected_option != null && selected_option.value != null)
      {
        var target_value = selected_option.value - 5;

        if(target_value < selected_option.min) {
          target_value = selected_option.min;
        }

        if(target_value > selected_option.max) {
          target_value = selected_option.max;
        }

        selected_option.value = target_value;
      }
    }

    $scope.getObjectById = function(param_id, param_tap)
    {
      for(var index in $scope.data[param_tap])
      {
        for(var key in $scope.data[param_tap][index])
        {
          if(($scope.data[param_tap][index][key] != null) && ($scope.data[param_tap][index][key].getId() == param_id))
          {
            ////console.log($scope.data[param_tap][index][key].id+" "+$scope.data[param_tap][index][key].value);

            return $scope.data[param_tap][index][key];
          }
        }
      }

      return null;
    }

    $scope.getMinById = function(param_id, param_tap)
    {
      var obj = $scope.getObjectById(param_id, param_tap);
      if(obj != null)
      {
        return obj.min;
      }

      var temp = 0;
      return temp;
    }

    $scope.getMaxById = function(param_id, param_tap)
    {
      var obj = $scope.getObjectById(param_id, param_tap);
      if(obj != null)
      {
        return obj.max;
      }

      var temp = 0;
      return temp;
    }

    $scope.checkVisibleById = function(param_id, param_tap)
    {
      switch(param_tap)
      {
        case 'image':
          for(var index in $scope.data.image)
          {
            for(var key in $scope.data.image[index])
            {
              if($scope.data.image[index][key]!=null && $scope.data.image[index][key].getId != null && $scope.data.image[index][key].getId() == param_id)
              {
                if($scope.data.image[index][key].isSupport())
                {
                  return $scope.data.image[index][key].isVisible();
                }
                else
                {
                  return false;
                }
              }

            }
          }

          return false;
        break;
        case 'exposure':
          for(var index in $scope.data.exposure)
          {
            for(var key in $scope.data.exposure[index])
            {
              if($scope.data.exposure[index][key]!=null && $scope.data.exposure[index][key].getId != null && $scope.data.exposure[index][key].getId() == param_id)
              {
                if($scope.data.exposure[index][key].isSupport())
                {
                  return $scope.data.exposure[index][key].isVisible();
                }
                else
                {
                  return false;
                }
              }
            }
          }

          return false;
        break;
        case 'focus':
          for(var index in $scope.data.focus)
          {
            for(var key in $scope.data.focus[index])
            {
              if($scope.data.focus[index][key]!=null && $scope.data.focus[index][key].getId != null && $scope.data.focus[index][key].getId() == param_id)
              {
                if($scope.data.focus[index][key].isSupport())
                {
                  return $scope.data.focus[index][key].isVisible();
                }
                else
                {
                  return false;
                }
              }
            }
          }

          return false;
        break;
      }
    }

    $scope.checkDisableById = function(param_id, param_tap)
    {
      switch(param_tap)
      {
        case 'image':
          for(var index in $scope.data.image)
          {
            for(var key in $scope.data.image[index])
            {
              if ($scope.data.image[index][key]!=null && $scope.data.image[index][key].getId != null &&  $scope.data.image[index][key].getId() == param_id)
              {
                return $scope.data.image[index][key].isDisable();
              }
            }
          }

          return false;
        break;
        case 'exposure':
          for(var index in $scope.data.exposure)
          {
            for(var key in $scope.data.exposure[index])
            {
              if ($scope.data.exposure[index][key]!=null && $scope.data.exposure[index][key].getId != null && $scope.data.exposure[index][key].getId() == param_id)
              {
                return $scope.data.exposure[index][key].isDisable();
              }
            }
          }

          return false;
        break;
        case 'focus':
          for(var index in $scope.data.focus)
          {
            for(var key in $scope.data.focus[index])
            {
              if ($scope.data.focus[index][key]!=null && $scope.data.focus[index][key].getId != null && $scope.data.focus[index][key].getId() == param_id)
              {
                return $scope.data.focus[index][key].isDisable();
              }
            }
          }

          return false;
        break;
      }
    }

    $scope.checkDisableVBR = function(param_index_stream)
    {
      if($scope.streamBitrateCtrlOption != null && $scope.streamBitrateCtrlOption[param_index_stream] != null) {
        //return $scope.streamBitrateCtrlOption[param_index_stream].length <= 1 && $scope.data.stream.bitrate_ctrl.current[param_index_stream] == 'CBR'
      } else if($scope.model_name == "Not connected") {
        return true;
      } else if($scope.streamBitrateCtrlOption != null && $scope.streamBitrateCtrlOption.length == 0) {
        return true;
      } else if($scope.streamBitrateCtrlOption != null) {
        for(var i=0; i<$scope.streamBitrateCtrlOption.length; i++) {
          if($scope.streamBitrateCtrlOption[i] != null && $scope.streamBitrateCtrlOption[i].length == 0) {
            return true;
          }
        }
        return false;
      }

      return false;
    }

    $scope.checkSupportById = function(param_id, param_tap)
    {
      //param_id: object id.
      //param_tap: image, exposure, focus.
      //param_index: low, high.

      switch(param_tap)
      {
        case 'image':
          for(var index in $scope.data.image)
          {
            for(var key in $scope.data.image[index])
            {
              if($scope.data.image[index][key].getId != null && $scope.data.image[index][key].getId() == param_id)
              {
                return $scope.data.image[index][key].isSupport();
              }
            }
          }

          return false;
        break;
        case 'exposure':
          for(var index in $scope.data.exposure)
          {
            for(var key in $scope.data.exposure[index])
            {
              if($scope.data.exposure[index][key].getId != null && $scope.data.exposure[index][key].getId() == param_id)
              {
                return $scope.data.exposure[index][key].isSupport();
              }
            }
          }

          return false;
        break;
        case 'focus':
          for(var index in $scope.data.focus)
          {
            for(var key in $scope.data.focus[index])
            {
              if($scope.data.focus[index][key].getId != null && $scope.data.focus[index][key].getId() == param_id)
              {
                return $scope.data.focus[index][key].isSupport();
              }
            }
          }

          return false;
        break;
      }

      return null;  //if param_tap is not image/exposure/focus then return null.
    }

    var getCalibrationState = function() {
      setTimeout(function(){
        var params = {
          "parmas": {

          }
        }

        httpModule.post("camera/setup/calibration_status_get", params).then(function (result){
          var calibration_status = result.data.data.status.result;

          switch(calibration_status) {
            case -1:  //RTN_ERROR
              waitModal.hide();
              noticeModal.show("NOTICE", "Calibration failed.", "sm");
            break;
            case 1: //RTN_NORMAL
            default:
              getCalibrationState();
            break;
            case 2: //RTN_END
              waitModal.hide();
              noticeModal.show("NOTICE", "SUCCESS", "sm");
            break;
            case 3: //RTN_TIMEOUT
              waitModal.hide();
              noticeModal.show("NOTICE", "Calibration timeout.", "sm");
            break;
          }

        });
      }, 2000);
    }

    $scope.callbackButtonClick = function(param_id)
    {
      var params = {
        "btn_cmd": {
          "ch": $scope.current_ch,
          "cmd": param_id
        }
      }

      httpModule.post("camera/setup/compatibility_button", params).then(function(){
        if(param_id == "calibration") {
          waitModal.show();
          getCalibrationState();
        }
      });
    }

    $scope.callbackDropboxChange = function(param_id, param_tap, status)
    {
      var object = $scope.getObjectById(param_id, param_tap);
      var option = null;
      var index = ['low'/*LOW*/, 'high'/*HIGH*/];

      if(object != null)
      {
        option = object.getObject();
      }

      if(object != null && !object.isVisible()) {
        if(object.isSupport() && option != null)
        {
          $scope.data.comp[param_id] = option.value;
        }
        return false;  //not working when id is invisible or not support.
      }

      if(option == null) {
        return false;  //not working when option is null.
      }

      if(option.category == null || option.category_high == null) {
        return false;  //not working when category or category_high is null.
      }

      var invisible_lists = new Array();
      var visible_lists = new Array();
      var disable_lists = new Array();
      var enable_lists = new Array();

      var sub_invisible_lists = new Array();
      var sub_disable_lists = new Array();

      var reverse_invisible_lists = new Array();
      var reverse_disable_lists = new Array();

      $scope.data.comp[param_id] = option.value;

      for(var i=0; i<index.length; i++) //LOW -> HIGH
      {
        invisible_lists[i] = IpCamModule.findObjectUseBitmask($scope.data[param_tap], option.getInvisibleCategory(i), i);
        visible_lists[i] = IpCamModule.findObjectUseBitmask($scope.data[param_tap], option.getVisibleCategory(i), i);
        disable_lists[i] = IpCamModule.findObjectUseBitmask($scope.data[param_tap], option.getDisableCategory(i), i);
        enable_lists[i] = IpCamModule.findObjectUseBitmask($scope.data[param_tap], option.getEnableCategory(i), i);
      }

      for(var i=0; i<index.length; i++) //LOW -> HIGH
      {
        //phase 1: invisible
        for(var j=0; j<invisible_lists[i].length; j++)
        {
          if((invisible_lists[i][j].getObject().getCategory(i) & option.getDependentCategory(i)) != 0)
          {
            ////console.log(object.id+" -> "+invisible_lists[i][j].getId()+" [phase1:invisible]");
            invisible_lists[i][j].invisible();
          }
        }
        //phase 2: visible
        for(var j=0; j<visible_lists[i].length; j++)
        {
          if( ((visible_lists[i][j].getObject().getCategory(i) & option.getDependentCategory(i)) != 0)
             && ((visible_lists[i][j].getObject().getCategory(i) & IpCamModule.getSupportMask(param_tap, i)) ))
          {
            ////console.log(object.id+" -> "+visible_lists[i][j].getId()+" [phase2:visible]");
            visible_lists[i][j].visible();

            if(visible_lists[i][j] != null
              && visible_lists[i][j].getObject() != null
              && visible_lists[i][j].getType() == 'dropdownbox')
            {
              reverse_invisible_lists[0] = IpCamModule.findObjectUseBitmask_reverse($scope.data[param_tap], visible_lists[i][j].getObject().getCategory(0), 0, "invisible");
              reverse_invisible_lists[1] = IpCamModule.findObjectUseBitmask_reverse($scope.data[param_tap], visible_lists[i][j].getObject().getCategory(1), 1, "invisible");
              if(reverse_invisible_lists[0].length > 0 || reverse_invisible_lists[1].length > 0)
              {
                ////console.log(object.id+" -> "+visible_lists[i][j].getId()+" [phase2:re-invisible]");
                visible_lists[i][j].invisible();
              }
            }
          }
        }
        //phase3: invisible
        for(var j=0; j<visible_lists[i].length; j++)
        {
          if(visible_lists[i][j] != null
            && visible_lists[i][j].getObject() != null
            && visible_lists[i][j].getType() == 'dropdownbox')
          {
            sub_invisible_lists = IpCamModule.findObjectUseBitmask($scope.data[param_tap], visible_lists[i][j].getObject().getInvisibleCategory(i), i);

            for(var k=0; k<sub_invisible_lists.length;k++)
            {
              ////console.log(object.id+" -> "+sub_invisible_lists[k].getId()+" [phase3:sub-invisible]");
              sub_invisible_lists[k].invisible();
            }
          }
        }
        //phase4: disable
        for(var j=0; j<disable_lists[i].length; j++)
        {
          if((disable_lists[i][j].getObject().getCategory(i) & option.getDependentCategory(i)) != 0)
          {
            ////console.log(option.selected+" disable category: "+option.getDisableCategory(i));
            ////console.log(object.id+" -> "+disable_lists[i][j].getId()+" [phase4:disable]");
            disable_lists[i][j].disable();
          }
        }
        //phase5: enable
        for(var j=0; j<enable_lists[i].length; j++)
        {
          if((enable_lists[i][j].getObject().getCategory(i) & option.getDependentCategory(i)) != 0)
          {
            ////console.log(option.selected+" enable category: "+option.getEnableCategory(i));
            ////console.log(object.id+" -> "+enable_lists[i][j].getId()+" [phase5:enable]");
            enable_lists[i][j].enable();
          }

          if(enable_lists[i][j] != null
            && enable_lists[i][j].getObject() != null
            && enable_lists[i][j].getType() == 'dropdownbox')
          {
            reverse_disable_lists[0] = IpCamModule.findObjectUseBitmask_reverse($scope.data[param_tap], enable_lists[i][j].getObject().getCategory(0), 0, "disable");
            reverse_disable_lists[1] = IpCamModule.findObjectUseBitmask_reverse($scope.data[param_tap], enable_lists[i][j].getObject().getCategory(1), 1, "disable");

            if(reverse_disable_lists[0].length > 0 || reverse_disable_lists[1].length > 0 && (param_id != 'ircut'))
            {
              ////console.log(object.id+" -> "+enable_lists[i][j].id+" [phase5:re-disable]")
              enable_lists[i][j].disable();
            }
          }
        }
        //phase6: disable
        for(var j=0; j<enable_lists[i].length; j++)
        {
          if(enable_lists[i][j] != null
            && enable_lists[i][j].getObject() != null
            && enable_lists[i][j].getType() == 'dropdownbox')
          {
            sub_disable_lists = IpCamModule.findObjectUseBitmask($scope.data[param_tap], enable_lists[i][j].getObject().getDisableCategory(i), i);
            ////console.log(sub_disable_lists);

            for(var k=0; k<sub_disable_lists.length; k++)
            {
              sub_disable_lists[k].disable();
            }
          }
        }

      }

      //base shutter check start
      $scope.present_base_shutter = 0;

      var mode = $scope.data.comp.mode;
      var antiflicker = $scope.data.comp.antiflicker;
      var dciris = $scope.data.comp.dc_iris;
      var wdr = $scope.data.comp.wdr;
      var analog_format = (infoModule.getVideoType() == "NTSC" ? 1 : 2);

      ////console.log(analog_format);

      var flag_mode = false;
      var flag_antiflicker = false;
      var flag_wdr = false;
      var flag_dciris = false;
      var flag_analog_format = false;

      switch(mode)
      {
        case 16: //MANUAL
        case 128: //AUTO
        case 1048576: //HI MANUAL
          //mode = $scope.data.comp.mode;
        break;
        case 2097152:
          dciris = $scope.data.comp.dc_iris_motion;
        break;
        case 524288:
          antiflicker = $scope.data.comp.antiflicker_auto_off;
        default:
        break;
      }

      ////console.log(sprintf("exposure: [mode: %d] [antiflicker: %d] [dciris: %d] [wdr: %d] [analog_format: %d]", mode, antiflicker, dciris, wdr, analog_format));
      ////console.log(sprintf("flag: [mode: %d] [antiflicker: %d] [dciris: %d] [wdr: %d] [analog_format: %d]", mode, antiflicker, dciris, wdr, analog_format));

      if(IpCamModule.getBaseShutterTable() != undefined)
      {
        for(var i=0; i<IpCamModule.getBaseShutterTable().height; i++)
        {
          flag_mode = parseInt(IpCamModule.getBaseShutterTable()[i][0].low & mode) != 0;
          flag_dciris = parseInt(IpCamModule.getBaseShutterTable()[i][1].low & dciris) != 0;
          flag_wdr = parseInt(IpCamModule.getBaseShutterTable()[i][2].low & wdr) != 0;
          flag_antiflicker = parseInt(IpCamModule.getBaseShutterTable()[i][3].low & antiflicker) != 0;
          flag_analog_format = parseInt(IpCamModule.getBaseShutterTable()[i][4].low & analog_format) != 0;

          if(dciris == null || isNaN(dciris))
          {
            flag_dciris = true;
          }

          ////console.log(IpCamModule.getBaseShutterTable()[i][0].low+" "+IpCamModule.getBaseShutterTable()[i][1].low+" "+IpCamModule.getBaseShutterTable()[i][2].low+" "+IpCamModule.getBaseShutterTable()[i][3].low+" "+IpCamModule.getBaseShutterTable()[i][4].low+" "+IpCamModule.getBaseShutterTable()[i][5].high)
          ////console.log(mode+" "+dciris+" "+wdr+" "+antiflicker+" "+analog_format);
          ////console.log("[mode]"+flag_mode+" [dciris]"+flag_dciris+" [wdr]"+flag_wdr+" [antiflicker]"+flag_antiflicker+" [analog_format]"+flag_analog_format+" [baseshutter]"+IpCamModule.getBaseShutterTable()[i][5].high+"\n");
          ////console.log("---");

          if(flag_mode
            && flag_antiflicker
            && flag_wdr
            && flag_dciris
            && flag_analog_format
            && (($scope.present_base_shutter == 0) && (IpCamModule.getBaseShutterTable()[i][5] != 0)))
          {
            $scope.present_base_shutter = IpCamModule.getBaseShutterTable()[i][5].high;
            ////console.log($scope.present_base_shutter);
          }

          if($scope.present_base_shutter == 0 && $scope.data.exposure != undefined && $scope.data.exposure[1] != undefined)
          {
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_50.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_60.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100_300.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100_5000.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_360.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_5000.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_262.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_262.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_100.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_300.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_5000.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_120.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_360.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_5000.invisible();

            if($scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_5000.getObject() != null &&
              (parseInt($scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_5000.getObject().category_high & IpCamModule.getSupportMask('exposure', 1)) > 0))
            {
              $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_5000.visible();
              $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_5000.disable();
            }
          }

          else if($scope.present_base_shutter >= 8182 && $scope.present_base_shutter <= 268435456)
          {
            //invisible all base shutter
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_50.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_60.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100_300.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100_5000.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_360.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_5000.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_262.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_262.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_100.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_300.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_5000.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_120.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_360.invisible();
            $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_5000.invisible();

            //visible present base shutter
            switch($scope.present_base_shutter)
            {
              case 8192: //BASE SHUTTER 50
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_50.visible();
              break;
              case 16384: //BASE SHUTTER 60
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_60.visible();
              break;
              case 32768: //BASE SHUTTER 100
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100.visible();
              break;
              case 65536: //BASE SHUTTER 120
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120.visible();
              break;
              case 131072: //BASE SHUTTER 100_300
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100_300.visible();
              break;
              case 262144: //BASE SHUTTER 100_5000
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_100_5000.visible();
              break;
              case 524288: //BASE SHUTTER 120_360
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_360.visible();
              break;
              case 1048576: //BASE SHUTTER 120_5000
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_5000.visible();
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_5000.enable();
              break;
              case 2097152: //BASE SHUTTER 120_262
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_120_262.visible();
              break;
              case 4194304: //BASE SHUTTER 30_262
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_262.visible();
              break;
              case 8388608: //BASE SHUTTER 25_100
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_100.visible();
              break;
              case 16777216: //BASE SHUTTER 25_300
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_300.visible();
              break;
              case 33554432: //BASE SHUTTER 25_5000
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_25_5000.visible();
              break;
              case 67108864: //BASE SHUTTER 30_120
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_120.visible();
              break;
              case 134217728: //BASE SHUTTER 30_360
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_360.visible();
              break;
              case 268435456: //BASE SHUTTER 30_5000
                $scope.data.exposure[1].EXPOSURE_BASE_SHUTTER_30_5000.visible();
              break;
            }
          }
        }
        //base shutter check end
      }

      //max shutter check start
      if(
          (((IpCamModule.getSupportMask('exposure', 0) & 1<<19) != 0)
            || ((IpCamModule.getSupportMask('exposure', 0) & 1<<20) != 0)
            || ((IpCamModule.getSupportMask('exposure', 0) & 1<<21) != 0)
            || ((IpCamModule.getSupportMask('exposure', 1) & 1<<4) != 0)
            || ((IpCamModule.getSupportMask('exposure', 1) & 1<<7) != 0)
            || ((IpCamModule.getSupportMask('exposure', 1) & 1<<8) != 0)
            || ((IpCamModule.getSupportMask('exposure', 1) & 1<<9) != 0)
            || ((IpCamModule.getSupportMask('exposure', 1) & 1<<10) != 0)
          )//max shutter speed is support.
          && (($scope.data.exposure[0].EXPOSURE_MAX_SHUTTER_50.getObject() == null || !$scope.data.exposure[0].EXPOSURE_MAX_SHUTTER_50.isVisible())
            && ($scope.data.exposure[0].EXPOSURE_MAX_SHUTTER_60.getObject() == null || !$scope.data.exposure[0].EXPOSURE_MAX_SHUTTER_60.isVisible())
            && ($scope.data.exposure[0].EXPOSURE_MAX_SHUTTER_OFF.getObject() == null || !$scope.data.exposure[0].EXPOSURE_MAX_SHUTTER_OFF.isVisible())
            && ($scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_MOTION_OFF.getObject() == null || !$scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_MOTION_OFF.isVisible())
            && ($scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_MOTION_OFF_ON.getObject() == null || !$scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_MOTION_OFF_ON.isVisible())
            && ($scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_AUTO_OFF_OFF.getObject() == null || !$scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_AUTO_OFF_OFF.isVisible())
            && ($scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_AUTO_OFF_ON_TV.getObject() == null || !$scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_AUTO_OFF_ON_TV.isVisible())
            && ($scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_AUTO_OFF_ON.getObject() == null || !$scope.data.exposure[1].EXPOSURE_MAX_SHUTTER_AUTO_OFF_ON.isVisible())
          )
        )
      {
        $scope.data.exposure[0].EXPOSURE_MAX_SHUTTER_60.visible();
      }
      //max shutter check end

      if(param_id == 'mode' && status != 'init')
      {
        $scope.callbackDropboxChange('ircut', 'exposure');
        $scope.callbackDropboxChange('ircutm', 'exposure');

        $scope.callbackDropboxChange('antiflicker', 'exposure');
        $scope.callbackDropboxChange('antiflicker_motion', 'exposure');
        $scope.callbackDropboxChange('antiflicker_motion_off', 'exposure');
        $scope.callbackDropboxChange('antiflicker_auto_off', 'exposure');
      }

      if(param_id.indexOf('base_shutter') >= 0)
      {
        $scope.data.comp['base_shutter'] = option.value;
      }
      else if(param_id.indexOf('dnn_schedule') >= 0)
      {
        $scope.data.comp['dnn_start_hour'] = $scope.getObjectById('dnn_schedule', 'exposure').start_hour.value;
        $scope.data.comp['dnn_start_min'] = $scope.getObjectById('dnn_schedule', 'exposure').start_min.value;
        $scope.data.comp['dnn_end_hour'] = $scope.getObjectById('dnn_schedule', 'exposure').end_hour.value;
        $scope.data.comp['dnn_end_min'] = $scope.getObjectById('dnn_schedule', 'exposure').end_min.value;
      }
      else
      {
        $scope.data.comp[param_id] = option.value;
      }

      setTimeout(function(){$scope.$broadcast("rangeslider:updateDom", true);}, 500);

    }

    $scope.callbackDropboxChange_mode = function()
    {
      if($scope.getObjectById('mode', 'exposure').getObject() != undefined && $scope.getObjectById('mode', 'exposure').getObject().caption.indexOf('MANUAL') >= 0)
      {
        $scope.getObjectById('wdr', 'exposure').setSelected($scope.getObjectById('wdr', 'exposure').findValueByCaption("OFF"));
        $scope.callbackDropboxChange('wdr', 'exposure');
      }

      var mode = $scope.data.comp.mode;
      var antiflicker = $scope.data.comp.antiflicker;

      $scope.callbackDropboxChange('mode', 'exposure');
    }

    $scope.callbackDropboxChange_antiflicker = function(param_id)
    {
      var object = $scope.getObjectById(param_id, 'exposure');
      ////console.log(object.id+": "+object.getSelected());
      if(param_id != 'antiflicker')
      {
        $scope.getObjectById('antiflicker', 'exposure').setSelected(object.getSelected());
        $scope.data.comp.antiflicker = object.getSelected();
      }

      if(param_id != 'antiflicker_motion')
      {
        $scope.getObjectById('antiflicker_motion', 'exposure').setSelected(object.getSelected());
        $scope.data.comp.antiflicker_motion = object.getSelected();
      }

      if(param_id != 'antiflicker_motion_off')
      {
        $scope.getObjectById('antiflicker_motion_off', 'exposure').setSelected(object.getSelected());
        $scope.data.comp.antiflicker_motion_off = object.getSelected();
      }

      if(param_id != 'antiflicker_auto_off')
      {
        $scope.getObjectById('antiflicker_auto_off', 'exposure').setSelected(object.getSelected());
        $scope.data.comp.antiflicker_auto_off = object.getSelected();
      }

      $scope.callbackDropboxChange(param_id, 'exposure');
    }

    $scope.callbackDropboxChange_wdr = function(param_id)
    {
      if($scope.getObjectById('wdr', 'exposure').getObject() != undefined
        && $scope.getObjectById('wdr', 'exposure').getObject().caption.indexOf('ON') >= 0)
      {
        $scope.getObjectById('slowshutter', 'exposure').setSelected($scope.getObjectById('slowshutter', 'exposure').findValueByCaption('OFF'));
        $scope.getObjectById('antiflicker', 'exposure').setSelected($scope.getObjectById('antiflicker', 'exposure').findValueByCaption('OFF'));
        $scope.getObjectById('antiflicker_motion', 'exposure').setSelected($scope.getObjectById('antiflicker_motion', 'exposure').findValueByCaption('OFF'));
        $scope.getObjectById('antiflicker_motion_off', 'exposure').setSelected($scope.getObjectById('antiflicker_motion_off', 'exposure').findValueByCaption('OFF'));
        $scope.getObjectById('antiflicker_auto_off', 'exposure').setSelected($scope.getObjectById('antiflicker_auto_off', 'exposure').findValueByCaption('OFF'));
        $scope.getObjectById('blc', 'exposure').setSelected($scope.getObjectById('blc', 'exposure').findValueByCaption('OFF'));
        $scope.getObjectById('defog', 'exposure').setSelected($scope.getObjectById('defog', 'exposure').findValueByCaption('OFF'));
        $scope.getObjectById('dnr', 'exposure').setSelected($scope.getObjectById('dnr', 'exposure').findValueByCaption('AUTO - MIDDLE'));
        //$scope.data.comp.slowshutter = $scope.getObjectById('slowshutter', 'exposure').findValueByCaption('OFF');
        //$scope.data.comp.antiflicker = $scope.getObjectById('antiflicker', 'exposure').findValueByCaption('OFF');
        //$scope.data.comp.antiflicker_motion = $scope.getObjectById('antiflicker_motion', 'exposure').findValueByCaption('OFF');
        //$scope.data.comp.antiflicker_motion_off = $scope.getObjectById('antiflicker_motion_off', 'exposure').findValueByCaption('OFF');
        //$scope.data.comp.antilficker_auto_off = $scope.getObjectById('antiflicker_auto_off', 'exposure').findValueByCaption('OFF');
        //$scope.data.comp.blc = $scope.getObjectById('blc', 'exposure').findValueByCaption('OFF');
        //$scope.data.comp.defog = $scope.getObjectById('defog', 'exposure').findValueByCaption('OFF');

      } else {
        if($scope.getOptionById_caption('dnr', 'exposure', 'AUTO - SMART') != null) {
          $scope.getOptionById_caption('dnr', 'exposure', 'AUTO - SMART').setVisible(true);
        }
      }

      $scope.callbackDropboxChange('wdr', 'exposure');

      $scope.callbackDropboxChange('slowshutter', 'exposure');
      $scope.callbackDropboxChange('antiflicker', 'exposure');
      $scope.callbackDropboxChange('antiflicker_motion', 'exposure');
      $scope.callbackDropboxChange('antiflicker_motion_off', 'exposure');
      $scope.callbackDropboxChange('antiflicker_auto_off', 'exposure');
      $scope.callbackDropboxChange('blc', 'exposure');
      $scope.callbackDropboxChange('defog', 'exposure');
      $scope.callbackDropboxChange('dnr', 'exposure');
    }

    $scope.callbackDropboxChange_maxshutter = function(param_id, param_state)
    {
      var base_shutter_list = IpCamModule.findObjectUseBitmask($scope.data.exposure, $scope.present_base_shutter, 1);
      var object = $scope.getObjectById(param_id, 'exposure');
      if(($scope.present_base_shutter != 0)
        && object.isVisible()
        && (parseInt(object.getSelected()) > parseInt(base_shutter_list[0].getSelected())))
      {
        setTimeout(function(){
          noticeModal.show('CONFIRM', 'The max shutter speed must be greater than or equal to the base shutter speed.', 'sm');
          object.setSelected(base_shutter_list[0].getSelected());
        }, 50);

        //alert
      }

      $scope.callbackDropboxChange(param_id, 'exposure');
    }

    $scope.callbackDropboxChange_baseshutter = function(param_id)
    {
      var object = $scope.getObjectById(param_id, 'exposure');

      var mode = $scope.data.comp.mode;
      var antiflicker = $scope.data.comp.antiflicker;
      var dciris = $scope.data.comp.dciris;
      var maxshutter = 0;
      var wdr = $scope.data.comp.wdr;

      switch(mode)
      {
        case 262144:
          antiflicker = $scope.data.comp.antiflicker_motion;
        break;
        case 524288:
          antiflicker = $scope.data.comp.antiflicker_auto_off;
        break;
        case 2097152:
          antiflicker = $scope.data.comp.antiflicker_motion_off;
        break;
        case 16:        //MANUAL
        case 128:       //AUTO
        case 1048576:   //HI_MANUAL
        default:
          antiflicker = $scope.data.comp.antiflicker;
        break;
      }

      switch(antiflicker)
      {
        case 1:
          maxshutter = $scope.data.comp.max_shutter_50;
        break;
        case 2:
        default:
          maxshutter = $scope.data.comp.max_shutter_60;
        break;
        case 4:
          if(mode == 262144 || mode == 2097152)
          {
            if(wdr == $scope.getObjectById('wdr', 'exposure').findValueByCaption('OFF')) //wdr off
            {
              maxshutter = $scope.data.comp.max_shutter_motion_off;
            }
            else
            {
              maxshutter = $scope.data.comp.max_shutter_motion_off_on;
            }
          }
          else if(mode == 524288)
          {
            if(wdr == $scope.getObjectById('wdr', 'exposure').findValueByCaption('OFF'))
            {
              maxshutter = $scope.data.comp.max_shutter_auto_off_off;
            }
            else
            {
              maxshutter = $scope.data.comp.max_shutter_auto_off_on_tv;
            }
          }
          else
          {
            maxshutter = $scope.data.comp.max_shutter_off;
          }
        break;
      }

      if((parseInt(object.getSelected()) < parseInt(maxshutter))
        && $scope.present_base_shutter != 0
        && object.isVisible())
      {
        setTimeout(function(){
          noticeModal.show('CONFIRM', 'The max shutter speed must be greater than or equal to the base shutter speed.', 'sm');
          object.setSelected(maxshutter);
        }, 50);

        //alert
      }

      $scope.callbackDropboxChange(param_id, 'exposure');
    }

    $scope.callbackDropboxChange_focus = function(param_id){
      var object = $scope.getObjectById(param_id, 'focus');
      var option = null;

      if(object != null)
      {
        option = object.getObject();
      }

      if(option == null) {
        return false;  //not working when option is null.
      }

      $scope.data.comp[param_id] = option.value;

    }

    $scope.getChangedValue = function()
    {
      var tap_title = ["image", "exposure", "focus"];

      for(var title in tap_title)
      {
        for(var index in $scope.data[tap_title[title]])
        {
          for(var key in $scope.data[tap_title[title]][index])
          {
            if ($scope.data[tap_title[title]][index][key] != null && $scope.data[tap_title[title]][index][key].getObject() != null)
            {
              ////console.log($scope.data[tap_title[title]][index][key].getId()+" "+$scope.data[tap_title[title]][index][key].getObject().value+" "+$scope.data.comp[$scope.data[tap_title[title]][index][key].getId()]);
              $scope.data[tap_title[title]][index][key].getObject().value;
            }
          }
        }
      }

      return false;
    }

    $scope.checkSliderValidById = function(param_id, param_tap)
    {
      var object = $scope.getObjectById(param_id, param_tap);
      var object_target = null;
      var option = object.getObject();
      var option_target = null;
      var index = [0/*LOW*/, 1/*HIGH*/];

      if(option == null || option == undefined) {
        return false;
      }

      if(option.getValue() > option.getMax())
      {
        option.setValue(option.getMax());
      }

      if(option.getValue() < option.getMin())
      {
        option.setValue(option.getMin());
      }

      if(param_id == 'dnn_sense_dton')
      {
        object_target = $scope.getObjectById('dnn_sense_ntod', 'exposure');
        if(object_target == null) {return false;}
        option_target = object_target.getObject();
        if(option_target == null) {return false;}

        var dton = option.getValue();
        var ntod = option_target.getValue();

        if((dton - ntod) > option.getDifference())
        {
          if($scope.tap_location == 'exposure') {
            if(document.getElementsByClassName != undefined && document.getElementsByClassName('modal-dialog').length < 1)
            {
              $rootScope.$broadcast('player:hide');
              noticeModal2.show('NOTICE', "1.The difference between day and night sensitivity is set as 3.", "2.The sensitivity to day is set higher than night.", 'sm');
            }
            else if(document.querySelectorAll('.modal-dialog').length < 1) {
              $rootScope.$broadcast('player:hide');
              noticeModal2.show('NOTICE', "1.The difference between day and night sensitivity is set as 3.", "2.The sensitivity to day is set higher than night.", 'sm');
            }
          }

          option.setValue(parseInt(ntod)+parseInt(option.getDifference()));
        }
      }

      if(param_id == 'dnn_sense_ntod')
      {
        object_target = $scope.getObjectById('dnn_sense_dton', 'exposure');
        if(object_target == null) {return false;}
        option_target = object_target.getObject();
        if(option_target == null) {return false;}

        var dton = option_target.getValue();
        var ntod = option.getValue();

        if((ntod - dton) < option.getDifference())
        {
          if($scope.tap_location == 'exposure') {
            if(document.getElementsByClassName != undefined&& document.getElementsByClassName('modal-dialog').length < 1)
            {
              $rootScope.$broadcast('player:hide');
              noticeModal2.show('NOTICE', "1.The difference between day and night sensitivity is set as 3.", "2.The sensitivity to day is set higher than night.", 'sm');
            }
            else if(document.querySelectorAll('.modal-dialog').length < 1) {
              $rootScope.$broadcast('player:hide');
              noticeModal2.show('NOTICE', "1.The difference between day and night sensitivity is set as 3.", "2.The sensitivity to day is set higher than night.", 'sm');
            }
          }

          option.setValue(parseInt(dton)+parseInt(option.getDifference()));
        }
      }

      $scope.data.comp[param_id] = option.value;
    }

    var init_modal = function(url, ctrl, size, text) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        scope: $scope,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        resolve: {
          text: function() {
            return text;
          }
        }
      })

      $rootScope.$broadcast('player:hide');

      return modalInstance;
    };

    $scope.modal_open = function (name, param_menu) {
      //param_menu: 0-image/exposure 1-stream
      var modalInstance;

      switch(name) {
        case 'copysettingsto':
          modalInstance = init_modal('views/modal/copy_settings_to.html', 'copySettingCtrl', 'lg', param_menu);
          break;
        case 'poePowerOnOff':
          var msg = "";

          IpCamModule.getPoeOnOff()==true ? msg="The PoE power will be turned off while settings are changed.\nDo you want to continue?"
            : msg = "The PoE power will be turned on while settings are changed.\nDo you want to continue?";
          
          browserModule.getInternetExplorerVersion()<=8 ? msg=msg.replace(/\n/gi, " ") : {/*Do nothing*/};
          msg = languageModule.getString(msg);

          modalInstance = init_modal('views/modal/confirm.html', 'poePowerOnOffCtrl', 'lg', msg);
          break;
        default :
          return;
          break;
      }

      modalInstance.result.then(function (selectedItem) {
        // $scope.selected = selectedItem;
      }, function () {
        $rootScope.$broadcast('player:show', 1);
        $log.info('Modal dismissed at: ' + new Date());
      });
    };

    $scope.translate = function(value)
    {
      return value;
    };

    //slider call back
    //$scope.$on("slideEnded", function() {
    //  //console.log("slider ended");
    //});

    $scope.changeArea = function() {
      $scope.$broadcast("selectable:area_change:roi", parseInt($scope.roi_selectarea));
    };

    $scope.updateData = function(data) {
      var count = 0;

      for( var i = 0 ; i < $scope.data.roi.area_num ; i ++ ){
        $scope.data.roi.area[i] = data[i];
      }

      //$scope.data[$scope.current_ch].ACNT = $scope.profiles[$scope.current_ch].area_num;
      //console.log($scope.data);
    };

    $scope.updateView = function(data) {
      $scope.$broadcast("selectable:pixel_update:roi", data);
    };

    $scope.callback_func = function(data) {
      $scope.updateData(data);
    };

    $scope.roiModeChange = function(){
      if($scope.data.roi.mode != 4) {
        $scope.roi_selectarea = -1;
        $scope.changeArea();
      }
    };

    $scope.clearAll = function() {
      var AREA_LENGTH = $scope.data.roi.area_num;
      var roi_areaData = $scope.data.roi.area;
      var tmp= {};

      tmp.width = $scope.data.roi.block_width;
      tmp.height = $scope.data.roi.block_height;
      tmp.area = $scope.roi_selectarea;
      tmp.data = new Array();
      
      if(tmp.area < 0) {
        for(var i = 0; i < AREA_LENGTH; i++) {
          tmp.data[i] = {
            "level" : 0,
            "tx" : 0,
            "ty" : 0,
            "bx" : 0,
            "by" : 0
          }
        }
      } else {
        for(var i = 0; i < AREA_LENGTH; i++) {
          tmp.data.push(roi_areaData[i]);
        }
        tmp.data[tmp.area] = {
          "level" : 0,
          "tx" : 0,
          "ty" : 0,
          "bx" : 0,
          "by" : 0
        }
      }

      $scope.updateData(tmp.data);
      $scope.updateView(tmp);
    };

    $scope.getCorridorView = function() {
      var result = 0;

      if($scope.data.roi != undefined && $scope.data.roi != null) {
        result = $scope.data.roi.corridor_view;
      }
      
      return result > 0;
    }
  })

.controller('copySettingCtrl', function ($scope, httpModule, $modalInstance, text) {

  var copySettingQueue = new Array();
  var mode = parseInt(text);
  //mode 0: image/exposure
  //mode 1: steam

  var initCopySettingCtrl = function()
  {
    var params = {
      "param": {
        "ch": $scope.current_ch
      }
    }

    //get copy setting info
    httpModule.post("camera/setup/copy_setting_info", params).then(function(result) {
      $scope.data.copy_setting_info = result.data.data.param;

      for(var i=0; i<$scope.MaxChannel; i++)
      {
        if(i == $scope.current_ch)
        {
          $scope.data.copy_setting_info[i].enable = false;
          $scope.flag_checkbox_channel[i] = true; //check current ch.
        }
      }
    });

    $scope.flag_checkbox_channel = new Array($scope.MaxChannel); //checkbox flag(channel)
    $scope.flag_checkbox_all = false; //checkbox flag(all)
    $scope.msg_copy_setting_process = "";
    $scope.flag_copy_setting_process = false;

  }

  var copyTo = function(param_queue)
  {
    if(param_queue.length > 0)
    {
      var params = param_queue.pop();
      var api_address = "camera/setup/compatibility_set";

      if(mode == 0) {
        //mode 0: image/exposure
      } else {
        //mode 1: stream
        api_address = "camera/setup/stream_set";
      }

      httpModule.post(api_address, params).then(function(result) {
        ////console.log(result);
      });
      setTimeout(function(){copyTo(param_queue);}, 2000);
    }
    else
    {
      $scope.msg_copy_setting_process = "SUCCESS";

      setTimeout(function(){
        $modalInstance.dismiss('close');
      }, 3000);
    }
  }

  initCopySettingCtrl();

  $scope.change_checkbox_all = function()
  {
    for(var i=0; i<$scope.MaxChannel; i++)
    {
      if(($scope.data.copy_setting_info[i].enable == true))
      { //change enabled checkbox flag(channel) to checkbox flag(all).
        $scope.flag_checkbox_channel[i] = $scope.flag_checkbox_all;
      }
    }
  }

  $scope.is_disabled_checkbox_all = function() {
    var flag_all_disabled = true;

    for(var i=0; i<$scope.MaxChannel; i++) {
      if($scope.data.copy_setting_info != null && $scope.data.copy_setting_info[i].enable)
      {
        flag_all_disabled = false;
      }
    }

    return flag_all_disabled;
  }

  $scope.change_checkbox_channel = function()
  {
    var flag_all_checked = true;

    for(var i=0; i<$scope.MaxChannel; i++)
    { //all of checkbox flag(channel) is true, then change checkbox flag(all) to true.
      if($scope.flag_checkbox_channel[i] == false)
      {
        flag_all_checked = false;
      }
    }

    $scope.flag_checkbox_all = flag_all_checked;
  }

  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };

  $scope.ok = function () {
    for(var i=0; i<$scope.MaxChannel; i++)
    {
      var copy_setting_data = {};
      var params = {};

      if($scope.flag_checkbox_channel[i] == true)
      {
        if(mode == 0) {
          for(var key in $scope.data.comp)
          { //deep copy
            copy_setting_data[key] = $scope.data.comp[key];
          }
        } else {
          for(var key in $scope.data.stream)
          { //deep copy
            copy_setting_data[key] = $scope.data.stream[key];
          }
        }

        copy_setting_data.ch = i; //change channel

        if(mode == 0) {
          params["comp"] = copy_setting_data;
        } else {
          params["param"] = copy_setting_data;
        }

        copySettingQueue.push(params);
      }
    }
    if(copySettingQueue.length > 1)
    {
      setTimeout(function(){copyTo(copySettingQueue);}, 1000);
      $scope.msg_copy_setting_process = "Process is running...";
      $scope.flag_copy_setting_process = true;
    }
    else
    {

      $modalInstance.dismiss();
    }

  };

})

.controller('poePowerOnOffCtrl', function ($scope, httpModule, IpCamModule, $modalInstance, text) {
  $scope.modal_text = text;
  
    $scope.close = function () {
      $modalInstance.dismiss('cancel');
    };
    $scope.ok = function () {

      var params = {
      "param": {
        "ch": $scope.current_ch,
        "is_on": !IpCamModule.getPoeOnOff()
        }
      }

      //get copy setting info
      httpModule.post("camera/setup/poe_control", params).then(function(result) {
        if (result.status == 200) {
          IpCamModule.setPoeOnOff(result.data.data.param.is_on);

          $modalInstance.dismiss();
        }
      }, function(result) {
        if(result.status == 506){
          $scope.modal_text = "NVR setup is being configured by local administrator.!";
        } else if(result.status == 507){
          $scope.modal_text = "NVR Archiving is being configured by local administrator.!";
        } else if(result.status == 508){
          $scope.modal_text = "NVR Backup is being configured by local administrator.! ";
        } else {
          $scope.modal_text = "FAIL";
        }
      });


    };
});
