'use strict';
// TODO.
// 나중에 위젯과 서비스를 분리 해야함.
angular.module('webra.widget.toolbar.service', [
    'webra.widget.toolbar.value',
    'webra.module.info',
    'webra.widget.player.value'
  ])
  .factory('toolbarWidget', ['$rootScope',
                          'Device_define',
                          'new_api_url',
                          'old_api_url',
                          'old_cam_api_url',
                          'infoModule',
                          'STREAM_TYPE',
                          'PLAYER_TYPE',
    function ($rootScope, Device_define, new_api_url, old_api_url, old_cam_api_url, infoModule, STREAM_TYPE, PLAYER_TYPE) {
    var _module = {};
    var _fullscreen_mode = false;
    var _select_channel = 0;
    var _freeze_active = false;
    var _audio_active = false;
    var _mic_active = false;
    var _panicrecord_active = false;
    var _max_channel = infoModule.getMaxChannel();
    //channel 정보를 가지고 있기 위해 가지고 있음.
    _module.channel_info = new Array();

    _module.get_channel_info = function(ch) {
      // CMS, NVR, DVR, Camera의 각 채널에 대한 정보를 수집.
      // 채널은 Device가 될 수 있다.
      // $http api 이용하여 push_channel_info 로 전달.
      //// console.log("get_channel_info : ch-> " + ch);
      var tmp = angular.copy(Device_define);
      this.push_channel_info(ch, tmp);
    };

    _module.push_channel_info = function(ch, info) {
      // get_channel_info에서 수신한 정보를 전달받아 Array 에 저장 관리.
      // 테스트를 위해 예외 처리
      this.channel_info.push(info);

      //test code

      if(ch%2){
        this.channel_info[ch].support_zoom = true;
        this.channel_info[ch].support_focus = true;
        this.channel_info[ch].support_iris = true;
        this.channel_info[ch].support_pan_tilt = true;
        this.channel_info[ch].support_audio = true;
        this.channel_info[ch].support_mic = true;
      }
    };

    // Channel 정보 호출.
    _module.get_channel = function(ch) {
      return this.channel_info[ch];
    };
    _module.set_channel_info = function(ch,key,val) {
      this.channel_info[ch][key] = val;
      return this.channel_info[ch][key];
    };

    //로그인한 사용자가 몇개 채널을 가지고 있는지
    // CMS 같은 경우에는 User data가 있어야 처리가 가능하기에 만들어둠.
    _module.get_user_data = function() {
      for(var i = 0 ; i < 32 ; i ++ ) {
        this.get_channel_info(i);
      }
    };

    _module.changeStreamType = function() {
      // 스트림 타입 변경. 1st, 2nd, 3rd stream 까지 고려는 해둠
      // 일단 세컨까지만 고려.
      var player = cookieModule.getCookie('player');

      switch( cookieModule.getCookie('player') ){
        case PLAYER_TYPE.EMBEDDED : 
        case PLAYER_TYPE.ACTIVEX :
          this.streamType ++;
          if(this.streamType == STREAM_TYPE.NR ){
            this.streamType = STREAM_TYPE.AUTO;
          }
          break;
          
      }
      return this.streamType;
    };

    _module.changeStreamTypeValue = function(value) {
      // 스트림 타입 변경. 1st, 2nd, 3rd stream 까지 고려는 해둠
      // 일단 세컨까지만 고려.
      
      switch( cookieModule.getCookie('player') ){
        case PLAYER_TYPE.EMBEDDED : 
        case PLAYER_TYPE.ACTIVEX :
          this.streamType = parseInt(value);
          break;
          
      }


      return this.streamType;
    };

    // Init Stream type
    _module.initStreamType = function() {
      // Stream Type 0 : Auto, 1 : Main, 2 : Second ?? 미정.
      _module.streamType = STREAM_TYPE.AUTO;
    };

    $rootScope.$on('device:info:maxchannel', function(event, data) {
      _module._max_channel = infoModule.getMaxChannel();
    });

    // Init Module manager
    _module.init = function() {
      //console.log('%c init Toolbar ', 'font-size: 200%; background: #222; color: #bada55');
      //// console.log("init toolbar module");
      //// console.log("new api url : " + new_api_url);

      this.get_user_data();
      this.initStreamType();
      this._select_channel = 0;
      // this._max_channel = 8;
      //console.log(_module._max_channel);
    };

    $rootScope.$on('$locationChangeSuccess', function(event) {
      _module._select_channel = 0;
    });

    return _module;
  }]);

// webra.widget.toolbar value define
angular.module('webra.widget.toolbar.value', [])
  .value('Device_info', [])
  .value('Device_define', {
    "support_zoom"             :                false,
    "support_focus"            :                false,
    "support_iris"             :                false,
    "support_pan_tilt"         :                false,
    "support_sdcard"           :                false,
    "support_hdd"              :                false,
    "support_audio"            :                false,
    "support_mic"              :                false,
    "support_alarm"            :                false,
    "support_relay"            :                false,
    "support_motion"           :                false,
    "support_tamper_detection" :                false,
    "snapshot"                  :               false,
    "print"                     :               false,
    "save_avi"                  :               false,
    "panic"                     :               false,
    "audio"                     :               false,
    "mic"                       :               false,
    "zoom"                      :               false,
    "osd"                       :               false,
    "freeze"                    :               false,
    "fullscreen"                :               false,
    "multiwindow"               :               false,
    "pause"                     :               false,
    "play"                      :               false,
    "backward"                  :               false,
    "forward"                   :               false,
    "fastBackward"              :               false,
    "fastForward"               :               false,
    "seq_view"                  :               false,
    "shift_view"                :               false
}).value('new_api_url', '/cgi-bin/webra.fcgi?')
  .value('old_api_url', '/cgi-bin/webra_fcgi.fcgi?')
  .value('old_cam_api_url', '/cgi-bin/action.fcgi?')

