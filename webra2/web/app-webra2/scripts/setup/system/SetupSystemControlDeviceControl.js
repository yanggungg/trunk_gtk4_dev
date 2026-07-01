'use strict';

angular.module('webra.setup.system.controldevice', [
  ])
  .controller('SetupSystemControlDeviceCtrl', function ($scope, infoModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.protocol_names = new Array(data.param.protocol_cnt);
      for(var i = 0; i < data.param.protocol_cnt; i++)
      {
        $scope.protocol_names[i] = {
          value: i,
          label: data.param.protocol_name[i]
        }
      }

      $scope.isNotSupportControlDevice = false;
      $scope.isNotSupportRemoteControl = true;

      if (infoModule.model.indexOf("IPXM") >= 0) {
        $scope.isNotSupportControlDevice = true;
      }

      // if (infoModule.model.indexOf("M4") >= 0) {
      //   $scope.isNotSupportRemoteControl = true;
      // }

      if( infoModule.vendor == "TAKENAKA" ) {
        $scope.isNotSupportControlDevice = true;
        $scope.isNotSupportRemoteControl = false;
      }

      $scope.pageInit($scope.data);
    };

    $scope.range = function(start, end) {
      var index = [];
      for(var i = start; i < end; i++) {
        index.push(i);
      }
      return index;
    }

    $scope.ids = 0;
 });
