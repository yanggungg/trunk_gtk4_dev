

angular.module('webraApp')
  .controller('VideolossCtrl', function ($scope,$http,$sce,UserService,LoginService,$window,$location) {
  	
    $scope.dvrMaxCH = UserService.dvrMaxCH;
  	$scope.channelCount = new Array();
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";
    $scope.videolossData;
    var copyDataSet;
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
      $scope.channelCountSelected = $scope.channelCount[0];
      $scope.initValues();
   	};
    $scope.initValues = function(){
      var timestamp = new Date().getTime();
      
    var urlpath="cgi-bin/webra.fcgi?camera/vloss"+"?timestamp="+timestamp;
      var option = {cache:false,time:new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        $scope.videolossData = data.data;
        copyDataSet = JSON.stringify($scope.videolossData);
      });
    };
    $scope.reset = function(){
        $scope.videolossData = JSON.parse(copyDataSet);
        LoginService.pagemodified = false;
    };
  	$scope.validate = function(){
      if($scope.videolossData['ch'+$scope.channelCountSelected.num].interval<0){
        $scope.videolossData['ch'+$scope.channelCountSelected.num].interval = 0;
      }
      else if($scope.videolossData['ch'+$scope.channelCountSelected.num].interval>255){
        $scope.videolossData['ch'+$scope.channelCountSelected.num].interval = 255;
      }
  	};

  	$scope.save_setting = function(){
      $scope.messagebox = 0;
      // for(var i=1;i<=$scope.dvrMaxCH;i++){
      //   if($scope.videolossData['ch'+i].buzzer == "1"){
      //     $scope.videolossData['ch'+i].buzzer = true;
      //   }
      //   else if($scope.videolossData['ch'+i].buzzer == "0"){
      //     $scope.videolossData['ch'+i].buzzer = false;
      //   }
      // }
      for(var i =0; i<$scope.dvrMaxCH;i++){
        
        if($scope.videolossData['ch'+(i+1)].interval == undefined||$scope.videolossData['ch'+(i+1)].interval == null){
          $scope.videolossData['ch'+(i+1)].interval = JSON.parse(copyDataSet)['ch'+(i+1)].interval;
        }
      }
      var timestamp = new Date().getTime();
      
      var url="cgi-bin/webra.fcgi?camera/vloss"+"?timestamp="+timestamp;
      var params = $scope.videolossData;
      var option = {cache:false,time:new Date().getTime()};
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