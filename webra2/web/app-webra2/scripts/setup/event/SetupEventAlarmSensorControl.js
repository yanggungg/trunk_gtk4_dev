'use strict';

angular.module('webra.setup.event.alarmsensor',[
    'webra.module.info',
    'webra.module.login',
  ])
  .controller('SetupEventAlarmSensorCtrl',
    function ($scope, $modal, $log, infoModule, loginModule) {
      $scope.$on('setup:get:data', function(event, data) {
        $scope.initController(data);
      });
      $scope.sequrinet = infoModule.getSequrinetEnable();

      $scope.isSupportNvrTab = function(){
        // Webra 분리기준 변경 : 1920x1080 화면을 넘어가는 경우
        if( ( $scope.alarm_sensor_NVR + $scope.MaxChannel ) > 20 ) {
          return true;
        }
        else{ 
          return false 
        };
      }

      var isSupportDigitalArout = function(){
        // when device has n+n alram out spec
        if( infoModule.ALARM_DVR_D > 0 ){
          return true;
        }else{
          return false;
        }
      }

      $scope.getNvrAlarmOutString = function( index ){
        if ( isSupportDigitalArout() ){
          return (index - 1) < infoModule.ALARM_DVR_R ? 'R'+index.toString() : 'A'+(index - infoModule.ALARM_DVR_R).toString();
        }else{
          return 'A'+index.toString();
        }
      }

      var _arout_all_deselected_string = "",
          _ch_arout_all_deselected_string = "";
      var nowChangeAllType = 0;


      $scope.initController = function(data) {
        //console.log("init View Controller - Event Alarm Sensor");
        //console.log($scope.data);

        $scope.sequrinet = infoModule.getSequrinetEnable();
        $scope.chs = new Array($scope.MaxChannel);
        $scope.alarm_sensor_NVR = infoModule.getDeviceSensor().SENSOR_DVR;
        $scope.alarm_in_nvr = new Array($scope.alarm_sensor_NVR);
        $scope.arout_nvr = new Array(infoModule.getDeviceSensor().ALARM_DVR);
        $scope.presets = new Array($scope.MaxChannel);

        $scope.not_support_ptz = infoModule.getNotSupportPTZ() || loginModule.checkAuth(loginModule.AuthKey['PTZ']) === 1;

        $scope.MAX_LIMIT_CHANNEL = 32;

        $scope.ALL = 0;
        $scope.CAM = 1;
        $scope.NVR = 2;

        if( !$scope.isSupportNvrTab() ){
          nowChangeAllType = $scope.ALL;
        }else{
          nowChangeAllType = $scope.CAM;
        }

        for( var i = 0; i < $scope.MAX_LIMIT_CHANNEL; i++ ){
          _ch_arout_all_deselected_string += "0";
        }

        for( var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + 16); i++ ){
          _arout_all_deselected_string += "0";
        }

        _arout_all_deselected_string += _ch_arout_all_deselected_string;
        
        for( var i = 0 ; i < $scope.arout_nvr.length; i++ ){
          $scope.arout_nvr[i] = {};

          if ( isSupportDigitalArout() ){
            $scope.arout_nvr[i].is_relay = i < infoModule.ALARM_DVR_R 
          }else{
            $scope.arout_nvr[i].is_relay = false 
          }
        }

        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.presets[i] = new Array($scope.data.sensor['S'+i].preset_PCNT + 1);
        }

        for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
          $scope.alarm_in_nvr[i] = {
            cam_popup: true,
            alarm_popup: true,
            cam: '',
            name: '',
            op_type: 0,
            lcamera: '',
            lcamera_num: '',
            arout: '',
            arout_num: '',
            preset: 0,
            buzzer: 0,
            vpopup: 0,
            opopup: 0,
            email: 0,
            ftp: 0,
            mobile: 0,
            mobilepush: 0
          }
        }


        for(var i = 0; i < $scope.MaxChannel; i++) {
          $scope.chs[i] = {
            cam_popup: true,
            alarm_popup: true,
            cam: '',
            name: '',
            op_type: 0,
            lcamera: '',
            lcamera_num: '',
            arout: '',
            arout_num: '',
            preset: 0,
            buzzer: 0,
            vpopup: 0,
            opopup: 0,
            email: 0,
            ftp: 0,
            mobile: 0,
            mobilepush: 0
          };
        }

        for(var i = 0; i < $scope.alarm_sensor_NVR; i++) {
          $scope.alarm_in_nvr[i].name = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].name;
          $scope.alarm_in_nvr[i].op_type = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].op_type;
          $scope.alarm_in_nvr[i].lcamera = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].lcamera;
          $scope.alarm_in_nvr[i].arout = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].arout;
          $scope.alarm_in_nvr[i].preset = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].preset;
          $scope.alarm_in_nvr[i].buzzer = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].buzzer;
          $scope.alarm_in_nvr[i].vpopup = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].vpopup;
          $scope.alarm_in_nvr[i].opopup = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].opopup;
          $scope.alarm_in_nvr[i].email = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].email;
          $scope.alarm_in_nvr[i].ftp = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].ftp;
          $scope.alarm_in_nvr[i].mobilepush = $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].mobilepush;
          //console.log($scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].mobilepush);

          for(var j = 0; j < $scope.MaxChannel; j++){
            if($scope.alarm_in_nvr[i].lcamera[j].toString() == 1){
              if($scope.alarm_in_nvr[i].lcamera_num != 0){
                $scope.alarm_in_nvr[i].lcamera_num += ", " + (j+1).toString();
              }else {
                $scope.alarm_in_nvr[i].lcamera_num += (j+1).toString();
              }
            }
            if($scope.alarm_in_nvr[i].arout[j].toString() == 1){
              if($scope.alarm_in_nvr[i].arout_num != 0){
                $scope.alarm_in_nvr[i].arout_num += ", " + (j+1).toString();
              } else {
                $scope.alarm_in_nvr[i].arout_num += (j+1).toString();
              }
            }
          }

          if($scope.alarm_in_nvr[i].arout == '000000000000000000000000000000000000000000000000') {
            $scope.alarm_in_nvr[i].arout_num = 'N/A';
          }

          if($scope.alarm_in_nvr[i].lcamera.indexOf('1') < 0) {
            $scope.alarm_in_nvr[i].lcamera_num = 'N/A';
          }

          for(j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++) {
            if($scope.alarm_in_nvr[i].arout[j].toString() == 1){
              var alarmChar = $scope.getNvrAlarmOutString((j-($scope.MAX_LIMIT_CHANNEL-1)));
              console.log("alarmChar:", alarmChar);
              if($scope.alarm_in_nvr[i].arout_num != 0){
                $scope.alarm_in_nvr[i].arout_num += ", " +alarmChar;
              }else {
                $scope.alarm_in_nvr[i].arout_num += alarmChar;
              }
            }
          }

        }

        for(var i = 0; i < $scope.MaxChannel; i++) {
          $scope.chs[i].name = $scope.data.sensor['S'+i].name;
          $scope.chs[i].op_type = $scope.data.sensor['S'+i].op_type;
          $scope.chs[i].lcamera = $scope.data.sensor['S'+i].lcamera;
          $scope.chs[i].arout = $scope.data.sensor['S'+i].arout;
          $scope.chs[i].preset = $scope.data.sensor['S'+i].preset;
          $scope.chs[i].buzzer = $scope.data.sensor['S'+i].buzzer;
          $scope.chs[i].vpopup = $scope.data.sensor['S'+i].vpopup;
          $scope.chs[i].opopup = $scope.data.sensor['S'+i].opopup;
          $scope.chs[i].email = $scope.data.sensor['S'+i].email;
          $scope.chs[i].ftp = $scope.data.sensor['S'+i].ftp;
          $scope.chs[i].mobilepush = $scope.data.sensor['S'+i].mobilepush;

          for(var j = 0; j < $scope.MaxChannel; j++){

            if($scope.chs[i].lcamera[j].toString() == 1){
              if($scope.chs[i].lcamera_num != 0){
                $scope.chs[i].lcamera_num += ", " + (j+1).toString();
              }else {
                $scope.chs[i].lcamera_num += (j+1).toString();
              }
            }

            if($scope.chs[i].arout[j].toString() == 1){
              if($scope.chs[i].arout_num != 0){
                $scope.chs[i].arout_num += ", " + (j+1).toString();
              }else {
                $scope.chs[i].arout_num += (j+1).toString();
              }
            }

          }

          if($scope.chs[i].arout == '000000000000000000000000000000000000000000000000'){
            $scope.chs[i].arout_num = 'N/A';
          }

          if($scope.chs[i].lcamera.indexOf('1') < 0) {
            $scope.chs[i].lcamera_num = 'N/A';
          }

          for(j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
            if($scope.chs[i].arout[j].toString() == 1){
              var alarmChar = $scope.getNvrAlarmOutString((j-($scope.MAX_LIMIT_CHANNEL-1)));
              console.log("alarmChar2:", alarmChar);
              if($scope.chs[i].arout_num != 0){
                $scope.chs[i].arout_num += ", " + alarmChar;
              }else {
                $scope.chs[i].arout_num += alarmChar;
              }
            }
          }

        }

          $scope.all_num_for_nvr_lcamera = "";
          $scope.all_num_for_nvr_lcamera_num = "---";
          $scope.all_num_lcamera = "";
          $scope.all_num_lcamera_num = "---";
          $scope.all_num_for_nvr_arout = "";
          $scope.all_num_for_nvr_arout_num = "---";
          $scope.all_num_arout = "";
          $scope.all_num_arout_num = "---";

          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].lcamera = $scope.chs[i].lcamera.substring(0,$scope.MaxChannel);
            $scope.chs[i].arout = $scope.chs[i].arout.substring(0,$scope.MaxChannel);
            $scope.chs[i].title = infoModule.getCameraTitle()["name"+i];
          }
          

          var typeArr = [$scope.ALL, $scope.NVR, $scope.CAM ];

          for( var i in typeArr ){
            $scope.confirmAllCheckboxIsChecked("buzzer", typeArr[i]);
            $scope.confirmAllCheckboxIsChecked("vpopup", typeArr[i]);
            $scope.confirmAllCheckboxIsChecked("opopup", typeArr[i]);
            $scope.confirmAllCheckboxIsChecked("email", typeArr[i]);
            $scope.confirmAllCheckboxIsChecked("ftp", typeArr[i]);
            $scope.confirmAllCheckboxIsChecked("mobilepush", typeArr[i]);
          }

          $scope.pageInit($scope.data);


        };

        for(var i = 0; i < $scope.MaxChannel; i ++) {
          for(var j = 0; j < $scope.MaxChannel; j++){
            $scope['alarm_cam' + i +'_al' + j] = false;
            $scope['cam'+i+'_ch'+j] = false;
          }
          $scope['cam'+i] = false;
          $scope['cam_for_cam'+i] = false;
          $scope['cam_for_nvr'+i] = false;
          $scope['alarm_out'+i] = false;
          $scope['alarm_out_for_cam'+i] = false;
          $scope['alarm_out_for_nvr'+i] = false;
        }

        for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + $scope.MAX_LIMIT_CHANNEL); i++){
          $scope['alarm_out_al'+i] = false;
          $scope['alarm_out_al_for_cam'+i] = false;
          $scope['alarm_out_al_for_nvr'+i] = false;
        }

        for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
          for(var j = 0; j < $scope.MaxChannel; j++){
            $scope['alarm_cam' + i +'_al' + j + '_nvr'] = false;
            $scope['cam'+i+'_ch'+j + '_nvr'] = false;
          }
        }

        for(var i = 0; i < $scope.MaxChannel; i++) {
          for(var j = $scope.MAX_LIMIT_CHANNEL; j < infoModule.getDeviceSensor().ALARM_DVR+$scope.MAX_LIMIT_CHANNEL; j++){
            $scope['alarm_out' + i +'_cam' + j + '_nvr'] = false;
          }
        }

        for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
          for(var j = $scope.MAX_LIMIT_CHANNEL; j < infoModule.getDeviceSensor().ALARM_DVR+$scope.MAX_LIMIT_CHANNEL; j++){
            $scope['alarm_out' + i +'_al' + j + '_nvr'] = false;
          }
        }
        $scope.table_row = function(ch){
          return {'event_table_li_even': (ch % 2 == 0), 'event_table_li': (ch % 2 == 1)};
        }
      
      $scope.setNowChangeAllType = function(type){
        nowChangeAllType = type;
      }

      //setter functions....
      $scope.changeAll = function(type, val){
        var modelArr = [];
        var chsObj = {
          start_index : 0,
          model : $scope.chs
        };
        var alarmInObj = {
          start_index : $scope.MAX_LIMIT_CHANNEL,
          model : $scope.alarm_in_nvr
        };
        
        switch( nowChangeAllType ){
          case $scope.CAM :
            modelArr.push(chsObj);
            break;
          case $scope.NVR : 
            modelArr.push(alarmInObj);
            break;
          case $scope.ALL :
          default :
            modelArr.push(chsObj);
            modelArr.push(alarmInObj);
            break;
        }

        for( var j in modelArr ){
          var model = modelArr[j].model;
          var start_index = modelArr[j].start_index;

          for( var i = 0; i < model.length; i++ ){
            $scope['set_'+type](i+start_index, val);
            model[i][type] = val;
          }
        }
        
      }
      
      $scope.set_oper_all = function(val, type){
        if(val === ''){
          return;
        }else {
          if( !type || type == $scope.CAM ){
            for(var i = 0; i < $scope.MaxChannel; i++){
              $scope.chs[i].op_type = val;
              $scope.set_op_type(i, val);
            }
          }
          if( !type || type == $scope.NVR ){
            for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
              $scope.alarm_in_nvr[i].op_type = val;
              $scope.set_op_type(i+$scope.MAX_LIMIT_CHANNEL, val);
            }
          }
        }
      }
      $scope.set_preset = function(ch, value){
        $scope.data.sensor['S'+ch].preset = value;
      }

      $scope.set_buzzer = function(ch, value){
        $scope.data.sensor['S'+ch].buzzer = value;

        $scope.confirmAllCheckboxIsChecked("buzzer");
      }

      $scope.set_vpopup = function(ch, value){
        $scope.data.sensor['S'+ch].vpopup = value;

        $scope.confirmAllCheckboxIsChecked("vpopup");
      }

      $scope.set_opopup = function(ch, value){
        $scope.data.sensor['S'+ch].opopup = value;

        $scope.confirmAllCheckboxIsChecked("opopup");
      }

      $scope.set_email = function(ch, value){
        $scope.data.sensor['S'+ch].email = value;

        $scope.confirmAllCheckboxIsChecked("email");
      }

      $scope.set_ftp = function(ch, value){
        $scope.data.sensor['S'+ch].ftp = value;

        $scope.confirmAllCheckboxIsChecked("ftp");
      }

      $scope.set_mobilepush = function(ch, value){
        $scope.data.sensor['S'+ch].mobilepush = value;

        $scope.confirmAllCheckboxIsChecked("mobilepush")
      }

      $scope.confirmAllCheckboxIsChecked = function(param_category, type){
        var category_list = ["buzzer", "vpopup", "opopup", "email", "ftp", "mobilepush"];

        //category check.
        if(param_category == null || param_category == undefined) {return false;}
        if(category_list.indexOf(param_category) < 0) {return false;}

        
        var is_all_checked_cam = true;
        var is_all_checked_nvr = true;

        for(var i=0; i<$scope.MaxChannel; i++) {
          if ($scope.data.sensor['S'+i][param_category] == false) {
            is_all_checked_cam = false;
          }
        }
      
        for( var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + $scope.alarm_in_nvr.length); i++ ){
          if ($scope.data.sensor['S'+i][param_category] == false) {
            is_all_checked_nvr = false;
          }
        }

        if( !type ){
          switch( nowChangeAllType ){
            case $scope.CAM :
              param_category += "_cam"; 
              $scope[param_category] = is_all_checked_cam;
              break;
            case $scope.NVR : 
              param_category += "_nvr";
              $scope[param_category] = is_all_checked_nvr;
              break;
            default : // ALL
              $scope[param_category] = is_all_checked_nvr && is_all_checked_cam;
              break;
          }
        }else{
          switch( type ){
            case $scope.CAM :
              param_category += "_cam"; 
              $scope[param_category] = is_all_checked_cam;
              break;
            case $scope.NVR : 
              param_category += "_nvr";
              $scope[param_category] = is_all_checked_nvr;
              break;
            default :  // ALL
              $scope[param_category] = is_all_checked_nvr && is_all_checked_cam;
              break;
          }
        }
        
        
      }

      $scope.set_op_type = function(ch, value){
        $scope.data.sensor['S'+ch].op_type = value;

        var is_all_checked = true;
        for(var i=0; i<$scope.MaxChannel; i++) {
          if ($scope.data.sensor['S'+i].op_type == false) {
            is_all_checked = false;
          }
        }

        if(is_all_checked == true) {
          $scope.op_type = true;
        } else {
          $scope.op_type = false;
        }
      }

      $scope.name_check = function(ch, value) {
        var pattern = /^[a-zA-Z0-9\-\_\)\(\#\@\.\/]+$/;
        for(var i = 0; i < $scope.MaxChannel; i++){
          if(!pattern.test($scope.chs[i].name)){
            $scope.valid_name = true;
            return false;
          }
        }
        $scope.valid_name = false;
        $scope.data.sensor['S'+ch].name = value;
        return true;
      }

      $scope.name_check_nvr = function(ch, value) {
        var pattern = /^[a-zA-Z0-9\-\_\)\(\#\@\.\/]+$/;
        for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
          if(!pattern.test($scope.alarm_in_nvr[i].name)){
            $scope.valid_name = true;
            return false;
          }
        }
        $scope.valid_name = false;
        $scope.data.sensor['S'+(ch+$scope.MAX_LIMIT_CHANNEL)].name = value;
        return true;
      }

      $scope.get_class_toggle_button = function(num_cam, channel) {
        return {'btn-warning': $scope['cam'+num_cam+'_ch'+channel], 'btn-default': !$scope['cam'+num_cam+'_ch'+channel]};
      }
      $scope.get_class_toggle_button_nvr = function(num_cam, channel) {
        return {'btn-warning': $scope['cam'+num_cam+'_ch'+channel+'_nvr'], 'btn-default': !$scope['cam'+num_cam+'_ch'+channel+'_nvr']};
      }

      $scope.get_class_alarm_toggle_button = function(num_cam, channel){
        return {'btn-warning': $scope['alarm_out'+num_cam+'_cam'+channel], 'btn-default': !$scope['alarm_out'+num_cam+'_cam'+channel]};
      }
      $scope.get_class_alarm_toggle_button_nvr = function(num_cam, channel){
        return {'btn-warning': $scope['alarm_cam'+num_cam+'_cam'+channel+'_nvr'], 'btn-default': !$scope['alarm_cam'+num_cam+'_cam'+channel+'_nvr']};
      }
      $scope.get_class_alarm_out_toggle_button = function(num_cam, channel){
        return {'btn-warning': $scope['alarm_out'+num_cam+'_cam'+channel+'_nvr'], 'btn-default': !$scope['alarm_out'+num_cam+'_cam'+channel+'_nvr']};
      }
      $scope.get_class_alarm_out_toggle_button_nvr = function(num_cam, channel){
        return {'btn-warning': $scope['alarm_out'+num_cam+'_al'+channel+'_nvr'], 'btn-default': !$scope['alarm_out'+num_cam+'_al'+channel+'_nvr']};
      }

      $scope.get_class_toggle_button_all = function(channel) {
        return {'btn-warning': $scope['cam'+channel], 'btn-default': !$scope['cam'+channel]};
      }
      $scope.get_class_alarm_out_toggle_button_all = function(channel) {
        return {'btn-warning': $scope['alarm_out_al'+channel], 'btn-default': !$scope['alarm_out_al'+channel]};
      }

      $scope.toggle_lcam_button_all = function(channel){
        $scope['cam'+channel] = $scope['cam'+channel] === true ? false: true;
      }

      $scope.get_class_cam_toggle_button_all = function(channel) {
        return {'btn-warning': $scope['alarm_out'+channel], 'btn-default': !$scope['alarm_out'+channel]};
      }

      $scope.toggle_arout_button_all = function(channel){
        $scope['alarm_out'+channel] = $scope['alarm_out'+channel] === true ? false: true;
      }
      
      $scope.get_class_alarm_out_button_all = function(channel){
        $scope['alarm_out_al'+channel] = $scope['alarm_out_al'+channel] === true ? false: true;
      }

      $scope.get_class_out_button = function(num_cam, channel){
        $scope['cam'+num_cam+'_ch'+channel] = $scope['cam'+num_cam+'_ch'+channel] === true ? false: true;
      }
      $scope.get_class_out_button_nvr = function(num_cam, channel){
        $scope['cam'+num_cam+'_ch'+channel+'_nvr'] = $scope['cam'+num_cam+'_ch'+channel+'_nvr'] === true ? false: true;
      }

      $scope.get_class_alarm_out_button = function(num_cam, channel) {
        $scope['alarm_out'+num_cam+'_cam'+channel] = $scope['alarm_out'+num_cam+'_cam'+channel] === true ? false: true;
      }
      $scope.get_class_alarm_out_cam_button = function(num_cam, channel) {
        $scope['alarm_out'+num_cam+'_cam'+channel+'_nvr'] = $scope['alarm_out'+num_cam+'_cam'+channel+'_nvr'] === true ? false: true;
      }
      
      $scope.get_class_alarm_out_button_nvr = function(num_cam, channel) {
        $scope['alarm_cam'+num_cam+'_cam'+channel+'_nvr'] = $scope['alarm_cam'+num_cam+'_cam'+channel+'_nvr'] === true ? false: true;
      }
      $scope.get_class_alarm_out_cam_button_nvr = function(num_cam, channel) {
        $scope['alarm_out'+num_cam+'_al'+channel+'_nvr'] = $scope['alarm_out'+num_cam+'_al'+channel+'_nvr'] === true ? false: true;
      }
      
      $scope.get_class_for_cam_toggle_button_all = function(type, channel) {
        type = ( type == $scope.CAM ? "cam" : "nvr" );
        return {'btn-warning': $scope['cam_for_'+type+channel], 'btn-default': !$scope['cam_for_'+type+channel]};
      }

      $scope.toggle_lcam_for_tabs_button_all = function(type, channel){
        type = ( type == $scope.CAM ? "cam" : "nvr" );
        $scope['cam_for_'+type+channel] = $scope['cam_for_'+type+channel] === true ? false: true;
      }
      
      $scope.get_class_for_ch_arout_toggle_button_all = function(type,channel) {
        type = ( type == $scope.CAM ? "cam" : "nvr" );
        return {'btn-warning': $scope['alarm_out_for_'+type+channel], 'btn-default': !$scope['alarm_out_for_'+type+channel]};
      }

      $scope.toggle_ch_arout_for_tabs_button_all = function(type, channel){
        type = ( type == $scope.CAM ? "cam" : "nvr" );
        $scope['alarm_out_for_'+type+channel] = $scope['alarm_out_for_'+type+channel] === true ? false: true;
      }

      $scope.get_class_nvr_arout_for_tabs_toggle_button_all = function(type,channel) {
        type = ( type == $scope.CAM ? "cam" : "nvr" );
        return {'btn-warning': $scope['alarm_out_al_for_'+type+channel], 'btn-default': !$scope['alarm_out_al_for_'+type+channel]};
      }

      $scope.toggle_nvr_alarm_out_for_tabs_button_all = function(type,channel){
        type = ( type == $scope.CAM ? "cam" : "nvr" );
        $scope['alarm_out_al_for_'+type+channel] = $scope['alarm_out_al_for_'+type+channel] === true ? false: true;
      }
      


      $scope.sequrinet_enabled = function(param_tabname){
        if($scope.sequrinet && param_tabname != undefined && param_tabname.indexOf('push') == 0) {
          return {'width': '66px'}
        }else if($scope.sequrinet){
          return {'width':'64px'}
        }else {
          return {'width':'75px'}
        }
      }
      $scope.get_cam_header_style_multipop = function() {
        return {
          'margin-top':'28px',
          'z-index':9
        }
      }
      $scope.get_arout_header_style_multipop = function() {
        return {
          'margin-top':'28px',
          'z-index':9
        }
      }
      $scope.get_style_multipop = function(index) {
        //var value_margin_top = (index * 30 + 110);
        var value_margin_top = 28;

        return {
          'margin-top':value_margin_top+'px',
          'z-index':9
        }
      }
      $scope.get_style_multipop_nvr = function(index) {
        var value_margin_top = 28;

        return {
          'margin-top':value_margin_top+'px',
          'z-index':9
        }
      }

      $scope.get_style_alarm_multipop = function(index) {
        var value_margin_top = 28;

        return {
          'margin-top':value_margin_top+'px',
          'z-index':9
        }
      }
      $scope.get_style_alarm_multipop_nvr = function(index) {
        var value_margin_top = 28;

        return {
          'margin-top':value_margin_top+'px',
          'z-index':9
        }
      }
      $scope.cam_header_popup = true;
      $scope.header_popup = true;
      $scope.header_toggle = function(){
        $scope.cam_header_popup = $scope.cam_header_popup === false ? true: false;
        $scope.header_popup = true;
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.chs[i].cam_popup = true;
          $scope.chs[i].alarm_popup = true;
        }
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          $scope.alarm_in_nvr[i].cam_popup = true;
          $scope.alarm_in_nvr[i].alarm_popup = true;
        }
      }
      $scope.header_multipopup = function(){
        if($scope.cam_header_popup) {
          return true;
        } else
          return false;
      }
      $scope.alarm_header_toggle = function() {
        $scope.header_popup = $scope.header_popup === false ? true: false;
        $scope.cam_header_popup =true;
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.chs[i].cam_popup = true;
          $scope.chs[i].alarm_popup = true;
        }
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          $scope.alarm_in_nvr[i].cam_popup = true;
          $scope.alarm_in_nvr[i].alarm_popup = true;
        }
      }
      $scope.alarm_header_multipopup = function() {
        if($scope.header_popup) {
          return true;
        } else
          return false;
      }

      $scope.set_arout = function(channel){
        $scope.chs[channel].arout = '';
        $scope.chs[channel].arout_num = '';
        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          if($scope['alarm_out' + channel + '_cam' + j]){
            $scope.chs[channel].arout += '1';
          }
          else{
            $scope.chs[channel].arout += '0';
          }
        }
        //console.log($scope.chs[channel].arout);
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.chs[channel].arout[j] == 1){
            if($scope.chs[channel].arout_num != 0){
              $scope.chs[channel].arout_num += ", " + (j+1).toString();
            }else {
              $scope.chs[channel].arout_num += (j+1).toString();
            }
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
          if($scope['alarm_out' + channel + '_cam' + j + '_nvr']){
            var alarmChar = $scope.getNvrAlarmOutString((j-($scope.MAX_LIMIT_CHANNEL-1)));
            console.log("alarmChar3:", alarmChar);
            if($scope.chs[channel].arout_num != 0){
              $scope.chs[channel].arout_num += ", " + alarmChar;
            }else {
              $scope.chs[channel].arout_num += alarmChar;
            }
            $scope.chs[channel].arout += '1';
          } else{
            $scope.chs[channel].arout += '0';
          }
        }
        if($scope.chs[channel].arout == '000000000000000000000000000000000000000000000000'){
          $scope.chs[channel].arout_num = 'N/A';
        }
        $scope.data.sensor['S'+channel].arout = $scope.chs[channel].arout;
      }

      $scope.alarm_togglepopup_nvr = function(channel) {
        $scope.set_arout_nvr(channel);
        $scope.alarm_in_nvr[channel].alarm_popup = $scope.alarm_in_nvr[channel].alarm_popup === false ? true: false;
      }

      $scope.set_arout_nvr = function(channel){
        $scope.alarm_in_nvr[channel].arout = '';
        $scope.alarm_in_nvr[channel].arout_num = '';
        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          if($scope['alarm_cam' + channel + '_cam' + j + '_nvr']){
            $scope.alarm_in_nvr[channel].arout += '1';
          }
          else{
            $scope.alarm_in_nvr[channel].arout += '0';
          }
        }

        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.alarm_in_nvr[channel].arout[j] == 1){
            if($scope.alarm_in_nvr[channel].arout_num != 0){
              $scope.alarm_in_nvr[channel].arout_num += ", " + (j+1).toString();
            }else {
              $scope.alarm_in_nvr[channel].arout_num += (j+1).toString();
            }
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
          if($scope['alarm_out' + channel + '_al' + j + '_nvr']){
            var alarmChar = $scope.getNvrAlarmOutString((j-($scope.MAX_LIMIT_CHANNEL-1)));
            console.log("alarmChar4:", alarmChar);
            if($scope.alarm_in_nvr[channel].arout_num != 0){
              $scope.alarm_in_nvr[channel].arout_num += ", " + alarmChar;
            }else {
              $scope.alarm_in_nvr[channel].arout_num += alarmChar;
            }
            $scope.alarm_in_nvr[channel].arout += '1';
          } else{
            $scope.alarm_in_nvr[channel].arout += '0';
          }
        }
        if($scope.alarm_in_nvr[channel].arout == '000000000000000000000000000000000000000000000000'){
          $scope.alarm_in_nvr[channel].arout_num = 'N/A';
        }
        $scope.data.sensor['S'+(channel+$scope.MAX_LIMIT_CHANNEL)].arout = $scope.alarm_in_nvr[channel].arout;
      }

      var completeChannelChArout = function(){
        // init
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.chs[i].arout = '';
          $scope.chs[i].arout_num = '';
        }

        // all & each model
        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          var check = $scope.isSupportNvrTab() ? $scope['alarm_out_for_cam' + j] : $scope['alarm_out' + j];
          if(check){
            for(var i = 0; i < $scope.MaxChannel; i++){
              $scope.chs[i].arout += '1';
            }
            $scope.all_num_arout += '1';
          }
          else{
            for(var i = 0; i < $scope.MaxChannel; i++){
              $scope.chs[i].arout += '0';
            }
            $scope.all_num_arout += '0';
          }
        }

        
        // all
        for(var i = 0; i < $scope.MaxChannel; i++){
          if($scope.all_num_arout[i] == 1){
            if($scope.all_num_arout_num != 0){
              $scope.all_num_arout_num += ", " + (i+1).toString();
            }else {
              $scope.all_num_arout_num += (i+1).toString();
            }
          }
        }

        // each model
        for(var i = 0; i < $scope.MaxChannel; i++){
          for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
            if($scope.chs[i].arout[j] == 1){
              if($scope.chs[i].arout_num != 0){
                $scope.chs[i].arout_num += ", " + (j+1).toString();
              }else {
                $scope.chs[i].arout_num += (j+1).toString();
              }
            }
          }
        }

      }

      var completeChannelNvrArout = function(){
        

        // all & each model
        for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + 16); i++){
          var check = $scope.isSupportNvrTab() ? $scope['alarm_out_al_for_cam' + i] : $scope['alarm_out_al' + i];
          if(check){
            for(var j = 0; j < $scope.MaxChannel; j++){
              $scope.chs[j].arout += '1';
            }
            $scope.all_num_arout += '1';
          } else {
            for(var j = 0; j < $scope.MaxChannel; j++){
              $scope.chs[j].arout += '0';
            }
            $scope.all_num_arout += '0';
          }
        }

        
        //all
        for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + 16); i++){
          if($scope.all_num_arout[i] == 1){
            var alarmChar = $scope.getNvrAlarmOutString((i-($scope.MAX_LIMIT_CHANNEL-1)));
            console.log("alarmChar5:", alarmChar);
            if($scope.all_num_arout_num != 0){
              $scope.all_num_arout_num += ", " + alarmChar;
            }else {
              $scope.all_num_arout_num += alarmChar;
            }
          }
        }

        // each model
        for(var i = 0; i < $scope.MaxChannel; i++){
          for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
            if($scope.chs[i].arout[j] == 1){
              var alarmChar = $scope.getNvrAlarmOutString((j-($scope.MAX_LIMIT_CHANNEL-1)));
              console.log("alarmChar6:", alarmChar);
              if($scope.chs[i].arout_num != 0){
                $scope.chs[i].arout_num += ", " + alarmChar;
              }else {
                $scope.chs[i].arout_num += alarmChar;
              }
            }
          }

          if($scope.chs[i].arout == _arout_all_deselected_string){
            $scope.chs[i].arout_num = 'N/A';
          }

          $scope.data.sensor['S'+i].arout = $scope.chs[i].arout;
          
        }
        
      }

      var completeNVRChArout = function(){
        // init 
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          $scope.alarm_in_nvr[i].arout ='';
          $scope.alarm_in_nvr[i].arout_num ='';
        }

        // nvr all & each model
        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          var check = $scope.isSupportNvrTab() ? $scope['alarm_out_for_nvr' + j] : $scope['alarm_out' + j];
          if(check){
            for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
              $scope.alarm_in_nvr[i].arout += '1'
            }
            $scope.all_num_for_nvr_arout += '1';
          }
          else{
            for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
              $scope.alarm_in_nvr[i].arout += '0'
            }
            $scope.all_num_for_nvr_arout += '0';
          }
        }

        //all
        for(var i = 0; i < $scope.MaxChannel; i++){
          if($scope.all_num_for_nvr_arout[i] == 1){
            if($scope.all_num_for_nvr_arout_num != 0){
              $scope.all_num_for_nvr_arout_num += ", " + (i+1).toString();
            }else {
              $scope.all_num_for_nvr_arout_num += (i+1).toString();
            }
          }

        }

        //each models
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
            if($scope.alarm_in_nvr[i].arout[j] == 1){
              if($scope.alarm_in_nvr[i].arout_num != 0){
                $scope.alarm_in_nvr[i].arout_num += ", " + (j+1).toString();
              }else {
                $scope.alarm_in_nvr[i].arout_num += (j+1).toString();
              }
            }
          }
        }
      }

      var completeNVRNvrArout = function(){
        
        // nvr all & each models
        for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + 16); i++){
          var check = $scope.isSupportNvrTab() ? $scope['alarm_out_al_for_nvr' + i] : $scope['alarm_out_al' + i];
          if(check){
            for(var j = 0; j < $scope.alarm_in_nvr.length; j++){
              $scope.alarm_in_nvr[j].arout += '1';
            }
            $scope.all_num_for_nvr_arout += '1';
          } else {
            for(var j = 0; j < $scope.alarm_in_nvr.length; j++){
              $scope.alarm_in_nvr[j].arout += '0';
            }
            $scope.all_num_for_nvr_arout += '0';
          }
        }


        //all
        for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + 16); i++){
          if($scope.all_num_for_nvr_arout[i] == 1){
            var alarmChar =$scope.getNvrAlarmOutString((i-($scope.MAX_LIMIT_CHANNEL-1)));
            console.log("alarmChar7:", alarmChar);
            if($scope.all_num_for_nvr_arout_num != 0){
              $scope.all_num_for_nvr_arout_num += ", " + alarmChar;
            }else {
              $scope.all_num_for_nvr_arout_num += alarmChar;
            }
          }
        }

        
        //each model
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
            if($scope.alarm_in_nvr[i].arout[j] == 1){
              var alarmChar =$scope.getNvrAlarmOutString((j-($scope.MAX_LIMIT_CHANNEL-1)));
              console.log("alarmChar8:", alarmChar);
              if($scope.alarm_in_nvr[i].arout_num != 0){
                $scope.alarm_in_nvr[i].arout_num += ", " + alarmChar;
              }else {
                $scope.alarm_in_nvr[i].arout_num += alarmChar;
              }
            }
          }
          if($scope.alarm_in_nvr[i].arout == _arout_all_deselected_string){
            $scope.alarm_in_nvr[i].arout_num = 'N/A';
          }
          $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].arout = $scope.alarm_in_nvr[i].arout;
        }
      }

      $scope.set_arout_all = function(type){
        if( !type || type == $scope.CAM ) {
          $scope.all_num_arout = '';
          $scope.all_num_arout_num = '';
          completeChannelChArout();
          completeChannelNvrArout();
        }


        if( !type || type == $scope.NVR ) {
          $scope.all_num_for_nvr_arout = '';
          $scope.all_num_for_nvr_arout_num = '';
          completeNVRChArout();
          completeNVRNvrArout();
        }

      }

      var completeChannelLcam = function(){
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.chs[i].lcamera = '';
          $scope.chs[i].lcamera_num = '';
        }


        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          var check = $scope.isSupportNvrTab() ? $scope['cam_for_cam' + j] : $scope['cam' + j];
          if(check){
            for(var i = 0; i < $scope.MaxChannel; i++){
              $scope.chs[i].lcamera += '1';
            }
            $scope.all_num_lcamera += '1';
          }
          else{
            for(var i = 0; i < $scope.MaxChannel; i++){
              $scope.chs[i].lcamera += '0';
            }
            $scope.all_num_lcamera += '0';
          }
        }

        for(var i = 0; i < $scope.MaxChannel; i++){
          if($scope.all_num_lcamera[i] == 1){
            if($scope.all_num_lcamera_num != 0){
              $scope.all_num_lcamera_num += ", " + (i+1).toString();
            }else {
              $scope.all_num_lcamera_num += (i+1).toString();
            }
          }


          for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
            if($scope.chs[i].lcamera[j] == 1){
              if($scope.chs[i].lcamera_num != 0){
                $scope.chs[i].lcamera_num += ", " + (j+1).toString();
              }else {
                $scope.chs[i].lcamera_num += (j+1).toString();
              }
            }
          }
          if($scope.chs[i].lcamera.indexOf('1')<0){
            $scope.chs[i].lcamera_num = 'N/A';
          }
          $scope.data.sensor['S'+i].lcamera = $scope.chs[i].lcamera;
        }

      }

      var completeNVRLcam = function(){
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          $scope.alarm_in_nvr[i].lcamera ='';
          $scope.alarm_in_nvr[i].lcamera_num ='';
        }

        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          var check = $scope.isSupportNvrTab() ? $scope['cam_for_nvr' + j] : $scope['cam' + j];
          if(check){
            for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
              $scope.alarm_in_nvr[i].lcamera += '1'
            }
            $scope.all_num_for_nvr_lcamera += '1';
          }else{
            for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
              $scope.alarm_in_nvr[i].lcamera += '0';
            }
            $scope.all_num_for_nvr_lcamera += '0';
          }
        }


        for(var i = 0; i < $scope.MaxChannel; i++){
          if($scope.all_num_for_nvr_lcamera[i] == 1){
            if($scope.all_num_for_nvr_lcamera_num != 0){
              $scope.all_num_for_nvr_lcamera_num += ", " + (i+1).toString();
            }else {
              $scope.all_num_for_nvr_lcamera_num += (i+1).toString();
            }
          }
        }

        
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          
          for(var j = 0; j < $scope.MaxChannel; j++){
            if($scope.alarm_in_nvr[i].lcamera[j] == 1){
              if($scope.alarm_in_nvr[i].lcamera_num != 0){
                $scope.alarm_in_nvr[i].lcamera_num += ", " + (j+1).toString();
              }else {
                $scope.alarm_in_nvr[i].lcamera_num += (j+1).toString();
              }
            }
          }
          if($scope.alarm_in_nvr[i].lcamera.indexOf('1')<0){
            $scope.alarm_in_nvr[i].lcamera_num = 'N/A';
          }
          $scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].lcamera = $scope.alarm_in_nvr[i].lcamera;
        }
      }

      $scope.set_lcamera_all = function(type){
      
        if( !type || type == $scope.CAM ) {
          $scope.all_num_lcamera = '';
          $scope.all_num_lcamera_num = '';
          completeChannelLcam();
        }
          
        if( !type || type == $scope.NVR ) {
          $scope.all_num_for_nvr_lcamera = '';
          $scope.all_num_for_nvr_lcamera_num = '';
          completeNVRLcam();
        }

        
      };

      $scope.set_lcamera = function(channel){
        $scope.chs[channel].lcamera = '';
        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          if($scope['cam' + channel + '_ch' + j]){
            $scope.chs[channel].lcamera += '1';
          }
          else{
            $scope.chs[channel].lcamera += '0';
          }
        }

        $scope.chs[channel].lcamera_num = '';
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.chs[channel].lcamera[j] == 1){
            if($scope.chs[channel].lcamera_num != 0){
              $scope.chs[channel].lcamera_num += ", " + (j+1).toString();
            }else {
              $scope.chs[channel].lcamera_num += (j+1).toString();
            }
          }
        }
        if($scope.chs[channel].lcamera.indexOf('1')<0){
          $scope.chs[channel].lcamera_num = 'N/A';
        }
        $scope.data.sensor['S'+channel].lcamera = $scope.chs[channel].lcamera;
      }

      $scope.set_lcamera_nvr = function(channel){
        $scope.alarm_in_nvr[channel].lcamera = '';
        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          if($scope['cam' + channel + '_ch' + j + '_nvr']){
            $scope.alarm_in_nvr[channel].lcamera += '1';
          }
          else{
            $scope.alarm_in_nvr[channel].lcamera += '0';
          }
        }
        $scope.alarm_in_nvr[channel].lcamera_num = '';
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.alarm_in_nvr[channel].lcamera[j] == 1){
            if($scope.alarm_in_nvr[channel].lcamera_num != 0){
              $scope.alarm_in_nvr[channel].lcamera_num += ", " + (j+1).toString();
            }else {
              $scope.alarm_in_nvr[channel].lcamera_num += (j+1).toString();
            }
          }
        }
        if($scope.alarm_in_nvr[channel].lcamera.indexOf('1') < 0){
          $scope.alarm_in_nvr[channel].lcamera_num = 'N/A';
        }
        $scope.data.sensor['S'+(channel+$scope.MAX_LIMIT_CHANNEL)].lcamera = $scope.alarm_in_nvr[channel].lcamera;
      }

      $scope.togglepopup = function(channel){
        $scope.set_lcamera(channel);
        $scope.chs[channel].cam_popup = $scope.chs[channel].cam_popup === false ? true: false;
      }

      $scope.togglepopup_all = function(type){
        $scope.set_lcamera_all(type);
        $scope.cam_header_popup = $scope.cam_header_popup === false ? true: false;
      }

      $scope.togglepopup_arout_all = function(type){
        $scope.set_arout_all(type);
        $scope.header_popup = $scope.header_popup === false ? true: false;
      }

      $scope.cam_togglepopup = function(channel){
        for(var i = 0; i < $scope.MaxChannel; i++){
          for(var j = 0; j < $scope.MaxChannel; j++){
            $scope.chs[i].lcamera[j]==1 ? $scope['cam'+(i)+'_ch'+(j)]=true : $scope['cam'+(i)+'_ch'+(j)]=false;
          }
          if(i == channel){
            $scope.chs[channel].cam_popup = $scope.chs[channel].cam_popup === false ? true: false;
          }else{
            $scope.chs[i].cam_popup = true;
          }
        }
        $scope.cam_header_popup = true;
        $scope.header_popup = true;
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.chs[i].alarm_popup = true;
        }
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          $scope.alarm_in_nvr[i].cam_popup = true;
          $scope.alarm_in_nvr[i].alarm_popup = true;
        }
      }
      $scope.alarm_cam_togglepopup = function(channel){
        for(var i = 0; i < $scope.MaxChannel; i++){
          for(var j = 0; j < $scope.MaxChannel; j++){
            $scope.chs[i].arout[j]==1 ? $scope['alarm_out'+i+'_cam'+j]=true : $scope['alarm_out'+i+'_cam'+j]=false;
          }
          for(var j = $scope.MAX_LIMIT_CHANNEL; j < infoModule.getDeviceSensor().ALARM_DVR+$scope.MAX_LIMIT_CHANNEL; j++){
            parseInt($scope.data.sensor['S'+i].arout[j])==1 ? $scope['alarm_out'+i+'_cam'+j+'_nvr']=true : $scope['alarm_out'+i+'_cam'+j+'_nvr']=false;
          }
          if(i == channel){
            $scope.chs[channel].alarm_popup = $scope.chs[channel].alarm_popup === false ? true: false;
          }else{
            $scope.chs[i].alarm_popup = true;
          }
        }
        $scope.cam_header_popup = true;
        $scope.header_popup = true;
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.chs[i].cam_popup = true;
        }
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          $scope.alarm_in_nvr[i].cam_popup = true;
          $scope.alarm_in_nvr[i].alarm_popup = true;
        }
      }
      $scope.cam_togglepopup_nvr = function(channel){
        for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
          for(var j = 0; j < $scope.MaxChannel; j++){
            $scope.alarm_in_nvr[i].lcamera[j]==1 ? $scope['cam'+(i)+'_ch'+(j)+'_nvr']=true : $scope['cam'+(i)+'_ch'+(j)+'_nvr']=false;
          }
          if(i == channel){
            $scope.alarm_in_nvr[channel].cam_popup = $scope.alarm_in_nvr[channel].cam_popup === false ? true: false;
          }else{
            $scope.alarm_in_nvr[i].cam_popup = true;
          }
        }
        $scope.cam_header_popup = true;
        $scope.header_popup = true;
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.chs[i].cam_popup = true;
          $scope.chs[i].alarm_popup = true;
        }
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          $scope.alarm_in_nvr[i].alarm_popup = true;
        }
      }
      $scope.alarm_cam_togglepopup_nvr = function(channel){
        for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
          for(var j = 0; j < $scope.MaxChannel; j++){
            $scope.alarm_in_nvr[i].arout[j]==1 ? $scope['alarm_cam'+(i)+'_cam'+(j) + '_nvr']=true : $scope['alarm_cam'+(i)+'_cam'+(j) + '_nvr']=false;
          }
          for(var j = $scope.MAX_LIMIT_CHANNEL; j < infoModule.getDeviceSensor().ALARM_DVR+$scope.MAX_LIMIT_CHANNEL; j++){
            parseInt($scope.data.sensor['S'+(i+$scope.MAX_LIMIT_CHANNEL)].arout[j])==1 ? $scope['alarm_out'+i+'_al'+j+'_nvr']=true : $scope['alarm_out'+i+'_al'+j+'_nvr']=false;
          }
          if(i == channel){
            $scope.alarm_in_nvr[channel].alarm_popup = $scope.alarm_in_nvr[channel].alarm_popup === false ? true: false;
          }else{
            $scope.alarm_in_nvr[i].alarm_popup = true;
          }
        }
        $scope.cam_header_popup = true;
        $scope.header_popup = true;
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.chs[i].cam_popup = true;
          $scope.chs[i].alarm_popup = true;
        }
        for(var i = 0; i < $scope.alarm_in_nvr.length; i++){
          $scope.alarm_in_nvr[i].cam_popup = true;
        }
      }

      $scope.togglepopup_nvr = function(channel) {
        $scope.set_lcamera_nvr(channel);
        $scope.alarm_in_nvr[channel].cam_popup = $scope.alarm_in_nvr[channel].cam_popup === false ? true: false;
      }

      $scope.alarm_togglepopup = function(channel) {
        $scope.set_arout(channel);
        $scope.chs[channel].alarm_popup = $scope.chs[channel].alarm_popup === false ? true: false;
      }

      $scope.cam_visibleMultiPopup = function(channel){
        if($scope.chs[channel].cam_popup){
          var ret = true;
          return ret;
        }
        else
          return false;
      }
      $scope.cam_visibleMultiPopup_nvr = function(channel){
        if($scope.alarm_in_nvr[channel].cam_popup){
          var ret = true;
          return ret;
        }
        else
          return false;
      }

      $scope.alarm_visibleMultiPopup = function(channel){
        if($scope.chs[channel].alarm_popup){
          var ret = true;
          return ret;
        }
        else
          return false;
      }
      $scope.alarm_visibleMultiPopup_nvr = function(channel){
        if($scope.alarm_in_nvr[channel].alarm_popup){
          var ret = true;
          return ret;
        }
        else
          return false;
      }

      var init_modal = function(url, ctrl, size, ch) {
        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: url,
          controller: ctrl,
          size : size,
          scope: $scope,
          backdrop : 'static',
          keyboard : true,
          resolve: {
            channel: function(){
              return ch;
            }

          }
        });

        return modalInstance;
      };

      $scope.modal_open = function (name, channel) {
        var modalInstance;
        switch(name) {
          case 'preset':
            modalInstance = init_modal('views/modal/preset.html', 'PresetCtrl_alarm', 'sm', channel);
            break;
          default :
            return;
            break;
        }

        modalInstance.result.then(function (selectedItem) {
        // $scope.selected = selectedItem;
        }, function () {
          $log.info('Modal dismissed at: ' + new Date());
        });
      }
  })

  .controller('PresetCtrl_alarm', function ($scope, $modalInstance, channel, languageModule) {
    $scope.channel = channel;
    //preset 부분
    $scope.current_preset = new Array($scope.MaxChannel);
    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.presets[i][0] = {
        name: languageModule.getString('NONE'),
        num: 0
      }
    }
    for(var i = 0; i < $scope.MaxChannel; i++){
      var p = $scope.data.sensor['P'+i];
      for(var j = 1; j < $scope.data.sensor['S'+i].preset_PCNT+1; j++){
        p && ($scope.presets[i][j] = {
          name: p['preset_'+(j-1)+'_name'],
          num: p['preset_'+(j-1)+'_num']
        });
      }
    }
    for(var i = 0; i < $scope.MaxChannel; i++){
      if($scope.data.sensor['S'+i].preset_PCNT == 0){
        $scope.current_preset[i] = 0;
      }else{
        $scope.current_preset[i] = $scope.data.sensor['S'+channel].p_num[i];
      }
    }
    //console.log($scope.presets[0]);

    $scope.cancel = function() {
      $modalInstance.dismiss('close');
    };
    $scope.ok = function () {
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.data.sensor['S'+channel].p_num[i] = $scope.current_preset[i];
      }
      $modalInstance.close();
    };
  });
