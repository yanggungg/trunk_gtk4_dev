'use strict';

angular.module('webra.widget.tpls.datepicker', [
  'template/widget/datepicker.html',
  'template/widget/datepicker_day.html',
  'template/widget/datepicker_month.html',
  'template/widget/datepicker_popup.html',
  'template/widget/datepicker_year.html'
]);

angular.module('webra.widget.datepicker', [
  'webra.module.timeService',
  'webra.module.time',
  'ui.bootstrap.dateparser',
  'webra.widget.tpls.datepicker',
  'ui.bootstrap.position',
  'ngResize'
])

.constant('webraDatePickerConfig', {
  formatDay: 'dd',
  formatMonth: 'MM',
  formatYear: 'yyyy',
  formatDayHeader: 'EEE',
  formatDayTitle: 'dd-MM-yyyy',
  formatMonthTitle: 'yyyy',
  datepickerMode: 'day',
  minMode: 'day',
  //maxMode: 'year',
  maxMode: 'day',
  showWeeks: false,
  startingDay: 0,
  yearRange: 10,
  minDate: null,
  maxDate: null,
  firstLastButton: true,
  todayButton: true,
  recordingData: false,
  showBottomBtnSet: true,
  holidayMode: false
})

.controller('webraDatePickerController',
  function($scope, $rootScope, $attrs, $parse, $interpolate, $timeout, $log, $http, webraDatePickerConfig, timeService, infoModule, timeModule1) {
    var self = this,
        ngModelCtrl = { $setViewValue: angular.noop }; // nullModelCtrl;

    // Modes chain
    this.modes = ['day', 'month', 'year'];

    // Configuration attributes
    angular.forEach(['formatDay', 'formatMonth', 'formatYear', 'formatDayHeader', 'formatDayTitle', 'formatMonthTitle',
                     'minMode', 'maxMode', 'showWeeks', 'startingDay', 'yearRange', 'holidayMode', 'recordingData', 'recordingDataColor',
                     'showBottomBtnSet'],
      function( key, index ) {
      self[key] = angular.isDefined($attrs[key]) ? (index < 8 ? $interpolate($attrs[key])($scope.$parent) : $scope.$parent.$eval($attrs[key])) : webraDatePickerConfig[key];
    });

    // Watchable date attributes
    angular.forEach(['minDate', 'maxDate'], function( key ) {
      if ( $attrs[key] ) {
        $scope.$parent.$watch($parse($attrs[key]), function(value) {
          self[key] = value ? new timeModule1(value) : null;
          self.refreshView();
        });
      } else {
        if (key == 'minDate') {
          self[key] = new timeModule1(timeService.minTime());
        } else if (key == 'maxDate') {
          self[key] = new timeModule1(timeService.maxTime());
        } else {
          self[key] = null;
        }
      }
    });

    ($attrs.showBottomBtnSet != undefined) ? $scope.showBottomBtnSet = $attrs.showBottomBtnSet
                                           : $scope.showBottomBtnSet = webraDatePickerConfig.showBottomBtnSet;

    $scope.datepickerMode = $scope.datepickerMode || webraDatePickerConfig.datepickerMode;
    $scope.firstLastButton = $scope.firstLastButton || webraDatePickerConfig.firstLastButton;
    $scope.todayButton = $scope.todayButton || webraDatePickerConfig.todayButton;
    $scope.holidayMode = $scope.holidayMode || webraDatePickerConfig.holidayMode;

    $scope.firstDayCallback = angular.isFunction($scope.firstDayCallback) ? $scope.firstDayCallback : angular.noop;
    $scope.lastDayCallback = angular.isFunction($scope.lastDayCallback) ? $scope.lastDayCallback : angular.noop;
    $scope.TodayCallback = angular.isFunction($scope.todayCallback) ? $scope.todayCallback : angular.noop;
    $scope.selectCallback = angular.isFunction($scope.selectCallback) ? $scope.selectCallback : angular.noop;

    $scope.btnFirstDayCallback = function() {
      $scope.firstDayCallback();
      $rootScope.$broadcast('datepicker:firstday'); // for popup
    };

    $scope.btnLastDayCallback = function() {
      $scope.lastDayCallback();
      $rootScope.$broadcast('datepicker:lastday'); // for popup
    };

    $scope.btnTodayCallback = function() {
      $scope.TodayCallback();
      $rootScope.$broadcast('datepicker:today'); // for popup
    };

    $scope.uniqueId = 'datepicker-' + $scope.$id + '-' + Math.floor(Math.random() * 10000);
    this.activeDate = angular.isDefined($attrs.initDate) ? $scope.$parent.$eval($attrs.initDate) : new timeModule1();

    $scope.isActive = function(dateObject) {
      if (self.compare(dateObject.date, self.activeDate) === 0) {
        $scope.activeDateId = dateObject.uid;
        return true;
      }
      return false;
    };

    this.init = function( ngModelCtrl_ ) {
      ngModelCtrl = ngModelCtrl_;

      ngModelCtrl.$render = function() {
        self.render();
      };
    };

    this.render = function() {
      if ( ngModelCtrl.$modelValue ) {
        var date = new timeModule1( ngModelCtrl.$modelValue ),
            isValid = !isNaN(date);

        if ( isValid ) {
          this.activeDate = date;
        } else {
          $log.error('Datepicker directive: "ng-model" value must be a Date object, a number of milliseconds since 01.01.1970 or a string representing an RFC2822 or ISO 8601 date.');
        }
        ngModelCtrl.$setValidity('date', isValid);
      }
      this.refreshView();
    };

    this.refreshView = function() {
      if ( this.element ) {
        this._refreshView();

        var date = ngModelCtrl.$modelValue ? new timeModule1(ngModelCtrl.$modelValue) : null;
        ngModelCtrl.$setValidity('date-disabled', !date || (this.element && !this.isDisabled(date)));
      }
    };

    this.createDateObject = function(date, format) {
      var model = ngModelCtrl.$modelValue ? new timeModule1(ngModelCtrl.$modelValue) : null;
      return {
        date: date,
        label: date.toString(format),
        selected: model && this.compare(date, model) === 0,
        disabled: this.isDisabled(date),
        current: this.compare(date, new timeModule1()) === 0,
        customClass: this.customClass(date),
        recordingData: self.recordingData ? this.recordingDataClass(date) : false,
        day: date.toString('EEE')
      };
    };

    this.isDisabled = function( date ) {
      return ((this.minDate && this.compare(date, this.minDate) < 0) || (this.maxDate && this.compare(date, this.maxDate) > 0) || !!($attrs.dateDisabled && $scope.dateDisabled({date: date, mode: $scope.datepickerMode})));
    };

    this.customClass = function(date) {
      return $scope.customClass({date: date, mode: $scope.datepickerMode});
    };

    this.recordingDataClass = function(date) {

      if (currRecordingData.data == null) return false;
      if (currRecordingData.year != date.localYear() || currRecordingData.month != date.localMonth()) return '';
      return currRecordingData.data[date.localDate() - 1] == 1 ? 'recordingData' : '';
    };

    var currRecordingData = {
      year: NaN,
      month: NaN,
      data: null
    };

    this.getRecordindData = function(year, month) {
      if (self.recordingData == false) return;
      var chmask = "";
      for (var i = 0 ; i < infoModule.max_channel ; i += 1) {
        chmask += 1;
      }
      if (currRecordingData.year != year || currRecordingData.month != month || currRecordingData.data == null) {
        $http.post('/cgi-bin/webra.fcgi?record/dateinfo', {
          dateinfo: {
            year: year,
            month: month + 1,
            chmask: chmask
        }})
        .success(function(data, status, headers, conf) {
          if (data.status == 200) {
            currRecordingData.year = year;
            currRecordingData.month = month;
            currRecordingData.data = data.data.dateinfo.record_day;
            self.refreshView();
          }
        })
        .error(function(data, status, headers, conf) {
        });
      }
    };

    // Split array into smaller arrays
    this.split = function(arr, size) {
      var arrays = [];
      while (arr.length > 0) {
        arrays.push(arr.splice(0, size));
      }
      return arrays;
    };

    $scope.select = function( date ) {
      if ( $scope.datepickerMode === self.minMode ) {
        var dt;

        if (ngModelCtrl.$modelValue) {
          dt = new timeModule1( ngModelCtrl.$modelValue );
        } else {
          dt = new timeModule1(timeService.minTime());
        }
        // var dt = ngModelCtrl.$modelValue ? new timeModule1( ngModelCtrl.$modelValue ) : new timeModule1(timeService.minTime());
        dt.localYear( date.localYear(), date.localMonth(), date.localDate() );

        ngModelCtrl.$setViewValue( dt );
        ngModelCtrl.$render();
      } else {
        self.activeDate = date;
        $scope.datepickerMode = self.modes[ self.modes.indexOf( $scope.datepickerMode ) - 1 ];
      }

      $scope.selectCallback();
    };

    $scope.move = function( direction ) {
      var year = self.activeDate.localYear() + direction * (self.step.years || 0),
          month = self.activeDate.localMonth() + direction * (self.step.months || 0);

      // if (year < self.minDate.localYear()) {
      //   year = self.minDate.localYear();
      //   month = self.minDate.localMonth();
      // }
      //
      // if (self.maxDate.localYear() < year) {
      //   year = self.maxDate.localYear();
      //   month = self.maxDate.localMonth();
      // }

      self.activeDate.localYear(year, month, 1);
      self.refreshView();
    };

    $scope.toggleMode = function( direction ) {
      direction = direction || 1;

      if (($scope.datepickerMode === self.maxMode && direction === 1) || ($scope.datepickerMode === self.minMode && direction === -1)) {
        return;
      }

      $scope.datepickerMode = self.modes[ self.modes.indexOf( $scope.datepickerMode ) + direction ];
    };

    // Key event mapper
    $scope.keys = { 13:'enter', 32:'space', 33:'pageup', 34:'pagedown', 35:'end', 36:'home', 37:'left', 38:'up', 39:'right', 40:'down' };

    var focusElement = function() {
      $timeout(function() {
        self.element[0].focus();
      }, 0 , false);
    };

    // Listen for focus requests from popup directive
    $scope.$on('webra.datepicker.focus', focusElement);

    $scope.keydown = function( evt ) {
      var key = $scope.keys[evt.which];

      if ( !key || evt.shiftKey || evt.altKey ) {
        return;
      }

      evt.preventDefault();
      evt.stopPropagation();

      if (key === 'enter' || key === 'space') {
        if ( self.isDisabled(self.activeDate)) {
          return; // do nothing
        }
        $scope.select(self.activeDate);
        focusElement();
      } else if (evt.ctrlKey && (key === 'up' || key === 'down')) {
        $scope.toggleMode(key === 'up' ? 1 : -1);
        focusElement();
      } else {
        self.handleKeyDown(key, evt);
        self.refreshView();
      }
    };
  }
)

