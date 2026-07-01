/**
 * Angular JS multiple-selection module
 * @author Maksym Pomazan
 * @version 0.0.3
 */
function getSelectableElements(element) {
  var out = [];
  var childs = element.find("td");
  //// console.log(childs);
  for (var i = 0; i < childs.length; i++) {
    var child = angular.element(childs[i]);
    out.push(child);
  }

  return out;
}

function offset(element) {
  var documentElem,
    box = {
      top: 0,
      left: 0
    },
    doc = element && element.ownerDocument;
  documentElem = doc.documentElement;

  if (typeof element.getBoundingClientRect !== undefined) {
    box = element.getBoundingClientRect();
  }

  return {
    top: box.top + (window.pageYOffset || documentElem.scrollTop) - (documentElem.clientTop || 0),
    left: box.left + (window.pageXOffset || documentElem.scrollLeft) - (documentElem.clientLeft || 0)
  };
}
var selectablemodule = angular.module('webra.widget.multipleselection', ['webra.modal.roi']);
selectablemodule.controller('multipleSelectionController',
                              ['$scope',
    function($scope){
      $scope.scheduleHover = function(time){
        var timecode = "";
        for( var i = 0 ; i < 24 ; i ++ ) {
          if(i == parseInt(time)){
            timecode += "1";
          } else {
            timecode += "0";
          }
        }

        $scope.$broadcast("selectable:schedule:hover", timecode);
      };

      $scope.scheduleLeave = function(time){
        var timecode = "";
        for( var i = 0 ; i < 24 ; i ++ ) {
          if(i == parseInt(time)){
            timecode += "0";
          } else {
            timecode += "0";
          }
        }

        $scope.$broadcast("selectable:schedule:leave", timecode);
      };


    }]
  );

