'use strict';

angular.module('webra.setup.camera.installationmode', [
  ])
  .controller('SetupCameraInstallationModeCtrl', function ($rootScope, $scope, infoModule, httpModule, waitModal, $modal) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.showHelpDesc = false;
    $scope.showHelpBtn = false;

    $scope.changeHelp = function() {
      if($scope.showHelpDesc) {
        $scope.showHelpDesc = false;
      } else {
        $scope.showHelpDesc = true;
      }
    }
    $scope.initController = function(data) {
      //console.log("init View Controller - Camera Installation Mode");
      //console.log(data.openmode.get_mode);
      $scope.oldData = angular.copy(data);
      $scope.isSupportDualLan = infoModule.getDeviceCapability().openmode.WEBRA_FEATURE_DUAL_LAN;

      $scope.mode = data.openmode.get_mode.mode;
      
      if(data.openmode.get_mode.mode === 1 || data.openmode.get_mode.mode === 2) {
        $scope.showHelpBtn = true;
      }


      $scope.pageInit($scope.data);
    };
    $scope.camBtnImg = function(){
      var img_path = "/img/icon/";
      $scope.camera_btn_img = img_path + "tab_log_system.png";
    }
    $scope.changeMode = function(val){
      
    }

    var init_modal = function(url, ctrl, size, val) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        scope: $scope,
        templateUrl: url,
        controller: ctrl,
        size: size,
        backdrop: 'static',
        keyboard: true,
        resolve: {
          val: function() {
            return val;
          }
        }
      })
      return modalInstance;
    }

    $scope.modal_open = function() {
      var modalInstance = init_modal('views/modal/confirm_change_openmode.html', 'modeCtrl', 'lg', $scope.data.openmode.get_mode.mode);
      return modalInstance.result;
    }

    $scope.$on('setup:set:installation_mode', function(event) {
      var param = {
        "openmode": {
          "set_mode":{
            "mode": $scope.data.openmode.get_mode.mode
          }
        }
      }

      if(angular.equals($scope.oldData, $scope.data) == true){
        $rootScope.$broadcast('setup:save:complete');
        return;
      } else {
        //$scope.modal_open().then(
        $scope.modal_open().then(
          function() {
            //ok
            waitModal.show();
            
            httpModule.post("camera/openmode", param).success(function(data){
              // please wait until reboot complelte.
              // waitModal.hide();
              // $rootScope.$broadcast('setup:save:complete');
              var ret = function(){
                if(infoModule.status != 3) {
                  waitModal.hide();
                  return;
                }

                setTimeout(ret, 1000);
              }
              
              infoModule.status = 3;
              setTimeout(function(){
                infoModule.status = 3;
                ret();
              }, 5000);
            });
          },
          function() {
            //cancel
            $rootScope.$broadcast("setup:save:complete", false);
          }
        );
      }
    });

    $scope.path1 = "/img/setup/open_network_sample_01.png";
    $scope.path2 = "/img/setup/open_network_sample_02.png";
    $scope.path3 = "/img/setup/open_network_sample_03.png";
  })

.controller('modeCtrl', function ($scope, $modalInstance, val, browserModule) {
  $scope.modal_text = 'For switching mode, System needs to be reboot in 3 sec.';
  $scope.IEVersion = browserModule.getInternetExplorerVersion();
  $scope.selectMode = val;

  $scope.close = function() {
    $modalInstance.dismiss('cancel');
  }

  $scope.ok = function() {
    //$scope.data.openmode.get_mode = val;
    $modalInstance.close();
  }
});
