'use strict';

angular.module('webra.setup.storage.configuration', [
  ])
  .controller('SetupStorageDiskConfigurationCtrl', function ($scope) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.pageInit($scope.data);
    };

  });
