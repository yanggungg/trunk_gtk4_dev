'use strict';

// overwrite & customize timepicker.
// use webra custom time object instead of javascript date object.

angular.module('webra.widget.tpls.timepicker', [
  'template/widget/timepicker.html',
  "template/widget/timepicker_popup.html"
]);

angular.module('webra.widget.timepicker', [
  'webra.module.timeService',
  'webra.module.time',
  'webra.widget.tpls.timepicker',
  'ngResize'
])

.constant('webraTimepickerConfig', {
  yearStep: 1,
  monthStep: 1,
  dateStep: 1,
  hourStep: 1,
  minuteStep: 1,
  secondStep: 1,
  showMeridian: true,
  meridians: null,
  readonlyInput: false,
  mousewheel: true,
  showDate: false, // added feature
  showTime: true,  // added feature
  isGmtOnly: false
})

.controller('webraTimepickerController',
  function($scope, $attrs, $parse, $log, $locale, $timeout, webraTimepickerConfig, timeService, timeModule1) {

    var self = this,
        selected = new timeModule1(),
        ngModelCtrl = { $setViewValue: angular.noop }, // nullModelCtrl
        meridians = angular.isDefined($attrs.meridians) ? $scope.$parent.$eval($attrs.meridians) : webraTimepickerConfig.meridians || $locale.DATETIME_FORMATS.AMPMS,
        showDate = angular.isDefined($attrs.showDate) ? $scope.$parent.$eval($attrs.showDate) : webraTimepickerConfig.showDate,
        showTime = angular.isDefined($attrs.showTime) ? $scope.$parent.$eval($attrs.showTime) : webraTimepickerConfig.showTime,
        isGmtOnly = angular.isDefined($attrs.isGmtOnly) ? $scope.$parent.$eval($attrs.isGmtOnly) : webraTimepickerConfig.isGmtOnly;

    var minDate = new timeModule1(timeService.minTime()),
        maxDate = new timeModule1(timeService.maxTime());

    this.init = function( ngModelCtrl_, inputs ) {
      ngModelCtrl = ngModelCtrl_;
      ngModelCtrl.$render = this.render;

      var yearInputEl = inputs.eq(0),
          monthInputEl = inputs.eq(1),
          dateInputEl = inputs.eq(2),
          hoursInputEl = inputs.eq(3),
          minutesInputEl = inputs.eq(4),
          secondsInputEl = inputs.eq(5);

      var mousewheel = angular.isDefined($attrs.mousewheel) ? $scope.$parent.$eval($attrs.mousewheel) : webraTimepickerConfig.mousewheel;
      if ( mousewheel ) {
        this.setupMousewheelEvents( yearInputEl, monthInputEl, dateInputEl, hoursInputEl, minutesInputEl, secondsInputEl );
      }

      $scope.readonlyInput = angular.isDefined($attrs.readonlyInput) ? $scope.$parent.$eval($attrs.readonlyInput) : webraTimepickerConfig.readonlyInput;
      this.setupInputEvents( yearInputEl, monthInputEl, dateInputEl, hoursInputEl, minutesInputEl, secondsInputEl );
    };

    var yearStep = webraTimepickerConfig.yearStep;
    if ($attrs.yearStep) {
      $scope.$parent.$watch($parse($attrs.yearStep), function(value) {
        yearStep = parseInt(value, 10);
      });
    }

    var monthStep = webraTimepickerConfig.monthStep;
    if ($attrs.monthStep) {
      $scope.$parent.$watch($parse($attrs.monthStep), function(value) {
        monthStep = parseInt(value, 10);
      });
    }

    var dateStep = webraTimepickerConfig.dateStep;
    if ($attrs.dateStep) {
      $scope.$parent.$watch($parse($attrs.dateStep), function(value) {
        dateStep = parseInt(value, 10);
      });
    }

    var hourStep = webraTimepickerConfig.hourStep;
    if ($attrs.hourStep) {
      $scope.$parent.$watch($parse($attrs.hourStep), function(value) {
        hourStep = parseInt(value, 10);
      });
    }

    var minuteStep = webraTimepickerConfig.minuteStep;
    if ($attrs.minuteStep) {
      $scope.$parent.$watch($parse($attrs.minuteStep), function(value) {
        minuteStep = parseInt(value, 10);
      });
    }

    var secondStep = webraTimepickerConfig.secondStep;
    if ($attrs.secondStep) {
      $scope.$parent.$watch($parse($attrs.secondStep), function(value) {
        secondStep = parseInt(value, 10);
      });
    }

    $scope.showDate = webraTimepickerConfig.showDate;
    if ($attrs.showDate) {
      $scope.$parent.$watch($parse($attrs.showDate), function(value) {
        $scope.showDate = !!value;
      });
    }

    $scope.showTime = webraTimepickerConfig.showTime;
    if ($attrs.showTime) {
      $scope.$parent.$watch($parse($attrs.showTime), function(value) {
        $scope.showTime = !!value;
      });
    }

    $scope.isGmtOnly = webraTimepickerConfig.isGmtOnly;
    if ($attrs.isGmtOnly) {
      $scope.$parent.$watch($parse($attrs.isGmtOnly), function(value) {
        $scope.isGmtOnly = !!value;
      });
    }

    // 12H / 24H mode
    //$scope.showMeridian = webraTimepickerConfig.showMeridian;
    $scope.showMeridian = timeService.timeFormat().indexOf('a') >= 0 ? true : false;

    if ($attrs.showMeridian) {
      $scope.$parent.$watch($parse($attrs.showMeridian), function(value) {
        $scope.showMeridian = !!value;

        if ( ngModelCtrl.$error.time ) {
          // Evaluate from template
          var hours = getHoursFromTemplate(), minutes = getMinutesFromTemplate(), minutes = getSecondsFromTemplate();
          if (angular.isDefined( hours ) && angular.isDefined( minutes ) && angular.isDefined( seconds )) {
            if(isGmtOnly) {
              selected.utcHours( hours );
            } else {
              selected.localHours( hours );
            }
            refresh();
          }
        } else {
          updateTemplate();
        }
      });
    }

    function getYearFromTemplate ( ) {
      var year = parseInt( $scope.year, 10 );
      return ( year >= minDate.localYear() && year < maxDate.localYear() ) ? year : undefined;
    }

    function getMonthFromTemplate ( ) {
      var month = parseInt( $scope.month, 10 ) - 1;
      return ( month >= 0 && month <= 11 ) ? month : undefined;
    }

    function getDateFromTemplate ( ) {
      var date = parseInt( $scope.date, 10 );
      return ( date >= 1 && date <= 31 ) ? date : undefined;
    }

    // Get $scope.hours in 24H mode if valid
    function getHoursFromTemplate ( ) {
      var hours = parseInt( $scope.hours, 10 );
      var valid = ( $scope.showMeridian ) ? (hours > 0 && hours < 13) : (hours >= 0 && hours < 24);
      if ( !valid ) {
        return undefined;
      }

      if ( $scope.showMeridian ) {
        if ( hours === 12 ) {
          hours = 0;
        }
        if ( $scope.meridian === meridians[1] ) {
          hours = hours + 12;
        }
      }
      return hours;
    }

    function getMinutesFromTemplate() {
      var minutes = parseInt($scope.minutes, 10);
      return ( minutes >= 0 && minutes < 60 ) ? minutes : undefined;
    }

    function getSecondsFromTemplate() {
      var seconds = parseInt($scope.seconds, 10);
      return ( seconds >= 0 && seconds < 60 ) ? seconds : undefined;
    }

    function pad( value ) {
      return ( angular.isDefined(value) && value.toString().length < 2 ) ? '0' + value : value;
    }

    // Respond on mousewheel spin
    this.setupMousewheelEvents = function( yearInputEl, monthInputEl, dateInputEl, hoursInputEl, minutesInputEl, secondsInputEl ) {
      var isScrollingUp = function(e) {
        if (e.originalEvent) {
          e = e.originalEvent;
        }
        //pick correct delta variable depending on event
        var delta = (e.wheelDelta) ? e.wheelDelta : -e.deltaY;
        return (e.detail || delta > 0);
      };

      yearInputEl.bind('mousewheel wheel', function(e) {
        $scope.$apply( (isScrollingUp(e)) ? $scope.incrementYear() : $scope.decrementYear() );
        e.preventDefault();
      });

      monthInputEl.bind('mousewheel wheel', function(e) {
        $scope.$apply( (isScrollingUp(e)) ? $scope.incrementMonth() : $scope.decrementMonth() );
        e.preventDefault();
      });

      dateInputEl.bind('mousewheel wheel', function(e) {
        $scope.$apply( (isScrollingUp(e)) ? $scope.incrementDate() : $scope.decrementDate() );
        e.preventDefault();
      });

      hoursInputEl.bind('mousewheel wheel', function(e) {
        $scope.$apply( (isScrollingUp(e)) ? $scope.incrementHours() : $scope.decrementHours() );
        e.preventDefault();
      });

      minutesInputEl.bind('mousewheel wheel', function(e) {
        $scope.$apply( (isScrollingUp(e)) ? $scope.incrementMinutes() : $scope.decrementMinutes() );
        e.preventDefault();
      });

      secondsInputEl.bind('mousewheel wheel', function(e) {
        $scope.$apply( (isScrollingUp(e)) ? $scope.incrementSeconds() : $scope.decrementSeconds() );
        e.preventDefault();
      });
    };

    this.setupInputEvents = function( yearInputEl, monthInputEl, dateInputEl, hoursInputEl, minutesInputEl, secondsInputEl) {
      if ( $scope.readonlyInput ) {
        $scope.updateYear = angular.noop;
        $scope.updateMonth = angular.noop;
        $scope.updateHours = angular.noop;
        $scope.updateHours = angular.noop;
        $scope.updateMinutes = angular.noop;
        $scope.updateSeconds = angular.noop;
        return;
      }

      var invalidate = function( invalidYear, invalidMonth, invalidDate, invalidHours, invalidMinutes, invalidSeconds) {
        ngModelCtrl.$setViewValue( null );
        ngModelCtrl.$setValidity('time', false);
        if (angular.isDefined(invalidYear)) {
          $scope.invalidYear = invalidYear;
        }
        if (angular.isDefined(invalidMonth)) {
          $scope.invalidMonth = invalidMonth;
        }
        if (angular.isDefined(invalidDate)) {
          $scope.invalidDate = invalidDate;
        }
        if (angular.isDefined(invalidHours)) {
          $scope.invalidHours = invalidHours;
        }
        if (angular.isDefined(invalidMinutes)) {
          $scope.invalidMinutes = invalidMinutes;
        }
        if (angular.isDefined(invalidSeconds)) {
          $scope.invalidSeconds = invalidSeconds;
        }
      };

      $scope.updateYear = function() {
        var year = getYearFromTemplate();

        if ( angular.isDefined(year) ) {
          if(isGmtOnly) {
            selected.utcYear( year );
          } else {
            selected.localYear( year );
          }
          refresh( 'y' );
        } else {
          invalidate(true);
        }
      };

      yearInputEl.bind('blur', function(e) {
        if ( !$scope.invalidYear && $scope.year < 10) {
          $scope.$apply( function() {
            $scope.year = pad( $scope.year );
          });
        }
      });

      $scope.updateMonth = function() {
        var month = getMonthFromTemplate();

        if ( angular.isDefined(month) ) {
          if(isGmtOnly) {
            selected.utcMonth(month);
          } else {
            selected.localMonth( month );
          }
          refresh( 'm' );
        } else {
          invalidate(true);
        }
      };

      monthInputEl.bind('blur', function(e) {
        if ( !$scope.invalidMonth && $scope.month < 10) {
          $scope.$apply( function() {
            $scope.month = pad( $scope.month );
          });
        }
      });

      $scope.updateDate = function() {
        var date = getDateFromTemplate();

        if ( angular.isDefined(date) ) {
          if(isGmtOnly) {
            selected.utcDate(date);
          } else {
            selected.localDate( date );
          }
          refresh( 'd' );
        } else {
          invalidate(true);
        }
      };

      dateInputEl.bind('blur', function(e) {
        if ( !$scope.invalidDate && $scope.date < 10) {
          $scope.$apply( function() {
            $scope.date = pad( $scope.date );
          });
        }
      });

      $scope.updateHours = function() {
        var hours = getHoursFromTemplate();

        if ( angular.isDefined(hours) ) {
          if(isGmtOnly) {
            selected.utcHours( hours );
          } else {
            selected.localHours( hours );
          }
          refresh( 'h' );
        } else {
          invalidate(true);
        }
      };

      hoursInputEl.bind('blur', function(e) {
        if ( !$scope.invalidHours && $scope.hours < 10) {
          $scope.$apply( function() {
            $scope.hours = pad( $scope.hours );
          });
        }
      });

      $scope.updateMinutes = function() {
        var minutes = getMinutesFromTemplate();

        if ( angular.isDefined(minutes) ) {
          if(isGmtOnly) {
            selected.utcMinutes( minutes );
          } else {
            selected.localMinutes( minutes );
          }
          refresh( 'm' );
        } else {
          invalidate(undefined, true);
        }
      };

      minutesInputEl.bind('blur', function(e) {
        if ( !$scope.invalidMinutes && $scope.minutes < 10 ) {
          $scope.$apply( function() {
            $scope.minutes = pad( $scope.minutes );
          });
        }
      });
    };

    $scope.updateSeconds = function() {
      var seconds = getSecondsFromTemplate();

      if ( angular.isDefined(seconds) ) {
        if(isGmtOnly) {
          selected.utcSeconds( seconds );
        } else {
          selected.localSeconds( seconds );
        }
        refresh( 's' );
      } else {
        invalidate(undefined, undefined, true);
      }
    };

    this.render = function() {
      var date = ngModelCtrl.$modelValue ? new timeModule1( ngModelCtrl.$modelValue ) : null;

      if ( isNaN(date) ) {
        ngModelCtrl.$setValidity('time', false);
        $log.error('Timepicker directive: "ng-model" value must be a Date object, a number of milliseconds since 01.01.1970 or a string representing an RFC2822 or ISO 8601 date.');
      } else {
        if ( date ) {
          selected = date;
        }
        makeValid();
        updateTemplate();
      }
    };

    // Call internally when we know that model is valid.
    function refresh( keyboardChange ) {
      if (selected.valueOf() < minDate.valueOf()) selected = new timeModule1(timeService.minTime());
      if (maxDate.valueOf() < selected.valueOf()) selected = new timeModule1(timeService.maxTime());
      makeValid();
      ngModelCtrl.$setViewValue( new timeModule1(selected) );
      updateTemplate( keyboardChange );
    }

    function makeValid() {
      ngModelCtrl.$setValidity('time', true);
      $scope.invalidHours = false;
      $scope.invalidMonth = false;
      $scope.invalidDate = false;
      $scope.invalidHours = false;
      $scope.invalidMinutes = false;
      $scope.invalidSeconds = false;
    }

    function updateTemplate( keyboardChange ) {
      var year = selected.localYear(),
          month = selected.localMonth(),
          date = selected.localDate(),
          hours = selected.localHours(),
          minutes = selected.localMinutes(),
          seconds = selected.localSeconds();

      if(isGmtOnly) {
        year = selected.utcYear();
        month = selected.utcMonth();
        date = selected.utcDate();
        hours = selected.utcHours();
        minutes = selected.utcMinutes();
        seconds = selected.utcSeconds();
      }

      if ( $scope.showMeridian ) {
        hours = ( hours === 0 || hours === 12 ) ? 12 : hours % 12; // Convert 24 to 12 hour system
      }

      $scope.year = keyboardChange === 'y' ? year : pad(year);
      $scope.month = keyboardChange === 'M' ? month + 1 : pad(month + 1);
      $scope.date = keyboardChange === 'd' ? date : pad(date);
      $scope.hours = keyboardChange === 'h' ? hours : pad(hours);
      $scope.minutes = keyboardChange === 'm' ? minutes : pad(minutes);
      $scope.seconds = keyboardChange === 's' ? seconds : pad(seconds);
      $scope.meridian = selected.localHours() < 12 ? meridians[0] : meridians[1];
    }

    function addYear( year ) {
      if(isGmtOnly) {
        selected.utcYear(selected.utcYear() + year);
      } else {
        selected.localYear(selected.localYear() + year);
      }
      refresh();
    }

    function addMonth( month ) {
      if(isGmtOnly) {
        selected.utcMonth(selected.utcMonth() + month);
      } else {
        selected.localMonth(selected.localMonth() + month);
      }
      refresh();
    }

    function addDate( date ) {
      if(isGmtOnly) {
        selected.utcDate(selected.utcDate() + date);
      } else {
        selected.localDate(selected.localDate() + date);
      }
      refresh();
    }

    function addMinutes( minutes ) {
      if(isGmtOnly) {
        selected.utcMinutes(selected.utcMinutes() + minutes);
      } else {
        selected.localMinutes(selected.localMinutes() + minutes);
      }
      refresh();
    }

    function addSeconds( seconds ) {
      if(isGmtOnly) {
        selected.utcSeconds(selected.utcSeconds() + seconds);
      } else {
        selected.localSeconds(selected.localSeconds() + seconds);
      }
      refresh();
    }

    $scope.incrementYear = function() {
      addYear( yearStep );
    };
    $scope.decrementYear = function() {
      addYear( - yearStep );
    };
    $scope.incrementMonth = function() {
      addMonth( monthStep );
    };
    $scope.decrementMonth = function() {
      addMonth( - monthStep );
    };
    $scope.incrementDate = function() {
      addDate( dateStep );
    };
    $scope.decrementDate = function() {
      addDate( - dateStep );
    };

    $scope.incrementHours = function() {
      addMinutes( hourStep * 60 );
    };
    $scope.decrementHours = function() {
      addMinutes( - hourStep * 60 );
    };
    $scope.incrementMinutes = function() {
      addMinutes( minuteStep );
    };
    $scope.decrementMinutes = function() {
      addMinutes( - minuteStep );
    };
    $scope.incrementSeconds = function() {
      addSeconds( secondStep );
    };
    $scope.decrementSeconds = function() {
      addSeconds( - secondStep );
    };
    $scope.toggleMeridian = function() {
      addMinutes( 12 * 60 * (( selected.localHours() < 12 ) ? 1 : -1) );
    };

    $scope.$on('webra:time:timeformat', function($event, data) {
      $scope.showMeridian = data.timeFormat.indexOf('a') >= 0 ? true : false;
      refresh();
    });
  }
)

