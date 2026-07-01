'use strict';

angular.module('webra.setup.record.streaming', [
    'webra.module.recordparser'
  ])
  .controller('SetupRecordStreamingCtrl', function ($scope, recordParserModule, infoModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });
    $scope.data_fps = '';
    $scope.data_quality = '';
    $scope.data_audio = '';
    $scope.video_type = infoModule.videotype;
    $scope.chs = new Array($scope.MaxChannel);
    for(var i = 0; i < $scope.MaxChannel; i++) {
      $scope.chs[i] = {
        fps: '',
        quality: '',
        audio: ''
      };
    }
    $scope.initController = function(data) {
      //console.log("init View Controller - Record Streaming");
      $scope.init_data(data);
      $scope.origData = angular.copy(data);

      for(var i = 0; i < $scope.MaxChannel * 24; i++){
        $scope.data_fps += $scope.data.netstream.fps[i];
        $scope.data_quality += $scope.data.netstream.quality[i];
        $scope.data_audio += $scope.data.netstream.audio[i];
      }
      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.chs[i].fps += $scope.data_fps[i];
        $scope.chs[i].quality += $scope.data_quality[i];
        $scope.chs[i].audio += $scope.data_audio[i];
        $scope.chs[i].title = infoModule.getCameraTitle()["name"+i];
      }
      $scope.init_quality = new Array($scope.MaxChannel);
      $scope.init_audio = new Array($scope.MaxChannel);
      for(var j = 0; j < $scope.MaxChannel; j++){
        $scope.init_quality[j] = $scope.chs[j].quality[0];
        $scope.init_audio[j] = $scope.chs[j].audio[0];
      }

      $scope.channels = new Array($scope.MaxChannel);
      $scope.fps_option = new Array($scope.MaxChannel);
      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.channels[i] = {
          fps: ''
        }
      }

      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.fps_option[i] = new Array($scope.channels[i].fps.length);
      }

      $scope.current_fps = new Array($scope.MaxChannel);
      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.current_fps[i] = $scope.data.netstream.fps[i];
        $scope.channels[i].fps = $scope.data.camprofile[i].fps.first.capa;

        for(var j = 0; j < $scope.channels[i].fps.length; j++){
          $scope.fps_option[i][j] = {
            val: $scope.data.camprofile[i].fps.first.capa[j],
            name: recordParserModule.parseFPStoSymbol($scope.channels[i].fps.charAt(j), $scope.video_type)
          }
        }
      }

      $scope.pageInit($scope.data);
    };

    $scope.init_data = function(data){
      for(var i = 0; i < $scope.MaxChannel; i++){
        if(data.camprofile[i].fps.first.capa.indexOf(data.netstream.fps[i]) == -1){
          data.netstream.fps = $scope.replaceAt(data.netstream.fps, i, data.camprofile[i].fps.first.capa[0]);
        }
      }
    }

    $scope.setFPS = function(chs, fps) {
      //console.log("tmp: "+$scope.tmp_data);
      $scope.data.netstream.fps = $scope.replaceAt($scope.data.netstream.fps, chs, fps);
    }
    $scope.replaceAt = function(str, index, character){
      return str.substring(0, index) + character + str.substring(index+character.length);
    }
    $scope.streamControl = function() {
      return !$scope.data.netstream.enable_stream_contr;
    }

  });
