'use strict';

angular.module('webra.header', [
    'ngNotificationsBar',
    'webra.module.login',
    'webra.module.validate',
    'webra.module.info',
    'webra.module.http',
    'webra.widget.clock',
    'webra.module.scm',
    'webra.module.browser'
  ])
  .controller('HeaderCtrl',
    function ($scope, $rootScope, $location, $routeParams, $modal, $log, notifications, loginModule, scmModule, infoModule, languageModule, browserModule, confirmModal, $timeout,validateModule, activexWidget,httpModule) {

      // $scope.Lang = languageModule.getLanguage();
    
      $scope._initController = function(){

      }

      // TODO: Brand can be both of image & string.
      $scope.brand = 'WebRA 2.0';
      $scope.gnb = [
        {text: 'LIVE',         id: 'live',              menu_hide : false},
        {text: 'SEARCH',       id: 'search/time',       menu_hide : false},
        {text: 'ARCHIVING',    id: 'archive/new',       menu_hide : false},
        {text: 'SETUP',        id: 'setup/camera/title',menu_hide : false}
        // {text: 'SESSION SETUP',  id: 'sessionSetup'},
        // {text: 'DASHBOARD',    id: 'dashboard'}
      ];

      $scope.noFrameCheck = function() {
        setTimeout(function() {
          if($routeParams.no_frame != undefined) {
            $scope.no_frame = true;
          } else {
            $scope.no_frame = false;
          }
        }, 500);
      }

      // TODO
      // IE8 Timeline bug fix
      if(browserModule.isIE()) {
        if(browserModule.getInternetExplorerVersion() == 8){
          $scope.gnb[1].menu_hide = true;
          $scope.gnb[2].menu_hide = true;
          setTimeout(function() {
            notifications.addItem("warning", "Internet Explorer version is old. Please install the newest version.");
          },3000);

        }
      } else {
        if( !browserModule.isNonActivexSupportBrowser() ){
          $scope.gnb[1].menu_hide = true;
        }
      }

      $scope.isLive = "LIVE";

      $scope.$watch('isLive', function(newValue, oldValue) {
        if (newValue == 'PLAYBACK') $scope.gnb[0].text = 'PLAYBACK';
        else $scope.gnb[0].text = 'LIVE';
      });

      if (!$scope.selectedGnb) {
        var url = $location.$$url.split('/');
        $scope.selectedGnb = url[0] !== '' ? url[0] : url[1];
      }

      if(browserModule.isIE() || browserModule.isNonActivexSupportBrowser()) {
        setInterval(function() {
          if($routeParams.playback){
            $scope.isLive = "PLAYBACK";
          }
          // $scope.$broadcast('display:notificationbar', "info", "6 MIN");
        },500);
      }

      // Notification
      // $rootScope.$broadcast('display:notificationbar', "error", "msg");
      $scope.$on('display:notificationbar', function (event, type, msg) {
        notifications.addItem(type, msg);
      });



      // RAID 5 OSD 관련 기능.
      var initCheckRaidStatus = function() {
        if(infoModule.getRaidStatus() == null) {
          setTimeout(initCheckRaidStatus,1000);
        } else {
          if(infoModule.getRaidStatus() == 1) {
            INFY_RAID_CHANGE_STATUS_DEGRADE();
          } else if(infoModule.getRaidStatus() == 2) {
            INFY_RAID_CHANGE_STATUS_REBUILD();
          } else if(infoModule.getRaidStatus() == 3) {
            INFY_RAID_CHANGE_STATUS_BROKEN();
          } else {
            //normal
          }
        }
      };

      var INFY_RAID_CHANGE_STATUS_DEGRADE = function(data) {
        var msg = "A portion of the RAID volume is damaged. Please check\nthe System Setup > Storage > Disk Configuration menu\nfor more detailed information.";
        notifications.addItem("error",msg);
      };
      var INFY_RAID_CHANGE_STATUS_REBUILD = function(data) {
        var msg = "The RAID volume is currently recovering. Please check\nthe System Setup > Storage > Disk Configuration menu\nfor more detailed information.";
        notifications.addItem("error",msg);
      };
      var INFY_RAID_CHANGE_STATUS_BROKEN = function(data) {
        var msg = "The RAID volume is completely damaged.";
        notifications.addItem("error",msg);
      };
      var INFY_RAID_CHANGE_STATUS_RECOVER = function(data) {
        var msg = "The RAID volume has successfully recovered. Please check\nthe System Setup > Storage > Disk Configuration menu\nfor more detailed information.";
        notifications.addItem("error",msg);
      };

      scmModule.regist("INFY_RAID_CHANGE_STATUS_DEGRADE", INFY_RAID_CHANGE_STATUS_DEGRADE);
      scmModule.regist("INFY_RAID_CHANGE_STATUS_REBUILD", INFY_RAID_CHANGE_STATUS_REBUILD);
      scmModule.regist("INFY_RAID_CHANGE_STATUS_BROKEN", INFY_RAID_CHANGE_STATUS_BROKEN);
      scmModule.regist("INFY_RAID_CHANGE_STATUS_RECOVER", INFY_RAID_CHANGE_STATUS_RECOVER);

      $scope.active = function (id) {
        var name = $location.$$url.split('/');
        if ( name[1].indexOf(id) != -1 ) {
          return 'active';
        } else {
          var navi = id.split('/');
          if(navi[0] == name[1])
            return 'active';
          else
            return '';
        }
      };

      var init_modal = function(url, ctrl, size , data, hidePlayer, param_channel) {
        var modalInstance = $modal.open({
          templateUrl: url,
          controller: ctrl,
          size : size,
          backdrop : 'static',
          keyboard : false,/*,
          resolve: {
            items: function () {
              return $scope.items;
            }
          }*/
          resolve: {
            inputuserId: function () {
              return $scope.inputuserId;
            },
            modalParamData: function () {
              return data;
            },
            aiChannelData: function () {
              return param_channel;
            }
          }
        });

        if( hidePlayer ){
         loginModule.hidePlayer();
        }

        return modalInstance;
      };
      $scope.disabled = function (id) {
        if(id.indexOf("live") != -1) {
            if(loginModule.pageAuthCheck("LIVE")) {
              return 'disabled';
            }
          } else if(id.indexOf("search") != -1) {
            if(loginModule.pageAuthCheck("SEARCH") || infoModule.getDevBlock()) {
              return 'disabled';
            }
          } else if(id.indexOf("archive") != -1) {
            if(loginModule.pageAuthCheck("ARCH") || infoModule.getDevBlock()) {
              return 'disabled';
            }
          } else if(id.indexOf("setup") != -1) {
            if(loginModule.pageAuthCheck("SYSTEM_SETUP")) {
              return 'disabled';
            }
          } else {
            if(loginModule.pageAuthCheck("LIVE")) {
              return 'disabled';
            }
          }
      };

      $scope.clicked =function (id) {
        var setuppage = id.indexOf("setup");
        var searchpage = id.indexOf("search");
        var livepage = id.indexOf("live");

        $scope.selectedGnb = id;
        //console.log(id);

        var no_permission = languageModule.getString("No Permission!");

        if(id == 'setup/user/management'){

          //console.log(loginModule.getGroup());
          // if(loginModule.getGroup() == "ADMIN"){
          //   $location.path(id);
          // } else {

          if(infoModule.renew_passwd == false) {return false;}

            loginModule.hidePlayer();
            var modalInstance = init_modal('views/modal/change_password.html', 'ChangePasswordCtrl');

            modalInstance.result.then(function () {
              //console.log("OK");
              loginModule.showPlayer();
            // $scope.selected = selectedItem;
            }, function () {
              loginModule.showPlayer();
              $log.info('Modal dismissed at: ' + new Date());
            });
          // }
        } else {

          if(id.indexOf("live") != -1) {
            if(loginModule.pageAuthCheck("LIVE")) {
              alert(no_permission);
              return;
            }
          } else if(id.indexOf("search") != -1) {
            if(loginModule.pageAuthCheck("SEARCH") || infoModule.getDevBlock()) {
              alert(no_permission);
              return;
            }
          } else if(id.indexOf("archive") != -1) {
            if(loginModule.pageAuthCheck("ARCH") || infoModule.getDevBlock()) {
              alert(no_permission);
              return;
            }
          } else if(id.indexOf("setup") != -1) {
            if(loginModule.pageAuthCheck("SYSTEM_SETUP")) {
              alert(no_permission);
              return;
            }
          } else {
            if(loginModule.pageAuthCheck("LIVE")) {
              alert(no_permission);
              return;
            }
          }

          //get child controller.
          var current_title = $location.$$path;
          if(current_title.indexOf('setup') >= 0
            && current_title.indexOf('archive') < 0
            && current_title.indexOf('search') < 0
            && current_title.indexOf('live') < 0) {
            var ChildController = angular.element(document.getElementById('ViewController')).scope();

            // if($location.$$path.indexOf("/setup/camera/vcasetup") >= 0) {
            //   try{
            //     ChildController.data.xml = activexWidget.vca_get_player(ChildController.selChannel);
            //   } catch(exception) {
            //     alert("Failed to load VCA data from ActiveX Player.");
            //   }
            // }
            var isChanged = ChildController.isChanged(ChildController.data);

            if(ChildController.currentPageId != id && isChanged) {
              var text_modified_not_save = 'Modified data is not saved if you change pages. \nAre you sure you want to move to a different page?';
              if(browserModule.getInternetExplorerVersion() <= 8) {
                text_modified_not_save = text_modified_not_save.replace(/\n/gi, "");
              }
              confirmModal.show(text_modified_not_save, 'sm').then(
                function(){
                  //ok
                  $timeout(function() {
                    $location.path(id);
                  }, 300);
                },
                function(){
                  //close
                  if(ChildController.currentPageId.indexOf("/setup/camera/setup") >= 0 ) {
                    var location = angular.element(document.getElementById('ViewController')).scope().tap_location;
                    if(location != undefined && (location.indexOf("image") >= 0 || location.indexOf("exposure") >= 0)) {
                      if(browserModule.isIE() && browserModule.getInternetExplorerVersion() != 9) {
                        $rootScope.$broadcast('player:show', 1);
                      }
                    }
                  }
                }
              );
              return false;
            } else {
              $timeout(function() {
                $location.path(id);
              }, 300);
            }
          } else {
            $timeout(function() {
              $location.path(id);
            }, 300);
          }

        }
      };

      $scope.checkEmailCert = function() {
        var url = "/cgi-bin/webra.fcgi?user/manage";
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        url = url + "?" + timestamp + rand;
        httpModule.get(url, "").
        then(
          function(data) {
            for(var i=0;i<data.data.data.manage.user_count;i++){
              if(loginModule.getID() == data.data.data.manage["userid_"+i]){
                if(data.data.data.manage["email_certification_"+i]==false){
                  if( ( infoModule.vendor == 'ITX' || infoModule.vendor == 'DAYOU' )  && ( data.data.data.manage["auth_popup_"+i] == true ) ) 
                    return false;
                  else{
                    var registedEmail = data.data.data.manage["email_"+i];
                    $timeout(function(){
                        var modalInstance = init_modal('views/modal/email_authentication.html', 'emailAuthCtrl'
                        , false,
                        {
                          registedEmail : registedEmail
                        }
                        , true/* hidePlayer */);
                        return true;
                    },1000,true);
                  }
                }
              }
            }
          });
      };

      $scope.checkAgrPolicy = function(param_channel) {
        loginModule.hidePlayer();
        setTimeout(function() {
          init_modal('views/modal/dev_info_agreement.html', 'DevInfoAgrementCtrl', "md", null, null, param_channel);
        }, 1000);
      };

      $scope.$on('header:noframe', function(event, data) {
        $scope.noFrameCheck();
      });

      $scope.$on('login:need', function(event, data) {
        $scope.loginInfo = false;
      });

      $scope.$on('login:success', function(event, data) {
        var permission = loginModule.getPermission();

        setTimeout(function() {
          if(infoModule.getAgrPolicy() == false) {
            $scope.checkAgrPolicy();
          } else {
            $scope.checkEmailCert();
          }
        }, 1000);

        if(permission["REMOTE"] == loginModule.permission["NO_PERMISSION"]){
          $scope.loginInfo = false;
        } else {
          $scope.loginInfo = true;
          $scope.userId = loginModule.getID();
        }
      });

      $scope.$on('logout:success', function(event, data) {
        $scope.loginInfo = false;
      });

      $scope.$on('login:keep', function(event, data) {
        var permission = loginModule.getPermission();
        if(permission["REMOTE"]){
          $scope.loginInfo = false;
        } else {
          $scope.loginInfo = true;
          $scope.userId = loginModule.getID();
        }
      });

      $scope.$on('login:keep', function(event, data) {
        var permission = loginModule.getPermission();
        if(permission["REMOTE"]){
          $scope.loginInfo = false;
        } else {
          $scope.loginInfo = true;
          $scope.userId = loginModule.getID();
        }
      });

      $scope.$on('player:playback:exit', function(event, data) {
        $scope.isLive = "LIVE";
      });

      $scope.$on('player:playback:play', function(event, data) {
        if(browserModule.isIE() || browserModule.isNonActivexSupportBrowser()) {
          var url = $location.$$url.split('/');
          if(url[1].indexOf("live") != -1){
            $scope.isLive = "PLAYBACK";
          }
        }
      });

      $scope.$on('$locationChangeSuccess', function(event) {
        $scope.isLive = "LIVE";
      });

      $scope.$on('setup:save:agr_policy:success', function(event) {
        $scope.checkEmailCert();
      });

      $scope.$on('setup:check:agr_policy', function(event, data) {
        $scope.checkAgrPolicy(data);
      });

      $scope.logout = function() {
        loginModule.logoutRequest();
      };
        $scope._initController();
    })
    .controller('emailAuthCtrl',
      function ($scope,httpModule, infoModule, loginModule,$modalInstance,$modal,validateModule,languageModule, $window, modalParamData, waitModal, noticeModal) {

        var show_alert_msg = function( msg ){
          $scope.alert_show = true;
          $scope.alert_msg = msg ;
        }
        var hide_msg = function(){
          $scope.alert_show = false;
        }
        
        var change_state_to_initialize = function(){
          $scope.isRequestedCertificationCode = false;
          $scope.isNotLiveCertificationCode = true;
          $scope.isNotCertified = true;

          $scope.timeout=600;
          $scope.timer = "00:00";
          $scope.input_auth_codes = "";
          $scope.timer_interval = null;

          show_alert_msg("");
          hide_msg();
        }

        var change_state_to_requested_auth_code = function(){
          $scope.isRequestedCertificationCode = true;
          $scope.isNotLiveCertificationCode = false;
          $scope.isNotCertified = true;
        }

        var change_state_to_is_certified = function(){
          $scope.isRequestedCertificationCode = true;
          $scope.isNotLiveCertificationCode = true;
          $scope.isNotCertified = false;

          $scope.timer = "00:00";
          clearInterval($scope.timer_interval);
        }


        change_state_to_initialize();
        $scope.email_address = modalParamData.registedEmail;
        $scope.auth_hide=false;
        $scope.showAuthPopup = ( infoModule.vendor == "ITX" || infoModule.vendor == "DAYOU" ); 

        $scope.send_auth_code = function (email) {
          waitModal.show();
          if(!validateModule.email_validate(email)){
            show_alert_msg("E-mail format error!");
          }else {
            show_alert_msg("Process is running...");

            var params = "";
            params = {
              "manage":{
                "address" : email
              }
            };
            var url = "user/manage/email_address";
            httpModule.put(url, params)
            .then(sendAuthCodeControl, sendAuthCodeFail);
          
          }
        };

        
        var sendAuthCodeControl = function(data) {
          if (data.data.status == 200 && data.config.data.manage.address){
            show_alert_msg("Sending a verification code succeeded.");
            change_state_to_requested_auth_code();

            $scope.timer_interval = setInterval(function() {
              var min = Math.floor($scope.timeout/60);
              var sec = parseInt($scope.timeout%60);
              if (min.toString().length==1) min = "0" + min;
              if (sec.toString().length==1) sec = "0" + sec;
              $scope.timer = min + ":" + sec;

              $scope.timeout-=1;
              if($scope.timeout<=0)  {
                change_state_to_initialize();
                clearInterval($scope.timer_interval);
              }
            }, 1000);

            $scope.alert_show = true;
          }

          return true;
        };

        var sendAuthCodeFail = function(data) {
          show_alert_msg("Sending a verification code failed.");
          return false;
        };

        $scope.check_auth_code = function (code , is_save, afterSaveReq) {
          var params = "";
          params = {
            "manage":{
              "input_auth_codes" : code,
              "address" : $scope.email_address,
              "is_save" : is_save
            }
          };
          var url = "user/manage/check_auth_code";
          if ( afterSaveReq == undefined ){
           httpModule.put(url, params)
            .then(checkAuthCodeControl, checkAuthCodeFail);
          }else{
           httpModule.put(url, params)
            .then(afterSaveReq.success, afterSaveReq.fail);
          }
        };
        
        
        var checkAuthCodeControl = function(response) {
          if( response.status == 200 ){
            if( response.data.data.manage.authCodeFlag==true ){
              change_state_to_is_certified();
              show_alert_msg("Verification code is correct.");
            }
            else if(response.data.data.manage.authCodeFlag==false){
              show_alert_msg("Verification code is incorrect.");
            }
          }else{
            show_alert_msg("DATA SEND ERROR");
          }
        };

        var checkAuthCodeFail = function(response) {
          show_alert_msg("DATA SEND ERROR");
        };

        $scope.cancel = function () {
          $modalInstance.dismiss('cancel');
          
          //delete activex.
          $scope.$broadcast('ax_destroy');
          var activex = document.getElementById('ActivexPlayerObject');
          
          if (activex)
          {
            try {
              activex.parentNode.removeChild(activex);
              angular.element(activex).empty();
              activex.length = 0;
              activex.prototype = null;
              activex = null;
            }
            catch (e)
            {
              
            }
          }

          if($scope.auth_hide == true ){
            var params = {
              "manage":{
              }
            };
            var url = "user/manage/auth_popup_hide";
            httpModule.put(url, params).then(function(){
              window.location.reload();
            }, function(){
              show_alert_msg("DATA SEND ERROR");
            });
          }else{
            window.location.reload();
          }
      
          loginModule.showPlayer();
        };

        $scope.ok = function () {
          $scope.check_auth_code($scope.input_auth_codes , true,
            {
              success : afterSaveSuccess,
              fail : afterSaveFail
            });
        };

        var afterSaveSuccess = function(response){
          if( response.status == 200 ){
            show_alert_msg("A configuration was saved.");
            $modalInstance.dismiss('cancel');
            loginModule.showPlayer();
          }else{
            show_alert_msg("DATA SEND ERROR");
          }
        }
        var afterSaveFail = function(){
          show_alert_msg("DATA SEND ERROR");
        }

        var scmCallbackEmailVerification = function(callbackMsg) {
          var error_code = callbackMsg.data.error_code;
          scmModule.unregist("INFY_EMAIL_VERIFICATION_RESULT");
          waitModal.hide();
          // alert(callbackMsg.data.error_code);
          if(error_code == 0) { // SUCCESS
            noticeModal.show("NOTICE", languageModule.getString('Sending a verification code succeeded.'), "sm");
          } else {
          // error_code == 1 : FAIL
            noticeModal.show("NOTICE", languageModule.getString('Sending a verification code failed.'), "sm");
          }
        }

        scmModule.regist("INFY_EMAIL_VERIFICATION_RESULT", scmCallbackEmailVerification);

  })
  .controller('ChangePasswordCtrl',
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

        if(infoModule.vendor.indexOf("VIDECON") < 0){
          if($scope.need_passwd == "1234" || $scope.need_passwd_confirm == "1234"){
            $scope.alert_msg = "It can't be used as user password.";
            $scope.alert_show = true;
            return false;
          }
        }

        var enhancedpw = validateModule.enhancedPasswd(loginModule.getID(), $scope.need_passwd);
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
        };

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
      };
  })
  .controller('DevInfoAgrementCtrl',
    function ($scope, $rootScope, $modalInstance, $location, validateModule, infoModule, loginModule, httpModule, languageModule, gettextCatalog, aiChannelData) {
      var urlhref = location.href;
      $scope.arg_policy = false;

      $scope.close = function () {
        if($scope.arg_policy) {
          $scope.updateAgrPolicy();
        } else {
          $rootScope.$broadcast('setup:agr_policy:close', aiChannelData);
        }
        if(urlhref.indexOf("live") >= 0) {
          setTimeout(function() {
            loginModule.showPlayer();
            $rootScope.$broadcast('setup:save:agr_policy:success');
          }, 1000);
        }
        
        $modalInstance.close();
      }

      $scope.updateAgrPolicy = function(){
        var params = "";
        params = {
          "agr_policy":{
            "agr_policy" : $scope.arg_policy
          }
        };

        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var option = "";
        var url = "network/ipsetup/set_agr_policy";

        httpModule.post(url + "?" + timestamp + rand, params);
          // .then(setArgPolicySuccess, setArgPolicyFail);
      };

      // var setArgPolicySuccess = function(data) {
      //   $rootScope.$broadcast('setup:save:agr_policy:success');
      // };

      // var setArgPolicyFail = function(data) {
      // };
  });
