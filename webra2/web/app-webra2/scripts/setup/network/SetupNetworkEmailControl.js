'use strict';

angular.module('webra.setup.network.email',[
    'webra.modal.notice'
  ])
  .controller('SetupNetworkEmailCtrl', function ($scope, $http, $modal, $log, noticeModal) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.server_valid = function() {
      var ValidIpAddressRegex = /^(([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])\.){3}([0-9]|[1-9][0-9]|1[0-9]{2}|2[0-4][0-9]|25[0-5])$/;
      var ValidDomainRegex =  /^(?!:\/\/)([a-zA-Z0-9-_]+\.)*[a-zA-Z0-9][a-zA-Z0-9-_]+\.[a-zA-Z]{2,11}?$/;

      if ($scope.data.smtpsvr == undefined) {
        $scope.$emit('setup:validate', true, "Please enter domain or IP address.");
        return false;
      }else if($scope.data.smtpsvr == ""){
        $scope.$emit('setup:validate', false, "");
        return true
      }else if(ValidIpAddressRegex.test($scope.data.smtpsvr) || ValidDomainRegex.test($scope.data.smtpsvr)){
        $scope.$emit('setup:validate', false, "");
        return true;
      }

      $scope.$emit('setup:validate', true, "Please enter domain or IP address.");
      return false;
    };

    $scope.pwd_check = function() {
      var pattern = /^[a-zA-Z0-9\-\#\+\\\|\:\"\'\,\/\?\ \>\<\~\`\!\@\$\%\^\&\*\(\)\_\{\}\[\]\;\.\=]+$/;
      if($scope.data.emailpwd == "") {
        $scope.$emit('setup:validate', false, "");
        return true
      }else if(!pattern.test($scope.data.emailpwd)) {
        $scope.$emit('setup:validate', true, "Please input valid password.");
        return false;
      }

      $scope.$emit('setup:validate', false, "");
      return true;
    }

    $scope.initController = function(data) {
      //console.log("init View Controller - Netwrok E-Mail");
      $scope.originalData = angular.copy($scope.data);
      $scope.validation = false;

      // if($scope.data.smtpport == undefined) return;
      // $scope.data.from = "TEST EMAIL";
      // $scope.testing_email = false;

      // scmModule.regist("INFY_MAIL_TEST_RESULT", function(callbackMsg){
      //   if($scope.testing_email == false)
      //   {
      //     //callback do not anyting if ddns testing isn't working.
      //     return;
      //   }

      //   if(callbackMsg.result == 0)
      //     noticeModal.show("NOTIFICATION", "E-mail sending test was succeed.");
      //   else
      //     noticeModal.show("NOTIFICATION", "E-mail sending test was failed.");

      //   $scope.testing_email = false;
      // });

      $scope.pageInit($scope.data);
    };

    $scope.checkNow = function(param_index) {
      var newCgiUrl = "cgi-bin/webra.fcgi?";
      var timestamp = new Date().getTime();

      if((param_index == 0 && ($scope.data.smtpsvr === "" || $scope.data.emailid === "" || $scope.data.emailpwd === "" || $scope.data.testmail ===""))
          || param_index == 1 && ($scope.data["2nd_smtpsvr"] === "" || $scope.data["2nd_emailid"] === "" || $scope.data["2nd_emailpwd"] === "" || $scope.data["2nd_testmail"] ==="")){
        $scope.$emit('setup:validate', true, "Please fill in the blanks.");
        setTimeout(function(){
          $scope.$emit('setup:validate', false, "");
        }, 3000);
        return;
      }else{
        $scope.$emit('setup:validate', false, "");
      }

      var param = {};
      //param.email = $scope.data;
      switch(param_index) {
        case 0:
        default:
          param.email = {
            "smtpsvr" : $scope.data["smtpsvr"],
            "emailid" : $scope.data["emailid"],
            "emailpwd" : $scope.data["emailpwd"],
            "smtpport" : $scope.data["smtpport"],
            "ssl" : $scope.data["ssl"],
            "from" : $scope.data["from"],
            "testmail" : $scope.data["testmail"]
          }
        break;
        case 1:
          param.email = {
            "smtpsvr" : $scope.data["2nd_smtpsvr"],
            "emailid" : $scope.data["2nd_emailid"],
            "emailpwd" : $scope.data["2nd_emailpwd"],
            "smtpport" : $scope.data["2nd_smtpport"],
            "ssl" : $scope.data["2nd_ssl"],
            "from" : $scope.data["2nd_from"],
            "testmail" : $scope.data["2nd_testmail"]
          }
        break;
      }

      $http
        .put(newCgiUrl + "network/email"+"?"+timestamp, param)
        .then(function(data) {

          if(data.data.data.email.success == 1){
            $scope.testing_email = false;
            // noticeModal.show("NOTIFICATION", "E-mail was sent successfully.");
            $scope.modal_open();
            //console.log("run function!");
            $scope.testing_email = true;
          } else {
            noticeModal.show("NOTIFICATION", "ERROR");
          }
        });
    }

    var init_modal = function(url, ctrl, size) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        scope: $scope,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true
      })

      return modalInstance;
    };

    $scope.modal_open = function () {
      var modalInstance = init_modal('views/modal/email_smtp.html', 'smtpCtrl', 'sm');

      modalInstance.result.then(function (selectedItem) {
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };

  })

.controller('smtpCtrl', function ($rootScope, $scope, $modalInstance, languageModule, noticeModal) {
  $scope.wait = true;
  $scope.msg = languageModule.getString("Please wait...");

  if($scope.data.smtpport == undefined) return;
  $scope.data.from = "TEST EMAIL";

  $scope.$on('email_test_is_complete', function(event, data){
    (data.result == 0) ? noticeModal.show("NOTIFICATION", "E-mail sending test was succeed.")
                        : noticeModal.show("NOTIFICATION", "E-mail sending test was failed.");

    $scope.testing_email = true;
    $scope.wait = false;
    $scope.ok();
  });

  scmModule.regist("INFY_MAIL_TEST_RESULT", function(callbackMsg){
    scmModule.unregist("INFY_MAIL_TEST_RESULT");
    $rootScope.$broadcast('email_test_is_complete', callbackMsg);
  });

  $scope.ok = function () {
    $modalInstance.close();
  };

});