.directive('webraDatePicker', function () {
  return {
    restrict: 'EA',
    replace: true,
    templateUrl: 'template/widget/datepicker.html',
    scope: {
      datepickerMode: '=?',
      firstLastButton: '=?',
      holidayMode: '=?',
      todayButton: '=?',
      dateDisabled: '&',
      customClass: '&',
      firstDayCallback: '&',
      lastDayCallback: '&',
      todayCallback: '&',
      selectCallback: '&'
    },
    require: ['webraDatePicker', '?^ngModel'],
    controller: 'webraDatePickerController',
    link: function(scope, element, attrs, ctrls) {
      var datepickerCtrl = ctrls[0], ngModelCtrl = ctrls[1];

      if ( ngModelCtrl ) {
        datepickerCtrl.init( ngModelCtrl );
      }
    }
  };
})

.directive('webraDayPicker', function (timeModule1) {
  return {
    restrict: 'EA',
    replace: true,
    templateUrl: 'template/widget/datepicker_day.html',
    require: '^webraDatePicker',
    link: function(scope, element, attrs, ctrl) {
      scope.showWeeks = ctrl.showWeeks;

      ctrl.step = { months: 1 };
      ctrl.element = element;
      ctrl.holiday = [];

      var DAYS_IN_MONTH = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31];
      function getDaysInMonth( year, month ) {
        return ((month === 1) && (year % 4 === 0) && ((year % 100 !== 0) || (year % 400 === 0))) ? 29 : DAYS_IN_MONTH[month];
      }

      function getDates(startDate, n) {
        var dates = new Array(n), current = new timeModule1(startDate), i = 0;
        current.localHours(12); // Prevent repeated dates because of timezone bug
        while ( i < n ) {
          dates[i++] = new timeModule1(current);
          current.localDate( current.localDate() + 1 );
        }
        return dates;
      }

      ctrl._refreshView = function() {
        var year = ctrl.activeDate.localYear(),
        month = ctrl.activeDate.localMonth(),
        firstDayOfMonth = new timeModule1(year, month, 1),
        difference = ctrl.startingDay - firstDayOfMonth.localDay(),
        numDisplayedFromPreviousMonth = (difference >= 0) ? 7 - difference : - difference,
        firstDate = new timeModule1(firstDayOfMonth);

        var tmp_year=0;
        var tmp_month=0;
        var tmp_date=0;
        var tmp_day=null;
        var tmp_option=null;
        var tmp_day_int=0;
        var tmp_weeks=0;
        var tmp_first_date=null;
        var tmp_first_day=0;
        var tmp_last_date=null;
        var tmp_revert_date=0;
        var tmp_start_date_of_weeks=0;
        var tmp_end_date_of_weeks=0;

        if ( numDisplayedFromPreviousMonth > 0 ) {
          firstDate.localDate( - numDisplayedFromPreviousMonth + 1 );
        }

        // 42 is the number of days on a six-month calendar
        var days = getDates(firstDate, 42);
        for (var i = 0; i < 42; i ++) {
          days[i] = angular.extend(ctrl.createDateObject(days[i], ctrl.formatDay), {
            secondary: days[i].localMonth() !== month,
            uid: scope.uniqueId + '-' + i
          });
          (scope.holidayMode == true) ? days[i].day = "MON" : {};
        }
        

        if(scope.holidayMode == true) {
          for(var i=0; i<ctrl.holiday.length; i++) {
            if(ctrl.holiday[i].length <= 0) {continue;};
  
            tmp_year=0;
            tmp_month=0;
            tmp_date=0;
            tmp_day=null;
            tmp_option=null;
            tmp_day_int=0;
            tmp_weeks = 0;
            
            tmp_year = parseInt(ctrl.holiday[i].real_val.substr(0,4));
            tmp_month = parseInt(ctrl.holiday[i].real_val.substr(4,2));
            tmp_date = parseInt(ctrl.holiday[i].real_val.substr(6,2));
            tmp_day = ctrl.holiday[i].real_val.substr(8,1);
            tmp_day != null ? tmp_day = tmp_day.toUpperCase() : {};
            tmp_option = ctrl.holiday[i].real_val.substr(9,1);
            
            // tmp_first_date = new timeModule1(tmp_year, (tmp_month-1), 1);
            // tmp_last_date = new timeModule1(tmp_year, tmp_month, 0);
            tmp_first_date = new timeModule1(tmp_year, (tmp_month-1), 1);
            tmp_last_date = new timeModule1(tmp_year, tmp_month, 0);
            tmp_first_day = -(tmp_first_date.localDay()+1);
            tmp_revert_date = tmp_date - tmp_first_day;
            tmp_weeks = Math.floor((tmp_date + tmp_first_date.localDay() + tmp_first_day) / 7);

            tmp_start_date_of_weeks = ((tmp_weeks*7)+1-tmp_first_date.localDay());
            tmp_end_date_of_weeks = ((7*(tmp_weeks+1))-tmp_first_date.localDay());

            tmp_start_date_of_weeks<0 ? tmp_start_date_of_weeks=0 : {};
            tmp_end_date_of_weeks>tmp_last_date.localDate() ? tmp_end_date_of_weeks=tmp_last_date.localDate() : {};
            
            tmp_day == "A" ? tmp_day_int = 0 
            : tmp_day == "B" ? tmp_day_int = 1
            : tmp_day == "C" ? tmp_day_int = 2
            : tmp_day == "D" ? tmp_day_int = 3
            : tmp_day == "E" ? tmp_day_int = 4
            : tmp_day == "F" ? tmp_day_int = 5
            : /*tmp_day == "G" ?*/ tmp_day_int = 6;

            if (year < tmp_year) { continue; }
            if (year == tmp_year && (month+1) < tmp_month) {continue;}
            
            // console.log(tmp_year+" "+tmp_month+" "+tmp_date+" "+tmp_day+" "+tmp_option+" weeks:"+tmp_weeks);
            if(tmp_option == "A") {
              if(tmp_year != year) {continue;}
              if(tmp_month != (month+1)) {continue;}
              for(var day=0; day<days.length ; day++) {
                if (days[day].date.localYear() == tmp_year && (days[day].date.localMonth()+1) == tmp_month && days[day].date.localDate() == tmp_date) {
                  days[day].day = "SUN";
                }
              }
            } else if(tmp_option == "B") {
              for(var day=0; day<days.length; day++) {
                if(days[day].date.localYear()==tmp_year && (days[day].date.localMonth()+1)==tmp_month && days[day].date.localDate() < tmp_date) {continue;}
                if (tmp_day_int == days[day].date.localDay()) {
                  days[day].day = "SUN";
                }
              }
            } else if(tmp_option == "C") {
              if(tmp_month != (month+1)) {continue;}
              for(var day=0; day<days.length ; day++) {
                if(days[day].date.localYear()==tmp_year && (days[day].date.localMonth()+1)==tmp_month && days[day].date.localDate() < tmp_date) {continue;}
                if (days[day].date.localMonth()+1 == tmp_month && days[day].date.localDate() == tmp_date) {
                  days[day].day = "SUN";
                }
              }
            } else if(tmp_option == "D") {
              for(var day=0; day<days.length; day++) {
                // if (tmp_month != days[day].date.localMonth()+1) {continue;}
                if(days[day].date.localYear()==tmp_year && (days[day].date.localMonth()+1)==tmp_month && days[day].date.localDate() < tmp_date) {continue;}
                // if(tmp_start_date_of_weeks <= days[day].date.localDate() 
                //    && days[day].date.localDate() <= tmp_end_date_of_weeks
                //    && days[day].date.localDay() == tmp_day_int) {
                //   days[day].day = "SUN";
                // }
                if(days[day].date.localDay() == tmp_day_int && Math.floor((days[day].date.localDate() - 1) / 7) == tmp_weeks) {
                  days[day].day = "SUN";
                }
              }
            } else if(tmp_option == "E") {
              for(var day=0; day<days.length; day++) {
                if(days[day].date.localYear()==tmp_year && (days[day].date.localMonth()+1)==tmp_month && days[day].date.localDate() < tmp_date) {continue;}
                if(days[day].date.localDate() == tmp_date) {
                  days[day].day = "SUN";
                }
              }
            }
          }
        }

        scope.labels = new Array(7);
        for (var j = 0; j < 7; j++) {
          scope.labels[j] = {
            abbr: days[j].date.toString(ctrl.formatDayHeader),
            full: days[j].date.toString('EEEE')
          };
        }

        scope.title = ctrl.activeDate.dateString();
        scope.rows = ctrl.split(days, 7);

        if ( scope.showWeeks ) {
          scope.weekNumbers = [];
          var weekNumber = getISO8601WeekNumber( scope.rows[0][0].date ),
              numWeeks = scope.rows.length;
          while( scope.weekNumbers.push(weekNumber++) < numWeeks ) {}
        }

        ctrl.getRecordindData(year, month);
      };
      
      scope.$on('set:holiday:data', function(event, recvData){
        ctrl.holiday = recvData;
        ctrl._refreshView();
      });
      
      ctrl.compare = function(date1, date2) {
        return (new timeModule1( date1.localYear(), date1.localMonth(), date1.localDate() )
              - new timeModule1( date2.localYear(), date2.localMonth(), date2.localDate() ) );
      };

      function getISO8601WeekNumber(date) {
        var checkDate = new timeModule1(date);
        checkDate.localDate(checkDate.localDate() + 4 - (checkDate.localDay() || 7)); // Thursday
        var time = checkDate.getTime();
        checkDate.localMonth(0); // Compare with Jan 1
        checkDate.localDate(1);
        return Math.floor(Math.round((time - checkDate) / 86400) / 7) + 1;
      }

      ctrl.handleKeyDown = function( key, evt ) {
        var date = ctrl.activeDate.getDate();

        if (key === 'left') {
          date = date - 1;   // up
        } else if (key === 'up') {
          date = date - 7;   // down
        } else if (key === 'right') {
          date = date + 1;   // down
        } else if (key === 'down') {
          date = date + 7;
        } else if (key === 'pageup' || key === 'pagedown') {
          var month = ctrl.activeDate.localMonth() + (key === 'pageup' ? - 1 : 1);
          ctrl.activeDate.localMonth(month, 1);
          date = Math.min(getDaysInMonth(ctrl.activeDate.localYear(), ctrl.activeDate.localMonth()), date);
        } else if (key === 'home') {
          date = 1;
        } else if (key === 'end') {
          date = getDaysInMonth(ctrl.activeDate.localYear(), ctrl.activeDate.localMonth());
        }
        ctrl.activeDate.localDate(date);
      };

      ctrl.refreshView();
    }
  };
})

