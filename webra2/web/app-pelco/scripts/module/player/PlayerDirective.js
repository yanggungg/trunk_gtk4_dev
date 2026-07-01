

angular.module('player', ['storage','ngCookies','webraApp.iecheck'])
  .directive('appPlayer', function($compile, UserService, $cookieStore,IEcheck) {
    var activexTemplate;
    var rtspAddr ;//= "rtsp://192.168.120.16/stream1";

    var jpegTemplate = '<div id="JpegWindow" class="player{{type}}"><img ng-src="{{$parent.LiveJpeg}}" class="playerJpeg"></div>';
    var getTemplate = function(playerType) {
      var template = '';
      switch (playerType) {
        case 'Activex':
          template = activexTemplate;
          break;
        case 'Jpeg':
          template = jpegTemplate;
          break;
        default:
          template = jpegTemplate;
          break;
      }
      return template;
    }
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
    var get_hash = function() {

      // UserService.ipAddr = UserService.ipAddr.substr(0, UserService.ipAddr.indexOf(":"));
      var stream = getCookie("stream");//$cookieStore.get("stream");
      var transmission = getCookie("transmission");//$cookieStore.get("transmission");
      var player = getCookie("player");//$cookieStore.get("player");
      var trottle = getCookie("trottle");// $cookieStore.get("trottle");

      // console.log("****"+trottle);

      if(UserService.ipAddr == "0.0.0.0")
      {
        var request = new Request();
        rtspAddr = request.getParam('rtspurl');
      } 
      else  
      {
        rtspAddr = "rtsp://"+UserService.ipAddr+":"+UserService.httpport+"/stream"; 
        if(stream == "secondary")
        {
          rtspAddr = rtspAddr+"2"; 
        }
        else
        {
          rtspAddr = rtspAddr+"1"; 
        }

        if(transmission == "m")
        {
          rtspAddr = rtspAddr+"m";  
        }
        // console.log(rtspAddr);
      }  
      var viewpage = "";
      var url = window.location.hash;
      var IE_check = IEcheck.iecheck();
      var name = navigator.userAgent.toLowerCase();
      url = url.split('/')[1];
      if(url == "live")
        viewpage = "ax";
      else
        viewpage = "nlive_ax";

      // UserService.player = player;
    

      if(IE_check){ //IE
        if(stream == "quick"){
          activexTemplate = jpegTemplate;

          
        }
        else if(player == "quick")  //IE-QuickTIme
        { 

          // var quickRTSPAddr = UserService.ipAddr;
          // if(quickRTSPAddr.indexOf(":")>0){
          //   quickRTSPAddr = quickRTSPAddr.substr(0, quickRTSPAddr.indexOf(":"));
          // }
          // quickRTSPAddr = "rtsp://"+quickRTSPAddr +":"+UserService.rtspport+"/channel1/";
          // if(UserService.ipAddr == "0.0.0.0")
          // {
          //    var addr = window.location.host;
          //     if(addr.indexOf(":")>0){
          //       addr = addr.substr(0, addr.indexOf(":"));
          //     } 
              
          //     quickRTSPAddr = "rtsp://"+addr+":"+UserService.rtspport+"/channel1/";
          // } 
          // if(stream == "secondary")
          // {
          //   quickRTSPAddr = quickRTSPAddr+"stream2"; 
          // }
          // else
          // {
          //   quickRTSPAddr = quickRTSPAddr+"stream1"; 
          // }
          var addr = window.location.host;
          if(addr.indexOf(":")>0){
            addr = addr.substr(0, addr.indexOf(":"));
          } 
              
          var quickRTSPAddr = "rtsp://"+addr+":"+UserService.rtspport+"/channel1";
          // } 
          if(stream == "secondary")
          {
            quickRTSPAddr = quickRTSPAddr+"/stream2"; 
          }
          else
          {
            quickRTSPAddr = quickRTSPAddr+"/stream1"; 
          }
          


          var arguments = new Array();

          arguments.push('/jpeg');
          arguments.push('100%');
          arguments.push('100%');
          arguments.push('');
          arguments.push('type');
          arguments.push('video/quicktime');
          arguments.push('enablejavascript');
          arguments.push('True');
          arguments.push('scale');
          arguments.push('tofit');
          arguments.push('autoplay');
          arguments.push('True');
          arguments.push('controller');
          arguments.push('False');
          arguments.push('postdoevents');
          arguments.push('True');
          arguments.push('showlogo');
          arguments.push('False');
          // arguments.push('href');
          // arguments.push('javascript:function(){}');
          arguments.push('cache');
          arguments.push('False');
          arguments.push('qtsrc');

          UserService.setQuickTimeAddr(quickRTSPAddr);
          
          if(transmission == "m")
          {
            quickRTSPAddr = quickRTSPAddr+"m";  
          }


          arguments.push(quickRTSPAddr);

          arguments.push('id');
          arguments.push("stream1");
          activexTemplate = QT_WriteOBJECT(arguments);
          // alert(activexTemplate);
          
          console.log(quickRTSPAddr);
        }
        else{
          //IE-PMP
          var playerInstalled = detectPelcoMediaPlayer();  
          // var playerInstalled = detectPelcoMediaPlayer();  
          if(playerInstalled){
              
              var argument = new Array(8);
              argument[0] = rtspAddr;
              argument[1] = "100%";
              argument[2] = "100%";
              argument[3] = "1,0,0,0";
              argument[4] = "RTSPURL";
              argument[5] = rtspAddr;
              argument[6] = "stream1";

              var PMPObj = GenerateOBJECTText('stream1', '100%', '100%', '',
                                        'ID', 'stream1',
                                        'QTSRC', rtspAddr,
                                        'PORT', '80',
                                        'CAMERANUM', '1',
                                        'PTZTOOL','',
                                        'CONTROLLER', 'true',
                                        'AUTOPLAY','true',
                                        'BGCOLOR', '#000000',
                                        'PTZCOLOR', '#00FF00',
                                        'PTZWIDTH', '1',
                                        'VOLUME', '100');
              activexTemplate = PMPObj;
              console.log(rtspAddr);
          }
          else
          {
            var p = "<div class='live_border'><p class='live_noplayer'>The Pelco Media Player plugin(version 1.9.5 or later) is required for this stream. Please see your resource disk or go to <a href='http://www.pelco.com/' target='_blank' >pelco.com</a><br><a href='http://www.pelco.com/' target='_blank' >Click here</a> to use Quicktime.</p></div>";
            
            activexTemplate = p;
          }

        
        }

      }else{  //chrome

        if(stream == "quick"){ //mjpeg
          activexTemplate = jpegTemplate;
        }
        else{ //quicktimeplayer

          // var quickRTSPAddr = UserService.ipAddr;
          // console.log(quickRTSPAddr);
          // if(quickRTSPAddr.indexOf(":")>0){
          //   quickRTSPAddr = quickRTSPAddr.substr(0, quickRTSPAddr.indexOf(":"));
          // }
          // quickRTSPAddr = "rtsp://"+quickRTSPAddr +":"+UserService.rtspport+"/channel1/";
          
          // if(UserService.ipAddr == "0.0.0.0")
          // {
          //    var addr = window.location.host;
          //     if(addr.indexOf(":")>0)
          //       addr = addr.substr(0, addr.indexOf(":"));
          //      quickRTSPAddr = "rtsp://"+addr+":"+UserService.rtspport+"/channel1/";
          // } 
          // if(stream == "secondary")
          // {
          //   quickRTSPAddr = quickRTSPAddr+"stream2"; 
          // }
          // else
          // {
          //   quickRTSPAddr = quickRTSPAddr+"stream1"; 
          // }


          // UserService.setQuickTimeAddr(quickRTSPAddr);
          // console.log(quickRTSPAddr);
          var addr = window.location.host;
          if(addr.indexOf(":")>0){
            addr = addr.substr(0, addr.indexOf(":"));
          } 
              
          var quickRTSPAddr = "rtsp://"+addr+":"+UserService.rtspport+"/channel1";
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

          var arguments = new Array();

          arguments.push('/jpeg');
          arguments.push('100%');
          arguments.push('100%');
          arguments.push('');
          arguments.push('type');
          arguments.push('video/quicktime');
          arguments.push('enablejavascript');
          arguments.push('True');
          arguments.push('scale');
          arguments.push('tofit');
          arguments.push('autoplay');
          arguments.push('True');
          arguments.push('controller');
          arguments.push('False');
          arguments.push('postdoevents');
          arguments.push('True');
          arguments.push('showlogo');
          arguments.push('False');
          // arguments.push('href');
          // arguments.push('javascript:function(){}');
          arguments.push('qtsrc');

          
          arguments.push(quickRTSPAddr);

          activexTemplate = QT_WriteOBJECT(arguments );
          console.log(quickRTSPAddr);
          
        }
        
      }


      if(viewpage == 'ax') return "live";
      if(viewpage != 'ax') return "setup";


    }

    var initPlayer = function(playerType, $scope) {
      var streamInfo = $scope.streamInfo;

      switch (playerType) {
        case 'Activex':

          break;
        case 'Jpeg':
          break;
        default:
          break;
      }
    }

    var PlayerCtrl = function($scope) {
      var streamInfo = $scope.streamInfo = {
        id: 'ADMIN',
        pw: '1234',
        mac: '00:11:60:FF:00:36',
        httpPort: '80',
        rtspPort: '554',
        bufferTime: '0',
        protocol: '1',
        stream: '0',
        resolution: '0'
      };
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
      

    var linker = function (scope, element, attrs) {
      get_hash();
      scope.type = attrs.appPlayer;
      element.html(getTemplate(attrs.appPlayer)).show();
      $compile(element.contents())(scope);
      initPlayer(attrs.appPlayer, scope);
    }

    return {
      restrict: 'A',
      replace: false,
      link: linker,
      controller: PlayerCtrl,
      scope: {
        content: '='
      }
    }
  });

