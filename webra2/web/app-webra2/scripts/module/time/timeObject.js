
'use strict';

angular.module('webra.module.time', [
  'webra.module.timeService',
  ])
  //////////////////////////////////////////////////////////////////////////////
  .factory('timeModule1',
    function(httpModule, timeService, timeModuleConfig) {

      // timeModule()
      // timeModule(timestamp)
      // timeModule(year, month, date, hour, minute, second)
      // timeModule(timeModule object)
      // timeModule(string of timeModule format) // ex) "2015/09/24 02:14:47 PM"

      var timeModule = function() {

        var self = this;
        var timeStart       = timeService.minTime(), // 2008/01/01 00:00:00
            timeStartObject = new Date(timeStart * 1000),
            timeEnd         = timeService.maxTime(), // 2035/12/31 23:59:59
            timeEndObject   = new Date(timeEnd * 1000);

        // use only standard utc time
        var _pcDateObject = null,
            _pcTimezoneOffset = null,
            _deviceDateObject = null,

            _dateFormat = timeService.dateFormat(),
            _timeFormat = timeService.timeFormat();

        this.valid = false;

        var initialize = function() {
          var arg = arguments[0];
          if (angular.isNumber(arg[0]) == true) {
            // set time use value (timestamp)
            if (arg.length > 1) {
              timeStamp(timeService.timeStamp());
              // if(arg[1] == 1) {
              //   console.log("It's the time!"); 
              // }
              self.localYear(arg[0], arg[1], arg[2], arg[3], arg[4], arg[5]);
            } else {
              timeStamp(arg[0]);
            }

          } else if ( angular.isString(arg[0]) == true) {
            var hours,
                timeString = arg[0];

            timeStamp(timeService.timeStamp());

            self.localYear(getValueByFormat(timeString, 'yyyy'));
            self.localMonth(getValueByFormat(timeString, 'MM') - 1);
            self.localDate(getValueByFormat(timeString, 'dd'));
            hours = getValueByFormat(timeString, 'HH');
            if (isNaN(hours) == true) {
              hours = getValueByFormat(timeString, 'hh');
              if (year.indexOf('PM') >= 0) {
                hours += 12;
              }
            }
            self.localHours(hours);
            self.localMinutes(getValueByFormat(timeString, 'mm'));
            self.localSeconds(getValueByFormat(timeString, 'ss'));

          } else if (angular.isObject(arg[0]) && angular.isNumber(arg[0].timestamp)) {
            timeStamp(arg[0].timestamp);

          } else {
            // set time to curr device time.
            timeStamp(timeService.timeStamp());
          }
        };
        ////////////////////////////////////////////////////////////////////////
        /// private

        // second. not millisecond.
        function timeStamp(_timestamp) {

          if (angular.isNumber(_timestamp) == true ) {
            //if( timeStart <= _timestamp && _timestamp <= timeEnd) {
              _pcDateObject = new Date(_timestamp * 1000);
              _pcTimezoneOffset = _pcDateObject.getTimezoneOffset();
              _deviceDateObject = timeService.getTimezoneAppliedDate(_timestamp);
              self.timestamp = _timestamp;// don't use
              self.string = self.toString();

              self.valid = (timeStart <= _timestamp && _timestamp <= timeEnd) ? true : false;
              return true;
            //} else {
            //  console.error('[timeModule constructor]timestamp out of range!');
            //  return false;
            //}
          } else {
            return parseInt(_pcDateObject.getTime()/1000);
          }
        };

        // get/set by Date object
        function timeStampAddMillisec(offset) {
          var newTimestamp = _pcDateObject.getTime();
          newTimestamp += offset;

          // if (newTimestamp < timeStart * 1000) {
          //   //console.error('[timeModule constructor]timestamp less than min time!');
          //   timeStamp(timeStart)
          //   return false;
          // } else if (timeEnd * 1000 < newTimestamp) {
          //   //console.error('[timeModule constructor]timestamp larger than max time!');
          //   timeStamp(timeEnd);
          //   return false;
          // } else {
            var stamp = parseInt(newTimestamp/1000)
            timeStamp(stamp);
            return true;
          // }
        };

        function getValueByFormat(string, format) {
          var formatLength = format.length,
              dateTimeFormat = _dateFormat + ' ' + _timeFormat,
              index = dateTimeFormat.indexOf(format);

          return parseInt(string.substr(index, formatLength), 10);
        };

        ////////////////////////////////////////////////////////////////////////
        /// public

        this.localYear = function(_year, _month, _date, _hours, _minutes, _second) {
          if (angular.isNumber(_year)) {
            var offset = _deviceDateObject.getTime();
            offset = _deviceDateObject.setUTCFullYear(_year) - offset;
            if (timeStampAddMillisec(offset)) {
              self.localMonth(_month, _date, _hours, _minutes, _second);
              return true;
            } else {
              return false;
            }
          } else {
            return _deviceDateObject.getUTCFullYear();
          }
        };

        this.localMonth = function(_month, _date, _hours, _minutes, _second) {
          if (angular.isNumber(_month)) {
            var offset = _deviceDateObject.getTime();
            _month==1 ? _deviceDateObject.setUTCMonth(_month) : {}; // exception handling for February. setUTCMonth(1) will return first day of march if you call it once.
            offset = _deviceDateObject.setUTCMonth(_month) - offset;
            if (timeStampAddMillisec(offset)) {
              self.localDate(_date, _hours, _minutes, _second, _month==1);
              return true;
            } else {
              return false;
            }
          } else {
            return _deviceDateObject.getUTCMonth();
          }
        };

        this.localDate = function(_date, _hours, _minutes, _second, param_is_month_1) {
          if (angular.isNumber(_date)) {
            var offset = _deviceDateObject.getTime();
            offset = _deviceDateObject.setUTCDate(_date) - offset;
            if (timeStampAddMillisec(offset)) {
              self.localHours(_hours, _minutes, _second);
              return true;
            } else {
              return false;
            }
          } else {
            return _deviceDateObject.getUTCDate();
          }
        };

        this.localDay = function() {
          return _deviceDateObject.getUTCDay();
        };

        this.localHours = function(_hour, _minute, _second) {
          if (angular.isNumber(_hour)) {
            var offset = _deviceDateObject.getTime();
            offset = _deviceDateObject.setUTCHours(_hour) - offset;
            if (timeStampAddMillisec(offset)) {
              self.localMinutes(_minute, _second);
              return true;
            } else {
              return false;
            }
            return true;
          } else {
            return _deviceDateObject.getUTCHours();
          }
        };

        this.localMinutes = function(_minute, _second) {
          if (angular.isNumber(_minute)) {
            var offset = _deviceDateObject.getTime();
            offset = _deviceDateObject.setUTCMinutes(_minute) - offset;
            if (timeStampAddMillisec(offset)) {
              self.localSeconds(_second);
              return true;
            } else {
              return false;
            }
          } else {
            return _deviceDateObject.getUTCMinutes();
          }
        };

        this.localSeconds = function(_second) {
          if (angular.isNumber(_second)) {
            var offset = _deviceDateObject.getTime();
            offset = _deviceDateObject.setUTCSeconds(_second) - offset;
            return timeStampAddMillisec(offset);
          } else {
            return _deviceDateObject.getUTCSeconds();
          }
        };

        ////////////////////////////////////////////////////////////////////////

        // TODO: ?¨Í∏∞?úÎ???year -> second ?ëÏóÖ ?òÍ≥†.
        //  datepicker ?§Î•∏Ï™ΩÏóê ?àÎäî Í±?move)?êÏÑú 2008???òÏñ¥Í∞ÄÏßÄ ?äÎèÑÎ°??¥Ïïº ?òÎäîÏßÄ ?ïÏù∏ ???ëÏóÖ.
        this.utcYear = function(_year, _month, _date, _hour, _minute, _second) {
          if (angular.isNumber(_year)) {
            var offset = _pcDateObject.getTime(),
                tmpDate = angular.copy(_pcDateObject);
            offset = tmpDate.setUTCFullYear(_year) - offset;
            if (timeStampAddMillisec(offset)) {
              self.utcMonth(_month, _date, _hour, _minute, _second);
              return true;
            } else {
              return false;
            }
            return true;
          } else {
            return _pcDateObject.getUTCFullYear();
          }
        };

        this.utcMonth = function(_month, _date, _hour, _minute, _second) {
          if (angular.isNumber(_month)) {
            var offset = _pcDateObject.getTime(),
                tmpDate = angular.copy(_pcDateObject);
            offset = tmpDate.setUTCMonth(_month) - offset;
            if (timeStampAddMillisec(offset)) {
              self.utcDate(_date, _hour, _minute, _second);
              return true;
            } else {
              return false;
            }
            return true;
          } else {
            return _pcDateObject.getUTCMonth();
          }
        };

        this.utcDate = function(_date, _hour, _minute, _second) {
          if (angular.isNumber(_date)) {
            var offset = _pcDateObject.getTime(),
                tmpDate = angular.copy(_pcDateObject);
            offset = tmpDate.setUTCDate(_date) - offset;
            if (timeStampAddMillisec(offset)) {
              self.utcHours(_hour, _minute, _second);
              return true;
            } else {
              return false;
            }
            return true;
          } else {
            return _pcDateObject.getUTCDate();
          }
        };

        this.utcDay = function() {
          return _pcDateObject.getUTCDay();
        };

        this.utcHours = function(_hour, _minute, _second) {
          if (angular.isNumber(_hour)) {
            var offset = _pcDateObject.getTime(),
                tmpDate = angular.copy(_pcDateObject);
            offset = tmpDate.setUTCHours(_hour) - offset;
            if (timeStampAddMillisec(offset)) {
              self.utcMinutes(_minute, _second);
              return true;
            } else {
              return false;
            }
            return true;
          } else {
            return _pcDateObject.getUTCHours();
          }
        };

        this.utcMinutes = function(_minute, _second) {
          if (angular.isNumber(_minute)) {
            var offset = _pcDateObject.getTime(),
                tmpDate = angular.copy(_pcDateObject);
            offset = tmpDate.setUTCMinutes(_minute) - offset;
            if (timeStampAddMillisec(offset)) {
              self.utcSeconds(_second);
              return true;
            } else {
              return false;
            }
            return true;
          } else {
            return _pcDateObject.getUTCMinutes();
          }
        };

        this.utcSeconds = function(_second) {
          if (angular.isNumber(_second)) {
            var offset = _pcDateObject.getTime(),
                tmpDate = angular.copy(_pcDateObject);
            offset = tmpDate.setUTCSeconds(_second) - offset;
            return timeStampAddMillisec(offset);
          } else {
            return _pcDateObject.getUTCSeconds();
          }
        };

        ////////////////////////////////////////////////////////////////////////
        this.dateFormat = function(_format) {
          if (angular.isDefined(_format) == true) {
            _dateFormat = _format;
            self.string = self.toString();
            return self.string;
          } else {
            return angular.isDefined(_dateFormat) ? _dateFormat : timeService.dateFormat();
          }
        };

        this.timeFormat = function(_format) {
          if (angular.isDefined(_format) == true) {
            _timeFormat = _format;
            self.string = self.toString();
            return self.string;
          } else {
            return angular.isDefined(_timeFormat) ? _timeFormat : timeService.timeFormat();
          }
        };

        this.clearDateFormat = function() {
          _dateFormat = timeService.dateFormat();
          self.string = self.toString();
          return self.string;
        };

        this.clearTimeFormat = function() {
          _timeFormat = timeService.timeFormat();
          self.string = self.toString();
          return self.string;
        };

        ////////////////////////////////////////////////////////////////////////
        this.debug = function() {
          //console.log('-----------------------');
          //console.log('local');
          //console.log(self.toString());
          //console.log('-----------------------');
          //console.log('utc');
          //console.log(self.utcYear() + '/'
          //          + (self.utcMonth() + 1) + '/'
          //          + self.utcDate() + '('
          //          + self.utcDay() + ') '
          //          + self.utcHours() + ':'
          //          + self.utcMinutes() + ':'
          //          + self.utcSeconds());
          //console.log('-----------------------');
        };

        this.refresh = function() {
          if (!this.a) this.a = 1;
          this.a += 1;
        };

        this.dateString = function() {
          return timeService.stringFilter(timeStamp(), _dateFormat);
        };

        this.dateString2 = function() {
          return timeService.stringFilter(timeStamp(), "yyyyMMdd");
        };

        this.timeString = function() {
          return timeService.stringFilter(timeStamp(), _timeFormat);
        };

        this.timeString2 = function() {
          return timeService.stringFilter(timeStamp(), "HHmmss");
        };

        this.toString = function(format) {
          if (angular.isDefined(format) == true) {
            return timeService.stringFilter(timeStamp(), format);
          } else {
            return self.dateString() + ' ' + self.timeString();
          }
        };

        this.valueOf = function() {
          // return timestamp
          return timeStamp();
        };

        this.getTime = function() {
          return timeStamp();
        };

        this.setTime = function(timestamp) {
          return timeStamp(timestamp);
        };

        initialize(arguments);
      };

      // Prototype
      //
      timeModule.prototype = {
        compare: function() {

        }
      }

      return timeModule;
    }
  )

  .filter('webratime', function(timeModule1) {
    return function(input) {
      if (input) {
        var time = new timeModule1(input);
        return time.toString();
      } else {
        return '';
      }
    }
  })

  .filter('webratimeTime', function(timeModule1) {
    return function(input) {
      if (input) {
        var time = new timeModule1(input);
        return time.timeString();
      } else {
        return '';
      }
    }
  })

  .filter('webratimeDate', function(timeModule1) {
    return function(input) {
      if (input) {
        var time = new timeModule1(input);
        return time.dateString();
      } else {
        return '';
      }
    }
  })

  .filter('webratimeStamp', function(timeModule1) {
    return function(input) {
      if (input) {
        var time = new timeModule1(input);
        return time.getTime();
      } else {
        return '';
      }
    }
  });
  ////////////////////////////////////////////////////////////////////////////////