.directive('webraMonthPicker', function (timeModule1) {
  return {
    restrict: 'EA',
    replace: true,
    templateUrl: 'template/widget/datepicker_month.html',
    require: '^webraDatePicker',
    link: function(scope, element, attrs, ctrl) {
      ctrl.step = { years: 1 };
      ctrl.element = element;

      ctrl._refreshView = function() {
        var months = new Array(12),
            year = ctrl.activeDate.localYear();

        for ( var i = 0; i < 12; i++ ) {
          months[i] = angular.extend(ctrl.createDateObject(new timeModule1(year, i, 1), ctrl.formatMonth), {
            uid: scope.uniqueId + '-' + i
          });
        }

        scope.title = ctrl.activeDate.toString(ctrl.formatMonthTitle);
        scope.rows = ctrl.split(months, 3);
      };

      ctrl.compare = function(date1, date2) {
        return new timeModule1( date1.localYear(), date1.localMonth() ) - new timeModule1( date2.localYear(), date2.localMonth() );
      };

      ctrl.handleKeyDown = function( key, evt ) {
        var date = ctrl.activeDate.localMonth();

        if (key === 'left') {
          date = date - 1;   // up
        } else if (key === 'up') {
          date = date - 3;   // down
        } else if (key === 'right') {
          date = date + 1;   // down
        } else if (key === 'down') {
          date = date + 3;
        } else if (key === 'pageup' || key === 'pagedown') {
          var year = ctrl.activeDate.localYear() + (key === 'pageup' ? - 1 : 1);
          ctrl.activeDate.localYear(year);
        } else if (key === 'home') {
          date = 0;
        } else if (key === 'end') {
          date = 11;
        }
        ctrl.activeDate.localMonth(date);
      };

      ctrl.refreshView();
    }
  };
})