selectablemodule.directive('multipleSelectionZone',
                          ['$document',
                           '$compile',
                           '$rootScope',
                           'infoModule',
                           'confirmModal',
                           'roiModal',
                           'languageModule',
function($document, $compile, $rootScope, infoModule, confirmModal, roiModal, languageModule) {
    return {
      scope: {
        selectableCallback: '=',
        selectableHoverCallback: '=',
        profile: '=',
        w : '=',
        h : '='
      },
      restrict: 'A',
      controller : 'multipleSelectionController',
      link: function(scope, element, iAttrs, controller) {


        // -1 : all
        // 0 ~ 9 : area
        scope.privacy_area = -1;
        scope.roi_area = -1;
        scope.privacy_data = new Array();
        scope.roi_data = new Array();

        function Privacy_template_maker(width, height, data) {
          var table_width = 0;
          var table_height = 0;
          var class_name = "";

          table_width = width > height ? 720 : 405;
          table_height = width > height ? 405 : 720;
          class_name = width >= height ? "row selectable_container" : "row_corridor selectable_container";

          var template = '<table class=' + class_name + '>';
          scope.cur_width = parseInt(width);
          scope.cur_height = parseInt(height);

          var td_width = parseInt(table_width / scope.cur_width);
          var td_height = parseInt(table_height / scope.cur_height);
          //console.log(data);

          if(data != undefined) {
            scope.privacy_data = data;
          }

          for(var y = 0 ; y < parseInt(height) ; y ++) {
            template += "<tr>"
            for(var x = 0 ; x < parseInt(width) ; x ++) {
              scope['y'+y+'x'+x] = "normal";

              if(scope.privacy_area < 0){
                //console.log("area all")
                for(mask in scope.privacy_data){

                  if(scope.privacy_data[mask].sx <= x &&
                     scope.privacy_data[mask].ex >= x &&
                     scope.privacy_data[mask].sy <= y &&
                     scope.privacy_data[mask].ey >= y ){

                    scope['y'+y+'x'+x] = "selected";
                  }
                }
              } else {
                if(scope.privacy_data[scope.privacy_area].sx <= x &&
                   scope.privacy_data[scope.privacy_area].ex >= x &&
                   scope.privacy_data[scope.privacy_area].sy <= y &&
                   scope.privacy_data[scope.privacy_area].ey >= y ){

                  scope['y'+y+'x'+x] = "selected";
                }
              }

              template += "<td id='y" + y + "x" + x + "' ng-class='y" + y + "x" + x + "' style='width:"+td_width+"px;height:"+td_height+"px;'></td>"
              var td = "y" + y + "x" + x + "";
            }
            template += "</tr>";
          }
          template += "</table>";

          return template;
        }

        function Motion_template_maker(width, height, data) {
          var table_width = 0;
          var table_height = 0;
          var class_name = "";
          
          table_width = width > height ? 720 : 405;
          table_height = width > height ? 405 : 720;
          class_name = width > height ? "row selectable_container" : "row_corridor selectable_container";

          var template = '<table class=' + class_name + '>';
          scope.cur_width = parseInt(width);
          scope.cur_height = parseInt(height);
          scope.motion_data = data;
          var i = 0;
          var td_width = parseInt(table_width / scope.cur_width);
          var td_height = parseInt(table_height / scope.cur_height);
          for(var y = 0 ; y < parseInt(height) ; y ++) {
            template += "<tr>"
            for(var x = 0 ; x < parseInt(width) ; x ++) {
              if(data == undefined){
                scope['y'+y+'x'+x] = "normal";
              } else {
                if(data[i] == "0")
                  scope['y'+y+'x'+x] = "normal";
                else
                  scope['y'+y+'x'+x] = "selected";
              }

              template += "<td id='y" + y + "x" + x + "' ng-class='y" + y + "x" + x + "' style='width:"+td_width+"px;height:"+td_height+"px;'></td>"

              i++;
            }
            template += "</tr>"
          }
          template += "</table>";

          return template;
        }

        function Event_schedule_template_maker(cam, alarm, data) {
          //console.log(cam+alarm);
          var template = '<table class="alarm_row selectable_container">';
          scope.cur_width = parseInt(24);
          scope.cur_height = parseInt(cam) + parseInt(alarm);
          scope.event_sche_data = data;
          var arout_cnt = 0;
          for(var y = 0 ; y < parseInt(scope.cur_height) ; y ++) {
            template += "<tr>"

            for(var x = 0 ; x < parseInt(scope.cur_width) ; x ++) {
              var id =  iAttrs.pagetype + 'y'+y+'x'+x;
              if(data == undefined){
                scope[id] = "selected_off";
              } else {
                if(parseInt(data[arout_cnt]) == 0) {
                  scope[id] = "selected_off";
                } else if(parseInt(data[arout_cnt]) == 1) {
                  scope[id] = "selected_on";
                } else if(parseInt(data[arout_cnt]) == 2) {
                  scope[id] = "selected_event";
                }
                arout_cnt++;
              }
              template += "<td id='"+ id + "' ng-class='" + id + "'></td>"
            }

            template += "</tr>"
          }
          template += "</table>";

          template +=
              "<div ng-class='dragPopup' ng-show='contextmenu' ng-style='popupStyle'>" +
                "<button type='button' class='btn btn-default' id='event_OK' style='width:98px;'>{{'ON' | translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_OFF' style='width:98px;'>{{'OFF'|translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_EVENT' style='width:98px;'>{{'EVENT'|translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_CANCEL' style='width:98px;'>{{'CANCEL'|translate}}</button>" +

              "</div>";

          return template;
        }

        function Event_schedule_cam_template_maker(cam_alarm, data) {
          //console.log(cam+alarm);
          var template = '<table class="alarm_row selectable_container">';
          scope.cur_width = parseInt(24);
          scope.cur_height = parseInt(cam_alarm);
          scope.event_sche_data = data;
          var arout_cnt = 0;
          for(var y = 0 ; y < parseInt(scope.cur_height) ; y ++) {
            template += "<tr>"
            for(var x = 0 ; x < parseInt(scope.cur_width) ; x ++) {
              var id =  iAttrs.pagetype + 'y'+y+'x'+x;
              if(data == undefined){
                scope[id] = "selected_off";
              } else {
                if(parseInt(data[arout_cnt]) == 0) {
                  scope[id] = "selected_off";
                } else if(parseInt(data[arout_cnt]) == 1) {
                  scope[id] = "selected_on";
                } else if(parseInt(data[arout_cnt]) == 2) {
                  scope[id] = "selected_event";
                }
                arout_cnt++;
              }
              template += "<td id='"+id+"' ng-class='"+id+"'></td>"
            }

            template += "</tr>"
          }
          template += "</table>";

          template +=
              "<div ng-class='dragPopup' ng-show='contextmenu' ng-style='popupStyle'>" +
                "<button type='button' class='btn btn-default' id='event_OK' style='width:98px;'>{{'ON' | translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_OFF' style='width:98px;'>{{'OFF'|translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_EVENT' style='width:98px;'>{{'EVENT'|translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_CANCEL' style='width:98px;'>{{'CANCEL'|translate}}</button>" +

              "</div>";

          return template;
        }

        function Event_schedule_nvr_template_maker(nvr_alarm_r, nvr_alarm_d,  data) {
          //console.log(cam+alarm);
          var template = '<table class="alarm_row selectable_container">';
          scope.cur_width = parseInt(24);
          scope.cur_height = parseInt(nvr_alarm_r) + parseInt(nvr_alarm_d);
          scope.event_sche_data = data;
          var arout_cnt = 0;
          for(var y = 0 ; y < parseInt(scope.cur_height) ; y ++) {
            template += "<tr>"

            for(var x = 0 ; x < parseInt(scope.cur_width) ; x ++) {
              var id =  iAttrs.pagetype + 'y'+y+'x'+x;
              if(data == undefined){
                scope[id] = "selected_off";
              } else {
                if(parseInt(data[arout_cnt]) == 0) {
                  scope[id] = "selected_off";
                } else if(parseInt(data[arout_cnt]) == 1) {
                  scope[id] = "selected_on";
                } else if(parseInt(data[arout_cnt]) == 2) {
                  scope[id] = "selected_event";
                }
                arout_cnt++;
              }
              template += "<td id='"+id+"' ng-class='"+id+"'></td>"
            }

            template += "</tr>"
          }
          template += "</table>";

          template +=
              "<div ng-class='dragPopup' ng-show='contextmenu' ng-style='popupStyle'>" +
                "<button type='button' class='btn btn-default' id='event_OK' style='width:98px;'>{{'ON' | translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_OFF' style='width:98px;'>{{'OFF'|translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_EVENT' style='width:98px;'>{{'EVENT'|translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_CANCEL' style='width:98px;'>{{'CANCEL'|translate}}</button>" +

              "</div>";

          return template;
        }


        function Record_schedule_template_maker(cam, data) {

          var template = '<table class="record_row selectable_container">';
          scope.cur_width = parseInt(24);
          scope.cur_height = parseInt(cam);
          scope.record_sche_data = data;
          var record_cnt = 0;

          for(var y = 0 ; y < parseInt(scope.cur_height) ; y ++) {
            template += "<tr>"

            for(var x = 0 ; x < parseInt(scope.cur_width) ; x ++) {
              if(data == undefined){
                scope['y'+y+'x'+x] = "selected_off";
              } else {
                if(parseInt(data[record_cnt]) == 0) {
                  scope['y'+y+'x'+x] = "selected_off";
                } else if(parseInt(data[record_cnt]) == 1) {
                  scope['y'+y+'x'+x] = "selected_on";
                }
                record_cnt++;
              }
              template += "<td id='y" + y + "x" + x + "' ng-class='y" + y + "x" + x + "'></td>"
            }

            template += "</tr>"
          }
          template += "</table>";

          template +=
              "<div ng-class='dragPopup' ng-show='contextmenu' ng-style='popupStyle'>" +
                "<button type='button' class='btn btn-default' id='event_OK' style='width:98px;'>{{'ON' | translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_OFF' style='width:98px;'>{{'OFF' | translate}}</button>" +
                // "<button type='button' class='btn btn-default' id='event_EVENT' style='width:98px;'>EVENT</button>" +
                "<button type='button' class='btn btn-default' id='event_CANCEL' style='width:98px;'>{{'CANCEL' | translate}}</button>" +

              "</div>";

          return template;
        }

        function Record_mode_schedule_template_maker() {

          var template = '<table class="record_row selectable_container">';
          scope.cur_width = parseInt(24);
          scope.cur_height = parseInt(1);

          for(var y = 0 ; y < parseInt(scope.cur_height) ; y ++) {
            template += "<tr>"

            for(var x = 0 ; x < parseInt(scope.cur_width) ; x ++) {
              scope['y'+y+'x'+x] = "selected_off";

              template += "<td id='y" + y + "x" + x + "' ng-class='y" + y + "x" + x + "' ng-mouseover='scheduleHover(" + x + ")' ng-mouseleave='scheduleLeave(" + x + ")'></td>"
            }

            template += "</tr>"
          }
          template += "</table>";

          return template;
        }

        function ROI_template_maker(width, height, data) {
          var table_width = 0;
          var table_height = 0;
          var class_name = "";

          table_width = width > height ? 720 : 405;
          table_height = width > height ? 405 : 720;
          class_name = width > height ? "row selectable_container" : "row_corridor selectable_container";

          var template = '<table class=' + class_name + '>';
          scope.cur_width = parseInt(width);
          scope.cur_height = parseInt(height);

          var td_width = parseInt(table_width / scope.cur_width);
          var td_height = parseInt(table_height / scope.cur_height);
          //console.log(data);

          if(data != undefined) {
            scope.roi_data = data;
          }

          for(var y = 0 ; y < parseInt(height) ; y ++) {
            template += "<tr>"
            for(var x = 0 ; x < parseInt(width) ; x ++) {
              scope['y'+y+'x'+x] = "normal";

              if(scope.roi_area < 0){
                //console.log("area all")
                for(mask in scope.roi_data){

                  if(scope.roi_data[mask].tx <= x &&
                     scope.roi_data[mask].bx > x &&
                     scope.roi_data[mask].ty <= y &&
                     scope.roi_data[mask].by > y ){
                    //scope['y'+y+'x'+x] = "selected";
                    if(scope.roi_data[mask].level === 1) {
                      scope['y'+y+'x'+x] = "selected_interest";
                    } else {
                      scope['y'+y+'x'+x] = "selected_nointerest";
                    }
                  }
                }
              } else {
                if(scope.roi_data[scope.roi_area].tx <= x &&
                   scope.roi_data[scope.roi_area].bx > x &&
                   scope.roi_data[scope.roi_area].ty <= y &&
                   scope.roi_data[scope.roi_area].by > y ){
                  //scope['y'+y+'x'+x] = "selected";
                  if(scope.roi_data[scope.roi_area].level === 1) {
                    scope['y'+y+'x'+x] = "selected_interest";
                  } else {
                    scope['y'+y+'x'+x] = "selected_nointerest";
                  }
                }
              }

              template += "<td id='y" + y + "x" + x + "' ng-class='y" + y + "x" + x + "' style='width:"+td_width+"px;height:"+td_height+"px;'></td>"
              var td = "y" + y + "x" + x + "";
            }
            template += "</tr>";
          }
          template += "</table>";

          return template;
        }

        function ai_detection_schedule_template_maker(cam, data) {
          //console.log(cam+alarm);
          var template = '<table class="alarm_row selectable_container">';
          scope.cur_width = parseInt(24);
          scope.cur_height = parseInt(cam);
          console.log(data);
          scope.event_sche_data = data;
          var arout_cnt = 0;
          for(var y = 0 ; y < parseInt(scope.cur_height) ; y ++) {
            template += "<tr>"

            for(var x = 0 ; x < parseInt(scope.cur_width) ; x ++) {
              if(data == undefined){
                scope['y'+y+'x'+x] = "selected_off";
              } else {
                if(parseInt(data[arout_cnt]) == 0) {
                  scope['y'+y+'x'+x] = "selected_off";
                } else if(parseInt(data[arout_cnt]) == 1) {
                  scope['y'+y+'x'+x] = "selected_on";
                } 
                arout_cnt++;
              }
              template += "<td id='y" + y + "x" + x + "' ng-class='y" + y + "x" + x + "'></td>"
            }

            template += "</tr>"
          }
          template += "</table>";

          template +=
              "<div ng-class='dragPopup' ng-show='contextmenu' ng-style='popupStyle'>" +
                "<button type='button' class='btn btn-default' id='event_OK' style='width:98px;'>{{'ON' | translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_OFF' style='width:98px;'>{{'OFF'|translate}}</button>" +
                "<button type='button' class='btn btn-default' id='event_CANCEL' style='width:98px;'>{{'CANCEL'|translate}}</button>" +

              "</div>";

          return template;
        }

        // set page type
        scope.pagetype = iAttrs.pagetype;
        scope.selectable_data = iAttrs.data;

        scope.isSelectableZone = true;

        var init_template = function(iAttrs) {
          if(infoModule.max_channel > 0 || infoModule.ALARM_DVR > 0) {
            iAttrs.cam = infoModule.max_channel;
            iAttrs.alarm = infoModule.ALARM_DVR;
            iAttrs.alarm_r = infoModule.ALARM_DVR_R;
            iAttrs.alarm_d = infoModule.ALARM_DVR_D;
            iAttrs.camTitles = infoModule.getCameraTitle();

            if(iAttrs.pagetype == "privacy") {
              element.html(Privacy_template_maker(iAttrs.w, iAttrs.h));
            }

            if(iAttrs.pagetype == "motion") {
              element.html(Motion_template_maker(iAttrs.w, iAttrs.h));
            }

            if(iAttrs.pagetype == "event_schedule") {
              element.html(Event_schedule_template_maker(parseInt(iAttrs.cam), parseInt(iAttrs.alarm)));
            }

            if(iAttrs.pagetype == "event_schedule_cam") {
              element.html(Event_schedule_cam_template_maker(parseInt(iAttrs.cam)));
            }

            if(iAttrs.pagetype == "event_schedule_nvr") {
              element.html(Event_schedule_nvr_template_maker(parseInt(iAttrs.alarm_d), parseInt(iAttrs.alarm_r)));
            }

            if(iAttrs.pagetype == "record_schedule") {
              element.html(Record_schedule_template_maker(parseInt(iAttrs.cam)));
            }

            if(iAttrs.pagetype == "record_mode_schedule") {
              element.html(Record_mode_schedule_template_maker());
            }

            if(iAttrs.pagetype == "roi") {
              element.html(ROI_template_maker(iAttrs.w, iAttrs.h));
            }

            if(iAttrs.pagetype == "ai_detection_schedule") {
              element.html(ai_detection_schedule_template_maker(parseInt(iAttrs.cam), 0));
            }

            $compile(element.contents())(scope);
          } else {
            //console.log("1111");
            setTimeout(init_template(), 100);
          }
        };

        init_template(iAttrs);


        var startX = 0,
          startY = 0;
        var helper;
        scope.endX = 0;
        scope.endY = 0;
        scope.contextmenu = false
        scope.mouse_click = false;

        /**
         * Check that 2 boxes hitting
         * @param  {Object} box1
         * @param  {Object} box2
         * @return {Boolean} is hitting
         */
        function checkElementHitting(box1, box2) {
          return (box2.beginX <= box1.beginX && box1.beginX <= box2.endX || box1.beginX <= box2.beginX && box2.beginX <= box1.endX) &&
            (box2.beginY <= box1.beginY && box1.beginY <= box2.endY || box1.beginY <= box2.beginY && box2.beginY <= box1.endY);
        }

        /**
         * Transform box to object to:
         *  beginX is always be less then endX
         *  beginY is always be less then endY
         * @param  {Number} startX
         * @param  {Number} startY
         * @param  {Number} endX
         * @param  {Number} endY
         * @return {Object} result Transformed object
         */
        function transformBox(startX, startY, endX, endY) {
          var result = {};

          if (startX > endX) {
            result.beginX = endX;
            result.endX = startX;
          } else {
            result.beginX = startX;
            result.endX = endX;
          }
          if (startY > endY) {
            result.beginY = endY;
            result.endY = startY;
          } else {
            result.beginY = startY;
            result.endY = endY;
          }

          return result;
        }

        /**
         * Method move selection helper
         * @param  {Element} hepler
         * @param  {Number} startX
         * @param  {Number} startY
         * @param  {Number} endX
         * @param  {Number} endY
         */
        function moveSelectionHelper(hepler, startX, startY, endX, endY) {

          var box = transformBox(startX, startY, endX, endY);

          helper.css({
            "top": box.beginY + "px",
            "left": box.beginX + "px",
            "width": (box.endX - box.beginX) + "px",
            "height": (box.endY - box.beginY) + "px"
          });

          setContextMenu(endX, endY);

          var width = endX - startX;
          var height = endY - startY;
          scope.popupStyle = {
            position: 'fixed',
            top: endY - height/2 + "px",
            left: endX - width/2 + "px",
            margin: 0,
            zIndex: 9999
          }
        }


        function setContextMenu(left, top) {
          scope.endX = left;
          scope.endY = top;
          // scope.context_left = "top : " +top+"px;";
          // scope.context_top = "left : " +left+"px;";
          if(infoModule.max_channel > 16) {
            scope.dragPopup = 'dragPopup32';
          } else if(infoModule.max_channel > 8) {
            scope.dragPopup = 'dragPopup16';
          } else if(infoModule.max_channel > 4) {
            scope.dragPopup = 'dragPopup8';
          } else {
            scope.dragPopup = 'dragPopup4';
          }
        }

        /**
         * Method on Mouse Move
         * @param  {Event} @event
         */
        function mousemove(event) {
          // Prevent default dragging of selected content
          event.preventDefault();

          var movepageX = event.pageX;
          var movepageY = event.pageY;
          if(movepageX == undefined) {
            movepageX = event.clientX;
            movepageY = event.clientY;
          }
          // Move helper
          moveSelectionHelper(helper, startX, startY, movepageX, movepageY);
          // Check items is selecting
          var childs = getSelectableElements(element);

          if(childs.length <= 0){
            return;
          }

          if(childs[0].scope().pagetype == "privacy"){
            mousemove_privacy(childs, event);
          } else if(childs[0].scope().pagetype == "motion"){
            mousemove_motion(childs, event);
          } else if( /^event_schedule/.test(childs[0].scope().pagetype) ){
            mousemove_event_schedule(childs, event);
          } else if(childs[0].scope().pagetype == "record_schedule"){
            // event 랑 같은것 씀.
            mousemove_event_schedule(childs, event);
          } else if(childs[0].scope().pagetype == "record_mode_schedule"){
            // event 랑 같은것 씀.
            mousemove_event_mode_schedule(childs, event);
          } else if(childs[0].scope().pagetype == "roi"){
            mousemove_roi(childs, event);
          } else if(childs[0].scope().pagetype == "ai_detection_schedule"){
            mousemove_event_schedule(childs, event);
          }
        }

        function mousemove_privacy(childs, event) {
          for (var i = 0; i < childs.length; i++) {
            var movepageX = event.pageX;
            var movepageY = event.pageY;
            if(movepageX == undefined) {
              movepageX = event.clientX;
              movepageY = event.clientY;
            }

            if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
              var check_id = childs[i][0].id;
              if(childs[i].scope()[check_id] == 'normal'){
                childs[i].scope()[check_id] = 'selecting';
              }
            } else {
              var check_id = childs[i][0].id;
              childs[i].scope()[check_id] = 'selecting';
              if(childs[i].scope()[check_id] == 'normal'){
                childs[i].scope()[check_id] = 'normal';
              } else {
                childs[i].scope()[check_id] = 'normal';
              }

            }
          }
          scope.$apply();
        }


        function mousemove_motion(childs, event) {
          for (var i = 0; i < childs.length; i++) {
            var movepageX = event.pageX;
            var movepageY = event.pageY;
            if(movepageX == undefined) {
              movepageX = event.clientX;
              movepageY = event.clientY;
            }
            if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
              var check_id = childs[i][0].id;
              if(childs[i].scope()[check_id] == 'normal'){
                childs[i].scope()[check_id] = 'selecting';
              } else if(childs[i].scope()[check_id] == 'selected') {
                childs[i].scope()[check_id] = 'selected_selecting';
              }
            } else {
              var check_id = childs[i][0].id;
              // childs[i].scope()[check_id] = 'selecting';
              if(childs[i].scope()[check_id] == 'selected'){
                childs[i].scope()[check_id] = 'selected';
              } else if(childs[i].scope()[check_id] == 'normal'){
                childs[i].scope()[check_id] = 'normal';
              } else if(childs[i].scope()[check_id] == 'selected_selecting') {
                childs[i].scope()[check_id] = 'selected';
              } else if(childs[i].scope()[check_id] == 'selecting') {
                childs[i].scope()[check_id] = 'normal';
              }
            }
          }
          scope.$apply();
        }

        function mousemove_event_schedule(childs, event) {
          for (var i = 0; i < childs.length; i++) {
            var movepageX = event.pageX;
            var movepageY = event.pageY;
            if(movepageX == undefined) {
              movepageX = event.clientX;
              movepageY = event.clientY;
            }

            if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
              var check_id = childs[i][0].id;
              if(scope[check_id] == 'selected_off'){
                scope[check_id] = 'selected_off_selecting';
              } else if(scope[check_id] == 'selected_on') {
                scope[check_id] = 'selected_on_selecting';
              } else if(scope[check_id] == 'selected_event') {
                scope[check_id] = 'selected_event_selecting';
              }
            } else {
              var check_id = childs[i][0].id;
              // childs[i].scope()[check_id] = 'selecting';
              if(scope[check_id] == 'selected_off'){
                scope[check_id] = 'selected_off';
              } else if(scope[check_id] == 'selected_on'){
                scope[check_id] = 'selected_on';
              } else if(scope[check_id] == 'selected_event') {
                scope[check_id] = 'selected_event';
              } else if(scope[check_id] == 'selected_off_selecting'){
                scope[check_id] = 'selected_off';
              } else if(scope[check_id] == 'selected_on_selecting'){
                scope[check_id] = 'selected_on';
              } else if(scope[check_id] == 'selected_event_selecting') {
                scope[check_id] = 'selected_event';
              }

            }

          }
          if(/^event_schedule/.test(childs[0].scope().pagetype)) {
            scope.contextmenu = false;
          } else if(childs[0].scope().pagetype == 'record_schedule') {
            scope.contextmenu = false;
          } else if(childs[0].scope().pagetype == 'record_mode_schedule') {
            scope.contextmenu = false;
          }
          scope.$apply();
          //// console.log(scope);
        }

        function mousemove_event_mode_schedule(childs, event) {
          for (var i = 0; i < childs.length; i++) {
            var movepageX = event.pageX;
            var movepageY = event.pageY;
            if(movepageX == undefined) {
              movepageX = event.clientX;
              movepageY = event.clientY;
            }

            if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
              var check_id = childs[i][0].id;
              if(scope[check_id] == 'selected_off'){
                scope[check_id] = 'selected_off_selecting';
              }
            } else {
              var check_id = childs[i][0].id;
              // childs[i].scope()[check_id] = 'selecting';
              // if(scope[check_id] == 'selected_off'){
                scope[check_id] = 'selected_off';
              // }

            }

          }
          if(/^event_schedule/.test(childs[0].scope().pagetype)) {
            scope.contextmenu = false;
          } else if(childs[0].scope().pagetype == 'record_mode_schedule') {
            scope.contextmenu = false;
          }
          scope.$apply();
          //// console.log(scope);
        }

        function mousemove_roi(childs, event) {
          for (var i = 0; i < childs.length; i++) {
            var movepageX = event.pageX;
            var movepageY = event.pageY;
            if(movepageX == undefined) {
              movepageX = event.clientX;
              movepageY = event.clientY;
            }

            if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
              var check_id = childs[i][0].id;
              if(childs[i].scope()[check_id] == 'normal'){
                childs[i].scope()[check_id] = 'selecting';
              }
            } else {
              var check_id = childs[i][0].id;
              childs[i].scope()[check_id] = 'selecting';
              if(childs[i].scope()[check_id] == 'normal'){
                childs[i].scope()[check_id] = 'normal';
              } else {
                childs[i].scope()[check_id] = 'normal';
              }

            }
          }
          scope.$apply();
        }

        /**
         * Event on Mouse up
         * @param  {Event} event
         */
        function mouseup(event) {
          // Prevent default dragging of selected content
          event.preventDefault();
          // Remove helper
          helper.remove();
          // Change all selecting items to selected
          var childs = getSelectableElements(element);

          if(childs.length <= 0){
            $document.off('mousemove', mousemove);
            $document.off('mouseup', mouseup);
            $document.off('mousedown', mousemove);
            scope.mouse_click = false;

            return;
          }

          if(childs[0].scope().pagetype == "privacy"){
            mouseup_privacy(childs, event);
            broadcastMessage(childs[0].scope());
          } else if(childs[0].scope().pagetype == "motion"){
            mouseup_motion(childs, event);
            if(childs[0].scope().profile.area_method != 1) {
              broadcastMessage(childs[0].scope());
            }
          } else if(/^event_schedule/.test(childs[0].scope().pagetype)){
            mouseup_event_record_schedule(childs, event);
          } else if(childs[0].scope().pagetype == "record_schedule"){
            mouseup_event_record_schedule(childs, event);
          } else if(childs[0].scope().pagetype == "record_mode_schedule"){
            var tmp = mouseup_record_mode_schedule(childs, event);
            broadcastMessage(tmp);
          } else if(childs[0].scope().pagetype == "roi"){
            mouseup_roi(childs, event).then(
              function(){
                broadcastMessage(childs[0].scope());
              });
          } else if(childs[0].scope().pagetype == "ai_detection_schedule"){
            mouseup_event_record_schedule(childs, event);
          }

          // Remove listeners
          $document.off('mousemove', mousemove);
          $document.off('mouseup', mouseup);
          $document.off('mousedown', mousemove);
          scope.mouse_click = false;
          //// console.log(childs[0].scope());
        }

        function mouseup_privacy(childs, event) {
          for (var i = 0; i < childs.length; i++) {
            var movepageX = event.pageX;
            var movepageY = event.pageY;
            var check_id = childs[i][0].id;

            if(movepageX == undefined) {
              movepageX = event.clientX;
              movepageY = event.clientY;
            }

            if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
              if(childs[i].scope()[check_id] == 'selecting'){
                childs[i].scope()[check_id] = 'selected';
              }
              //childs[i].scope().$apply();
            } else {
              if(childs[i].scope()[check_id] == 'normal'){
                childs[i].scope()[check_id] = 'normal';
              } else if(childs[i].scope()[check_id] == 'selected') {
                childs[i].scope()[check_id] = 'normal';
              }

              //childs[i].scope().$apply();
            }
          }
        }

        function mouseup_motion(childs, event) {
          if(scope.profile.area_method == 1) {  //Cell motion support camera
            confirmModal.show('The previously selected area will be deselected.\nDo you want to continue?', 'sm').then(
              function() {  //success(ok)
                for (var i = 0; i < childs.length; i++) {
                  var movepageX = event.pageX;
                  var movepageY = event.pageY;
                  if(movepageX == undefined) {
                    movepageX = event.clientX;
                    movepageY = event.clientY;
                  }

                  var check_id = childs[i][0].id;

                  if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
                    if(childs[i].scope()[check_id] == "selecting"){
                      childs[i].scope()[check_id] = 'selected';
                    } else if(childs[i].scope()[check_id] == 'selected_selecting') {
                      childs[i].scope()[check_id] = 'selected';
                    } else {
                      childs[i].scope()[check_id] = 'normal';
                    }
                    //childs[i].scope().$apply();
                  } else {
                    if(childs[i].scope()[check_id] == 'selected_selecting') {
                      childs[i].scope()[check_id] = 'normal';
                    } else if(childs[i].scope()[check_id] == 'normal'){
                      childs[i].scope()[check_id] = 'normal';
                    } else {
                      childs[i].scope()[check_id] = 'normal';
                    }
                    //childs[i].scope().$apply();
                  }
                }

                broadcastMessage(childs[0].scope());
              },
              function() {  //dismiss(cancel)
                for (var i = 0; i < childs.length; i++) {
                  var movepageX = event.pageX;
                  var movepageY = event.pageY;
                  if(movepageX == undefined) {
                    movepageX = event.clientX;
                    movepageY = event.clientY;
                  }

                  var check_id = childs[i][0].id;

                  if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
                    if(childs[i].scope()[check_id] == "selecting"){
                      childs[i].scope()[check_id] = 'normal';
                    } else if(childs[i].scope()[check_id] == 'selected_selecting') {
                      childs[i].scope()[check_id] = 'selected';
                    } else {
                      childs[i].scope()[check_id] = 'normal';
                    }
                    //childs[i].scope().$apply();
                  } else {
                    if(childs[i].scope()[check_id] == 'selected_selecting') {
                      childs[i].scope()[check_id] = 'selected';
                    } else if(childs[i].scope()[check_id] == 'normal'){
                      childs[i].scope()[check_id] = 'normal';
                    }
                    //childs[i].scope().$apply();
                  }
                }

                broadcastMessage(childs[0].scope());
              }
            )

          }
          else {
            for (var i = 0; i < childs.length; i++) {
              var movepageX = event.pageX;
              var movepageY = event.pageY;
              var check_id = childs[i][0].id;

              if(movepageX == undefined) {
                movepageX = event.clientX;
                movepageY = event.clientY;
              }

              if (checkElementHitting(transformBox(offset(childs[i][0]).left,
                offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'),
                offset(childs[i][0]).top + childs[i].prop('offsetHeight')),
                transformBox(startX, startY, movepageX, movepageY))) {

                if(childs[i].scope()[check_id] == "selecting"){
                  childs[i].scope()[check_id] = 'selected';
                } else if(childs[i].scope()[check_id] == 'selected_selecting') {
                  childs[i].scope()[check_id] = 'normal';
                }

                //childs[i].scope().$apply();
              } else {
                if(childs[i].scope()[check_id] == 'selected_selecting') {
                  childs[i].scope()[check_id] = 'normal';
                } else if(childs[i].scope()[check_id] == 'normal'){
                  childs[i].scope()[check_id] = 'normal';
                }

                //childs[i].scope().$apply();
              }
            }

          }

        }

        function mouseup_record_mode_schedule(childs, event) {
          var tmp = "";
          for (var i = 0; i < childs.length; i++) {
            var check_id = childs[i][0].id;
            var movepageX = event.pageX;
            var movepageY = event.pageY;
            if(movepageX == undefined) {
              movepageX = event.clientX;
              movepageY = event.clientY;
            }

            if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
              if(childs[i].scope()[check_id] == "selected_off_selecting"){
                tmp += "1";
                childs[i].scope()[check_id] = 'selected_off';
              } else if(childs[i].scope()[check_id] == 'selected_selecting') {
                tmp += "1";
                childs[i].scope()[check_id] = 'selected_off';
              }
              childs[i].scope().$apply();
            } else {
              // tmp += check_id;
              if(childs[i].scope()[check_id] == 'selected_off') {
                tmp += "0";
                childs[i].scope()[check_id] = 'selected_off';
              } else if(childs[i].scope()[check_id] == 'normal'){
                tmp += "0";
                childs[i].scope()[check_id] = 'selected_off';
              }

              childs[i].scope().$apply();
            }
          }

          return tmp;
        }

        function mouseup_roi(childs, event) {
          return roiModal.show('ROI?', scope.roi_data[scope.roi_area].level)
            .then(function(result){
              scope.roi_data[scope.roi_area].level = result;

              for (var i = 0; i < childs.length; i++) {
                var movepageX = event.pageX;
                var movepageY = event.pageY;
                var check_id = childs[i][0].id;

                if(movepageX == undefined) {
                  movepageX = event.clientX;
                  movepageY = event.clientY;
                }

                if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
                  if(childs[i].scope()[check_id] == 'selecting'){
                    if(scope.roi_data[scope.roi_area].level === 0) {
                      //no interest === 0
                      childs[i].scope()[check_id] = 'selected_nointerest';
                    } else {
                      //interest === 1
                      childs[i].scope()[check_id] = 'selected_interest';
                    }
                    //childs[i].scope()[check_id] = 'selected';
                  }
                  //childs[i].scope().$apply();
                } else {
                  if(childs[i].scope()[check_id] == 'normal'){
                    childs[i].scope()[check_id] = 'normal';
                  } else if(childs[i].scope()[check_id] == 'selected'
                    || childs[i].scope()[check_id] == 'selected_interest'
                    || childs[i].scope()[check_id] == 'selected_nointerest') {
                    childs[i].scope()[check_id] = 'normal';
                  }

                  //childs[i].scope().$apply();
                }
              }
            },
            function(result){
              scope.$broadcast("selectable:area_change:roi", parseInt(scope.roi_area));
            }
          );

        }

        scope.setEvent = function(flag, event) {
          scope.contextmenu = false;

          var childs = getSelectableElements(element);
          if(childs == undefined) {
            return;
          }

          var movepageX = event.pageX;
          var movepageY = event.pageY;
          if(movepageX == undefined) {
            movepageX = event.clientX;
            movepageY = event.clientY;
          }

          switch(flag){
            case -1 : // CANCEL
              for (var i = 0; i < childs.length; i++) {
                var check_id = childs[i][0].id;
                if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
                  if(scope[check_id] == 'selected_off_selecting'){
                    scope[check_id] = 'selected_off';
                  } else if(scope[check_id] == 'selected_on_selecting'){
                    scope[check_id] = 'selected_on';
                  } else if(scope[check_id] == 'selected_event_selecting') {
                    scope[check_id] = 'selected_event';
                  }

                } else {
                  if(scope[check_id] == 'selected_off'){
                    scope[check_id] = 'selected_off';
                  } else if(scope[check_id] == 'selected_on'){
                    scope[check_id] = 'selected_on';
                  } else if(scope[check_id] == 'selected_event') {
                    scope[check_id] = 'selected_event';
                  } else if(scope[check_id] == 'selected_off_selecting'){
                    scope[check_id] = 'selected_off';
                  } else if(scope[check_id] == 'selected_on_selecting'){
                    scope[check_id] = 'selected_on';
                  } else if(scope[check_id] == 'selected_event_selecting') {
                    scope[check_id] = 'selected_event';
                  }
                }
              }

              break;
            case 0 : // OFF
              for (var i = 0; i < childs.length; i++) {
                var check_id = childs[i][0].id;
                if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
                  if(scope[check_id] == 'selected_off_selecting'){
                    scope[check_id] = 'selected_off';
                  } else if(scope[check_id] == 'selected_on_selecting'){
                    scope[check_id] = 'selected_off';
                  } else if(scope[check_id] == 'selected_event_selecting') {
                    scope[check_id] = 'selected_off';
                  }

                } else {
                  if(scope[check_id] == 'selected_off'){
                    scope[check_id] = 'selected_off';
                  } else if(scope[check_id] == 'selected_on'){
                    scope[check_id] = 'selected_on';
                  } else if(scope[check_id] == 'selected_event') {
                    scope[check_id] = 'selected_event';
                  } else {
                    scope[check_id] = 'selected_off';
                  }

                }
              }

              break;
            case 1 : // ON
              for (var i = 0; i < childs.length; i++) {
                var check_id = childs[i][0].id;
                if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
                  if(scope[check_id] == 'selected_off_selecting'){
                    scope[check_id] = 'selected_on';
                  } else if(scope[check_id] == 'selected_on_selecting'){
                    scope[check_id] = 'selected_on';
                  } else if(scope[check_id] == 'selected_event_selecting') {
                    scope[check_id] = 'selected_on';
                  }

                } else {
                  if(scope[check_id] == 'selected_off'){
                    scope[check_id] = 'selected_off';
                  } else if(scope[check_id] == 'selected_on'){
                    scope[check_id] = 'selected_on';
                  } else if(scope[check_id] == 'selected_event') {
                    scope[check_id] = 'selected_event';
                  } else {
                    scope[check_id] = 'selected_on';
                  }

                }
              }

              break;
            case 2 : // EVENT
              for (var i = 0; i < childs.length; i++) {
                var check_id = childs[i][0].id;
                if (checkElementHitting(transformBox(offset(childs[i][0]).left, offset(childs[i][0]).top, offset(childs[i][0]).left + childs[i].prop('offsetWidth'), offset(childs[i][0]).top + childs[i].prop('offsetHeight')), transformBox(startX, startY, movepageX, movepageY))) {
                  if(scope[check_id] == 'selected_off_selecting'){
                    scope[check_id] = 'selected_event';
                  } else if(scope[check_id] == 'selected_on_selecting'){
                    scope[check_id] = 'selected_event';
                  } else if(scope[check_id] == 'selected_event_selecting') {
                    scope[check_id] = 'selected_event';
                  }
                } else {
                  if(scope[check_id] == 'selected_off'){
                    scope[check_id] = 'selected_off';
                  } else if(scope[check_id] == 'selected_on'){
                    scope[check_id] = 'selected_on';
                  } else if(scope[check_id] == 'selected_event') {
                    scope[check_id] = 'selected_event';
                  } else {
                    scope[check_id] = 'selected_event';
                  }
                }

              }

              break;
            default :
              break;
          }

          scope.$apply();

          if(childs[0].scope() == undefined) {
            return;
          }
          if (childs[0].scope().pagetype == 'record_schedule'){
            broadcastMessage(childs[0].scope());
          } else if (/^event_schedule/.test(childs[0].scope().pagetype)){
            broadcastMessage(childs[0].scope());
          } else if (childs[0].scope().pagetype == 'ai_detection_schedule'){
            broadcastMessage(childs[0].scope());
          }
        };



        function mouseup_event_record_schedule(childs, event) {
          
          if(/^event_schedule/.test(childs[0].scope().pagetype)) {
            scope.contextmenu = true;
          } else if(childs[0].scope().pagetype == 'record_schedule') {
            scope.contextmenu = true;
          } else if(childs[0].scope().pagetype == 'record_mode_schedule') {
            scope.contextmenu = false;
          } else if(childs[0].scope().pagetype == "ai_detection_schedule") {
            scope.contextmenu = true;
          }
          scope.$apply();
        }

        function broadcastMessage(data) {
          var tmp = "";

          childs = getSelectableElements(element);

          if(childs[0].scope().pagetype == "privacy"){
            //console.log("test");
            var td_elem = element.find("td");
            var startx = -1;
            var starty = -1;
            var endx = -1;
            var endy = -1;

            var first_row = -1;
            var last_row = -1;

            for( var y = 0 ; y < scope.cur_height ; y++ ){
              for( var x = 0 ; x < scope.cur_width ; x++ ){
                var getid = "y"+y+"x"+x;
                if(childs[0].scope()[getid] == "selected"){
                  if(startx == -1 && first_row == -1){
                    scope.privacy_data[scope.privacy_area].sx = x;
                    scope.privacy_data[scope.privacy_area].sy = y;
                    scope.privacy_data[scope.privacy_area].ex = x;
                    scope.privacy_data[scope.privacy_area].ey = y;

                    first_row = y;
                    last_row = y;
                  }

                  if(scope.privacy_data[scope.privacy_area].ex < x){
                    scope.privacy_data[scope.privacy_area].ex = x;
                  }

                  if(scope.privacy_data[scope.privacy_area].ey < y) {
                    scope.privacy_data[scope.privacy_area].ey = y;
                    last_row = y;
                  }

                }
              }
            }


            tmp = angular.copy(scope.privacy_data);
          } else if(childs[0].scope().pagetype == "motion"){

            var i = 0;
            var td_elem = element.find("td");
            var motion_data = new Array();

            for(var motion_cnt = 0 ; motion_cnt < scope.motion_data.length ; motion_cnt++ ) {
              motion_data.push(scope.motion_data[motion_cnt]);
            }

            for( var y = 0 ; y < scope.cur_height ; y ++ ) {
              for( var x = 0 ; x < scope.cur_width ; x ++ ) {
                var getid = "y"+y+"x"+x;
                if(childs[0].scope()[getid] == "selected"){
                  motion_data[i] = "1";
                } else {
                  motion_data[i] = "0";
                }
                i++;
              }
            }

            scope.motion_data = "";

            for(var cnt=0; cnt<motion_data.length; cnt++) {
              scope.motion_data += motion_data[cnt];
            }

            tmp = scope.motion_data;
          } else if(/^event_schedule/.test(childs[0].scope().pagetype)){
            var i = 0;
            var td_elem = element.find("td");
            var event_data = new Array();
            for(var event_cnt = 0 ; event_cnt < scope.event_sche_data.length ; event_cnt++ ) {
              event_data.push(scope.event_sche_data[event_cnt]);
            }

            for( var y = 0 ; y < scope.cur_height ; y ++ ) {
              for( var x = 0 ; x < scope.cur_width ; x ++ ) {
                var getid = childs[0].scope().pagetype+"y"+y+"x"+x;
                if(childs[0].scope()[getid] == "selected_off"){
                  event_data[i] = "0";
                } else if(childs[0].scope()[getid] == "selected_on"){
                  event_data[i] = "1";
                } else if(childs[0].scope()[getid] == "selected_event"){
                  event_data[i] = "2";
                }
                i++;
              }
            }

            scope.event_sche_data = "";
            for(var cnt in event_data) {
              scope.event_sche_data += event_data[cnt];
            }

            tmp = scope.event_sche_data;

          } else if(childs[0].scope().pagetype == "record_schedule"){
            var i = 0;
            var td_elem = element.find("td");

            var tmp_data = "";


            for( var y = 0 ; y < scope.cur_height ; y ++ ) {
              for( var x = 0 ; x < scope.cur_width ; x ++ ) {
                var getid = "y"+y+"x"+x;
                if(childs[0].scope()[getid] == "selected_off"){
                  tmp_data += "0";
                } else if(childs[0].scope()[getid] == "selected_on"){
                  tmp_data += "1";
                }
                i++;
              }
            }

            for(var cnt = i;cnt < scope.record_sche_data.length; cnt++){
              tmp_data += scope.record_sche_data[cnt];
            }

            tmp = scope.record_sche_data = tmp_data;

          } else if(childs[0].scope().pagetype == "record_mode_schedule"){
            if(data == "" || data == undefined || data.length != 24) {
              tmp = "000000000000000000000000";
            }
            tmp = data;
          } else if(childs[0].scope().pagetype == "roi"){
            //console.log("test");
            var td_elem = element.find("td");
            var startx = -1;
            var starty = -1;
            var endx = -1;
            var endy = -1;

            var first_row = -1;
            var last_row = -1;

            for( var y = 0 ; y < scope.cur_height ; y++ ){
              for( var x = 0 ; x < scope.cur_width ; x++ ){
                var getid = "y"+y+"x"+x;
                if(childs[0].scope()[getid] == "selected"
                  || childs[0].scope()[getid] == "selected_interest"
                  || childs[0].scope()[getid] == "selected_nointerest"){
                  if(startx == -1 && first_row == -1){
                    scope.roi_data[scope.roi_area].bx = (x+1);
                    scope.roi_data[scope.roi_area].by = (y+1);
                    scope.roi_data[scope.roi_area].tx = x;
                    scope.roi_data[scope.roi_area].ty = y;

                    first_row = y;
                    last_row = y;
                    //console.log("0) "+scope.roi_data[scope.roi_area].tx+","+scope.roi_data[scope.roi_area].ty+" ~ "+scope.roi_data[scope.roi_area].bx+","+scope.roi_data[scope.roi_area].by+"  "+first_row+"/"+last_row);
                  }

                  if(scope.roi_data[scope.roi_area].bx <= x){
                    scope.roi_data[scope.roi_area].bx = (x+1);
                    //console.log("1) "+scope.roi_data[scope.roi_area].tx+","+scope.roi_data[scope.roi_area].ty+" ~ "+scope.roi_data[scope.roi_area].bx+","+scope.roi_data[scope.roi_area].by+"  "+first_row+"/"+last_row);
                  }

                  if(scope.roi_data[scope.roi_area].by <= y) {
                    scope.roi_data[scope.roi_area].by = (y+1);
                    last_row = (y+1);
                    //console.log("2) "+scope.roi_data[scope.roi_area].tx+","+scope.roi_data[scope.roi_area].ty+" ~ "+scope.roi_data[scope.roi_area].bx+","+scope.roi_data[scope.roi_area].by+"  "+first_row+"/"+last_row);
                  }

                }
              }
            }


            tmp = angular.copy(scope.roi_data);
          } else if(childs[0].scope().pagetype == "ai_detection_schedule") {
            var i = 0;
            var td_elem = element.find("td");
            var event_data = new Array();
            for(var event_cnt = 0 ; event_cnt < scope.event_sche_data.length ; event_cnt++ ) {
              event_data.push(scope.event_sche_data[event_cnt]);
            }

            for( var y = 0 ; y < scope.cur_height ; y ++ ) {
              for( var x = 0 ; x < scope.cur_width ; x ++ ) {
                var getid = "y"+y+"x"+x;
                if(childs[0].scope()[getid] == "selected_off"){
                  event_data[i] = "0";
                } else if(childs[0].scope()[getid] == "selected_on"){
                  event_data[i] = "1";
                }
                i++;
              }
            }

            scope.event_sche_data = "";
            for(var cnt in event_data) {
              scope.event_sche_data += event_data[cnt];
            }

            tmp = scope.event_sche_data;
          }

          scope.selectableCallback(tmp);
          $rootScope.$broadcast("selectable:callback", tmp);
        }



        $document.on('mousedown', function(event) {
          if(/^event_schedule/.test(scope.pagetype) || scope.pagetype == "record_schedule")
            scope.setEvent(-1, event);
        });

        element.on('mousedown', function(event) {
          if(event.target.id == "event_OK"){
            scope.setEvent(1, event);
            return;
          }
          if(event.target.id == "event_OFF"){
            scope.setEvent(0, event);
            return;
          }
          if(event.target.id == "event_EVENT"){
            scope.setEvent(2, event);
            return;
          }
          if(event.target.id == "event_CANCEL"){
            scope.setEvent(-1, event);
            return;
          }
          //// console.log("test");
          // Prevent default dragging of selected content
          event.preventDefault();

          scope.contextmenu = false;


          if((scope.pagetype == "privacy" && scope.privacy_area == -1)
            || (scope.pagetype == "roi" && scope.roi_area == -1)){

          } else {

            // Update start coordinates
            startX = event.pageX;
            startY = event.pageY;

            if(startX == undefined){
              startX = event.clientX;
              startY = event.clientY;
            }
            // Create helper
            helper = angular
              .element("<div></div>")
              .addClass('select-helper');


            $document.find('body').eq(0).append(helper);
            // Attach events
            $document.on('mousedown', mousemove);
            $document.on('mousemove', mousemove);
            $document.on('mouseup', mouseup);

            scope.mouse_click = true;
          }

        });


        scope.$on("selectable:data:set", function(event, data) {
          //console.log("selectable:data:set");
          //console.log("이부분 손질이 좀 필요함.");
          //console.log(data);
        });

        scope.$on("selectable:pixel_update:motion", function(event, data) {
          //console.log("pixel_update:motion");
          element.html(Motion_template_maker(data.width, data.height, data.data));
          //console.log(data.data);
          $compile(element.contents())(scope);
        });

        scope.$on("selectable:pixel_update:privacy", function(event, data, area) {
          //console.log("pixel_update:privacy");
          scope.privacy_area = data.area;
          //console.log(scope.privacy_area);
          element.html(Privacy_template_maker(data.width, data.height, data.data ));
          $compile(element.contents())(scope);
        });

        scope.$on("selectable:pixel_update:roi", function(event, data, area) {
          //console.log("pixel_update:roi");
          scope.roi_area = data.area;
          //console.log(scope.roi_area);
          element.html(ROI_template_maker(data.width, data.height, data.data ));
          $compile(element.contents())(scope);
        });

        scope.$on("selectable:pixel_update:event", function(event, data, area) {
          //console.log("pixel_update:event");
          var regex = new RegExp(data.type+"$");
          if( data.type && !regex.test(iAttrs.pagetype) )
            return;

          switch( iAttrs.pagetype ){
            case "event_schedule_cam":
                element.html(Event_schedule_cam_template_maker(parseInt(iAttrs.cam), data.data));
                break;
            case "event_schedule_nvr":
                element.html(Event_schedule_nvr_template_maker(parseInt(iAttrs.alarm_d), parseInt(iAttrs.alarm_r), data.data));
                break;
            case "event_schedule":
            default :
                element.html(Event_schedule_template_maker(parseInt(iAttrs.cam), parseInt(iAttrs.alarm), data.data));
                break;
          }
            
          
          $compile(element.contents())(scope);
        });

        scope.$on("selectable:pixel_update:record", function(event, data, area) {
          //console.log("pixel_update:record");
          if(scope.pagetype == "record_schedule"){
            element.html(Record_schedule_template_maker(parseInt(iAttrs.cam), data.data));
            $compile(element.contents())(scope);
          }
        });

        scope.$on("selectable:get_data:motion", function(event, data) {
          //console.log("get_data:motion");
          broadcastMessage(undefined, undefined);
        });

        scope.$on("selectable:get_data:privacy", function(event) {
          //console.log("get_data:privacy");
          broadcastMessage(undefined, undefined);
        });

        scope.$on("selectable:area_change:privacy", function(event, area) {
          //console.log("get_data:privacy");
          scope.privacy_area = scope.privacy_data.area = area;
          element.html(Privacy_template_maker(scope.cur_width, scope.cur_height, scope.privacy_data ));
          $compile(element.contents())(scope);
        });

        scope.$on("selectable:get_data:roi", function(event) {
          //console.log("get_data:roi");
          broadcastMessage(undefined, undefined);
        });

        scope.$on("selectable:area_change:roi", function(event, area) {
          //console.log("get_data:roi");
          scope.roi_area = scope.roi_data.area = area;
          element.html(ROI_template_maker(scope.cur_width, scope.cur_height, scope.roi_data ));
          $compile(element.contents())(scope);
        });

        scope.$on("selectable:area_change:ai_detection", function(event, area) {
          element.html(ai_detection_schedule_template_maker(parseInt(iAttrs.cam), area));
          $compile(element.contents())(scope);
        });

        scope.$on("selectable:schedule:hover", function(event, timecode){
          if(scope.mouse_click)
            return;

          var childs = getSelectableElements(element);
          for(var i = 0 ; i < scope.cur_width ; i++) {
            var check_id = childs[i][0].id;
            if(timecode[i] == "1"){
              scope[check_id] = 'selected_selecting';
            } else {
              scope[check_id] = 'selected_off'
            }

          }

          scope.selectableHoverCallback(timecode);

        });

        scope.$on("selectable:schedule:leave", function(event, timecode){
          if(scope.mouse_click)
            return;

          var childs = getSelectableElements(element);
          for(var i = 0 ; i < scope.cur_width ; i++) {
            var check_id = childs[i][0].id;
            if(timecode[i] == "1"){
              scope[check_id] = 'selected_selecting';
            } else {
              scope[check_id] = 'selected_off'
            }

          }

          scope.selectableHoverCallback(timecode);
        });


      }
    };
  }]);
