'use strict';

angular.module('webraApp')
  .controller('PasswdChangeCtrl', function ($scope,$location,LoginService,$http) {
  	
  	var header = document.getElementsByTagName('header'); 
	  var footer = document.getElementsByTagName('footer'); 

	  $scope.userData;
    $scope.error = false;
    $scope.tooltip = false;
    $scope.errormessage = $scope.Lang["Invalid User ID or Password."];

  	$scope.init = function(){
  	  header[0].style.display="none";
  	  footer[0].style.display="none";
  	  $('#entire-live').css({"border-width":"0px"});
      $scope.initValues();

     

  	};
  	// console.log("1"+$scope.route+"1");
  	$scope.save = function(){
  	  // LoginService.login("admin","admin");
  	  // window.location="/#/live";
  	  $scope.save_userlist();

  	}
  	$scope.cancel = function(){
  	  $location.url("/live");	
  	}

  	$scope.initValues = function(){
      var timestamp = new Date().getTime();
      var urlpath="cgi-bin/webra.fcgi?user/management_p"+"?timestamp="+timestamp;
      var option = {cache:false,time:new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        $scope.userData = data.data;
      });
    };
    $scope.save_userlist = function(){
      for(var i=0;i<$scope.userData.UserCnt;i++){
        if($scope.userData['user'+i].id == LoginService.loginID){
          if($scope.userData['user'+i].passwd == $scope.crtpassword){
            if($scope.newpassword.length<=64&&$scope.newpassword.length>=4){
              if($scope.newpassword == $scope.retrypassword){
              $scope.userData['user'+i].passwd = $scope.newpassword;
                var timestamp = new Date().getTime();
                var url = "cgi-bin/webra.fcgi?user/management_p"+"?timestamp="+timestamp;
                var params = $scope.userData;
                var option = {cache:false,time:new Date().getTime()};
                $http.post(url,params,option).success(function(data,status){
                  LoginService.logout(function(msg){
                    if(msg == "success"){
                      $location.url("/login");
                    }
                  });
                  // $location.url("/live");
                });
              }
              else{
                $scope.errormessage = $scope.Lang["Password entries did not match."];
                $scope.error = true;
              }
            }
            else{
              $scope.errormessage = $scope.Lang["Invalid User ID or Password."];
              $scope.error = true;
            }
            
          }
          else{
            $scope.errormessage = $scope.Lang["Invalid User ID or Password."];
            $scope.error = true;
          }
          break;
        }
      }
      
    };

  });

