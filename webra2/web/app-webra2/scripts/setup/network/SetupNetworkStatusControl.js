'use strict';

angular.module('webra.setup.network.status', [
  ])
  .controller('SetupNetworkStatusCtrl', function ($scope) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.pageInit($scope.data);
    };

  });
