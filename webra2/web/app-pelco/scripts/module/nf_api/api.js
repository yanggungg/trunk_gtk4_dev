/**************************************************************************
    2013.09
    nf_api 모듈은 nf_api를 호출하기 위해 만듬 모듈.
**************************************************************************/
'use strict';

angular.module('webraApp.nfapi',[])
  .factory('Nf_Api', function (HttpService,$http) {
    var nf_module = {};
    var tmp_msg = "";
    nf_module.call = function(query) {
      console.log("NF_API CALL");
      if(tmp_msg != query){
        tmp_msg = query;
        console.log(HttpService.apipost(query));
      } else {
        console.log("wait call...")
      }
      
    };


    var newCgiUrl = "/cgi-bin/webra.fcgi?";
    var params = "";
    var option = {'cache':false};


    nf_module.dbGet = function(url) {
      var timestamp = new Date().getTime();
      return $http.get(newCgiUrl + url+"?"+timestamp,params,option);
    };

    nf_module.dbSet = function(url,dataset) {
      return $http.post(newCgiUrl + url,dataset,option);
    };

    nf_module.put = function(url,dataset) {
      return $http.put(newCgiUrl + url,dataset,option);
    };

    nf_module.getUTF8Length = function(string) {
      var utf8length = 0;
      for (var n = 0; n < string.length; n++) {
          var c = string.charCodeAt(n);
          if (c < 128) {
              utf8length++;
          }
          else if((c > 127) && (c < 2048)) {
              utf8length = utf8length+2;
          }
          else {
              utf8length = utf8length+3;
          }
      }
      return utf8length;
    };

    nf_module.setCookie = function(cName, cValue, cDay){
      var expire = new Date();
      expire.setDate(expire.getDate() + cDay);
      var cookies = cName + '=' + escape(cValue) + '; path=/ '; // 한글 깨짐을 막기위해 escape(cValue)를 합니다.
      if(typeof cDay != 'undefined') cookies += ';expires=' + expire.toGMTString() + ';';
      document.cookie = cookies;
     };

     // 쿠키 가져오기
     nf_module.getCookie = function(cName) {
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
        return unescape(cValue);
     };


//     nf_module.page_reload = function() {
//       $route.reload();
//     };

    return nf_module;
  });