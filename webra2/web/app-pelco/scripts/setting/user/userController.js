'use strict';

angular.module('webraApp')
  .controller('UserCtrl', function ($scope,$window,$http,$sce,LoginService,$location) {
  	$scope.mode = 0;
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";

    $scope.userData;
    var copyDataSet;
    $scope.modechange = true;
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
    }
  	$scope.change_mode = function(num){
  		$scope.mode = num;
  	};

    $scope.initValues = function(){
      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?user/config"+"?timestamp="+timestamp;
      var option = {cache:false,time:new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        $scope.userData = data.data;
        copyDataSet = JSON.stringify($scope.userData);
      });
    };
    $scope.reset = function(){
        $scope.userData = JSON.parse(copyDataSet);
        LoginService.pagemodified = false;
    };
  	$scope.save_setting = function(){
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
      if($scope.userData.ldapserver == ""){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["LDAP Server field is invalid"]+"<br/>";
        $scope.messagebox = 2;
      }
      if($scope.userData.base_dn == ""){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Base DN field is invalid."]+"<br/>";
        $scope.messagebox = 2;
      }
      if($scope.userData.bind_dn_template==""||($scope.userData.bind_dn_template.indexOf("\%u")) == -1){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Bind DN Template must include %u, which is replaced with username."]+"<br/>";
        $scope.messagebox = 2;
      }  
      if($scope.userData.search_template==""||($scope.userData.search_template.indexOf("\%u")) == -1){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Search Template must include %u, which is replaced with username."]+"<br/>";
        $scope.messagebox = 2;
      }  
      if($scope.userData.group_map_admins == ""){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Group Mappings for Admins field is invalid."]+"<br/>";
        $scope.messagebox = 2;
      }
      if($scope.userData.group_map_managers == ""){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Group Mappings for Managers field is invalid."]+"<br/>";
        $scope.messagebox = 2;
      }
      if($scope.userData.group_map_operators == ""){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Group Mappings for Operators field is invalid."]+"<br/>";
        $scope.messagebox = 2;
      }
      if($scope.userData.group_map_viewers == ""){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Group Mappings for Viewers field is invalid."]+"<br/>";
        $scope.messagebox = 2;
      }


      if($scope.userData.managementmode == 1){
        if($scope.userData.user == ""){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["'User' cannot be empty."]+"<br/>";
          $scope.error = $sce.trustAsHtml($scope.error);
          $scope.messagebox = 2;        
          return ;
        }  
        if($scope.userData.passwd == ""){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["'Password' cannot be empty."]+"<br/>";
          $scope.error = $sce.trustAsHtml($scope.error);
          $scope.messagebox = 2;        
          return ;
        }
      }
      
      if($scope.modechange == true && $scope.messagebox != 2){
        var dialog = new BootstrapDialog({
            title:$scope.Lang["Message from webpage"],
            message: function(dialogRef){
               var $message =$('<div>'+$scope.Lang['Changing these settings will require you to logout and log back in.']+$scope.Lang['Do you wish to change the user and group management settings??']+'</div>');
               return $message;
            },
            cssClass:'stream-copy-to-dialog',
            closable: false,
            buttons:[{
              label:'Ok',
              cssClass:'btn-primary',
              action: function(dialog){
                if($scope.userData.managementmode == 1){
                  var timestamp = new Date().getTime();
                  var url = "cgi-bin/webra.fcgi?user/config"+"?timestamp="+timestamp;
                  var params = {"info":{"port": $scope.userData.ldapport,
                                        "bind_dn_template": $scope.userData.bind_dn_template,
                                        "managers": $scope.userData.group_map_managers,
                                        "operators": $scope.userData.group_map_operators,
                                        "server": $scope.userData.ldapserver,
                                        "base_dn": $scope.userData.base_dn,
                                        "search_template": $scope.userData.search_template,
                                        "admins": $scope.userData.group_map_admins,
                                        "loginID": $scope.userData.user,
                                        "viewers": $scope.userData.group_map_viewers,
                                        "password": $scope.userData.passwd}};
                  var option = {cache:false,time:new Date().getTime()};
                  $http.put(url,params,option).success(function(data,status){
                    if(data.data.info.result == "success"){
                      $scope.userData.mode = $scope.userData.mode*1;
                      $scope.userData.managementmode = $scope.userData.managementmode*1;
                      console.log($scope.userData);
                      var timestamp = new Date().getTime();
                      var url = "cgi-bin/webra.fcgi?user/config"+"?timestamp="+timestamp;
                      var params = $scope.userData;
                      var option = {cache:false,time:new Date().getTime()};
                      $http.post(url,params,option).success(function(data,status){

                        $scope.messagebox = 1;
                        $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
                        LoginService.pagemodified = false;
                        // LoginService.auth_ptz = data.data.needpasswdptz;
                        dialog.close();
                        LoginService.logout(function(msg){
                          if(msg == "success"){
                            $location.url("/live");
                          }
                        });
                      }); 
                    }
                    else{
                      $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["User failed to authenticate on remote server. Base BN, Bind DN Template, or Search Template may be incorrect."]+"<br/>";
                      $scope.error = $sce.trustAsHtml($scope.error);
                      $scope.messagebox = 2;  
                      dialog.close();
                    }
                  }); 
                }
                else{
                  $scope.userData.mode = $scope.userData.mode*1;
                  $scope.userData.managementmode = $scope.userData.managementmode*1;
                  console.log($scope.userData);
                  var timestamp = new Date().getTime();
                  var url = "cgi-bin/webra.fcgi?user/config"+"?timestamp="+timestamp;
                  var params = $scope.userData;
                  var option = {cache:false,time:new Date().getTime()};
                  $http.post(url,params,option).success(function(data,status){
                    LoginService.logout(function(msg){
                      if(msg == "success"){
                        $location.url("/live");
                      }
                    });
                    $scope.messagebox = 1;
                    $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
                    LoginService.pagemodified = false;
                    dialog.close();
                  }); 
                }


                 
             }
            },
            {
              label:'Close',
              cssClass:'btn-primary',
              action: function(dialog){
                dialog.close();
              }
            }]

        });
        dialog.realize();
        dialog.open();
      }
      else{

        if($scope.userData.managementmode == 1){
          var timestamp = new Date().getTime();
          var url = "cgi-bin/webra.fcgi?user/config"+"?timestamp="+timestamp;
          var params = {"info":{"port": $scope.userData.ldapport,
                                "bind_dn_template": $scope.userData.bind_dn_template,
                                "managers": $scope.userData.group_map_managers,
                                "operators": $scope.userData.group_map_operators,
                                "server": $scope.userData.ldapserver,
                                "base_dn": $scope.userData.base_dn,
                                "search_template": $scope.userData.search_template,
                                "admins": $scope.userData.group_map_admins,
                                "loginID": $scope.userData.user,
                                "viewers": $scope.userData.group_map_viewers,
                                "password": $scope.userData.passwd}};
          // var option = {cache:false,time:new Date().getTime()};
          $http.put(url,params).success(function(data,status){
            if(data.data.info.result == "success"){
              $scope.userData.mode = $scope.userData.mode*1;
              $scope.userData.managementmode = $scope.userData.managementmode*1;
              console.log($scope.userData);
              var timestamp = new Date().getTime(); 
              var url = "cgi-bin/webra.fcgi?user/config"+"?timestamp="+timestamp;
              var params = $scope.userData;
              var option = {cache:false,time:new Date().getTime()};
              $http.post(url,params,option).success(function(data,status){
                $scope.messagebox = 1;
                $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
                LoginService.logout(function(msg){
                  if(msg == "success"){
                    $location.url("/live");
                  }
                });
             });
            }
            else{
              $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["ldap server login fail. please check information of ldap."]+"<br/>";
              $scope.error = $sce.trustAsHtml($scope.error);
              $scope.messagebox = 2;  
            }
          }); 
        }
        else{
          $scope.userData.mode = $scope.userData.mode*1;
          $scope.userData.managementmode = $scope.userData.managementmode*1;
          console.log($scope.userData);
          var timestamp = new Date().getTime(); 

          var url = "cgi-bin/webra.fcgi?user/config"+"?timestamp="+timestamp;
          var params = $scope.userData;
          var option = {cache:false,time:new Date().getTime()};
          $http.post(url,params,option).success(function(data,status){
            $scope.messagebox = 1;
            $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
         });
        }




      }


      
        

  	};
    var ldapServerFlag = false;
    var basednFlag = false;
    var binddnFlag = false;
    var searchFlag = false;
    var mapAdminFlag = false;
    var mapManagerFlag = false;
    var mapOperatorFlag = false;
    var mapViewerFlag = false;
    $scope.validate = function(msg){
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
      if(msg == 'ldapserver'||ldapServerFlag){
        if($scope.userData.ldapserver == ""){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["LDAP Server field is invalid"]+"<br/>";
          $scope.messagebox = 2;
        }
        ldapServerFlag = true;
      }
      // if(msg == 'ldapport'){
      //   if($scope.userData.ldapport == ""){
      //     $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+"LDAP Server field is invalid"+"<br/>";
      //     $scope.messagebox = 2;
      //   }
      // }
      if(msg == 'base_dn'||basednFlag){
        if($scope.userData.base_dn == ""){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Base DN field is invalid."]+"<br/>";
          $scope.messagebox = 2;
        }
        basednFlag = true;
      }
      if(msg == 'bind_dn_template'||binddnFlag){
        if($scope.userData.bind_dn_template==""||($scope.userData.bind_dn_template.indexOf("\%u")) == -1){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Bind DN Template must include %u, which is replaced with username."]+"<br/>";
          $scope.messagebox = 2;
        }  
        binddnFlag = true;
      }
      if(msg == 'search_template'||searchFlag){
        if($scope.userData.search_template==""||($scope.userData.search_template.indexOf("\%u")) == -1){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Search Template must include %u, which is replaced with username."]+"<br/>";
          $scope.messagebox = 2;
        }  
        searchFlag = true;
      }
      if(msg == 'group_map_admins' ||mapAdminFlag){
        if($scope.userData.group_map_admins == ""){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Group Mappings for Admins field is invalid."]+"<br/>";
          $scope.messagebox = 2;
        }
        mapAdminFlag = true;
      }
      if(msg == 'group_map_managers'|| mapManagerFlag){
        if($scope.userData.group_map_managers == ""){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Group Mappings for Managers field is invalid."]+"<br/>";
          $scope.messagebox = 2;
        }
        mapManagerFlag = true;
      }
      if(msg == 'group_map_operators' || mapOperatorFlag){
        if($scope.userData.group_map_operators == ""){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Group Mappings for Operators field is invalid."]+"<br/>";
          $scope.messagebox = 2;
        }
        mapOperatorFlag = true;
      }
      if(msg == 'group_map_viewers' || mapViewerFlag){
        if($scope.userData.group_map_viewers == ""){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Group Mappings for Viewers field is invalid."]+"<br/>";
          $scope.messagebox = 2;
        }
        mapViewerFlag = true;
      }
      
      $scope.error = $sce.trustAsHtml($scope.error);
    };
});