'use strict';

angular.module('webra.setup.record.alarm', [
    'webra.module.info',
    'webra.module.recordparser'
  ])
  .controller('SetupRecordAlarmCtrl',
    function ($scope, recordParserModule, infoModule, $modal, $log) {
      $scope.$on('setup:get:data', function(event, data) {
        $scope.initController(data);
      });
      
      $scope.days = [
        {num: 0, day: 'SUN'},
        {num: 1, day: 'MON'},
        {num: 2, day: 'TUE'},
        {num: 3, day: 'WED'},
        {num: 4, day: 'THU'},
        {num: 5, day: 'FRI'},
        {num: 6, day: 'SAT'},
        {num: 8, day: 'HOL'}
      ];
      
      $scope.scheduleHover = function(time){
        //console.log("scheduleHover");
        //console.log(time);
      };

      $scope.initController = function(data) {
        //console.log("init View Controller - Record Alarm");

        $scope.data_size = '';
        $scope.data_fps = '';
        $scope.data_quality = '';
        $scope.data_audio = '';
        $scope.data_mode = '';
        $scope.tmp_day = $scope.days[0].num;
        $scope.chs = new Array($scope.MaxChannel);
        $scope.video_type = infoModule.videotype;
        for(var i = 0; i < $scope.MaxChannel; i++) {
          $scope.chs[i] = {
            size: '',
            fps: '',
            quality: '',
            audio: ''
          };
        }

        $scope.sched_mode = $scope.data.alarm.sched_mode;
        $scope.init_data(data);
        $scope.origData = angular.copy(data);

        if($scope.sched_mode == 0) {
          for(var i = 0; i < $scope.MaxChannel * 24; i++){
            $scope.data_size += $scope.data.alarm.A7.size[i];
            $scope.data_fps += $scope.data.alarm.A7.fps[i];
            $scope.data_quality += $scope.data.alarm.A7.quality[i];
            $scope.data_audio += $scope.data.alarm.A7.audio[i];
            $scope.data_mode += $scope.data.alarm.A7.mode[i];
          }
        } else if($scope.sched_mode == 1) {
          $scope.getdate(0);
        }
        for(var j = 0; j < $scope.MaxChannel; j++){
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.chs[j].quality += $scope.data_quality[i + $scope.MaxChannel * j];
            $scope.chs[j].audio += $scope.data_audio[i + $scope.MaxChannel * j];
            $scope.chs[j].title = infoModule.getCameraTitle()["name"+j];
          }
        }
        $scope.init_quality = new Array($scope.MaxChannel);
        $scope.init_audio = new Array($scope.MaxChannel);
        for(var j = 0; j < $scope.MaxChannel; j++){
          $scope.init_quality[j] = $scope.chs[j].quality[0];
          $scope.init_audio[j] = $scope.chs[j].audio[0];
        }

        $scope.channels = new Array($scope.MaxChannel);
        $scope.resol_option = new Array($scope.MaxChannel);
        $scope.fps_option = new Array($scope.MaxChannel);
        for(var i = 0; i < $scope.MaxChannel; i++) {
          $scope.channels[i] = {
            resol: '',
            fps: ''
          }
        }
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.resol_option[i] = new Array($scope.channels[i].resol.length);
          $scope.fps_option[i] = new Array($scope.channels[i].fps.length);
        }
        $scope.current_resol = new Array($scope.MaxChannel);
        $scope.current_fps = new Array($scope.MaxChannel);
        for(var i = 0; i < $scope.MaxChannel; i++) {
          $scope.channels[i].resol = $scope.data.camprofile[i].resol.capa;
          $scope.channels[i].fps = $scope.data.camprofile[i].fps.first.capa;
          for(var j = 0; j < $scope.channels[i].resol.length; j++){
            $scope.resol_option[i][j] = {
              val: $scope.data.camprofile[i].resol.capa[j],
              name: recordParserModule.parseResol($scope.channels[i].resol.charAt(j))
            }
          }
          for(var j = 0; j < $scope.channels[i].fps.length; j++){
            $scope.fps_option[i][j] = {
              val: $scope.data.camprofile[i].fps.first.capa[j],
              name: recordParserModule.parseFPStoSymbol($scope.channels[i].fps.charAt(j), $scope.video_type)
            }
          }
        }

        $scope.option_onoff = [
          {value: '0', name: 'OFF'},
          {value: '1', name: 'ON'}
        ];

        $scope.option_quals = [
          {value: 'A', name: 'HIGHEST'},
          {value: 'B', name: 'HIGH'},
          {value: 'C', name: 'STANDARD'},
          {value: 'D', name: 'LOW'},
          {value: 'E', name: 'LOWEST'}
        ];

        if($scope.data.time.is_support_holiday == 0) {
          $scope.days = [
            {num: 0, day: 'SUN'},
            {num: 1, day: 'MON'},
            {num: 2, day: 'TUE'},
            {num: 3, day: 'WED'},
            {num: 4, day: 'THU'},
            {num: 5, day: 'FRI'},
            {num: 6, day: 'SAT'}
          ];
        }

        $scope.init_current($scope.tmp_day);
        setTimeout(function(){
          $scope.$apply(function(){
            update_pixel();
          });
        },200);

        $scope.pageInit($scope.data);
      };

      $scope.init_data = function(data){
        if($scope.sched_mode == 0){
          for(var i = 0; i < $scope.MaxChannel; i++){
            for(var k = 0; k < 24; k++){
              if(data.camprofile[i].resol.capa.indexOf(data.alarm.A7.size[i * 24 + k]) == -1){
                data.alarm.A7.size = $scope.replaceAt(data.alarm.A7.size, (i * 24 + k), data.camprofile[i].resol.capa[0]);
              }
            }
          }
          for(var i = 0; i < $scope.MaxChannel; i++){
            for(var k = 0; k < 24; k++){
              if(data.camprofile[i].fps.first.capa.indexOf(data.alarm.A7.fps[i * 24 + k]) == -1){
                data.alarm.A7.fps = $scope.replaceAt(data.alarm.A7.fps, (i * 24 + k), data.camprofile[i].fps.first.capa[0]);
              }
            }
          }
        } else {
          for(var j = 0; j < 7; j++){
            for(var i = 0; i < $scope.MaxChannel; i++){
              for(var k = 0; k < 24; k++){
                if(data.camprofile[i].resol.capa.indexOf(data.alarm['A'+j].size[i * 24 + k]) == -1){
                  data.alarm['A'+j].size = $scope.replaceAt(data.alarm['A'+j].size, (i * 24 + k), data.camprofile[i].resol.capa[0]);
                }
              }
            }
          }
          for(var j = 0; j < 7; j++){
            for(var i = 0; i < $scope.MaxChannel; i++){
              for(var k = 0; k < 24; k++){
                if(data.camprofile[i].fps.first.capa.indexOf(data.alarm['A'+j].fps[i * 24 + k]) == -1){
                  data.alarm['A'+j].fps = $scope.replaceAt(data.alarm['A'+j].fps, (i * 24 + k), data.camprofile[i].fps.first.capa[0]);
                }
              }
            }
          }
        }
      }

      $scope.init_current = function(day){
        $scope.tmp_day = day;
        if($scope.sched_mode == 0){
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.current_resol[i] = $scope.data.camprofile[i].resol.cur;
            $scope.current_fps[i] = $scope.data.camprofile[i].fps.first.cur;
            $scope.init_quality[i] = $scope.data.alarm.A7.quality[i * 24];
            $scope.init_audio[i] = $scope.data.alarm.A7.audio[i * 24];

            for(var j = 0; j < 24; j ++){
              if($scope.data.camprofile[i].resol.cur != $scope.data.alarm.A7.size[(i * 24) + j]){
                $scope.current_resol[i] = $scope.data.alarm.A7.size[(i * 24) + j];
                break;
              }else {
                $scope.current_resol[i] = $scope.data.camprofile[i].resol.cur;
              }
            }
            for(var j = 0; j < 24; j ++){
              if($scope.data.camprofile[i].fps.first.cur != $scope.data.alarm.A7.fps[(i * 24) + j]){
                $scope.current_fps[i] = $scope.data.alarm.A7.fps[(i * 24) + j];
                break;
              }else {
                $scope.current_fps[i] = $scope.data.camprofile[i].fps.first.cur;
              }
            }

            for(var j = 0; j < 24; j ++){
              if($scope.data.alarm.A7.quality[(i * 24)] != $scope.data.alarm.A7.quality[(i * 24) + j]){
                $scope.init_quality[i] = $scope.data.alarm.A7.quality[(i * 24) + j];
                break;
              }else {
                $scope.init_quality[i] = $scope.data.alarm.A7.quality[(i * 24)];
              }
            }

            for(var j = 0; j < 24; j ++){
              if($scope.data.alarm.A7.audio[(i * 24)] != $scope.data.alarm.A7.audio[(i * 24) + j]){
                $scope.init_audio[i] = $scope.data.alarm.A7.audio[(i * 24) + j];
                break;
              }else {
                $scope.init_audio[i] = $scope.data.alarm.A7.audio[(i * 24)];
              }
            }
          }
          }else if($scope.sched_mode == 1){
            for(var i = 0; i < $scope.MaxChannel; i++){
              $scope.current_resol[i] = $scope.data.camprofile[i].resol.cur;
              $scope.current_fps[i] = $scope.data.camprofile[i].fps.first.cur;
              $scope.init_quality[i] = $scope.data.alarm['A'+$scope.tmp_day].quality[i * 24];
              $scope.init_audio[i] = $scope.data.alarm['A'+$scope.tmp_day].audio[i * 24];

              for(var j = 0; j < 24; j ++){
                if($scope.data.camprofile[i].resol.cur != $scope.data.alarm['A' + $scope.tmp_day].size[(i * 24) + j]){
                  $scope.current_resol[i] = $scope.data.alarm['A' + $scope.tmp_day].size[(i * 24) + j];
                  break;
                }else {
                  $scope.current_resol[i] = $scope.data.camprofile[i].resol.cur;
                }
              }
              for(var j = 0; j < 24; j ++){
                if($scope.data.camprofile[i].fps.first.cur != $scope.data.alarm['A' + $scope.tmp_day].fps[(i * 24) + j]){
                  $scope.current_fps[i] = $scope.data.alarm['A' + $scope.tmp_day].fps[(i * 24) + j];
                  break;
                }else {
                  $scope.current_fps[i] = $scope.data.camprofile[i].fps.first.cur;
                }
              }

              for(var j = 0; j < 24; j ++){
                if($scope.data.alarm['A' + $scope.tmp_day].quality[(i * 24)] != $scope.data.alarm['A' + $scope.tmp_day].quality[(i * 24) + j]){
                  $scope.init_quality[i] = $scope.data.alarm['A' + $scope.tmp_day].quality[(i * 24) + j];
                  break;
                }else {
                  $scope.init_quality[i] = $scope.data.alarm['A' + $scope.tmp_day].quality[(i * 24)];
                }
              }

              for(var j = 0; j < 24; j ++){
                if($scope.data.alarm['A' + $scope.tmp_day].audio[(i * 24)] != $scope.data.alarm['A' + $scope.tmp_day].audio[(i * 24) + j]){
                  $scope.init_audio[i] = $scope.data.alarm['A' + $scope.tmp_day].audio[(i * 24) + j];
                  break;
                }else {
                  $scope.init_audio[i] = $scope.data.alarm['A' + $scope.tmp_day].audio[(i * 24)];
                }
              }
            }
          }
      }
      $scope.getdate = function(day){
        $scope.data_size = '';
        $scope.data_fps = '';
        $scope.data_quality = '';
        $scope.data_audio = '';
        $scope.data_mode = '';
        $scope.tmp_day2 = day;
        for(var i = 0; i < $scope.MaxChannel * 24; i++){
          $scope.data_size += $scope.data.alarm['A'+day].size[i];
          $scope.data_fps += $scope.data.alarm['A'+day].fps[i];
          $scope.data_quality += $scope.data.alarm['A'+day].quality[i];
          $scope.data_audio += $scope.data.alarm['A'+day].audio[i];
          $scope.data_mode += $scope.data.alarm['A'+day].mode[i];
        }
        update_pixel();
      };

      var update_pixel = function() {
        var data = {
          "data" : $scope.data_mode
        }
        $scope.$broadcast("selectable:pixel_update:record", data);
      }

      $scope.test_callback_func = function(data) {
        for(var i = 0; i < (32 - $scope.MaxChannel) * 24; i++){
          data += 0;
        }
        //console.log($scope.tmp_day2);
        //console.log("test_callback_func "+$scope.tmp_day);
        //console.log(data);
        if($scope.sched_mode == 0){
          $scope.data.alarm.A7.mode = data;
        }
        else if($scope.sched_mode == 1){
          $scope.data.alarm['A'+$scope.tmp_day2].mode = data;
        }
      }

      $scope.test_callback_mode_func = function(data) {
        //console.log("test_callback_mode_func");
        //console.log(data);
        $scope.tmp_data = data;
        var modaldata = {
          data: $scope.data.alarm,
          current: {
            resol: $scope.current_resol,
            fps: $scope.current_fps,
            quality: $scope.init_quality,
            audio: $scope.init_audio
          },
          options: {
            resol: $scope.resol_option,
            fps: $scope.fps_option
          },
          audio_support: $scope.data.support_audio,
          times: data
        };
        $scope.modal_open('schedule', modaldata);
      };

      $scope.test_callback_mode_hover_func = function(data) {
        //console.log("test_callback_mode_hover_func");
        //console.log(data);
        if(data == "000000000000000000000000"){
          return;
        }else{
          $scope.getData(data);
        }
      }
      $scope.getData = function(hover_time){
        if($scope.sched_mode == 0) {
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.current_resol[i] = $scope.data.alarm.A7.size[i * 24 + hover_time.indexOf("1")];
            $scope.current_fps[i] = $scope.data.alarm.A7.fps[i * 24 + hover_time.indexOf("1")];
            $scope.init_quality[i] = $scope.data.alarm.A7.quality[i * 24 + hover_time.indexOf("1")];
            $scope.init_audio[i] = $scope.data.alarm.A7.audio[i * 24 + hover_time.indexOf("1")];
          }
        }else {
          for(var i = 0; i < $scope.MaxChannel; i++){
            $scope.current_resol[i] = $scope.data.alarm['A'+$scope.tmp_day].size[i * 24 + hover_time.indexOf("1")];
            $scope.current_fps[i] = $scope.data.alarm['A'+$scope.tmp_day].fps[i * 24 + hover_time.indexOf("1")];
            $scope.init_quality[i] = $scope.data.alarm['A'+$scope.tmp_day].quality[i * 24 + hover_time.indexOf("1")];
            $scope.init_audio[i] = $scope.data.alarm['A'+$scope.tmp_day].audio[i * 24 + hover_time.indexOf("1")];
          }
        }
      }
      $scope.setSize = function(chs, size) {
        if($scope.sched_mode == 0){
          for(var i = 0; i < 24; i ++){
            if($scope.tmp_data[i] == 1){
              $scope.data.alarm.A7.size = $scope.replaceAt($scope.data.alarm.A7.size,chs*24+i, size);
            }
          }
        }else {
          for(var i = 0; i < 24; i ++){
            if($scope.tmp_data[i] == 1){
              $scope.data.alarm['A'+$scope.tmp_day].size = $scope.replaceAt($scope.data.alarm['A'+$scope.tmp_day].size,chs*24+i, size);
            }
          }
        }
      }

      $scope.setFPS = function(chs, fps) {
        if($scope.sched_mode == 0){
          for(var i = 0; i < 24; i ++){
            if($scope.tmp_data[i] == 1){
              $scope.data.alarm.A7.fps = $scope.replaceAt($scope.data.alarm.A7.fps,chs*24+i, fps);
            }
          }
        }else {
          for(var i = 0; i < 24; i ++){
            if($scope.tmp_data[i] == 1){
              $scope.data.alarm['A'+$scope.tmp_day].fps = $scope.replaceAt($scope.data.alarm['A'+$scope.tmp_day].fps,chs*24+i, fps);
            }
          }
        }
      }

      $scope.setQuality = function(ch, data) {
        if($scope.sched_mode == 0) {
          for(var i = 0; i < 24; i ++){
            if($scope.tmp_data[i] == 1){
              $scope.data.alarm.A7.quality = $scope.replaceAt($scope.data.alarm.A7.quality,ch*24+i, data);
            }
          }
        }else {
          for(var i = 0; i < 24; i ++){
            if($scope.tmp_data[i] == 1){
              $scope.data.alarm['A'+$scope.tmp_day].quality = $scope.replaceAt($scope.data.alarm['A'+$scope.tmp_day].quality,ch*24+i, data);
            }
          }
        }
      }

      $scope.setAudio = function(ch, data) {
        if($scope.sched_mode == 0) {
          for(var i = 0; i < 24; i ++){
            if($scope.tmp_data[i] == 1){
              $scope.data.alarm.A7.audio = $scope.replaceAt($scope.data.alarm.A7.audio,ch*24+i, data);
            }
          }
        }else {
          for(var i = 0; i < 24; i ++){
            if($scope.tmp_data[i] == 1){
              $scope.data.alarm['A'+$scope.tmp_day].audio = $scope.replaceAt($scope.data.alarm['A'+$scope.tmp_day].audio,ch*24+i, data);
            }
          }
        }
      }
      $scope.replaceAt = function(str, index, character){
        return str.substring(0, index) + character + str.substring(index+character.length);
      }
    var init_modal = function(url, ctrl, size, modaldata) {
      
      
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        controller: ctrl,
        size : size,
        scope: $scope,
        backdrop : 'static',
        keyboard : true,
        windowClass: 'custom-modal',
        resolve : {
          modaldata : function() {
            modaldata.test = true;
            return modaldata;
          }
        }
      })

      return modalInstance;
    };

    $scope.modal_open = function (name, modaldata) {
      var modalInstance;
      switch(name) {
        case 'schedule':
          modalInstance = init_modal('views/modal/schedule_record.html', 'alarm_scheduleCtrl', 'lg', modaldata);
          break;
        default :
          return;
          break;
      }

      modalInstance.result.then(function (result) {
        // $scope.selected = selectedItem;
        for(var i = 0; i < $scope.MaxChannel; i++){
          $scope.setSize(i, result.resol[i]);
          $scope.setFPS(i, result.fps[i]);
          $scope.setAudio(i, result.audio[i]);
          $scope.setQuality(i, result.quality[i]);
        }
      }, function () {
        // $scope.getData(data);
        $log.info('Modal dismissed at: ' + new Date());
        //console.log(modaldata);
        //console.log($scope.modaldata);
      });

    };
  })
.controller('alarm_scheduleCtrl', function ($scope, $modalInstance, modaldata, infoModule) {
  $scope.modaltime = new Array();
  $scope.audio_support = modaldata.audio_support;
  $scope.options = modaldata.options;
  $scope.current = modaldata.current;

  for(var i = 0; i < 24; i++){
    if(modaldata.times[i] == 1){
      $scope.modaltime.push(i);
    }
  }
  $scope.chs = new Array($scope.MaxChannel);
  for(var i = 0; i < $scope.MaxChannel; i++){
    $scope.chs[i] = {};
    $scope.chs[i].title = infoModule.getCameraTitle()["name"+i];
  }

  // //console.log($scope.chs);
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    $modalInstance.close($scope.current);
  };

});