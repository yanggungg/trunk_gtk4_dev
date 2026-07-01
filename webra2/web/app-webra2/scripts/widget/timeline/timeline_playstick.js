/*
 * timeline_playstick.js
 *
 * @namespace widget.timeline.playstick
 * @description playstick controll of timeline widget.
 * @author lunarian86
 * @since 2015.02.04
 */

'use strict';

angular.module('webra.widget.timeline.playstick', [])

  .factory('TimelinePlaystick', function(){

    function TimelinePlaystick(_config, _data, _changeCallback) {

      var config = _config,
          data = _data,
          playstickCallback = _changeCallback;

      var playPosition = NaN,
          playTime = null,
          prevPlayPosition = NaN,
          prevPlayTime = null,
          isShow = false,
          isSet = false,
          isPaint = true;

      var paintList = [];

      this.config = function() {return config;};
      this.isSet = function() {return isSet;};
      this.isUnset = function() {return !isSet;};
      this.isShow = function() {return isShow;};
      this.isHide = function() {return !isShow;};
      this.isPaint = function() {return isPaint;};

      this.getPaintData = function() {
        var ret = paintList;
        paintList = [];
        isPaint = true;
        return ret;
      };

      function setPaintData(pos) {
        var obj;
        isPaint = false;
        if (angular.isNumber(pos) == true && isNaN(pos) != true) {
          obj = {start: pos, end: pos};
          paintList.push(obj);
        }
      };

      function changeCallback(reason) {
        if (angular.isFunction(playstickCallback) == true) {
          playstickCallback({
            pos: playPosition,
            time: playTime,
            set: isSet,
            show: isShow,
            reason: reason
          });
        }
      };

      /**
       *
       */
      function pos(_value) {
        if (typeof _value != 'undefined') {
          if (angular.isNumber(_value) && playPosition != _value) {
            prevPlayPosition = playPosition;
            prevPlayTime = playTime;
            playPosition = _value;

            if (isShow) {
              setPaintData(prevPlayPosition);
              setPaintData(playPosition);
            }

            playTime = data.getTimeByPos(playPosition);

            isSet = true;
            changeCallback('pos');
            return true;
          } else {
            return false;
          }
        } else {
          return playPosition;
        }
      };

      function pos_v(_x, _y) {return pos(_y);};
      function pos_h(_x, _y) {return pos(_x);};

      /**
       * [time description]
       * @param  {[type]} _time [description]
       * @return {[type]}       [description]
       */
      this.time = function(_time) {
        if (typeof _time != 'undefined') {
          if ((playTime == null ? 0 : playTime.valueOf()) != _time.valueOf()) {
            prevPlayPosition = playPosition;
            prevPlayTime = playTime;
            playPosition = data.getPosByTime(_time);
            playTime = _time;

            if (isShow) {
              setPaintData(prevPlayPosition);
              setPaintData(playPosition);
            }

            isSet = true;
            changeCallback('Time');
            return true;
          } else {
            return false;
          }
        } else {
          return playTime;
        }
      };

      this.prevPos = function() {
        return prevPlayPosition;
      };

      this.prevTime = function() {
        return prevPlayTime;
      };

      this.update = function() {
        if (isSet) {
          prevPlayPosition = playPosition;
          prevPlayTime = data.getTimeByPos(prevPlayPosition);
          playPosition = data.getPosByTime(playTime);

          if (isShow) {
            setPaintData(prevPlayPosition);
            setPaintData(playPosition);
          }

          changeCallback('update');
          return true;
        } else {
          return false;
        }
      };

      function isOverStick_v(_x, _y) {
        if (playPosition >= _y - config.sectionBoundary
          && playPosition <= _y + config.sectionBoundary) {
          return true;
        } else {
          return false;
        }
      };

      function isOverStick_h(_x, _y) {
        if (playPosition >= _x - config.sectionBoundary
          && playPosition <= _x + config.sectionBoundary) {
          return true;
        } else {
          return false;
        }
      };

      /**
       *
       */
      this.show = function() {
        if (isSet) {
          if (!isShow) {
            isShow = true;
            changeCallback('show');
            setPaintData(playPosition);
          }
        }

        return isShow;
      };

      this.hide = function() {
        if (isSet) {
          if (isShow) {
            isShow = false;
            changeCallback('hide');
            setPaintData(playPosition);
          }
        }
        return isShow;
      };

      this.clear = function() {
        setPaintData(playPosition);
        isShow = isSet = false;
        prevPlayPosition = playPosition = NaN;
        prevPlayTime = playTime = null;
        changeCallback('clear');
        return true;
      };

      /**
       * connect method
       */
      if (config.direction == 'vertical') {
        this.pos = pos_v;
        this.isOverStick = isOverStick_v;
      } else {
        this.pos = pos_h;
        this.isOverStick = isOverStick_h;
      }
    };

    TimelinePlaystick.prototype = {
    };

    return TimelinePlaystick;
  });
