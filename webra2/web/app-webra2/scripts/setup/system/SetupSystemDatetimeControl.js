'use strict';

angular.module('webra.setup.system.datetime', [
    'webra.module.http',
    'webra.module.scm',
    'webra.module.time'
  ])
  .controller('SetupSystemDateTimeCtrl', function ($rootScope, $scope, $log, $modal, timeModule1, httpModule, scmModule, loginModule, infoModule, noticeModal, waitModal, languageModule) {
    // define
    var MAX_HOLIDAY = 50;

    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });


    var leadingZeros = function(n, digits) {
      var zero = '';
      n = n.toString();

      if (n.length < digits) {
        for (var i = 0; i < digits - n.length; i++)
          zero += '0';
      }
      return zero + n;
    }

    //timezone option object.
    var tz_option = function()
    {
      this.name;
      this.value;
    }
    tz_option.prototype.setName = function(param_name){this.name = param_name;}
    tz_option.prototype.setValue = function(param_value){this.value = param_value;}
    tz_option.prototype.getName = function(){return this.name;}
    tz_option.prototype.getValue = function(){return this.value;}
    //timezone option object.

    $scope.holiday_list = [];
    $scope.selected_date_in_holiday_list = [];
    $scope._init_holiday_list = function(){
      $scope.holiday_list.length = 0;
      for(var i=0; i<MAX_HOLIDAY; i++) {
        if($scope.data.holiday[i].length != 0) {
          $scope.holiday_list.push({
            real_val: $scope.data.holiday[i],
            parsed_val: $scope._parse_holiday_db_to_string($scope.data.holiday[i], true)
          });
        }
      }

      $scope.$broadcast('set:holiday:data', $scope.holiday_list);
    }

    $scope._parseDay = function(param_day_index) {
      var result = languageModule.getString("SUNDAY") || "SUNDAY";
      
      param_day_index == 0 ? result = languageModule.getString("SUNDAY") || "SUNDAY"
      :param_day_index == 1 ? result = languageModule.getString("MONDAY") || "MONDAY"
      :param_day_index == 2 ? result = languageModule.getString("TUESDAY") || "TUESDAY"
      :param_day_index == 3 ? result = languageModule.getString("WEDNESDAY") || "WEDNESDAY"
      :param_day_index == 4 ? result = languageModule.getString("THURSDAY") || "THURSDAY"
      :param_day_index == 5 ? result = languageModule.getString("FRIDAY") || "FRIDAY"
      :result = languageModule.getString("SATURDAY") || "SATURDAY"; /*param_day_index == 6*/
      
      return result;
    }

    $scope._parseMonth = function(param_month_index) {
      var result = "";

      param_month_index == 0 ? result = languageModule.getString("JANUARY") || "JANUARY"
      :param_month_index == 1 ? result = languageModule.getString("FEBRUARY") || "FEBRUARY"
      :param_month_index == 2 ? result = languageModule.getString("MARCH") || "MARCH"
      :param_month_index == 3 ? result = languageModule.getString("APRIL") || "APRIL"
      :param_month_index == 4 ? result = languageModule.getString("MAY") || "MAY"
      :param_month_index == 5 ? result = languageModule.getString("JUNE") || "JUNE"
      :param_month_index == 6 ? result = languageModule.getString("JULY") || "JULY"
      :param_month_index == 7 ? result = languageModule.getString("AUGUST") || "AUGUST"
      :param_month_index == 8 ? result = languageModule.getString("SEPTEMBER") || "SEPTEMBER"
      :param_month_index == 9 ? result = languageModule.getString("OCTOBER") || "OCTOBER"
      :param_month_index == 10 ? result = languageModule.getString("NOVEMBER") || "NOVEMBER"
      :/*param_month_index == 12 ?*/ result = languageModule.getString("DECEMBER") || "DECEMBER"

      return result.toUpperCase();
    }

    $scope._get_week_index = function(param_timeobject) {
      var result = null;
      var tmp_first_date = new timeModule1(param_timeobject.localYear(), param_timeobject.localMonth(), 1);
      var tmp_first_day = -(tmp_first_date.localDay()+1);
      // var tmp_revert_date = param_timeobject.localDate() - tmp_first_day;
      // var tmp_weeks = Math.floor(tmp_revert_date / 7);
      var tmp_weeks = Math.floor((param_timeobject.localDate() + tmp_first_date.localDay() + tmp_first_day)/7);

      tmp_weeks == 0 ? result=(languageModule.getString("First") || "First")
      :tmp_weeks == 1 ? result=(languageModule.getString("Second") || "Second")
      :tmp_weeks == 2 ? result=(languageModule.getString("Third") || "Third")
      :tmp_weeks == 3 ? result=(languageModule.getString("Fourth") || "Fourth")
      :tmp_weeks == 4 ? result=(languageModule.getString("Fifth") || "Fifth")
      :result=(tmp_weeks+1)+"th"

      return result;
    }

    $scope._parse_holiday_db_to_string = function(param_db_string, param_extend){
      if(param_db_string.length == undefined || param_db_string.length == null) {return false;}
      if(param_db_string.length < 8) {return false;}

      var result = "";
      var _parsed_date = null;

      var _year   = parseInt(param_db_string.substr(0, 4));
      var _month  = (parseInt(param_db_string.substr(4, 2))-1);
      var _date   = parseInt(param_db_string.substr(6, 2));
      var _day    = param_db_string.substr(8, 1);
      var _option = param_db_string.substr(9, 1);
      var _week_index = "";

      _parsed_date = new timeModule1(_year, _month, _date);
      _week_index = $scope._get_week_index(_parsed_date);

      if(_option == "A") {
        result = languageModule.getString("Does not repeat") || "Does not repeat";
      } else if(_option == "B") {
        result = (languageModule.getString("Weekly on") || "Weekly on")+" "+$scope._parseDay(_parsed_date.localDay());
      } else if(_option == "C") {
        result = (languageModule.getString("Annually on") || "Annually on")+" "+$scope._parseMonth(_month)+" "+_parsed_date.localDate()+(languageModule.getString("Day2") || "Day2");
        
      } else if(_option == "D") {
        result = (languageModule.getString("Monthly on the") || "Monthly on the")+" "+_week_index+" "+$scope._parseDay(_parsed_date.localDay());
      } else /*if(_option == "E")*/ { 
        result = (languageModule.getString("Every Month") || "Every Month")+" "+_parsed_date.localDate()+(languageModule.getString("Day2") || "Day2");
      }

      if(param_extend == true) {
        result += "("+_parsed_date.dateString()+")";
      }

      return result;
    }
    
    $scope.initController = function(data) {
      //console.log("init View Controller - System Date/Time");
      // $scope.setTimeInit();

      // Set time 하기위해 초기값 설정.
      $scope.data.set_time = {};
      $scope.data.set_time.time = 0;
      //console.log($scope.data);

      $scope.datetime = new timeModule1();

      // Do update time string based on DATE/TIME api result.
      updateTimeString();
      
      $scope.selected_date_for_holiday = new timeModule1();
      
      //make timezone option array.
      $scope.tz_options = new Array($scope.data.timezone.tz_cnt);
      for (var i = 0; i < $scope.data.timezone.tz_cnt; i++)
      {
        $scope.tz_options[i] = new tz_option();
        $scope.tz_options[i].setName($scope.data.timezone[i].name);
        $scope.tz_options[i].setValue($scope.data.timezone[i].index);
      }
      //make timezone option array.
      //

      scmModule.regist("INFY_TIMECHANGE_API_BEGIN", INFY_TIMECHANGE_API_BEGIN);
      $scope.notice_change_time = false;

      // $scope.updateDateTimeView();

      $scope.autosync_option(data);

      $scope.pageInit($scope.data);

      //start scmModule for time sync. DATE/TIME is not displaying current time if scmModule is stop.
      scmModule.start();

      //dummy data for test
      $scope._init_holiday_list();
    };
    
    $scope.change_auto_sync = function(auto_sync_opt) {
      if(auto_sync_opt == 0) {
        $scope.data.time.auto_sync = 0;
        $scope.data.time.time_sync_off = 1;
      } else if(auto_sync_opt == 1) {
        $scope.data.time.auto_sync = 0;
        $scope.data.time.time_sync_off = 0;
      } else if(auto_sync_opt == 2) {
        $scope.data.time.auto_sync = 1;
        $scope.data.time.time_sync_off = 0;
      }
    }

    $scope.autosync_option = function(data){
      // if(data.last_sync_time == 0)
        data.last_sync_time = $scope.datetime.timestamp;
      
      //last_sync_time + sync_freq = next_sync_time
      var sync_date = new timeModule1(data.last_sync_time + data.sync_freq);
      var sync_month = sync_date.localMonth() + 1;
      var sync_day = sync_date.localDate();
      var sync_year = sync_date.localYear();
      var synctime = data.time.sync_time;
      
      var get_auto_sync_opt = function() {
        var result = 0;
        if(data.time.auto_sync == 0 && data.time.time_sync_off == 0){
          result = 1;
        } else if(data.time.auto_sync == 1 && data.time.time_sync_off == 0){
          result = 2;
        }
        return result;
      }

      $scope.auto_sync_opt = get_auto_sync_opt();

      if(sync_month/10 < 1)
        sync_month = "0" + sync_month;
      if(sync_day/10 < 1)
        sync_day = "0" + sync_day;
      if(data.time.sync_time/10 < 1)
        synctime = "0" + synctime;
      if(data.last_sync_time == 0 || $scope.auto_sync_opt == 0 || $scope.auto_sync_opt == 1) {
        $scope.next_sync_time = languageModule.getString("No settings applied.");
      } else if(data.sync_freq == 86400) {
        $scope.next_sync_time = languageModule.getString("EVERY DAY") + " " + synctime + ":00";
      } else {
        switch(data.dateform) {
          case 0:
            $scope.next_sync_time = sync_year + "/" + sync_month + "/" + sync_day + " " + synctime + ":00";
            break;
          case 1:
            $scope.next_sync_time = sync_month + "/" + sync_day + "/" + sync_year + " " + synctime + ":00";
            break;
          case 2:
            $scope.next_sync_time = sync_day + "/" + sync_month + "/" + sync_year + " " + synctime + ":00";
            break;
        }
      }
    };

    $scope.$on('$locationChangeSuccess', function(event) {
      scmModule.unregist("INFY_TIMECHANGE_API_BEGIN", INFY_TIMECHANGE_API_BEGIN);
    });
    var INFY_TIMECHANGE_API_BEGIN = function(data) {
      if(!$scope.notice_change_time) {
        $scope.change_time_modal_open();
      }

    };

    var init_time_change_modal = function(url, ctrl, size) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        scope: $scope,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : false
      });

      return modalInstance;
    };

    var init_modal = function(url, ctrl, size, time) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        scope: $scope,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : false,
        resolve: {
          time: function () {
            return time;
          }
        }
      });

      return modalInstance;
    };

    var init_modal_dualtime = function(url, ctrl, size, offset_hour, offset_minute, time1, time2) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        scope: $scope,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : false,
        resolve: {
          offset_hour: function () {
            return offset_hour;
          },
          offset_minute: function () {
            return offset_minute;
          },
          time1: function () {
            return time1;
          },
          time2: function () {
            return time2;
          }
        }
      });

      return modalInstance;
    }

    var updateTimeString = function(){
      $scope.datetime_string = $scope.datetime.toString();
      $scope.datetime_value = $scope.datetime.valueOf();
    }

    $scope.change_time_modal_open = function () {
      var modalInstance;
      $scope.notice_change_time = true;
      modalInstance = init_time_change_modal('views/modal/notice_time_change.html', 'SetDatetimeNvrNoticeCtrl', 'sm');

      modalInstance.result.then(function () {
        $scope.notice_change_time = false;

        $scope.data.set_time.time = 0;

        if($scope.flag_saving === true) {
          $rootScope.$broadcast('setup:set:data', $scope.data);
        }
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };

    $scope.datetime_open = function () {
      var modalInstance;
      modalInstance = init_modal('views/modal/set_datetime_nvr.html', 'SetDatetimeNvrCtrl', '', $scope.datetime);
      $scope.origTime = angular.copy($scope.datetime);
      modalInstance.result.then(function (time) {
        $scope.datetime = time;

        updateTimeString();
        $scope.data.set_time.time = $scope.datetime.valueOf();

      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };

    $scope.holiday_add_open = function (param_selected_date) {
      var modalInstance = init_modal('views/modal/holiday/add_holiday.html', 'AddHolidayCtrl', '', param_selected_date);
      modalInstance.result.then(function (result) {

      })
    };

    $scope.holiday_delete = function (param_selected_date) {
      param_selected_date = param_selected_date;

      // delete element from holiday list
      for(var i=0; i<param_selected_date.length; i++) {
        for(var j=0; j<$scope.holiday_list.length; j++) {
          if($scope.holiday_list[j].real_val == param_selected_date[i]) {
            $scope.holiday_list.splice(j, 1);
          }
        }
      }

      // assemble data for db.
      for(var i=0; i<MAX_HOLIDAY; i++) {
        (i < $scope.holiday_list.length) ? $scope.data.holiday[i] = $scope.holiday_list[i].real_val
                                         : $scope.data.holiday[i] = "";
      }

      $scope.data.holiday.cnt = $scope.holiday_list.length;
      $scope.$broadcast('set:holiday:data', $scope.holiday_list);
    }

    $scope.datepickerSelectCallback = function(param_selected_date){
      if($scope.holiday_list.length >= 50) {
        $scope.holiday_error_msg = (languageModule.getString("Up to 50 dates can be specified as holidays.") || "Up to 50 dates can be specified as holidays.");
        if($scope.holiday_error_msg_timeout == undefined || $scope.holiday_error_msg_timeout == null) {
          $scope.holiday_error_msg_timeout = setTimeout(function(){
            $scope.holiday_error_msg = null;
            $scope.holiday_error_msg_timeout = null;
          }, 10000);
        }
      } else {
        $scope.holiday_add_open(param_selected_date);
      }
    }

    $scope.usr_def_dst_open = function() {
      var modalInstance;
      var start_time = 0;
      var end_time = 0;
      var offset_hour = 0;
      var offset_minute = 0;

      if($scope.data.timezone.dst_start != 0) {
        start_time = new timeModule1($scope.data.timezone.dst_start);
      } else {
        start_time = new timeModule1();
      }

      if($scope.data.timezone.dst_end != 0) {
        end_time = new timeModule1($scope.data.timezone.dst_end);
      } else {
        end_time = new timeModule1();
      }

      offset_hour = parseInt($scope.data.timezone.dst_offset / 3600);
      offset_minute = parseInt($scope.data.timezone.dst_offset % 3600) / 60;

      modalInstance = init_modal_dualtime('views/modal/datetime/usr_def_dst_tmpl.html', 'SetUsrDefDSTCtrl', '', offset_hour, offset_minute, start_time, end_time);

      modalInstance.result.then(function (time){
        $scope.datetime = time;
      }, function(){
        $log.info('Modal dismissed at: ' + new Date());
      });
    }

    $scope.npt_sync = function() {
      var api = "system/datetime/sync_manual"
      var params = {};
      if(infoModule.getStatus() === 1) {
        waitModal.show();
        httpModule.post(api, params)
          .then(timeSyncCallSuccess, timeSyncCallError);
      } else if (infoModule.getStatus() === 5 || infoModule.getStatus() === 4 || infoModule.getStatus() === 3) {
        noticeModal.show("FAIL", "DVR is not live mode.");
      } else {
        noticeModal.show("FAIL", "NVR setup is being configured by local administrator.!");
      }
    };

    var timeSyncCallSuccess = function(data) {
      waitModal.hide();
    };

    var timeSyncCallError = function(data) {
      waitModal.hide();
      noticeModal.show("FAIL", "Can't synchronize time\nwith NTP server.");
    };


    $scope.$on('webra:time:tick', function(event, data) {
      $scope.updateDateTimeView(data.timestamp, $scope.data.dateform, $scope.data.timeform);
    });

    $scope.updateDateTimeView = function(timestamp) {
      if($scope.data.set_time != null && $scope.data.set_time.time == 0){
        $scope.datetime = new timeModule1(timestamp);
      }

      if($scope.data.dateform == 0) {
        $scope.datetime.dateFormat("yyyy/MM/dd");
      } else if($scope.data.dateform == 1) {
        $scope.datetime.dateFormat("MM/dd/yyyy");
      } else if($scope.data.dateform == 2) {
        $scope.datetime.dateFormat("dd/MM/yyyy");
      }

      if($scope.data.timeform == 0) {
        $scope.datetime.timeFormat("HH:mm:ss");
      } else if($scope.data.timeform == 1) {
        $scope.datetime.timeFormat("hh:mm:ss a");
      }

      if($scope.datetime != null) {
        $scope.datetime_string = $scope.datetime.toString();
      }
    };

    $scope.keydownDSTtimeAbb = function($event) {
      $event.srcElement.value = $event.srcElement.value.replace(/[^a-zA-Z]/g, '');
    }

  })

.controller('SetUsrDefDSTCtrl', function ($scope, $modalInstance, timeModule1, $log, offset_hour, offset_minute, time1, time2, languageModule) {
  $scope.dst_start = time1;
  $scope.dst_end = time2;
  $scope.offset_hour = offset_hour;
  $scope.offset_minute = offset_minute;

  $scope.$watch('dst_start', function(scope) {
    if(($scope.dst_start.valueOf() + 172800) > $scope.dst_end.valueOf()) {
      ////console.log("start in: "+$scope.dst_start.valueOf());
      $scope.dst_start.setTime($scope.dst_end.valueOf() - 172800);
      $scope.dst_start = angular.copy($scope.dst_start);
      ////console.log("start out: "+$scope.dst_start.valueOf());
    }
  });

  $scope.$watch('dst_end', function(scope) {
    if($scope.dst_end.valueOf() < ($scope.dst_start.valueOf() + 172800) ) {
      ////console.log("end in: "+$scope.dst_end.valueOf());
      $scope.dst_end.setTime($scope.dst_end.valueOf() + 172800);
      $scope.dst_end = angular.copy($scope.dst_end);
      ////console.log("end out: "+$scope.dst_end.valueOf());
    }
  });

  $scope.ok = function(){
    //if($scope.data.udd_use == 1) {
      $scope.data.timezone.dst_start = $scope.dst_start.valueOf();
      $scope.data.timezone.dst_end = $scope.dst_end.valueOf();
    //} else {
    //  $scope.data.dst_start = 0;
    //  $scope.data.dst_end = 0;
    //}

    $scope.data.timezone.dst_offset = ($scope.offset_hour * 3600) + ($scope.offset_minute * 60);

    $modalInstance.close();
  }

  $scope.cancel = function(){
    $modalInstance.close();
  }
})

.controller('SetDatetimeNvrNoticeCtrl', function ($rootScope, $scope, $modalInstance, $log, scmModule, loginModule, languageModule, noticeModal) {

    var initSCM = function() {
      //scmModule.regist("INFY_TIMECHANGE", TIMECHANGE);
      //scmModule.regist("IRET_SCM_CHANGE_SYSTEM_TIME", SCM_CHANGE_SYSTEM_TIME);
      //scmModule.regist("INFY_TIMECHANGE", TIMECHANGE_API_CMPL);
      scmModule.regist("IRET_SCM_CHANGE_SYSTEM_TIME", TIMECHANGE_API_CMPL);
      //scmModule.regist("INFY_TIMECHANGE_API_CMPL", TIMECHANGE_API_CMPL);
    };

    var TIMECHANGE = function(data) {
      // $scope.ok();
    };
    var SCM_CHANGE_SYSTEM_TIME = function(data) {
      // $scope.ok();
    };
    var TIMECHANGE_API_CMPL = function(data) {
      var result = true;

      loginModule.check_session_stop = false;
      scmModule.unregist("IRET_SCM_CHANGE_SYSTEM_TIME", TIMECHANGE_API_CMPL);
      loginModule.registSysDBChangeToSCM();
      // if(data.type == "ERROR" && data.result == 1) {
      //   //alert(languageModule.getString("It's unable to delete the data due to reserved one."));
      //   noticeModal.show("ERROR", "It's unable to delete the data due to reserved one.");
      // } else {
      //   //alert(languageModule.getString("It's unable to stop the file system."));
      //   noticeModal.show("ERROR", "It's unable to stop the file system.");
      // }

      if(data.data.error_code != 0) {
        noticeModal.show("ERROR", data.data.err_msg);
        result = false;
      }

      // switch(data.data.error_code) {
      //   case '0':
      //     // $z.current.updateTips(langArray['LTXT_TIME_CHANGE_SUCCESS']);
      //     break;
      //   case '-2':
      //     // $z.current.updateTips(langArray['LTXT_CANT_STOP_FILESYSTEM']);
      //     noticeModal.show("ERROR", "It's unable to stop the file system.");
      //     return false;
      //   case '-4':
      //     // $z.current.updateTips(langArray['LTXT_CANT_DELETE_RESERVED']);
      //     noticeModal.show("ERROR", "It's unable to delete the data due to reserved one.");
      //     return false;
      //   default:
      //     // $z.current.updateTips(langArray['LTXT_ERROR']);
      //     noticeModal.show("ERROR", "ERROR");
      //     return false;
      // }

      $scope.ok();

      return result;
    };

    initSCM();

    $scope.ok = function () {
      //scmModule.unregist("INFY_TIMECHANGE", TIMECHANGE);
      scmModule.unregist("IRET_SCM_CHANGE_SYSTEM_TIME", SCM_CHANGE_SYSTEM_TIME);
      //scmModule.unregist("INFY_TIMECHANGE_API_CMPL", TIMECHANGE_API_CMPL);
      $modalInstance.close();
    };

  })
.controller('AddHolidayCtrl', function($scope, $modalInstance, time, timeModule1, languageModule) {
  // define
  var selected_date = time;
  var first_day_index = null;
  var last_date = null;
  var end_date = null;
  $scope.current_date = null;
  $scope.current_parsed_day = null;
  $scope.index_of_current_week = null;
  $scope.selected_holiday_option = "A";

  var _year = 0;
  var _month = 0;
  var _date = 0;
  var _day = 0;
  var _db_string_without_option = null;

  // inner function
  var _parseDayToDBChar = function(param_day_index) {
    var result = "A";
    
    param_day_index == 0 ? result = "A"
    :param_day_index == 1 ? result = "B"
    :param_day_index == 2 ? result = "C"
    :param_day_index == 3 ? result = "D"
    :param_day_index == 4 ? result = "E"
    :param_day_index == 5 ? result = "F"
    :result = "G"; /*param_day_index == 6*/
    
    return result;
  }

  // operation
  _year = time.localYear();
  _month = time.localMonth()+1;
  _date = time.localDate();
  _day = _parseDayToDBChar(time.localDay());
  _db_string_without_option = sprintf("%04d%02d%02d%s", _year, _month, _date, _day);
  
  // $scope.option_string_for_A = $scope._parse_holiday_db_to_string(_db_string_without_option+"A");
  $scope.option_string_for_A = languageModule.getString("Does not repeat") || "Does not repeat";
  $scope.option_string_for_B = $scope._parse_holiday_db_to_string(_db_string_without_option+"B");
  $scope.option_string_for_C = $scope._parse_holiday_db_to_string(_db_string_without_option+"C");
  $scope.option_string_for_D = $scope._parse_holiday_db_to_string(_db_string_without_option+"D");
  $scope.option_string_for_E = $scope._parse_holiday_db_to_string(_db_string_without_option+"E");
  
  // scope function
  $scope.ok = function(){
    var _year = selected_date.localYear();
    var _month = selected_date.localMonth()+1;
    var _date = selected_date.localDate();
    var _day = _parseDayToDBChar(selected_date.localDay());
    var _option = $scope.selected_holiday_option;
    var _real_val = sprintf("%04d%02d%02d%s%s", _year, _month, _date, _day, _option);
    var _parsed_val = $scope._parse_holiday_db_to_string(_real_val);
    
    if($scope.holiday_list.length<50) {
      var last_index_holiday_list = $scope.holiday_list.length;
      var is_duplicated = false;

      for(var i=0; i<last_index_holiday_list; i++) {
        if ($scope.holiday_list[i].real_val == _real_val) {
          is_duplicated = true;
          break;
        }
      }

      if(is_duplicated == true) {
        $scope.error_msg = (languageModule.getString("The same holiday data exists.") || "The same holiday data exists.");
        setTimeout(function(){
          $scope.error_msg = null;
        }, 10000);
        return false;
        $modalInstance.close();
        return false;
      } else {
        $scope.error_msg = null;
      }

      $scope.data.holiday[last_index_holiday_list] = _real_val;
      $scope.data.holiday.cnt += 1;
      $scope._init_holiday_list();

      $modalInstance.close();
    } else {
      $scope.error_msg = "Up to 50 dates can be specified as holidays.";
      setTimeout(function(){
        $scope.error_msg = null;
      }, 10000);
    }

  }

  $scope.close = function(){
    $modalInstance.dismiss('cancel');
  }
  
  // initializing
  selected_date = time;
  first_day_index = new timeModule1(time.localYear(), time.localMonth(), 1).localDay();
  last_date = new timeModule1(time.localYear(), time.localMonth()+1, 0).localDate();
  end_date = last_date;
  $scope.current_date = time.localDate();
  $scope.current_parsed_day = $scope._parseDay(time.localDay());
  $scope.index_of_current_week = 0;
  
  $scope.index_of_current_week = $scope._get_week_index(selected_date);
})
.controller('SetDatetimeNvrCtrl', function ($scope, $modalInstance, time, $log, httpModule, languageModule) {

    $scope.dt = time;

    $scope.ori_dt = angular.copy($scope.dt.valueOf());

    $scope.check_passwd = false;
    $scope.check_warning = false;
    $scope.$watch('dt', function(newValue, oldValue, scope) {
      if($scope.ori_dt > $scope.dt.valueOf()){
        $scope.msg_warning = languageModule.getString("From now until the time you want to change the video will be deleted,\nhowever, the data will be backed up separately.\nAre you sure to continue?\n(* The data can be seen in Reserved Data Management)");
        $scope.check_warning = true;
      } else {
        $scope.check_warning = false;
      }
    });

    $scope.open = function($event) {
      //console.log("open");
      $event.preventDefault();
      $event.stopPropagation();

      $scope.opened = true;
    };

    $scope.update = function() {

    };

    $scope.changed = function () {
      setTimeout(function(){
        $scope.$apply(function(){
          $log.log('Time changed to: ' + $scope.dt);
        })
      },100)

    };

    var get_pass = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;

      var params = {
        "check_pass":{
          "passwd":$scope.passwd
        }
      }

      httpModule.post("check_pass" + "?" + timestamp + rand,  params)
        .then(getPassSuccess, getPassFail);
    };

    var getPassSuccess = function(data) {
      var correct = data.data.data._session.correct;
      if(correct == true) {
        $scope.check_passwd = false;
        $modalInstance.close($scope.dt);
      } else {
        $scope.check_passwd = true;
      }
    };

    var getPassFail = function(data) {

    };


    $scope.ok = function () {
      get_pass();
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  });
