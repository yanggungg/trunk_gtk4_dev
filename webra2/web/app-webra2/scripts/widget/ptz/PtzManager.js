'use strict';
// TODO.
// 나중에 위젯과 서비스를 분리 해야함.
angular.module('webra.widget.ptz.service', [
    'webra.widget.ptz.value',
    'webra.widget.player'
  ])
  .factory('ptzcontroller', [
                          '$rootScope',
                          '$http',
                          'new_api_url',
                          'old_api_url',
                          'old_cam_api_url',
                          'playerModule',
                          'browserModule',
    function ($rootScope, $http, new_api_url, old_api_url, old_cam_api_url, playerModule) {
    var _module = {};

    var _moveContinuous = false;

    var ptzcmd = {
        "PAN_LEFT" : 0,     // 0
        "PAN_RIGHT" : 1,
        "TILT_UP" : 2,
        "TILT_DOWN" : 3,
        "ZOOM_WIDE" : 4,
        "ZOOM_TELE" : 5,    // 5

        "PT_LEFT_UP" : 6,
        "PT_LEFT_DOWN" : 7,
        "PT_RIGHT_UP" : 8,
        "PT_RIGHT_DOWN" : 9,

        "IRIS_OPEN" : 10,      // 10
        "IRIS_CLOSE" : 11,
        "FOCUS_NEAR" : 12,
        "FOCUS_FAR" : 13,

        "STOP" : 14,           // 14

        "SET_PRESET" : 15,
        "CLEAR_PRESET" : 16,
        "GOTO_PRESET" : 17,
        "STOP_SWING" : 18,
        "SET_SWING" : 19,
        "RUN_SWING" : 20,
        "STOP_PATTERN" : 21,
        "SET_PATTERN" : 22,
        "RUN_PATTERN" : 23,

        "PAN_LEFT_CON" : 24,   //Continuous PTZ
        "PAN_RIGHT_CON" : 25,
        "TILT_UP_CON" : 26,
        "TILT_DOWN_CON" : 27,
        "ZOOM_WIDE_CON" : 28,
        "ZOOM_TELE_CON" : 29,

        "PT_LEFT_UP_CON" : 30,
        "PT_LEFT_DOWN_CON" : 31,
        "PT_RIGHT_UP_CON" : 32,
        "PT_RIGHT_DOWN_CON" : 33,

        "IRIS_OPEN_CON" : 34,
        "IRIS_CLOSE_CON" : 35,
        "FOCUS_NEAR_CON" : 36,
        "FOCUS_FAR_CON" : 37
    };

    var preset = {
      "HOME" : 241,
      "ONE_PUSH" : 240
    };

    _module.init = function() {
            ////console.log('%c init PTZ Controller ', 'font-size: 200%; background: #222; color: #bada55');
    };

    _module.PtzControl_con = function(ch, cmd, param1, param2) {
      // 바로 한번 시작해야하니깐.

      if(ptzcmd[cmd] != undefined) {
        ptz_httpRequest(ch, ptzcmd[cmd], param1, param2);

        if(ptzcmd[cmd] != ptzcmd["SET_PRESET"]){
          _moveContinuous = setInterval(function() {
            $rootScope.$apply(function() {
              ptz_httpRequest(ch, ptzcmd[cmd], param1, param2);
            });
          },500);
        }

      } else {
        // preset 같은 이벤트일때(홈, 오토포커스 같은거)
        // 한번만 실행하면 되기 때문에 absolute 방식으로 처리해야함.(한번 실행하고 끝)

        ptz_httpRequest(ch, ptzcmd[cmd], param1, param2);
      }

    };

    _module.PtzControl_stop = function(ch) {
      clearInterval(_moveContinuous);
      ////console.log("STOP");
      ptz_httpRequest(ch, ptzcmd["STOP"], 0, 0);
    };

    _module.PtzControl_absol = function(ch, cmd, param1, param2) {
      ////console.log("PtzControl_con");

      if(ptzcmd[cmd] != undefined) {
        ptz_httpRequest(ch, ptzcmd[cmd], param1, param2);
      } else {
        // preset 같은 이벤트일때(홈, 오토포커스 같은거)
        // 한번만 실행하면 되기 때문에 absolute 방식으로 처리해야함.(한번 실행하고 끝)

        ptz_httpRequest(ch, ptzcmd[cmd], param1, param2);
      }

    };

    var setActivexBuff = function(stop) {
      var ax = document.getElementById("ActivexPlayer");

      try {
        if(stop == false) {
          //// console.log("run");
          ax.SetAudioSync(false);
        } else {
          //// console.log("stop");
          ax.SetAudioSync(true);
        }
      } catch( NotIE ) {

      }
    };

    var ptz_httpRequest = function(ch, cmd, param1, param2) {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var method = "PUT";

      // TODO
      // Activex select channel API 확인할것.
      var channel = playerModule.GetChannel();

      if(channel != undefined) {
        ch = channel;
      }

      var params = {
        "ptz_control" : {
          "ch" : parseInt(ch),
          "cmd" : parseInt(cmd),
          "p0" : parseInt(param1),
          "p1" : parseInt(param2)
        }
      };

      if(parseInt(cmd) == 14) {
        setActivexBuff(true);
      } else {
        setActivexBuff(false);
      }

      var url = "/cgi-bin/webra.fcgi?ptz/controller"
                + "?" + timestamp + rand;

      //console.log( "get url : " + url );

      $http({method: method, url: url, cache:false, data: params}).
      success(function(data, status, headers, config) {
        //// console.log("success");
        //// console.log(data);
        // TODO PTZ control 연결 성공부인데.
        // 동작이후 처리할 부분이 있다면 이곳에서 관리해야함.
        // 뭘 할지 미정이라 비워둠.
        return true;
      }).
      error(function(data, status, headers, config) {
        //console.log("error");
        //console.log(data);
      });
    };

    $rootScope.$on('$locationChangeSuccess', function(event) {
      clearInterval(_moveContinuous);
    });

    return _module;
  }]);


