'use strict';

angular.module('webra.setup.event.system', [
    'webra.module.info'
  ])
  .controller('SetupEventSystemCtrl', function ($scope, $log, infoModule, languageModule) {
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
      //console.log("init View Controller - Event System");
      $scope.sequrinet = infoModule.getSequrinetEnable();
      $scope.event_type_disk = ['over','full','exhau','smart','nodisk'];
      $scope.event_type_rec = ['pstart'];
      $scope.event_type_sys = ['booting','logon_fail','fan_fail','temper_fail','poe_fail'];
      $scope.event_type_net = ['eth_trouble','rfail','ddns_fail','dhcp_fail', 'aibox_trouble'];
      $scope.action_type = ['email','arout','ftp','buzzer','osdpopup','mobile','mobilepush'];
      $scope.arout_num_disk = new Array($scope.event_type_disk.length);
      $scope.arout_num_rec = new Array($scope.event_type_rec.length);
      $scope.arout_num_sys = new Array($scope.event_type_sys.length);
      $scope.arout_num_net = new Array($scope.event_type_net.length);
      $scope.MAX_LIMIT_CHANNEL = 32;

      $scope.option_retry_times = new Array();
      $scope.option_retry_times.push({ "val" : 5, "name":languageModule.getString("Retry 5 times")});
      $scope.option_retry_times.push({ "val" : 4, "name":languageModule.getString("Retry 4 times")});
      $scope.option_retry_times.push({ "val" : 3, "name":languageModule.getString("Retry 3 times")});
      $scope.option_retry_times.push({ "val" : 2, "name":languageModule.getString("Retry 2 times")});
      $scope.option_retry_times.push({ "val" : 1, "name":languageModule.getString("Retry 1 more")});
      
      $scope.disk_type_name = [
        'OVERWRITE START EVENT',
        'DISK FULL EVENT',
        'DISK SPACE EXHAUSTED EVENT',
        'S.M.A.R.T EVENT',
        'NO DISK EVENT'
      ];
      $scope.rec_type_name = [
        'PANIC RECORD START EVENT'
      ];
      $scope.sys_type_name = [
        'BOOTING EVENT',
        'LOGIN FAIL EVENT',
        'FAN FAIL EVENT',
        'TEMPERATURE FAIL EVENT',
        'POE FAIL EVENT'
      ];
      $scope.net_type_name = [
        'INTERNET CONNECTION TROUBLE EVENT',
        'REMOTE LOGIN FAIL EVENT',
        'DDNS UPDATE FAIL EVENT',
        'IP CONFLICT EVENT',
        'TROUBLE IN AI BOX CONNECTION'
      ]

      // IF NOT SUPPORT AIBOX THEN REMOVE AIBOX_TROUBLE EVENT SETUP
      if( !infoModule.supported_va.is_supported_aibox ){
        var removeIdx = -1;
        $scope.event_type_net.forEach( function( net, idx ){
          if( net == "aibox_trouble" ){
            removeIdx = idx;
          }
        });
        if( removeIdx != -1 ) $scope.event_type_net.splice( removeIdx, 1 );
        
        removeIdx = -1;
        $scope.net_type_name.forEach( function( net_name, idx ){
          if( net_name == "TROUBLE IN AI BOX CONNECTION" ){
            removeIdx = idx;
          }
        })
        if( removeIdx != -1 ) $scope.net_type_name.splice( removeIdx, 1 );
      }
      

      //채널에다 꼭 채널수대로 알람아웃 표시할꺼 넣어야 ng-repeat 돌릴수가 있음.
      $scope.arout_nvr = new Array(infoModule.getDeviceSensor().ALARM_DVR);
      //for popup dialogue
      $scope.disk_pop = new Array($scope.event_type_disk.length);
      $scope.rec_pop = new Array($scope.event_type_rec.length);
      $scope.sys_pop = new Array($scope.event_type_sys.length);
      $scope.net_pop = new Array($scope.event_type_net.length);

      //disk variable
      $scope.disks = new Array($scope.event_type_disk.length);
      $scope.chs = new Array($scope.MaxChannel);
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.chs[i] = {
          alarm_popup: true
        }
      }
      for(var i = 0; i < infoModule.getDeviceSensor().ALARM_DVR; i++){
        $scope.arout_nvr[i] = {
          alarm_popup: true
        }
      }
      for(var i = 0; i < $scope.event_type_disk.length; i++){
        $scope.arout_num_disk[i] = '';
      }
      for(var i = 0; i < $scope.event_type_rec.length; i++){
        $scope.arout_num_rec[i] = '';
      }
      for(var i = 0; i < $scope.event_type_sys.length; i++){
        $scope.arout_num_sys[i] = '';
      }
      for(var i = 0; i < $scope.event_type_net.length; i++){
        $scope.arout_num_net[i] = '';
      }
      for(var i = 0; i < $scope.event_type_disk.length; i++){
        $scope.disks[i] = new Array($scope.action_type.length);
        $scope.disk_pop[i] = {alarm_popup: true};
      }
      //rec variable
      $scope.recs = new Array($scope.event_type_rec.length);
      for(var i = 0; i < $scope.event_type_rec.length; i++){
        $scope.recs[i] = new Array($scope.action_type.length);
        $scope.rec_pop[i] = {alarm_popup: true};
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['alarm_rec'+i+'_ch'+j] = false;
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          $scope['alarm_rec' + i +'_ch' + j + '_nvr'] = false;
        }
      }
      //sys variable
      $scope.syss = new Array($scope.event_type_sys.length);
      for(var i = 0; i < $scope.event_type_sys.length; i++){
        $scope.syss[i] = new Array($scope.action_type.length);
        $scope.sys_pop[i] = {alarm_popup: true};
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['alarm_sys'+i+'_ch'+j] = false;
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          $scope['alarm_sys' + i +'_ch' + j + '_nvr'] = false;
        }
      }
      //net variable
      $scope.nets = new Array($scope.event_type_net.length);
      for(var i = 0; i < $scope.event_type_net.length; i++){
        $scope.nets[i] = new Array($scope.action_type.length);
        $scope.net_pop[i] = {alarm_popup: true};
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['alarm_net'+i+'_ch'+j] = false;
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          $scope['alarm_net' + i +'_ch' + j + '_nvr'] = false;
        }
      }
      //get data into each variables...
      for(var i = 0; i < $scope.event_type_disk.length; i++){
        for(var j = 0; j < $scope.action_type.length; j++){
          $scope.disks[i][j] = $scope.data.disk[$scope.event_type_disk[i]][$scope.action_type[j]];
        }
      }
      for(var i = 0; i < $scope.event_type_rec.length; i++){
        for(var j = 0; j < $scope.action_type.length; j++){
          $scope.recs[i][j] = $scope.data.rec[$scope.event_type_rec[i]][$scope.action_type[j]];
        }
      }
      for(var i = 0; i < $scope.event_type_sys.length; i++){
        for(var j = 0; j < $scope.action_type.length; j++){
          $scope.syss[i][j] = $scope.data.sys[$scope.event_type_sys[i]][$scope.action_type[j]];
        }
      }
      for(var i = 0; i < $scope.event_type_net.length; i++){
        for(var j = 0; j < $scope.action_type.length; j++){
          $scope.nets[i][j] = $scope.data.net[$scope.event_type_net[i]][$scope.action_type[j]];
        }
      }

      //numbers for disks
      for(var i = 0; i < $scope.event_type_disk.length; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['alarm_disk'+i+'_ch'+j] = false;
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          $scope['alarm_disk' + i +'_ch' + j + '_nvr'] = false;
        }
        if($scope.disks[i][1] == '000000000000000000000000000000000000000000000000'){
          $scope.arout_num_disk[i] = 'N/A';
        }else {
          for(var j = 0; j < $scope.MaxChannel; j++){
            if($scope.disks[i][1][j].toString() == 1){
              if($scope.arout_num_disk[i] != 0){
                $scope.arout_num_disk[i] += ", " + (j+1).toString();
              }else {
                $scope.arout_num_disk[i] += (j+1).toString();
              }
            }
          }
          for(j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
            if($scope.disks[i][1][j].toString() == 1){
              var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
              if($scope.arout_num_disk[i] != 0){
                $scope.arout_num_disk[i] += ", " + alarmChar;
              }else {
                $scope.arout_num_disk[i] += alarmChar;
              }
            }
          }
        }
      }
      //numbers for rec
      for(var i = 0; i < $scope.event_type_rec.length; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['alarm_rec'+i+'_ch'+j] = false;
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          $scope['alarm_rec' + i +'_ch' + j + '_nvr'] = false;
        }
        if($scope.recs[i][1] == '000000000000000000000000000000000000000000000000'){
          $scope.arout_num_rec[i] = 'N/A';
        }else {
          for(var j = 0; j < $scope.MaxChannel; j++){
            if($scope.recs[i][1][j].toString() == 1){
              if($scope.arout_num_rec[i] != 0){
                $scope.arout_num_rec[i] += ", " + (j+1).toString();
              }else {
                $scope.arout_num_rec[i] += (j+1).toString();
              }
            }
          }
          for(j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
            if($scope.recs[i][1][j].toString() == 1){
              var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
              if($scope.arout_num_rec[i] != 0){
                $scope.arout_num_rec[i] += ", " + alarmChar;
              }else {
                $scope.arout_num_rec[i] += alarmChar;
              }
            }
          }
        }
      }
      //numbers for sys
      for(var i = 0; i < $scope.event_type_sys.length; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['alarm_sys'+i+'_ch'+j] = false;
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          $scope['alarm_sys' + i +'_ch' + j + '_nvr'] = false;
        }
        if($scope.syss[i][1] == '000000000000000000000000000000000000000000000000'){
          $scope.arout_num_sys[i] = 'N/A';
        }else {
          for(var j = 0; j < $scope.MaxChannel; j++){
            if($scope.syss[i][1][j].toString() == 1){
              if($scope.arout_num_sys[i] != 0){
                $scope.arout_num_sys[i] += ", " + (j+1).toString();
              }else {
                $scope.arout_num_sys[i] += (j+1).toString();
              }
            }
          }
          for(j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
            if($scope.syss[i][1][j].toString() == 1){
              var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
              if($scope.arout_num_sys[i] != 0){
                $scope.arout_num_sys[i] += ", " + alarmChar;
              }else {
                $scope.arout_num_sys[i] += alarmChar;
              }
            }
          }
        }
      }

      //numbers for net
      for(var i = 0; i < $scope.event_type_net.length; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope['alarm_net'+i+'_ch'+j] = false;
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          $scope['alarm_net' + i +'_ch' + j + '_nvr'] = false;
        }
        if($scope.nets[i][1] == '000000000000000000000000000000000000000000000000'){
          $scope.arout_num_net[i] = 'N/A';
        }else {
          for(var j = 0; j < $scope.MaxChannel; j++){
            if($scope.nets[i][1][j].toString() == 1){
              if($scope.arout_num_net[i] != 0){
                $scope.arout_num_net[i] += ", " + (j+1).toString();
              }else {
                $scope.arout_num_net[i] += (j+1).toString();
              }
            }
          }
          for(j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
            if($scope.nets[i][1][j].toString() == 1){
              var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
              if($scope.arout_num_net[i] != 0){
                $scope.arout_num_net[i] += ", " + alarmChar;
              }else {
                $scope.arout_num_net[i] += alarmChar;
              }
            }
          }
        }
      }

      $scope.pageInit($scope.data);
    };

    $scope.sequrinet_enabled = function(param_tabname){
      if($scope.sequrinet){
        return {'width':'64px'}
      }else {
        return {'width':'80px'}
      }
    }

    $scope.change_all = function(type, val){
      //console.log(val);
      switch(type){
        //disk set all
        case 'disk_buzzer':
          for(var i = 0; i < $scope.event_type_disk.length; i++){
            $scope.set_buzzer_disk($scope.event_type_disk[i], val);
            $scope.disks[i][3] = val;
          }
        break;
        case 'disk_osd':
          for(var i = 0; i < $scope.event_type_disk.length; i++){
            $scope.set_opopup_disk($scope.event_type_disk[i], val);
            $scope.disks[i][4] = val;
          }
        break;
        case 'disk_email':
          for(var i = 0; i < $scope.event_type_disk.length; i++){
            $scope.set_email_disk($scope.event_type_disk[i], val);
            $scope.disks[i][0] = val;
          }
        break;
        case 'disk_ftp':
          for(var i = 0; i < $scope.event_type_disk.length; i++){
            $scope.set_ftp_disk($scope.event_type_disk[i], val);
            $scope.disks[i][2] = val;
          }
        break;
        case 'disk_mobilepush':
          for(var i = 0; i < $scope.event_type_disk.length; i++){
            $scope.set_mobilepush_disk($scope.event_type_disk[i], val);
            $scope.disks[i][6] = val;
          }
        break;
        //record set all
        case 'rec_buzzer':
          for(var i = 0; i < $scope.event_type_rec.length; i++){
            $scope.set_buzzer_rec($scope.event_type_rec[i], val);
            $scope.recs[i][3] = val;
          }
        break;
        case 'rec_osd':
          for(var i = 0; i < $scope.event_type_rec.length; i++){
            $scope.set_opopup_rec($scope.event_type_rec[i], val);
            $scope.recs[i][4] = val;
          }
        break;
        case 'rec_email':
          for(var i = 0; i < $scope.event_type_rec.length; i++){
            $scope.set_email_rec($scope.event_type_rec[i], val);
            $scope.recs[i][0] = val;
          }
        break;
        case 'rec_ftp':
          for(var i = 0; i < $scope.event_type_rec.length; i++){
            $scope.set_ftp_rec($scope.event_type_rec[i], val);
            $scope.recs[i][2] = val;
          }
        break;
        case 'rec_mobilepush':
          for(var i = 0; i < $scope.event_type_rec.length; i++){
            $scope.set_mobilepush_rec($scope.event_type_rec[i], val);
            $scope.recs[i][6] = val;
          }
        break;
        //system set all
        case 'sys_buzzer':
          for(var i = 0; i < $scope.event_type_sys.length; i++){
            $scope.set_buzzer_sys($scope.event_type_sys[i], val);
            $scope.syss[i][3] = val;
          }
        break;
        case 'sys_osd':
          for(var i = 0; i < $scope.event_type_sys.length; i++){
            if(i == 0 || i == 1){
              continue;
            }else {
              $scope.set_opopup_sys($scope.event_type_sys[i], val);
              $scope.syss[i][4] = val;
            }
          }
        break;
        case 'sys_email':
          for(var i = 0; i < $scope.event_type_sys.length; i++){
            $scope.set_email_sys($scope.event_type_sys[i], val);
            $scope.syss[i][0] = val;
          }
        break;
        case 'sys_ftp':
          for(var i = 0; i < $scope.event_type_sys.length; i++){
            $scope.set_ftp_sys($scope.event_type_sys[i], val);
            $scope.syss[i][2] = val;
          }
        break;
        case 'sys_mobilepush':
          for(var i = 0; i < $scope.event_type_sys.length; i++){
            $scope.set_mobilepush_sys($scope.event_type_sys[i], val);
            $scope.syss[i][6] = val;
          }
        break;
        //network set all
        case 'net_buzzer':
          for(var i = 0; i < $scope.event_type_net.length; i++){
            $scope.set_buzzer_net($scope.event_type_net[i], val);
            $scope.nets[i][3] = val;
          }
        break;
        case 'net_osd':
          for(var i = 0; i < $scope.event_type_net.length; i++){
            $scope.set_opopup_net($scope.event_type_net[i], val);
            $scope.nets[i][4] = val;
          }
        break;
        case 'net_email':
          for(var i = 0; i < $scope.event_type_net.length; i++){
            if(i == 3){
              return;
            }else {
              $scope.set_email_net($scope.event_type_net[i], val);
              $scope.nets[i][0] = val;
            }
          }
        break;
        case 'net_ftp':
          for(var i = 0; i < $scope.event_type_net.length; i++){
            if(i == 3){
              return;
            }else {
              $scope.set_ftp_net($scope.event_type_net[i], val);
              $scope.nets[i][2] = val;
            }
          }
        break;
        case 'net_mobilepush':
          for(var i = 0; i < $scope.event_type_net.length; i++){
            if(i == 3){
              return;
            }else {
              $scope.set_mobilepush_net($scope.event_type_net[i], val);
              $scope.nets[i][6] = val;
            }
          }
        break;
      }
    }

    $scope.show_poe_threshold = function(index){
      if(index == 4){
        return true;
      }else{
        return false;
      }
    }
    $scope.set_poe_threshold = function(val){
      $scope.data.sys.poe_fail.threshold = val;
    }
    $scope.showcnt = function(index){
      if(index == 1){
        return true;
      }else{
        return false;
      }
    }
    $scope.show_ddns_cnt_net = function(index){
      if(index == 2){
        return true;
      }else {
        return false;
      }
    }
    $scope.show_rfail_cnt_net = function(index){
      if(index == 1){
        return true;
      }else {
        return false;
      }
    }
    $scope.set_ddns_fail_cnt = function(val){
      $scope.data.net.ddns_fail.cnt = val;
    }
    $scope.set_remote_logon_cnt = function(val){
      $scope.data.net.rfail.cnt = val;
    }
    $scope.set_logon_cnt = function(val){
      $scope.data.sys.logon_fail.cnt = val;
    }
    $scope.showExhau = function(index){
      if(index == 2){
        return true;
      }else{
        return false;
      }
    }
    $scope.set_exhau_threshold = function(val){
      $scope.data.disk.exhau.threshold = val;
    }
    $scope.header_popup_disk = true;
    $scope.alarm_header_toggle_disk = function() {
      $scope.header_popup_disk = $scope.header_popup_disk === false ? true: false;
    }
    $scope.alarm_header_multipopup_disk = function() {
      if($scope.header_popup_disk) {
        return true;
      } else
        return false;
    }
    //disk
    $scope.get_style_alarm_multipop_disk = function(index) {
      var value_margin_top = 0;

      return {
        'margin-top':value_margin_top+'px',
        'z-index':9
      }
    }
    //rec
    $scope.get_style_alarm_multipop_rec = function(index) {
      var value_margin_top = 0;

      return {
        'margin-top':value_margin_top+'px',
        'z-index':9
      }
    }
    //sys
    $scope.get_style_alarm_multipop_sys = function(index) {
      var value_margin_top = 0;

      return {
        'margin-top':value_margin_top+'px',
        'z-index':9
      }
    }
    //net
    $scope.get_style_alarm_multipop_net = function(index) {
      var value_margin_top = 0;

      return {
        'margin-top':value_margin_top+'px',
        'z-index':9
      }
    }
    //disk
    $scope.get_class_alarm_out_button_disk = function(num_cam, channel) {
      $scope['alarm_disk'+num_cam+'_ch'+channel] = $scope['alarm_disk'+num_cam+'_ch'+channel] === true ? false: true;
    }
    $scope.get_class_alarm_toggle_button_disk = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_disk'+num_cam+'_ch'+channel], 'btn-default': !$scope['alarm_disk'+num_cam+'_ch'+channel]};
    }
    $scope.get_class_alarm_out_button_disk_nvr = function(num_cam, channel) {
      $scope['alarm_disk'+num_cam+'_ch'+channel+'_nvr'] = $scope['alarm_disk'+num_cam+'_ch'+channel+'_nvr'] === true ? false: true;
    }
    $scope.get_class_alarm_toggle_button_disk_nvr = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_disk'+num_cam+'_ch'+channel+'_nvr'], 'btn-default': !$scope['alarm_disk'+num_cam+'_ch'+channel+'_nvr']};
    }
    //rec
    $scope.get_class_alarm_out_button_rec = function(num_cam, channel) {
      $scope['alarm_rec'+num_cam+'_ch'+channel] = $scope['alarm_rec'+num_cam+'_ch'+channel] === true ? false: true;
    }
    $scope.get_class_alarm_toggle_button_rec = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_rec'+num_cam+'_ch'+channel], 'btn-default': !$scope['alarm_rec'+num_cam+'_ch'+channel]};
    }
    $scope.get_class_alarm_out_button_rec_nvr = function(num_cam, channel) {
      $scope['alarm_rec'+num_cam+'_ch'+channel+'_nvr'] = $scope['alarm_rec'+num_cam+'_ch'+channel+'_nvr'] === true ? false: true;
    }
    $scope.get_class_alarm_toggle_button_rec_nvr = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_rec'+num_cam+'_ch'+channel+'_nvr'], 'btn-default': !$scope['alarm_rec'+num_cam+'_ch'+channel+'_nvr']};
    }
    //sys
    $scope.get_class_alarm_out_button_sys = function(num_cam, channel) {
      $scope['alarm_sys'+num_cam+'_ch'+channel] = $scope['alarm_sys'+num_cam+'_ch'+channel] === true ? false: true;
    }
    $scope.get_class_alarm_toggle_button_sys = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_sys'+num_cam+'_ch'+channel], 'btn-default': !$scope['alarm_sys'+num_cam+'_ch'+channel]};
    }
    $scope.get_class_alarm_out_button_sys_nvr = function(num_cam, channel) {
      $scope['alarm_sys'+num_cam+'_ch'+channel+'_nvr'] = $scope['alarm_sys'+num_cam+'_ch'+channel+'_nvr'] === true ? false: true;
    }
    $scope.get_class_alarm_toggle_button_sys_nvr = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_sys'+num_cam+'_ch'+channel+'_nvr'], 'btn-default': !$scope['alarm_sys'+num_cam+'_ch'+channel+'_nvr']};
    }
    //net
    $scope.get_class_alarm_out_button_net = function(num_cam, channel) {
      $scope['alarm_net'+num_cam+'_ch'+channel] = $scope['alarm_net'+num_cam+'_ch'+channel] === true ? false: true;
    }
    $scope.get_class_alarm_toggle_button_net = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_net'+num_cam+'_ch'+channel], 'btn-default': !$scope['alarm_net'+num_cam+'_ch'+channel]};
    }
    $scope.get_class_alarm_out_button_net_nvr = function(num_cam, channel) {
      $scope['alarm_net'+num_cam+'_ch'+channel+'_nvr'] = $scope['alarm_net'+num_cam+'_ch'+channel+'_nvr'] === true ? false: true;
    }
    $scope.get_class_alarm_toggle_button_net_nvr = function(num_cam, channel){
      return {'btn-warning': $scope['alarm_net'+num_cam+'_ch'+channel+'_nvr'], 'btn-default': !$scope['alarm_net'+num_cam+'_ch'+channel+'_nvr']};
    }

    //setter for disk

    $scope.set_buzzer_disk = function(ch, val){
      $scope.data.disk[ch].buzzer = val;
    }
    $scope.set_opopup_disk = function(ch, val){
      $scope.data.disk[ch].osdpopup = val;
    }
    $scope.set_email_disk = function(ch, val){
      $scope.data.disk[ch].email = val;
    }
    $scope.set_ftp_disk = function(ch, val){
      $scope.data.disk[ch].ftp = val;
    }
    $scope.set_mobilepush_disk = function(ch, val){
      $scope.data.disk[ch].mobilepush = val;
    }
    //setter for rec
    $scope.set_buzzer_rec = function(ch, val){
      $scope.data.rec[ch].buzzer = val;
    }
    $scope.set_opopup_rec = function(ch, val){
      $scope.data.rec[ch].osdpopup = val;
    }
    $scope.set_email_rec = function(ch, val){
      $scope.data.rec[ch].email = val;
    }
    $scope.set_ftp_rec = function(ch, val){
      $scope.data.rec[ch].ftp = val;
    }
    $scope.set_mobilepush_rec = function(ch, val){
      $scope.data.rec[ch].mobilepush = val;
    }
    //setter for sys
    $scope.set_buzzer_sys = function(ch, val){
      $scope.data.sys[ch].buzzer = val;
    }
    $scope.set_opopup_sys = function(ch, val){
      $scope.data.sys[ch].osdpopup = val;
    }
    $scope.sys_osd_disable = function(ch){
      if(ch == 0 || ch == 1){
        return true;
      }else{
        return false;
      }
    }
    $scope.sys_fanfail_disable = function(param_index){
      if (infoModule.model.indexOf("IPXM") >= 0 && param_index == 2) {
        return true;
      }

      return false;
    }
    $scope.poe_model = function(ch){
      if(((infoModule.model.indexOf('ECO') != -1) && (ch == 4))
        || (infoModule.model.indexOf('IPX') != -1 && infoModule.model.indexOf('M4') != -1 && (ch==3 || ch==2))){  //IPX M4 model is not support fan fail and temperature fail event.
        return true;
      }else {
        return false;
      }
    }
    $scope.set_email_sys = function(ch, val){
      $scope.data.sys[ch].email = val;
    }
    $scope.set_ftp_sys = function(ch, val){
      $scope.data.sys[ch].ftp = val;
    }
    $scope.set_mobilepush_sys = function(ch, val){
      $scope.data.sys[ch].mobilepush = val;
    }
    //setter for net
    $scope.set_buzzer_net = function(ch, val){
      $scope.data.net[ch].buzzer = val;
    }
    $scope.set_opopup_net = function(ch, val){
      $scope.data.net[ch].osdpopup = val;
    }
    $scope.set_email_net = function(ch, val){
      $scope.data.net[ch].email = val;
    }
    $scope.net_email_disable = function(ch){
      if(ch == 3){
        return true;
      }else{
        return false;
      }
    }
    $scope.set_ftp_net = function(ch, val){
      $scope.data.net[ch].ftp = val;
    }
    $scope.net_ftp_disabled = function(ch){
      if(ch == 3){
        return true;
      }else{
        return false;
      }
    }
    $scope.set_mobilepush_net = function(ch, val){
      $scope.data.net[ch].mobilepush = val;
    }
    $scope.net_mobilepush_disabled = function(ch){
      if(ch == 3){
        return true;
      }else{
        return false;
      }
    }
    $scope.set_arout_net = function(index){
      $scope.nets[index][1] = '';
      $scope.arout_num_net[index] = '';
      for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
        if($scope['alarm_net' + index + '_ch' + j]){
          $scope.nets[index][1] += '1';
        }
        else{
          $scope.nets[index][1] += '0';
        }
      }
      for(var j = 0; j < $scope.MaxChannel; j++){
        if($scope.nets[index][1][j] == 1){
          if($scope.arout_num_net[index] != 0){
            $scope.arout_num_net[index] += ", " + (j+1).toString();
          }else {
            $scope.arout_num_net[index] += (j+1).toString();
          }
        }
      }
      for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
        if($scope['alarm_net' + index + '_ch' + j + '_nvr']){
          var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
          if($scope.arout_num_net[index] != 0){
            $scope.arout_num_net[index] += ", " + alarmChar;
          }else {
            $scope.arout_num_net[index] += alarmChar;
          }
          $scope.nets[index][1] += '1';
        } else{
          $scope.nets[index][1] += '0';
        }
      }
      if($scope.nets[index][1] == '000000000000000000000000000000000000000000000000'){
        $scope.arout_num_net[index] = 'N/A';
      }
      $scope.data.net[$scope.event_type_net[index]].arout = $scope.nets[index][1];
    }

    $scope.set_arout_sys = function(index){
      $scope.syss[index][1] = '';
      $scope.arout_num_sys[index] = '';
      for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
        if($scope['alarm_sys' + index + '_ch' + j]){
          $scope.syss[index][1] += '1';
        }
        else{
          $scope.syss[index][1] += '0';
        }
      }
      for(var j = 0; j < $scope.MaxChannel; j++){
        if($scope.syss[index][1][j] == 1){
          if($scope.arout_num_sys[index] != 0){
            $scope.arout_num_sys[index] += ", " + (j+1).toString();
          }else {
            $scope.arout_num_sys[index] += (j+1).toString();
          }
        }
      }
      for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
        if($scope['alarm_sys' + index + '_ch' + j + '_nvr']){
          var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
          if($scope.arout_num_sys[index] != 0){
            $scope.arout_num_sys[index] += ", " + alarmChar;
          }else {
            $scope.arout_num_sys[index] += alarmChar;
          }
          $scope.syss[index][1] += '1';
        } else{
          $scope.syss[index][1] += '0';
        }
      }
      if($scope.syss[index][1] == '000000000000000000000000000000000000000000000000'){
        $scope.arout_num_sys[index] = 'N/A';
      }
      $scope.data.sys[$scope.event_type_sys[index]].arout = $scope.syss[index][1];
    }

    $scope.set_arout_rec = function(index){
      $scope.recs[index][1] = '';
      $scope.arout_num_rec[index] = '';
      for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
        if($scope['alarm_rec' + index + '_ch' + j]){
          $scope.recs[index][1] += '1';
        }
        else{
          $scope.recs[index][1] += '0';
        }
      }
      for(var j = 0; j < $scope.MaxChannel; j++){
        if($scope.recs[index][1][j] == 1){
          if($scope.arout_num_rec[index] != 0){
            $scope.arout_num_rec[index] += ", " + (j+1).toString();
          }else {
            $scope.arout_num_rec[index] += (j+1).toString();
          }
        }
      }
      for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
        if($scope['alarm_rec' + index + '_ch' + j + '_nvr']){
          var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
          if($scope.arout_num_rec[index] != 0){
            $scope.arout_num_rec[index] += ", " + alarmChar;
          }else {
            $scope.arout_num_rec[index] += alarmChar;
          }
          $scope.recs[index][1] += '1';
        } else{
          $scope.recs[index][1] += '0';
        }
      }
      if($scope.recs[index][1] == '000000000000000000000000000000000000000000000000'){
        $scope.arout_num_rec[index] = 'N/A';
      }
      $scope.data.rec[$scope.event_type_rec[index]].arout = $scope.recs[index][1];
    }

    $scope.set_arout_disk = function(index){
      $scope.disks[index][1] = '';
      $scope.arout_num_disk[index] = '';
      for(var j = 0; j < $scope.MAX_LIMIT_CHANNEL; j++){
        if($scope['alarm_disk' + index + '_ch' + j]){
          $scope.disks[index][1] += '1';
        }
        else{
          $scope.disks[index][1] += '0';
        }
      }
      for(var j = 0; j < $scope.MaxChannel; j++){
        if($scope.disks[index][1][j] == 1){
          if($scope.arout_num_disk[index] != 0){
            $scope.arout_num_disk[index] += ", " + (j+1).toString();
          }else {
            $scope.arout_num_disk[index] += (j+1).toString();
          }
        }
      }
      for(var j = $scope.MAX_LIMIT_CHANNEL; j < ($scope.MAX_LIMIT_CHANNEL + 16); j++){
        if($scope['alarm_disk' + index + '_ch' + j + '_nvr']){
          var alarmChar  = $scope.getNvrAlarmOutString(j-($scope.MAX_LIMIT_CHANNEL-1));
          if($scope.arout_num_disk[index] != 0){
            $scope.arout_num_disk[index] += ", " + alarmChar;
          }else {
            $scope.arout_num_disk[index] += alarmChar;
          }
          $scope.disks[index][1] += '1';
        } else{
          $scope.disks[index][1] += '0';
        }
      }
      if($scope.disks[index][1] == '000000000000000000000000000000000000000000000000'){
        $scope.arout_num_disk[index] = 'N/A';
      }
      $scope.data.disk[$scope.event_type_disk[index]].arout = $scope.disks[index][1];
    }
    $scope.alarm_togglepopup_net_ok = function(index) {
      $scope.set_arout_net(index);
      $scope.net_pop[index].alarm_popup = $scope.net_pop[index].alarm_popup === false ? true: false;
    }

    $scope.alarm_togglepopup_net = function(index) {
      //console.log($scope.nets[index][1]);
      for(var i = 0; i < $scope.event_type_net.length; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.nets[i][1][j] == 1){
            $scope['alarm_net'+i+'_ch'+j] = true;
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          if(parseInt($scope.data.net[$scope.event_type_net[i]][$scope.action_type[1]][j]) == 1){
            $scope['alarm_net'+i+'_ch'+j+'_nvr'] = true;
          }
        }
        if(i == index){
          $scope.net_pop[i].alarm_popup = $scope.net_pop[i].alarm_popup === false ? true: false;
        }else{
          $scope.net_pop[i].alarm_popup = true;
        }
      }
    }
    $scope.alarm_togglepopup_sys_ok = function(index) {
      $scope.set_arout_sys(index);
      $scope.sys_pop[index].alarm_popup = $scope.sys_pop[index].alarm_popup === false ? true: false;
    }

    $scope.alarm_togglepopup_sys = function(index) {
      //console.log($scope.syss[index][1]);
      for(var i = 0; i < $scope.event_type_sys.length; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.syss[i][1][j] == 1){
            $scope['alarm_sys'+i+'_ch'+j] = true;
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          if(parseInt($scope.data.sys[$scope.event_type_sys[i]][$scope.action_type[1]][j]) == 1){
            $scope['alarm_sys'+i+'_ch'+j+'_nvr'] = true;
          }
        }
        if(i == index){
          $scope.sys_pop[i].alarm_popup = $scope.sys_pop[i].alarm_popup === false ? true: false;
        }else{
          $scope.sys_pop[i].alarm_popup = true;
        }
      }
    }
    $scope.alarm_togglepopup_rec_ok = function(index) {
      $scope.set_arout_rec(index);
      $scope.rec_pop[index].alarm_popup = $scope.rec_pop[index].alarm_popup === false ? true: false;
    }

    $scope.alarm_togglepopup_rec = function(index) {
      //console.log($scope.recs[index][1]);
      for(var i = 0; i < $scope.event_type_rec.length; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.recs[i][1][j] == 1){
            $scope['alarm_rec'+i+'_ch'+j] = true;
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          if(parseInt($scope.data.rec[$scope.event_type_rec[i]][$scope.action_type[1]][j]) == 1){
            $scope['alarm_rec'+i+'_ch'+j+'_nvr'] = true;
          }
        }
        if(i == index){
          $scope.rec_pop[i].alarm_popup = $scope.rec_pop[i].alarm_popup === false ? true: false;
        }else{
          $scope.rec_pop[i].alarm_popup = true;
        }
      }
    }

    $scope.alarm_togglepopup_disk_ok = function(index) {
      $scope.set_arout_disk(index);
      $scope.disk_pop[index].alarm_popup = $scope.disk_pop[index].alarm_popup === false ? true: false;
    }

    $scope.alarm_togglepopup_disk = function(index) {
      //console.log(index);
      for(var i = 0; i < $scope.event_type_disk.length; i++){
        for(var j = 0; j < $scope.MaxChannel; j++){
          if($scope.disks[i][1][j] == 1){
            $scope['alarm_disk'+i+'_ch'+j] = true;
          }
        }
        for(var j = $scope.MAX_LIMIT_CHANNEL; j < (infoModule.getDeviceSensor().ALARM_DVR + $scope.MAX_LIMIT_CHANNEL); j++){
          if(parseInt($scope.data.disk[$scope.event_type_disk[i]][$scope.action_type[1]][j]) == 1){
            $scope['alarm_disk'+i+'_ch'+j+'_nvr'] = true;
          }
        }
        if(i == index){
          $scope.disk_pop[i].alarm_popup = $scope.disk_pop[i].alarm_popup === false ? true: false;
        }else{
          $scope.disk_pop[i].alarm_popup = true;
        }
      }
    }

    $scope.alarm_visibleMultiPopup_disk = function(index){
      if($scope.disk_pop[index].alarm_popup){
        var ret = true;
        return ret;
      }
      else
        return false;
    }
    $scope.alarm_visibleMultiPopup_rec = function(index){
      if($scope.rec_pop[index].alarm_popup){
        var ret = true;
        return ret;
      }
      else
        return false;
    }
    $scope.alarm_visibleMultiPopup_sys = function(index){
      if($scope.sys_pop[index].alarm_popup){
        var ret = true;
        return ret;
      }
      else
        return false;
    }
    $scope.alarm_visibleMultiPopup_net = function(index){
      if($scope.net_pop[index].alarm_popup){
        var ret = true;
        return ret;
      }
      else
        return false;
    }
  });
