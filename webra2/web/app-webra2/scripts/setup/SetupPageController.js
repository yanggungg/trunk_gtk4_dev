'use strict';
document.createElement('multiple-selection-zone');
document.createElement('w');
document.createElement('h');
document.createElement('pagetype');
document.createElement('selectable-callback');

angular.module('webra.setup.page', [
    /*'setup.service',*/
    'webra.module.http',
    'webra.module.login'
  ])
  .controller('SetupPageCtrl',
    function ($scope, $modal, httpModule, $rootScope, $timeout, loginModule, infoModule, noticeModal, waitModal) {
      var _get_retry_count = 0;

      $scope.initAPI = function(API) {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var cgi_url = "/cgi-bin/webra.fcgi?";

        if (!$scope.action) {
          $scope.action = API;
        }

        $scope.data = {};

        // waitModal.show();

        // TODO: 페이지 블록
        httpModule.get(cgi_url + $scope.action.api + "?" + timestamp + rand)
          .then($scope.handleGetDataSuccess, $scope.handleGetDataError);
        //httpModule.put('!', $scope.data, null);
        // 여기까지 모델로.
      };

      $scope.$on("initPage", function(event) {
        $scope.initAPI($scope.action)
      });

      $scope.handleGetDataSuccess = function(httpReturn) {
        $scope.data = httpReturn.data.data;
        for(var key in $scope.data) {
          if((typeof $scope.data[key] === 'object')){
            for(var subkey in $scope.data[key]) {
              if(typeof $scope.data[key][subkey] === 'object'){
                for(var subsubkey in $scope.data[key][subkey]){
                  if($scope.data[key][subkey][subsubkey] === true) {
                    $scope.data[key][subkey][subsubkey] = 1;
                  } else if($scope.data[key][subkey][subsubkey] === false){
                    $scope.data[key][subkey][subsubkey] = 0;
                  }
                }
              } else {
                if($scope.data[key][subkey] === true) {
                  $scope.data[key][subkey] = 1;
                } else if($scope.data[key][subkey] === false){
                  $scope.data[key][subkey] = 0;
                }
              }


            }
          } else {
            if($scope.data[key] === true) {
              $scope.data[key] = 1;
            } else if($scope.data[key] === false){
              $scope.data[key] = 0;
            }
          }

        }

        // waitModal.hide();
        $rootScope.$broadcast('setup:save:complete');
        $timeout(function() {
          $scope.$apply(updateData);
        }, 0);
      };

      var updateData = function() {
        var ChildController = angular.element(document.getElementById('ViewController')).scope();
        //ChildController.origData = angular.copy($scope.data);  //make original
        ChildController.initController($scope.data);
        // $rootScope.$broadcast('setup:get:data', $scope.data);
      };

      $scope.handleGetDataError = function(httpReturn) {
        waitModal.hide();
        if(httpReturn.status == 401){
          loginModule.logoutRequest();
        } else {
          // console.log('SetupPageCtrl - error get data(retry count: ' + _get_retry_count + ')');
          // 다시 init call. 몇번 (약 3번?) 재시도 후에도 에러나면 사용자에게 알림.
          if(_get_retry_count < 3) {
            _get_retry_count++;
            setTimeout(function(){
              $scope.initAPI($scope.action);
            }, 500);
          } else {
            var modalInstance = init_modal('views/modal/save_fail.html', 'SetupSaveFailCtrl', 'sm', httpReturn.status);  
          }

        }

      };

      $scope.$on('setup:set:data', function(event, data) {
        $rootScope.$broadcast('player:hide');
        if(infoModule.getStatus() === 1) {
          httpModule.post($scope.action.api, $scope.data)
            .then($scope.handleSetDataSuccess, $scope.handleSetDataError);
        } else if (infoModule.getStatus() === 3 || infoModule.getStatus() === 4 || infoModule.getStatus() === 5) {
          noticeModal.show("FAIL", "DVR is not live mode.");
          $rootScope.$broadcast('setup:save:complete');
        } else {
          noticeModal.show("FAIL", "NVR setup is being configured by local administrator.!");
          $rootScope.$broadcast('setup:save:complete');
        }
      });

      $scope.handleSetDataSuccess = function(data) {
        var network_restart = 0;
        
        if (data.data.data && data.data.data.nac) {
          network_restart = data.data.data.nac.result;
        }
        console.log(network_restart);
        
        if(network_restart === 1) {
          init_modal('views/modal/notice.html', 'NoticeRestartNetwork', 'sm');
        } else {
          init_modal('views/modal/save_success.html', 'SetupSaveSuccessCtrl', 'sm');
        }
        $scope.initAPI($scope.action);
        
        // if(window.location.hash.indexOf("/setup/system/datetime") >= 0) {
        //   setTimeout(function(){
        //     window.location.reload();
        //   }, 3000);
        // }
        
      };

      $scope.handleSetDataError = function(data) {
        //console.log(data);
        var modalInstance = init_modal('views/modal/save_fail.html', 'SetupSaveFailCtrl', 'sm', data.status);
        $rootScope.$broadcast('setup:save:complete');
      };

      // modal
      var init_modal = function(url, ctrl, size, errcode) {
        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: url,
          controller: ctrl,
          size : size,
          backdrop : 'static',

          resolve: {
            errcode: function () {
              return errcode;
            }
          }
        });
        return modalInstance;
      };
    })

  .controller('SetupSaveSuccessCtrl',
    function ($scope, $modalInstance, errcode, $rootScope) {
      $scope.close = function () {
        $modalInstance.dismiss('cancel');
        var ChildScope = angular.element(document.getElementById('ViewController')).scope();

        if(window.location.hash.indexOf("/setup/camera/setup") != -1) {
          if(ChildScope.tap_location == 'exposure' || ChildScope.tap_location == 'image') {
            $rootScope.$broadcast('player:show', 1);
          }
        } else if(window.location.hash.indexOf("/setup/display/osd") != -1){
          // $rootScope.$broadcast('setup:set:vcasetup');
          var refresh = false;
          if(cookieModule.getCookie("Language") != cookieModule.getCookieList().sessionLang){
            refresh = true;
          }
          if(refresh){
            window.location.reload();
          }
        } else if(window.location.hash.indexOf("/setup/system/datetime") != -1) {
          setTimeout( function() {
            window.location.reload();
          }, 1500)
        } else if(window.location.hash.indexOf("/setup/camera/vcasetup") != -1) {
          $rootScope.$broadcast('player:show', 2);
        } else if(window.location.hash.indexOf("setup/camera/ai_detection") != -1) {
          window.location.reload();
        } else if(window.location.hash.indexOf("setup/camera/fisheye") != -1) {
          $rootScope.$broadcast('player:show', 3);
        }

        // $rootScope.$broadcast('setup:save:complete');
      };
    })

  .controller('SetupSaveFailCtrl',
    function ($scope, $modalInstance, errcode, $rootScope) {
      $scope.errcode = errcode;
      console.log($scope.errcode);
      if($scope.errcode == 506){
        $scope.errMsg = "NVR setup is being configured by local administrator.!";
      } else if($scope.errcode == 507){
        $scope.errMsg = "NVR Archiving is being configured by local administrator.!";
      } else if($scope.errcode == 508){
        $scope.errMsg = "NVR Backup is being configured by local administrator.! ";
      } else {
        // $scope.errMsg = "FAIL";
        $scope.errMsg = "WAN FAIL";
      }

      $scope.close = function () {
        var ChildScope = angular.element(document.getElementById('ViewController')).scope();

        if(window.location.hash.indexOf("/setup/camera/setup") != -1) {
          if(ChildScope.tap_location == 'exposure' || ChildScope.tap_location == 'image') {
            $rootScope.$broadcast('player:show', 1);
          }
        } else if(window.location.hash.indexOf("/setup/camera/vcasetup") != -1) {
          $rootScope.$broadcast('player:show', 2);
        }
        errcode==506||errcode==507||errcode==508 ? $modalInstance.dismiss('cancel')
        : window.location.reload();
      };
    })

  .directive('integer', function() {
    return {
      require: 'ngModel',
      link: function(scope, ele, attr, ctrl) {

        ctrl.$parsers.unshift(function (viewValue) {

          if(viewValue == true) return 1;
          if(viewValue == false) return 0;

          return parseInt(viewValue);
        });
      }
    };
  })

  .directive('boolean', function(){
    return {
      require: 'ngModel',
      link: function (scope, ele, attr, ctrl) {
        ctrl.$parsers.unshift( function (viewValue) {
          if(viewValue == true || viewValue == 1)
            return true;
          if(viewValue == false || viewValue == 0)
            return false;
        });
      }
    };
  })

  .directive('string', function() {
    return {
      require: 'ngModel',
      link: function (scope, ele, attr, ctrl) {
        ctrl.$parsers.unshift( function (viewValue) {
          return viewValue.toString();
        });
      }
    };
  })
  .controller('NoticeRestartNetwork',
    function ($scope, $modalInstance, languageModule) {
      $scope.dt = "";

      $scope.alert_msg = languageModule.getString('Network server is restarting.\nPlease wait...');
      $scope.disabled_ok_btn = true;

      setTimeout(function(){
        $scope.$apply(function() {
          $scope.disabled_ok_btn = false;
          $scope.alert_msg = languageModule.getString('Complete!');
        });
      },50000);

      $scope.ok = function () {
        $modalInstance.dismiss('cancel');
      };
      
      $scope.netInfoCallback = function(data) {
        $scope.alert_msg = languageModule.getString('Complete!');
        scmModule.unregist("IRET_SCM_APPLY_NETINFO", $scope.netInfoCallback);
        
        $scope.disabled_ok_btn = false;
      };

      scmModule.regist("IRET_SCM_APPLY_NETINFO", $scope.netInfoCallback);
    });
