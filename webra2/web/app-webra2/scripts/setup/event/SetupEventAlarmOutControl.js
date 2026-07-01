'use strict';

angular.module('webra.setup.event.alarmout', [
    'webra.module.info',
    'webra.module.language'
  ])
  .controller('SetupEventAlarmOutCtrl',
    function ($scope, infoModule, languageModule) {
      $scope.days = [
        {num: 0, day: languageModule.getString('SUN')},
        {num: 1, day: languageModule.getString('MON')},
        {num: 2, day: languageModule.getString('TUE')},
        {num: 3, day: languageModule.getString('WED')},
        {num: 4, day: languageModule.getString('THU')},
        {num: 5, day: languageModule.getString('FRI')},
        {num: 6, day: languageModule.getString('SAT')}
      ];
      $scope.durations = [
        {val: 0, duration: languageModule.getString('TRANSPARENT')},
        {val: 5, duration: languageModule.getString('5 SEC')},
        {val: 10, duration: languageModule.getString('10 SEC')},
        {val: 15, duration: languageModule.getString('15 SEC')},
        {val: 20, duration: languageModule.getString('20 SEC')},
        {val: 30, duration: languageModule.getString('30 SEC')},
        {val: 40, duration: languageModule.getString('40 SEC')},
        {val: 60, duration: languageModule.getString('60 SEC')},
        {val: 120, duration: languageModule.getString('120 SEC')},
        {val: 180, duration: languageModule.getString('180 SEC')},
        {val: 300, duration: languageModule.getString('300 SEC')},
        {val: 9999, duration: languageModule.getString('UNTIL KEY')}
      ];
      $scope.$on('setup:get:data', function(event, data) {
        $scope.initController(data);
      });

      $scope.aroutNVR = infoModule.getDeviceSensor();
      $scope.valid_name = false;
      $scope.today = 0;
      $scope.today_cam = 0;
      $scope.today_nvr = 0;

      $scope.initController = function(data) {
        //console.log("init View Controller - Event Alarm Out");
        $scope.chs = new Array($scope.MaxChannel);
        $scope.arout_NVR = new Array($scope.aroutNVR.ALARM_DVR);
        $scope.arout_NVR_R = infoModule.ALARM_DVR_R;
        $scope.today = $scope.today;
        $scope.today_cam = $scope.today_cam;
        $scope.today_nvr = $scope.today_nvr;
        
        $scope.schedule_data = '';
        $scope.durationmodel = {
          "cam" : 0,
          "nvr" : 0
        };
        $scope.MAX_LIMIT_CHANNEL = 32;

        for(var i = 0; i < $scope.aroutNVR.ALARM_DVR; i++){
          $scope.arout_NVR[i] = {
            name: '',
            operation: 0,
            relay: i < $scope.arout_NVR_R,
            duration: 0,
            schedule: ''
          }
          $scope.arout_NVR[i].name = $scope.data.arout['R'+(i+$scope.MAX_LIMIT_CHANNEL)].name;
          $scope.arout_NVR[i].operation = $scope.data.arout['R'+(i+$scope.MAX_LIMIT_CHANNEL)].op_type;
          $scope.arout_NVR[i].duration = $scope.data.arout['R'+(i+$scope.MAX_LIMIT_CHANNEL)].duration;
          $scope.arout_NVR[i].schedule = $scope.data.arout['R'+(i+$scope.MAX_LIMIT_CHANNEL)].sched;
        }
        for(var i = 0; i < $scope.MaxChannel; i++) {
          $scope.chs[i] = {
            name: '',
            operation: 0,
            relay: 0,
            duration: 0,
            schedule: ''
          };
          $scope.chs[i].name = $scope.data.arout['R'+i].name;
          $scope.chs[i].operation = $scope.data.arout['R'+i].op_type;
          $scope.chs[i].duration = $scope.data.arout['R'+i].duration;
          $scope.chs[i].schedule = $scope.data.arout['R'+i].sched;
        }
        $scope.getDay( $scope.today ) ;
        $scope.getDay( $scope.today_cam, "cam");
        $scope.getDay( $scope.today_nvr, "nvr");

        $scope.pageInit($scope.data);
      };

      $scope.isSupportNvrTab = function(){
        // Webra 분리기준 변경 : 1920x1080 화면을 넘어가는 경우
        if( ( $scope.aroutNVR.ALARM_DVR + $scope.MaxChannel ) > 16 ){
          return true;
        }
        else{ 
          return false 
        };
      }

      $scope.set_oper_all = function(val){
        if(val === ''){
          return;
        }else{
          for(var i = 0; i < $scope.aroutNVR.ALARM_DVR; i++){
            $scope.arout_NVR[i].operation = val;
            $scope.set_oper_nvr(i, val);
          }
        }
      };
      $scope.set_duration_all = function(type, val){
        if( type == 'cam'){
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].duration = val;
            $scope.set_duration(i, val);
          }
        }else if( type == 'nvr'){
          for(var i = 0 ; i < $scope.aroutNVR.ALARM_DVR; i++){
            $scope.arout_NVR[i].duration = val;
            $scope.set_duration_nvr(i, val);
          }
        }else{
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].duration = val;
            $scope.set_duration(i, val);
          }
          for(var i = 0 ; i < $scope.aroutNVR.ALARM_DVR; i++){
            $scope.arout_NVR[i].duration = val;
            $scope.set_duration_nvr(i, val);
          }
        }
      };
      $scope.name_check = function(ch, value) {
        var pattern = /^[a-zA-Z0-9\-\_\)\(\#\@\.\/]+$/;
        for(var i = 0; i < $scope.MaxChannel; i++){
          if(!pattern.test($scope.chs[i].name)){
            $scope.valid_name = true;
            return false;
          }
        }
        $scope.valid_name = false;
        $scope.data.arout['R'+ch].name = value;
        return true;
      }

      $scope.name_check_nvr = function(ch, value) {
        var pattern = /^[a-zA-Z0-9\-\_\)\(\#\@\.\/]+$/;
        for(var i = 0; i < $scope.aroutNVR.ALARM_DVR; i++){
          if(!pattern.test($scope.arout_NVR[i].name)){
            $scope.valid_name = true;
            return false;
          }
        }
        $scope.valid_name = false;
        $scope.data.arout['R'+(ch+$scope.MAX_LIMIT_CHANNEL)].name = value;
        return true;
      }
      $scope.set_oper_nvr = function(ch, value){
        $scope.data.arout['R'+(ch+$scope.MAX_LIMIT_CHANNEL)].op_type = Boolean(value);
      }
      $scope.set_duration_nvr = function(ch, value){
        $scope.data.arout['R'+(ch+$scope.MAX_LIMIT_CHANNEL)].duration = value;
      }

      $scope.set_duration = function(ch, value){
        $scope.data.arout['R'+ch].duration = value;
      }

      $scope.getDay = function(day, type){
        $scope.today = day;
        $scope.schedule_data = '';
        if( type == "cam" ){
          $scope.today_cam = day; // ??
          for(var ch=0; ch<$scope.MaxChannel; ch++) {
            for(var i=(day*24); i<(day+1)*24; i++) {
              $scope.schedule_data += $scope.data.arout['R'+ch].sched[i];
            }
          }
        }

        if( type == "nvr" ){
          $scope.today_nvr = day; // ??
          for(var alarm=$scope.MAX_LIMIT_CHANNEL; alarm<$scope.MAX_LIMIT_CHANNEL+$scope.aroutNVR.ALARM_DVR; alarm++) {
            for(var i=(day*24); i<(day+1)*24; i++) {
              $scope.schedule_data += $scope.data.arout['R'+alarm].sched[i];
            }
          }
        }

        if( !type ){
          for(var ch=0; ch<$scope.MaxChannel; ch++) {
            for(var i=(day*24); i<(day+1)*24; i++) {
              $scope.schedule_data += $scope.data.arout['R'+ch].sched[i];
            }
          }
          for(var alarm=$scope.MAX_LIMIT_CHANNEL; alarm<$scope.MAX_LIMIT_CHANNEL+$scope.aroutNVR.ALARM_DVR; alarm++) {
            for(var i=(day*24); i<(day+1)*24; i++) {
              $scope.schedule_data += $scope.data.arout['R'+alarm].sched[i];
            }
          }
        }
        
        update_pixel(type);
      }

      $scope.table_row = function(ch){
        return {'event_table_li_even': (ch % 2 == 0), 'event_table_li': (ch % 2 == 1)};
      }

      $scope.selectable_data_set = function() {
        $scope.$broadcast("selectable:data:set", "test123123");
      };

      $scope.replaceAt = function(data, ch, start, end){
        return $scope.data.arout['R'+ch].sched.substring(0, start)
           + data.substring( (ch * 24), (ch + 1)*24 )
            + $scope.data.arout['R'+ch].sched.substring(end, 24*$scope.days.length);
      }

      $scope.replaceAt_ao = function(data, ch, start, end){
        return $scope.data.arout['R' + (ch + $scope.MAX_LIMIT_CHANNEL)].sched.substring(0, start)
           + data.substring( (ch * 24), (ch + 1)*24 )
            + $scope.data.arout['R' + (ch + $scope.MAX_LIMIT_CHANNEL)].sched.substring(end, 24*$scope.days.length);
      }
      $scope.schedule_callback_func = function(data) {
        if( $scope.isSupportNvrTab() )
          return;

        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.data.arout['R'+i].sched = $scope.replaceAt(data, i, (24 * $scope.today), (24 * ( $scope.today + 1 ) ));
          
        }
        for(var i = $scope.MAX_LIMIT_CHANNEL; i < $scope.MAX_LIMIT_CHANNEL+$scope.arout_NVR.length; i++){
          $scope.data.arout['R'+(i)].sched = $scope.replaceAt(data, i, (24 * $scope.today), (24 * ( $scope.today + 1 ) ));

        }
      }
      $scope.nvr_schedule_callback_func = function(data, pagetype) {

        if( !$scope.isSupportNvrTab() )
          return;
        for(var i = 0; i < $scope.arout_NVR.length; i++){
          $scope.data.arout['R'+(i+$scope.MAX_LIMIT_CHANNEL)].sched = $scope.replaceAt_ao(data, i, (24 * $scope.today_nvr), (24 * ( $scope.today_nvr + 1 ) ));
        }
      }
      $scope.cam_schedule_callback_func = function(data, pagetype) {
        if( !$scope.isSupportNvrTab() )
          return;
        
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.data.arout['R'+i].sched = $scope.replaceAt(data, i, (24 * $scope.today_cam), (24 * ( $scope.today_cam + 1 ) )); 
        }
      }

      $scope.w = 16;
      $scope.h = 9;

      var update_pixel = function(type) {
        var data = {
          "data" : $scope.schedule_data,
          "type" : type
        }

        $scope.$broadcast("selectable:pixel_update:event", data);
      }
    });
