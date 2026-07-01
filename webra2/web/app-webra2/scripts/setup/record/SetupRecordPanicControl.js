'use strict';

angular.module('webra.setup.record.panic', [
    'webra.module.recordparser'
  ])
  .controller('SetupRecordPanicCtrl', function ($scope, recordParserModule, infoModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      //console.log("init View Controller - Record Panic");
      $scope.data_size = '';
      $scope.data_fps = '';
      $scope.data_quality = '';
      $scope.data_audio = '';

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
      
      $scope.init_data(data);
      $scope.origData = angular.copy(data);

      $scope.init_quality = new Array($scope.MaxChannel);
      $scope.init_audio = new Array($scope.MaxChannel);
      
      $scope.channels = new Array($scope.MaxChannel);
      $scope.resol_option = new Array($scope.MaxChannel);
      $scope.fps_option = new Array($scope.MaxChannel);

      for(var i = 0; i < $scope.MaxChannel * 24; i++){
        $scope.data_size += $scope.data.panic.size[i];
        $scope.data_fps += $scope.data.panic.fps[i];
        $scope.data_quality += $scope.data.panic.quality[i];
        $scope.data_audio += $scope.data.panic.audio[i];
      }

      for(var i = 0; i < $scope.MaxChannel; i++){
        $scope.chs[i].size += $scope.data_size[i];
        $scope.chs[i].fps += $scope.data_fps[i];
        $scope.chs[i].quality += $scope.data_quality[i];
        $scope.chs[i].audio += $scope.data_audio[i];
        $scope.chs[i].title = infoModule.getCameraTitle()["name"+i];
      }

      for(var j = 0; j < $scope.MaxChannel; j++){
        $scope.init_quality[j] = $scope.chs[j].quality[0];
        ////console.log(j+' : '+$scope.chs[j].quality[0]);
        $scope.init_audio[j] = $scope.chs[j].audio[0];
      }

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
      	$scope.current_resol[i] = $scope.data.panic.size[i];
        $scope.current_fps[i] = $scope.data.panic.fps[i];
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
      //console.log($scope.data.panic.quality);
      //console.log($scope.init_quality[15]);

      $scope.pageInit($scope.data);
    };

    $scope.init_data = function(data){
      for(var i = 0; i < $scope.MaxChannel; i++){
        if(data.camprofile[i].resol.capa.indexOf(data.panic.size[i]) == -1){
          data.panic.size = $scope.replaceAt(data.panic.size, i, data.camprofile[i].resol.capa[0]);
        }
        if(data.camprofile[i].fps.first.capa.indexOf(data.panic.fps[i]) == -1){
          data.panic.fps = $scope.replaceAt(data.panic.fps, i, data.camprofile[i].fps.first.capa[0]);
        }
      }
    }

    $scope.setSize = function(chs, size) {
      $scope.data.panic.size = $scope.replaceAt($scope.data.panic.size, chs, size);
    }

    $scope.setFPS = function(chs, fps) {
      $scope.data.panic.fps = $scope.replaceAt($scope.data.panic.fps, chs, fps);
    }

    $scope.setQuality = function(ch, data) {
      $scope.data.panic.quality = $scope.replaceAt($scope.data.panic.quality, ch, data);
    }

    $scope.setAudio = function(ch, data) {
      $scope.data.panic.audio = $scope.replaceAt($scope.data.panic.audio, ch, data);
    }

    $scope.replaceAt = function(str, index, character){
      return str.substring(0, index) + character + str.substring(index+character.length);
    }
  });
