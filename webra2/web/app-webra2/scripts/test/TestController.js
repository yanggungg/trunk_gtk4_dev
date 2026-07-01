'use strict';

angular.module('webra.test', [
    'webra.module.time',
    'webra.widget.datepicker',
    'webra.widget.timepicker',
    'webra.widget.pagination',
    "ui.bootstrap"
  ])
  .controller('TestCtrl', function ($scope, $log, timeModule1, scmModule, $location) {
    $scope.date = new timeModule1();
    $scope.datetest = new timeModule1($scope.date);

    $scope.redirection = function() {
      $location.path('/setup/user/management', null)
    };
    $scope.$watch('date', function(newValue, oldValue) {
      //console.log('time object changed : ' + newValue.toString());
    });

    $scope.datepickerStatus = {
      opened: false
    };

    $scope.timepickerStatus = {
      opened: false
    };

    $scope.openDatepicker = function($event) {
      $scope.datepickerStatus.opened = true;
    };

    $scope.openTimepicker = function($event) {
      $scope.timepickerStatus.opened = true;
    };

    $scope.formats = ['dd-MMMM-yyyy', 'yyyy/MM/dd', 'dd.MM.yyyy', 'shortDate'];
    $scope.format = $scope.formats[0];
    $scope.dateOptions = {
      formatYear: 'yy',
      startingDay: 1
    };

    $scope.webdisabled = function(date, mode) {
      return ( mode === 'day' && ( date.localDay() === 0 || date.localDay() === 6 ) );
    };

    $scope.firstDayCallback = function() {
      //console.log('firstDay');
    };

    $scope.customClass = function(date, mode) {
    };

    $scope.totalItems = 64;
    $scope.currentPage = 4;
  });
