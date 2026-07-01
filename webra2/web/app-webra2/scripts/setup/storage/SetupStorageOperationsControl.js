'use strict';

angular.module('webra.setup.storage.operations', [
    'webra.module.cookie',
    'webra.module.scm',
    'webra.login'
  ])
  .controller('SetupStorageDiskOperationCtrl', function ($scope, $route, $modal, $log, cookieModule, scmModule, loginModule, noticeModal) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });


    $scope.initController = function(data) {
      //console.log("init View Controller - Storage Disk Operations");
      $scope.userid = cookieModule.getCookie("userid");

      $scope.flag_format_progress = false;
      $scope.flag_password_invalid = false;
      $scope.flag_system_not_ready = false;
      $scope.dialog_format_opened = false;
      $scope.converted_rtime_limit = 0;

      $scope.val_user_passwd = ""; //password

      $scope.convert_rtime_to_display();

      scmModule.regist("INFY_FORMAT_RATE", function(){
        if(!$scope.dialog_format_opened) { //if format dialog is not opened.
          $scope.flag_format_progress = true;
          $scope.modal_open('disk_format');
        }
      });
      scmModule.regist("INFY_FORMAT_API_BEGIN", function(data){
        //console.log("INFY_FORMAT_API_BEGIN");

      });
      scmModule.regist("INFY_FORMAT_CMPL", function(data){
        $scope.value_progress = 100;

        setTimeout(function(){
          location.reload();
        }, 10000);
      });

      $scope.pageInit($scope.data);
    };

    $scope.value_progress = 0;

    var _get_real_value_of_rtime_type = function() {
      var real_value_of_rtime_type = 0;

      $scope.data.rtime_type==1 ? real_value_of_rtime_type=3600
      : $scope.data.rtime_type==2 ? real_value_of_rtime_type=86400
      : $scope.data.rtime_type==3 ? real_value_of_rtime_type=604800
      : real_value_of_rtime_type=0;

      return real_value_of_rtime_type;
    }

    // var _validate_timelimit = function () {
    //   var result = true;
    //   var timelimit_value = 0;
    //   var timelimit_type = 0;
    //   var calculated_value = 0;

    //   if($scope == null || $scope.data == null) {
    //     return false;
    //   }

    //   timelimit_type = _get_real_value_of_rtime_type();
    //   $scope.converted_rtime_limit === 0 ? timelimit_value = 1
    //   : timelimit_value = $scope.converted_rtime_limit;
      
    //   calculated_value = timelimit_value * timelimit_type;
      
    //   $scope.data.rtime_limit==0 ? $scope.data.rtime_limit=1 : {};

      
    //   calculated_value>7776000 ? noticeModal.show("WARNING", "Recording time limit must be less than three months.", "sm")
    //   : (calculated_value<=0&&$scope.data.rtime_type>0) ? noticeModal.show("WARNING", "Recording time limit must be large than 0.")
    //   : {/*Do nothing when calculated value is larger than 0 and less than 7776000.*/};
      
    //   if (calculated_value > 7776000 || (calculated_value<=0&&$scope.data.rtime_type>0)) {
    //     result = false;
        
    //     if ($scope.orig_data != null
    //       && $scope.orig_data != undefined
    //       && (($scope.orig_data.rtime_type * $scope.orig_data.rtime_limit) <= 7776000)) {
    //         // revert to original data if original data is correct.
    //         $scope.data.rtime_type = $scope.orig_data.rtime_type;
    //         $scope.data.rtime_limit = $scope.orig_data.rtime_limit;
    //         $scope.convert_rtime_to_display();
    //     } else {
    //       // revert to default data if original data is not correct.
    //       $scope.data.rtime_type = 0
    //       //$scope.data.rtime_limit = calculated_value;
    //       $scope.converted_rtime_limit = 1;
    //       $scope.convert_rtime_to_display();
    //     }
    //   } else {
    //       $scope.data.rtime_limit = calculated_value;
    //       // console.log($scope.data.rtime_limit + ' <- limit/type -> ' + $scope.data.rtime_type);
    //   }

    //   return result;
    // }
    
    var _return_bool_with_notice_modal = function(param_title, param_content, param_size, param_return) {
      noticeModal.show(param_title, param_content, param_size);
      return param_return;
    }
    
    var _validate_timelimit = function(){
      var result = false;
      var timelimit_value = 0;
      var timelimit_type = 0;
      var calculated_value = 0;

      if($scope == null || $scope.data == null) {
        return result;
      }

      timelimit_type = _get_real_value_of_rtime_type();
      $scope.converted_rtime_limit === 0 ? timelimit_value = 1
      : timelimit_value = $scope.converted_rtime_limit;
      
      calculated_value = timelimit_value * timelimit_type;
      
      calculated_value>7776000 ? result=_return_bool_with_notice_modal("WARNING", "Recording time limit must be less than three months.", "sm", false)
      : (calculated_value<=0&&$scope.data.rtime_type>0) ? result=_return_bool_with_notice_modal("WARNING", "Recording time limit must be large than 0.", false)
      : result=true;

      return result;
    }

    var _revert_timelimt_data = function() {
      $scope.data.rtime_type = $scope.orig_data.rtime_type;
      $scope.data.rtime_limit = $scope.orig_data.rtime_limit;
      $scope.convert_rtime_to_display();
    }

    $scope.convert_rtime_to_display = function() {
      var real_value_of_rtime_type = 0;

      real_value_of_rtime_type = _get_real_value_of_rtime_type();

      $scope.data.rtime_limit===0 || real_value_of_rtime_type===0 ? $scope.converted_rtime_limit = 0
      : $scope.converted_rtime_limit = $scope.data.rtime_limit/real_value_of_rtime_type;

      // _validate_timelimit();
    }

    $scope.convert_display_to_rtime = function() {
      if ($scope.converted_rtime_limit == undefined || $scope.converted_rtime_limit == null) {return;}

      var real_value_of_rtime_type = 0;

      real_value_of_rtime_type = _get_real_value_of_rtime_type();

      if($scope.converted_rtime_limit <= 0) {
        _revert_timelimt_data();
        return _return_bool_with_notice_modal("WARNING", "Recording time limit must be large than 0.", false);
      }

      real_value_of_rtime_type === 0 ? $scope.data.rtime_limit = 1
      : $scope.data.rtime_limit = $scope.converted_rtime_limit*real_value_of_rtime_type;

      _validate_timelimit() ? {}
      : _revert_timelimt_data();
    }

    $scope.rtime_type_changer = function(){
      if($scope.data.rtime_type == 0) {
        $scope.converted_rtime_limit = 0;
      }
      else {
        $scope.converted_rtime_limit = 1;
      }

      _get_real_value_of_rtime_type() == 0 ? {}
      : $scope.data.rtime_limit=$scope.converted_rtime_limit*_get_real_value_of_rtime_type();

      _validate_timelimit() ? {}
      : _revert_timelimt_data();

      console.log($scope.data.rtime_limit+ ' '+$scope.data.rtime_type)
    }

    $scope.pageReload = function(){
      $route.reload();
    }

    var callbackScmMsgBegin = function(param) {
      //console.log(param);
    }

    $scope.validateRecordingTimeLimit = function(){
      if(($scope.data.rtime_limit * $scope.data.rtime_type) > 10368000 /*3 Months(second)*/) {
        $scope.data.rtime_type = parseInt(10368000 / $scope.data.rtime_limit);
        $scope.modal_open('alert_limit_less');
      }
    }

    /*var callbackScmMsgRate = function(param) {
      $scope.value_progress = param.result;
      //console.log("callbackScmMsgRate "+param.result);
    }*/

    $scope.callbackScmMsgCmpl = function(param) {
      $scope.dialog_format_opened = false;
    }

    var init_modal = function(url, ctrl, size) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        controller: ctrl,
        scope: $scope,
        size : size,
        backdrop : 'static',
        keyboard : true
      });

      return modalInstance;
    };

    $scope.modal_open = function (name) {
      var modalInstance;
      switch(name) {
        case 'disk_format':
          $scope.dialog_format_opened = true;
          modalInstance = init_modal('views/modal/disk_format.html', 'diskformatCtrl', 'sm');
          break;
        case 'disk_erase':
          modalInstance = init_modal('views/modal/disk_erase.html', 'diskeraseCtrl', 'lg');
          break;
        default :
          return;
          break;
      }

      // $scope.$on('$locationChangeStart', function(event) {
      //   modalInstance.close();
      // });

      modalInstance.result.then(function (selectedItem) {
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };
  })

  .controller('progressCtrl', function ($scope) {
    var type = 'success';
  })

  .controller('diskformatCtrl', function ($scope, $modalInstance, $http, loginModule, infoModule, noticeModal) {

    var callbackScmMsgRate = function(param) {
      $scope.value_progress = param.result;
      if(!$scope.flag_format_progress) {
        $scope.flag_format_progress = true;
      }
    }

    scmModule.regist("INFY_FORMAT_RATE", callbackScmMsgRate);
    scmModule.regist("INFY_FORMAT_CMPL", function(data){
      $scope.value_progress = 100;
      setTimeout(function(){
        $scope.close();
        $scope.pageReload();
      }, 10000);
    });

    $scope.format = function(password) {
      var newCgiUrl = "cgi-bin/webra.fcgi?";
      var timestamp = new Date().getTime();
      var userid = loginModule.getID();

      var param = {
        "format":
        {
          "user_id": userid,
          "passwd": password
        }
      }

      if(infoModule.getStatus() === 1) {
        $http.post(newCgiUrl + "storage/oper/format"+"?"+timestamp, param)
          .success(function(result) {

            if((result != null) && (result.status == 200)) //if password is correct.
            {
              //start format
              $scope.flag_format_progress = true;
            }
            else
            {
              if((result.log[0] != null) && (result.log[0].indexOf("Not Ready!") >= 0)) {
                alert($scope.Lang["NVR File System Not Ready! Waiting..."] | translate);
              }
            }
          })
          .error(function(result){
            if(result != null && result.status == 500)
            {
              if((result.log[0] != null) && (result.log[0].indexOf("Not Ready!") >= 0)) {
                $scope.flag_system_not_ready = true;
                setTimeout(function(){$scope.flag_system_not_ready = false;}, 2000);
              }
              else {
                $scope.flag_password_invalid = true;
                setTimeout(function(){$scope.flag_password_invalid = false;}, 2000);
              }
            }
        });
      } else if(infoModule.getStatus() === 5 || infoModule.getStatus() === 3 || infoModule.getStatus() === 4){
        noticeModal.show("FAIL", "DVR is not live mode.");
      } else {
        noticeModal.show("FAIL", "NVR setup is being configured by local administrator.!");
      }
    }

    $scope.close = function() {
      $scope.dialog_format_opened = false;
      $modalInstance.dismiss('close');
    }
  })

  /*Alert dialog controller*/
  .controller('alertLimitLessCtrl', function ($scope, $modalInstance) {
    $scope.close = function() {
      $modalInstance.dismiss('close');
    }
  });
