/*
 * timeline_canvas.js
 *
 * @namespace widget.timeline.canvas
 * @description canvas controller of timeline widget.
 * @author lunarian86
 * @since 2015.02.04
 * @see https://developer.mozilla.org/en-US/docs/Web/API/Canvas_API/Tutorial/Applying_styles_and_colors#A_lineWidth_example
 */

'use strict';

angular.module('webra.widget.timeline.canvas', [
  'webra.widget.timeline.playstick',
  'webra.widget.timeline.section',
  'webra.widget.timeline.canvas',
  'webra.widget.timeline.data'])

  .factory('TimelineCanvas', function() {
    function TimelineCanvas(_canvasElement, _playstick, _section, _data, _config, _height, _width) {
      if (!_canvasElement) {
        console.error('widget.timeline.canvas - canvasElement is invalid.');
        return false;
      }
      var self = this;

      var canvas = _canvasElement;
      var ctx  = null;

      var playstick = _playstick;
      var section = _section;
      var data = _data;
      var config = _config;
      var translate = 0.5;

      var debugData = {};
      var rulerAreaLeft, rulerAreaTop, rulerAreaWidth, rulerAreaHeight, rulerAreaRight, rulerAreaBottom,
          barAreaLeft, barAreaTop, barAreaWidth, barAreaHeight, barAreaRight, barAreaBottom;
      /**
       * Array of invalid area.
       * Array include object {startPos, endPos}, ..
       */
      var invalidRect = [];

      // less than IE8.
      // TODO:
      if (!canvas.getContext) {
        //console.log(canvas.getContext);
        canvas_ie8 = G_vmlCanvasManager.initElement(canvas);
        ctx = canvas_ie8.getContext('2d');
      } else {
        ctx = canvas.getContext('2d');
      }

      function Initialize() {
        canvas.height = parseInt(_height);
        canvas.width = parseInt(_width);
        setSizeToClientSize();
      };

      self.mode = function(_mode) {
        config.mode = _mode;
      };

      self.cv   = function() {return canvas;};
      self.ctx  = function() {return ctx;}

      self.playstick   = function() {return playstick;};
      self.section   = function() {return section;};
      self.data   = function() {return data;};
      self.config   = function() {return config;};

      function canvasTranslateReset() {
        ctx.setTransform(1, 0, 0, 1, 0, 0);
      };

      function canvasLineDrawStart() {
        ctx.translate(translate, translate);
      };

      /**
       * Clear Rectangle and refeel color
       */
      function clearRect_v() {

        ctx.save();
        ctx.strokeStyle = config.recColor['nothing'];
        ctx.fillStyle = config.recColor['nothing'];
        for (var i = 0 ; i < invalidRect.length ; i += 1) {
          ctx.clearRect(barAreaLeft, invalidRect[i].start, barAreaWidth, invalidRect[i].end - invalidRect[i].start + 1);
          ctx.fillRect(barAreaLeft, invalidRect[i].start, barAreaWidth, invalidRect[i].end - invalidRect[i].start + 1)
        }
        ctx.restore();
      };

      function clearRect_h() {
        ctx.save();
        ctx.strokeStyle = config.recColor['nothing'];
        ctx.fillStyle = config.recColor['nothing'];
        for (var i = 0 ; i < invalidRect.length ; i += 1) {
          ctx.clearRect(invalidRect[i].start, barAreaTop, invalidRect[i].end - invalidRect[i].start + 1, barAreaWidth);
          ctx.fillRect(invalidRect[i].start, barAreaTop, invalidRect[i].end - invalidRect[i].start + 1, barAreaWidth);
        }
        ctx.restore();
      };

      /**
       * Render ruler.
       */
      function renderRuler_v() {

        if (config.ruler == false) return;
        var rulerData = data.getRulerData();

        ctx.save();
        ctx.strokeStyle = config.rulerColor['background'];
        ctx.fillStyle = config.rulerColor['background'];
        ctx.fillRect(rulerAreaLeft, rulerAreaTop, rulerAreaWidth, rulerAreaHeight);

        //todo : start offset calculate time module.
        ctx.beginPath();
        ctx.strokeStyle = config.rulerColor.bar;

        canvasLineDrawStart();

        ctx.moveTo(rulerAreaWidth - config.rulerMargin, rulerAreaTop);
        ctx.lineTo(rulerAreaWidth - config.rulerMargin, rulerAreaHeight - 1);

        for (var i = 0 ; i < rulerData.length ; i += 1) {
          ctx.moveTo(rulerAreaRight - config.rulerMargin, rulerData[i].position);
          ctx.lineTo(rulerAreaRight - 1, rulerData[i].position);

          ctx.font = config.rulerFont;

          if (rulerData[i].dateString.length > 0) {
            ctx.fillStyle = config.rulerColor.date;
            ctx.fillText(rulerData[i].dateString, rulerAreaLeft, rulerData[i].position - 12);
          }

          ctx.fillStyle = config.rulerColor.time;
          ctx.fillText(rulerData[i].timeString, rulerAreaLeft + 2, rulerData[i].position + 4);
        }

        ctx.stroke();
        ctx.closePath();

        canvasTranslateReset();

        ctx.restore();
      };

      function renderRuler_h() {
        if (config.ruler == false) return;

        var rulerData = data.getRulerData();
        var offset = rulerData.pixel / 2;

        ctx.save();
        ctx.strokeStyle = config.rulerColor['background'];
        ctx.fillStyle = config.rulerColor['background'];
        ctx.fillRect(rulerAreaLeft, rulerAreaTop, rulerAreaWidth, rulerAreaHeight);

        //todo : start offset calculate time module.
        ctx.beginPath();
        ctx.strokeStyle = config.rulerColor.bar;

        canvasLineDrawStart();

        ctx.moveTo(rulerAreaLeft, rulerAreaHeight - config.rulerMargin);
        ctx.lineTo(rulerAreaWidth - 1, rulerAreaHeight - config.rulerMargin);

        for (var i = 0 ; i < rulerData.length ; i += 1) {
          ctx.moveTo(rulerAreaRight - rulerData[i].position, rulerAreaBottom - config.rulerMargin);
          ctx.lineTo(rulerAreaRight - rulerData[i].position, rulerAreaTop);

          ctx.font = config.rulerFont;
          ctx.textAlign = "center";

          if (rulerData[i].dateString.length > 0) {
            ctx.fillStyle = config.rulerColor.date;
            ctx.fillText(rulerData[i].dateString, rulerAreaRight - rulerData[i].position + offset, rulerAreaTop + 17);
          }

          ctx.fillStyle = config.rulerColor.time;
          ctx.fillText(rulerData[i].timeString, rulerAreaRight - rulerData[i].position + offset, rulerAreaTop + 32);

          ctx.textAlign = "start";
        }

        ctx.stroke();
        ctx.closePath();

        canvasTranslateReset();

        ctx.restore();
      };

      /**
       *  Render record infomation bar.
       */
      function renderBar_v() {
        var barData = data.getData();
        var deviceCh = parseInt(data.ch());
        var barSize = parseInt((barAreaWidth - (config.barMargin * (deviceCh - 1))) / deviceCh),
            barStart,
            drawStart, drawEnd,
            currInfo, currRecType, currRecColor,
            canvasHeight = self.getHeight();

        ctx.save();
        canvasLineDrawStart();

        for (var ch = 0 ; ch < deviceCh ; ch += 1) {
          barStart = barAreaLeft + barSize * ch + config.barMargin * ch;

          for (var i = 0 ; i < invalidRect.length ; i += 1) {

            if (!barData[ch]) {
              continue;
            }

            drawStart = invalidRect[i].start;
            drawEnd = invalidRect[i].end;
            for (var currPos = drawStart ; currPos <= drawEnd ; currPos += 1) {
              currInfo = barData[ch][canvasHeight - currPos];
              if (angular.isUndefined(currInfo)) currInfo = '0';

              currRecType = config.recType[currInfo];
              if (angular.isUndefined(currRecType)) continue;

              currRecColor = config.recColor[currRecType];
              if (angular.isUndefined(currRecColor)) continue;

              ctx.beginPath();
              ctx.moveTo(barStart, currPos);
              ctx.lineTo(barStart + barSize - 1, currPos);
              ctx.strokeStyle = currRecColor;
              ctx.stroke();
              ctx.closePath();
            }
          }
        }

        canvasTranslateReset();

        ctx.restore();
      };

      function renderBar_h() {
        var barData = data.getData();
        var deviceCh = parseInt(data.ch());
        var barSize = parseInt((barAreaHeight - (config.barMargin * (deviceCh - 1))) / deviceCh),
            barStart,
            drawStart, drawEnd,
            currInfo, currRecType, currRecColor,
            canvasWidth = self.getWidth();

        ctx.save();
        canvasLineDrawStart();

        for (var ch = 0 ; ch < deviceCh ; ch += 1) {
          barStart = barAreaTop + barSize * ch + config.barMargin * ch;

          for (var i = 0 ; i < invalidRect.length ; i += 1) {

            if (!barData[ch]) {
              continue;
            }

            drawStart = invalidRect[i].start;
            drawEnd = invalidRect[i].end;
            for (var currPos = drawStart ; currPos <= drawEnd ; currPos += 1) {
              currInfo = barData[ch][currPos];
              if (angular.isUndefined(currInfo)) currInfo = '0';

              currRecType = config.recType[currInfo];
              if (angular.isUndefined(currRecType)) continue;

              currRecColor = config.recColor[currRecType];
              if (angular.isUndefined(currRecColor)) continue;

              ctx.beginPath();
              ctx.moveTo(currPos, barStart);
              ctx.lineTo(currPos, barStart + barSize - 1);
              ctx.strokeStyle = currRecColor;
              ctx.stroke();
              ctx.closePath();
            }
          }
        }

        canvasTranslateReset();

        ctx.restore();
      };

      /**
       * render playstick
       */
      function renderPlayStick_v() {
        if (playstick.isUnset() || playstick.isHide()) return false;

        var playstickPos = playstick.pos(),
            halfHeight = parseInt(config.rulerMargin / 2),
            selectionColor;

        if (config.mode == 'playback' || config.mode == 'playbackSearch') {
          selectionColor = config.selectionPlaybackColor;
        } else {
          selectionColor = config.selectionColor;
        }

        ctx.save();
        canvasLineDrawStart();

        ctx.beginPath();
        ctx.strokeStyle = ctx.fillStyle = selectionColor;

        ctx.moveTo(barAreaLeft, playstickPos);
        ctx.lineTo(barAreaRight , playstickPos);

        ctx.moveTo(rulerAreaRight - 1, playstickPos);
        ctx.lineTo(rulerAreaRight - config.rulerMargin + 2, playstickPos - halfHeight);
        ctx.lineTo(rulerAreaRight - config.rulerMargin + 2, playstickPos + halfHeight);
        ctx.lineTo(rulerAreaRight - 1, playstickPos);

        ctx.stroke();
        ctx.closePath();
        ctx.fill();
        canvasTranslateReset();

        ctx.restore();
      };

      function renderPlayStick_h() {
        if (playstick.isUnset() || playstick.isHide()) return false;

        var playstickPos = playstick.pos(),
            halfWidth = parseInt(config.rulerMargin / 2),
            selectionColor;

        if (config.mode == 'playback' || config.mode == 'playbackSearch') {
          selectionColor = config.selectionPlaybackColor;
        } else {
          selectionColor = config.selectionColor;
        }

        ctx.save();
        canvasLineDrawStart();

        ctx.beginPath();
        ctx.strokeStyle = ctx.fillStyle = selectionColor;

        ctx.moveTo(playstickPos, barAreaTop);
        ctx.lineTo(playstickPos, barAreaBottom);

        ctx.moveTo(playstickPos, barAreaTop - 1);
        ctx.lineTo(playstickPos - halfWidth, barAreaTop - config.rulerMargin + 2);
        ctx.lineTo(playstickPos + halfWidth, barAreaTop - config.rulerMargin + 2);
        ctx.lineTo(playstickPos, barAreaTop - 1);

        ctx.stroke();
        ctx.closePath();
        ctx.fill();
        canvasTranslateReset();

        ctx.restore();
      };

      /**
       *  render section.
       */
      function renderSection_v() {
        if (section.isUnset() || section.isHide()) return false;

        var sectionStart = section.startPos(),
            sectionEnd = section.endPos(),
            selectionColor;

        selectionColor = config.selectionColor;

        ctx.save();
        canvasLineDrawStart();

        ctx.beginPath();
        ctx.globalAlpha = config.selectionAlpha;
        ctx.strokeStyle = ctx.fillStyle = selectionColor;

        for (var j = sectionStart ; j <= sectionEnd; j += 1) {
          for (var i = 0 ; i < invalidRect.length ; i += 1) {
            if (invalidRect[i].start <= j && j <= invalidRect[i].end) {
              ctx.moveTo(barAreaLeft, j);
              ctx.lineTo(barAreaRight, j);
            }
          }
        }
        ctx.stroke();
        ctx.closePath();

        ctx.globalAlpha = 1;
        canvasTranslateReset();
        ctx.restore();
      };

      function renderSection_h() {
        if (section.isUnset() || section.isHide()) return false;

        var sectionStart = section.startPos(),
            sectionEnd = section.endPos(),
            selectionColor;

        selectionColor = config.selectionColor;

        ctx.save();
        canvasLineDrawStart();

        ctx.beginPath();
        ctx.globalAlpha = config.selectionAlpha;
        ctx.strokeStyle = ctx.fillStyle = selectionColor;

        for (var j = sectionStart ; j <= sectionEnd; j += 1) {
          for (var i = 0 ; i < invalidRect.length ; i += 1) {
            if (invalidRect[i].start <= j && j <= invalidRect[i].end) {
              ctx.moveTo(j, barAreaTop);
              ctx.lineTo(j, barAreaBottom);
            }
          }
        }
        ctx.stroke();
        ctx.closePath();

        ctx.globalAlpha = 1;
        canvasTranslateReset();
        ctx.restore();
      };

      /**
       * render debug information.
       */
      self.debug = function(_name, _value) {
        if (_name) {
          debugData[_name] = _value;
        }
      };

      self.renderDebug = function() {
        var idx = 0,
            length,
            drawStart, drawEnd, currPos;

        if (!config.debug) return;

        //self.debug('sectionStart', section.startPos());
        //self.debug('sectionEnd', section.endPos());
        //self.debug('invalid length', invalidRect.length);
        //self.debug('ruler w', '' + rulerAreaLeft + ', ' + rulerAreaWidth + ', ' + rulerAreaRight);
        //self.debug('ruler h', '' + rulerAreaTop + ', ' + rulerAreaHeight + ', ' + rulerAreaBottom);
        //self.debug('bar w', '' + barAreaLeft + ', ' + barAreaWidth + ', ' + barAreaRight);
        //self.debug('bar h', '' + barAreaTop + ', ' + barAreaHeight + ', ' + barAreaBottom);
        self.debug('bar area top : ', barAreaTop);
        self.debug('bar area bot : ', barAreaBottom);
        self.debug('bar area lef : ', barAreaLeft);
        self.debug('bar area rig : ', barAreaRight);
        for (var i = 0 ; i < invalidRect.length ; i += 1) {
          self.debug('invalid ' + i, invalidRect[i].start + ' , ' + invalidRect[i].end);
        }

        length = Object.keys(debugData).length;

        ctx.save();

        ctx.fillStyle='white';
        ctx.fillRect(10, 10, 500, length * 15);
        ctx.font="13px sans-serif";
        ctx.globalAlpha=1;
        ctx.fillStyle='black';

        for (var i in debugData) {
          ctx.fillText(i + ' : ' + debugData[i], 10, 10 + 15 * (idx + 1));
          idx += 1;
        }

        canvasLineDrawStart();


        for (var i = 0 ; i < invalidRect.length ; i += 1) {

          drawStart = invalidRect[i].start;
          drawEnd = invalidRect[i].end;

          ctx.beginPath();
          ctx.strokeStyle = '#ff0000';

          for (var currPos = drawStart ; currPos <= drawEnd ; currPos += 1) {

            if (config.direction == 'vertical') {
              ctx.moveTo(rulerAreaLeft, currPos);
              ctx.lineTo(5, currPos);
            } else {
              ctx.moveTo(currPos, rulerAreaTop);
              ctx.lineTo(currPos, 5);
            }
          }
          ctx.stroke();
          ctx.closePath();
        }

        canvasTranslateReset();

        ctx.restore();
      };

      /**
       * Set invalid rectangle for redraw bar area.
       * @param {number} _x
       * @param {number} _y
       * @param {number} _dx
       * @param {number} _dy
       */
      function setInvalidRectAll_v() {
        playstick.getPaintData();
        section.getPaintData();
        setInvalidRect_v(NaN, self.getHeight(), NaN, self.getHeight() - 1);
      };

      function setInvalidRectAll_h() {
        playstick.getPaintData();
        section.getPaintData();
        setInvalidRect_h(self.getWidth(), NaN, self.getWidth() - 1, NaN);
      };

      function setInvalidRect_v(_x, _y, _dx, _dy) {
        var start, end;

        if (isNaN(_y) || isNaN(_dy)) return false;

        if (_dy < 0) {
          start = _y;
          end = _y - _dy - 1;
        } else {
          start = _y - _dy - 1;
          end = _y;
        }

        invalidRect.push({
          start: start,
          end: end
        });
      };

      function setInvalidRect_h(_x, _y, _dx, _dy) {
        var start, end;

        if (isNaN(_x) || isNaN(_dx)) return false;

        if (_dx < 0) {
          start = _x;
          end = _x - _dx - 1;
        } else {
          start = _x - _dx - 1;
          end = _x;
        }

        invalidRect.push({
          start: start,
          end: end
        });
      };

      self.setInvalidList = function(_array) {
        invalidRect = invalidRect.concat(_array);
      };

      self.clearInvalidRect = function() {
        invalidRect = [];
      };

      /**
       * @param {number} _x x of point.
       * @param {number} _y y of point.
       *
       * @return {boolean} If (x, y) in record bar area of canvas, return true.
       *                   else return false.
       */
      self.isBarArea = function(_x, _y) {
        if (barAreaLeft <= _x && _x <= barAreaRight
          && barAreaTop <= _y && _y <= barAreaBottom) {
          return true;
        } else {
          return false;
        }
      };

      /**
       * Canvas properties Getter/Setter
       */
      self.getHeight = function() {
        return canvas.height;
      };

      self.getWidth = function() {
        return canvas.width;
      };

      self.setCanvasSize = function(_height, _width) {
        if (canvas.height != _height) canvas.height = _height;
        if (canvas.width != _width) canvas.width = _width;
        setSizeToClientSize();
        data.setCanvasSize(_height, _width);
      };

      /**
       * Reset height & width of canvas.
       */
      function setHeightToClientSize_v() {
        // if (canvas.height != canvas.clientHeight) {
        //   canvas.height = canvas.clientHeight;
        // }

        rulerAreaTop = barAreaTop = 0;
        rulerAreaHeight = barAreaHeight = self.getHeight();
        rulerAreaBottom = barAreaBottom = self.getHeight();
      };

      function setWidthToClientSize_v() {
        // if (canvas.width != canvas.clientWidth) {
        //   canvas.width = canvas.clientWidth;
        // }

        if (config.ruler) {
          rulerAreaLeft = 0;
          rulerAreaWidth = config.rulerWidth;
          rulerAreaRight = config.rulerWidth;
          barAreaLeft = config.rulerWidth;
          barAreaWidth = self.getWidth() - barAreaLeft;
          barAreaRight = self.getWidth();
        } else {
          barAreaLeft = 0;
          barAreaWidth = self.getWidth();
          barAreaRight = self.getWidth();
        }
      };

      function setHeightToClientSize_h() {
        // if (canvas.height != canvas.clientHeight) {
        //   //canvas.height = canvas.clientHeight;
        // }

        if (config.ruler) {
          rulerAreaTop = 0;
          rulerAreaHeight = config.rulerWidth;
          rulerAreaBottom = config.rulerWidth;
          barAreaTop = config.rulerWidth;
          barAreaHeight = self.getHeight() - barAreaTop;
          barAreaBottom = self.getHeight();
        } else {
          rulerAreaTop = 0;
          barAreaHeight = self.getHeight();
          barAreaBottom = self.getHeight();
        }
      };

      function setWidthToClientSize_h() {
        // if (canvas.width != canvas.clientWidth) {
        //   //canvas.width = canvas.clientWidth;
        // }

        rulerAreaLeft = barAreaLeft = 0;
        rulerAreaWidth = barAreaWidth = self.getWidth();
        rulerAreaRight = barAreaRight = self.getWidth();
      };

      function setSizeToClientSize() {
        self.setWidthToClientSize();
        self.setHeightToClientSize();
        //this.printCanvasSize();
      };

      self.printCanvasSize = function() {
        //console.log('canvas size : ' + canvas.height + 'px, ' + canvas.width + 'px');
        //console.log('canvas size : ' + canvas.clientHeight + 'px, ' + canvas.clientWidth + 'px(client)');
      };

      /**
       * connect method
       */
      if (ctx == null) {
        self.isBarArea = function() {};
        self.clearRect = function() {};
        self.renderRuler = function() {};
        self.renderBar = function() {};
        self.renderPlayStick = function() {};
        self.renderSection = function() {};
        self.setInvalidRectAll = function() {};
        self.setInvalidRect = function() {};
        self.setHeightToClientSize = function() {};
        self.setWidthToClientSize = function() {};
        self.renderDebug = function() {};
      } else {

        if (config.direction == 'vertical') {
          self.clearRect = clearRect_v;
          self.renderRuler = renderRuler_v;
          self.renderBar = renderBar_v;
          self.renderPlayStick = renderPlayStick_v;
          self.renderSection = renderSection_v;
          self.setInvalidRectAll = setInvalidRectAll_v;
          self.setInvalidRect = setInvalidRect_v;
          self.setHeightToClientSize = setHeightToClientSize_v;
          self.setWidthToClientSize = setWidthToClientSize_v;
        } else {
          self.clearRect = clearRect_h;
          self.renderRuler = renderRuler_h;
          self.renderBar = renderBar_h;
          self.renderPlayStick = renderPlayStick_h;
          self.renderSection = renderSection_h;
          self.setInvalidRectAll = setInvalidRectAll_h;
          self.setInvalidRect = setInvalidRect_h;
          self.setHeightToClientSize = setHeightToClientSize_h;
          self.setWidthToClientSize = setWidthToClientSize_h;
        }
      }

      Initialize();

      return true;
    };

    /**
     * TimelineCanvas prototype
     */
    TimelineCanvas.prototype = {
      /*
       *  rendering canvas
       *    - resize canvas.
       *    - initialize canvas.
       *    - calculate invalid rect.
       *    - draw timeline bars, selections, ruler.
       *  @redraw {boolean=}
       *    - if true, need reseze canvas.
       *    - if false, don't need rezise canvas.
       */
      render: function() {
        this.clearRect();
        this.renderRuler();
        this.renderBar();
        this.renderPlayStick();
        this.renderSection();
        this.renderDebug();
        this.clearInvalidRect();
      }
    };

    return TimelineCanvas;
  });
