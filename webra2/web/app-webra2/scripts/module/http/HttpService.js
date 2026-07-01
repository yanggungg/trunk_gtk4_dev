'use strict';

angular.module('webra.module.http', ['base64', 'webra.module.login'])
  .factory('httpModule', function($http, $base64) {
    var httpModule = {};

    var removeActivex = function() {
      var activex = document.getElementById("ax");
      if (activex)
      {
        try {
          activex.SessionClose();
        }
        catch (e)
        {

        }
      }
    };

    // sync와 async 고려할것. async인 경우 $scope 이용하고 sync인 경우 return로 반환.
    // url은 url + query 합친것?
    httpModule.get = function(url, respData) {
      // console.log('httpModule.get');
      // console.log('- url : ' + url);
      // implement fetch code here

      var promise = $http.get(url, {cache:false})/*.then (
        function (response) {
          console.log('success');
          console.log(response);
          return response.data;
        },
        function (response) {
          console.log('fail');
          console.log(response);
          return response.data;
        }
      )*/;

      return promise;
    };

    httpModule.post = function(result, respData) {
      // console.log('httpModule.save');
      // console.log('- url : ' + url);
      // console.log('- data : ');
      // console.log(data);
      // implement save code here
      var fcgi = "/cgi-bin/webra.fcgi";
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var promise =
        $http({
          method: 'POST',
          url: fcgi + '?' + result + "?" + timestamp + rand,
          cache:false,
          data: respData
        });

      return promise;
    };

    httpModule.post_old = function(result, basic_login_token, respData) {
      // console.log('httpModule.save');
      // console.log('- url : ' + url);
      // console.log('- data : ');
      // console.log(data);
      // implement save code here
      if(basic_login_token != undefined) {
        $http.defaults.headers.common['Authorization'] = 'Basic '+basic_login_token;
      }
      var fcgi = "/cgi-bin/webra_fcgi.fcgi";
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var promise =
        $http({
          method: 'POST',
          url: fcgi + '?' + result,
          cache:false,
          data: respData
        });

      return promise;
    };

    httpModule.put = function(result, respData) {
      // console.log('httpModule.save');
      // console.log('- url : ' + url);
      // console.log('- data : ');
      // console.log(data);
      // implement save code here
      var fcgi = "/cgi-bin/webra.fcgi";
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;

      var promise =
        $http({
          method: 'PUT',
          url: fcgi + '?' + result + "?" + timestamp + rand,
          cache:false,
          data: respData
        });

      return promise;
    };

    httpModule.apipost = function(result, respData) {
      // console.log('httpModule.apipost');
      // console.log('- url : ' + url);
      // console.log('- data : ');
      // console.log(data);
      // implement save code here

      var fcgi = "/cgi/q.fcgi";

      $http({method: 'POST', url: fcgi + '?' + result, cache:false})
        .success(function(data, status, headers, config) {
        // $scope.query_return = data;
        // $scope.status = status;
        // $scope.headers = headers()['content-type'];
        // $scope.config = config.method;
        // console.log("data");
        // console.log(data);
        // console.log("status");
        // console.log(status);

        return true;
        })
      .error(function(data, status, headers, config) {
        // $scope.query_return = data || "Request failed";
        // $scope.status = status;
        // $scope.headers = headers()['content-type'];
        // $scope.config = config.method;
        return false;
      });

      var response;

      return response;
    };

    return httpModule;
  });