.directive('webraYearPicker', function (timeModule1) {
  return {
    restrict: 'EA',
    replace: true,
    templateUrl: 'template/widget/datepicker_year.html',
    require: '^webraDatePicker',
    link: function(scope, element, attrs, ctrl) {
      var range = ctrl.yearRange;

      ctrl.step = { years: range };
      ctrl.element = element;

      function getStartingYear( year ) {
        var startingYear = parseInt((year - 1) / range, 10) * range + 1;
        if (startingYear < ctrl.minDate.localYear()) startingYear = ctrl.minDate.localYear();
        if (ctrl.maxDate.localYear() < startingYear + range) startingYear = ctrl.maxDate.localYear() - range + 1;
        return startingYear;
      }

      ctrl._refreshView = function() {
        var years = new Array(range);

        for ( var i = 0, start = getStartingYear(ctrl.activeDate.localYear()); i < range; i++ ) {
          years[i] = angular.extend(ctrl.createDateObject(new timeModule1(start + i, 0, 1), ctrl.formatYear), {
            uid: scope.uniqueId + '-' + i
          });
        }

        scope.title = [years[0].label, years[range - 1].label].join(' - ');
        scope.rows = ctrl.split(years, 5);
      };

      ctrl.compare = function(date1, date2) {
        return date1.localYear() - date2.localYear();
      };

      ctrl.handleKeyDown = function( key, evt ) {
        var date = ctrl.activeDate.localYear();

        if (key === 'left') {
          date = date - 1;   // up
        } else if (key === 'up') {
          date = date - 5;   // down
        } else if (key === 'right') {
          date = date + 1;   // down
        } else if (key === 'down') {
          date = date + 5;
        } else if (key === 'pageup' || key === 'pagedown') {
          date += (key === 'pageup' ? - 1 : 1) * ctrl.step.years;
        } else if (key === 'home') {
          date = getStartingYear( ctrl.activeDate.localYear() );
        } else if (key === 'end') {
          date = getStartingYear( ctrl.activeDate.localYear() ) + range - 1;
        }
        ctrl.activeDate.localYear(date);
      };

      ctrl.refreshView();
    }
  };
})

