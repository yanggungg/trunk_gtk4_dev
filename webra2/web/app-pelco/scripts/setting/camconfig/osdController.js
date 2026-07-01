'use strict';

angular.module('webraApp')
  .controller('OSDCtrl', function ($scope, mjpeg,NF_PTZ,$http,UserService,LoginService,$window,$location,IEcheck) {
  	$scope.dvrMaxCH = UserService.dvrMaxCH;
  	$scope.channel = {};
    $scope.channel.channelCount = new Array();
    $scope.livePageId = "/live/live_player";
    
    var stream = "primary";
    var transmission = "u";
    var player = "PMP";
    var trottle = "1";
    var currentChannel = 1;
    var JpegInterval;

    var IE_check = IEcheck.iecheck();
    var name = navigator.userAgent.toLowerCase();
    $scope.osdData;
   

  	$scope.init = function(){
      var auth = LoginService.checkAuth(12);
      if(auth==1)
      {
        // alert("No permission. Return to the previous page.");
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
      // var auth = LoginService.checkAuth(12);
      // if(auth==1||auth==2)
      // {
      //   window.location = "/#/login";
      // }
  		for (var i = 1 ; i <= $scope.dvrMaxCH ; i += 1) {
        $scope.channel.channelCount.push({
          'num' : (i)

        });
      }
      $scope.initValues();
      nocache();
      $scope.channel.channelCountSelected = $scope.channel.channelCount[0];
      $scope.initPtz();
      $scope.start_osd();
      $scope.initStreamingPlayer();
  		// console.log($scope.channelCount);
  	};

   $scope.initValues = function(){

      var timestamp = new Date().getTime();
      var urlpath="cgi-bin/webra.fcgi?system/info2"+"?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){

        $scope.osdData = data.data;
      });

    };

  	$scope.initPtz = function() {
      console.log("Init PTZ");
      $scope.ptz_param1 = 5;
      $scope.ptz_param2 = 5;
      $(".ptzcontroller").mousedown(function() {
        $(".ptzcontroller#"+this.id).css("background-color","#bbb");
        $(".ptzcontroller#"+this.id).css("border-top","1px solid #555");
        $(".ptzcontroller#"+this.id).css("border-left","1px solid #555");
        console.log(this.id);
        if(this.id == "HOME"){
          $scope.ptz_cmd = 'IRIS_OPEN_CON';
        }
        else{
          $scope.ptz_cmd = this.id;  
        }
        

        NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,$scope.ptz_cmd, $scope.ptz_param1, $scope.ptz_param2);
        $scope.ptz_interval = setInterval(function() {
          NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,$scope.ptz_cmd, $scope.ptz_param1, $scope.ptz_param2);
        }, 500);
      });


      $(".ptzcontroller").mouseup(function() {
        $(".ptzcontroller#"+this.id).css("background-color","#fff");
        $(".ptzcontroller#"+this.id).css("border","1px solid #fff");
        clearInterval($scope.ptz_interval);
        NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,"STOP", $scope.ptz_param1, $scope.ptz_param2);
        $scope.ptz_interval = false;
        $scope.ptz_cmd = -1;
      }); 


      $('.ptzcontroller').mouseout(function(){
        $(".ptzcontroller#"+this.id).css("background-color","#fff");
        $(".ptzcontroller#"+this.id).css("border","1px solid #fff");
        clearInterval($scope.ptz_interval);
        NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,"STOP", $scope.ptz_param1, $scope.ptz_param2);
        $scope.ptz_interval = false;
        $scope.ptz_cmd = -1;
      });
    };
    $scope.channelChange = function(){
      $scope.exit_osd();
      $scope.start_osd();
    };
    $scope.start_osd = function(){
      $scope.ptz_cmd = "SET_PRESET";
      NF_PTZ.http_ptzhandler($scope.channel.channelCountSelected.num-1,$scope.ptz_cmd, 95, 0);
      UserService.osdstartedCH = $scope.channel.channelCountSelected.num-1;
    };
    $scope.exit_osd = function(){
      var stop_ch = UserService.osdstartedCH;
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
    };

    var nocache = function(){
      var d = new Date();
      $scope.timestamp_nocache = d.getTime();
      $scope.timestamp_nocache = "?" + $scope.timestamp_nocache;
    };
   

   $scope.initStreamingPlayer =function(){
      
    var interval = 500;
    JpegInterval = setInterval(function(){
      $scope.$apply(function() {
      //   if(sync == 1){

      //    var timestamp = new Date().getTime();
      //    var urlpath='/cgi-bin/jpeg.fcgi?api=url&q=8&chno='+($scope.channel.channelCountSelected.num-1)+"&timestamp="+timestamp;
      //    var option = {};
      //    sync = 0;
      //    $http.get(urlpath,option).success(function(data){
      //      var parseData = data.split('=');
      //      var path = parseData[3];
      //      console.log(path);
      //      if(path.indexOf("fail") == -1)
      //      {
      //        $scope.LiveJpeg = path;
      //        sync = 1;
      //      }  
      //    });
      // }
        var timestamp = new Date().getTime();
        $scope.LiveJpeg = '/cgi-bin/jpeg.fcgi?api=raw&q=8&chno='+($scope.channel.channelCountSelected.num-1)+"&timestamp="+timestamp;

      });
    },interval);
  }
});	