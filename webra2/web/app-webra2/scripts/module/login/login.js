'use strict';

angular.module('webra.module.login', [
    'ngCookies',
    'webra.module.cookie',
    'webra.module.scm',
    'webra.module.info',
    'webra.module.http',
    'webra.module.validate',
    'base64'
  ])
  .factory('loginModule',
    function($rootScope,$location, $window, $http, $cookies, cookieModule, $modal, $log, scmModule, httpModule, infoModule, $base64){
      var login = {};
      var AUTH_SUCCESS = 0;
      var NO_PERMITION = 1;
      var LOGIN_NEED = 2;

      login.auto_logout;
      login.auto_logout_min;
      //login.firstUserPwdFlag =false;
      login.enhanced_pw;
      login.enhanced_id;
      login.expired_pw = -1;
      login.need_change_pw = false;

      login.auto_logout_time = -1;
      login.auto_logout_stop = false;
      login.check_session_stop = false;
      login.interval_session_check = null;
      // login.password = "";

      login.permission = {
        "AUTH_SUCCESS" : 0,
        "NO_PERMISSON" : 1,
        "LOGIN_NEED" : 2
      }

      login.AuthKey = {
        "LIVE"           : 0,
        "SEARCH"         : 1,
        "ARCH"           : 2,
        "REC_SETUP"      : 3,
        "EVENT"          : 4,
        "AUDIO"          : 5,
        "MIC"            : 6,
        "REMOTE"         : 7,
        "SHUTDOWN"       : 8,
        "PTZ"            : 9,
        "USER_MOD"       : 10,
        "FACTORY"        : 11,
        "SYSTEM_SETUP"   : 12
      };

      login.Authority = {
        "LIVE"           : -1, //
        "SEARCH"         : -1, //
        "ARCH"           : -1, //
        "REC_SETUP"      : -1, //
        "EVENT"          : -1, //
        "AUDIO"          : -1,
        "MIC"            : -1,
        "REMOTE"         : -1,
        "SHUTDOWN"       : -1,
        "PTZ"            : -1,
        "USER_MOD"       : -1,
        "FACTORY"        : -1,
        "SYSTEM_SETUP"   : -1
      };

      login.pageAuthCheck = function(Auth){
        var path = $location.path();

        return login.Authority[Auth];
      };

      login.sysdbChangeEventUser = function(data){
        login.check_session();
        login.updatePasswordExpired();
        login.checkRenewPassword();
      };

      login.registSysDBChangeToSCM = function(){
        scmModule.regist("INFY_USRDB_CHANGE_NOTIFY", login.sysdbChangeEventUser);
        scmModule.regist("INFY_SYSDB_CHANGE_NOTIFY", login.sysdbChangeEventUser);
      }

      login.unregistSysDBChangeToSCM = function(){
        scmModule.unregist("INFY_USRDB_CHANGE_NOTIFY", login.sysdbChangeEventUser);
        scmModule.unregist("INFY_SYSDB_CHANGE_NOTIFY", login.sysdbChangeEventUser);
      }

      login.showPlayer = function() {
        var current_path = $location.$$path;

          (current_path.indexOf('fisheye') >= 0)  ? $rootScope.$broadcast('player:show', 3)
        : (current_path.indexOf('analysis') >= 0) ? $rootScope.$broadcast('analysis.player.show_state_check')
        : (current_path.indexOf('setup') >= 0)    ? $rootScope.$broadcast('player:show', 1)
        : $rootScope.$broadcast('player:show', 0);
      };

      login.hidePlayer = function() {
        $rootScope.$broadcast('player:hide');
      };


      login.updatePasswordExpired = function() {
        if(login.getID() == "" || login.getID() == undefined){
          return;
        }

        var params = "";
        params = {
          "manage":{
            "login_user" : login.getID()
          }
        }

        var option = "";

        var url = "user/manage/expired_pw";
        httpModule.put(url, params)
          .then(expiredPasswordControl, expiredPasswordFail);
      };

      var expiredPasswordControl = function(data) {
        login.expired_pw = data.data.data.manage.pwexpired;
        // //console.log(login.expired_pw);
        login.checkExpiredPassword();
      };

      var expiredPasswordFail = function(data) {
        //console.log("expiredPasswordFail");
        //console.log(data);
      };

      login.checkExpiredPassword = function() {
        if($location.path() == "/setup/user/management" || $location.path() == "/login") {
          return;
        }

        if( login.expired_pw < 0 ){
          return false;
        } else {
          if(cookieModule.getCookie("pwexpired") == true) {

          } else {
            login.hidePlayer();

            var modalInstance = init_modal('views/modal/pass_expired.html', 'PasswordExpiredCtrl');

            modalInstance.result.then(function () {
              //console.log("OK");
              login.showPlayer();
            // $scope.selected = selectedItem;
            }, function () {
              $log.info('Modal dismissed at: ' + new Date());
              login.showPlayer();
            });
          }


          return true;
        }
      };


      login.checkRenewPassword = function() {
        if(login.getID() == "" || login.getID() == undefined){
          return;
        }
        if(login.getGroup() == "" || login.getGroup() == undefined){
          return;
        }
        // //console.log("login.checkRenewPassword");
        var params = "";
        params = {
          "manage":{
            "login_user" : login.getID(),
            "login_group" : login.getGroup()
          }
        }

        var option = "";

        var url = "user/manage/get_init_time";
        httpModule.put(url, params)
          .then(renewPasswordControl, renewPasswordFail);
      };

      /*login.firstUserPwdFlag = function(){
        login.firstUserPwdFlag = data.data.manage.firstUserPwd;
        return login.firstUserPwdFlag;
      }*/
      var renewPasswordControl = function(data) {
        login.need_change_pw = data.data.data.manage.need_change;
        login.checkNeedChangePassword();
      };

      var renewPasswordFail = function(data) {
        ////console.log("renewPasswordFail");
        // //console.log(data);
      };

      login.checkNeedChangePassword = function() {
        if($location.path() == "/login") {
          return;
        }

        // //console.log(infoModule.renew_passwd);
        if(login.need_change_pw && infoModule.renew_passwd) {
          login.hidePlayer();
          var modalInstance = init_modal('views/modal/need_change_password.html', 'NeedChangePasswordCtrl');

          modalInstance.result.then(function () {
            //console.log("OK");
            login.showPlayer();
          // $scope.selected = selectedItem;
          }, function () {
            $log.info('Modal dismissed at: ' + new Date());
            login.showPlayer();
          });

          return true;
        } else {
          return false;
        }

      };

      login.pause_check_session = function(){
        login.check_session_stop = true;
      }

      login.resume_check_session = function(){
        login.check_session_stop = false;
      }

      login.check_session = function() {
        // login.check_session_settime();
        var urlpath="check_session";
        var data = {};
        // login.password = pass;
        login.httpRequest("GET", urlpath, data, checkSessionControl, checkSessionFail);
      };

      login.check_session_settime = function(update_time) {
        login.check_session_stop = true;
        login.unregistSysDBChangeToSCM();

        if( update_time == undefined )
          return false;

        var urlpath="check_session";
        var data = {
          "check_session": {
            "update_time" : update_time+""
          }
        };

        //return true;
        // login.password = pass;
        login.httpRequest("POST", urlpath, data, checkSessionControl, checkSessionFail);
      };

      var checkSessionControl = function(data) {
        $rootScope.$broadcast('check_session:success');
      };

      var checkSessionFail = function(data) {
        if(data.status == 512){
          login.logoutRequest();
        }
        if(data.status == 401){
          login.logoutRequest();
        }
      };

      login.init = function() {
        login.updateAuthority();
        login.update();

        login.registSysDBChangeToSCM();

        login.updateAutoLogout();

        setTimeout(login.sysdbChangeEventUser,1000);

        login.interval_session_check = setInterval(function() {
          if(login.check_session_stop == false) {
            login.check_session();
          }
          // login.check_session_settime();
        },30000);
      };

      $rootScope.$on('login:auto_logout', function(event, data) {
        if(login.auto_logout != data){
          login.auto_logout = data;
        }
      });

      $rootScope.$on('login:auto_logout_min', function(event, data) {
        if(login.auto_logout_min != data){
          login.auto_logout_min = data;
          if(login.auto_logout_time != -1){
            login.auto_logout_time = -1;
          }
        }
      });

      $rootScope.$on('login:enhanced_pw', function(event, data) {
        if(login.enhanced_pw != data){
          login.enhanced_pw = data;
        }
      });

      $rootScope.$on('login:enhanced_id', function(event, data) {
        if(login.enhanced_id != data){
          login.enhanced_id = data;
        }
      });

      login.updateAutoLogout = function(){
        if(login.auto_logout_stop) {
          setTimeout(login.updateAutoLogout, 1000);
          return;
        }

        if(login.auto_logout){
          if(login.auto_logout_time == -1){
            login.auto_logout_time = parseInt(login.auto_logout_min * 60);
          } else {
            login.auto_logout_time--;
          }
          //console.log(login.auto_logout_time)
        } else {
          login.auto_logout_time = -1;
        }

        login.getPermission();
        login.getID();
        login.getGroup();
        login.getSessionToken();

        if(login.auto_logout_time == 15){
          login.showAutoLogoutNotification();
        }


        if(login.auto_logout_time == 0){
          $rootScope.$broadcast("login:before_auto_logout");
          login.logoutRequest();
        }

        setTimeout(login.updateAutoLogout, 1000);
      };

      var init_modal = function(url, ctrl, size) {
        var modalInstance = $modal.open({
          templateUrl: url,
          controller: ctrl,
          size : size,
          backdrop : 'static',
          keyboard : false/*,
          resolve: {
            items: function () {
              return $scope.items;
            }
          }*/
        });

        return modalInstance;
      };

      login.showAutoLogoutNotification = function() {
        login.hidePlayer();
        var modalInstance = init_modal('views/modal/autologout.html', 'AutoLogoutNotificationCtrl', 'sm');

        modalInstance.result.then(function () {
          // //console.log("OK");
          login.showPlayer();
          login.logoutTimeReset();
        // $scope.selected = selectedItem;
        }, function () {
          login.showPlayer();
          $log.info('Modal dismissed at: ' + new Date());
        });

      };

      login.lockAutoLogout = function() {
        login.auto_logout_stop = true;
      };

      login.unlockAutoLogout = function() {
        login.auto_logout_stop = false;
      };

      login.logoutTimeReset = function(){
        if(login.auto_logout){
          login.auto_logout_time = parseInt(login.auto_logout_min * 60);
        } else {
          login.auto_logout_time = -1;
        }
      };

      login.updateAuthority = function(){
        // user authority update
        $rootScope.$on('$locationChangeSuccess', function(event) {
          login.unlockAutoLogout();
          login.logoutTimeReset();
          login.checkExpiredPassword();
          login.unregistSysDBChangeToSCM();
          login.registSysDBChangeToSCM();
          login.check_session_stop = false;
        });

        $rootScope.$on('logout:success', function(event) {
          $location.url("/login");
        });

      };

      login.update = function() {
        // login.loginRequest(login.userid, login.userpass);
        var url = window.location.hash;
        var get_location = url.split('/');
        // var check_location = "";
        // //console.log(get_location.length);

        var IsLoginPage = false;

        if(get_location.length > 1) {
          if(get_location[1].indexOf("live") > -1){
            get_location = "LIVE";
          } else if(get_location[1].indexOf("search") > -1) {
            get_location = "SEARCH";
          } else if(get_location[1].indexOf("archive") > -1) {
            get_location = "ARCH";
          } else if(get_location[1].indexOf("setup") > -1) {

            if(get_location[2].indexOf("record") > -1) {
              get_location = "REC_SETUP";
            } else {
              get_location = "SYSTEM_SETUP";
            }

          } else if(get_location[1].indexOf("login") > -1) {
            get_location = "LIVE";
            IsLoginPage = true;
          } else {
            get_location = "LIVE";
          }
        } else {
          get_location = "LIVE";
        }


        var permission = login.getPermission();
        // //console.log(permission)

        // //console.log(get_location);
        // //console.log(get_location + " - [0 정상, 1 권한없음, 2 로그인필요] : " + permission[get_location]);

        // 테스트 코드.
        // permission["SYSTEM_SETUP"] = 1;

        // controller 제어 막기.
        $rootScope.$broadcast('user:permission:audio', permission["AUDIO"]);
        $rootScope.$broadcast('user:permission:mic', permission["MIC"]);
        $rootScope.$broadcast('user:permission:remote', permission["REMOTE"]);
        $rootScope.$broadcast('user:permission:shutdown', permission["SHUTDOWN"]);
        $rootScope.$broadcast('user:permission:ptz', permission["PTZ"]);


        if(permission[get_location] == 2){
          $location.url("/login");
          $rootScope.$broadcast('login:need', permission);
        } else if(permission[get_location] == 1) {
          $rootScope.$broadcast('login:no_permition', permission);
        } else if(permission[get_location] == 0) {
          $rootScope.$broadcast('login:keep', permission);
          if(IsLoginPage){
            if(permission["REMOTE"]){
              login.logoutRequest();
            } else {
              $location.url("/live");
            }

          }

          if(permission["REMOTE"]){
            login.logoutRequest();
          }

        } else {
          //console.log("error");
        }

        setTimeout(login.update,500);
      };

      $rootScope.$on('login:need', function(event, data) {
        $location.url("/login");
      });

      $rootScope.$on('login:no_permition', function(event, data) {
        // $window.history.back();
        $location.url("/live");
      });

      login.checkAuth = function(key) {
        var auth_input=1;

        for(var i=0 ; i<key ; i++){
          auth_input*=2;
        }

        if($cookies.permission != undefined && $cookies.permission!="0"){
          if(parseInt($cookies.permission) & auth_input ){
            return login.permission["AUTH_SUCCESS"];
          }
          else{
            return login.permission["NO_PERMISSON"];
          }
        } else {
          return login.permission["LOGIN_NEED"];
        }
      };

      login.getBase64Token = function(){
        return $base64.encode(login.getID() + ':' + login.getPass());
      }

      login.setPermission = function(permission) {
        this.loginPermission = permission;
        $window.sessionStorage.loginPermission = permission;
        cookieModule.setCookie("permission",permission, undefined);

        for(var Auth in login.AuthKey){
          login.Authority[Auth] = login.checkAuth(login.AuthKey[Auth]);
        }

      };

      login.getPermission = function() {
        for(var Auth in login.AuthKey){
          login.Authority[Auth] = login.checkAuth(login.AuthKey[Auth]);
        }

        return login.Authority;
      };

      login.setID = function(id) {
        this.loginID = id;
        $window.sessionStorage.loginID = id;

        cookieModule.setCookie("userid",id, undefined);
      };

      login.getID = function() {
        return $cookies.userid;
      };

      login.setGroup = function(grp) {
        this.loginGroup = grp;
        $window.sessionStorage.loginGroup = grp;
        cookieModule.setCookie("grpid",grp, undefined);
      };

      login.getGroup = function(grp) {
        return $cookies.grpid;
      };

      login.setPass = function(passwd) {
        this.loginPass = passwd;
      //$window.sessionStorage.loginPass = passwd;
      };

      login.getPass = function() {
        return this.loginPass;
      };

      login.setSessionToken = function(token) {
        this.loginToken = token;
        $window.sessionStorage.loginToken = token;
      };

      login.getSessionToken = function() {
        return $cookies.ISESSIONID;
      };

      login.httpRequest = function(method, login_req, params, callback, errorcallback) {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var option = {cache:false};

        var cgipath = "/cgi-bin/webra.fcgi?";
        var urlpath = cgipath + login_req +"?"+timestamp+rand;
        // //console.log(urlpath);

        $http({method: method, url: urlpath, cache:false, data: params}).
        success(function(data, status, headers, config) {
          callback(data);
        }).
        error(function(data, status, headers, config) {
          errorcallback(data);
        });
      };

      ////////////////////////
      /// LOGIN
      ////////////////////////

      login.login_success = function(data) {
        // //console.log("update login data");
        // //console.log(data);

        setTimeout(function() {
          login.setPermission($cookies.permission);
          login.setID($cookies.userid);
          login.setGroup($cookies.grpid);
          login.setSessionToken($cookies.ISESSIONID);

          var permission = login.getPermission();
          if(permission["REMOTE"]){
            login.logoutRequest();
            $rootScope.$broadcast('login:fail:remote');
          } else {
            $rootScope.$broadcast('login:success', data);
          }


          // if(login.password != "")
          //   login.setPass(login.password);

          login.checkRenewPassword();
        },100);

      };

      login.loginConnectionFail = function(data) {
        //console.log("Connection Fail");
        //console.log(data)
        if(data.status == 401){
          $rootScope.$broadcast('login:fail', data);
        } else if(data.status == 423){
          $rootScope.$broadcast('login:locked', data);
        } else if(data.status == 500){
          $rootScope.$broadcast('login:fail:notready', data);
        } else {
          $rootScope.$broadcast('login:fail:notready', data);
        }

      };

      login.loginRequest = function(id, pass) {
        var maxage = 86400;
        var urlpath="login";
        var timestamp = new Date().getTime();

        var data = {
          "login": {
            "userid" : id,
            "passwd" : pass,
            "maxage" : maxage+""
          }
        };
        // login.password = pass;
        this.setPass(pass);
        httpModule.post(urlpath+"?"+timestamp, data)
          .success(this.login_success)
          .error(this.loginConnectionFail);
      };

      ////////////////////////
      /// LOGOUT
      ////////////////////////

      login.logout_success = function(data) {
        // //console.log("update login data(logout)");
        login.setPermission(0);
        login.setID("");
        login.setGroup("");
        login.setSessionToken("");

        setTimeout(function() {
          $rootScope.$broadcast('logout:success', data);
        },60);

      };

      login.logoutConnectionFail = function(data) {
        //console.log("Connection Fail");
      };

      login.logoutRequest = function() {
        var urlpath="logoff?redir=/";
        var data = {
        };

        // login.password = "";
        login.httpRequest("GET", urlpath, data, this.logout_success, this.logoutConnectionFail);
        // login.httpRequest(urlpath, success_res, error_res);
      };

      // Password expired
      login.setPasswdExpired = function() {

      };

      login.checkPasswdExpired = function() {
        //비밀번호 만료시점을 확인. 이상 있으면 경고창 띄워야 하니깐.
      };

      login.autoLogout = function() {

      };

      login.logoutTimer = function() {

      };

      return login;
    })

  .run(function(loginModule) {
      loginModule.init();
    })

  .controller('AutoLogoutNotificationCtrl',
    function ($scope, $modalInstance) {
      $scope.cancel = function() {
        $modalInstance.dismiss('close');
      };
      $scope.ok = function () {
        $modalInstance.close();
      };

      $scope.$on('logout:success', function(event, data){
        $modalInstance.dismiss('close');
      });
    })

  .controller('PasswordExpiredCtrl',
    function ($scope, $modalInstance, $location, cookieModule) {
      $scope.expiredshow = false;
      $scope.cancel = function() {
        if($scope.expiredshow) {
          cookieModule.setCookie("pwexpired", true, 1);
        }
        $modalInstance.dismiss('close');
      };

      $scope.ok = function () {
        if($scope.expiredshow) {
          cookieModule.setCookie("pwexpired", true, 1);
        }
        $location.url("/setup/user/management");
        $modalInstance.close();
      };
    })

  .controller('NeedChangePasswordCtrl',
    function ($scope, $modalInstance, $location, validateModule, infoModule, loginModule, httpModule) {
      $scope.alert_msg  = "";
      $scope.alert_show = false;

      $scope.cancel = function() {
        $modalInstance.dismiss('close');
      };
      $scope.ok = function () {
        //PW check start
        if(!validateModule.user_passwd_validate($scope.need_passwd))
        {
          $scope.alert_msg = 'Invalid Password!';
          $scope.alert_show = true;

          return false;
        }

        if($scope.need_passwd != $scope.need_passwd_confirm)
        {
          $scope.alert_msg = 'Password doesn\'t match confirmation.';
          $scope.alert_show = true;
          return false;
        }

        var enhancedpw = validateModule.enhancedPasswd(loginModule.getID(), $scope.need_passwd)
        if(infoModule.getEnhancedPassword()){
          if(enhancedpw){
            switch(enhancedpw){
              default:
                // TODO case 처리.
                // "A password must satisfy the following rules:"
                // "1. Must be greater than 8 characters and less than 16 characters long."
                // "2. Must use more than 2 categories among the english capital letters, english lowercase letters, special characters or numerics."
                // "3. The same characters cannot be repeated more than 3 times."
                // "4. You cannot use more than three sequential numbers or letters."
                // "5. The corresponding ID cannot be used as part of the password."
                $scope.alert_msg = "Please enter a password. or Invalid Password!";
                break;
            }

            $scope.alert_show = true;

            return false;
          }
        }

        $scope.updateUserPass();
      };


      $scope.updateUserPass = function(userpass){
        var params = "";
        params = {
          "manage":{
            "login_user" : loginModule.getID(),
            "login_group" : loginModule.getGroup(),
            "login_pass" : $scope.need_passwd,
            "old_login_pass" : $scope.old_passwd
          }
        }

        var option = "";

        var url = "user/manage/change_pass";

        httpModule.put(url, params)
          .then(changePasswordControl, changePasswordFail);

      };

      var changePasswordControl = function(data) {
        loginModule.need_change_pw = false;

        $modalInstance.close();
      };

      var changePasswordFail = function(data) {
        if(data.status == 506){
          $scope.alert_msg = "NVR setup is being configured by local administrator.!";
        } else if(data.status == 507){
          $scope.alert_msg = "NVR Archiving is being configured by local administrator.!";
        } else if(data.status == 508){
          $scope.alert_msg = "NVR Backup is being configured by local administrator.! ";
        } else if(data.status == 511 || data.status == 403){
          $scope.alert_msg = "Check the old password.";
        } else {
          $scope.alert_msg = "FAIL";
        }

        $scope.alert_show = true;

        // //console.log(data);
      };

      $scope.checkRenewPassword = function() {
        if(loginModule.getID() == "" || loginModule.getID() == undefined){
          return;
        }
        if(loginModule.getGroup() == "" || loginModule.getGroup() == undefined){
          return;
        }
        var params = "";
        params = {
          "manage":{
            "login_user" : loginModule.getID(),
            "login_group" : loginModule.getGroup()
          }
        }

        var option = "";

        var url = "user/manage/get_init_time";
        httpModule.put(url, params)
          .then(renewPasswordControl, renewPasswordFail);

      };

      var renewPasswordControl = function(data) {
        loginModule.need_change_pw = data.data.data.manage.need_change;
        if(loginModule.need_change_pw){
          setTimeout($scope.checkRenewPassword,1000);
        } else {
          changePasswordControl();
        }

      };

      var renewPasswordFail = function(data) {
        //console.log("renewPasswordFail");
        // //console.log(data);
      };

      $scope.checkRenewPassword();

    });


// webraApp.service('loginModule',function(){
//   var login="";
//   return{
//    getAuth: function(){
//      return loginAuth;
//     },
//     setAuth: function(value){
//       loginAuth = value;
//     }
//   }

// });
