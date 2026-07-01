/**************************************************************************

**************************************************************************/
'use strict';

angular.module('webra.modal.wait',[])
  .factory('waitModal', function ($modal, loginModule) {
    var module = {};

    module.show = function() {
      if (module.modalInstance) {
        return;
      }
      loginModule.hidePlayer();
      module.modalInstance = $modal.open({
        templateUrl: 'views/modal/wait.html',
        controller: 'ShowWaitCtrl',
        size : 'sm',
        backdrop : 'static',
        keyboard : false
      });
    };

    module.hide = function() {
      if (module.modalInstance != null) {
        module.modalInstance.close();
        module.modalInstance = null;
        loginModule.showPlayer();
      }
    }

    return module;
  })
  .controller('ShowWaitCtrl', function ($scope, $modalInstance) {
    $scope.msg = "Please wait...";
  });