var template_maker = function(type, max_channel) {
  var tmp_template = "";
    switch(type){
      case "counter": 
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='counter_icon_event()' ng-show='show_counter_icon' ng-init='check_player()'><div ng-class='statistics_l'></div></button>";
        break;
      case "snapshot" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='snapshot_icon_event(selectChannel)' ng-show='show_snapshot_player_icon' ng-init='check_player()'><div ng-class='snap_l'></div></button>";
        break;
      case "print" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='print_icon_event(selectChannel)' ng-show='show_print_player_icon' ng-init='check_player()'><div ng-class='print_l'></div></button>";
        break;
      case "save_avi" :
        tmp_template += "<button type='button' ng-class='bg_tool_btn_l_export' ng-click='save_avi_icon_event(selectChannel)' ng-show='show_save_avi_player_icon' ng-init='check_player()'><div ng-class='export_l'></div></button>";
        break;
      case "panic" :
        tmp_template += "<button type='button' ng-class='bg_tool_btn_l_panic' ng-click='panic_icon_event(selectChannel)'><div ng-class='panic_l'></div></button>";
        break;
      case "audio" :
        // TODO
        // Disable 처리에 대한 방법을 생각해보자.
        // ng-disabled='init_audio_disabled(selectChannel)'
        // 일단 위 코드는 삭제
        tmp_template += "<button type='button'  ng-class='bg_tool_btn_l_audio' ng-click='audio_icon_event(selectChannel)' ng-show='show_audio_icon && show_audio_player_icon' ng-init='check_player()'><div ng-class='speaker_l'></div></button>";
        break;
      case "mic" :
        tmp_template += "<button type='button'  ng-class='bg_tool_btn_l_speaker' ng-click='mic_icon_event(selectChannel)' ng-show='show_mic_icon && show_mic_player_icon' ng-init='check_player()'><div ng-class='audio_l'></div></button>";
        break;
      case "zoom" :
        tmp_template += "<button type='button'  class='bg_tool_btn_l' ng-click='zoom_icon_event(selectChannel)' ng-show='show_zoom_player_icon' ng-init='check_player()'><div ng-class='zoom_l'></div></button>";
        break;
      case "osd" :
        tmp_template += "<button type='button'  class='bg_tool_btn_l'  ng-click='osd_icon_event(selectChannel)' ng-show='show_osd_player_icon' ng-init='check_player()'><div ng-class='view_osd_l'></div></button>";
        break;
      case "freeze" :
        tmp_template += "<button type='button'  ng-class='bg_tool_btn_l_freeze'  ng-click='freeze_icon_event(selectChannel)' ng-show='show_freeze_player_icon' ng-init='check_player()'><div ng-class='freeze_l'></div></button>";
        break;
      case "fullscreen" :
        tmp_template += "<button type='button'  ng-class='bg_tool_btn_l_fullscreen'  ng-click='fullscreen_icon_event(selectChannel)'><div ng-class='view_full_l'></div></button>";
        break;
      case "multiwindow" :
        tmp_template += "<button type='button'  class='bg_tool_btn_l' id='multiwindow' ng-init='multiwindow_icon_event(selectChannel)' ><div ng-class='view_multiwindow_l'></div></button>";
        break;
      case "pause" :
        tmp_template += "<button type='button' class='btn' ng-click='pause_icon_event(selectChannel)'>pause -- [{{selectChannel}}]</button>";
        break;
      case "play" :
        tmp_template += "<button type='button' class='btn' ng-click='play_icon_event(selectChannel)'>play -- [{{selectChannel}}]</button>";
        break;
      case "backward" :
        tmp_template += "<button type='button' class='btn' ng-click='backward_icon_event(selectChannel)'>backward -- [{{selectChannel}}]</button>";
        break;
      case "forward" :
        tmp_template += "<button type='button' class='btn' ng-click='forward_icon_event(selectChannel)'>forward -- [{{selectChannel}}]</button>";
        break;
      case "fastBackward" :
        tmp_template += "<button type='button' class='btn' ng-click='fastBackward_icon_event(selectChannel)'>fastBackward -- [{{selectChannel}}]</button>";
        break;
      case "fastForward" :
        tmp_template += "<button type='button' class='btn' ng-click='fastForward_icon_event(selectChannel)'>fastForward -- [{{selectChannel}}]</button>";
        break;
      case "seq_view" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='seq_view_icon_event(selectChannel)' ng-show='show_seq_player_icon' ng-init='check_player()'><div ng-class='view_seq_l'></div></button>";
        break;
      case "shift_view" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='shift_view_icon_event(selectChannel)' ng-show='show_shift_player_icon' ng-init='check_player()'><div ng-class='view_shift_l'></div></button>";
        break;

      case "view_1ch" :

        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='change_view_event_1ch(selectChannel)' ng-show='show_multiview_player_icon' ng-init='check_player()'><div ng-class='view_01'></div></button>";
        break;
      case "view_4ch" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='change_view_event_4ch(selectChannel)' ng-show='show_multiview_player_icon' ng-init='check_player()'><div ng-class='view_04'></div></button>";

        break;
      case "view_8ch" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='change_view_event_8ch(selectChannel)' ng-show='show_multiview_player_icon && max_channel > 4 && !hide_multiview_player_1main_7sub_8ch_icon' ng-init='getMaxChannel();check_player();'><div ng-class='view_08'></div></button>";

        break;
      case "view_9ch" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='change_view_event_9ch(selectChannel)' ng-show='show_multiview_player_icon && max_channel > 4' ng-init='getMaxChannel();check_player();'><div ng-class='view_09'></div></button>";

        break;
      case "view_16ch" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='change_view_event_16ch(selectChannel)' ng-show='show_multiview_player_icon && max_channel > 8' ng-init='getMaxChannel();check_player();'><div ng-class='view_16'></div></button>";

        break;
      case "view_32ch" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='change_view_event_32ch(selectChannel)' ng-show='show_multiview_player_icon && max_channel > 8' ng-init='getMaxChannel();check_player();'><div ng-class='view_32'></div></button>";
        break;

      //PLAYBACK
      case "playback_play" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='playback_play(selectChannel)' ng-show='playback_control_icon' ng-init='check_player()'><div ng-class='playback_play_icon'></div></button>";
        break;
      case "playback_forward" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='playback_forward(selectChannel)' ng-show='playback_control_icon' ng-init='check_player()'><div ng-class='playback_forward_icon'></div></button>";
        break;
      case "playback_fastforward" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='playback_fastforward(selectChannel)' ng-show='playback_control_icon' ng-init='check_player()'><div ng-class='playback_fastforward_icon'></div></button>";
        break;
      case "playback_backward" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='playback_backward(selectChannel)' ng-show='playback_control_icon' ng-init='check_player()'><div ng-class='playback_backward_icon'></div></button>";
        break;
      case "playback_fastbackward" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='playback_fastbackward(selectChannel)' ng-show='playback_control_icon' ng-init='check_player()'><div ng-class='playback_fastbackward_icon'></div></button>";
        break;
      case "playback_stop" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='playback_stop(selectChannel)' ng-show='playback_control_icon' ng-init='check_player()'><div ng-class='playback_stop_icon'></div></button>";
        break;
      case "playback_pause" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='playback_pause(selectChannel)' ng-show='playback_control_icon' ng-init='check_player()'><div ng-class='playback_pause_icon'></div></button>";
        break;
      case "playback_exit" :
        tmp_template += "<button type='button' class='bg_tool_btn_l' ng-click='playback_exit(selectChannel)'><div ng-class='playback_exit_icon'></div></button>";
        break;
      default :
        tmp_template = "";
        break;
    }

  // 채널에 따른 이벤트가 아닌 case는 아래에서 관리.
  if(type == "selectChannel"){
    tmp_template += "";
    tmp_template += "<select ng-model='selectChannel' ng-change='changeChannel()' ng-init='getMaxChannel()' class='ch-dropdown-box' integer>";
    // tmp_template += "<option value='0'>{{titlename.name0 ? titlename.name0 : '1' }}</option>";
    // tmp_template += "<option value='1'>{{titlename.name1 ? titlename.name1 : '2' }}</option>";
    // tmp_template += "<option value='2'>{{titlename.name2 ? titlename.name2 : '3' }}</option>";
    // tmp_template += "<option value='3'>{{titlename.name3 ? titlename.name3 : '4' }}</option>";
    // tmp_template += "<option value='4' ng-if='max_channel > 4'>{{titlename.name4 ? titlename.name4 : '5' }}</option>";
    // tmp_template += "<option value='5' ng-if='max_channel > 4'>{{titlename.name5 ? titlename.name5 : '6' }}</option>";
    // tmp_template += "<option value='6' ng-if='max_channel > 4'>{{titlename.name6 ? titlename.name6 : '7' }}</option>";
    // tmp_template += "<option value='7' ng-if='max_channel > 4'>{{titlename.name7 ? titlename.name7 : '8' }}</option>";
    // tmp_template += "<option value='8' ng-if='max_channel > 8'>{{titlename.name8 ? titlename.name8 : '9' }}</option>";
    // tmp_template += "<option value='9' ng-if='max_channel > 8'>{{titlename.name9 ? titlename.name9 : '10' }}</option>";
    // tmp_template += "<option value='10' ng-if='max_channel > 8'>{{titlename.name10 ? titlename.name10 : '11' }}</option>";
    // tmp_template += "<option value='11' ng-if='max_channel > 8'>{{titlename.name11 ? titlename.name11 : '12' }}</option>";
    // tmp_template += "<option value='12' ng-if='max_channel > 8'>{{titlename.name12 ? titlename.name12 : '13' }}</option>";
    // tmp_template += "<option value='13' ng-if='max_channel > 8'>{{titlename.name13 ? titlename.name13 : '14' }}</option>";
    // tmp_template += "<option value='14' ng-if='max_channel > 8'>{{titlename.name14 ? titlename.name14 : '15' }}</option>";
    // tmp_template += "<option value='15' ng-if='max_channel > 8'>{{titlename.name15 ? titlename.name15 : '16' }}</option>";

    tmp_template += "<option value='0'>CAM 1</option>";
    tmp_template += "<option value='1'>CAM 2</option>";
    tmp_template += "<option value='2'>CAM 3</option>";
    tmp_template += "<option value='3'>CAM 4</option>";
    tmp_template += "<option value='4' ng-if='max_channel > 4'>CAM 5</option>";
    tmp_template += "<option value='5' ng-if='max_channel > 4'>CAM 6</option>";
    tmp_template += "<option value='6' ng-if='max_channel > 4'>CAM 7</option>";
    tmp_template += "<option value='7' ng-if='max_channel > 4'>CAM 8</option>";
    tmp_template += "<option value='8' ng-if='max_channel > 8'>CAM 9</option>";
    tmp_template += "<option value='9' ng-if='max_channel > 8'>CAM 10</option>";
    tmp_template += "<option value='10' ng-if='max_channel > 8'>CAM 11</option>";
    tmp_template += "<option value='11' ng-if='max_channel > 8'>CAM 12</option>";
    tmp_template += "<option value='12' ng-if='max_channel > 8'>CAM 13</option>";
    tmp_template += "<option value='13' ng-if='max_channel > 8'>CAM 14</option>";
    tmp_template += "<option value='14' ng-if='max_channel > 8'>CAM 15</option>";
    tmp_template += "<option value='15' ng-if='max_channel > 8'>CAM 16</option>";
    tmp_template += "<option value='16' ng-if='max_channel > 16'>CAM 17</option>";
    tmp_template += "<option value='17' ng-if='max_channel > 16'>CAM 18</option>";
    tmp_template += "<option value='18' ng-if='max_channel > 16'>CAM 19</option>";
    tmp_template += "<option value='19' ng-if='max_channel > 16'>CAM 20</option>";
    tmp_template += "<option value='20' ng-if='max_channel > 16'>CAM 21</option>";
    tmp_template += "<option value='21' ng-if='max_channel > 16'>CAM 22</option>";
    tmp_template += "<option value='22' ng-if='max_channel > 16'>CAM 23</option>";
    tmp_template += "<option value='23' ng-if='max_channel > 16'>CAM 24</option>";
    tmp_template += "<option value='24' ng-if='max_channel > 16'>CAM 25</option>";
    tmp_template += "<option value='25' ng-if='max_channel > 16'>CAM 26</option>";
    tmp_template += "<option value='26' ng-if='max_channel > 16'>CAM 27</option>";
    tmp_template += "<option value='27' ng-if='max_channel > 16'>CAM 28</option>";
    tmp_template += "<option value='28' ng-if='max_channel > 16'>CAM 29</option>";
    tmp_template += "<option value='29' ng-if='max_channel > 16'>CAM 30</option>";
    tmp_template += "<option value='30' ng-if='max_channel > 16'>CAM 31</option>";
    tmp_template += "<option value='31' ng-if='max_channel > 16'>CAM 32</option>";
    tmp_template += "</select>";
  }

  if(type == "selectStream"){
    tmp_template += "<button type='button' class='stream_button' ng-click='selectStream_event()' ng-init='getStreamType()'>{{StreamText | translate}}</button>";
  }

  return tmp_template;

};

