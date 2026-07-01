'use strict';

  var storage = angular.module('storage',['webraApp.ptz','webraApp.iecheck']);
    storage.factory('UserService', function($rootScope,NF_PTZ,IEcheck) {
    // return {
    //     viewMode : true
    // };

    var sharedService = {};

    sharedService.viewMode = true;
    sharedService.ipAddr = "0.0.0.0";
    sharedService.quickTimeAddr = "0.0.0.0";
    sharedService.FullIPAddr = "0.0.0.0";
    sharedService.modelName = "";
    sharedService.player = "PMP";
    sharedService.stream = "1";
    sharedService.transmission = "";
    sharedService.dvrMaxCH = 16;
    sharedService.osdstartedCH = 0;
    sharedService.signal = "";
    sharedService.rtspport = 5554;
    sharedService.httpport = 80;
    sharedService.audioMaxch = 16;
    sharedService.relayMaxch = 16;
    sharedService.alarmMaxch = 16;
    sharedService.serial = "";
    sharedService.remotemode = 0; //0:localmode 1:remotemode
    sharedService.oldUrlForLogin = "live";
    /*
      USER -
        ADMIN : 0x1000
      MANAGER : 0x0100
         USER : 0x0010
       VIEWER : 0x0001
      
      authorization -
      ALL     : 0x1111
      FORUSER : 0x1110
      FORMANA : 0x1100
      FORADMI : 0x1000
    */
    // sharedService.loginAuth = "011111000101";

    sharedService.prepForBroadcast = function(msg) {
      this.viewMode = msg;
      this.broadcastItem();
    };

    sharedService.broadcastItem = function() {
      $rootScope.$broadcast('handleBroadcast');
    };

    sharedService.setIPAddr = function(msg){
      this.ipAddr = msg;
      this.broadcastItem();
    };

    sharedService.setFullIPAddr = function(msg){
      this.FullIPAddr = msg;
      this.broadcastItem();
    };
    sharedService.setPlayer = function(msg){
      this.player = msg;
      this.broadcastItem();
    };
    sharedService.setStream = function(msg){
      this.stream = msg;
      this.broadcastItem();
    };
    sharedService.setTransmission = function(msg){
      this.transmission = msg;
      this.broadcastItem();
    };
    sharedService.setQuickTimeAddr = function(msg){
      this.quickTimeAddr = msg;
      this.broadcastItem();
    };
    
    sharedService.setModelName = function(msg){
      this.modelName = msg;
      this.broadcastItem();
      
    }
    sharedService.setAudioch = function(msg){
      this.audioMaxch = msg;
      
    }
    sharedService.setRelaych = function(msg){
      this.relayMaxch = msg;
      
    }
    sharedService.setAlarmch = function(msg){
      this.alarmMaxch = msg;
      
    }
    sharedService.setSignaltype = function(msg){
      this.signal = msg;
      
    }
    sharedService.setVideoch = function(msg){
      this.dvrMaxCH = msg;
     
      this.broadcastItem();
    }
    sharedService.setSerial = function(msg){
      this.serial = msg;
    }
    sharedService.setRemotemode = function(msg){
      this.remotemode = msg;
    }
    sharedService.stop_player = function(){
      var obj;
      if (document.embeds[0]&&!(IEcheck.iecheck())) {
        obj = document.embeds[0];
      } else {
        obj = document.getElementById('stream1');
        if (obj.object) {
          obj = obj.object;
        }
      }
      if(obj != undefined){
        obj.Stop(); //PMP,Quicktime STOP  
      }
      
    }
    sharedService.broadcastSessionExpire = function() {
      $rootScope.$broadcast('sessionExpire');
    };
    sharedService.broadcastClearExpire = function() {
      $rootScope.$broadcast('clearExpire');
    };

    $rootScope.$on('$locationChangeStart', function(event, newUrl, oldUrl){

      if(oldUrl.indexOf("/camconfig/osd") != -1){
        var stop_ch = sharedService.osdstartedCH;
        setTimeout(function(){
          var ptz_cmd="IRIS_CLOSE_CON";
          NF_PTZ.http_ptzhandler(stop_ch,ptz_cmd, "", "");
          NF_PTZ.http_ptzhandler(stop_ch,"STOP", "", "");
        },300);
        setTimeout(function(){
          var ptz_cmd= "IRIS_CLOSE_CON";
          NF_PTZ.http_ptzhandler(stop_ch,ptz_cmd, "", "");
          NF_PTZ.http_ptzhandler(stop_ch,"STOP", "", "");
        },600);
        
        setTimeout(function(){
          var ptz_cmd="IRIS_OPEN_CON";
          NF_PTZ.http_ptzhandler(stop_ch,ptz_cmd, "", "");
          NF_PTZ.http_ptzhandler(stop_ch,"STOP", "", "");
        },900);
     
      }
      else if(oldUrl.indexOf("/login")!= -1){
        var header = document.getElementsByTagName('header'); 
        var footer = document.getElementsByTagName('footer'); 
        header[0].style.display="";
        footer[0].style.display="";
      }
      else if(oldUrl.indexOf('/live') != -1){
        if(sharedService.player != 'quick')
          sharedService.stop_player();
      }

      if(newUrl.indexOf('/live') == -1){
        // sharedService.prepForBroadcast(true);
        $('#viewMode_div').hide();
      }
      else if(newUrl.indexOf('/live') != -1){
        $('#viewMode_div').show();
        
      }
      if(newUrl.indexOf('/setup') != -1){
        sharedService.broadcastSessionExpire();
      }
      else{
        sharedService.broadcastClearExpire();
      }
      if(newUrl.indexOf('/login') != -1){
        sharedService.oldUrlForLogin = oldUrl.substr(oldUrl.indexOf('#')+1);
      }
    });
    return sharedService;
  });


