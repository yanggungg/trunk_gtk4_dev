/**************************************************************************
    2014.03
    Cookie Module.
**************************************************************************/
'use strict';

angular.module('webra.module.cookie',[
    'webra.module.browser',
    'webra.module.info',
    'webra.widget.player'
  ])
  .factory('cookieModule', function (browserModule, infoModule, PLAYER_TYPE, STREAM_TYPE) {
    var Cookie = {};

    var getCookieList = function() {
      // cName = cName + '=';
      var cookieData = document.cookie;
      var oriCookie = cookieData.split('; ');

      var cookielist = {};
      for(var i = 0 ; i < oriCookie.length ; i++ ) {
        var cookiedata = oriCookie[i].split('=');

        if(cookiedata.length == 2){
          if(isFinite(cookiedata[1]) == true) {
            cookielist[cookiedata[0]] = parseInt(cookiedata[1]);
          } else if(cookiedata[1] == "true") {
            cookielist[cookiedata[0]] = true;
          } else if(cookiedata[1] == "false") {
            cookielist[cookiedata[0]] = false;
          } else {
            cookielist[cookiedata[0]] = decodeURI(cookiedata[1]);
          }

        } else {
          cookielist[cookiedata[0]] = "";
        }
      }

      return cookielist;
    };

    var getCookie = function(cName) {
      cName = cName + '=';
      var cookieData = document.cookie;
      var start = cookieData.indexOf(cName);
      var cValue = '';

      if(start != -1){
           start += cName.length;
           var end = cookieData.indexOf(';', start);
           if(end == -1)end = cookieData.length;
           cValue = cookieData.substring(start, end);
      }

      if(decodeURI(cValue) == "")
        return undefined;

      var value = decodeURI(cValue);

      if(isFinite(value) == true) {
        return parseInt(value);
      } else if(value == "true") {
        return true;
      } else if(value == "false") {
        return false;
      } else {
        return value;
      }


    };

    // 쿠키 생성
    var setCookie = function(cName, cValue, cDay){
      var expire = new Date();
      expire.setDate(parseInt(expire.getDate() + cDay));
      var cookies = cName + '=' + encodeURI(cValue) + '; path=/ '; // 한글 깨짐을 막기위해 escape(cValue)를 합니다.
      if(typeof cDay != 'undefined' || cDay > 0) cookies += ';expires=' + expire.toGMTString() + ';';
      document.cookie = cookies;
    };

    var delete_cookie = function( name, path ) {
      if( getCookie( name ) ) {
        document.cookie = name + "=" +
          ((path) ? ";path="+path:"")+

          ";expires=Thu, 01 Jan 1970 00:00:01 GMT";
      }
    }

    var PwExpiredSetCookie = function( name, value, expiredays ) {
     var todayDate = new Date();
     if (expiredays == null){
      expiredays = 1;
     }
     // 쿠키가 저장될 기간을 설정 하루면 1을 입력.
     todayDate.setDate( todayDate.getDate() + expiredays );
     document.cookie = name + "=" + escape( value ) + "; path=/; expires=" + todayDate.toGMTString() + ";"
    }

    Cookie.passwd_expired = function(key,value){
      PwExpiredSetCookie(key,value,1);
    };

    Cookie.getCookie = function(key) {
      var tmp = getCookie(key);
      return getCookie(key);
    };

    Cookie.getCookieList = function() {
      return getCookieList();
    };

    Cookie.setCookie = function(key, value, time) {
      setCookie(key, value, time);
    };

    Cookie.removeCookie = function(key) {
      delete_cookie(key,"/");
    };

    Cookie.allremoveCookie = function() {
      delete_cookie("player", "/");
      delete_cookie("snapshot", "/");
      delete_cookie("panic", "/");
      delete_cookie("videoLocation", "/");
      delete_cookie("snapshotLocation", "/");
      delete_cookie("AspectRatio", "/");
      delete_cookie("protocol", "/");
      delete_cookie("buffer", "/");
      delete_cookie("Language", "/");

      delete_cookie("render", "/");
      delete_cookie("file_format", "/");
      delete_cookie("audio_sync", "/");
      delete_cookie("audio_channel", "/");

      delete_cookie("iframe", "/");
      delete_cookie("stream", "/");

      delete_cookie("pos_display", "/");
      delete_cookie("pos_display_time", "/");
      delete_cookie("pos_font_size", "/");

      delete_cookie("ptz", "/");
      delete_cookie("timeline", "/");
    };

    Cookie.initCookie = function() {
      //console.log("initCookie");

      var _check_over_range = function(param_name, param_min, param_max){
        if(Cookie.getCookie(param_name) < param_min || param_max < Cookie.getCookie(param_name)) {
          return true;
        }

        return false;
      }

      if(Cookie.getCookie('player') == undefined || Cookie.getCookie('player') == "undefined" || _check_over_range('player', 0, 1)){
        if(browserModule.isIE()){
          Cookie.setCookie("player", PLAYER_TYPE.ACTIVEX, 100000);
        } else if ( browserModule.isNonActivexSupportBrowser() ) {
          Cookie.setCookie("player", PLAYER_TYPE.EMBEDDED, 100000);
        } else {
          Cookie.setCookie("player", PLAYER_TYPE.JPEG, 100000);
        }
      }

      if(Cookie.getCookie('render') == undefined || Cookie.getCookie('render') == "undefined" || _check_over_range('player', 0, 1)){
        if(browserModule.isIE()){
          Cookie.setCookie("render",0, 100000);
        } else {
          Cookie.setCookie("render",1, 100000);
        }
      }

      if(Cookie.getCookie('file_format') == undefined || Cookie.getCookie('file_format') == "undefined"){
        if(browserModule.isIE()){
          Cookie.setCookie("file_format",0, 100000);
        } else {
          Cookie.setCookie("file_format",0, 100000);
        }
      }

      if(Cookie.getCookie('audio_sync') == undefined || Cookie.getCookie('audio_sync') == "undefined"){
        if(browserModule.isIE()){
          Cookie.setCookie("audio_sync",false, 100000);
        } else {
          Cookie.setCookie("audio_sync",false, 100000);
        }
      }

      if(Cookie.getCookie('audio_channel') == undefined || Cookie.getCookie('audio_channel') == "undefined"){
        if(browserModule.isIE()){
          Cookie.setCookie("audio_channel",0, 100000);
        } else {
          Cookie.setCookie("audio_channel",0, 100000);
        }
      }

      if(Cookie.getCookie('iframe') == undefined || Cookie.getCookie('iframe') == "undefined"){
        if(browserModule.isIE() || browserModule.isNonActivexSupportBrowser()){
          Cookie.setCookie("iframe",false, 100000);
        } else {
          Cookie.setCookie("iframe",true, 100000);
        }
      }

      if(Cookie.getCookie('stream') == undefined || Cookie.getCookie('stream') == "undefined" || _check_over_range('stream', 0, 2)){
        if(browserModule.isIE()){
          Cookie.setCookie("stream", STREAM_TYPE.AUTO, 100000);
        } else {
          Cookie.setCookie("stream", STREAM_TYPE.LOW_2ND, 100000);
        }
      }

      if(Cookie.getCookie('snapshot') == undefined || Cookie.getCookie('panic') == undefined  || Cookie.getCookie('snapshot') == "undefined" || Cookie.getCookie('panic') == "undefined"){
        if(browserModule.isIE()){
          Cookie.setCookie("snapshot",true, 100000);
          Cookie.setCookie("panic",true, 100000);
        } else {
          Cookie.setCookie("snapshot",false, 100000);
          Cookie.setCookie("panic",false, 100000);
        }
      }

      if(Cookie.getCookie('videoLocation') == undefined || Cookie.getCookie('videoLocation') == "undefined") {
        Cookie.setCookie("videoLocation","C:\\SaveVideo", 100000);
      }

      if(Cookie.getCookie('snapshotLocation') == undefined || Cookie.getCookie('snapshotLocation') == "undefined") {
        Cookie.setCookie("snapshotLocation","C:\\SaveSnapshot", 100000);
      }

      if(Cookie.getCookie('AspectRatio') == undefined || Cookie.getCookie('AspectRatio') == "undefined") {
        Cookie.setCookie("AspectRatio",1, 100000);
      }

      if(Cookie.getCookie('protocol') == undefined || Cookie.getCookie('protocol') == "undefined") {
        Cookie.setCookie("protocol",1, 100000);
      }

      if(Cookie.getCookie('buffer') == undefined || Cookie.getCookie('buffer') == "undefined") {
        Cookie.setCookie("buffer",0, 100000);
      }

      if(Cookie.getCookie('ptz') == undefined || Cookie.getCookie('ptz') == "undefined"){
        Cookie.setCookie("ptz",0, 100000);
      }

      if(Cookie.getCookie('timeline') == undefined || Cookie.getCookie('timeline') == "undefined"){
        Cookie.setCookie("timeline",0, 100000);
      }

      if(Cookie.getCookie('Language') == undefined || Cookie.getCookie('Language') == "undefined") {
        // TODO
        // 이부분 OSD DB 정보가 영어가 아닐때 바꿔줘야함.
        // if(infojson.info.language != undefined){
        //   Cookie.setCookie("Language",infojson.info.language[infojson.info.setLanguage], 100000);
        // }
        // else{
          Cookie.setCookie("Language",infoModule.getSystemLanguage(), 100000);
        // }
      }

      if(Cookie.getCookie('pos_display') == undefined || Cookie.getCookie('pos_display') == "undefined") {
        if(browserModule.isIE()){
          Cookie.setCookie('pos_display',0, 100000);
        } else {
          Cookie.setCookie('pos_display',0, 100000);
        }
      }

      if(Cookie.getCookie('pos_display_time') == undefined || Cookie.getCookie('pos_display_time') == "underfined") {
        if(browserModule.isIE()){
          Cookie.setCookie('pos_display_time',3000, 100000);
        } else {
          Cookie.setCookie('pos_display_time',3000, 100000);
        }
      }

      if(Cookie.getCookie('pos_font_size') == undefined || Cookie.getCookie('pos_display') == "undefined") {
        if(browserModule.isIE()){
          Cookie.setCookie('pos_font_size',13, 100000);
        } else {
          Cookie.setCookie('pos_font_size',13, 100000);
        }
      }
      for(var ch = 0; ch < infoModule.getMaxChannel(); ch++) {
        if(Cookie.getCookie('fisheyeViewType' + ch) == undefined || Cookie.getCookie('fisheyeViewType' + ch) == "undefined") {
          Cookie.setCookie("fisheyeViewType" + ch, infoModule.data.data[ch].default_view, 100000);
        }
      }
    };

    return Cookie;

  })
  .run(function (cookieModule) {
    cookieModule.initCookie();
    window.cookieModule = cookieModule;
  });
