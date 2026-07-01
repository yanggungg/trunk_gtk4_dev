'use strict';

angular.module('webraApp')
  .controller('VideoCtrl', function ($scope,$http,UserService,$sce,LoginService,$window,$location) {
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";

    $scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;
    $scope.channelCount = new Array();
    
    $scope.NTSCResolutionArray = [{"resolution":"720x480"},{"resolution":"704x480"},{"resolution":"704x240"},{"resolution":"352x240"}];
    $scope.PALResolutionArray = [{"resolution":"720x576"},{"resolution":"704x576"},{"resolution":"704x288"},{"resolution":"352x288"}];
    $scope.resolutionArray_1st ;
    $scope.resolutionArray_2nd;

    $scope.NTSCImageRateArray = [{"rate":"30"},{"rate":"15"},{"rate":"10"},{"rate":"7.5"},{"rate":"6"},{"rate":"5"},{"rate":"3"},{"rate":"2.5"},{"rate":"2"},{"rate":"1"}];
    $scope.PALImageRateArray = [{"rate":"25"},{"rate":"12.5"},{"rate":"8.333"},{"rate":"5"},{"rate":"2.5"},{"rate":"1"}];
    $scope.imageRateArray_1st ;
    $scope.imageRateArray_2nd ;

    
    $scope.primaryStreamName = "Primary Stream";
    $scope.secondStreamName = "Second Stream";
    
    $scope.analogInput_1st = "pal";
    $scope.analogInput_2nd = "pal";

    $scope.primary_text_Res_High;
    $scope.primary_text_IPS_High;
    $scope.secondary_text_Res_High;
    $scope.secondary_text_IPS_High;

    $scope.primary_text_Res_Mideum;
    $scope.primary_text_IPS_Mideum;
    $scope.secondary_text_Res_Mideum;
    $scope.secondary_text_IPS_Mideum;

    $scope.primary_text_Res_Low;
    $scope.primary_text_IPS_Low;
    $scope.secondary_text_Res_Low;
    $scope.secondary_text_IPS_Low;
   
   
   


    var trottle;
    $scope.AllChannelStreamConfigData;
    var data_string;

    $scope.init = function(){
      var auth = LoginService.checkAuth(12);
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

      $scope.analogInput = UserService.signal;
      console.log($scope.analogInput);

      if($scope.analogInput == "ntsc"){
        $scope.resolutionArray_1st = $scope.NTSCResolutionArray;
        $scope.imageRateArray_1st = $scope.NTSCImageRateArray;

         $scope.resolutionArray_2nd = $scope.NTSCResolutionArray;
        $scope.imageRateArray_2nd = $scope.NTSCImageRateArray;

        $scope.primary_text_Res_High = "704x480";
        $scope.primary_text_IPS_High = "30IPS";
        $scope.secondary_text_Res_High = "352x240";
        $scope.secondary_text_IPS_High = "15IPS";

        $scope.primary_text_Res_Mideum = "704x240";
        $scope.primary_text_IPS_Mideum = "30IPS";
        $scope.secondary_text_Res_Mideum = "352x240";
        $scope.secondary_text_IPS_Mideum = "15IPS";

        $scope.primary_text_Res_Low = "352x240";
        $scope.primary_text_IPS_Low = "15IPS";
        $scope.secondary_text_Res_Low = "352x240";
        $scope.secondary_text_IPS_Low = "15IPS";
      }
      else if($scope.analogInput == "pal"){
        $scope.resolutionArray_1st = $scope.PALResolutionArray;
        $scope.imageRateArray_1st = $scope.PALImageRateArray;

        $scope.resolutionArray_2nd = $scope.PALResolutionArray;
        $scope.imageRateArray_2nd = $scope.PALImageRateArray;

        $scope.primary_text_Res_High = "704x576";
        $scope.primary_text_IPS_High = "25IPS";
        $scope.secondary_text_Res_High = "352x288";
        $scope.secondary_text_IPS_High = "12.5IPS";

        $scope.primary_text_Res_Mideum  = "702x288";
        $scope.primary_text_IPS_Mideum = "25IPS";
        $scope.secondary_text_Res_Mideum = "352x288";
        $scope.secondary_text_IPS_Mideum = "12.5IPS";

        $scope.primary_text_Res_Low = "352x288";
        $scope.primary_text_IPS_Low = "12.5IPS";
        $scope.secondary_text_Res_Low = "352x288";
        $scope.secondary_text_IPS_Low = "12.5IPS";


      }

      // $scope.analogInput_2nd = UserService.signal;

      // if($scope.analogInput_2nd == "ntsc"){
       
      // }
      // else if($scope.analogInput_2nd == "pal"){
        
      // }

      $scope.primary_bitrate = 1000;
      $( "#primary_bitrate_slider" ).slider({ 
        
        min:400,
        max:4500,
        range: "min",
        animate:"fast",
        step:5,
        value:$scope.primary_bitrate,
        slide:function( event, ui ) {
          // console.log($(this).slider('value'));
          $scope.primary_bitrate = ui.value;
           $scope.$apply();
        }
      });

      $scope.primary_interval = 100;
      $( "#primary_interval_slider" ).slider({ 
        
        min:1,
        max:160,
        range: "min",
        animate:"fast",
        step:1,
        value:$scope.primary_interval,
        slide:function( event, ui ) {
          // console.log($(this).slider('value'));
          $scope.primary_interval = ui.value;
           $scope.$apply();
        }
      });
      
      $scope.secondary_bitrate = 1000;
      $( "#secondary_bitrate_slider" ).slider({ 
        
        min:100,
        max:2500,
        range: "min",
        animate:"fast",
        step:5,
        value:$scope.secondary_bitrate,
        slide:function( event, ui ) {
          // console.log($(this).slider('value'));
          $scope.secondary_bitrate = ui.value;
           $scope.$apply();
        }
      });

      $scope.secondary_interval = 33;
      $( "#secondary_interval_slider" ).slider({ 
        
        min:1,
        max:80,
        range: "min",
        animate:"fast",
        step:1,
        value:$scope.secondary_interval,
        slide:function( event, ui ) {
          // console.log($(this).slider('value'));
          $scope.secondary_interval = ui.value;
           $scope.$apply();
        }
      });

      $scope.qos_1st = 34;
      $scope.qos_2nd = 34;

      
      $scope.getStreamConfigs();
      
         



            // data+=',"ch5":{"preset":"High","stream1":{"name": "b stream1","enable": false,"codec": "H264","size":"704x480","fps":"30","encodeInterval":"20","gop":"100","bitrate":"1000","rateControl":"CBR","signing":"1","qosCode":"32","mstart":"1","maddr":"4020790548","mport":"53000","mttl":"5","profile":"Baseline"},"stream2":{"name": "b stream2","enable": false,"codec": "H264","sze":"352x288","fps":"5","encodeInterval":"20","gop":"100","bitrate":"1000","rateControl":"CBR","signing":"1","qosCode":"32","mstart":"1","maddr":"4020790548","mport":"53000","mttl":"5","profile":"Baseline"}}';
           
           
      

      

      $scope.channelCountSelected = $scope.channelCount[0];
      trottle =getCookie("trottle");

      
    };
    
    $scope.initValues = function(){
      // $scope.AllChannelStreamConfigData = JSON.parse(data);
      // $scope.AllChannelStreamConfigData_copy = $scope.AllChannelStreamConfigData;
      $scope.changeControlValues(1);

    };
    $scope.getStreamConfigs = function(){
      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?stream/video"+"?timestamp="+timestamp;
     
      var option = {cache:false,'time':new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        console.log(data);
        $scope.AllChannelStreamConfigData = data.data;
        $scope.change_preset();
        $scope.initValues();
        
        
      });

    
    };
    var prevCh = 100;
    $scope.resetData = function(){
      prevCh = 100;
      $scope.changeControlValues($scope.channelCountSelected.num);
      LoginService.pagemodified = false;
    };
    $scope.changeControlValues = function(ch){
      if(prevCh != 100)
      { //이전채널 정보 저장.
        var data = $scope.AllChannelStreamConfigData['ch'+prevCh];
        // console.log(data);

        data.preset = $scope.preset;
        //set primary 
        data.stream1.name = $scope.primaryStreamName;
        data.stream1.qosCode = $scope.qos_1st;
        data.stream1.codec = $scope.compression_1st;
        if($scope.endurasign_1st == true)
        {
          data.stream1.signing = true;
        }
        else{
          data.stream1.signing = false;
        }
        data.stream1.size = $scope.resolution_1st ;
        data.stream1.profile = $scope.profile_1st ;
        if($scope.imageRate_1st*1 == 8.333)
        {
          data.stream1.encodeInterval = 3;
        }
        else{
          data.stream1.encodeInterval = (data.stream1.fps*1/$scope.imageRate_1st*1) ;  
        }
        // data.stream1.encodeInterval = (data.stream1.fps*1/$scope.imageRate_1st*1) ;

        data.stream1.bitrate = $scope.primary_bitrate;
        data.stream1.gop = $scope.primary_interval ;


        //set secondary 
        data.stream2.name = $scope.secondaryStreamName ;
        data.stream2.qosCode = $scope.qos_2nd;
        data.stream2.codec = $scope.compression_2nd ;
        if($scope.endurasign_2nd == true)
        {
          data.stream2.signing = true;
        }
        else{
          data.stream2.signing = false;
        }
        data.stream2.size = $scope.resolution_2nd ;
        data.stream2.profile = $scope.profile_2nd;
        // data.stream2.encodeInterval = (data.stream2.fps*1/$scope.imageRate_2nd*1) ;
        if($scope.imageRate_2nd*1 == 8.333)
        {
          data.stream2.encodeInterval = 3;
        }
        else{
          data.stream2.encodeInterval = (data.stream2.fps*1/$scope.imageRate_2nd*1) ;
        }
        data.stream2.bitrate = $scope.secondary_bitrate;
        data.stream2.gop = $scope.secondary_interval ;
        

      }
      var data = $scope.AllChannelStreamConfigData['ch'+ch];
      console.log($scope.AllChannelStreamConfigData);
      $scope.preset = data.preset;
      //set primary 
      $scope.primaryStreamName = data.stream1.name;
      
      $scope.compression_1st = data.stream1.codec;
      if(data.stream1.signing == true)
      {
        $scope.endurasign_1st = true;
      }
      else{
        $scope.endurasign_1st = false; 
      }
      $scope.resolution_1st = data.stream1.size;
      $scope.profile_1st = data.stream1.profile;

      if(data.stream1.fps == 25 && data.stream1.encodeInterval == 3){
        $scope.imageRate_1st = "8.333";
      } 
      else{
        $scope.imageRate_1st = (data.stream1.fps*1/data.stream1.encodeInterval*1)+"";  
      }
      $scope.setDefaultValueBySettings(1);
      $scope.qos_1st = data.stream1.qosCode*1;
      $scope.primary_bitrate = data.stream1.bitrate*1;
      $scope.change_slider($scope.primary_bitrate,'primary_bitrate_slider');
      $scope.primary_interval = data.stream1.gop*1;
      $scope.change_slider($scope.primary_interval,'primary_interval_slider');



      //set secondary 
      $scope.secondaryStreamName = data.stream2.name;
      
      $scope.compression_2nd = data.stream2.codec;
      if(data.stream2.signing == true)
      {
        $scope.endurasign_2nd = true;
      }
      else{
        $scope.endurasign_2nd = false; 
      }
      $scope.resolution_2nd = data.stream2.size;
      $scope.profile_2nd = data.stream2.profile;
      if(data.stream2.fps == 25 && data.stream2.encodeInterval == 3){
        $scope.imageRate_2nd = "8.333";
      } 
      else{
        $scope.imageRate_2nd = (data.stream2.fps*1/data.stream2.encodeInterval*1)+"";
      }
      
      // if($scope.preset != 'Custom'){
        
        $scope.setDefaultValueBySettings(2);  
      // }
      $scope.qos_2nd = data.stream2.qosCode*1;
      $scope.secondary_bitrate = data.stream2.bitrate*1;
      $scope.change_slider($scope.secondary_bitrate,'secondary_bitrate_slider');
      $scope.secondary_interval = data.stream2.gop*1;
      $scope.change_slider($scope.secondary_interval,'secondary_interval_slider');
      
      // if($scope.preset != 'Custom'){
      //   $scope.setDefaultValueBySettings(1);
      //   $scope.setDefaultValueBySettings(2);
      // }
      $scope.change_preset();
      
    


      if($scope.preset != 'Custom')
      {
        $( "#primary_bitrate_slider" ).slider( "option", "disabled", true );
        $( "#primary_interval_slider" ).slider( "option", "disabled", true );
        $( "#secondary_bitrate_slider" ).slider( "option", "disabled", true );
        $( "#secondary_interval_slider" ).slider( "option", "disabled", true );

      }
      else{
        $( "#primary_bitrate_slider" ).slider( "option", "disabled", false ); 
        $( "#primary_interval_slider" ).slider( "option", "disabled", false );
        $( "#secondary_bitrate_slider" ).slider( "option", "disabled", false );
        $( "#secondary_interval_slider" ).slider( "option", "disabled", false );

      }
      prevCh = ch;

    };

     // $( "#slider" ).slider({ 
     //    range: true,
     //    values: [ 17, 67 ]
     //  });
    $scope.channelChange = function(){

      $scope.changeControlValues($scope.channelCountSelected.num);
      $scope.change_preset();
    };

    $scope.save_setting = function(){
      $scope.messagebox = 0;
      // if(UserService.signal == 'ntsc'){
      //   data.stream1.fps = 30;
      //   data.stream2.fps = 30;
      // }
      // else{
      //   data.stream1.fps = 25;
      //   data.stream2.fps = 25;
      // }

      var data = $scope.AllChannelStreamConfigData['ch'+$scope.channelCountSelected.num];
      // console.log(data);

      data.preset = $scope.preset;
      //set primary 
      data.stream1.name = $scope.primaryStreamName ;
      data.stream1.qosCode = $scope.qos_1st ;
      data.stream1.codec = $scope.compression_1st ;
      data.stream1.signing = $scope.endurasign_1st;
      data.stream1.size = $scope.resolution_1st ;
      data.stream1.profile = $scope.profile_1st ;
      if($scope.imageRate_1st*1 == 8.333)
      {
        data.stream1.encodeInterval = 3;
      }
      else{
        data.stream1.encodeInterval = (data.stream1.fps*1/$scope.imageRate_1st*1) ;  
      }
      

      data.stream1.bitrate = $scope.primary_bitrate;
      data.stream1.gop = $scope.primary_interval ;


      //set secondary 
      data.stream2.name = $scope.secondaryStreamName ;
      data.stream2.qosCode = $scope.qos_2nd ;
      data.stream2.codec = $scope.compression_2nd ;
      data.stream2.signing = $scope.endurasign_2nd;
      data.stream2.size = $scope.resolution_2nd ;
      data.stream2.profile = $scope.profile_2nd;
      if($scope.imageRate_2nd*1 == 8.333)
      {
        data.stream2.encodeInterval = 3;
      }
      else{
        data.stream2.encodeInterval = (data.stream2.fps*1/$scope.imageRate_2nd*1) ;
      }
      
      data.stream2.bitrate = $scope.secondary_bitrate;
      data.stream2.gop = $scope.secondary_interval ;


      var timestamp = new Date().getTime();
      
      var url = "cgi-bin/webra.fcgi?stream/video"+"?timestamp="+timestamp;
      
      var params = $scope.AllChannelStreamConfigData;
      var option = {cache:false};
       $http.post(url,params,option).success(function(data,status){
        // alert("Video Configration Saved");
        $scope.messagebox = 1;
        $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
        LoginService.pagemodified = false;
        $scope.popup_progress();
       });

      //todo = POST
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


    $scope.clear_blank_1st = function() {
      $scope.compression_1st = "";
      $scope.resolution_1st = "";
      $scope.imageRate_1st = "";
      $scope.qos_1st = 34;
      $scope.endurasign_1st = false;
      $scope.profile_1st = "Baseline";
      $scope.primary_bitrate = 1800;
      $scope.primary_interval = 30;
      $scope.change_slider($scope.primary_bitrate,'primary_bitrate_slider');
      

    };
    $scope.clear_blank_2nd = function() {
      $scope.compression_2nd = "";
      $scope.resolution_2nd = "";
      $scope.imageRate_2nd = "";
      $scope.qos_2nd = 34;
      $scope.endurasign_2nd = false;
      $scope.profile_2nd = "Baseline";
      $scope.secondary_bitrate = 900;
      $scope.secondary_interval = 30;
      $scope.change_slider($scope.secondary_bitrate,'secondary_bitrate_slider');

    };

    $scope.change_preset = function(){
      // console.log($scope.preset);
      if($scope.preset != 'Custom')
      {
        $( "#primary_bitrate_slider" ).slider( "option", "disabled", true );
        $( "#primary_interval_slider" ).slider( "option", "disabled", true );
        $( "#secondary_bitrate_slider" ).slider( "option", "disabled", true );
        $( "#secondary_interval_slider" ).slider( "option", "disabled", true );


        if($scope.preset == 'High'){
          if($scope.analogInput == 'ntsc'){
            $scope.imageRate_1st = "30";  
            $scope.resolution_1st = "704x480";
            $scope.imageRate_2nd = "15";
            $scope.resolution_2nd = "352x240";
            $scope.primary_interval = 30;
            $scope.secondary_interval = 15;
          }
          else{
            $scope.imageRate_1st = "25";  
            $scope.resolution_1st = "704x576";
            $scope.imageRate_2nd = "12.5";
            $scope.resolution_2nd = "352x288";
            $scope.primary_interval = 25;
            $scope.secondary_interval = 12;
          }
          $scope.compression_1st = "H264";
          $scope.primary_bitrate = 1800;

          $scope.compression_2nd = "H264";
          $scope.secondary_bitrate = 900;
        }
        else if($scope.preset == 'Medium'){
          if($scope.analogInput == 'ntsc'){
            $scope.imageRate_1st = "30";  
            $scope.resolution_1st = "704x240";
            $scope.imageRate_2nd = "15";
            $scope.resolution_2nd = "352x240";
            $scope.primary_interval = 30;
            $scope.secondary_interval = 15;
          }
          else{
            $scope.imageRate_1st = "25";  
            $scope.resolution_1st = "704x288";
            $scope.imageRate_2nd = "12.5";
            $scope.resolution_2nd = "352x288";
            $scope.primary_interval = 25;
            $scope.secondary_interval = 12;
          }
          $scope.compression_1st = "H264";
          $scope.primary_bitrate = 1350;

          $scope.compression_2nd = "H264";
          $scope.secondary_bitrate = 720;
        }else if($scope.preset == 'Low'){
          if($scope.analogInput == 'ntsc'){
            $scope.imageRate_1st = "15";  
            $scope.resolution_1st = "352x240";
            $scope.imageRate_2nd = "15";
            $scope.resolution_2nd = "352x240";
            $scope.primary_interval = 15;
            $scope.secondary_interval = 15;
          }
          else{
            $scope.imageRate_1st = "12.5";  
            $scope.resolution_1st = "352x288";
            $scope.imageRate_2nd = "12.5";
            $scope.resolution_2nd = "352x288";
            $scope.primary_interval = 12;
            $scope.secondary_interval = 12;
          }
          $scope.compression_1st = "H264";
          $scope.primary_bitrate = 650;

          $scope.compression_2nd = "H264";
          $scope.secondary_bitrate = 700;
        }
      }
      else{
        $( "#primary_bitrate_slider" ).slider( "option", "disabled", false ); 
        $( "#primary_interval_slider" ).slider( "option", "disabled", false );
        $( "#secondary_bitrate_slider" ).slider( "option", "disabled", false );
        $( "#secondary_interval_slider" ).slider( "option", "disabled", false );
        
      }
    }
    $scope.change_slider = function(sliderval,sliderName){
      $('#'+sliderName).slider("value",sliderval);

      
      if($scope.primary_interval<1){
        $scope.primary_interval = 1;
      }
      else if($scope.primary_interval> $('#primary_interval_slider').slider("option","max")){
        $scope.primary_interval = $('#primary_interval_slider').slider("option","max");
      }
      else if($scope.secondary_interval<1){
        $scope.secondary_interval = 1;
      }
      else if($scope.secondary_interval>$('#secondary_interval_slider').slider("option","max")){
        $scope.secondary_interval = $('#secondary_interval_slider').slider("option","max");
      }
      else if($scope.primary_bitrate < $('#primary_bitrate_slider').slider("option","min")){
        $scope.primary_bitrate = $('#primary_bitrate_slider').slider("option","min");
      }
      else if($scope.primary_bitrate >$('#primary_bitrate_slider').slider("option","max")){
        $scope.primary_bitrate = $('#primary_bitrate_slider').slider("option","max");
      }
      else if($scope.secondary_bitrate < $('#secondary_bitrate_slider').slider("option","min") ){
        $scope.secondary_bitrate = $('#secondary_bitrate_slider').slider("option","min");
      }
      else if($scope.secondary_bitrate > $('#secondary_bitrate_slider').slider("option","max") ){
        $scope.secondary_bitrate = $('#secondary_bitrate_slider').slider("option","max");
      }
    }

    $scope.selectAll= function(){
      // for(var i=1;i<=$scope.dvrMaxCH;i++){
        $scope.copy_checkbox1 = true;
        console.log(1234);
      // }

    };

    $scope.showAllConfig = function(){

      var data = $scope.AllChannelStreamConfigData['ch'+$scope.channelCountSelected.num];
      // console.log(data);

      data.preset = $scope.preset;
      //set primary 
      data.stream1.name = $scope.primaryStreamName ;
      data.stream1.qosCode = $scope.qos_1st ;
      data.stream1.codec = $scope.compression_1st ;
      if($scope.endurasign_1st == true)
      {
        data.stream1.signing = true;
      }
      else{
        data.stream1.signing = false;
      }
      data.stream1.size = $scope.resolution_1st ;
      data.stream1.profile = $scope.profile_1st ;
      // data.stream1.encodeInterval = (data.stream1.fps*1/$scope.imageRate_1st*1) ;
      if($scope.imageRate_1st*1 == 8.333)
      {
        data.stream1.encodeInterval = 3;
      }
      else{
        data.stream1.encodeInterval = (data.stream1.fps*1/$scope.imageRate_1st*1) ;  
      }
      data.stream1.bitrate = ""+$scope.primary_bitrate;
      data.stream1.gop = ""+$scope.primary_interval ;


      //set secondary 
      data.stream2.name = $scope.secondaryStreamName ;
      data.stream2.qosCode = $scope.qos_2nd ;
      data.stream2.codec = $scope.compression_2nd ;
      if($scope.endurasign_2nd == true)
      {
        data.stream2.signing = true;
      }
      else{
        data.stream2.signing = false;
      }
      data.stream2.size = $scope.resolution_2nd ;
      data.stream2.profile = $scope.profile_2nd;
      // data.stream2.encodeInterval = (data.stream2.fps*1/$scope.imageRate_2nd*1) ;
      if($scope.imageRate_2nd*1 == 8.333)
      {
        data.stream2.encodeInterval = 3;
      }
      else{
        data.stream2.encodeInterval = (data.stream2.fps*1/$scope.imageRate_2nd*1) ;
      }
      data.stream2.bitrate = $scope.secondary_bitrate;
      data.stream2.gop = $scope.secondary_interval ;



      var dialog = new BootstrapDialog({
            title:$scope.Lang["Video Configuration"],

            message: function(dialogRef){
              if(trottle == undefined){
                trottle =getCookie("trottle");
              }
              if(trottle == ''){
                trottle = '1';
              }
              

              var script = '<div style="width:1000px;">';
               script='<table class="stream-table"><tr style="background-color:#444444;color:#ffffff;"><td></td><td>'+ $scope.Lang["Primary Stream"]+'</td><td>'+ $scope.Lang["Secondary Stream"]+'</td><td>'+ $scope.Lang["QuickView Stream"]+'</td></tr>';
              for(var i=1;i<=$scope.dvrMaxCH;i++){
                var data = $scope.AllChannelStreamConfigData['ch'+i];

                var tmp;
                if(data.stream1.fps*1 == 25 && data.stream1.encodeInterval*1 == 3){
                  tmp = "8.333";
                } 
                else{
                  tmp = (data.stream1.fps*1/data.stream1.encodeInterval*1)+"";  
                }
                var tmp2;
                if(data.stream2.fps*1 == 25 && data.stream2.encodeInterval*1 == 3){
                  tmp2 = "8.333";
                } 
                else{
                  tmp2 = (data.stream2.fps*1/data.stream2.encodeInterval*1)+"";  
                }

                
                var primary_text = data.stream1.codec+", "+tmp+"IPS, "+data.stream1.size+", "+data.stream1.bitrate+"kbit/sec";
                var secondary_text = data.stream2.codec+", "+tmp2+"IPS, "+data.stream2.size+", "+data.stream2.bitrate+"kbit/sec";
                var quickView_text = "JPEG, 704x480, "+trottle+"IPS, 500Kbit/sec";
                script+='<tr><td>Camera'+i+'</td><td>'+primary_text+'</td><td>'+secondary_text+'</td><td>'+quickView_text+'</td></tr>';
              }
              script+='</table></div>';
                
                var $message = $(script);
                
                return $message;
            },
            cssClass:'stream-config-dialog',
            closable: false,
            buttons:[{
              label:'Close',
              cssClass:'btn-primary',
              action: function(dialog){
                dialog.close();
              }
            }]
        });
        dialog.realize();
        // dialog.getModalHeader().hide();
        // dialog.getModalFooter().hide();
        // dialog.getModalBody().css('background-color', '#0088cc');
        // dialog.getModalBody().css('color', '#fff');
        dialog.open();
    };   

    $scope.copy_setting = function(){
       var dialog = new BootstrapDialog({
            title:$scope.Lang['Copy Settings To'],
            message: function(dialogRef){
              var $btn_selectAll = $('<button class="btn" style="margin:5px;">'+$scope.Lang['Select All']+'</button>');
                $btn_selectAll.on('click', {dialogRef: dialogRef}, function(event){
                    $(".copy_to input").prop('checked', true);
                });
              var $btn_clearAll = $('<button class="btn" style="margin:5px;">'+$scope.Lang['Deselect All']+'</button>');
                $btn_clearAll.on('click', {dialogRef: dialogRef}, function(event){
                    $(".copy_to input").prop('checked', false);//removeAttr("checked");//.attr('checked', false);
                });
              var script = '<div class="copy_to" style="margin:auto;"></div>';
              var contents='<table><tr>';
              for(var i=1;i<=$scope.dvrMaxCH;i++){
                contents+='<td><input type="checkbox" style="margin:4px;" id="check_ch'+i+'" ng-model="copy_checkbox'+i+'" value="ch'+i+'" />ch'+i+'</td>';
                
                if(i == 8)
                {
                  contents+='</tr><tr>';
                }
              }
              contents+='</tr></table>';
                
                var $message = $(script);
                $message.append($btn_selectAll);
                $message.append($btn_clearAll);
                $message.append($(contents));

               
        
                return $message;
            },
            cssClass:'stream-copy-to-dialog',
            closable: false,
            buttons:[{
              label:$scope.Lang['Save'],
              cssClass:'btn-primary',
              action: function(dialog){
                $scope.save_setting();
                $(".copy_to input:checked").each(function(){

                    $scope.AllChannelStreamConfigData[$(this).val()] = $scope.AllChannelStreamConfigData['ch'+$scope.channelCountSelected.num];
                    });
                console.log($scope.AllChannelStreamConfigData);
                var timestamp = new Date().getTime();
      
                var url = "cgi-bin/webra.fcgi?stream/video"+"?timestamp="+timestamp;
                var params = $scope.AllChannelStreamConfigData;
                var option = {cache:false};
                $http.post(url,params,option).success(function(data,status){
                  // alert("copy settings compleate");
                  dialog.close();
                });
                // console.log($scope.AllChannelStreamConfigData);
                
              }
            },
            {
              label:$scope.Lang['Close'],
              cssClass:'btn-primary',
              action: function(dialog){
                dialog.close();
              }
            }]

        });
        dialog.realize();
        // dialog.getModalHeader().hide();
        // dialog.getModalFooter().hide();
        // dialog.getModalBody().css('background-color', '#0088cc');
        // dialog.getModalBody().css('color', '#fff');
        dialog.open();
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

     $scope.qos_validate = function(){
        if($scope.qos_1st < 0 ){
          $scope.qos_1st = 0;
        }
        else if($scope.qos_1st > 128){
          $scope.qos_1st = 128;
        }
        if($scope.qos_2nd < 0){
          $scope.qos_2nd = 0;
        }
        else if($scope.qos_2nd > 128){
          $scope.qos_2nd = 128;
        }

        $scope.messagebox = 0;
        $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
        if($scope.qos_1st == undefined||$scope.qos_2nd == undefined){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Invalid QoS (DSCP) Codepoint"]+"<br/>";
          $scope.error = $sce.trustAsHtml($scope.error);
          $scope.messagebox = 2;
        }
     }
    var bitrate_max = 4500;
    var bitrate_min = 0;
    var bitrate_default = 1500;
    var iframe_max = 8;
    $scope.setDefaultValueBySettings = function(stream){
      var compression;
      var resolution;
      var imageRate;
      var iframeSliderName;
      var bitrateSliderName;

      
      if(stream == 1){
        compression = $scope.compression_1st;
        resolution = $scope.resolution_1st;
        imageRate = $scope.imageRate_1st;
        iframeSliderName = 'primary_interval_slider';
        bitrateSliderName = 'primary_bitrate_slider';
      }
      else if(stream == 2){
        compression = $scope.compression_2nd;
        resolution = $scope.resolution_2nd;
        imageRate = $scope.imageRate_2nd;
        iframeSliderName = 'secondary_interval_slider';
        bitrateSliderName = 'secondary_bitrate_slider';
      }

      if(compression == "H264")
      {
        if(resolution == "704x480"||resolution == "720x480"){
          if(imageRate == 30){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1900;
            iframe_max = 152;
          }
          else if(imageRate == 15){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1550;
            iframe_max = 76;
          }
          else if(imageRate == 10){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1500;
            iframe_max = 52;
          }
          else if(imageRate == 7.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1100;
            iframe_max = 40;
          }
          else if(imageRate == 6){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 900;
            iframe_max = 32;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 750;
            iframe_max = 28;
          }
          else if(imageRate == 3){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 450;
            iframe_max = 16;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 350;
            iframe_max = 12;
          }
          else if(imageRate == 2){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 300;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 150;
            iframe_max = 8;
          }
        }
        else if(resolution == "704x240"){
          if(imageRate == 30){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1050;
            iframe_max = 152;
          }
          else if(imageRate == 15){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 800;
            iframe_max = 76;
          }
          else if(imageRate == 10){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 750;
            iframe_max = 52;
          }
          else if(imageRate == 7.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 500;
            iframe_max = 40;
          }
          else if(imageRate == 6){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 400;
            iframe_max = 32;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 350;
            iframe_max = 28;
          }
          else if(imageRate == 3){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 200;
            iframe_max = 16;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 150;
            iframe_max = 12;
          }
           else if(imageRate == 2){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 100;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 8;
          }
        }
        else if(resolution == "352x240"){
          if(imageRate == 30){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 550;
            iframe_max = 152;
          }
          else if(imageRate == 15){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 400;
            iframe_max = 76;
          }
          else if(imageRate == 10){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 300;
            iframe_max = 52;
          }
          else if(imageRate == 7.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 250;
            iframe_max = 40;
          }
          else if(imageRate == 6){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 200;
            iframe_max = 32;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 150;
            iframe_max = 28;
          }
          else if(imageRate == 3){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 100;
            iframe_max = 16;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 12;
          }
          else if(imageRate == 2){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 8;
          }
        }
        else if(resolution == "704x576"||resolution == "720x576"){
          if(imageRate == 25){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 2050;
            iframe_max = 128;
          }
          else if(imageRate == 12.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1750;
            iframe_max = 64;
          }
          else if(imageRate == 8.333){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1400;
            iframe_max = 44;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 850;
            iframe_max = 28;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 400;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 150;
            iframe_max = 8;
          }
         
        }
        else if(resolution == "704x288"){
          if(imageRate == 25){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1100;
            iframe_max = 128;
          }
          else if(imageRate == 12.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 950;
            iframe_max = 64;
          }
          else if(imageRate == 8.333){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 750;
            iframe_max = 44;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 400;
            iframe_max = 28;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 200;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 8;
          }
        }
        else if(resolution == "352x288"){
          if(imageRate == 25){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 600;
            iframe_max = 128;
          }
          else if(imageRate == 12.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 450;
            iframe_max = 64;
          }
          else if(imageRate == 8.333){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 300;
            iframe_max = 44;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 200;
            iframe_max = 28;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 100;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 8;
          }
        }
      }
      else if(compression == "MJPEG"){
        if(resolution == "704x480"||resolution == "720x480"){
          if(imageRate == 30){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 3500;
            iframe_max = 152;
          }
          else if(imageRate == 15){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 2700;
            iframe_max = 76;
          }
          else if(imageRate == 10){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1800;
            iframe_max = 52;
          }
          else if(imageRate == 7.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1350;
            iframe_max = 40;
          }
          else if(imageRate == 6){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1050;
            iframe_max = 32;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 900;
            iframe_max = 28;
          }
          else if(imageRate == 3){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 500;
            iframe_max = 16;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 450;
            iframe_max = 12;
          }
          else if(imageRate == 2){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 350;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 150;
            iframe_max = 8;
          }
        }
        else if(resolution == "704x240"){
          if(imageRate == 30){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 2700;
            iframe_max = 152;
          }
          else if(imageRate == 15){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1350;
            iframe_max = 76;
          }
          else if(imageRate == 10){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 900;
            iframe_max = 52;
          }
          else if(imageRate == 7.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 650;
            iframe_max = 40;
          }
          else if(imageRate == 6){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 500;
            iframe_max = 32;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 450;
            iframe_max = 28;
          }
          else if(imageRate == 3){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 250;
            iframe_max = 16;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 200;
            iframe_max = 12;
          }
          else if(imageRate == 2){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 150;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 8;
          }
        }
        else if(resolution == "352x240"){
          if(imageRate == 30){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1350;
            iframe_max = 152;
          }
          else if(imageRate == 15){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 650;
            iframe_max = 76;
          }
          else if(imageRate == 10){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 450;
            iframe_max = 52;
          }
          else if(imageRate == 7.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 300;
            iframe_max = 40;
          }
          else if(imageRate == 6){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 250;
            iframe_max = 32;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 200;
            iframe_max = 28;
          }
          else if(imageRate == 3){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 100;
            iframe_max = 16;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 100;
            iframe_max = 12;
          }
          else if(imageRate == 2){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 8;
          }
        }
        else if(resolution == "704x576"||resolution == "720x576"){
          if(imageRate == 25){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 3500;
            iframe_max = 128;
          }
          else if(imageRate == 12.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 2700;
            iframe_max = 64;
          }
          else if(imageRate == 8.333){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1800;
            iframe_max = 44;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1050;
            iframe_max = 28;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 500;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 200;
            iframe_max = 8;
          }
         
        }
        else if(resolution == "704x288"){
          if(imageRate == 25){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 2700;
            iframe_max = 128;
          }
          else if(imageRate == 12.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1350;
            iframe_max = 64;
          }
          else if(imageRate == 8.333){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 900;
            iframe_max = 44;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 500;
            iframe_max = 28;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 250;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 100;
            iframe_max = 8;
          }
        }
        else if(resolution == "352x288"){
          if(imageRate == 25){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 1350;
            iframe_max = 128;
          }
          else if(imageRate == 12.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 650;
            iframe_max = 64;
          }
          else if(imageRate == 8.333){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 450;
            iframe_max = 44;
          }
          else if(imageRate == 5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 250;
            iframe_max = 28;
          }
          else if(imageRate == 2.5){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 100;
            iframe_max = 12;
          }
          else if(imageRate == 1){
            bitrate_max = 3500;
            bitrate_min = 64;
            bitrate_default = 64;
            iframe_max = 8;
          }
        }
      }
      

      //ifrmae
    
      if(iframeSliderName == "primary_interval_slider"){
        var tmp = $scope.imageRate_1st.split('.');
        if(tmp[0]<=3){
          $scope.primary_interval = 4;
        }
        else{
          $scope.primary_interval = tmp[0]*1;
        }
        $( "#"+iframeSliderName ).slider( "option", "max", iframe_max );
        $('#'+iframeSliderName).slider("value",$scope.primary_interval);
      }
      else if(iframeSliderName == "secondary_interval_slider"){
        var tmp = $scope.imageRate_2nd.split('.');
         if(tmp[0]<=3){
          $scope.secondary_interval = 4;
        }
        else{
          $scope.secondary_interval = tmp[0]*1;
        }
        $( "#"+iframeSliderName ).slider( "option", "max", iframe_max );
        $('#'+iframeSliderName).slider("value",$scope.secondary_interval);
      }
     
      

      //bitrate
      
      if(stream == 1){
        $scope.primary_bitrate = bitrate_default;
      }
      else if(stream == 2){
        $scope.secondary_bitrate = bitrate_default;
      }

      $( "#"+bitrateSliderName).slider( "option", "max", bitrate_max );
      $( "#"+bitrateSliderName).slider( "option", "min", bitrate_min );
      $('#'+bitrateSliderName).slider("value",bitrate_default);
    }
});