.constant('webraDatePickerPopupConfig', {
  datepickerPopup: 'yyyy-MM-dd',
  closeOnDateSelection: false,
  appendToBody: false,
  showButtonBar: false,
  onOpenFocus: true
})

.directive('webraDatePickerPopup',
  function ($compile, $parse, $document, $position, $timeout, dateParser, webraDatePickerPopupConfig, timeModule1) {
    return {
      restrict: 'EA',
      require: 'ngModel',
      scope: {
        isOpen: '=?',
        currentText: '@',
        clearText: '@',
        closeText: '@',
        dateDisabled: '&',
        customClass: '&'
      },
      link: function(scope, element, attrs, ngModel) {
        var dateFormat,
            closeOnDateSelection = angular.isDefined(attrs.closeOnDateSelection) ? scope.$parent.$eval(attrs.closeOnDateSelection) : webraDatePickerPopupConfig.closeOnDateSelection,
            appendToBody = angular.isDefined(attrs.datepickerAppendToBody) ? scope.$parent.$eval(attrs.datepickerAppendToBody) : webraDatePickerPopupConfig.appendToBody,
            onOpenFocus = angular.isDefined(attrs.onOpenFocus) ? scope.$parent.$eval(attrs.onOpenFocus) : webraDatePickerPopupConfig.onOpenFocus,
            cache = {};

        scope.showButtonBar = angular.isDefined(attrs.showButtonBar) ? scope.$parent.$eval(attrs.showButtonBar) : webraDatePickerPopupConfig.showButtonBar;
        scope.position = appendToBody ? $position.offset(element) : $position.position(element);
        scope.position.top = scope.position.top + element.prop('offsetHeight');
        
        attrs.$observe('webraDatePickerPopup', function(value) {
            dateFormat = value || webraDatePickerPopupConfig.datepickerPopup;
            ngModel.$render();
        });

        // popup element used to display calendar
        var popupEl = angular.element('<div webra-date-picker-popup-wrap><div webra-date-picker></div></div>');
        popupEl.attr({
          'ng-model': 'date',
          'ng-change': 'dateSelection()',
          "first-day-callback": attrs.firstDayCallback
        });

        function cameltoDash( string ){
          return string.replace(/([A-Z])/g, function($1) { return '-' + $1.toLowerCase(); });
        }

        // datepicker element
        var datepickerEl = angular.element(popupEl.children()[0]);
        if ( attrs.datepickerOptions ) {
          angular.forEach(scope.$parent.$eval(attrs.datepickerOptions), function( value, option ) {
            datepickerEl.attr( cameltoDash(option), value );
          });
        }

        if ( attrs.recordingData ) {
          datepickerEl.attr ( "recording-data", attrs.recordingData );
        }

        if (attrs.holidayMode) {
          datepickerEl.attr ( "holiday-mode", attrs.holidayMode );
        }

        if (attrs.showBottomBtnSet) {
          datepickerEl.attr( "show-bottom-btn-set", attrs.showBottomBtnSet);
        }

        if ( attrs.firstDayCallback ) {
          datepickerEl.attr ( "first-day-callback", attrs.firstDayCallback );
        }

        if ( attrs.lastDayCallback ) {
          //datepickerEl.attr ( "last-day-callback", attrs.lastDayCallback );
          datepickerEl.attr ( "last-day-callback", 'btnCalendarLast' );
        }

        scope.watchData = {};
        angular.forEach(['minDate', 'maxDate', 'datepickerMode'], function( key ) {
          if ( attrs[key] ) {
            var getAttribute = $parse(attrs[key]);
            scope.$parent.$watch(getAttribute, function(value){
              scope.watchData[key] = value;
            });
            datepickerEl.attr(cameltoDash(key), 'watchData.' + key);

            // Propagate changes from datepicker to outside
            if ( key === 'datepickerMode' ) {
              var setAttribute = getAttribute.assign;
              scope.$watch('watchData.' + key, function(value, oldvalue) {
                if ( value !== oldvalue ) {
                  setAttribute(scope.$parent, value);
                }
              });
            }
          }
        });
        if (attrs.dateDisabled) {
          datepickerEl.attr('date-disabled', 'dateDisabled({ date: date, mode: mode })');
        }

        if (attrs.customClass) {
          datepickerEl.attr('custom-class', 'customClass({ date: date, mode: mode })');
        }

        function parseDate(viewValue) {
          if (!viewValue) {
            ngModel.$setValidity('date', true);
            return null;
          } else if (!isNaN(viewValue)) {
            ngModel.$setValidity('date', true);
            return viewValue;
          } else if (angular.isString(viewValue)) {
            var date = dateParser.parse(viewValue, dateFormat) || new timeModule1(viewValue);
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
          if (angular.isDefined(dt)) {
            scope.date = dt;
          }
          ngModel.$setViewValue(scope.date);
          ngModel.$render();

          if ( closeOnDateSelection ) {
            scope.isOpen = false;
            element[0].focus();
          }
        };

        element.bind('input change keyup', function() {
          scope.$apply(function() {
            scope.date = ngModel.$modelValue;
          });
        });

        // Outter change
        ngModel.$render = function() {
          var date = ngModel.$viewValue ? ngModel.$viewValue.toString(dateFormat) : '';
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

        var keydown = function(evt, noApply) {
          scope.keydown(evt);
        };
        element.bind('keydown', keydown);

        scope.keydown = function(evt) {
          if (evt.which === 27) {
            evt.preventDefault();
            evt.stopPropagation();
            scope.close();
          } else if (evt.which === 40 && !scope.isOpen) {
            scope.isOpen = true;
          }
        };

        scope.$watch('isOpen', function(value) {
          if (value) {
            scope.position = appendToBody ? $position.offset(element) : $position.position(element);
            scope.position.top = scope.position.top + element.prop('offsetHeight');

            $timeout(function() {
              if (onOpenFocus) {
                scope.$broadcast('webra.datepicker.focus');
              }
              $document.bind('click', documentClickBind);
            }, 0, false);
          } else {
            $document.unbind('click', documentClickBind);
          }
        });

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

.directive('webraDatePickerPopupWrap', function() {
  return {
    restrict:'EA',
    replace: true,
    transclude: true,
    templateUrl: 'template/widget/datepicker_popup.html',
    link:function (scope, element, attrs) {
      element.bind('click', function(event) {
        event.preventDefault();
        event.stopPropagation();
      });
    }
  };
});

////////////////////////////////////////////////////////////////////////////////
// html template
angular.module("template/widget/datepicker.html", []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/datepicker.html",
    "<div ng-switch=\"datepickerMode\" role=\"application\" ng-keydown=\"keydown($event)\">\n" +
    "   <webra-day-picker ng-switch-when=\"day\" tabindex=\"0\"></webra-day-picker>\n" +
    "  <webra-month-picker ng-switch-when=\"month\" tabindex=\"0\"></webra-month-picker>\n" +
    "  <webra-year-picker ng-switch-when=\"year\" tabindex=\"0\"></webra-year-picker>\n" +
    "</div>");
}]);

angular.module("template/widget/datepicker_day.html", []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/datepicker_day.html",
    "<div class=\"datepicker\" role=\"grid\" aria-labelledby=\"{{uniqueId}}-title\" aria-activedescendant=\"{{activeDateId}}\">\n" +
    "  <div class=\"head-btn-set\">\n" +
    "    <button type=\"button\" class=\"pull-left\" ng-click=\"move(-1)\" tabindex=\"-1\" style=\"width:50px\"><div class=\"search_cal_prev_icon\"></div></button>\n" +
    "    <button id=\"{{uniqueId}}-title\" role=\"heading\" aria-live=\"assertive\" aria-atomic=\"true\" type=\"button\" class=\"title\" ng-click=\"toggleMode()\" tabindex=\"-1\"><span>{{title}}</span></button>\n" +
    "    <button type=\"button\" class=\"pull-right\" ng-click=\"move(1)\" tabindex=\"-1\" style=\"width:50px\"><div class=\"search_cal_next_icon\"></div></button>\n" +
    "  </div>\n" +
    "  <div class=\"daypicker-body\">\n" +
    "    <table>\n" +
    "      <thead>\n" +
    "        <tr class=\"weeks\">\n" +
    "          <th ng-show=\"showWeeks\" class=\"text-center\"></th>\n" +
    "          <th ng-repeat=\"label in labels track by $index\" class=\"text-center\" ng-class=\"label.abbr\"><span aria-label=\"{{label.full}}\">{{label.abbr | translate}}</span></th>\n" +
    "        </tr>\n" +
    "      </thead>\n" +
    "      <tbody>\n" +
    "        <tr class=\"days\" ng-repeat=\"row in rows track by $index\">\n" +
    "          <td ng-show=\"showWeeks\" class=\"text-center h6\"><em>{{ weekNumbers[$index] }}</em></td>\n" +
    "          <td ng-repeat=\"dt in row track by dt.date\" class=\"text-center\" role=\"gridcell\" id=\"{{dt.uid}}\" aria-disabled=\"{{!!dt.disabled}}\" ng-class=\"dt.day\">\n" +
    "            <button type=\"button\" class=\"\" ng-class=\"{'btn-info': dt.selected, 'active': isActive(dt), 'holiday':dt.holiday, 'record-data': dt.recordingData, 'other-day': dt.secondary, 'current-day': dt.current}\" ng-click=\"select(dt.date)\" ng-disabled=\"dt.disabled\" tabindex=\"-1\"><span>{{dt.label | translate}}</span></button>\n" +
    "          </td>\n" +
    "        </tr>\n" +
    "      </tbody>\n" +
    "    </table>\n" +
    "    <div class=\"bottom-btn-set\" ng-show=\"showBottomBtnSet\">\n" +
    "      <button type=\"button\" class=\"button2 pull-left\" ng-click=\"btnFirstDayCallback()\" tabindex=\"-1\"><div class=\"search_cal_first_icon_n_\"></div>{{ 'FIRST' | translate }}</button>\n" +
    "      <button type=\"button\" class=\"button2 center\" ng-click=\"btnTodayCallback()\" tabindex=\"-1\">{{ 'TODAY' | translate }}</button>\n" +
    "      <button type=\"button\" class=\"button2 pull-right\" ng-click=\"btnLastDayCallback()\" tabindex=\"-1\">{{ 'LAST' | translate }}<div class=\"search_cal_last_icon_n_\"></div></button>\n" +
    "    </div>\n" +
    "  </div>\n" +
    "</div>");
}]);

