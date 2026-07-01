'use strict';

angular.module('test', [/*'setup.service',*/])
  .controller('TestCtrl', function ($scope, $routeParams) {
    $scope.testPages = [
      {'text': 'Test bootstrap', 'href': '#test/testBootstrap'},
      {'text': 'Test AngularJS', 'href': '#test/testAngular'},
      {'text': 'previous page', 'href': '#'}
    ];

    $scope.bootstrapTestList = [
      {'text': 'Scaffolding', 'href': 'test/testBootstrap/scaffolding'}
    ];

    console.log('test.js : ' + $routeParams.testId);
  })
  .factory('Data', function() {
    return {message: 'this is test msg'};
  })
  .controller('FirstCtrl', function ($scope, Data, $http) {

    $scope.query = '';
    $scope.query_return = '';
    $scope.headers = '';
    $scope.status = '';
    $scope.config = '';
    $scope.testString = '';
    $scope.testJson = {};
    $scope.testJson['sys.test.int'] = '0';
    $scope.testJson['sys.test.uint'] = '1';
    $scope.testJson['sys.test.int'] ='-1';
    $scope.testJson['sys.test.string'] = 'test';

    // TODO: 페이지 블록
    // $scope.data = HttpService.get($scope.action.get)
    //   .then($scope.handleLoadDataSuccess, $scope.handleLoadDataError);

    $scope.click_get = function() {
      var fcgi = "/cgi/q.fcgi"; 
      if ($scope.query == 'undefined') return;
      $http({method: 'GET', url: fcgi + '?' + $scope.query}).
      success(function(data, status, headers, config) {
        $scope.query_return = data;
        $scope.status = status;
        $scope.headers = headers()['content-type'];
        $scope.config = config.method;
      }).
      error(function(data, status, headers, config) {
        $scope.query_return = data || "Request failed";
        $scope.status = status;
        $scope.headers = headers()['content-type'];
        $scope.config = config.method;
      });
    };

    $scope.click_post = function() {
      var fcgi = "/cgi/q.fcgi"; 
      if ($scope.query == 'undefined') return;
      $http({method: 'POST', url: fcgi + '?' + $scope.query}).
      success(function(data, status, headers, config) {
        $scope.query_return = data;
        $scope.status = status;
        $scope.headers = headers()['content-type'];
        $scope.config = config.method;
      }).
      error(function(data, status, headers, config) {
        $scope.query_return = data || "Request failed";
        $scope.status = status;
        $scope.headers = headers()['content-type'];
        $scope.config = config.method;
      });
    };
















  })
  .controller('SecondCtrl', function ($scope, Data) {
    $scope.data = Data;
    $scope.number = 1;

    $scope.addNumber = function() {
      $scope.number++;
    };

    $scope.reversedMessage = function(message) {
      return message.split('').reverse().join('');
    };
  })
  .filter('reverse', function() {
    return function(text) {
      return text.split('').reverse().join('');
    };
  })
  .directive('myCurrentTime', function($timeout, dateFilter) {
    // return the directive link function. (compile function not needed)
    return function(scope, element, attrs) {
      var format,  // date format
          timeoutId; // timeoutId, so that we can cancel the time updates

      // used to update the UI
      function updateTime() {
        element.text(dateFilter(new Date(), format));
      }

      // watch the expression, and update the UI on change.
      scope.$watch(attrs.myCurrentTime, function(value) {
        format = value;
        updateTime();
      });

      // schedule update in one second
      function updateLater() {
        // save the timeoutId for canceling
        timeoutId = $timeout(function() {
          updateTime(); // update DOM
          updateLater(); // schedule another update
        }, 1000);
      }

      // listen on DOM destroy (removal) event, and cancel the next UI update
      // to prevent updating time after the DOM element was removed.
      element.bind('$destroy', function() {
        $timeout.cancel(timeoutId);
      });

      updateLater(); // kick off the UI update process.
    };
  })
  .directive('enter', function() {
    return function(scope, element, attrs) {
      element.bind('mouseenter', function() {
        console.log('enter!');
        element.addClass(attrs.enter);
      });
    };
  })
  .directive('leave', function() {
    return function(scope, element, attrs) {
      element.bind('mouseleave', function() {
        console.log('leave!');
        element.removeClass(attrs.enter);
      });
    };
  })
  .directive('addnum', function() {
    return function(scope, element, attrs) {
      element.bind('mouseleave', function() {
        console.log('1');
        scope.$apply(attrs.addnum);
      });
    };
  })
  .directive('hero1', function() {
    return {
      restrict: 'E',
      scope:{},
      controller: function ($scope) {
        $scope.abilities = [];
        this.addStrength = function () {
          $scope.abilities.push('strength');
        };

        this.addSpeed = function () {
          $scope.abilities.push('speed');
        };

        this.addFlight = function () {
          $scope.abilities.push('flight');
        };
      },
      link: function(scope, element) {
        element.bind('mouseenter', function() {
          console.log(scope.abilities);
        });
      }
    };
  })
  .directive('strength', function() {
    return {
      require: 'hero1',
      link: function(scope, element, attrs, heroCtrl) {
        heroCtrl.addStrength();
      }
    };
  })
  .directive('speed', function() {
    return {
      require: 'hero1',
      link: function(scope, element, attrs, heroCtrl) {
        heroCtrl.addSpeed();
      }
    };
  })
  .directive('flight', function() {
    return {
      require: 'hero1',
      link: function(scope, element, attrs, heroCtrl) {
        heroCtrl.addFlight();
      }
    };
  });
