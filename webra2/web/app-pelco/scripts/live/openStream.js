
angular.module('live', ['player','storage','webraApp.mjpeg','http.service', 'webraApp.modal','webraApp.language','webraApp.nfapi','webraApp.iecheck'])
  .controller('openStreamCtrl', function ($scope, mjpeg,UserService, $http, multiLanguage,Nf_Api,IEcheck,$window) {
    
    $scope.dvrMaxCH = 16;
    $scope.channel = {};
    $scope.channel.channelCount = new Array();
    $scope.livePageId = "/live/live_player";
    var rtspAddr= "0.0.0.0";
    var stream = "primary";
    var transmission = "u";
    var player = "PMP";
    var trottle = "1";
    $scope.IPS_1st = "";
    $scope.IPS_2nd = "";
    $scope.quickviewStream_resolution = "";
    $scope.Lang = multiLanguage.getLanguage();

    $scope.AllChannelStreamConfigData;
    $scope.primaryStreamName = $scope.Lang["Primary Stream"];
    $scope.secondaryStreamName = $scope.Lang["Second Stream"];
    $scope.quickViewStreamName = $scope.Lang["QuickView Stream"];
    $scope.selectedStreamName = $scope.primaryStreamName;
    $scope.ptz_view = 0;
    $scope.signal = "ntsc";
    $scope.PMP_version = "1.9.5";
    var name = navigator.userAgent.toLowerCase();
    if (!window.console) {
     window.console = {};
    }
    $scope.IE_check = IEcheck.iecheck();
    $scope.init = function(){
      //cookie가져오기
      $('#activeX').css({"border-width":"0px"});
      $scope.initStreamSelection();

      nocache();
      var request = new Request();
         
      rtspAddr = request.getParam('rtspurl' );
      UserService.rtspport = request.getParam('rtspport' );
      $scope.ptz_view = request.getParam('ptz_view' );
      $scope.loginGroup = request.getParam('loginGroup' );
      $scope.signal = request.getParam('signal' );
      $scope.PMP_version = request.getParam('pmpVersion' );
      if($scope.PMP_version == "false"){
        $scope.PMP_version = false;
      }
      else if($scope.PMP_version == "true"){
        $scope.PMP_version = true;
      }
      console.log($scope.PMP_version);

      //StreamName 가져오기
      $scope.getStreamConfigs();
      
    };  

     $scope.openNewWindow = function(){
       newWindow = window.open("openStream.html?rtspurl="+rtspAddr+"&rtspport="+UserService.rtspport+"&ptz_view="+$scope.ptz_view+"&loginGroup="+$scope.loginGroup+"&signal="+$scope.signal+"&pmpVersion="+$scope.PMP_version,"_blank","resizable=yes,width=600,height=480");
       // newWindow = $window.open("views/openStream.html");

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
    $scope.getStreamConfigs = function(){
      var timestamp = new Date().getTime();
      var urlpath="../../cgi-bin/webra.fcgi?stream/video"+"?timestamp="+timestamp;
      var option = {'cache':false};
      $http.get(urlpath,option).success(function(data){
         $scope.AllChannelStreamConfigData = data.data;
         console.log($scope.AllChannelStreamConfigData);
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
        if($scope.AllChannelStreamConfigData.swver.charAt(2)*1 == 1){
          UserService.dvrMaxCH= 4;
        }
        else if($scope.AllChannelStreamConfigData.swver.charAt(2)*1 == 2){
          UserService.dvrMaxCH= 8; 
        }
        else if($scope.AllChannelStreamConfigData.swver.charAt(2)*1 == 3){
          UserService.dvrMaxCH= 16;
        }
        else if($scope.AllChannelStreamConfigData.swver.charAt(2)*1 == 6){
          UserService.dvrMaxCH= 1;
        }
        

        console.log(UserService.dvrMaxCH);
        $scope.dvrMaxCH = UserService.dvrMaxCH;
        $scope.initChannelArray();

        if($scope.signal == 'ntsc'){
          $scope.quickviewStream_resolution = "704x480";
          
        }
        else if($scope.signal == 'pal'){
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
          // console.log($scope.channel.channelCountSelected.num);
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
      if(stream == "primary"){
        $scope.selectedStreamName = $scope.primaryStreamName;
      }
      else if(stream == "secondary"){
        $scope.selectedStreamName = $scope.secondaryStreamName;
      }
      else if(stream == "quick"){
        $scope.selectedStreamName = $scope.quickViewStreamName;
      }
    };

    function getPlayer(htmlObject) {
      var obj;

      if (document.embeds[0]) {

        obj = document.embeds[0];
      } else {
        obj = document.getElementById('stream1');
        // if (obj.object && !htmlObject) {
        //   obj = obj.object;
        // }
      }
      return obj;
    }

    $scope.snapshot = function(){
      $window.open("/cgi-bin/jpeg.fcgi?api=file&chno="+($scope.channel.channelCountSelected.num-1)+"&q=9","_self");
    };  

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
      }
      else if(num == CANCEL_STREAM_SELECT_CONFIG){
        $scope.streamSelectView=false;  
        $scope.livePageId = "/live/live_player";
        $scope.channel.channelCountSelected = $scope.channel.channelCount[0];
      }
    };
    nocache = function(){
      var d = new Date();
      $scope.timestamp_nocache = d.getTime();
      $scope.timestamp_nocache = "?" + $scope.timestamp_nocache;
    };
    $scope.clickAndDrag = function(){
      var object = getPlayer(false);
      console.log(object);
      object.SetPTZTool("ptzline"); 
      //ptzline ptzbox ptzcenter
      console.log("ptztest");
    };
    var Request = function()
        {
            this.getParam = function( name )
            {
                var result = '';
                var thisUrl = unescape(location.href);
                var params = thisUrl.substring(thisUrl.indexOf('?')+1).split('&');
                for(var i = 0 ; i < params.length ; i++)
                {
                    var keyValue = params[i].split('=');
                    if(keyValue[0].toUpperCase() == name.toUpperCase())
                    {
                        result = keyValue[1];
                        break;
                    }
                }
                return result;
            }
        }

  });