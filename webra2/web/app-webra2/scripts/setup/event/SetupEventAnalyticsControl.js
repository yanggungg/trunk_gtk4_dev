'use strict';

angular.module('webra.setup.event.analytics', [
  ])
  .controller('SetupEventAnalyticsCtrl', function ($scope, $modal, $log, infoModule, loginModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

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

    $scope.table_row = function(ch){
      return {'event_table_li_even': (ch % 2 == 0), 'event_table_li': (ch % 2 == 1)};
    }

    $scope.modal_open = function (name, channel) {
      var modalInstance;
        switch(name) {
          case 'preset':
            modalInstance = init_modal('views/modal/preset.html', 'PresetCtrl_vca', 'sm', channel);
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
      $scope.sequrinet = infoModule.getSequrinetEnable();
      $scope.chs = new Array($scope.MaxChannel);
      $scope.arout_nvr = new Array(infoModule.getDeviceSensor().ALARM_DVR);
      $scope.presets = new Array($scope.MaxChannel);
      $scope.all_num_arout = "";
      $scope.all_arout_label = "N/A"
      $scope.buzzer = 1;
      $scope.vpopup = 1;
      $scope.email = 1;
      $scope.ftp = 1;
      $scope.mobilepush = 1;
      $scope.MAX_LIMIT_CHANNEL = 32;

      
      for( var i = 0 ; i < $scope.arout_nvr.length; i++ ){
        $scope.arout_nvr[i] = {};

        if ( isSupportDigitalArout() ){
          $scope.arout_nvr[i].is_relay = i < infoModule.ALARM_DVR_R 
        }else{
          $scope.arout_nvr[i].is_relay = false 
        }
      }

      for(var ch=0; ch < $scope.MaxChannel; ch++) {
        $scope.presets[ch] = new Array(data.analytics[ch].preset_count+1);
        $scope.chs[ch] = {
          alarm_popup: true,
          arout: '',
          arout_label: ''
        };
        
        $scope.chs[ch].title = infoModule.getCameraTitle()["name"+ch];
        
        $scope['alarm_out'+ch] = false;
        $scope.not_support_ptz = infoModule.getNotSupportPTZ() || loginModule.checkAuth(loginModule.AuthKey['PTZ']) === 1;

        $scope.data.analytics[ch].arout_label = '';
        var arout_data = $scope.data.analytics[ch].arout;
        for(var j=0; j < arout_data.length; j++){
          //alarm popup div 안에 버튼 색깔 변경
          var arout = parseInt(arout_data[j]);

          if(j<$scope.MaxChannel) {
            $scope['alarm_cam'+ch+'_ch'+j] = false;
            var temp_arout_data = parseInt(arout_data[j]);

            if(isNaN(temp_arout_data) == false && temp_arout_data == 1){
              if ($scope.data.analytics[ch].arout_label.length == 0) {
                $scope.data.analytics[ch].arout_label += (j+1).toString();
              } else {
                $scope.data.analytics[ch].arout_label += ", " + (j+1).toString();
              }
            }

          } else {
            if(isNaN(arout) == false && arout == 1) {
              var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
              if($scope.data.analytics[ch].arout_label.length == 0) {
                $scope.data.analytics[ch].arout_label += alarmChar;
              } else {
                $scope.data.analytics[ch].arout_label += ", " + alarmChar;
              }
            }

          }

          //style init
          if(j<infoModule.getDeviceSensor().ALARM_DVR+$scope.MAX_LIMIT_CHANNEL) {
            $scope['alarm_cam' + ch +'_ch' + j + '_nvr'] = false;
          }
          
        }

        if ($scope.data.analytics[ch].arout_label.length == 0) {
          $scope.data.analytics[ch].arout_label = "N/A";
        }

        if ($scope.data.analytics[ch].buzzer == false) {$scope.buzzer = 0;}
        if ($scope.data.analytics[ch].vpopup == false) {$scope.vpopup = 0;}
        if ($scope.data.analytics[ch].email == false) {$scope.email = 0;}
        if ($scope.data.analytics[ch].ftp == false) {$scope.ftp = 0;}
        if ($scope.data.analytics[ch].mobilepush == false) {$scope.mobilepush = 0;}

      }

      $scope.pageInit($scope.data);
    };
    
    $scope.header_popup = true;
    
    $scope.alarm_header_toggle = function() {
      $scope.header_popup = $scope.header_popup === false ? true: false;
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.chs[i].alarm_popup = true;
      }
    }

    $scope.alarm_header_multipopup = function() {
      if($scope.header_popup) {
        return true;
      } else
        return false;
    }
    $scope.alarm_togglepopup = function(channel) {
      for(var i = 0; i < $scope.MaxChannel; i++){
        var arout_data = $scope.data.analytics[i].arout;
        
        for(var j = 0; j < $scope.MaxChannel; j++){
          if(arout_data[j] == 1){
            $scope['alarm_cam'+i+'_ch'+j] = true;
          }
        }

        for(var j = $scope.MAX_LIMIT_CHANNEL; j < infoModule.getDeviceSensor().ALARM_DVR+$scope.MAX_LIMIT_CHANNEL; j++){
          if(parseInt(arout_data[j]) == 1){
            $scope['alarm_cam'+i+'_ch'+j+'_nvr'] = true;
          }
        }

        if(i == channel){
          $scope.chs[channel].alarm_popup = $scope.chs[channel].alarm_popup === false ? true: false;
        }else{
          $scope.chs[i].alarm_popup = true;
        }
      }
      $scope.header_popup = true;
    }

    $scope.confirmAllCheckboxIsChecked = function(param_category){
      var category_list = ["buzzer", "vpopup", "email", "ftp", "mobilepush"];

      //category check.
      if(param_category == null || param_category == undefined) {return false;}
      if(category_list.indexOf(param_category) < 0) {return false;}

      var is_all_checked = true;
      for(var i=0; i<$scope.MaxChannel; i++) {
        if ($scope.data.analytics[i][param_category] != 1) {
          is_all_checked = false;
        }
      }

      if(is_all_checked == true) {
        $scope[param_category] = 1;
      } else {
        $scope[param_category] = 0;
      }
    }

    $scope.get_class_alarm_toggle_button = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_cam'+num_cam+'_ch'+channel], 'btn-default': !$scope['alarm_cam'+num_cam+'_ch'+channel]};
    }
    $scope.get_class_alarm_toggle_button_nvr = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_cam'+num_cam+'_ch'+channel+'_nvr'], 'btn-default': !$scope['alarm_cam'+num_cam+'_ch'+channel+'_nvr']};
    }
    $scope.get_class_alarm_out_button = function(num_cam, channel) {
      $scope['alarm_cam'+num_cam+'_ch'+channel] = $scope['alarm_cam'+num_cam+'_ch'+channel] === true ? false: true;
    }
    $scope.get_class_alarm_out_button_nvr = function(num_cam, channel) {
      $scope['alarm_cam'+num_cam+'_ch'+channel+'_nvr'] = $scope['alarm_cam'+num_cam+'_ch'+channel+'_nvr'] === true ? false: true;
    }
    $scope.get_class_alarm_al_toggle_button = function(channel) {
      return {'btn-warning': $scope['alarm_cam'+channel+'_al'], 'btn-default': !$scope['alarm_cam'+channel+'_al']};
    }
    $scope.get_class_cam_toggle_button_all = function(channel) {
      return {'btn-warning': $scope['alarm_out'+channel], 'btn-default': !$scope['alarm_out'+channel]};
    }
    $scope.get_class_alarm_out_toggle_button_all = function(channel) {
      return {'btn-warning': $scope['alarm_out_al'+channel], 'btn-default': !$scope['alarm_out_al'+channel]};
    }
    $scope.get_class_alarm_al_button = function(channel) {
      $scope['alarm_cam'+channel+'_al'] = $scope['alarm_cam'+channel+'_al'] === true ? false: true;
    }
    $scope.get_class_cam_button_all = function(channel){
      $scope['alarm_out'+channel] = $scope['alarm_out'+channel] === true ? false: true;
    }
    $scope.get_class_alarm_out_button_all = function(channel){
      $scope['alarm_out_al'+channel] = $scope['alarm_out_al'+channel] === true ? false: true;
    }

    $scope.get_style_alarm_multipop = function(index) {
      var value_margin_top = 28;
      return {
        'margin-top':value_margin_top+'px',
        'z-index':9
      }
    }
    $scope.get_arout_header_style_multipop = function() {
      return {
        'margin-top':'28px',
        'z-index':9
      }
    }

    $scope.set_arout = function(channel){
      $scope.data.analytics[channel].arout = '';
      $scope.data.analytics[channel].arout_label = '';

      for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
        if($scope['alarm_cam' + channel + '_ch' + j]){
          $scope.data.analytics[channel].arout += '1';
        }
        else{
          $scope.data.analytics[channel].arout += '0';
        }
      }

      for(var j = 0; j < $scope.MaxChannel; j++){
        if($scope.data.analytics[channel].arout[j] == 1){
          if($scope.data.analytics[channel].arout_label.length == 0){
            $scope.data.analytics[channel].arout_label += (j+1).toString();
          }else {
            $scope.data.analytics[channel].arout_label += ", " + (j+1).toString();
          }
        }
      }

      for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL+16); j++){
        if($scope['alarm_cam' + channel + '_ch' + j + '_nvr']){
          var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
          if($scope.data.analytics[channel].arout_label.length == 0){
            $scope.data.analytics[channel].arout_label += alarmChar;
          }else {
            $scope.data.analytics[channel].arout_label += ", " + alarmChar;
          }
          $scope.data.analytics[channel].arout += '1';
        } else{
          $scope.data.analytics[channel].arout += '0';
        }
      }
      if($scope.data.analytics[channel].arout == '000000000000000000000000000000000000000000000000'){
        $scope.data.analytics[channel].arout_label = 'N/A';
      }

    }

    $scope.set_arout_all = function(){
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.data.analytics[i].arout = '';
        $scope.data.analytics[i].arout_label = '';
      }
      $scope.all_num_arout = '';
      $scope.all_arout_label = '';

      for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
        if($scope['alarm_out' + j]){
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.data.analytics[i].arout += '1';
          }
          $scope.all_num_arout += '1';
        }
        else{
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.data.analytics[i].arout += '0';
          }
          $scope.all_num_arout += '0';
        }
      }
      
      for(var i = 0; i < $scope.MaxChannel; i++){
        if($scope.all_num_arout[i] == 1){
          if($scope.all_arout_label != 0){
            $scope.all_arout_label += ", " + (i+1).toString();
          }else {
            $scope.all_arout_label += (i+1).toString();
          }
        }

        for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
          if($scope.data.analytics[i].arout[j] == 1){
            if($scope.data.analytics[i].arout_label != 0){
              $scope.data.analytics[i].arout_label += ", " + (j+1).toString();
            }else {
              $scope.data.analytics[i].arout_label += (j+1).toString();
            }
          }
        }

        if($scope.data.analytics[i].arout == '000000000000000000000000000000000000000000000000'){
          $scope.data.analytics[i].arout_label = 'N/A';
        }
      }

      for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL+16); i++){
        if($scope['alarm_out_al' + i]){
          for(var j = 0; j < $scope.MaxChannel; j++){
            $scope.data.analytics[j].arout += '1';
          }
          $scope.all_num_arout += '1';
        } else {
          for(var j = 0; j < $scope.MaxChannel; j++){
            $scope.data.analytics[j].arout += '0';
          }
          $scope.all_num_arout += '0';
        }
      }

      for(var i = $scope.MAX_LIMIT_CHANNEL; i < ($scope.MAX_LIMIT_CHANNEL+16); i++){
        if($scope.all_num_arout[i] == 1){
          var alarmChar  = $scope.getNvrAlarmOutString(i-($scope.MAX_LIMIT_CHANNEL-1));
          if($scope.all_arout_label != 0){
            $scope.all_arout_label += ", " + alarmChar;
          }else {
            $scope.all_arout_label += alarmChar;
          }
        }
        for(var j = 0; j < $scope.MaxChannel; j++) {
          if($scope.data.analytics[j].arout[i] == 1){
            var alarmChar  = $scope.getNvrAlarmOutString(i-($scope.MAX_LIMIT_CHANNEL-1));
            if($scope.data.analytics[j].arout_label != 0){
              $scope.data.analytics[j].arout_label += ", " + alarmChar;
            }else {
              $scope.data.analytics[j].arout_label += alarmChar;
            }
          }
          if($scope.data.analytics[j].arout == '000000000000000000000000000000000000000000000000'){
            $scope.data.analytics[j].arout_label = 'N/A';
          }

        }
      }
    }

    $scope.togglepopup_arout_all = function(){
      $scope.set_arout_all();
      $scope.header_popup = $scope.header_popup === false ? true: false;
    }

    $scope.togglepopup = function(channel){
      $scope.set_arout(channel);
      $scope.chs[channel].alarm_popup = $scope.chs[channel].alarm_popup === false ? true: false;
    }

    $scope.alarm_visibleMultiPopup = function(channel){
      if($scope.chs[channel].alarm_popup){
        return true;
      } else {
        return false;
      }
    }

    $scope.set_preset = function(){
      // $scope.data.analytics[ch].preset = val;
    }
    $scope.set_buzzer = function(){
      $scope.confirmAllCheckboxIsChecked("buzzer");
    }
    $scope.set_vpopup = function(){
      $scope.confirmAllCheckboxIsChecked("vpopup");
    }
    $scope.set_email = function(){
      $scope.confirmAllCheckboxIsChecked("email");
    }
    $scope.set_ftp = function(){
      $scope.confirmAllCheckboxIsChecked("ftp");
    }
    $scope.set_mobile_push = function(){
      $scope.confirmAllCheckboxIsChecked("mobilepush");
    }
    $scope.set_dbknock = function() {
      $scope.double_knock = '';
    }

    $scope.change_all = function(param_type){
      var category_list = ["buzzer", "vpopup", "email", "ftp", "mobilepush", "double_knock"];

      if (typeof param_type != 'string') {return false;};
      if (category_list.indexOf(param_type) < 0) {return false;}

      for(var ch=0; ch<$scope.MaxChannel; ch++) {
        $scope.data.analytics[ch][param_type] = $scope[param_type];
      }

      return true;
    }

    $scope.sequrinet_enabled = function(param_tabname){
      if($scope.sequrinet){
        return {'width':'72px'}
      }else {
        return {'width':'90px'}
      }
    }
  })
  .controller('PresetCtrl_vca', function ($scope, $modalInstance, channel, languageModule) {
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
      for(var j = 1; j < $scope.data.analytics[i].preset_count+1; j++){
        $scope.presets[i][j] = {
          name: $scope.data.analytics[i].camera[(j-1)]['preset_'+(j-1)+'_name'],
          num: $scope.data.analytics[i].camera[(j-1)]['preset_'+(j-1)+'_num']
        }
      }
    }

    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.current_preset[i] = $scope.data.analytics[channel].camera[i].preset_num;
    }

    //console.log($scope.presets);
    $scope.cancel = function() {
      $modalInstance.dismiss('close');
    };

    $scope.ok = function () {
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.data.analytics[channel].camera[i].preset_num = $scope.current_preset[i];
      }
      $modalInstance.close();
    };
  });