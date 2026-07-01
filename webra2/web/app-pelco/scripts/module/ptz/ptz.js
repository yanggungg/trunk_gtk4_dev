/**************************************************************************
    2013.09
    nf_api 모듈은 nf_api를 호출하기 위해 만듬 모듈.
**************************************************************************/
'use strict';

angular.module('webraApp.ptz',[])
  .factory('NF_PTZ', function (HttpService) {
    var nfptz = {};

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
        // "STOP_SWING" : 18,
        // "SET_SWING" : 19,
        // "RUN_SWING" : 20,
        "RUN_PATTERN" : 57,
        
        "SET_PATTERN" : 19,
        "STOP_PATTERN" : 20,

        "PAN_LEFT_CON" : 41,   //Continuous PTZ
        "PAN_RIGHT_CON" : 42,
        "TILT_UP_CON" : 43,
        "TILT_DOWN_CON" : 44,
        "ZOOM_WIDE_CON" : 45,
        "ZOOM_TELE_CON" : 46,

        // "PT_LEFT_UP_CON" : 30,
        // "PT_LEFT_DOWN_CON" : 31,
        // "PT_RIGHT_UP_CON" : 32,
        // "PT_RIGHT_DOWN_CON" : 33,

        "IRIS_OPEN_CON" : 51,
        "IRIS_CLOSE_CON" : 52,
        "FOCUS_NEAR_CON" : 53,
        "FOCUS_FAR_CON" : 54
        
      

    };

    nfptz.http_ptzhandler = function(ch,cmd, ptz_param1, ptz_param2) {
      var urlpath = ptz_querymaker(ch,cmd, ptz_param1, ptz_param2);
      // console.log("PTZ -> " + urlpath);
      $.ajax({
        url: urlpath,
        type: 'get'
      })
      .done(function(data) {
        // console.log("success");
        // console.log(data);
      })
      .fail(function() {
        // console.log("error");
      })
      .always(function() {
        // console.log("complete");
      });
    };

    var ptz_querymaker = function(ptz_ch, cmd, ptz_param1, ptz_param2) {
      var timestamp = new Date().getTime();
      var path = "/cgi-bin/webra_fcgi.fcgi?";
      var ptz_cmd = ptzcmd[cmd];

      if(cmd.indexOf("_CON") != -1)
        ptz_param1 = ptz_param1;

      if(ptz_ch < 0)
        ptz_ch = 0;

      if(cmd == 'STOP')  //PTZ STOP
        path = path + "action=set_live&menu=live.ptz&channel="+ ptz_ch +"&cmd=14&param1=&param2="+"&"+timestamp;
      else //Continuous PTZ START
        path = path + "action=set_live&menu=live.ptz&channel="+ ptz_ch +"&cmd="+ ptz_cmd +"&param1="+ ptz_param1 +"&param2="+ ptz_param2 +"&"+timestamp;
      // console.log(path);
    
      return path;
    };


    return nfptz;
  });