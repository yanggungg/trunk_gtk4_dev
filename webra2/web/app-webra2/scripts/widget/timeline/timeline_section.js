/*
 * timeline_section.js
 *
 * @namespace widget.timeline.section
 * @description section controller of timeline widget.
 * @author lunarian86
 * @since 2015.02.04
 */

'use strict';

angular.module('webra.widget.timeline.section', [])

  .factory('TimelineSection', function(){

    function TimelineSection(_config, _data, _changeCallback) {

      var config = _config,
          data = _data,
          sectionCallback = _changeCallback;

      var startPosition = NaN,
          startTime = null,
          endPosition = NaN,
          endTime = null,
          prevStartPosition = NaN,
          prevStartTime = null,
          prevEndPosition = NaN,
          prevEndTime = null,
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

      function setPaintData(_val1, _val2) {
        var obj;

        if (angular.isNumber(_val1) == true && isNaN(_val1) != true
          && angular.isNumber(_val2) == true && isNaN(_val2) != true) {

          if (_val1 < _val2) {
            obj = {start: _val1, end: _val2};
          } else {
            obj = {start: _val2, end: _val1};
          }
          isPaint = false;
          paintList.push(obj);
        }
      };

      function changeCallback(reason) {
        if (angular.isFunction(sectionCallback) == true) {
          sectionCallback({
            startPos: startPosition,
            endPos: endPosition,
            startTime: startTime,
            endTime: endTime,
            set: isSet,
            show: isShow,
            reason: reason
          });
        }
      };
      /**
       * getter/setter of start position.
       * @param {number} _value if value is number, set start position to this value.
       *                        if value isn't number, return start position.
       * @return {number} getter - return start position.
       *                  setter - 1 success
       *                           0 fail
       *                           -1 switch
       */
      function startPos(_value, _dontnoti) {
        var ret;

        if (typeof _value != 'undefined') {
          if (angular.isNumber(_value)) {
            if (endPosition) {
              if (_value < endPosition) {
                prevStartPosition = startPosition;
                prevStartTime = startTime;
                startPosition = _value;
                startTime = data.getTimeByPos(startPosition);

                setPaintData(startPosition, prevStartPosition);

                isSet = true;
                changeCallback('startPos');
                return 1;
              } else {
                prevStartPosition = startPosition;
                prevStartTime = startTime;
                startPosition = endPosition;
                startTime = endTime;
                endPosition = _value;
                endTime = data.getTimeByPos(endPosition);

                setPaintData(prevStartPosition, endPosition);

                isSet = true;
                changeCallback('pos');
                return -1;
              }
            } else {
              prevStartPosition = startPosition;
              prevStartTime = startTime;
              startPosition = _value;
              startTime = data.getTimeByPos(startPosition);

              changeCallback('startPos');
              return 1;
            }

          } else {
            return 0;
          }
        } else {
          return startPosition;
        }
      };

      function startPos_v(_x, _y) {return startPos(_y)};
      function startPos_h(_x, _y) {return startPos(_x)};

      function moveStartPos_v(_dy) {return startPos(startPosition + _dy);};
      function moveStartPos_h(_dx) {return startPos(startPosition + _dx);};

      /**
       * getter/setter of end position.
       * @param {number} _value if value is number, set end position to this value.
       *                        if value isn't number, return end position.
       * @return {number} getter - return end position.
       *                  setter - 1 success
       *                           0 fail
       *                           -1 switch
       */
      function endPos(_value) {
        if (typeof _value != 'undefined') {
          if (angular.isNumber(_value)) {
            if (startPosition < _value) {
              prevEndPosition = endPosition;
              prevEndTime = endTime;
              endPosition = _value;
              endTime = data.getTimeByPos(endPosition);

              setPaintData(prevEndPosition, endPosition);

              isSet = true;
              changeCallback('endPos');
              return 1;
            } else {
              prevEndPosition = endPosition;
              prevEndTime = endTime;
              endPosition = startPosition;
              endTime = startTime;
              startPosition = _value;
              startTime = data.getTimeByPos(startPosition);

              setPaintData(startPosition, prevEndPosition);

              isSet = true;
              changeCallback('pos');
              return -1;
            }
          } else {
            return 0;
          }
        } else {
          return endPosition;
        }
      };

      function endPos_v(_x, _y) {return endPos(_y)};
      function endPos_h(_x, _y) {return endPos(_x)};

      function pos(_startValue, _endValue) {
        var start, end;

        if (_startValue < _endValue) {
          start = _startValue;
          end = _endValue;
        } else {
          start = _endValue;
          end = _startValue;
        }

        if (angular.isNumber(_startValue) && angular.isNumber(_endValue)) {

          prevStartPosition = startPosition;
          prevStartTime = startTime;
          startPosition = start;
          startTime = data.getTimeByPos(startPosition);

          prevEndPosition = endPosition;
          prevEndTime = endTime;
          endPosition = end;
          endTime = data.getTimeByPos(endPosition);

          setPaintData(prevStartPosition, prevEndPosition);
          setPaintData(startPosition, endPosition);

          isSet = true;

          changeCallback('pos');

        } else {
          return {
            startPos: startPosition,
            endPos: endPosition
          }
        }
      };

      function pos_v(_xs, _ys, _xe, _ye) {return pos(_ys, _ye)};
      function pos_h(_xs, _ys, _xe, _ye) {return pos(_xs, _xe)};

      function moveEndPos_v(_dy) {return endPos(endPosition + _dy);};
      function moveEndPos_h(_dx) {return endPos(endPosition + _dx);};

      this.prevStartPos = function() {return prevStartPosition;};
      this.prevEndPos = function() {return prevEndPosition;};

      this.update = function() {
        var isPrevNaN = false;
        if (isSet) {
          if (isNaN(prevStartPosition) || isNaN(prevEndPosition)) {
            isPrevNaN = true
          }
          prevStartPosition = startPosition;
          prevStartTime = data.getTimeByPos(prevStartPosition);
          startPosition = data.getPosByTime(startTime);

          prevEndPosition = endPosition;
          prevEndTime = data.getTimeByPos(prevEndPosition);
          endPosition = data.getPosByTime(endTime);

          if (isShow) {
            if (!isPrevNaN) {
              setPaintData(prevStartPosition, prevEndPosition);
            }
            setPaintData(startPosition, endPosition);
          }

          changeCallback('update');
          return true;
        } else {
          return false;
        }
      };

      /**
       * difference of param and each position.
       * @private
       * @param {number} _x x point
       * @param {number} _y y point
       * @return {number} difference of param and each position.
       */
      function compareStartPos_v(_x, _y) {return _y - startPosition};
      function compareStartPos_h(_x, _y) {return _x - startPosition};
      function compareEndPos_v(_x, _y) {return _y - endPosition};
      function compareEndPos_h(_x, _y) {return _x - endPosition};

      /**
       * Move start & end position.
       * @private
       * @param  {number} dx delta x
       * @param  {number} dy delta y
       * @return {boolean} success/fail
       */
      function moveEachPos_v(_dx, _dy) {
        if (angular.isNumber(_dy)) {
          if (_dy == 0) return false;

          prevStartPosition = startPosition;
          prevStartTime = data.getTimeByPos(prevStartPosition);
          startPosition += _dy;
          startTime = data.getTimeByPos(startPosition);

          prevEndPosition = endPosition;
          prevEndTime = data.getTimeByPos(prevEndPosition);
          endPosition += _dy;
          endTime = data.getTimeByPos(endPosition);

          if (_dy < 0) {
            setPaintData(startPosition, prevStartPosition + 1);
            setPaintData(endPosition, prevEndPosition + 1);
          } else {
            setPaintData(prevStartPosition, startPosition + 1);
            setPaintData(prevEndPosition, endPosition + 1);
          }

          changeCallback('move');
          return true;
        } else {
          return false;
        }
      };

      function moveEachPos_h(_dx, _dy) {
        if (angular.isNumber(_dx)) {
          if (_dx == 0) return false;

          prevStartPosition = startPosition;
          prevStartTime = data.getTimeByPos(prevStartPosition);
          startPosition += _dx;
          startTime = data.getTimeByPos(startPosition);

          prevEndPosition = endPosition;
          prevEndTime = data.getTimeByPos(prevEndPosition);
          endPosition += _dx;
          endTime = data.getTimeByPos(endPosition);

          if (_dx < 0) {
            setPaintData(startPosition, prevStartPosition);
            setPaintData(endPosition, prevEndPosition);
          } else {
            setPaintData(prevStartPosition, startPosition);
            setPaintData(prevEndPosition, endPosition);
          }

          changeCallback('move');
          return true;
        } else {
          return false;
        }
      };

      /**
       * @public
       * @return {Date} time of position.
       */
      this.getStartTime = function() {return startTime;};
      this.getEndTime = function() {return endTime;};

      /**
       * check point in section.
       * @private
       * @param  {number} x x point
       * @param  {number} y y point
       * @return {Boolean} true/false
       */
      function isArea_v(_x, _y) {
        if (!isSet) return false;
        if (startPosition <= _y && _y <= endPosition) return true;
        else return false;
      };

      function isArea_h(_x, _y) {
        if (!isSet) return false;
        if (startPosition <= _x && _x <= endPosition) return true;
        else return false;
      };

      /**
       * check point over start potition
       * @private
       * @param  {number} x x point
       * @param  {number} y y point
       * @return {Boolean} true/false
       */
      function isOverStart_v(_x, _y) {
        if (startPosition >= _y - config.sectionBoundary
          && startPosition <= _y + config.sectionBoundary) {
          return true;
        } else {
          return false;
        }
      };

      function isOverStart_h(_x, _y) {
        if (startPosition >= _x - config.sectionBoundary
          && startPosition <= _x + config.sectionBoundary) {
          return true;
        } else {
          return false;
        }
      };

      /**
       * check point over end potition
       * @private
       * @param  {number} x x point
       * @param  {number} y y point
       * @return {Boolean} true/false
       */
      function isOverEnd_v(_x, _y) {
        if (endPosition >= _y - config.sectionBoundary
          && endPosition <= _y + config.sectionBoundary) {
          return true;
        } else {
          return false;
        }
      };

      function isOverEnd_h(_x, _y) {
        if (endPosition >= _x - config.sectionBoundary
          && endPosition <= _x + config.sectionBoundary) {
          return true;
        } else {
          return false;
        }
      };

      /**
       * check point in upper area.
       * @private
       * @param  {number} x x point
       * @param  {number} y y point
       * @return {Boolean} true/false
       */
      function isUpperArea_v(_x, _y) {
        if (_y < (startPosition + endPosition) / 2) {
          return true;
        } else {
          return false;
        }
      };

      function isUpperArea_h(_x, _y) {
        if (_x < (startPosition + endPosition) / 2) {
          return true;
        } else {
          return false;
        }
      };

      /**
       * check point in lower area.
       * @private
       * @param  {number} x x point
       * @param  {number} y y point
       * @return {Boolean} true/false
       */
      function isLowerArea_v(_x, _y) {
        if (_y <= (startPosition + endPosition) / 2) {
          return false;
        } else {
          return true;
        }
      };

      function isLowerArea_h(_x, _y) {
        if (_x <= (startPosition + endPosition) / 2) {
          return false;
        } else {
          return true;
        }
      };

      /**
       * change show flag if section is valid.
       * @return {Boolean} true/false
       */
      this.show = function() {
        if (isSet) {
          if (!isShow) {
            isShow = true;
            setPaintData(startPosition, endPosition + 1);
            changeCallback('show');
          }
        }
        return isShow;
      };

      /**
       * change show flag false.
       * @return {Boolean} true/false
       */
      this.hide = function() {
        if (isSet) {
          if (isShow) {
            isShow = false;
            changeCallback('hide');
            setPaintData(startPosition, endPosition + 1);
          }
        }
        return isShow;
      };

      /**
       * clear all section variable and flag.
       */
      this.clear = function() {
        setPaintData(startPosition, endPosition + 1);
        isShow = isSet = false;
        startPosition = endPosition = NaN;
        startTime = endTime = null;
        prevStartPosition = prevEndPosition = NaN;
        prevStartTime = prevEndTime = null;
        changeCallback('clear')
        return true;
      };

      // clearStart -> clear.

      this.clearEnd = function() {
        setPaintData(startPosition, endPosition + 1);
        isShow = isSet = false;
        endPosition = NaN;
        endTime = null;
        prevEndPosition = NaN;
        prevEndTime = null;
        changeCallback('clearEnd')
        return true;
      }

      /**
       * connect method
       */
      if (config.direction == 'vertical') {
        this.startPos = startPos_v;
        this.endPos = endPos_v;
        this.pos = pos_v;
        this.moveStartPos = moveStartPos_v;
        this.moveEndPos = moveEndPos_v;
        this.moveEachPos = moveEachPos_v;
        this.compareStartPos = compareStartPos_v;
        this.compareEndPos = compareEndPos_v;
        this.isArea = isArea_v;
        this.isOverStart = isOverStart_v
        this.isOverEnd = isOverEnd_v
        this.isUpperArea = isUpperArea_v
        this.isLowerArea = isLowerArea_v
      } else {
        this.startPos = startPos_h;
        this.endPos = endPos_h;
        this.pos = pos_h
        this.moveStartPos = moveStartPos_h;
        this.moveEndPos = moveEndPos_h;
        this.moveEachPos = moveEachPos_h;
        this.compareStartPos = compareStartPos_h;
        this.compareEndPos = compareEndPos_h;
        this.isArea = isArea_h;
        this.isOverStart = isOverStart_h;
        this.isOverEnd = isOverEnd_h;
        this.isUpperArea = isUpperArea_h;
        this.isLowerArea = isLowerArea_h;
      }
    };

    TimelineSection.prototype = {

    };

    return TimelineSection;
  });
