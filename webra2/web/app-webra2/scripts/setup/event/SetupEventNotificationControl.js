'use strict';

angular.module('webra.setup.event.notification', [
  'webra.module.callAfterRendering'
  ])
  .controller('SetupEventNotificationCtrl', function ($scope, $modal, validateModule, noticeModal, infoModule, $log, callAfterRendering) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.wday = [];
    $scope.hour_options = [];
    $scope.min_options = [];
    $scope.arm_disarm_port = [];

    //show/hide flag define.
    $scope.is_show_arm_disarm_feature = false;
    $scope.all_checked = [0, 0, 0, 0, 0, 0, 0];

    var generateTimeOption = function(param_limit)
    {
      var option = [];

      if(isNaN(param_limit))
      {
        param_limit = 0;
      }

      var label = "";

      for(var i=0; i<param_limit; i++)
      {
        //option[sprintf("%02d", i)] = parseInt(i);
        option.push({"label": sprintf("%02d", i), "val": parseInt(i)});
      }

      return option;
    }

    $scope.initController = function(data) {
      //console.log(data);
      //console.log("init View Controller - Event Notification");
      $scope.sequrinet = infoModule.enable_sequrinet;
      $scope.weblink;
      $scope.email_snapshot;
      $scope.ftp_snapshot;

      $scope.hour_options = generateTimeOption(24);
      $scope.min_options = generateTimeOption(60);

      data.event.email.jpeg==1 ? $scope.email_snapshot=true : $scope.email_snapshot=false;
      data.event.ftp.jpeg==1 ? $scope.ftp_snapshot=true : $scope.ftp_snapshot=false;
      data.event.ftp.weblink == 1 ? $scope.weblink=true : $scope.weblink=false;

      //init wday
      for(var index_sched=0; index_sched<10; index_sched++) {
        ($scope.wday[index_sched]==undefined || $scope.wday[index_sched]==null) ? $scope.wday[index_sched] = [] : {};
        for(var index_days=0; index_days<7; index_days++) {
          $scope.wday[index_sched][index_days] = 0;
        }
      }

      setTimeout(function(){
        //update wday
        for(var index_sched=0; index_sched<10; index_sched++) {
          ($scope.wday[index_sched]==undefined || $scope.wday[index_sched]==null) ? $scope.wday[index_sched] = [] : {};
          for(var index_days=0; index_days<7; index_days++) {
            $scope.wday[index_sched][index_days] = (($scope.data.email.sched[index_sched].wday & (1<<index_days)) >> index_days);
          }
        }

      }, 300)

      //init ARM/DISARM PORT
      var deviceSensor = infoModule.getDeviceSensor();
      var count_alarm_in = 0;

      deviceSensor!=undefined ? count_alarm_in=deviceSensor.SENSOR_DVR : {};

      $scope.arm_disarm_port.length=0;
      for(var i=0; i<count_alarm_in; i++) {
        $scope.arm_disarm_port.push({"label": sprintf("AI %d", (i+1)), "val": parseInt(i)});
      }

      //init show/hide flag
      infoModule.vendor.indexOf("VIDECON")>= 0 || infoModule.vendor.indexOf("CBC")>= 0 ? $scope.is_show_arm_disarm_feature=true : $scope.is_show_arm_disarm_feature=false;

      $scope.valid_dir($scope.data.event.ftp.dir_mode);
      $scope.valid_fname($scope.data.event.ftp.fname_mode);

      $scope.pageInit($scope.data);
    };

    $scope.changeArmDisarmSwitch = function(){
      if($scope.data.event.al_switch == 1) {
        noticeModal.show("WARNING", "When Alarm Monitoring is set to DISARM, any motion event and alarm input event e-mail notifications will not be sent.\nThis disarm function operates outside of other alarm schedule settings and event e-mail notifications\nwill not be sent by the system until the switch is set back to ARM.");
      }
    }

    $scope.changeEmailScheduleAllDays = function(param_sched_index) {
      //console.log(sprintf("all day change started. [index:%d] [all_checked[%d]]", param_sched_index, $scope.all_checked[param_sched_index]));
      for(var i=0; i<7; i++) {
        if($scope.all_checked[param_sched_index] == $scope.wday[param_sched_index][i]) {continue;}

        if($scope.all_checked[param_sched_index] == 0) {
          $scope.wday[param_sched_index][i] = 0;
        } else {
          $scope.wday[param_sched_index][i] = 1;
        };

        if($scope.wday[param_sched_index][i] == 1) {
          $scope.data.email.sched[param_sched_index].wday |= (1<<i);
        } else {
          $scope.data.email.sched[param_sched_index].wday &= ~(1<<i);
        }

      }
    }

    $scope.changeEmailScheduleSingleDay = function(param_sched_index, param_day_index){
      //param_sched_index: 0~10
      //param_day_index: 0~6(0: SUN/6: SAT)

      if($scope.wday[param_sched_index][param_day_index] == 1) {
        $scope.data.email.sched[param_sched_index].wday |= (1<<param_day_index);
      } else {
        $scope.data.email.sched[param_sched_index].wday &= ~(1<<param_day_index);

        $scope.all_checked[param_sched_index] = 0;
      }

      //console.log(sprintf("single day change started. [index:%d] [all_checked[%d]]", param_sched_index, $scope.all_checked[param_sched_index]));
    }

    $scope.check_all_days_unchecked = function(param_sched_index) {
      var flag_is_all_unchecked = true;
      if($scope.wday[param_sched_index] == undefined) {
        return false;
      }

      for(var i=0; i<7; i++) {
        if ($scope.wday[param_sched_index][i] != 0) {
          flag_is_all_unchecked = false;
        }
      }

      return flag_is_all_unchecked;
    }

    $scope.valid_dir = function(val){
      if(val === 2 || val === 3){
        $scope.directory = true;
      }else {
        $scope.directory = false;
      }
    }

    $scope.valid_fname = function(val){
      if(val === 2 || val === 3){
        $scope.filename = true;
      }else {
        $scope.filename = false;
      }
    }

    $scope.set_snapshot = function(type, val){
      //console.log(type);
      //console.log(val);
      if(type === 'ftp'){
        $scope.data.event.ftp.jpeg = val;
      }else if(type === 'email'){
        $scope.data.event.email.jpeg = val;
      }
    }

    $scope.setWebLink = function(val){
      //console.log(val);
      if(val){
        $scope.data.event.ftp.weblink = 1;
      }else {
        $scope.data.event.ftp.weblink =0;
      }
    }
    $scope.mobilepush = [
      {val: 0, push: 'IMMEDIATELY'},
      {val: 1, push: '1 MIN'},
      {val: 5, push: '5 MIN'},
      {val: 10, push: '10 MIN'},
      {val: 15, push: '15 MIN'},
      {val: 30, push: '30 MIN'},
      {val: 60, push: '60 MIN'}
    ];

    $scope.durations = [
      {val: 5, duration: '5 SEC'},
      {val: 10, duration: '10 SEC'},
      {val: 15, duration: '15 SEC'},
      {val: 20, duration: '20 SEC'},
      {val: 30, duration: '30 SEC'},
      {val: 40, duration: '40 SEC'},
      {val: 60, duration: '60 SEC'},
      {val: 120, duration: '120 SEC'},
      {val: 180, duration: '180 SEC'},
      {val: 300, duration: '300 SEC'},
      {val: 9999, duration: 'UNTIL KEY'}
    ];
    $scope.email = [
      {val: 0, freq: 'IMMEDIATELY'},
      {val: 1, freq: '1 MIN'},
      {val: 5, freq: '5 MIN'},
      {val: 10, freq: '10 MIN'},
      {val: 15, freq: '15 MIN'},
      {val: 30, freq: '30 MIN'},
      {val: 60, freq: '60 MIN'}
    ];

    var init_modal = function(url, ctrl, size) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        scope: $scope,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        resolve: {
          items: function () {
            return $scope.items;
          }
        }
      });
      return modalInstance;
    };

    $scope.modal_open = function (name) {
      var modalInstance;
      switch(name){
        case 'add_email':
          modalInstance = init_modal('views/modal/add_email.html', 'AddEmailCtrl', 'sm');
        break;
        case 'edit_ftp':
          modalInstance = init_modal('views/modal/edit_ftp.html', 'EditFtpCtrl', 'md');
          break;
        default :
        return;
        break;
      }

      modalInstance.result.then(function (result) {
        // $scope.selected = selectedItem;
        //console.log($scope.data);
        //console.log(result);
        if(name=='add_email') {
        } else {
          $scope.data.event.ftp.host = result.event.ftp.host;
          $scope.data.event.ftp.port = result.event.ftp.port;
          $scope.data.event.ftp.username = result.event.ftp.username;
          $scope.data.event.ftp.passwd = result.event.ftp.passwd;
        }

        //console.log($scope.data);
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    }
  })