angular.module("template/widget/datepicker_month.html", []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/datepicker_month.html",
    "<table role=\"grid\" aria-labelledby=\"{{uniqueId}}-title\" aria-activedescendant=\"{{activeDateId}}\">\n" +
    "  <thead>\n" +
    "    <tr class=\"btn-set\">\n" +
    "      <th><button type=\"button\" class=\"btn pull-left\" ng-click=\"move(-1)\" tabindex=\"-1\"><div class=\"search_cal_prev_icon_n_\"></div></button></th>\n" +
    "      <th><button id=\"{{uniqueId}}-title\" role=\"heading\" aria-live=\"assertive\" aria-atomic=\"true\" type=\"button\" class=\"btn\" ng-click=\"toggleMode()\" tabindex=\"-1\" style=\"width:100%;\"><span>{{title}}</span></button></th>\n" +
    "      <th><button type=\"button\" class=\"btn pull-right\" ng-click=\"move(1)\" tabindex=\"-1\"><div class=\"search_cal_next_icon_n_\"></div></button></th>\n" +
    "    </tr>\n" +
    "  </thead>\n" +
    "  <tbody>\n" +
    "    <tr ng-repeat=\"row in rows track by $index\">\n" +
    "      <td ng-repeat=\"dt in row track by dt.date\" class=\"text-center\" role=\"gridcell\" id=\"{{dt.uid}}\" aria-disabled=\"{{!!dt.disabled}}\" ng-class=\"dt.customClass\">\n" +
    "        <button type=\"button\" style=\"width:100%;\" class=\"btn\" ng-class=\"{'btn-info': dt.selected, active: isActive(dt)}\" ng-click=\"select(dt.date)\" ng-disabled=\"dt.disabled\" tabindex=\"-1\"><span ng-class=\"{'text-info': dt.current}\">{{dt.label}}</span></button>\n" +
    "      </td>\n" +
    "    </tr>\n" +
    "  </tbody>\n" +
    "</table>\n" +
    "");
}]);

