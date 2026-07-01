'use strict';

angular.module('webra.setup.event.posatm', [
    'webra.module.info'
  ])
  .controller('SetupEventPosAtmCtrl', function ($scope, $modal, $log, infoModule, loginModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });
    $scope.sequrinet = infoModule.getSequrinetEnable();
    $scope.table_row = function(ch){
      return {'event_table_li_even': (ch % 2 == 0), 'event_table_li': (ch % 2 == 1)};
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



    $scope.initController = function(data) {
      //console.log("init View Controller - Event Pos");
      $scope.sequrinet = infoModule.getSequrinetEnable();
      $scope.valid_name = false;
      $scope.chs = new Array($scope.MaxChannel);
      $scope.alarm_sensor_NVR = infoModule.getDeviceSensor().SENSOR_DVR;
      $scope.arout_nvr = new Array(infoModule.getDeviceSensor().ALARM_DVR);
      $scope.presets = new Array($scope.MaxChannel);
      $scope.all_num_lcamera = "";
      $scope.all_num_lcamera_num = "---";
      $scope.all_num_arout = "";
      $scope.all_num_arout_num = "---";
      $scope.not_support_ptz = infoModule.getNotSupportPTZ() || loginModule.checkAuth(loginModule.AuthKey['PTZ']) === 1;
      $scope.MAX_LIMIT_CHANNEL = 32;

      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.presets[i] = new Array($scope.data.pos['P'+i].preset_PCNT + 1);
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
      
      for( var i = 0 ; i < $scope.arout_nvr.length; i++ ){
        $scope.arout_nvr[i] = {};

        if ( isSupportDigitalArout() ){
          $scope.arout_nvr[i].is_relay = i < infoModule.ALARM_DVR_R 
        }else{
          $scope.arout_nvr[i].is_relay = false 
        }
      }
      
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.chs[i].text = $scope.data.pos['P'+i].text;
        $scope.chs[i].lcamera = $scope.data.pos['P'+i].lcamera;
        $scope.chs[i].arout = $scope.data.pos['P'+i].arout;
        $scope.chs[i].preset = $scope.data.pos['P'+i].preset;
        $scope.chs[i].buzzer = $scope.data.pos['P'+i].buzzer;
        $scope.chs[i].vpopup = $scope.data.pos['P'+i].vpopup;
        $scope.chs[i].email = $scope.data.pos['P'+i].email;
        $scope.chs[i].ftp = $scope.data.pos['P'+i].ftp;
        $scope.chs[i].mobilepush = $scope.data.pos['P'+i].mobilepush;
        $scope.chs[i].title = infoModule.getCameraTitle()["name"+i];

        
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
        for(j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
          if($scope.chs[i].arout[j].toString() == 1){
            var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
            if($scope.chs[i].arout_num != 0){
              $scope.chs[i].arout_num += ", " + alarmChar;
            }else {
              $scope.chs[i].arout_num += alarmChar;
            }
          }
        }
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['lcamera' + i +'_cam' + j] = false;
          $scope['arout'+i+'_cam'+j] = false;
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR+$scope.MAX_LIMIT_CHANNEL); j++){
          $scope['arout' + i +'_cam' + j + '_nvr'] = false;
        }
      }
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.chs[i].lcamera = $scope.chs[i].lcamera.substring(0,$scope.MaxChannel);
        $scope.chs[i].arout = $scope.chs[i].arout.substring(0,$scope.MaxChannel);
      }

      $scope.pageInit($scope.data);

      $scope.confirmAllCheckboxIsChecked("buzzer");
      $scope.confirmAllCheckboxIsChecked("vpopup");
      $scope.confirmAllCheckboxIsChecked("email");
      $scope.confirmAllCheckboxIsChecked("ftp");
      $scope.confirmAllCheckboxIsChecked("mobilepush");
    };

    //setter functions...
    $scope.set_text = function(ch, value){
      $scope.data.pos['P'+ch].text = value;
    }
    $scope.set_preset = function(ch, value){
      $scope.data.pos['P'+ch].preset = Boolean(value);
    }
    $scope.set_buzzer = function(ch, value){
      $scope.data.pos['P'+ch].buzzer = Boolean(value);

      $scope.confirmAllCheckboxIsChecked("buzzer");
    }
    $scope.set_vpopup = function(ch, value){
      $scope.data.pos['P'+ch].vpopup = Boolean(value);

      $scope.confirmAllCheckboxIsChecked("vpopup");
    }
    $scope.set_email = function(ch, value){
      $scope.data.pos['P'+ch].email = Boolean(value);

      $scope.confirmAllCheckboxIsChecked("email");
    }
    $scope.set_ftp = function(ch, value){
      $scope.data.pos['P'+ch].ftp = Boolean(value);

      $scope.confirmAllCheckboxIsChecked("ftp");
    }
    $scope.set_mobilepush = function(ch, value){
      $scope.data.pos['P'+ch].mobilepush = Boolean(value);

      $scope.confirmAllCheckboxIsChecked("mobilepush");
    }

    $scope.confirmAllCheckboxIsChecked = function(param_category){
      var category_list = ["buzzer", "vpopup", "email", "ftp", "mobilepush"];

      //category check.
      if(param_category == null || param_category == undefined) {return false;}
      if(category_list.indexOf(param_category) < 0) {return false;}

      var is_all_checked = true;
      for(var i=0; i<$scope.MaxChannel; i++) {
        if ($scope.data.pos['P'+i][param_category] == false) {
          is_all_checked = false;
        }
      }

      if(is_all_checked == true) {
        $scope[param_category] = true;
      } else {
        $scope[param_category] = false;
      }
    }

    $scope.sequrinet_enabled = function(param_tabname){
      if($scope.sequrinet && param_tabname != undefined && param_tabname.indexOf('push') == 0) {
        return {'width': '60px'}
      }else if($scope.sequrinet){
        return {'width':'58px'}
      }else {
        return {'width':'70px'}
      }
    }

    $scope.change_all = function(type, val){
      //console.log(typeof val);
      switch(type){
        case 'buzzer':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_buzzer(i, val);
            $scope.chs[i].buzzer = val;
          }
        break;
        case 'vpopup':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_vpopup(i, val);
            $scope.chs[i].vpopup = val;
          }
        break;
        case 'email':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_email(i, val);
            $scope.chs[i].email = val;
          }
        break;
        case 'ftp':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_ftp(i, val);
            $scope.chs[i].ftp = val;
          }
        break;
        case 'mobilepush':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_mobilepush(i, val);
            $scope.chs[i].mobilepush = val;
          }
        break;
      }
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
    $scope.get_class_cam_toggle_button_all = function(channel) {
      return {'btn-warning': $scope['alarm_out'+channel], 'btn-default': !$scope['alarm_out'+channel]};
    }
    $scope.get_class_alarm_out_toggle_button_all = function(channel) {
      return {'btn-warning': $scope['alarm_out_al'+channel], 'btn-default': !$scope['alarm_out_al'+channel]};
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
    $scope.get_class_alarm_out_button_nvr = function(num_cam, channel) {
      $scope['alarm_cam'+num_cam+'_cam'+channel+'_nvr'] = $scope['alarm_cam'+num_cam+'_cam'+channel+'_nvr'] === true ? false: true;
    }
    $scope.get_class_alarm_out_cam_button = function(num_cam, channel) {
      $scope['alarm_out'+num_cam+'_cam'+channel+'_nvr'] = $scope['alarm_out'+num_cam+'_cam'+channel+'_nvr'] === true ? false: true;
    }
    $scope.get_class_alarm_out_cam_button_nvr = function(num_cam, channel) {
      $scope['alarm_out'+num_cam+'_al'+channel+'_nvr'] = $scope['alarm_out'+num_cam+'_al'+channel+'_nvr'] === true ? false: true;
    }
    $scope.get_class_out_button_all = function(channel){
      $scope['cam'+channel] = $scope['cam'+channel] === true ? false: true;
    }
    $scope.get_class_cam_button_all = function(channel){
      $scope['alarm_out'+channel] = $scope['alarm_out'+channel] === true ? false: true;
    }
    $scope.get_class_alarm_out_button_all = function(channel){
      $scope['alarm_out_al'+channel] = $scope['alarm_out_al'+channel] === true ? false: true;
    }
    $scope.get_style_multipop = function(index) {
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
    $scope.get_cam_header_style_multipop = function() {
      return {
        'margin-left':'0px',
        'margin-top':'28px',
        'z-index':9
      }
    }
    $scope.get_arout_header_style_multipop = function() {
      return {
        'margin-left':'0px',
        'margin-top':'28px',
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
          var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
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
      $scope.data.pos['P'+channel].arout = $scope.chs[channel].arout;
    }

    $scope.set_lcamera = function(channel){
      for(var j = 0; j < $scope.MaxChannel; j++){
        $scope.chs[j].lcamera = '';
      }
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
      if($scope.chs[channel].lcamera == '000000000000000000000000000000000000000000000000'){
        $scope.chs[channel].lcamera_num = 'N/A';
      }
      $scope.data.pos['P'+channel].lcamera = $scope.chs[channel].lcamera;
    }

    $scope.set_lcamera_all = function(){
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.chs[i].lcamera = '';
        $scope.chs[i].lcamera_num = '';
      }
      $scope.all_num_lcamera = '';
      $scope.all_num_lcamera_num = '';

      for(var j = 0; j < $scope.MaxChannel; j++){
        if($scope['cam' + j]){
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
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.chs[i].lcamera[j] == 1){
            if($scope.chs[i].lcamera_num != 0){
              $scope.chs[i].lcamera_num += ", " + (j+1).toString();
            }else {
              $scope.chs[i].lcamera_num += (j+1).toString();
            }
          }
        }
        if($scope.chs[i].lcamera == '000000000000000000000000000000000000000000000000'){
          $scope.chs[i].lcamera_num = 'N/A';
        }
        $scope.data.pos['P'+i].lcamera = $scope.chs[i].lcamera;
      }
    };
    $scope.set_arout_all = function(){
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.chs[i].arout = '';
        $scope.chs[i].arout_num = '';
      }
      $scope.all_num_arout = '';
      $scope.all_num_arout_num = '';

      for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
        if($scope['alarm_out' + j]){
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
      for(var i = 0; i < $scope.MaxChannel; i++){
        if($scope.all_num_arout[i] == 1){
          if($scope.all_num_arout_num != 0){
            $scope.all_num_arout_num += ", " + (i+1).toString();
          }else {
            $scope.all_num_arout_num += (i+1).toString();
          }
        }
        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          if($scope.chs[i].arout[j] == 1){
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
        $scope.data.pos['P'+i].arout = $scope.chs[i].arout;
      }

      for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + 16); i++){
        if($scope['alarm_out_al' + i]){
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
      for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL + 16); i++){
        if($scope.all_num_arout[i] == 1){
          var alarmChar  = $scope.getNvrAlarmOutString(i-($scope.MAX_LIMIT_CHANNEL-1));
          if($scope.all_num_arout_num != 0){
            $scope.all_num_arout_num += ", " + alarmChar;
          }else {
            $scope.all_num_arout_num += alarmChar;
          }
        }
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.chs[j].arout[i] == 1){
            var alarmChar  = $scope.getNvrAlarmOutString(i-($scope.MAX_LIMIT_CHANNEL-1));
            if($scope.chs[j].arout_num != 0){
              $scope.chs[j].arout_num += ", " + alarmChar;
            }else {
              $scope.chs[j].arout_num += alarmChar;
            }
          }
          if($scope.chs[j].arout == '000000000000000000000000000000000000000000000000'){
            $scope.chs[j].arout_num = 'N/A';
          }
          $scope.data.pos['P'+j].arout = $scope.chs[j].arout;
        }
      }
    }

    $scope.togglepopup_arout_all = function(){
      $scope.set_arout_all();
      $scope.header_popup = $scope.header_popup === false ? true: false;
    }

    $scope.togglepopup = function(channel){
      $scope.set_lcamera(channel);
      $scope.chs[channel].cam_popup = $scope.chs[channel].cam_popup === false ? true: false;
    }

    $scope.togglepopup_all = function(){
      $scope.set_lcamera_all();
      $scope.cam_header_popup = $scope.cam_header_popup === false ? true: false;
    }

    $scope.cam_togglepopup = function(channel){
      for(var i = 0; i < $scope.MaxChannel; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.chs[i].lcamera[j] == 1){
            $scope['cam'+(i)+'_ch'+(j)] = true;
          }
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
    }
    $scope.alarm_cam_togglepopup = function(channel){
      for(var i = 0; i < $scope.MaxChannel; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.chs[i].arout[j] == 1){
            $scope['alarm_out'+i+'_cam'+j] = true;
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          if(parseInt($scope.data.pos['P'+i].arout[j]) == 1){
            $scope['alarm_out'+i+'_cam'+j+'_nvr'] = true;
          }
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
    }
    $scope.cam_togglepopup_nvr = function(channel){
      for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.alarm_in_nvr[i].lcamera[j] == 1){
            $scope['cam'+(i)+'_ch'+(j)+'_nvr'] = true;
          }
        }
      }
      $scope.alarm_in_nvr[channel].cam_popup = $scope.alarm_in_nvr[channel].cam_popup === false ? true: false;
    }
    $scope.alarm_cam_togglepopup_nvr = function(channel){
      for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.alarm_in_nvr[i].arout[j] == 1){
            $scope['alarm_cam'+(i)+'_cam'+(j) + '_nvr'] = true;
          }
        }
      }
      for(var i = 0; i < $scope.alarm_sensor_NVR; i++){
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          if(parseInt($scope.data.pos['P'+i].arout[j]) == 1){
            $scope['alarm_out'+i+'_al'+j+'_nvr'] = true;
          }
        }
      }
      $scope.alarm_in_nvr[channel].alarm_popup = $scope.alarm_in_nvr[channel].alarm_popup === false ? true: false;
    }

    $scope.togglepopup_nvr = function(channel) {
      $scope.set_lcamera_nvr(channel);
      $scope.alarm_in_nvr[channel].cam_popup = $scope.alarm_in_nvr[channel].cam_popup === false ? true: false;
    }

    $scope.alarm_togglepopup = function(channel) {
      $scope.set_arout(channel);
      $scope.chs[channel].alarm_popup = $scope.chs[channel].alarm_popup === false ? true: false;
    }

    $scope.alarm_togglepopup_nvr = function(channel) {
      $scope.set_arout_nvr(channel);
      $scope.alarm_in_nvr[channel].alarm_popup = $scope.alarm_in_nvr[channel].alarm_popup === false ? true: false;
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

    $scope.get_class_alarm_al_button = function(num_cam, channel) {
      $scope['alarm_cam'+num_cam+'_al'+channel] = $scope['alarm_cam'+num_cam+'_al'+channel] === true ? false: true;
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
          channel: function () {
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
            modalInstance = init_modal('views/modal/preset.html', 'PresetCtrl_pos', 'sm', channel);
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

.controller('PresetCtrl_pos', function ($scope, $modalInstance, channel, languageModule) {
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
    for(var j = 1; j < $scope.data.pos['P'+i].preset_PCNT+1; j++){
      $scope.presets[i][j] = {
        name: $scope.data.pos['P'+i].cam['C'+(j-1)]['preset_'+(j-1)+'_name'],
        num: $scope.data.pos['P'+i].cam['C'+(j-1)]['preset_'+(j-1)+'_num']
      }
    }
  }
  for(var i = 0; i < $scope.MaxChannel; i++){
    $scope.current_preset[i] = $scope.data.pos['P'+channel].cam['C'+i].preset_num;
  }
  //console.log($scope.presets);
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.data.pos['P'+channel].cam['C'+i].preset_num = $scope.current_preset[i];
    }
    $modalInstance.close();
  };
});