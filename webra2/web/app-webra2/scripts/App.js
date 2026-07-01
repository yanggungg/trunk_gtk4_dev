'use strict';

(function() {
  var nullFunction = function() {};

  if (!window.console) {
    window.console = {};
  }
  // union of Chrome, FF, IE, and Safari console methods
  var m = [
    'log', 'info', 'warn', 'error', 'debug', 'trace', 'dir', 'group',
    'groupCollapsed', 'groupEnd', 'time', 'timeEnd', 'profile', 'profileEnd',
    'dirxml', 'assert', 'count', 'markTimeline', 'timeStamp', 'clear'
  ];
  // define undefined methods as noops to prevent errors
  for (var i = 0; i < m.length; i++) {
    if (!window.console[m[i]]) {
      window.console[m[i]] = nullFunction;
    }
  }

})();

angular.module('webraApp', [
  'ngRoute',
  'ui.bootstrap',
  'ngSanitize',

  'webra.header',
  'webra.module.login',
  'webra.module.language',
  'webra.module.async',

  'webra.live',
  'webra.setup',
  'webra.search',
  'webra.archive',
  'webra.dashBoard',
  'webra.sessionsetup',
  'webra.ptz',
  'webra.test'
  /*
   * !important!
   * DO NOT inject dependency here.
   */
   ])
  .config(function ($routeProvider, $logProvider, $httpProvider) {

    // This one is not exactly a good but its the only way to load routes asynchronously.
    window.routeProvider = $routeProvider;
    window.startHash = window.location.hash.substring(1);
    $routeProvider
      .when('/live', {
        templateUrl: window.location.hash.indexOf("no_frame") > -1 ? 'views/setup/setup.html' : 'views/live/live.html',
        controller: window.location.hash.indexOf("no_frame") > -1 ? 'SetupCtrl' : 'LiveCtrl',
        redirectTo : window.location.hash.indexOf("no_frame") > -1 ? '/setup/camera/title?no_frame' : '/live'
      })

      .when('/login', {
        templateUrl: 'views/login.html',
        controller: 'LoginCtrl'
      })

      .when('/search', {
        templateUrl: 'views/search/search.html',
        controller: 'SearchCtrl'
      })

      .when('/search/:submenu', {
        templateUrl: 'views/search/search.html',
        controller: 'SearchCtrl'
      })

      .when('/archive', {
        templateUrl: 'views/archive/archive.html',
        controller: 'ArchiveCtrl'
      })

      .when('/archive/:submenu', {
        templateUrl: 'views/archive/archive.html',
        controller: 'ArchiveCtrl'
      })

      .when('/setup/:category/:page', {
        templateUrl: 'views/setup/setup.html',
        controller: 'SetupCtrl'
      })

      .when('/setup', {
        templateUrl: 'views/setup/setup.html',
        controller: 'SetupCtrl'
      })

      .when('/info', {
        templateUrl: 'views/info.html',
        controller: 'InfoCtrl'
      })

      .when('/test', {
        templateUrl: 'views/test.html',
        controller: 'TestCtrl'
      })

      .when('/sessionSetup', {
        templateUrl: 'views/sessionSetup.html',
        controller: 'SessionSetupCtrl'
      })

      .when('/dashboard', {
        templateUrl: 'views/dashboard/dashboard.html',
        controller: 'DashBoardCtrl'
      })

      .when('/ptz', {
        templateUrl: 'views/ptz/ptz.html',
        controller: 'PtzCtrl'
      })

      .when('/login', {
        templateUrl: 'views/login.html',
        controller: 'LoginCtrl'
      })

      .otherwise({
        redirectTo: 'live'
      });
      // $locationProvider.html5Mode(true);
  })

  .run(function ($rootScope, $log, infoModule, timeService, asyncModule, languageModule) {
    $rootScope.$on('$locationChangeStart', function (event) {
      // console.log('rootscope start locationchange');
      document.getElementsByClassName("modal-dialog").length>0 ? event.preventDefault() : {};
    });
    
    asyncModule.loadData('/cgi-bin/webra.fcgi?device', function(data) {
      infoModule.set_device_info(data);

      $rootScope.Vendor = infoModule.getVendorName();
      $rootScope.Model = infoModule.getModelName();
      $rootScope.MaxChannel = infoModule.getMaxChannel();
    });
    asyncModule.loadData('/cgi-bin/webra.fcgi?system/time', function(data) {
      timeService.initializeTime(data);
    });
    asyncModule.loadData('/cgi-bin/webra.fcgi?system/time/timezone/list', function(data) {
      timeService.initializeTimezoneList(data);
    });
    asyncModule.loadData('/cgi-bin/webra.fcgi?system/time/timezone/info', function(data) {
      timeService.initializeTimezoneInfo(data);
    });
    asyncModule.loadData('/cgi-bin/webra.fcgi?system/time/timezone/ax_info', function(data) {
      infoModule.setAxTimezoneInfo(data);
    });

    // session, language module 추가 예정.
    infoModule.init_device();

    // Set Language
    languageModule.init();
  })

  .controller('AppCtrl', [
    '$scope',
    function ($scope) {

    $scope.$on('$locationChangeStart', function(event) {
      $scope.$broadcast('ax_destroy');

      //delete activex.
      var activex = document.getElementById('ActivexPlayerObject');
      
      if (activex)
      {
        try {
          activex.parentNode.removeChild(activex);
          angular.element(activex).empty();
          activex.length = 0;
          activex.prototype = null;
          activex = null;
        }
        catch (e)
        {

        }
      }
    });

  }]);
