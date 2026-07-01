'use strict';

angular.module('webraApp')
  .controller('AudioCtrl', function ($scope,$http,$sce,UserService,LoginService,$window,$location) {
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";

  	$scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;
  	$scope.channelCount = new Array();
    $scope.audioData;
    var copyDataSet;
  	$scope.init = function(){
      var auth = LoginService.checkAuth(5);
      if(auth==1)
      {
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
  		for (var i = 0 ; i < $scope.dvrMaxCH ; i += 1) {
  			$scope.channelCount.push({
  				'num' : (i+1)
  			});
  		}
  		// console.log($scope.channelCount);
      $scope.channelCountSelected = $scope.channelCount[0];
      $scope.initAudioStream();
  	};
    $scope.change_slider = function(sliderval,sliderName){
      $('#'+sliderName).slider("value",sliderval);
      
      if($scope.audioData[$scope.channelCountSelected.num-1].volume<1){
        $scope.audioData[$scope.channelCountSelected.num-1].volume = 1;
      }
      else if($scope.audioData[$scope.channelCountSelected.num-1].volume>100){
        $scope.audioData[$scope.channelCountSelected.num-1].volume = 100;
      }
      
    }
    $scope.initAudioStream = function(){

      $( "#audio_volume_slider" ).slider({ 
        
        min:0,
        max:100,
        range: "min",
        animate:"fast",
        step:1,
        value:4,
        slide:function( event, ui ) {
          // console.log(ui.value);
          $scope.audioData[$scope.channelCountSelected.num-1].volume = ui.value;
           $scope.$apply();
        }
      });

      

      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?stream/audio"+"?timestamp="+timestamp;
      var option = {cache:false,'time':new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        console.log(data);
        $scope.audioData = data.data;
        copyDataSet = JSON.stringify($scope.audioData);
        $scope.change_slider($scope.audioData[$scope.channelCountSelected.num-1].volume,'audio_volume_slider');
        // $scope.initValues();
        // $scope.change_preset();
        // $scope.channelChange();
        $scope.audio_onoff();
      });
    };

  	// $scope.channelChange = function(){
   //    var ch = $scope.channelCountSelected.num-1;

   //    // $scope.audio = $scope.audioData[ch].enable;
   //    // $scope.mute = $scope.audioData[ch].mute;
     
   //    $scope.audio_volume = $scope.audioData[ch].volume;
   //    $scope.change_slider($scope.audio_volume,'audio_volume_slider');
   //    $scope.audio_onoff();
  	// };
    $scope.audio_onoff = function(){
      if($scope.audioData[$scope.channelCountSelected.num-1].enable == "1"){
        $( "#audio_volume_slider" ).slider( "option", "disabled", false );

      }
      else{
        $( "#audio_volume_slider" ).slider( "option", "disabled", true );
      }
    };
  	$scope.save_setting = function(){
      $scope.messagebox = 0;
      // var ch = $scope.channelCountSelected.num-1;
  		// $scope.audioData[ch].enable = $scope.audio*1;
      // $scope.audioData[ch].mute = $scope.mute
      // $scope.audioData[ch].volume = $scope.audio_volume;
      // console.log($scope.audioData);

      for(var i =0; i<$scope.dvrMaxCH;i++){
        
        if($scope.audioData[i].volume == undefined||$scope.audioData[i].volume == null){
          $scope.audioData[i].volume = JSON.parse(copyDataSet)[i].volume;
        }
      }


      for(var i=0;i<$scope.channelCount.length;i++){
        if($scope.audioData[i].enable == "1"){
          $scope.audioData[i].enable = true;
        }
        else if($scope.audioData[i].enable == "0"){
          $scope.audioData[i].enable = false; 
        }
      }
      var timestamp = new Date().getTime();
      
      var url = "cgi-bin/webra.fcgi?stream/audio"+"?timestamp="+timestamp;
      
      var params = $scope.audioData;
      var option = {cache:false,'time':new Date().getTime()};
      $http.post(url,params,option).success(function(data,status){
        // console.log(data);
        // alert("Audio Configration Saved");
        $scope.messagebox = 1;
        $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
        LoginService.pagemodified = false;
        $scope.popup_progress();
      });
  	};

    $scope.popup_progress = function(){

      var progressbar;
      $scope.progressMessage = $scope.Lang["Please wait"];
      var progressDialog = new BootstrapDialog({
           title:$scope.Lang["Please wait"],
           message: function(dialogRef){
               var $message =$('<div>'+$scope.progressMessage+'</div>');
               var $progressdiv=$('<div class="progress progress-striped active"></div>');
               progressbar = $('<div class="bar" style="width:0%"></div>');
               $progressdiv.append(progressbar);
               $message.append($progressdiv);
               return $message;
           },
           closable: false
      });
      progressDialog.realize();
      progressDialog.open();
      var progress = 0;
      var upgradeInterval = setInterval(function(){
        progressbar.css('width',progress+'%');  
       
        if(progress == 110){
          clearInterval(upgradeInterval);
          progressDialog.close();
         
        }
        progress+=2;
      },140);
    }
    $scope.reset =function(){
      $scope.audioData = JSON.parse(copyDataSet);
      LoginService.pagemodified = false;
      $scope.change_slider($scope.audioData[$scope.channelCountSelected.num-1].volume,'audio_volume_slider');
      $scope.audio_onoff();
    };
    $scope.onlyNumber = function()
    {
        if ((event.keyCode<48)||(event.keyCode>57)){
          event.returnValue = false;  
        }
        
    }
});