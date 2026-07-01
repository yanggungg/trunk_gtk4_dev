'use strict';

angular.module('webraApp')
  .controller('CamconfigCtrl', function ($scope, mjpeg, $http,UserService,LoginService,$window,$location,focus,Validate) {
  	$scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;
  	$scope.channelCount = new Array();
    // $scope.channel.channelCountSelected;
    var JpegInterval;
    var interval = 1000;

    $scope.camconfigData;

  	$scope.init = function(){
      var auth = LoginService.checkAuth(12);
      if(auth==1)
      {
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
  	// 	$window.history.back();
      for (var i = 0 ; i < $scope.dvrMaxCH ; i += 1) {
  			$scope.channelCount.push({
  				'num' : (i+1)
  			});
  		}
  		// console.log($scope.channelCount);

      $scope.channelCountSelected = $scope.channelCount[0];
      $scope.startMJPEG();
      $scope.initValues();
      

  	};
    

    $scope.initValues = function(){
      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?camera/image"+"?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
        

        $scope.camconfigData = data.data;
        //console.log($scope.camconfigData);

        // for(var i=0;i<$scope.dvrMaxCH;i++){
        //   $scope.camconfigData[i].color = $scope.camconfigData[i].color*2 - 100;
        //   $scope.camconfigData[i].contrast = $scope.camconfigData[i].contrast*2 - 100;
        //   $scope.camconfigData[i].bright = $scope.camconfigData[i].bright*2 - 100;
        //   $scope.camconfigData[i].tint = $scope.camconfigData[i].tint*2 - 100;
        // }
        
        $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].color,'saturation_slider');
        $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].contrast,'contrast_slider');
        $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].bright,'brightness_slider');
        $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].tint,'hue_slider');
        // copy_dataset = JSON.stringify($scope.IPAddressData);
        

      });
    };

  	$scope.channelChange = function(){

  		// console.log($scope.channelCount);
      $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].color,'saturation_slider');
      $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].contrast,'contrast_slider');
      $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].bright,'brightness_slider');
      $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].tint,'hue_slider');
      focus('camconfigfocus');
  	};

  	$scope.changeProcessing = function() {

      // for(var i=0;i<$scope.dvrMaxCH;i++){
      //   $scope.camconfigData[i].color = Math.floor(($scope.camconfigData[i].color+100)/2);
      //   $scope.camconfigData[i].contrast = Math.floor(($scope.camconfigData[i].contrast+100)/2);
      //   $scope.camconfigData[i].bright = Math.floor(($scope.camconfigData[i].bright+100)/2);
      //   $scope.camconfigData[i].tint = Math.floor(($scope.camconfigData[i].tint+100)/2);
      // }
      var timestamp = new Date().getTime();
      
  		var url = "cgi-bin/webra.fcgi?camera/image"+"?timestamp="+timestamp;
      var params = $scope.camconfigData;
      var option = {cache:false};
      $http.post(url,params,option).success(function(data,status){
        // for(var i=0;i<$scope.dvrMaxCH;i++){
        //   $scope.camconfigData[i].color = $scope.camconfigData[i].color*2 - 100;
        //   $scope.camconfigData[i].contrast = $scope.camconfigData[i].contrast*2 - 100;
        //   $scope.camconfigData[i].bright = $scope.camconfigData[i].bright*2 - 100;
        //   $scope.camconfigData[i].tint = $scope.camconfigData[i].tint*2 - 100;
        // }
      });
  	};


    $scope.startMJPEG = function(){
      JpegInterval = setInterval(function(){
            $scope.$apply(function() {
              // console.log("test!!!!!!!!!!");
                      
              var timestamp = new Date().getTime();
              $scope.LiveJpeg = '/cgi-bin/jpeg.fcgi?api=raw&q=8&chno='+($scope.channelCountSelected.num-1)+"&timestamp="+timestamp;

              
            });
          },interval);
    };
    $( "#saturation_slider" ).slider({ 
        
        min:0,
        max:100,
        range: "min",
        animate:"fast",
        step:1,
        value:0,
        slide:function( event, ui ) {
          // console.log($(this).slider('value'));
          $scope.camconfigData[$scope.channelCountSelected.num-1].color = ui.value;
           $scope.$apply();
        },
        stop:function(event,ui){
          $scope.changeProcessing();
        }
      });
    $( "#contrast_slider" ).slider({ 
        
        min:0,
        max:100,
        range: "min",
        animate:"fast",
        step:1,
        value:0,
        slide:function( event, ui ) {
          // console.log($(this).slider('value'));
          $scope.camconfigData[$scope.channelCountSelected.num-1].contrast = ui.value;
           $scope.$apply();
        },
        stop:function(event,ui){
          $scope.changeProcessing();
        }
      });
    $( "#brightness_slider" ).slider({ 
        
        min:0,
        max:100,
        range: "min",
        animate:"fast",
        step:1,
        value:0,
        slide:function( event, ui ) {
          // console.log($(this).slider('value'));
          $scope.camconfigData[$scope.channelCountSelected.num-1].bright = ui.value;
           $scope.$apply();
        },
        stop:function(event,ui){
          $scope.changeProcessing();
        }
      });
    $( "#hue_slider" ).slider({ 
        
        min:0,
        max:100,
        range: "min",
        animate:"fast",
        step:1,
        value:0,
        slide:function( event, ui ) {
          // console.log($(this).slider('value'));
          $scope.camconfigData[$scope.channelCountSelected.num-1].tint = ui.value;
           $scope.$apply();
        },
        stop:function(event,ui){
          $scope.changeProcessing();
        }
      });
    $scope.change_default = function(){
      $scope.camconfigData[$scope.channelCountSelected.num-1].color = 50;
      $scope.camconfigData[$scope.channelCountSelected.num-1].contrast = 50;
      $scope.camconfigData[$scope.channelCountSelected.num-1].bright = 50;
      $scope.camconfigData[$scope.channelCountSelected.num-1].tint = 50;

      $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].color,'saturation_slider');
        $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].contrast,'contrast_slider');
        $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].bright,'brightness_slider');
        $scope.change_slider($scope.camconfigData[$scope.channelCountSelected.num-1].tint,'hue_slider');
      $scope.changeProcessing();

    }
    $scope.change_slider = function(sliderval,sliderName){
      
      // console.log($scope.camconfigData[$scope.channelCountSelected.num-1].color);
      if($scope.camconfigData[$scope.channelCountSelected.num-1].color<0){
        $scope.camconfigData[$scope.channelCountSelected.num-1].color = 0;
        sliderval = 0;
      }
      else if($scope.camconfigData[$scope.channelCountSelected.num-1].contrast<0){
        $scope.camconfigData[$scope.channelCountSelected.num-1].contrast = 0;
        sliderval = 0;
      }
      else if($scope.camconfigData[$scope.channelCountSelected.num-1].bright <0){
        $scope.camconfigData[$scope.channelCountSelected.num-1].bright = 0;
        sliderval = 0;
      }
      else if($scope.camconfigData[$scope.channelCountSelected.num-1].tint < 0 ){
        $scope.camconfigData[$scope.channelCountSelected.num-1].tint = 0;
        sliderval = 0;
      }

      else if($scope.camconfigData[$scope.channelCountSelected.num-1].color>100){
        $scope.camconfigData[$scope.channelCountSelected.num-1].color = 100;
        sliderval = 100;
      }
      else if($scope.camconfigData[$scope.channelCountSelected.num-1].contrast>100){
        $scope.camconfigData[$scope.channelCountSelected.num-1].contrast = 100;
        sliderval = 100;
      }
      else if($scope.camconfigData[$scope.channelCountSelected.num-1].bright >100){
        $scope.camconfigData[$scope.channelCountSelected.num-1].bright = 100;
        sliderval = 100;
      }
      else if($scope.camconfigData[$scope.channelCountSelected.num-1].tint > 100 ){
        $scope.camconfigData[$scope.channelCountSelected.num-1].tint = 100;
        sliderval = 100;
      }

      $('#'+sliderName).slider("value",sliderval);
    }
    $scope.onlyNumber = function()
    {
        if ((event.keyCode<48)||(event.keyCode>57)){
          event.returnValue = false;  
        }
        
    }
});