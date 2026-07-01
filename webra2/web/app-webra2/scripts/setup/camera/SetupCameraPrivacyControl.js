'use strict';

angular.module('webra.setup.camera.privacy', [
    'webra.widget.multipleselection',
    'webra.widget.player.jpeg',
    'webra.module.info'
  ])
  .controller('SetupCameraPrivacyCtrl', function ($scope, $rootScope, infoModule, languageModule, httpModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    var AREA_LENGTH = 10;
    $scope.dev_block = false;

    $scope.initController = function(data) {
      //console.log("init View Controller - Camera Privacy Mask");
      $scope.channels = new Array();
      $scope.profiles = new Array();

      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.channels.push($scope.data.privacy[i]);
        $scope.channels[i].title = infoModule.getCameraTitle()["name"+i];
        $scope.channels[i].value = i;
      }

      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.profiles.push($scope.data.profile[i]);
      }
      //console.log($scope.profiles);

      $scope.w = 0;
      $scope.h = 0;

      if($scope.selChannel == undefined) {
        $scope.selChannel = 0;
      }
      $scope.selectarea = -1;
      $scope.areaData = {};
      $scope.changeChannel();

      $scope.option_onoff = new Array();
      $scope.option_onoff.push({ "val" : 0, "name":languageModule.getString("OFF")});
      $scope.option_onoff.push({ "val" : 1, "name":languageModule.getString("ON")});

      $scope.option_color = new Array();
      $scope.option_color.push({ "val" : 0, "name":languageModule.getString("BLACK")});
      $scope.option_color.push({ "val" : 1, "name":languageModule.getString("WHITE")});
      $scope.option_color.push({ "val" : 2, "name":languageModule.getString("LIGHT GRAY")});
      $scope.option_color.push({ "val" : 3, "name":languageModule.getString("DARK GRAY")});
      $scope.option_color.push({ "val" : 4, "name":languageModule.getString("YELLOW")});
      $scope.option_color.push({ "val" : 5, "name":languageModule.getString("RED")});
      $scope.option_color.push({ "val" : 6, "name":languageModule.getString("BLUE")});
      $scope.option_color.push({ "val" : 7, "name":languageModule.getString("GREEN")});

      if(infoModule.getDevBlock()) {
        $scope.dev_block = true;
      }

      $rootScope.$broadcast("player:alternative", true);

      $scope.pageInit($scope.data);
    };

    $scope.table_row = function(ch){
      return {'camera_table_header_even': (ch % 2 == 0), 'camera_table_header': (ch % 2 == 1)};
    }

    $scope.changeAll = function(type, val){
      if(type == ''){
        return;
      }
      switch(type){
        case 'active':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.channels[i].act = val;
          }
        break;
        case 'color':
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.channels[i].color = val;
          }
        break;
      }
    }

    $scope.changeChannel = function() {
      $scope.areaData = $scope.data.privacy[$scope.selChannel];
      $scope.areaProfile = $scope.profiles[$scope.selChannel];
      //console.log($scope.areaData);
      //console.log($scope.areaProfile);
      $scope.selectarea = -1;

      $scope.w = $scope.areaProfile.block_width;
      $scope.h = $scope.areaProfile.block_height;

      var tmp= {};
      tmp.width = $scope.w;
      tmp.height = $scope.h;
      tmp.area = $scope.selectarea;
      tmp.data = new Array();

      for(var i = 0; i < AREA_LENGTH; i++) {
        tmp.data.push($scope.areaData[i]);
      }

      $scope.updateView(tmp);
      $scope.$broadcast("player:changeChannel", $scope.selChannel);
      // $scope.$broadcast("selectable:area_change:privacy", -1);
    };

    $scope.changeArea = function() {
      $scope.$broadcast("selectable:area_change:privacy", parseInt($scope.selectarea));
    };

    $scope.clearAll = function() {
      $scope.areaData = $scope.data.privacy[$scope.selChannel];

      var tmp= {};
      tmp.width = $scope.w;
      tmp.height = $scope.h;
      tmp.area = $scope.selectarea;
      tmp.data = new Array();

      if(tmp.area < 0) {
        for(var i = 0; i < AREA_LENGTH; i++) {
          tmp.data[i] = {
            "sx" : -1,
            "sy" : -1,
            "ex" : -1,
            "ey" : -1
          };
        }
      } else {
        for(var i = 0; i < AREA_LENGTH; i++) {
          tmp.data.push($scope.areaData[i]);
        }
  
        tmp.data[$scope.selectarea] = {
          "sx" : -1,
          "sy" : -1,
          "ex" : -1,
          "ey" : -1
        };
      }

      $scope.updateData(tmp.data);
      $scope.updateView(tmp);
    };

    $scope.updateView = function(data) {

      $scope.$broadcast("selectable:pixel_update:privacy", data);

    };

    $scope.updateData = function(data) {
      var count = 0;

      for( var i = 0 ; i < AREA_LENGTH ; i ++ ){
        $scope.data.privacy[$scope.selChannel][i] = data[i];
      }

      $scope.data.privacy[$scope.selChannel].ACNT = $scope.profiles[$scope.selChannel].area_num;
      //console.log($scope.data);
    };

    $scope.callback_func = function(data) {
      $scope.updateData(data);
    };

    $scope.getCorridorView = function() {
      var result = 0;
      var value = 0;

      if($scope.data.corridor_view != undefined && $scope.data.corridor_view != null) {
        if($scope.selChannel == undefined && $scope.selChannel == null) {
          $scope.selChannel = 0;
        }
        value = $scope.data.corridor_view[$scope.selChannel].value;
      }
      
      result = value;

      return result > 0;
    }

  });
