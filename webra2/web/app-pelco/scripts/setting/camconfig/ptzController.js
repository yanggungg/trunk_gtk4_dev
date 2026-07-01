'use strict';

angular.module('webraApp')
  .controller('PTZCtrl', function ($scope,$http,$sce,UserService,LoginService,$window,$location) {
  	$scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;
  	$scope.channelCount = new Array();
    $scope.ptzSettingData;
    $scope.protocollist = new Array();
    var copy_dataSet;

    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";
  	$scope.init = function(){
      var auth = LoginService.checkAuth(9);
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
      $scope.channelCountSelected = $scope.channelCount[0];
  		// console.log($scope.channelCount);
      $scope.initValues();

  	};
    $scope.validate =function(){
      if($scope.ptzSettingData[$scope.channelCountSelected.num-1].address < 0){
        $scope.ptzSettingData[$scope.channelCountSelected.num-1].address = 0;
      }
      else if($scope.ptzSettingData[$scope.channelCountSelected.num-1].address > 254){
       $scope.ptzSettingData[$scope.channelCountSelected.num-1].address = 254; 
      }
    };
    $scope.initValues =function() {
      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?camera/ptz"+"?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
        console.log(data.data);
        $scope.ptzSettingData = data.data;
        

        for(var i=1;i<=$scope.ptzSettingData.ptzprotocollist.pcnt;i++){
          $scope.protocollist.push({'ptzlist':$scope.ptzSettingData.ptzprotocollist['protocolname'+i]});  
        }
         $scope.channelChange();

        copy_dataSet = JSON.stringify($scope.ptzSettingData);

      });

    };
    $scope.reset = function(){
      $scope.ptzSettingData = JSON.parse(copy_dataSet);
      $scope.channelChange();
      LoginService.pagemodified = false;
    };

  	$scope.channelChange = function(){

  		$scope.protocol= $scope.protocollist[$scope.ptzSettingData[$scope.channelCountSelected.num-1].protocol];       
      $scope.baudRate = $scope.ptzSettingData[$scope.channelCountSelected.num-1].baud;
  	};

    $scope.set_baud = function(){
      $scope.ptzSettingData[$scope.channelCountSelected.num-1].baud = $scope.baudRate*1;
    };
    $scope.set_protocol = function(){
      // $scope.protocol= $scope.protocollist[*1];       
      // console.log($scope.protocol);
      for(var i =0;i<$scope.protocollist.length;i++){

        if($scope.protocol.ptzlist == $scope.protocollist[i].ptzlist){
          console.log($scope.protocol.ptzlist);
          $scope.ptzSettingData[$scope.channelCountSelected.num-1].protocol = i;    
        }
      }
    };

  	$scope.save_setting = function(){
      
      for(var i =0; i<$scope.dvrMaxCH;i++){
        
        if($scope.ptzSettingData[i].address == undefined||$scope.ptzSettingData[i].address == null){
          $scope.ptzSettingData[i].address = JSON.parse(copy_dataSet)[i].address;
        }

      }



      $scope.messagebox = 0;
      console.log($scope.ptzSettingData);
      var timestamp = new Date().getTime();
      
  		var url = "cgi-bin/webra.fcgi?camera/ptz"+"?timestamp="+timestamp;
      var params = $scope.ptzSettingData;
      var option = {cache:false};
      $http.post(url,params,option).success(function(data,status){
        $scope.messagebox = 1;
        $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
        LoginService.pagemodified = false;
      });
  	};
    $scope.onlyNumber = function()
    {
        if ((event.keyCode<48)||(event.keyCode>57)){
          event.returnValue = false;  
        }
        
    }
});