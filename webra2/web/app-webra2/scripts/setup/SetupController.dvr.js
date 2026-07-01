'use strict';

angular.module('webraApp')
  .controller('SetupCtrl', function ($scope, $routeParams) {
    $scope.setupPages = [
      {
        id : 'camera',
        text : 'CAMERA',
        submenu : [
          { text : 'CAMERA INSTALLATION', id : 'setup/camera/installation' },
          { text : 'CAMERA TITLE',        id : 'setup/camera/title' },
          { text : 'CAMERA SETUP',        id : 'setup/camera/camera' },
          { text : 'COVERT SETUP',        id : 'setup/camera/covert' },
          { text : 'MOTION SENSOR',       id : 'setup/camera/motion' },
          { text : 'PTZ SETUP',           id : 'setup/camera/ptz' },
          { text : 'PRIVACY MASK',        id : 'setup/camera/mask' },
          { text : 'INSTALLATION MODE',   id : 'setup/camera/installmode' }
        ]
      },
      {
        id : 'display',
        text : 'DISPLAY',
        submenu : [
          { text : 'OSD',       id : 'setup/display/osd' },
          { text : 'MONITOR',   id : 'setup/display/monitor' },
          { text : 'SEQUENCE',  id : 'setup/display/sequence' }
        ]
      },
      {
        id : 'audio',
        text : 'AUDIO',
        submenu : [
          { text : 'AUDIO',   id : 'setup/audio/audio' },
          { text : 'BUZZER',  id : 'setup/audio/buzzer' }
        ]
      },
      {
        id : 'user',
        text : 'USER',
        submenu : [
          { text : 'MANAGEMENT',      id : 'setup/user/management' },
          { text : 'GROUP AUTHORITY', id : 'setup/user/authority' }
        ]
      },
      {
        id : 'network',
        text : 'NETWORK',
        submenu : [
          { text : 'IP SETUP',        id : 'setup/network/ip' },
          { text : 'DDNS',            id : 'setup/network/ddns' },
          { text : 'EMAIL',           id : 'setup/network/email' },
          { text : 'NETWORK STATUS',  id : 'setup/network/status' },
          { text : 'SECURITY',        id : 'setup/network/security' }
        ]
      },
      {
        id : 'system',
        text : 'SYSTEM',
        submenu : [
          { text : 'DATE / TIME',         id : 'setup/system/datetime' },
          { text : 'SYSTEM MANAGEMENT',   id : 'setup/system/management' },
          { text : 'SYSTEM INFORMATION',  id : 'setup/system/information' },
          { text : 'CONTROL DEVICE',      id : 'setup/system/device' },
          { text : 'SECURITY',            id : 'setup/system/security' }
        ]
      },
      {
        id : 'storage',
        text : 'STORAGE',
        submenu : [
          { text : 'DISK INFORMATION',  id : 'setup/storage/information' },
          { text : 'DISK OPERATIONS',   id : 'setup/storage/operation' },
          { text : 'S.M.A.R.T SETUP',   id : 'setup/storage/smart' }
        ]
      },
      {
        id : 'event',
        text : 'EVENT',
        submenu : [
          { text : 'ALARM OUT',           id : 'setup/event/alarm_out' },
          { text : 'EVENT NOTIFICATION',  id : 'setup/event/notification' },
          { text : 'ALARM SENSOR',        id : 'setup/event/alarm_sensor' },
          { text : 'MOTION SENSOR',       id : 'setup/event/motion_sensor' },
          { text : 'VIDEO LOSS',          id : 'setup/event/vloss' },
          { text : 'SYSTEM EVENT',        id : 'setup/event/system' }
        ]
      },
      {
        id : 'record',
        text : 'RECORD',
        submenu : [
          { text : 'OPERATION MODE',        id : 'setup/record/mode' },
          { text : 'CONTINUOUS RECORDING',  id : 'setup/record/continuous' },
          { text : 'MOTION RECORDING',      id : 'setup/record/motion' },
          { text : 'ALARM RECORDING',       id : 'setup/record/alarm' },
          { text : 'PANIC RECORDING',       id : 'setup/record/panic' },
          { text : 'NETWORK STREAMING',     id : 'setup/record/streaming' }
        ]
      }
    ];

    if (!$scope.currentPageId) {

      if ($routeParams.category && $routeParams.page) {
        $scope.currentPageId = 'setup/' + $routeParams.category + '/' + $routeParams.page;
      } else {
        $scope.currentPageId = $scope.setupPages[0].submenu[0].id;
      }
    }

    $scope.activeNav = function (id) {
      var submenu = $scope.currentPageId.split('/')[1];
      if (id === submenu) {
        return 'in';
      } else {
        return '';
      }
    };

    $scope.clickedNav =function (id) {
      $scope.currentPageId = id;
    };

    $scope.getPageTitle = function () {
      var title = '',
          id = $scope.currentPageId;

      for (var i = 0; i < $scope.setupPages.length ; i += 1) {
        for (var j = 0; j < $scope.setupPages[i].submenu.length ; j += 1) {
          if ($scope.setupPages[i].submenu[j].id === id) {
            title = $scope.setupPages[i].submenu[j].text;
            break;
          }
        }
        if (title !== '') {
          break;
        }
      }
      return title;
    };

    $scope.init = function() {
    };
  });

