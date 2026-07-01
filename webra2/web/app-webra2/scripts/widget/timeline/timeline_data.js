/*
 * timeline_data.js
 *
 * @namespace widget.timeline.data
 * @description data controller of timeline widget.
 * @author lunarian86
 * @since 2015.02.04
 */

'use strict';

angular.module('webra.widget.timeline.data', [
    'webra.module.time'
  ])

  .factory('TimelineData',
    function(timeModule1, $http) {

    function TimelineData(_channel, _config, _refreshCallback, _canvasHeight, _canvasWidth) {
      if (!angular.isNumber(_channel) || _channel < 0) {
        console.error('widget.timeline.data - invalid channel.');
        return false;
      }

      var self = this;
      var channel = _channel;
      var data = {};
      for (var i = 0 ; i < channel ; i += 1) {
        data[i] = null;
      }
      var currentTime = new timeModule1(),
          prevCurrentTime = null,
          startTime = null,
          prevStartTime = null;

      var zoomStep = _config.zoomStep,
          zoomStepMin = _config.zoomStepMin,
          zoomStepMax = _config.zoomStepMax;

      var canvasHeight = _canvasHeight,
          canvasWidth = _canvasWidth,
          canvasSize = _config.direction == 'vertical' ? _canvasHeight : _canvasWidth;

      var config = _config;
      var refreshCallback = _refreshCallback;

      this.config = function() {
        return config;
      };

      this.getCanvasSize = function() {
        return canvasSize;
      };

      this.setCanvasSize = function(_height, _width) {

        if (canvasHeight == _height && canvasWidth == _width) {
          return false;
        }

        canvasHeight = _height,
        canvasWidth = _width,
        canvasSize = _config.direction == 'vertical' ? _height : _width;
        setStartTime();
        this.refresh();

        // if (config.direction == 'vertical') {
        //   this.refresh();
        // } else {
        //   this.refresh(startTime, true);
        // }

        return true;
      };
      /**
       * getter/setter channel count.
       * @param  {number} _ch if value is number, set channel to this value.
       *                      if value isn't number, return channel count.
       * @return {boolean|number} true/false or current channel count.
       */
      this.ch = function(_ch) {
        if (_ch) {
          if (angular.isNumber(_ch) && _ch >= 0) {
            channel = _ch;
            this.refresh();
            return true;
          } else {
            return false;
          }
        } else {
          return channel;
        }
      };

      /**
       * Getter / Setter of data.
       * @param  {object} _ch _ch is whole data. don't use _data.
       *         {number} _ch channel for get/set.
       * @param  {string} _data recording data.
       *         {!string} _data getter.
       * @return {object|string} data of whole or channel's recording data.
       */
      this.data = function(_ch, _data) {
        if (typeof _ch == 'object') {
          data = _ch;
        } else if (typeof _ch == 'number') {
          if (typeof _data == 'string') {
            data[_ch] = _data;
          } else {
            return data[_ch];
          }
        } else {
          return data;
        }
      };

      this.currTime = function(_time) {
        if (_time) {
          prevCurrentTime = currentTime;
          currentTime = _time;
          setStartTime();
          this.refresh();
          return true;
        } else {
          return currentTime;
        }
      };

      this.startTime = function(_time) {
        if (_time) {
          prevStartTime = startTime;
          startTime = _time;
          setCurrentTime();
          this.refresh();
          return true;
        } else {
          return startTime;
        }
      }

      this.zoomStep = function(_zoomStep) {
        if (_zoomStep) {
          if (angular.isNumber(_zoomStep)) {
            zoomStep = _zoomStep;
            return true;
          } else {
            return false;
          }
        } else {
          return zoomStep;
        }
      };

      /**
       * ZoomStep in/out
       * if playstick set, zoom in/out baseline is stick position.
       * else if section set, zoom in/out baseline is avg. of start end position.
       * else baseline is top of canvas.
       *
       * @param {null/undefined}  top of cavnas is baseline.
       *        {number}          baseline.
       */
      this.zoomStepIn = function(_baseline) {
        var secPerPixel, secPerPixelOrig, offsetTime, tempCurrentTime;
        var retTime = new timeModule1(currentTime),
            baseline;

        if (zoomStep < zoomStepMax) {
          secPerPixelOrig = config.zoomSecPerPixel[zoomStep];
          zoomStep += 1;
          secPerPixel = config.zoomSecPerPixel[zoomStep];
        } else {
          return retTime;
        }

        if (angular.isNumber(_baseline)) {
          if (config.direction == 'vertical') {
            baseline = _baseline;
          } else {
            baseline = canvasSize - _baseline;
          }

          retTime.localSeconds(retTime.localSeconds() - (secPerPixelOrig * baseline) + (secPerPixel * baseline));
        }

        return retTime;
      };

      this.zoomStepOut = function(_baseline) {
        var secPerPixel, secPerPixelOrig, offsetTime, tempCurrentTime;
        var retTime = new timeModule1(currentTime),
            baseline;

        if (zoomStep > zoomStepMin) {
          secPerPixelOrig = config.zoomSecPerPixel[zoomStep];
          zoomStep -= 1;
          secPerPixel = config.zoomSecPerPixel[zoomStep];
        } else {
          return retTime;
        }

        if (angular.isNumber(_baseline)) {
          if (config.direction == 'vertical') {
            baseline = _baseline;
          } else {
            baseline = canvasSize - _baseline;
          }
          retTime.localSeconds(retTime.localSeconds() - (secPerPixelOrig * baseline) + (secPerPixel * baseline));
        }

        return retTime;
      };

      this.setZoomStep = function(_baseline, _step) {
        var secPerPixel, secPerPixelOrig, offsetTime, tempCurrentTime;
        var retTime = new timeModule1(currentTime),
            baseline;

        secPerPixelOrig = config.zoomSecPerPixel[zoomStep];
        zoomStep = _step;
        secPerPixel = config.zoomSecPerPixel[zoomStep];

        if (angular.isNumber(_baseline)) {
          if (config.direction == 'vertical') {
            baseline = _baseline;
          } else {
            baseline = canvasSize - _baseline;
          }

          retTime.localSeconds(retTime.localSeconds() - (secPerPixelOrig * baseline) + (secPerPixel * baseline));
        }

        return retTime;
      };

      /**
       * Move up/down
       */
      this.getTimeMoveUp = function(_height) {
        return _height / 17 * config.zoomSecPerPixel[zoomStep];
      };

      this.getTimeMoveDown = function(_height) {
        return _height / -17 * config.zoomSecPerPixel[zoomStep];
      };

      function getGapStartCurr() {
        return this.currentTime() - this.startTime();
      };

      function setCurrentTime() {
        var secPerPixel = config.zoomSecPerPixel[zoomStep];
        prevCurrentTime = currentTime;
        currentTime = new timeModule1(startTime.getTime() + canvasSize * secPerPixel);
      };

      function setStartTime() {
        var secPerPixel = config.zoomSecPerPixel[zoomStep];
        prevStartTime = startTime;
        startTime = new timeModule1(currentTime.getTime() - (canvasSize * secPerPixel));
      };

      /**
       * Calculate Ruler for draw
       * @param {number} Height or width pixel of ruler.
       * @return {Array} Array of option.
       *                 option has potion, date, and time.
       *                 {
       *                   position: {number=}
       *                   timeString: {String=} hh:mm string.
       *                   dateString: {String=} MM:dd string.
       *                 }
       */
      this.getRulerData = function() {
        var ret = [];
        if (!this.currTime() || !this.startTime()) return ret;

        var nextTime, nextDate, position, dateString, timeString, retTime;
        var i, noChange = true, prevHour;

        var interval    = config.zoomSecPerInterval[zoomStep],
            secPerPixel = config.zoomSecPerPixel[zoomStep],
            pixel       = interval / secPerPixel,
            bottomTime  = this.startTime(),
            rulerCount  = parseInt(canvasSize / pixel, 10);

        for (i = 0 ; i <= rulerCount ; i += 1) {
          nextTime = parseInt((bottomTime.getTime() + (interval * (i + 1)) ) / interval) * interval;
          nextDate = new timeModule1(nextTime);

          if (nextDate > this.currTime()) {
            break;
          }

          position = parseInt((this.currTime() - nextDate) / secPerPixel);

          ret[i] = {
            'position': position,
            'timeString': nextDate.toString('HH:mm'),
            'dateString': ''
          };
          if (i == 0 || prevHour == 23 && nextDate.localHours() == 0) {
            ret[i].dateString = nextDate.toString('MM-dd');
            if (i != 0) {
              noChange = false;
            }
          }
          prevHour = nextDate.localHours();
        }

        if (noChange && retTime) {
          ret[i - 1].dateString = nextDate.toString('MM-dd');
        }

        ret.pixel = pixel;

        return ret;
      };

      this.getTimeByPos = function(_pos) {
        var secPerPixel = config.zoomSecPerPixel[zoomStep],
            tempPos;

        if (config.direction == 'vertical') {
          tempPos = _pos;
        } else {
          tempPos = canvasSize - _pos;
        }

        return new timeModule1(currentTime - (secPerPixel * tempPos));
      };

      this.getPosByTime = function(_time) {
        var secPerPixel = config.zoomSecPerPixel[zoomStep],
            ret;

        var diff = currentTime - _time;
        diff /= secPerPixel;

        if (config.direction == 'vertical') {
          ret = diff
        } else {
          ret = canvasSize - diff
        }
        return parseInt(ret);
      };

      this.getRecordData = function(_time) {

        // calculate time section to query.
        // reuse data that already queried.
        var time = calculateTimeForQuery();
        var ch = parseInt(config.ch);

        var secPerPixel = config.zoomSecPerPixel[zoomStep];
        var url = '/cgi-bin/webra.fcgi?record/timeline';
        var data = {
          timeline: {
            timestamp: startTime.getTime() ,
            resolution: secPerPixel,
            count: canvasSize
          }
        };

        //console.log('url : ' + url);
        var startStamp = data.timeline.timestamp,
            endStamp = data.timeline.timestamp + (data.timeline.count * data.timeline.resolution);

        // console.log('end   stmp :' + endStamp);
        // console.log('start stmp :' + startStamp);
        //console.log('currt time :' + new timeModule1(endStamp));
        //console.log('start time :' + new timeModule1(startStamp));
        $http.post(url, data)
          .success(function(data, status, headers, conf) {
            // console.log('success :');
            // console.log(data.data.timeline.data[2]);
            if (data.status == 200) {
              for (var i = 0 ; i < data.data.timeline.ch ; i += 1) {
                self.data(i, data.data.timeline.data[i]);
              }
            }
            refreshCallback();
          })
          .error(function (data, status, headers, config) {
          });
      };

      function calculateTimeForQuery() {
        var secPerPixel = config.zoomSecPerPixel[zoomStep];

        // if (prevStartTime && prevCurrentTime) {
        //   return {
        //     startTime: NaN,
        //     endTime: NaN,
        //     count: NaN
        //   }
        // } else {
          return {
            startTime: parseInt(startTime.getTime()),
            endTime: parseInt(currentTime.getTime()),
            count: canvasSize
          }
        // }
      };

      this.secPerPixel = function() {
        return config.zoomSecPerPixel[zoomStep];
      };

      setStartTime();
      return true;
    };

    /**
     * Prototype
     */
    TimelineData.prototype = {
      getData: function() {
        return this.data();
      },

      /*
       * @param {Date} Date for refresh
       * @param {bool} if true, _date is start time.
       */
      refresh: function(_date, _isStartTime) {

        if (this.currTime() == null) {
          this.currTime(new timeModule1());
        }
        this.getRecordData();
        //this.getTestData();
      },

      getTestData: function() {
        var tempData, value, tempDate;
        // time
        if (this.currTime() == null) {
          tempDate = new timeModule1();
          this.currTime(tempDate);
        }

        // data
        for (var i = 0 ; i < this.ch() ; i += 1) {
          tempData = '';
          if (i != this.ch() - 1) {
            for (var j = 0 ; j < 800 ; j += 1) {
              if (i > 3) {
                tempData += i + 1;
              } else {
                tempData += i;
              }
            }
          } else {
            for (var j = 0 ; j < 800 ; j += 1) {
              value = Math.floor(Math.random() * 10) % 7;
              tempData += value;
            }
          }

          this.data(i, tempData);
        }
      }
    };

    return TimelineData;
  });
