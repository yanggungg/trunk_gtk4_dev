/*
 *  timeline.js
 *
 * @ng-model {=object}
 *  - mode {=String}  live,
 *  - time {=Date}    JS Date object of Timeline.
 *
 */

'use strict';

angular.module('webra.widget.tpls.timeline', ['template/widget/timeline.html']);

angular.module('webra.widget.timeline', [
  'webra.module.time',
  'webra.module.info',
  'webra.widget.tpls.timeline',
  'webra.widget.timeline.playstick',
  'webra.widget.timeline.section',
  'webra.widget.timeline.canvas',
  'webra.widget.timeline.data',
  'ngResize'
  ])

  //////////////////////////////////////////////////////////////////////////////
  //  Constants
  .constant('widgetTimelineConfig', {
    direction : 'vertical',

    modeList: ['live', 'liveSearch', 'playback', 'playbackSearch'],
    mode: 'live',

    searchHoldTime: 10, //second

    // default channel
    ch: 1,
    chLabel: false,
    chLabelMargin: 10, // pixel

    barMargin : 2, //pixel

    ruler     : true,
    rulerFont : 'bold 13px Arial',
    rulerWidth: 45, //pixel.
    rulerMargin: 5, //pixel.
    rulerColor: {
      background: '#273b57',
      bar :       '#F8F8F2',
      date:       '#E6DB74',
      time:       '#ffffff'
    },

    selection: true,
    nodragable: false,
    playdragable: false,
    sectionBoundary: 5, // pixel
    selectionColor: '#00FFFF',
    selectionAlpha: 0.35, // 0 - 1
    selectionPlaybackColor: '#00FF00',

    paintRange: 5,

    // recType reference.
    // Enum of REC_TYPE_E in src/nfgui/viewers/objects/ixtimeline.h
    recType: {
      '-1': 'unknown',
      '0' : 'nothing',
      '1' : 'timer',
      '2' : 'alarm',
      '3' : 'motion',
      '4' : 'userevt',
      '5' : 'panic',
      '6' : 'prerec',
      '7' : 'nothing_i',
      '8' : 'timer_i',
      '9' : 'alarm_i',
      '10': 'motion_i',
      '11': 'userevt_i',
      '12': 'panic_i',
      '13': 'prerec_i'
    },

    // itx default type.
    recColor: {
      'unknown'   : null,
      'nothing'   : '#16222b',
      'timer'     : '#2c5a27',
      'alarm'     : '#fe0000',
      'motion'    : '#00befe',
      'userevt'   : null,
      'panic'     : '#fbfe00',
      'prerec'    : '#00ff00',
      'nothing_i' : null,
      'timer_i'   : null,
      'alarm_i'   : null,
      'motion_i'  : null,
      'userevt_i' : null,
      'panic_i'   : null,
      'prerec_i'  : null
    },

    zoomStep: 6, // 0 ~ 5. out 0 ~ 5 in

    zoomSecPerInterval: [
      3600,
      3600,
      3600,
      3600,
      3600,
      3600,
      900
    ],

    zoomSecPerPixel: [
      600,
      108,
      48,
      24,
      16,
      9,
      3
    ],

    // zoomstep 0 for search
    zoomStepMin: 1,
    zoomStepMax: 6,

    // TODO
    // channel msk

    // callback
    //modeChanged: angular.noop,
    //timeChanged: angular.noop,
    playstickDclicked : angular.noop,
    sectionDclicked : angular.noop,
    contextmenuClick : angular.noop,

    debug: false
  })

  //////////////////////////////////////////////////////////////////////////////
  // Controller
  .controller('widgetTimelineCtrl', [
    '$scope',
    '$rootScope',
    '$attrs',
    '$element',
    'widgetTimelineConfig',
    'timeModule1',
    'infoModule',
    'TimelinePlaystick',
    'TimelineSection',
    'TimelineCanvas',
    'TimelineData',
    function ($scope, $rootScope, $attrs, $element, configuration, timeModule1, infoModule, Playstick, Section, Canvas, Data) {

    var self = this;

    var ngModelCtrl = { $setViewValue: angular.noop },
        isVertical = false;

    var computeX = NaN,
        computeY = NaN,

        prevMousePoint = {x: NaN, y: NaN};

    // status
    var dragTarget = 'NO_TARGET';

    // classes
    var playstick = null,
        section = null,
        canvas = null,
        data = null;

    $scope.externalPlaystickEvent = false;
    $scope.externalSectionStartEvent = false;
    $scope.externalSectionEndEvent = false;

    /////////////////////////////////////////////////////////////////
    // don't use below vals direct. use $scope.timelineMode() & $scope.currTime()
    $scope.currMode = null;
    //$scope.currTime = null;
    /////////////////////////////////////////////////////////////////

    $scope.lastMode = null;
    $scope.lastRefreshTime = null;
    $scope.activexTime = null;
    $scope.activexMode = null;

    $scope.configuration = {};

    for(var i in configuration) {
      if (angular.isDefined($attrs[i]) == false) {
        $scope.configuration[i] = configuration[i];
      } else {
        switch(typeof configuration[i]) {
          case 'boolean':
            $scope.configuration[i] = $attrs[i] == 'true' ? true : false;
            break;
          case 'number':
            $scope.configuration[i] = parseInt($attrs[i], 10);
            break;
          case 'function':
            $scope.configuration[i] = $scope[i];
            break;
          default:
            $scope.configuration[i] = $attrs[i];
            break;
        }
      }
    }

    ////////////////////////////////////////////////////////////////////////////
    // Initialize
    this.init = function ( _ngModelCtrl ) {

      ngModelCtrl = _ngModelCtrl;
      window.ngModelCtrl = ngModelCtrl;

      if (angular.isDefined(ngModelCtrl)) {
        ngModelCtrl.$render = $scope.modelUpdate;
      } else {
        console.error("Timeline's ngModelCtrl is undefined");
      }

      // value initialize.
      if ($scope.configuration.modeList.indexOf($scope.mode) < 0) {
        $scope.mode = $scope.configuration.mode = $scope.configuration.modeList[0];
        console.error('mode error. set ' + $scope.configuration.mode + ' mode.');
      }

      $scope.searchTimelineStyle(infoModule.max_channel);

      if (angular.isDefined($scope.ch) == false) {
        $scope.ch = infoModule.max_channel;
      }
      
      if( infoModule.vendor == 'DAYOU' ){
        $scope.configuration.recColor.alarm = '#ffff00';  // alarm : 알람/센서
        $scope.configuration.recColor.motion = '#ff64ff'; // motion : 모션
        $scope.configuration.recColor.timer = '#0000ff'; // continuous : 연속
        $scope.configuration.recColor.prerec = '#00ff00'; // prerecording : 사전
        $scope.configuration.recColor.panic = '#ff0000'; // panic : 긴급
      }

      data = new Data($scope.ch, $scope.configuration, $scope.dataRefreshed,
        $element[0].offsetHeight ,$element[0].offsetWidth);
      playstick = new Playstick($scope.configuration, data, $scope.playstickChanged);
      section = new Section($scope.configuration, data, $scope.sectionChanged);
      canvas = new Canvas($element[0], playstick, section, data,
        $scope.configuration, $element[0].offsetHeight, $element[0].offsetWidth);

      //console.log('init');
      $rootScope.$broadcast('timeline:initialized');
    };

    ////////////////////////////////////////////////////////////////////////////
    // ng-model update.
    $scope.modelUpdate = function() {
      var date = ngModelCtrl.$modelValue ? new timeModule1( ngModelCtrl.$modelValue ) : null;

      if ( isNaN(date) ) {
        $log.error('Timeline directive: "ng-model" value error');
      } else {
        data.currTime(date);
      }
    };

    // mode get/set
    $scope.timelineMode = function(_mode) {
      if (_mode) {

        if (_mode.indexOf('Search') >= 0) {
          $scope.lastRefreshTime = new timeModule1() + $scope.configuration.searchHoldTime;
          if ($scope.currMode == 'liveSearch' || $scope.currMode == 'playbackSearch') return;
        }

        $scope.lastMode = $scope.currMode;
        $scope.currMode = _mode;
        canvas.mode(_mode);

        if ($scope.externalModeEvent == false) {
          // TODO: fix;
          setTimeout(function() {
            $scope.$apply(function () {
              $scope.mode = _mode;
            });
          }, 0);
        }

        $scope.render('mode change');
        $scope.externalModeEvent = false;
        return true;
      } else {
        return $scope.currMode;
      }
    };

    // time get/set
    $scope.currTime = function(_time) {
      if (_time) {
        data.currTime(_time);
        self.selectionUpdate();
        ngModelCtrl.$setViewValue( new timeModule1(data.currTime()) );
        return true;
      } else {
        return data.currTime();
      }
    };

    $scope.startTime = function(_time) {
      if (_time) {
        data.startTime(_time);
        self.selectionUpdate();
        ngModelCtrl.$setViewValue( new timeModule1(data.startTime()) );
        return true;
      } else {
        return data.startTime();
      }
    };

    $scope.$watch('ch', function(newValue, oldValue) {
      if (newValue != oldValue) data.ch(newValue);
    });

    $scope.$watch('mode', function(newValue, oldValue) {
      $scope.externalModeEvent = true;
      if ( newValue != $scope.timelineMode() || newValue.indexOf('Search') >= 0
        && $scope.configuration.modeList.indexOf($scope.mode) >= 0) {
        $scope.timelineMode(newValue);
      }
    });

    $scope.$watch('playstickTime', function(newValue, oldValue) {
      if (typeof newValue != "undefined") {
        if (newValue == null) {
          $scope.externalPlaystickEvent = true;
          playstick.clear();
          return;
        }
        newValue = new timeModule1(newValue);
      } else {
        return;
      }

      $scope.externalPlaystickEvent = true;

      if (typeof oldValue != "undefined") {
        oldValue = new timeModule1(oldValue);
        if (newValue.valueOf() != oldValue.valueOf()) {
          playstick.time(newValue);
          playstick.show();
        }
      } else {
        playstick.time(newValue);
        playstick.show();
      }
    });

    $scope.playstickChanged = function(_changed) {
      // render
      switch (_changed.reason) {
        case 'update':
          break;
        default:
          $scope.render('playstick changed [' + _changed.reason + ']');
          break;
      }

      // apply
      switch (_changed.reason) {
        case 'time':
        case 'pos':
          if ($scope.externalPlaystickEvent == false) {
            $scope.$apply(function () {
              $scope.playstickTime = _changed.time;
            });
          }
          break;
        default:
          break;
      }
      $scope.externalPlaystickEvent = false;
    };

    $scope.$watch('sectionStartTime', function(newValue, oldValue) {
      if (typeof newValue != "undefined") {
        if (newValue == null) {
          $scope.externalSectionStartEvent = true;
          section.clear();
          return;
        }
        newValue = new timeModule1(newValue);
      } else {
        return;
      }

      $scope.externalSectionStartEvent = true;

      if (typeof oldValue != "undefined") {
        oldValue = new timeModule1(oldValue);
        if (newValue.valueOf() != oldValue.valueOf()) {
          section.startPos(data.getPosByTime(newValue));
          section.show();
        }
      } else {
        section.startPos(data.getPosByTime(newValue));
        section.show();
      }
    });

    $scope.$watch('sectionEndTime', function(newValue, oldValue) {
      if (typeof newValue != "undefined") {
        if (newValue == null) {
          if (isNaN(section.endPos()) == true) {
            return;
          }
          $scope.externalSectionEndEvent = true;
          section.clearEnd();
          return;
        }
        newValue = new timeModule1(newValue);
      } else {
        return;
      }

      $scope.externalSectionEndEvent = true;

      if (typeof oldValue != "undefined") {
        oldValue = new timeModule1(oldValue);
        if (newValue.valueOf() != oldValue.valueOf()) {
          section.endPos(data.getPosByTime(newValue));
          section.show();
        }
      } else {
        section.endPos(data.getPosByTime(newValue));
        section.show();
      }
    });

    $scope.sectionChanged = function(_changed) {
      // render
      switch (_changed.reason) {
        case 'update':
        //case 'move':
          break;
        default:
          $scope.render('section changed [' + _changed.reason + ']');
          break;
      }

      // apply
      switch (_changed.reason) {
        case 'startTime':
        case 'startPos':
          if ($scope.externalSectionStartEvent == false && $scope.sectionStartTime != _changed.startTime) {
            $scope.$apply(function () {
              $scope.sectionStartTime = _changed.startTime;
            });
          }
          break;
        case 'endTime':
        case 'endPos':
        case 'clearEnd':
          if ($scope.externalSectionEndEvent == false && $scope.sectionEndTime != _changed.endTime) {
            $scope.$apply(function () {
              $scope.sectionEndTime = _changed.endTime;
            });
          }
          break;
        case 'move':
        case 'pos':
        case 'clear': // section can be cleared only by timeline widget code.
          if ($scope.externalSectionStartEvent == true || $scope.externalSectionEndEvent == true) {
            setTimeout(function() {
              $scope.$apply(function () {
                $scope.sectionStartTime = _changed.startTime;
              });
              $scope.$apply(function () {
                $scope.sectionEndTime = _changed.endTime;
              });
            }, 0);
          } else {
            if ($scope.sectionStartTime != _changed.startTime) {
              $scope.$apply(function () {
                $scope.sectionStartTime = _changed.startTime;
              });
            }
            if ($scope.sectionEndTime != _changed.endTime) {
              $scope.$apply(function () {
                $scope.sectionEndTime = _changed.endTime;
              });
            }
          }
          break;
        default:
          break;
      }
      $scope.externalSectionStartEvent = false;
      $scope.externalSectionEndEvent = false;

    };

    $scope.searchTimelineStyle = function(ch) {
      if($scope.configuration.direction == 'horizontal') {
        switch(ch) {
          case 32:
            $element.css('height', '500px');
            break;
  
          default:
            break;
        }
      }
    }
    ////////////////////////////////////////////////////////////////////////////
    // Rendering

    /*  @description Timeline renderer.
     *    - Call canvas renderer.
     *    - Call datepicker renderer.
     *    - Call action bar renderer.
     *  @param {string} type event type of caller for cvRender function.
     */
    $scope.render = function(type) {

      if (angular.isObject(canvas) == false) return;

      ////console.log('render timeline cuz - ' + type);

      canvas.debug('mode', $scope.timelineMode());
      //canvas.debug('dragTarget', dragTarget);
      canvas.debug('curr  time', data.currTime());
      canvas.debug('start time', data.startTime())
      canvas.debug('stick time', playstick.time());
      canvas.debug('stick pos', playstick.pos());
      canvas.debug('sec st time', section.getStartTime());
      canvas.debug('sec ed time', section.getEndTime());
      canvas.debug('sec st pos', section.startPos());
      canvas.debug('sec ed pos', section.endPos());

      canvas.debug('zoomstep', data.zoomStep());

      if (playstick.isPaint() == false) {
        canvas.setInvalidList(playstick.getPaintData());
      }
      if (section.isPaint() == false) {
        canvas.setInvalidList(section.getPaintData());
      }

      canvas.render();
    };

    ////////////////////////////////////////////////////////////////////////////
    // methods

    /*
     *  @param {number=} x of mouse
     *  @param {number=} y of mouse
     *
     *  @return {string=} Return string of mouse position.
     *    - OUT_OF_BOUND
     *    - NO_SECTION
     *    - IN_SECTION
     *    - UPPER_OUTSIDE_OF_SECTION
     *    - LOWER_OUTSIDE_OF_SECTION
     *    - PLAYSTICK_BOUNDARY
     *    - UPPER_BOUNDARY
     *    - LOWER_BOUNDARY
     */
    this.getMousePosition = function(x, y) {

      if (canvas.isBarArea(x, y) != true) return 'OUT_OF_BOUND';

      if (section.isSet()) {
        if (section.isArea(x, y) == true) {
          if (section.isOverStart(x, y)) {
            return 'UPPER_BOUNDARY';
          } else if (section.isOverEnd(x, y)) {
            return 'LOWER_BOUNDARY';
          } else {
            return 'IN_SECTION';
          }
        } else {
          if (section.isOverStart(x, y)) {
            return 'UPPER_BOUNDARY';
          } else if (section.isOverEnd(x, y)) {
            return 'LOWER_BOUNDARY';
          } else if (section.isUpperArea(x, y)) {
            return 'UPPER_OUTSIDE_OF_SECTION';
          } else {
            return 'LOWER_OUTSIDE_OF_SECTION';
          }
        }
      }

      if(playstick.isOverStick(x, y) == true) {
        return 'PLAYSTICK_BOUNDARY';
      }

      return 'NO_SECTION';
    };

    /**
     * Calculate delta position between previous x, y and current x, y
     * need prevMousePoint
     * @param  {[type]} x [description]
     * @param  {[type]} y [description]
     * @return {[type]}   [description]
     */
    this.getDeltaPosition = function(x, y) {
      if (isNaN(x) || isNaN(y)) return false;
      if (!prevMousePoint) return false;
      if (isNaN(prevMousePoint.x) || isNaN(prevMousePoint.y)) return false;

      return {
        x: x - prevMousePoint.x,
        y: y - prevMousePoint.y
      };
    };

    this.playstickClear = function() {
      if (playstick.isUnset()) return false;
      playstick.clear();

      return true;
    };

    this.sectionClear = function() {
      if (section.isUnset()) return false;
      //section.clear();
      section.clearEnd();

      return true;
    };

    this.playbackCurrSelection = function() {
      if (playstick.isSet()) {
        if (angular.isFunction($scope.configuration.playstickDclicked) == true) {
          $scope.requestPlayback = true;
          $scope.configuration.playstickDclicked(
            {
              data: new timeModule1(playstick.time())
            }
          );
        }
      }
      if (section.isSet()) {
        if (angular.isFunction($scope.configuration.sectionDclicked) == true) {
          $scope.requestPlayback = true;
          $scope.configuration.sectionDclicked(
            {
              start: new timeModule1(section.getStartTime()),
              end: new  timeModule1(section.getEndTime())
            }
          );
        }
      }
    };

    this.selectionUpdate = function() {
      if (angular.isObject(playstick) == true && angular.isFunction(playstick.isSet) == true) {
        if (playstick.isSet())
          playstick.update();
      }

      if (angular.isObject(section) == true && angular.isFunction(section.isSet) == true) {
        if (section.isSet())
          section.update();
      }
    };
    ////////////////////////////////////////////////////////////////////////////
    // mouse event handlers

    this.normalizeMousePoint = function($event) {
      var target = $event.target || $event.srcElement,
        rect = target.getBoundingClientRect(),
        offsetX = $event.clientX - rect.left,
        offsetY = $event.clientY - rect.top;

      return {x: offsetX, y: offsetY};
    }
    /*
     * $element resize event.
     */
    $scope.setDimensions = function($event, _height, _width) {
      var height = _height ? _height : $element[0].offsetHeight,
          width  = _width ? _width : $element[0].offsetWidth;

      canvas.setCanvasSize(height, width);
    };

    $scope.cvMouseUp = function($event) {

      if ($event.which == 1) {
        // left
        $scope.cvMouseLeftUp($event);

      } else if ($event.which == 2) {
        // wheel
        $event.stopPropagation();
        $event.preventDefault ();
        return false;

      } else if ($event.which == 3) {
        // right
        $scope.cvMouseRightUp($event);

      } else {
        $event.stopPropagation();
        $event.preventDefault ();
      }
    };

    /**
     * canvas mouse left up event
     */
    $scope.cvMouseLeftUp = function($event) {

      var point = self.normalizeMousePoint($event);
      var x = point.x;
      var y = point.y;
      var dPos = self.getDeltaPosition(x, y);

      canvas.debug('x', x);
      canvas.debug('y', y);

      switch (dragTarget) {
        case 'PLAYSTICK':
          break;

        case 'SECTION_START':
          break;

        case 'SECTION_END':
          if (section.isSet()) {
            // section
            section.show();

            if ($scope.timelineMode() == 'playback') {
              playstick.show();
            } else {
              playstick.hide();
            }

          } else {
            // playstick
            section.hide();
            playstick.pos(x, y);
            playstick.show();
          }
          break;

        case 'SECTION':
          break;

        case 'NO_TARGET':
          break;

        default:
          break;
      }

      if ($scope.timelineMode() == 'playback' && playstick.isSet() == true && section.isUnset() == true && dragTarget != 'NO_TARGET') {
        self.playbackCurrSelection();
      }

      dragTarget = 'NO_TARGET';
    };

    $scope.cvMouseRightUp = function($event) {

      if (playstick.isSet()) {
        if ($scope.timelineMode() != 'playback') {
          self.playstickClear();
        }
      }

      if (section.isSet()) {
        // popup
        if (angular.isFunction($scope.configuration.contextmenuClick) == true) {
          $scope.configuration.contextmenuClick({
            context: {
              event: $event,
              startTime: new timeModule1(section.getStartTime()),
              endTime: new timeModule1(section.getEndTime())
            }
          });
        }
      } else {
      }
    }

    /**
     * canvas mouse down event
     */
    $scope.cvMouseDown = function($event) {

      if ($event.which == 1) {
        // left
        $scope.cvMouseLeftDown($event)
        $event.stopPropagation();
        $event.preventDefault ();;

      } else if ($event.which == 2) {
        // wheel
        return false;

      } else if ($event.which == 3) {
        // right
         $scope.cvMouseRightDown($event);
      } else {
        $event.stopPropagation();
        $event.preventDefault ();
      }
    }

    /**
     * canvas mouse left down event
     */
    $scope.cvMouseLeftDown = function($event) {
      var point = self.normalizeMousePoint($event);
      var x = point.x;
      var y = point.y;
      var mOver = self.getMousePosition(x, y);

      canvas.debug('mouse over', mOver);

      dragTarget = 'NO_TARGET';
      prevMousePoint = {x: x, y: y};

      switch (mOver) {
        case 'OUT_OF_BOUND':
          break;

        case 'PLAYSTICK_BOUNDARY':
            dragTarget = 'PLAYSTICK';
            break;

        case 'NO_SECTION':
          if ($scope.configuration.nodragable) break;
          else if ($scope.configuration.playdragable) {
            var prevPos;

            dragTarget = 'PLAYSTICK';

            playstick.pos(x, y);
            playstick.show();
          } else {
            dragTarget = 'SECTION_END';
            section.startPos(x, y);
          }
          break;

        case 'IN_SECTION':
          dragTarget = 'SECTION';
          break;

        case 'UPPER_OUTSIDE_OF_SECTION':
        case 'LOWER_OUTSIDE_OF_SECTION':
          self.sectionClear();
          break;

        case 'UPPER_BOUNDARY':
          dragTarget = 'SECTION_START';
          break;

        case 'LOWER_BOUNDARY':
          dragTarget = 'SECTION_END';
          break;

        default:
          break;
      }
    };

    $scope.cvMouseRightDown = function($event) {
      ////console.log($scope.timelineMode());
    };

    /*
     * canvas double click event
     */
    $scope.cvDbClick = function($event) {

      $event.stopPropagation();
      $event.preventDefault ();

      if ($event.which == 1) {
        // left
        $scope.svMouseLeftDoubleClick($event);
      } else if ($event.which == 2) {
        // wheel
        $scope.svMouseWheelDoubleClick($event);
        return false;
      } else if ($event.which == 3) {
        // right
        $scope.svMouseRightDoubleClick($event);
        return false;
      }
    };

    $scope.svMouseLeftDoubleClick = function($event) {
      self.playbackCurrSelection();
    };

    $scope.svMouseRightDoubleClick = function($event) {
      $event.stopPropagation();
      $event.preventDefault ();
    };

    $scope.svMouseWheelDoubleClick = function($event) {
      $event.stopPropagation();
      $event.preventDefault ();
    };

    $scope.cvMouseMove = function($event) {

      var point = self.normalizeMousePoint($event);
      var x = point.x;
      var y = point.y;
      var dPos = self.getDeltaPosition(x, y);
      var mOver = self.getMousePosition(x, y);

      canvas.debug('x', x);
      canvas.debug('y', y);
      //canvas.debug('dx', dPos.x);
      //canvas.debug('dy', dPos.y);
      canvas.debug('mouse over', mOver);

      if ($scope.configuration.direction == 'vertical' && dPos.y != 0
        || $scope.configuration.direction != 'vertical' && dPos.x != 0) {

        switch (dragTarget) {
          case 'PLAYSTICK':
            playstick.pos(x, y);

            break;

          case 'SECTION_START':

            if (section.startPos(x, y) == -1) {
              dragTarget = 'SECTION_END';
            }

            prevMousePoint = {x: x, y: y};
            section.show();
            break;

          case 'SECTION_END':

            if (section.endPos(x, y) == -1) {
              dragTarget = 'SECTION_START';
            }

            if ($scope.timelineMode() != 'playback') {
              self.playstickClear();
            }

            prevMousePoint = {x: x, y: y};
            section.show();
            break;

          case 'SECTION':
            section.moveEachPos(dPos.x, dPos.y);
            prevMousePoint = {x: x, y: y};
            section.show();
            break;

          case 'NO_TARGET':
            break;

          default:
            break;
        }
      }

      switch (mOver) {

        case 'IN_SECTION':
          $element.css('cursor', 'pointer')
          break;

        case 'PLAYSTICK_BOUNDARY':
        case 'UPPER_BOUNDARY':
        case 'LOWER_BOUNDARY':
          if ($scope.configuration.direction == 'vertical') {
            $element.css('cursor', 'ns-resize');
          } else {
            $element.css('cursor', 'ew-resize');
          }
          break;

        case 'UPPER_OUTSIDE_OF_SECTION':
        case 'LOWER_OUTSIDE_OF_SECTION':
        case 'NO_SECTION':
        case 'OUT_OF_BOUND':
        default:
          $element.css('cursor', 'auto');
          break;
      }
    };

    $scope.cvMouseWheel = function($event) {
      if ($scope.configuration.direction == 'vertical') {
        if ($event.wheelDelta > 0 || $event.detail < 0) {
          // scroll up
          $scope.btnMoveUp();
        } else {
          // scroll down
          $scope.btnMoveDown();
        }
      } else { // horizontal
        if ($event.wheelDelta > 0 || $event.detail < 0) {
          // scroll up
          $scope.btnZoomIn();
        } else {
          // scroll down
          $scope.btnZoomOut();
        }
      }

      $event.stopPropagation();
      $event.preventDefault();
    };

    $scope.cvMouseEnter = function($event) {
    };

    $scope.cvMouseLeave = function($event) {
      //$scope.cvMouseUp($event);
      //console.log('cvMouseLeave')
      $scope.cvMouseLeftUp($event);
    };

    /*
     *  @description Mouse right button click handler.
     *  event propagation & preventdefault only
     */
    $scope.contextMenu = function($event) {
      $event.stopPropagation();
      $event.preventDefault();

      return false;
    };

    /*
     *
     */
    $scope.dataRefreshed = function() {
      self.selectionUpdate();
      canvas.setInvalidRectAll();
      $scope.render('data refreshed');
    };

    $scope.enterSearchMode = function() {
      //if ($scope.timelineMode() == 'live' || $scope.timelineMode() == 'playback') {
        $scope.timelineMode($scope.timelineMode() + 'Search');
      //}
    };
    ////////////////////////////////////////////////////////////////////////////
    // bottom action bar
    $scope.btnZoomOut = function($event) {
      var baseline, zoomTime;

      if (playstick.isSet() == true) {
        baseline = playstick.pos();
      } else if (section.isSet() == true) {
        baseline = (section.startPos() + section.endPos()) / 2;
      } else {
        baseline = null;
      }

      zoomTime = data.zoomStepOut(baseline, $scope.timelineMode());
      $scope.currTime(zoomTime);
    };

    $scope.btnZoomIn = function($event) {
      var baseline, zoomTime;

      if (playstick.isSet() == true) {
        baseline = playstick.pos();
      } else if (section.isSet() == true) {
        baseline = (section.startPos() + section.endPos()) / 2;
      } else {
        baseline = null;
      }

      zoomTime = data.zoomStepIn(baseline, $scope.timelineMode());
      $scope.currTime(zoomTime);
    };

    $scope.btnMoveUp = function($event) {
      // future
      var offset;

      if ($scope.configuration.direction == 'vertical') {
        offset = data.getTimeMoveUp(canvas.getHeight());
      } else {
        offset = data.getTimeMoveUp(canvas.getWidth());
      }
      $scope.enterSearchMode();
      $scope.currTime(new timeModule1(data.currTime() + offset));
    };

    $scope.btnMoveDown = function($event) {
      // past
      var offset;

      if ($scope.configuration.direction == 'vertical') {
        offset = data.getTimeMoveDown(canvas.getHeight());
      } else {
        offset = data.getTimeMoveDown(canvas.getWidth());
      }
      $scope.enterSearchMode();
      $scope.currTime(new timeModule1(data.currTime() + offset));
    };

    ////////////////////////////////////////////////////////////////////////////
    // global event

    $scope.$on('timeline:resized', function($event, _height, _width) {
      $scope.setDimensions($event, _height, _width);
    });

    $scope.$on('webra:time:tick', function($event, _date) {
      var tickTime = parseInt(_date.timestamp);

      if (data == null) return false;
      if (!$scope.lastRefreshTime) $scope.lastRefreshTime = tickTime;
      if ($scope.activexMode && $scope.timelineMode() != 'playbackSearch' && $scope.timelineMode() != 'liveSearch') {
        $scope.timelineMode($scope.activexMode);
      }

      switch ($scope.timelineMode()) {
        case 'live':
          if (tickTime - $scope.lastRefreshTime >= data.secPerPixel() && !$scope.requestPlayback) {
            if (dragTarget == 'NO_TARGET') {
              $scope.currTime($scope.activexTime ? $scope.activexTime : new timeModule1(tickTime));
              $scope.lastRefreshTime = tickTime;
            }
          }
          break;

        case 'liveSearch':
          if ($scope.lastMode != 'live') break;

          if (tickTime - $scope.lastRefreshTime > 0) {
            if (dragTarget == 'NO_TARGET') {
              $scope.timelineMode($scope.lastMode);
              $scope.lastRefreshTime = null;
            }
          }
          break;

        case 'playback':

          if (tickTime - $scope.lastRefreshTime >= data.secPerPixel()) {
            if (dragTarget == 'NO_TARGET') {
              var diff;
              if ($scope.activexTime) {
                if (!playstick.time() || isNaN(playstick.time())) {
                  diff = 0;
                } else {
                  diff = $scope.activexTime - playstick.time();
                }
                
                $scope.currTime(new timeModule1($scope.currTime() + diff));
                playstick.time($scope.activexTime);
              } else {
                diff = data.secPerPixel();
                $scope.currTime(new timeModule1($scope.currTime() + diff));
                playstick.time(playstick.time + diff);
              }
            }
          }
          break;

        case 'playbackSearch':
          if ($scope.lastMode != 'playback') break;

          if (tickTime - $scope.lastRefreshTime > 0) {
            if (dragTarget == 'NO_TARGET') {
              $scope.timelineMode($scope.lastMode);
              $scope.lastRefreshTime = null;
            }
          }
          break;

        default:
          break;
      }

    });

    $scope.$on('player:current:time', function($event, _time) {
      $scope.activexTime = new timeModule1(_time.time);
      $scope.activexMode = _time.mode;
    });

    $scope.$on('player:playback:exit', function($event) {
      $scope.timelineMode('live');
    });

    $scope.$on('timeline:refresh', function($event) {
      data.refresh();
    });

    $scope.$on('timeline:zoomout', function($event) {
      $scope.btnZoomOut();
    });

    $scope.$on('timeline:zoomin', function($event) {
      $scope.btnZoomIn();
    });

    $scope.$on('timeline:zoomstep', function($event, _step) {
      var baseline, zoomTime;

      if (playstick.isSet() == true) {
        baseline = playstick.pos();
      } else if (section.isSet() == true) {
        baseline = (section.startPos() + section.endPos()) / 2;
      } else {
        baseline = null;
      }

      zoomTime = data.setZoomStep(baseline, _step);
      $scope.currTime(zoomTime);
    });

    $scope.$on('timeline:moveup', function($event) {
      $scope.btnMoveUp();
    });

    $scope.$on('timeline:movedown', function($event) {
      $scope.btnMoveDown();
    });
  }])

  //////////////////////////////////////////////////////////////////////////////
  // directive
  .directive('widgetTimeline', ['widgetTimelineConfig', 'resize',
    function (widgetTimelineConfig, resize) {
      return {
        restrict: 'EA',
        scope: {
          ch: "=",
          mode: "=",
          playstickTime: "=",
          sectionStartTime: "=",
          sectionEndTime: "=",
          direction: "@",

          // callback functions
          modeChanged: "&",
          playstickDclicked: "&",
          sectionDclicked: "&",
          contextmenuClick: "&"
        },
        controller: 'widgetTimelineCtrl',
        templateUrl: 'template/widget/timeline.html',
        require: ['widgetTimeline', '?^ngModel'],
        replace: false,
        link: function(scope, element, attrs, ctrls) {

          var widgetTimelineCtrl = ctrls[0],
              ngModelCtrl = ctrls[1],
              configuration = {};

          ////console.log(scope);
          widgetTimelineCtrl.init(ngModelCtrl);

          scope.$on('resize', function($event){
            //scope.setDimensions($event);
          });

          // right click
          element.bind('contextmenu', function($event){
            scope.contextMenu($event);
          });

          // timeline mouse event
          if (widgetTimelineConfig.selection == true) {
            var cv = element;//[0].find('canvas');

            cv.bind('dblclick', function($event) {

              scope.cvDbClick($event);
            });

            cv.bind('mouseup', function($event) {
              scope.cvMouseUp($event);
            });

            cv.bind('mousedown', function($event) {
              scope.cvMouseDown($event);
            });

            cv.bind('mousemove', function($event) {
              scope.cvMouseMove($event);
            });

            cv.bind('mousewheel', function($event) {
              scope.cvMouseWheel($event);
            });

            cv.bind('mouseenter', function($event) {
              scope.cvMouseEnter($event);
            });

            cv.bind('mouseleave', function($event) {
              scope.cvMouseLeave($event);
            });
          }

          // TODO: destroy
          //scope.$on('$destroy', function() {
            //$popup.remove();
            //element.unbind('keydown', keydown);
            //$document.unbind('click', doumentClickBind);
          //});
        }
      }
    }
  ]);

////////////////////////////////////////////////////////////////////////////////
// timeline html template
angular.module("template/widget/timeline.html", []).run(["$templateCache", function($templateCache) {
  $templateCache.put("template/widget/timeline.html",
    // '<div>\n' +
      '<canvas style="" />\n'
    // '</div>'
  );
}]);

////////////////////////////////////////////////////////////////////////////////
