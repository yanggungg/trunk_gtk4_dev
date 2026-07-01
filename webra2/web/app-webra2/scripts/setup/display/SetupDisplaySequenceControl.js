'use strict';

angular.module('webra.setup.display.sequence', [
  ])
  .controller('SetupDiskplaySequenceCtrl', function ($scope) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.pageInit($scope.data);
    };

  });
