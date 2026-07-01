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

angular.module('webra.setup.user.management', [
    'webra.module.validate',
    'webra.module.info',
    'webra.module.checkPassword'
  ])
  .controller('SetupUserManagementCtrl',
    function ($scope, $log, $modal, $http, validateModule, infoModule, browserModule, noticeModal,httpModule, loginModule) {
      $scope.emailChangeFlag=false;

      $scope.$on('setup:get:data', function(event, data) {
        $scope.initController(data);
      });

      var maxUser = 120;

      $scope.isCheckableEmailNotify = function(param_index)
      {
        if(  ($scope.list_user != undefined)
          && ($scope.list_user[param_index].email != undefined)
          && ($scope.list_user[param_index].email.length == 0))
        {
          return true;
        }

        return false;
      }

      $scope.conv_covert_to_data = function(covert_data, covert_string) {
        //make data form(ex:'0010') to string form(ex:'0, 0, 1, 0')
        var string_covert = "";

        /*for(var i=0; i<$scope.MaxChannel; i++) {
          if(parseInt(covert_data[i])>0) {
            if(string_covert.length != 0) {
               string_covert += ",";
            }

            string_covert += (i+1) ;
          }
        }*/

        for(var i=0; i<32; i++) {
        string_covert += covert_data[i];
        }

        return string_covert;
      }

      $scope.list_form = function(flag_form_data){

        var list_form_str = "";
        for( var i = 0; i < infoModule.getMaxChannel(); i++ ){
          if( flag_form_data[i] == "1" )
            list_form_str += (i+1)+",";
        }

        if( list_form_str.length > 0 )
          list_form_str = list_form_str.slice( 0, list_form_str.length-1 );

        return list_form_str;
      }

      $scope.isIE = function(){
        return (browserModule.isIE() && browserModule.getInternetExplorerVersion() <= 9)
      }

      $scope.del_user = function(index_userlist) { // ADMIN only
        //$scope.data.manage.user_count--;
        var currentUserId = cookieModule.getCookieList().userid;
        var targetUserId = $scope.list_user[index_userlist].userid;

        if(currentUserId === targetUserId) {
          noticeModal.show("NOTICE", "It's unable to delete the ID.\nBecause it's a current login one.", "sm", null, null);
          return false;
        }

        for(var i = index_userlist; i < $scope.data.manage.user_count-1; i++) {
          var j = i+1;
          $scope.data.manage['userid_'+i] = $scope.list_user[j].userid;
          $scope.data.manage['passwd_'+i] = $scope.list_user[j].passwd;
          $scope.data.manage['email_'+i] = $scope.list_user[j].email;
          $scope.data.manage['email_notify_'+i] = $scope.list_user[j].email_notify;
          $scope.data.manage['email_server_'+i] = $scope.list_user[j].email_server;
          $scope.data.manage['phone_'+i] = $scope.list_user[j].phone;
          $scope.data.manage['phone_notify_'+i] = $scope.list_user[j].phone_notify;
          $scope.data.manage['group_name_'+i] = $scope.list_user[j].group_name;
          $scope.data.manage['covert_'+i] = $scope.list_user[j].covert;
          $scope.data.manage['pw_last_changed_'+i] = $scope.list_user[j].pw_last_changed;
          $scope.data.manage['expired_check_'+i] = $scope.list_user[j].expired_check;
          $scope.data.manage['init_pw_changed_'+i] = $scope.list_user[j].init_pw_changed;
          $scope.data.manage['auth_popup_'+i] = $scope.list_user[j].auth_popup;
          $scope.data.manage['question0_'+i] = $scope.list_user[j].question0;
          $scope.data.manage['question1_'+i] = $scope.list_user[j].question1;
          $scope.data.manage['question2_'+i] = $scope.list_user[j].question2;
          $scope.data.manage['answer0_'+i] = $scope.list_user[j].answer0;
          $scope.data.manage['answer1_'+i] = $scope.list_user[j].answer1;
          $scope.data.manage['answer2_'+i] = $scope.list_user[j].answer2;

          $scope.list_user[i] = $scope.list_user[j];
        }

        $scope.data.log_list['status_' + $scope.data.log_list.cnt] = "DEL";
        $scope.data.log_list['userid_' + $scope.data.log_list.cnt] = targetUserId;
        $scope.data.log_list.cnt++;

        $scope.list_user.pop();
        $scope.data.manage.user_count--;
      }

      $scope.add_user = function(user_object) { //ADMIN only
        var user_data = {
          userid: $scope.new_user.userid,
          passwd: $scope.new_user.passwd,
          email: $scope.new_user.email,
          email_notify: $scope.new_user.email_notify,
          email_server: $scope.new_user.email_server,
          phone: $scope.new_user.phone,
          phone_notify: $scope.new_user.phone_notify,
          group_name: $scope.new_user.group_name,
          covert: $scope.new_user.covert,
          pw_last_changed: $scope.new_user.pw_last_changed,
          expired_check: $scope.expired_check,
          init_pw_changed: $scope.init_pw_changed,
          auth_popup: $scope.new_user.auth_popup,
          list_form_covert: $scope.list_form($scope.new_user.covert),
          question0: $scope.new_user.question0,
          question1: $scope.new_user.question1,
          question2: $scope.new_user.question2,
          answer0: $scope.new_user.answer0,
          answer1: $scope.new_user.answer1,
          answer2: $scope.new_user.answer2,
        }

        $scope.data.manage['userid_'+$scope.data.manage.user_count] = $scope.new_user.userid;
        $scope.data.manage['passwd_'+$scope.data.manage.user_count] = $scope.new_user.passwd;
        $scope.data.manage['email_'+$scope.data.manage.user_count] = $scope.new_user.email;
        $scope.data.manage['email_notify_'+$scope.data.manage.user_count] = $scope.new_user.email_notify;
        $scope.data.manage['email_server_'+$scope.data.manage.user_count] = $scope.new_user.email_server=="1"? 1 : 0;
        $scope.data.manage['phone_'+$scope.data.manage.user_count] = $scope.new_user.phone;
        $scope.data.manage['phone_notify_'+$scope.data.manage.user_count] = $scope.new_user.phone_notify;
        $scope.data.manage['group_name_'+$scope.data.manage.user_count] = $scope.new_user.group_name;
        $scope.data.manage['covert_'+$scope.data.manage.user_count] = $scope.new_user.covert;
        $scope.data.manage['pw_last_changed_'+$scope.data.manage.user_count] = $scope.new_user.pw_last_changed;
        $scope.data.manage['expired_check_'+$scope.data.manage.user_count] = $scope.new_user.expired_check;
        $scope.data.manage['init_pw_changed_'+$scope.data.manage.user_count] = $scope.new_user.init_pw_changed;
        $scope.data.manage['auth_popup_'+$scope.data.manage.user_count] = $scope.new_user.auth_popup=="1"? 1 : 0;
        $scope.data.manage['question0_'+$scope.data.manage.user_count] = $scope.new_user.question0;
        $scope.data.manage['question1_'+$scope.data.manage.user_count] = $scope.new_user.question1;
        $scope.data.manage['question2_'+$scope.data.manage.user_count] = $scope.new_user.question2;
        $scope.data.manage['answer0_'+$scope.data.manage.user_count] = $scope.new_user.answer0;
        $scope.data.manage['answer1_'+$scope.data.manage.user_count] = $scope.new_user.answer1;
        $scope.data.manage['answer2_'+$scope.data.manage.user_count] = $scope.new_user.answer2;
        
        $scope.list_user.push(user_data);

        $scope.list_user[$scope.data.manage.user_count].covert = $scope.conv_covert_to_data($scope.new_user.covert);

        $scope.init_new_user();

        $scope.data.manage.user_count++;
      };

      $scope.syncEmailNotify = function(param_index) {
        $scope.data.manage['email_notify_'+param_index] = $scope.list_user[param_index].email_notify;
      }

      var init_modal = function(url, ctrl, size, data) {
        var config = {
          animation: $scope.animationsEnabled,
          scope: $scope,
          templateUrl: url,
          controller: ctrl,
          size : size,
          backdrop : 'static',
          keyboard : true,
          resolve: {
            items: function () {
              return $scope.items;
            },
            modeData : function(){
              return data;
            }
          },
        };

        var modalInstance = $modal.open(config);

        return modalInstance;
      };

      $scope.init_new_user = function(){
        //new user
        $scope.new_user = {
          userid : "",
          passwd : "",
          email : "",
          email_notify : false,
          email_server : 0,
          phone : "",
          phone_notify : 0,
          group_name : "ADMIN",
          covert : "00000000000000000000000000000000",
          pw_last_changed : 0,
          expired_check : 0,
          init_pw_changed : 0,
          auth_popup:1,
          question0: "",
          question1: "",
          question2: "",
          answer0: "",
          answer1: "",
          answer2: "",
        }
      }

      $scope.initController = function(data) {
        //console.log("init View Controller - User Management");

        $scope.options_on_off = [
          {"label": "ON", "value": true},
          {"label": "OFF", "value": false}
        ]

        $scope.init_new_user();

        //data for logs
        $scope.data.log_list = {};
        $scope.data.log_list.cnt = 0;
        for(var i = 0; i < 120; i++ ) {
          $scope.data.log_list['status_'+i] = "";
          $scope.data.log_list['userid_'+i] = "";
        }

        $scope.isAdmin = ( loginModule.getID() == data.manage["userid_"+0] );
        $scope.isAdminGroup = ( loginModule.getGroup() == 'ADMIN');

        //start - make user list
        $scope.list_user = new Array(parseInt(data.manage.user_count));
        for(var i=0; i<data.manage.user_count; i++) {

          $scope.list_user[i] = {
            userid : data.manage["userid_"+i],
            passwd : data.manage["passwd_"+i],
            email : data.manage["email_"+i],
            email_notify : data.manage["email_notify_"+i],
            email_server : data.manage["email_server_"+i],
            phone : data.manage["phone_"+i],
            phone_notify : data.manage["phone_notify_"+i],
            group_name : data.manage["group_name_"+i],
            covert : $scope.conv_covert_to_data(data.manage["covert_"+i]),
            pw_last_changed : data.manage["pw_last_changed_"+i],
            expired_check : data.manage["expired_check_"+i],
            init_pw_changed : data.manage["init_pw_cahgned_"+i],
            auth_popup : data.manage["auth_popup_"+i],
            itsMe : ( loginModule.getID() == data.manage["userid_"+i] ),
            list_form_covert: $scope.list_form(data.manage["covert_"+i]),
            question0 : data.manage["question0_"+i],
            question1 : data.manage["question1_"+i],
            question2 : data.manage["question2_"+i],
            answer0 : data.manage["answer0_"+i],
            answer1 : data.manage["answer1_"+i],
            answer2 : data.manage["answer2_"+i]
          }

          if ( loginModule.getID() == data.manage["userid_"+i] ){
            $scope.data.manage.login_usr_index_in_new_userset = i;
          }

          
          
          if($scope.list_user[i].email_notify == 0) {
            $scope.list_user[i].email_notify = false;
          }
          else {
            $scope.list_user[i].email_notify = true;
          }

        }
        //end - make user list
        

        $scope.pageInit($scope.data);
      };

      $scope.check_all = function(param_name, value) {
        for(var i=0; i<$scope.data.manage.user_count; i++) {

          if(value == true) {
            if(param_name == 'email_notify' && $scope.data.manage['email_'+i] == "") {
              continue;
            }
            $scope.data.manage[param_name+"_"+i] = true;
            $scope.list_user[i][param_name] = true;
          }
          else {
            $scope.data.manage[param_name+"_"+i] = false;
            $scope.list_user[i][param_name] = false;
          }
        }
      }

      $scope.modal_open = function (name, index_userlist, mode) {
        var modalInstance;
        var modalSize;
          switch(name) {
            case 'EDIT':
              $scope.index_userlist = index_userlist;
              modalInstance = init_modal('views/modal/user_edit.html', 'UserManageCtrl', 'md', 
              {
               "index_userlist" : index_userlist,
               "isAdminGroup" : $scope.isAdminGroup
              });
              break;
            case 'ADD' :
              if($scope.data.manage.user_count < maxUser)
              {
                modalInstance = init_modal('views/modal/user_add.html', 'UserAddCtrl', 'md');
              }
              break;
            case 'QUESTION' :
              if (mode == 'ADD') modalSize = 'md';
							else if (mode == 'EDIT') modalSize = 'lg';

							modalInstance = init_modal('views/modal/user_question_edit.html', 'UserQueEditCtrl', modalSize, { mode: mode });
              break;
            default :
              return;
              break;
          }
        }

        // modalInstance.result.then(function (selectedItem) {
        //   // $scope.selected = selectedItem;
        // }, function () {
        //   $log.info('Modal dismissed at: ' + new Date());
        // });

    })

  .controller('UserManageCtrl', function (doubleLoginModule,$scope, $modalInstance, validateModule, infoModule,httpModule, modeData, checkPasswordModule) {
    var initController = function() {
      doubleLoginModule.startCheck();
      //start - init
      $scope.all = true;
      $scope.list_covert = new Array(32);
      $scope.password_new = "";
      $scope.password_confirm = "";
      $scope.userIdFromDatabase = $scope.list_user[$scope.index_userlist].userid;
      $scope.result_validate_password = 0;
      $scope.result_validate_userid = 0;
      $scope.isEnhancedPassword = infoModule.enhanced_pw;
      $scope.isEnhancedUserid = infoModule.enhanced_id;
      $scope.isEnableOkButton = true;
      $scope.result_validate_password = 0;
      $scope.result_validate_userid = 0;
      $scope.checked = false;

      $scope.combination_count_limit = 3;

      $scope.showAuthPopup = ( infoModule.vendor == "ITX" || infoModule.vendor == "DAYOU" ); 

      if(infoModule.vendor.indexOf("VIDECON") >= 0) {
        $scope.combination_count_limit = 4;
      }

      $scope.alert = {
        type: 'danger',
        msg: 'message',
        show: false
      };

      $scope.validCheckPassword = function(userId, password) {
        checkPasswordModule.valid(
          userId, password,
          function _passwordCheckSuccess(_) {
            $scope.checked = true;
          },
          function _passwordCheckError(_) {
            $scope.checked = false;
            $scope.alert.msg = 'Please input valid password.';
            $scope.alert.show = true;
          });
      }

      for(var i=0; i<32; i++) {
        $scope.list_covert[i] = parseInt($scope.data.manage["covert_"+$scope.index_userlist][i]);
        $scope.all = $scope.all & $scope.list_covert[i];
      }

      $scope.isAdminGroup = modeData.isAdminGroup;


      //end - init

      $scope.all = $scope.all == 1 ? true : false;

      if($scope.isEnhancedPassword == true) {
        $scope.changeNewPassword();
      }

      if($scope.isEnhancedUserid == true) {
        $scope.changeUserid();
      }

    }

    $scope.click_all = function() {
      for(var i=0; i<32; i++) {
        $scope.list_covert[i] = $scope.all ? 1 : 0;
      }
    }

    $scope.cancel = function() {
      if($scope.data.manage["email_notify_"+$scope.index_userlist] === 0){
        $scope.list_user[$scope.index_userlist].email_notify = false;
      }else{
        $scope.list_user[$scope.index_userlist].email_notify = true;
      }
      $scope.list_user[$scope.index_userlist].userid = $scope.data.manage["userid_"+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].email = $scope.data.manage["email_"+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].group_name = $scope.data.manage["group_name_"+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].email_server = $scope.data.manage["email_server_"+$scope.index_userlist];

      $scope.list_user[$scope.index_userlist].covert = $scope.conv_covert_to_data($scope.data.manage['covert_'+$scope.index_userlist]);

      $scope.list_user[$scope.index_userlist].auth_popup = $scope.data.manage['auth_popup_'+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].question0 = $scope.data.manage["question0_"+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].question1 = $scope.data.manage["question1_"+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].question2 = $scope.data.manage["question2_"+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].answer0 = $scope.data.manage["answer0_"+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].answer1 = $scope.data.manage["answer1_"+$scope.index_userlist];
      $scope.list_user[$scope.index_userlist].answer2 = $scope.data.manage["answer2_"+$scope.index_userlist];

      $modalInstance.dismiss('close');
    };

    $scope.changeNewPassword = function() {
      // var combination_count_limit = 3;
      // if(infoModule.vendor.indexOf("VIDECON") >= 0) {
      //   combination_count_limit = 4;
      // }

      if($scope.password_new.length > 16) {
        noticeModal.show("NOTICE", sprintf(languageModule.getString("Maximum input size is %d"), 16), "sm", null, null);
        $scope.password_new = $scope.password_new.substring(0, 16);
      }

      $scope.result_validate_password = validateModule.enhancedPasswd($scope.list_user[$scope.index_userlist].userid, $scope.password_new, $scope.combination_count_limit);
    }

    $scope.changeConfirmPassword = function() {
      if($scope.password_confirm.length > 16) {
        noticeModal.show("NOTICE", sprintf(languageModule.getString("Maximum input size is %d"), 16), "sm", null, null);
        $scope.password_confirm = $scope.password_confirm.substring(0, 16);
      }
    }

    $scope.changeUserid = function() {
      $scope.result_validate_userid = validateModule.enhancedUserid($scope.list_user[$scope.index_userlist].userid);
    }

    $scope.isErrorEnhancedPassword = function(param_index) {
      if(param_index>=0 && $scope.isEnhancedPassword==true) {
        return (($scope.result_validate_password & (1<<param_index)) != 0);
      }

      if($scope.result_validate_password > 0 && $scope.isEnhancedPassword==true) {return true;}
      return false;
    }

    $scope.isErrorEnhancedUserid = function() {
      if((($scope.result_validate_userid & validateModule.ERR_VALID_ID_LENGTH_SHORT) != 0) && $scope.isEnhancedUserid==true) {
        return true;
      }

      return false;
    }

    $scope.ok = function () {

      //ID check start
      if(!validateModule.user_id_validate($scope.list_user[$scope.index_userlist].userid))
      {
        if($scope.list_user[$scope.index_userlist].userid == "" || $scope.list_user[$scope.index_userlist].userid == undefined)
        {
          $scope.alert.msg = 'Please input user ID.';
        }
        else
        {
          $scope.alert.msg = 'Invalid User ID!';
        }

        $scope.alert.show = true;

        return false;
      }

      ////console.log(infoModule.getEnhancedPassword());
      if(infoModule.getEnhancedPassword() && $scope.password_new != ""){
        var enhancedpw = validateModule.enhancedPasswd($scope.list_user[$scope.index_userlist].userid, $scope.password_new);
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
              $scope.alert.msg = "Please enter a password. or Invalid Password!";
              $scope.alert.show = true;
              break;
          }

          $scope.alert.show = true;

          return false;
        }
      }

      for(var i=0; i<$scope.data.manage.user_count; i++)
      {
        if($scope.list_user[i].userid == $scope.list_user[$scope.index_userlist].userid)
        {
          if(i == $scope.index_userlist)
          {
            continue;
          }

          $scope.alert.msg = 'The same user ID already exists.\nPlease input another user ID.';
          $scope.alert.show = true;
          return false;
        }
      }

      $scope.data.manage["userid_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].userid;
      //ID check end

      //PW check start
      // if(!validateModule.user_passwd_validate($scope.list_user[$scope.index_userlist].passwd))
      // {
      //   $scope.alert.msg = 'Invalid Password!';
      //   //console.log("000000000");
      //   $scope.alert.show = true;
      //   return false;
      // }

      if($scope.checked)  //if new password is shown and new password is not empty.
      {

        if($scope.password_new != $scope.password_confirm)
        {
          $scope.alert.msg = 'Password doesn\'t match confirmation.';
          $scope.alert.show = true;
          return false;
        }
        else if((!validateModule.user_passwd_validate($scope.password_new)))
        {
          $scope.alert.msg = 'Invalid Password!';
          $scope.alert.show = true;
          return false;
        }
        
        if ( infoModule.vendor.indexOf("VIDECON") < 0 ){
          if($scope.password_new =="1234" ||  $scope.password_confirm=="1234")
          {
            $scope.alert.msg = "It can't be used as user password.";
            $scope.alert.show = true;
            return false;
          }
        }
        

        if($scope.password_new.length > 16) {
          $scope.alert.msg = 'Passwords can be no longer than 16 characters.';
          $scope.alert.show = true;
          return false;
        }

        $scope.list_user[$scope.index_userlist].passwd = $scope.password_new;
      }


      //PW check end

      //e-mail check start
      if(!validateModule.email_validate($scope.list_user[$scope.index_userlist].email) || $scope.list_user[$scope.index_userlist].email == undefined)
      {
        if(($scope.list_user[$scope.index_userlist].email_notify <= 0) && ($scope.list_user[$scope.index_userlist].email == "" || $scope.list_user[$scope.index_userlist].email == undefined) )
        {
          ;
        } else {
          $scope.alert.msg = 'Please check the E-mail.';
          $scope.alert.show = true;
          return false;
        }
      }
      //if($scope.emailChange){//?�메?�이 바뀌면
        if($scope.data.manage["email_"+$scope.index_userlist] != $scope.list_user[$scope.index_userlist].email){
          $scope.emailChangeFlag=true;

          var j=0;
          for(j=0;j<infoModule.data.data.user_count;j++){
            infoModule.data.data["email_certification_"+j]=false;
            $scope.data.manage["email_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].email;
            var params = "";
            params = {
              "manage":{
                "change_email" : $scope.emailChangeFlag
              }
            };
            var url = "user/manage/change_email";
            httpModule.put(url, params)
            .then(ChangeEmailControl, ChangeEmailFail);
          }
          var ChangeEmailControl = function(response) {//?�메?�이 바뀌면 ?�증 받�? ?��? �?
            response.data.data.manage["email_certification_"+i]=false;
          };
          var ChangeEmailFail = function(response) {
            response.data.data.manage["email_certification_"+i]=false;
          };
        }

      //}

      //e-mail check end

      var string_covert = "";

      string_covert = $scope.conv_covert_to_data($scope.list_covert);


      $scope.list_user[$scope.index_userlist].covert = string_covert;
      $scope.list_user[$scope.index_userlist].list_form_covert = $scope.list_form($scope.list_covert);

      //$scope.list_user[$scope.index_userlist].covert = string_covert;
      if($scope.password_new != undefined)
      {
        $scope.list_user[$scope.index_userlist].passwd = $scope.password_new;
        $scope.data.manage["passwd_"+$scope.index_userlist] = $scope.password_new;
        ////console.log($scope.data.manage["passwd_"+$scope.index_userlist]);
      }

      //console.log($scope.list_user[$scope.index_userlist]);

      $scope.data.manage["email_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].email;
      $scope.data.manage["email_notify_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].email_notify;
      $scope.data.manage["email_server_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].email_server == "1" ? 1 : 0;
      $scope.data.manage["group_name_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].group_name;
      $scope.data.manage["covert_"+$scope.index_userlist] = string_covert;
      $scope.data.manage["auth_popup_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].auth_popup == "1" ? 1 : 0;
      $scope.data.manage["question0_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].question0;
      $scope.data.manage["question1_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].question1;
      $scope.data.manage["question2_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].question2;
      $scope.data.manage["answer0_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].answer0;
      $scope.data.manage["answer1_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].answer1;
      $scope.data.manage["answer2_"+$scope.index_userlist] = $scope.list_user[$scope.index_userlist].answer2;

      $modalInstance.close();
    };

    initController();
  })
  .controller('UserAddCtrl', function ($scope, $modalInstance, validateModule, infoModule, noticeModal, languageModule) {
    var initController = function() {
      //start - inits
      $scope.all = true;
      $scope.list_covert = new Array(32);
      $scope.passwd_new = "";
      $scope.passwd_confirm = "";
      $scope.isEnhancedPassword = infoModule.enhanced_pw;
      $scope.isEnhancedUserid = infoModule.enhanced_id;
      $scope.isEnableOkButton = true;
      $scope.result_validate_password = 0;
      $scope.result_validate_userid = 0;

      $scope.combination_count_limit = 3;

      $scope.new_user.auth_popup = 0;
      $scope.showAuthPopup = ( infoModule.vendor == "ITX" || infoModule.vendor == "DAYOU" ); 

      if(infoModule.vendor.indexOf("VIDECON") >= 0) {
        $scope.combination_count_limit = 4;
      }

      $scope.alert = {
        type: 'danger',
        msg: 'message',
        show: false
      };

      for(var i=0; i<32; i++) {
        $scope.list_covert[i] = parseInt($scope.new_user.covert[i]);
        $scope.all = $scope.all & $scope.list_covert[i];
      }
      //end - init

      $scope.all = $scope.all == 1 ? true : false;

      if($scope.isEnhancedPassword == true) {
        $scope.changeNewPassword();
      }

      if($scope.isEnhancedUserid == true) {
        $scope.changeUserid();
      }

    }

    $scope.click_all = function() {
      for(var i=0; i<32; i++) {
        $scope.list_covert[i] = $scope.all ? 1 : 0;
      }
    }

    $scope.cancel = function() {
      $scope.init_new_user();
      $modalInstance.dismiss('close');
    };

    $scope.changeNewPassword = function() {
      // var combination_count_limit = 3;
      // if(infoModule.vendor.indexOf("VIDECON") >= 0) {
      //   combination_count_limit = 4;
      // }

      if($scope.new_user.passwd.length > 16) {
        noticeModal.show("NOTICE", sprintf(languageModule.getString("Maximum input size is %d"), 16), "sm", null, null);
        $scope.new_user.passwd = $scope.new_user.passwd.substring(0, 16);
      }

      $scope.result_validate_password = validateModule.enhancedPasswd($scope.new_user.userid, $scope.new_user.passwd, $scope.combination_count_limit);
    }

    $scope.changeConfirmPassword = function() {
      if($scope.passwd_confirm.length > 16) {
        noticeModal.show("NOTICE", sprintf(languageModule.getString("Maximum input size is %d"), 16), "sm", null, null);
        $scope.passwd_confirm = $scope.passwd_confirm.substring(0, 16);
      }
    }

    $scope.changeUserid = function() {
      $scope.result_validate_userid = validateModule.enhancedUserid($scope.new_user.userid);
    }

    $scope.isErrorEnhancedPassword = function(param_index) {
      if(param_index>=0 && $scope.isEnhancedPassword==true) {
        return (($scope.result_validate_password & (1<<param_index)) != 0);
      }

      if($scope.result_validate_password > 0 && $scope.isEnhancedPassword==true) {return true;}
      return false;
    }

    $scope.isErrorEnhancedUserid = function() {
      if((($scope.result_validate_userid & validateModule.ERR_VALID_ID_LENGTH_SHORT) != 0) && $scope.isEnhancedUserid==true) {
        return true;
      }

      return false;
    }

    $scope.ok = function () {
      //ID check start
      if(!validateModule.user_id_validate($scope.new_user.userid))
      {
        if($scope.new_user.userid == "" || $scope.new_user.userid == undefined)
        {
          $scope.alert.msg = 'Please input user ID.';
        }
        else
        {
          $scope.alert.msg = 'Invalid User ID!';
        }

        $scope.alert.show = true;

        return false;
      }

      var enhancedpw = validateModule.enhancedPasswd($scope.new_user.userid, $scope.new_user.passwd);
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
              $scope.alert.msg = "Please enter a password. or Invalid Password!";
              break;
          }

          $scope.alert.show = true;

          return false;
        }
      }

      var enhancedid = validateModule.enhancedUserid($scope.new_user.userid, $scope.new_user.passwd);
      if(infoModule.getEnhancedId()) {
        if(enhancedid) {
          $scope.alert.msg = "Invalid User ID!";
          $scope.alert.show = true;
          return false;
        }

      }
      
      for(var i=0; i<$scope.data.manage.user_count; i++)
      {
        if($scope.list_user[i].userid == $scope.new_user.userid)
        {
          $scope.alert.msg = 'The same user ID already exists.\nPlease input another user ID.';
          $scope.alert.show = true;
          return false;
        }
      }
      //ID check end

      //PW check start
      if(!validateModule.user_passwd_validate($scope.new_user.passwd))
      {
        $scope.alert.msg = 'Invalid Password!';
        $scope.alert.show = true;

        return false;
      }

      if($scope.new_user.passwd != $scope.passwd_confirm)
      {
        $scope.alert.msg = 'Password doesn\'t match confirmation.';
        $scope.alert.show = true;
        return false;
      }

      if( infoModule.vendor.indexOf("VIDECON") < 0 ){
        if($scope.new_user.passwd =="1234" ||  $scope.passwd_confirm=="1234")
        {
          $scope.alert.msg = "It can't be used as user password.";
          $scope.alert.show = true;
          return false;
        }
      }
      
      if($scope.new_user.passwd.length > 16) {
        $scope.alert.msg = 'Passwords can be no longer than 16 characters.';
        $scope.alert.show = true;
        return false;
      }
      //PW check end

      //e-mail check start
      if(!validateModule.email_validate($scope.new_user.email) || $scope.new_user.email == undefined)
      {
        if($scope.new_user.email_notify <= 0 && ($scope.new_user.email == "" || $scope.new_user.email == undefined))
        {
        } else {
          $scope.alert.msg = 'Please check the E-mail.';
          $scope.alert.show = true;
          return false;
        }

      }
      //e-mail check end

      //make covert string
      /*var string_covert = "";

      for(var i=0; i<32; i++) {
        string_covert += $scope.list_covert[i];
      }

      $scope.new_user.covert = string_covert;
*/
      
      $scope.new_user.covert = $scope.conv_covert_to_data($scope.list_covert);
          
      //make covert string
      $scope.data.log_list['status_' + $scope.data.log_list.cnt] = "ADD";
      $scope.data.log_list['userid_' + $scope.data.log_list.cnt] = $scope.new_user.userid;
      $scope.data.log_list.cnt++;

      $scope.add_user();
      $scope.init_new_user();
      $modalInstance.close();
    };

    $scope.pwd_check = function() {
      var pattern = /^[a-zA-Z0-9]+$/;
      if($scope.data.emailpwd == "") {
        return true
      }else if(!pattern.test($scope.data.emailpwd)) {
        return false;
      }
      return true;
    }

    initController();
  })
  .controller('UserQueEditCtrl', function ($scope, $modalInstance, noticeModal, languageModule, modeData ) {
    var question = [];
    var answer = [];
    var answer_confirm = [];
    var usrIndex;

    var initController = function() {
      $scope.questionBox = [];
      $scope.questionList = QUESTION_LIST;

      $scope.styleByMode = function (value) {
        var display = "";
        var width = "";
        
				if (modeData.mode === 'EDIT') {
          switch (value) {
						case 'QUE':
							width = '54%';
							break;
						case 'SELECT_QUE':
							width = '53%';
							break;
						default:
							width = '21%';
							break;
					}
					return {
						width: width,
					};
				} else {
          switch (value) {
						case 'QUE':
							width = '66%';
							break;
						case 'SELECT_QUE':
							width = '65%';
							break;
						case 'ANS':
							width = '33%';
							break;
						case 'CON_ANS':
							display = 'none';
							break;
						case 'INPUT_ANS':
							width = '33%';
							break;
						case 'INPUT_CON_ANS':
							display = 'none';
							break;
					}
					return {
						width: width,
						display: display,
					};
				}
			};

      for(var i = 0; i < QNA_COUNT; i++) {
        $scope.questionBox.push({new_question:'', new_answer:'', new_answer_confirm:''});
      }

      if(modeData.mode === "ADD") {
        usrIndex = $scope.data.manage.user_count;
        $scope.inputType = 'text';

        if($scope.new_user.answer0){
          for (var i = 0; i < QNA_COUNT; i++){
            $scope.questionBox[i].new_question = $scope.questionList[$scope.new_user['question'+i]];
            $scope.questionBox[i].new_answer = $scope.new_user['answer'+i];
          }
        }
      } else if(modeData.mode === "EDIT") {
        usrIndex = $scope.index_userlist;
        $scope.inputType = 'password';

        for(var i = 0; i < QNA_COUNT; i++) {
          if($scope.list_user[usrIndex].answer0){
            $scope.questionBox[i].new_question = $scope.questionList[$scope.list_user[usrIndex]['question'+i]];
            $scope.questionBox[i].new_answer = $scope.list_user[usrIndex]['answer'+i];
          }
          else if($scope.data.manage['answer'+i+'_'+usrIndex]){
            $scope.questionBox[i].new_question = $scope.questionList[$scope.data.manage['question'+i+'_'+usrIndex]];
            $scope.questionBox[i].new_answer = $scope.data.manage['answer'+i+'_'+usrIndex];
          } 
        }
      }
    }

    $scope.ok = function() {
      var question_value = false;

      for(var i = 0; i < QNA_COUNT; i++){
        if(!$scope.questionBox[i].new_question) {
          question_value = true;
        } else {
          question[i] = $scope.questionBox[i].new_question.value;
          answer[i] = $scope.questionBox[i].new_answer;
          answer_confirm[i] = $scope.questionBox[i].new_answer_confirm;
        }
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

      if (modeData.mode === 'EDIT') {
        if (!answer_confirm[0] || !answer_confirm[1] || !answer_confirm[2]) {
          noticeModal.show('WARNING', languageModule.getString('Enter a confirmed answer for each question.'), 'sm');
          return false;
        }

        if (answer[0] !== answer_confirm[0] || answer[1] !== answer_confirm[1] || answer[2] !== answer_confirm[2]) {
          noticeModal.show('WARNING', languageModule.getString('Answer and confirmed answer do not match.'), 'sm');
          return false;
        }
      }

      if (modeData.mode === 'ADD') {
        for (var i = 0; i < QNA_COUNT; i++) {
          $scope.new_user['question' + i] = question[i];
          $scope.new_user['answer' + i] = answer[i].toLowerCase();
        }
      } else if (modeData.mode === 'EDIT') {
        for (var i = 0; i < QNA_COUNT; i++) {
          $scope.list_user[usrIndex]['question' + i] = question[i];
          $scope.list_user[usrIndex]['answer' + i] = answer[i].toLowerCase();
        }
      }

      $modalInstance.close();
    }
    
    
    $scope.cancel = function() {
      if(modeData.mode === "ADD") {
        for (var i = 0; i < QNA_COUNT; i++) {
          $scope.new_user['question'+i] = "";
          $scope.new_user['answer'+i] = "";
        }
      } else if(modeData.mode === "EDIT") {
        for (var i = 0; i < QNA_COUNT; i++) {
          $scope.list_user[usrIndex]['question'+i] = $scope.data.manage["question"+i+"_" + usrIndex];
          $scope.list_user[usrIndex]['answer'+i] = $scope.data.manage["answer"+i+"_" + usrIndex];
        }
      }
      $modalInstance.dismiss('close');
    };

    initController();
  });