.controller('AddEmailCtrl', function ($scope, $modalInstance, validateModule, callAfterRendering) {
  $scope.emaillist = new Array($scope.data.event.ACNT);
  $scope.alert = {
    type: 'danger',
    msg: 'message',
    show: false
  };
  for(var i = 0; i < $scope.data.event.ACNT; i++){
    $scope.emaillist[i] = {
      'num' : i,
      'address' : $scope.data.event['A'+i].address
    };
  }
  $scope.validate = function(value){
    //console.log(validateModule.email_validate(value));
    if(!validateModule.email_validate(value)){
      $scope.alert.msg = 'Please check the E-mail.';
      $scope.alert.show = true;
      return false;
    }else if($scope.emaillist.length == 8){
      $scope.alert.msg = 'It\'s unable to add the email because the list is full.';
      $scope.alert.show = true;
      return false;
    }else {
      $scope.alert.show = false;
      return true;
    }
  }

  $scope.add = function(value){
    if($scope.validate(value)){
      for(var i = 0; i < $scope.emaillist.length; i++){
        if($scope.emaillist[i].address == value){
          $scope.alert.msg = 'The same email address already exists.';
          $scope.alert.show = true;
          return;
        }
      }
      $scope.emaillist.push({
        'num' : $scope.emaillist.length+1,
        'address' : value
      })
    }else {
      return;
    }
  };
  $scope.delete_item = function(index){
    callAfterRendering.apply($scope, function(){
      $scope.emaillist.splice(index, 1);
      $scope.data.event['A'+index].address = "";
      $scope.data.ACNT--;
    })
  };

  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    $scope.data.event.ACNT = $scope.emaillist.length;
    for(var i = 0; i < 8; i++){
      if($scope.emaillist[i] != undefined) {
        $scope.data.event['A'+i].address = $scope.emaillist[i].address;
      } else {
        $scope.data.event['A'+i].address = "";
      }
    }
    $modalInstance.dismiss('close');
  };
})

