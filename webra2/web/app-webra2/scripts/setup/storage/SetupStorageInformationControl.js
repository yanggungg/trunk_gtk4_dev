'use strict';

angular.module('webra.setup.storage.information', [
  ])
  .controller('SetupStorageDiskInformationCtrl', function ($scope, infoModule, validateModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    var MAX_DISK_IN = 5;
    var MAX_DISK_EX = 16;

    var getDiskStatus = function(diskStatus) {
      return diskStatus ? "IN USE" : "NOT IN USE";
    }

    var getSmartStatus = function(smartStatus) {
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

    var calc_capa = function(str_capa) {
      var num;
      var strCapa;

      num = parseInt(str_capa);

      if( num == NaN ) {
        strCapa = 'x';
      } else if( num > 1024 * 1024 * 1024) {
        // TB
        var b = num / 1024 / 1024 / 1024;
        strCapa = b.toFixed(1) + ' TB';
      } else if( num > 1024 * 1024 ) {
        // GB
        var b = num / 1024 / 1024;
        strCapa = b.toFixed(1) + ' GB';
      } else if( num > 1024 ) {
        // MB
        var b = num / 1024;
        strCapa = b.toFixed(1) + ' MB';
      }

      return strCapa;
    }

    $scope.initController = function(data) {
      //console.log("init View Controller - Storage Disk Information");

      var disk_count = 0;
      var disk_index = 0;

      if($scope.data.capacity != undefined && $scope.data.capacity.total_start_time_0 == undefined) {
        $scope.data.capacity.total_start_time_0 = "-";
      }
      if($scope.data.capacity != undefined && $scope.data.capacity.total_end_time_0 == undefined) {
        $scope.data.capacity.total_end_time_0 = "-";
      }
      if($scope.data.capacity != undefined && $scope.data.capacity.total_start_time_1 == undefined) {
        $scope.data.capacity.total_start_time_1 = "-";
      }
      if($scope.data.capacity != undefined && $scope.data.capacity.total_end_time_1 == undefined) {
        $scope.data.capacity.total_end_time_1 = "-";
      }

      $scope.in_disks = new Array(MAX_DISK_IN);
      $scope.ex_disks = new Array(MAX_DISK_IN);

      //initializing disk in
      for(var i=0; i<MAX_DISK_IN; i++) {
        $scope.in_disks[i] = {start:"", end:"", status:"", capacity:"", model:"", smart:""};
      }

      //initializing disk ex
      for(var i=0; i<MAX_DISK_IN; i++) {
        $scope.ex_disks[i] = {start:"", end:"", status:"", capacity:"", model:"", smart:""};
      }

      if($scope.data.capacity != undefined) {
        //update internal disk information
        disk_index = 0;
        disk_count = $scope.data.capacity.in_disk_count;
        for(var i=0; i<disk_count; i++) {
          disk_index = $scope.data.capacity["disk_index_"+0+"_"+i];

          $scope.in_disks[disk_index].start = $scope.data.capacity["start_time_"+0+"_"+i];
          if($scope.in_disks[disk_index].start == "" || $scope.in_disks[disk_index].start == undefined) {
            $scope.in_disks[disk_index].start = "-";
          }

          $scope.in_disks[disk_index].end = $scope.data.capacity["end_time_"+0+"_"+i];
          if($scope.in_disks[disk_index].end == "" || $scope.in_disks[disk_index].end == undefined) {
            $scope.in_disks[disk_index].end = "-";
          }

          $scope.in_disks[disk_index].status = getDiskStatus($scope.data.capacity["status_"+0+"_"+i]);
          $scope.in_disks[disk_index].capacity = calc_capa($scope.data.capacity["capacity_"+0+"_"+i]);
          $scope.in_disks[disk_index].model = $scope.data.capacity["model_"+0+"_"+i];
          $scope.in_disks[disk_index].smart = getSmartStatus($scope.data.capacity["smart_stat_"+0+"_"+i]);
        }

        //update external disk information
        disk_index = 0;
        disk_count = $scope.data.capacity.ex_disk_count;
        for(var i=0; i<disk_count; i++) {
          disk_index = $scope.data.capacity["disk_index_"+1+"_"+i];

          $scope.ex_disks[disk_index].start = $scope.data.capacity["start_time_"+0+"_"+i];
          if($scope.ex_disks[disk_index].start == "" || $scope.ex_disks[disk_index].start == undefined) {
            $scope.ex_disks[disk_index].start = "-";
          }

          $scope.ex_disks[disk_index].end = $scope.data.capacity["end_time_"+0+"_"+i];
          if($scope.ex_disks[disk_index].end == "" || $scope.ex_disks[disk_index].end == undefined) {
            $scope.ex_disks[disk_index].end = "-";
          }

          $scope.ex_disks[disk_index].status = getDiskStatus($scope.data.capacity["status_"+1+"_"+i]);
          $scope.ex_disks[disk_index].capacity = calc_capa($scope.data.capacity["capacity_"+1+"_"+i]);
          $scope.ex_disks[disk_index].model = $scope.data.capacity["model_"+1+"_"+i];
          $scope.ex_disks[disk_index].smart = getSmartStatus($scope.data.capacity["smart_stat_"+1+"_"+i]);
        }
      }

      $scope.notSupportExternalDisk = false;
      if( validateModule.not_support_external_disk_model(infoModule.model) || $scope.data.capacity.is_ex_disk_support == false) { // model name pattern change then must change regex
        $scope.notSupportExternalDisk = true;
      }

      $scope.pageInit($scope.data);
    };
  });
