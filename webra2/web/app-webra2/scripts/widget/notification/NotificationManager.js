'use strict';
// TODO.
// 나중에 위젯과 서비스를 분리 해야함.
angular.module('webra.widget.notification.service', [
    'webra.widget.notification.value',
    'webra.module.http',
    'webra.module.scm',
    'webra.module.info',
    'webra.module.language',
    'webra.module.ip',
    'webra.module.capacity',
    'webra.module.cookie',
    'webra.module.doublelogin'
  ])
  .factory('notificationWidget', [
                          '$rootScope',
                          '$http',
                          'new_api_url',
                          'old_api_url',
                          'old_cam_api_url',
                          'ipModule',
                          'capacityModule',
                          'scmModule',
                          'infoModule',
                          'languageModule',
                          'cookieModule',
                          'httpModule',
                          'doubleLoginModule',
    function ($rootScope, $http, new_api_url, old_api_url, old_cam_api_url, ipModule, capacityModule, scmModule, infoModule, languageModule, cookieModule, httpModule, doubleLoginModule) {
    var _module = {};

    var _max_channel;

    var _device_info;
    var _session_list;
    var _network_status;
    var _storage_status;
    var _system_status;
    var _system_event_status;
    var _datetime_ori;
    var _covert;

    var _SENSOR_HI16 = 0;
    var _SENSOR_CAM = 0;
    var _SENSOR_LO16 = 0;
    var _SENSOR = 0;
    var _ALARM_LO16 = 0;
    var _ALARM_HI16 = 0;
    var _ALARM = 0;
    var _SENSOR_DVR = 0;
    var _ALARM_CAM = 0;
    var _ALARM_DVR = 0;

    // Interval 반복 생성을 막기 위해 추가.
    // Datetime은 interval 안돌기 때문에 삭제.
    var _device_info_conn = false;
    var _session_list_conn = false;
    var _network_conn = false;
    var _storage_conn = false;
    var _system_conn = false;
    var _system_event_conn = false;
    var _live_log_conn = false;
    var _device_covert_conn = false;

    // Date/Time Display 1초 간격으로 시간을 카운트 해줘야함.
    // 그 갱신을 위해 Interval 관리 필요.
    var _datetime_status_conn =false;

    var stop_notification = function() {
      clearTimeout(_device_info_conn);
      clearTimeout(_session_list_conn);
      clearTimeout(_network_conn);
      clearTimeout(_storage_conn);
      //clearTimeout(_datetime_status_conn); // 시간은 멈추지 않는다.
      clearTimeout(_system_conn);
      clearTimeout(_system_event_conn);
      clearTimeout(_live_log_conn);
      // clearTimeout(_device_covert_conn);

      // scmModule.clearCallback();
    };
    //
    /*
      Init
     */
    _module.init = function() {
      _module.device_covert_init();
      _module.datetime_init();

      scmModule.regist("INFY_PANIC_REC_STATUS", function(data) {
        $rootScope.$broadcast('INFY_PANIC_REC_STATUS', data.result);
      });

      scmModule.regist("INFY_DISP_WAN_IP", function(data) {
        $rootScope.$broadcast('external_ip_Notification', data.data);
      });

      scmModule.regist("INFY_DDNS_NOTIFY", function(data) {
        var status = "";
        if(data.type != "PARAM"){
          status = "ERROR";
        } else {
          status = "OK";
        }

        $rootScope.$broadcast('ddns_status_Notification', status);
      });
    };

    _module.cam_init = function() {
      _module.get_cam_status();
      _session_list_conn = setTimeout(function() {
        _module.cam_init();
      },30000);
    };

    _module.session_init = function() {
        _module.get_session_status();
        _session_list_conn = setTimeout(function() {
          _module.session_init();
        },5000);
    };

    _module.network_init = function() {
        _module.get_network_status();
        if(_network_conn==null||_network_conn==undefined) {
          _network_conn = setTimeout(function() {
            _module.network_init();
          },30000);
        }
    };

    _module.storage_init = function() {
        _module.get_storage_status();
        if(_storage_conn==null||_storage_conn==undefined) {
          _storage_conn = setTimeout(function() {
            _module.storage_init();
          },30000);
        }
    };

    _module.datetime_init = function() {
      _module.get_datetime_display();
    };

    _module.system_init = function() {
    };

    _module.system_event_init = function() {
    };


    _module.live_log_init = function() {
      _module.get_live_log_status();
      if(_live_log_conn==null||_live_log_conn==undefined) {
        _live_log_conn = setTimeout(function() {
          _module.live_log_init();
        },3000);
      }
    };

    _module.device_covert_init = function() {
      this.get_covert_status();
      _device_covert_conn = setTimeout(function() {
        _module.device_covert_init();
      },3000);
    };

    /*
      API 연결부분.
     */

    _module.get_network_status = function() {
      var params = "";
      var option = "";

      var url = "network/info";
      httpModule.get(new_api_url + url, params)
        .then(_module.Network_status_Notification, _module.get_http_fail);
    };

    _module.get_storage_status = function() {
      var params = "";
      var option = "";
      var url = "storage/info";
      var timestamp = new Date().getTime();

      httpModule.get(new_api_url + url + '?' + timestamp, params)
        .then(_module.Storage_status_Notification, _module.get_http_fail);
    };

    _module.get_session_status = function() {
      var params = "";
      var option = "";
      var timestamp = new Date().getTime();
      var url = "stream/session_list"
      httpModule.get(new_api_url + url + "?" + timestamp, params)
        .then(_module.SessionList_print, _module.get_http_fail);
    };

    _module.get_cam_status = function() {
      var params = "";
      var option = "";
      var timestamp = new Date().getTime();
      var url = "cam/cam_list"
      httpModule.get(new_api_url + url + "?" + timestamp, params)
        .then(_module.Camera_status_Notification, _module.get_http_fail);
    };

    var bitmask_calc = function(data) {
      var notify = parseInt(data);
      var tmp = "";
      for(var i=0 ; i < 32 ; i++ ) { // 32 is the maximum number of channels
        if(notify & ( 1 << i )) {
          tmp += "1";
        } else {
          tmp += "0";
        }
      }

      return tmp;
    };

    _module.listenerLocationChangeSuccess = $rootScope.$on('$locationChangeSuccess', function(event) {
      stop_notification();
    });

    _module.listenerCancelSuccess = $rootScope.$on('network_status:close', function(event) {
      stop_notification();
    });

    _module.listenerDeviceInfo = $rootScope.$on('device:info', function(event, data) {
      if(data.status == 403) { return; }
      var is_camera_title_changed = false;
      var is_camera_title_onoff_changed = false;
      var is_camera_vloss_changed = false;
      var is_camera_event_osd_changed = false;
      var vloss = bitmask_calc(data.data.device.notify.vloss);
      var status = infoModule.getCameraStatus();
      var tmp_converted_cameranames = angular.copy(data.data.device.title);
      data.data.device.notify.vloss = vloss;

      if(_device_info != undefined && data.data != undefined) {
        for( var i = 0 ; i < infoModule.getMaxChannel() ; i ++ ) {
          if(status != undefined && status[i] != 0 && status[i] != 1){ //0: connected / 1: video loss / 2: no video
            tmp_converted_cameranames["name"+i] = "CAM" + parseInt(i+1);
          }
        }

        if(!angular.equals(_device_info.device.title, tmp_converted_cameranames)) {
          is_camera_title_changed = true;
        }
        if(!angular.equals(_device_info.device.title_on, data.data.device.title_on)) {
          is_camera_title_onoff_changed = true;
        }
        if(!angular.equals(vloss, _device_info.device.notify.vloss)) {
          is_camera_vloss_changed = true;

        }
        if(!angular.equals(_device_info.device.event_osd_disp, data.data.device.event_osd_disp)) {
          is_camera_event_osd_changed = true;
        }
      }

      _device_info = data.data;

      // TODO 이부분 정리를 좀 해야할듯.
      // get max channel
      $rootScope.$broadcast('device:info:maxchannel', _device_info.device.max_channel);
      // _module._max_channel = _device_info.device.max_channel;

      // get camera title
      if(is_camera_title_changed || is_camera_title_onoff_changed) {
        $rootScope.$broadcast('device:camera:title_on', _device_info.device.title_on);
      }

      // get model name
      $rootScope.$broadcast('device:info:model', _device_info.device.model.name);

      // Activex title
      if(is_camera_title_changed || is_camera_title_onoff_changed) {
        $rootScope.$broadcast('device:camera:title', _device_info.device.title);
      }
      // Activex vloss
      if(is_camera_vloss_changed) {
        $rootScope.$broadcast('device:camera:vloss', _device_info.device.notify.vloss);
      }
      $rootScope.$broadcast('device:sys_fan:fail', _device_info.device.notify);

      // Activex Event OSD Display
      if(is_camera_event_osd_changed) {
        $rootScope.$broadcast('device:camera:event_osd', _device_info.device.event_osd_disp);
      }

      // Langlist
      $rootScope.$broadcast('device:lang_list', _device_info.device.lang_list);
      $rootScope.$broadcast('device:language', _device_info.device.language);
    });

    _module.listenerDestroy = $rootScope.$on('destroy:notification', function(event) {
      stop_notification();
      _module.listenerDeviceInfo();
      _module.listenerLocationChangeSuccess();
      _module.listenerDestroy();
    })


    _module.get_covert_status = function() {

      var userid = cookieModule.getCookie('userid');
      var params = "";
      if(userid != undefined && userid != ""){
        params = {
        "covert" : {
          "login_user" : userid
          }
        };
        
        var option = "";
        var timestamp = new Date().getTime();
        var url = "covert";
        httpModule.put(url, params)
          .then(_module.device_covert_Notification, _module.get_http_fail);
      }
      
    };

    _module.get_datetime_display = function() {
      var params = "";
      var option = "";
      var timestamp = new Date().getTime();
      var url = "system/time";

      httpModule.get(new_api_url + url, params)
        .then(_module.datetime_notification, _module.get_http_fail);
    };

    _module.get_system_status = function() {
      var params = "";
      var option = "";
      var timestamp = new Date().getTime();
      var url = "mock/system_status.json";
    };

    _module.get_system_event_status = function() {
      var params = "";
      var option = "";
      var timestamp = new Date().getTime();
      var url = "mock/system_event_status.json";

      httpModule.get(new_api_url + url, params)
        .then(_module.datetime_notification, _module.get_http_fail);
    };

    _module.get_live_log_status = function() {
      var params = "";
      var option = "";
      var timestamp = new Date().getTime();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "log/live";

      httpModule.get(new_api_url + url + "?" + timestamp + rand, params)
        .then(_module.live_log_Notification, _module.get_http_fail);
    };


    _module.regNotification = function() {
      // Todo.
      // 등록해야하는것을 정리해보자.
      // Sensor(Cam, NVR), alarm(Cam, NVR), Motion, tamper, External IP,
      // DDNS Status, Session List, Temp, VCA, Video loss,
      // Recording,
    };


    /*
      broadcast 로 Controller 와 연결.
     */
    _module.SessionList_print = function(session_list) {
      session_list = session_list.data;
      $rootScope.$broadcast('SessionList', session_list.data);
    };

    _module.SessionDisconnect = function(session_id) {
      var params = {
        "session_disconnect" : {
            "idx" : session_id
          }
      };

      var option = "";
      var timestamp = new Date().getTime();
      var url = "stream/session_disconnect";

      httpModule.put(url, params)
        .then(function(data){}, _module.get_http_fail);

    };

    _module.Camera_status_Notification = function(status) {
      status = status.data.data;


      $rootScope.$broadcast('Camera_Notification', status);
    };

    _module.Network_status_Notification = function(status) {
      status = status.data.data;

      status.ipaddr = ipModule.uintToString(status.ipaddr);
      status.gateway = ipModule.uintToString(status.gateway);
      status.subnet = ipModule.uintToString(status.subnet);
      status.dns1 = ipModule.uintToString(status.dns1);
      status.dns2 = ipModule.uintToString(status.dns2);

      $rootScope.$broadcast('Network_Notification', status);
    };

    _module.Storage_status_Notification = function(status) {
      status = status.data;
      // 디스크 사이즈 변환.

      if(status.data.capacity === undefined) {
        return;
      }

      var total_size = Number(status.data.capacity.total_capacity_0) + Number(status.data.capacity.total_capacity_1);
      var total = capacityModule.Conversion(total_size);

      var used = capacityModule.Conversion(status.data.usage.disk_usage * 1024);
      var available = capacityModule.Conversion(total_size - (status.data.usage.disk_usage * 1024));

      status.total = total.value + " " + total.unit;
      status.used = used.value + " " + used.unit;
      status.available = available.value + " " + available.unit;

      $rootScope.$broadcast('Storage_Notification', status);
    };

    _module.datetime_notification = function(datetime) {
    };

    _module.System_event_status_Notification = function(status) {
      $rootScope.$broadcast('System_Event_Notification', status);
    };

    _module.live_log_Notification = function(data) {
      var msg = data.data.data.live_log;

      $rootScope.$broadcast('live_log_Notification', msg);
    };

    _module.device_covert_Notification = function(data) {
      // if(!angular.equals(data.data.data.covert.covert, _covert)) {
        // get camera covert 상태 작업해야함.
        _covert = data.data.data.covert.covert;
        $rootScope.$broadcast('device:camera:covert', _covert);
      // }
    };

    _module.get_http_fail = function(data){
    };


    /*
      아직 모듈화 안된것.
     */
    var getTimestamp = function(str) {
      var d = str.match(/\d+/g); // extract date parts
      return +new Date(d[0], d[1] - 1, d[2], d[3], d[4], d[5]); // build Date object
    }
    var zeroPad = function(nr,base){
      var  len = (String(base).length - String(nr).length)+1;
      return len > 0? new Array(len).join('0')+nr : nr;
    };

    _module.Datetime_calculate = function(datetime) {
      if(datetime.systemTime == undefined){
        var timestr = datetime.year  + "-" +
        datetime.mon + "-" +
        datetime.mday + " " +
        datetime.hour + ":" +
        datetime.min + ":" +
        datetime.sec;
        var msg = getTimestamp(timestr);
        datetime.systemTime = parseInt(msg/1000);
      }

      var currentTime = new Date((datetime.systemTime) * 1000);
      var months = ['01','02','03','04','05','06','07','08','09','10','11','12'];
      var year = currentTime.getFullYear();
      var month = months[currentTime.getMonth()];
      var date = zeroPad(currentTime.getDate(),10);
      var hour = zeroPad(currentTime.getHours(),10);
      var min = zeroPad(currentTime.getMinutes(),10);
      var sec = zeroPad(currentTime.getSeconds(),10);

      // Date/Time format - Display option
      var osdTime;
      if(datetime.dateFormat == 0){
        osdTime = year + " / " + month + " / " + date + "   ";
      } else if(datetime.dateFormat == 1){
        osdTime = month + " / " + date + " / " + year + "   ";
      } else if(datetime.dateFormat == 2){
        osdTime = date + " / " + month + " / " +  year + "   ";
      }
      if(datetime.timeFormat == 0){
        osdTime += hour + ":" + min + ":" + sec;
      } else if(datetime.timeFormat == 1){
        if(hour>12){
          var hour = hour - 12;
          hour = zeroPad(hour,10);
          osdTime += hour + ":" + min + ":" + sec + " PM";
        } else {
          osdTime += hour + ":" + min + ":" + sec + " AM";
        }
      }

      datetime.osdTime = osdTime;
      datetime.systemTime++;

      return datetime;
    };


    _module.logMsg = function(log){
      log.msg = languageModule.logMsg(
                                log.type,
                                log.param1,
                                log.param2,
                                log.log_id,
                                log.text
                              );
      return log.msg;
    }


    return _module;
  }]);


