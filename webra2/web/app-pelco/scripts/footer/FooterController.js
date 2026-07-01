'use strict';

angular.module('footer', ['storage'])
  .controller('FooterCtrl', function ($scope, UserService) {
    $scope.appVersion = '0.0.1';

    $scope.viewMode = true;
    $scope.$on('handleBroadcast', function() {
    	$scope.viewMode = UserService.viewMode;
    	
    });
  });
