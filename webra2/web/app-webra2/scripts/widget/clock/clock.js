/*
 *  clock.js
 */

'use strict';

angular.module('webra.widget.tpls.clock', [
  'template/widget/clock.html'
  ]);

angular.module('webra.widget.clock', [
    'webra.widget.tpls.clock',
    'webra.module.timeService'
  ])

  //////////////////////////////////////////////////////////////////////////////
  //  Constants
  .constant('widgetClockConfig', {
  })

  //////////////////////////////////////////////////////////////////////////////
  // Rendering
  .controller('widgetClockCtrl',
      function ($scope, $rootScope, $attrs, $element, timeService) {

    var ngModelCtrl = { $setViewValue: angular.noop },
        self = this;

    $scope.date = timeService.toString();

    $scope.$on('webra:time:tick', function($event, _data) {
      $scope.date = timeService.toString();
    });

    ////////////////////////////////////////////////////////////////////////////
    // UI action
    $scope.btnClick = function($event) {
    };
  })

  //////////////////////////////////////////////////////////////////////////////
  // directive
  .directive('widgetClock',
    function (widgetClockConfig) {
    return {
      restrict: 'EA',
      controller: 'widgetClockCtrl',
      templateUrl: 'template/widget/clock.html',
      require: ['widgetClock', '?^ngModel'],
      replace: true,
      link: function(scope, element, attrs, ctrls) {
      }
    }
  });

////////////////////////////////////////////////////////////////////////////////
// timeline html template
angular.module("template/widget/clock.html", []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/clock.html",
    '<div class="widget-clock">{{date}}</div>\n' +
    '');
}]);

////////////////////////////////////////////////////////////////////////////////