angular.module('header', ['storage','login'])
  .controller('HeaderCtrl', function ($scope, $location ,UserService,LoginService,$route, $http) {

    $scope.initInformation = function() {
      if(UserService.modelName == ""){
        var timestamp = new Date().getTime();
        var urlpath="cgi-bin/webra.fcgi?capablity/signal"+"?timestamp="+timestamp;
        var option = {'cache':false};
        $.ajax({
            url: urlpath,
            type: 'get',
            data: {},
            async:false,
            success: function (data) {
           
              
              UserService.setModelName(data.data.devicename);
              UserService.setSignaltype(data.data.signal.signal);
              UserService.setAudioch(data.data.signal.audioch);
              UserService.setRelaych(data.data.signal.relaych);
              UserService.setAlarmch(data.data.signal.alarmch);
              UserService.setSerial(data.data.signal.serial);
              UserService.setRemotemode(data.data.remotemode);
              UserService.setVideoch(data.data.signal.videoch);
              // UserService.setVideoch(1);
            }
          });

      }
    };


    // TODO: Brand can be both of image & string.
    $scope.brand = 'Endura';
    $scope.pageInfo_prefix = "IP Encoder - ";
    
    $scope.gnb = [
      
      // {text: 'Logout admin',       id: 'logout'},
      {text: 'Help',  id: 'help', target: '_blank'},
      {text: 'Login',      id: 'login'},
      {text: 'Settings',        id: 'setup/system/general' },
      {text: 'Live',         id: 'live'}
    ];
    var timer;
    refresh_menutree();
    
    if (!$scope.selectedGnb) {
      var url = $location.$$url.split('/');
      $scope.selectedGnb = url[0] !== '' ? url[0] : url[1];
    }

    $scope.tabLine = function(idx){
      if(idx == parseInt($scope.gnb.length - 1)){
        return "gnb-remove_line";
      } else {
        return "gnb-add_line";
      }
    };

    $scope.active = function (id) {
      var name = $location.$$url.split('/');

      if (id == name[1] ) {
        return 'active';
      } else {
        var navi = id.split('/');
        if(navi[0] == 'setup' && navi[0] == name[1])
          return 'active';
        else
          return 'selected';
      }
    };

    $scope.clicked = function (id , text) {
      $scope.selectedGnb = id;
      // $scope.pageInfo = $scope.Lang[text];
      $scope.route = 1;
      if(id == "live"){
        $scope.pageInfo = $scope.pageInfo_prefix + UserService.modelName;
      }
      else{
        $scope.pageInfo = text+ ": "+$scope.pageInfo_prefix + UserService.modelName;
        if(id == "setup/system/general")
        {
        }
        else{
          if(id == "logout"){
            LoginService.logout(function(msg){
              if(msg == "success"){
                if(LoginService.openMode == 1){
                  $location.url("/live");  
                  
                }
                else{
                  $location.url("/login");   

                }
                LoginService.broadcastItem();
              }
            });
          }
        }
        
      }

    };
   
   
    $scope.viewMode = true;

    $scope.changeViewMode = function(){
      if($scope.viewMode == true)
      {
        $scope.viewMode = false;
         document.getElementById("viewmode").src = "img/liveview/oipMinimize.png";
      }
      else{
        $scope.viewMode = true;
        document.getElementById("viewmode").src = "img/liveview/oipFullScreen.png";
      }
      UserService.prepForBroadcast($scope.viewMode);
    };

    $scope.init = function(){
      // console.log('initheader');
      $scope.initInformation();
      // UserService.ipAddr = UserService.ipAddr.substr(0, UserService.ipAddr.indexOf(":"));
      var addr = window.location.host;
      if(addr.indexOf(":")>0)
        addr = addr.substr(0, addr.indexOf(":"));
      UserService.setIPAddr(addr);
      var location = "";
      if(window.location.hash.substring(1).indexOf("setup") != -1){
        location = "Settings: "
      }
      $scope.pageInfo = location + $scope.pageInfo_prefix + UserService.modelName;
    };
    $scope.$on('sessionExpire',function(){
      clearTimeout(timer);
      timer = setTimeout(popup_session_expire,900000);
    });
    $scope.$on('clearExpire',function(){
      clearTimeout(timer);
    }); 

    $scope.$on('handleBroadcast', function() {
        var location = "";
        if(window.location.hash.substring(1).indexOf("setup") != -1){
          location = "Settings: "
        }
        $scope.pageInfo = location + $scope.pageInfo_prefix + UserService.modelName;
        // console.log('HandleBroadcast header - '+LoginService.loginAuth);
        refresh_menutree();
    });
     $scope.$on('loginBroadcast', function() {
        
        // console.log('loginBroadcast - '+LoginService.loginAuth);
        refresh_menutree();
    });
    function refresh_menutree(){
      if(LoginService.checkAuth(12)==0){
        $scope.gnb = [
          
          {text: LoginService.loginID+' '+$scope.Lang['Logout'],      id: 'logout'},
          {text: ''+LoginService.loginID,      id: 'passwdcg'},
          {text: 'Help',  id: 'help', target: '_blank'},
          {text: 'Settings',        id: 'setup/system/general' },
          {text: 'Live',         id: 'live'}
        ];
        if(UserService.remotemode == 1){
          $scope.gnb = [
            {text: LoginService.loginID+' '+$scope.Lang['Logout'],      id: 'logout'},
            {text: 'Help',  id: 'help', target: '_blank'},
            {text: 'Settings',        id: 'setup/system/general' },
            {text: 'Live',         id: 'live'}
          ];
        }
      }
      else if(LoginService.loginGroup =="VIEWER"||LoginService.loginGroup =="OPERATOR"){
        $scope.gnb = [
          {text: LoginService.loginID+' '+ $scope.Lang['Logout'],      id: 'logout'},
          {text: ''+LoginService.loginID,      id: 'passwdcg'},
          {text: 'Help',  id: 'help', target: '_blank'},
          {text: 'Live',         id: 'live'}
        ];
        if(UserService.remotemode == 1){
           $scope.gnb = [
            {text: LoginService.loginID+' '+ $scope.Lang['Logout'],      id: 'logout'},
            {text: 'Help',  id: 'help', target: '_blank'},
            {text: 'Live',         id: 'live'}
          ];
        }
      }
      else{
        $scope.gnb = [
          {text: 'Login',      id: 'login'},
          {text: 'Help',  id: 'help', target: '_blank'},
          
          // {text: 'Setting',        id: 'setup/system/general' },
          {text: 'Live',         id: 'live'}
        ];
      }
    };
     function popup_session_expire(){
      var progressbar;
      $scope.progressMessage = $scope.Lang["Are you still here?"]+$scope.Lang["Your session will timeout in"]+" 15 seconds.";
      var progressDialog = new BootstrapDialog({
           title:$scope.Lang["Session Management"],
           message: function(dialogRef){
               var $message =$('<div>'+$scope.progressMessage+'</div>');
               var $progressdiv=$('<div class="progress progress-striped active"></div>');
               progressbar = $('<div class="bar" style="width:0%"></div>');
               $progressdiv.append(progressbar);
               $message.append($progressdiv);
               return $message;
           },
           closable: false,
           buttons:[{
            label:'Refresh Session',
            cssClass:'btn-primary',
                action: function(dialog){
                  clearInterval(upgradeInterval);
                  timer = setTimeout(popup_session_expire,900000);
                  progressDialog.close();
                }
           }]
       });
       progressDialog.realize();

       progressDialog.open();
        var progress = 0;
        var upgradeInterval = setInterval(function(){
          progressbar.css('width',progress+'%');  
         
          if(progress == 105){
            clearInterval(upgradeInterval);
            // LoginService.logout();
            progressDialog.close();
            Dialog.open();
          }
          progress+=7;
        },1000);




      $scope.Message = $scope.Lang["Your session has expired."]+"Click button to login.";
      var Dialog = new BootstrapDialog({
           title:$scope.Lang["Session Management"],
           message: function(dialogRef){
               var $message =$('<div>'+$scope.Message+'</div>');
               
               return $message;
           },
           closable: false,
           buttons:[{
            label:'Login',
            cssClass:'btn-primary',
                action: function(dialog){
                  // $scope.move_login();
                  LoginService.logout(function(msg){
                    if(msg == "success"){
                      $location.url("/login");   
                    }
                  });
                  // window.location="/#/login";
                  dialog.close();
                  
                  
                }
           }]
       });
       Dialog.realize();
       
    };
    
  });
