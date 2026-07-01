'use strict';

angular.module('webraApp')
  .controller('SSHCtrl', function ($scope,$http,$sce,LoginService,$window,$location) {
  	
  	
  	$scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";

    $scope.sshData;
    var copyDataSet;
  	$scope.init = function(){
      var auth = LoginService.checkAuth(12);
      if(auth==1)
      {
        
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
  		$scope.initValues();
  	};
  	$scope.initValues = function(){
      var timestamp = new Date().getTime();
      
	    var urlpath="cgi-bin/webra.fcgi?network/ssh"+"?timestamp="+timestamp;
      var option = {cache:false,time:new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        $scope.sshData = data.data;
        copyDataSet = JSON.stringify($scope.sshData);
        // $scope.enable = $scope.sshData.enable;
        console.log($scope.sshData);
      });
  	};
  	
    $scope.reset = function(){
  		  $scope.sshData = JSON.parse(copyDataSet);
        $scope.password = "";
        $scope.retryPassword = "";
        LoginService.pagemodified = false;
  	};
    
    $scope.validate_pw = function(){
      // console.log($scope.password.length);
      $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
      $scope.messagebox = 0;
      if($scope.password.length<4||$scope.password.length>64){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["SSH Password must be between 4 and 64 characters."]+"<br/>";
        $scope.messagebox = 2;
      }
      
      $scope.error = $sce.trustAsHtml($scope.error);
    };

  	$scope.save_setting = function(){
      $scope.messagebox = 0;
      // $scope.validate_pw();

      $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
      if($scope.sshData.enable == true){
        if($scope.password==undefined||$scope.password.length<4||$scope.password.length>64){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["SSH Password must be between 4 and 64 characters."]+"<br/>";
          $scope.messagebox = 2;
        }  
      }
      
      if($scope.password != $scope.retryPassword){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Password entries did not match."]+"<br/>";
        $scope.messagebox = 2;
        $scope.error = $sce.trustAsHtml($scope.error);
        return;
      }
      


      if($scope.messagebox != 2){
        if($scope.password==""||$scope.password==undefined||$scope.sshData.enable == false){
          
        }
        else{
          $scope.sshData.passwd = $scope.password;  
        }
        
        console.log($scope.sshData);
        var timestamp = new Date().getTime();
        
        var url = "cgi-bin/webra.fcgi?network/ssh"+"?timestamp="+timestamp;
        var params = $scope.sshData;
        var option = {cache:false,time:new Date().getTime()};
        $http.post(url,params,option).success(function(data,status){

          $scope.messagebox = 1;
          $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
          LoginService.pagemodified = false;
        });  
      }
      
  	};
});