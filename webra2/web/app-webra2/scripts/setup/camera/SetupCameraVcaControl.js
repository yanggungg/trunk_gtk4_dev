'use strict';

angular.module('webra.setup.camera.vca', [
    'webra.widget.player.activex',
    'webra.module.http',
    'webra.module.info',
    'webra.modal.notice'
  ])
  .controller('SetupCameraVcaCtrl',
    function ($scope, activexWidget, httpModule, infoModule, noticeModal, validateModule, $rootScope, $modal, $log) {
      $scope.$on('setup:get:data', function(event, data) {
        $scope.initController(data);
      });

      var channelData;

      $scope.initController = function(data) {
        $scope.is_activated_dmva = infoModule.activated_license.is_activated_dmva;
        channelData = new Array(infoModule.max_channel);
        $scope.chs = new Array($scope.MaxChannel);
        
        for(var i = 0 ; i < infoModule.max_channel ; i ++ ) {
          channelData[i] = null
          $scope.chs[i] = {
            "title": infoModule.getCameraTitle()["name"+i],
            "value": i
          }
        }


        $scope.selChannel = 0;
        $scope.vcaModifyCounter = 0;

        // Select Sunday
        $scope.selectDays = 0;
        $scope.schedule_data = {};

        activexWidget.vca_set_license($scope.selChannel, $scope.is_activated_dmva[$scope.selChannel]);

        $scope.changeChannel();
        $scope.initDays();

        $scope.pageInit($scope.data);
      };

      $scope.changeChannel = function() {
        if(channelData[$scope.selChannel] == null && $scope.data[$scope.selChannel].act == true)
          $scope.getXmlData($scope.selChannel);

        $rootScope.$broadcast('player:changeChannel', $scope.selChannel);
        activexWidget.vca_set_license($scope.selChannel, $scope.is_activated_dmva[$scope.selChannel]);

        // $scope.getSupportVCA();
        $scope.changeActivation();
      };

      $scope.changeActivation = function() {
        var flag = $scope.data[$scope.selChannel].act;

        if(!$scope.is_activated_dmva[$scope.selChannel] && flag == true) {
          $scope.data[$scope.selChannel].act = 0;
          $scope.routeLicense();
        }
        $scope.EnableVA($scope.selChannel, $scope.data[$scope.selChannel].act);
      };

      // $scope.getSupportVCA = function() {
      //   var timestamp = new Date().getTime() + new Date().getMilliseconds();
      //   var rand = Math.floor(Math.random() * 10000) + 1;
      //   var url = "/cgi-bin/webra.fcgi?camera/vcasetup";

      //   httpModule.get(url + "?" + timestamp + rand)
      //     .then(getVcaSupportData, ErrorGetVcaSupportData);
      // };

      // var getVcaSupportData = function(data) {
      //   // $scope.data[$scope.selChannel].act = data.data.data[$scope.selChannel].act;
        
      //   setTimeout(function(){
      //     $scope.getSupportVCA();
      //   },2000);
      // }

      // var ErrorGetVcaSupportData = function(data) {
      //   // console.log("Error");
      // }

      $scope.initDays = function() {
        for(var week = 0 ; week < 7 ; week ++ ) {
          $scope.schedule_data[week] = "";
          for(var ch = 0 ; ch < infoModule.max_channel ; ch ++ ) {
            for(var i = 0 ; i < 24 ; i ++ ) {
              $scope.schedule_data[week] += $scope.data[ch].sched[i + parseInt(week * 24)];
            }
          }
        }

        $scope.changeDays();
      };

      var updatePixel = function() {

        for(var ch = 0 ; ch < infoModule.max_channel ; ch ++ ) {
          $scope.data[ch].sched = "";
          for(var week = 0 ; week < 7 ; week ++ ) {
            for(var i = 0 ; i < 24 ; i ++ ) {
              $scope.data[ch].sched += $scope.schedule_data[week][i + parseInt(ch*24)];
            }
          }
        }
      };

      $scope.daysCallback_func = function(data) {
        $scope.schedule_data[$scope.selectDays] = data;
        updatePixel();
      };

      $scope.changeDays = function() {
        var data = {
          "data" : $scope.schedule_data[$scope.selectDays]
        }
        $scope.$broadcast("selectable:pixel_update:record", data);

        updatePixel();
      };

      $scope.getXmlData = function(ch) {
        var params = {
          "xml" : {
            "ch" : ch
          }
        }
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var url = "camera/vcasetup/get_dmva"

        httpModule.put(url + "?" + timestamp + rand, params)
          .then(setVcaData, ErrorSetVcaData);
      };

      var setVcaData = function(data){
        $scope.data.xml = data.data.data.xml.xml;
        $scope.orig_data.xml = data.data.data.xml.xml;

        channelData[$scope.selChannel] = $scope.data.xml;

        activexWidget.vca_set_player($scope.selChannel, $scope.data.xml);
      };

      $scope.$on('setup:set:vcasetup', function(event) {
        $scope.applyEvent();
      });

      $scope.applyEvent = function() {
        $scope.vcaModifyCounter = 0;
        for(var i = 0 ; i < infoModule.max_channel ; i ++ ) {

          if(channelData[i] != null) {
            $scope.vcaModifyCounter++;
            channelData[i] = activexWidget.vca_get_player(i);
            var params = {
              "xml" : {
                "ch" : i,
                "xml" : channelData[i]
              }
            }
            var timestamp = new Date().getTime() + new Date().getMilliseconds();
            var rand = Math.floor(Math.random() * 10000) + 1;
            var url = "camera/vcasetup/set_dmva"
            if(channelData[i] != undefined){
              httpModule.put(url + "?" + timestamp + rand, params)
                .then(updateVcaData, ErrorSetVcaData);
            } else {
              $scope.vcaModifyCounter = 0;
            }
          }
        }

        submit_event();
      };

      var submit_event = function() {
        if($scope.vcaModifyCounter == 0) {
          $rootScope.$broadcast('setup:set:data', $scope.data);
        } else {
          setTimeout(function(){
            submit_event();
          },500);
        }

      };

      var updateVcaData = function(data) {
        $scope.vcaModifyCounter--;
      };

      var ErrorSetVcaData = function(data) {

      };

      $scope.setXmlData = function(ch) {
        var tmp = activexWidget.vca_get_player(ch);
      };

      $scope.EnableVA = function(ch, flag) {
        $scope.data[ch].act = flag;

        activexWidget.vca_enable(ch, flag);
      };

      $scope.show_wizrd = function() {
        activexWidget.vca_wizard();
      };

      $scope.show_showmenu = function() {
        activexWidget.vca_show_submenu();
      };

      $scope.aibox_coneection = function() {
      }

      $scope.aibox_ipaddress = function() {

      }

      $scope.resetVA = function() {
        var params = {
          "reset" : {
            "ch" : $scope.selChannel
          }
        }
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var url = "camera/vcasetup/reset"

        httpModule.put(url + "?" + timestamp + rand, params)
          .then(resetVcaData, ErrorSetVcaData);
      };

      // var resetVcaData = function(data) {
      //   noticeModal.show("NOTIFICATION", "SUCCESS", "sm");
      // };

      var init_modal = function(url, ctrl, size) {
        var modalInstance = $modal.open({
          templateUrl: url,
          controller: ctrl,
          size : size,
          backdrop : 'static',
          keyboard : false
        });

        return modalInstance;
      };

      var resetVcaData = function() {
        $rootScope.$broadcast('player:hide');
        var modalInstance = init_modal('views/modal/notice.html', 'NoticeResetVcaController', 'sm');

        modalInstance.result.then(function () {
          $rootScope.$broadcast('player:show', 2);
        }, function () {
          $log.info('Modal dismissed at: ' + new Date());
        });

      };

      $scope.routeLicense = function() {
        $rootScope.$broadcast('player:hide');
        var modalInstance = init_modal('views/modal/route_license.html', 'RouteLicenseController', 'md');

        modalInstance.result.then(function () {
          $rootScope.$broadcast('player:show', 2);
        }, function () {
          $log.info('Modal dismissed at: ' + new Date());
        });
      };

    })
    .controller('NoticeResetVcaController', function ($scope, $modalInstance) {
      $scope.alert_msg = "SUCCESS";
      $scope.ok = function () {
          $modalInstance.close();
      };
    })
    
    .controller('RouteLicenseController', function($scope, $modalInstance, $location) {
      $scope.cancel = function () {
        $modalInstance.close();
      };
    
      $scope.ok = function () {
        setTimeout(function _location_change_to_license(){
          $location.path('/setup/system/license');
        }, 500);
    
        $modalInstance.dismiss();
      };
    });
