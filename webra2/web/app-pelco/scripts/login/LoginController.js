'use strict';

angular.module('webraApp')
  .controller('LoginCtrl', function ($scope,$location,UserService,LoginService,focus) {

  	var header = document.getElementsByTagName('header');
	var footer = document.getElementsByTagName('footer');

	$scope.error = false;
	$scope.tooltip = false;
  	$scope.init = function(){
  	  header[0].style.display="none";
  	  footer[0].style.display="none";
  	  $('#entire-live').css({"border-width":"0px"});
      // $scope.username.focus();
       focus('loginfocus');


  	};
  	// console.log("1"+$scope.route+"1");
  	// console.log(123);
  	$scope.login = function(){
      $scope.username = $("#userid").val();
      $scope.password = $("#userpass").val();

  	  if($scope.username.length>64||$scope.username.length<2||$scope.password.length>64||$scope.password.length<2)	{
  	  	 $scope.error = true;
  	  }
  	  else{
  	  	LoginService.login($scope.username , $scope.password , function(msg){
    			if(msg == "error"){
    			  $scope.error = true;
    			}
    			else{
    			  $location.url(UserService.oldUrlForLogin);
    			}
  	  	});
  	  }

  	  // window.location="/#/live";


  	}

  	$scope.cancel = function(){
  	  $location.url("/live");
  	}



  });