angular.module("template/widget/datepicker_year.html", []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/datepicker_year.html",
    "<table role=\"grid\" aria-labelledby=\"{{uniqueId}}-title\" aria-activedescendant=\"{{activeDateId}}\">\n" +
    "  <thead>\n" +
    "    <tr class=\"btn-set\">\n" +
    "      <th><button type=\"button\" class=\"btn pull-left\" ng-click=\"move(-1)\" tabindex=\"-1\"><div class=\"search_cal_prev_icon_n_\"></div></button></th>\n" +
    "      <th colspan=\"3\"><button id=\"{{uniqueId}}-title\" role=\"heading\" aria-live=\"assertive\" aria-atomic=\"true\" type=\"button\" class=\"btn\" ng-click=\"toggleMode()\" tabindex=\"-1\" style=\"width:100%;\"><span>{{title}}</span></button></th>\n" +
    "      <th><button type=\"button\" class=\"btn pull-right\" ng-click=\"move(1)\" tabindex=\"-1\"><div class=\"search_cal_next_icon_n_\"></div></button></th>\n" +
    "    </tr>\n" +
    "  </thead>\n" +
    "  <tbody>\n" +
    "    <tr ng-repeat=\"row in rows track by $index\">\n" +
    "      <td ng-repeat=\"dt in row track by dt.date\" class=\"text-center\" role=\"gridcell\" id=\"{{dt.uid}}\" aria-disabled=\"{{!!dt.disabled}}\" ng-class=\"dt.customClass\">\n" +
    "        <button type=\"button\" style=\"width:100%;\" class=\"btn\" ng-class=\"{'btn-info': dt.selected, active: isActive(dt)}\" ng-click=\"select(dt.date)\" ng-disabled=\"dt.disabled\" tabindex=\"-1\"><span ng-class=\"{'text-info': dt.current}\">{{dt.label}}</span></button>\n" +
    "      </td>\n" +
    "    </tr>\n" +
    "  </tbody>\n" +
    "</table>\n" +
    "");
}]);

angular.module("template/widget/datepicker_popup.html", []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/datepicker_popup.html",
    "<ul class=\"dropdown-menu\" ng-style=\"{display: (isOpen && 'block') || 'none', top: position.top+'px', left: position.left+'px'}\" ng-keydown=\"keydown($event)\">\n" +
    "  <li ng-transclude></li>\n" +
    "  <li ng-if=\"showButtonBar\" style=\"padding:10px 9px 2px 0px;\">\n" +
    "    <span class=\"btn-group pull-left\">\n" +
    "      <button type=\"button\" class=\"btn btn-sm btn-info\" ng-click=\"select('today')\">{{ 'TODAY' | translate }}</button>\n" +
    "    </span>\n" +
    "    <button type=\"button\" class=\"btn btn-sm btn-success pull-right\" ng-click=\"close()\">{{ 'CLOSE' | translate }}</button>\n" +
    "  </li>\n" +
    "</ul>\n" +
    "");
}]);
