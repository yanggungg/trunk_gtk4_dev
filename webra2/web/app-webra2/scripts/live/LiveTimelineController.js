'use strict';

angular.module('webra.live.rightPanel.timeline', [
    'webra.module.time',
    'webra.modal.export',
    'webra.module.info',
    'webra.module.login',
    'webra.module.language',
    'webra.widget.timeline',
    'webra.widget.datepicker',
    'webra.module.browser',
    'ngResize'
  ])
  .controller('LiveRightTimelineCtrl',
    function ($scope, $rootScope, $location, $http, $routeParams, $element, $log, timeModule1, infoModule, loginModule, languageModule, browserModule, doubleLoginModule) {

      $scope.ch = infoModule.max_channel;
      $scope.mode = 'live';
      $scope.routeInfo = $routeParams;

      $scope.datepickerSize = 26; // pixel
      $scope.buttonsetSize = 26; // pixel

      $scope.datepickerStyle = {};
      $scope.timelineStyle = {};
      $scope.contextStyle = {};
      $scope.buttonsetStyle = {};

      $scope.datepickerTimeSetbyTimeline = false;
      $scope.datepickerFirstTime = true;
      $scope.isIE = browserModule.isIE();

      $scope.IEVersion = browserModule.getInternetExplorerVersion();
      //////////////////////////////////////////////////////////////////////////
      /// datepicker
      ///
      $scope.btnDatepicker = function($event) {
        $scope.datepickerOpened = !$scope.datepickerOpened;
      };

      //////////////////////////////////////////////////////////////////////////
      /// context
      $scope.context = {
        startTime : null,
        endTime : null,
        isOpen : false
      };

      $scope.contextToggled = function(open) {
        ////console.log('Dropdown is now: ', open);
      };

      $scope.contextEventSearch = function() {
        //console.log('event search');
        if(loginModule.pageAuthCheck("SEARCH")) {
          alert(languageModule.getString("No Permission!"));
          return;
        } else {
          $location.path('/search/event').search({
            "starttime" : $scope.sectionStartTime.getTime(),
            "endtime " : $scope.sectionEndTime.getTime()
          });
        }
      };

      $scope.contextExportTo = function() {
        //console.log('export to');
      };

      $scope.contextReserveData = function() {
        //console.log('reserve data');
      };
      //////////////////////////////////////////////////////////////////////////
      ///
      $scope.init = function() {
        $scope.timelineTime = new timeModule1();
      };

      $scope.$on('timeline/reload', function() {
        $scope.resizeElement();
      })

      $scope.resizeElement = function() {
        var canvasHeight, canvasWidth;
        var elementHeight = $element[0].offsetHeight;
        var elementWidth  = $element[0].offsetWidth;

        $scope.datepickerStyle = {
          height: $scope.datepickerSize + 'px',
          width: '100%'
        };

        $scope.buttonsetStyle = {
          height: $scope.buttonsetSize + 'px',
          width: '100%'
        };

        canvasHeight = elementHeight
                      - parseInt($scope.datepickerStyle.height)
                      - parseInt($scope.buttonsetStyle.height);
        canvasWidth = elementWidth;

        $scope.timelineStyle = {
          height: canvasHeight + 'px',
          width: canvasWidth + 'px'
        };

        $rootScope.$broadcast(
          'timeline:resized',
          canvasHeight,
          canvasWidth
        );
      };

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
            //console.log('error');
          });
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
        $scope.timelineTime = lastTime;
        //console.log($scope.timelineTime);
        $scope.mode = 'liveSearch';
      };
      //////////////////////////////////////////////////////////////////////////
      /// timeline callback

      $scope.timelineContextmenuClick = function (_data) {
        $scope.context.isOpen = !$scope.context.isOpen;
        $scope.context.startTime = _data.startTime.toString();
        $scope.context.endTime = _data.endTime.toString();
      };

      $scope.timelinePlaystickDclicked = function (_data) {
        (infoModule.getDoubleLogin() == true || infoModule.getLoginSearchArch() == true) ? doubleLoginModule.startCheck(_data.getTime(), 0, -1)
        : $rootScope.$broadcast('player:playback:play', _data.getTime(), 0, -1);
      };

      //////////////////////////////////////////////////////////////////////////
      /// button handler
      $scope.btnZoomOut = function() {
        $rootScope.$broadcast('timeline:zoomout');
      };

      $scope.btnZoomIn = function() {
        $rootScope.$broadcast('timeline:zoomin');
      };

      $scope.btnMoveUp = function() {
        $rootScope.$broadcast('timeline:moveup');
      };

      $scope.btnMoveDown = function() {
        $rootScope.$broadcast('timeline:movedown');
      };

      //////////////////////////////////////////////////////////////////////////
      /// event handler

      $scope.$on('datepicker:firstday', function() {
        $rootScope.$broadcast('timeline:zoomstep', 1);
        $scope.getFirstLastDate($scope.setDatepickerTimeCallback, 'first');
      });

      $scope.$on('datepicker:lastday', function() {
        $rootScope.$broadcast('timeline:zoomstep', 1);
        $scope.getFirstLastDate($scope.setDatepickerTimeCallback, 'last');
      });

      $scope.$on('datepicker:today', function() {
        $scope.timelineTime = new timeModule1();
      });

      $scope.$on('resize', function($event){
        $scope.resizeElement($event);
      });

      $scope.$on('timeline:initialized', function() {
        $scope.resizeElement();
        if ($scope.routeInfo.playback && loginModule.pageAuthCheck('SEARCH') == 0) {
          $scope.mode = 'playback';
          $scope.timelineTime = new timeModule1(parseInt($scope.routeInfo.playback));
          $scope.playstickTime = new timeModule1(parseInt($scope.routeInfo.playback));
        }
      });

      $scope.$watch('mode', function(newValue, oldValue) {
        if ($scope.datepickerOpened) {
          if (newValue == 'live') $scope.mode = 'liveSearch';
          if (newValue == 'playback') $scope.mode = 'playbackSearch';
        }
      });

      $scope.$watch('datepickerOpened', function(newValue, oldValue) {
        if (newValue) {
          if ($scope.mode == 'live') $scope.mode = 'liveSearch';
          if ($scope.mode == 'playback') $scope.mode = 'playbackSearch';
        }
      });

      //////////////////////////////////////////////////////////////////////////
      /// controller init & start
      $scope.init();
    }
  );
