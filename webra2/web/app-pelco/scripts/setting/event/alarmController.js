

angular.module('webraApp')
  .controller('AlarmCtrl', function ($scope, $http, Nf_Api, LoginService, UserService,$window,$location,Validate) {
  	//$scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;
  	$scope.channelCount = new Array();
    $scope.channelCountSelected = 0;
    $scope.messagebox = 0;

  	$scope.init = function(){
      var auth = LoginService.checkAuth(4);
      if(auth==1)
      {
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
	    $( "#dwell_slider" ).slider({ 
        min:0.1,
        max:100,
        range: "min",
        animate:"fast",
        step:0.1,
        value:0.1,
        slide:function( event, ui ) {
          $scope.$apply();
          $scope.callbackData(ui.value);
        },
        stop:function(event,ui){
          $scope.callbackData(ui.value);
        }
      });

      $scope.maxChannelInit();
      $scope.dbGet();
  	};

    $scope.maxChannelInit = function() {
      setTimeout( function() {
        $("#channel").empty();
        for(var i=0;i<$scope.dvrMaxCH;i++){
          $('#channel').append('<option value="' + i + '" >' + parseInt(i+1) + '</option>');
        }
        $('#channel').val(0);
      },10);
    };

    $scope.dbGet = function() {
      Nf_Api.dbGet("event/alarminput").success(function(data) {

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
        console.log(data.data);
        $scope.data = data.data;
        $scope.ori_data = JSON.stringify(data.data);
        $scope.updateData();
      });
    };

    $scope.dbSet = function() {
      if($scope.data[$scope.channelCountSelected].duration == 0){
        $scope.data[$scope.channelCountSelected].duration = 1;
      }
      $scope.messagebox = 0;
      Nf_Api.dbSet("event/alarminput",$scope.data).success(function(data) {

        $scope.confirmation = $scope.Lang["Your settings have been saved successfully."];
        $scope.messagebox = 1;
        LoginService.pagemodified = false;
        $scope.ori_data = JSON.stringify($scope.data);
      });
    };

    $scope.dbReset = function() {
      $scope.data = JSON.parse($scope.ori_data);
      $scope.updateData();
      LoginService.pagemodified = false;
    };


    $scope.updateData = function() {
      $scope.selectChannel_enable = $scope.data[$scope.channelCountSelected].enable;
      $scope.polarity = $scope.data[$scope.channelCountSelected].op_type;
      $scope.supervised = $scope.data[$scope.channelCountSelected].supervised;
      if($scope.data[$scope.channelCountSelected].duration != 0)
        $scope.dwell = parseFloat($scope.data[$scope.channelCountSelected].duration/10);
      else 
        $scope.dwell = parseFloat($scope.data[$scope.channelCountSelected].duration);
      
      console.log($scope.dwell);
      $scope.sliderController();
    };

    $scope.callbackData = function(value) {
      if(value){
        setTimeout(function() {
          $scope.$apply(function(){
            $scope.data[$scope.channelCountSelected].duration = parseInt(value* 10);
            $scope.dwell = parseFloat($scope.data[$scope.channelCountSelected].duration/10);
          });

        },1);
      } else {
        $scope.data[$scope.channelCountSelected].enable = $scope.selectChannel_enable;
        $scope.data[$scope.channelCountSelected].op_type = $scope.polarity;
        $scope.data[$scope.channelCountSelected].supervised = $scope.supervised;
      }
      
    };

    $scope.sliderController = function() {
      $('#dwell_slider').slider("value",$scope.dwell);
    }

  	$scope.channelChange = function(){
  		$scope.updateData();
  	};

    $scope.dwellTime = function(){
      if($scope.dwell > 100){
        $scope.dwell = 100;
      }
      else if($scope.dwell<0){
        $scope.dwell = 0.1;
      }
      // console.log(Validate.isNumComma($scope.dwell));

      if($scope.dwell == undefined||$scope.dwell ==NaN||$scope.dwell == null){
        $scope.dwell = JSON.parse($scope.ori_data)[$scope.channelCountSelected].duration/10;
      }
      $scope.callbackData($scope.dwell);
      $scope.sliderController();
    };


});