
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

angular.module('webraApp', ['ngRoute','header', 'footer', 'live', 'setup', 'test', 
  'webraApp.ip', 'webraApp.get_db', 'webraApp.set_db', 'webraApp.validate', 'webraApp.modal', 
  'webraApp.iecheck','webraApp.nfapi','webraApp.mjpeg','ngSanitize','angularFileUpload',
  'storage', 'webraApp.block','login', 'webraApp.language'])
  .config(function ($routeProvider, $logProvider, $httpProvider) {

    // This one is not exactly a good but its the only way to load routes asynchronously.
    window.routeProvider = $routeProvider;
    window.startHash = window.location.hash.substring(1);

    $routeProvider
      .when('/live', {
        templateUrl: 'views/pelco_live.html',
        controller: ''
      })
      
      .when('/admin', {
        templateUrl: 'views/archive.html',
        controller: ''
      })

      
      .when('/setup', {
        templateUrl: 'views/setting.html',
        controller: 'SetupCtrl'
      })
      
     .when('/setup/:category/:page', {
        templateUrl: 'views/setting.html',
        controller: 'SetupCtrl'
      })

      .when('/info', {
        templateUrl: 'views/info.html',
        controller: 'InfoCtrl'
      })

      .when('/help', {
        templateUrl: 'views/help.html',
        controller: 'HelpCtrl'
      })

      .when('/login', {
        templateUrl: 'views/login.html',
        controller: ''
      })

      .when('/passwdcg', {
        templateUrl: 'views/passwdcg.html',
        controller: ''
      })


      .otherwise({
        redirectTo: 'live'
      });


  })

  .run(function ($rootScope, $log) {
    $rootScope.$log = $log;
  })

  .controller('AppCtrl', function ($scope, $q,$routeParams, multiLanguage,$rootScope, $location) {
 
    $scope.route = 1;
    var s = 'appCtrl';
    var defer = $q.defer();

    defer.promise.then(function() {
    });

    defer.resolve();

    $scope.model = {
      message : 'this is my app!!'
    };
    $scope.layout_state = 1;

    //multi language.   

    $scope.setLanguage = function(){
      $scope.Lang = multiLanguage.getLanguage();
      console.log($scope.Lang);
    };
    $scope.setLanguage();  
  }).directive('focusOn', function() {
   return function(scope, elem, attr) {
      scope.$on('focusOn', function(e, name) {
        if(name === attr.focusOn) {
          elem[0].focus();
        }
      });
   };
}).factory('focus', function ($rootScope, $timeout) {
  return function(name) {
    $timeout(function (){
      $rootScope.$broadcast('focusOn', name);
    });
  }
});