.directive('webraTimePicker', function () {
  return {
    restrict: 'EA',
    require: ['webraTimePicker', '?^ngModel'],
    controller:'webraTimepickerController',
    replace: true,
    scope: {},
    templateUrl: 'template/widget/timepicker.html',
    link: function(scope, element, attrs, ctrls) {
      var timepickerCtrl = ctrls[0], ngModelCtrl = ctrls[1];

      if ( ngModelCtrl ) {
        timepickerCtrl.init( ngModelCtrl, element.find('input') );
      }
    }
  };
});

////////////////////////////////////////////////////////////////////////////////
// html template
angular.module('template/widget/timepicker.html', []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/timepicker.html",
    " <table>\n" +
    "   <tbody>\n" +
    "     <tr class=\"text-center\">\n" +
    "       <td ng-show=\"showDate\"><span class=\"\">{{'YEAR'|translate}}</span></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showDate\"><span class=\"\">{{'MON'|translate}}</span></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showDate\"><span class=\"\">{{'DAY'|translate}}</span></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><span class=\"\">{{'HOUR'|translate}}</span></td>\n" +
    "       <td ng-show=\"showTime\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><span class=\"\">{{'MIN'|translate}}</span></td>\n" +
    "       <td ng-show=\"showTime\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><span class=\"\">{{'SEC'|translate}}</span></td>\n" +
    "       <td ng-show=\"showTime && showMeridian\"></td>\n" +
    "     </tr>\n" +
    "     <tr class=\"text-center\">\n" +
    "       <td ng-show=\"showDate\"><a ng-click=\"incrementYear()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-up\"></span></a></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showDate\"><a ng-click=\"incrementMonth()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-up\"></span></a></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showDate\"><a ng-click=\"incrementDate()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-up\"></span></a></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><a ng-click=\"incrementHours()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-up\"></span></a></td>\n" +
    "       <td ng-show=\"showTime\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><a ng-click=\"incrementMinutes()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-up\"></span></a></td>\n" +
    "       <td ng-show=\"showTime\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><a ng-click=\"incrementSeconds()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-up\"></span></a></td>\n" +
    "       <td ng-show=\"showTime && showMeridian\"></td>\n" +
    "     </tr>\n" +
    "     <tr>\n" +
    "       <td ng-show=\"showDate\" style=\"width:60px;\" class=\"form-group\" ng-class=\"{'has-error': invalidYear}\">\n" +
    "         <input type=\"text\" style=\"width:80px\" ng-model=\"year\" ng-change=\"updateYear()\" class=\"form-control text-center\" ng-mousewheel=\"incrementYear()\" ng-readonly=\"readonlyInput\" maxlength=\"4\" disabled>\n" +
    "       </td>\n" +
    "       <td ng-show=\"showDate\">/</td>\n" +
    "       <td ng-show=\"showDate\" style=\"width:50px;\" class=\"form-group\" ng-class=\"{'has-error': invalidMonth}\">\n" +
    "         <input type=\"text\" style=\"width:80px\" ng-model=\"month\" ng-change=\"updateMonth()\" class=\"form-control text-center\" ng-mousewheel=\"incrementMonth()\" ng-readonly=\"readonlyInput\" maxlength=\"2\" disabled>\n" +
    "       </td>\n" +
    "       <td ng-show=\"showDate\">/</td>\n" +
    "       <td ng-show=\"showDate\" style=\"width:50px;\" class=\"form-group\" ng-class=\"{'has-error': invalidDate}\">\n" +
    "         <input type=\"text\" style=\"width:80px\" ng-model=\"date\" ng-change=\"updateDate()\" class=\"form-control text-center\" ng-mousewheel=\"incrementDate()\" ng-readonly=\"readonlyInput\" maxlength=\"2\" disabled>\n" +
    "       </td>\n" +
    "       <td ng-show=\"showDate\"></td>\n" +
    "       <td ng-show=\"showTime\" style=\"width:50px;\" class=\"form-group\" ng-class=\"{'has-error': invalidHours}\">\n" +
    "         <input type=\"text\" style=\"width:80px\" ng-model=\"hours\" ng-change=\"updateHours()\" class=\"form-control text-center\" ng-mousewheel=\"incrementHours()\" ng-readonly=\"readonlyInput\" maxlength=\"2\" disabled>\n" +
    "       </td>\n" +
    "       <td ng-show=\"showTime\">:</td>\n" +
    "       <td ng-show=\"showTime\" style=\"width:50px;\" class=\"form-group\" ng-class=\"{'has-error': invalidMinutes}\">\n" +
    "         <input type=\"text\" style=\"width:80px\" ng-model=\"minutes\" ng-change=\"updateMinutes()\" class=\"form-control text-center\" ng-mousewheel=\"incrementMinutes()\" ng-readonly=\"readonlyInput\" maxlength=\"2\" disabled>\n" +
    "       </td>\n" +
    "       <td ng-show=\"showTime\">:</td>\n" +
    "       <td ng-show=\"showTime\" style=\"width:50px;\" class=\"form-group\" ng-class=\"{'has-error': invalidSeconds}\">\n" +
    "         <input type=\"text\" style=\"width:80px\" ng-model=\"seconds\" ng-change=\"updateSeconds()\" class=\"form-control text-center\" ng-mousewheel=\"incrementSeconds()\" ng-readonly=\"readonlyInput\" maxlength=\"2\" disabled>\n" +
    "       </td>\n" +
    "       <td ng-show=\"showTime && showMeridian\"><button type=\"button\" class=\"btn btn-default text-center\" ng-click=\"toggleMeridian()\">{{meridian}}</button></td>\n" +
    "     </tr>\n" +
    "     <tr class=\"text-center\">\n" +
    "       <td ng-show=\"showDate\"><a ng-click=\"decrementYear()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-down\"></span></a></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showDate\"><a ng-click=\"decrementMonth()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-down\"></span></a></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showDate\"><a ng-click=\"decrementDate()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-down\"></span></a></td>\n" +
    "       <td ng-show=\"showDate\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><a ng-click=\"decrementHours()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-down\"></span></a></td>\n" +
    "       <td ng-show=\"showTime\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><a ng-click=\"decrementMinutes()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-down\"></span></a></td>\n" +
    "       <td ng-show=\"showTime\">&nbsp;</td>\n" +
    "       <td ng-show=\"showTime\"><a ng-click=\"decrementSeconds()\" class=\"btn btn-link\"><span class=\"glyphicon glyphicon-chevron-down\"></span></a></td>\n" +
    "       <td ng-show=\"showTime && showMeridian\"></td>\n" +
    "     </tr>\n" +
    "   </tbody>\n" +
    " </table>\n" +
    ""
  );
}])

