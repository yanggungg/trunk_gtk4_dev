'use strict';

angular.module('webraApp')
  .controller('AnalogInputCtrl', function ($scope,$http,$sce,UserService,LoginService,$window,$location) {
  	
  	
    $scope.dvrMaxCH = UserService.dvrMaxCH;
    
    $scope.channelCount = new Array();
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";
    $scope.analogData ={};
    $scope.change_signal = false;
    var copy_dataSet ={};
  	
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
  		for (var i = 1 ; i <= $scope.dvrMaxCH ; i += 1) {
        var tmp = "0";
        if(i>=10){
          tmp="";
        }
  			$scope.channelCount.push({
  				'num' : tmp+(i)
  			});
  		}
      $scope.initValues();

  	};
  
  	$scope.initValues =function() {
      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?system/analog"+"?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
        
        $scope.analogData = data.data;
        copy_dataSet = JSON.stringify($scope.analogData);
      });

    };
  	

  	$scope.save_setting = function(){
      $scope.messagebox = 0;
      for(var i=1;i<=$scope.dvrMaxCH;i++){
        if($scope.analogData['termination'+i] == "1"){
          $scope.analogData['termination'+i] = true;
        }
        else if($scope.analogData['termination'+i] == "0"){
          $scope.analogData['termination'+i] = false ; 
        }
      }
  		
  		console.log($scope.analogData);
  		// console.log($scope.channelInfo);
      var timestamp = new Date().getTime();
      
  		var url = "cgi-bin/webra.fcgi?system/analog"+"?timestamp="+timestamp;
      var params = $scope.analogData;
      var option = {cache:false};
      $http.post(url,params,option).success(function(data,status){
        if($scope.change_signal){
          $scope.reboot_popup();
          var timestamp = new Date().getTime();
      
          var url = "cgi-bin/webra.fcgi?system/management/reboot"+"?timestamp="+timestamp;
            var param={'reboot':true}
            $http.put(url,param).success(function(data,status){
          });
        }
        $scope.messagebox = 1;
        $scope.confirmation = $sce.getTrustedHtml($scope.Lang["Your settings have been saved successfully."]);
        
        LoginService.pagemodified = false;

      });
  	};
    $scope.change_warning = function(){
      $scope.messagebox = 3;
      $scope.change_signal = true;
      $scope.warning = $sce.getTrustedHtml($scope.Lang["if you will change analog video input standard option , system is rebooted."]);
    };



    $scope.reboot_popup = function(){
    
      var progressbar_reboot;
      $scope.progressMessage = $scope.Lang["Your changes are being applied. This process may take up to 2 munutes."];
      var progressDialog_reboot = new BootstrapDialog({
           title:"Please Wait",
           message: function(dialogRef){
               var $message =$('<div>'+$scope.progressMessage+'</div>');
               var $progressdiv=$('<div class="progress progress-striped active"></div>');
               progressbar_reboot = $('<div class="bar" style="width:0%"></div>');
               $progressdiv.append(progressbar_reboot);
               $message.append($progressdiv);
               return $message;
           },
           closable: false
       });
      progressDialog_reboot.realize();
      progressDialog_reboot.open();
      var progress = 0;
      var upgradeInterval = setInterval(function(){
        progressbar_reboot.css('width',progress+'%');  
       
        if(progress == 100){
          clearInterval(upgradeInterval);
          progressDialog_reboot.close();
         
        }
        progress+=1;
      },1200);
    };
    $scope.reset = function(){
      $scope.analogData = JSON.parse(copy_dataSet);
      LoginService.pagemodified = false;
      $scope.change_signal = false;
      $scope.messagebox = 0;
    };

    
});