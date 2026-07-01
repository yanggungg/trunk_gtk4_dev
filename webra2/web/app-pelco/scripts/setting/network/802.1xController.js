'use strict';

angular.module('webraApp')
  .controller('802.1xCtrl', function ($scope,$http,$sce,LoginService,$window,$location) {
  	$scope.innerAuth = "EAP-MSCHAPV2";
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";

    $scope.p8021Data;
    var copyDataSet;
    $scope.ca_cert_install = $scope.Lang["Installed (OK)"];
    $scope.client_cert_install = $scope.Lang["Installed (OK)"];
    $scope.private_key_install = $scope.Lang["Installed (OK)"];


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
      
      var urlpath="cgi-bin/webra.fcgi?network/802"+"?timestamp="+timestamp;
      var option = {cache:false,time:new Date().getTime()};
      $http.get(urlpath,option).success(function(data){

        $scope.p8021Data = data.data;
        console.log($scope.p8021Data);
        copyDataSet = JSON.stringify($scope.p8021Data);
        if($scope.p8021Data.ca_cert == ""){
          $scope.ca_cert_install = $scope.Lang["Not Installed (insecure, server certificate will not be verified)"];
        }
        if($scope.p8021Data.client_cert == ""){
          $scope.client_cert_install = $scope.Lang["Not Installed"];
        }
        if($scope.p8021Data.private_key == ""){
          $scope.private_key_install = $scope.Lang["Not Installed"];
        }
      });
    };
   $scope.fileupload = function(){
    var formname="upload_tls";
      if($scope.p8021Data.protocol == "EAP-TLS"){
        formname="upload_tls";
      }
      else if($scope.p8021Data.protocol == "EAP-TTLS"){
        formname="upload_ttls";
      }
      else if($scope.p8021Data.protocol == "EAP-PEAP"){
        formname="upload_peap";
      }

         $('form#'+formname).ajaxSubmit( {
           debug: true,
           beforeSend: function() {
           },
           uploadProgress: function(event, position, total, percentComplete) {
           },
           complete: function(xhr) {
             
             // console.log(xhr);
             // $scope.progressMessage = $scope.Lang["Firmware Update"];
             // progressDialog.close();
             // var param = {'firmware':{"filepath":JSON.parse(xhr.responseText).file0}};
             // var timestamp = new Date().getTime();
             
             // var url = "cgi-bin/webra.fcgi?system/management/firmware"+"?timestamp="+timestamp;;
             // $http.put(url,param).success(function(data,status){
             //   progressDialog.realize();
             //   progressDialog.open();
             //   $scope.startUpgrade();
             // });
            var file="";
            var db_key="";
      
            if(JSON.parse(xhr.responseText).file0 != undefined){
              file = JSON.parse(xhr.responseText).file0;
              db_key ='net.wpa.ca_cert';
              $scope.filesaveAPI(db_key,file);
              $scope.ca_cert_install = $scope.Lang["Installed (OK)"];
            }
            if(JSON.parse(xhr.responseText).file1 != undefined){
              file = JSON.parse(xhr.responseText).file1;
              db_key="net.wpa.client_cert";
              $scope.filesaveAPI(db_key,file);
              $scope.client_cert_install = $scope.Lang["Installed (OK)"];
            }
            if(JSON.parse(xhr.responseText).file2 != undefined){
              file = JSON.parse(xhr.responseText).file2;
              db_key="net.wpa.private_key";
              $scope.filesaveAPI(db_key,file);
              $scope.private_key_install = $scope.Lang["Installed (OK)"];
            }

            setTimeout($scope.restartNetwork,2000);
             
             return true;
           },
           error: function() {
             return false;
           }
         });
       }
    $scope.filesaveAPI = function(db_key, file){
      var param = {'filesave':{"db_key":db_key,'filepath':file}};
      var timestamp = new Date().getTime();
      
      var url = "cgi-bin/webra.fcgi?network/util/filesave"+"?timestamp="+timestamp;
      $http.put(url,param).success(function(data,status){
        if(data.data.filesave.result == "success"){
          console.log(data);  
        }
        else{
          // console.log(data);   
          $scope.error = $scope.Lang["Upload File is incorrect certificate"]+"<br/>";
          $scope.error = $sce.trustAsHtml($scope.error);
          $scope.messagebox = 2;
        }
      });
    }
  	$scope.save_setting = function(){
      $scope.messagebox = 0;
      if($scope.p8021Data.protocol == "EAP-TLS"){
        var cert = false;
        var privKey = false;
        // for(var i=0;i<uploader.queue.length;i++){
          // if(uploader.queue[i].alias == 'file0'){
          //   cert = true;
          // }
          // else if(uploader.queue[i].alias == 'file1'){
          //   privKey = true;
          // }
        // }

        if(cert){
          $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["EAP-TLS requires a client certificate."]+"<br/>";
          $scope.error = $sce.trustAsHtml($scope.error);
          $scope.messagebox = 2;
          return ;
        }
        else if(privKey){
          $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
          $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["There was an error uploading your certificate(s)."]+"<br/>";
          $scope.error = $sce.trustAsHtml($scope.error);
          $scope.messagebox = 2;
          return ;
        }
      }


      if($scope.p8021Data.enable == "1"){
        $scope.p8021Data.enable = true;
      }
      else{
        $scope.p8021Data.enable = false;
      }
      var timestamp = new Date().getTime();
      
  	  var url="cgi-bin/webra.fcgi?network/802"+"?timestamp="+timestamp;
      var params = $scope.p8021Data;
      var option = {cache:false,time:new Date().getTime()};
      $http.post(url,params,option).success(function(data,status){
        $scope.popupProgressDialog();
        
        if($scope.p8021Data.protocol == "EAP-MD5"){
          $scope.restartNetwork();
          // console.log("MD5");
        }
        else{
          // console.log("NOTMD5");
          // console.log(uploader.queue.length);

          // if(uploader.queue.length == 0){
            // $scope.restartNetwork();
            $scope.fileupload();
          // }
          // else{
          //   uploader.uploadAll();
          // }

        }
        $scope.messagebox = 1;
        $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
        LoginService.pagemodified = false;
      });
      

  	};
    $scope.restartNetwork = function(){
      var param = {'renewIp':true};
          var timestamp = new Date().getTime();
        
          var url = "cgi-bin/webra.fcgi?network/util/notifyIPChange"+"?timestamp="+timestamp;
          $http.put(url,param).success(function(data,status){
            console.log(data);
          });
    };
     $scope.popupProgressDialog = function(){
      var progressbar;
      $scope.progressMessage = $scope.Lang["Please wait"]+"...";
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
       
        if(progress == 103){
          clearInterval(upgradeInterval);
          progressDialog.close();
         
        }
        progress+=1;
      },150);
     }

    $scope.reset = function(){
      $scope.p8021Data = JSON.parse(copyDataSet);
      LoginService.pagemodified = false;
    };
    // uploader.bind('success', function (event, xhr, item, response) {
    //   console.log(response);
     
    // });

    // uploader.bind('completeall', function (event, items) {
    //   var param = {'renewIp':true};
    //   var timestamp = new Date().getTime();
      
    //    var url = "cgi-bin/webra.fcgi?network/util/notifyIPChange"+"?timestamp="+timestamp;
    //   $http.put(url,param).success(function(data,status){
    //     console.log(data);
    //   });
    //   uploader.clearQueue();
    //   console.log(uploader.queue);
    // });
   

    // uploader.bind('cancel', function (event, xhr, item) {
    //   $scope.error = "Error(s) occurred updating your certificate file<br/>";
    //   $scope.error = $sce.trustAsHtml($scope.error);
    //   $scope.messagebox = 2;
    // });
    // uploader.bind('afteraddingfile', function (event, item) {
    //         // console.info('After adding a file', item);
    //   item.alias = 'file'+$scope.category;
    // });

    // uploader.bind('error', function (event, xhr, item, response) {
    //   $scope.error = "Error(s) occurred updating your certificate file<br/>";
    //   $scope.error = $sce.trustAsHtml($scope.error);
    //   $scope.messagebox = 2;
    // });
  	

    
});