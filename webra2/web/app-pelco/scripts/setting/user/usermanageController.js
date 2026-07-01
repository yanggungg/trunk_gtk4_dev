'use strict';

angular.module('webraApp')
  .controller('UsermanageCtrl', function ($scope,$window,$http,$sce,LoginService,$location) {
  	$scope.userlist = new Array();

    $scope.user_title = $scope.Lang['Edit User'];

  	$scope.channelInfo = new Array();
    $scope.userData;

    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";
    $scope.mode = 0; //0:new user 1:edit user

  	$scope.init = function(){
  	  var auth = LoginService.checkAuth(10);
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
      
      var urlpath="cgi-bin/webra.fcgi?user/management_p"+"?timestamp="+timestamp;
      var option = {cache:false,time:new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        $scope.userData = data.data;

        for(var i=0;i<$scope.userData.UserCnt;i++){
          $scope.userlist.push({
            'num' : $scope.userlist.length,
            'user' : $scope.userData['user'+i].id,
            'access': $scope.userData['user'+i].group,
            'password' : $scope.userData['user'+i].passwd
          });
        }
        $scope.userlistSelect = $scope.userlist[0];
        $scope.selectedUserinList();
        // $scope.enable = $scope.sshData.enable;
        // console.log($scope.userData);
        $scope.newUser();
      });
    };
  	$scope.newUser = function(){
  		
      $scope.userlistSelect = 'none';
      $scope.user_title = $scope.Lang['New User'];
      $scope.username = '';
      $scope.password = '';
      $scope.retrypassword = '';
      $scope.userlevel = 0;
      $scope.messagebox = 0;
      $scope.mode = 0;

    };

    $scope.validate = function(){
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["An error occurred while updating the user entry for"]+" "+ $scope.username +".<br/>";
      if($scope.username!=""&&($scope.username.length < 2 || $scope.username.length>32)){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["Username must be between 2 and 32 alpha-numeric characters"] + "<br/>";
        $scope.messagebox = 2;
      }
      if( $scope.username.search(/\W|\s/g) > -1 ){
          
          $scope.error+="<span style='margin-left:20px;'>ㆍ"+$scope.Lang["Spaces or special characters can not be entered"]+"</span><br/>";
          $scope.messagebox = 2;
          
          // $scope.username.focus();
      }
      if($scope.password!=""&&($scope.password.length<4 || $scope.password.length>64)){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["Password must be between 4 and 64 characters"] + "<br/>";
        $scope.messagebox = 2; 
      }
      if($scope.retrypassword!=""&& $scope.password != $scope.retrypassword){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["Password entries did not match."] + "<br/>";
        $scope.messagebox = 2; 
      }

      $scope.error = $sce.trustAsHtml($scope.error);
    };
  	$scope.selectedUserinList = function(){
      $scope.userlevel = $scope.userlist[$scope.userlistSelect.num].access;
      $scope.username = $scope.userlist[$scope.userlistSelect.num].user;
      $scope.password = $scope.userlist[$scope.userlistSelect.num].password;
      $scope.retrypassword = "";
      $scope.user_title = $scope.Lang['Edit User'];
      $scope.mode = 1;  
  		
  	};

  	$scope.save_newUser = function(){
      $scope.messagebox = 0;
      $scope.validate();
      if($scope.messagebox == 2){
        return ;
      }
      if($scope.mode == 0){
        $scope.error = $scope.Lang["An error occurred while updating the user entry for"]+" "+ $scope.username +".<br/>";
        for(var i=0;i<$scope.userlist.length;i++){
          if($scope.userlist[i].user == $scope.username ){ //username error

            $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Unable to save the user's information."]+"<br/>";
            $scope.messagebox = 2;
            $scope.error = $sce.trustAsHtml($scope.error);
            return ;
          }
        }

        

        $scope.userlist.push({
          'num' : $scope.userlist.length,
          'user' : $scope.username,
          'access': $scope.userlevel,
          'password' : $scope.password
        });
        $scope.userlistSelect = $scope.userlist[$scope.userlist.length-1];
      }
      else{
        for(var i=0;i<$scope.userlist.length;i++){
          if($scope.userlist[i].user == $scope.username ){ //username error
            $scope.userlist[i].access = $scope.userlevel;
            $scope.userlist[i].password = $scope.password;

            
          }
        }
      }
      
      $scope.save_userlist();
  	};

  	$scope.delete_user = function(){
      var answer = confirm($scope.Lang["Are you sure you want to delete this user?"]);
      if(answer){
        if($scope.userlist[$scope.userlistSelect.num].user == "admin")
        {
          return ;
        }
        else
        {
          var temparr = new Array();
          // $scope.userlist = 
          for(var i=0;i<$scope.userlist.length;i++){
            
            if(i!=$scope.userlistSelect.num){
              temparr.push(
                {
                  'num' : temparr.length,
                  'user' : $scope.userlist[i].user,
                  'access': $scope.userlist[i].access,
                  'password' : $scope.userlist[i].password
                });
            }

          }
          $scope.userlist = temparr;
          $scope.userlistSelect = $scope.userlist[0];
          $scope.save_userlist();
        }
      }

  		// $scope.userlist.remove($scope.userlistSelect.num-1,$scope.userlistSelect.num-1);
  		
  	};

    $scope.save_userlist = function(){
      $scope.messagebox = 0;
      $scope.userData.UserCnt = $scope.userlist.length;
      var userPasswdChangeFlag = false;
      for(var i=0;i<$scope.userlist.length;i++){
        if(LoginService.loginID == $scope.userlist[i].user && $scope.userData['user'+i].passwd!=$scope.userlist[i].password){
          if(!confirm($scope.Lang["Changing these settings will require you to logout and log back in."]+$scope.Lang["Do you wish to change the user and group management settings??"])){
            
            return ;
          }
          else{
            userPasswdChangeFlag = true;
          }
        }  
        $scope.userData['user'+i].id = $scope.userlist[i].user;
        $scope.userData['user'+i].group = $scope.userlist[i].access*1;
        $scope.userData['user'+i].passwd = $scope.userlist[i].password;
      
      }
      
        var timestamp = new Date().getTime();
        
        var url = "cgi-bin/webra.fcgi?user/management_p"+"?timestamp="+timestamp;
        var params = $scope.userData;
        var option = {cache:false,time:new Date().getTime()};
        $http.post(url,params,option).success(function(data,status){
          $scope.mode = 1;
          $scope.messagebox = 1;
          $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
          LoginService.pagemodified = false;
          if(userPasswdChangeFlag){
            LoginService.logout(function(msg){
              if(msg == "success"){
                $location.url("/live");
              }
            });
          }
        });  
      
      };

    $scope.reset = function(){
      if($scope.mode == 0){
        $scope.userlist = new Array();
        for(var i=0;i<$scope.userData.UserCnt;i++){
          $scope.userlist.push({
            'num' : $scope.userlist.length,
            'user' : $scope.userData['user'+i].id,
            'access': $scope.userData['user'+i].group,
            'password' : $scope.userData['user'+i].passwd
          });
        }
        $scope.userlistSelect = $scope.userlist[0];
        $scope.selectedUserinList();
        $scope.newUser();
        LoginService.pagemodified = false;
      }
      else{
        $scope.selectedUserinList();
      }
      

    };
  	// $scope.selectAll=function(){
  	// 	for(var i=0;i<$scope.dvrMaxCH;i++){
  	// 		$scope.channelInfo[i].val = true;
  	// 	}
  	// };
  	// $scope.clearAll = function(){
  	// 	for(var i=0;i<$scope.dvrMaxCH;i++){
  	// 		$scope.channelInfo[i].val = false;
  	// 	}	
  	// };
});	