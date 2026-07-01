'use strict';

angular.module('webra.setup.camera.fisheye', [
    'webra.module.http',
    'webra.widget.multipleselection',
    'webra.widget.player.jpeg',
    'webra.module.info',
    'webra.module.cookie',
    'webra.widget.player.activex.service',
    'webra.widget.player.activex'
  ])
  .controller('SetupCameraFisheyeCtrl', function ($scope, $rootScope, infoModule, httpModule, languageModule, activexWidget, cookieModule) {
    // var fisheyeInterval = setInterval(function() {
    //   $scope.isSupportFisheyeChannel = activexWidget.isSupportFisheyeChannel($scope.current_ch);
    //   console.log("cam1"+activexWidget.isSupportFisheyeChannel(0));
    //   console.log("cam2"+activexWidget.isSupportFisheyeChannel(1));
    //   console.log("cam3"+activexWidget.isSupportFisheyeChannel(2));
    //   console.log("cam4"+activexWidget.isSupportFisheyeChannel(3));
    //   console.log("cam5"+activexWidget.isSupportFisheyeChannel(4));
    //   console.log("cam6"+activexWidget.isSupportFisheyeChannel(5));
    //   console.log("cam7"+activexWidget.isSupportFisheyeChannel(6));
    //   if(window.location.hash.indexOf("/setup/camera/fisheye") == -1) {
    //     clearInterval(fisheyeInterval);
    //   }
    // }, 1000);
    // $scope.isSupportFisheyeChannel = 1;

    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    // $rootScope.$on('player:support:fisheye', function(event, data){
    //   console.log('fisheye support?: '+data);
    //   $scope.isSupportFisheyeChannel = data;
    // });



    var initPlayer = function() {
      $scope.show_player = parseInt(cookieModule.getCookie('player'));
      if(browserModule.isIE()) {
        $scope.show_player = 1;
      }
      $scope.tap_location = 'image';
      $scope.$broadcast('player:changeChannel', 0);
    };

    initPlayer();

    $scope.initController = function(data) {
      cookieModule.initCookie();
      $scope.data = data;
      $scope.mount_type_flag = false;
      // $scope.active = 0;
      $scope.cams = new Array($scope.MaxChannel);
      // $scope.option_onoff = new Array();
      // $scope.option_onoff.push({ "val" : 0, "name":languageModule.getString("OFF")});
      // $scope.option_onoff.push({ "val" : 1, "name":languageModule.getString("ON")});

      //camera title init start
      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.cams[i] = {
          value: i,
          label: 'CH'+(i+1)+' - '+infoModule.getCameraTitle()["name"+i]
        };
      }
      if($scope.current_ch == null || $scope.current_ch == undefined) {
        $scope.current_ch = $scope.cams[0].value;
      }

      $scope.data.comp = {
        "ch": $scope.current_ch
      };

      // setTimeout(function() {
      //   $scope.isSupportFisheyeChannel = activexWidget.isSupportFisheyeChannel($scope.current_ch);
      // }, 3000);

      $scope.fisheyeCheck();
      $scope.pageInit($scope.data);
    };

    $scope.fisheyeCheck = function() {
      setTimeout(function() {
        $scope.isSupportFisheyeChannel = activexWidget.isSupportFisheyeChannel($scope.current_ch);
        if($scope.isSupportFisheyeChannel) $scope.update($scope.data[$scope.current_ch].mount_mode);
      }, 3000);
    };

    $scope.update = function(mount_mode){
      $scope.mount_type_flag = true;
      var activex_object = document.getElementById("ActivexPlayerObject");
      var view_type = cookieModule.getCookie("fisheyeViewType" + $scope.current_ch);
      activex_object.SetFisheyeParam($scope.current_ch, mount_mode, view_type);
    };

    $scope.changeChannel = function() {
      var url = "camera/fisheye"
      var params = {};

      $rootScope.$broadcast("player:changeChannel", $scope.current_ch);
      //console.log(activexWidget.isSupportFisheyeChannel($scope.current_ch));
      // $rootScope.$on('player:support:fisheye', function(event, data){
      //   console.log('fisheye support?: '+ data);
      //   $scope.isSupportFisheyeChannel = data;
      // });

      // $scope.isSupportFisheyeChannel = activexWidget.isSupportFisheyeChannel($scope.current_ch);
      $scope.fisheyeCheck();
      // $scope.update($scope.data[$scope.current_ch].mount_mode);

      $scope.pageInit($scope.data);

    };
    $scope.path1 = "/img/setup/camera_fisheye_ceiling.png";
    $scope.path2 = "/img/setup/camera_fisheye_wall.png";
    $scope.path3 = "/img/setup/camera_fisheye_ground.png";
  });
