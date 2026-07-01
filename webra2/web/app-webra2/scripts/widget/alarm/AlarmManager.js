'use strict';

var alarmManagerModule = angular.module('webra.widget.alarm', []);

alarmManagerModule.directive('alarmManagerButton',
                          ['$document',
                           '$compile',
                           '$rootScope',
                           'infoModule',
                           'scmModule',
                           'httpModule',
                           'browserModule',
                           'loginModule',
                           'languageModule',
  function($document, $compile, $rootScope, infoModule, scmModule, httpModule, browserModule, loginModule, languageModule) {
    return {

      restrict: 'A',
      link: function(scope, element, iAttrs, controller) {

        ////////////////////////
        /// SCM EVENT
        ////////////////////////
        var listenerLocationChangeSuccess = $rootScope.$on('$locationChangeSuccess', function(event) {
          scmModule.unregist("INFY_SENSOR_NOTIFY", INFY_SENSOR_NOTIFY);
          scmModule.unregist("INFY_ALARM_NOTIFY",  INFY_ALARM_NOTIFY);
          scmModule.unregist("INFY_MOTION_NOTIFY", INFY_MOTION_NOTIFY);
          scmModule.unregist("INFY_VLOSS_NOTIFY", INFY_VLOSS_NOTIFY);
          scmModule.unregist("INFY_AI_KEEP_ALIVE_NOTIFY", INFY_AI_KEEP_ALIVE_NOTIFY);
        });

        scope.$on('$destroy', function(){
          listenerLocationChangeSuccess();
        })

        // TODO : SENSOR / ALARM notify 관련 

        function INFY_SENSOR_NOTIFY(data) {
          var nvr_ret = bitmask_calc_nvr_sensor(data.data.param0);
          var cam_ret = bitmask_calc_cam_sensor(data.data.param1);
          refresh_sensor_cam(cam_ret);
          refresh_sensor_nvr(nvr_ret);
        }
        function INFY_ALARM_NOTIFY(data) {
          var nvr_ret = bitmask_calc_nvr_sensor(data.data.param0);
          var cam_ret = bitmask_calc_cam_sensor(data.data.param1);

          refresh_alarm_cam(cam_ret);
          refresh_alarm_nvr(nvr_ret);
        }
        function INFY_MOTION_NOTIFY(data) {
          var ret = bitmask_calc(data.data.param0);
          refresh_motion(ret);
        }
        function INFY_VLOSS_NOTIFY(data) {
          var ret = bitmask_calc(data.data.param0);
          refresh_vloss(ret);
        }
        function INFY_AI_KEEP_ALIVE_NOTIFY(data){
          var occured_ch = data.data.param0,
              prev_state = data.data.param1,
              next_state = data.data.param2,
              curr_state = next_state;

          var is_error_occured = false;
          var error_msg = "An error has occurred with the connected AI BOX.\nClick OK button to go to a page where you can view the connection status.";
          var state = 0;
          
          switch( curr_state ){
            case infoModule.aibox_trouble_status.NF_AIBOX_CONN_FAILED :
            case infoModule.aibox_trouble_status.NF_AIBOX_STREAM_CONN_FAILED :
              is_error_occured = true;
              break;
          }

          $rootScope.$broadcast('aibox:aibox_connection_info:update');


          var status = infoModule.getAiboxTroubleStatus();

          status = status.substr(0, occured_ch) + curr_state + status.substr(occured_ch+1, status.length);
          infoModule.setAiboxTroubleStatus(status);
          
          refresh_aibox_trouble(status);
        }

        function bitmask_calc(data) {
          var notify = parseInt(data);
          var tmp = "";

          for(var i=0 ; i < 32; i++ ) { // 32 is the maximum number of channels
            if(notify & ( 1 << i )) {
              tmp += "1";
            } else {
              tmp += "0";
            }
          }
          // //console.log(tmp);
          return tmp;
        };

        function bitmask_calc_nvr_sensor(data) {
          var notify = parseInt(data);
          var tmp = "";

          for(var i=0 ; i < 16; i++ ) {
            if(notify & ( 1 << i )) {
              tmp += "1";
            } else {
              tmp += "0";
            }
          }

          return tmp;
        };

        function bitmask_calc_cam_sensor(data) {
          var notify = parseInt(data);
          var tmp = "";

          for(var i=0 ; i < 32; i++ ) {
            if(notify & ( 1 << i )) {
              tmp += "1";
            } else {
              tmp += "0";
            }
          }

          return tmp;
        };

        ///////////////////////
        var init_data = function(data) {
          data = data.data;
          scope._max_channel = data.device.max_channel;
          scope._SENSOR_HI16 = data.device.sensor.SENSOR_HI16;
          scope._SENSOR_CAM = data.device.sensor.SENSOR_CAM;
          scope._SENSOR_LO16 = data.device.sensor.SENSOR_LO16;
          scope._SENSOR = data.device.sensor.SENSOR;
          scope._ALARM_LO16 = data.device.sensor.ALARM_LO16;
          scope._ALARM_HI16 = data.device.sensor.ALARM_HI16;
          scope._ALARM = data.device.sensor.ALARM;
          scope._SENSOR_DVR = data.device.sensor.SENSOR_DVR;
          scope._ALARM_CAM = data.device.sensor.ALARM_CAM;
          scope._ALARM_DVR = data.device.sensor.ALARM_DVR;

          scmModule.regist("INFY_SENSOR_NOTIFY", INFY_SENSOR_NOTIFY);
          scmModule.regist("INFY_ALARM_NOTIFY",  INFY_ALARM_NOTIFY);
          scmModule.regist("INFY_MOTION_NOTIFY", INFY_MOTION_NOTIFY);
          scmModule.regist("INFY_VLOSS_NOTIFY", INFY_VLOSS_NOTIFY);
          scmModule.regist("INFY_AI_KEEP_ALIVE_NOTIFY", INFY_AI_KEEP_ALIVE_NOTIFY);
        };

        var init_template = function() {
          if(infoModule.getInformationData() != null){
            init_data(infoModule.getInformationData());

            if(iAttrs.alarmtype == "alarm_in_cam"){
              element.html(Alarm_in_cam_template());
            }
            if(iAttrs.alarmtype == "alarm_in_nvr"){
              element.html(Alarm_in_nvr_template());
            }
            if(iAttrs.alarmtype == "alarm_out_cam"){
              element.html(Alarm_out_cam_template());
            }
            if(iAttrs.alarmtype == "alarm_out_nvr"){
              element.html(Alarm_out_nvr_template());
            }
            if(iAttrs.alarmtype == "motion"){
              element.html(Motion_template());
            }
            if(iAttrs.alarmtype == "vloss"){
              element.html(Vloss_template());
            }
            if(iAttrs.alarmtype == "aibox_trouble"){
              element.html(Aibox_trouble_template());
            }

            $compile(element.contents())(scope);
          } else {
            setTimeout(init_template, 100);
          }

        }

        init_template();


        function refresh_sensor_cam(status) {
          scope.notification_sensor_cam = {};

          if(status == undefined) {
            var tmp = infoModule.getInformationData()

            status = bitmask_calc_cam_sensor(tmp.data.device.notify.cam_sensor);
          }

          for(var i = 0 ; i < scope._SENSOR_CAM ; i ++ ) {
            if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 9) {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_sensor_cam[i] = "ch_on_ie8";
              } else {
                scope.notification_sensor_cam[i] = "ch_off_ie8";
              }
            }
            else {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_sensor_cam[i] = "ch_on";
              } else {
                scope.notification_sensor_cam[i] = "ch_off";
              }
            }
          }
        };

        function refresh_sensor_nvr(status) {
          scope.notification_sensor_nvr = {};

          if(status == undefined) {
            var tmp = infoModule.getInformationData()

            status = bitmask_calc_nvr_sensor(tmp.data.device.notify.nvr_sensor);
          }

          for(var i = 0 ; i < scope._SENSOR_DVR ; i ++ ) {
            if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 9) {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_sensor_nvr[i] = "ch_on_ie8";
              } else {
                scope.notification_sensor_nvr[i] = "ch_off_ie8";
              }
            }
            else {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_sensor_nvr[i] = "ch_on";
              } else {
                scope.notification_sensor_nvr[i] = "ch_off";
              }
            }
          }
        };

        function refresh_alarm_cam(status) {
          scope.notification_alarm_cam = {};

          if(status == undefined) {
            var tmp = infoModule.getInformationData()

            status = bitmask_calc_cam_sensor(tmp.data.device.notify.cam_alarm);
          }

          //console.log(browserModule.isIE());
          //console.log(browserModule.getInternetExplorerVersion());

          for(var i = 0 ; i < scope._ALARM_CAM ; i ++ ) {
            if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 9) {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_alarm_cam[i] = "ch_on_ie8";
              } else {
                scope.notification_alarm_cam[i] = "ch_off_ie8";
              }  
            }
            else {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_alarm_cam[i] = "ch_on";
              } else {
                scope.notification_alarm_cam[i] = "ch_off";
              }
            }
          }
        };

        function refresh_alarm_nvr(status) {
          scope.notification_alarm_nvr = {};

          if(status == undefined) {
            var tmp = infoModule.getInformationData();

            status = bitmask_calc_nvr_sensor(tmp.data.device.notify.nvr_alarm);
          }

          for(var i = 0 ; i < scope._ALARM_HI16 ; i ++ ) {
            if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 9) {
              if( status != undefined && parseInt(status[i])) {
                scope.notification_alarm_nvr[i] = "ch_on_ie8";
              } else {
                scope.notification_alarm_nvr[i] = "ch_off_ie8";
              }
            } else {
              if( status != undefined && parseInt(status[i])) {
                scope.notification_alarm_nvr[i] = "ch_on";
              } else {
                scope.notification_alarm_nvr[i] = "ch_off";
              }
            }
          }
        };

        function refresh_motion(status) {
          scope.notification_motion = {};

          if(status == undefined) {
            var tmp = infoModule.getInformationData()

            status = bitmask_calc(tmp.data.device.notify.motion);
          }

          
          if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 9) {
            for(var i = 0 ; i < scope._max_channel ; i ++ ) {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_motion[i] = "ch_on_ie8";
              } else {
                scope.notification_motion[i] = "ch_off_ie8";
              }
            }
          } else {
            for(var i = 0 ; i < scope._max_channel ; i ++ ) {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_motion[i] = "ch_on";
              } else {
                scope.notification_motion[i] = "ch_off";
              }
            }
          }

        };

        function refresh_vloss (status) {
          scope.notification_vloss = {};
          if(status == undefined) {
            var tmp = infoModule.getInformationData()

            //status = bitmask_calc(tmp.data.device.notify.vloss);
            status = tmp.data.device.notify.vloss;
          }
          if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 9) {
            for(var i = 0 ; i < scope._max_channel ; i ++ ) {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_vloss[i] = "ch_on_ie8";
              } else {
                scope.notification_vloss[i] = "ch_off_ie8";
              }
            }
          } else {
            for(var i = 0 ; i < scope._max_channel ; i ++ ) {
              if(status != undefined && parseInt(status[i])) {
                scope.notification_vloss[i] = "ch_on";
              } else {
                scope.notification_vloss[i] = "ch_off";
              }
            }
          }
        };


        function _get_on_off_aibox_trouble_status( status ){
          
          if ( status != undefined && parseInt(status) ){
            status = parseInt(status);
            switch( status ){
              case infoModule.aibox_trouble_status.NF_AIBOX_CONN_FAILED :
              case infoModule.aibox_trouble_status.NF_AIBOX_STREAM_CONN_FAILED : 
                return true;
              default : 
                return false;
            }

          }else{
            return false;
          }

        }

        scope.$on('device:aibox_trouble:update', function( event, status ){
          refresh_aibox_trouble(status);
        });


        function refresh_aibox_trouble (status) {
          scope.notification_aibox_trouble = {};
          if(status == undefined) {
            status = infoModule.getAiboxTroubleStatus();
          }
          if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 9) {
            for(var i = 0 ; i < scope._max_channel ; i ++ ) {
              if( _get_on_off_aibox_trouble_status(status[i]) ) {
                scope.notification_aibox_trouble[i] = "ch_on_ie8";
              } else {
                scope.notification_aibox_trouble[i] = "ch_off_ie8";
              }
            }
          } else {
            for(var i = 0 ; i < scope._max_channel ; i ++ ) {
              if( _get_on_off_aibox_trouble_status(status[i]) ) {
                scope.notification_aibox_trouble[i] = "ch_on";
              } else {
                scope.notification_aibox_trouble[i] = "ch_off";
              }
            }
          }
        };

        

        //////////////////////////////
        /// TEMPLATE
        //////////////////////////////
        function Alarm_in_cam_template() {
          refresh_alarm_cam();

          var tmp = "";
          tmp += "<div class='alarm-control'>";
          for( var ch=0 ; ch < scope._max_channel ; ch ++ ) {
            tmp += "<div class='alarmBtn' ng-class='notification_alarm_cam[" + ch + "]'>" + parseInt(ch+1) + "</div>";
            if((ch+1) % 8 == 0) {
              tmp += "</div>";
              tmp += "<div class='alarm-control'>";
            }
          }
          tmp += "</div>";

          return tmp;
        }

        function Alarm_in_nvr_template() {
          refresh_alarm_nvr();

          var tmp = "";

          tmp += "<div class='alarm-control'>";
          var alarm_info = infoModule.getDeviceSensor();
          for( var ch=0 ; ch < alarm_info.ALARM_HI16 ; ch ++ ) {
            tmp += "<div class='alarmBtn' ng-class='notification_alarm_nvr[" + ch + "]'>" + parseInt(ch+1) + "</div>";
            if((ch+1) % 8 == 0) {
              tmp += "</div>";
              tmp += "<div class='alarm-control'>";
            }
          }
          tmp += "</div>";

          return tmp;
        }

        scope.relay_toggle = function(ch){
          var params = {
            "relay": {
              "ch": ch
            }
          }
          if(loginModule.pageAuthCheck('EVENT') == 0) {
            httpModule.post("event/arout/relay_toggle", params)
            .error(function(result) {
              //console.log(result);
            });
          } else {
            alert(languageModule.getString("No Permission!"));
          }
        }

        function Alarm_out_cam_template() {
          refresh_alarm_cam();

          var tmp = "";

          tmp += "<div class='alarm-control'>";
          for( var ch=0 ; ch < scope._max_channel ; ch ++ ) {
            tmp += "<div ng-click='relay_toggle("+ch+")' class='alarmBtn' ng-class='notification_alarm_cam[" + ch + "]'>" + parseInt(ch+1) + "</div>";
            if((ch+1) % 8 == 0) {
              tmp += "</div>";
              tmp += "<div class='alarm-control'>";
            }
          }
          tmp += "</div>";

          return tmp;
        }

        function Alarm_out_nvr_template() {
          refresh_alarm_nvr();

          var tmp = "";

          tmp += "<div class='alarm-control'>";
          var alarm_info = infoModule.getDeviceSensor();
          for( var ch=0 ; ch < alarm_info.ALARM_DVR ; ch ++ ) {
            tmp += "<div ng-click='relay_toggle("+(ch+32)+")' class='alarmBtn' ng-class='notification_alarm_nvr[" + ch + "]'>" + parseInt(ch+1) + "</div>";
            if((ch+1) % 8 == 0) {
              tmp += "</div>";
              tmp += "<div class='alarm-control'>";
            }
          }
          tmp += "</div>";

          return tmp;
        }

        function Motion_template() {
          refresh_motion();

          var tmp = "";
          tmp += "<div class='alarm-control'>"
          for( var ch=0 ; ch < scope._max_channel ; ch ++ ) {
            tmp += "<div class='alarmBtn' ng-class='notification_motion[" + ch + "]'>" + parseInt(ch+1) + "</div>";
            if((ch+1) % 8 == 0) {
              tmp += "</div>";
              tmp += "<div class='alarm-control'>";
            }
          }
          tmp += "</div>";
          return tmp;
        }

        function Vloss_template() {
          refresh_vloss();

          var tmp = "";
          tmp += "<div class='alarm-control'>"
          for( var ch=0 ; ch < scope._max_channel ; ch ++ ) {
            tmp += "<div class='alarmBtn' ng-class='notification_vloss[" + ch + "]'>" + parseInt(ch+1) + "</div>";
            if((ch+1) % 8 == 0) {
              tmp += "</div>";
              tmp += "<div class='alarm-control'>";
            }
          }
          tmp += "</div>";

          return tmp;
        }

        function Aibox_trouble_template() {
          refresh_aibox_trouble();

          var tmp = "";
          tmp += "<div class='alarm-control'>"
          for( var ch=0 ; ch < scope._max_channel ; ch ++ ) {
            tmp += "<div class='alarmBtn' ng-class='notification_aibox_trouble[" + ch + "]'>" + parseInt(ch+1) + "</div>";
            if((ch+1) % 8 == 0) {
              tmp += "</div>";
              tmp += "<div class='alarm-control'>";
            }
          }
          tmp += "</div>";

          return tmp;
        }

        
      }
    }
  }
]);