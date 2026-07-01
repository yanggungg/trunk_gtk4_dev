'use strict';

angular.module('webra.search.time', [
    'webra.module.time',
    'webra.module.info',
    'webra.widget.timeline',
    'webra.widget.datepicker',
    'webra.widget.timepicker',
    'webra.module.doublelogin',
    'ngResize'
  ])
  .controller('SearchTimeCtrl',
    function ($scope, $rootScope, $routeParams, $http, $location, infoModule, timeModule1, doubleLoginModule) {

      $scope.previewTime = "";

      $scope.init = function() {
        doubleLoginModule.startCheck();

        if( infoModule.vendor == 'DAYOU' ){
          $scope.sq_alarm = {"background-color":'#ffff00'};
          $scope.sq_motion = {"background-color":'#ff64ff'};
          $scope.sq_continuous = {"background-color":'#0000ff'}; 
          $scope.sq_panic = {"background-color":'#ff0000'}; 
          $scope.sq_prerecording = {"background-color":'#00ff00'}; 
        }

        var lastTime = new timeModule1();

        lastTime.localHours(23, 59, 59);
        $scope.ch = infoModule.max_channel;
        $scope.mode = 'liveSearch';
        $scope.searchTime = lastTime;
        $scope.isOpenPlaystickTimepicker = false;
        $scope.currentCh = 0;

        $scope.showMeridian = infoModule.time_format==1?true:false;
        $rootScope.$broadcast('player:changeChannel', $scope.currentCh);
      };

      $scope.resizeElement = function() {
        $rootScope.$broadcast(
          'timeline:resized'
        );
      };

      $scope.setCurrentCh = function(){
        $rootScope.$broadcast('player:changeChannel', $scope.currentCh);
      }

      $scope.getFirstLastDate = function(callback, options) {
        $http.post('/cgi-bin/webra.fcgi?record/firstlastdate', null)
          .success(function(data, status, headers, conf) {
            if (data.status == 200) {
              if (angular.isFunction(callback) == true) {
                callback(data.data.firstlastdate, options);
              }
            }
          })
          .error(function (data, status, headers, config) {
//            console.log('error');
          });
      };

      $scope.setPlaystick = function(timestamp) {
        $scope.playstickTime = new timeModule1(timestamp.last_date);
      };

      $scope.setDatepickerTimeCallback = function(timestamp, options) {
        switch(options) {
          case 'first':
            $scope.playstickTime = new timeModule1(timestamp.first_date);
            break;
          case 'last':
            $scope.playstickTime = new timeModule1(timestamp.last_date);
            break;

          default:
            break;
        }

        var lastTime = new timeModule1($scope.playstickTime);
        lastTime.localHours(23, 59, 59);
        $scope.searchTime = lastTime;
      };

      $scope.playback = function() {
        $location.path('/live').search({"playback" : $scope.playstickTime.getTime()});
      };

      //////////////////////////////////////////////////////////////////////////
      /// timeline callback

      $scope.timelinePlaystickDclicked = function (_data) {
        $scope.playback();
      };

      //////////////////////////////////////////////////////////////////////////
      /// button handler
      $scope.btnCalendarFirst = function() {
        $scope.getFirstLastDate($scope.setDatepickerTimeCallback, 'first');
      };

      $scope.btnCalendarLast = function() {
        $scope.getFirstLastDate($scope.setDatepickerTimeCallback, 'last');
      };
      
      $scope.btnCalendarToday = function() {
        $scope.searchTime = new timeModule1();
      };

      $scope.btnRefresh = function() {
        $rootScope.$broadcast('timeline:refresh');
      };

      $scope.btnZoomOut = function() {
        $rootScope.$broadcast('timeline:zoomout');
      };

      $scope.btnZoomIn = function() {
        $rootScope.$broadcast('timeline:zoomin');
      };

      $scope.btnMoveLeft = function() {
        $rootScope.$broadcast('timeline:movedown');
      };

      $scope.btnMoveRight = function() {
        $rootScope.$broadcast('timeline:moveup');
      };

      $scope.btnPlayback = function() {
        $scope.playback();
      };
      
      $scope.margin_label = {"margin-top" : '0px'};
      $scope.$watch('isOpenPlaystickTimepicker', function(newValue, oldValue) {
        if($scope.isOpenPlaystickTimepicker) {
          $scope.margin_label = {"margin-top" : '200px'};
        } else {
          $scope.margin_label = {"margin-top" : '0px'};
        }
      });

      $scope.openPlaystickTimepicker = function() {
        $scope.isOpenPlaystickTimepicker = true;
      };

      //////////////////////////////////////////////////////////////////////////
      /// event handler
      $scope.$on('resize', function($event){
        $scope.resizeElement($event);
      });

      $scope.$on('timeline:initialized', function() {
        $scope.getFirstLastDate($scope.setPlaystick);
      });

      $scope.$on('player:current:time', function($event, _time) {
        $scope.previewTime = new timeModule1(_time.time);
      });

      $scope.$watch('playstickTime', function(newValue, oldValue) {

        if (typeof newValue != 'undefined') {
          newValue = new timeModule1(newValue);
          $rootScope.$broadcast('player:playback:play', newValue.getTime(), 0, $scope.currentCh);
        }

      })

      //////////////////////////////////////////////////////////////////////////
      /// controller init & start
      $scope.init();
    }
  );