var module = angular.module('webra.widget.toolbar.directive', [
  'webra.module.http',
  'webra.module.info'
  ]);

module.controller('moduleController',
                  [
                  '$scope',
                  '$modal',
                  'toolbarWidget',
                  '$rootScope',
                  'httpModule',
                  '$location',
                  'infoModule',
                  'loginModule',
                  'PLAYER_TYPE',
                  'STREAM_TYPE',
                  function($scope, $modal, toolbarWidget, $rootScope, httpModule, $location, infoModule, loginModule, PLAYER_TYPE, STREAM_TYPE){

  // audio 활성화 비활성화 코드.
  $scope.$on('user:permission:audio', function(event, data) {
    if(data){
      $scope.show_audio_icon = false;
    } else {
      $scope.show_audio_icon = true;
    }
  });
  $scope.$on('user:permission:mic', function(event, data) {
    if(data){
      $scope.show_mic_icon = false;
    } else {
      $scope.show_mic_icon = true;
    }
  });

  $scope.init_audio_disabled = function(ch) {
    var tmp = toolbarWidget.get_channel(ch);
    return tmp.support_audio;
  };

  $scope.counter_icon_event = function(){
    var modalInstance = $modal.open({
      templateUrl: 'views/modal/counter/simpleCounter.html',
      controller: 'simpleCounter',
      size: 'lg'
    });
    modalInstance.result.then(function(){
      
    }, function(){

    })["finally"](function(){
      loginModule.showPlayer()
    });
  }

  // Snapshot 아이콘 이벤트
  $scope.snapshot_icon_event = function(ch) {
    //console.log("run snapshot - " + ch);
    var status = toolbarWidget.get_channel(ch);
    var channel = parseInt(toolbarWidget._select_channel);

    $rootScope.$broadcast('player:snapshot', channel);
  };

  // Print 아이콘 이벤트
  $scope.print_icon_event = function(ch) {
    //console.log("run print - " + ch);
    var status = toolbarWidget.get_channel(ch);
    var channel = parseInt(toolbarWidget._select_channel);

    $rootScope.$broadcast('player:print', channel);
  };

  $scope.update_icon_img = function(update_flag) {
    var channel = parseInt(toolbarWidget._select_channel);
    var status = toolbarWidget.get_channel(channel);
    var cameraStatus = infoModule.getCameraStatus();

    // save avi icon
    if(cameraStatus[channel] == 0 && update_flag != -1) {
      toolbarWidget.set_channel_info(channel,"save_avi",!status["save_avi"]);
    }

    var new_status = toolbarWidget.get_channel(channel);
    if(new_status["save_avi"]) {
      $scope.export_l = "tool_btn_export_l_p_active";
      $scope.bg_tool_btn_l_export = "bg_tool_btn_l_active";
    } else {
      $scope.export_l = "tool_btn_export_l";
      $scope.bg_tool_btn_l_export = "bg_tool_btn_l";
    }

    if(new_status["audio"]) {
      $scope.bg_tool_btn_l_audio = "bg_tool_btn_l_active";
    } else {
      $scope.bg_tool_btn_l_audio = "bg_tool_btn_l";
    }

    if(new_status["mic"]) {
      $scope.bg_tool_btn_l_speaker = "bg_tool_btn_l_active";
    } else {
      $scope.bg_tool_btn_l_speaker = "bg_tool_btn_l";
    }

  };

  $scope.save_avi_icon_event = function(ch) {
    //console.log("run save_avi - " + ch);
    var channel = parseInt(toolbarWidget._select_channel);

    $scope.update_icon_img(channel, 'save_avi');

    $rootScope.$broadcast('player:save_avi', channel);
  };

  $scope.panic_icon_event = function(ch) {
    //console.log("run panic - " + ch);
    var status = toolbarWidget.get_channel(ch);
    var channel = parseInt(toolbarWidget._select_channel);

    var api = "record/panic";
    var data = {};

    toolbarWidget._panicrecord_active = !toolbarWidget._panicrecord_active;

    if(toolbarWidget._panicrecord_active) {
      /*$scope.panic_l = "tool_btn_panic_l_active";*/
      $scope.bg_tool_btn_l_panic = "bg_tool_btn_l_active";
    } else {
      /*$scope.panic_l = "tool_btn_panic_l";*/
      $scope.bg_tool_btn_l_panic = "bg_tool_btn_l";
    }

    httpModule.put(api, data)
      .then(panicEventSuccess, panicEventError);
  };
  var panicEventSuccess = function(data) {
    var status = data.data.data.panic.result;
    // console.log(status);
    $rootScope.$broadcast('player:panic', status);
  };

  var panicEventError = function(data) {
    // console.log(data);
  };

  $scope.$on('device:audio:support', function(){
    var player = cookieModule.getCookie('player');

    var permission = loginModule.getPermission();


    switch( player ) {
      case PLAYER_TYPE.NONE :
      case PLAYER_TYPE.JPEG :
        break
      case PLAYER_TYPE.ACTIVEX :
      if(permission["AUDIO"] == 0){
        $scope.show_audio_player_icon = infoModule.getSupportAudio();
      } else {
        $scope.show_audio_player_icon = false;
      }

      if(infoModule.isSupportSpeakerOnly()) {
        $scope.show_mic_player_icon = false;
      } else if(permission["MIC"] == 0){
        $scope.show_mic_player_icon = infoModule.getSupportAudio();
      } else {
        $scope.show_mic_player_icon = false;
      }
      break
      case PLAYER_TYPE.EMBEDDED :
        if(permission["AUDIO"] == 0){
          $scope.show_audio_player_icon = infoModule.getSupportAudio();
        } else {
          $scope.show_audio_player_icon = false;
        }
        break
    }
  });

  $scope.check_player = function() {
    var player = cookieModule.getCookie('player');
    $scope.show_counter_icon = false;

    if( player != PLAYER_TYPE.ACTIVEX ) {
      $scope.show_multiview_player_icon = false;
      $scope.show_seq_player_icon = false;
      $scope.show_shift_player_icon = false;
      $scope.show_osd_player_icon = false;
      $scope.show_mic_player_icon = false;
      $scope.show_freeze_player_icon = false;
      $scope.show_snapshot_player_icon = false;
      $scope.show_save_avi_player_icon = false;
      $scope.show_print_player_icon = false;
      $scope.show_zoom_player_icon = false;
      $scope.playback_control_icon = false;


      if( player == PLAYER_TYPE.EMBEDDED ){
        $scope.show_multiview_player_icon = true;
        $scope.playback_control_icon = true;

        $scope.hide_multiview_player_1main_7sub_8ch_icon = true;

        var permission = loginModule.getPermission();
        if(permission["AUDIO"] == 0){
          $scope.show_audio_player_icon = infoModule.getSupportAudio();
        } else {
          $scope.show_audio_player_icon = false;
        }

      }
    } else {
      $scope.show_multiview_player_icon = true;
      $scope.show_seq_player_icon = true;
      $scope.show_shift_player_icon = true;
      $scope.show_osd_player_icon = true;

      var permission = loginModule.getPermission();
      if(permission["AUDIO"] == 0){
        $scope.show_audio_player_icon = infoModule.getSupportAudio();
      } else {
        $scope.show_audio_player_icon = false;
      }
      
      if(infoModule.isSupportSpeakerOnly()) {
        $scope.show_mic_player_icon = false;
      } else if(permission["MIC"] == 0){
        $scope.show_mic_player_icon = infoModule.getSupportAudio();
      } else {
        $scope.show_mic_player_icon = false;
      }

      $scope.show_freeze_player_icon = true;
      $scope.show_snapshot_player_icon = true;
      $scope.show_save_avi_player_icon = infoModule.getMaxChannel() == 32 ? false : true;
      $scope.show_print_player_icon = true;
      $scope.show_zoom_player_icon = true;
      $scope.playback_control_icon = true;
    }
  }

  $scope.audio_icon_event = function(ch) {
    toolbarWidget._audio_active = !toolbarWidget._audio_active; //toggle audio active flag.

    toolbarWidget._audio_active ?
    $scope.bg_tool_btn_l_audio = "bg_tool_btn_l_active" : //true
    $scope.bg_tool_btn_l_audio = "bg_tool_btn_l"; //false

    $rootScope.$broadcast('player:audio', ch, toolbarWidget._audio_active);
  };

  $scope.mic_icon_event = function(ch) {
    toolbarWidget._mic_active = !toolbarWidget._mic_active; //toggle mic active flag.

    toolbarWidget._mic_active ?
    $scope.bg_tool_btn_l_speaker = "bg_tool_btn_l_active" :
    $scope.bg_tool_btn_l_speaker = "bg_tool_btn_l";

    $scope.bg_tool_btn_l_speaker == "bg_tool_btn_l_active" ? console.log("active"+ch) : console.log("non-active"+ch);

    $rootScope.$broadcast('player:mic', ch);
  };

  $scope.zoom_icon_event = function(ch) {
    //console.log("run zoom - " + ch);
    var status = toolbarWidget.get_channel(ch);
    var channel = parseInt(toolbarWidget._select_channel);

    $rootScope.$broadcast('player:zoom', channel);
  };

  $scope.osd_icon_event = function(ch) {
    //console.log("run osd - " + ch);
    var status = toolbarWidget.get_channel(ch);
    var channel = parseInt(toolbarWidget._select_channel);

    $rootScope.$broadcast('player:osd', channel);
  };

  $scope.freeze_icon_event = function(ch) {
    //console.log("run freeze - " + ch);
    var status = toolbarWidget.get_channel(ch);
    var channel = parseInt(toolbarWidget._select_channel);

    this._freeze_active = !this._freeze_active;

    if(this._freeze_active) {
      /*$scope.panic_l = "tool_btn_panic_l_active";*/
      $scope.bg_tool_btn_l_freeze = "bg_tool_btn_l_active";
    } else {
      /*$scope.panic_l = "tool_btn_panic_l";*/
      $scope.bg_tool_btn_l_freeze = "bg_tool_btn_l";
    }

    $rootScope.$broadcast('player:freeze', channel);
  };

  $scope.fullscreen_icon_event = function(ch) {
    //console.log("run fullscreen - " + ch);
    var docElm = document.documentElement;
    if(!toolbarWidget._fullscreen_mode){

      $scope.bg_tool_btn_l_fullscreen = "bg_tool_btn_l_active";
      if (docElm.requestFullscreen) {
          docElm.requestFullscreen();
      }
      else if (docElm.mozRequestFullScreen) {
          docElm.mozRequestFullScreen();
      }
      else if (docElm.webkitRequestFullScreen) {
          docElm.webkitRequestFullScreen();
      }
      else if (docElm.msRequestFullscreen) {
          docElm.msRequestFullscreen();
      } else {
        //Active X
        try{
          var ax = document.getElementById("ActivexPlayer");
          ax.DoFullscreen();
        } catch(ERROR) {

        }
      }
      //console.log("not else");
    } else {
      $scope.bg_tool_btn_l_fullscreen = "bg_tool_btn_l";
      //console.log("else");
      if (document.exitFullscreen) {
          document.exitFullscreen();
      }
      else if (document.mozCancelFullScreen) {
          document.mozCancelFullScreen();
      }
      else if (document.webkitCancelFullScreen) {
          document.webkitCancelFullScreen();
      }
      else if (document.msExitFullscreen) {
          document.msExitFullscreen();
      } else {
        /*
        if($scope.activexObj != undefined){
          $scope.activexObj.DoFullscreen();
        } else {
          alert("This player does not support fullscreen.");
        }
        */
      }

    }

    toolbarWidget._fullscreen_mode = !toolbarWidget._fullscreen_mode;
    var status = toolbarWidget.get_channel(ch);
    var channel = parseInt(toolbarWidget._select_channel);

    $rootScope.$broadcast('player:fullscreen', channel);
  };

  $scope.multiwindow_icon_event = function(ch) {
    //// console.log("init multiwindow - " + ch);
    // $("#multiwindow").popupWindow({
    //   height:560,
    //   width:890,
    //   windowURL:'http://www.naver.com',
    //   windowName:'Viewer' + ch,
    //   centerScreen:1,
    //   scrollbars : 1
    // });
  };

  function _setStreamText( stream ){
    switch(stream){
      case STREAM_TYPE.AUTO:
        $scope.StreamText = "AUTO";
        break;
      case STREAM_TYPE.HIGH_1ST:
        $scope.StreamText = "HIGH QUALITY";
        break;
      case STREAM_TYPE.LOW_2ND:
        $scope.StreamText = "LOW QUALITY";
        break;
      default:
        break;
    }
  }

  $scope.getStreamType = function() {

    var stream = cookieModule.getCookie('stream');
    $scope.streamType = toolbarWidget.streamType = stream;
    _setStreamText( stream );

    return toolbarWidget.streamType;
  };

  $scope.$on('player:status:STREAM_TYPE_AUTO', function(){
    $scope.StreamType = STREAM_TYPE.AUTO;
    toolbarWidget.changeStreamTypeValue( STREAM_TYPE.AUTO );
    $scope.StreamText = "AUTO";
  });

  $scope.$on('player:status:STREAM_TYPE_HIGH', function(){
    $scope.StreamType = STREAM_TYPE.HIGH_1ST;
    toolbarWidget.changeStreamTypeValue( STREAM_TYPE.HIGH_1ST );
    $scope.StreamText = "HIGH QUALITY";
  });

  $scope.$on('player:status:STREAM_TYPE_LOW', function(){
    $scope.StreamType = STREAM_TYPE.LOW_2ND;
    toolbarWidget.changeStreamTypeValue( STREAM_TYPE.LOW_2ND );
    $scope.StreamText = "LOW QUALITY";
  });
  $scope.selectStream_event = function() {
    $scope.StreamType = toolbarWidget.changeStreamType();
    //console.log("run selectStream - " + $scope.StreamType);

    var stream = parseInt($scope.StreamType);
    _setStreamText( stream );

    $rootScope.$broadcast('player:stream', stream);
  };

  $scope.getMaxChannel = function() {
    $scope.max_channel = infoModule.getMaxChannel();;
    return infoModule.getMaxChannel();
  };

  $scope.$on('device:info:maxchannel', function(event, data) {
    $scope.max_channel = infoModule.getMaxChannel();
  });

  $scope.changeChannel = function() {
    toolbarWidget._select_channel = parseInt($scope.selectChannel);
    $rootScope.$broadcast('player:changeChannel', toolbarWidget._select_channel);
  };

  $scope.$on('player:changeChannel', function(event, data) {
    toolbarWidget._select_channel = $scope.selectChannel = parseInt(data);
    //$scope.update_icon_img(-1);
  });

  $scope.$on('player:layout:changeChannel', function(event, data) {
    toolbarWidget._select_channel = $scope.selectChannel = parseInt(data);
    //$scope.update_icon_img(-1);
  });

  $scope.pause_icon_event = function(ch) {
    //console.log("run pause - " + ch);
  };

  $scope.play_icon_event = function(ch) {
    //console.log("run play - " + ch);
  };

  $scope.backward_icon_event = function(ch) {
    //console.log("run backward - " + ch);
  };

  $scope.forward_icon_event = function(ch) {
    //console.log("run forward - " + ch);
  };

  $scope.fastBackward_icon_event = function(ch) {
    //console.log("run fastBackward - " + ch);
  };

  $scope.fastForward_icon_event = function(ch) {
    //console.log("run fastForward - " + ch);
  };

  $scope.seq_view_icon_event = function(ch) {
    $rootScope.$broadcast('player:sequence', toolbarWidget._select_channel);
    // console.log("run seq_view_icon_event - " + ch);
  };

  $scope.shift_view_icon_event = function(ch) {
    $rootScope.$broadcast('player:shift', toolbarWidget._select_channel);
    // console.log("run shift_view_icon_event - " + ch);
  };

  $scope.change_view_event_1ch = function(ch) {
    $rootScope.$broadcast('player:change_view_event_1ch', toolbarWidget._select_channel);
  };

  $scope.change_view_event_4ch = function(ch) {
    $rootScope.$broadcast('player:change_view_event_4ch', toolbarWidget._select_channel);
  };

  $scope.change_view_event_8ch = function(ch) {
    $rootScope.$broadcast('player:change_view_event_8ch', toolbarWidget._select_channel);
  };

  $scope.change_view_event_9ch = function(ch) {
    $rootScope.$broadcast('player:change_view_event_9ch', toolbarWidget._select_channel);
  };

  $scope.change_view_event_16ch = function(ch) {
    $rootScope.$broadcast('player:change_view_event_16ch', toolbarWidget._select_channel);
  };

  $scope.change_view_event_32ch = function (ch) {
    $rootScope.$broadcast('player:change_view_event_32ch', toolbarWidget._select_channel);
  };


  // PLAYBACK
  $scope.playback_play = function() {
    $rootScope.$broadcast('player:playback:play', 0, 0);
  };

  $scope.playback_forward = function() {
    $rootScope.$broadcast('player:playback:forward', 0);
  };

  $scope.playback_fastforward = function() {
    $rootScope.$broadcast('player:playback:fastforward', 0);
  };

  $scope.playback_backward = function() {
    $rootScope.$broadcast('player:playback:backward', 0);
  };

  $scope.playback_fastbackward = function() {
    $rootScope.$broadcast('player:playback:fastbackward', 0);
  };

  $scope.playback_stop = function() {
    $rootScope.$broadcast('player:playback:stop', 0);
  };

  $scope.playback_pause = function() {
    $rootScope.$broadcast('player:playback:pause', 0);
  };

  $scope.playback_exit = function() {
    $location.path('playback', null);
    $rootScope.$broadcast('player:playback:exit', 0);
  };

  $scope.zoom_icon_event = function(ch) {
    //console.log("run zoom_icon_event - " + ch);
  };
  $scope.titlename = {};
  $scope.$on('device:camera:title', function(event, data) {
    $scope.titlename = data;
    // console.log(data);
  });

  $scope.initChannel = function(size) {
    // 그냥 풀 네임 쓰면 on/off 신경안쓰고 쓰는것들.
    // 상태 유지해야하는 아이콘들(마이크 on/off 같은것.)들을
    // 위해 css 변경 가능하도록 설정함.
    // snap 기능.  _l 은 큰 사이즈.
    var size_type = "";
    if(size == 'large'){
      size_type = "_l";
    }

    $scope.statistics_l = "tool_btn_statistics" + size_type;

    $scope.snap_l = "tool_btn_snap" + size_type;
    // print 기능.  _l 은 큰 사이즈.
    $scope.print_l = "tool_btn_print" + size_type;
    // export 기능.  _l 은 큰 사이즈.
    $scope.export_l = "tool_btn_export" + size_type;
    $scope.bg_tool_btn_l_export = "bg_tool_btn" + size_type;

    // panic 기능.  _l 은 큰 사이즈.
    $scope.panic_l = "tool_btn_panic" + size_type;
    toolbarWidget._panicrecord_active ? $scope.bg_tool_btn_l_panic = "bg_tool_btn" + size_type + "_active" : $scope.bg_tool_btn_l_panic = "bg_tool_btn" + size_type;
    // speaker 기능.  _l 은 큰 사이즈.
    $scope.speaker_l = "tool_btn_speaker" + size_type;
    toolbarWidget._mic_active ? $scope.bg_tool_btn_l_speaker = "bg_tool_btn" + size_type + "_active" : $scope.bg_tool_btn_l_speaker = "bg_tool_btn" + size_type;
    // audio 기능.  _l 은 큰 사이즈.
    $scope.audio_l = "tool_btn_audio" + size_type;
    toolbarWidget._audio_active ? $scope.bg_tool_btn_l_audio = "bg_tool_btn" + size_type + "_active" : $scope.bg_tool_btn_l_audio = "bg_tool_btn" + size_type;
    // zoom 기능.  _l 은 큰 사이즈.
    $scope.zoom_l = "tool_btn_zoom" + size_type;
    // view_osd 기능.  _l 은 큰 사이즈.
    $scope.view_osd_l = "tool_btn_view_osd" + size_type;
    // freeze 기능.  _l 은 큰 사이즈.
    $scope.freeze_l = "tool_btn_freeze" + size_type;
    $scope.bg_tool_btn_l_freeze = "bg_tool_btn" + size_type;
    // view_full 기능.  _l 은 큰 사이즈.
    $scope.view_full_l = "tool_btn_view_full" + size_type;
    toolbarWidget._fullscreen_mode ? $scope.bg_tool_btn_l_fullscreen = "bg_tool_btn" + size_type + "_active" : $scope.bg_tool_btn_l_fullscreen = "bg_tool_btn" + size_type;
    // view_multiwindow 기능.  _l 은 큰 사이즈.
    $scope.view_multiwindow_l = "tool_btn_view_multiwindow" + size_type;
    // view_seq 기능.  _l 은 큰 사이즈.
    $scope.view_seq_l = "tool_btn_view_seq" + size_type;
    // view_shift 기능.  _l 은 큰 사이즈.
    $scope.view_shift_l = "tool_btn_view_shift" + size_type;
    // zoom 기능.  _l 은 큰 사이즈.
    $scope.zoom_l = "tool_btn_zoom" + size_type;

    $scope.view_01 = "tool_btn_view_01" + size_type;
    $scope.view_04 = "tool_btn_view_04" + size_type;
    $scope.view_08 = "tool_btn_view_08" + size_type;
    $scope.view_09 = "tool_btn_view_09" + size_type;
    $scope.view_16 = "tool_btn_view_16" + size_type;
    $scope.view_32 = "tool_btn_view_32" + size_type;

    $scope.playback_play_icon = "tool_playback_forward" + size_type;
    $scope.playback_forward_icon = "tool_playback_forward" + size_type;
    $scope.playback_fastforward_icon = "tool_playback_ff" + size_type;
    $scope.playback_backward_icon = "tool_playback_back" + size_type;
    $scope.playback_fastbackward_icon = "tool_playback_fb" + size_type;
    $scope.playback_stop_icon = "tool_playback_stop" + size_type;
    $scope.playback_pause_icon = "tool_playback_pause" + size_type;
    $scope.playback_exit_icon = "tool_playback_golive" + size_type;

    $scope.timeline_move_down = "tl_move_down" + size_type;
    $scope.timeline_move_up = "tl_move_up" + size_type;
    $scope.timeline_zoom_in = "tl_zoom_in" + size_type;
    $scope.timeline_zoom_out = "tl_zoom_out" + size_type;

    $scope.selectChannel = 0;
  };

  // TODO
  // 아이콘 사이즈 바꾸기 위해 놔둔 부분.
  // initChannel 부분에서 case 처리 하면 사용자가 원하는 사이즈로 변경가능.

  $scope.icon_size = true;
  $scope.change_icon_size = function(){
    setTimeout(function(){
      $scope.$apply(function() {
        if($scope.icon_size){
          $scope.initChannel("large");
        } else {
          $scope.initChannel("small");
        }

        $scope.icon_size = !$scope.icon_size;
      });
    },1);
  };

  $scope.$on('change_icon_size', function(event, data) {
    $scope.change_icon_size();
  });

  $scope.change_icon_size();

}]);

