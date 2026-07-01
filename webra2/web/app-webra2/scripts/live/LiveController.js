/**
 *  LiveController.js
 */

'use strict';

angular.module('webra.live', [
  'webra.module.browser',
  'webra.widget.ptz',
  'webra.widget.notification',
  'webra.widget.toolbar',
  'webra.widget.player.activex',
  'webra.widget.player.jpeg',
  'webra.widget.player.embedded',
  'webra.widget.player.value',
  'webra.live.rightPanel.timeline',
  'webra.widget.alarm',
  'webra.module.cookie',
  'webra.widget.player.jpeg',
  'webra.module.login',
  'webra.module.callAfterRendering',
  'webra.modal.notice',
  'webra.modal.aibox_connection_info'
  ])
  .controller('LiveCtrl',
    function ($scope, $rootScope, $routeParams, $timeout, $modal,browserModule, httpModule, notificationWidget, $location, activexWidget, cookieModule, loginModule, infoModule, callAfterRendering, scmModule, noticeModal, aiboxConnectionInfoModal, PLAYER_TYPE) {
      $scope.xmlFetchInterval = null;
      $scope.playerType = PLAYER_TYPE; 
      $scope.isSupportNonActivex = browserModule.isNonActivexSupportBrowser();
        
      //global value
      var ANALYSISTYPE_NONE = 0;
      var ANALYSISTYPE_AI_BOX = 1;
      var ANALYSISTYPE_AI_CAMERA = 2;
      var ANALYSISTYPE_BUILT_IN = 3;
      var ANALYSISTYPE_CLASSIC_VA = 4;

      var fisheyeInterval = null;

      // subscribe broadcast message 

      var aiboxConnectionInfoModalInstance = null;
      var supported_va = infoModule.supported_va;

      $scope.showDetailAiboxConnectionInfo = function(){
        if( aiboxConnectionInfoModalInstance == null ){
          aiboxConnectionInfoModalInstance = aiboxConnectionInfoModal.show(function(){
            /*ok callback*/
            $scope.showPlayer();
            aiboxConnectionInfoModalInstance = null;
          });
        }
      };

      $scope.$on('player:layout:changeChannel', function(event, data) {
        var current_channel = $rootScope.watcherchannel;

        clearInterval(fisheyeInterval);
        // if ($scope.xmlFetchInterval != null) {
        //   clearInterval($scope.xmlFetchInterval);
        // }

        $scope.isFisheyeCam = activexWidget.isSupportFisheyeChannel(data);
        if($scope.isFisheyeCam) {
          $scope.default_view = cookieModule.getCookie("fisheyeViewType" + current_channel) == undefined ?
                              infoModule.data.data[current_channel].default_view
                              : cookieModule.getCookie("fisheyeViewType" + current_channel);
          $scope.ChangeViewType($scope.default_view);
        }

      });

      $rootScope.$on('player:change_view_event_1ch', function(event, data) {
        $scope.isFisheyeCam = activexWidget.isSupportFisheyeChannel(data);
        if($scope.isFisheyeCam) {
          $scope.default_view = cookieModule.getCookie("fisheyeViewType" + $rootScope.watcherchannel) == undefined ?
                              infoModule.data.data[$rootScope.watcherchannel].default_view
                              : cookieModule.getCookie("fisheyeViewType" + $rootScope.watcherchannel);
          setTimeout(function() {
            $scope.ChangeViewType($scope.default_view);
          }, 1000);
        }
      });

      $scope.$on('system:analysistype:changed', function(event) {
        // _getNextRuleData(0);
      });

      $scope.$on('player:playback:exit', function(event, data) {
        $scope.viewmode = 'live';
        loginModule.unlockAutoLogout();
      });

      $scope.$on('player:playback:play', function(event, data) {
        if(browserModule.isIE() || browserModule.isNonActivexSupportBrowser()) {
          $scope.viewmode = 'playback';
          loginModule.lockAutoLogout();
        }
      });

      $scope.$on('$locationChangeStart', function(event) {
        loginModule.unlockAutoLogout();
        if ($scope.xmlFetchInterval != null) {
          clearInterval($scope.xmlFetchInterval);
        }
      });

      $scope.$on('$locationChangeSuccess', function(event) {
        $location.search('playback', null);
      });

      $scope.$on('user:permission:ptz', function(event, data) {
        if(data) {
          if($scope.showLeftMenu == 'show') {
            $scope.showLeftMenu = 'hide';
          }
          $scope.showLeftMenuToggleButton = false;
        }
        else {
          $scope.showLeftMenuToggleButton = true;
        }
      });

      $scope.$on('Sensor_cam_notification', function(event, data) {
        if(data.scm_sensor != undefined){
          if(data.scm_sensor.indexOf("1") != -1) {
            $scope.alarmBtnManager(1);
          }
        }
      });

      $scope.$on('Alarm_cam_notification', function(event, data) {
        if(data.scm_alarm != undefined){
          if(data.scm_alarm.indexOf("1") != -1) {
            $scope.alarmBtnManager(1);
          }
        }
      });

      $scope.$on('Motion_notification', function(event, data) {
        if(data.scm_motion != undefined){
          if(data.scm_motion.indexOf("1") != -1) {
            $scope.alarmBtnManager(1);
          }
        }
      });

      $scope.$on('Tamper_notification', function(event, data) {
      });

      $scope.$on('Vloss_notification', function(event, data) {
        if(data.scm_vloss != undefined){
          if(data.scm_vloss.indexOf("1") != -1) {
            $scope.alarmBtnManager(1);
          }
        }
      });

      $scope.$on('SessionList', function(event, data) {
        var session = new Array();
        for( var i = 0 ; i < data.session_list.session_cnt ; i++ ) {
          session.push(data.session_list['user'+i]);
        }

        if(session.length)
          $scope.sessionBtnManager(1);
        else
          $scope.sessionBtnManager(0);
      });

      //inner function

      //_getNextRuleData is recursive function.
      //_getNextRuleData() and _getNextRuleData(0) both get same result.
      //this function is only working on Internet Explorer.
      function _getNextRuleData(param_channel) {
        if(param_channel > infoModule.max_channel) {return false;}
        if(browserModule.isIE() == false && !$scope.isSupportNonActivex) {return false;}
        if(param_channel == undefined 
          || param_channel == null
          || isNaN(parseInt(param_channel)) == true) {
            param_channel=0;
          }

        var analysis_type = infoModule.getAnalysisType();
        var current_type = analysis_type[param_channel];

        var isAi = (current_type == ANALYSISTYPE_AI_BOX || current_type == ANALYSISTYPE_AI_CAMERA);
        var isVA = (current_type == ANALYSISTYPE_CLASSIC_VA);

        if(isAi || isVA) {
          var url="";
          var params = {};

          if(isAi) {
            url="camera/analysis/get_ai_ruledata_xml";
            params.ruleSetupData = {
              "channel": param_channel
            };
            params.rules = {
              "channel": param_channel
            }
          } else {
            url="camera/analysis/get_va_config_xml";
            params.va_config_xml = {
              "channel": param_channel
            };
          }

          httpModule.post(url, params)
                    .then(function(response) {
                      //success
                      var xml_data = "";
                      var activexAIType = 0;
                      var enable = 1;
                      var analysis_type = infoModule.getAnalysisType();
                      var current_type = analysis_type[param_channel];
                      var isAI = (current_type == ANALYSISTYPE_AI_BOX || current_type == ANALYSISTYPE_AI_CAMERA);
                      var isVA = (current_type == ANALYSISTYPE_CLASSIC_VA);
  
                      isAI ? xml_data = response.data.data.ruleSetupData.ai_config.xml_data
                          : xml_data = response.data.data.va_config_xml.va;
  
                      isVA ? activexAIType = 0
                          : activexAIType = 1;
                      
                  switch( $scope.show_player ){
                    case PLAYER_TYPE.ACTIVEX :
                      {
                        activexWidget.vca_enable(param_channel, enable);
                        activexWidget.vca_set_license(param_channel, enable, activexAIType);
                        activexWidget.vca_set_player(param_channel, xml_data);

                        if(isAI) {
                          for(var index_counter=0; index_counter<32; index_counter++) {
                            activexWidget.set_counter_data(param_channel, index_counter, response.data.data.ruleSetupData.counter[index_counter]);
                          }
                          activexWidget.vca_enable( param_channel, infoModule.nvr_rule_activation[param_channel] ? 1 : 0);
                          activexWidget.set_aibox_rule_data( param_channel, response.data.data.rules);
                        }
                      }
                      break;
                    case PLAYER_TYPE.EMBEDDED :
                      {
                        if( isAI ){
                          $rootScope.$broadcast("player.embedded.enable_rule_layer", {
                            ch : param_channel,
                            layerType : infoModule.nvr_rule_activation[param_channel] ? 0 : 1 // 0 : recorder rule , 1 : ai device rule
                          })
                          $rootScope.$broadcast("player.embedded.set_nvr_analytics_rule", {
                            ch : param_channel,
                            base64EncodedRuleSetupConfigXml : response.data.data.ruleSetupData.ai_config.xml_data,
                            counterValues : response.data.data.ruleSetupData.counter,
                            setableCounterLimit : response.data.data.ruleSetupData.limit.counter_limit,
                            setableZoneLimit : response.data.data.ruleSetupData.limit.zone_limit,
                            setableAreaPointLimit : response.data.data.ruleSetupData.limit.area_point_limit,
                            baseWidth                           : response.data.data.ruleSetupData.limit.base_width,
                            baseHeight                          : response.data.data.ruleSetupData.limit.base_height,
                            capaMaxWidth : response.data.ruleSetupData.limit.capa_max_width,
                            capaMaxHeight : response.data.ruleSetupData.limit.capa_max_height
                          })
                          $rootScope.$broadcast("player.embedded.set_aidevice_analytics_rule", {
                            ch : param_channel,
                            rule : response.data.data.rules
                          })
                        }
                      }
                      break;
                  }
                      _getNextRuleData(++param_channel);

                    }, function(error) {
                      //error
                      _getXMLData(url, params);
                      _getNextRuleData(++param_channel);

                    });
        } else {
          _getNextRuleData(++param_channel);
        }

        return true;
      }
      
      function _getRuledata() {
        var analysis_type = infoModule.getAnalysisType();
        var ai_ruledata_changed = infoModule.getAIRuleDataChanged();
        var current_channel = $rootScope.watcherchannel;
        var current_type = analysis_type[current_channel];
        var isAi = (current_type == ANALYSISTYPE_AI_BOX || current_type == ANALYSISTYPE_AI_CAMERA);
        var isVA = (current_type == ANALYSISTYPE_CLASSIC_VA);

        if ((ai_ruledata_changed & (1<<current_channel)) == 0) {
          return false; // rule data is not changed yet.
        }

        if(isAi || isVA) {
          var url="";
          var params = {};

          if(isAi) {
            url="camera/analysis/get_ai_ruledata_xml";
            params.ruleSetupData = {
              "channel": current_channel
            };
            params.rules = {
              "channel": current_channel
            }
          } else {
            url="camera/analysis/get_va_config_xml";
            params.va_config_xml = {
              "channel": current_channel
            };
          }

          _getXMLData(url, params);
        }
      }
      
      function _getXMLData(url, params){
        httpModule.post(url, params)
                  .then(function(response) {
                    //success
                    var xml_data = "";
                    var activexAIType = 0;
                    var enable = 1;
                    var analysis_type = infoModule.getAnalysisType();
                    var current_channel = $rootScope.watcherchannel;
                    var current_type = analysis_type[current_channel];
                    var isAI = (current_type == ANALYSISTYPE_AI_BOX || current_type == ANALYSISTYPE_AI_CAMERA);
                    var isVA = (current_type == ANALYSISTYPE_CLASSIC_VA);

                    isAI ? xml_data = response.data.data.ruleSetupData.ai_config.xml_data
                         : xml_data = response.data.data.va_config_xml.va;

                    isVA ? activexAIType = 0
                         : activexAIType = 1;
                    
                    activexWidget.vca_enable(current_channel, enable);
                    activexWidget.vca_set_license(current_channel, enable, activexAIType);
                    activexWidget.vca_set_player(current_channel, xml_data);
                  }, function(error) {
                    //error
                    $timeout(function(){
                      _getXMLData(url, params)
                    }, 3000);
                  });
      }

      function _callback_aibox_rule_change(data){
        var rules = data.data;

        if( rules.status < 0 ){
          return;
        }
        /*
          {
            "count" : 3, // list size 
            "0" : { // Rule index
              "name" : "RuleName", // Rule Title
              "event_type" : "LPR", // AIBox setting rule event type
              "points" : { // Rule draw point list
                "0" : { "x" : 0.xxx, "y" : 0.yyyy }, 
                "1" : { "x" : 0.xxx, "y" : 0.yyyy }, 
                ...
                "lastPointIdx" : same point 0  // Last point same first point
              }
            }
            ...
          }
          */
        

        switch( $scope.show_player ){
          case PLAYER_TYPE.ACTIVEX :
            for( var ch = 0 ; ch < infoModule.max_channel; ch++ ){
              if( rules[ch] != null ){
                activexWidget.set_aibox_rule_data( ch, rules[ch] );
              }
            }
          break;
          case PLAYER_TYPE.EMBEDDED :
            for( var ch = 0 ; ch < infoModule.max_channel; ch++ ){
              if( rules[ch] != null ){
                $rootScope.$broadcast( "player.embedded.set_aibox_analytics_rule", {
                  ch : ch,
                  rule : rules[ch]
                })
              }
            }
            break;
          }
        }

      $scope.init = function(){ //init start
        cookieModule.initCookie();
        $scope.supportAnalysisType = infoModule.supported_va;
        $scope.supportFisheyeMenu = ( infoModule.vendor.indexOf("VIDECON") < 0 && infoModule.getModelName().indexOf("M4") >= 0 && infoModule.max_channel == 16 ) ? true : false;
        $scope.showLeftMenuToggleButton = false;
        $scope.showRightMenu = 'show';
        $scope.showStreamMenu = 'hide';
        $scope.viewplayer = 'liveActivex';
        $scope.browserIE = browserModule.isIE();
        $scope.LeftShowDiv='ptz_article';
        $scope.default_view = cookieModule.getCookie("fisheyeViewType" + $rootScope.watcherchannel) == undefined ?
                              infoModule.data.data[$rootScope.watcherchannel].default_view
                              : cookieModule.getCookie("fisheyeViewType" + $rootScope.watcherchannel);
        $scope.isFisheyeCam = activexWidget.isSupportFisheyeChannel(0);
        $scope.isSupportedAibox = supported_va.is_supported_aibox;
        // $scope.isFisheyeCam = [];
        // $scope.isFisheyeCam = activexWidget.isSupportFisheyeChannel($rootScope.watcherchannel);
        if(browserModule.isIE() || browserModule.isNonActivexSupportBrowser()){
          $scope.player = 'ax';

          $scope.xmlFetchInterval = setInterval(function(){
            _getRuledata();
          }, 5000);
        } else {
          $scope.player = 'vlc';
        }

        $scope.viewmode = 'live';

        fisheyeInterval = setInterval(function() {
          $scope.isFisheyeCam = activexWidget.isSupportFisheyeChannel(0);
          // console.log("interval");
          if(window.location.hash.indexOf("/live") == -1) {
            clearInterval(fisheyeInterval);
          }
        }, 1000);

        if($routeParams.playback){
          $scope.viewmode = 'playback';
          loginModule.lockAutoLogout();
        } else {
          $scope.viewmode = 'live';
        }

        // TODO
        // IE8 Timeline  bug fix
        if(browserModule.isIE()) {
          if(browserModule.getInternetExplorerVersion() == 8){
            $scope.old_ie = true;
            $scope.timeline_url = "";
          } else {
            $scope.old_ie = false;
            $scope.timeline_url = "views/live/timeline.html";
          }
        } else {
          $scope.old_ie = false;
          $scope.timeline_url = "views/live/timeline.html";
        }

        // $scope.isFisheyeCheck();

        $rootScope.$on('network_status:close', function(data){
          $scope.sessionBtnManager(3);
        });

        $scope.tool_btn_sysinfo = 'tool_btn_sysinfo_l';
        
        scmModule.unregist("INFY_AIBOX_SETUP_CHANGE_NOTIFY");
        scmModule.regist("INFY_AIBOX_SETUP_CHANGE_NOTIFY", _callback_aibox_rule_change);

        // _getNextRuleData(0);
      }; //init end

      /////////////////////////////
      ///    Player Controller
      ////////////////////////////
      $scope.initPlayer = function(){
        if(infoModule.getDevBlock()) {
          $scope.show_player = 2;
        } else {
          $scope.show_player = parseInt(cookieModule.getCookie('player'));
        }
      };

      
      $scope.showPlayer = function() {
        var current_path = $location.$$path;

        switch( $scope.show_player ){
          case 0 :
            //IE
            (current_path.indexOf('fisheye') >= 0)  ? $rootScope.$broadcast('player:show', 3)
            : $rootScope.$broadcast('player:show', 0);
            break;
          case 1 :
            //ANOTHER 
            break;
        }
        
      };

      $scope.hidePlayer = function(){
        switch( $scope.show_player ){
          case 0 :
            //IE
            $rootScope.$broadcast('player:hide');
            break;
          case 1 : 
            //ANOTHER 
            break;
        }
        
      }



      ////////////////////////////////////
      /// UI Controller 부�?
      ////////////////////////////////////

      $scope.toggleLeftMenu = function() {
        if ($scope.showLeftMenu === 'show'){
          $scope.showLeftMenu = 'hide';
        } else {
          $scope.showLeftMenu = 'show';
        }
      };

      $scope.toggleRightMenu = function() {
        if ($scope.showRightMenu === 'show'){
          $scope.showRightMenu = 'hide';
        } else {
          $scope.showRightMenu = 'show';
        }
        
        callAfterRendering.apply($scope, function(){
          $rootScope.$broadcast("timeline/reload");
        });
      };

      $scope.alarmBtnManager = function(on){
        var img_type;

        if(parseInt(on) == 1) {
          $scope.tool_btn_alarm = "tool_btn_alarm_l_on2";
        } else if(parseInt(on) == 2) {
          //mouse click
          $scope.tool_btn_alarm = "tool_btn_alarm_l_off";
          $scope.RightShowDiv = 'eventstatus';
          $scope.tabBtnManager('TAB_BUTTON_EVENTSTATUS','push');
        } else {
          $scope.tool_btn_alarm = "tool_btn_alarm_l_off";
        }
      };

      // $scope.isFisheyeCheck = function() {
      //   setTimeout(function() {
      //     for(var ch = 0; ch < infoModule.getMaxChannel(); ch++) {
      //       $scope.isFisheyeCam[ch] = activexWidget.isSupportFisheyeChannel(ch);
      //       console.log("ch : " + ch + $scope.isFisheyeCam[ch]);
      //     }
      //   }, 7000);
      // };

      $scope.ChangeViewType = function(default_view){
        var activex_object = document.getElementById("ActivexPlayerObject");
        cookieModule.setCookie("fisheyeViewType" + $rootScope.watcherchannel, default_view, 10000);
        activex_object.SetFisheyeParam($rootScope.watcherchannel, infoModule.data.data[$rootScope.watcherchannel].mount_mode, default_view);
      };

      $scope.sessionBtnManager = function(on){
        var img_type;

        if(parseInt(on) == 0) {
          $scope.tool_btn_session = "tool_btn_disconnect_l";
        } else if(parseInt(on) == 1) {
          $scope.tool_btn_session = "tool_btn_connect_l";
        }

        if(parseInt(on) == 1) {
          $scope.tool_btn_session = "tool_btn_connect_l";
        } else if(parseInt(on) == 0) {

          $scope.tool_btn_session = "tool_btn_disconnect_l";
        }

        if(parseInt(on) == 2 ) {
          //mouse click
          $scope.showNetworkStatusImage();
        }
        if(parseInt(on) == 3 ) {
          //closed
          $scope.hideNetworkStatusImage();
        }
      };

      $scope.systemStatusBtnManager = function(on){
        var img_type;

        //mouse click
        $scope.RightShowDiv = 'system';
        $scope.tabBtnManager('TAB_BUTTON_SYS_STATUS','push')
        
      };

      $scope.tabBtnManager = function(btn, type){
        var img_type = "";
        var img_path = "/img/tab/";
        // console.log("tabBtnManager");
        // console.log($scope.RightShowDiv);
        if($scope.RightShowDiv == undefined){
          // TODO
          // IE8 Timeline  bug fix
          if(browserModule.isIE()) {
            if(browserModule.getInternetExplorerVersion() == 8)
              $scope.RightShowDiv = 'system';
            else
              $scope.RightShowDiv = 'timeline';
          } else {
            $scope.RightShowDiv = 'timeline';
          }
        }

        switch(type) {
          case "over":
            img_type = "_s.png";
            break;
          case "push":
            img_type = "_s.png";
            break;
          case "normal":
            img_type = "_n.png";
            break;
          case "disabled":
            img_type = "_d.png";
            break;
          default:
            break;
        }

        switch(btn){
          case "TAB_BUTTON_TIMELINE" :
            $scope.TAB_BUTTON_TIMELINE = "tab_" + type + "_background";
            $scope.TAB_BUTTON_TIMELINE_IMG = img_path + "r_tab_btn_time" + img_type;
            if(type == 'push'){
              $scope.RightShowDiv = 'timeline';

              type = "normal";
              img_type ="_n.png";
              $scope.TAB_BUTTON_EVENTLOG = "tab_" + type + "_background";
              $scope.TAB_BUTTON_EVENTLOG_IMG = img_path + "r_tab_btn_log" + img_type;
              $scope.TAB_BUTTON_EVENTSTATUS = "tab_" + type + "_background";
              $scope.TAB_BUTTON_EVENTSTATUS_IMG = img_path + "r_tab_btn_eventstatus" + img_type;
              $scope.TAB_BUTTON_SYS_STATUS = "tab_" + type + "_background";
              $scope.TAB_BUTTON_SYS_STATUS_IMG = img_path + "r_tab_btn_system" + img_type;
            }
            break;

          case "TAB_BUTTON_EVENTLOG" :
            $scope.TAB_BUTTON_EVENTLOG = "tab_" + type + "_background";
            $scope.TAB_BUTTON_EVENTLOG_IMG = img_path + "r_tab_btn_log" + img_type;
            if(type == 'push'){
              $scope.RightShowDiv = 'eventlog';
              type = "normal";
              img_type ="_n.png";
              $scope.TAB_BUTTON_TIMELINE = "tab_" + type + "_background";
              $scope.TAB_BUTTON_TIMELINE_IMG = img_path + "r_tab_btn_time" + img_type;
              $scope.TAB_BUTTON_EVENTSTATUS = "tab_" + type + "_background";
              $scope.TAB_BUTTON_EVENTSTATUS_IMG = img_path + "r_tab_btn_eventstatus" + img_type;
              $scope.TAB_BUTTON_SYS_STATUS = "tab_" + type + "_background";
              $scope.TAB_BUTTON_SYS_STATUS_IMG = img_path + "r_tab_btn_system" + img_type;
            }
            break;

          case "TAB_BUTTON_EVENTSTATUS" :
            $scope.TAB_BUTTON_EVENTSTATUS = "tab_" + type + "_background";
            $scope.TAB_BUTTON_EVENTSTATUS_IMG = img_path + "r_tab_btn_eventstatus" + img_type;
            if(type == 'push'){
              $scope.RightShowDiv = 'eventstatus';
              type = "normal";
              img_type ="_n.png";
              $scope.TAB_BUTTON_TIMELINE = "tab_" + type + "_background";
              $scope.TAB_BUTTON_TIMELINE_IMG = img_path + "r_tab_btn_time" + img_type;
              $scope.TAB_BUTTON_EVENTLOG = "tab_" + type + "_background";
              $scope.TAB_BUTTON_EVENTLOG_IMG = img_path + "r_tab_btn_log" + img_type;
              $scope.TAB_BUTTON_SYS_STATUS = "tab_" + type + "_background";
              $scope.TAB_BUTTON_SYS_STATUS_IMG = img_path + "r_tab_btn_system" + img_type;
            }
            break;

          case "TAB_BUTTON_SYS_STATUS" :
            $scope.TAB_BUTTON_SYS_STATUS = "tab_" + type + "_background";
            $scope.TAB_BUTTON_SYS_STATUS_IMG = img_path + "r_tab_btn_system" + img_type;
            if(type == 'push'){
              $scope.RightShowDiv = 'system';
              type = "normal";
              img_type ="_n.png";
              $scope.TAB_BUTTON_TIMELINE = "tab_" + type + "_background";
              $scope.TAB_BUTTON_TIMELINE_IMG = img_path + "r_tab_btn_time" + img_type;
              $scope.TAB_BUTTON_EVENTLOG = "tab_" + type + "_background";
              $scope.TAB_BUTTON_EVENTLOG_IMG = img_path + "r_tab_btn_log" + img_type;
              $scope.TAB_BUTTON_EVENTSTATUS = "tab_" + type + "_background";
              $scope.TAB_BUTTON_EVENTSTATUS_IMG = img_path + "r_tab_btn_eventstatus" + img_type;
            }
            break;

          case "TAB_BUTTON_PTZ" :
            //$scope.TAB_BUTTON_PTZ = "tab_" + type + "_backgroundBtn";
            if(type == 'push'){
              $scope.LeftShowDiv = 'ptz_article';
              type = "normal";
              $scope.TAB_BUTTON_FISHEYE = "tab_" + type + "_backgroundBtn";
            }
            break;

          case "TAB_BUTTON_FISHEYE" :
          $scope.TAB_BUTTON_FISHEYE = "tab_" + type + "_backgroundBtn";
            if(type == 'push'){
              $scope.LeftShowDiv = 'fisheye_article';
              type = "normal";
              $scope.TAB_BUTTON_PTZ = "tab_" + type + "_backgroundBtn";
            }
            break;

          default:
            break;
        }

        switch($scope.RightShowDiv) {
          case 'timeline' :
            $scope.TAB_BUTTON_TIMELINE = "tab_" + "push" + "_background";
            $scope.TAB_BUTTON_TIMELINE_IMG = img_path + "r_tab_btn_time" + "_s.png";
            break;

          case 'eventlog' :
            $scope.TAB_BUTTON_EVENTLOG = "tab_" + "push" + "_background";
            $scope.TAB_BUTTON_EVENTLOG_IMG = img_path + "r_tab_btn_log" + "_s.png";
            break;

          case 'eventstatus' :
            $scope.TAB_BUTTON_EVENTSTATUS = "tab_" + "push" + "_background";
            $scope.TAB_BUTTON_EVENTSTATUS_IMG = img_path + "r_tab_btn_eventstatus" + "_s.png";
            break;

          case 'system' :
            $scope.TAB_BUTTON_SYS_STATUS = "tab_" + "push" + "_background";
            $scope.TAB_BUTTON_SYS_STATUS_IMG = img_path + "r_tab_btn_system" + "_s.png";
            break;

          default:
            break;
        }

        switch($scope.LeftShowDiv) {
          case 'ptz_article' :
            $scope.TAB_BUTTON_PTZ = "tab_" + "push" + "_backgroundBtn";
            break;

          case 'fisheye_article' :
            $scope.TAB_BUTTON_FISHEYE = "tab_" + "push" + "_backgroundBtn";
            break;

          default:
            break;
        }
      };

      $scope.showNetworkStatusImage = function(){
        $scope.hidePlayer();

        var modalInstance = $modal.open({
          animation: true,
          templateUrl: 'views/modal/network_status.html',
          controller: 'NetworkStatusController',
          backdrop : 'static',
          keyboard : false,
          size:'hg',
          resolve: {
            modal_param: function () {
              return {
                test:"test"
              };
            }
          }
        });

      }

      $scope.hideNetworkStatusImage = function(){
        $scope.showPlayer();

      }

    }

    
  ).controller('NetworkStatusController', function($scope, $rootScope, $modalInstance,httpModule, modal_param, Draw, scmModule, languageModule, infoModule){
    $scope.timeout = null;
    $scope.timerInterval = null;
    $scope.interval_time = 10000;
    $scope.error_msg = "";
    $scope.error_status = 0;
    $scope.showRemainTime = false;
    $scope.remainTime = 10;
    $scope.is_loaded = false;
    var status_canvas = null; 

    window.resultQueue = new Array();

    $scope.setErrorMsg = function(type){
      // 0 : wait
      // 1 : fail - image oversize
      // 2 : fail - dvr setup

      $scope.error_status = type;

      switch( type ){
        case 0 :
          $scope.error_msg = languageModule.getString("Please wait...") || "Please wait...";
          break;
        case 1 :
        case 2 :
          $scope.error_msg = languageModule.getString("Failed to get network status information." || "Failed to get network status information.");
          break;
        // case 2 :
        //   $scope.error_msg = languageModule.getString("NVR is not live mode.") || "NVR is not live mode.";
        //   break;
      }
    }

    $scope.setLoadingStatus = function(){
      $scope.is_loading = true;
      if( $scope.error_status == 0 ){
        $scope.showRemainTime = false;
      }else{
        $scope.showRemainTime = true;
      }
    }

    $scope.setOnloadStatus = function(){
      $scope.is_loading = false;
      $scope.showRemainTime = true;
    }

    

    $scope.clearAutoStatusInterval = function(){
      clearTimeout($scope.timeout);
      clearInterval($scope.timerInterval);
      $scope.remainTime = 10;
    }

    $scope.setAutoStatusInterval = function(){
      $scope.clearAutoStatusInterval();
      $scope.timeout = setTimeout($scope.getStatus ,$scope.interval_time);
      $scope.timerInterval = setInterval(
        function(){
          $scope.remainTime--;
        } , 1000);
    }

    $scope.getStatus = function(){
      $scope.setErrorMsg(0);
      $scope.setLoadingStatus();
      $scope.getNetworkStatusImage();
    }

    $scope.onSuccess = function(status_image){

      if ( status_canvas == null ){
        status_canvas = document.getElementById("network_status_image");
      }

      
      // var status_image = response.data.data.connection_status.status_image;

      $scope.is_loaded = true;

      Draw.drawBase64Image({
        image : status_image,
        mode : Draw.FILL_IMG,
        canvas : status_canvas,
        after_draw : function(){
          $scope.setAutoStatusInterval();
          $scope.setOnloadStatus();
        },
        draw_fail : function(){
          $scope.onFail(1);
          $scope.setLoadingStatus();
          $scope.setAutoStatusInterval();
        }
      });
    };

    $scope.onFail = function(errorCode){
      $scope.is_loaded = false;
      switch( parseInt(errorCode) ){
        case 1 :
            $scope.setErrorMsg(1);
          break;
        case 2 :
            $scope.setErrorMsg(2);
          break;
      }


      $scope.setLoadingStatus();
      $scope.setAutoStatusInterval();
    };

    
    $scope.onStatusImageReturn =  function( data ){
      switch( data.type ){
        case "IMAGE" : 
          $scope.onSuccess(data.data);
          break;
        case "ERROR" :
          $scope.onFail(data.data.error_code);
          break;
      }
      
      
    }
    
    var onRequestSuccess = function(response){
      // scmModule.regist('IRET_CAPTURE_NETWORK_MAP_SCREEN', $scope.onStatusImageReturn);
      $scope.onStatusImageReturn(response.data.data.connection_status);
      
    }

    var onRequestFail = function(){
      $scope.onFail(1);
    }

    $scope.getNetworkStatusImage = function(){
      var fcgi = "/cgi-bin/webra.fcgi",
          timestamp = new Date().getTime() + new Date().getMilliseconds(),
          rand = Math.floor(Math.random() * 10000) + 1,
          query = "network/info/connection_status";

      var url = fcgi + "?" + query + "?" + ( timestamp + rand ) ;

      httpModule.get(url)
                .then(function(response) {
                  // console.log("success");
                  onRequestSuccess(response);

                }, function(error) {
                  // console.log("fail");
                  onRequestFail();
                });
    }

    
    $scope.refresh = function(){

      $scope.clearAutoStatusInterval();
      
      $scope.setErrorMsg(0);
      $scope.setLoadingStatus();


      var fcgi = "/cgi-bin/webra.fcgi",
          timestamp = new Date().getTime() + new Date().getMilliseconds(),
          rand = Math.floor(Math.random() * 10000) + 1,
          query = "network/info/connection_status_refresh";

      var url = fcgi + "?" + query + "?" + ( timestamp + rand ) ;

      httpModule.get(url)
                .then(function(response) {
                  // console.log("success");
                  
                  onRequestSuccess(response);
                  

                }, function(error) {
                  // console.log("fail");
                  onRequestFail();
                });
    }

    $scope.close = function(){
      $scope.clearAutoStatusInterval();
      $rootScope.$broadcast('network_status:close');
      $modalInstance.dismiss('close');
    }

    $scope.init = function(){
      $scope.setErrorMsg(0);
      $scope.getStatus();

    }

    $scope.init();

  });
