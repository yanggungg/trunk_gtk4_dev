'use strict';

angular.module('webraApp')
  .controller('NetworkCtrl', function ($scope,$http,$sce,LoginService,$window,$location,Validate,UserService) {
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";

    $scope.IPAddressData;
    var copy_dataset;
  	$scope.init = function(){
      var auth = LoginService.checkAuth(12);
      if(auth==1)
      {
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }

      var timestamp = new Date().getTime();

      var urlpath="cgi-bin/webra.fcgi?network/ipaddress"+"?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
        // console.log(data.data);
        data.data.httpport=data.data.httpport2*1;
        data.data.httpsport=data.data.httpsport*1;
        data.data.rtspport=data.data.rtspport*1;
        data.data.ipaddr = num2dot(data.data.ipaddr);
        data.data.gateway = num2dot(data.data.gateway);
        data.data.subnet = num2dot(data.data.subnet);
        data.data.dns1 = num2dot(data.data.dns1);
        data.data.dns2 = num2dot(data.data.dns2);
        // console.log(data.data);
        $scope.IPAddressData = data.data;
        // $scope.validate();
        copy_dataset = JSON.stringify($scope.IPAddressData);
      });
  	};

    function num2dot(num) {
      var d = num%256;
      for (var i = 3; i > 0; i--) {
      num = Math.floor(num/256);
      d = num%256 + '.' + d;}
      return d;
    }
  	function dot2num(dot) {
      var d = dot.split('.');
      return ((((((+d[0])*256)+(+d[1]))*256)+(+d[2]))*256)+(+d[3]);
    }
    $scope.reset = function(){
      $scope.IPAddressData = JSON.parse(copy_dataset);
      LoginService.pagemodified = false;
    };


    var progressbar;
    $scope.progressMessage = $scope.Lang["Your changes are being applied. This process may take up to 15 seconds."];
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

    $scope.change_dhcp = function(){
      if($scope.IPAddressData.dhcpon == "1"){
        $scope.IPAddressData.dhcpon = true;
        $scope.progressMessage = $scope.Lang['Enabling DHCP may result in different IP address assignment.']+$scope.Lang['Use Pelco VMS tools to identify the IP address.']+"<br/>";
        $scope.progressMessage +="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["MAC Address"]+"("+$scope.IPAddressData.mac+")"+"<br/>";
        $scope.progressMessage +="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Name"]+"("+UserService.modelName+")"+"<br/>";
      }
      else if($scope.IPAddressData.dhcpon == "0"){
        $scope.IPAddressData.dhcpon = false;
        $scope.progressMessage = $scope.Lang["Your changes are being applied. This process may take up to 15 seconds."];
      }
    }

  	$scope.save_setting = function(){

      $scope.messagebox = 0;
      $scope.validate();

      if($scope.messagebox == 2){
        return ;
      }


      if($scope.IPAddressData.dhcpon == "1"){
        $scope.IPAddressData.dhcpon = true;
        // $scope.progressMessage = $scope.Lang['Enabling DHCP may result in different IP address assignment.']+$scope.Lang['Use Pelco VMS tools to identify the IP address.']+"<br/>";
        // $scope.progressMessage +="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["MAC Address"]+"("+$scope.IPAddressData.mac+")"+"<br/>";
        // $scope.progressMessage +="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Name"]+"("+UserService.modelName+")"+"<br/>";
      }
      else if($scope.IPAddressData.dhcpon == "0"){
        $scope.IPAddressData.dhcpon = false;
      }
      progressDialog.realize();
      progressDialog.open();
      var progress = 0;
      var upgradeInterval = setInterval(function(){
        progressbar.css('width',progress+'%');

        if(progress == 103){
          clearInterval(upgradeInterval);
          progressDialog.close();

        }
        progress+=1;
      },150);

      // if($scope.IPAddressData.gateway == ""){
      //   $scope.IPAddressData.gateway = "0.0.0.0";
      // }
      // if($scope.IPAddressData.dns1 == ""){
      //   $scope.IPAddressData.dns1 = "0.0.0.0";
      // }
      // if($scope.IPAddressData.dns2 == ""){
      //   $scope.IPAddressData.dns2 = "0.0.0.0";
      // }


      $scope.IPAddressData.httpport2 = $scope.IPAddressData.httpport;
      // console.log($scope.IPAddressData.httpport);
      // console.log($scope.IPAddressData.httpport2);
      $scope.IPAddressData.ipaddr = dot2num($scope.IPAddressData.ipaddr);
      $scope.IPAddressData.gateway = dot2num($scope.IPAddressData.gateway);
      $scope.IPAddressData.subnet = dot2num($scope.IPAddressData.subnet);
      $scope.IPAddressData.dns1 = dot2num($scope.IPAddressData.dns1);
      $scope.IPAddressData.dns2 = dot2num($scope.IPAddressData.dns2);


  		var timestamp = new Date().getTime();

      var url = "cgi-bin/webra.fcgi?network/ipaddress"+"?timestamp="+timestamp;

      var params = $scope.IPAddressData;
      var option = {cache:false};
      $http.post(url,params,option).success(function(data,status){
        $scope.IPAddressData.ipaddr = num2dot($scope.IPAddressData.ipaddr);
        $scope.IPAddressData.gateway = num2dot($scope.IPAddressData.gateway);
        $scope.IPAddressData.subnet = num2dot($scope.IPAddressData.subnet);
        $scope.IPAddressData.dns1 = num2dot($scope.IPAddressData.dns1);
        $scope.IPAddressData.dns2 = num2dot($scope.IPAddressData.dns2);
        $scope.messagebox = 1;
        $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
        LoginService.pagemodified = false;
        // alert("IPaddress Info Saved");

        // var ipaddr = location.href;
        // var url = ipaddr.replace(location.hostname, $scope.IPAddressData.ipaddr);
        // $(location).attr('href',url);
      }).
      error(function(data,status){
        var ipaddr = location.href;
        var url = ipaddr.replace(location.hostname, $scope.IPAddressData.ipaddr);
        $(location).attr('href',url);
      });

  	};

    $scope.validate = function(){
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Error(s) occurred updating your network configuration"]+"<br/>";

      var valid =/^([0-9][0-9][0-9][0-9][0-9]?)&/;

      $scope.IPAddressData.hostname = $('#hostname').val();

      // <span style='margin-left:20px;'></span>ㆍ

      if(Validate.isEngNumCheck($scope.IPAddressData.hostname)||$scope.IPAddressData.hostname.length<2 || $scope.IPAddressData.hostname.length>64){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Hostname must be between 2 and 30 characters and composed of alphanumeric characters, periods or hyphens."]+"<br/>";
        $scope.messagebox = 2;
      }

      if($scope.validPort($scope.IPAddressData.httpport)||$scope.validPort($scope.IPAddressData.httpsport)||$scope.validPort($scope.IPAddressData.rtspport)){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["The port number you entered is either invalid or already in use."]+"<br/>";
        $scope.messagebox = 2;

      }
      if($scope.IPAddressData.httpport == $scope.IPAddressData.httpsport||$scope.IPAddressData.httpport == $scope.IPAddressData.rtspport||$scope.IPAddressData.rtspport == $scope.IPAddressData.httpsport){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["The port number you entered is either invalid or already in use."]+"<br/>";
        $scope.messagebox = 2;
      }
      var ipvalidate = Validate.ip($scope.IPAddressData.ipaddr);
      if(ipvalidate&&($scope.IPAddressData.dhcpon == "0")){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["The 'IP Address'"]+" "+$scope.Lang["must be of the form [1-223].[0-255].[0-255].[0-255]."]+"<br/>";
        // $scope.error+="<span style='margin-left:20px;'></span>Note that ODM vendor may adjust this message as necessary to conform to the IP address rules which it enforces.<br/>";
        $scope.messagebox = 2;
      }
      var subnetvalidate = Validate.subnetmask($scope.IPAddressData.subnet);
      if(subnetvalidate&&($scope.IPAddressData.dhcpon == "0")){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["The 'Subnet Mask'"]+" "+$scope.Lang["must be of the form [0-255].[0-255].[0-255].[0-255]."]+"<br/>";
        $scope.messagebox = 2;
      }
      var gatewayValidate = Validate.ip($scope.IPAddressData.gateway);
      if($scope.IPAddressData.gateway == ""||$scope.IPAddressData.gateway == "0.0.0.0"){
        gatewayValidate = false;
        $scope.IPAddressData.gateway = "0.0.0.0";
      }
      if(gatewayValidate){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["The 'Gateway'"]+" "+$scope.Lang["must be of the form [1-255].[0-255].[0-255].[0-255]."]+"<br/>";
        // $scope.error+="<span style='margin-left:20px;'></span>Note that ODM vendor may adjust this message as necessary to conform to the IP address rules which it enforces.<br/>";
        $scope.messagebox = 2;
      }
      var dnsValidate = Validate.ip($scope.IPAddressData.dns1);
      if($scope.IPAddressData.dns1 == ""||$scope.IPAddressData.dns1 == "0.0.0.0"){
        dnsValidate = false;
        $scope.IPAddressData.dns1 = "0.0.0.0";
      }
      var dnsValidate2 = Validate.ip($scope.IPAddressData.dns2);
      if($scope.IPAddressData.dns2 == ""||$scope.IPAddressData.dns2 == "0.0.0.0"){
        dnsValidate2 = false;
        $scope.IPAddressData.dns2 = "0.0.0.0";
      }
      if(dnsValidate){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["The 'Primary DNS'"]+" "+$scope.Lang["must be of the form [1-223].[0-255].[0-255].[0-255]."]+"<br/>";
        $scope.messagebox = 2;
      }
      if(dnsValidate2){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["The 'Secondary DNS'"]+" "+$scope.Lang["must be of the form [1-223].[0-255].[0-255].[0-255]."]+"<br/>";
        $scope.messagebox = 2;
      }
      if(ipvalidate||gatewayValidate||dnsValidate||dnsValidate2){
        $scope.error+="<span style='margin-left:20px;'></span>"+$scope.Lang["Note that ODM vendor may adjust this message as necessary to conform to the IP address rules which it enforces."]+"<br/>";
      }

      $scope.error = $sce.trustAsHtml($scope.error);
    };
    $scope.validPort = function(portNum){
      if(portNum > 65535 || portNum <0){
        return true;
      }
      else if(portNum>=55300 && portNum<=60000){
        return true;
      }
      else if(portNum == 23||portNum == 123||portNum == 8888||portNum == 8082||portNum == 2901||portNum == 1900||portNum == 30001){
        return true;
      }
      return false;
    }
    $scope.text_disable = function(enable){

      if(enable){
        return 'control-label';
      }
      else{
        // console.log(123);
        return 'disable-label';
      }
    }
    $scope.onlyNumber = function()
    {
        if ((event.keyCode<48)||(event.keyCode>57)){
          event.returnValue = false;
        }

    }
    // $("#hostname").keyup(function(event){
    //   if (!(event.keyCode >=37 && event.keyCode<=40)) {
    //     var inputVal = $(this).val();
    //     $(this).val(inputVal.replace(/[^a-z0-9\.\-]/gi,''));
    //   }
    // });
});
