'use strict';

angular.module('webra.setup.user.authority', [
  ])
  .controller('SetupUserAuthorityCtrl', function ($scope, infoModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      //console.log("init View Controller - User Authority");

      $scope.pageInit($scope.data);

      $scope.isNotSupportMic = infoModule.isSupportSpeakerOnly() ? true : false;
    };

    $scope.convertIntegerToBool = function(value) {
      //console.log(value);
    }

  });
