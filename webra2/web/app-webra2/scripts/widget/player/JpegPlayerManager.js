'use strict';
// TODO.
// 나중에 위젯과 서비스를 분리 해야함.

var jpegPlayerModule = angular.module('webra.widget.player.jpeg', [
    'webra.module.http',
    'webra.module.browser'
  ]);

jpegPlayerModule.directive('jpegPlayer',
                          ['$compile', 'httpModule', 'browserModule',
  function($compile, httpModule) {
    return {
      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      transclude: true,
      link: function(scope, iElm, iAttrs, controller) {
        scope.channel = 0;
        scope.openmode = 0;
        scope.url = "";
        scope.timeout_interval = false;
        scope.cur_resolution = "";

        scope.$on('player:changeChannel', function(event, data){
          //console.log(data);
          scope.channel = parseInt(data);
          scope.InfoParams = {
            "param": {
              "ch": scope.channel
            }
          }
          httpModule.post("camera/setup/stream_get", scope.InfoParams).then(function(result) {
            if (result.data.data && result.data.data.param && result.data.data.param.resolution) {
              scope.cur_resolution = result.data.data.param.resolution.current[0];
            }
          });
        });

        scope.$on('player:playback:play', function(event, StartTime, EndTime, Ch){
          //console.log("지원하지 않습니다.");
        });

        scope.$on('player:playback:forward', function(event, data) {
          //console.log("지원하지 않습니다.");
        });

        scope.$on('player:playback:fastforward', function(event, data) {
          //console.log("지원하지 않습니다.");
        });

        scope.$on('player:playback:backward', function(event, data) {
          //console.log("지원하지 않습니다.");
        });

        scope.$on('player:playback:fastbackward', function(event, data) {
          //console.log("지원하지 않습니다.");
        });

        scope.$on('player:playback:pause', function(event, data) {
          //console.log("지원하지 않습니다.");
        });

        scope.$on('player:playback:stop', function(event, data) {
          //console.log("지원하지 않습니다.");
        });

        scope.$on('player:playback:exit', function(event, data) {
          //console.log("지원하지 않습니다.");
        });

        //for privacy mask
        scope.$on('player:alternative', function(event, data) {
          scope.alternative = data;
        });
        //for privacy mask

        function JpegTemplate() {
          var tmp = "";
          tmp += "<div class='new-jpeg-player' align='center'><img src='{{url}}' class='new-jpeg' /></div>";
          var Player = cookieModule.getCookie('player');
          if(Player == 1) {
            iElm.html(tmp);
            $compile(iElm.contents())(scope);
            update();
          } else {
            setTimeout(function() {
              JpegTemplate();
            },1000);
          }
        };

        function SetupJpegTemplate() {
          var tmp = "";
          tmp += "<div class='new-jpeg-player' align='center'><img src='{{url}}' class='new-jpeg' /></div>";

          iElm.html(tmp);
          $compile(iElm.contents())(scope);
          update();
        };

        function SetupOpenmodeJpegTemplate() {
          var tmp = "";
          tmp += "<div class='new-jpeg-player' align='center'><img src='{{url}}' class='openmode-new-jpeg' /></div>";

          var Player = cookieModule.getCookie('player');
          if(Player != 3) { // 3: EMBEDDED
            iElm.html(tmp);
            $compile(iElm.contents())(scope);
            update();
          } else {
            setTimeout(function() {
              SetupOpenmodeJpegTemplate();
            },1000);
          }
        };


        scope.$on('$locationChangeSuccess', function(event) {
          scope.timeout_interval = false;
        });
        
        scope.$on('player:jpeg:stop', function(event) {
          scope.timeout_interval = false;
        });

        function update() {
          var success = function(data) {
            var filepath = data.data.data.ch.filepath;
            scope.url = filepath;

            if(scope.timeout_interval) {
              setTimeout(update, 2000);
            } 
          };
          var error = function(data) {
            //console.log(data);
          };

          var timestamp = new Date().getTime() + new Date().getMilliseconds();
          var rand = Math.floor(Math.random() * 10000) + 1;
          var location = window.location;
          var params = {};
          var cgi_url = "/cgi-bin/webra.fcgi?";
          var url = cgi_url + "jpeg/uri" + "?" + "ch=" + scope.channel + "&" + "openmode=" + scope.openmode + "?" + timestamp + rand;
          
          httpModule.get(url, params)
            .then(success, error);

          //for privacy mask
          if(scope.alternative != undefined && scope.alternative == true)
          {
            var image_width = 0;
            var image_height = 0;

            //get jpeg size
            var img = new Image();
            img.onload = function()
            {
              image_width = this.width;
              image_height = this.height;
            }
            img.src = scope.url;
            //get jpeg size

            //change img elem width
            iElm.contents().contents().on('load', function(){
              if(image_height != 0)
              {
                if(image_width / image_height == 4 / 3)
                {
                  this.style.width = "539px";
                }
                else
                {
                  if (scope.cur_resolution == 's' && (image_height == 360 || image_height == 720)) {
                    this.style.width = "692px";
                  } else {
                    this.style.width = "100%";
                  }
                }  
              }
            });
            //change img elem width
          }
          //for privacy mask
          // if(scope.channel == )
          
        }

        if(parseInt(iAttrs.openmode)) {
          scope.openmode = 1;
        } else {
          scope.openmode = 0;
        }

        if(iAttrs.path === "setup") {
          SetupJpegTemplate();
          scope.timeout_interval = true;
        } else if(iAttrs.path === "openmode") {
          SetupOpenmodeJpegTemplate();
          scope.timeout_interval = true;
        } else {
          JpegTemplate();
          scope.timeout_interval = true;
        }
        
        
      }
    };
  }
  ]);
;
