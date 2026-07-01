'use strict';

angular.module('webra.setup.event.vca', [
  ])
  .controller('SetupEventVcaCtrl', function ($scope, $modal, $log, infoModule) {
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

    $scope.initController = function(data) {
      //console.log("init View Controller - Event Vca");
      $scope.sequrinet = infoModule.getSequrinetEnable();
      $scope.is_activated_dmva = infoModule.activated_license.is_activated_dmva;
      $scope.is_activated_dmva_cnt = 0;
      $scope.chs = new Array($scope.MaxChannel);
      $scope.arout_nvr = new Array(infoModule.getDeviceSensor().ALARM_DVR);
      $scope.presets = new Array($scope.MaxChannel);
      $scope.all_num_arout = "";
      $scope.all_num_arout_num = "---";
      $scope.MAX_LIMIT_CHANNEL = 32;

      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.presets[i] = new Array($scope.data.vca['V'+i].preset_PCNT + 1);
      }
      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.chs[i] = {
          alarm_popup: true,
          arout: '',
          arout_num: '',
          preset: 0,
          buzzer: 0,
          vpopup: 0,
          email: 0,
          ftp: 0,
          mobilepush: 0
        };
        $scope.chs[i].arout = data.vca['V'+i].arout
        $scope.chs[i].preset = data.vca['V'+i].preset;
        $scope.chs[i].buzzer = data.vca['V'+i].buzzer;
        $scope.chs[i].vpopup = data.vca['V'+i].vpopup;
        $scope.chs[i].email = data.vca['V'+i].email;
        $scope.chs[i].ftp = data.vca['V'+i].ftp;
        $scope.chs[i].mobilepush = data.vca['V'+i].mobilepush;
        $scope.chs[i].title = infoModule.getCameraTitle()["name"+i];
        $scope['alarm_out'+i] = false;
        $scope.not_support_ptz = infoModule.getNotSupportPTZ();

        //alarm popup div 안에 버튼 색깔 변경
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['alarm_cam'+i+'_ch'+j] = false;
          if($scope.chs[i].arout[j].toString() == 1){
            if($scope.chs[i].arout_num != 0){
              $scope.chs[i].arout_num += ", " + (j+1).toString();
            }else {
              $scope.chs[i].arout_num += (j+1).toString();
            }
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          $scope['alarm_cam' + i +'_ch' + j + '_nvr'] = false;
        }
        if($scope.chs[i].arout == '000000000000000000000000000000000000000000000000'){
          $scope.chs[i].arout_num = 'N/A';
        }
        for(j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
          if($scope.chs[i].arout[j].toString() == 1){
            if($scope.chs[i].arout_num != 0){
              $scope.chs[i].arout_num += ", " + "A" + (j-($scope.MAX_LIMIT_CHANNEL-1)).toString();
            }else {
              $scope.chs[i].arout_num += "A" + (j-($scope.MAX_LIMIT_CHANNEL-1)).toString();
            }
          }
        }

        if($scope.is_activated_dmva[i] == false) {
          $scope.is_activated_dmva_cnt ++;
        }
      }

      $scope.pageInit($scope.data);
      
      $scope.confirmAllCheckboxIsChecked("buzzer");
      $scope.confirmAllCheckboxIsChecked("vpopup");
      $scope.confirmAllCheckboxIsChecked("email");
      $scope.confirmAllCheckboxIsChecked("ftp");
      $scope.confirmAllCheckboxIsChecked("mobilepush");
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
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.chs[i].arout[j] == 1){
            $scope['alarm_cam'+i+'_ch'+j] = true;
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          if(parseInt($scope.data.vca['V'+i].arout[j]) == 1){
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
        if ($scope.data.vca['V'+i][param_category] == false) {
          is_all_checked = false;
        }
      }

      if(is_all_checked == true) {
        $scope[param_category] = true;
      } else {
        $scope[param_category] = false;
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
      $scope.chs[channel].arout = '';
      $scope.chs[channel].arout_num = '';
      for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
        if($scope['alarm_cam' + channel + '_ch' + j]){
          $scope.chs[channel].arout += '1';
        }
        else{
          $scope.chs[channel].arout += '0';
        }
      }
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
        if($scope['alarm_cam' + channel + '_ch' + j + '_nvr']){
          if($scope.chs[channel].arout_num != 0){
            $scope.chs[channel].arout_num += ", " + "A" + (j-($scope.MAX_LIMIT_CHANNEL-1)).toString();
          }else {
            $scope.chs[channel].arout_num += "A" + (j-($scope.MAX_LIMIT_CHANNEL-1)).toString();
          }
          $scope.chs[channel].arout += '1';
        } else{
          $scope.chs[channel].arout += '0';
        }
      }
      if($scope.chs[channel].arout == '000000000000000000000000000000000000000000000000'){
        $scope.chs[channel].arout_num = 'N/A';
      }
      //console.log($scope.chs[channel].arout);
      //console.log($scope.chs[channel].arout_num);
      $scope.data.vca['V'+channel].arout = $scope.chs[channel].arout;
    }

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
        $scope.data.vca['V'+i].arout = $scope.chs[i].arout;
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
          if($scope.all_num_arout_num != 0){
            $scope.all_num_arout_num += ", " + "A" + (i-($scope.MAX_LIMIT_CHANNEL-1)).toString();
          }else {
            $scope.all_num_arout_num += "A" + (i-($scope.MAX_LIMIT_CHANNEL-1)).toString();
          }
        }
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.chs[j].arout[i] == 1){
            if($scope.chs[j].arout_num != 0){
              $scope.chs[j].arout_num += ", " + "A" + (i-($scope.MAX_LIMIT_CHANNEL-1)).toString();
            }else {
              $scope.chs[j].arout_num += "A" + (i-($scope.MAX_LIMIT_CHANNEL-1)).toString();
            }
          }
          if($scope.chs[j].arout == '000000000000000000000000000000000000000000000000'){
            $scope.chs[j].arout_num = 'N/A';
          }
          $scope.data.vca['V'+j].arout = $scope.chs[j].arout;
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
        var ret = true;
        return ret;
      }
      else
        return false;
    }

    $scope.set_preset = function(ch, val){
      $scope.data.vca['V'+ch].preset = val;
    }
    $scope.set_buzzer = function(ch, val){
      $scope.data.vca['V'+ch].buzzer = val;
      $scope.confirmAllCheckboxIsChecked("buzzer");
    }
    $scope.set_vpopup = function(ch, val){
      $scope.data.vca['V'+ch].vpopup = val;
      $scope.confirmAllCheckboxIsChecked("vpopup");
    }
    $scope.set_email = function(ch, val){
      $scope.data.vca['V'+ch].email = val;
      $scope.confirmAllCheckboxIsChecked("email");
    }
    $scope.set_ftp = function(ch, val){
      $scope.data.vca['V'+ch].ftp = val;
      $scope.confirmAllCheckboxIsChecked("ftp");
    }
    $scope.set_mobile_push = function(ch, val){
      $scope.data.vca['V'+ch].mobilepush = val;
      $scope.confirmAllCheckboxIsChecked("mobilepush");
    }

    $scope.change_all = function(type, val){
      //console.log(typeof val);
      switch(type){
        case 'buzzer':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_buzzer(i, val);
            $scope.chs[i].buzzer = val;
          }
        break
        case 'email':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_email(i, val);
            $scope.chs[i].email = val;
          }
        break
        case 'ftp':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_ftp(i, val);
            $scope.chs[i].ftp = val;
          }
        break
        case 'vpopup':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_vpopup(i, val);
            $scope.chs[i].vpopup = val;
          }
        break
        case 'mobilepush':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.set_mobile_push(i, val);
            $scope.chs[i].mobilepush = val;
          }
        break
      }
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
      for(var j = 1; j < $scope.data.vca['V'+i].preset_PCNT+1; j++){
        $scope.presets[i][j] = {
          name: $scope.data.vca['V'+i].cam['C'+(j-1)]['preset_'+(j-1)+'_name'],
          num: $scope.data.vca['V'+i].cam['C'+(j-1)]['preset_'+(j-1)+'_num']
        }
      }
    }
    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.current_preset[i] = $scope.data.vca['V'+channel].cam['C'+i].preset_num;
    }
    //console.log($scope.presets);
    $scope.cancel = function() {
      $modalInstance.dismiss('close');
    };
    $scope.ok = function () {
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.data.vca['V'+channel].cam['C'+i].preset_num = $scope.current_preset[i];
      }
      $modalInstance.close();
    };
  });