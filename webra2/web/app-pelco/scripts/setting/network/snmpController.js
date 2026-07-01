'use strict';

angular.module('webraApp')
  .controller('SNMPCtrl', function ($scope,$http,$sce,LoginService,$window,$location) {
    
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";
    $scope.snmpData;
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
      $scope.initValues();      
    };
    $scope.initValues = function(){
      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?network/snmp"+"?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
        $scope.snmpData = data.data;
        // console.log($scope.snmpData);
        copyDataSet = JSON.stringify($scope.snmpData);
      });
    };

    $scope.reset = function(){
      $scope.snmpData = JSON.parse(copyDataSet);
      LoginService.pagemodified = false;
    };
    $scope.validate_v2 = function(){
      
    };
    var validateflag = 0;
    $scope.validate = function(){
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
      if($scope.snmpData.v3userid!=""&&$scope.snmpData.snmp==2&&($scope.snmpData.v3userid.length<2 || $scope.snmpData.v3userid.length>32)){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["SNMP User' must be between 2 and 32 alpha-numeric characters."]+"<br/>";
        $scope.messagebox = 2;
      }
      if($scope.snmpData.v3user_auth != 'NONE'&&$scope.snmpData.snmp==2&&$scope.snmpData.v3user_auth_key!=""){
        if($scope.snmpData.v3user_auth_key.length<8||$scope.snmpData.v3user_auth_key.length<64){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Local 'Authentication' key must be between 8 and 64 characters."]+"<br/>";
          $scope.messagebox = 2;
        }
      }
      if($scope.snmpData.v3user_priv != 'NONE'&&$scope.snmpData.snmp==2&&$scope.snmpData.v3user_priv_key!=""){
        if($scope.snmpData.v3user_priv_key.length<8||$scope.snmpData.v3user_priv_key.length<64){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Local 'Privacy' key must be between 8 and 64 characters."]+"<br/>";
          $scope.messagebox = 2;
        }
      }
      $scope.error = $sce.trustAsHtml($scope.error);
    };
    $scope.save_setting = function(){
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
      if($scope.snmpData.snmp==2&&($scope.snmpData.v3userid.length<2 || $scope.snmpData.v3userid.length>32)){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["SNMP User' must be between 2 and 32 alpha-numeric characters."]+"<br/>";
        $scope.messagebox = 2;
      }
      if($scope.snmpData.snmp==2&&$scope.snmpData.v3user_auth != 'NONE'){
        if($scope.snmpData.v3user_auth_key.length<8||$scope.snmpData.v3user_auth_key.length>64){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Local 'Authentication' key must be between 8 and 64 characters."]+"<br/>";
          $scope.messagebox = 2;
        }
      }
      else{
        $scope.snmpData.v3user_auth_key = JSON.parse(copyDataSet).v3user_auth_key;
      }
      if($scope.snmpData.snmp==2&&$scope.snmpData.v3user_priv != 'NONE'){
        if($scope.snmpData.v3user_priv_key.length<8||$scope.snmpData.v3user_priv_key.length>64){
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Local 'Privacy' key must be between 8 and 64 characters."]+"<br/>";
          $scope.messagebox = 2;
        }
      }
      else{
        $scope.snmpData.v3user_priv = JSON.parse(copyDataSet).v3user_priv;
      }
      $scope.error = $sce.trustAsHtml($scope.error);


      if($scope.messagebox == 2){
        return ;
      }
      
      // console.log($scope.snmpData);
      $scope.snmpData.snmp = $scope.snmpData.snmp*1;
      var timestamp = new Date().getTime();
      
      var url = "cgi-bin/webra.fcgi?network/snmp"+"?timestamp="+timestamp;
      var params = $scope.snmpData;
      var option = {cache:false};
      $http.post(url,params,option).success(function(data,status){
        $scope.messagebox = 1;
        $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
        LoginService.pagemodified = false;
      });
    };

    $scope.text_disable = function(enable){
     
      if(enable){
        return 'control-label';
      }
      else{
        // console.log(123);
        return 'disable-label';
      }
    }
    
});