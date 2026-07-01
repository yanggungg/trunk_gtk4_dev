'use strict';

angular.module('webraApp')
  .controller('InformationCtrl', function ($scope,$http,LoginService,$window,$location,UserService) {
  	$scope.infoData;
  	$scope.init = function(){
      var auth = LoginService.checkAuth(12);
      if(auth==1)
      {
        // alert("No permission. Return to the previous page.");
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
  		// $scope.$apply();
      var timestamp = new Date().getTime();
      
	    var urlpath="cgi-bin/webra.fcgi?system/info3"+"?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
        console.log(data);
        $scope.infoData = data.data;
        $scope.infoData.mac = UserService.serial;
        // $scope.firmware =  data.data.swver;
        // $scope.hardware = data.data.hwver;
        // $scope.modelNum = data.data.model;
        // $scope.serialNum = data.data.mac;
       
      });
  	};
});