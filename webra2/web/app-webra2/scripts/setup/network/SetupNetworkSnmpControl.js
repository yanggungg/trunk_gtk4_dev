'use strict';

angular.module('webra.setup.network.snmp', [
  ])
  .controller('SetupNetworkSnmpCtrl', function ($scope, $http) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.data = data;
      $scope.pageInit($scope.data);
    };

    $scope.updateCondition = function(val) {
      if(val == "NONE"){
        $scope.$emit('setup:validate', false, "");
        return;
      }
      if(val.length < 8 || val == undefined) {
        $scope.$emit('setup:validate', true, "Must be greater than 8 characters and less than 64 characters long.");
      } else {
        $scope.$emit('setup:validate', false, "");
      }
    };
  });
