'use strict';

angular.module('webra.setup.camera.covert', [
  'webra.module.language',
  'webra.module.info'
  ])
  .controller('SetupCameraCovertCtrl', function ($scope, languageModule, infoModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    var make_onoff = function() {
      $scope.onoff_array = new Array();
      var off = { "val" : 0, "name":languageModule.getString("OFF")};
      $scope.onoff_array.push(off);
      var on = { "val" : 1, "name":languageModule.getString("ON")};
      $scope.onoff_array.push(on);
    }
    make_onoff();

    $scope.initController = function(data) {
      $scope.chs = new Array();
      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.chs.push($scope.data[i]);
        $scope.chs[i].title = infoModule.getCameraTitle()["name"+i];
      }

      $scope.pageInit($scope.data);
    };

    $scope.table_row = function(ch){
      return {'camera_table_header_even': (ch % 2 == 0), 'camera_table_header': (ch % 2 == 1)};
    }

    $scope.updateCovert = function(){
      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.data[i] = $scope.chs[i];
      }
      // console.log($scope.data);
    };

    $scope.changeAll = function(type, val){
      if(type == ''){
        return;
      }
      switch(type){
        case 'admin':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].cv_admin = val;
          }
        break;
        case 'manager':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].cv_manager = val;
          }
        break;
        case 'user':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].cv_user = val;
          }
        break;
        case 'logout':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[i].cv_logoff = val;
          }
        break;
      }
    }

  });
