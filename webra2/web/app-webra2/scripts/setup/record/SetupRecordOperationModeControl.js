'use strict';

angular.module('webra.serup.record.operation', [
  ])
  .controller('SetupRecordOperationModeCtrl', function ($scope, $modal, $log, recordParserModule, infoModule, languageModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      //console.log("init View Controller - Record Operation Mode");
      $scope.conf_mode = $scope.data.rec_mode;
      $scope.pre = $scope.data.pre_rec_time;
      $scope.post = $scope.data.post_rec_time;
      $scope.sched = $scope.data.sched_mode;
      $scope.auto_conf = $scope.data.auto_config;
      
      $scope.init_data(data);
      $scope.origData = angular.copy(data);

      $scope.option_onoff = new Array();
      $scope.option_onoff.push({ "val" : 0, "name":languageModule.getString("OFF")});
      $scope.option_onoff.push({ "val" : 1, "name":languageModule.getString("ON")});

      $scope.pageInit($scope.data);
    };
    $scope.init_data = function(data){
      for(var i = 0; i < $scope.MaxChannel; i++){
        for(var j = 0; j < data.camprofile[i].resol.capa.length; j++){
          if(data.camprofile[i].resol.capa.indexOf(data.automotion.size[i]) == -1){
            data.automotion.size = $scope.replaceAt(data.automotion.size, i, data.camprofile[i].resol.capa[0]);
          }
          if(data.camprofile[i].resol.capa.indexOf(data.autoalarm.size[i]) == -1){
            data.autoalarm.size = $scope.replaceAt(data.autoalarm.size, i, data.camprofile[i].resol.capa[0]);
          }
          if(data.camprofile[i].resol.capa.indexOf(data.automotionalarm.size[i]) == -1){
            data.automotionalarm.size = $scope.replaceAt(data.automotionalarm.size, i, data.camprofile[i].resol.capa[0]);
          }
          if(data.camprofile[i].resol.capa.indexOf(data.automintens_normal.size[i]) == -1){
            data.automintens_normal.size = $scope.replaceAt(data.automintens_normal.size, i, data.camprofile[i].resol.capa[data.camprofile[i].resol.capa.length-1]);
          }
          if(data.camprofile[i].resol.capa.indexOf(data.automintens_motion.size[i]) == -1){
            data.automintens_motion.size = $scope.replaceAt(data.automintens_motion.size, i, data.camprofile[i].resol.capa[0]);
          }
          if(data.camprofile[i].resol.capa.indexOf(data.autoaintens_normal.size[i]) == -1){
            data.autoaintens_normal.size = $scope.replaceAt(data.autoaintens_normal.size, i, data.camprofile[i].resol.capa[data.camprofile[i].resol.capa.length-1]);
          }
          if(data.camprofile[i].resol.capa.indexOf(data.autoaintens_motion.size[i]) == -1){
            data.autoaintens_motion.size = $scope.replaceAt(data.autoaintens_motion.size, i, data.camprofile[i].resol.capa[0]);
          }
          if(data.camprofile[i].resol.capa.indexOf(data.automaintens_normal.size[i]) == -1){
            data.automaintens_normal.size = $scope.replaceAt(data.automaintens_normal.size, i, data.camprofile[i].resol.capa[data.camprofile[i].resol.capa.length-1]);
          }
          if(data.camprofile[i].resol.capa.indexOf(data.automaintens_motion.size[i]) == -1){
            data.automaintens_motion.size = $scope.replaceAt(data.automaintens_motion.size, i, data.camprofile[i].resol.capa[0]);
          }

          if(data.camprofile[i].fps.first.capa.indexOf(data.automotion.fps[i]) == -1){
            data.automotion.fps = $scope.replaceAt(data.automotion.fps, i, data.camprofile[i].fps.first.capa[0]);
          }
          if(data.camprofile[i].fps.first.capa.indexOf(data.autoalarm.fps[i]) == -1){
            data.autoalarm.fps = $scope.replaceAt(data.autoalarm.fps, i, data.camprofile[i].fps.first.capa[0]);
          }
          if(data.camprofile[i].fps.first.capa.indexOf(data.automotionalarm.fps[i]) == -1){
            data.automotionalarm.fps = $scope.replaceAt(data.automotionalarm.fps, i, data.camprofile[i].fps.first.capa[0]);
          }
          if(data.camprofile[i].fps.first.capa.indexOf(data.automintens_normal.fps[i]) == -1){
            data.automintens_normal.fps = $scope.replaceAt(data.automintens_normal.fps, i, data.camprofile[i].fps.first.capa[data.camprofile[i].fps.first.capa.length-1]);
          }
          if(data.camprofile[i].fps.first.capa.indexOf(data.automintens_motion.fps[i]) == -1){
            data.automintens_motion.fps = $scope.replaceAt(data.automintens_motion.fps, i, data.camprofile[i].fps.first.capa[0]);
          }
          if(data.camprofile[i].fps.first.capa.indexOf(data.autoaintens_normal.fps[i]) == -1){
            data.autoaintens_normal.fps = $scope.replaceAt(data.autoaintens_normal.fps, i, data.camprofile[i].fps.first.capa[data.camprofile[i].fps.first.capa.length-1]);
          }
          if(data.camprofile[i].fps.first.capa.indexOf(data.autoaintens_motion.fps[i]) == -1){
            data.autoaintens_motion.fps = $scope.replaceAt(data.autoaintens_motion.fps, i, data.camprofile[i].fps.first.capa[0]);
          }
          if(data.camprofile[i].fps.first.capa.indexOf(data.automaintens_normal.fps[i]) == -1){
            data.automaintens_normal.fps = $scope.replaceAt(data.automaintens_normal.fps, i, data.camprofile[i].fps.first.capa[data.camprofile[i].fps.first.capa.length-1]);
          }
          if(data.camprofile[i].fps.first.capa.indexOf(data.automaintens_motion.fps[i]) == -1){
            data.automaintens_motion.fps = $scope.replaceAt(data.automaintens_motion.fps, i, data.camprofile[i].fps.first.capa[0]);
          }

          if(data.camprofile[i].fps.second.capa.indexOf(data.automotion.fps[i]) == -1){
            data.automotion.fps = $scope.replaceAt(data.automotion.fps, i, data.camprofile[i].fps.second.capa[0]);
          }
          if(data.camprofile[i].fps.second.capa.indexOf(data.autoalarm.fps[i]) == -1){
            data.autoalarm.fps = $scope.replaceAt(data.autoalarm.fps, i, data.camprofile[i].fps.second.capa[0]);
          }
          if(data.camprofile[i].fps.second.capa.indexOf(data.automotionalarm.fps[i]) == -1){
            data.automotionalarm.fps = $scope.replaceAt(data.automotionalarm.fps, i, data.camprofile[i].fps.second.capa[0]);
          }
          if(data.camprofile[i].fps.second.capa.indexOf(data.automintens_normal.fps[i]) == -1){
            data.automintens_normal.fps = $scope.replaceAt(data.automintens_normal.fps, i, data.camprofile[i].fps.second.capa[data.camprofile[i].fps.second.capa.length-1]);
          }
          if(data.camprofile[i].fps.second.capa.indexOf(data.automintens_motion.fps[i]) == -1){
            data.automintens_motion.fps = $scope.replaceAt(data.automintens_motion.fps, i, data.camprofile[i].fps.second.capa[0]);
          }
          if(data.camprofile[i].fps.second.capa.indexOf(data.autoaintens_normal.fps[i]) == -1){
            data.autoaintens_normal.fps = $scope.replaceAt(data.autoaintens_normal.fps, i, data.camprofile[i].fps.second.capa[data.camprofile[i].fps.second.capa.length-1]);
          }
          if(data.camprofile[i].fps.second.capa.indexOf(data.autoaintens_motion.fps[i]) == -1){
            data.autoaintens_motion.fps = $scope.replaceAt(data.autoaintens_motion.fps, i, data.camprofile[i].fps.second.capa[0]);
          }
          if(data.camprofile[i].fps.second.capa.indexOf(data.automaintens_normal.fps[i]) == -1){
            data.automaintens_normal.fps = $scope.replaceAt(data.automaintens_normal.fps, i, data.camprofile[i].fps.second.capa[data.camprofile[i].fps.second.capa.length-1]);
          }
          if(data.camprofile[i].fps.second.capa.indexOf(data.automaintens_motion.fps[i]) == -1){
            data.automaintens_motion.fps = $scope.replaceAt(data.automaintens_motion.fps, i, data.camprofile[i].fps.second.capa[0]);
          }
          
        }
      }
    }

    $scope.replaceAt = function(str, index, character){
      return str.substring(0, index) + character + str.substring(index+character.length);
    }

    $scope.data.rec_mode = $scope.conf_mode;
    var maxch = $scope.MaxChannel;
    $scope.chs = new Array($scope.MaxChannel);
    $scope.quals = [
        {value: 'A', name: 'HIGHEST'},
        {value: 'B', name: 'HIGH'},
        {value: 'C', name: 'STANDARD'},
        {value: 'D', name: 'LOW'},
        {value: 'E', name: 'LOWEST'}
    ];
    $scope.Wquals = [
        {value: 'A', name: 'HIGHEST'},
        {value: 'B', name: 'HIGH'},
        {value: 'C', name: 'STANDARD'},
        {value: 'D', name: 'LOW'},
        {value: 'E', name: 'LOWEST'}
    ];
    $scope.pres = [
        {value: 0, name: '0 SEC'},
        {value: 1, name: '1 SEC'},
        {value: 2, name: '2 SEC'},
        {value: 3, name: '3 SEC'},
        {value: 4, name: '4 SEC'},
        {value: 5, name: '5 SEC'},
        {value: 10, name: '10 SEC'},
        {value: 15, name: '15 SEC'}
    ];
    $scope.posts = [
        {value: 5, name: '5 SEC'},
        {value: 10, name: '10 SEC'},
        {value: 15, name: '15 SEC'},
        {value: 20, name: '20 SEC'},
        {value: 30, name: '30 SEC'},
        {value: 60, name: '60 SEC'},
        {value: 120, name: '120 SEC'},
        {value: 180, name: '180 SEC'}
    ];

    //--auto finish--
    $scope.times = [
      {value: 0, name: 'MANUAL'},
      {value: 60, name: '1 MIN'},
      {value: 300, name: '5 MIN'},
      {value: 600, name: '10 MIN'},
      {value: 1200, name: '20 MIN'},
      {value: 1800, name: '30 MIN'},
      {value: 2400, name: '40 MIN'},
      {value: 3000, name: '50 MIN'},
      {value: 3600, name: '60 MIN'}
    ];
    $scope.changeMode = function(num){
    	$scope.data.rec_mode = num;
    }
    $scope.changeSchedule = function(num){
    	$scope.data.sched_mode = num;
    }
    $scope.pre_rec = function() {
    	$scope.data.pre_rec_time = $scope.pre;
    }
    $scope.post_rec = function() {
    	$scope.data.post_rec_time = $scope.post;
    }
    $scope.setPanic = function(val) {
      $scope.data.rec_panic_time = val;
    }
    var init_modal = function(url, ctrl, size) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        scope: $scope,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true
      })

      return modalInstance;
    };

    $scope.modal_open = function (name) {
      var modalInstance;
      switch(name) {
        case 'motion':
          modalInstance = init_modal('views/modal/motion.html', 'motionCtrl', 'lg');
          break;
        case 'alarm':
          modalInstance = init_modal('views/modal/alarm.html', 'alarmCtrl', 'lg');
          break;
        case 'motionAlarm':
          modalInstance = init_modal('views/modal/motionAlarm.html', 'motionAlarmCtrl', 'lg');
          break;
        case 'intensiveMotion':
          modalInstance = init_modal('views/modal/intensiveMotion.html', 'intensiveMotionCtrl', 'lg');
          break;
        case 'intensiveAlarm':
          modalInstance = init_modal('views/modal/intensiveAlarm.html', 'intensiveAlarmCtrl', 'lg');
          break;
        case 'intensiveMotionAlarm':
          modalInstance = init_modal('views/modal/intensiveMotionAlarm.html', 'intensiveMotionAlarmCtrl', 'lg');
          break;
        default :
          return;
          break;
      }

      modalInstance.result.then(function (selectedItem) {
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };
  })
