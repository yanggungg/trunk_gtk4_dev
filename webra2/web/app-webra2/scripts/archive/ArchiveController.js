'use strict';

angular.module('webra.archive', [
  'webra.archive.new',
  'webra.archive.reservedData',
  'webra.archive.playback',
  'webra.archive.deviceSetup'
])
  .controller('ArchiveCtrl',
    function ($scope, $location, $log, $routeParams) {
      $scope.tabs = [
        {
          id: 'new',
          lang: 'NEW ARCHIVING',
          page: 'archive/new.html',
          active: true,
          disable: false
        },
        {
          id: 'reserved',
          lang: 'RESERVED DATA MANAGEMENT',
          page: 'archive/reservedData.html',
          active: false,
          disable: false
        },
        // {
        //   id: 'playback',
        //   lang: 'ARCHIVED DATA PLAYBACK',
        //   page: 'archive/playback.html',
        //   active: false,
        //   disable: false
        // },
        {
          id: 'devicesetup',
          lang: 'ARCHIVE DEVICES SETUP',
          page: 'archive/deviceSetup.html',
          active: false,
          disable: false
        }
      ];

      $scope.currArchivePage = $scope.tabs[0].page;

      $scope.init = function() {
        $scope.route();
      };

      $scope.route = function() {
        var routeTab = null;
        if ($routeParams.submenu) {
          for (var i in $scope.tabs) {
            if ($scope.tabs[i].id == $routeParams.submenu) {
              routeTab = i;
              break;
            }
          }

          if (routeTab != null) {
            $scope.currArchivePage = $scope.tabs[routeTab].page;
            $scope.tabs[routeTab].active = true;
          } else {
            $location.path('archive/' + $scope.tabs[0].id);
          }
        }
      };

      $scope. selectTab = function(id) {
        $location.path('archive/' + id);
      };

      $scope.init();
    }
  );