// webra.widget.ptz value define
angular.module('webra.widget.ptz.value', [])
  .value('new_api_url', '/cgi-bin/webra.fcgi?')
  .value('old_api_url', '/cgi-bin/webra_fcgi.fcgi?')
  .value('old_cam_api_url', '/cgi-bin/action.fcgi?');


var PtzModule = angular.module('webra.widget.ptz.directive', []);

PtzModule.controller('PtzModuleController',
          [
          '$scope',
          'ptzcontroller',
          'httpModule',
          'infoModule',
          function($scope, ptzcontroller, httpModule, infoModule){
  // 정의
  $scope.channel = 0;
  $scope.pt_speed = 5;

  $scope.$on('player:changeChannel', function(event, data) {
    $scope.channel = parseInt(data);
  });

  $scope.$on('player:layout:changeChannel', function(event, data) {
    $scope.channel = parseInt(data);
    //// console.log("PTZ Change channel %d", $scope.channel);
  });

  $scope.$on('user:permission:ptz', function(event, data) {
    if(data){
      $scope.show_ptz_control = false;
    } else {
      $scope.show_ptz_control = true;
    }
  });

  $scope.run_preset = function() {
    //console.log("run preset : " + $scope.selectedPreset);

    var ch = $scope.channel;
    var cmd = "GOTO_PRESET";
    var param1 = $scope.selectedPreset;
    var param2 = 0;

    ptzcontroller.PtzControl_absol(ch, cmd, param1, param2);
  };

  $scope.set_preset = function() {
    //console.log("run preset : " + $scope.selectedPreset);

    var ch = $scope.channel;
    var cmd = "SET_PRESET";
    var param1 = $scope.selectedPreset;
    var param2 = 0;

    ptzcontroller.PtzControl_absol(ch, cmd, param1, param2);
  };


  var update_preset = function(data) {
    //update_tour(data);
    //var count = data.data.data.get_preset.cnt;

    $scope.preset_data = new Array();
    // var default_data = {
    //   "name" : "NONE",
    //   "number" : 0
    // }
    // $scope.preset_data.push(default_data);
    for(var i = 1 ; i <= 255 ; i++ ){
      var default_data = {
        "name" : i,
        "number" : i
      }
      $scope.preset_data.push(default_data);
    }

    $scope.selectedPreset = 1 ;

  };

  var fail_update_preset = function(data) {
    $scope.preset_data = new Array();
    var default_data = {
      "name" : "NONE",
      "number" : 0
    }
    $scope.preset_data.push(default_data);
    $scope.selectedPreset = 0 ;
    //// console.log(data);
  };

  $scope.run_tour = function(event) {
    var option = "";
    var timestamp = new Date().getTime();
    var params = {
    "run_tour" : {
      "ch" : $scope.channel,
      "cmd" : parseInt(event)
      }
    };

    var url = "ptz/tour";

    httpModule.put(url, params)
      .then(update_tour_data, fail_update_tour);
  };

  var update_tour_data = function() {
    if($scope.tour_status == 2){
      $scope.tour_status = 0;
    } else {
      $scope.tour_status = 2;
    }
  };

  var update_tour = function(data) {
    var tour_data = data.data.data.get_tour.tour;

    $scope.tour_status = parseInt(tour_data[$scope.channel].status);

    //console.log(tour_data[$scope.channel].status);
  };

  var fail_update_tour = function(data) {
    $scope.tour_status = 0;
  };

  //channel 정보가 갱신될때 ptz preset update
  $scope.$watchCollection('channel', function() {
    var status = infoModule.getCameraStatus();
    if(status != undefined && status[$scope.channel] == 0) {
      update_preset(null);
      //var option = "";
      //var timestamp = new Date().getTime();
      //var params = {
      //  "get_preset" : {
      //    "ch" : $scope.channel
      //  }
      //}
      //var url = "ptz/preset";

      //httpModule.post(url, params)
      //  .then(update_preset, fail_update_preset);      
    } else {
      fail_update_preset();
    }

  });

  ////////////////////////////////////////////////////////////////
  //Continuous PTZ 부분
  ////////////////////////////////////////////////////////////////
  $scope.zoom_init_con = function() {
    // TODO
    // 어디서 zoom 값을 받아올건지 안정해짐.
    $scope.zoom_value_con = 0;

    $( "#zoom_slider_con" ).slider({
      range: "min",
      min: 0,
      max: 100,
      step: 1,
      value: $scope.zoom_value_con,
      slide: zoom_slider_con
    });
    $( ".ui-slider-handle" ).addClass( "ptz_control_slider" );
    $( ".ui-slider-handle" ).addClass( "slider_margin" );

    $( "#zoom_slider_con" ).hide();
    // $scope.ptz_control_slider = "ptz_control_slider";
  };

  $scope.focus_init_con = function() {
    // TODO
    // 어디서 focus 값을 받아올건지 안정해짐.
    $scope.focus_value_con = 0;

    $( "#focus_slider_con" ).slider({
      range: "min",
      min: 0,
      max: 100,
      step: 1,
      value: $scope.focus_value_con,
      slide: focus_slider_con
    });
    $( ".ui-slider-handle" ).addClass( "ptz_control_slider" );
    $( ".ui-slider-handle" ).addClass( "slider_margin" );
    $( "#focus_slider_con" ).hide();
  };

  $scope.iris_init_con = function() {
    // TODO
    // 어디서 iris 값을 받아올건지 안정해짐.
    $scope.iris_value_con = 0;

    $( "#iris_slider_con" ).slider({
      range: "min",
      min: 0,
      max: 100,
      step: 1,
      value: $scope.iris_value_con,
      slide: iris_slider_con
    });
    $( ".ui-slider-handle" ).addClass( "ptz_control_slider" );
    $( ".ui-slider-handle" ).addClass( "slider_margin" );

    $( "#iris_slider_con" ).hide();

  };

  $scope.zoom_minus_con = function(){
    if($scope.zoom_value_con > 0) {
      $scope.zoom_value_con--;
      $scope.zoom_service_con();
    }
  };

  $scope.zoom_plus_con = function(){
    if($scope.zoom_value_con < 100) {
      $scope.zoom_value_con++;
      $scope.zoom_service_con();
    }
  };

  $scope.zoom_service_con = function() {
    if($scope.zoom_value_con != undefined) {
      $scope.zoom_value_last_con = $scope.zoom_value_con;
    } else {
      // angular.copy($scope.zoom_value_con, $scope.zoom_value_last_con);
      if($scope.zoom_value_last_con)
      $scope.zoom_value_con = $scope.zoom_value_last_con;
    }

    $( "#zoom_slider_con" ).slider("value", $scope.zoom_value_con);
  };

  $scope.focus_minus_con = function(){
    if($scope.focus_value_con > 0) {
      $scope.focus_value_con--;
      $scope.focus_service_con();
    }
  };

  $scope.focus_plus_con = function(){
    if($scope.focus_value_con < 100) {
      $scope.focus_value_con++;
      $scope.focus_service_con();
    }
  };

  $scope.iris_minus_con = function(){
    if($scope.iris_value_con > 0) {
      $scope.iris_value_con--;
      $scope.iris_service_con();
    }
  };

  $scope.iris_plus_con = function(){
    if($scope.iris_value_con < 100) {
      $scope.iris_value_con++;
      $scope.iris_service_con();
    }
  };

  $scope.focus_service_con = function() {
    if($scope.focus_value_con != undefined) {
      $scope.focus_value_last_con = $scope.focus_value_con;
    } else {
      // angular.copy($scope.focus_value_con, $scope.focus_value_last_con);
      $scope.focus_value_con = $scope.focus_value_last_con;
    }

    $( "#focus_slider_con" ).slider("value", $scope.focus_value_con);
  };

  $scope.iris_service_con = function() {
    if($scope.iris_value_con != undefined) {
      $scope.iris_value_last_con = $scope.iris_value_con;
    } else {
      // angular.copy($scope.iris_value_con, $scope.iris_value_last_con);
      $scope.iris_value_con = $scope.iris_value_last_con;
    }

    $( "#iris_slider_con" ).slider("value", $scope.iris_value_con);
  };


  var zoom_slider_con = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log(ui.value);
        $scope.zoom_value_con = parseInt(ui.value);
        $scope.zoom_service_con();
      });
    },10);
  };

  var focus_slider_con = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log(ui.value);
        $scope.focus_value_con = parseInt(ui.value);
        $scope.focus_service_con();
      });
    },10);
  };

  var iris_slider_con = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log(ui.value);
        $scope.iris_value_con = parseInt(ui.value);
        $scope.iris_service_con();
      });
    },10);
  };

  $scope.iris_service_con = function() {
    if($scope.iris_value_con != undefined) {
      $scope.iris_value_last_con = $scope.iris_value_con;
    } else {
      // angular.copy($scope.iris_value_con, $scope.iris_value_last_con);
      $scope.iris_value_con = $scope.iris_value_last_con;
    }

    $( "#iris_slider_con" ).slider("value", $scope.iris_value_con);
  };



  //absolute
  $scope.zoom_init_absol = function() {
    // TODO
    // 어디서 zoom 값을 받아올건지 안정해짐.
    $scope.zoom_value_absol = 0;

    $( "#zoom_slider_absol" ).slider({
      range: "min",
      min: 0,
      max: 100,
      step: 1,
      value: $scope.zoom_value_absol,
      slide: zoom_slider_absol,
      change : zoom_slider_absol_change
    });
    $( ".ui-slider-handle" ).addClass( "ptz_control_slider" );
    $( ".ui-slider-handle" ).addClass( "slider_margin" );


    // $scope.ptz_control_slider = "ptz_control_slider";
  };

  $scope.focus_init_absol = function() {
    // TODO
    // 어디서 focus 값을 받아올건지 안정해짐.
    $scope.focus_value_absol = 0;

    $( "#focus_slider_absol" ).slider({
      range: "min",
      min: 0,
      max: 100,
      step: 1,
      value: $scope.focus_value_absol,
      slide: focus_slider_absol,
      change : focus_slider_absol_change
    });
    $( ".ui-slider-handle" ).addClass( "ptz_control_slider" );
    $( ".ui-slider-handle" ).addClass( "slider_margin" );

  };

  $scope.iris_init_absol = function() {
    // TODO
    // 어디서 iris 값을 받아올건지 안정해짐.
    $scope.iris_value_absol = 0;

    $( "#iris_slider_absol" ).slider({
      range: "min",
      min: 0,
      max: 100,
      step: 1,
      value: $scope.iris_value_absol,
      slide: iris_slider_absol,
      change : iris_slider_absol_change
    });
    $( ".ui-slider-handle" ).addClass( "ptz_control_slider" );
    $( ".ui-slider-handle" ).addClass( "slider_margin" );

  };

  $scope.zoom_minus_absol = function(){
    if($scope.zoom_value_absol > 0) {
      $scope.zoom_value_absol--;
      $scope.zoom_service_absol();
    }
  };

  $scope.zoom_plus_absol = function(){
    if($scope.zoom_value_absol < 100) {
      $scope.zoom_value_absol++;
      $scope.zoom_service_absol();
    }
  };

  $scope.zoom_service_absol = function() {
    if($scope.zoom_value_absol != undefined) {
      $scope.zoom_value_last_absol = $scope.zoom_value_absol;
    } else {
      // angular.copy($scope.zoom_value_absol, $scope.zoom_value_last_absol);
      if($scope.zoom_value_last_absol)
      $scope.zoom_value_absol = $scope.zoom_value_last_absol;
    }

    $( "#zoom_slider_absol" ).slider("value", $scope.zoom_value_absol);
  };

  $scope.focus_minus_absol = function(){
    if($scope.focus_value_absol > 0) {
      $scope.focus_value_absol--;
      $scope.focus_service_absol();
    }
  };

  $scope.focus_plus_absol = function(){
    if($scope.focus_value_absol < 100) {
      $scope.focus_value_absol++;
      $scope.focus_service_absol();
    }
  };

  $scope.iris_minus_absol = function(){
    if($scope.iris_value_absol > 0) {
      $scope.iris_value_absol--;
      $scope.iris_service_absol();
    }
  };

  $scope.iris_plus_absol = function(){
    if($scope.iris_value_absol < 100) {
      $scope.iris_value_absol++;
      $scope.iris_service_absol();
    }
  };

  $scope.focus_service_absol = function() {
    if($scope.focus_value_absol != undefined) {
      $scope.focus_value_last_absol = $scope.focus_value_absol;
    } else {
      // angular.copy($scope.focus_value_absol, $scope.focus_value_last_absol);
      $scope.focus_value_absol = $scope.focus_value_last_absol;
    }

    $( "#focus_slider_absol" ).slider("value", $scope.focus_value_absol);
  };

  $scope.iris_service_absol = function() {
    if($scope.iris_value_absol != undefined) {
      $scope.iris_value_last_absol = $scope.iris_value_absol;
    } else {
      // angular.copy($scope.iris_value_absol, $scope.iris_value_last_absol);
      $scope.iris_value_absol = $scope.iris_value_last_absol;
    }

    $( "#iris_slider_absol" ).slider("value", $scope.iris_value_absol);
  };


  var zoom_slider_absol = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log(ui.value);
        $scope.zoom_value_absol = parseInt(ui.value);
        $scope.zoom_service_absol();
      });
    },10);
  };

  var focus_slider_absol = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log(ui.value);
        $scope.focus_value_absol = parseInt(ui.value);
        $scope.focus_service_absol();
      });
    },10);
  };

  var iris_slider_absol = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log(ui.value);
        $scope.iris_value_absol = parseInt(ui.value);
        $scope.iris_service_absol();
      });
    },10);
  };

  var zoom_slider_absol_change = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log("change zoom value(뭔가 바뀐건데 API 를 어떤식으로 쓸건지 정의해야함 기존 방식은 못씀) : " + $scope.zoom_value_absol);
      });
    },10);
  };

  var focus_slider_absol_change = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log("change focus value(뭔가 바뀐건데 API 를 어떤식으로 쓸건지 정의해야함 기존 방식은 못씀) : " + $scope.focus_value_absol);
      });
    },10);
  };

  var iris_slider_absol_change = function(event, ui) {
    setTimeout(function() {
      $scope.$apply(function(){
        ////console.log("change iris value(뭔가 바뀐건데 API 를 어떤식으로 쓸건지 정의해야함 기존 방식은 못씀) : " + $scope.iris_value_absol);
      });
    },10);
  };

  $scope.iris_service_absol = function() {
    if($scope.iris_value_absol != undefined) {
      $scope.iris_value_last_absol = $scope.iris_value_absol;
    } else {
      // angular.copy($scope.iris_value_absol, $scope.iris_value_last_absol);
      $scope.iris_value_absol = $scope.iris_value_last_absol;
    }

    $( "#iris_slider_absol" ).slider("value", $scope.iris_value_absol);
  };



  // PTZ MODULE 연결.
  $scope.PtzControl_con = function(ch, $event, param1, param2) {
    var cmd = undefined;
    
    if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 8) {
      cmd = $event.target.id;
    } else {
      cmd = $event.currentTarget.id;
    }
    ptzcontroller.PtzControl_con(ch, cmd, param1, param2);
  };

  $scope.PtzControl_stop = function(ch) {
    ptzcontroller.PtzControl_stop(ch);
  }

  $scope.PtzControl_absol = function(ch, $event, param1, param2) {
    var cmd = undefined
    if(browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 8) {
      cmd = $event.target.id;
    } else {
      cmd = $event.currentTarget.id
    }
    ptzcontroller.PtzControl_absol(ch, cmd, param1, param2);
  };

}]);


  var ContinuousPtzControlTemplate = function() {
    var tmp = "";


    tmp += "<div ng-show='show_ptz_control' style='margin-left:20%;'>";
    tmp += "<button id='PT_LEFT_UP_CON' class='ptz_direction_btn_l' style='float:left;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_ul'></div></button>";
    tmp += "<button id='TILT_UP_CON' class='ptz_direction_btn_l' style='float:left;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_u'></div></button>";
    tmp += "<button id='PT_RIGHT_UP_CON' class='ptz_direction_btn_l' style='float:none;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_ur'></div></button>";
    tmp += "</div>";
    tmp += "<div ng-show='show_ptz_control' style='margin-left:20%;'>";
    tmp += "<button id='PAN_LEFT_CON' class='ptz_direction_btn_l' style='float:left;   margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_l'></div></button>";
    tmp += "<button id='SET_PRESET' class='ptz_direction_btn_l' style='float:left;  margin-top: -5px;' ng-Mousedown='PtzControl_con(channel, $event , 241, 0)'><div class='ptz_icon_l_home'></div></button>";
    tmp += "<button id='PAN_RIGHT_CON' class='ptz_direction_btn_l' style='float:none;  margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_r'></div></button>";
    tmp += "</div>";
    tmp += "<div ng-show='show_ptz_control' style='margin-left:20%;'>";
    tmp += "<button id='PT_LEFT_DOWN_CON' class='ptz_direction_btn_l' style='float:left;  margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_dl'></div></button>";
    tmp += "<button id='TILT_DOWN_CON' class='ptz_direction_btn_l' style='float:left;margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_d'></div></button>";
    tmp += "<button id='PT_RIGHT_DOWN_CON' class='ptz_direction_btn_l' style='float:none;margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_dr'></div></button>";
    tmp += "</div>";

    tmp += "<div class='control-group'  ng-show='show_ptz_control'>";
    tmp += "<div class='control-tour-label'  ng-show='show_ptz_control'>{{ 'STEP' | translate }}</div>";
    tmp += "<div class='tour-control'  ng-show='show_ptz_control'>";
    tmp += "<select ng-model='pt_speed' class='ptz-dropdown-box' integer>";
    tmp += "<option value='1'>1</option>";
    tmp += "<option value='2'>2</option>";
    tmp += "<option value='3'>3</option>";
    tmp += "<option value='4'>4</option>";
    tmp += "<option value='5'>5</option>";
    tmp += "<option value='6'>6</option>";
    tmp += "<option value='7'>7</option>";
    tmp += "<option value='8'>8</option>";
    tmp += "<option value='9'>9</option>";
    tmp += "<option value='10'>10</option>";
    tmp += "</select>";
    tmp += "</div>";
    tmp += "</div>";


    tmp += "<div class='control-group'  ng-show='show_ptz_control'>";
    tmp += "<div class='control-tour-label'  ng-show='show_ptz_control'>{{'PRESET' | translate}}</div>";
    tmp += "<div class='tour-control'  ng-show='show_ptz_control'>";
    // tmp += "<select style='width:108px; height:24px;' >";

    tmp += "<select ng-model='selectedPreset' class='ptz-dropdown-box' integer>";
    tmp += "<option ng-repeat='preset in preset_data' value={{preset.number}}>{{preset.name | translate}}</option>";
    tmp += "</select>";
    tmp += "</div>";
    tmp += "</div>";

    tmp += "<div class='control-group'  ng-show='show_ptz_control'>";
    tmp += "<div class='control-tour-label'  ng-show='show_ptz_control'></div>";
    tmp += "<div class='tour-control'  ng-show='show_ptz_control'>";
    tmp += "<button type='button' class='ptz_button1' ng-click='set_preset()' >{{'SET' | translate}}</button>";
    tmp += "<button type='button' class='ptz_button1' ng-click='run_preset()' >{{'RUN' | translate}}</button>";
    // tmp += "<button type='button' class='btn btn-default' style='width:108px; height:24px;padding:0px;' ng-click='run_preset()' ng-disabled='!selectedPreset'>{{'RUN' | translate}}</button>";
    tmp += "</div>";
    tmp += "</div>";

    // tmp += "<div class='control-group'>";
    // tmp += "<div class='control-tour-label'>{{ 'TOUR' | translate }}</div>";
    // tmp += "<div class='tour-control'>";
    // // tmp += "<select style='width:108px; height:24px;' >";

    // tmp += "<button type='button' class='btn btn-default' style='width:108px; height:24px;padding:0px;' ng-click='run_tour(0)' ng-show='tour_status == 2'>{{'OFF' | translate}}</button>";
    // tmp += "<button type='button' class='btn btn-default' style='width:108px; height:24px;padding:0px;' ng-click='run_tour(2)' ng-show='tour_status == 0'>{{'ON' | translate}}</button>";
    // tmp += "</div>";
    tmp += "</div>";



    // tmp += "<div class='control-tour-label'>{{ 'TOUR' | translate }}</div>";
    // tmp += "<div class='tour-control'>";
    // tmp += "<select style='width:108px; height:24px;'>";
    // tmp += "<option value='1'>1</option>";
    // tmp += "<option value='2'>2</option>";
    // tmp += "<option value='3'>3</option>";
    // tmp += "<option value='4'>4</option>";
    // tmp += "<option value='5'>5</option>";
    // tmp += "<option value='6'>6</option>";
    // tmp += "<option value='7'>7</option>";
    // tmp += "<option value='8'>8</option>";
    // tmp += "<option value='9'>9</option>";
    // tmp += "<option value='10'>10</option>";
    // tmp += "</select>";
    // tmp += "</div>";

    tmp += "<div class='control-label'  ng-show='show_ptz_control'>{{ 'ZOOM' | translate }}</div>";
    tmp += "<div class='control'  ng-show='show_ptz_control'>";
    tmp += "<button id='ZOOM_WIDE_CON' class='ptz_button2' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_zoom_out'></div></button>";
    tmp += "<button id='ZOOM_TELE_CON' class='ptz_button2' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_zoom_in'></div></button>";
    tmp += "</div>"


    // tmp += "<div class='slider_resize'><div id='zoom_slider_con' ng-class='ptz_control_slider' class='slider_con' ng-init='zoom_init_con()'></div></div>"

    tmp += "<div class='control-label'  ng-show='show_ptz_control'>{{ 'FOCUS' | translate}}</div>";
    tmp += "<div class='control'  ng-show='show_ptz_control'>";
    tmp += "<button id='FOCUS_NEAR_CON' class='ptz_button2' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_focus_in'></div></button>";
    tmp += "<button id='FOCUS_FAR_CON' class='ptz_button2' style='' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_focus_out'></div></button>";
    tmp += "</div>"
    // tmp += "<div class='slider_resize'><div id='focus_slider_con' ng-class='ptz_control_slider' class='slider_con' ng-init='focus_init_con()'></div></div>"

    tmp += "<div class='control-label'  ng-show='show_ptz_control'>{{ 'IRIS' | translate }}</div>";
    tmp += "<div class='control'  ng-show='show_ptz_control'>";
    tmp += "<button id='IRIS_OPEN_CON' class='ptz_button2' style=' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_iris_open'></div></button>";
    tmp += "<button id='IRIS_CLOSE_CON' class='ptz_button2' style='' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_con(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_iris_close'></div></button>";
    tmp += "</div>"

    tmp += "<div class='control-label'  ng-show='show_ptz_control'>{{ 'AUTO FOCUS' | translate}}</div>";
    tmp += "<div class='control'  ng-show='show_ptz_control'>";
    tmp += "<button id='SET_PRESET' class='ptz_button2' style='float:left;' ng-Mousedown='PtzControl_con(channel, $event , 240, 0)'><div class='ptz_icon_af'></div></button>";
    tmp += "</div>"
    // tmp += "<div class='slider_resize'><div id='iris_slider_con' ng-class='ptz_control_slider' class='slider_con' ng-init='iris_init_con()'></div></div>"

    return tmp;
  };

  var ePTZPtzControlTemplate = function() {
    var tmp = "<div><h5>ePTZ PTZ</h5></div>";

    //EPtz는 API 구성이 어찌되는지 확인불가. 차후 개발 예정.


    return tmp;
  };

  var AbsolutePtzControlTemplate = function() {
    var tmp = "";


    tmp += "<div ng-show='show_ptz_control'>";
    tmp += "<div ng-show='show_ptz_control' style='margin-left:20%;'>";
    tmp += "<button id='PT_LEFT_UP' class='ptz_direction_btn_l' style='float:left;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_ul'></div></button>";
    tmp += "<button id='TILT_UP' class='ptz_direction_btn_l' style='float:left;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_u'></div></button>";
    tmp += "<button id='PT_RIGHT_UP' class='ptz_direction_btn_l' style='float:none;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_ur'></div></button>";
    tmp += "</div>";
    tmp += "<div ng-show='show_ptz_control' style='margin-left:20%;'>";
    tmp += "<button id='PAN_LEFT' class='ptz_direction_btn_l' style='float:left;   margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_l'></div></button>";
    tmp += "<button id='SET_PRESET' class='ptz_direction_btn_l' style='float:left;  margin-top: -5px;' ng-Mousedown='PtzControl_absol(channel, $event , 241, 0)'><div class='ptz_icon_l_home'></div></button>";
    tmp += "<button id='PAN_RIGHT' class='ptz_direction_btn_l' style='float:none;  margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_r'></div></button>";
    tmp += "</div>";
    tmp += "<div ng-show='show_ptz_control' style='margin-left:20%;'>";
    tmp += "<button id='PT_LEFT_DOWN' class='ptz_direction_btn_l' style='float:left;  margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_dl'></div></button>";
    tmp += "<button id='TILT_DOWN' class='ptz_direction_btn_l' style='float:left;margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_d'></div></button>";
    tmp += "<button id='PT_RIGHT_DOWN' class='ptz_direction_btn_l' style='float:none;margin-top: -5px;' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event , pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)'><div class='ptz_icon_l_dr'></div></button>";
    tmp += "</div>";
    tmp += "</div>";

    tmp += "<div class='control-group' ng-show='show_ptz_control'>";
    tmp += "<div class='control-tour-label' ng-show='show_ptz_control'>{{ 'STEP' | translate }}</div>";
    tmp += "<div class='tour-control' ng-show='show_ptz_control'>";
    tmp += "<select ng-model='pt_speed' class='ptz-dropdown-box' integer>";
    tmp += "<option value='1'>1</option>";
    tmp += "<option value='2'>2</option>";
    tmp += "<option value='3'>3</option>";
    tmp += "<option value='4'>4</option>";
    tmp += "<option value='5'>5</option>";
    tmp += "<option value='6'>6</option>";
    tmp += "<option value='7'>7</option>";
    tmp += "<option value='8'>8</option>";
    tmp += "<option value='9'>9</option>";
    tmp += "<option value='10'>10</option>";
    tmp += "</select>";
    tmp += "</div>";
    tmp += "</div>";




    tmp += "<div class='control-group' ng-show='show_ptz_control'>";
    tmp += "<div class='control-tour-label' ng-show='show_ptz_control'>{{'PRESET' | translate}}</div>";
    tmp += "<div class='tour-control' ng-show='show_ptz_control'>";
    // tmp += "<select style='width:108px; height:24px;' >";

    tmp += "<select ng-model='selectedPreset' class='ptz-dropdown-box' integer>";
    tmp += "<option ng-repeat='preset in preset_data' value={{preset.number}}>{{preset.name | translate}}</option>";
    tmp += "</select>";
    tmp += "</div>";
    tmp += "</div>";

    tmp += "<div class='control-group' ng-show='show_ptz_control'>";
    tmp += "<div class='control-tour-label' ng-show='show_ptz_control'></div>";
    tmp += "<div class='tour-control' ng-show='show_ptz_control'>";
    tmp += "<button type='button' class='ptz_button1' ng-click='set_preset()' >{{'SET' | translate}}</button>";
    tmp += "<button type='button' class='ptz_button1' ng-click='run_preset()' >{{'RUN' | translate}}</button>";
    // tmp += "<button type='button' class='btn btn-default' style='width:108px; height:24px;padding:0px;' ng-click='run_preset()' ng-disabled='!selectedPreset'>{{'RUN' | translate}}</button>";
    tmp += "</div>";
    tmp += "</div>";

    // tmp += "<div class='control-group'>";
    // tmp += "<div class='control-tour-label'>{{ 'TOUR' | translate }}</div>";
    // tmp += "<div class='tour-control'>";
    // // tmp += "<select style='width:108px; height:24px;' >";

    // tmp += "<button type='button' class='btn btn-default' style='width:108px; height:24px;padding:0px;' ng-click='run_tour(0)' ng-show='tour_status == 2'>{{'OFF' | translate}}</button>";
    // tmp += "<button type='button' class='btn btn-default' style='width:108px; height:24px;padding:0px;' ng-click='run_tour(2)' ng-show='tour_status == 0'>{{'ON' | translate}}</button>";
    // tmp += "</div>";
    tmp += "</div>";



    tmp += "<div class='control-label' ng-show='show_ptz_control'>{{ 'ZOOM' | translate }}</div>";
    tmp += "<div class='control' ng-show='show_ptz_control'>";
    tmp += "<button id='ZOOM_WIDE' class='ptz_button2' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event, pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_zoom_out'></div></button>";
    tmp += "<button id='ZOOM_TELE' class='ptz_button2' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event, pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_zoom_in'></div></button>";
    tmp += "</div>"


    // tmp += "<div class='slider_resize'><div id='zoom_slider_con' ng-class='ptz_control_slider' class='slider_con' ng-init='zoom_init_con()'></div></div>"

    tmp += "<div class='control-label' ng-show='show_ptz_control'>{{ 'FOCUS' | translate}}</div>";
    tmp += "<div class='control' ng-show='show_ptz_control'>";
    tmp += "<button id='FOCUS_NEAR' class='ptz_button2' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event, pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_focus_in'></div></button>";
    tmp += "<button id='FOCUS_FAR' class='ptz_button2' style='' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event, pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_focus_out'></div></button>";
    tmp += "</div>"
    // tmp += "<div class='slider_resize'><div id='focus_slider_con' ng-class='ptz_control_slider' class='slider_con' ng-init='focus_init_con()'></div></div>"

    tmp += "<div class='control-label' ng-show='show_ptz_control'>{{ 'IRIS' | translate }}</div>";
    tmp += "<div class='control' ng-show='show_ptz_control'>";
    tmp += "<button id='IRIS_OPEN' class='ptz_button2' style=' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event, pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_iris_open'></div></button>";
    tmp += "<button id='IRIS_CLOSE' class='ptz_button2' style='' ng-mouseover='PtzControl_stop(channel)' ng-Mousedown='PtzControl_absol(channel, $event, pt_speed, 0)' ng-Mouseleave='PtzControl_stop(channel)' ng-Mouseup='PtzControl_stop(channel)' ><div class='ptz_icon_iris_close'></div></button>";
    tmp += "</div>"

    tmp += "<div class='control-label' ng-show='show_ptz_control'>{{ 'AUTO FOCUS' | translate}}</div>";
    tmp += "<div class='control' ng-show='show_ptz_control'>";
    tmp += "<button id='SET_PRESET' class='ptz_button2' style='float:left;' ng-Mousedown='PtzControl_absol(channel, $event , 240, 0)'><div class='ptz_icon_af'></div></button>";
    tmp += "</div>"

    return tmp;
  };



  var PtzControlTemplate_maker = function(type) {
    var tmp = "";

    if(type == "continuous") {
      tmp += ContinuousPtzControlTemplate();
    }

    if(type == "eptz") {
      tmp += ePTZPtzControlTemplate();
    }

    if(type == "absolute") {
      tmp += AbsolutePtzControlTemplate();
    }

    return tmp;
  }

  NotificationModule.directive('toolbarPtz', function($compile, ptzcontroller){
    return {
      scope: {
        notitype: '='
      }, // {} = isolate, true = child, false/undefined = no change
      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      controller : 'PtzModuleController',
      transclude : true,

      link: function($scope, iElm, iAttrs, controller) {

        // $scope = setFunction($scope);
        iElm.html(PtzControlTemplate_maker(iAttrs.ptztype));
        $scope.type = iAttrs.ptztype;

        $compile(iElm.contents())($scope);

      }
    };
  });


  angular.module('webra.widget.ptz.filter', []);

  angular.module('webra.widget.ptz',
                  ['webra.widget.ptz.value',
                  'webra.widget.ptz.service',
                  'webra.widget.ptz.directive',
                  'webra.widget.ptz.filter'])
  .run(function (ptzcontroller) {
    // ptzcontroller.init();
  });

