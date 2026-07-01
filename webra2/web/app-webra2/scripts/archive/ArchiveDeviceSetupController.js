'use strict';

angular.module('webra.archive.deviceSetup', [
    'webra.module.scm',
    "webra.modal.wait",
    "webra.modal.notice",
    "webra.module.validate",
    'webra.module.doublelogin',
    'webra.module.http'
  ])
  .controller('ArchiveDeviceSetupCtrl',
    function ($scope, $rootScope, $routeParams, $log, $http, waitModal, noticeModal, scmModule, validateModule, httpModule, doubleLoginModule, languageModule) {
      $scope.data = {};
      $scope.originalData = {};

      $scope.alert = {
        type: 'danger',
        msg: 'message',
        show: false
      };

      $scope.modalInstance = null;

      $rootScope.$on('notice:dismiss', function (data) {
        $scope.modalInstance = null;
      });

      $scope.init = function() {
        doubleLoginModule.startCheck();
        $scope.get();
        scmModule.regist('IRET_SCM_TST_FTP', $scope.connectionTestResult);
      };

      $scope.$on('$locationChangeStart', function() {
        scmModule.unregist('IRET_SCM_TST_FTP', $scope.connectionTestResult);
      });

      $scope.get = function() {
        waitModal.show();
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var cgi_url = "/cgi-bin/webra.fcgi?record/archive/device_setup";

        var successData = function(data) {
          $scope.data = angular.copy(data.data.data);
          $scope.originalData = angular.copy(data.data.data);
          waitModal.hide();
        }
        
        var errorData = function(data) {
          waitModal.hide();
        }

        httpModule.get(cgi_url + "?" + timestamp + rand )
          .then(successData, errorData);
      };

      $scope.check_ftp_port = function() {
  
        if($scope.data.device_setup.port < 1 
        || $scope.data.device_setup.port > 65535) 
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
        if ($scope.directoryError == true || $scope.check_ftp_port() == false) {
          return;
        }
        waitModal.show();

        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var cgi_url = "record/archive/device_setup";

        var successData = function(data) {
          $scope.originalData = angular.copy($scope.data);
          waitModal.hide();
          noticeModal.show("NOTICE", "SUCCESS");
        }
        
        var errorData = function(data) {
          waitModal.hide();
        }

        httpModule.post(cgi_url + "?" + timestamp + rand , $scope.data)
          .then(successData, errorData);
      };

      $scope.connectionTest = function() {
        if($scope.check_ftp_port()) {
          $scope.modalInstance = true;
          waitModal.show();
  
          var timestamp = new Date().getTime() + new Date().getMilliseconds();
          var rand = Math.floor(Math.random() * 10000) + 1;
          var cgi_url = "network/ftp/connection_test";
  
          var successData = function(data) {
  
          }
          
          var errorData = function(data) {
            waitModal.hide();
          }
  
          var post_data = {
              connection_test: {
                host: $scope.data.device_setup.host,
                port: $scope.data.device_setup.port,
                username: $scope.data.device_setup.username,
                passwd: $scope.data.device_setup.passwd
              }
            };
            
          httpModule.post( cgi_url + "?" + timestamp + rand , post_data)
            .then(successData, errorData);
        }
      };

      $scope.connectionTestResult = function(_data) {
        waitModal.hide();
        switch(_data.data.msg) {
          case "FTP_CODE_CONN":
            if($scope.modalInstance == null || $scope.modalInstance == true) {
              $scope.modalInstance = noticeModal.show("ERROR", "It has been failed for testing of connection\nto the FTP server.");
            }
            break;
          case "FTP_CODE_AUTH":
            if($scope.modalInstance == null || $scope.modalInstance == true) {
              $scope.modalInstance = noticeModal.show("ERROR", "It has been failed for testing of the authentication.");
            }
            break;

          case "BRN_CODE_FAIL_WRITING":
          case "FTP_CODE_FAIL":
            if($scope.modalInstance == null || $scope.modalInstance == true) {
              $scope.modalInstance = noticeModal.show("ERROR", "It has been failed for testing of reading and writing.");
            }
            break;

          case "FTP_SUCCESS":
            if($scope.modalInstance == null || $scope.modalInstance == true) {
              $scope.modalInstance = noticeModal.show("SUCCESS", "All of configurations are well set.\nIt's possible to upload to the server.");
            }
            break;
        }
      };

      $scope.reset = function() {
        $scope.data = angular.copy($scope.originalData);
      };

      $scope.submit = function() {
        if (angular.equals($scope.originalData, $scope.data) == false) {
          $scope.set();
        } else {
        }
        //$scope.set();
      };

      $scope.directoryError = false;
      $scope.dirPathChanged = function() {
        if (validateModule.directory($scope.data.device_setup.dir_path)) {
          $scope.directoryError = false;
        } else {
          $scope.directoryError = true;
        }
      };

      $scope.init();
    }
  );