module.controller('simpleCounter', 
                  [
                  '$scope', 
                  '$modalInstance',
                  'loginModule',
                  'httpModule',
                  'infoModule',
                  'confirmModal',
                  'noticeModal',
                  'languageModule',
                  function ($scope, $modalInstance, loginModule, httpModule, infoModule, confirmModal, noticeModal, languageModule) {
  
  $scope.deviceChannel = infoModule.getMaxChannel();
  $scope.array_ch_mask = [true, true, true, true, true, true, true, true,
                          true, true, true, true, true, true, true, true,
                          true, true, true, true, true, true, true, true,
                          true, true, true, true, true, true, true, true];
  
  var bar_chart_id = "day_chart";
  var donut_chart_id = "hour_chart";

  $scope.handlerToggleChannelMask = function(param_channel) {
    _fetchCounterData();
  }

  function _fetchCounterData() {
    var ch_mask = "";
    for(var index_ch=0; index_ch<$scope.deviceChannel; index_ch++) {
      $scope.array_ch_mask[index_ch] == true ? ch_mask+="1"
                                             : ch_mask+="0";
    }
    _getCounterData(ch_mask);
  }

  function _drawChartAfterLoad(options) {
    var target_dom = document.getElementById(options.chartDiv);
    if(target_dom == null) {
      setTimeout(function(){
        _drawChartAfterLoad(options)
      }, 200);
    } else {
      Nwagon.chart(options);
    }
  }

  function _getCounterData(param_ch_mask) {
    var api_url = "camera/analysis/get_counter";
    var timestamp = new Date().getTime() + new Date().getMilliseconds();
    var rand = Math.floor(Math.random() * 10000) +1;
    var ch_mask = param_ch_mask;

    var params = {counter: {ch_mask: ch_mask}};

    var elem_bar_chart = document.getElementById(bar_chart_id);
    var elem_donut_chart = document.getElementById(donut_chart_id);

    if (elem_bar_chart != null) {
      elem_bar_chart.innerHTML="<div style='width:450px; height:300px; text-align:center; line-height:300px'><img src='/img/progress/busy.gif' style='display:inline-block'/></div>";
    }
    if (elem_donut_chart != null) {
      elem_donut_chart.innerHTML="<div style='width:400px; height:300px; text-align:center; line-height:300px'><img src='/img/progress/busy.gif' style='display:inline-block'/></div>";
    }

    httpModule.post(api_url+"?"+timestamp+rand, params)
            .then(function(response){
              var data_counter = response.data.data.counter
              var data_counter_day = data_counter.day;
              var data_counter_hour = data_counter.hour;

              var label_day = new Array();
              var value_day = new Array();
              var label_hour = new Array();
              var value_hour = new Array();
              var sum_day = 0;

              var max_counter_hour = 0;
              var max_counter_hour_bar = 0;
              var increment_counter_hour = 4;
              var week = new Array(languageModule.getString('SUN'),
                                   languageModule.getString('MON'),
                                   languageModule.getString('TUE'),
                                   languageModule.getString('WED'),
                                   languageModule.getString('THU'),
                                   languageModule.getString('FRI'),
                                   languageModule.getString('SAT')); 
              var day = 0;

              //calc sum day
              for(var index_day=0; index_day<7; index_day++) {
                // data_counter_day[index_day].count = Math.floor(Math.random()*100); //dummy
                sum_day+=data_counter_day[index_day].count;
              }

              for(var index_day=0; index_day<7; index_day++) {
                var percent = 0;
                
                //calc day percent
                if(sum_day > 0) {
                  percent = ((data_counter_day[index_day].count)/sum_day)*100;
                } 
                
                //make label array
                day = new Date(data_counter_day[index_day].year, data_counter_day[index_day].month, data_counter_day[index_day].day).getDay()
                label_day.push(data_counter_day[index_day].month+"/"
                              +data_counter_day[index_day].day+"("
                              +week[day]+")\n"
                              +data_counter_day[index_day].count+"("
                              +percent+"%)");
                //make value array
                value_day.push(data_counter_day[index_day].count);
              }

              for(var index_hour=0; index_hour<24; index_hour++) {
                label_hour.push(data_counter_hour[index_hour].hour);
                value_hour.push(data_counter_hour[index_hour].count);

                if (max_counter_hour < data_counter_hour[index_hour].count) {
                  max_counter_hour = data_counter_hour[index_hour].count;
                }
              }

              if(max_counter_hour > 50000) {
                increment_counter_hour = 10000;
              } else if(max_counter_hour > 25000) {
                increment_counter_hour = 5000;
              } else if(max_counter_hour > 5000) {
                increment_counter_hour = 1000;
              } else if(max_counter_hour > 4000) {
                increment_counter_hour = 800;
              } else if(max_counter_hour > 2000) {
                increment_counter_hour = 400;
              } else if(max_counter_hour > 1000) {
                increment_counter_hour = 200;
              } else if(max_counter_hour > 400) {
                increment_counter_hour = 80;
              } else if(max_counter_hour > 200) {
                increment_counter_hour = 40;
              } else if(max_counter_hour > 100) {
                increment_counter_hour = 20;
              } else if(max_counter_hour > 20) {
                increment_counter_hour = 4;
              }

              for(max_counter_hour_bar=0; max_counter_hour_bar<max_counter_hour; max_counter_hour_bar+=increment_counter_hour);
              
              var options_bar_chart = {
                'legend': {
                        names: label_hour,
                        hrefs: []
                    },
                    'dataset': {
                        title: 'Playing time per day',
                        values: value_hour,
                        colorset: ['#56b4e9']
                    },
                    'chartDiv': bar_chart_id,
                    'chartType': 'column',
                    'chartSize': { width: 450, height: 300 },
                    'maxValue': max_counter_hour_bar,
                    'increment': increment_counter_hour
              };

              var options_donut_chart = {
                  'dataset': {
                    title: 'Web accessibility status',
                    values:value_day,
                    colorset: ['#FC0000',
                              '#FA9000',
                              '#FEF101',
                              '#34FE00',
                              '#01CFFD',
                              '#0000FF',
                              '#9900FF'],
                    fields: label_day
                  },
                  'donut_width' : 50, 
                  'core_circle_radius':0,
                  'chartDiv': donut_chart_id,
                  'chartType': 'pie',
                  'chartSize': {width:400, height:300}
                };

              //remove bar chart
              document.getElementById(bar_chart_id).innerHTML="";
              _drawChartAfterLoad(options_bar_chart);
              //remove donut chart
              document.getElementById(donut_chart_id).innerHTML="";
              _drawChartAfterLoad(options_donut_chart);
            }, function(error){

            });
  }

  loginModule.hidePlayer();
  _getCounterData();

  $scope.close = function() {
    $modalInstance.dismiss('cancel');
  }

  $scope.refresh = function() {
    _fetchCounterData();
  }

  $scope.reset = function() {
    confirmModal.show("All accumulated event data in the graph will be initialized.\nDo you want to continue?",
                      "sm",
                      function ok(){
                        var api_url = "camera/analysis/reset_counter";
                        var timestamp = new Date().getTime() + new Date().getMilliseconds();
                        var rand = Math.floor(Math.random() * 10000) +1;
                    
                        httpModule.post(api_url+"?"+timestamp+rand)
                                  .then(function(response){
                                    _fetchCounterData();
                                  }, function(error){
                                    noticeModal.show("NOTICE", "Network Error", "sm");
                                  })
                      });
  }
}]);

  module.directive('toolbarWidget', function($compile, toolbarWidget, infoModule){
    return {
      scope: {
        iconType: '='
      }, // {} = isolate, true = child, false/undefined = no change
      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      controller : 'moduleController',
      transclude : true,

      link: function($scope, iElm, iAttrs, controller) {

        // $scope = setFunction($scope);
        iElm.html(template_maker(iAttrs.icontype, infoModule.getMaxChannel()));

        $compile(iElm.contents())($scope);
      }
    };
  });

  angular.module('webra.widget.toolbar.filter', []);

  angular.module('webra.widget.toolbar',
                  ['webra.widget.toolbar.value',
                  'webra.widget.toolbar.service',
                  'webra.widget.toolbar.directive',
                  'webra.widget.toolbar.filter'])
  .run(function (toolbarWidget) {
    toolbarWidget.init();
  });
