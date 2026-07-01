'use strict';

angular.module('webra.search.pos', [
    'webra.module.time',
    'webra.module.http',
    'webra.module.language',
    'webra.module.info',
    'webra.widget.timepicker',
    'webra.module.doublelogin',
    'webra.widget.pagination'
  ])
  .controller('SearchPosCtrl',
    function ($scope, timeModule1, $log, $rootScope, httpModule, languageModule, $modal, infoModule, $location, doubleLoginModule) {

    //Event LOG
    $scope.pos_data = new Array();
    $scope.isOpenFromTimepicker = false;
    $scope.isOpenToTimepicker = false;
    $scope.showMeridian = infoModule.time_format==1?true:false;

    $scope.init_poslog = function() {
      doubleLoginModule.startCheck();
      $scope.setTimeInit();
      $scope.init_pagination();
      $scope.last_log_id = 0;
      $scope.last_log_id_overflow = 0;
      $scope.direction = 0;
      $scope.select_direction = 0;
      $scope.mode = 0;
      $scope.max_channel = infoModule.max_channel;
      $scope.pb_starttime = 0;
      $scope.operation0 = 0;
      $scope.operation1 = 0;
      setTimeout(function () {
        $rootScope.$broadcast('player:change_view_event_1ch', 0);
        $rootScope.$broadcast('player:playback:stop');
      }, 1000);
    };

    $scope.$on('device:info:maxchannel', function(event, data) {
      $scope.max_channel = data;
    });

    $scope.$watch('starttime', function(newValue, oldValue) {
      if($scope.endtime.timestamp < newValue.timestamp){
        $scope.starttime = angular.copy(oldValue);
      }
    });

    $scope.$watch('endtime', function(newValue, oldValue) {
      if($scope.starttime.timestamp > newValue.timestamp){
        $scope.endtime = angular.copy(oldValue);
      }
    });

    $scope.setTimeInit = function() {
      $scope.endtime = new timeModule1();
      $scope.starttime = new timeModule1($scope.endtime-300);
    };

    $scope.init_pagination = function() {
      //event log
      $scope.totalItems = $scope.pos_data.length;
      $scope.itemsPerPage = 19;
      $scope.currentPage = 1;
    };

    $scope.pageChanged = function(btn_direction) {
      if(!$scope.last_log_id) {
        return;
      }
      $scope.direction = parseInt(btn_direction);
      $scope.get_posdata(1);
    };

    var swapData = function(ori){
      var tmp = new Array();

      for( var i = ori.length-1 ; i >= 0 ; i-- ) {
        tmp.push(ori[i]);
      }

      return tmp;
    };

    var update_data = function() {
      var begin = (($scope.currentPage - 1) * $scope.itemsPerPage),
          end = begin + $scope.itemsPerPage;

      $scope.filteredposlog = $scope.pos_data.slice(begin, end);
      $scope.totalItems = $scope.pos_data.length;
    };

    $scope.$watchCollection('currentPage + numPerPage', function() {
      update_data();
    });

    $scope.get_posdata = function(mode) {
      // mode 0 get first data
      // mode 1
      if(!mode){
        $scope.last_log_id = 0;
        $scope.last_log_id_overflow = 0;
        $scope.direction = angular.copy($scope.select_direction);
      }

      var alarmevent = 0;
      var ch01 = 0;
      var ch02 = 0;
      var ch03 = 0;
      var ch04 = 0;
      var ch05 = 0;
      var ch06 = 0;
      var ch07 = 0;
      var ch08 = 0;
      var ch09 = 0;
      var ch10 = 0;
      var ch11 = 0;
      var ch12 = 0;
      var ch13 = 0;
      var ch14 = 0;
      var ch15 = 0;
      var ch16 = 0;
      var ch17 = 0;
      var ch18 = 0;
      var ch19 = 0;
      var ch20 = 0;
      var ch21 = 0;
      var ch22 = 0;
      var ch23 = 0;
      var ch24 = 0;
      var ch25 = 0;
      var ch26 = 0;
      var ch27 = 0;
      var ch28 = 0;
      var ch29 = 0;
      var ch30 = 0;
      var ch31 = 0;
      var ch32 = 0;
      
      if($scope.ch01_btn != undefined && $scope.ch01_btn)
        ch01 = 1;
      if($scope.ch02_btn != undefined && $scope.ch02_btn)
        ch02 = 1;
      if($scope.ch03_btn != undefined && $scope.ch03_btn)
        ch03 = 1;
      if($scope.ch04_btn != undefined && $scope.ch04_btn)
        ch04 = 1;
      if($scope.ch05_btn != undefined && $scope.ch05_btn)
        ch05 = 1;
      if($scope.ch06_btn != undefined && $scope.ch06_btn)
        ch06 = 1;
      if($scope.ch07_btn != undefined && $scope.ch07_btn)
        ch07 = 1;
      if($scope.ch08_btn != undefined && $scope.ch08_btn)
        ch08 = 1;
      if($scope.ch09_btn != undefined && $scope.ch09_btn)
        ch09 = 1;
      if($scope.ch10_btn != undefined && $scope.ch10_btn)
        ch10 = 1;
      if($scope.ch11_btn != undefined && $scope.ch11_btn)
        ch11 = 1;
      if($scope.ch12_btn != undefined && $scope.ch12_btn)
        ch12 = 1;
      if($scope.ch13_btn != undefined && $scope.ch13_btn)
        ch13 = 1;
      if($scope.ch14_btn != undefined && $scope.ch14_btn)
        ch14 = 1;
      if($scope.ch15_btn != undefined && $scope.ch15_btn)
        ch15 = 1;
      if($scope.ch16_btn != undefined && $scope.ch16_btn)
        ch16 = 1;
      if($scope.ch17_btn != undefined && $scope.ch17_btn)
        ch17 = 1;
      if($scope.ch18_btn != undefined && $scope.ch18_btn)
        ch18 = 1;
      if($scope.ch19_btn != undefined && $scope.ch19_btn)
        ch19 = 1;
      if($scope.ch20_btn != undefined && $scope.ch20_btn)
        ch20 = 1;
      if($scope.ch21_btn != undefined && $scope.ch21_btn)
        ch21 = 1;
      if($scope.ch22_btn != undefined && $scope.ch22_btn)
        ch22 = 1;
      if($scope.ch23_btn != undefined && $scope.ch23_btn)
        ch23 = 1;
      if($scope.ch24_btn != undefined && $scope.ch24_btn)
        ch24 = 1;
      if($scope.ch25_btn != undefined && $scope.ch25_btn)
        ch25 = 1;
      if($scope.ch26_btn != undefined && $scope.ch26_btn)
        ch26 = 1;
      if($scope.ch27_btn != undefined && $scope.ch27_btn)
        ch27 = 1;
      if($scope.ch28_btn != undefined && $scope.ch28_btn)
        ch28 = 1;
      if($scope.ch29_btn != undefined && $scope.ch29_btn)
        ch29 = 1;
      if($scope.ch30_btn != undefined && $scope.ch30_btn)
        ch30 = 1;
      if($scope.ch31_btn != undefined && $scope.ch31_btn)
        ch31 = 1;
      if($scope.ch32_btn != undefined && $scope.ch32_btn)
        ch32 = 1;

      if($scope.match_case)
        $scope.match_case_num = 1;
      else
        $scope.match_case_num = 0;

      if($scope.match_whole)
        $scope.match_whole_num = 1;
      else
        $scope.match_whole_num = 0;

      if($scope.search_text0 == null || $scope.search_text0 == undefined)
        $scope.search_text0 = "";

      if($scope.search_text1 == null || $scope.search_text1 == undefined)
        $scope.search_text1 = "";

      if($scope.search_text2 == null || $scope.search_text2 == undefined)
        $scope.search_text2 = "";

      var set_pos = {
         "pos_search" :
          {
            "check_ch0" : ch01,
            "check_ch1" : ch02,
            "check_ch2" : ch03,
            "check_ch3" : ch04,
            "check_ch4" : ch05,
            "check_ch5" : ch06,
            "check_ch6" : ch07,
            "check_ch7" : ch08,
            "check_ch8" : ch09,
            "check_ch9" : ch10,
            "check_ch10" : ch11,
            "check_ch11" : ch12,
            "check_ch12" : ch13,
            "check_ch13" : ch14,
            "check_ch14" : ch15,
            "check_ch15" : ch16,
            "check_ch16" : ch17,
            "check_ch17" : ch18,
            "check_ch18" : ch19,
            "check_ch19" : ch20,
            "check_ch20" : ch21,
            "check_ch21" : ch22,
            "check_ch22" : ch23,
            "check_ch23" : ch24,
            "check_ch24" : ch25,
            "check_ch25" : ch26,
            "check_ch26" : ch27,
            "check_ch27" : ch28,
            "check_ch28" : ch29,
            "check_ch29" : ch30,
            "check_ch30" : ch31,
            "check_ch31" : ch32,
            "direction" : $scope.direction,
            "search_str0" : $scope.search_text0,
            "search_str1" : $scope.search_text1,
            "search_str2" : $scope.search_text2,
            "operation0" : $scope.operation0,
            "operation1" : $scope.operation1,
            "fromyear" : $scope.starttime.localYear(),
            "frommonth" : $scope.starttime.localMonth(),
            "fromday" : $scope.starttime.localDate(),
            "fromhour" : $scope.starttime.localHours(),
            "fromminute" : $scope.starttime.localMinutes(),
            "fromsecond" : $scope.starttime.localSeconds(),
            "toyear" : $scope.endtime.localYear(),
            "tomonth" : $scope.endtime.localMonth(),
            "today" : $scope.endtime.localDate(),
            "tohour" : $scope.endtime.localHours(),
            "tominute" : $scope.endtime.localMinutes(),
            "tosecond" : $scope.endtime.localSeconds(),
            "log_id" : $scope.last_log_id,
            "log_id_overflow" : $scope.last_log_id_overflow,
            "match_case" : $scope.match_case_num,
            "match_whole" : $scope.match_whole_num,
            "count" : 19
          }
        };

      httpModule.put("log/pos_search" , set_pos)
        .then($scope.GetLogDataSuccess, $scope.GetLogDataError);
    };

    var leadingZeros = function(n, digits) {
      var zero = '';
      n = n.toString();

      if (n.length < digits) {
        for (var i = 0; i < digits - n.length; i++)
          zero += '0';
      }
      return zero + n;
    }

    $scope.GetLogDataSuccess = function(data) {
      var cnt = data.data.data.pos_search.pos.count;
      if(cnt < 0){
        return;
      }

      $scope.pos_data = [];

      var posdata = data.data.data.pos_search;
      for(var i = 0 ; i < cnt ; i ++ ) {
        posdata.pos[i].time = posdata.pos[i].timestamp;
        $scope.pos_data.push(posdata.pos[i]);
      }

      if($scope.pos_data.length > 0){

        $scope.last_log_id = $scope.pos_data[$scope.pos_data.length-1].log_id;
        $scope.last_log_id_overflow = $scope.pos_data[$scope.pos_data.length-1].log_id_overflow;
      }
      update_data();
    };

    $scope.GetLogDataError = function(data) {
      //console.log("GetLogDataError");
      //console.log(data);
  	};

    $scope.goPlaybackTime = function(starttime, endtime, ch) {
      $location.path('/live').search({"playback" : starttime});
    };

    $scope.setPlaybackTime = function(starttime, endtime, ch, index) {
      $scope.selectedIndex = index;
      $scope.pb_starttime = parseInt(starttime);
      // $rootScope.$broadcast('player:playback:play', starttime, endtime, parseInt(ch));
      $rootScope.$broadcast('player:playback:play', starttime, endtime, ch);
      var datetime = new timeModule1(starttime);
      //console.log(datetime.toString());
      //console.log(starttime);
    };

    $scope.all_checkbox1 = function() {
      // //console.log($scope.allcheckbox)
      var max_channel = infoModule.max_channel;

      $scope.allcheckbox = !$scope.allcheckbox;
      if($scope.allcheckbox) {
        for(var ch = 1; ch <= max_channel; ch++) {
          $scope[sprintf("ch%02d_btn", ch)] = true;
        }
      } else {
        for(var ch = 0; ch <= max_channel; ch++) {
          $scope[sprintf("ch%02d_btn", ch)] = false;
        }
      }
    };

    $scope.changeHandlerChannel = function(param_index) {
      var is_checked_all = true;

      for(var i=1; i<=$scope.max_channel; i++) {
        if ($scope[sprintf("ch%02d_btn", i)] == false) {
          is_checked_all = false;
          break;
        }
      }

      $scope.allcheckbox = is_checked_all;

    }

    $scope.openFromTimepicker = function($event) {
      $scope.isOpenFromTimepicker = !$scope.isOpenFromTimepicker;
    };

    $scope.openToTimepicker = function($event) {
      $scope.isOpenToTimepicker = !$scope.isOpenToTimepicker;
    };
    $scope.starttime_open = function () {
      var modalInstance;
      modalInstance = init_modal('views/modal/search_set_datetime_nvr.html', 'SetDatetimeStartNvrCtrl', '', $scope.starttime);

      modalInstance.result.then(function (time) {
        if($scope.endtime.valueOf() < time.valueOf()){
          // TODO 다국어.
          alert(languageModule.getString("TO cannot be before FROM."));
        } else {
          $scope.starttime = time;
        }
        updateTimeString("start");
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };

    $scope.endtime_open = function () {
      var modalInstance;
      modalInstance = init_modal('views/modal/search_set_datetime_nvr.html', 'SetDatetimeEndNvrCtrl', '', $scope.endtime);

      modalInstance.result.then(function (time) {
        if($scope.starttime.valueOf() > time.valueOf()){
          // TODO 다국어.
          alert(languageModule.getString("TO cannot be before FROM."));
        } else {
          $scope.endtime = time;
        }

        updateTimeString("end");
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };
  });