.controller('motionCtrl', function ($scope, $modalInstance, recordParserModule, infoModule) {
  //console.log("automotion :"+$scope.data.automotion.size);
  //console.log("automotion :"+$scope.data.automotion.fps);
  $scope.init_current = function(){
    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.current_resol[i] = $scope.data.automotion.size[i];
      $scope.current_fps[i] = $scope.data.automotion.fps[i];
    }
  }
  $scope.video_type = infoModule.videotype;
  $scope.resol_option = new Array($scope.MaxChannel);
  $scope.fps_option = new Array($scope.MaxChannel);
  $scope.channels = new Array($scope.MaxChannel);
  $scope.current_resol = new Array($scope.MaxChannel);
  $scope.current_fps = new Array($scope.MaxChannel);
  
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.channels[i] = {
      resol: '',
      fps: ''
    };
    
    $scope.resol_option[i] = new Array($scope.channels[i].resol.length);
    $scope.fps_option[i] = new Array($scope.channels[i].fps.length);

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
    $scope.init_current();
  }

  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      quality:'',
      audio:''
    };
  }
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      quality : $scope.data.automotion.quality[i],
      audio : parseInt($scope.data.automotion.audio[i]),
      title: infoModule.getCameraTitle()["name"+i]
    }
  }
  
  $scope.pre = $scope.data.pre_rec_time;
  $scope.post = $scope.data.post_rec_time;
  $scope.data.auto_config = 1;

  $scope.replaceAt = function(str, index, character){
    return str.substring(0, index) + character + str.substring(index+character.length);
  }
  $scope.setSize = function(chs, size) {
    //console.log(size);
    $scope.data.automotion.size = $scope.replaceAt($scope.data.automotion.size, chs, size);
  }
  $scope.setFPS = function(chs, fps) {
    $scope.data.automotion.fps = $scope.replaceAt($scope.data.automotion.fps, chs, fps);
  }
  
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    var string_quality = "";
    var string_audio = "";
    for(var i = 0; i < $scope.MaxChannel; i++){
      string_quality += $scope.chs[i].quality;
      string_audio += $scope.chs[i].audio;
    }
    for(var i = 0; i < 32-($scope.MaxChannel); i++){
      string_quality += 'A';
      string_audio += 0;
    }
    $scope.data.automotion.quality = string_quality;
    $scope.data.automotion.audio = string_audio;
    $scope.data.pre_rec_time = $scope.pre;
  	$scope.data.post_rec_time = $scope.post;
    $modalInstance.close();
  };

})
.controller('alarmCtrl', function ($scope, $modalInstance, recordParserModule, infoModule) {
  //console.log("automotion :"+$scope.data.autoalarm.size);
  //console.log("automotion :"+$scope.data.autoalarm.fps);
  $scope.init_current = function(){
    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.current_resol[i] = $scope.data.autoalarm.size[i];
      $scope.current_fps[i] = $scope.data.autoalarm.fps[i];
    }
  }
  $scope.video_type = infoModule.videotype;
  $scope.resol_option = new Array($scope.MaxChannel);
  $scope.fps_option = new Array($scope.MaxChannel);
  $scope.channels = new Array($scope.MaxChannel);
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
    $scope.init_current();
  }
  $scope.replaceAt = function(str, index, character){
    return str.substring(0, index) + character + str.substring(index+character.length);
  }
  $scope.setSize = function(chs, size) {
    $scope.data.autoalarm.size = $scope.replaceAt($scope.data.autoalarm.size, chs, size);
    //console.log($scope.data.autoalarm.size);
  }
  $scope.setFPS = function(chs, fps) {
    $scope.data.autoalarm.fps = $scope.replaceAt($scope.data.autoalarm.fps, chs, fps);
    //console.log($scope.data.autoalarm.fps);
  }
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    var string_quality = "";
    var string_audio = "";
    for(var i = 0; i < $scope.MaxChannel; i++){
      string_quality += $scope.chs[i].quality;
      string_audio += $scope.chs[i].audio;
    }
    for(var i = 0; i < 32-($scope.MaxChannel); i++){
      string_quality += 'A';
      string_audio += 0;
    }
    $scope.data.autoalarm.quality = string_quality;
    $scope.data.autoalarm.audio = string_audio;
    $scope.data.pre_rec_time = $scope.pre;
  	$scope.data.post_rec_time = $scope.post;
    $modalInstance.close();
  };
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      quality:'',
      audio:''
    };
  }
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      quality : $scope.data.autoalarm.quality[i],
      audio : parseInt($scope.data.autoalarm.audio[i]),
      title: infoModule.getCameraTitle()["name"+i]
    }
  }
  $scope.pre = $scope.data.pre_rec_time;
  $scope.post = $scope.data.post_rec_time;
  $scope.data.auto_config = 2;

})
.controller('motionAlarmCtrl', function ($scope, $modalInstance, recordParserModule, infoModule) {
  //console.log("automotion :"+$scope.data.automotionalarm.size);
  //console.log("automotion :"+$scope.data.automotionalarm.fps);
  $scope.init_current = function(){
    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.current_resol[i] = $scope.data.automotionalarm.size[i];
      $scope.current_fps[i] = $scope.data.automotionalarm.fps[i];
    }
  }
  $scope.video_type = infoModule.videotype;
  $scope.resol_option = new Array($scope.MaxChannel);
  $scope.fps_option = new Array($scope.MaxChannel);
  $scope.channels = new Array($scope.MaxChannel);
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
    $scope.init_current();
  }
  $scope.replaceAt = function(str, index, character){
    return str.substring(0, index) + character + str.substring(index+character.length);
  }
  $scope.setSize = function(chs, size) {
    $scope.data.automotionalarm.size = $scope.replaceAt($scope.data.automotionalarm.size, chs, size);
    //console.log($scope.data.automotionalarm.size);
  }
  $scope.setFPS = function(chs, fps) {
    $scope.data.automotionalarm.fps = $scope.replaceAt($scope.data.automotionalarm.fps, chs, fps);
    //console.log($scope.data.automotionalarm.fps);
  }
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    var string_quality = "";
    var string_audio = "";
    for(var i = 0; i < $scope.MaxChannel; i++){
      string_quality += $scope.chs[i].quality;
      string_audio += $scope.chs[i].audio;
    }
    for(var i = 0; i < 32-($scope.MaxChannel); i++){
      string_quality += 'A';
      string_audio += 0;
    }
    $scope.data.automotionalarm.quality = string_quality;
    $scope.data.automotionalarm.audio = string_audio;
    $scope.data.pre_rec_time = $scope.pre;
  	$scope.data.post_rec_time = $scope.post;
    $modalInstance.close();
  };
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      quality:'',
      audio:''
    };
  }
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      quality : $scope.data.automotionalarm.quality[i],
      audio : parseInt($scope.data.automotionalarm.audio[i]),
      title: infoModule.getCameraTitle()["name"+i]
    }
  }
  $scope.pre = $scope.data.pre_rec_time;
  $scope.post = $scope.data.post_rec_time;
  $scope.data.auto_config = 3;

})
.controller('intensiveMotionCtrl', function ($scope, $modalInstance, recordParserModule, infoModule) {
  //console.log("automotion :"+$scope.data.automintens_normal.size);
  //console.log("automotion :"+$scope.data.automintens_motion.size);
  //console.log("automotion :"+$scope.data.automintens_normal.fps);
  //console.log("automotion :"+$scope.data.automintens_motion.fps);
  $scope.init_current = function(){
    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.current_resol_normal[i] = $scope.data.automintens_normal.size[i];
      $scope.current_fps_normal[i] = $scope.data.automintens_normal.fps[i];
      $scope.current_resol_motion[i] = $scope.data.automintens_motion.size[i];
      $scope.current_fps_motion[i] = $scope.data.automintens_motion.fps[i];
    }
  }
  $scope.video_type = infoModule.videotype;
  $scope.resol_option_normal = new Array($scope.MaxChannel);
  $scope.fps_option_normal = new Array($scope.MaxChannel);
  $scope.resol_option_motion = new Array($scope.MaxChannel);
  $scope.fps_option_motion = new Array($scope.MaxChannel);
  $scope.channels = new Array($scope.MaxChannel);
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.channels[i] = {
      resol_normal: '',
      fps_normal: '',
      resol_motion: '',
      fps_motion: ''
    }
  }
  for(var i = 0; i < $scope.MaxChannel; i++){
    $scope.resol_option_normal[i] = new Array($scope.channels[i].resol_normal.length);
    $scope.fps_option_normal[i] = new Array($scope.channels[i].fps_normal.length);
    $scope.resol_option_motion[i] = new Array($scope.channels[i].resol_motion.length);
    $scope.fps_option_motion[i] = new Array($scope.channels[i].fps_motion.length);
  }
  $scope.current_resol_normal = new Array($scope.MaxChannel);
  $scope.current_fps_normal = new Array($scope.MaxChannel);
  $scope.current_resol_motion = new Array($scope.MaxChannel);
  $scope.current_fps_motion = new Array($scope.MaxChannel);
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.channels[i].resol_normal = $scope.data.camprofile[i].resol.capa;
    $scope.channels[i].fps_normal = $scope.data.camprofile[i].fps.first.capa;
    $scope.channels[i].resol_motion = $scope.data.camprofile[i].resol.capa;
    $scope.channels[i].fps_motion = $scope.data.camprofile[i].fps.first.capa;
    for(var j = 0; j < $scope.channels[i].resol_normal.length; j++){
      $scope.resol_option_normal[i][j] = {
        val: $scope.data.camprofile[i].resol.capa[j],
        name: recordParserModule.parseResol($scope.channels[i].resol_normal.charAt(j))
      }
      $scope.resol_option_motion[i][j] = {
        val: $scope.data.camprofile[i].resol.capa[j],
        name: recordParserModule.parseResol($scope.channels[i].resol_motion.charAt(j))
      }
    }
    for(var j = 0; j < $scope.channels[i].fps_normal.length; j++){
      $scope.fps_option_normal[i][j] = {
        val: $scope.data.camprofile[i].fps.first.capa[j],
        name: recordParserModule.parseFPStoSymbol($scope.channels[i].fps_normal.charAt(j), $scope.video_type)
      }
      $scope.fps_option_motion[i][j] = {
        val: $scope.data.camprofile[i].fps.first.capa[j],
        name: recordParserModule.parseFPStoSymbol($scope.channels[i].fps_motion.charAt(j), $scope.video_type)
      }
    }
    $scope.init_current();
  }
  $scope.replaceAt = function(str, index, character){
    return str.substring(0, index) + character + str.substring(index+character.length);
  }
  $scope.setSize = function(chs, size, type) {
    if(type == "normal") {
      $scope.data.automintens_normal.size = $scope.replaceAt($scope.data.automintens_normal.size, chs, size);
    } else if(type == "event") {
      $scope.data.automintens_motion.size = $scope.replaceAt($scope.data.automintens_motion.size, chs, size);
    }
    //console.log($scope.data.automintens_normal.size);
  }
  $scope.setFPS = function(chs, fps, type) {
    if(type == "normal") {
      $scope.data.automintens_normal.fps = $scope.replaceAt($scope.data.automintens_normal.fps, chs, fps);
    } else if(type == "event") {
      $scope.data.automintens_motion.fps = $scope.replaceAt($scope.data.automintens_motion.fps, chs, fps);
    }
    //console.log($scope.data.automintens_normal.fps);
  }
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    var string_normal_quality = "";
    var string_motion_quality = "";
    var string_audio = "";
    for(var i = 0; i < $scope.MaxChannel; i++){
      string_normal_quality += $scope.chs[i].normal_quality;
      string_motion_quality += $scope.chs[i].motion_quality;
      string_audio += $scope.chs[i].intensive_audio;
    }
    for(var i = 0; i < 32-($scope.MaxChannel); i++){
      string_normal_quality += 'A';
      string_motion_quality += 'A';
      string_audio += 0;
    }
    $scope.data.automintens_normal.quality = string_normal_quality;
    $scope.data.automintens_motion.quality = string_motion_quality;
    $scope.data.automintens_audio = string_audio;
    $scope.data.pre_rec_time = $scope.pre;
  	$scope.data.post_rec_time = $scope.post;
    $modalInstance.close();
  };

  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      normal_quality:'',
      motion_quality:'',
      intensive_audio:''
    };
  }
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      normal_quality : $scope.data.automintens_normal.quality[i],
      motion_quality : $scope.data.automintens_motion.quality[i],
      intensive_audio : parseInt($scope.data.automintens_audio[i]),
      title: infoModule.getCameraTitle()["name"+i]
    }
  }

  $scope.pre = $scope.data.pre_rec_time;
  $scope.post = $scope.data.post_rec_time;
  $scope.data.auto_config = 4;

})
.controller('intensiveAlarmCtrl', function ($scope, $modalInstance, recordParserModule, infoModule) {
  //console.log("automotion :"+$scope.data.autoaintens_normal.size);
  //console.log("automotion :"+$scope.data.autoaintens_motion.size);
  //console.log("automotion :"+$scope.data.autoaintens_normal.fps);
  //console.log("automotion :"+$scope.data.autoaintens_motion.fps);
  $scope.init_current = function(){
    for(var i = 0; i < $scope.MaxChannel; i++){
      if (infoModule.getVendorName() == 'ZICOM')
        $scope.current_resol_normal[i] = $scope.data.autoaintens_motion.size[i];
      else
        $scope.current_resol_normal[i] = $scope.data.autoaintens_normal.size[i];
      
      $scope.current_fps_normal[i] = $scope.data.autoaintens_normal.fps[i];
      $scope.current_resol_motion[i] = $scope.data.autoaintens_motion.size[i];
      $scope.current_fps_motion[i] = $scope.data.autoaintens_motion.fps[i];
    }
  }
  $scope.video_type = infoModule.videotype;
  $scope.resol_option_normal = new Array($scope.MaxChannel);
  $scope.fps_option_normal = new Array($scope.MaxChannel);
  $scope.resol_option_motion = new Array($scope.MaxChannel);
  $scope.fps_option_motion = new Array($scope.MaxChannel);
  $scope.channels = new Array($scope.MaxChannel);
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.channels[i] = {
      resol_normal: '',
      fps_normal: '',
      resol_motion: '',
      fps_motion: ''
    }
  }
  for(var i = 0; i < $scope.MaxChannel; i++){
    $scope.resol_option_normal[i] = new Array($scope.channels[i].resol_normal.length);
    $scope.fps_option_normal[i] = new Array($scope.channels[i].fps_normal.length);
    $scope.resol_option_motion[i] = new Array($scope.channels[i].resol_motion.length);
    $scope.fps_option_motion[i] = new Array($scope.channels[i].fps_motion.length);
  }
  $scope.current_resol_normal = new Array($scope.MaxChannel);
  $scope.current_fps_normal = new Array($scope.MaxChannel);
  $scope.current_resol_motion = new Array($scope.MaxChannel);
  $scope.current_fps_motion = new Array($scope.MaxChannel);
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.channels[i].resol_normal = $scope.data.camprofile[i].resol.capa;
    $scope.channels[i].fps_normal = $scope.data.camprofile[i].fps.first.capa;
    $scope.channels[i].resol_motion = $scope.data.camprofile[i].resol.capa;
    $scope.channels[i].fps_motion = $scope.data.camprofile[i].fps.first.capa;
    for(var j = 0; j < $scope.channels[i].resol_normal.length; j++){
      $scope.resol_option_normal[i][j] = {
        val: $scope.data.camprofile[i].resol.capa[j],
        name: recordParserModule.parseResol($scope.channels[i].resol_normal.charAt(j))
      }
      $scope.resol_option_motion[i][j] = {
        val: $scope.data.camprofile[i].resol.capa[j],
        name: recordParserModule.parseResol($scope.channels[i].resol_motion.charAt(j))
      }
    }
    for(var j = 0; j < $scope.channels[i].fps_normal.length; j++){
      $scope.fps_option_normal[i][j] = {
        val: $scope.data.camprofile[i].fps.first.capa[j],
        name: recordParserModule.parseFPStoSymbol($scope.channels[i].fps_normal.charAt(j), $scope.video_type)
      }
      $scope.fps_option_motion[i][j] = {
        val: $scope.data.camprofile[i].fps.first.capa[j],
        name: recordParserModule.parseFPStoSymbol($scope.channels[i].fps_motion.charAt(j), $scope.video_type)
      }
    }
    $scope.init_current();
  }
  $scope.replaceAt = function(str, index, character){
    return str.substring(0, index) + character + str.substring(index+character.length);
  }
  $scope.setSize = function(chs, size, type) {
    if(type == "normal") {
      $scope.data.autoaintens_normal.size = $scope.replaceAt($scope.data.autoaintens_normal.size, chs, size);
    } else if(type == "event") {
      $scope.data.autoaintens_motion.size = $scope.replaceAt($scope.data.autoaintens_motion.size, chs, size);
    }
    //console.log($scope.data.autoaintens_normal.size);
  }
  $scope.setFPS = function(chs, fps, type) {
    if(type == "normal") {
      $scope.data.autoaintens_normal.fps = $scope.replaceAt($scope.data.autoaintens_normal.fps, chs, fps);
    } else if(type == "event") {
      $scope.data.autoaintens_motion.fps = $scope.replaceAt($scope.data.autoaintens_motion.fps, chs, fps);
    }
    //console.log($scope.data.autoaintens_normal.fps);
  }
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    var string_normal_fps = "";
    var string_normal_quality = "";
    var string_motion_fps = "";
    var string_motion_quality = "";
    var string_audio = "";
    for(var i = 0; i < $scope.MaxChannel; i++){
      string_normal_quality += $scope.chs[i].normal_quality;
      string_motion_quality += $scope.chs[i].motion_quality;
      string_audio += $scope.chs[i].intensive_audio;
    }
    for(var i = 0; i < 32-($scope.MaxChannel); i++){
      string_normal_quality += 'A';
      string_motion_quality += 'A';
      string_audio += 0;
    }
    $scope.data.autoaintens_normal.quality = string_normal_quality;
    $scope.data.autoaintens_motion.quality = string_motion_quality;
    $scope.data.autoaintens_audio = string_audio;
    $scope.data.pre_rec_time = $scope.pre;
  	$scope.data.post_rec_time = $scope.post;
    $modalInstance.close();
  };
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      normal_quality:'',
      motion_quality:'',
      intensive_audio:''
    };
  }
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      normal_quality : $scope.data.autoaintens_normal.quality[i],
      motion_quality : $scope.data.autoaintens_motion.quality[i],
      intensive_audio : parseInt($scope.data.autoaintens_audio[i]),
      title: infoModule.getCameraTitle()["name"+i]
    }
  }
  $scope.pre = $scope.data.pre_rec_time;
  $scope.post = $scope.data.post_rec_time;
  $scope.data.auto_config = 5;

})
.controller('intensiveMotionAlarmCtrl', function ($scope, $modalInstance, recordParserModule, infoModule) {
  //console.log("automotion :"+$scope.data.automaintens_normal.size);
  //console.log("automotion :"+$scope.data.automaintens_motion.size);
  //console.log("automotion :"+$scope.data.automaintens_normal.fps);
  //console.log("automotion :"+$scope.data.automaintens_motion.fps);
  $scope.init_current = function(){
    for(var i = 0; i < $scope.MaxChannel; i++){
      $scope.current_resol_normal[i] = $scope.data.automaintens_normal.size[i];
      $scope.current_fps_normal[i] = $scope.data.automaintens_normal.fps[i];
      $scope.current_resol_motion[i] = $scope.data.automaintens_motion.size[i];
      $scope.current_fps_motion[i] = $scope.data.automaintens_motion.fps[i];
    }
  }
  $scope.video_type = infoModule.videotype;
  $scope.resol_option_normal = new Array($scope.MaxChannel);
  $scope.fps_option_normal = new Array($scope.MaxChannel);
  $scope.resol_option_motion = new Array($scope.MaxChannel);
  $scope.fps_option_motion = new Array($scope.MaxChannel);
  $scope.channels = new Array($scope.MaxChannel);
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.channels[i] = {
      resol_normal: '',
      fps_normal: '',
      resol_motion: '',
      fps_motion: ''
    }
  }
  for(var i = 0; i < $scope.MaxChannel; i++){
    $scope.resol_option_normal[i] = new Array($scope.channels[i].resol_normal.length);
    $scope.fps_option_normal[i] = new Array($scope.channels[i].fps_normal.length);
    $scope.resol_option_motion[i] = new Array($scope.channels[i].resol_motion.length);
    $scope.fps_option_motion[i] = new Array($scope.channels[i].fps_motion.length);
  }
  $scope.current_resol_normal = new Array($scope.MaxChannel);
  $scope.current_fps_normal = new Array($scope.MaxChannel);
  $scope.current_resol_motion = new Array($scope.MaxChannel);
  $scope.current_fps_motion = new Array($scope.MaxChannel);
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.channels[i].resol_normal = $scope.data.camprofile[i].resol.capa;
    $scope.channels[i].fps_normal = $scope.data.camprofile[i].fps.first.capa;
    $scope.channels[i].resol_motion = $scope.data.camprofile[i].resol.capa;
    $scope.channels[i].fps_motion = $scope.data.camprofile[i].fps.first.capa;
    for(var j = 0; j < $scope.channels[i].resol_normal.length; j++){
      $scope.resol_option_normal[i][j] = {
        val: $scope.data.camprofile[i].resol.capa[j],
        name: recordParserModule.parseResol($scope.channels[i].resol_normal.charAt(j))
      }
      $scope.resol_option_motion[i][j] = {
        val: $scope.data.camprofile[i].resol.capa[j],
        name: recordParserModule.parseResol($scope.channels[i].resol_motion.charAt(j))
      }
    }
    for(var j = 0; j < $scope.channels[i].fps_normal.length; j++){
      $scope.fps_option_normal[i][j] = {
        val: $scope.data.camprofile[i].fps.first.capa[j],
        name: recordParserModule.parseFPStoSymbol($scope.channels[i].fps_normal.charAt(j), $scope.video_type)
      }
      $scope.fps_option_motion[i][j] = {
        val: $scope.data.camprofile[i].fps.first.capa[j],
        name: recordParserModule.parseFPStoSymbol($scope.channels[i].fps_motion.charAt(j), $scope.video_type)
      }
    }
    $scope.init_current();
  }
  $scope.replaceAt = function(str, index, character){
    return str.substring(0, index) + character + str.substring(index+character.length);
  }
  $scope.setSize = function(chs, size, type) {
    if(type == "normal") {
      $scope.data.automaintens_normal.size = $scope.replaceAt($scope.data.automaintens_normal.size, chs, size);
    } else if(type == "event") {
      $scope.data.automaintens_motion.size = $scope.replaceAt($scope.data.automaintens_motion.size, chs, size);
    }
    //console.log($scope.data.automaintens_normal.size);
  }
  $scope.setFPS = function(chs, fps, type) {
    if(type == "normal") {
      $scope.data.automaintens_normal.fps = $scope.replaceAt($scope.data.automaintens_normal.fps, chs, fps);
    } else if(type == "event") {
      $scope.data.automaintens_motion.fps = $scope.replaceAt($scope.data.automaintens_motion.fps, chs, fps);
    }
    //console.log($scope.data.automaintens_normal.fps);
  }
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };

  $scope.ok = function () {
    var string_normal_quality = "";
    var string_motion_quality = "";
    var string_audio = "";
    for(var i = 0; i < $scope.MaxChannel; i++){
      string_normal_quality += $scope.chs[i].normal_quality;
      string_motion_quality += $scope.chs[i].motion_quality;
      string_audio += $scope.chs[i].intensive_audio;
    }
    for(var i = 0; i < 32-($scope.MaxChannel); i++){
      string_normal_quality += 'A';
      string_motion_quality += 'A';
      string_audio += 0;
    }
    $scope.data.automaintens_normal.quality = string_normal_quality;
    $scope.data.automaintens_motion.quality = string_motion_quality;
    $scope.data.automaintens_audio = string_audio;
    $scope.data.pre_rec_time = $scope.pre;
  	$scope.data.post_rec_time = $scope.post;
    $modalInstance.close();
  };

  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      normal_quality:'',
      motion_quality:'',
      intensive_audio:''
    };
  }
  for(var i = 0; i < $scope.MaxChannel; i++) {
    $scope.chs[i] = {
      normal_quality : $scope.data.automaintens_normal.quality[i],
      motion_quality : $scope.data.automaintens_motion.quality[i],
      intensive_audio : parseInt($scope.data.automaintens_audio[i]),
      title: infoModule.getCameraTitle()["name"+i]
    }
  }
  $scope.pre = $scope.data.pre_rec_time;
  $scope.post = $scope.data.post_rec_time;
  $scope.data.auto_config = 6;

});