

angular.module('live', ['player','storage','webraApp.mjpeg','webraApp.ptz'])
  .controller('LiveCtrl', function ($scope, IEcheck, UserService, mjpeg,NF_PTZ,$http,LoginService,$location,$window) {
    //toolbar 관련 playeractivexservice.js 이동할것
    
    $scope.viewMode = true;
    $scope.streamSelectView = false;
    // $scope.devicetype = 'cam';
    $scope.dvrMaxCH = 1;
  

    var stream = "primary";
    var transmission = "u";
    var player = "PMP";
    var trottle = "1";
    var currentChannel = 1;

    $scope.AllChannelStreamConfigData;
    $scope.primaryStreamName = $scope.Lang["Primary Stream"];
    $scope.secondaryStreamName = $scope.Lang["Second Stream"];
    $scope.quickViewStreamName = $scope.Lang["QuickView Stream"];
    $scope.selectedStreamName = "";

    $scope.livePageId = "/main";
    $scope.ipAddr = "default";
    $scope.channel = {};
    $scope.channel.channelCount = new Array();
    $scope.loginGroup = "LOGOFF";
    $scope.IE_check = IEcheck.iecheck();
    $scope.PMP_version = "1.9.5";
    $scope.PMP_version_for_show_warning = 100;
    $scope.PMPWarningView = false;

    var name = navigator.userAgent.toLowerCase();
    LoginService.getOpenmode();
    $scope.init = function(){

      // console.log('live init');
      $scope.loginGroup = LoginService.loginGroup;

      var header = document.getElementsByTagName('header'); 
      var footer = document.getElementsByTagName('footer'); 
      header[0].style.display="";
      footer[0].style.display="";
      $('#entire-live').css({"border-width":"1px"});
      
      $scope.livePageId = "/live/live_player";
     
      $scope.ipAddr = UserService.ipAddr;
      
      
      //cookie가져오기
      $scope.initStreamSelection();
      //StreamName 가져오기
      $scope.getStreamConfigs();
      
    };
     function getPlayer(htmlObject) {
      var obj;
      if (document.embeds[0]) {
        obj = document.embeds[0];
      } else {
        obj = document.getElementById('stream1');
        
        if (obj.object && !htmlObject) {
          obj = obj.object;
        }
      }

      return obj;
    }
    $scope.getPMPVersion = function(){
      
      if($scope.IE_check && $scope.player == 'PMP' && $scope.stream != 'quick'){
        var obj = getPlayer(false);
        $scope.PMP_version = obj.getVersion();
        console.log('getversion'+$scope.PMP_version);
        var version = $scope.PMP_version.split(".");
        var tmp = "";
        for(i = 0; i<3;i++){
          tmp+=version[i];
        }
        $scope.PMP_version_for_show_warning = tmp*1;
        if($scope.PMP_version_for_show_warning <195){
          $scope.PMPWarningView = true;
        }
        UserService.player = 'PMP';

      }
      else if($scope.stream == 'quick'){
        UserService.player = "quick";
      }
      
    };
   
    $scope.initChannelArray = function(){
      //채널셀렉트 초기화
      for (var i = 1 ; i <= $scope.dvrMaxCH ; i += 1) {
        $scope.channel.channelCount.push({
          'num' : (i)
        });
      }
      $scope.channel.channelCountSelected = $scope.channel.channelCount[0];
    };
    $scope.IPS_1st = "";
    $scope.IPS_2nd = "";
    $scope.getStreamConfigs = function(){
      var timestamp = new Date().getTime();
      var urlpath="cgi-bin/webra.fcgi?stream/video"+"?timestamp="+timestamp;
      var option = {'cache':false};
      $http.get(urlpath,option).success(function(data){
         $scope.AllChannelStreamConfigData = data.data;
        $scope.primaryStreamName =  $scope.AllChannelStreamConfigData['ch1'].stream1.name;
        $scope.secondaryStreamName =  $scope.AllChannelStreamConfigData['ch1'].stream2.name;
        

        
        if($scope.stream == "primary"){
          $scope.selectedStreamName = $scope.primaryStreamName;
        }
        else if($scope.stream == "secondary"){
          $scope.selectedStreamName = $scope.secondaryStreamName;
        }
        else if($scope.stream == "quick"){
          $scope.selectedStreamName = $scope.quickViewStreamName;
        }

        
        
        //UserService.setModelName($scope.AllChannelStreamConfigData.devicename);
        
        $scope.dvrMaxCH = UserService.dvrMaxCH;
        $scope.initChannelArray();
        // alert(getPlayer(false).getVersion());
        $scope.getPMPVersion();

        if(UserService.signal == 'ntsc'){
          $scope.quickviewStream_resolution = "704x480";
          
        }
        else if(UserService.signal == 'pal'){
          $scope.quickviewStream_resolution = "704x576";
        }

        if($scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream1.fps*1 == 25 && $scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream1.encodeInterval*1 == 3){
          $scope.IPS_1st = 8.333;
        }
        else{
          $scope.IPS_1st = $scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream1.fps*1/$scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream1.encodeInterval*1;
        }
        if($scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream2.fps*1 == 25&& $scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream2.encodeInterval*1 == 3){
          $scope.IPS_2nd = 8.333;
        }
        else{
          $scope.IPS_2nd = $scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream2.fps*1/$scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream2.encodeInterval*1;  
        }

      });
    };
    function setCameraNum(num) {
        var player = document.getElementById("stream1");
        player.SetCameraNum(num);
    }

    $scope.ptz_cmd = -1;
    $scope.ptz_ch = 0;
    $scope.ptz_param1 = 5; //pan
    $scope.ptz_param2 ; //tilt
    $scope.ptz_interval = false;
    $scope.ptz_speed = 40;
    $scope.initPtz = function() {
      console.log("ptzinit");
      $scope.ptz_param1 = 5;
      $scope.ptz_param2 = 5;
      $(".ptzcontroller").mousedown(function() {
        $(".ptzcontroller#"+this.id).css("background-color","#bbb");
        $(".ptzcontroller#"+this.id).css("border-top","1px solid #555");
        $(".ptzcontroller#"+this.id).css("border-left","1px solid #555");

        $scope.ptz_cmd = this.id;
        
        if($scope.ptz_speed != 100){
          $scope.ptz_speed = $scope.ptz_speed+10;  
        }
        if($scope.ptz_cmd == "PAN_LEFT_CON"||$scope.ptz_cmd == "PAN_RIGHT_CON"){
         $scope.ptz_param1 = $scope.ptz_speed; //pan
         $scope.ptz_param2 = 0; //tilt
        }
        else if($scope.ptz_cmd == "TILT_UP_CON"||$scope.ptz_cmd == "TILT_DOWN_CON"){
           $scope.ptz_param1 = 0; //pan
           $scope.ptz_param2 = $scope.ptz_speed; //tilt
        }
       
        NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,$scope.ptz_cmd, $scope.ptz_param1, $scope.ptz_param2);
        $scope.ptz_interval = setInterval(function() {
          if($scope.ptz_speed != 100){
            $scope.ptz_speed = $scope.ptz_speed+10;  
          }
          if($scope.ptz_cmd == "PAN_LEFT_CON"||$scope.ptz_cmd == "PAN_RIGHT_CON"){
           $scope.ptz_param1 = $scope.ptz_speed; //pan
           $scope.ptz_param2 = 0; //tilt
          }
          else if($scope.ptz_cmd == "TILT_UP_CON"||$scope.ptz_cmd == "TILT_DOWN_CON"){
             $scope.ptz_param1 = 0; //pan
             $scope.ptz_param2 = $scope.ptz_speed; //tilt
          }
          NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,$scope.ptz_cmd, $scope.ptz_param1, $scope.ptz_param2);
        }, 500);
      });


      $(".ptzcontroller").mouseup(function() {
        $(".ptzcontroller#"+this.id).css("background-color","#fff");
        $(".ptzcontroller#"+this.id).css("border","1px solid #fff");
        
        clearInterval($scope.ptz_interval);
        for(var i=0;i<5;i++){
          NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,"STOP", $scope.ptz_param1, $scope.ptz_param2);  
        }
        
        $scope.ptz_interval = false;
        $scope.ptz_cmd = -1;
        $scope.ptz_speed = 30;
      }); 


      $('.ptzcontroller').mouseout(function(){
        $(".ptzcontroller#"+this.id).css("background-color","#fff");
         $(".ptzcontroller#"+this.id).css("border","1px solid #fff");
        clearInterval($scope.ptz_interval);
        NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,"STOP", $scope.ptz_param1, $scope.ptz_param2);
        $scope.ptz_interval = false;
        $scope.ptz_cmd = -1;
        $scope.ptz_speed = 30;
      });
    };
    $scope.start_preset = function(){
      $scope.ptz_cmd = "GOTO_PRESET";
      NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,$scope.ptz_cmd, $scope.presetNum, $scope.ptz_param2);

    };
    $scope.start_pattern = function(){
      $scope.ptz_cmd = "RUN_PATTERN";
      NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,$scope.ptz_cmd, $scope.patternNum, $scope.ptz_param2);

    };
    $scope.ptz_home = function(){
      $scope.ptz_cmd = "GOTO_PRESET";
      NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,$scope.ptz_cmd, 30, $scope.ptz_param2);
    };
    $scope.channelChange = function(){
      if($scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream1.fps*1 == 25 && $scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream1.encodeInterval*1 == 3){
        $scope.IPS_1st = 8.333;
      }
      else{
        $scope.IPS_1st = $scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream1.fps*1/$scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream1.encodeInterval*1;
      }
      if($scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream2.fps*1 == 25&& $scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream2.encodeInterval*1 == 3){
        $scope.IPS_2nd = 8.333;
      }
      else{
        $scope.IPS_2nd = $scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream2.fps*1/$scope.AllChannelStreamConfigData['ch'+$scope.channel.channelCountSelected.num].stream2.encodeInterval*1;  
      }

      if($scope.IE_check){ //IE
        if(stream == "quick"){ //IE_jpeg
        }
        else if(player == "quick"){ //IE_quicktime
          var object = document.getElementById('stream1');
          try{
            object.SetAutoPlay(false);
            object.Stop();
            object.SetResetPropertiesOnReload(false);
            // var quickRTSPAddr = UserService.quickTimeAddr+($scope.channel.channelCountSelected.num-1);
            // var quickRTSPAddr = UserService.ipAddr;
            // if(quickRTSPAddr.indexOf(":")>0){
              // quickRTSPAddr = quickRTSPAddr.substr(0, quickRTSPAddr.indexOf(":"));
            // }
            // quickRTSPAddr = "rtsp://"+quickRTSPAddr +":"+UserService.rtspport+"/channel1/";
            // if(UserService.ipAddr == "0.0.0.0")
            // {
            var addr = window.location.host;
            if(addr.indexOf(":")>0){
              addr = addr.substr(0, addr.indexOf(":"));
            } 
                
            var quickRTSPAddr = "rtsp://"+addr+":"+UserService.rtspport+"/channel"+$scope.channel.channelCountSelected.num;
            // } 
            if(stream == "secondary")
            {
              quickRTSPAddr = quickRTSPAddr+"/stream2"; 
            }
            else
            {
              quickRTSPAddr = quickRTSPAddr+"/stream1"; 
            }



            if(transmission == "m")
            {
              quickRTSPAddr = quickRTSPAddr+"m";  
            }
            object.SetURL(quickRTSPAddr);

            object.Play();
          }
          catch(err){
            console.log(err);
          }
          
        }
        else{ //IE_PMP
          setCameraNum($scope.channel.channelCountSelected.num);
          
        }
      }
      else{ //chrome
        if(stream == "quick"){ //chrome_jpeg
        }
        else{ //chrome_quicktime

          var object = getPlayer(false);
          object.SetResetPropertiesOnReload(false);
          object.Stop();
          // var quickRTSPAddr = UserService.quickTimeAddr+($scope.channel.channelCountSelected.num-1);
          

          var addr = window.location.host;
          if(addr.indexOf(":")>0){
            addr = addr.substr(0, addr.indexOf(":"));
          } 
              
          var quickRTSPAddr = "rtsp://"+addr+":"+UserService.rtspport+"/channel"+$scope.channel.channelCountSelected.num;
          // } 
          if(stream == "secondary")
          {
            quickRTSPAddr = quickRTSPAddr+"/stream2"; 
          }
          else
          {
            quickRTSPAddr = quickRTSPAddr+"/stream1"; 
          }


          if(transmission == "m")
          {
            quickRTSPAddr = quickRTSPAddr+"m";  
          }
          object.SetURL(quickRTSPAddr);
          object.Play();
          
        }
      }

      $scope.primaryStreamName =  $scope.AllChannelStreamConfigData['ch'+ $scope.channel.channelCountSelected.num].stream1.name;
      $scope.secondaryStreamName =  $scope.AllChannelStreamConfigData['ch'+ $scope.channel.channelCountSelected.num].stream2.name;
      
      if($scope.stream == "primary"){
        $scope.selectedStreamName = $scope.primaryStreamName;
      }
      else if($scope.stream == "secondary"){
        $scope.selectedStreamName = $scope.secondaryStreamName;
      }
      else if($scope.stream == "quick"){
        $scope.selectedStreamName = $scope.quickViewStreamName;
      }
    };

    
    

    nocache = function(){
      var d = new Date();
      $scope.timestamp_nocache = d.getTime();
      $scope.timestamp_nocache = "?" + $scope.timestamp_nocache;
    };
   

    $scope.openNewWindow = function(){
      var ptz_view = 0;
      if(($scope.loginGroup != 'VIEWER'&&$scope.loginGroup == 'LOGOFF')||($scope.loginGroup == 'LOGOFF'&&$scope.auth_ptz == 0)){
        ptz_view = 1; //visible
      }
      else{
        ptz_view = 0; //invisible
      }
      var rtspURL = "rtsp://"+UserService.ipAddr+":"+UserService.httpport+"/stream"+ currentChannel;
      // console.log(rtspURL);
      newWindow = window.open("views/openStream.html?rtspurl="+rtspURL+"&rtspport="+UserService.rtspport+"&ptz_view="+$scope.auth_ptz+"&loginGroup="+$scope.loginGroup+"&signal="+UserService.signal+"&pmpVersion="+$scope.PMPWarningView,"_blank","resizable=yes,width=600,height=480");
       // newWindow = $window.open("views/openStream.html");



    };
    $scope.changeviewmode = function(){
      if($scope.viewMode == true){
        return 'activeX';

      }
      else{
        return 'activeX-expand';
      }
    };
    $scope.clickAndDrag = function(){
      var object = getPlayer(false);
      
      object.SetPTZTool("ptzline"); 
      //ptzline ptzbox ptzcenter
      
    };
    $scope.$on('loginBroadcast', function(){
      $scope.loginGroup = LoginService.loginGroup;
    });
    $scope.$on('OpenmodeBroadcast',function(){
      
      if(LoginService.openMode == 1){ //open
        // $scope.auth_ptz = 0; //visible
        $scope.init();

        
        if(LoginService.auth_ptz == 1){ //needspassword
          $scope.auth_ptz = LoginService.checkAuth(9);
          if($scope.auth_ptz == 0){
            
            $scope.initPtz();  
          }
        }
        else{ //dont need password
          
          $scope.auth_ptz = 0;
          $scope.initPtz();
        }
      }
      else{
        // $scope.auth_ptz = 1; 
        if(LoginService.loginGroup == 'LOGOFF'){
          $location.url("/login"); 
        }
        else{
          $scope.auth_ptz = 0;
          $scope.init();
          $scope.initPtz();
        }
      }
    });

    $scope.ptzmenu = false;
    $scope.devicelistmenu = false;
    $scope.quickviewStream_resolution = "";
  $scope.$on('handleBroadcast', function() {
    
    if(UserService.signal == 'ntsc'){
      $scope.quickviewStream_resolution = "704x480";
      
    }
    else if(UserService.signal == 'pal'){
      $scope.quickviewStream_resolution = "704x576";
    }
    $scope.viewMode = UserService.viewMode;
    if($scope.viewMode){
      $('#text_header').css("marginTop","0px");
      document.getElementById('wrap').style.width = "1010px";  

      document.getElementById('entire-live').style.width = "1002px";  
      document.getElementById('entire-live').style.height = "";

      // document.getElementById('live_container').style.width = "956px";  
      // document.getElementById('live_container').style.height = "";  


      document.getElementById('live-main').style.width = "780px";  
      document.getElementById('live-main').style.height = "585px";  
      

      document.getElementById('activeX_bar').style.width = "780px";  

       document.getElementById('header').style.width = "1002px";  
      document.getElementById('text_header').style.width = "1000px";  

      document.getElementById('viewmode').style.marginRight = "";
    }
    else{
      $('#text_header').css("marginTop","10px");
      document.getElementById('wrap').style.width = "100%";  

      document.getElementById('entire-live').style.width = "100%";  
      document.getElementById('entire-live').style.height = "100%";  

      document.getElementById('live_container').style.width = "100%";  
      document.getElementById('live_container').style.height = "100%";  

      document.getElementById('live-main').style.width = "95%";  
      document.getElementById('live-main').style.height = "85%";  
      

      document.getElementById('activeX_bar').style.width = "100%";

      document.getElementById('header').style.width = "100%";  
      document.getElementById('text_header').style.width = "100%";  

      document.getElementById('viewmode').style.marginRight = "30px";
    }
    
  });        
  


  
    function WheelEventProc(UserEvent) {
        if (UserEvent < 0)
        { 

        }
        else
        {
        }
    }

    function wheel(event) {
        var UserEvent = 0;
        if (!event) /* For IE. */
            event = window.event;
        if (event.wheelUserEvent) { /* IE/Opera. */
            UserEvent = event.wheelUserEvent / 120;

            if (window.opera)
                UserEvent = -UserEvent;
        } else if (event.detail) { /** Mozilla case. */
            UserEvent = -event.detail / 3;
        }

        if (UserEvent)
            WheelEventProc(UserEvent);

        if (event.preventDefault)
            event.preventDefault();
        event.returnValue = false;
    }

    if (window.addEventListener) {
        window.addEventListener('DOMMouseScroll', wheel, false);
    }

    if($scope.IE_check == true)
    {
      document.getElementById('live-main').onmousewheel = wheel;  
    }

    $scope.snapshot = function(){
      $window.open("/cgi-bin/jpeg.fcgi?api=file&chno="+($scope.channel.channelCountSelected.num-1)+"&q=9","_self");

      // var timestamp = new Date().getTime();
      // var urlpath="cgi-bin/jpeg.fcgi?api=file&chno=0&q=9"+"?timestamp="+timestamp;
      // var option = {'cache':false};
      // $http.get(urlpath,option).success(function(data){
      //   window.open(data.data);
      // });
    };  

    $scope.selectStream = function(num,stream1,transmission1,player1,trottle1){
      var CLICK_STREAM_SELECT = 0;
      var CHANGE_STREAM_SELECT_CONFIG = 1;
      var CANCEL_STREAM_SELECT_CONFIG = 2;
      var currentStream = getCookie("stream");
      if(currentStream == "quick"){//종료시점 다시 잡아야됨.
        clearInterval(JpegInterval);
      }
      
      if(num == CLICK_STREAM_SELECT)
      {
        $scope.streamSelectView=true;
        $scope.livePageId = "/live/live_selectStream";
      }
      else if(num == CHANGE_STREAM_SELECT_CONFIG){
        
        setCookie("stream",stream1,10);
        setCookie("player",player1,10);
        setCookie("transmission",transmission1,10);
        setCookie("trottle",trottle1,10);
        stream = stream1;
        player = player1;
        transmission = transmission1;
        trottle = trottle1;

        if(stream1 == "primary"){
          $scope.selectedStreamName = $scope.primaryStreamName;
        }
        else if(stream1 == "secondary"){
          $scope.selectedStreamName = $scope.secondaryStreamName;
        }
        else if(stream1 == "quick"){
          $scope.selectedStreamName = $scope.quickViewStreamName;
        }
        $scope.channel.channelCountSelected = $scope.channel.channelCount[0];

        $scope.streamSelectView=false; 

        $scope.livePageId = "/live/live_player";

        $scope.initStreamSelection();
        console.log('before getversion');
        setTimeout($scope.getPMPVersion,1000);
        // setTimeout($scope.$apply(),1100);
        // $scope.$apply($scope.versionWarning);
      }
      else if(num == CANCEL_STREAM_SELECT_CONFIG){
        $scope.streamSelectView=false;  
        $scope.livePageId = "/live/live_player";
        $scope.channel.channelCountSelected = $scope.channel.channelCount[0];
      }
    };
    function setCookie(cName, cValue, cDay){
          var expire = new Date();
          expire.setDate(expire.getDate() + cDay);
          cookies = cName + '=' + escape(cValue) + '; path=/ '; // 한글 깨짐을 막기위해 escape(cValue)를 합니다.
          if(typeof cDay != 'undefined') cookies += ';expires=' + expire.toGMTString() + ';';
          document.cookie = cookies;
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
     $scope.initStreamSelection = function(){

        $scope.stream = "primary";
        $scope.transmission = "u";
        $scope.player = "PMP";
        $scope.trottle = "1";
        if(getCookie("stream").length>1){
          stream = getCookie("stream");
          transmission = getCookie("transmission");
          player = getCookie("player");
          trottle =getCookie("trottle");
          
          $scope.stream = getCookie("stream");
          $scope.transmission = getCookie("transmission");
          $scope.player = getCookie("player");
          $scope.trottle =getCookie("trottle");  
        }
      

     }
     $scope.initStreamingPlayer =function(){
      var stream = getCookie("stream");
      var trottle = getCookie("trottle");
      if(stream == "quick"){
        var interval = 1000;
        if(trottle == "1"){
          interval = 1000;  
        }
        else if(trottle == "2"){
          interval = 500;
        }
        
        JpegInterval = setInterval(function(){
          $scope.$apply(function() {
            if($scope.channel.channelCountSelected.num != undefined){
              var timestamp = new Date().getTime();
              $scope.LiveJpeg = '/cgi-bin/jpeg.fcgi?api=raw&q=8&chno='+($scope.channel.channelCountSelected.num-1)+"&timestamp="+timestamp;

            }
          
            
          });
        },interval);
      }
        
     }

    $scope.ptzboxvisibility =function(){
      if(($scope.auth_ptz != 0&&$scope.loginGroup=='LOGOFF')||$scope.loginGroup=='VIEWER'){
        
        return 'live-left-nonauth';
      }
      else{
        return 'live-left';
        
      }
    };
    $scope.stop_pmp = function(){
      var player = document.getElementById('stream1');
      if(player != undefined){
        player.Stop();
      }
    };

    $scope.stop_quickTime = function(){
      var object = getPlayer(false);
      if($scope.IE_check){
        object = document.getElementById('stream1');  
      }

      object.SetAutoPlay(false);
      object.Stop();  
      
    }
    
   
  });





