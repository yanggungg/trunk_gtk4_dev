'use strict';

angular.module('webra.setup.audio.audio', [
  ])
  .controller('SetupAudioAudioCtrl', function ($scope) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.pageInit($scope.data);
    };

  });
