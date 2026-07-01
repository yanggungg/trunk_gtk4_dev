'use strict';

angular.module('webra.setup.system.information', [
    'webra.module.ip',
    'webra.module.info',
    'webra.widget.alarm'
  ])
  .controller('SetupSystemInformationCtrl', function ($scope, ipModule, infoModule, capacityModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.last_fw_uptime = data.information.swverdate;
      if(data.capacity != null && data.capacity.total_capacity_0 != undefined) {
        $scope.disk_capacity = parseFloat(capacityModule.Conversion(data.capacity.total_capacity_0).value) + capacityModule.Conversion(data.capacity.total_capacity_0).unit;
      } else {
        $scope.disk_capacity = "0.0 KB";
      }
      if(data.usage.disk_usage > 0) {
        $scope.disk_usage = parseFloat(capacityModule.Conversion(data.usage.disk_usage * 1024).value) + capacityModule.Conversion(data.usage.disk_usage * 1024).unit;
      } else {
        $scope.disk_usage = "0.0 KB";
      }
      $scope.ipaddr = ipModule.uintToString(data.ipaddr);
      $scope.macaddr = infoModule.macaddr;

      $scope.resolution = data.information.output.toUpperCase() + "(" + data.information.resolution + ")";

      $scope.alarm_dvr = infoModule.getDeviceSensor().ALARM_DVR;
      $scope.alarm_cam = infoModule.getDeviceSensor().ALARM_CAM;
      $scope.sensor_dvr = infoModule.getDeviceSensor().SENSOR_DVR;
      $scope.sensor_cam = infoModule.getDeviceSensor().SENSOR_CAM;

      $scope.pageInit($scope.data);
    };
  });
