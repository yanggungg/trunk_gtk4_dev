'use strict';

angular.module('live.rightPanel', [
    'live.rightPanel.timeline',
    'live.rightPanel.eventLog',
    'live.rightPanel.eventStatus',
    'live.rightPanel.systemStatus'
  ])
  .controller('LiveRightCtrl',
    function ($scope, $rootScope, $routeParams, $log) {

      $scope.tabs = [
        { id: 'timeline',     url:'views/live/timeline.html' },
        { id: 'eventLog',     url:'views/live/eventLog.html' },
        { id: 'eventStatus',  url:'views/live/eventStatus.html' },
        { id: 'systemStatus', url:'views/live/systemStatus.html' }
      ];
      $scope.currTab = $scope.tabs[0];

    }
  );