'use strict';

angular.module('webra.setup.camera.ptz', [
  'webra.module.info'
  ])
  .controller('SetupCameraPtzCtrl', function ($scope, infoModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      //console.log("init View Controller - Camera PTZ");
      $scope.addr = 0;
      $scope.protocol = 0;
      $scope.baud = 9600;
      $scope.chs = new Array();
      for (var i = 0; i < $scope.MaxChannel; i++) {
        $scope.chs.push($scope.data[i]);
        $scope.chs[i].title = infoModule.getCameraTitle()["name"+i];
      };
      //console.log($scope.chs);
      $scope.protocols = new Array();
      var count = parseInt($scope.data.ptz_protocol.protocol.cnt);
      var tmp = $scope.data.ptz_protocol.protocol;

      for (var i = 0; i < count; i++) {
        var protocol = {
          "name" : tmp[i],
          "val" : i
        }
        $scope.protocols.push(protocol);
      }

      $scope.pageInit($scope.data);
    };

    $scope.table_row = function(ch){
      return {'camera_table_header_even': (ch % 2 == 0), 'camera_table_header': (ch % 2 == 1)};
    }

    $scope.range = function() {
      var index = [];
      for(var i = 0; i < 256; i++) {
        index.push(i);
      }
      return index;
    }

    $scope.changeAll = function(type, val){
      switch(type){
        case 'rs485':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].rs485 = val;
          }
        break;
        case 'addr':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].addr = val;
          }
        break;
        case 'protocol':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].protocol = val;
          }
        break;
        case 'baud':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].baud = val;
          }
        break;
      }
    }

  });
