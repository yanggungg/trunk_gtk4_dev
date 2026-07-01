

angular.module('webraApp')
  .controller('SabotageCtrl', function ($scope, $http, mjpeg, UserService, BLOCK, Nf_Api, LoginService,$window,$location) {
    $scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;
    $scope.channelCount = new Array();
    $scope.messagebox = 0;
    $scope.data;
    $scope.init = function(){
      var auth = LoginService.checkAuth(4);
      if(auth==1)
      {
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
      
      $scope.maxChannelInit();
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
    };

    $scope.save_setting=function(){
    
      for(var i =0; i<$scope.dvrMaxCH;i++){
        
        if($scope.data[i].delay == undefined||$scope.data[i].delay == null){
          $scope.data[i].delay = JSON.parse($scope.ori_data)[i].delay;
        }
      }

      $scope.messagebox = 0;
    

      var timestamp = new Date().getTime();
      
      var url = "cgi-bin/webra.fcgi?event/sabotage"+"?timestamp="+timestamp;
      
      var params = $scope.data;
      var option = {cache:false,'time':new Date().getTime()};
      $http.post(url,params,option).success(function(data,status){
        $scope.confirmation = $scope.Lang["Your settings have been saved successfully."];
        $scope.messagebox = 1;
        $scope.data =data.data;
        $scope.ori_data = JSON.stringify($scope.data);
        LoginService.pagemodified = false;
      });
    };

    $scope.reset_setting=function(){
      $scope.data = JSON.parse($scope.ori_data);;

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
        },interval);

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

   

      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?event/sabotage"+"?timestamp="+timestamp;
      var option = {cache:false,'time':new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
       if($scope.channelCountSelected == undefined)
         $scope.channelCountSelected = 0;

       $scope.data = data.data;
       $scope.ori_data = JSON.stringify(data.data);
       $scope.updateBlock();
       for(var i=0;i<$scope.dvrMaxCH;i++){
         if($scope.data[i].profile_name == "NOTDEFINE"){
           $scope.data[i].profile_name = $scope.data['ch'+i+'_title'];
         }
       }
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
    $scope.validate = function(){
      if($scope.data[$scope.channelCountSelected].delay<0 ){
        $scope.data[$scope.channelCountSelected].delay = 0;
      }
      else if($scope.data[$scope.channelCountSelected].delay>60){
        $scope.data[$scope.channelCountSelected].delay = 60; 
      }
      // console.log($scope.data[$scope.channelCountSelected].delay);

    };
    $scope.onlyNumber = function()
    {
        if ((event.keyCode<48)||(event.keyCode>57)){
          event.returnValue = false;  
        }
        
    }
});