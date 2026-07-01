'use strict';

angular.module('webra.setup.storage.smart', [
  ])
  .controller('SetupStorageSmartCtrl', function ($scope, $modal, $log, $http, infoModule, validateModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    var MAX_DISK_IN = 5;
    var MAX_DISK_EX = 16;

    $scope.getSmartStatus = function(smartStatus) {
      switch(smartStatus) {
        case 0:
        case 1:
          return "NORMAL";
          break;
        case 2:
          return "CHECK";
          break;
        case 3:
          return "ERROR";
          break;
        case 100:
        default:
          return "-";
          break;
      }
    }

    $scope.checkNow = function() {
      var newCgiUrl = "cgi-bin/webra.fcgi?";
      var timestamp = new Date().getTime();

      $http.get(newCgiUrl + "storage/smart"+"?"+timestamp).then(function(result) {
        $scope.data = result.data.data;
        $scope.initController($scope.data);
      });
    }

    $scope.initController = function(data) {
      var disk_count = 0;
      var disk_index = 0;

      $scope.in_disks = new Array(MAX_DISK_IN);
      $scope.ex_disks = new Array(MAX_DISK_IN);

      //initializing disk in
      for(var i=0; i<MAX_DISK_IN; i++) {
        $scope.in_disks[i] = {smart:"-", hdd_temp:"-", read_err:"-", seek_err:"-", badsector:"-", spin_up:"-", spin_retry:"-", start_stop:"-", power_cycle:"-", disk_power:"-", serial:"-"};
      }

      //initializing disk ex
      for(var i=0; i<MAX_DISK_IN; i++) {
        $scope.ex_disks[i] = {smart:"-", hdd_temp:"-", read_err:"-", seek_err:"-", badsector:"-", spin_up:"-", spin_retry:"-", start_stop:"-", power_cycle:"-", disk_power:"-", serial:"-"};
      }

      //update internal disk information
      disk_index = 0;
      if($scope.data.smart != undefined){
        disk_count = $scope.data.smart.in_disk_count;

        for(var i=0; i<disk_count; i++) {
          disk_index = $scope.data.smart["disk_index_"+0+"_"+i];

          $scope.in_disks[disk_index].smart = $scope.getSmartStatus($scope.data.smart["smart_status_"+0+"_"+i]);
          $scope.in_disks[disk_index].hdd_temp = $scope.data.smart["temperature_"+0+"_"+i] + "(℃)";
          $scope.in_disks[disk_index].read_err = $scope.data.smart["readerr_"+0+"_"+i];
          $scope.in_disks[disk_index].seek_err = $scope.data.smart["seekerr_"+0+"_"+i];
          $scope.in_disks[disk_index].badsector = $scope.data.smart["realloc_"+0+"_"+i];
          $scope.in_disks[disk_index].spin_up = $scope.data.smart["spinup_"+0+"_"+i];
          $scope.in_disks[disk_index].spin_retry = $scope.data.smart["spinretry_"+0+"_"+i];
          $scope.in_disks[disk_index].start_stop = $scope.data.smart["startstop_"+0+"_"+i];
          $scope.in_disks[disk_index].power_cycle = $scope.data.smart["powercyc_"+0+"_"+i];
          $scope.in_disks[disk_index].disk_power = $scope.data.smart["diskonhours_"+0+"_"+i] + "(h)";
          $scope.in_disks[disk_index].serial = $scope.data.smart["serial_"+0+"_"+i];
        }

        //update external disk information
        disk_index = 0;
        disk_count = $scope.data.smart.ex_disk_count;
        for(var i=0; i<disk_count; i++) {
          disk_index = $scope.data.smart["disk_index_"+1+"_"+i];

          $scope.ex_disks[disk_index].smart = $scope.getSmartStatus($scope.data.smart["smart_status_"+1+"_"+i]);
          $scope.ex_disks[disk_index].hdd_temp = $scope.data.smart["temperature_"+1+"_"+i] + "(℃)";;
          $scope.ex_disks[disk_index].read_err = $scope.data.smart["readerr_"+1+"_"+i];
          $scope.ex_disks[disk_index].seek_err = $scope.data.smart["seekerr_"+1+"_"+i];
          $scope.ex_disks[disk_index].badsector = $scope.data.smart["realloc_"+1+"_"+i];
          $scope.ex_disks[disk_index].spin_up = $scope.data.smart["spinup_"+1+"_"+i];
          $scope.ex_disks[disk_index].spin_retry = $scope.data.smart["spinretry_"+1+"_"+i];
          $scope.ex_disks[disk_index].start_stop = $scope.data.smart["startstop_"+1+"_"+i];
          $scope.ex_disks[disk_index].power_cycle = $scope.data.smart["powercyc_"+1+"_"+i];
          $scope.ex_disks[disk_index].disk_power = $scope.data.smart["diskonhours_"+1+"_"+i] + "(h)";
          $scope.ex_disks[disk_index].serial = $scope.data.smart["serial_"+1+"_"+i];
        }
      }

      $scope.notSupportExternalDisk = false;
      if( validateModule.not_support_external_disk_model(infoModule.model) || $scope.data.smart.is_ex_disk_support == false) {
        $scope.notSupportExternalDisk = true;
      }

      $scope.pageInit($scope.data);
    };

    var init_modal = function(url, ctrl, size) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        scope: $scope,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true
      })

      return modalInstance;
    };

    $scope.modal_open = function (name) {
      var modalInstance;
      switch(name) {
        case 'smart_detail_info_internal':
          $scope.tabTitle = "INTERNAL";
          $scope.disks = $scope.in_disks;
          modalInstance = init_modal('views/modal/smart_detail_info.html', 'SmartDetailCtrl', 'lg');
          break;
        case 'smart_detail_info_external':
          $scope.tabTitle = "EXTERNAL";
          $scope.disks = $scope.ex_disks;
          modalInstance = init_modal('views/modal/smart_detail_info.html', 'SmartDetailCtrl', 'lg');
          break;
        default :
          return;
          break;
      }

      modalInstance.result.then(function (selectedItem) {
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };

  })
  .controller('SmartDetailCtrl', function ($scope, $modalInstance) {

    $scope.close = function() {
      $modalInstance.dismiss('close');
    }
  });