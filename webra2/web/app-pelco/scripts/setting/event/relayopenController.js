

angular.module('webraApp')
  .controller('RelayopenCtrl', function ($scope, Nf_Api, LoginService, UserService,$window,$location) {
  	$scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;
  	// $scope.channelCount = new Array();
    $scope.channelCountSelected = 0;

  	// $scope.channelInfo = new Array();

  	$scope.init = function(){
      var auth = LoginService.checkAuth(4);
      if(auth==1)
      {
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
      $( "#ontime_slider" ).slider({ 
        min:0.1,
        max:25,
        range: "min",
        animate:"fast",
        step:0.1,
        value:0.1,
        slide:function( event, ui ) {
          $scope.$apply();
          $scope.callbackData("ontime", ui.value);
        },
        stop:function(event,ui){
          $scope.callbackData("ontime", ui.value);
        }
      });

      $( "#offtime_slider" ).slider({ 
        min:0.1,
        max:25,
        range: "min",
        animate:"fast",
        step:0.1,
        value:0.1,
        slide:function( event, ui ) {
          $scope.$apply();
          $scope.callbackData("offtime", ui.value);
        },
        stop:function(event,ui){
          $scope.callbackData("offtime", ui.value);
        }
      });

      $scope.maxChannelInit();

      $scope.dbGet();
      alleventInit();
  	};

    $scope.maxChannelInit = function() {
      var relayCH = 4;
      if($scope.dvrMaxCH == 8){
        relayCH = 2;
      }
      else if($scope.dvrMaxCH <= 4){
        relayCH = 1;
      }
      setTimeout( function() {
        $("#channel").empty();
        for(var i=0;i<relayCH;i++){
          $('#channel').append('<option value="' + i + '" >' + parseInt(i+1) + '</option>');
        }
        $('#channel').val(0);
      },10);
    };

    var alleventInit = function() {
      $scope.allevent = {
        "ch0" : false,
        "ch1" : false,
        "ch2" : false,
        "ch3" : false,
        "ch4" : false,
        "ch5" : false,
        "ch6" : false,
        "ch7" : false,
        "ch8" : false,
        "ch9" : false,
        "ch10" : false,
        "ch11" : false,
        "ch12" : false,
        "ch13" : false,
        "ch14" : false,
        "ch15" : false
      }
    };

    $scope.dbGet = function() {
      Nf_Api.dbGet("event/relay").success(function(data) {
        $scope.ori_data = JSON.stringify(data.data);
        for(var datakey in data.data){
          for(var datakey1 in data.data[datakey]){
            if(data.data[datakey][datakey1] == true || data.data[datakey][datakey1] == false )
            {
              if(data.data[datakey][datakey1] == true)
                data.data[datakey][datakey1] = 1;
              if(data.data[datakey][datakey1] == false)
                data.data[datakey][datakey1] = 0;                
            }
          }
        }

        $scope.data = data.data;
        
        // console.log($scope.data);
        $scope.updateData();
      });
    };
    $scope.save_setting = function(){
      
      var pulsecntvalid =/[^0-9]/;
      console.log($scope.data);
      for(var i =0; i<$scope.dvrMaxCH;i++){
        
        if(pulsecntvalid.test($scope.data[i].ontime)){
          console.log($scope.data[i].ontime);
          $scope.data[i].ontime = JSON.parse($scope.ori_data)[i].ontime;
        }
        if(pulsecntvalid.test($scope.data[i].offtime)){
          console.log($scope.data[i].offtime);
          $scope.data[i].offtime = JSON.parse($scope.ori_data)[i].offtime;
        }
        
        if(pulsecntvalid.test($scope.data[i].duration)){
          // console.log("validate.");
          $scope.data[i].duration = JSON.parse($scope.ori_data)[i].duration;
        }


      }
      $scope.messagebox = 0;
      Nf_Api.dbSet("event/relay",$scope.data).success(function(data) {
        $scope.confirmation = $scope.Lang["Your settings have been saved successfully."];
        $scope.messagebox = 1;
        $scope.data = data;
        $scope.ori_data = JSON.stringify($scope.data);
        LoginService.pagemodified = false;
        

        for(var datakey in data.data){
          for(var datakey1 in data.data[datakey]){
            if(data.data[datakey][datakey1] == true || data.data[datakey][datakey1] == false )
            {
              if(data.data[datakey][datakey1] == true)
                data.data[datakey][datakey1] = 1;
              if(data.data[datakey][datakey1] == false)
                data.data[datakey][datakey1] = 0;                
            }
          }
        }

        $scope.data = data.data;
        $scope.ori_data = JSON.stringify(data.data);
        // console.log($scope.data);
        $scope.updateData();

      });
    }
    

    $scope.dbReset = function() {
      $scope.data = JSON.parse($scope.ori_data);
      $scope.updateData();
      LoginService.pagemodified = false;
      for(var i=0;i<$scope.dvrMaxCH;i++){
        $scope.allevent['ch'+i] = false;
      }
    };


    $scope.updateData = function() {

      $scope.pulseCnt = $scope.data[$scope.channelCountSelected].duration;
      $scope.selectChannel_enable = $scope.data[$scope.channelCountSelected].enable;
      $scope.offtime  = parseFloat($scope.data[$scope.channelCountSelected].offtime / 10);
      $scope.ontime   = parseFloat($scope.data[$scope.channelCountSelected].ontime / 10);
      $scope.sliderController();
      $scope.triggerChange();
    };

    $scope.sliderController = function() {
      $('#offtime_slider').slider("value",$scope.offtime);
      $('#ontime_slider').slider("value",$scope.ontime);
    }

    $scope.callbackData = function(area, val) {
      
     

      // if($scope.data[$scope.channelCountSelected].ontime == null|| $scope.data[$scope.channelCountSelected].ontime == undefined|| $scope.data[$scope.channelCountSelected].ontime == NaN){
        
      // }
      if($scope.ontime < 0){
        $scope.ontime = 0;
      }
      else if($scope.ontime >25){
        $scope.ontime = 25;
      }
      if($scope.offtime < 0){
        $scope.offtime = 0;
      }
      else if($scope.offtime > 25){
        $scope.offtime = 25;
      }
      console.log($scope.pulseCnt);
      if($scope.pulseCnt <0){
        $scope.pulseCnt = 0;
      }
      else if($scope.pulseCnt >9999){
        $scope.pulseCnt = 9999;
      }
      setTimeout(function(){
        $scope.$apply(function(){
          if(area == "ontime"){
            $scope.ontime = val;
            $scope.data[$scope.channelCountSelected].ontime = parseInt($scope.ontime * 10);
            console.log(val);
          } else if(area == "offtime") {
            $scope.offtime = val;
            $scope.data[$scope.channelCountSelected].offtime = parseInt($scope.offtime * 10);
            console.log(val);
          } else {
            $scope.data[$scope.channelCountSelected].ontime = parseInt($scope.ontime * 10);
            $scope.data[$scope.channelCountSelected].offtime = parseInt($scope.offtime * 10);
            $scope.data[$scope.channelCountSelected].enable = $scope.selectChannel_enable;
            $scope.data[$scope.channelCountSelected].duration = $scope.pulseCnt;
            $scope.sliderController();
          }
        });
      },1);
      
      // console.log($scope.data);
    };

  	$scope.channelChange = function(){
      $scope.updateData();
      alleventInit();
  	};

    $scope.triggerAllEvent = function(idx) {
      $scope.allevent['ch'+idx] = !$scope.allevent['ch'+idx];

      if($scope.allevent['ch'+idx])
        $scope.data[$scope.channelCountSelected]['trigger' + idx] = 7;
      else 
        $scope.data[$scope.channelCountSelected]['trigger' + idx] = 0;
      
      $scope.updateData();
    };

    $scope.triggerEvent = function(idx,type, val) {
      var value = $scope.data[$scope.channelCountSelected]['trigger' + idx];
      var result = 0;

      for(var i=0;i<3;i++){
        if(parseInt(value) & (1 << i)){

          if(type == 'alarm' && i == 0){
            result += $scope.bitmask(idx, type, val);
          } else if(type == 'motion' && i == 1) {
            result += $scope.bitmask(idx, type, val);
          } else if(type == 'sabotage' && i == 2) {
            result += $scope.bitmask(idx, type, val);
          } else {
            if(i == 0)
              result += 1;
            if(i == 1)
              result += 2;
            if(i == 2)
              result += 4;
          }
        } else {
          if(type == 'alarm' && i == 0){
            result += $scope.bitmask(idx, type, val);
          } else if(type == 'motion' && i == 1) {
            result += $scope.bitmask(idx, type, val);
          } else if(type == 'sabotage' && i == 2) {
            result += $scope.bitmask(idx, type, val);
          } else {
            if(i == 0)
              result += 0;
            if(i == 1)
              result += 0;
            if(i == 2)
              result += 0;
          }
        }
        // if(value == 1){
        //   console.log("test");
        //   console.log($scope.channelInfo);
        //   console.log(value);
        //   $scope.channelInfo[idx].all = false;
        // }
      }      
      

      $scope.data[$scope.channelCountSelected]['trigger' + idx] = result;
      console.log($scope.data[$scope.channelCountSelected]['trigger' + idx]);
      console.log($scope.data);
    };

    $scope.bitmask = function(idx, type, val) {
      var tmp = 0;

      if(val){
        switch(type){
          case 'alarm' :
            tmp = 1;
            break;
          case 'motion' :
            tmp = 2;
            break;
          case 'sabotage' :
            tmp = 4;
            break;
          default :
            break;
        }
       

      }
      else{
        $scope.allevent['ch'+idx] = false;
      }
      return tmp;
    };

    $scope.triggerChange = function() {
      $scope.channelInfo = [];
      // console.log($scope.data);
      for(var j = 0; j< $scope.dvrMaxCH ; j++){
        var value = parseInt($scope.data[$scope.channelCountSelected]['trigger' + j]);

        var tmp = {};
        for(var i=0;i<3;i++){
          if(parseInt(value) & (1 << i)){
            tmp[i] = true;
          } else {
            tmp[i] = false;
          }
        }
        var struct = {
          "channelName" : $scope.data[j].title,
          "alarm" : tmp[0],
          "motion" : tmp[1],
          "sabotage" : tmp[2]
        };

        $scope.channelInfo.push(struct);        
      }

    };
    $scope.onlyNumber = function()
    {
        if ((event.keyCode<48)||(event.keyCode>57)){
          event.returnValue = false;  
        }
        
    }

});