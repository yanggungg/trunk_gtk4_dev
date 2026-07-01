'use strict';

angular.module('webra.module.doublelogin', [
  'webra.module.info',
  'webra.module.http'
  ])
  .factory('doubleLoginModule',
    function($rootScope, $location, $window, $http, $modal, $log, httpModule, infoModule, loginModule){
      var doubleLogin = {};

      var _id_input_mode=0; //default is 'ID SELECTION METHOD'.

      $rootScope.$on('login:id_input_mode', function(event, data){
        _id_input_mode=data;
      });

      var _init_modal = function(param_url, param_ctrl_name, param_size, param_starttime, param_endtime, param_ch, loginCheckParam) {
        var modalInstance = $modal.open({
          animation: $rootScope.animationsEnabled,
          templateUrl: param_url,
          controller: param_ctrl_name,
          size : param_size,
          backdrop : 'static',
          keyboard : false,
          resolve: {
            items: function () {
              return $rootScope.items;
            },
            param_starttime: function () {
              return param_starttime;
            },
            param_endtime: function () {
              return param_endtime;
            },
            param_ch: function () {
              return param_ch;
            },
            param_login_check: function(){
              return loginCheckParam;
            }
          }
        });

        loginModule.hidePlayer();

        return modalInstance;
      };

      var _open_modal = function(param_name, param_starttime, param_endtime, param_ch, loginCheckParam) {
        var modalInstance = null;

        param_name=='doubleLogin' ? modalInstance=_init_modal('views/modal/double_login/password_check.html', 'doubleLoginCtrl', 'md', param_starttime, param_endtime, param_ch)
        : param_name='singleLogin' ? modalInstance=_init_modal('views/modal/double_login/password_check.html', 'singleLoginCtrl', 'md', param_starttime, param_endtime, param_ch, loginCheckParam)
        : {};

        return modalInstance;
      }

      doubleLogin.init = function(){

      }

      doubleLogin.startCheck = function(param_starttime, param_endtime, param_ch){
        var login_id = loginModule.getID();
        var double_login = infoModule.getDoubleLogin();
        var login_search_arch = infoModule.getLoginSearchArch();
        (login_id!='ADMIN' && login_search_arch==true) ? _open_modal('singleLogin', param_starttime, param_endtime, param_ch)
          : (login_id!='ADMIN' && double_login==true) ? _open_modal('doubleLogin', param_starttime, param_endtime, param_ch)
          : (param_starttime != null && param_endtime != null) ? $rootScope.$broadcast('player:playback:play', param_starttime, param_endtime, param_ch)
          : {};
      };

      doubleLogin.loginUserCheck = function(param_starttime, param_endtime, param_ch, passwordSuccessCallback){
        var loginCheckParam ={
          "passwordSuccessCallback" : passwordSuccessCallback,
          "justLoginCheck" : true
        };
        _open_modal('singleLogin', param_starttime, param_endtime, param_ch, loginCheckParam);
      }

      return doubleLogin;
    })
  .run(function(doubleLoginModule){
    doubleLoginModule.init();
  })
  .controller('singleLoginCtrl',
    function($scope, $modalInstance, $location, httpModule, infoModule, loginModule, param_starttime, param_endtime, param_ch, param_login_check){
      $scope.starttime = param_starttime;
      $scope.endtime = param_endtime;
      $scope.ch = param_ch;
      $scope.paramLoginCheck = param_login_check;

      //inner function
      var _showMessage = function(param_type, param_msg) {
        $scope.alert.type = param_type;
        $scope.alert.msg = param_msg;
        $scope.alert.show = true;
      };

      var _showDangerMessage = function(param_msg) {
        _showMessage("danger", param_msg);
      };

      var _showInfoMessage = function(param_msg) {
        _showMessage("info", param_msg);
      };

      var _showInfoMessageAndCloseDialog = function(param_msg) {
        _showMessage("info", param_msg);
        if( $scope.paramLoginCheck != undefined ){
          $scope.paramLoginCheck.passwordSuccessCallback();
        }

        setTimeout(function(){
          $modalInstance.close();
        }, 1500);
      }

      var _hideMessage = function() {
        $scope.alert.msg = "";
        $scope.alert.show = false;
      };

      var _getTimestampValue = function(){
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;

        return timestamp + rand;
      }

      var _check_pass = function(param_passwd) {
        //inner function
        var _checkPassSuccess = function(data){
          var result = data.data.data._session.correct;

          result===true ? _showInfoMessageAndCloseDialog("Success")
           : _showDangerMessage("Invalid password.");
          

        }

        var _checkPassFail = function(data){
          _showDangerMessage("Network was disconnected");
        }

        //parameter setting
        var params = {
          "check_pass":{
            "passwd": param_passwd
          }
        }

        //operation
        httpModule.post("check_pass" + "?" + _getTimestampValue(),  params)
          .then(_checkPassSuccess, _checkPassFail);
      };

      //value init(Single login controller value.)
      $scope.phase=0;
      $scope.alert={
        type: "info",
        msg:"please input your password.",
        show:true
      };
      $scope.dialog_title = "PASSWORD CHECK WHEN SEARCH/BACKUP";
      if( $scope.paramLoginCheck.justLoginCheck ){
        $scope.dialog_title = "PASSWORD CHECK";
        _hideMessage();
      }

      //interactive
      $scope.ok = function(){
        $scope.phase==0 ? _check_pass($scope.current_passwd)
        : $scope.phase==2 ? _check_pass_with_search_auth($scope.selected_another_userid, $scope.input_another_user_password)
        : _check_pass_with_search_auth($scope.input_another_userid, $scope.input_another_user_password);
      }

      $scope.cancel = function(){
        $modalInstance.dismiss();
        if( ! $scope.paramLoginCheck.justLoginCheck ){
          loginModule.showPlayer();
          setTimeout(function(){
            $location.path('live');
          }, 1000);
        }
      }
    })
  .controller('doubleLoginCtrl',
    function($rootScope, $scope, $modalInstance, $location, httpModule, infoModule, loginModule, param_starttime, param_endtime, param_ch){
      // console.log(param_starttime+", "+param_endtime+", "+param_ch)
      $scope.starttime = param_starttime;
      $scope.endtime = param_endtime;
      $scope.ch = param_ch;
      //inner function
      var _showMessage = function(param_type, param_msg) {
        $scope.alert.type = param_type;
        $scope.alert.msg = param_msg;
        $scope.alert.show = true;
      };

      var _showDangerMessage = function(param_msg) {
        _showMessage("danger", param_msg);
      };

      var _showInfoMessage = function(param_msg) {
        _showMessage("info", param_msg);
      };

      var _showInfoMessageAndCloseDialog = function(param_msg) {
        _showMessage("info", param_msg);

        if($scope.starttime!=undefined && $scope.endtime!=undefined) {
          $rootScope.$broadcast('player:playback:play', $scope.starttime, $scope.endtime, $scope.ch);
          setTimeout(function(){
            loginModule.showPlayer();
          }, 2000);
        }

        setTimeout(function(){
          $modalInstance.close();
        }, 1500);
      }

      var _hideMessage = function() {
        $scope.alert.msg = "";
        $scope.alert.show = false;
      };

      var _goToNextPhase = function() {
        var id_input_mode = infoModule.getIdInputMode();

        id_input_mode==0 ?
          $scope.phase=2
          : $scope.phase=1;

        $scope.phase==2 ? _get_user_list_who_has_search_authority() : {};

        _showInfoMessage("Please input user ID.");
      }

      var _getTimestampValue = function(){
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;

        return timestamp + rand;
      }

      var _check_pass = function(param_passwd) {
        //inner function
        var _checkPassSuccess = function(data){
          var result = data.data.data._session.correct;

          result===true ? _goToNextPhase() : _showDangerMessage("Invalid password.");
        }

        var _checkPassFail = function(data){
          _showDangerMessage("Network was disconnected");
        }

        //parameter setting
        var params = {
          "check_pass":{
            "passwd": param_passwd
          }
        }

        //operation
        httpModule.post("check_pass" + "?" + _getTimestampValue(),  params)
          .then(_checkPassSuccess, _checkPassFail);
      };

      var _check_pass_with_search_auth = function(param_username, param_password) {
        //inner function
        var _checkPassWithAuthSuccess = function(data){
          var result=0;

          result = data.data.data._session.result;

          result==0 ? _showDangerMessage("Invalid password.")
            : result==1 ? _showInfoMessageAndCloseDialog("Success")
            : _showDangerMessage("Please input valid user name.");
        }

        var _checkPassWithAuthFail = function(data){
          _showDangerMessage("Network was disconnected");
        }

        //init
        var groupauth = 2;
        $scope.current_category=="search" ? groupauth=2 : groupauth=3;

        //parameter setting
        var params = {
          "check_pass_with_auth": {
            "username": param_username,
            "password": param_password,
            "groupauth": groupauth //search auth
          }
        }

        //operation
        httpModule.post("check_pass_with_auth" + "?" + _getTimestampValue(), params)
          .then(_checkPassWithAuthSuccess, _checkPassWithAuthFail);
      }

      var _get_user_list_who_has_search_authority = function() {
        //inner function
        var _getAuthInfoSuccess = function(data){
          var pure_list = data.data.data._session;
          var login_id = loginModule.getID();

          for(var i=0; i<pure_list.user_count; i++) {
            pure_list.username[i]!==login_id ?
              $scope.user_list_who_has_search_authority.push(pure_list.username[i])
              : {};
          }

          (pure_list.user_count > 0) ?
            $scope.selected_another_userid = $scope.user_list_who_has_search_authority[0]
            : {};

          return true;
        }

        var _getAuthInfoFail = function(data){
          _showDangerMessage("Network Error occured.");
        }

        //parameter setting
        var params = {
          "get_auth_info": {
            "flag": 1
          }
        }

        //operation
        httpModule.post("get_auth_info" + "?" + _getTimestampValue(), params)
          .then(_getAuthInfoSuccess, _getAuthInfoFail);
      }

      //value init
      $scope.phase=0;
      $scope.alert={
        type: "info",
        msg:"please input your password.",
        show:true
      };
      $scope.user_list_who_has_search_authority = []; //this array is empty at first.
      $scope.selected_another_userid = null;
      $scope.current_category = 'search';
      $scope.dialog_title = "DOUBLE LOGIN";

      $location.path().indexOf("search")>=0 ? $scope.current_category="search"
        : $scope.current_category="archive";

      //interactive
      $scope.ok = function(){
        $scope.phase==0 ? _check_pass($scope.current_passwd)
        : $scope.phase==2 ? _check_pass_with_search_auth($scope.selected_another_userid, $scope.input_another_user_password)
        : _check_pass_with_search_auth($scope.input_another_userid, $scope.input_another_user_password);
      }

      $scope.cancel = function(){
        $modalInstance.dismiss();
        loginModule.showPlayer();
        setTimeout(function(){
          $location.path('live');
        }, 1000);
      }
  });
