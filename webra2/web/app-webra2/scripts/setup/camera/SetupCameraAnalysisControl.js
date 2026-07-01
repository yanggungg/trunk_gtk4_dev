'use strict';

angular.module('webra.setup.camera.aibox', [
    'webra.widget.player.activex',
    // 'webra.widget.canvas',
    'webra.modal.algorithm',
    'webra.module.callAfterRendering'
    ,'webra.module.areaCanvas',
    'webra.module.browser',
    'webra.widget.player.embedded.service',
    'angularRangeSlider'
  ])
  .controller('SetupCameraAnalysisCtrl',
    function ($scope
      , activexWidget
      , $rootScope
      , $modal
      , $timeout
      , infoModule
      , languageModule
      , scmModule
      , noticeModal
      , confirmModal
      , httpModule
      , waitModal
      , browserModule
      , aiboxAlgorithmSetting
      , callAfterRendering
      , Draw
      , timeModule1
      , areaCanvasModule/* , canvasConfigValue*/
      , embeddedWidget) {
	    $scope.$on('login:before_auto_logout', function(event, data){
        _setEmbeddedOSDMode();
      });
      $scope.$on('setup:save:complete', function( event ){
        if( $scope.current_tabs == TAB.PROPERTY ){
          if( $scope.isNonActivexSupportBrowser ){
            externalRuleSetter.saveDone();
          }
          setTimeout(function (){
            $scope.changeChannel( $scope.current_ch , true );
          }, 1000)
        }
      });
      $scope.$on('setup:get:data', function(event, data) {
        $scope.initController(data);
      });

      $scope.$on('analysis.player.show_state_check', function(event, data){
        if( $scope.current_tabs == TAB.PROPERTY && 
          $scope.isCurrentAnalysisType(['NONE','AI_BOX','AI_CAMERA','CLASSIC_VA']) &&
          !$scope.isCheckedFrLprAlgorithm() ){

          $rootScope.$broadcast('player:show', 2);
          
        }
        
      })

      //define
      var ANALYTICS_TYPE = {
        NONE:0,
        AI_BOX:1,
        AI_CAMERA:2,
        BUILT_IN:3,
        CLASSIC_VA:4
      }
      var AICAM_TYPE = {
        NONE:0,
        HAS_ABOX_MODULE : 1,
        RULE_EDITABLE_USE_CAM_ENGINE : 2,
        RULE_EDITABLE_USE_NVR_ENGINE : 3
      }

      var DEACTIVATE = 0;
      var ACTIVATE = 1;

      var TAB = {
        ACTIVATION:0,
        PROPERTY:1,
        SCHEDULE:2,
        FRDATABASE:3,
        LPRDATABASE:4
      }
      
      var FR_GROUP = {
        GROUP1:0,
        GROUP2:1,
        GROUP3:2,
        GROUP4:3,
        GROUP5:4,
        GROUP6:5,
        GROUP7:6,
        GROUP8:7
      }
      
      $scope.ruleSetup = {
        RULE_ENGINE : { show : true },
        CALIBRATION : { show : false },
        ENGINE_OSD : { show : true },
        AI_ENGINE_OSD : { show : true }
      };
      var externalRuleSetter = null;
      var externalRuleSetterValue = window.webraExternalModule.getAiSetterValue();
      
      //bind data
      $scope.init_done = false;
      $scope.isAlgorithmChanging = false;
      $scope.is_syncing_algorithm = false;
      $scope.is_builtin_close = false;
      $scope.another_browser_check = false;
      $scope.aibox_login_check = false;
      $scope.aibox_alive = false;

      $scope.nowChAiCamInfo = {
        featureType : AICAM_TYPE.NONE,
        hostUrl : "" 
      }

      $scope.dummyData = new Array(); //dummy data
      $scope.channel = new Array();
      $scope.schedule_data = new Array();
      $scope.aiboxList = new Array();
      $scope.aiboxAlgorithmOptions = new Array();
      $scope.aiboxPropGroupList = new Array();
      $scope.aiboxFrDbGroupList = new Array();
      $scope.aiboxFaceInfo = new Array();
      $scope.aiboxFaceImageList = new Array();
      $scope.frAddFacesGroupList = new Array();
      $scope.frEditFacesGroupList = new Array();
      $scope.selectedFaceInfo = new Array();
      $scope.selectedFaceGroupList = new Array();
      $scope.filteredFrInfo = new Array();
      $scope.currentFaceList = new Array();

      $scope.aiboxLprDbGroupList = new Array();
      $scope.lprInfo = new Array();
      $scope.filteredLprInfo = new Array();
      $scope.selectedLprInfo = new Array();
      $scope.lpr_plate_number = "";

      $scope.current_ch = 0;
      $scope.current_day = 0;
      $scope.current_analysis_type = "NONE";
      $scope.current_detection_type = "idz";
      $scope.current_algorithm_category = "fr_config";
      $scope.current_algorithm_all_category = "fr_config_all";
      $scope.current_tabs = TAB.ACTIVATION;

      $scope.current_fr_db_ch = 0;
      $scope.current_fr_db_analysis_type = "NONE";
      $scope.current_fr_group = FR_GROUP.GROUP1;
      $scope.current_fr_page_num = 1;
      $scope.fr_search_name = "";
      $scope.fr_max_page = 0;
      $scope.fr_page_per_size = 30;

      $scope.current_lpr_db_ch = 0;
      $scope.current_lpr_db_analysis_type = "NONE";
      $scope.current_lpr_page_num = 1;
      $scope.current_lpr_group = 0;
      $scope.lpr_max_page = 0;
      $scope.lpr_page_per_size = 18;
      
      $scope.frDbSelectedGroupId = "";
      $scope.activateTabs = [true, false, false, false, false];
      $scope.activateFakeTabs = [true, false, false, false, false];
      $scope.activateFrGroup = [true, false, false, false, false, false, false, false];
      $scope.activateLprGroup = [true, false, false, false, false, false, false, false];
      $scope.options_detection_type = [
        {name: languageModule.getString("INTRUSION DETECTION"), value: "idz"},
        {name: languageModule.getString("ILLEGAL PARKING"), value: "ipz"}//,
        // {name: "LPR", value: "lpr"}
      ];
      $scope.is_image_loading = false;

      $scope.last_deeplearning_object = null;
      $scope.set_embedded_ch = true;

      
      $scope.nvrSupportAlgorithmTypeList = [];
      $scope.nvrRuleEngineActivation = [1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1];
      $scope.isActivationChanging = false;

      $scope.dev_block = false;
      
      $scope.isNonActivexSupportBrowser = browserModule.isNonActivexSupportBrowser();

      var Point = function(x,y){
        return {x : x, y : y};
      }

      $scope.PROPERTY = {
        LPR : {
          show : false,
          options : {
            rule : { show : false },
            option : { show : false },
            live_log : { show : false }
          },
          groupList : new Array(),
          ruleInfo : [{
            name : "",
            modeList : new Array(),
            mode : { name : "", value: 0},
            selectedGroups : new Array(),
            zonePoints: new Array(),
            zoneStr : ""
          }]
        },
        FR : {
          groupList : new Array(),
          show : false,
          options : {
            rule : { show : false },
            option : { show : false },
            live_log : { show : false }
          }
        }
      }

      //inner data
      var _track_group1_list = ["person"];
      var _track_group2_list = ["bike","car"];
      var _track_group3_list = ["animal"];

      var _isSearchedAIBOX = false;
      
      //change web page event
      $rootScope.$on('$locationChangeStart', function(event) {
        scmModule.unregist("INFY_DEEPLEARNING_EVENT_NOTIFY");
        scmModule.unregist("INFY_DEEPLEARNING_OBJECT_NOTIFY");
        scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
        scmModule.unregist("IRET_FACTORY_DEFAULT_NOTIFY");
        scmModule.unregist("INFY_SYSTEM_DATA_LOAD_NOTIFY");
        scmModule.unregist("INFY_AI_FACE_EVENT_NOTIFY");
        scmModule.unregist("INFY_AI_FACE_TRACKINFO_NOTIFY");
        scmModule.unregist("INFY_AI_PLATENO_TRACKINFO_NOTIFY");
        scmModule.unregist("INFY_AIBOX_SETUP_CHANGE_NOTIFY");
      });

      $rootScope.$on('player:jpeg:stop', function(event) {
        $scope.timeout_interval = false;
      });
      
      $scope.showLiveLogPopup = function() {
        activexWidget.show_dlva_live_log_popup();
      }

      $scope.showAiRuleSetup = function( type ){
        switch ( type ){
          case $scope.ruleSetup.AI_ENGINE_OSD:
            if( $scope.isNonActivexSupportBrowser ){
              externalRuleSetter.showRuleOsdOption();
            }else{
              activexWidget.show_aibox_option_popup();
            }
            break;
        }
      }

      
      $scope.ruleSetupSteps = {
        first : {
          show : true
        },
        second : {
          show : false
        }
      };


      var _nextSecondStep = function( PROP_OBJECT, option_type ){
        $scope.ruleSetupSteps.first.show = false; 
        $scope.ruleSetupSteps.second.show = true; 

        $scope.PROPERTY.LPR.show = false;
        $scope.PROPERTY.FR.show = false;
        
        PROP_OBJECT.options.rule.show = false;
        PROP_OBJECT.options.option.show = false;
        PROP_OBJECT.options.rule.show = false;

        PROP_OBJECT.show = true;
        PROP_OBJECT.options[option_type].show = true;
      }
      
      $scope.previousStep = function(){
        $scope.ruleSetupSteps.first.show = true; 
        $scope.ruleSetupSteps.second.show = false; 
      }

      $scope.showNvrRuleSetup = function( oper_type ){
        if( $scope.data.aibox == null ) return;

        var type = "", option_type = "";

        if( $scope.data.aibox[$scope.current_ch].algorithm_type == "mot" ) { 
          if( $scope.isNonActivexSupportBrowser ){
            switch ( oper_type ){
              case $scope.ruleSetup.RULE_ENGINE:
                externalRuleSetter.showRuleEngineOption()
                break;
              case $scope.ruleSetup.CALIBRATION:
                  break;
              case $scope.ruleSetup.ENGINE_OSD:
                  externalRuleSetter.showEngineOption()
                  break;
            }
          }else{
          switch ( oper_type ){
            case $scope.ruleSetup.RULE_ENGINE:
              activexWidget.show_dlva_rule_list_popup();
              break;
            case $scope.ruleSetup.CALIBRATION:
              activexWidget.show_dlva_3d_calibration_popup();
                break;
            case $scope.ruleSetup.ENGINE_OSD:
              activexWidget.show_dlva_option_popup();
                break;
          }
        }
          return;

        }
        else if( $scope.data.aibox[$scope.current_ch].algorithm_type == "lpr" ){
          type = $scope.PROPERTY.LPR;
          switch ( oper_type ){
            case $scope.ruleSetup.RULE_ENGINE:
              option_type = "rule";
              break;
            case $scope.ruleSetup.CALIBRATION:
              option_type = "option";
                break;
            case $scope.ruleSetup.ENGINE_OSD:
              option_type = "live_log";
                break;
          }
        }else if( $scope.data.aibox[$scope.current_ch].algorithm_type == "fr" ){
          type = $scope.PROPERTY.FR;
          switch ( oper_type ){
            case $scope.ruleSetup.RULE_ENGINE:
              option_type = "rule";
              break;
            case $scope.ruleSetup.CALIBRATION:
              option_type = "option";
                break;
            case $scope.ruleSetup.ENGINE_OSD:
              option_type = "live_log";
                break;
          }
        }

        _nextSecondStep( type, option_type );
      }

      $scope.isRightPannelMenuDisabled = function( menuType ){
        return $scope.nvrRuleEngineActivation[$scope.current_ch] == 0 || 
        $scope.isActivationChanging || 
        $scope.isAlgorithmChanging || 
        !$scope.isAiBoxAlive()
      }

      $scope.nowAlgorithmSupportOption = function( type ){
        if( $scope.data.aibox == null ) return;
        
        if( $scope.data.aibox[$scope.current_ch].algorithm_type == "mot") { // ActiveX
          switch ( type ){
            case $scope.ruleSetup.RULE_ENGINE:
                return false;
              break;
            case $scope.ruleSetup.CALIBRATION: {
                return false;
                break;
            }
            case $scope.ruleSetup.ENGINE_OSD:
              return false;
                break;
          }
        }
        else if( $scope.data.aibox[$scope.current_ch].algorithm_type == "lpr" || $scope.data.aibox[$scope.current_ch].algorithm_type == "fr" ){
          switch ( type ){
            case $scope.ruleSetup.RULE_ENGINE:
              return false;
              break;
            case $scope.ruleSetup.CALIBRATION:
                return true;
                break;
            case $scope.ruleSetup.ENGINE_OSD:
                return false;
                break;
          }
        }else{
          return true;
        }
      
      }

      var _getAlgorithmType = function(algorithm){
        for( var i in $scope.aiboxAlgorithmOptions ){
          if( $scope.aiboxAlgorithmOptions[i].value == algorithm ){
            return $scope.aiboxAlgorithmOptions[i].type;
          }
        }
        return "";
      }

      var _setNVRSuppotableAlgorithm = function(aibox_info, owner){
        if( aibox_info && !aibox_info.algorithm_type ){
          aibox_info.algorithm_type = _getAlgorithmType(aibox_info.algorithm); 
        }
        if ( !_isNVROwner(owner) || !_isNVRSupportableAlgorithm(aibox_info.algorithm_type) ){
          aibox_info.algorithm = ""; // NONE
          aibox_info.algorithm_type = ""; // NONE
        }
        if( $scope.isNonActivexSupportBrowser ){
          var ruleMode = externalRuleSetterValue.RULE_MODE.RECORDER;

          if( $scope.nvrRuleEngineActivation[$scope.current_ch] == 0 ){
            ruleMode = externalRuleSetterValue.RULE_MODE.AI_DEVICE;
          }else if( $scope.nvrRuleEngineActivation[$scope.current_ch] == 1 ){
            ruleMode = externalRuleSetterValue.RULE_MODE.RECORDER;
          }

          externalRuleSetter.setRuleDrawMode( 
            $scope.current_ch, 
            ruleMode,
            !( aibox_info.algorithm_type == "" ) // enable algorithm
          ) 
        }
      }

      var _isNVRSupportableAlgorithm = function(type){
        var arr = $scope.nvrSupportAlgorithmTypeList;

        if ( !type ) {
          type = $scope.data.aibox[$scope.current_ch].algorithm_type;
        }
        for( var i in arr ){
          if ( arr[i] ==  type){
            return true;
          }
        }

        return false;
        
      }

      var _isNVROwner = function(owner){
        if ( !owner ){
          owner = $scope.data.aibox[$scope.current_ch].owner;
        }
        
        if( $scope.isCurrentAnalysisType() ){
          return true;
        }else{
         return $scope.data.aibox.nvr_owner == owner;
        }
      }

      var _setRuleShowMode = function(){
        if( browserModule.isIE() ){
          if( $scope.isCurrentAnalysisType('NONE') ){
            activexWidget.vca_enable($scope.current_ch, 0);
          }else{
           activexWidget.vca_enable($scope.current_ch, $scope.nvrRuleEngineActivation[$scope.current_ch] ? 1 : 0);
          }
        }else{
          if( browserModule.isNonActivexSupportBrowser() ){
              var ruleMode = externalRuleSetterValue.RULE_MODE.NONE;

              if( $scope.isCurrentAnalysisType( [ 'NONE' ] ) ){
                ruleMode = externalRuleSetterValue.RULE_MODE.NONE
              }
              else if( $scope.isCurrentAnalysisType( [ 'AI_BOX' ] ) ){
                ruleMode = externalRuleSetterValue.RULE_MODE.AI_DEVICE
              }
              else if( $scope.isCurrentAnalysisType( [ 'AI_CAMERA' ] ) ){

                switch( $scope.nowChAiCamInfo.featureType ){
                  case AICAM_TYPE.HAS_ABOX_MODULE :
                    ruleMode = externalRuleSetterValue.RULE_MODE.AI_DEVICE
                    break;
                  case AICAM_TYPE.RULE_EDITABLE_USE_CAM_ENGINE :
                  case AICAM_TYPE.RULE_EDITABLE_USE_NVR_ENGINE :
                    switch( $scope.nvrRuleEngineActivation[$scope.current_ch] ){
                      case 0 :
                        ruleMode = externalRuleSetterValue.RULE_MODE.NONE
                        break;
                      case 1 :
                        ruleMode = externalRuleSetterValue.RULE_MODE.RECORDER
                        break;
                    }
                    break;
                }
              }

              externalRuleSetter.setRuleDrawMode( 
                $scope.current_ch, 
                ruleMode,
                $scope.data.aibox[$scope.current_ch].algorithm_type != ""
              ) 
            
          }
        }
      }

      var _setIpcamSync = function() {
        var url = "camera/analysis/set_ipcam_sync";
        var params = {
          "ipcam_sync": {}
        };

        httpModule.put(url, params)
        .then(function(response) {

        }, function(error) {
          setTimeout(function(){
            _setIpcamSync();
          }, 1000);
        });
      }
      
      $scope.activateNVRRuleEngine = function(){
        var url = "camera/analysis/nvr_activation";
        $scope.isActivationChanging = true;

        var params = {
          nvr : {
            "ch" : $scope.current_ch,
            "act" : $scope.nvrRuleEngineActivation[$scope.current_ch]
          }
        };

        httpModule.put(url, params)
        .then(function(response) {
          _setRuleShowMode();
            $scope.isActivationChanging = false;
        }, function(error) {
          if (error.status == 506) { // WEBRA_HOST_RETURN_DVR_IN_SETUP
            noticeModal.show("NOTICE",
                             "NVR setup is being configured by local administrator.!",
                             "sm",
                             _closeDialogAndShowActiveX);
          } else {
            noticeModal.show("NOTICE",
                             "Network Error occured.",
                             "sm", _closeDialogAndShowActiveX);
          }
          $scope.nvrRuleEngineActivation[$scope.current_ch] 
          = ( $scope.nvrRuleEngineActivation[$scope.current_ch] == 1 ) ? 0 : 1 ;
          $scope.isActivationChanging = false;
        })
      };

      $rootScope.$on('$locationChangeStart', function(event) {
        $scope.timeout_interval = false;
        if($scope.current_tabs == TAB.PROPERTY) {
          _setEmbeddedOSDMode();
        }
      });

      $rootScope.$on('$locationChangeSuccess', function(event) {
        $scope.timeout_interval = false;
      });

      $rootScope.$on('aibox_login_check:success', function(event) {
        $scope.aibox_login_check = true;
      });

      //init
      $scope.initController = function(data) {
        
        $scope.playerTypeHeight = {}
        if( $scope.isNonActivexSupportBrowser ){
          waitModal.show();
          embeddedWidget.getNac( function( nac ){
            externalRuleSetter = window.webraExternalModule.getAiRuleSetter( nac );
            setTimeout( function(){ waitModal.hide(); } , 1000 ); 
          })
          $scope.playerTypeHeight.height = "auto";
        }
        
        $scope.supportAnalysisType = infoModule.supported_va;
        $scope.ACTIVATION_TABLE_STYLE = {};
        if( !( $scope.supportAnalysisType.is_supported_dmva || $scope.supportAnalysisType.is_supported_dlva ) ){
          $scope.ACTIVATION_TABLE_STYLE.width = "800px";
        }

        $scope.pageInit(data);
        // console.log("$scope.data.fr_config[0].sw_obj_bb : " + $scope.data.fr_config[0].sw_obj_bb);

        $scope.nvrSupportAlgorithmTypeList = $scope.data.nvr_support_algorithm;
        
        if ($scope.aiboxList != undefined) {
          $scope.aiboxList.length = 0;
        }
        _isSearchedAIBOX = false;
        
        var canvas = document.getElementById("preview");
        $scope.is_activated_dlva = infoModule.activated_license.is_activated_dlva;
        $scope.is_activated_classicva = infoModule.activated_license.is_activated_classicva;

        if ( infoModule.vendor.indexOf("VIDECON") >= 0 ) {
          $scope.is_show_dlva_counter = true;
          $scope.is_show_database_tab = false;
        }else{
          $scope.is_show_dlva_counter = false;
          if ( ( $scope.supportAnalysisType.is_supported_aibox || $scope.supportAnalysisType.is_supported_aicam ) )
            //$scope.is_show_database_tab = true;
	    $scope.is_show_database_tab = false;
          else
            $scope.is_show_database_tab = false;
        }

        // $scope.timeout_interval = false;

        for(var index_ch=0; index_ch<$scope.MaxChannel; index_ch++) {
          var current_type = ANALYTICS_TYPE.NONE;
          var classicva_data = $scope.data[index_ch].classicva;
          var dlva_data = $scope.data.dlva[index_ch];

           classicva_data.act == ACTIVATE ? current_type = ANALYTICS_TYPE.CLASSIC_VA
          :dlva_data.act == ACTIVATE ? current_type = ANALYTICS_TYPE.BUILT_IN
          :current_type = ANALYTICS_TYPE.NONE;

          $scope.dummyData.push({
            current_type: ANALYTICS_TYPE, 
            selectedAIBOX: 0
          });
        
          //camera title init
          $scope.channel[index_ch] = {
            value: index_ch,
            label: 'CH'+(index_ch+1)+' - '+infoModule.getCameraTitle()["name"+index_ch],
            title: infoModule.getCameraTitle()["name"+index_ch]
          };
        }
        
        // //make aibox algorithm option for ng-option
        // _generateAlgorithmOptions($scope.current_ch);
        
        //data -> classicva data, dlva data, AI_BOX data, AI_CAMERA data
        
        //regist SCM callback
        scmModule.unregist("INFY_DEEPLEARNING_OBJECT_NOTIFY");
        scmModule.unregist("IRET_FACTORY_DEFAULT_NOTIFY");
        scmModule.unregist("INFY_SYSTEM_DATA_LOAD_NOTIFY");
        scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
        scmModule.unregist("INFY_AI_FACE_EVENT_NOTIFY");
        scmModule.unregist("INFY_AI_FACE_TRACKINFO_NOTIFY");
        scmModule.unregist("INFY_AI_PLATENO_TRACKINFO_NOTIFY");
        scmModule.unregist("INFY_AIBOX_SETUP_CHANGE_NOTIFY");
        scmModule.regist("INFY_DEEPLEARNING_OBJECT_NOTIFY", _callback_deeplearning_object);
        scmModule.regist("IRET_FACTORY_DEFAULT_NOTIFY", _callback_history_back);
        scmModule.regist("INFY_SYSTEM_DATA_LOAD_NOTIFY", _callback_history_back);
        scmModule.regist("INFY_SWITCH_UX_GPU_MODE", _callback_switch_gpu_mode);
        scmModule.regist("INFY_AI_FACE_EVENT_NOTIFY", _callback_ai_face_event);
        scmModule.regist("INFY_AI_FACE_TRACKINFO_NOTIFY", _callback_ai_face_trackinfo);
        scmModule.regist("INFY_AI_PLATENO_TRACKINFO_NOTIFY", _callback_ai_plateno_trackinfo);
        scmModule.regist("INFY_AIBOX_SETUP_CHANGE_NOTIFY", _callback_aibox_rule_change);
        scmModule.start();
        
        //init dlva canvas
        _regist_canvas_event();
        // _redrawRoiArea(canvas);
        _initCanvas(canvas);
        // _initFrLprCanvas();
        _initScheduleData();
        _initFrRuleData();
        _initLprRuleData();
        _initFrData();
        // _initLprData();
        // $scope.currentItems;
        $scope.months = ['January','February','March','April','May','June','July','August','September','October','November','December'];  
        
        if($scope.current_tabs == TAB.ACTIVATION) {
          _setIpcamSync();
        }
        else if($scope.current_tabs == TAB.PROPERTY) {
          var current_type = $scope.data.activate[$scope.current_ch].type;
          if(current_type == ANALYTICS_TYPE.AI_BOX || current_type == ANALYTICS_TYPE.AI_CAMERA) {
            _syncAiboxAlgorithm();
          }

          if(current_type == ANALYTICS_TYPE.AI_BOX || current_type == ANALYTICS_TYPE.AI_CAMERA || current_type == ANALYTICS_TYPE.CLASSIC_VA) {
            if(!$scope.isCheckedFrLprAlgorithm()){
              //init change flag
              var xml_data = activexWidget.vca_get_player($scope.current_ch);
              activexWidget.vca_set_player($scope.current_ch, xml_data);
            }
          }

        }
        // _isCheckedAlgorithm();

        if(infoModule.getDevBlock()) {
          $scope.dev_block = true;
        }

        $scope.init_done = true;
      };

      // function _isCheckedAlgorithm() {
      //   var data_algorithm = $scope.data.aibox[$scope.current_ch].support_algorithm;
      //   var only_aibox_value = false;
      //   var is_instead_index = 0;

      //   for(var index_algorithm = 0; index_algorithm < data_algorithm.count; index_algorithm++) {
      //     if(data_algorithm[index_algorithm].value == $scope.data.aibox[$scope.current_ch].algorithm) {
      //       only_aibox_value = false;
      //       break;
      //     } else {
      //       only_aibox_value = true;
      //     }
      //     // if($scope.data.aibox[$scope.current_ch].algorithm.indexOf("face") < 0 && 
      //     //     $scope.data.aibox[$scope.current_ch].algorithm.indexOf("lpr") < 0 ) {
      //     //       is_instead_index = index_algorithm;
      //     //     }
      //   }

      //   // if(only_aibox_value) data_algorithm[is_instead_index].text // 트루일 때 이 값을 보여줘야한다 
      //   if(only_aibox_value) $scope.data.aibox[$scope.current_ch].algorithm = 
      // }

      function _save_aibox_data_all(param_aibox_data) {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/cancel_properties_tab";

        var params = {
          aibox: param_aibox_data
        }

        waitModal.show();
        
        for(var ch=0; ch<$scope.MaxChannel; ch++) {
          $scope.data.aibox[ch].algorithm = param_aibox_data[ch].algorithm;
          $scope.orig_data.aibox[ch].algorithm = param_aibox_data[ch].algorithm;
          $scope.data.aibox[ch].owner = param_aibox_data[ch].owner;
          $scope.orig_data.aibox[ch].owner = param_aibox_data[ch].owner;
          $scope.data.aibox[ch].support_algorithm = param_aibox_data[ch].support_algorithm;
        }

        $scope.isAlgorithmChanging = true;

        httpModule.post(url, params)
        .then(function(response) {
          // for(var ch=0; ch<$scope.MaxChannel; ch++) {
          //   $scope.data.aibox[ch].support_algorithm = response.data.data.aibox[ch].support_algorithm;
          // }
          // _generateAlgorithmOptions($scope.current_ch);

          $scope.isAlgorithmChanging = false;
          waitModal.hide();
        }, function(error) {
          // console.log(error);
          $scope.isAlgorithmChanging = false;
          waitModal.hide();
        })
      }

      //ui handler
      $scope.changeAlgorithmHandler = function(param_prev_algorithm){
        var prev_algorithm = param_prev_algorithm;
        var curr_algorithm = $scope.data.aibox[$scope.current_ch].algorithm;
        var support_algorithm = $scope.data.aibox[$scope.current_ch].support_algorithm;
        var current_disable = 0;
        var current_target_aibox_mac = $scope.data.aibox[$scope.current_ch].mac;

        $scope.isAlgorithmChanging = true;

        if($scope.isCheckedFrLprAlgorithm()) {
          activexWidget.hidePlayer();
          $scope.last_deeplearning_object = null;
          $scope.timeout_interval = true;
          if($scope.data.aibox[$scope.current_ch].algorithm.indexOf("face") >= 0 ) {
            _getFrGroupList($scope.current_tabs);
          }
          $scope.isCurrentAlgorithmCategory();
          _initFrLprCanvas();
          _jpegUpdate();
        } else {
          activexWidget.showPlayer(2);
          $scope.timeout_interval = false;
          if (activexWidget.isConnected() == false) {
            activexWidget.init_vca_setup_live($scope.current_ch);
          }
        }
        
        for(var index_algorithm=0; index_algorithm<support_algorithm.count; index_algorithm++) {
          if (support_algorithm[index_algorithm].value == curr_algorithm) {
            current_disable = support_algorithm[index_algorithm].disable;
          }
        }
        
        if(current_disable == 1) {
          callAfterRendering.apply($scope, function(){
            $scope.data.aibox[$scope.current_ch].algorithm = prev_algorithm;
            $scope.isAlgorithmChanging = false;
            aiboxAlgorithmSetting.show($scope.data.aibox,
                                       $scope.data.activate,
                                       current_target_aibox_mac, 
                                       $scope.channel,
                                       ANALYTICS_TYPE,
                                       function(param_backup_aibox_data){ // cancel callback
                                        _save_aibox_data_all(param_backup_aibox_data);
                                       },
                                       function(param_aibox_data){ // ok callback
                                        for(var ch=0; ch<$scope.MaxChannel; ch++) {
                                          $scope.data.aibox[ch].algorithm = param_aibox_data[ch].algorithm;
                                          $scope.orig_data.aibox[ch].algorithm = param_aibox_data[ch].algorithm;
                                          $scope.data.aibox[ch].owner = param_aibox_data[ch].owner;
                                          $scope.orig_data.aibox[ch].owner = param_aibox_data[ch].owner;
                                        }
                                       });
          })
        } else {
          $scope.ownerCheckBeforeSave(
            function(){ // after save callback
              // set aibox algorithm
              var date = new Date();
              var timestamp = date.getTime() + date.getMilliseconds();
              var rand = Math.floor(Math.random() * 10000) + 1;
              var url = "camera/analysis/save_aibox_algorithm";
  
  
              var data_aibox = $scope.data.aibox[$scope.current_ch];
              var algorithm_params = {
                aibox: {
                  channel: $scope.current_ch,
                  addr: data_aibox.addr,
                  mac: data_aibox.mac,
                  algorithm: data_aibox.algorithm
                }
              }
  
              httpModule.post(url, algorithm_params)
                        .then(function(response) {
                          // // console.log(response); //success
                          $scope.orig_data.aibox[$scope.current_ch].algorithm = response.data.data.aibox[$scope.current_ch].algorithm;
                          

                          // for(var ch=0; ch<$scope.MaxChannel; ch++) {
                          //   $scope.data.aibox[ch].owner = response.data.data.aibox[ch].owner;
                          //   $scope.data.aibox[ch].algorithm = response.data.data.aibox[ch].algorithm;
                          //   $scope.data.aibox[ch].algorithm_text = response.data.data.aibox[ch].algorithm_text;
                          //   $scope.data.aibox[ch].algorithm_type = response.data.data.aibox[ch].algorithm_type;
                          // }

                          $scope.data.aibox[$scope.current_ch].owner = response.data.data.aibox[$scope.current_ch].owner;
                          $scope.data.aibox[$scope.current_ch].algorithm = response.data.data.aibox[$scope.current_ch].algorithm;
                          $scope.data.aibox[$scope.current_ch].algorithm_text = languageModule.getString( response.data.data.aibox[$scope.current_ch].algorithm_text ) ;
                          $scope.data.aibox[$scope.current_ch].algorithm_type = response.data.data.aibox[$scope.current_ch].algorithm_type;
                            $scope.data.aibox[$scope.current_ch].support_algorithm = response.data.data.aibox[$scope.current_ch].support_algorithm;
                          _generateAlgorithmOptions($scope.current_ch);
                          _setNVRSuppotableAlgorithm($scope.data.aibox[$scope.current_ch] ,  $scope.data.aibox[$scope.current_ch].owner);
                          $scope.orig_data.aibox[$scope.current_ch] = $scope.data.aibox[$scope.current_ch];
                          
                          
                          
                          aiboxAlgorithmSetting.show($scope.data.aibox,
                                                     $scope.data.activate,
                                                     $scope.data.aibox[$scope.current_ch].mac,
                                                     $scope.channel,
                                                     ANALYTICS_TYPE,
                                                     $scope.nvrSupportAlgorithmTypeList,
                                                     function(param_backup_aibox_data) {
                                                       _save_aibox_data_all(param_backup_aibox_data);
                                                     },
                                                     function(param_aibox_data){ // ok callback
                                                      for(var ch=0; ch<$scope.MaxChannel; ch++) {
                                                        $scope.data.aibox[ch].algorithm = param_aibox_data[ch].algorithm;
                                                        $scope.orig_data.aibox[ch].algorithm = param_aibox_data[ch].algorithm;
                                                        $scope.data.aibox[ch].owner = param_aibox_data[ch].owner;
                                                        $scope.orig_data.aibox[ch].owner = param_aibox_data[ch].owner;

                                                        _setNVRSuppotableAlgorithm($scope.data.aibox[ch] ,  $scope.data.aibox[ch].owner);
                                                      }
                                                     });

                          $scope.isAlgorithmChanging = false;
                        }, function(error) {
                          console.log(error); //error
                          if (error.status == 506) { // WEBRA_HOST_RETURN_DVR_IN_SETUP
                            noticeModal.show("NOTICE",
                                             "NVR setup is being configured by local administrator.!",
                                             "sm",
                                             _closeDialogAndShowActiveX);
                          } else {
                            noticeModal.show("NOTICE",
                                             "Network Error occured.",
                                             "sm", _closeDialogAndShowActiveX);
                          }
                          $scope.data.aibox[$scope.current_ch].algorithm = $scope.orig_data.aibox[$scope.current_ch].algorithm;
                          $scope.isAlgorithmChanging = false;
                        });
            }, function(){ // after cancel callback
              _setNVRSuppotableAlgorithm($scope.orig_data.aibox[$scope.current_ch] ,  $scope.orig_data.aibox.owner)
              $scope.isAlgorithmChanging = false;
            }, function(){ // callback in case of no need to changing the owner.
              // set aibox algorithm
              var date = new Date();
              var timestamp = date.getTime() + date.getMilliseconds();
              var rand = Math.floor(Math.random() * 10000) + 1;
              var url = "camera/analysis/save_aibox_algorithm";
  
  
              var data_aibox = $scope.data.aibox[$scope.current_ch];
              var algorithm_params = {
                aibox: {
                  channel: $scope.current_ch,
                  addr: data_aibox.addr,
                  mac: data_aibox.mac,
                  algorithm: data_aibox.algorithm
                }
              }
  
              httpModule.post(url, algorithm_params)
                        .then(function(response) {
                          // // console.log(response); //success

                          // for(var ch=0; ch<$scope.MaxChannel; ch++) {
                          //   $scope.data.aibox[ch].support_algorithm = response.data.data.aibox[ch].support_algorithm;
                          // }
                          $scope.data.aibox[$scope.current_ch].algorithm = response.data.data.aibox[$scope.current_ch].algorithm;
                          $scope.data.aibox[$scope.current_ch].algorithm_type = response.data.data.aibox[$scope.current_ch].algorithm_type;
                          $scope.data.aibox[$scope.current_ch].algorithm_text = languageModule.getString( response.data.data.aibox[$scope.current_ch].algorithm_text );
                          $scope.data.aibox[$scope.current_ch].owner = response.data.data.aibox[$scope.current_ch].owner;
                          $scope.data.aibox[$scope.current_ch].alive = response.data.data.aibox[$scope.current_ch].alive;
                          $scope.data.aibox[$scope.current_ch].support_algorithm = response.data.data.aibox[$scope.current_ch].support_algorithm;

                          _generateAlgorithmOptions($scope.current_ch);
                          _setNVRSuppotableAlgorithm($scope.data.aibox[$scope.current_ch] ,  $scope.data.aibox[$scope.current_ch].owner);
                          $scope.orig_data.aibox[$scope.current_ch] = $scope.data.aibox[$scope.current_ch];


                          $scope.isAlgorithmChanging = false;
                        }, function(error) {
                          console.log(error); //error
                          if (error.status == 506) { // WEBRA_HOST_RETURN_DVR_IN_SETUP
                            noticeModal.show("NOTICE",
                                             "NVR setup is being configured by local administrator.!",
                                             "sm",
                                             _closeDialogAndShowActiveX);
                          } else {
                            noticeModal.show("NOTICE",
                                             "Network Error occured.",
                                             "sm", _closeDialogAndShowActiveX);
                          }
                          $scope.data.aibox[$scope.current_ch].algorithm = $scope.orig_data.aibox[$scope.current_ch].algorithm;
                          $scope.isAlgorithmChanging = false;
                        });
            }
            , $scope.current_ch); 
        }

      }

      $scope.changeTabEventHandler = function(param_tab){
        var beforeTab = $scope.current_tabs;
        var currentTab = param_tab;

        if (currentTab == beforeTab) {return false;}

        $scope.current_tabs = currentTab;

        if (beforeTab == TAB.ACTIVATION) {
          _beforeSaveActivation(beforeTab, currentTab, true);
        } else if(beforeTab == TAB.PROPERTY) {
          //if AIBOX/AICAMERA
          //  get AI XML
          //  set AI XML to ActiveX
          //if Classic VA
          //  get VCA XML
          //  set VCA XML to ActiveX

          var isLoaded = $scope.data.aibox[$scope.current_ch].algorithm != undefined;

          if(isLoaded && $scope.data.aibox[$scope.current_ch].algorithm.indexOf("face") >= 0) {
            // console.log("changeTabEvent in");
            _beforeSaveFrConfig(beforeTab, currentTab, true);
          } else if(isLoaded && $scope.data.aibox[$scope.current_ch].algorithm.indexOf("lpr") >= 0) {
            _beforeSaveLprConfig(beforeTab, currentTab, true);
          } else {
            _beforeSaveProperty(beforeTab, currentTab, true);
          }

          _setEmbeddedOSDMode();

        } else if(beforeTab == TAB.SCHEDULE) { //beforeTab == TAB.SCHEDULE
          _beforeSaveSchedule(beforeTab, currentTab, true);
        } else if(beforeTab == TAB.FRDATABASE) {
          _beforeSaveFrDatabase(beforeTab, currentTab, true);
        } else { // beforeTab == TAB.LICENSEPLATEDATABASE
          _beforeSaveLprDatabase(beforeTab, currentTab, true);
        }
        
        if(currentTab == TAB.PROPERTY) {
          $scope.changeChannel();
          $rootScope.$broadcast('ai:database_tab:out');
        } else if(currentTab == TAB.FRDATABASE) {
          $scope.changeFrDbChannel();
          $rootScope.$broadcast('ai:database_tab:enter');
          $scope.timeout_interval = false;
        } else if(currentTab == TAB.LPRDATABASE) {
          $scope.changeLprDbChannel();
          $rootScope.$broadcast('ai:database_tab:enter');
          $scope.timeout_interval = false;
        } else {
          $scope.timeout_interval = false;
          $rootScope.$broadcast('ai:database_tab:out');
        }
        // _activeTabs(currentTab);
      }

      $scope.saveXMLData = _saveXMLData;
      function _saveXMLData(param_channel) {
        var data_activate = $scope.data.activate;
        var type = data_activate[param_channel].type;

        var typeIsVA = (type == ANALYTICS_TYPE.CLASSIC_VA);
        var typeIsAI = (type == ANALYTICS_TYPE.AI_BOX
                        || type == ANALYTICS_TYPE.AI_CAMERA);

        var xml_data = null;
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random()*10000) + 1;
        var url_set_xml = "";
        var param_set_xml = null;

        if($scope.isCheckedFrLprAlgorithm()) {
          return;
        }

        if( typeIsVA ) {
          xml_data = activexWidget.vca_get_player(param_channel);
        }

        if( typeIsAI ) {
          if( !$scope.isNonActivexSupportBrowser ){
            xml_data = activexWidget.vca_get_player(param_channel);
          }else{
            xml_data = externalRuleSetter.getSaveData();
          }
        }
        if(typeIsAI) {
          param_set_xml = {
            "ai_config_xml": {
              "channel": param_channel,
              "xml_data": xml_data
            }
          }
          url_set_xml = "camera/analysis/set_ai_config_xml";

          if( $scope.isAICamType( 'RULE_EDITABLE_USE_CAM_ENGINE' ) ){
            httpModule.put("camera/analysis/set_ai_cam_info", {
              "aicam" : { 
                "channel" : param_channel,
                "embeddedOsd" : $scope.camEmbeddedOSD
              }
            })
            .then(function(response){}, function(error){ console.log(error); });
          }
        } else { //typeIsVA
          param_set_xml = {
            "va_config_xml": {
              "channel": param_channel,
              "xml_data": xml_data
            }
          }
          url_set_xml = "camera/analysis/set_va_config_xml";
        }

        httpModule.put(url_set_xml, param_set_xml).then(function(response){
          // console.log(response);
        }, function(error) {
          console.log(error);
        });
      }


      var _update_aibox_data = function(ch , data) {
        var datas = [ $scope.data.aibox[ch], $scope.orig_data.aibox[ch] ];
        
        var keys = Object.keys(data);

        for ( var i in datas ){
          for( var j in keys ){
            datas[i][keys[j]] = data[keys[j]];
          }
        }
      }

      var _setEmbeddedOSDMode = function(cur_ch, prev_ch) {
        var url = "camera/analysis/set_embedded_mode";

        if( (cur_ch == null || cur_ch == undefined) 
        && (prev_ch == null || prev_ch == undefined) ) {
          $scope.set_embedded_ch = false;
        } else {
          if( !$scope.set_embedded_ch ) {
            return;
          }
        }
        
        if(cur_ch == null || cur_ch == undefined) {
          cur_ch = -1;
        }

        if(prev_ch == null || prev_ch == undefined) {
          prev_ch = parseInt(document.getElementById("property_channel").value);
        }

        var param = {
          "embedded_mode": {
            "cur_ch": cur_ch,
            "prev_ch": prev_ch
          }
        };

        httpModule.put(url, param).then(function(response){
          window.removeEventListener("beforeunload", _setEmbeddedOSDMode, false);
          window.addEventListener('beforeunload', _setEmbeddedOSDMode, false);
        }, function(error) {
          // console.log(error);
        });

      };

      $scope.changeChannel = function(param_prev_channel, is_save) {
        var url="";
        var params = {};
        var current_ch = $scope.current_ch;
        var prev_ch = param_prev_channel ? param_prev_channel : 0;
        var data_activate = $scope.data.activate;
        var prev_type = data_activate[prev_ch].type;
        var current_type = data_activate[current_ch].type;
        var currentTab = $scope.current_tabs;
        var isSave = is_save ? is_save : false;
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;

        $scope.current_analysis_type = _getAnalyticsType(current_ch);

        //BUILT-IN CHECK
        if(prev_ch != current_ch) {
          if(prev_type == ANALYTICS_TYPE.BUILT_IN && current_type == ANALYTICS_TYPE.BUILT_IN) {
            _builtin_change(prev_ch, current_ch);
          } else if(prev_type == ANALYTICS_TYPE.BUILT_IN) {
            _builtin_close(prev_ch);
          } else if(current_type == ANALYTICS_TYPE.BUILT_IN) {
            _builtin_open(current_ch);
          }
        } else {
          if(current_type == ANALYTICS_TYPE.BUILT_IN) {
            _builtin_open(current_ch);
          }
        }

        if( $scope.isNonActivexSupportBrowser ){
          externalRuleSetter.clear()
        }

        //activex channel change
        if(current_type == ANALYTICS_TYPE.AI_BOX
          || current_type == ANALYTICS_TYPE.AI_CAMERA
          || current_type == ANALYTICS_TYPE.CLASSIC_VA
          || current_type == ANALYTICS_TYPE.NONE) {
          
          $scope.previousStep();

          // activexWidget.hidePlayer();
          if( $scope.isNonActivexSupportBrowser ){
            $rootScope.$broadcast('player:changeChannel', current_ch );
            _setRuleShowMode();
          }else{
          $rootScope.$broadcast('player:changeChannel', {
            ch : current_ch,
            after : function(){
              setTimeout(
                _setRuleShowMode
              ,1000);
            }});
          }
        } else { //BUILT_IN
          // activexWidget.hidePlayer();
          $scope.last_deeplearning_object = null;
          // _builtin_open(current_ch);
        }

        if(prev_ch != undefined && prev_ch != current_ch && !$scope.isCurrentAnalysisType('NONE', prev_ch ) ) {
          var isChange = false;

          if( !$scope.isNonActivexSupportBrowser ){
            isChange = activexWidget.is_xml_modified(prev_ch)
          }else{
            isChange = externalRuleSetter.isChanged()
          }
          
          if ( isChange) {
            _saveXMLData(prev_ch);
          }
        }

        if (current_type == ANALYTICS_TYPE.AI_BOX 
          || current_type == ANALYTICS_TYPE.AI_CAMERA 
          || current_type == ANALYTICS_TYPE.CLASSIC_VA) {

          if (current_type == ANALYTICS_TYPE.AI_BOX || current_type == ANALYTICS_TYPE.AI_CAMERA) {
            url="camera/analysis/get_ai_config_xml";
            
            params.ruleSetupData = {
              "channel": current_ch
            };

            params.aibox = {
              "channel": current_ch,
              "addr": $scope.data.aibox[$scope.current_ch].addr,
              "mac": $scope.data.aibox[$scope.current_ch].mac
            };

            params.aicam = {
              "channel": current_ch,
              "isSave": isSave
            };

            params.rules = {
              "channel": current_ch
            };

            params.lpr_rule_info = {
              "ch" : current_ch,
              "group_list": {
                "ch" : current_ch
              }
            }

            params.fr_rule_info = {
              "ch" : current_ch
            }

          } else if (current_type == ANALYTICS_TYPE.CLASSIC_VA) {
            url="camera/analysis/get_va_config_xml";
            params.va_config_xml = {
              "channel": current_ch
            };
          }

          // if(currentTab == TAB.PROPERTY) {
          //   _syncAiboxAlgorithm();
          // }

          $scope.isAlgorithmChanging = true;
          httpModule.post(url , params)
                    .then(function(response) {
                      //success
                      var xml_data = "";
                      var activexAIType = 0;
                      var enable_data = $scope.data.enable[current_ch];
                      var enable = 0;
                      var isAI = (current_type == ANALYTICS_TYPE.AI_BOX || current_type == ANALYTICS_TYPE.AI_CAMERA);
                      var isVA = (current_type == ANALYTICS_TYPE.CLASSIC_VA);

                      if(isAI) { // set xml data to ActiveX and update algorithm list if current type is AI CAMERA/AI BOX
                        xml_data = response.data.data.ruleSetupData.ai_config.xml_data;
                        $scope.nvrRuleEngineActivation[ $scope.current_ch ] = response.data.data.ruleSetupData.ai_config.engine_activation;

                        if(current_type == ANALYTICS_TYPE.AI_BOX) {
                          if(response.data.data.aibox.alive == false) {
                            noticeModal.show("NOTICE",
                                            "AI Box connection failed.\nTry SCAN again and reset the connection to the AI Box.\nIf the AI Box does not appear in the list, check the AI Box status.",
                                            "sm",
                                            function(){
                                              //  _activeTabs(TAB.ACTIVATION);
                                            });
                            $scope.isAlgorithmChanging = false;
                            return false;
                          }
                        } else {
                          $scope.isAlgorithmChanging = false;
                        }

                        if( response.data.data.aicam != null ){
                          $scope.nowChAiCamInfo.featureType = response.data.data.aicam.feature_type;
                          $scope.nowChAiCamInfo.hostUrl = response.data.data.aicam.host_url;
                        }
                        
                        if(response.data.data.aibox != null) {
                          _update_aibox_data( $scope.current_ch, response.data.data.aibox );
                          
                          _generateAlgorithmOptions($scope.current_ch);
                          
                          _setNVRSuppotableAlgorithm( $scope.data.aibox[$scope.current_ch] , $scope.data.aibox[$scope.current_ch].owner );
                          $scope.orig_data.aibox[$scope.current_ch].algorithm = $scope.data.aibox[$scope.current_ch].algorithm;
                          $scope.orig_data.aibox[$scope.current_ch].algorithm_type = $scope.data.aibox[$scope.current_ch].algorithm_type;
                          
                          // _setNVRSuppotableAlgorithm($scope.data.aibox[$scope.current_ch]);
                          _aiRuleSetupInit(response.data.data);
                        }
                      } else {
                        xml_data = response.data.data.va_config_xml.va;
                      }
                      
                      isVA ? activexAIType = 0
                      : activexAIType = 1;
                      
                      current_type == ANALYTICS_TYPE.AI_BOX ? enable = (enable_data.ai_box == 1)
                      :current_type == ANALYTICS_TYPE.AI_CAMERA ? enable = (enable_data.ai_camera == 1)
                      :/*current_type == ANALYTICS_TYPE.CLASSIC_VA ?*/ enable = (enable_data.classicva == 1);
                      
                      enable?enable=1:enable=0;
                      if( !$scope.isNonActivexSupportBrowser ){
                        activexWidget.vca_enable(current_ch, enable);
                        activexWidget.vca_set_license(current_ch, enable, activexAIType);
                        activexWidget.vca_set_player(current_ch, xml_data);
                      }

                      if(isAI) {
                        if( $scope.isNonActivexSupportBrowser ){
                          var detectRuleData = response.data.data.ruleSetupData;
                          var aiDeviceRule = response.data.data.rules

                          var nowCounterCountList = angular.copy( detectRuleData.counter );
                          nowCounterCountList["length"] = detectRuleData.limit.counter_limit // Make to Array Like or Array

                          externalRuleSetter.setObjectDetectInfo( current_ch, {
                            recorderDetectSetupBase64EncodedXml : xml_data,
                            aiDeviceRuleData                    : aiDeviceRule,
                            nowCountList                        : nowCounterCountList,
                            setableCounterLimit                 : detectRuleData.limit.counter_limit,
                            setableZoneLimit                    : detectRuleData.limit.zone_limit,
                            setableAreaPointLimit               : detectRuleData.limit.area_point_limit,
                            baseWidth                           : detectRuleData.limit.base_width,
                            baseHeight                          : detectRuleData.limit.base_height,
                            capaMaxWidth                        : detectRuleData.limit.capa_max_width, 
                            capaMaxHeight                       : detectRuleData.limit.capa_max_height 
                          } )

                          externalRuleSetter.setSetterContentSize(
                            detectRuleData.limit.capa_max_width, 
                            detectRuleData.limit.capa_max_height 
                          );

                          
                        }else{
                          for(var index_counter=0; index_counter<16; index_counter++) {
                            activexWidget.set_counter_data(current_ch, index_counter, response.data.data.ruleSetupData.counter[index_counter]);
                          }

                          if( response.data.data.rules != null ){
                            activexWidget.set_aibox_rule_data( $scope.current_ch, response.data.data.rules );
                          }
                        }
                        _setRuleShowMode();

                        _updateEmbeddedOSDData( response.data.data.aicam.embeddedOsd );

                      }
                      
                      _setEmbeddedOSDMode(current_ch, prev_ch);
                      $scope.isAlgorithmChanging = false;
                    }, function(error) {
                      $scope.isAlgorithmChanging = false;
                      //error
                      // $timeout(function(){
                      //   $scope.changeChannel()
                      // }, 1000);
                    });
        } else {
          _setEmbeddedOSDMode(current_ch, prev_ch);
        }
      }


      $scope.cancel = function() {
        // call camera/analysis/cancel_properties_tab api.
        var params = {
          aibox: $scope.orig_data.aibox
        }

        httpModule.post("camera/analysis/cancel_properties_tab", params)
                  .then(function(response){
                    // call init api.
                    $rootScope.$broadcast("initPage");

                    // sync if current tab is properties.
                    if($scope.current_tabs == TAB.PROPERTY && $scope.current_analysis_type == ANALYTICS_TYPE.AI_BOX) {
                      _syncAiboxAlgorithm();
                    }
                  }, function(error){
                    console.log(error);
                  });
      }

      $scope.isAlgorithmButtonShowing = function(){
        if($scope.init_done == false
           || $scope.data.aibox == undefined
           || $scope.data.aibox[$scope.current_ch] == undefined
           || $scope.data.aibox[$scope.current_ch].owner == undefined) {return false;}
        
        var data_aibox = $scope.data.aibox[$scope.current_ch];
        var is_current_analysis_type_aibox = $scope.isCurrentAnalysisType('AI_BOX');
        var am_i_this_aibox_owner = (data_aibox.owner == $scope.data.aibox.nvr_owner);


        return is_current_analysis_type_aibox && (!am_i_this_aibox_owner);
      }

      $scope.clickInitAIBOXHandler = function(){
        confirmModal.show("If you change the setting of the AI Box from recorder, you need to initialize current setting from AI BOX.\nDo you want to continue?",
                          "sm",
                          function() { //OK Callback
                            var data_aibox = $scope.data.aibox[$scope.current_ch],
                                tmp_date = new Date(),
                                timestamp = tmp_date.getTime() + tmp_date.getMilliseconds(),
                                rand = Math.floor(Math.random() * 10000) + 1,
                                url="camera/analysis/init_aibox",
                                tmp_support_options = _convertSupportAlgorithmToOptionArray(data_aibox.support_algorithm);

                            var params = {
                              "aibox": {
                                "addr": data_aibox.addr,
                                "mac": data_aibox.mac,
                                "algorithm": (_isSupportAlgorithm(tmp_support_options, data_aibox.algorithm)
                                              ? data_aibox.algorithm : ""),
                                "channel": $scope.current_ch
                              }
                            }

                            httpModule.post(url+"?"+timestamp+rand, params)
                              .then(function(response){
                                var response_data = response.data.data.aibox;
                                
                                for(var channel=0; channel<$scope.MaxChannel; channel++) {
                                  $scope.data.aibox[channel].owner = response_data[channel].owner;
                                  $scope.data.aibox[channel].algorithm = response_data[channel].algorithm;
                    
                                  if (response_data[channel].support_algorithm != undefined) {
                                    $scope.data.aibox[channel].support_algorithm = response_data[channel].support_algorithm;
                                    
                                  }
                                }
                                _generateAlgorithmOptions($scope.current_ch);

                                aiboxAlgorithmSetting.show($scope.data.aibox,
                                                           $scope.data.activate,
                                                           $scope.data.aibox[$scope.current_ch].mac,
                                                           $scope.channel,
                                                           ANALYTICS_TYPE,
                                                           function(param_backup_aibox_data){ // cancel callback
                                                             _save_aibox_data_all(param_backup_aibox_data);
                                                           },
                                                           function(param_aibox_data){
                                                             for(var ch=0; ch<$scope.MaxChannel; ch++) {
                                                               $scope.data.aibox[ch].algorithm = param_aibox_data[ch].algorithm;
                                                               $scope.orig_data.aibox[ch].algorithm = param_aibox_data[ch].algorithm;
                                                               $scope.data.aibox[ch].owner = param_aibox_data[ch].owner;
                                                               $scope.orig_data.aibox[ch].owner = param_aibox_data[ch].owner;
                                                             }
                                                           });
                              }, function(error){
                                console.log(error);
                              })

                          }, function() { //CANCEL Callback

                          })



      }

      $scope.changeAnalysisType = function(param_channel, param_old_value) {
        var selected_analysis_type = $scope.data.activate[param_channel].type;
        var dlva_data = $scope.data.dlva[param_channel];
        var count_built_in = 0;
        var old_value = isNaN(parseInt(param_old_value)) ? ANALYTICS_TYPE.NONE : parseInt(param_old_value);
        var max_count_built_in = 2;
        var isFisheyeActivate = false;
        // isFisheyeActivate = true; //DUMMY VALUE

        if(selected_analysis_type == 1) {
          if(!infoModule.getAgrPolicy()) $rootScope.$broadcast('setup:check:agr_policy', param_channel);
        }

        if(infoModule.getModelName().indexOf("M4") >= 0 && infoModule.getMaxChannel() <= 8 && infoModule.vendor.indexOf("VIDECON") >= 0) {
          max_count_built_in = 4;
        }

        for(var ch=0; ch<$scope.MaxChannel; ch++) {
          if ($scope.data.activate[ch].type == ANALYTICS_TYPE.BUILT_IN) {count_built_in++;}
          if(isFisheyeActivate == false && $scope.data.activate[ch].fisheye == true) {isFisheyeActivate = true;}
        }

        if(count_built_in > max_count_built_in) {
          callAfterRendering.apply($scope, function(){
            noticeModal.show("NOTICE", sprintf(
              languageModule.getString("The AI detection function supports up to %d cameras only."), max_count_built_in
            ), "sm");

            $scope.data.activate[param_channel].type = old_value;
          });
          return false;
        } else if(isFisheyeActivate && selected_analysis_type == ANALYTICS_TYPE.BUILT_IN) {
          var modal_content = languageModule.getString("You can not use the features such as the AI detection and the Fisheye Dewarping at the same time.\nThe configured Fisheye Dewarping will be automatically relieved in order to activate the feature of the AI detection.\nDo you want to continue?");
          confirmModal.show(modal_content,
                            "sm", //MODAL SIZE
                            function(){ //OK -> Fisheye turn off/DLVA turn on
                              var params = {
                                switch: {}
                              }

                              for(var ch=0; ch<$scope.MaxChannel; ch++) {
                                params.switch[ch] = {
                                  type: $scope.data.activate[ch].type
                                }
                              }

                              var current_status = infoModule.getStatus();

                              if (current_status == infoModule.STATUS_LIVE) {
                                // save current DLVA ACTIVATION and TURN OFF FISHEYE
                                httpModule.post('camera/analysis/switch_dlva', params)
                                          .then(function _success_switch_ai_detection() {
                                            scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
                                            $timeout(function() {
                                              window.location.reload();
                                            }, 3000);
                                          }, function _fail_switch_ai_detection() {
                                            /* DO NOTHING */
                                          });
                              } else {
                                var notice_content = "NVR Archiving is being configured by local administrator.!";
                                current_status == infoModule.STATUS_ARCHIVE ? notice_content = "NVR Archiving is being configured by local administrator.!"
                                                                            : notice_content = "NVR setup is being configured by local administrator.!";

                                callAfterRendering.apply($scope, function(){
                                  $scope.data.activate[param_channel].type = old_value;
                                });

                                noticeModal.show("NOTICE", notice_content, "sm");
                              }

                            },
                            function(){ //CANCEL
                              callAfterRendering.apply($scope, function(){
                                $scope.data.activate[param_channel].type = old_value;
                              });
                            });
        }

        if (selected_analysis_type == ANALYTICS_TYPE.BUILT_IN) {
          dlva_data.act = true;
          if (dlva_data.ipz.act == false && dlva_data.idz.act == false) {
            dlva_data.idz.act = true; //default value;
          }
        } else if (selected_analysis_type == ANALYTICS_TYPE.AI_BOX){
          $scope.changeAIBOXMacAddress(param_channel);
        } else {
          dlva_data.act = false;
          dlva_data.idz.act = false;
          dlva_data.ipz.act = false;
        }

        return true;
      }

      $scope.callbackScheduleTableChanged = function(data) {
        $scope.schedule_data[$scope.current_day] = data;
        _updatePixel();
      }

      $scope.checkDlvaAll = function(event, param_category) {
        // param_category: idz_vehicle, ipz
        var is_checked = event.target.checked;
        var current_ch = $scope.current_ch;
        var item_list = null;

        param_category == 'idz_vehicle' ? item_list = $scope.data.dlva[current_ch].idz.vehicle.item_list
        /*param_category == 'ipz'*/     : item_list = $scope.data.dlva[current_ch].ipz.item_list;

        for(var data in item_list) {
          is_checked == true ? item_list[data] = 1
                             : item_list[data] = 0;
        }
      }

      $scope.callbackDLVAGuide = function(){
        _modal_open('dlva_guide');
      }

      $scope.isActivatedClassicVa = function(){
        var current_ch = $scope.current_ch;
        var current_data = $scope.data[current_ch];
        
        if(current_data == null) return false; //data is not initailized.
        
        var classicva_data = current_data.classicva;

        return classicva_data.act;
      }

      $scope.isCurrentAnalysisType = function(param_type, ch ) {
        var int_type = ANALYTICS_TYPE.NONE;
        var current_ch = ( ch == undefined ) ? $scope.current_ch : ch ;
        var data_activate = $scope.data.activate;

        if(data_activate == null) {return false;}

        if(typeof param_type == "string") {
           param_type == "AI_BOX" ? int_type = ANALYTICS_TYPE.AI_BOX
          :param_type == "AI_CAMERA" ? int_type = ANALYTICS_TYPE.AI_CAMERA
          :param_type == "BUILT_IN" ? int_type = ANALYTICS_TYPE.BUILT_IN
          :param_type == "CLASSIC_VA" ? int_type = ANALYTICS_TYPE.CLASSIC_VA
          :int_type = ANALYTICS_TYPE.NONE;

          return data_activate[current_ch].type == int_type;
        }

        if(typeof param_type == "object" && Array.isArray(param_type) ){
          var tmp_param  = "";
          var ret = false;
          for( var i = 0 ; i < param_type.length; i++ ){
            tmp_param = param_type[i];

            tmp_param == "AI_BOX" ? int_type = ANALYTICS_TYPE.AI_BOX
            :tmp_param == "AI_CAMERA" ? int_type = ANALYTICS_TYPE.AI_CAMERA
            :tmp_param == "BUILT_IN" ? int_type = ANALYTICS_TYPE.BUILT_IN
            :tmp_param == "CLASSIC_VA" ? int_type = ANALYTICS_TYPE.CLASSIC_VA
            :int_type = ANALYTICS_TYPE.NONE;

            ret |= ( data_activate[current_ch].type == int_type );
          }

          return ret;
        }
        
      }

      var _origCamEmbeddedOSDData = {
        displayMode : 0,
        objectColor : 0,
        ruleColor : 0,
        eventColor : 0,
        lineWidth : 0,
        lineTransparency : 1,
        objectType : "person"
      };
      $scope.camEmbeddedOSD = angular.copy( _origCamEmbeddedOSDData );
      
      $scope.EMBEDDED_OSD_OPTIONS = {
        LABEL : {
          DISPLAY_MODE             : languageModule.getString("Display Mode").toUpperCase(),
          OBJECT_COLOR             : languageModule.getString("Object Color").toUpperCase(),
          RULE_COLOR               : languageModule.getString("Rule Color").toUpperCase(),
          EVENT_COLOR              : languageModule.getString("Event Color").toUpperCase(),
          LINE_WIDTH               : languageModule.getString("Line Width").toUpperCase(),
          BOUNDING_BOX_OBJECT_TYPE : languageModule.getString("Bounding Box Object Type").toUpperCase(),
          LINE_TRANSPARENCY        : languageModule.getString("Line Transparency").toUpperCase(),
        },
        DISPLAY_MODE : [
          { value : 0, text : languageModule.getString("OFF") || "OFF" },
          { value : 1, text : languageModule.getString("ON(Always)") || "ON(Always)" },
          { value : 2, text : languageModule.getString("ON(Event)") || "ON(Event)" },
        ],
        COLOR : [
          { value : 0, text : languageModule.getString("BLACK") || "BLACK" },
          { value : 1, text : languageModule.getString("WHITE") || "WHITE" },
          { value : 2, text : languageModule.getString("MAGENTA") || "MAGENTA" },
          { value : 3, text : languageModule.getString("ORANGE") || "ORANGE" },
          { value : 4, text : languageModule.getString("YELLOW") || "YELLOW" },
          { value : 5, text : languageModule.getString("RED") || "RED" },
          { value : 6, text : languageModule.getString("BLUE") || "BLUE" },
          { value : 7, text : languageModule.getString("GREEN") || "GREEN" }
        ],
        LINE_WIDTH : [
          { value : 0, text : "1" },
          { value : 1, text : "2" },
          { value : 2, text : "3" }
        ],
        LINE_TRANSPARENCY : {
          MIN : 1,
          MAX : 100
        }
      }

      function _makeEmbeddedOSDInnerObjectList(){
        $scope.camEmbeddedOSD.innerModel = {
          objectList : [
            { value : false, id : "person", title : languageModule.getString("person") },
            { value : false, id : "car", title : languageModule.getString("car") },
            { value : false, id : "bike", title : languageModule.getString("bike") },
          ]
        }
        
        $scope.camEmbeddedOSD.objectType.replace(/ /g,"").split(",").forEach( function( id ){
          switch( id ){
            case $scope.camEmbeddedOSD.innerModel.objectList[0].id :
              $scope.camEmbeddedOSD.innerModel.objectList[0].value = true;
              break;
            case $scope.camEmbeddedOSD.innerModel.objectList[1].id :
              $scope.camEmbeddedOSD.innerModel.objectList[1].value = true;
              break;
            case $scope.camEmbeddedOSD.innerModel.objectList[2].id :
              $scope.camEmbeddedOSD.innerModel.objectList[2].value = true;
              break;
          }
        })
      }

      $scope.checkEmbeddedOSDTransparencyValue = function(){
        if ( $scope.camEmbeddedOSD.lineTransparency < $scope.EMBEDDED_OSD_OPTIONS.LINE_TRANSPARENCY.MIN ){
          $scope.camEmbeddedOSD.lineTransparency = $scope.EMBEDDED_OSD_OPTIONS.LINE_TRANSPARENCY.MIN;
        }
        if ( $scope.camEmbeddedOSD.lineTransparency > $scope.EMBEDDED_OSD_OPTIONS.LINE_TRANSPARENCY.MAX ){
          $scope.camEmbeddedOSD.lineTransparency = $scope.EMBEDDED_OSD_OPTIONS.LINE_TRANSPARENCY.MAX;
        }
      }

      $scope.makeObjectData = function() {
        var tmp_obj = "";
        
        var innerObjectList = $scope.camEmbeddedOSD.innerModel.objectList;
        for(var i = 0; i < innerObjectList.length; i++) {    
          if( innerObjectList[i].value) {

            if(tmp_obj.length != 0) tmp_obj += ",";
            tmp_obj += innerObjectList[i].id;

          }
        }
  
        $scope.camEmbeddedOSD.objectType = tmp_obj;
      };
  

      $scope.isCamEmbeddedOsdDisabled = function() {
        return $scope.camEmbeddedOSD.displayMode == $scope.EMBEDDED_OSD_OPTIONS.DISPLAY_MODE[0].value
      }

      function _updateEmbeddedOSDData( channelEmbededOSDObject ){
        _origCamEmbeddedOSDData = angular.copy( channelEmbededOSDObject );
        $scope.camEmbeddedOSD = channelEmbededOSDObject;
        _makeEmbeddedOSDInnerObjectList();
        setTimeout(function(){$scope.$broadcast("rangeslider:updateDom", true);}, 500);
      }

      $scope.isAICamType = function( param_type ){
        var int_type = AICAM_TYPE.NONE;
        var type = $scope.nowChAiCamInfo.featureType;

        if(typeof param_type == "string") {

          switch( param_type ){
            case "HAS_AIBOX_MODULE" :
              int_type = AICAM_TYPE.HAS_ABOX_MODULE;
              break;
            case "RULE_EDITABLE_USE_CAM_ENGINE" :
              int_type = AICAM_TYPE.RULE_EDITABLE_USE_CAM_ENGINE;
              break;
            case "RULE_EDITABLE_USE_NVR_ENGINE" :
              int_type = AICAM_TYPE.RULE_EDITABLE_USE_NVR_ENGINE;
              break;
            default :
              int_type = AICAM_TYPE.NONE;
          }

         return type == int_type;
       }

       if(typeof param_type == "object" && Array.isArray(param_type) ){
        var tmp_param  = "";
        var ret = false;
        for( var i = 0 ; i < param_type.length; i++ ){
          tmp_param = param_type[i];

          switch( tmp_param ){
            case "HAS_AIBOX_MODULE" :
              int_type = AICAM_TYPE.HAS_ABOX_MODULE;
              break;
            case "RULE_EDITABLE_USE_CAM_ENGINE" :
              int_type = AICAM_TYPE.RULE_EDITABLE_USE_CAM_ENGINE;
              break;
            case "RULE_EDITABLE_USE_NVR_ENGINE" :
              int_type = AICAM_TYPE.RULE_EDITABLE_USE_NVR_ENGINE;
              break;
            default :
              int_type = AICAM_TYPE.NONE;
          }

          ret |= ( type == int_type );
        }

        return ret;
      }
        
      }
      
      $scope.isAiBoxAlive = function(){
        return $scope.data.aibox && $scope.data.aibox[$scope.current_ch].alive;
      }

      $scope.isCurrentAlgorithmCategory = function() {
        var curr_algo = $scope.data.aibox[$scope.current_ch].algorithm;
        if(curr_algo.indexOf("face") >= 0) {
          $scope.current_algorithm_category = "fr_config";
          $scope.current_algorithm_all_category = "fr_config_all";
        } else if(curr_algo.indexOf("lpr") >= 0) {
          $scope.current_algorithm_category = "lpr_config";
          $scope.current_algorithm_all_category = "lpr_config_all";
        } else {
          $scope.current_algorithm_category = "ai";
        }
      }

      $scope.showWizard = function() {
        activexWidget.vca_wizard();
      }

      $scope.showSubMenu = function() {
        activexWidget.vca_show_submenu();
      };

      $scope.resetVA = function() {
        var params = {
          "reset" : {
            "ch" : $scope.selChannel
          }
        }
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var url = "camera/vcasetup/reset"

        httpModule.put(url + "?" + timestamp + rand, params)
          .then(_resetVcaData, _errorSetVcaData);
      }

      $scope.searchAiBoxList = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var url = "/cgi-bin/webra.fcgi?camera/analysis/search_aibox_list";

        waitModal.show();

        httpModule.get(url + "?" + timestamp + rand)
          .then(_updateAiBoxList, _errorUpdateAiBoxList);
      }

      // owner check handler
      // this handler fetch owner information from Device, and decide save or not.
      // this handler must be called before saving any change about AI BOX setting except Rule data.
      $scope.ownerCheckBeforeSave = function(param_ok_callback, param_cancel_callback, 
                                             param_no_need_changing_owner_callback, param_channel) {
        // fetch owner information.
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var url = "camera/analysis/get_aibox_owner";

        var params = {
          owner: {}
        };

        for(var ch=0; ch<$scope.MaxChannel; ch++) {
          params.owner[ch] = {
            addr: $scope.data.aibox[ch].addr
          }
        }

        return httpModule.post(url + "?" + timestamp + rand, params)
          .then(function(response){
            // compare with owner information(NVR/DVR and AI BOX)
            var data_owner = response.data.data.owner;
            var nvr_owner = data_owner.nvr.owner;
            var aibox_owner = data_owner.aibox; //array
            var isFindDifferentOnwer = false;
            var ownerChangedChannelList = {};
            // var isFindDeadConnection = false;

            for(var ch=0; ch<$scope.MaxChannel; ch++) {
              if ((aibox_owner[ch].owner.length > 0) && (aibox_owner[ch].owner != nvr_owner)) {
                isFindDifferentOnwer = true;
                ownerChangedChannelList[ch] = aibox_owner[ch].owner;
              }
              // if ((aibox_owner[ch].owner.length > 0) && (aibox_owner[ch].alive == false)) {
              //   isFindDeadConnection = true;
              // }
            }

            if(  !_isNVRSupportableAlgorithm() ){
              isFindDifferentOnwer = true; // if aibox set unsupported algorithm then proccessing no owner
            }

            // popup modal for confirmation save (initialize AI BOX and save information)
            if(isFindDifferentOnwer == true/* || isFindDeadConnection == true*/ 
              && ( !param_channel || ownerChangedChannelList[param_channel] || !_isNVRSupportableAlgorithm() )
             ) {
              confirmModal.show("If you change the setting of the AI Box from recorder, you need to initialize current setting from AI BOX.\nDo you want to continue?",
                                "sm",
                                function(){ // OK
                                  // - save > save and bring saved data from NVR/DVR.
                                  if(param_ok_callback != undefined && typeof param_ok_callback == 'function') {
                                    param_ok_callback();
                                  }

                                }, function() { // CANCEL
                                  // - cancel > close modal and restore current data.
                                  if(param_cancel_callback != undefined && typeof param_cancel_callback == 'function') {
                                    param_cancel_callback();
                                  }
                                });
            } else {
              //save
              if(param_no_need_changing_owner_callback != undefined 
                && typeof param_no_need_changing_owner_callback == 'function') {
                param_no_need_changing_owner_callback();
              } else if(param_ok_callback != undefined
                        && typeof param_ok_callback == 'function') {
                param_ok_callback();
              }
            }
                                        
          }, function(error){
            // error occured while fetching owner information.
            noticeModal.show("ERROR", "Error occured while fetching owner information.", "sm");
            
          })

      }

      $scope.isNotConnected = function(param_channel){
        var CONNECTED = 0;

        var array_status = infoModule.getCameraStatus();
        return array_status[param_channel] != CONNECTED;
        // return false;
      }

      $scope.isSearchedAIBOX = function() {
        return _isSearchedAIBOX;
      }

      $scope.isDisabledAIBOX = function(param_channel) {
        var notConnected = false; 
        var searchedAIBOX = false;
        var isExistAIBOXInfo = false;

        if($scope.data.aibox == null) {return false;}

        notConnected = $scope.isNotConnected(param_channel);
        searchedAIBOX = _isSearchedAIBOX;
        $scope.data.aibox[param_channel].mac == "" ? isExistAIBOXInfo=false
                                                   : isExistAIBOXInfo=true;

                                                   
        if(notConnected == true) {
          return true;
        } else if (searchedAIBOX == false && isExistAIBOXInfo == true) {
          return false;
        } else if (searchedAIBOX == true) {
          if ($scope.aiboxList.length < 1) {
            return true;
          }
          return false;
        } else  {
          return true;
        }
      }

      $scope.isChanged = function(){ //customed isChanged. 
        var currentTab = $scope.current_tabs;
        var currentCh = $scope.current_ch;
        var currentType = $scope.data.activate[currentCh].type;
        var isChanged = false;

        if(currentTab == TAB.ACTIVATION) {
          for(var ch=0; ch<$scope.MaxChannel; ch++) {
            if($scope.orig_data == null || $scope.data == null) {return false;}
            if($scope.orig_data.activate == null || $scope.data.activate == null) {return false;}
  
            if($scope.data.activate[ch].type == ANALYTICS_TYPE.AI_BOX
              && ($scope.orig_data.aibox[ch].mac != $scope.data.aibox[ch].mac)) {
              isChanged = true;
            }
            
            if ($scope.orig_data.activate[ch].type != $scope.data.activate[ch].type) {
              isChanged = true;
            }
          }

        } else if(currentTab == TAB.PROPERTY) {
          if(currentType == ANALYTICS_TYPE.BUILT_IN) {
            var curr_dlva_data = $scope.data[$scope.current_ch].dlva;
            var orig_dlva_data = $scope.orig_data[$scope.current_ch].dlva;

            isChanged = !(angular.equals($scope.data.dlva, $scope.orig_data.dlva)) 
                        || !(angular.equals(curr_dlva_data, orig_dlva_data));
            
          } else if(currentType == ANALYTICS_TYPE.CLASSIC_VA) {
            try {
              isChanged = activexWidget.is_xml_modified(currentCh);
            } catch(e) {
              isChanged = false;
            }
          } else if(currentType == ANALYTICS_TYPE.AI_BOX) {
            try{
              if( !$scope.isNonActivexSupportBrowser ){
                isChanged = activexWidget.is_xml_modified(currentCh)
                          || _isChangedAIBOX() || _isChangedFrLprConfig();
              }else{
                isChanged = externalRuleSetter.isChanged()
                          || _isChangedAIBOX() || _isChangedFrLprConfig();
              }
            } catch(e) {
              isChanged = _isChangedAIBOX() || _isChangedFrLprConfig();
            }
          } else if(currentType == ANALYTICS_TYPE.AI_CAMERA) {

            if( $scope.camEmbeddedOSD != null ){
              Object.keys( _origCamEmbeddedOSDData ).forEach( function( key ){
                isChanged = isChanged || ( _origCamEmbeddedOSDData[ key ] != $scope.camEmbeddedOSD[ key ] );
              });
            }

            if( isChanged ){
              console.error();
            }
            
            try{
              if( !$scope.isNonActivexSupportBrowser ){
                isChanged = isChanged || activexWidget.is_xml_modified(currentCh);
              }else{
                isChanged = isChanged || externalRuleSetter.isChanged();
              }
            } catch(e) {
              isChanged = false;
            }
          } else {
            isChanged = false;// NONE
          }

        } else if(currentTab == TAB.SCHEDULE) { // currentTab == TAB.SCHEDULE
          for(var ch=0; ch<$scope.MaxChannel; ch++) {
            if($scope.orig_data == null || $scope.data == null) {return false;}
            if($scope.orig_data.schedule == null || $scope.data.schedule == null) {return false;}
  
            if (isChanged == false){
              if ($scope.orig_data.schedule[ch] != $scope.data.schedule[ch]) {
                isChanged = true;
              }
            } else {
              break; //I have do not interested in what channel is changed.
            }
          }

        }

        return isChanged;
      }

      $scope.getAIBOXMacAddress = function(param_channel){
        var data_aibox = $scope.data.aibox;
        if(data_aibox == null) {return "--";}

        var aiboxMacAddress=data_aibox[param_channel].mac;
        var result="";
        aiboxMacAddress=="" ? result="--"
                            : result=aiboxMacAddress;

        if($scope.aiboxList.length == 0 && _isSearchedAIBOX == true) {
          result="--";
        }

        return result;
      }

      $scope.changeAIBOXMacAddress = function(param_channel) {
        var current_mac = $scope.data.aibox[param_channel].mac;
        var current_ip = 0;

        if(current_mac != "") {
          for(var index=0; index<$scope.aiboxList.length; index++) {
            if ($scope.aiboxList[index].mac == current_mac) {
              current_ip = $scope.aiboxList[index].ip;
            }
          }
  
          $scope.data.aibox[param_channel].addr = current_ip;
          $scope.data.activate[param_channel].type = ANALYTICS_TYPE.AI_BOX;
        } else {
          $scope.data.aibox[param_channel].addr = current_ip;
          $scope.data.activate[param_channel].type = ANALYTICS_TYPE.NONE;
        }
      }

      $scope.isAllChecked = function(category) {
        var result = true;
        if($scope.data[category] == undefined || $scope.data[category] == null) {return false;}
  
        for(var key in $scope.data[category][$scope.current_ch][0].group_act) {
          if($scope.data[category][$scope.current_ch][0].group_act[key] == false) {
            result = false;
            break;
          }
        }
  
        return result;
      }

      $scope.groupAllChangeHandler = function(event, group, category, index) {
        var checked = event.target.checked;
        var return_all = false;
        if(group == "all") {
          for(var key in $scope.data[category][$scope.current_ch][0].group_act) {
            $scope.data[category][$scope.current_ch][0].group_act[key] = checked;
          }
          $scope[category+'_all'] = checked;
        } else {
          if(!checked) {
            $scope[category+'_all'] = checked;
          } else {
            for(var key in $scope.data[category][$scope.current_ch][0].group_act) {
              if(key != index && $scope.data[category][$scope.current_ch][0].group_act[key] == false) {
                return_all = false;
                break;
              } else {
                return_all = true;
              }
            }
            $scope[category+'_all'] = return_all;
          }
        }
      }
            
      $scope.activeFrGroup = function(param_group) {
        var beforeGroup = $scope.current_group;
        var currentGroup = param_group;

        if (currentGroup == beforeGroup) {return false;}
        // if (beforeTab == TAB.ACTIVATION) {
        //   _beforeSaveActivation(beforeTab, currentTab, true);
        // } else if(beforeTab == TAB.PROPERTY) {
        //   //if AIBOX/AICAMERA
        //   //  get AI XML
        //   //  set AI XML to ActiveX
        //   //if Classic VA
        //   //  get VCA XML
        //   //  set VCA XML to ActiveX
        //   _beforeSaveProperty(beforeTab, currentTab, true);
        // } else { //beforeTab == TAB.SCHEDULE
        //   _beforeSaveSchedule(beforeTab, currentTab, true);
        // }
        
        // if(currentTab == TAB.PROPERTY) {
        //   $scope.changeChannel();
        // }

        for(var index=0; index<$scope.activateFrGroup.length; index++) {
          if(index==currentGroup) {
            $scope.activateFrGroup[index]=true;
          }
          else {
            $scope.activateFrGroup[index]=false;
          }
        }

        $scope.current_group = currentGroup;
        // _activeTabs(currentTab);
      }


      $scope.isCheckedFrLprAlgorithm = function() {

        // console.log("checkedfrlpralgorithm");
        if($scope.data.aibox == undefined || $scope.data.aibox == null) {return false;}
        if($scope.data.aibox[$scope.current_ch].algorithm == undefined || $scope.data.aibox[$scope.current_ch].algorithm == null) {return false;}
        var curr_algo = $scope.data.aibox[$scope.current_ch].algorithm;

        if(curr_algo.indexOf("face") >= 0 || curr_algo.indexOf("lpr") >= 0) {
          return true;
        } else {
          return false;
        }
      }

      $scope.renewZone = function(event, index_zone, category) {
        var checked = event.target.checked;
        var paramPointArray = [];
        if(checked) {
          paramPointArray = _makePointArray(category, index_zone);
          // for(var index_npts = 0; index_npts < $scope.data[category][$scope.current_ch][index_zone].npts; index_npts++ ) {
          //   paramPointArray.push({
          //     x: $scope.data[category][$scope.current_ch][index_zone].pt[index_npts].x/$scope.width_ratio,
          //     y: $scope.data[category][$scope.current_ch][index_zone].pt[index_npts].y/$scope.height_ratio
          //   });  
          // }

          areaCanvasModule.renewPointArrayToArea(index_zone, paramPointArray);
        } else {
          areaCanvasModule.renewPointArrayToArea(index_zone, [{x:0, y:0}, {x:0, y:0}, {x:0, y:0}, {x:0, y:0}]);
        }
      }

      
      //inner function
      function _builtin_close(param_channel, aync){
        if ($scope.is_builtin_closed==true) {return false;}
        if ($scope.another_browser_check==true) {$scope.another_browser_check=false; return false;}

        var canvas = document.getElementById("preview");
        _initCanvas(canvas);

        scmModule.unregist("INFY_DEEPLEARNING_EVENT_NOTIFY");
        scmModule.unregist("INFY_DEEPLEARNING_OBJECT_NOTIFY");
        scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
        scmModule.unregist("IRET_FACTORY_DEFAULT_NOTIFY");
        scmModule.unregist("INFY_SYSTEM_DATA_LOAD_NOTIFY");
        scmModule.unregist("INFY_AI_FACE_EVENT_NOTIFY");
        scmModule.unregist("INFY_AI_FACE_TRACKINFO_NOTIFY");
        scmModule.unregist("INFY_AI_PLATENO_TRACKINFO_NOTIFY");

        $scope.is_builtin_close = true;

        var xmlhttp = new XMLHttpRequest();
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var target_channel = parseInt(document.getElementById("property_channel").value);
        
        if(param_channel != undefined) {
          target_channel = param_channel;
        }

        var data = {
          dlva: {
            channel: target_channel,
            activate: $scope.data.dlva[target_channel].act
          }
        };

        if( aync == undefined ){
          aync = false;
        }

        xmlhttp.open("POST", "/cgi-bin/webra.fcgi?camera/ai_detection/close?"+timestamp, aync);//the false is for making the call synchronous
        xmlhttp.setRequestHeader("Content-type", "application/json");
        xmlhttp.send(JSON.stringify(data));
        $rootScope.dlvaLocationChangeHandler();

        if(window.addEventListener == undefined) {
          window.detachEvent('onbeforeunload', _builtin_close);
          window.attachEvent('onbeforeunload', function(){_builtin_close('addEventListener')});
        }
        else {
          window.removeEventListener('beforeunload', _builtin_close);
          window.addEventListener('beforeunload', function(){_builtin_close('addEventListener', infoModule.isBeforeUnloadSendByAsync)});
        }
        $scope.is_closed = false;
      };

      function _builtin_open(param_channel){
        var target_channel = $scope.current_ch;
        if(param_channel != undefined) {
          target_channel = param_channel;
        }

        var params = {
          dlva: {
            targ_channel: target_channel
          }
        };

        $rootScope.dlvaLocationChangeHandler = $rootScope.$on('$locationChangeSuccess', function(event) {
          _builtin_close();
        });
        

        httpModule.post("camera/ai_detection/open", params)
                  .then(function(response) {
          if (response.data.data.dlva.data_ch_stored_in_sess >= 0) {
            noticeModal.show("NOTICE", 
                             "Can't change AI Detection setting because executing on another browser.",
                             "sm", function () {
                                setTimeout(function(){
                                  $scope.another_browser_check = true;
                                  history.back();
                                }, 500)}
                            );
          } else {
            if(window.addEventListener == undefined) {
              window.detachEvent('onbeforeunload', _builtin_close);
              window.attachEvent('onbeforeunload', function(){_builtin_close('addEventListener')});
            }
            else {
              window.removeEventListener('beforeunload', _builtin_close);
              window.addEventListener('beforeunload', function(){_builtin_close('addEventListener')});
            }
            $scope.is_closed = false;
          }
        }, function(error){
          setTimeout(function() {
            _builtin_open();
          }, 500);
        });
          
      }

      function _builtin_change(param_prev_ch, param_next_ch) {
        var prev_ch = parseInt(param_prev_ch);
        var next_ch = parseInt(param_next_ch);
        var canvas = document.getElementById("preview");
        var params = {
          dlva: {
            orig_channel: prev_ch,
            targ_channel: next_ch
          }
        }

        _initCanvas(canvas);

        httpModule.post("camera/ai_detection/change", params)
                  .then(function(response){
                    //do nothing after http call success.
                  }, function(error){
                    setTimeout(function() {
                      _builtin_change(param_prev_ch, param_next_ch);
                    }, 500);
                  })
      }

      function _activateAIBOX(param_channel) {}
      function _activateAICAMERA(param_channel) {}
      function _activateDLVA(param_channel) {
        var dlva_data = $scope.data.dlva[param_channel];

        _deactivateAll(param_channel);
        dlva_data.act = ACTIVATE;
      }

      function _activateClassicVa(param_channel) {
        var classicva_data = $scope.data[param_channel].classicva;

        _deactivateAll(param_channel);
        classicva_data.act = ACTIVATE;
      }

      

      function _deactivateAll(param_channel) {
        var classicva_data = $scope.data[param_channel].classicva;
        var dlva_data = $scope.data.dlva[param_channel];

        classicva_data.act = DEACTIVATE; //deactivate classicva
        dlva_data.act = DEACTIVATE; //deactivate dlva
      }

      function _syncAiboxAlgorithm() {
        var fcgi = "/cgi-bin/webra.fcgi";
        var date = new Date();
        var url="camera/analysis/sync_aibox";
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;

        $scope.is_syncing_algorithm = true;
        httpModule.get(fcgi + "?" + url + "?" + timestamp + rand)
                  .then(function(response) {
                    for(var channel=0; channel<$scope.MaxChannel; channel++) {
                      $scope.data.aibox[channel].algorithm = response.data.data.aibox[channel].algorithm;
                      $scope.data.aibox[channel].owner = response.data.data.aibox[channel].owner;
                    }

                    $scope.is_syncing_algorithm = false;
                  }, function(error) {
                    // console.log(error);
                    // noticeModal.show("notice",
                    //                  "AI BOX is disconnected. Please AI BOX Search again.",
                    //                  "sm",
                    //                  function(){
                    //                    _activeTabs(TAB.ACTIVATION);
                    //                  });

                    $scope.is_syncing_algorithm = false;
                  });
      }

      //Call callback function after init_done is true
      function _callAfterInitializing(param_callback) {
        //inner function
        function _initAndCallFunction(param_callback) {
          if(typeof param_callback != "function") {return false;}
  
          if($scope.init_done == false) {
            $timeout(function(){
              _initAndCallFunction(param_callback);
            }, 100);
          } else {
            param_callback();
            $scope.init_done = true;
            waitModal.hide();
          }
        }

        $scope.init_done = false;
        waitModal.show();
        $rootScope.$broadcast("initPage");
        _initAndCallFunction(param_callback);
      }

      function _initScheduleData() {
        // console.log("_initScheduleData start");
        for(var week = 0 ; week < 7 ; week ++ ) {
          $scope.schedule_data[week] = "";
          for(var ch = 0 ; ch < infoModule.max_channel ; ch ++ ) {
            var data_schedule = $scope.data.schedule[ch];

            for(var i = 0 ; i < 24 ; i ++ ) {
              // $scope.schedule_data[week] += $scope.data[ch].classicva.sched[i + parseInt(week * 24)];
              if(data_schedule[i + parseInt(week * 24)] == undefined) {
                $scope.schedule_data[week] += 0;
              } else {
                $scope.schedule_data[week] += data_schedule[i + parseInt(week * 24)];
              }
            }
            
          }
          // console.log($scope.schedule_data[week]);
        }
        // console.log("_initScheduleData done");

        _changeScheduleDays();
      }

      function _makeFrGroupList() {
        // $scope.frGroupList = new Array(infoModule.max_channel);
        $scope.frGroupList = {};
        for(var ch = 0; ch < infoModule.max_channel; ch ++) {
          // $scope.frGroupList[ch] = $scope.data.fr_config[ch][0].group_filter.split(',');
          $scope.frGroupList[ch] = $scope.data.fr_config[ch][0].group_filter.split(',');
        }
        // console.log($scope.frGroupList);
      }

      function _initFrRuleData() {
        $scope.fr_config_all = $scope.isAllChecked("fr_config");
        _makeFrGroupList();
      }

      function _initLprRuleData() {
        $scope.lpr_config_all = $scope.isAllChecked("lpr_config");
      }

      function _initFrData() {
        $scope.groupList = new Array(8);

        for(var i = 0; i < $scope.groupList.length; i++){
          $scope.groupList[i] = {
            'num' : i,
            'name' : 'GROUP'+(i+1)
          };
        }

        _make_fr_dummy_page();
      }

      var _frRuleGroupRefresh = function(response){
        var aibox = null;
        
        if(response == undefined || response == null) {
          $scope.aiboxPropGroupList.length = 0;

          $scope.aiboxPropGroupList.push('Unassigned');
          $scope.aiboxPropGroupList.push('Unregistered');

        } else {
          aibox = response.aibox;

          $scope.aiboxPropGroupList.length = 0;
          for(var key in aibox.current_ch.group_list) {
            // delete default option : All / Unassigned
            if( !aibox.current_ch.group_list[key].is_default_option ){
              $scope.aiboxPropGroupList.push(aibox.current_ch.group_list[key].name);
            }
          }

          $scope.aiboxPropGroupList.push('Unassigned');
          $scope.aiboxPropGroupList.push('Unregistered');
        }
      }

      $scope.addFrGroupFilter = function(paramGroup) {
        if($scope.frGroupList[$scope.current_ch].indexOf(paramGroup) >= 0) {
          noticeModal.show("NOTICE", "The same filter already exists.", "sm");
        } else {
          $scope.frGroupList[$scope.current_ch].push(paramGroup);
          if($scope.data.fr_config[$scope.current_ch][0].group_filter.length == 0) {
            $scope.data.fr_config[$scope.current_ch][0].group_filter += paramGroup;
          } else {
            $scope.data.fr_config[$scope.current_ch][0].group_filter += ","+paramGroup;
          }
        }
      }  
      
      $scope.delFrGroupFilter = function(paramGroups) {
        var group_str = "";
        for(var i = 0; i < paramGroups.length; i++) {
          $scope.frGroupList[$scope.current_ch].splice($scope.frGroupList[$scope.current_ch].indexOf(paramGroups[i]), 1);
        }

        //renew data.group_filter
        for(var i = 0; i < $scope.frGroupList[$scope.current_ch].length; i++ ) {
          if(i == 0) {
            group_str += $scope.frGroupList[$scope.current_ch][i];
          } else {
            group_str += ",";
            group_str += $scope.frGroupList[$scope.current_ch][i];
          }
        }
        $scope.data.fr_config[$scope.current_ch][0].group_filter = group_str;
      }

      // PROPERTY / DB COMMON TOGGLE OPERATION 
      
      
      var _getFrGroupList = function(currentTab, onSuccess) {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/get_fr_group_list";
        var current_ch = -1;
        var onGetSuccess = null;

        if ( currentTab == TAB.PROPERTY ){
          current_ch = $scope.current_ch;
          onGetSuccess = _frRuleGroupRefresh;
        }
        if ( currentTab == TAB.FRDATABASE ){
          current_ch = $scope.current_fr_db_ch;
          onGetSuccess = _frDBGroupRefresh;
        }

        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr
          }
        }

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          onGetSuccess(response.data.data, onSuccess);
        }, function(error) {
          // console.log(error);
        })
      }

      
      function _getLprGroupList( onSuccess ) {
        var success = function(data) {
          var groupList = data.data.data.lpr_group_list;
          onGetSuccess(groupList, onSuccess);

        };
        var error = function(data) {
          //console.log(data);
        };

        var currentTab = $scope.current_tabs;
        var onGetSuccess = null;
        var currentCh = 0;

        if ( currentTab == TAB.PROPERTY ){
          currentCh = $scope.current_ch;
          onGetSuccess = _lprRuleGroupRefresh;
        }
        if ( currentTab == TAB.LPRDATABASE ){
          currentCh = $scope.current_lpr_db_ch;
          onGetSuccess = _lprDbGroupRefresh;
        }

        var params = {
          "lpr_group_list":{
            ch : currentCh
          }
        };
        var url = "camera/analysis/get_lpr_group_list";
        
        httpModule.put(url, params)
          .then(success, error);
      }

      // PROPERTY OPERATIONS
      function _findInObjectArray( arr, value, attr ){
        for ( var i = 0 ; i < arr.length; i++ ){
          if( arr[i][attr] == value ){
            return arr[i];
          }
        }
      }
      function _aiRuleSetupInit( ruleInfoData ){

        if(!$scope.isCheckedFrLprAlgorithm()) {
          activexWidget.showPlayer(2);
          
          $scope.timeout_interval = false;
          if (activexWidget.isConnected() == false) {
            activexWidget.init_vca_setup_live($scope.current_ch);
          }
        } else {
          activexWidget.hidePlayer();
          $scope.timeout_interval = true;
          if($scope.data.aibox[$scope.current_ch].algorithm.indexOf("face") >= 0 ) {
            _getFrGroupList($scope.current_tabs);
          }
          $scope.isCurrentAlgorithmCategory();
          _initFrLprCanvas();
          _jpegUpdate();
        }

        if ( ruleInfoData.lpr_rule_info != null || ruleInfoData.lpr_rule_info != undefined ){
          var lprRule = $scope.PROPERTY.LPR.ruleInfo;
          var ruleData = ruleInfoData.lpr_rule_info;

          lprRule.selectedGroups = new Array();
          lprRule.modeList = new Array();
          lprRule.zonePoints = new Array();

          lprRule.name = ruleData.name;

          for( var i = 0; i < ruleData.mode_list.size ; i++ ){
            lprRule.modeList.push( {
              value : ruleData.mode_list[i].value,
              name : ruleData.mode_list[i].name
            });
          }
          
          lprRule.mode = _findInObjectArray( lprRule.modeList, ruleData.mode.value, "value" );

          for( var i = 0; i < ruleData.zone.size; i++ ){
            lprRule.zonePoints.push( Point( ruleData.zone[i].x , ruleData.zone[i].y ) );
          }

          _getLprGroupList( function(){
            for( var i = 0; i < ruleData.selected_group_id.size; i++ ){
              lprRule.selectedGroups.push( _findInObjectArray( $scope.PROPERTY.LPR.groupList, ruleData.selected_group_id[i], "id" ) );
            }
          });
        }
      }

      function _lprRuleGroupRefresh( groupList , onSuccess ){
        var tmpArr = new Array(); 

        for( var i = 0; i < groupList.size; i++ ){
          if ( !groupList[i].is_default_option ){
            tmpArr.push(groupList[i]);
          }
        }
        
        $scope.PROPERTY.LPR.groupList = tmpArr;

        if( Array.isArray( onSuccess ) ){
          onSuccess();
        }
      }


      // DB COMMON OPERATIONS

      $scope.isDbSetupPrepared = function(){
        return $scope.aibox_login_check && $scope.aibox_alive;
      }

      $scope.aiboxLoginCheckModal = function(ch) {
        _modal_open("aibox_login_check", {
          ch : ch,
          onSuccessCallback : function(){
            if( $scope.current_tabs == TAB.LPRDATABASE ){
              $rootScope.$broadcast('aibox_login_check:success');
              _initLprData();
            }

            if( $scope.current_tabs == TAB.FRDATABASE ){
              $rootScope.$broadcast('aibox_login_check:success');
              _getFrData();
              _getFrGroupList($scope.current_tabs , _getFrData );
            }
          }
        });
      }

      var _dbChannelChange = function(ch, _stateSuccessCallback, _stateFailCallback){
        var params = {};
        var url = "camera/analysis/get_aibox_info";

        params.aibox = {ch : ch};

        httpModule.put(url, params)
        .then(function(response) {
          var aibox = response.data.data.aibox;
          // alive check
          $scope.aibox_alive = aibox.alive;
          // auth check
          $scope.aibox_login_check = aibox.aibox_login_check;
          
          if(aibox.alive) {
            //get group list 
            if($scope.aibox_login_check) {
              if( typeof _stateSuccessCallback == "function" ){
                _stateSuccessCallback({
                  ip : aibox.ip_addr
                });
              }
            }
            
          } else {
            if( typeof _stateFailCallback == "function" ){
              _stateFailCallback();
            }
          }
        }, function(error) {
          console.log(error); // 
        })

      }

      // DB COMMON OPERATIONS END

      // FR DB OPERATIONS
      
      //toggle function
      var _deleteFrData = null;

      var _deleteFrFace = function( faceInfo ) {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/fr_face_delete";
        var current_ch = $scope.current_fr_db_ch;

        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr,
            "face_id": faceInfo.id
          }
        }

        waitModal.show();

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          var date = new Date();
          var timestamp = date.getTime() + date.getMilliseconds();
          var rand = Math.floor(Math.random() *10000) +1;
          var url = "camera/analysis/get_fr_face_list";
          var current_ch = $scope.current_fr_db_ch;

          var params = {
            "aibox": {
              "ch": current_ch,
              "addr": $scope.data.aibox[current_ch].addr
            }
          }

          httpModule.post(url+"?"+timestamp+rand, params)
          .then(function(response) {
            if(response.data.data == undefined || response.data.data == null) {return false;}
            noticeModal.show("NOTICE", sprintf(
              languageModule.getString("The registered face information has been deleted.\n(Number of registered faces: %d)"), response.data.data.aibox.face_list.aibox_face_cnt
            ), "sm", function() {
              _getFrData();
            });
          }, function(error) {
            // console.log(error);
          })

        }, function(error) {
          // console.log(error);
          noticeModal.show("NOTICE", "Failed to delete face information.", "sm");
        })
      }


      var _deleteFrDataToPaging = function( faceInfo ){
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/fr_face_delete";
        var current_ch = $scope.current_fr_db_ch;

        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr,
            "face_id": faceInfo.id
          }
        }

        waitModal.show();

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {

          noticeModal.show("NOTICE", "Delete Success", "sm",
          function(){
            _getFrData();
          });
          
        }, function(error) {

          noticeModal.show("NOTICE", "Failed to delete face information.", "sm");

        });
      }
      //toggle function
      var _getFrData = null;

      function _get_default_fr_search_option(){
        return {  
          page_option : {
            page_index : $scope.current_fr_page_num - 1,
            page_size : $scope.fr_page_per_size
          },
          search_option : {
            memo : $scope.fr_memo ? $scope.fr_memo : "",
            name : $scope.fr_search_name ? $scope.fr_search_name : "",
          }
        }
      }

      function _get_dummy_faceinfo(){
        return {
          id:             "",
          name:           "",
          memo:           "",
          expired_date :  0,
          disabled : true,
          class : "blank"
        }
      }

      var _getFrFaceListToPaging = function(paramObj){
        var success = function(data) {
          $scope.currentFaceList = new Array();
          var fr_data = data.data.data.fr_data;

          for(var i = 0; i < fr_data.size; i++) {
            
            var faceData = {
              id: fr_data[i].id,
              name: fr_data[i].name,
              image_url: fr_data[i].image_url,
              memo: fr_data[i].memo,
              expired_date : fr_data[i].expired_date
            };

            faceData.group_list = new Array();
            for( var j=0; j < fr_data[i].groups.size; j++ ){
              faceData.group_list.push({
                id : fr_data[i].groups[j].id,
                name : fr_data[i].groups[j].name,
                face_count : fr_data[i].groups[j].face_count
              });
            }
            $scope.currentFaceList.push(faceData);

          }

          // dummy
          for( ; i < $scope.fr_page_per_size; i++ ){
            $scope.currentFaceList.push(_get_dummy_faceinfo());
          }

          $scope.fr_max_page = fr_data.max_page_num;

          waitModal.hide();
          _getFaceImage();

          if( typeof paramObj.after_load == "function" ){
            after_load();
          }
        };

        var error = function(data) {
          waitModal.hide();
        };

        if( paramObj == null ){
          paramObj = {
            group_id : $scope.frDbSelectedGroupId ? $scope.frDbSelectedGroupId : 0, 
            option : _get_default_fr_search_option(), 
            after_load : null
          }
        }else{
          if( paramObj.group_id == null ){
            paramObj.group_id = $scope.frDbSelectedGroupId ? $scope.frDbSelectedGroupId : 0;
          }
  
          if( paramObj.option == null ){
            paramObj.option = _get_default_fr_search_option();
          }
        }

        var params = {
          "fr_data" : {
            "ch" : $scope.current_fr_db_ch,
            "group_id" : paramObj.group_id,
            "page_option" : {
              "page_index" : $scope.current_lpr_page_num
            }
          }
        };

        //search param
        if( paramObj.option ){
          if( paramObj.option.page_option ){
            params.fr_data.page_option = paramObj.option.page_option;
          }

          if( paramObj.option.search_option ){
            params.fr_data.search_option = paramObj.option.search_option;
          }
        }

        waitModal.show();
        var url = "camera/analysis/get_fr_face_list_page";
        
        httpModule.put(url, params)
          .then(success, error);
      }

      var _getFrFaceList = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/get_fr_face_list";
        var current_ch = $scope.current_fr_db_ch;

        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr
          }
        }

        waitModal.show();

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          var fr_data = response.data.data.aibox.face_list;
          
          if(fr_data.face_cnt <= 0) {
            waitModal.hide();
            return false;
          }

          $scope.aiboxFaceInfo.length = 0;
          $scope.aiboxFaceInfo.face_cnt = fr_data.face_cnt;

          //make whole original data model
          for(var i = 0; i < fr_data.face_cnt; i++ ) {
            var faceData = {
              id: fr_data[i].id,
              name: fr_data[i].name,
              memo: fr_data[i].memo,
              image_url: fr_data[i].image_url
            };

            faceData.group_list = new Array();

            for( var j=0; j < fr_data[i].group_cnt; j++ ){
              faceData.group_list.push({
                id : fr_data[i].group_list[j].id,
                name : fr_data[i].group_list[j].name,
                face_count : fr_data[i].group_list[j].face_count
              });
            }

            $scope.aiboxFaceInfo.push(faceData);
          }

          _makeFilteredFrData();

        }, function(error) {
          // console.log(error);
          waitModal.hide();
          noticeModal.show("NOTICE", sprintf(
            languageModule.getString("Failed to get a list of face photos.\nCheck the status of the AI Box and camera or check the number of registered photos.\nPossible to link face photos up to %d."), 1000
          ), "sm", function() {
            $scope.filteredFrInfo.length = 0;
          });
        })
      }
      //toggle function
      var _frDbChangeGroup = null;
      //toggle function
      var _frDataInsert = null;

      var _addFrFace = function(){
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/get_fr_face_list";
        var current_ch = $scope.current_fr_db_ch;

        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr
          }
        }

        waitModal.show();

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          waitModal.hide();
          if(response.data.data == undefined || response.data.data == null) {return false;}
          noticeModal.show("NOTICE", sprintf(
            languageModule.getString("Possible to link face information up to %d.\n(Number of registered faces: %d)"), 1000, response.data.data.aibox.face_list.aibox_face_cnt
          ), "sm", function() {
            _modal_open("add_faces", {
              ch : $scope.current_fr_db_ch,
              groupList : $scope.aiboxFrDbGroupList
            });
          });
        }, function(error) {
          waitModal.hide();
          _modal_open("add_faces");
          // console.log(error);
        })
      }

      var _addFrFaceToPaging = function(){
        _modal_open("update_faces", {
          ch : $scope.current_fr_db_ch,
          groupList : $scope.aiboxFrDbGroupList
        });
      }

      
      //toggle function
      var _frDataModify = null;

      var _editFrFace = function( faceInfo ){
        _modal_open("edit_faces", {
          ch : $scope.current_fr_db_ch,
          groupList : $scope.aiboxFrDbGroupList,
          faceInfo : faceInfo
        })
      };

      var _editFrFaceToPaging = function( faceInfo ){
        _modal_open("update_faces", {
          ch : $scope.current_fr_db_ch,
          groupList : $scope.aiboxFrDbGroupList,
          faceInfo : faceInfo
        });
      }

      //toggle function
      var _frPageMove = null;

      var _setFrPage = function(){
        $scope.currentFaceList = _filtered_pages[ $scope.current_fr_page_num - 1 ];
        _getFaceImage();
      } 

      //toggle function
      var _frSearch = null;
      var _frChangeGroup = null;

      var _frFilteringToPaging = function(){
        $scope.current_fr_page_num = 1; 
        _getFrData();
      }

      var _frFilteringToFiltering  = function(){
        $scope.current_fr_page_num = 1;
        _makeFilteredFrData();
      }


      $scope.changeFrDbChannel = function(){
      
        var currentTab = $scope.current_tabs;

        $scope.current_fr_db_analysis_type = _getAnalyticsType($scope.current_fr_db_ch);
        _clear_fr_data();

        //toggle function set
        if( $scope.isCurrentAnalysisType('AI_CAMERA') ){
          _getFrData = _getFrFaceList;
          _frPageMove = _setFrPage;
          _deleteFrData = _deleteFrFace;
          _frDataInsert = _addFrFace;
          _frDataModify = _editFrFace;
          _frSearch = _frFilteringToFiltering;
          _frChangeGroup =  _frFilteringToFiltering;
        }

        if( $scope.isCurrentAnalysisType('AI_BOX') ){
          _getFrData = _getFrFaceListToPaging;
          _frPageMove = _getFrData;
          _deleteFrData = _deleteFrDataToPaging;
          _frDataInsert = _addFrFaceToPaging;
          _frDataModify = _editFrFaceToPaging;
          _frSearch = _frFilteringToPaging;
          _frChangeGroup =  _frFilteringToPaging;
        }

        _dbChannelChange(
          $scope.current_fr_db_ch, 
          // state success
          function(){
            _getFrGroupList(currentTab , _getFrData);
          },
          // state fail
          function(){
            $scope.aibox_login_check = true;
          }
        );
      }

      var _dummy_fr_page = null;
      function _make_fr_dummy_page(){
        _dummy_fr_page = new Array();
        for ( var i = 0; i < $scope.fr_page_per_size; i++ ){
          _dummy_fr_page.push( _get_dummy_faceinfo() );
        }
      }

      function _clear_fr_data() {
        $scope.current_fr_page_num = 1;
        $scope.filteredFrInfo = [];
        $scope.aiboxFrDbGroupList = [];
        $scope.currentFaceList = _dummy_fr_page;
      }



      $scope.changeFrDbGroup = function(paramGroup) {
        $scope.frDbSelectedGroupId = paramGroup.id;
        _frChangeGroup();
      }

      $scope.frDbSearch = function() {
        _frSearch();
      }

      var FR_GROUP_ALL = -1;
      var FR_GROUP_UNASSIGNED = 0;

      var _frDBGroupRefresh = function(response, onSuccess){
        var groupList = response.aibox.current_ch.group_list;

        $scope.aiboxFrDbGroupList = new Array();

        for(var i = 0; i < groupList.size; i++) {
          $scope.aiboxFrDbGroupList.push(
            groupList[i]
          );
        }

        if( !$scope.frDbSelectedGroupId ){
          $scope.frDbSelectedGroupId = $scope.aiboxFrDbGroupList[0].id;
        }

        // Fixed start / end item name translate
        $scope.aiboxFrDbGroupList[0].name = languageModule.getString($scope.aiboxFrDbGroupList[0].name);
        $scope.aiboxFrDbGroupList[groupList.size - 1].name = languageModule.getString($scope.aiboxFrDbGroupList[groupList.size - 1].name);


        $rootScope.$broadcast("analysis.fr.refresh_group", $scope.aiboxFrDbGroupList);
        
        if( typeof onSuccess == "function" ){
          onSuccess();
        }
        
      }

      var _getFaceImage = function(){
        waitModal.show();

        _getCurrentPageImage(0);
      }
      
      var _getCurrentPageImage = function( index ) {

        index = ( index == null || index == undefined ) ? 0 : index ;

        var faceInfo = $scope.currentFaceList[ index ];

        if( faceInfo == null || faceInfo.disabled ){
          setTimeout(function(){
            waitModal.hide();
          }, 200);

          return;
        }

        // Aleady downloaded image skip
        if( faceInfo.faceImage ){
          _getCurrentPageImage( index + 1 );
          return;
        }

        var url = "camera/analysis/get_fr_face_image";
        var current_ch = $scope.current_fr_db_ch;
        var addr = $scope.data.aibox[current_ch].addr;
        
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": addr,
            "id": faceInfo.id
          }
        }

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          var faceImage = response.data.data.aibox.face_image;
          faceInfo.faceImage = "data:image/jpeg;base64,"+faceImage;

          _getCurrentPageImage( index + 1 );

        }, function(error) {

          waitModal.hide();
          noticeModal.show("NOTICE", sprintf(
            languageModule.getString("Failed to get a list of face photos.\nCheck the status of the AI Box and camera or check the number of registered photos.\nPossible to link face photos up to %d."), 1000
          ), "sm", function() {
            $scope.filteredFrInfo.length = 0;
          });

        })
      }

      var _makeFilteredFrData = function() {

        $scope.filteredFrInfo = new Array();

        var _isInGroup = function( faceData ){
          var groupId = parseInt($scope.frDbSelectedGroupId);

          if( groupId == FR_GROUP_ALL ){
            return true;
          }

          
          if( groupId == FR_GROUP_UNASSIGNED ){
            if ( faceData.id > 0 && faceData.group_list.length == 0 )
              return true;
          }
          
          for( var i = 0 ; i < faceData.group_list.length; i++ ){
            if( parseInt(faceData.group_list[i].id) == groupId ){
              return true;
            }
          }

        }

        var _isInText = function( faceData ){
          if ( $scope.fr_search_name == "" ){
            return true;
          }
          if( faceData.name != null ){
            return faceData.name.indexOf( $scope.fr_search_name ) >= 0;
          }
        }

        for(var i = 0; i < $scope.aiboxFaceInfo.length ; i++) {
          if ( _isInGroup( $scope.aiboxFaceInfo[i] ) && _isInText( $scope.aiboxFaceInfo[i] ) ){
            $scope.filteredFrInfo.push($scope.aiboxFaceInfo[i]);
          }
        }

        _make_fr_pages();
        _setFrPage();

      }

      var _filtered_pages = new Array();
      var _make_fr_pages = function(){
        // make pages
        _filtered_pages = new Array();
        $scope.fr_max_page = Math.ceil( $scope.filteredFrInfo.length / $scope.fr_page_per_size );

        if( $scope.fr_max_page == 0 ) $scope.fr_max_page = 1;

        for( var page_index = 0 ; page_index < $scope.fr_max_page; page_index++ ){
          var page = new Array();

          for( var i = 0 ; i < $scope.fr_page_per_size; i++ ){

            var item_index = i + ( page_index * $scope.fr_page_per_size );

            if( item_index < $scope.filteredFrInfo.length ){
              page.push( $scope.filteredFrInfo[item_index] );
            }else{
              page.push( _get_dummy_faceinfo() );
            }
          }

          _filtered_pages.push( page );
        }
      }
      
      $scope.addFaces = function() {
        _frDataInsert();
      }

      $scope.editFaceData = function( faceInfo ){
        _frDataModify( faceInfo );
      }

      $scope.deleteFaceData = function( faceInfo ){
        _deleteFrData( faceInfo );
      }

      $scope.multipleUploadFrData = function() {
        _modal_open("multiple_upload_frdata");
      }

      $scope.frDbPreviousBtn = function() {
        if($scope.current_fr_page_num > 1) {
          $scope.current_fr_page_num--;
          _frPageMove();
        }
      }
      
      $scope.frDbNextBtn = function() {
        if( $scope.current_fr_page_num < $scope.fr_max_page ){
          $scope.current_fr_page_num++;
          _frPageMove();
        }
      }

      $scope.$on("analysis.fr.update", function(){
        _getFrData();
      });

      $scope.$on("analysis.fr.add_group", function(  ){
        _getFrGroupList( $scope.current_tabs );
      });

      // FR DB OPERATIONS END
      
      // LPR DB OPERATIONS 
      
      function _get_dummy_lpinfo(){
        return {
          id:             "-",
          lp_text:        "-",
          phone:          "-",
          owner:          "-",
          memo:           "-",
          expired_date :  0,
          disabled : true
        }
      }
      function _clear_lpr_data(){
        $scope.current_lpr_page_num = 1;

        $scope.lprInfo = [];
        for( var i=0 ; i < $scope.lpr_page_per_size; i++ ){
          $scope.lprInfo.push(_get_dummy_lpinfo());
        }

        $scope.aiboxLprDbGroupList = [];
      }

      
      $scope.changeLprDbChannel = function(){

        $scope.current_lpr_db_analysis_type = _getAnalyticsType($scope.current_lpr_db_ch);

        //before change channel
        _clear_lpr_data();

        _dbChannelChange(
          $scope.current_lpr_db_ch, 
          // state success
          function(){
            _initLprData();
          },
          // state fail
          function(){
            
          }
        );
      }

      function _get_default_lpr_search_option(){
        return {  
          page_option : {
            page_index : $scope.current_lpr_page_num - 1,
            page_size : $scope.lpr_page_per_size
          },
          search_option : {
            memo : $scope.lpr_memo ? $scope.lpr_memo : "",
            owner : $scope.lpr_owner ? $scope.lpr_owner : "",
            phone : $scope.lpr_phone ? $scope.lpr_phone : "",
            plate_number : $scope.lpr_plate_number ? $scope.lpr_plate_number : "",
          }
        }
      }

      function _initLprData() {
        // get lpr group list
        $scope.current_lpr_page_num = 1;
        _getLprGroupList();
      }

      function _lprDbGroupRefresh( groupList ){
        var isContain = false;
        $scope.aiboxLprDbGroupList = new Array();

        for( var i = 0; i < groupList.size ; i++ ){
          $scope.aiboxLprDbGroupList.push( groupList[i] );
         
         if( $scope.lprDbSelectedGroupId == groupList[i].id ){
           isContain = true;
         }
        }

        // Fixed start / end item name translate
        $scope.aiboxLprDbGroupList[0].name = languageModule.getString($scope.aiboxLprDbGroupList[0].name);
        $scope.aiboxLprDbGroupList[groupList.size - 1].name = languageModule.getString($scope.aiboxLprDbGroupList[groupList.size - 1].name);

        if( !isContain ){
          $scope.lprDbSelectedGroupId = groupList[0].id;
        }

        $rootScope.$broadcast("analysis.lpr.refresh_group", $scope.aiboxLprDbGroupList);

        _getLprData( );

      }

      function _getLprData(paramObj) {
        var success = function(data) {
          
          $scope.lprInfo = new Array();
          var lpr_data = data.data.data.lpr_data;

          for(var i = 0; i < lpr_data.size; i++) {
            var lpData = {
              id: lpr_data[i].id,
              lp_text: lpr_data[i].lp_text,
              phone: lpr_data[i].phone,
              owner: lpr_data[i].owner,
              memo: lpr_data[i].memo,
              expired_date : lpr_data[i].expired_date
            };

            lpData.groups = new Array();
            for( var j=0; j < lpr_data[i].groups.size; j++ ){
              lpData.groups.push({
                id : lpr_data[i].groups[j].id,
                name : lpr_data[i].groups[j].name,
                memo : lpr_data[i].groups[j].memo
              });
            }

            $scope.lprInfo.push(lpData);
          }

          // dummy
          for( ; i < $scope.lpr_page_per_size; i++ ){
            $scope.lprInfo.push(_get_dummy_lpinfo());
          }

          $scope.lpr_max_page = lpr_data.max_page_num;

          waitModal.hide();
          if( typeof paramObj.after_load == "function" ){
            after_load();
          }
        };
        var error = function(data) {
          waitModal.hide();
        };

        if( paramObj == null ){
          paramObj = {
            group_id : $scope.lprDbSelectedGroupId, 
            option : _get_default_lpr_search_option(), 
            after_load : null
          }
        }else{
          if( paramObj.group_id == null ){
            paramObj.group_id = $scope.lprDbSelectedGroupId;
          }
  
          if( paramObj.option == null ){
            paramObj.option = _get_default_lpr_search_option();
          }
        }

        var params = {
          "lpr_data" : {
            "ch" : $scope.current_lpr_db_ch,
            "group_id" : paramObj.group_id,
            "page_option" : {
              "page_index" : $scope.current_lpr_page_num
            }
          }
        };

        //search param
        if( paramObj.option ){
          if( paramObj.option.page_option ){
            params.lpr_data.page_option = paramObj.option.page_option;
          }

          if( paramObj.option.search_option ){
            params.lpr_data.search_option = paramObj.option.search_option;
          }
        }

        waitModal.show();
        var url = "camera/analysis/get_lpr_data";
        
        httpModule.put(url, params)
          .then(success, error);
      }
      
      $scope.$on("analysis.lpr.bulk_upload", function(){
        _initLprData();
      });

      $scope.$on("analysis.lpr.add_lpr_data", function(){
        $scope.current_lpr_page_num = 1;
        _getLprData();
      });

      $scope.$on("analysis.lpr.edit_lpr_data", function(){
        _getLprData();
      });

      $scope.$on("analysis.lpr.add_group", function(){
        _getLprGroupList();
      });
      
      $scope.changeLprDbGroup = function(paramGroup) {
        $scope.lprDbSelectedGroupId = paramGroup.id;
        $scope.current_lpr_page_num = 1;
        
        waitModal.show();

        _getLprData( );
      }

      
      
      $scope.addLprDataModal = function() {
        _modal_open("update_lpr_data",{
          ch : $scope.current_lpr_db_ch,
          group_list : $scope.aiboxLprDbGroupList
        });
      }

      
      $scope.editLprDataModal = function(lprInfo) {
        _modal_open("update_lpr_data", {
          ch : $scope.current_lpr_db_ch,
          group_list : $scope.aiboxLprDbGroupList,
          lprInfo : lprInfo
        });
      }

      $scope.delLprData = function(lprInfo) {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/delete_lpr_data";

        var params = {
          "lpr_data": {
            "ch" : $scope.current_lpr_db_ch,
            "id": lprInfo.id
          }
        }

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          _getLprData();
        }, function(error) {
          // console.log(error);
        })
      }

      $scope.lprDbSearch = function() {
        $scope.current_lpr_page_num = 1;

        _getLprData();
      }

      $scope.lprBulkUpload = function(){
        _modal_open('multiple_upload_lprdata', {
          ch : $scope.current_lpr_db_ch
        });
      }

      var _lprDeleteAll = function(){
        var url = "camera/analysis/lpr_delete_all";
        var params = {
          lpr_data : {
            ch : $scope.current_lpr_db_ch
          }
        }
        httpModule.put(url, params)
          .then(
            function(response){
              //on success
              waitModal.hide();
              $scope.current_lpr_page_num = 1;
              _initLprData();
            },
            function(error){
              //on fail
              waitModal.hide();
              noticeModal.show("ERROR", "Fail to delete all LPR data", "sm");
            }
          );
      }
      $scope.lprDeleteAll = function(){

        noticeModal.show("NOTICE", 
                        "All group and license plate data in the AI box will be deleted.\nDo you want to continue?",
                        "sm", 
                        function () {
                          waitModal.show();
                          _lprDeleteAll();
                        }
                      );
      }

      $scope.lprDbPreviousBtn = function() {
        if($scope.current_lpr_page_num > 1) {
          $scope.current_lpr_page_num--;
          _getLprData( );
        }
      }
      
      $scope.lprDbNextBtn = function() {
        if( $scope.current_lpr_page_num < $scope.lpr_max_page ){
          $scope.current_lpr_page_num++;
          _getLprData( );
        }
      }
      // LPR DB OPERATIONS END


      function _makePointArray(category, index_zone) {
        var splitedPt = [];
        var paramPointArray = [];

        splitedPt = $scope.data[category][$scope.current_ch][index_zone].pt.split(" ");
        console.log(splitedPt);

        for(var i = 0; i < $scope.data[category][$scope.current_ch][index_zone].npts; i++ ) {
          paramPointArray.push({
            x: splitedPt[i*2]/$scope.width_ratio,
            y: splitedPt[i*2+1]/$scope.height_ratio
          });  
        }

        return paramPointArray;
      }

      function _jpegUpdate() {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var params = {};
        var url = "jpeg/uri";
        var current_ch = $scope.current_ch;
        var params = {
          "ch": {
            "ch": current_ch,
            "openmode": infoModule.getDeviceCapability().openmode.status
          }
        }

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          var filepath = response.data.data.ch.filepath;
          areaCanvasModule.setImageURL(filepath);
          // console.log(filepath);
          if($scope.timeout_interval) {
            setTimeout(_jpegUpdate, 1000);
          }
        }, function(error) {
          // console.log(error);
        });
      }

      function _isExistMacInOptions(param_mac) {
        var is_exist = false;

        for(var index=0; index<$scope.aiboxList.length; index++) {
          if($scope.aiboxList[index].mac == param_mac) {
            is_exist = true;
          }
        }

        return is_exist;
      }

      function _updateAiBoxList(response) {
        var index=0, index_ch=0;;
        var searched=response.data.data.aibox.searched;
        var connection=response.data.data.aibox.connection;

        $scope.aiboxList.length = 0;

        // $scope.aiboxList.push({
        //   label: "AI BOX SELECT", 
        //   mac: "",
        //   ip: 0
        // });

        for(index=0; index<searched.count; index++) {
          $scope.aiboxList.push({
            label: searched[index].mac,
            mac: searched[index].mac,
            ip: searched[index].connection_ip
          });
        }

        for(index_ch=0; index_ch<$scope.MaxChannel; index_ch++) {
          if(connection[index_ch].mac == "00:00:00:00:00:00") {
            if($scope.aiboxList.length == 0) {

            } else {
              $scope.data.aibox[index_ch].mac = searched[0].mac;
              $scope.data.aibox[index_ch].addr = searched[0].aibox_ip;
              $scope.data.aibox[index_ch].algorithm = searched[0].algorithm;
            }
          } else {
            $scope.data.aibox[index_ch].mac = connection[index_ch].mac;
            $scope.data.aibox[index_ch].addr = connection[index_ch].aibox_ip;
            $scope.data.aibox[index_ch].algorithm = connection[index_ch].algorithm;
          }
          
          if($scope.data.aibox[index_ch].mac != "00:00:00:00:00:00"
             && _isExistMacInOptions($scope.data.aibox[index_ch].mac) == false
             && $scope.data.activate[index_ch].type == ANALYTICS_TYPE.AI_BOX) {
            $scope.data.aibox[index_ch].mac = "";
            $scope.data.activate[index_ch].type = ANALYTICS_TYPE.NONE;
          }
        }


        // if ($scope.aiboxList.length > 0) {_isSearchedAIBOX=true;}
        _isSearchedAIBOX=true;

        waitModal.hide();
      }

      function _errorUpdateAiBoxList(response) {
        waitModal.hide();
        noticeModal.show("NOTICE", "Error", "sm");
      }

      function _updatePixel() {
        // console.log("_updatePixel start")
        if ($scope.data.schedule == undefined) {
          return false;
        }

        for(var ch = 0 ; ch < infoModule.max_channel ; ch ++ ) {
          $scope.data.schedule[ch] = "";

          for(var week = 0 ; week < 7 ; week ++ ) {
            for(var i = 0 ; i < 24 ; i ++ ) {
              $scope.data.schedule[ch] += $scope.schedule_data[week][i + parseInt(ch*24)];
            }
          }

          // console.log($scope.data.schedule[ch]);
        }
        // console.log("_updatePixel done")
      }

      function _initCanvas(param_canvas){
        if(param_canvas == undefined) {return false;}
        if(param_canvas.getContext == undefined) {return false;}
        
        var context = param_canvas.getContext("2d");

        param_canvas.style.background="url(/images/imgfail.jpg)";
        param_canvas.style.backgroundSize = "100% 100%";
        context.clearRect(0, 0, param_canvas.width, param_canvas.height);
        
        return true;
      }

      function _initFrLprCanvas() {
        var orig_width = 3840,
            orig_height = 2160,
            canvas_width = 640,
            canvas_height = 480;
        var initParamPointArray = [];
        var paramPointArray = [];
        var category = $scope.current_algorithm_category;
        
        $scope.width_ratio = orig_width/canvas_width,
        $scope.height_ratio = orig_height/canvas_height;
        
        areaCanvasModule.init({
                id:"aiPreview", 
                width: canvas_width, height: canvas_height,
                debug:true,
                pointNumberLimit:30,
                pointAreaLimit:16,
                defaultImage:"/images/imgfail.jpg"});
        areaCanvasModule.setImageURL("/images/imgfail.jpg");

        //init point
        // for(var index_zone = 0; index_zone < 4; index_zone++) {
        //   areaCanvasModule.addPushArrayToArea([{x:0, y:0}, {x:0, y:0}, {x:0, y:0}, {x:0, y:0}]);
        // }
        for(var index_zone = 0; index_zone < 4; index_zone++) {
          initParamPointArray.push({x:0, y:0})
          areaCanvasModule.renewPointArrayToArea(index_zone, initParamPointArray, $scope.data[category][$scope.current_ch][index_zone].name);
        }

        for(var index_zone = 0; index_zone < 4; index_zone++) {
          var checked = $scope.data[category][$scope.current_ch][index_zone].act;
          paramPointArray = [];
          // console.log("checked : " + checked);
          paramPointArray = _makePointArray(category, index_zone);
          // for(var index_npts = 0; index_npts < $scope.data[category][$scope.current_ch][index_zone].npts; index_npts++ ) {
          //   paramPointArray.push({
          //     x: $scope.data[category][$scope.current_ch][index_zone].pt[index_npts].x/$scope.width_ratio,
          //     y: $scope.data[category][$scope.current_ch][index_zone].pt[index_npts].y/$scope.height_ratio
          //   });  
          // }
          if(checked) {
            areaCanvasModule.renewPointArrayToArea(index_zone, paramPointArray);
          }
        }
        
      }

      function _getAnalyticsType(ch) {
        var current_ch = ch;
        var data_activate = $scope.data.activate;

        if(data_activate == null) {return "NONE";}

        var current_setting = data_activate[current_ch].type;
        var result = "NONE";

        current_setting == ANALYTICS_TYPE.AI_BOX ? result = languageModule.getString("AI BOX")
        : current_setting == ANALYTICS_TYPE.AI_CAMERA ? result = languageModule.getString("AI CAM")
        : current_setting == ANALYTICS_TYPE.BUILT_IN ? result = languageModule.getString("BUILT-IN")
        : current_setting == ANALYTICS_TYPE.CLASSIC_VA ? result = languageModule.getString("CLASSIC VA")
        : result = languageModule.getString("NONE")

        return result;
      }

      function _changeColorTextAndStroke (param_color) {
        var canvas = document.getElementById("preview");
        var context = canvas.getContext("2d");
        context.strokeStyle=param_color;
        context.fillStyle=param_color;
      }

      function _redrawRoiArea (param_canvas){
        var context = param_canvas.getContext("2d");
        var width = param_canvas.width;
        var height = param_canvas.height;
        var current_ch = document.getElementById("property_channel").value;

        if($scope.data[current_ch] == undefined) {return false;}

        var dlva_data = $scope.data[current_ch].dlva;
        var roi_data = dlva_data == undefined ?
                        dlva_data.roi.split(" ")
                      : dlva_data.roi.split(" ");
        var roi_converted_top_x = roi_data[0]*width;
        var roi_converted_top_y = roi_data[1]*height;
        var roi_converted_bottom_x = roi_data[2]*width;
        var roi_converted_bottom_y = roi_data[3]*height;
        var roi_converted_width = roi_converted_bottom_x - roi_converted_top_x;
        var roi_converted_height = roi_converted_bottom_y - roi_converted_top_y;

        context.clearRect(0, 0, width, height);
        context.beginPath();
        _changeColorTextAndStroke("rgba(0, 0, 0, 0.5)");
        context.fillRect(0, 0, width, height);
        context.clearRect(roi_converted_top_x, roi_converted_top_y, roi_converted_width, roi_converted_height);
  
        //fill grey out
        context.beginPath();
        _changeColorTextAndStroke("#f9531c");
        context.rect(roi_converted_top_x,
                     roi_converted_top_y,
                     roi_converted_width,
                     roi_converted_height);
        context.stroke();
  
        context.fillRect(roi_converted_top_x, roi_converted_top_y, 10, 5);
        context.fillRect(roi_converted_top_x, roi_converted_top_y, 5, 10);
        context.fillRect(roi_converted_top_x, roi_converted_top_y+roi_converted_height-5, 10, 5);
        context.fillRect(roi_converted_top_x, roi_converted_top_y+roi_converted_height-10, 5, 10);
        context.fillRect(roi_converted_top_x+roi_converted_width-10, roi_converted_top_y, 10, 5);
        context.fillRect(roi_converted_top_x+roi_converted_width-5, roi_converted_top_y, 5, 10);
        context.fillRect(roi_converted_top_x+roi_converted_width-10, roi_converted_top_y+roi_converted_height-5, 10, 5);
        context.fillRect(roi_converted_top_x+roi_converted_width-5, roi_converted_top_y+roi_converted_height-10, 5, 10);
        context.stroke();

        if($scope.last_deeplearning_object != null) {
          var tmp_converted_top_x=0;
          var tmp_converted_top_y=0;
          var tmp_converted_bottom_x=0;
          var tmp_converted_bottom_y=0;
          var tmp_converted_width=0;
          var tmp_converted_height=0;
          var tmp_name="";
          var tmp_text="";
          var tmp_detect_type="";
          var tmp_text_width=0;
          var is_skip = false;
          var _enum_menu = ["human", "vehicle", "animal"];
          var current_ch = document.getElementById("property_channel").value;

          if($scope.data.dlva == null) {return false;}
          if($scope.data.dlva[current_ch].act == 0) {return false;}
          if($scope.last_deeplearning_object.ch != current_ch) {return false;}
  
          for(var i=0; i<$scope.last_deeplearning_object.num; i++) {
            tmp_name = $scope.last_deeplearning_object[i].name;
            tmp_name=="bicycle" || tmp_name=="motorbike" ? tmp_name="bike"
            :tmp_name=="bird" || tmp_name=="cat" || tmp_name=="dog" || tmp_name=="cow" || tmp_name=="horse" ? tmp_name="animal"
            :tmp_name = $scope.last_deeplearning_object[i].name;
  
            if(_track_group1_list.indexOf(tmp_name) < 0
              && _track_group2_list.indexOf(tmp_name) < 0
              && _track_group3_list.indexOf(tmp_name) < 0) {
              is_skip = true;
            }
  
            if($scope.current_detection_type == "idz") {
              tmp_detect_type = $scope.data.dlva[current_ch][$scope.current_detection_type];
              for(var j=0; j<_enum_menu.length; j++) {
                if(tmp_detect_type[_enum_menu[j]] == undefined || tmp_detect_type[_enum_menu[j]] == null) {
                  is_skip = true;
                  break;
                } else {
                  for(var key in tmp_detect_type[_enum_menu[j]].item_list) {
                    if(tmp_name == key && tmp_detect_type[_enum_menu[j]].item_list[key] != 1) {
                      // console.log("tmp_name: "+tmp_name+"\nkey: "+key+"\nis true?: "+tmp_detect_type[_enum_menu[j]].item_list[key]);
                      is_skip = true;
                      break;
                    }
                  }
                }
              }
            } else {
              if(tmp_name == "person" || tmp_name == "animal") {
                is_skip = true;
                break;
              }
              tmp_detect_type = $scope.data.dlva[current_ch][$scope.current_detection_type].item_list;
              for(var key in tmp_detect_type) {
                if(tmp_name == key && tmp_detect_type[key] != 1) {
                  is_skip = true;
                  break;
                }
              }
            }
  
            if(is_skip == true) {continue;}
            tmp_converted_top_x=(width*$scope.last_deeplearning_object[i].image.top.x);
            tmp_converted_top_y=(height*$scope.last_deeplearning_object[i].image.top.y);
            tmp_converted_bottom_x=(width*$scope.last_deeplearning_object[i].image.bottom.x);
            tmp_converted_bottom_y=(height*$scope.last_deeplearning_object[i].image.bottom.y);
            tmp_converted_width=tmp_converted_bottom_x-tmp_converted_top_x;
            tmp_converted_height=tmp_converted_bottom_y-tmp_converted_top_y;
  
            tmp_text=tmp_name + "(" + $scope.last_deeplearning_object[i].confidence + "%)";
            tmp_text_width=context.measureText(tmp_name + "(" + $scope.last_deeplearning_object[i].confidence + "%)").width+2;
  
            context.beginPath();
            context.lineWidth = "1";
  
            _track_group1_list.indexOf(tmp_name) >= 0 ? _change_color_text_and_stroke("#ff0000")
            : _track_group2_list.indexOf(tmp_name) >= 0 ? _change_color_text_and_stroke("#ffff00")
            : _track_group3_list.indexOf(tmp_name) >= 0 ? _change_color_text_and_stroke("#00ff00")
            : _change_color_text_and_stroke("#0000ff");
  
            context.rect(tmp_converted_top_x,
              tmp_converted_top_y,
              tmp_converted_width,
              tmp_converted_height);
  
            context.stroke();
  
            context.fillRect(tmp_converted_top_x,
                            tmp_converted_top_y < 12 ? 0 : tmp_converted_top_y-12,
                            tmp_text_width+2, 12);
  
            context.fillStyle="#000000";
  
            context.fillText(tmp_text,
                            tmp_converted_top_x+2,
                            tmp_converted_top_y < 9 ? 9 : tmp_converted_top_y-2);
            context.stroke();
          }
        }
      }

      // canvas event regist
      $scope.is_key_down_left_top = false;
      $scope.is_key_down_right_top = false;
      $scope.is_key_down_left_bottom = false;
      $scope.is_key_down_right_bottom = false;
      $scope.is_key_down_moving = false;

      function _canvas_mousedown(event) {
        var canvas = document.getElementById("preview");
        var relative_position = canvas.getBoundingClientRect();

        var mouse_x = event.clientX - relative_position.left;
        var mouse_y = event.clientY - relative_position.top;
        var width = canvas.width;
        var height = canvas.height;
        var current_ch = $scope.current_ch;
        var dlva_data = $scope.data[current_ch].dlva;
        var roi_data = dlva_data.roi.split(" ");
        var roi_converted_top_x = roi_data[0]*width;
        var roi_converted_top_y = roi_data[1]*height;
        var roi_converted_bottom_x = roi_data[2]*width;
        var roi_converted_bottom_y = roi_data[3]*height;
        var roi_converted_width = roi_converted_bottom_x - roi_converted_top_x;
        var roi_converted_height = roi_converted_bottom_y - roi_converted_top_y;

        if((roi_converted_top_x-10 < mouse_x && mouse_x < roi_converted_top_x+10)
          && (roi_converted_top_y-10 < mouse_y && mouse_y < roi_converted_top_y+10)) {
          // fix left top
          $scope.is_key_down_left_top = true;
        }
        else if((roi_converted_top_x+roi_converted_width-10 < mouse_x && mouse_x < roi_converted_top_x+roi_converted_width+10)
          && (roi_converted_top_y-10 < mouse_y && mouse_y < roi_converted_top_y+10)) {
          // fix right top
          $scope.is_key_down_right_top = true;
        }
        else if((roi_converted_top_x-10 < mouse_x && mouse_x < roi_converted_top_x+10)
          && (roi_converted_top_y+roi_converted_height-10 < mouse_y && mouse_y < roi_converted_top_y+roi_converted_height+10)) {
          // fix left bottom
          $scope.is_key_down_left_bottom = true;
        } else if((roi_converted_top_x+roi_converted_width-10 < mouse_x && mouse_x < roi_converted_top_x+roi_converted_width+10)
          && (roi_converted_bottom_y-10 < mouse_y && mouse_y < roi_converted_bottom_y+10)) {
          // fix right bottom
          $scope.is_key_down_right_bottom = true;
        } else if((roi_converted_top_x-10 < mouse_x)
                  && (roi_converted_top_y+10 < mouse_y)
                  && (mouse_x < roi_converted_bottom_x+10)
                  && (mouse_y < roi_converted_bottom_y+10)) {
          $scope.is_key_down_moving = true;
        }

      }

      function _canvas_mouseup(event) {
        $scope.is_key_down_left_top = false;
        $scope.is_key_down_right_top = false;
        $scope.is_key_down_left_bottom = false;
        $scope.is_key_down_right_bottom = false;
        $scope.is_key_down_moving = false;
        // _redrawRoiArea();
      }

      function _canvas_mouseout(event) {
        var canvas = document.getElementById("preview");
        $scope.is_key_down_left_top = false;
        $scope.is_key_down_right_top = false;
        $scope.is_key_down_left_bottom = false;
        $scope.is_key_down_right_bottom = false;
        $scope.is_key_down_moving = false;
        _redrawRoiArea(canvas);
      }

      function _canvas_mousemove(event) {
        var canvas = document.getElementById("preview");
        var relative_position = canvas.getBoundingClientRect();

        var mouse_x = event.clientX - relative_position.left;
        var mouse_y = event.clientY - relative_position.top;
        var width = canvas.width;
        var height = canvas.height;
        var current_ch = document.getElementById("property_channel").value;

        if($scope.data[current_ch] == undefined || $scope.data[current_ch] == null) {return false;}

        var roi_data = $scope.data[current_ch].dlva.roi.split(" ");
        var roi_converted_top_x = roi_data[0]*width;
        var roi_converted_top_y = roi_data[1]*height;
        var roi_converted_bottom_x = roi_data[2]*width;
        var roi_converted_bottom_y = roi_data[3]*height;
        var roi_converted_width = roi_converted_bottom_x - roi_converted_top_x;
        var roi_converted_height = roi_converted_bottom_y - roi_converted_top_y;
        var roi_converted_width_min = width*(0.2);
        var roi_converted_height_min = height*(0.2);
        var tmp_top_x=0;
        var tmp_top_y=0;
        var tmp_bottom_x=0;
        var tmp_bottom_y=0;
        var tmp_width=0;
        var tmp_height=0;

        if($scope.is_key_down_left_top){
          // fix left top
          tmp_top_x = (mouse_x-5) < 0 ? 0 : (mouse_x-5)/width;
          tmp_top_y = (mouse_y-5) < 0 ? 0 : (mouse_y-5)/height;
          tmp_bottom_x = roi_data[2];
          tmp_bottom_y = roi_data[3];

          tmp_width = (tmp_bottom_x - tmp_top_x)*width;
          tmp_height = (tmp_bottom_y - tmp_top_y)*height;

          if(tmp_width < roi_converted_width_min) {tmp_top_x = roi_data[0];}
          if(tmp_height < roi_converted_height_min) {tmp_top_y = roi_data[1];}

          $scope.data[current_ch].dlva.roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        } else if($scope.is_key_down_right_top){
          // fix right top
          tmp_top_x = roi_data[0];
          tmp_top_y = (mouse_y-5) < 0 ? 0 : (mouse_y-5)/height;
          tmp_bottom_x = (mouse_x+5) > width ? 1 : (mouse_x+5)/width;
          tmp_bottom_y = roi_data[3];

          tmp_width = (tmp_bottom_x - tmp_top_x)*width;
          tmp_height = (tmp_bottom_y - tmp_top_y)*height;

          if(tmp_width < roi_converted_width_min) {tmp_bottom_x = roi_data[2];}
          if(tmp_height < roi_converted_height_min) {tmp_top_y = roi_data[1];}

          $scope.data[current_ch].dlva.roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        } else if($scope.is_key_down_left_bottom){
          //fix left bottom
          tmp_top_x = (mouse_x-5) < 0 ? 0 : (mouse_x-5)/width;
          tmp_top_y = roi_data[1];
          tmp_bottom_x = roi_data[2];
          tmp_bottom_y = (mouse_y+5) > height ? 1 : (mouse_y+5)/height;

          tmp_width = (tmp_bottom_x - tmp_top_x)*width;
          tmp_height = (tmp_bottom_y - tmp_top_y)*height;

          if(tmp_width < roi_converted_width_min) {tmp_top_x = roi_data[0];}
          if(tmp_height < roi_converted_height_min) {tmp_bottom_y = roi_data[3];}

          $scope.data[current_ch].dlva.roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        } else if($scope.is_key_down_right_bottom){
          // fix right bottom
          tmp_top_x = roi_data[0];
          tmp_top_y = roi_data[1];
          tmp_bottom_x = (mouse_x+5) > width ? 1 : (mouse_x+5)/width;
          tmp_bottom_y = (mouse_y+5) > height ? 1 : (mouse_y+5)/height;

          tmp_width = (tmp_bottom_x - tmp_top_x)*width;
          tmp_height = (tmp_bottom_y - tmp_top_y)*height;

          if(tmp_width < roi_converted_width_min) {tmp_bottom_x = roi_data[2];}
          if(tmp_height < roi_converted_height_min) {tmp_bottom_y = roi_data[3];}

          $scope.data[current_ch].dlva.roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        } else if($scope.is_key_down_moving) { 
          tmp_top_x = (mouse_x-(roi_converted_width/2));
          tmp_top_y = (mouse_y-(roi_converted_height/2));
          tmp_bottom_x = (mouse_x+(roi_converted_width/2));
          tmp_bottom_y = (mouse_y+(roi_converted_height/2));
          
          if(tmp_top_x < 0) {
            tmp_top_x = 0;
            tmp_bottom_x = roi_converted_width;
          } 
          
          if(tmp_top_y < 0) {
            tmp_top_y = 0;
            tmp_bottom_y = roi_converted_height;
          }
          
          if(tmp_bottom_x > width) {
            tmp_bottom_x = width;
            tmp_top_x = width-roi_converted_width;
          }
          
          if(tmp_bottom_y > height) {
            tmp_bottom_y = height;
            tmp_top_y = height-roi_converted_height;
          }

          tmp_top_x = tmp_top_x/width;
          tmp_top_y = tmp_top_y/height;
          tmp_bottom_x = tmp_bottom_x/width;
          tmp_bottom_y = tmp_bottom_y/height;

          $scope.data[current_ch].dlva.roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        }

        // console.log("mousemove");
        _redrawRoiArea(canvas);

        if($scope.data.dlva == null) {return false;}
        if($scope.data.dlva[current_ch].act == 0) {return false;}

      }

      function _regist_canvas_event() {
        var canvas = document.getElementById("preview");

        canvas.addEventListener('mousedown', _canvas_mousedown);
        canvas.addEventListener('mouseup', _canvas_mouseup);
        canvas.addEventListener('mouseout', _canvas_mouseout)
        canvas.addEventListener('mousemove', _canvas_mousemove);
      }

      // inner function [VCA]
      function _resetVcaData (data) {
        $rootScope.$broadcast('player:hide');
        var modalInstance = init_modal('views/modal/notice.html', 'NoticeResetVcaController', 'sm');

        modalInstance.result.then(function () {
          $rootScope.$broadcast('player:show', 2);
        }, function () {
          $log.info('Modal dismissed at: ' + new Date());
        });
      }

      function _closeDialogAndShowActiveX() {
        activexWidget.showPlayer(2);
        // console.log("show3");
      }

      // inner and bind function
      var _routeLicense = $scope.routeLicense = function () {
        _modal_open('route_license');
      }

      var _changeScheduleDays = $scope.changeScheduleDays = function() {
        var current_day = $scope.current_day;
        var current_schedule_data = $scope.schedule_data[current_day];
        var argument_data = {"data" : current_schedule_data};

        $scope.$broadcast("selectable:pixel_update:record", argument_data);

        _updatePixel();
      }

      function _modal_open(name, modalCallParam) {
        //param_menu: 0-image/exposure 1-stream
        var modalInstance;
  
        name == "dlva_guide" ? modalInstance = _init_modal('views/modal/camerasetup/dlva_guide.html', 'dlvaGuideCtrl', 'md', null, modalCallParam)
        : name == "route_license" ? modalInstance = _init_modal('views/modal/route_license.html', 'routeLicenseCtrl', 'md',null, modalCallParam)
        : name == "switch_ai_detection" ? modalInstance = _init_modal('views/modal/confirm.html', 'switchAIDetectionCtrl', 'md',null, modalCallParam)
        : name == "switch_wait" ? modalInstance = _init_modal('views/modal/wait.html', 'switchWaitCtrl', 'sm',null, modalCallParam)
        : name == "local_switch_wait" ? modalInstance = _init_modal('views/modal/switch_gpu_mode.html', 'localSwitchWaitCtrl', 'md',null, modalCallParam)
        : name == "add_faces" ? modalInstance = _init_modal('views/modal/analytics/add_faces.html', 'addFacesCtrl', 'md',null, modalCallParam)
        : name == "edit_faces" ? modalInstance = _init_modal('views/modal/analytics/edit_faces.html', 'editFacesCtrl', 'md',null, modalCallParam)
        : name == "update_faces" ? modalInstance = _init_modal('views/modal/analytics/update_face_data.html', 'updateFacesCtrl', 'md',null, modalCallParam)
        : name == "multiple_upload_frdata" ? modalInstance = _init_modal('views/modal/analytics/multiple_upload_frdata.html', 'multipleUploadFrdataCtrl', 'md',null, modalCallParam)
        : name == "aibox_login_check" ? modalInstance = _init_modal('views/modal/analytics/aibox_login_check.html', 'aiboxLoginCheckCtrl', 'sm',null, modalCallParam)
        : name == "update_lpr_data" ? modalInstance = _init_modal('views/modal/analytics/update_lpr_data.html', 'updateLprDataCtrl', 'md',null, modalCallParam)
        : name == "multiple_upload_lprdata" ? modalInstance = _init_modal('views/modal/analytics/multiple_upload_lprdata.html', 'multipleUploadLprdataCtrl', 'lg',null, modalCallParam)
        // : name == "edit_lpr_data" ? modalInstance = _init_modal('views/modal/analytics/edit_lpr_data.html', 'editLprDataCtrl', 'md',null, modalCallParam)
        : {};
  
        modalInstance.result.then(function () {
          // $scope.selected = selectedItem;
        }, function () {
          // $log.info('Modal dismissed at: ' + new Date());
        });
      };

      

      function _init_modal(url, ctrl, size, text, modalCallParam) {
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
            },
            modalCallParam : function(){
              return modalCallParam;
            }
          }
        })
  
        $rootScope.$broadcast('player:hide');
  
        return modalInstance;
      };

      //SCM callback function
      var _callback_deeplearning_object = function(data) {
        // console.log("callback");
        if($scope.is_key_down == true) {return false;}
  
        var canvas = document.getElementById("preview");
        var current_ch = 0;
  
        if(canvas == undefined || canvas == null) {return false;}
        if(data.data == undefined || data.data == null) {return false;}
  
        var context = canvas.getContext("2d");
        var width = canvas.width;
        var height = canvas.height;
        
        // current_ch = $scope.current_ch;
        current_ch = document.getElementById("property_channel").value;
        if(current_ch != data.data.ch) {return false;}
        
        var previewImage = new Image(width, height);
        previewImage.onload = function(){
          context.drawImage(this, 0, 0, width, height);
          (data.data.ch != current_ch) ? canvas.style.backgroundImage="url(/images/imgfail.jpg)"
          : canvas.style.backgroundImage="url("+data.data.path+")";
          
          canvas.style.backgroundSize = "100% 100%";
          
          // _redrawRoiArea(canvas);
          $rootScope.$broadcast("image_load_complete", {path: data.data.path, data:data.data});
          
          if($scope.data.dlva == null) {return false;}
          if($scope.data.dlva[$scope.current_ch].act == 0) {return false;}
        }
  
        if (data.data.ch != current_ch) {
          previewImage.src = "/images/imgfail.jpg";
        } else {
          previewImage.src = data.data.path;
        }
      }

      var _change_color_text_and_stroke = function(param_color) {
        var canvas = document.getElementById("preview");
        var context = canvas.getContext("2d");
        context.strokeStyle=param_color;
        context.fillStyle=param_color;
      }

      $scope.$on("image_load_complete", function(event, param_data) {
        var canvas = document.getElementById("preview");
        var context = canvas.getContext("2d");

        var date = new Date();
        $scope.last_deeplearning_object = param_data.data;
        $scope.last_deeplearning_object.timestamp = (date.getTime() + date.getMilliseconds());

        _redrawRoiArea(canvas);
      })

      var _callback_ai_face_event = function(data) {
        // console.log("ai face callback");
        if($scope.is_key_down == true) {return false;}
  
        // var canvas = document.getElementById("preview");
        var current_ch = 0;
  
        // if(canvas == undefined || canvas == null) {return false;}
        if(data.data == undefined || data.data == null) {return false;}
        // console.log(data.data);
  
        // var context = canvas.getContext("2d");
        // var width = canvas.width;
        // var height = canvas.height;
        
        // current_ch = $scope.current_ch;
        current_ch = document.getElementById("property_channel").value;
        if(current_ch != data.data.ch) {return false;}
        
        // var previewImage = new Image(width, height);
        // previewImage.onload = function(){
        //   context.drawImage(this, 0, 0, width, height);
        //   (data.data.ch != current_ch) ? canvas.style.backgroundImage="url(/images/imgfail.jpg)"
        //   : canvas.style.backgroundImage="url("+data.data.path+")";
          
        //   canvas.style.backgroundSize = "100% 100%";
          
        //   // _redrawRoiArea(canvas);
        //   $rootScope.$broadcast("image_load_complete", {path: data.data.path, data:data.data});
          
        //   if($scope.data.dlva == null) {return false;}
        //   if($scope.data.dlva[$scope.current_ch].act == 0) {return false;}
        // }
  
        // if (data.data.ch != current_ch) {
        //   previewImage.src = "/images/imgfail.jpg";
        // } else {
        //   previewImage.src = data.data.path;
        // }
      }

      var _callback_ai_face_trackinfo = function(data) {
        // console.log("ai face track info callback");
        var current_ch = 0;
        var x1, y1, x2, y2 = 0;
        if($scope.is_key_down == true) {return false;}
        if(data.data == undefined || data.data == null) {return false;}
        // console.log(data.data);
  
        current_ch = document.getElementById("property_channel").value;
        if(current_ch != data.data.ch) {return false;} 

        x1 = data.data[0].image.top.x * 640;
        y1 = data.data[0].image.top.y * 480;
        x2 = data.data[0].image.bottom.x * 640;
        y2 = data.data[0].image.bottom.y * 480;
        // console.log(x1 + "\n" + y1 + "\n" + x2 + "\n" + y2);
        areaCanvasModule.drawRect(x1, y1, x2, y2);
      }
      
      var _callback_ai_plateno_trackinfo = function(data) {
        // console.log("ai face track info callback");
        var current_ch = 0;
        var x1, y1, x2, y2 = 0;
        if($scope.is_key_down == true) {return false;}
        if(data.data == undefined || data.data == null) {return false;}
        // console.log(data.data);
  
        current_ch = document.getElementById("property_channel").value;
        if(current_ch != data.data.ch) {return false;} 

        x1 = data.data[0].image.top.x * 640;
        y1 = data.data[0].image.top.y * 480;
        x2 = data.data[0].image.bottom.x * 640;
        y2 = data.data[0].image.bottom.y * 480;
        // console.log(x1 + "\n" + y1 + "\n" + x2 + "\n" + y2);
        areaCanvasModule.drawRect(x1, y1, x2, y2);
      }

      function _callback_history_back() {
        noticeModal.show("NOTICE", "The factory reset is executed and the screen returns to the previous page.", "sm");
        setTimeout(function _history_back(){
          window.history.back();
        }, 5000);
      }

      function _callback_switch_gpu_mode(data) {
        var result = data.data.msg;
        var current_ch = $scope.current_ch;
        var current_dlva_data = $scope.data.dlva[current_ch];
        
        if(result == "GPU_FISHEYE" && current_dlva_data.act == true) {
          _modal_open('local_switch_wait');
        }
        scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
      }

      function _callback_aibox_rule_change(data){
        var rules = data.data;

        if( rules.status < 0 ){
          return;
        }

        for( var i = 0 ; i < infoModule.max_channel; i++ ){
          if( rules[i] != null ){
           activexWidget.set_aibox_rule_data( i, rules[i] );
          }
        }
      }

      function _convertSupportAlgorithmToOptionArray(paramSupportAlgorithmObject) {
        var optionArray = [],
            index = 0;

        if(paramSupportAlgorithmObject == null) {return null;}
        if(paramSupportAlgorithmObject.count == null) {return null;}
        if(typeof paramSupportAlgorithmObject !== 'object') {return null;}

        var supportType = $scope.nvrSupportAlgorithmTypeList;


        for(var index=0; index<paramSupportAlgorithmObject.count; index++) {
          for( var j in supportType ){
            if ( supportType[j] == paramSupportAlgorithmObject[index].type ){
	          optionArray.push({
	            text: languageModule.getString( paramSupportAlgorithmObject[index].text ),
	            value: paramSupportAlgorithmObject[index].value,
                disable: paramSupportAlgorithmObject[index].disable,
                type: paramSupportAlgorithmObject[index].type
	          });
	       	 }
          	}
          
        }

        return optionArray;
      }

      function _isSupportAlgorithm(algorithmOptions, algorithmValue) {
        var index=0,
            isSupport = false;
        
        if(algorithmOptions == null) {return false;}
        if(algorithmValue == null) {return false;}

        for(index=0; index<algorithmOptions.length; index++) {
          if (algorithmOptions[index].value == algorithmValue) {
            isSupport = true;
          }
        }

        return isSupport;
      }

      function _generateAlgorithmOptions(param_ch) {
        $scope.aiboxAlgorithmOptions.length=0;
        var data_algorithm = $scope.data.aibox[param_ch].support_algorithm;

        $scope.aiboxAlgorithmOptions = _convertSupportAlgorithmToOptionArray(data_algorithm);
        // if (_isSupportAlgorithm($scope.aiboxAlgorithmOptions,
        //                         $scope.data.aibox[$scope.current_ch].algorithm) == false) {
        //   $scope.aiboxAlgorithmOptions.unshift({
        //     text: $scope.data.aibox[$scope.current_ch].algorithm_text,
        //     value: $scope.data.aibox[$scope.current_ch].algorithm,
        //     disable: 0
        //   });
        // }
      }

      function _activeTabs(param_tab_index) {
        for(var index=0; index<$scope.activateTabs.length; index++) {
          if(index==param_tab_index) {
            $scope.activateFakeTabs[index]=true;
            $scope.activateTabs[index]=true;
          }
          else {
            $scope.activateFakeTabs[index]=false;
            $scope.activateTabs[index]=false;
          }
        }
      }

      function _beforeSaveActivation(param_beforeTab, param_currentTab, param_need_confirm) {
        var beforeTab = param_beforeTab;
        var currentTab = param_currentTab

        //type, aibox(mac)
        var isChanged = false;
        var isNeedOwnerInfo = false;

        for(var ch=0; ch<$scope.MaxChannel; ch++) {
          if($scope.orig_data == null || $scope.data == null) {return false;}
          if($scope.orig_data.activate == null || $scope.data.activate == null) {return false;}

          if($scope.data.activate[ch].type == ANALYTICS_TYPE.AI_BOX
            && ($scope.orig_data.aibox[ch].mac != $scope.data.aibox[ch].mac)) {
            isChanged = true;
          }
          
          if ($scope.orig_data.activate[ch].type != $scope.data.activate[ch].type) {
            isChanged = true;
          }

          if($scope.data.activate[ch].type == ANALYTICS_TYPE.AI_BOX) {
            // check for analysis type is changed to AI BOX or changed to other value from AI BOX.
            isNeedOwnerInfo = true;
          }
        }

        if(isChanged) {
          if(param_need_confirm) {
            var modified_confirm_msg = 'A configuration was changed.\nDo you want save?';
            browserModule.getInternetExplorerVersion()<=8 ? modified_confirm_msg=modified_confirm_msg.replace(/\n/gi, "") : {/*Do nothing*/};
  
            confirmModal.show(modified_confirm_msg, "sm", function(){ // when OK
              waitModal.show();
              $scope.current_tabs = currentTab;
  
              // check for analysis type is changed to AI BOX or changed to other value from AI BOX.
              // if(isNeedOwnerInfo) {
              //   // - fetch owner information
              //   // - compare owner information
              //   $scope.ownerCheckBeforeSave(function(){ // OK(call after save setting)
              //     // -- save activate tab with owner information
              //     _saveActivation(beforeTab, currentTab);
              //   }, function(){ // CLOSE(call after close modal)
              //     _activeTabs(beforeTab);
              //     $rootScope.$broadcast("setup:save:complete");
              //     waitModal.hide();
              //     // -- close modal and restore data.
              //     // _callAfterInitializing(function(){_activeTabs(beforeTab);});
              //   })
              // } else {
              //   _saveActivation(beforeTab, currentTab);
              // }
                  _saveActivation(beforeTab, currentTab);
  
              _activeTabs(beforeTab);
              $rootScope.$broadcast("setup:save:complete");
            }, function(){ // when Close
              // _callAfterInitializing(function(){_activeTabs(beforeTab);});
            });
          } else {
            // check for analysis type is changed to AI BOX or changed to other value from AI BOX.
            // if(isNeedOwnerInfo) {
            //   // - fetch owner information
            //   // - compare owner information
            //   $scope.ownerCheckBeforeSave(function(){ // OK(call after save setting)
            //     // -- save activate tab with owner information
            //     _saveActivation(beforeTab, currentTab);
            //   }, function(){ // CLOSE(call after close modal)
            //     _activeTabs(beforeTab);
            //     $rootScope.$broadcast("setup:save:complete");
            //     // -- close modal and restore data.
            //     // _callAfterInitializing(function(){_activeTabs(beforeTab);});
            //   })
            // } else {
            //   _activeTabs(beforeTab);
            //   $rootScope.$broadcast("setup:save:complete");
            //   _saveActivation(beforeTab, currentTab);
            // }
            waitModal.show();
                _activeTabs(beforeTab);
                $rootScope.$broadcast("setup:save:complete");
              _saveActivation(beforeTab, currentTab);
            // _saveActivation(beforeTab, currentTab);
          }
  
        } /*else if(isNeedOwnerInfo) {
          $scope.ownerCheckBeforeSave(function(){
            _saveActivation(beforeTab, currentTab); // save activate tab with owner information
          }, function(){
            _callAfterInitializing(function(){_activeTabs(beforeTab);}); // close modal and restore data.
          })
        }*/ else {
          _activeTabs(currentTab);
        }
      }

      function _saveActivation(param_beforeTab, param_currentTab) {
        var currentTab = param_currentTab;
        var beforeTab = param_beforeTab;

        var param = {};

        param.activate = $scope.data.activate;
        
        for(var ch=0; ch<$scope.MaxChannel; ch++) {
          param.activate[ch].aibox = $scope.data.aibox[ch];
          if (param.activate[ch].aibox.addr == undefined) {
            param.activate[ch].aibox.addr = 0;
          }
        }

        httpModule.post('camera/analysis/save_activate_tab', $scope.data)
                  .then(function(response){
                    // console.log(response);
                    $timeout(function(){
                      noticeModal.show("NOTICE", "Success!", "sm");
                      _callAfterInitializing(function(){_activeTabs(currentTab);});
                    }, 300);
                  }, function(error) {
                    var msg = "";
                    msg = "NVR Archiving is being configured by local administrator.!";
                    error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                        : msg = "NVR setup is being configured by local administrator.!";
                    noticeModal.show("ERROR", msg, "sm");
                    _activeTabs(beforeTab);
                  });
      }

      function _isChangedAIBOX() {
        var orig_data = $scope.orig_data.aibox;
        var curr_data = $scope.data.aibox;
        var isChanged = false;

        for(var channel=0; channel<$scope.MaxChannel; channel++) {
          if (orig_data[channel].algorithm != curr_data[channel].algorithm) {isChanged=true;}
          if (orig_data[channel].addr != curr_data[channel].addr) {isChanged=true;}
          if (orig_data[channel].mac != curr_data[channel].mac) {isChanged=true;}
        }

        return isChanged;
      }

      function _renewZoneConfig(category) {
        // console.log(areaCanvasModule.getAllArea());
        var allArea = areaCanvasModule.getAllArea();
        var npts_length = 0;
        var area = null;
        var point = null;
        var pt_str = "";
        
        // console.log("allArea.length : " + allArea.length);
        for(var index_zone = 0; index_zone < allArea.length; index_zone++) { // zone
          area = allArea[index_zone];
          npts_length = $scope.data[category][$scope.current_ch][index_zone].npts;
          pt_str = "";
          // console.log("area.length : " + area.length);
          for(var index_npts = 0; index_npts < area.length; index_npts++) { // npts
            var point = area[index_npts];

            // if(npts_length > area.length) { // When deleted point 
            //   for(var deleted_index = npts_length; deleted_index < (npts_length-area.length); deleted_index-- ) {
            //     delete $scope.data[category][$scope.current_ch][index_zone].pt[deleted_index];
            //   }
            // } else if (npts_length < area.length) { // when added point
            //   for(var added_index = npts_length; added_index < area.length; added_index++ ) {
            //     $scope.data[category][$scope.current_ch][index_zone].pt[added_index] = {};
            //   }
            // }
            // if(point.getX() != 0 || point.getY() != 0) {
            //   $scope.data[category][$scope.current_ch][index_zone].pt[index_npts].x = Math.floor(point.getX()*$scope.width_ratio);
            //   $scope.data[category][$scope.current_ch][index_zone].pt[index_npts].y = Math.floor(point.getY()*$scope.height_ratio);
            //   $scope.data[category][$scope.current_ch][index_zone].npts = area.length;
            // }

            if(point.getX() != 0 || point.getY() != 0) {
              if(pt_str == "") {
                pt_str += Math.floor(point.getX()*$scope.width_ratio).toString();
                pt_str += (" " + Math.floor(point.getY()*$scope.height_ratio).toString());
              } else {
                pt_str += (" " + Math.floor(point.getX()*$scope.width_ratio).toString());
                pt_str += (" " + Math.floor(point.getY()*$scope.height_ratio).toString());
              }
            }
          }
          if($scope.data[category][$scope.current_ch][index_zone].pt != pt_str && pt_str != "") {
            $scope.data[category][$scope.current_ch][index_zone].pt = pt_str;
            $scope.data[category][$scope.current_ch][index_zone].npts = area.length;
          }

        }
      }

      function _isChangedFrLprConfig() {
        var orig_data = $scope.orig_data[$scope.current_algorithm_category];
        var curr_data = $scope.data[$scope.current_algorithm_category];
        var isChanged = false;

        _renewZoneConfig($scope.current_algorithm_category);
        // console.log($scope.data[$scope.current_algorithm_category][$scope.current_ch]);

        for(var channel=0; channel<$scope.MaxChannel; channel++) {
          if (orig_data[channel].sw_obj_bb != curr_data[channel].sw_obj_bb) {isChanged=true;}
          if (orig_data[channel].sw_grp_name != curr_data[channel].sw_grp_name) {isChanged=true;}
          if (orig_data[channel].sw_rule != curr_data[channel].sw_rule) {isChanged=true;}
          if (orig_data[channel].sw_rule_name != curr_data[channel].sw_rule_name) {isChanged=true;}

          for(var index_zone = 0; index_zone < 4; index_zone++ ) {
            var max_npts = $scope.data[$scope.current_algorithm_category][channel][index_zone].npts;

            if (orig_data[channel][index_zone].act != curr_data[channel][index_zone].act) {isChanged=true;}
            if (orig_data[channel][index_zone].id != curr_data[channel][index_zone].id) {isChanged=true;}
            if (orig_data[channel][index_zone].name != curr_data[channel][index_zone].name) {isChanged=true;}
            if (orig_data[channel][index_zone].type != curr_data[channel][index_zone].type) {isChanged=true;}
            if (orig_data[channel][index_zone].d_color != curr_data[channel][index_zone].d_color) {isChanged=true;}
            if (orig_data[channel][index_zone].threshold != curr_data[channel][index_zone].threshold) {isChanged=true;}

            // if (orig_data[channel][index_zone].npts != curr_data[channel][index_zone].npts) {
            //   isChanged=true;
            // } else {
            //   for(var index_npts = 0; index_npts < max_npts; index_npts++ ) {
            //     if (orig_data[channel][index_zone].pt[index_npts].x != curr_data[channel][index_zone].pt[index_npts].x) {isChanged=true;}
            //     if (orig_data[channel][index_zone].pt[index_npts].y != curr_data[channel][index_zone].pt[index_npts].y) {isChanged=true;}
            //   }
            // }
            if (orig_data[channel][index_zone].npts != curr_data[channel][index_zone].npts) {isChanged=true;}
            if (orig_data[channel][index_zone].pt != curr_data[channel][index_zone].pt) {isChanged=true;}

            if($scope.current_algorithm_category == 'lpr_config') {
              for(var index_group = 0; index_group < 9; index_group++ ) {
                if (orig_data[channel][index_zone].group_act[index_group] != curr_data[channel][index_zone].group_act[index_group]) {isChanged=true;}
              }
            } else {
              if(orig_data[channel][index_zone].group_filter != curr_data[channel][index_zone].group_filter) {isChanged=true;}
            }
          }
        }
        // console.log("isChanged : " + isChanged);
        return isChanged;
      }

      function _beforeSaveProperty(param_beforeTab, param_currentTab, param_need_confirm) {
        var beforeTab = param_beforeTab;
        var currentTab = param_currentTab;
        var data_activate = $scope.data.activate;
        var currentType = data_activate[$scope.current_ch].type;
        var currentCh = $scope.current_ch;
        
        var isChanged = false;

        if(currentType == ANALYTICS_TYPE.BUILT_IN) {
          isChanged = !(angular.equals($scope.data.dlva, $scope.orig_data.dlva)); // built-in data check
        } else if(currentType == ANALYTICS_TYPE.CLASSIC_VA) {
          try {
            isChanged = activexWidget.is_xml_modified(currentCh);
          } catch(e) {
            isChanged = false;
          }
        }else if(currentType == ANALYTICS_TYPE.AI_BOX) {
          try{
            if( !$scope.isNonActivexSupportBrowser ){
              isChanged = activexWidget.is_xml_modified(currentCh)
              || _isChangedAIBOX();
            }else{
              isChanged = externalRuleSetter.isChanged()
              || _isChangedAIBOX();
            }
          } catch(e) {
            isChanged = _isChangedAIBOX();
          }
        } else if(currentType == ANALYTICS_TYPE.AI_CAMERA) {
          try{
            if( !$scope.isNonActivexSupportBrowser ){
              isChanged = activexWidget.is_xml_modified(currentCh);
            }else{
              isChanged = externalRuleSetter.isChanged();
            }
          } catch(e) {
            isChanged = false;
          }
        } else {
          isChanged = false;// NONE
        }

        //    save built-in data
        //if Type classic VA
        //  classic VA data check(Current Channel only)
        //  if classic VA data changed(Current Channel only)
        //    save classic VA(Current Channel only)
        //if Type AIBOX
        //  fetch owner information from NVR/DVR
        //  comapre with owner information
        //    save AIBOX VA(Current Channel only)
        //    save current AIBOX Setting

        if(isChanged) {
          if(param_need_confirm) {
            var modified_confirm_msg = 'A configuration was changed.\nDo you want save?';
            browserModule.getInternetExplorerVersion()<=8 ? modified_confirm_msg=modified_confirm_msg.replace(/\n/gi, "") : {/*Do nothing*/};
  
            confirmModal.show(modified_confirm_msg, "sm", function(){ // when OK
              _activeTabs(currentTab);
            }, function(){ // when CLOSE
              _callAfterInitializing(function(){_activeTabs(beforeTab);});
              
            });
          } else {
            _activeTabs(currentTab);
          }
        } else {
          _activeTabs(currentTab);
        }

      }

      function _beforeSaveSchedule(param_beforeTab, param_currentTab, param_need_confirm) {
        var beforeTab = param_beforeTab;
        var currentTab = param_currentTab;

        var isChanged = false;

        for(var ch=0; ch<$scope.MaxChannel; ch++) {
          if($scope.orig_data == null || $scope.data == null) {return false;}
          if($scope.orig_data.schedule == null || $scope.data.schedule == null) {return false;}

          if (isChanged == false){
            if ($scope.orig_data.schedule[ch] != $scope.data.schedule[ch]) {
              isChanged = true;
            }
          } else {
            break; //I have do not interested in what channel is changed.
          }
        }

        if(isChanged) {
          if(param_need_confirm) {
            var modified_confirm_msg = 'A configuration was changed.\nDo you want save?';
            browserModule.getInternetExplorerVersion()<=8 ? modified_confirm_msg=modified_confirm_msg.replace(/\n/gi, "") : {/*Do nothing*/};
  
            confirmModal.show(modified_confirm_msg, "sm", function(){ // when OK
              $scope.current_tabs = currentTab;
              httpModule.post('camera/analysis/save_schedule_tab', $scope.data)
              .then(function(response){
                // console.log(response);
                _callAfterInitializing(function(){_activeTabs(currentTab);});
              }, function(error) {
                var msg = "";
                msg = "NVR Archiving is being configured by local administrator.!";
                error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                    : msg = "NVR setup is being configured by local administrator.!";
                noticeModal.show("ERROR", msg, "sm", function(){
                  $rootScope.$broadcast("setup:save:complete", false);
                });
                _activeTabs(beforeTab);
              });
            }, function(){ // when Close
              _callAfterInitializing(function(){_activeTabs(beforeTab);});
              
            });

          } else {
            $scope.current_tabs = currentTab;
            httpModule.post('camera/analysis/save_schedule_tab', $scope.data)
            .then(function(response){
              // console.log(response);
              _callAfterInitializing(function(){_activeTabs(currentTab);});
            }, function(error) {
              var msg = "";
              msg = "NVR Archiving is being configured by local administrator.!";
              error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                  : msg = "NVR setup is being configured by local administrator.!";
              noticeModal.show("ERROR", msg, "sm");
              _activeTabs(beforeTab);
            });
          }
  
        } else {
          $scope.current_tabs = currentTab;
          _activeTabs(currentTab);
        }
      }

      function _beforeSaveFrConfig(param_beforeTab, param_currentTab, param_need_confirm) {
        var beforeTab = param_beforeTab;
        var currentTab = param_currentTab;

        var isChanged = false;

        if($scope.orig_data == null || $scope.data == null) {return false;}
        // if($scope.orig_data.fr_config == null || $scope.data.fr_config == null) { console.log("re2");return false;}
        
        // if($scope.orig_data.fr_config != $scope.data.fr_config) {
        //   isChanged = true;
        // }
        isChanged = _isChangedFrLprConfig();

        if(isChanged) {
          if(param_need_confirm) {
            var modified_confirm_msg = 'A configuration was changed.\nDo you want save?';
            browserModule.getInternetExplorerVersion()<=8 ? modified_confirm_msg=modified_confirm_msg.replace(/\n/gi, "") : {/*Do nothing*/};
  
            confirmModal.show(modified_confirm_msg, "sm", function(){ // when OK
              $scope.current_tabs = currentTab;
              httpModule.put('camera/analysis/set_fr_config', $scope.data)
              .then(function(response){
                // console.log(response);
                _callAfterInitializing(function(){_activeTabs(currentTab);});
              }, function(error) {
                var msg = "";
                msg = "NVR Archiving is being configured by local administrator.!";
                error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                    : msg = "NVR setup is being configured by local administrator.!";
                noticeModal.show("ERROR", msg, "sm", function(){
                  $rootScope.$broadcast("setup:save:complete", false);
                });
                _activeTabs(beforeTab);
              });
            }, function(){ // when Close
              _callAfterInitializing(function(){_activeTabs(beforeTab);});
              
            });

          } else {
            $scope.current_tabs = currentTab;
            httpModule.put('camera/analysis/set_fr_config', $scope.data)
            .then(function(response){
              // console.log(response);
              _callAfterInitializing(function(){_activeTabs(currentTab);});
            }, function(error) {
              var msg = "";
              msg = "NVR Archiving is being configured by local administrator.!";
              error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                  : msg = "NVR setup is being configured by local administrator.!";
              noticeModal.show("ERROR", msg, "sm");
              _activeTabs(beforeTab);
            });
          }
  
        } else {
          $scope.current_tabs = currentTab;
          _activeTabs(currentTab);
        }
      }

      function _beforeSaveLprConfig(param_beforeTab, param_currentTab, param_need_confirm) {
        var beforeTab = param_beforeTab;
        var currentTab = param_currentTab;

        var isChanged = false;

        if($scope.orig_data == null || $scope.data == null) {return false;}
        // if($scope.orig_data.lpr_config == null || $scope.data.lpr_config == null) { console.log("re2");return false;}
        
        // if($scope.orig_data.lpr_config != $scope.data.lpr_config) {
        //   isChanged = true;
        // }

        isChanged = _isChangedFrLprConfig();

        if(isChanged) {
          if(param_need_confirm) {
            var modified_confirm_msg = 'A configuration was changed.\nDo you want save?';
            browserModule.getInternetExplorerVersion()<=8 ? modified_confirm_msg=modified_confirm_msg.replace(/\n/gi, "") : {/*Do nothing*/};
  
            confirmModal.show(modified_confirm_msg, "sm", function(){ // when OK
              $scope.current_tabs = currentTab;
              httpModule.put('camera/analysis/set_lpr_config', $scope.data) // todo
              .then(function(response){
                // console.log(response);
                _callAfterInitializing(function(){_activeTabs(currentTab);});
              }, function(error) {
                var msg = "";
                msg = "NVR Archiving is being configured by local administrator.!";
                error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                    : msg = "NVR setup is being configured by local administrator.!";
                noticeModal.show("ERROR", msg, "sm", function(){
                  $rootScope.$broadcast("setup:save:complete", false);
                });
                _activeTabs(beforeTab);
              });
            }, function(){ // when Close
              _callAfterInitializing(function(){_activeTabs(beforeTab);});
              
            });

          } else {
            $scope.current_tabs = currentTab;
            httpModule.put('camera/analysis/set_lpr_config', $scope.data)
            .then(function(response){
              // console.log(response);
              _callAfterInitializing(function(){_activeTabs(currentTab);});
            }, function(error) {
              var msg = "";
              msg = "NVR Archiving is being configured by local administrator.!";
              error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                  : msg = "NVR setup is being configured by local administrator.!";
              noticeModal.show("ERROR", msg, "sm");
              _activeTabs(beforeTab);
            });
          }
  
        } else {
          $scope.current_tabs = currentTab;
          _activeTabs(currentTab);
        }
      }

      function _beforeSaveFrDatabase(param_beforeTab, param_currentTab, param_need_confirm) {
        var beforeTab = param_beforeTab;
        var currentTab = param_currentTab;

        var isChanged = false;

        if($scope.orig_data == null || $scope.data == null) {return false;}
        // if($scope.orig_data.fr_database == null || $scope.data.fr_database == null) { console.log("re2");return false;}
        
        if($scope.orig_data.fr_database != $scope.data.fr_database) {
          isChanged = true;
        }

        if(isChanged) {
          if(param_need_confirm) {
            var modified_confirm_msg = 'A configuration was changed.\nDo you want save?';
            browserModule.getInternetExplorerVersion()<=8 ? modified_confirm_msg=modified_confirm_msg.replace(/\n/gi, "") : {/*Do nothing*/};
  
            confirmModal.show(modified_confirm_msg, "sm", function(){ // when OK
              $scope.current_tabs = currentTab;
              httpModule.post('camera/analysis/save_fr_database_tab', $scope.data) // todo
              .then(function(response){
                // console.log(response);
                _callAfterInitializing(function(){_activeTabs(currentTab);});
              }, function(error) {
                var msg = "";
                msg = "NVR Archiving is being configured by local administrator.!";
                error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                    : msg = "NVR setup is being configured by local administrator.!";
                noticeModal.show("ERROR", msg, "sm", function(){
                  $rootScope.$broadcast("setup:save:complete", false);
                });
                _activeTabs(beforeTab);
              });
            }, function(){ // when Close
              _callAfterInitializing(function(){_activeTabs(beforeTab);});
              
            });

          } else {
            $scope.current_tabs = currentTab;
            httpModule.post('camera/analysis/save_schedule_tab', $scope.data)
            .then(function(response){
              // console.log(response);
              _callAfterInitializing(function(){_activeTabs(currentTab);});
            }, function(error) {
              var msg = "";
              msg = "NVR Archiving is being configured by local administrator.!";
              error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                  : msg = "NVR setup is being configured by local administrator.!";
              noticeModal.show("ERROR", msg, "sm");
              _activeTabs(beforeTab);
            });
          }
  
        } else {
          $scope.current_tabs = currentTab;
          _activeTabs(currentTab);
        }
      }

      function _beforeSaveLprDatabase(param_beforeTab, param_currentTab, param_need_confirm) {
        var beforeTab = param_beforeTab;
        var currentTab = param_currentTab;

        var isChanged = false;

        if($scope.orig_data == null || $scope.data == null) {return false;}
        // if($scope.orig_data.lpr_database == null || $scope.data.lpr_database == null) {console.log("re4");return false;}
        
        if($scope.orig_data.lpr_database != $scope.data.lpr_database) {
          isChanged = true;
        }

        if(isChanged) {
          if(param_need_confirm) {
            var modified_confirm_msg = 'A configuration was changed.\nDo you want save?';
            browserModule.getInternetExplorerVersion()<=8 ? modified_confirm_msg=modified_confirm_msg.replace(/\n/gi, "") : {/*Do nothing*/};
  
            confirmModal.show(modified_confirm_msg, "sm", function(){ // when OK
              $scope.current_tabs = currentTab;
              httpModule.post('camera/analysis/save_schedule_tab', $scope.data) // todo
              .then(function(response){
                // console.log(response);
                _callAfterInitializing(function(){_activeTabs(currentTab);});
              }, function(error) {
                var msg = "";
                msg = "NVR Archiving is being configured by local administrator.!";
                error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                    : msg = "NVR setup is being configured by local administrator.!";
                noticeModal.show("ERROR", msg, "sm", function(){
                  $rootScope.$broadcast("setup:save:complete", false);
                });
                _activeTabs(beforeTab);
              });
            }, function(){ // when Close
              _callAfterInitializing(function(){_activeTabs(beforeTab);});
              
            });

          } else {
            $scope.current_tabs = currentTab;
            httpModule.post('camera/analysis/save_schedule_tab', $scope.data)
            .then(function(response){
              // console.log(response);
              _callAfterInitializing(function(){_activeTabs(currentTab);});
            }, function(error) {
              var msg = "";
              msg = "NVR Archiving is being configured by local administrator.!";
              error.status == 507 ? msg = "NVR Archiving is being configured by local administrator.!"
                                  : msg = "NVR setup is being configured by local administrator.!";
              noticeModal.show("ERROR", msg, "sm");
              _activeTabs(beforeTab);
            });
          }
  
        } else {
          $scope.current_tabs = currentTab;
          _activeTabs(currentTab);
        }
      }

      $scope.saveActivation = function(){
        _beforeSaveActivation($scope.current_tabs, $scope.current_tabs, false);
      }
      $scope.saveProperty = function(){
        // console.log("saveproperty");        
        if($scope.data.aibox[$scope.current_ch].algorithm.indexOf("face") >= 0) {
          // console.log("saveproperty face");        
          _beforeSaveFrConfig($scope.current_tabs, $scope.current_tabs, false);
        } else if($scope.data.aibox[$scope.current_ch].algorithm.indexOf("lpr") >= 0) {
          _beforeSaveLprConfig($scope.current_tabs, $scope.current_tabs, false);
        } else {
          _beforeSaveProperty($scope.current_tabs, $scope.current_tabs, false);
        }
      }
      $scope.saveSchedule = function(){
        _beforeSaveSchedule($scope.current_tabs, $scope.current_tabs, false);
      }
      $scope.saveFrConfig = function() {
        _beforeSaveFrConfig($scope.current_tabs, $scope.current_tabs, false);
      }
      $scope.saveLprConfig = function() {
        _beforeSaveLprConfig($scope.current_tabs, $scope.current_tabs, false);
      }
      $scope.saveFrDatabase = function() {
        _beforeSaveFrDatabase($scope.current_tabs, $scope.current_tabs, false);
      }
      $scope.saveLprDatabase = function() {
        _beforeSaveLprDatabase($scope.current_tabs, $scope.current_tabs, false);
      }
    })
    .controller('updateFacesCtrl', function ($scope, $rootScope, $modalInstance, noticeModal, httpModule, timeModule1, Draw, waitModal, languageModule, modalCallParam) {
      var current_ch = modalCallParam.ch;
      $scope.title = "";

      var stringByteLength = function(s,b,i,c){ for(b=i=0;c=s.charCodeAt(i++);b+=c>>11?3:c>>7?2:1); return b }

      $scope.overCheck = function(model){
        if( model.maxlength < stringByteLength(model.text) ){
          model.text = model.text.substr(0, model.text.length - 1 );
        }
      }

      $scope.name = {text:"", maxlength:84};
      $scope.memo = {text:"", maxlength:84};
      $scope.expired_date = 0;

      $scope.faceImage = "";
      $scope.faceAddName = "";

      $scope.frGroupList = null;
      $scope.selectedGroupList = new Array();
      
      var operation = null;

      
      function init(){
        _make_selectable_group_list(modalCallParam.groupList);

        if( modalCallParam.faceInfo == null || modalCallParam.faceInfo == undefined ){
          operation = _insertFrData;
          $scope.title = languageModule.getString("ADD FACE");
        }else{
          operation = _modifyFrData;
          $scope.title = languageModule.getString("EDIT FACE");
          var faceInfo = modalCallParam.faceInfo;

          $scope.id = faceInfo.id;
          $scope.name.text = faceInfo.name;
          $scope.memo.text = faceInfo.memo;

          $scope.faceImage = faceInfo.faceImage;

          for( var i=0; i < $scope.frGroupList.length; i++ ){
            for( var j=0; j < faceInfo.group_list.length; j++ ){
              if( $scope.frGroupList[i].id == faceInfo.group_list[j].id ){
                $scope.selectedGroupList.push( angular.copy(faceInfo.group_list[j]) );
              }
            }
          }
        }

      }

      
      function _make_group_id_list(){
        var list = "";
        
        for( var i=0; i < $scope.selectedGroupList.length; i++ ){
          list += $scope.selectedGroupList[i].id+",";
        }
        if( list.length > 0 ){
          list = list.substr(0, list.length-1);
        }

        return list;
      }

      var _make_selectable_group_list = function( groupList ){
        $scope.frGroupList = new Array();
        var tmpGroupArr = angular.copy( groupList ); 
        for( var i = 0 ; i < tmpGroupArr.length; i++ ){

          if ( !tmpGroupArr[i].is_default_option ){
            $scope.frGroupList.push( tmpGroupArr[i] );
          }

        }
      }

      $scope.addFrGroup = function( groupName ) {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/fr_group_add";
        var current_ch = $scope.current_fr_db_ch;
        var msg = "The new group is added and all the selected groups are initialized.\nPlease select group again.";
        var params = {
          "aibox": {
            "addr": $scope.data.aibox[current_ch].addr,
            "name": groupName
          }
        }

        noticeModal.show("NOTICE", msg, "sm", function(){
          waitModal.show();

          httpModule.post(url+"?"+timestamp+rand, params)
          .then(function(response) {
            // $scope.frGroupList reference SetupCameraAnalysisCtrl.frGroupList and this Modal group list
            $rootScope.$broadcast("analysis.fr.add_group");
            waitModal.hide();
          }, function(error) {
            // console.log(error);
            noticeModal.show("NOTICE", "Failed to add group.", "sm");
            waitModal.hide();
          })
        });
      };

      $scope.$on("analysis.fr.refresh_group", function(evt, groupList ){
        _make_selectable_group_list(groupList);
      });
      
      $scope.onFileSelect = function($file) {
        var selectedImg = $file[0];

        var reader = new FileReader();
        if(selectedImg != undefined){
          reader.readAsDataURL(selectedImg);
          reader.onload = function() {

            $scope.faceImage = reader.result;

          }
        }
      };

      $scope.frDbFaceCapture = function() {
        var sync_date = new timeModule1();
        
        Draw.getThumbnail($scope.current_fr_db_ch, sync_date)
        .then(function(response) {

          $scope.faceImage = "data:image/jpg;base64,"+response.data.data.ch.thumbnail;

        }, function(error) {
          // console.log(error);
        })
      }

      $scope.addToSelectedList = function(paramGroup) {
        for(var i = 0; i < $scope.selectedGroupList.length; i++) {

          if ( $scope.selectedGroupList[i].id == paramGroup.id ){
            noticeModal.show("NOTICE", "The same filter already exists.", "sm");
            return;
          }

        }
        $scope.selectedGroupList.push(paramGroup);
        
      };

      $scope.deleteSelectedGroup = function(  ) {
        for(var i = 0; i < $scope.selectedGroupList.length; i++) {

          if ( $scope.selectedGroupList[i].id == $scope.selectedGroup[0].id ){
            $scope.selectedGroupList.splice( i, 1);
            return;
          }

        }
      };

      function _insertFrData() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/fr_face_add";
        var faceImage = $scope.faceImage.replace("data:image/jpg;base64,", "")
                                        .replace("data:image/jpeg;base64,", "");

        waitModal.show();

        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr,
            "name": $scope.name.text,
            "memo": $scope.memo.text,
            "image": faceImage,
            "group_str": _make_group_id_list(),
            "group_cnt": $scope.selectedGroupList.length
          }
        }

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          waitModal.hide();
          if(response.data.data.aibox == undefined || response.data.data.aibox == null) {return false;}
          noticeModal.show("NOTICE", "Registered new face information.", "sm", function() {
            $rootScope.$broadcast("analysis.fr.update");
            $modalInstance.close();
          });
          
        }, function(error) {
          // console.log(error);
          waitModal.hide();
          noticeModal.show("NOTICE", "Failed to register face information.", "sm");
        })
      }

      function _modifyFrData() {
        var url = "camera/analysis/update_fr_data";
        var faceImage = $scope.faceImage.replace("data:image/jpg;base64,", "")
                               .replace("data:image/jpeg;base64,", "");

        waitModal.show();

        

        var params = {
          "fr_data": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr,

            "id" : $scope.id,
            "name": $scope.name.text,
            "memo": $scope.memo.text,
            "image": faceImage,

            "group_id_list": _make_group_id_list()
          }
        }

        httpModule.put(url, params)
        .then(function(response) {
          waitModal.hide();
          noticeModal.show("NOTICE", "Registered the edited face information.", "sm", function() {
            $rootScope.$broadcast("analysis.fr.update");
            $modalInstance.close();
          });
          
        }, function(error) {
          waitModal.hide();
          // console.log(error);
          noticeModal.show("NOTICE", "Failed to register face information.", "sm");
        })
      }

      $scope.ok = function () {
        if($scope.faceImage == "" || $scope.faceImage == undefined || $scope.faceImage == null) {
          noticeModal.show("NOTICE", 'Please register a face photo.', "sm");
          return;
        } else if($scope.name.text == "" || $scope.name.text == undefined || $scope.name.text == null) {
          noticeModal.show("NOTICE", 'Please enter a name to register with the face photo.', "sm");
          return;
        } else {
          operation();
        }
      };
  
      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };

      init();
      
    })
    .controller('addFacesCtrl', function ($scope, $rootScope, $modalInstance, noticeModal, httpModule, timeModule1, Draw, waitModal, modalCallParam) {
      var selectedImg = "";
      $scope.addFacesImageSrc = "";
      $scope.faceAddName = "";
      $scope.faceAddMemo = "";
      $scope.frAddFacesGroupList.length = 0;
      $scope.frGroupList = null;


      var _make_selectable_group_list = function( groupList ){
        $scope.frGroupList = new Array();
        var tmpGroupArr = angular.copy( groupList ); 
        for( var i = 0 ; i < tmpGroupArr.length; i++ ){

          if ( !tmpGroupArr[i].is_default_option ){
            $scope.frGroupList.push( tmpGroupArr[i] );
          }

        }
      }
      _make_selectable_group_list(modalCallParam.groupList);

      $scope.addFrGroup = function( groupName ) {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/fr_group_add";
        var current_ch = $scope.current_fr_db_ch;
        var msg = "The new group is added and all the selected groups are initialized.\nPlease select group again.";
        var params = {
          "aibox": {
            "addr": $scope.data.aibox[current_ch].addr,
            "name": groupName
          }
        }


        noticeModal.show("NOTICE", msg, "sm", function(){
          waitModal.show();

          httpModule.post(url+"?"+timestamp+rand, params)
          .then(function(response) {
            // $scope.frGroupList reference SetupCameraAnalysisCtrl.frGroupList and this Modal group list
            $rootScope.$broadcast("analysis.fr.add_group");
          }, function(error) {
            // console.log(error);
            noticeModal.show("NOTICE", "Failed to add group.", "sm");
            waitModal.hide();
          })
        });
      };

      $scope.$on("analysis.fr.refresh_group", function(evt, groupList ){
        _make_selectable_group_list(groupList);
        waitModal.hide();
      });
      
      function _fr_face_add() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/fr_face_add";
        var current_ch = $scope.current_fr_db_ch;
        var group_str = "";
        var selectedImgUrl = "";
        var group_cnt = 0;
        var index = 0;

        waitModal.show();

        selectedImgUrl = $scope.addFacesImageSrc.replace("data:image/jpg;base64,", "");
        selectedImgUrl = $scope.addFacesImageSrc.replace("data:image/jpeg;base64,", "");

        for(var i = 0; i < $scope.frAddFacesGroupList.length; i++) {
          // var index = $scope.frGroupList[i].name.indexOf($scope.frAddFacesGroupList[i]);
          for(var j = 0; j < $scope.frGroupList.length; j++) {
            if($scope.frGroupList[j].name.indexOf($scope.frAddFacesGroupList[i]) >= 0) {
              // index = j;
              if(i == 0) {
                group_str += $scope.frGroupList[j].id.toString();
              } else {
                group_str += ("," + $scope.frGroupList[j].id.toString());
              }
            }
          }
          
          group_cnt++;
        }

        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr,
            "name": $scope.faceAddName,
            "image": selectedImgUrl,
            "group_str": group_str,
            "group_cnt": group_cnt
          }
        }

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          if(response.data.data.aibox == undefined || response.data.data.aibox == null) {return false;}
          noticeModal.show("NOTICE", "Registered new face information.", "sm", function() {
            $rootScope.$broadcast("analysis.fr.update");
          });
          
        }, function(error) {
          // console.log(error);
          noticeModal.show("NOTICE", "Failed to register face information.", "sm");
        })
      }

      $scope.onFileSelect = function($file) {
        selectedImg = $file[0];
        var reader = new FileReader();
        if(selectedImg != undefined){
          reader.readAsDataURL(selectedImg);
          reader.onload = function() {
            // console.log("reader.result2 : " + reader.result);
            $scope.addFacesImageSrc = reader.result;
            document.getElementById('facePreview').src = reader.result;
          }
        }
      };

      $scope.addFrAddFacesGroupFilter = function(paramObject) {
        if($scope.frAddFacesGroupList.indexOf(paramObject.name) >= 0) {
          noticeModal.show("NOTICE", "The same filter already exists.", "sm");
        } else {
          $scope.frAddFacesGroupList.push(paramObject.name);
        }
      };

      $scope.delFrAddFacesGroupFilter = function(paramGroups) {
        for(var i = 0; i < paramGroups.length; i++) {
          $scope.frAddFacesGroupList.splice($scope.frAddFacesGroupList.indexOf(paramGroups[i]), 1);
        }
      };

      $scope.frDbFaceCapture = function() {
        var sync_date = new timeModule1();
        
        Draw.getThumbnail($scope.current_fr_db_ch, sync_date)
        .then(function(response) {
          // console.log(response);
          document.getElementById('facePreview').src = "data:image/jpg;base64," + response.data.data.ch.thumbnail;
          $scope.addFacesImageSrc = response.data.data.ch.thumbnail;
        }, function(error) {
          // console.log(error);
        })
      }

      $scope.ok = function () {
        if($scope.addFacesImageSrc == "" || $scope.addFacesImageSrc == undefined || $scope.addFacesImageSrc == null) {
          noticeModal.show("NOTICE", 'Please register a face photo.', "sm");
          return;
        } else if($scope.faceAddName == "" || $scope.faceAddName == undefined || $scope.faceAddName == null) {
          noticeModal.show("NOTICE", 'Please enter a name to register with the face photo.', "sm");
          return;
        } else {
          _fr_face_add();
        }

        $modalInstance.close();
      };
  
      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };
      
    })
    .controller('editFacesCtrl', function ($scope, $rootScope,  $modalInstance, noticeModal, httpModule, waitModal, Draw, modalCallParam) {
      
      $scope.faceInfo = angular.copy( modalCallParam.faceInfo );
      $scope.frGroupList = null;;
      var origSelectedGroupList = angular.copy( $scope.faceInfo.group_list );
      $scope.frEditFacesGroupList = angular.copy( $scope.faceInfo.group_list );
      
      var _make_selectable_group_list = function( groupList ){
        $scope.frGroupList = new Array();
        var tmpGroupArr = angular.copy( groupList ); 
        for( var i = 0 ; i < tmpGroupArr.length; i++ ){

          if ( !tmpGroupArr[i].is_default_option ){
            $scope.frGroupList.push( tmpGroupArr[i] );
          }

        }
      }

      _make_selectable_group_list(modalCallParam.groupList);



      function _do_bind_method( url, params ){
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var current_ch = $scope.current_fr_db_ch;

        if(paramGroups == "") {
          return false;
        }

        var params = {
          "aibox": {
            "addr": $scope.data.aibox[current_ch].addr,
            "face_id": $scope.faceInfo.id,
            "group_str": params.group_str,
            "group_cnt": params.group_count,
          }
        }

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          if( params.callback ){
            if( params.callback.success ){
              params.callback.success( response );
            }
          }
        }, function(error) {
          if( params.callback ){
            if( params.callback.fail ){
              params.callback.fail( error );
            }
          }
        })
      }

      function _get_difference_attr_list( total_arr, delete_arr, compare_attr ){
        // total set - delete set => diffrence attr list
        var ret = {list : "", count : 0};
        var attr = compare_attr;

        for( var i = 0 ; i < total_arr.length; i++ ){
          for( var j = 0 ; j < delete_arr.length; j++ ){
            if ( delete_arr[j][attr] == total_arr[i][attr] ){
              break;
            }
          }

          if( j == delete_arr.length ){
            ret.list += total_arr[i][attr]+",";
            ret.count++;
          }
        }

        if( ret.count > 0 ){
          ret.list = ret.list.substr( 0, ret.list.length-1 );
        }

        return ret;
      }

      function _selected_group_bind() {
        var ret = {};

        //make binded group id list : Not in original group list
        ret = _get_difference_attr_list($scope.frEditFacesGroupList, origSelectedGroupList, "id");
        _group_bind(ret.list, ret.count);

        //make unbinded group id list : Not in selected group list
        ret = _get_difference_attr_list(origSelectedGroupList, $scope.frEditFacesGroupList, "id");
        _group_unbind(ret.list, ret.count);
      }

      
      function _group_bind(paramGroups, paramCount) {
        _do_bind_method( "camera/analysis/fr_group_bind", 
        {
          group_list : paramGroups,
          group_count : paramCount,
          callback : {
            success : function( res ) {

            },
            error : function( error ){

            }
          }
        });
      }

      function _group_unbind(paramGroups, paramCount) {
        _do_bind_method( "camera/analysis/fr_group_unbind", 
        {
          group_list : paramGroups,
          group_count : paramCount,
          callback : {
            success : function( res ) {

            },
            error : function( error ){

            }
          }
        });
      }


      $scope.addFrGroup = function( groupName ) {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/fr_group_add";
        var current_ch = $scope.current_fr_db_ch;
        var msg = "The new group is added and all the selected groups are initialized.\nPlease select group again.";
        var params = {
          "aibox": {
            "addr": $scope.data.aibox[current_ch].addr,
            "name": groupName
          }
        }

        noticeModal.show("NOTICE", msg, "sm", function(){
          waitModal.show();

          httpModule.post(url+"?"+timestamp+rand, params)
          .then(function(response) {
            // $scope.frGroupList reference SetupCameraAnalysisCtrl.frGroupList and this Modal group list
            $rootScope.$broadcast("analysis.fr.add_group");
          }, function(error) {
            // console.log(error);
            noticeModal.show("NOTICE", "Failed to add group.", "sm");
            waitModal.hide();
          })
        });
      };

      $scope.$on("analysis.fr.refresh_group", function(evt, groupList ){
        _make_selectable_group_list(groupList);
      });

      
      function _fr_face_edit() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/fr_face_modify";
        var current_ch = $scope.current_fr_db_ch;
        var faceImage = $scope.faceInfo.faceImage.replace("data:image/jpg;base64,", "")
                                        .replace("data:image/jpeg;base64,", "");
        
        var ret = {};
        var bind_group_str = "";
        var unbind_group_str = "";

        //make binded group id list : Only in selected group list
        ret = _get_difference_attr_list($scope.frEditFacesGroupList, origSelectedGroupList, "id");
        bind_group_str  = ret.list;

        //make unbinded group id list : Only in original group list
        ret = _get_difference_attr_list(origSelectedGroupList, $scope.frEditFacesGroupList, "id");
        unbind_group_str = ret.list;
        
        var params = {
          "aibox": {
            "ch": current_ch,
            "addr": $scope.data.aibox[current_ch].addr,
            "name": $scope.faceInfo.name,
            "memo": $scope.faceInfo.memo,
            "image": faceImage,
            "face_id": $scope.faceInfo.id,
            "unbind_group_str" : unbind_group_str,
            "bind_group_str" : bind_group_str
          }
        }

        waitModal.show();

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) { // edit todo
          noticeModal.show("NOTICE", "Registered the edited face information.", "sm", function() {
            $rootScope.$broadcast("analysis.fr.update");
            $modalInstance.close();
          });
        }, function(error) {
          // console.log(error);
          noticeModal.show("NOTICE", "Failed to register face information.", "sm");
        })
      }

      $scope.onFileSelect = function($file) {
        var selectedImg = $file[0];
        var reader = new FileReader();
        if(selectedImg != undefined){
          reader.readAsDataURL(selectedImg);
          reader.onload = function() {
            // console.log("reader.result2 : " + reader.result);
            $scope.faceInfo.faceImage = reader.result;
          }
        }
      };

      $scope.frDbFaceCapture = function() {
        var sync_date = new timeModule1();
        
        Draw.getThumbnail($scope.current_fr_db_ch, sync_date)
        .then(function(response) {
          // console.log(response);
          $scope.faceInfo.faceImage = "data:image/jpg;base64," + response.data.data.ch.thumbnail;
          
        }, function(error) {
          // console.log(error);
        })
      }

      $scope.addFrEditFacesGroupFilter = function(paramObject) {
        var exists = false;
        for(var i = 0; i < $scope.frEditFacesGroupList.length; i++) {
          if(paramObject.id == $scope.frEditFacesGroupList[i].id) {
            noticeModal.show("NOTICE", "The same filter already exists.", "sm");
            exists = true;
            break;
          }
        }

        if(!exists)
        $scope.frEditFacesGroupList.push({
          id: paramObject.id,
          name: paramObject.name
        });
      };

      $scope.delFrEditFacesGroupFilter = function(paramGroups) {
        for(var i = 0; i < paramGroups.length; i++) {
          for(var j = 0; j < $scope.frEditFacesGroupList.length; j++) {
            if(paramGroups[i] == $scope.frEditFacesGroupList[j].id) {
              $scope.frEditFacesGroupList.splice(j,1);
            }
          }
        }
      };

      $scope.ok = function () {
        if($scope.faceInfo.name == "" || $scope.faceInfo.name == undefined || $scope.faceInfo.name == null) {
          noticeModal.show("NOTICE", 'Please Input your name', "sm");
          return;
        } else {
          _fr_face_edit();
        }

      };
  
      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };
      
    })
    .controller('multipleUploadFrdataCtrl', function ($scope, $modalInstance, infoModule, Upload, callAfterRendering) {
      var selectedImg = "";

      $scope.onMultipleFileSelect = function($file) {
        var files = $file;
        var validFiles = [];
        for(var file_cnt = 0; file_cnt < files.length; file_cnt++ ) {
          // console.log("file_cnt" + file_cnt);
          selectedImg = files[file_cnt];
          var type = selectedImg.type.split('/')[1];
          if(type == 'jpeg' || type == 'jpg' || type == 'bmp') {
            validFiles.push(selectedImg);
            // console.log(validFiles);
          } 
        }
        
        for(var file_cnt = 0; file_cnt < validFiles.length; file_cnt++ ) {
          callAfterRendering.apply($scope, function() {
            $scope.setFrPreview(validFiles, file_cnt);
          });
        }
      };

      $scope.setFrPreview = function(validFiles, file_cnt) {
        var selectedImg = "";
        var reader = new FileReader();
        // for(var file_cnt = 0; file_cnt < validFiles.length; file_cnt++ ) {
          // console.log("validfile_cnt" + file_cnt);
          var param_canvas = document.getElementById("aiFrPreview"+file_cnt);
          var context = param_canvas.getContext("2d");
          selectedImg = validFiles[file_cnt];
          // if(file_cnt != 0) {
          //   setTimeout(function() {
          //     reader.readAsDataURL(selectedImg);
          //   },1000);
          // } else {
            reader.readAsDataURL(selectedImg);
          // }
          reader.onload = function() {
            // document.getElementById('aiFrPreview'+file_cnt).src = reader.result;
            // console.log(reader.result);
            param_canvas.style.background="url("+reader.result+")";
            // console.log(param_canvas.style.background);
            param_canvas.style.backgroundSize = "100% 100%";
            // console.log(param_canvas.style.backgroundSize);
            context.clearRect(0, 0, param_canvas.width, param_canvas.height);
          }
        // }
      }

      $scope.ok = function () {
        $modalInstance.close();
      };
  
      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };
      
    })
    .controller('aiboxLoginCheckCtrl', function ($scope, $modalInstance, infoModule, httpModule, noticeModal, $rootScope, modalCallParam, waitModal) {
      $scope.authId = "";
      $scope.authPw = "";

      if( typeof modalCallParam != "object" ){
        modalCallParam = {};  
      }

      function _aiboxLoginCheck() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/aibox_login_check";

        var params = {
          "aibox": {
            "id": $scope.authId,
            "pw": $scope.authPw,
            "ch": modalCallParam.ch,
          }
        }
        
        waitModal.show();
        
        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) {
          noticeModal.show("NOTICE", "Success!", "sm", function() {
            if ( typeof modalCallParam.onSuccessCallback == "function" ) { 
              modalCallParam.onSuccessCallback();
            }
          });
          waitModal.hide();
          $modalInstance.close();

        }, function(error) {
          // console.log(error);
          noticeModal.show("NOTICE", "Fail!", "sm");
        })
      }
      
      $scope.ok = function () {
        if($scope.authId == "" || $scope.authId == undefined || $scope.authId == null) {
          noticeModal.show("NOTICE", 'Please enter a ID.', "sm");
          return;
        } else if($scope.authPw == "" || $scope.authPw == undefined || $scope.authPw == null) {
          noticeModal.show("NOTICE", 'Please enter a PASSWORD', "sm");
          return;
        } else {
          _aiboxLoginCheck();
        }
      };
  
      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };
    })
    .controller('updateLprDataCtrl', function ($scope, $rootScope, $modalInstance, $modal, noticeModal, httpModule, modalCallParam, waitModal, languageModule) {
      function _make_editable_group_model(groups){
        // make selectable group list ( except ALL, Unassigned )
        var origGroups = angular.copy( groups );
        var tmpGroup = new Array();

        for( var i=0; i<origGroups.length; i++ ){
          origGroups[i].selected = false;
          if( !origGroups[i].is_default_option ){
            tmpGroup.push(origGroups[i]);
          }
        }

        return tmpGroup;

      }
      

      function _make_group_id_list(){
        var list = "";
        
        for( var i in $scope.lprAddGroupList ){
          if( $scope.lprAddGroupList[i].selected ){
            list += $scope.lprAddGroupList[i].id+",";
          }
        }

        if( list.length > 0 ){
          list = list.substr(0, list.length-1);
        }

        return list;
      }

      function _insertLprData() {
        waitModal.show();

        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/insert_lpr_data";

        var params = {
          "lpr_data": {
            ch : modalCallParam.ch,
            text : $scope.plateNumber.text,
            owner : $scope.owner.text,
            phone : $scope.phone.text,
            memo : $scope.memo.text,
            group_id_list : _make_group_id_list(),
            expired_date : $scope.expired_date
          }
        }


        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) { 
          waitModal.hide();
          $modalInstance.close();

          noticeModal.show("NOTICE",
                            "Registered new license plate information.",
                            "sm",
                            function(){
                              $rootScope.$broadcast("analysis.lpr.add_lpr_data");
                            });
          
        }, function(error) {
          // console.log(error);
          waitModal.hide();

          noticeModal.show("NOTICE",
                            "Registration of license plate information failed.",
                            "sm");
        })
      }

      function _editLprData() {
        waitModal.show();

        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/update_lpr_data";

        var params = {
          "lpr_data": {
            ch : modalCallParam.ch,
            id : $scope.id,
            text : $scope.plateNumber.text,
            owner : $scope.owner.text,
            phone : $scope.phone.text,
            memo : $scope.memo.text,
            group_id_list : _make_group_id_list(),
            expired_date : $scope.expired_date
          }
        }


        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) { 
          waitModal.hide();
          $modalInstance.close();

          noticeModal.show("NOTICE",
                            "Registered edited license plate information.",
                            "sm",
                            function(){
                              $rootScope.$broadcast("analysis.lpr.edit_lpr_data");
                            });
          
        }, function(error) {
          // console.log(error);
          waitModal.hide();

          noticeModal.show("NOTICE",
                            "Registration of license plate information failed.",
                            "sm");
        })
      }

      var stringByteLength = function(s,b,i,c){ for(b=i=0;c=s.charCodeAt(i++);b+=c>>11?3:c>>7?2:1); return b }

      $scope.overCheck = function(model){
        if( model.maxlength < stringByteLength(model.text) ){
          model.text = model.text.substr(0, model.text.length - 1 );
        }
      }

      $scope.plateNumber    = {text:"",maxlength:84};
      $scope.owner          = {text:"",maxlength:84};
      $scope.phone          = {text:"",maxlength:16};
      $scope.memo           = {text:"",maxlength:84};
      $scope.expired_date   = 0;
      $scope.lprAddGroupList = _make_editable_group_model( modalCallParam.group_list );
      
      var operation = null;

      if( modalCallParam.lprInfo != null || modalCallParam.lprInfo != undefined ){
        $scope.plateNumber.text = modalCallParam.lprInfo.lp_text;
        $scope.owner.text = modalCallParam.lprInfo.owner;
        $scope.phone.text = modalCallParam.lprInfo.phone;
        $scope.memo.text = modalCallParam.lprInfo.memo;
        $scope.expired_date = modalCallParam.lprInfo.expired_date;
        $scope.id = modalCallParam.lprInfo.id;

        for ( var i in $scope.lprAddGroupList ){
          for( var j in modalCallParam.lprInfo.groups ){
            if ( modalCallParam.lprInfo.groups[j].id == $scope.lprAddGroupList[i].id ){
              $scope.lprAddGroupList[i].selected = true;
              break;
            }
          }
        }
        operation = _editLprData;
        $scope.modal_title = languageModule.getString("EDIT LICENSE PLATE");
        
      }else{
        operation = _insertLprData;
        $scope.modal_title = languageModule.getString("ADD LICENSE PLATE");
      }

      $scope.ok = function () {
        if( $scope.plateNumber != undefined && $scope.plateNumber != null && $scope.plateNumber.text.trim() == "" ) {
          noticeModal.show("NOTICE", 'Please enter a plate number.', "sm");
          return;
        } 

        operation();
      };
  
      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };
      
      $scope.openNewGroupModal = function(){
        $modal.open({
          animation: $scope.animationsEnabled,
          scope: $scope,
          templateUrl: "views/modal/analytics/add_new_lpr_group.html",
          controller: "addNewLprGroupCtrl",
          size : "sm",
          backdrop : 'static',
          keyboard : true,
          resolve: {
            ch: function() {
              return modalCallParam.ch;
            }
          }
        })
      }

      $scope.$on("analysis.lpr.refresh_group", function(e, groups){
        var tmpGroups = _make_editable_group_model( groups );

        for (var i in tmpGroups ){
          for( var j in $scope.lprAddGroupList ) {
            if( $scope.lprAddGroupList[j].id == tmpGroups[i].id ){
              tmpGroups[i].selected = $scope.lprAddGroupList[j].selected;
              break;
            }
          }
        }

        $scope.lprAddGroupList = tmpGroups;
      })
    })
    .controller('addNewLprGroupCtrl', function( $scope, $rootScope,$modalInstance, ch , httpModule, noticeModal, waitModal){
      $scope.groupName = "";

      function _insertNewGroup() {
        waitModal.show();

        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "camera/analysis/add_lpr_group";

        var params = {
          "lpr_group": {
            ch : ch,
            group_name : $scope.groupName
          }
        }

        httpModule.post(url+"?"+timestamp+rand, params)
        .then(function(response) { 
          waitModal.hide();
          $modalInstance.dismiss('cancel');

          noticeModal.show("NOTICE",
                            "Registered new license plate information.",
                            "sm",
                            function(){
                              $rootScope.$broadcast("analysis.lpr.add_group");
                            });
          
          
        }, function(error) {
          // console.log(error);
          waitModal.hide();

          noticeModal.show("NOTICE",
                            "Registration of license plate information failed.",
                            "sm");
        })
      }

      $scope.ok = function(){
        _insertNewGroup();
      }

      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };
    })
    .controller('multipleUploadLprdataCtrl', function( $scope, $rootScope,$modalInstance, httpModule, languageModule, noticeModal, waitModal, Upload, modalCallParam){
      var ch = modalCallParam.ch;

      $scope.example_data = new Array();
      var selectedFile = null;

      var initExample = function(){
        var url = "camera/analysis/lpr_bulk_example_data";
        var params = {
          example_data : {
            langauge : cookieModule.getCookie("Language")
          }
        }
        httpModule.put(url , params)
        .then(
          function(data){
            var tmp_data = data.data.data.example_data;

            for( var i = 0; i < tmp_data.size; i++ ){
              $scope.example_data.push(tmp_data[i]);
            }

          },
          function(error){
            console.log(error);
          }
        );
      }

      function _bulk_upload(){
  
        if( selectedFile !== undefined){
          $scope.upload = Upload.upload({
            url: '/upload', 
            method: 'POST',
            file: selectedFile,
            data : {
            },
            fileFormDataName : 'fileField1'
          }).then(
            function( res ){
            var params = {
              "lpr_data" : {
                "ch" : ch,
                "filepath" : res.data.file0
              }
            }

            httpModule.put("camera/analysis/lpr_bulk_upload", params)
            .then(function(data){ 
              noticeModal.show("NOTICE", 
              "Bulk upload complete.",
              "sm", 
              function () {
                $modalInstance.close();
                $rootScope.$broadcast("analysis.lpr.bulk_upload");
              }
            );

            },function(error){
              noticeModal.show("ERROR", "Bulk upload fail.", "sm");
            })


  
          },function( res ) {
            $scope.disable = false;
            if( res.status == 413 ){
              $scope.errmsg = "Uploaded file size checking Error.";
              $scope.errmsg_2 = "Uploaded file size too big.";
            }else{
              $scope.errmsg = "File Upload fail!";
  
            }
  
          },function( evt ){
            $scope.progressbar = ( evt.loaded / evt.total ) * 100;
          });
        }
      }

      $scope.ok = function(){
        _bulk_upload();
      }


      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };

      $scope.onFileSelect = function($files){
        selectedFile = $files[0];
      }

      initExample();
    });
