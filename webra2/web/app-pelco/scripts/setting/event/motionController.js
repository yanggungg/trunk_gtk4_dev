

angular.module('webraApp')
  .controller('MotionCtrl', function ($scope, $http, mjpeg, BLOCK, UserService, Nf_Api, LoginService,$window,$location) {
  	$scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;

    $scope.messagebox = 0;
    $scope.LiveJpeg = "../images/vloss.jpg";

  	$scope.init = function(){
      var auth = LoginService.checkAuth(4);
      if(auth==1)
      {
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }


      $( "#sensitivity_slider" ).slider({ 
        min:1,
        max:100,
        range: "min",
        animate:"fast",
        step:1,
        value:1,
        slide:function( event, ui ) {
          
          $scope.data[$scope.channelCountSelected].sens = ui.value;
          $scope.$apply();
        }
      });

      $scope.maxChannelInit();


  	};
    $scope.update_slider = function(){
      if($scope.data[$scope.channelCountSelected].sens<0){
        $scope.data[$scope.channelCountSelected].sens = 1;
      }
      else if($scope.data[$scope.channelCountSelected].sens>100){
        $scope.data[$scope.channelCountSelected].sens = 100;
      }
      $('#sensitivity_slider').slider("value",$scope.data[$scope.channelCountSelected].sens);
    };

    $scope.maxChannelInit = function() {

      setTimeout( function() {
        $("#channel").empty();
        for(var i=0;i<$scope.dvrMaxCH;i++){
          $('#channel').append('<option value="' + i + '" >' + parseInt(i+1) + '</option>');
        }
        $('#channel').val(0);
      },500);
    };
    

  	$scope.channelChange = function(){
      // $scope.initGetJpeg();
      $scope.updateBlock();
      $scope.update_slider();
  	};

  	$scope.save_setting=function(){
       for(var i =0; i<$scope.dvrMaxCH;i++){
        
        if($scope.data[i].sens == undefined||$scope.data[i].sens == null){
          $scope.data[i].sens = JSON.parse($scope.ori_data)[i].sens;
        }
        else if($scope.data[i].sens == 0){
          $scope.data[i].sens = 1;
        }
      }
      $scope.update_slider();
      $scope.messagebox = 0;
      Nf_Api.dbSet("event/motion",$scope.data).success(function(data){
        
        $scope.confirmation = $scope.Lang["Your settings have been saved successfully."];
        $scope.messagebox = 1;
        $scope.ori_data = JSON.stringify($scope.data);
        LoginService.pagemodified = false;

      });

  	};

    $scope.reset_setting=function(){
      $scope.data = JSON.parse($scope.ori_data);

      $scope.motionWidget.updateMblock($scope.data[$scope.channelCountSelected]);
      
      LoginService.pagemodified = false;
    };

    var JpegInterval;
    $scope.initGetJpeg = function() {
      var interval = 500;
      clearInterval(JpegInterval);

      JpegInterval = setInterval(function(){
          $scope.$apply(function() {
            var timestamp = new Date().getTime();
            $scope.LiveJpeg = '/cgi-bin/jpeg.fcgi?api=raw&q=8&chno='+($scope.channelCountSelected)+"&timestamp="+timestamp;

          });

        },500);

    };

    String.prototype.setCharAt = function(idx, chr) {
      if( chr.length > 1 ) {
        return this.toString();
      }

      if(idx > this.length - 1){
        return this.toString();
      } else {
        return this.substr(0, idx) + chr + this.substr(idx + 1);
      }
    };

    $scope.initBlock = function() {
      Nf_Api.dbGet("event/motion").success(function(data){
        if($scope.channelCountSelected == undefined)
          $scope.channelCountSelected = 0;

        $scope.data = data.data;
        $scope.ori_data = JSON.stringify(data.data);
        
        $scope.updateBlock();
        $scope.update_slider();
      
      });
    };

    

    $scope.updateBlock = function() {
      var cols = 16;
      var rows = 12;
      
      $scope.motionWidget = new BLOCK.MotionCellWidget(
        '#mblock',
        {
          cols:cols,
          rows:rows,
          selectLimit:0,
          img:$("#mimgid"),
          callback: $scope.callbackArea
        }
      );

      $scope.motionWidget.updateMblock($scope.data[$scope.channelCountSelected]);
    };

    $scope.callbackArea = function(data) {
      $scope.data[$scope.channelCountSelected].area = data.area;

    };

    $scope.selectAll = function() {
      var selAll = {"area" : "111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111"};
      $scope.motionWidget.updateMblock(selAll);
      $scope.callbackArea(selAll);
    };

    $scope.deselectAll = function() {
      var selAll = {"area" : "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"};
      $scope.motionWidget.updateMblock(selAll);
      $scope.callbackArea(selAll);
    };
    $scope.onlyNumber = function()
    {
        if ((event.keyCode<48)||(event.keyCode>57)){
          event.returnValue = false;  
        }
        
    }
});