.controller('EditFtpCtrl', function ($scope, $modalInstance, $routeParams, $log, $http, waitModal, noticeModal, scmModule, languageModule) {
    // $scope.data = {};
    // $scope.originalData = {};

    $scope.alert = {
      type: 'danger',
      msg: 'message',
      show: false
    };

    $scope.connectionTestResultInstance = null;

    $scope.init = function() {
      //$scope.get();
      scmModule.unregist('IRET_SCM_TST_FTP');
      scmModule.regist('IRET_SCM_TST_FTP', $scope.connectionTestResult);
    };

    $scope.get = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;

      waitModal.show();
      $http.get("cgi-bin/webra.fcgi?event/noti" + "?" + timestamp + rand)
        .success(function(data) {
          $scope.data = angular.copy(data.data);
          $scope.originalData = angular.copy(data.data);
          waitModal.hide();
        })
        .error(function(data) {
          waitModal.hide();
        });
    };

    $scope.check_ftp_port = function() {

      if($scope.data.event.ftp.port < 1 
      || $scope.data.event.ftp.port > 65535) 
      {
        $scope.alert.msg = sprintf(languageModule.getString("The setting range is exceeded. (%d ~ %d)"), 1, 65535);
        $scope.alert.show = true;
        return false;
      } else {
        $scope.alert.show = false;
        return true;
      }
    };

    $scope.set = function() {
      // waitModal.show();
      // $http.post("cgi-bin/webra.fcgi?event/noti" + "?" + timestamp + rand, $scope.data)
      //   .success(function(data) {
      //     $scope.originalData = $scope.data;
      //     waitModal.hide();
      //     noticeModal.show("NOTICE", "SUCCESS");
      //   })
      //   .error(function(data) {
      //     waitModal.hide();
      //   });
    };

    $scope.connectionTest = function() {
      //console.log('conn test');
      if($scope.check_ftp_port()) 
      {
        waitModal.show();
        $http.post("cgi-bin/webra.fcgi?network/ftp/connection_test", {
            connection_test: {
              host: $scope.data.event.ftp.host,
              port: $scope.data.event.ftp.port,
              username: $scope.data.event.ftp.username,
              passwd: $scope.data.event.ftp.passwd
            }
          })
          .success(function(data) {
          })
          .error(function(data) {
            waitModal.hide();
          });
      }
    };

    $scope.connectionTestResult = function(_data) {
      //console.log('IRET_SCM_TST_FTP');
      //console.log(_data);
      // notify.c 에 추가하고 작업 진행해야함.
      // setting default value.
      var test_result="SUCCESS";
      var test_result_message="All of configurations are well set.\nIt's possible to upload to the server.";

      // This code is prevent to duplicated dialog about ftp test result.
      if($scope.connectionTestResultInstance != null) {return null;}

      waitModal.hide();

      //deciding dialog title. (basically ERROR if msg is not "success".)
      _data.data.msg=="FTP_SUCCESS" ? test_result="SUCCESS" : test_result="ERROR";

      //deciding dialog message. (default message is success.)
      _data.data.msg=="FTP_CODE_CONN" ? test_result_message="It has been failed for testing of connection\nto the FTP server."
        : _data.data.msg=="FTP_CODE_AUTH" ? test_result_message="It has been failed for testing of the authentication."
        : _data.data.msg=="BRN_CODE_FAIL_WRITING" || _data.data.msg=="FTP_CODE_FAIL" ? test_result_message="It has been failed for testing of reading and writing."
        //default message is success.
        : test_result_message="All of configurations are well set.\nIt's possible to upload to the server.";

      $scope.connectionTestResultInstance = noticeModal.show(test_result,
                                                             test_result_message,
                                                             "sm",
                                                             function(){ //callback_ok
                                                               $scope.connectionTestResultInstance = null;
                                                             },
                                                             function(){ //callback_close
                                                               $scope.connectionTestResultInstance = null;
                                                             });

      return true;
    };


    $scope.reset = function() {
      $scope.data = angular.copy($scope.originalData);
      $modalInstance.dismiss('ok');
    };

    $scope.submit = function() {
      if (angular.equals($scope.originalData, $scope.data) == false) {
        $scope.set();
      } else {
        //console.log('no change');
      }
      //$scope.set();
      //console.log("ok");
      if(!$scope.check_ftp_port()) {
        return;
      } else {
        $modalInstance.close($scope.data);
      }
    };

    $scope.init();
  });
