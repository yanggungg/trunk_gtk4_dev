

angular.module('http.service', [])
  .factory('HttpService', function($http) {
    var HttpService = {};

    // sync와 async 고려할것. async인 경우 $scope 이용하고 sync인 경우 return로 반환.
    // url은 url + query 합친것?

    HttpService.get = function(url, respData) {
      console.log('HttpService.get');
      console.log('- url : ' + url);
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

    HttpService.post = function(result, respData) {
      console.log('HttpService.save');
      // console.log('- url : ' + url);
      // console.log('- data : ');
      // console.log(data);
      // implement save code here

      var fcgi = "/cgi/q.fcgi";

      $http({method: 'POST', url: fcgi + '?' + result, cache:false}).
      success(function(data, status, headers, config) {
        // $scope.query_return = data;
        // $scope.status = status;
        // $scope.headers = headers()['content-type'];
        // $scope.config = config.method;
        alert("complete!");
      }).
      error(function(data, status, headers, config) {
        // $scope.query_return = data || "Request failed";
        // $scope.status = status;
        // $scope.headers = headers()['content-type'];
        // $scope.config = config.method;
        alert("save failed!");
      });

      var response;

      return response;
    };

    HttpService.apipost = function(result, respData) {
      console.log('HttpService.apipost');
      // console.log('- url : ' + url);
      // console.log('- data : ');
      // console.log(data);
      // implement save code here

      var fcgi = "/cgi/q.fcgi";

      $http({method: 'POST', url: fcgi + '?' + result, cache:false}).
      success(function(data, status, headers, config) {
        // $scope.query_return = data;
        // $scope.status = status;
        // $scope.headers = headers()['content-type'];
        // $scope.config = config.method;
        console.log("data");
        console.log(data);
        console.log("status");
        console.log(status);
        
        return true;
      }).
      error(function(data, status, headers, config) {
        // $scope.query_return = data || "Request failed";
        // $scope.status = status;
        // $scope.headers = headers()['content-type'];
        // $scope.config = config.method;
        return false;
      });

      var response;

      return response;
    };

    HttpService.put = function(url, data, respData) {
      console.log('HttpService.put');
      console.log('- url : ' + url);
      console.log('- data : ');
      console.log(data);
      // implement save code here

      var response;

      return response;
    };

    return HttpService;
  });