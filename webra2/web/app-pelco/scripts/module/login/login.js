'use strict';

angular.module('login',['storage'])
  .factory('LoginService',function($rootScope,$location,$window,$http,UserService){
	var login = {};
	var LOGIN_SUCCESS = 0;
	var NO_PERMITION = 1;
	var LOGIN_NEED = 2;
	login.pagemodified = false;
	login.loginAuth = 0;
	login.loginID = "";
	login.loginGroup = "LOGOFF";
	login.openMode = 1; //open:1 close:0
	login.auth_ptz = 0; //visible:0 invisible:1

	login.checkAuth = function(index){

	  var auth_input=1;
	  for(var i=0;i<index;i++){
	  	auth_input*=2;
	  }
	  if($window.sessionStorage.loginAuth != undefined && $window.sessionStorage.loginAuth!="0"){
	  	this.loginAuth = $window.sessionStorage.loginAuth;
	  	this.loginID = $window.sessionStorage.loginID;
	  	this.loginGroup = $window.sessionStorage.loginGroup;
	  	// console.log(parseInt($window.sessionStorage.loginAuth));
	  	// console.log(auth_input);

	  	// console.log(parseInt($window.sessionStorage.loginAuth)&auth_input );
	  	// console.log(1024&225);

		if(parseInt($window.sessionStorage.loginAuth)&auth_input ){
		  console.log("auth success");
		  return LOGIN_SUCCESS;
		}
		else{
		  console.log("authFail");

		  return NO_PERMITION;
		}
	  }
	  else{
	  	//로그인화면으로 이동.
	  	console.log("sessionfail");

	    return LOGIN_NEED;
	  }
	}
	login.getOpenmode = function(){
      var timestamp = new Date().getTime();

      var urlpath="cgi-bin/webra.fcgi?user/config"+"?timestamp="+timestamp;
      var option = {cache:false,time:new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        login.openMode = data.data.mode;
        login.auth_ptz = data.data.needpasswdptz;
        login.broadcastOpenmode();
        //시나리오상 영상이뜨기전에 포트를 얻어와야하므로 이 요청에 추가.
        UserService.rtspport = data.data.rtspport;
        UserService.httpport = data.data.httpport;

      });
    };
	login.broadcastItem = function() {
      $rootScope.$broadcast('loginBroadcast');
    };
    login.broadcastOpenmode = function() {
      $rootScope.$broadcast('OpenmodeBroadcast');
    };
	login.login = function(userid,passwd,callback){
	  var timestamp = new Date().getTime();
      //var urlpath="session?mode=login&userid="+userid+"&passwd="+passwd+"&timestamp="+timestamp;
      var urlpath="cgi-bin/webra.fcgi?login?userid="+userid+"&passwd="+passwd+"&timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
      	login.loginID = getCookie("userid");
      	login.loginGroup = getCookie("grpid");
      	login.loginAuth = getCookie("permission");
      	$window.sessionStorage.loginAuth = login.loginAuth;
	  	$window.sessionStorage.loginID = login.loginID;
	  	$window.sessionStorage.loginGroup = login.loginGroup;
	  	console.log('login!');

	  	login.broadcastItem();
	  	callback("success");
      })
      .error(function(){
      	callback("error");
      });
	};
	login.logout = function(callback){
	  var timestamp = new Date().getTime();
      //var urlpath="session?mode=o&redir=/&timestamp="+timestamp;
      var urlpath="cgi-bin/webra.fcgi?logoff?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
      	login.loginID = "";
      	login.loginGroup = "LOGOFF";
      	login.loginAuth = 0;
      	$window.sessionStorage.loginAuth = login.loginAuth;
	  	$window.sessionStorage.loginID = login.loginID;
	  	$window.sessionStorage.loginGroup = login.loginGroup;
	  	// if(login.openMode == 1){
	  	//   $location.url("/live");
	  	// }
	  	// else{
	  	//   $location.url("/login");
	  	// }


	  	login.broadcastItem();
	  	callback("success");
      })
      .error(function(){
      	callback("error");
      });

	}



    // 쿠키 가져오기
     function getCookie(cName) {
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
     }


	return login;
});
// webraApp.service('LoginService',function(){
//   var login="";
//   return{
//   	getAuth: function(){
//   	  return loginAuth;
//     },
//     setAuth: function(value){
//       loginAuth = value;
//     }
//   }

// });
