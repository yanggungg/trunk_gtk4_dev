'use strict';

angular.module('webra.archive.playback', [
  ])
  .controller('ArchivePlaybackCtrl',
    function ($scope, $rootScope, $routeParams, $log) {
      $scope.testdata = [
        { name: 1, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 2, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 3, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 4, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 5, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 6, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 7, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 8, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 9, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 10, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 11, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 12, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 13, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 14, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 15, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 16, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 17, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 18, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 19, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 20, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 21, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 22, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 23, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 24, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 25, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 26, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 27, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 28, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 29, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 30, start: "1", end: "2", size: "3", setby: 'ADMIN'},
        { name: 31, start: "1", end: "2", size: "3" , setby: 'ADMIN'}
      ];

      $scope.itemsPerPage = 10;
      $scope.currentPage = 1;
      $scope.archivedData = $scope.testdata;
      $scope.totalItems = $scope.archivedData.length

      $scope.hideData = function(index) {
        return parseInt(index / $scope.itemsPerPage) + 1 != $scope.currentPage;
      };
    }
  );