'use strict';

angular.module('webra.setup.record.storagecalc', [
  ])
  .controller('SetupRecordStorageCalcCtrl', function ($scope) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.pageInit($scope.data);
    };
    $scope.motion_ratios = [
      {motion_ratio: '0%'},{motion_ratio: '1%'},{motion_ratio: '5%'},{motion_ratio: '10%'},
      {motion_ratio: '20%'},{motion_ratio: '30%'},{motion_ratio: '40%'},{motion_ratio: '50%'},
      {motion_ratio: '60%'},{motion_ratio: '70%'},{motion_ratio: '80%'},{motion_ratio: '90%'},
      {motion_ratio: '100%'}
    ];
    $scope.myMotionRatio = $scope.motion_ratios[0];

    $scope.alarm_ratios = [
      {alarm_ratio: '0%'},{alarm_ratio: '1%'},{alarm_ratio: '5%'},{alarm_ratio: '10%'},
      {alarm_ratio: '20%'},{alarm_ratio: '30%'},{alarm_ratio: '40%'},{alarm_ratio: '50%'},
      {alarm_ratio: '60%'},{alarm_ratio: '70%'},{alarm_ratio: '80%'},{alarm_ratio: '90%'},
      {alarm_ratio: '100%'}
    ];
    $scope.myAlarmRatio = $scope.alarm_ratios[0];

  });