.constant('webraTimePickerPopupConfig', {
  appendToBody: false,
  onOpenFocus: true,
  showMeridian: true,
  readonlyInput: false,
  mousewheel: true,
  showDate: false, // added feature
  showTime: true  // added feature
})

.directive('webraTimePickerPopup',
  function ($compile, $rootScope, $parse, $document, $locale, $position, $timeout, webraTimePickerPopupConfig, timeModule1) {
    return {
      restrict: 'EA',
      require: 'ngModel',
      scope: {
        isOpen: '=?',
        currentText: '@',
        clearText: '@',
        closeText: '@',
        dateDisabled: '&'
      },
      link: function(scope, element, attrs, ngModel) {
        var appendToBody = angular.isDefined(attrs.datepickerAppendToBody) ? scope.$parent.$eval(attrs.datepickerAppendToBody) : webraTimePickerPopupConfig.appendToBody,
            onOpenFocus = angular.isDefined(attrs.onOpenFocus) ? scope.$parent.$eval(attrs.onOpenFocus) : webraTimePickerPopupConfig.onOpenFocus,
            showMeridian = angular.isDefined(attrs.showMeridian) ? scope.$parent.$eval(attrs.showMeridian) : webraTimePickerPopupConfig.showMeridian,
            readonlyInput = angular.isDefined(attrs.readonlyInput) ? scope.$parent.$eval(attrs.readonlyInput) : webraTimePickerPopupConfig.readonlyInput,
            mousewheel = angular.isDefined(attrs.mousewheel) ? scope.$parent.$eval(attrs.mousewheel) : webraTimePickerPopupConfig.mousewheel,
            showDate = angular.isDefined(attrs.showDate) ? scope.$parent.$eval(attrs.showDate) : webraTimePickerPopupConfig.showDate,
            showTime = angular.isDefined(attrs.showTime) ? scope.$parent.$eval(attrs.showTime) : webraTimePickerPopupConfig.showTime;
        // popup element used to display calendar

        var popupEl = angular.element( ''
          + '<div webra-time-picker-popup-wrap><div webra-time-picker '
          + ' show-meridian="' + showMeridian + '"'
          + ' readonly-input="' + readonlyInput + '"'
          + ' mousewheel="' + mousewheel + '"'
          + ' show-date="' + showDate + '"'
          + ' show-time="' + showTime + '"'
          + '></div></div>');

        popupEl.attr({
          'ng-model': 'date',
          'ng-change': 'dateSelection()'
        });

        scope.position = appendToBody ? $position.offset(element) : $position.position(element);
        scope.position.top = scope.position.top + element.prop('offsetHeight');

        function parseDate(viewValue) {
          if (!viewValue) {
            ngModel.$setValidity('date', true);
            return null;
          } else if (!isNaN(viewValue)) {
            ngModel.$setValidity('date', true);
            return viewValue;
          } else if (angular.isString(viewValue)) {
            var date = new timeModule1(viewValue);
            if (isNaN(date)) {
              ngModel.$setValidity('date', false);
              return undefined;
            } else {
              ngModel.$setValidity('date', true);
              return date;
            }
          } else {
            ngModel.$setValidity('date', false);
            return undefined;
          }
        }
        ngModel.$parsers.unshift(parseDate);

        // Inner change
        scope.dateSelection = function(dt) {
          // if (angular.isDefined(dt)) {
          //   scope.date = dt;
          // }
          // ngModel.$setViewValue(scope.date);
          // ngModel.$render();
        };

        element.bind('input change', function() {
          scope.$apply(function() {
            scope.date = ngModel.$modelValue;
          });
        });

        // Outter change
        ngModel.$render = function() {
          var date = ngModel.$viewValue ? ngModel.$viewValue.toString() : '';
          element.val(date);
          scope.date = parseDate( ngModel.$modelValue );
        };

        var documentClickBind = function(event) {
          // option added. for parent element button.
          // !element.parent()[0].contains(event.target)
          if (scope.isOpen && !(element[0].contains(event.target) || popupEl[0].contains(event.target))) {
            scope.$apply(function() {
              scope.isOpen = false;
            });
          }
        };

        scope.$watch('isOpen', function(value) {
          if (value) {
            scope.position = appendToBody ? $position.offset(element) : $position.position(element);
            scope.position.top = scope.position.top + element.prop('offsetHeight');
            scope.previousModelValue = new timeModule1(scope.date);
            $timeout(function() {
              if (onOpenFocus) {
                scope.$broadcast('webra.timepicker.focus');
              }
              $document.bind('click', documentClickBind);
            }, 0, false);
          } else {
            $document.unbind('click', documentClickBind);
          }
        });

        scope.okButton = function() {
          ngModel.$setViewValue(new timeModule1(scope.date));
          ngModel.$render();
          scope.close();
        };

        scope.cancelButton = function() {
          ngModel.$setViewValue(new timeModule1(scope.previousModelValue));
          ngModel.$render();
          scope.close();
        };

        scope.select = function( date ) {
          if (date === 'today') {
            var today = new timeModule1();
            date = new timeModule1(ngModel.$modelValue);
            date.localYear(today.localYear(), today.localMonth(), today.localDate());
          }
          scope.dateSelection( date );
        };

        scope.close = function() {
          scope.isOpen = false;
          element[0].focus();
        };

        var $popup = $compile(popupEl)(scope);
        // Prevent jQuery cache memory leak (template is now redundant after linking)
        popupEl.remove();

        if ( appendToBody ) {
          $document.find('body').append($popup);
        } else {
          element.after($popup);
        }

        scope.$on('$destroy', function() {
          if (scope.isOpen === true) {
            if (!$rootScope.$$phase) {
              scope.$apply(function() {
                scope.isOpen = false;
              });
            }
          }

          $popup.remove();
          $document.unbind('click', documentClickBind);
        });
      }
    };
  }
)

.directive('webraTimePickerPopupWrap', function() {
  return {
    restrict:'EA',
    replace: true,
    transclude: true,
    templateUrl: 'template/widget/timepicker_popup.html',
    link:function (scope, element, attrs) {
      element.bind('click', function(event) {
        event.preventDefault();
        event.stopPropagation();
      });
    }
  };
})

angular.module("template/widget/timepicker_popup.html", []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/timepicker_popup.html",
    "<ul class=\"dropdown-menu\" ng-style=\"{display: (isOpen && 'block') || 'none', top: position.top+'px', left: position.left+'px'}\" ng-keydown=\"keydown($event)\">\n" +
    " <li ng-transclude></li>\n" +
    " <li style=\"padding:10px 9px 2px 0px\">\n" +
    "   <span class=\"btn-group pull-right\">\n" +
    "     <button type=\"button\" class=\"btn btn-sm btn-success\" ng-click=\"okButton()\">{{ 'OK' | translate }}</button>\n" +
    "     <button type=\"button\" class=\"btn btn-sm btn-danger \" ng-click=\"cancelButton()\">{{ 'CANCEL' | translate }}</button>\n" +
    "   </span>\n" +
    " </li>\n" +
    "</ul>\n" +
    "");
}]);
