/**************************************************************************
  title : parameter from caller
  text  : parameter from caller

  usage : confirmModal.shoe('text', 'size')
            .then( success(), dismiss() )
**************************************************************************/
'use strict';

angular.module('webra.modal.roi',[])
  .factory('roiModal', function ($modal) {
    var module = {};

    var init_modal = function(url, ctrl, size, param_roi_level) {
      var modalInstance = $modal.open({
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        windowClass: 'custom-roi-modal',
        resolve: {
          param_roi_level: function () {
            return param_roi_level;
          }
        }
      });

      return modalInstance;
    };

    module.show = function(text, param_roi_level) {
      //if(size == undefined)
      //  size = "lg";

      var modalInstance = init_modal('views/modal/camerasetup/roi_select.html', 'ROICtrl', "sm", param_roi_level);

      return modalInstance.result;
    };

    return module;
  })
  .controller('ROICtrl', function ($scope, $modalInstance, param_roi_level) {
    $scope.roi_level = param_roi_level;

    $scope.close = function () {
      $modalInstance.dismiss('cancel');
    };
    $scope.ok = function () {
      $modalInstance.close($scope.roi_level);
    };
  });