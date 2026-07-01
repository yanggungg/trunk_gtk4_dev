/*
 *  time.js
 *  time module
 */

'use strict';

angular.module('webra.module.timeService', [
  'webra.module.http',
  'webra.module.date',
  'webra.module.async'
  ])

  //////////////////////////////////////////////////////////////////////////////
  //
  // return object format
  // {
  //   yyyy       : Four digit year
  //   mm         : Month (0-11)
  //   dd         : Day as a number (1-31)
  //   hh         : Hour (0-23)
  //   mm         : Minute(0-59)
  //   ss         : Second(0-59)
  //   ms         : Millisecond (0-999)
  //   timestamp  : Milliseconds since January 1, 1970
  //   tzString   : Timezone string
  //   tzOffset   : Timezone offset
  //   dst        : Daylight saving time option on/off
  //   isDst      : device time is in DST
  // }
  .constant('timeModuleConfig', {
      interval : 10000, // millisecond
      millisecMode: false
    })

  .factory('timeService',
    function($rootScope, httpModule, timeModuleConfig, gettextCatalog) {
      var timeService = {};

      // time variavle
      var _timeStamp = null,
          _timeMillisec = null,
          _dateFormat = null,
          _timeFormat = null,
          _timezoneIndex = null,
          _daylight = null,

          _ttl = 0;

      // timezone Variable
      var _timezoneList = null,
          _timezoneInfo = null;

      //////////////////////////////////////////////////////////////////////////
      // Initialized by async module in app.js
      timeService.initializeTime = function(_data) {

        _timeStamp = _data.data.time.curr_time_sec;
        _timeMillisec = _data.data.time.curr_time_usec;
        _dateFormat = _data.data.time.date_format;
        _timeFormat = _data.data.time.time_format;
        _timezoneIndex = _data.data.tz_index;
        _daylight = _data.data.daylight;

        //setTimeout(addSecond, 1000);
      };

      timeService.initializeTimezoneList = function(_data) {
        _timezoneList = _data.data.time.timezone.list;
      };

      timeService.initializeTimezoneInfo = function(_data) {
        _timezoneInfo = _data.data.time.timezone.info;
      };

      timeService.toString = function() {
        var format = _dateFormat + ' ' + _timeFormat;
        return timeService.stringFilter(_timeStamp, format);
      };

      timeService.valueOf = function() {
        return _timeStamp;
      };

      //////////////////////////////////////////////////////////////////////////
      // private

      // get data from device.
      function getTimezoneInfo() {
        httpModule.get('/cgi-bin/webra.fcgi?system/time/timezone/info')
          .then(
            // success
            function(data) {
              _timezoneInfo = data.data.data.time.timezone.info;
              $rootScope.$broadcast('webra:time:timezoneIndex', {
                timezoneIndex: _timezoneIndex
              });
            },
            // fail
            function(data) {
              console.error('get timezone info fail');
            }
          );
      };

      function fillZero(value, digit) {
        var zero = '',
            valueString;

        valueString = value.toString();

        if (valueString.length < digit) {
          for (var i = 0 ; i < digit - valueString.length; i += 1) {
            zero += '0';
          }
        }
        return zero + valueString;
      };
      //////////////////////////////////////////////////////////////////////////
      // public
      timeService.minTime = function () {
        return 1199145600; // 2008/01/01 00:00:00 GMT
      };

      timeService.maxTime = function() {
	return 4070908799; // 2098/12/31 23:59:59 GMT
      };

      timeService.sync = function(data) {
        timeService.timeStamp(data.curr_time_sec,
                              data.curr_time_usec);
        timeService.dateFormat(data.date_format);
        timeService.timeFormat(data.time_format);
        timeService.timezoneIndex(data.tz_index);
        timeService.daylight(data.daylight);

        $rootScope.$broadcast('webra:time:tick', {
          timestamp: data.curr_time_sec,
          dateFormat: data.date_format,
          timeFormat: data.time_format,
          timezoneIndex: data.tz_index,
          daylight: data.daylight
        });
      };

      timeService.timeStamp = function(timesec, timemillisec) {
        if (timesec) {
          if (angular.isNumber(timesec) == true) {
            if (_timeStamp != timesec) {
              _timeStamp = timesec;
              _timeMillisec = timemillisec;
              $rootScope.$broadcast('webra:time:timeStamp', {
                timeStamp: _timeStamp
              });
            }
          } else {
            console.error('invalid timestamp');
            return false;
          }
        } else {
          return _timeStamp;
        }
      };

      timeService.dateFormat = function(format) {
        if (format) {
          // TODO :validation & http api call
          if (_dateFormat != format) {
            _dateFormat = format;
            $rootScope.$broadcast('webra:time:dateformat', {
              dateFormat: _dateFormat
            });
          }
        } else {
          return _dateFormat;
        }
      };

      timeService.timeFormat = function(format) {
        if (format) {
          // TODO :validation & http api call
          if (_timeFormat != format) {
            _timeFormat = format;
            $rootScope.$broadcast('webra:time:timeformat', {
              timeFormat: _timeFormat
            });
          }
        } else {
          return _timeFormat;
        }
      };

      timeService.timezoneIndex = function(tzindex) {
        if (tzindex) {
          // TODO :validation & http api call
          if (_timezoneIndex != tzindex) {
            _timezoneIndex = tzindex;
            // TODO: timezone change notify.
            getTimezoneInfo();
          }
        } else {
          return _timezoneIndex;
        }
      };

      timeService.daylight = function(dst) {
        if (typeof dst == 'boolean') {
          // TODO :validation & http api call
          if (_daylight != dst) {
            _daylight = dst;
            $rootScope.$broadcast('webra:time:daylight', {
              daylight: _daylight
            });
          }
        } else {
          return _daylight;
        }
      };

      // return timezone info
      timeService.getTimezoneInfo = function(year) {
        var tempTimezone;

        if (_timezoneInfo[year]) {
          tempTimezone = _timezoneInfo[year];
        } else {
          // don't need to apply dst.
          tempTimezone = _timezoneInfo[2038];
        }

        return tempTimezone;
      };

      timeService.getDstInfo = function(timestamp) {
        var dateObject = new Date(timestamp * 1000),
            year = dateObject.getFullYear(),
            timezone = timeService.getTimezoneInfo(year);

        var ret = {
          tzIndex: _timezoneIndex,
          isDst: false,
          offset: 0,
          abbr: ''
        };

        if (_timezoneInfo[year]) {
          if (_daylight) {
            for (var i in timezone) {
              if (timezone[i].dst.startutctime <= timezone[i].dst.endutctime) {
                // Northern Hemisphere
                if (timezone[i].dst.startutctime <= timestamp
                  && timestamp < timezone[i].dst.endutctime) {
                    ret.isDst   = true;
                    ret.offset  = timezone[i].dst.offset;
                    ret.abbr    = timezone[i].dst.abbr;
                }
              } else {
                // southern hemisphere
                if (timestamp < timezone[i].dst.endutctime
                  || timezone[i].dst.startutctime  <= timestamp) {
                    ret.isDst   = true;
                    ret.offset  = timezone[i].dst.offset;
                    ret.abbr    = timezone[i].dst.abbr;
                }
              }
            }
          }

          if (ret.isDst == false){
            ret.offset  = timezone[0].std.offset;
            ret.abbr    = timezone[0].std.abbr;
          }

        } else {
          ret.isDst   = false;
          ret.offset  = timezone[0].std.offset;
          ret.abbr    = timezone[0].std.abbr;
        }

        return ret;
      };

      timeService.getTimezoneAbbr = function(timestamp) {
        return timeService.getDstInfo(timestamp).abbr;
      };

      timeService.getTimezoneOffset = function(timestamp) {
        return timeService.getDstInfo(timestamp).offset;
      };

      timeService.getTimezoneDst = function(timestamp) {
        return timeService.getDstInfo(timestamp).isDst;
      };

      timeService.getTimezoneAppliedDate = function(timestamp) {
        if (typeof timestamp == 'undefined') {
          timestamp = _timeStamp;
        }
        var tmpDate = new Date(timestamp * 1000),
            dstInfo = timeService.getDstInfo(timestamp),
            tempTimestamp;

        tempTimestamp = timestamp + dstInfo.offset;
        tempTimestamp *= 1000;
        tmpDate.setTime(tempTimestamp);

        return tmpDate;
      };

      timeService.stringFilter = function(timestamp, customFormat) {
        var weekString = {
          abbr: ['SUN', 'MON', 'TUE', 'WED', 'THU', 'FRI', 'SAT'],
          full: ['SUNDAY', 'MONDAY', 'TUESDAY', 'WEDNESDAY', 'THURSDAY', 'FRIDAY', 'SATURDAY']
        };

        var monthString = {
          abbr: ['JAN', 'FEB', 'MAR', 'APR', 'MAY', 'JUN', 'JUL', 'AUG', 'SEP', 'OCT', 'NOV', 'DEC'],
          full: ['JANUARY', 'FEBRUARY', 'MARCH', 'APRIL', 'MAY', 'JUNE', 'JULY', 'AUGUST', 'SEPTEMBER', 'OCTOBER', 'NOVEMBER', 'DECEMBER']
        };
        var stamp = angular.isDefined(timestamp) ? timestamp : _timeStamp,
            ret = angular.isDefined(customFormat) ? customFormat : _dateFormat + ' ' + _timeFormat,
            timezoneAppliedDate = timeService.getTimezoneAppliedDate(timestamp),
            month = timezoneAppliedDate.getUTCMonth(),
            day = timezoneAppliedDate.getUTCDay(),
            hours = timezoneAppliedDate.getUTCHours();

        ret = ret.replace("yyyy", timezoneAppliedDate.getUTCFullYear());
        ret = ret.replace("MMMM", monthString.full[month]);
        ret = ret.replace("MMM",  monthString.abbr[month]);
        ret = ret.replace("MM",   fillZero(month + 1, 2));
        ret = ret.replace("dd",   fillZero(timezoneAppliedDate.getUTCDate(), 2));
        ret = ret.replace("EEEE", weekString.full[day]);
        ret = ret.replace("EEE",  weekString.abbr[day]);

        ret = ret.replace("HH", fillZero(hours, 2));
        ret = ret.replace("mm", fillZero(timezoneAppliedDate.getUTCMinutes(), 2));
        ret = ret.replace("ss", fillZero(timezoneAppliedDate.getUTCSeconds(), 2));
        ret = ret.replace("hh", fillZero((hours % 12) == 0 ? 12 : (hours % 12), 2));
        ret = ret.replace("a",  timezoneAppliedDate.getUTCHours() >= 12 ? 'PM':'AM');

        return ret;
      };

      return timeService;
    }
  );
