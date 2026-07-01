'use strict';

angular.module('webra.search.event', [
    'webra.module.time',
    'webra.module.http',
    'webra.module.language',
    'webra.module.info',
    'webra.widget.timepicker',
    'webra.module.doublelogin',
    'webra.widget.pagination'
  ])
  .controller('SearchEventCtrl',
    function ($scope, timeModule1, $log, $rootScope, httpModule, languageModule, $modal, infoModule, $location, $routeParams, doubleLoginModule) {

    //Event LOG
    $scope.eventlog = new Array();
    $scope.isOpenFromTimepicker = false;
    $scope.isOpenToTimepicker = false;
    $scope.showMeridian = infoModule.time_format==1?true:false;

    $scope.$on('$locationChangeSuccess', function(event) {
      $location.search('starttime', null);
      $location.search('endtime', null);
    });

    $scope.$on("device:info:capability", function(event,data) {
      // console.log(data);
      $scope.debug_mode = data.debug_mode;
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

    $scope.init_eventlog = function() {
      doubleLoginModule.startCheck();
      $scope.setTimeInit();
      $scope.init_pagination();
      $scope.last_log_id = 0;
      $scope.last_log_id_overflow = 0;
      $scope.mode = 0;
      $scope.max_channel = infoModule.max_channel;
      $scope.pb_starttime = 0;
      $scope.show_vcevent = true;
      if( !infoModule.supported_va.is_supported_dmva ) {
        $scope.show_vcevent = false;  
      }
      $scope.is_activated_dmva = infoModule.activated_license.is_activated_dmva;
      $scope.disabled_vca();
      setTimeout(function () {
        $rootScope.$broadcast('player:change_view_event_1ch', 0);
        $rootScope.$broadcast('player:playback:stop');
      }, 1000);
    };

    $scope.$on('device:info:maxchannel', function(event, data) {
      $scope.max_channel = data;
    });

    $scope.setTimeInit = function() {
      if($routeParams.starttime && $routeParams.endtime) {
        $scope.endtime   = new timeModule1(parseInt($routeParams.starttime));
        $scope.starttime = new timeModule1(parseInt($routeParams.endtime));
      } else {
        $scope.endtime   = new timeModule1();
        $scope.starttime = new timeModule1($scope.endtime - 300);
      }
    };

    $scope.init_pagination = function() {
      $scope.totalItems = $scope.eventlog.length;
      $scope.itemsPerPage = 19;
      $scope.currentPage = 1;
    };
    
    $scope.disabled_vca = function() {
      if($scope.log_channel == -1) {
        // for(var i = 0; i<$scope.max_channel; i++) {
        //   if($scope.is_activated_dmva[i] == false) {
        //     $scope.enabled_vcaevent = false;
        //     return;
        //   }
        // }
        $scope.enabled_vcaevent = true;
      } else { 
        $scope.enabled_vcaevent = $scope.is_activated_dmva[$scope.log_channel];
      }
    }

    var swapData = function(ori){
      var tmp = new Array();

      for( var i = ori.length-1 ; i >= 0 ; i-- ) {
        tmp.push(ori[i]);
      }

      return tmp;
    };

    $scope.sort_option_change = function(){
      clearData();
      $scope.get_eventlog(0);
    };

    var clearData = function() {
      $scope.mode = 0;
      $scope.eventlog = [];
      $scope.currentPage = 1;
      $scope.selectedIndex = undefined;

      update_data();
    };

    var update_data = function() {
      var begin = (($scope.currentPage - 1) * $scope.itemsPerPage),
          end = begin + $scope.itemsPerPage;

      $scope.filteredeventlog = $scope.eventlog.slice(begin, end);
      $scope.totalItems = $scope.eventlog.length;
    };

    $scope.$watchCollection('currentPage + numPerPage', function() {
      update_data();
    });

    $scope.getLogChannel = function() {
      if($scope.log_channel == -1){
        $scope.channelOpt = false;
        $scope.systemevent = true;
        $scope.smartevent = true;
        $scope.netevent = true;
        $scope.setupevent = true;
        // $scope.vaevent = true;
      } else {
        $scope.channelOpt = true;
        $scope.systemevent = false;
        $scope.smartevent = false;
        $scope.netevent = false;
        $scope.setupevent = false;
        // $scope.vaevent = false;
      }
      $scope.disabled_vca();
    };

    $scope.get_eventlog = function(mode) {
      var alarmevent = 0;
      var motionevent = 0;
      var recordevent = 0;
      var setupevent = 0;
      var smartevent = 0;
      var systemevent = 0;
      var vlossevent = 0;
      var netevent = 0;
      var ipcamevent = 0;
      var vaevent = 0;
      var posevent = 0;
      var aievent = 0;
      var debugevent = 0;
      var tamperevent = 0;
      //console.log($scope.alarmevent);
      if($scope.alarmevent != undefined && $scope.alarmevent)
        alarmevent = 1;
      if($scope.motionevent != undefined && $scope.motionevent)
        motionevent = 1;
      if($scope.recordevent != undefined && $scope.recordevent)
        recordevent = 1;
      if($scope.setupevent != undefined && $scope.setupevent)
        setupevent = 1;
      if($scope.smartevent != undefined && $scope.smartevent)
        smartevent = 1;
      if($scope.systemevent != undefined && $scope.systemevent)
        systemevent = 1;
      if($scope.vlossevent != undefined && $scope.vlossevent)
        vlossevent = 1;
      if($scope.netevent != undefined && $scope.netevent)
        netevent = 1;
      if($scope.ipcamevent != undefined && $scope.ipcamevent)
        ipcamevent = 1;
      if($scope.vaevent != undefined && $scope.vaevent)
        vaevent = 1;
      if($scope.posevent != undefined && $scope.posevent)
        posevent = 1;
      if($scope.aievent != undefined && $scope.aievent)
        aievent = 1;
      if($scope.tamperevent != undefined && $scope.tamperevent)
        tamperevent = 1;
      if($scope.debugevent != undefined && $scope.debugevent)
        debugevent = 1;

      $scope.mode = mode;

      var set_log = {
         "event" :
          {
            "alarmevent" : alarmevent,
            "motionevent" : motionevent,
            "recordevent" : recordevent,
            "setupevent" : setupevent,
            "smartevent" : smartevent,
            "systemevent" : systemevent,
            "vlossevent" : vlossevent,
            "netevent" : netevent,
            "ipcamevent" : ipcamevent,
            "vaevent" : vaevent,
            "posevent" : posevent,
            "aievent" : aievent,
            "tamperevent" : tamperevent,
            "debugevent" : debugevent,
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
            "dst" : 1,
            "logsort" : $scope.sort_option,
            "mode" : $scope.mode,
            "log_id" : $scope.last_log_id,
            "log_id_overflow" : $scope.last_log_id_overflow,
            "chmask" : $scope.log_channel
          }
        };

      httpModule.put("log/eventlog_search" , set_log)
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
      //console.log("GetLogDataSuccess");
      if($scope.mode == 0){
        $scope.eventlog = [];
        $scope.currentPage = 1;
      }

      var cnt = data.data.data.event.log_count;
      var logdata = data.data.data.event;
      //console.log(logdata);
      for(var i = 0 ; i < data.data.data.event.log_count ; i ++ ) {
        logdata["log" + i].time = new timeModule1(
          parseInt(logdata["log" + i].year, 10),
          parseInt(logdata["log" + i].mon, 10),
          parseInt(logdata["log" + i].mday, 10),
          parseInt(logdata["log" + i].hour, 10),
          parseInt(logdata["log" + i].min, 10),
          parseInt(logdata["log" + i].sec, 10));
        logdata["log" + i].contents = languageModule.logMsg(
          logdata["log" + i].type,
          logdata["log" + i].param1,
          logdata["log" + i].param2,
          logdata["log" + i].log_id,
          logdata["log" + i].text
          );

        logdata["log" + i].typename = languageModule.logType(logdata["log" + i].type , logdata["log" + i].param1, logdata["log" + i].param2);

        if(logdata["log" + i].log_id_overflow > 0) {
          var overflow = logdata["log" + i].log_id_overflow * 100000000;
          logdata["log" + i].sort_log_id = logdata["log" + i].log_id + overflow;
        } else {
          logdata["log" + i].sort_log_id = logdata["log" + i].log_id;
        }

        if($scope.log_channel > -1){
          if( parseInt(logdata["log" + i].param1) == $scope.log_channel ){
            $scope.eventlog.push(logdata["log" + i]);
          }
        } else {
          $scope.eventlog.push(logdata["log" + i]);
        }
      }

      $scope.eventlog.sort(function(a, b)
      {
        return a.sort_log_id < b.sort_log_id ? -1 : a.sort_log_id > b.sort_log_id ? 1 : 0;
      });

      if($scope.sort_option){
        $scope.eventlog = swapData($scope.eventlog);
      }

      if($scope.eventlog.length > 0){
        $scope.last_log_id = $scope.eventlog[$scope.eventlog.length-1].log_id;
        $scope.last_log_id_overflow = $scope.eventlog[$scope.eventlog.length-1].log_id_overflow;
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

    $scope.setPlaybackTime = function(starttime, endtime, eventData, index) {
      var playBackList = ["ALARM", "MOTION", "VIDEO", "RECORD"];
      $scope.selectedIndex = index;
      $scope.pb_starttime = parseInt(starttime);
      var ch = -1;

      if(eventData.param1 != undefined && eventData.param1 != null) {
        ch = parseInt(eventData.param1);
      }
      if(playBackList.indexOf(eventData.typename) == -1) {
        $rootScope.$broadcast('player:playback:stop');
      } else {
        $rootScope.$broadcast('player:playback:play', starttime, endtime, ch);
      }
    };

    $scope.all_checkbox = function() {
      $scope.allcheckbox = !$scope.allcheckbox;
      if($scope.allcheckbox) {
        $scope.alarmevent = true;
        $scope.motionevent = true;
        $scope.vlossevent = true;
        $scope.recordevent = true;
        $scope.log_channel == -1 ? $scope.systemevent = true : $scope.systemevent = false;
        $scope.log_channel == -1 ? $scope.smartevent = true : $scope.smartevent = false;
        $scope.log_channel == -1 ? $scope.netevent = true : $scope.netevent = false;
        $scope.log_channel == -1 ? $scope.setupevent = true : $scope.setupevent = false;
        $scope.ipcamevent = true;
        $scope.posevent = true;
        $scope.vaevent = true;
        $scope.aievent = true;
      } else {
        $scope.alarmevent = false;
        $scope.motionevent = false;
        $scope.vlossevent = false;
        $scope.recordevent = false;
        $scope.systemevent = false;
        $scope.smartevent = false;
        $scope.netevent = false;
        $scope.ipcamevent = false;
        $scope.setupevent = false;
        $scope.posevent = false;
        if($scope.show_vcevent) {
          $scope.vaevent = false;
        }
      }
    };

    $scope.isAllChecked = function(){
      if ($scope.alarmevent
          && $scope.motionevent
          && $scope.vlossevent
          && $scope.recordevent
          && $scope.systemevent
          && $scope.smartevent
          && $scope.netevent
          && $scope.ipcamevent
          && $scope.setupevent
          && $scope.posevent
          && ((!$scope.show_vcevent) ||($scope.show_vcevent && $scope.vaevent))) {
        $scope.allcheckbox = true;
      } else {
        $scope.allcheckbox = false;
      }
    };

    $scope.openFromTimepicker = function($event) {
      $scope.isOpenFromTimepicker = !$scope.isOpenFromTimepicker;
    };

    $scope.openToTimepicker = function($event) {
      $scope.isOpenToTimepicker = !$scope.isOpenToTimepicker;
    };

    // TODO: 밑에 정리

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
        // console.log(time);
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
