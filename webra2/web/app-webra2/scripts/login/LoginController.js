'use strict';

var QNA_COUNT = 3;
var QUESTION_LIST = [
  {value:0, question:'When you were young, what did you want to be when you grew up?'},
  {value:1, question:'Who was your childhood hero?'},
  {value:2, question:'What is your dream holiday destination?'},
  {value:3, question:'What is the name of your first pet?'},
  {value:4, question:'What was your first car?'},
  {value:5, question:'What is your mother’s maiden name?'},
  {value:6, question:'What primary school did you attend?'},
  {value:7, question:'What is the name of the town where you were born?'},
  {value:8, question:'In what city or town did your parents meet?'},
  {value:9, question:'In what city or town was your first job?'},
  {value:10, question:'What is the name of the street you grew up on?'},
];

angular.module('webra.login', [
    'webra.module.login',
    'webra.widget.trustsite'
  ])
  .controller('LoginCtrl',
    function ($scope, $rootScope, $location, loginModule, trustsiteWidget,$modal,infoModule, validateModule, languageModule, httpModule, noticeModal) {
      $scope.question_show = false;
      $scope.questionBox = [];
      $scope.questionList = QUESTION_LIST;

      if(infoModule.vendor == 'VIDECON') {
        $scope.question_show = true;
      }
  
      for(var i = 0; i < QNA_COUNT; i++) {
        $scope.questionBox.push({new_question:'', new_answer:''});
      }
      
      $scope.loginInit = function() {
        $scope.is_password_init = false;
        $scope.is_confirm_email = false;
        $scope.is_enhanced_pw = infoModule.enhanced_pw;
        $scope.passwdChangeHideVendor = infoModule.vendor.indexOf('VIDECON') >= 0;
        $scope.combination_count_limit = 3;
        $scope.result_validate_password = 0;
        $scope.isLoginPage = false;
        $scope.new_pass = "";

        setTimeout(function() {
          loginModule.update();
          loginModule.lockAutoLogout();
        },50);

        $scope.isCheckedPwInit();
        $scope.isCheckedPwRule();
        $scope.isCheckedEmailInit();
        $scope.registScm();

        $scope.intervalCheckedPwInit = setInterval(function() {
          infoModule.get_device_info();
          $scope.isCheckedPwInit();
        }, 3000);
        
        if(infoModule.vendor == 'VIDECON') {
          $scope.style_center = {
            'width' : '24%'
          };
        }
      };

      $scope.registScm = function() {
        scmModule.regist("IRPL_BOOT_NODISK", _scm_callback_nodisk_close_from_set);
        scmModule.regist("IRPL_BOOT_DISK_CONFLICT", _scm_callback_disk_conflict_close_from_set);
      };

      $scope.unregistScm = function() {
        scmModule.unregist("IRPL_BOOT_NODISK");
        scmModule.unregist("IRPL_BOOT_DISK_CONFLICT");
      };

      $scope.isCheckedPwInit = function() {
        $scope.is_password_init = infoModule.is_default_pw;
        
        if(infoModule.vendor.indexOf("VIDECON") >= 0) {
          $scope.combination_count_limit = 4;
        } 

        if($scope.is_password_init == false) {
          $scope.isLoginPage = true;
        }
      };

      $scope.isCheckedPwRule = function() {
        if($scope.is_enhanced_pw) $scope.result_validate_password = validateModule.enhancedPasswd("ADMIN", $scope.new_pass, $scope.combination_count_limit);
      };
      
      $scope.isCheckedEmailInit = function() {
        $scope.is_confirm_email = false;
        
        if(infoModule.vendor.indexOf("VIDECON") >= 0) {
          $scope.is_confirm_email = true;
        }
      };

      $scope.login = function(){
        $scope.login_error = false;

        if($scope.login_user == undefined || $scope.login_pass == undefined){
          $scope.login_error = true;
          return;
        }
        // console.log($scope.login_user);
        // console.log($scope.login_pass);

        infoModule.get_device_info();
        if(infoModule.boot_event_status < 0) {
          loginModule.loginRequest($scope.login_user, $scope.login_pass);
        } else {
          $scope.checked_boot_event($scope.isLoginPage);
        }
      };

      $scope.changeNewPassword = function() {
        if($scope.new_pass.length > 16) {
          noticeModal.show("NOTICE", sprintf(languageModule.getString("Maximum input size is %d"), 16), "sm", null, null);
          $scope.new_pass = $scope.new_pass.substring(0, 16);
        }
  
        $scope.result_validate_password = validateModule.enhancedPasswd("ADMIN", $scope.new_pass, $scope.combination_count_limit);
        if($scope.result_validate_password == 0) {
          $scope.alert_show2 = false;
        }
      };

      $scope.changeConfirmPassword = function() {
        if($scope.confirm_pass.length > 16) {
          noticeModal.show("NOTICE", sprintf(languageModule.getString("Maximum input size is %d"), 16), "sm", null, null);
          $scope.confirm_pass = $scope.confirm_pass.substring(0, 16);
        }
      };

      $scope.isErrorEnhancedPassword = function(param_index) {
        if(param_index>=0 && $scope.is_enhanced_pw==true) {
          return (($scope.result_validate_password & (1<<param_index)) != 0);
        }
  
        if($scope.result_validate_password > 0 && $scope.is_enhanced_pw==true) {return true;}
        return false;
      };

      $scope.setPassword = function() {
        var timestamp = new Date().getTime();
        var urlpath = 'user/manage/set_pass_for_initpw' + '?' + timestamp;
        var option = {'cache': false};
        var question = [];
        var answer = [];
        var question_value = false;

        for(var i = 0; i < QNA_COUNT; i++){
          if(!$scope.questionBox[i].new_question) {
            question_value = true;
          } else {
            question[i] = $scope.questionBox[i].new_question.value;
            answer[i] = $scope.questionBox[i].new_answer.toLowerCase();
          }
        }

        var params = {
          "manage": {
            "login_user" : "ADMIN",
            "login_pass" : $scope.new_pass,
            "login_email" : $scope.new_email,
            "question0" : question[0],
            "question1" : question[1],
            "question2" : question[2],
            "answer0" : answer[0],
            "answer1" : answer[1],
            "answer2" : answer[2]
          }
        }

        //PW check start
        var enhancedpw = validateModule.enhancedPasswd("ADMIN", $scope.new_pass);
        if($scope.is_enhanced_pw){
          if(enhancedpw){
            switch(enhancedpw){
              default:
                // TODO case ó��.
                // "A password must satisfy the following rules:"
                // "1. Must be greater than 8 characters and less than 16 characters long."
                // "2. Must use more than 2 categories among the english capital letters, english lowercase letters, special characters or numerics."
                // "3. The same characters cannot be repeated more than 3 times."
                // "4. You cannot use more than three sequential numbers or letters."
                // "5. The corresponding ID cannot be used as part of the password."
                $scope.alert_msg2 = "Please enter a password. or Invalid Password!";
                break;
            }

            $scope.alert_show2 = true;

            return false;
          }
        }

        if(!validateModule.user_passwd_validate($scope.new_pass))
        {
          $scope.alert_msg2 = 'Invalid Password!';
          $scope.alert_show2 = true;

          return false;
        }

        if($scope.new_pass != $scope.confirm_pass)
        {
          $scope.alert_msg2 = 'Password doesn\'t match confirmation.';
          $scope.alert_show2 = true;
          return false;
        }

        if( infoModule.vendor.indexOf("VIDECON") < 0 ){
          if($scope.new_pass == "1234" ||  $scope.confirm_pass == "1234") {
            $scope.alert_msg2 = "It can't be used as user password.";
            $scope.alert_show2 = true;
            return false;
          }
        }
        
        if($scope.isEnhancedPassword == false && $scope.new_pass.length > 16) {
          $scope.alert_msg2 = 'Passwords can be no longer than 16 characters.';
          $scope.alert_show2 = true;
          return false;
        }
        //PW check end

        //E-mail check 
        if($scope.passwdChangeHideVendor) {
          if($scope.new_email == undefined || $scope.new_email == null || $scope.new_email == "") {
            noticeModal.show("NOTICE", languageModule.getString('Please input an e-mail address.'), "sm");
            return false;
          }
            
          if($scope.confirm_email == undefined || $scope.confirm_email == null || $scope.confirm_email == "") {
            noticeModal.show("NOTICE", languageModule.getString('Please input confirm e-mail.'), "sm");
            return false;
          }

          if(validateModule.email_validate($scope.new_email) == false) {
            noticeModal.show("NOTICE", languageModule.getString('Please check the E-mail.'), "sm");
            return false;
          }
  
          if(validateModule.email_validate($scope.confirm_email) == false) {
            noticeModal.show("NOTICE", languageModule.getString('Please check the E-mail.'), "sm");
            return false;
          }
  
          if($scope.new_email != $scope.confirm_email) {
            noticeModal.show("NOTICE", languageModule.getString("E-mail doesn't match confirmation."), "sm");
            return false;
          }

          if(answer[0] || answer[1] || answer[2]) {
            if(question_value){
              noticeModal.show("NOTICE", languageModule.getString("Please choose questions."), "sm");
              return false;
            }
    
            if(question[0] === question[1] || question[1] === question[2] || question[2] === question[0]){
              noticeModal.show("NOTICE", languageModule.getString("Duplicate question. Please select another question."), "sm");
              return false;
            }
            
            if(!answer[0] || !answer[1] || !answer[2]) {
              noticeModal.show("NOTICE", languageModule.getString("Please input answers for each question."), "sm");
              return false;
            }
          }
        }

        httpModule.put(urlpath, params)
        .then(function(){
          var isLoginPage = $scope.isLoginPage;
          $scope.new_pass = "";
          $scope.confirm_pass = "";
          $scope.alert_msg2 = "";
          $scope.alert_show2 = false;
          noticeModal.show('NOTICE', languageModule.getString('Changing password is complete.') +'\n'+ languageModule.getString('Please wait...'), 'sm', null, null, null, true);
          setTimeout(function() {
            $rootScope.$broadcast('notice:hide');
            infoModule.get_device_info();
            if(infoModule.boot_event_status < 0) {
              // location.reload();
            } else {
              $scope.checked_boot_event(isLoginPage);
            }
          }, 5500);
        }, function(){

        });
      };

      $scope.checkEmailCert = function() {
        var url = "/cgi-bin/webra.fcgi?user/manage";
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var registedEmail = $scope.new_email;
        
        url = url + "?" + timestamp + rand;

        //E-mail check 
        if($scope.new_email == undefined || $scope.new_email == null || $scope.new_email == "") {
          noticeModal.show("NOTICE", languageModule.getString('Please input an e-mail address.'), "sm");
          return false;
        }
        
        if($scope.confirm_email == undefined || $scope.confirm_email == null || $scope.confirm_email == "") {
          noticeModal.show("NOTICE", languageModule.getString('Please input confirm e-mail.'), "sm");
          return false;
        }

        if(validateModule.email_validate($scope.new_email) == false) {
          noticeModal.show("NOTICE", languageModule.getString('Please check the E-mail.'), "sm");
          return false;
        }

        if(validateModule.email_validate($scope.confirm_email) == false) {
          noticeModal.show("NOTICE", languageModule.getString('Please check the E-mail.'), "sm");
          return false;
        }

        if($scope.new_email != $scope.confirm_email) {
          noticeModal.show("NOTICE", languageModule.getString("E-mail doesn't match confirmation."), "sm");
          return false;
        }

        setTimeout(function(){
          var modalInstance = $scope.init_modal('views/modal/email_authentication.html', 'emailInitAuthCtrl'
          , false,
          {
            registedEmail : registedEmail
          }
          , false/* hidePlayer */);
          return true;
        }, 500,true);
      };

      $scope.checked_boot_event = function(isLoginPage) {
        var userData = {
          id: $scope.login_user,
          pw: $scope.login_pass
        }
        $scope.init_modal('views/modal/confirm.html', 'bootEventCtrl', "sm", infoModule.boot_event_status, isLoginPage, userData);
      };

      $rootScope.$on('login:fail:notready', function(event, data) {
        $scope.login_error = false;
        $scope.device_error = true;
        $scope.remote_error = false;
        $scope.login_locked = false;
      });

      $rootScope.$on('login:locked', function(event, data) {
        $scope.login_error = false;
        $scope.device_error = false;
        $scope.remote_error = false;
        $scope.login_locked = true;
      });

      $rootScope.$on('login:fail', function(event, data) {
        $scope.login_error = true;
        $scope.device_error = false;
        $scope.remote_error = false;
        $scope.login_locked = false;
      });

      $rootScope.$on('login:fail:remote', function(event, data) {
        $scope.login_error = false;
        $scope.device_error = false;
        $scope.remote_error = true;
        $scope.login_locked = false;
      });


      $rootScope.$on('login:success', function(event, data) {
        clearInterval($scope.intervalCheckedPwInit);
        $scope.login_error = false;
        $scope.device_error = false;
        $scope.remote_error = false;
        $scope.login_locked = false;
        $location.url("/live");
      });

      $rootScope.$on('logout:success', function(event, data) {
        $scope.login_error = false;
        $scope.device_error = false;
        $scope.login_locked = false;
        // $scope.remote_error = false;
      });

      $rootScope.$on('login:keep', function(event, data) {
        $scope.login_error = false;
        $scope.device_error = false;
        $scope.remote_error = false;
        $scope.login_locked = false;
      });

      $scope.init_modal = function(url, ctrl, size, data, isLoginPage, userData) {
      var modalInstance = $modal.open({
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : false,

        resolve: {
          modalParamData: function () {
            return data;
          },
          isLoginPage: function () {
            return isLoginPage;
          },
          userData: function () {
            return userData;
          }
        }
      });

      loginModule.hidePlayer();

      return modalInstance;
    };

    $scope.forgotPWD = function () {
      var modalInstance = $scope.init_modal('views/modal/user_authentication.html', 'userAuthCtrl');
      /*for(var i=0;i<infoModule.data.data.user_count;i++){
        if(infoModule.data.data["email_certification_"+i]==false){
          $scope.alert_msg = "To protect your data, unauthenticated e-mail addresses may not be used for recovering a forgoteen password.";
          $scope.alert_show = true;
        }else if(infoModule.data.data["email_certification_"+i]==true){
          var modalInstance = $scope.init_modal('views/modal/user_authentication.html', 'userAuthCtrl');
        }
      }*/
    };

    $scope.clicked =function (id) {
      if(id==id.indexOf("forgotPWD")){
        $scope.showlogin = false;
      }
      else $scope.showlogin=true;
    };
    
    var _scm_callback_nodisk_close_from_set = function(data) {
      $rootScope.$broadcast('IRPL_BOOT_NODISK');
    };

    var _scm_callback_disk_conflict_close_from_set = function(data) {
      $rootScope.$broadcast('IRPL_BOOT_DISK_CONFLICT');
    };


  })
  .controller('userAuthCtrl',
    function ($scope,httpModule, infoModule, loginModule,$modalInstance,$modal,validateModule,languageModule, noticeModal) {
      $scope.init_modal = function(url, ctrl,size) {
      var modalInstance = $modal.open({
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : false
      });
      
      return modalInstance;
    };
      $scope.inputuserId;
      $scope.send_email_auth=false;
      $scope.check_auth_codeFlag=false;
      $scope.timeout=false;
      $scope.email_validate=false;
      $scope.alert_msg  = "";
      $scope.alert_show = false;
      $scope.alert_show3 = false;
      $scope.time=600;
      $scope.input_auth_codes = "";
      $scope.question_show = false;
      $scope.is_question_pw_reset = infoModule.question_pw_reset;
      var question = [];
      var answer = [];

      $scope.questionBox = [];
      $scope.questionList = QUESTION_LIST;

      if(infoModule.vendor == 'VIDECON') {
        $scope.question_show = true;
      }

      for(var i = 0; i < QNA_COUNT; i++) {
        $scope.questionBox.push({new_question:'', new_answer:''});
      }

      $scope.get_questions = function(){
        var params = {
          "manage":{
            "userId" : $scope.userId2,
          }
        };

        var url = "user/manage/get_question";
        httpModule.put(url, params)
        .then(getQuestionSucc, getQuestionFail); 
      }

      var getQuestionSucc = function (response) {
        for(var i = 0; i < QNA_COUNT; i++) {
          $scope.questionBox[i].new_question = $scope.questionList[response.data.data.manage['question'+i]];
        }
      }
  
      var getQuestionFail = function (response) {
        if(response.status == 517)
          noticeModal.show("WARNING", languageModule.getString("User ID has not been registered."), "sm");
      }

      $scope.radio_change = function(){
        $scope.recoveryType = parseInt($scope.recoveryType);
      }

      $scope.send_auth_code = function (userId,data) {
        if( $scope.userId.trim() == "" ){
          $scope.alert_msg = "Please input user ID." ;
          $scope.alert_show = true;
          $scope.send_email_auth=false;

          return false;
        }

        if(!validateModule.email_validate(data)){
          $scope.alert_msg = "E-mail format error!" ;
          $scope.alert_show = true;
          $scope.send_email_auth=false;
          
          return false;
        }

        $scope.alert_msg = "Process is running...";
        $scope.alert_show = true;

        var params = {
          "manage":{
            "address" : data,
            "userId" : userId
          }
        };

        var url = "user/manage/email_address_for_findpw";
        httpModule.put(url, params)
        .then(sendAuthCodeControl, sendAuthCodeFail);

        
      };

        var sendAuthCodeControl = function(response) {
          var fail_status = response.data.data.manage.fail_status;
          $scope.alert_show = true;
          $scope.send_email_auth = false;
          switch( fail_status ){
            case -1 :
              $scope.alert_msg = "User ID has not been registered.";
              return false;
            case -2 :
              $scope.alert_msg = "To protect your data, unauthenticated e-mail addresses\nmay not be used for recovering a forgotten password." ;
              return false;
            case -3 :
              $scope.alert_msg = "User authentication failed.";
              return false;
            default :
              $scope.alert_msg = "Sending a verification code succeeded.";
              $scope.alert_show = true;
              $scope.send_email_auth = true;
    
              setInterval(function() {
                var min = Math.floor($scope.time/60);
                var sec = parseInt($scope.time%60);
                if (min.toString().length==1) min = "0" + min;
                if (sec.toString().length==1) sec = "0" + sec;
                $scope.timer = min + ":" + sec;
      
                $scope.time-=1;
                if($scope.time<=0)  {
                  $scope.timer = "00" + ":" + "00";
                  $scope.timeout=true;
                  clearInterval(this);
                }
              }, 1000);

              return $scope.send_email_auth;
          }
            
        }

        var sendAuthCodeFail = function(response) {
          $scope.alert_msg = "Sending a verification code failed.";
          $scope.alert_show = true;
          $scope.send_email_auth = false;
          return false;
        };

        $scope.check_auth_code = function (data) {
          var params = "";
          params = {
            "manage":{
              "input_auth_codes" : data,
              "authCodeFlag" : false,
              "is_save": false
            }
          };
          var url = "user/manage/check_auth_code";
          httpModule.put(url, params)
          .then(checkAuthCodeControl, checkAuthCodeFail);
        };
        var checkAuthCodeControl = function(response) {
          if(response.data.data.manage.authCodeFlag==true){
            $scope.alert_msg = "Verification code is correct.";
            $scope.check_auth_codeFlag=true;
            $scope.alert_show = true;
          }
          else if(response.data.data.manage.authCodeFlag==false){
            $scope.alert_msg = "Verification code is incorrect.";
            $scope.check_auth_codeFlag=false;
            $scope.alert_show = true;
          }
        };
        var checkAuthCodeFail = function(response) {
          $scope.alert_msg = "Verification code is incorrect.";
          $scope.check_auth_codeFlag=false;
          $scope.alert_show = true;
        };

      $scope.ok = function (userId, userId2) {
        if($scope.recoveryType) {
          var question_value = false;

          for(var i = 0; i < QNA_COUNT; i++){
            if(!$scope.questionBox[i].new_question) {
              question_value = true;
            } else {
              question[i] = $scope.questionBox[i].new_question.value;
              answer[i] = $scope.questionBox[i].new_answer.toLowerCase();
            }
          }

          if(!$scope.userId2){
            noticeModal.show("WARNING", languageModule.getString("Please input user ID."), "sm");
            return false;
          }

          if(question_value){
            noticeModal.show("WARNING", languageModule.getString("Please choose questions."), "sm");
            return false;
          }

          if(question[0] === question[1] || question[1] === question[2] || question[2] === question[0]){
            noticeModal.show("WARNING", languageModule.getString("Duplicate question. Please select another question."), "sm");
            return false;
          }
          
          if(!answer[0] || !answer[1] || !answer[2]) {
            noticeModal.show("WARNING", languageModule.getString("Please input answers for each question."), "sm");
            return false;
          }

          $scope.inputuserId = userId2;
          var params = {
            "manage":{
              "userId" : userId2,
              "question0" : question[0],
              "question1" : question[1],
              "question2" : question[2],
              "answer0" : answer[0],
              "answer1" : answer[1],
              "answer2" : answer[2]
            }
          };

          var url = "user/manage/validate_question";
          httpModule.put(url, params)
          .then(checkQuestionControl, checkQuestionFail); 
        } else {
          $scope.inputuserId = userId;
          var init_modal = function(url, ctrl, inputuserId, input_auth_codes, recoveryType) {
            var modalInstance = $modal.open({
              templateUrl: url,
              controller: ctrl,
              backdrop : 'static',
              keyboard : false,
              resolve: {
                inputuserId: function () {
                  return inputuserId;
                },
                auth_codes: function() {
                  return input_auth_codes;
                },
                recoveryType: function() {
                  return recoveryType;
                }
              }
            });

          return modalInstance;
          };
          $modalInstance.dismiss('cancel');
          
          var modalInstance = init_modal('views/modal/find_password.html', 'ChangePasswordCtrl',$scope.inputuserId, $scope.input_auth_codes, $scope.recoveryType);
        }
      }

      var checkQuestionControl = function () {
        var init_modal = function(url, ctrl, inputuserId, input_auth_codes, recoveryType) {
          var modalInstance = $modal.open({
            templateUrl: url,
            controller: ctrl,
            backdrop : 'static',
            keyboard : false,
            resolve: {
              inputuserId: function () {
                return inputuserId;
              },
              auth_codes: function() {
                return input_auth_codes;
              },
              recoveryType: function() {
                return recoveryType;
              }
            }
          });

        return modalInstance;
      };
      $modalInstance.dismiss('cancel');
      var modalInstance = init_modal('views/modal/find_password.html', 'ChangePasswordCtrl', $scope.inputuserId, $scope.input_auth_codes, $scope.recoveryType);
    }

    var checkQuestionFail = function (response) {
      if(response.status === 517) {
        noticeModal.show("WARNING", languageModule.getString("User ID has not been registered."), "sm");
      } else if(response.status === 515) {
        noticeModal.show("WARNING", languageModule.getString("Selected question does not match the registered question."), "sm");
      } else if(response.status === 516) {
        noticeModal.show("WARNING", languageModule.getString("Answer does not match the registered answer."), "sm");
      }
    }

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  })
  .controller('ChangePasswordCtrl',
    function ($scope, $modalInstance, $location, validateModule, infoModule, loginModule, httpModule, noticeModal, languageModule, inputuserId, auth_codes, recoveryType) {
      $scope.is_enhanced_pw = infoModule.enhanced_pw;
      $scope.inputuserId = inputuserId;
      $scope.auth_codes = auth_codes;
      $scope.need_passwd = "";
      $scope.need_passwd_confirm = "";
      $scope.alert_msg  = "";
      $scope.alert_show = false;

      $scope.combination_count_limit = (infoModule.vendor.indexOf("VIDECON") >= 0) ?  4 : 3; 

      $scope.changePasswordInit = function() {
        $scope.isCheckedPwRule();
      };

      $scope.isCheckedPwRule = function() {
        if($scope.is_enhanced_pw) $scope.result_validate_password = validateModule.enhancedPasswd(inputuserId, $scope.need_passwd, $scope.combination_count_limit);
      };

      $scope.changeNewPassword = function() {
        if($scope.need_passwd.length > 16) {
          noticeModal.show("NOTICE", sprintf(languageModule.getString("Maximum input size is %d"), 16), "sm", null, null);
          $scope.need_passwd = $scope.need_passwd.substring(0, 16);
        }
  
        $scope.result_validate_password = validateModule.enhancedPasswd(inputuserId, $scope.need_passwd, $scope.combination_count_limit);
        if($scope.result_validate_password == 0) {
          $scope.alert_show = false;
        }
      };

      $scope.changeConfirmPassword = function() {
        if($scope.need_passwd_confirm.length > 16) {
          noticeModal.show("NOTICE", sprintf(languageModule.getString("Maximum input size is %d"), 16), "sm", null, null);
          $scope.need_passwd_confirm = $scope.need_passwd_confirm.substring(0, 16);
        }
      }

      $scope.isErrorEnhancedPassword = function(param_index) {
        if(param_index>=0 && $scope.is_enhanced_pw==true) {
          return (($scope.result_validate_password & (1<<param_index)) != 0);
        }
  
        if($scope.result_validate_password > 0 && $scope.is_enhanced_pw==true) {return true;}
        return false;
      };

      $scope.cancel = function() {
        $modalInstance.dismiss('close');
      };

      $scope.ok = function () {
        //PW check start
        var enhancedpw = validateModule.enhancedPasswd(inputuserId, $scope.need_passwd);
        if($scope.is_enhanced_pw){
          if(enhancedpw){
            switch(enhancedpw){
              default:
                // TODO case ó��.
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

        if($scope.need_passwd == "1234" || $scope.need_passwd_confirm == "1234"){
          $scope.alert_msg = "It can't be used as user password.";
          $scope.alert_show = true;

          return false;
        }

        if($scope.need_passwd.length > 16) {
          $scope.alert_msg = 'Passwords can be no longer than 16 characters.';
          $scope.alert_show = true;
          return false;
        }

        

        $scope.updateUserPass();
        $modalInstance.dismiss('close');

      };

      $scope.updateUserPass = function(userpass){
        var params = "";
        params = {
          "manage":{
            "user_id" : $scope.inputuserId,
            "user_pass" : $scope.need_passwd,
            "auth_codes" : $scope.auth_codes,
            "recoveryType" : recoveryType
          }
        };

        var option = "";
        var url = "user/manage/set_pass_for_findpw";

        httpModule.put(url, params)
          .then(changePasswordControl, changePasswordFail);

      };

      var changePasswordControl = function(data) {
        loginModule.need_change_pw = false;
        $modalInstance.close();
        noticeModal.show('NOTICE', languageModule.getString('Changing password is complete.'));
      };

      var changePasswordFail = function(data) {
        if(data.status == 506){
          noticeModal.show('NOTICE', languageModule.getString("NVR setup is being configured by local administrator.!"));
        } else if(data.status == 507){
          noticeModal.show('NOTICE', languageModule.getString("NVR Archiving is being configured by local administrator.!"));
        } else if(data.status == 508){
          noticeModal.show('NOTICE', languageModule.getString("NVR Backup is being configured by local administrator.! "));
        } else if(data.status == 511 || data.status == 403){
          noticeModal.show('NOTICE', languageModule.getString("Check the old password."));
        } else {
          noticeModal.show('NOTICE', languageModule.getString("FAIL"));
        }
      };

      $scope.changePasswordInit();
  })
  .controller('bootEventCtrl', function ($scope, infoModule, modalParamData, isLoginPage, userData, httpModule, $modalInstance, noticeModal, loginModule) {
    $scope.modal_text = "";
    $scope.disabled_ok_btn = false;
    $scope.hide_ok_btn = false;
    $scope.param_data = modalParamData;

    switch($scope.param_data) {
      case 0 :
        $scope.modal_text = "No disk detected.\nAre you continue to boot up?";
        break;
      case 1 :
        $scope.modal_text = "All disks need to be formatted.\nDo you want to format all disk(s)?";
        break;
    }

    $scope.send_boot_event = function(status) {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var params = {
        "boot_event":{
          "status": status
        }
      };
      var url = "device/send_boot_event"

      httpModule.put(url + "?" + timestamp + rand,  params)
        .then(sendBootEventSuccess, sendBootEventFail);
    };

    var sendBootEventSuccess = function(data) {
      switch($scope.param_data) {
        case -1 : 
          if(modalParamData == 0) {
            $scope.modal_text = "This system will reboot soon because there is no disk.";
          } else if(modalParamData == 1) {
            $scope.modal_text = "This system will reboot.";
          } else {
            $scope.modal_text = "This system will reboot.";
          }
          $scope.hide_ok_btn = true;
          break;
        case 0 :
          $modalInstance.close();
          $scope.isCheckedReload();
          break;
        case 1 :
          $scope.modal_text = "Formatting...";
          $scope.disabled_ok_btn = true;
          scmModule.regist("INFY_FORMAT_CMPL", _scm_callback_format_complete);
          break;
        default :
          $modalInstance.close();
          $scope.isCheckedReload();
          break;
      }
    };

    var sendBootEventFail = function(data) {
      $modalInstance.close();
      location.reload();
    };

    var _scm_callback_format_complete = function(data) {
      $modalInstance.close();
      noticeModal.show('NOTICE', 'Format completed.', 'sm', function() {
        $modalInstance.close();
        scmModule.unregist("INFY_FORMAT_CMPL");
        $scope.isCheckedReload();
      });
    };

    $scope.ok = function() {
      $scope.send_boot_event($scope.param_data);
    };

    $scope.close = function() { 
      $scope.param_data = -1;
      $scope.send_boot_event($scope.param_data);
    };

    $scope.isCheckedReload = function() {
      if(isLoginPage) {
        loginModule.loginRequest(userData.id, userData.pw);
      } else {
        // location.reload();
      }
    };
    
    $scope.$on('IRPL_BOOT_NODISK', function(event, data) {
      $modalInstance.close();
    });

    $scope.$on('IRPL_BOOT_DISK_CONFLICT', function(event, data) {
      $modalInstance.close();
    });
  })
  .controller('emailInitAuthCtrl',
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
            var url = "user/manage/email_address_init";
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
          var url = "user/manage/init_check_auth_code";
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
          if($scope.auth_hide == true ){
            var params = {
              "manage":{
              }
            };
            var url = "user/manage/auth_popup_hide";
            httpModule.put(url, params).then(function(){
              // window.location.reload();
            }, function(){
              show_alert_msg("DATA SEND ERROR");
            });
          }else{
            // window.location.reload();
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
  .directive('ngEnter', function () {
    return function (scope, element, attrs) {
      element.bind("keydown keypress", function (event) {
        if(event.which === 13) {
          scope.$apply(function (){
            scope.$eval(attrs.ngEnter);
          });

          event.preventDefault();
        }
      });
    };
  })

  .directive('autoFocus', function($timeout) {
    return {
      restrict: 'AC',
      link: function(_scope, _element) {
        $timeout(function(){
            _element[0].focus();
        }, 0);
      }
    };
  });