// ToolbarNotificationModule value define
angular.module('webra.widget.notification.value', [])
  .value('new_api_url', '/cgi-bin/webra.fcgi?')
  .value('old_api_url', '/cgi-bin/webra_fcgi.fcgi?')
  .value('old_cam_api_url', '/cgi-bin/action.fcgi?');

var NotificationModule = angular.module('webra.widget.notification.directive', []);

NotificationModule.controller('NotificationModuleController',
                            [
                              '$scope',
                              'notificationWidget',
                              '$rootScope',
                              'doubleLoginModule',
                              'infoModule',
                              function($scope, notificationWidget, $rootScope, doubleLoginModule, infoModule){

  $scope.$on('Tamper_notification', function(event, data) {
  });

  $scope.$on('Network_Notification', function(event, data) {
    if($scope.network_status == undefined){
      $scope.network_status = data;
    } else {
      $scope.network_status.ipaddr = data.ipaddr;
      $scope.network_status.gateway = data.gateway;
      $scope.network_status.subnet = data.subnet;
      $scope.network_status.dns1 = data.dns1;
      $scope.network_status.dns2 = data.dns2;
    }
  });

  $scope.$on('external_ip_Notification', function(event, data) {
    if($scope.network_status != undefined){
      $scope.network_status.external_ip = data;
    }

  });

  $scope.$on('ddns_status_Notification', function(event, data) {
    if($scope.network_status != undefined){
      $scope.network_status.ddns_status = data;
    }
  });

  $scope.$on('Storage_Notification', function(event, data) {
    $scope.storage_status = data;
  });

  $scope.$on('Datetime_notification', function(event, data) {
    // $scope.datetime_display = data;
  });


  $scope.$on('device:sys_fan:fail', function(event, data) {
    // data.param0 -> fan fail event
    // data.param1 -> cpu
    // data.param2 -> system
    // data.param3 -> 항상 0으로 온다.
    $scope.system_status = {};
    $scope.system_status.fan = data.sys_fan0;
    // $scope.system_status.temp_cpu = data.param1;
    // $scope.system_status.temp_system = data.param2;
  });

  $scope.$on('System_Event_Notification', function(event, data) {
    $scope.system_event_status = data;
  });

  var leadingZeros = function(n, digits) {
    var zero = '';
    n = n + "";

    if (n.length < digits) {
      for (var i = 0; i < digits - n.length; i++)
        zero += '0';
    }
    return zero + n;
  }

  var GetDateString = function(year,mon,mday,hour,min,sec) {
    mon = leadingZeros(mon+1,2);
    mday = leadingZeros(mday,2);
    hour = leadingZeros(hour,2);
    min = leadingZeros(min,2);
    sec = leadingZeros(sec,2);

    var ret = year + "." + mon + "." + mday + " " + hour + ":" + min + ":" + sec;

    return ret;
  };

  $scope.$on('live_log_Notification', function(event, data) {
    // data = sortLiveLog(data);
    var tmp_data = new Array();
    var j = 0;
    // API 에서 받은 데이터를 Array로 만듬.
    // array로 만들때 데이터 출력시 정렬을 위해 뒤에부터 집어넣음.
    for(var i=data.result_count-1 ; i >= 0 ; i -- ) {
      if(data["log" + i] != undefined){
        tmp_data.push(data["log" + i]);
      }
    }

    // Array의 부가적인 가공데이터 집어넣기 위해 만들었음.
    // j는 페이지 번호,
    // logMsg는 다국어 처리를 위해 만들어둠.
    // GetDateString은 시간 스트링을 두자리수로 표현하기 위해 만들어둠.
    for(var data in tmp_data) {
      if(data%8 == 0 && data != 0){
        j++;
      }
      if(tmp_data[data] != undefined){
        tmp_data[data].logPage = j;
        tmp_data[data].msg = notificationWidget.logMsg(tmp_data[data]);

        tmp_data[data].time = GetDateString(
                                    tmp_data[data].year,
                                    tmp_data[data].mon,
                                    tmp_data[data].mday,
                                    tmp_data[data].hour,
                                    tmp_data[data].min,
                                    tmp_data[data].sec
                                  );
      }
    }

    $scope.live_log = tmp_data;

    $scope.max_logPage = j;
  });

  $scope.movePage_down_log = function(page) {
    if(page == undefined){
      if($scope.nowPage > 0){
        $scope.nowPage--;
      } else {
        $scope.nowPage = 0;
      }
    }

  };

  $scope.movePage_up_log = function(page) {
    if(page == undefined){
      if($scope.nowPage < $scope.max_logPage){
        $scope.nowPage++;
      } else {
        $scope.nowPage = $scope.max_logPage;
      }
    }
  };

  $scope.$on('SessionList', function(event, data) {
    $scope.session_list = new Array();
    for( var i = 0 ; i < data.session_list.session_cnt ; i++ ) {
      $scope.session_list.push(data.session_list['user'+i]);
    }
    // $scope.session_list = data;
  });

  $scope.SessionDisconnect = function(seq) {
    notificationWidget.SessionDisconnect(seq);

  };

  $scope.setPlaybackTime = function(starttime, endtime, ch) {
    (infoModule.getDoubleLogin() == true || infoModule.getLoginSearchArch() == true) ? doubleLoginModule.startCheck(starttime, endtime, ch)
    : $rootScope.$broadcast('player:playback:play', starttime, endtime, ch);
  };

  $scope.$on('$destroy', function(){
    $rootScope.$broadcast('destroy:notification');
  })

}]);

  var session_list_template = function() {
    var tmp = "";
    tmp += "<div class='session-list-control-label'>{{'CONNECTED CLIENTS' | translate}}</div>";
    tmp += "<table class='session-list'>";
    tmp += "<tr ng-repeat='session in session_list'>";
    tmp += "<td class='session-list-icon' ng-show='session.type == 0'><div class='tab_system_live'></div></td>";
    tmp += "<td class='session-list-icon' ng-show='session.type == 1'><div class='tab_system_playback'></div></td>";
    tmp += "<td class='session-list-text' title='{{session.addr}}'>";
    tmp += "{{session.userid}} {{session.addr}}";
    tmp += "</td>";
    tmp += "<td>";
    tmp += "<button ng-click='SessionDisconnect(session.id)' class='tab_disconnect_bt tab_disconnect_btn'><div class='tab_disconnect_bt tab_disconnect_btn'></div></button>";
    tmp += "</td>";
    tmp += "</tr>";
    tmp += "</table>";

    return tmp;
  };

  var network_status_template = function() {
    var tmp = "";
    tmp += "<div class='net-status-label'>{{'NETWORK STATUS' | translate}}</div>";
    tmp += "<div class='net-status-control-label'>{{'IP' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.ipaddr}}</div>";

    tmp += "<div class='net-status-control-label'>{{'GATEWAY' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.gateway}}</div>";

    tmp += "<div class='net-status-control-label'>{{'SUBNET' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.subnet}}</div>";

    tmp += "<div class='net-status-control-label'>{{'DNS 1' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.dns1}}</div>";

    tmp += "<div class='net-status-control-label'>{{'DNS 2' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.dns2}}</div>";

    tmp += "<div class='net-status-control-label'>{{'WEB SERVICE PORT' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.webport}}</div>";

    tmp += "<div class='net-status-control-label'>{{'RTSP SERVICE PORT' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.rtspport}}</div>";


    tmp += "<div class='net-status-control-label'>{{'DDNS STATUS' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.ddns_status | translate}}</div>";

    tmp += "<div class='net-status-control-label'>{{'EXTERNAL IP' | translate}}</div>";
    tmp += "<div class='net-status-control'>{{network_status.external_ip}}</div>";


    return tmp;
  };

  var storage_status_template = function() {
    var tmp = "";
    tmp += "<div class='storage-status-label'>{{'STORAGE' | translate}}</div>";
    // tmp += "<div>Storage count : {{storage_status.count}}</div>";
    tmp += "<div class='storage-status-control-label'>{{'TOTAL' | translate}} : <span class='storage-status-control'>{{storage_status.total}}</span></div>";
    tmp += "<div class='storage-status-control-label'>{{'IN USE' | translate}} : <span class='storage-status-control'>{{storage_status.used}}</span></div>";
    tmp += "<div class='storage-status-control-label'>{{'NOT IN USE' | translate}} : <span class='storage-status-control'>{{storage_status.available}}</span></div>";

    return tmp;
  };

  var datetime_display_template = function() {
    var tmp = "";
    tmp += "<div><h4>Datetime Status</h4></div>";
    tmp += "<div>{{datetime_display.osdTime}}</div>";
    tmp += "<div>시간 출력, <b>사용자 설정한 format 설정.</b></div>";

    return tmp;
  };

  var system_status_template = function() {
    var tmp = "";
    tmp += "<div class='system-status-label'>{{'SYSTEM INFORMATION' | translate}}</div>";
    // tmp += "<div class='system-status-group'>";



    // tmp += "<div class='tab_system_heater system-status-control-icon'></div>";
    // tmp += "<div class='system-status-control-label'>TEMP(CPU) : {{system_status.temp_cpu}} ºC</div>";

    // tmp += "<div class='tab_system_heater system-status-control-icon'></div>";
    // tmp += "<div class='system-status-control-label'>TEMP(SYSTEM) : {{system_status.temp_system}} ºC</div>";

    tmp += "<div class='tab_system_fan system-status-control-icon'></div>";
    tmp += "<div class='system-status-control-label'>FAN(SYSTEM) : {{system_status.fan ? 'Fail':'OK'}}</div>";

    // tmp += "</div>";

    return tmp;
  };

  var system_event_status_template = function() {
    var tmp = "";
    tmp += "<div><h4>System Event Status</h4></div>";
    tmp += "<div ng-repeat='event in system_event_status'>";
    tmp += "{{event.msg}}";
    tmp += "</div>";

    return tmp;
  };



  var live_log_template = function() {
    var tmp = "";
    tmp += "<div class='live-log-label'>{{'LIVE LOG' | translate}}</div>";

    tmp += "<div ng-repeat='log in live_log' ng-show='log.logPage == nowPage' >";
      tmp += "<div class='live-log-control-box' ng-click='setPlaybackTime(log.timestamp, 0, -1)'>";
        tmp += "<div>";
          tmp += "<span class='live-log-control-label'>{{ 'TIME' | translate}}</span>";
          tmp += "<span class='live-log-control'>{{log.time}}</span>";
          tmp += "<div class='live-log-control-label'>{{ 'CONTENTS' | translate}}</div>";
          tmp += "<div class='live-log-control'>{{log.msg}}</div>";
        tmp += "</div>";
      tmp += "</div>";
    tmp += "</div>";

    tmp += "<div class='live-log-btn-area'>";
    tmp += "<button class='btn btn-default button2' ng-click='movePage_down_log()'> ◀ </button>";
    tmp += "<button class='btn btn-default button2 live-log-right-btn' ng-click='movePage_up_log()'> ▶ </button>";
    tmp += "</div>";

    // type 은 log_evt_type_e
    // param1 은 log_evt_param1_type (0은 NA / 1은 WHO / 2는 channel)
    // param2 는 type을 보고 UI를 그려야함.
    return tmp;
  };

  var NotificationTemplate_maker = function(type) {
    var tmp = "";

    // session은 사용자 세션정보가 들어감.
    if(type == "session") {
      // API 호출후 callback 처리 해야할 듯 보임.
      // 주기적으로 갱신해야할듯 보임.
      tmp += session_list_template();
    }

    if(type == "network") {
      tmp += network_status_template();
    }


    if(type == "storage") {
      tmp += storage_status_template();
    }

    if(type == "datetime") {
      tmp += datetime_display_template();
    }

    if(type == "system") {
      tmp += system_status_template();
    }

    if(type == "system_event") {
      tmp += system_event_status_template();
    }

    if(type == "live_log") {
      tmp += live_log_template();
    }

    return tmp;
  }

  NotificationModule.directive('toolbarNoti', function($compile, notificationWidget){
    return {

      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      controller : 'NotificationModuleController',
      transclude : true,

      link: function($scope, iElm, iAttrs, controller) {

        // $scope = setFunction($scope);
        iElm.html(NotificationTemplate_maker(iAttrs.notitype));

        $compile(iElm.contents())($scope);

        // if(iAttrs.notitype == "cam") {
        //   notificationWidget.cam_init();
        // }
        if(iAttrs.notitype == "session") {
          notificationWidget.session_init();
        }
        if(iAttrs.notitype == "network") {
          notificationWidget.network_init();
        }
        if(iAttrs.notitype == "storage") {
          notificationWidget.storage_init();
        }
        if(iAttrs.notitype == "datetime") {
          notificationWidget.datetime_init();
        }
        if(iAttrs.notitype == "system") {
          notificationWidget.system_init();
        }
        if(iAttrs.notitype == "system_event") {
          notificationWidget.system_event_init();
        }
        if(iAttrs.notitype == "live_log") {
          $scope.nowPage = 0;
          notificationWidget.live_log_init();
        }

      }
    };
  });

  angular.module('webra.widget.notification.filter', []);

  angular.module('webra.widget.notification',
                  ['webra.widget.notification.value',
                  'webra.widget.notification.service',
                  'webra.widget.notification.directive',
                  'webra.widget.notification.filter'])
  .run(function (notificationWidget) {
    notificationWidget.init();

  });
