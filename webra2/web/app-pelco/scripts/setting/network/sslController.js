'use strict';

angular.module('webraApp')
  .controller('SSLCtrl', function ($scope,$http,$sce,$fileUploader,LoginService,$window,$location) {
  	$scope.certificateMessage="test";
  	$scope.btnMessageGenerate = $scope.Lang["Generate Request"];
  	$scope.commonName;
  	$scope.organization;
  	$scope.unit;
  	$scope.locality;
  	$scope.country;
  	$scope.validfrom;
  	$scope.to;
  	$scope.issuer;

    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";

    $scope.sslData;
    $scope.signData;

    $scope.viewPage = 0;
    var certification_create_function = 'self';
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
      $scope.certificateMethod = "self";
  	};
    $scope.initValues = function(){
      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?network/ssl"+"?timestamp="+timestamp;
      var option = {cache:false,time:new Date().getTime()};
      $http.get(urlpath,option).success(function(data){
        $scope.sslData = data.data;
        console.log($scope.sslData);
        copyDataSet = JSON.stringify($scope.sslData);
        $scope.host = $scope.sslData.hostname;
      });
    };
    $scope.fileupload = function(){
      var name = $('#fileupload').val();
      if(name ==""||name == undefined){
        $scope.error = $scope.Lang["Upload File is incorrect certificate"]+"<br/>";
        $scope.error = $sce.trustAsHtml($scope.error);
        $scope.messagebox = 2;
        return;
      }
      
      $('form#dbup').ajaxSubmit( {
        debug: true,
        beforeSend: function() {
          $scope.popupProgressDialog();
        },
        uploadProgress: function(event, position, total, percentComplete) {

        },
        complete: function(xhr) {
          
          // console.log(xhr);
          
          var file="";
          var db_key="";
          
          if(JSON.parse(xhr.responseText).file0 != undefined){
            file = JSON.parse(xhr.responseText).file0;
            db_key ='net.http.cert';
            var param = {'filesave':{"db_key":db_key,'filepath':file}};
            var timestamp = new Date().getTime();
            
            var url = "cgi-bin/webra.fcgi?network/util/filesave"+"?timestamp="+timestamp;
            $http.put(url,param).success(function(data,status){
              
              if(data.data.filesave.result == "success"){
                console.log(data);  
                setTimeout($scope.initValues,2000);
                $scope.viewPage = 0;

              }
              else{
                console.log(data);   
                $scope.error = $scope.Lang["Upload File is incorrect certificate"]+"<br/>";
                $scope.error = $sce.trustAsHtml($scope.error);
                $scope.messagebox = 2;
              }
            });
          }
          if(JSON.parse(xhr.responseText).file1 != undefined){
            file = JSON.parse(xhr.responseText).file1;
            db_key="net.http.ca_cert";
            var param = {'filesave':{"db_key":db_key,'filepath':file}};
            var timestamp = new Date().getTime();
            
            var url = "cgi-bin/webra.fcgi?network/util/filesave"+"?timestamp="+timestamp;
            $http.put(url,param).success(function(data,status){
              
              if(data.data.filesave.result == "success"){
                console.log(data);  
              }
              else{
                console.log(data);   
                $scope.error = $scope.Lang["Upload File is incorrect certificate"]+"<br/>";
                $scope.error = $sce.trustAsHtml($scope.error);
                $scope.messagebox = 2;
              }
            });
          }
          

          
          return true;
        },
        error: function() {
          $scope.error = $scope.Lang["Error(s) occurred updating your certificate file"]+"<br/>";
          $scope.error = $sce.trustAsHtml($scope.error);
          $scope.messagebox = 2;
          return true;
        }
      });
    }
  	$scope.certificateNextPage = function(){
  		
  		if($scope.certificateMethod =="self" ){
  			$scope.certificateMessage = $scope.Lang["Generate Self-signed Certificate"];
  			$scope.btnMessageGenerate = $scope.Lang["Generate Certificate"];
        certification_create_function = 'self';
  		}
  		else if($scope.certificateMethod =="request"){
  			$scope.certificateMessage = $scope.Lang["Generate Certificate Signing Request"];
  			$scope.btnMessageGenerate = $scope.Lang["Generate Request"];
        certification_create_function = 'sign';
  		}
      $scope.viewPage = 2;
  	};
  	$scope.generate = function(){
      // console.log($scope.state);
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Unable to update SSL settings."] + "<br/>";
      if($scope.country==undefined||$scope.country==""){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Country Code' must be at most 2 letters."] + "<br/>";
        $scope.messagebox = 2;
      }
      else if($scope.country.length<2 || $scope.country.length>32){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Country Code' must be at most 2 letters."] + "<br/>";
        $scope.messagebox = 2;
      }
      if($scope.state==""||$scope.state == undefined){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'State/Province' cannot be empty."] + "<br/>";
        $scope.messagebox = 2;
      }
      if($scope.city==""||$scope.city == undefined){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'City Name' cannot be empty."] + "<br/>";
        $scope.messagebox = 2;
      }
      if($scope.organization==""||$scope.organization == undefined){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Organization Name' cannot be empty."] + "<br/>";
        $scope.messagebox = 2;
      }
      if($scope.email == ""||$scope.email == undefined|| $scope.email == null){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Email Address' is invalid or empty."] + "<br/>";
        $scope.messagebox = 2; 
      }
      else if($scope.email.indexOf("@") == -1){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Email Address' is invalid or empty."] + "<br/>";
        $scope.messagebox = 2; 
      }
      else if($scope.email.indexOf(".") == -1){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Email Address' is invalid or empty."] + "<br/>";
        $scope.messagebox = 2;
      }
      if($scope.host==""||$scope.host == undefined){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Common Name' cannot be empty."] + "<br/>";
        $scope.messagebox = 2;
      }

      if($scope.messagebox != 2){

        $scope.popupProgressDialog();

        $scope.messagebox = 0;
        var param = {};
        param[certification_create_function] = {'country':$scope.country,'state':$scope.state,'city':$scope.city,'host':$scope.host,'organization':$scope.organization,'organizationUnit':$scope.organizationUnit,'email':$scope.email};
        var timestamp = new Date().getTime();
      
        var url = "cgi-bin/webra.fcgi?network/ssl/cert/"+certification_create_function+"?timestamp="+timestamp;
        $http.put(url,param).success(function(data,status){
          if(certification_create_function == 'self'){
            $scope.viewPage = 0;
            $scope.initValues();  
          }
          else if(certification_create_function == 'sign' ){
            $scope.signData = data.data;
            console.log($scope.signData);
            if($scope.signData.sign.result == "success"){
              $scope.viewPage = 3;  
            }
          }
        });
      }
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

  	$scope.deleteCert = function(){
      $scope.popupProgressDialog();
      var timestamp = new Date().getTime();
      
  		var url = "cgi-bin/webra.fcgi?network/ssl/cert/delete"+"?timestamp="+timestamp;
      var param={"cert":"none"};
      $http.put(url,param).success(function(data,status){
        console.log(data);
        $scope.viewPage = 0;
        $scope.initValues();
      });
  	};
    var progressbar;
    $scope.progressMessage = $scope.Lang["Saving SSL configrations. Please wait."];
    var progressDialog = new BootstrapDialog({
         title:"SSL Configration Save",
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
    $scope.save_setting = function() {

      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Unable to update SSL settings."] + "<br/>";
      if($scope.sslData.cert.result == 'success'||$scope.sslData.mode == 0){
        $scope.sslData.mode = $scope.sslData.mode*1;
        var timestamp = new Date().getTime();
        var url = "cgi-bin/webra.fcgi?network/ssl"+"?timestamp="+timestamp;
        var params = $scope.sslData;
        var option = {cache:false,time:new Date().getTime()};
        $http.post(url,params,option).success(function(data,status){
          $scope.messagebox = 1;
          $scope.confirmation = $sce.trustAsHtml($scope.Lang["Your settings have been saved successfully."]);
          LoginService.pagemodified = false;

          progressDialog.open();
          var progress = 0;
          var upgradeInterval = setInterval(function(){
            progressbar.css('width',progress+'%');  
           
            if(progress == 110){
              clearInterval(upgradeInterval);
              progressDialog.close();
             
            }
            progress+=10;
          },300);
        });  
      }
      else{
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["'SSL certificate' is required."]+"<br/>";
        $scope.messagebox = 2;
        $scope.viewPage = 0;
      }

    };
    $scope.reset = function(){
      $scope.sslData = JSON.parse(copyDataSet);
      LoginService.pagemodified = false;
       $scope.viewPage = 0;
    };
    $scope.uploadCertificate = function(){
      $scope.viewPage = 2;
      $scope.certificateMethod = 'upload';
    };
    $scope.validate = function(){
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Unable to update SSL settings."] + "<br/>";
      if($scope.country==undefined||$scope.country==""){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Country Code' must be at most 2 letters."] + "<br/>";
        $scope.messagebox = 2;
      }
      else if($scope.country.length<2 || $scope.country.length>32){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Country Code' must be at most 2 letters."] + "<br/>";
        $scope.messagebox = 2;
      }
    };
   
    $scope.validate_email = function(){
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["Unable to update SSL settings."] + "<br/>";
      if($scope.email == ""||$scope.email == undefined|| $scope.email == null){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Email Address' is invalid or empty."] + "<br/>";
        $scope.messagebox = 2; 
      }
      else if($scope.email.indexOf("@") == -1){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Email Address' is invalid or empty."] + "<br/>";
        $scope.messagebox = 2; 
      }
      else if($scope.email.indexOf(".") == -1){
        $scope.error+="<span style='margin-left:20px;'></span>ㆍ" + $scope.Lang["'Email Address' is invalid or empty."] + "<br/>";
        $scope.messagebox = 2;
      }
    };
    // uploader.bind('success', function (event, xhr, item, response) {
    //   console.log(response);
    //   var file="";
    //   var db_key="";
    //   if(response.file0 != undefined){
    //     file = response.file0;
    //     db_key ='net.http.cert';
    //   }
    //   if(response.file1 != undefined){
    //     file = response.file1;
    //     db_key="net.http.ca_cert";
    //   }
   

    //   var param = {'filesave':{"db_key":db_key,'filepath':file}};
    //   var timestamp = new Date().getTime();
      
    //   var url = "cgi-bin/webra.fcgi?network/util/filesave"+"?timestamp="+timestamp;
    //   $http.put(url,param).success(function(data,status){
        
    //     if(data.data.result == "success"){
    //       console.log(data);  
    //     }
    //     else{
    //       console.log(data);   
    //       $scope.error = "Upload File is incorrect certificate<br/>";
    //       $scope.error = $sce.trustAsHtml($scope.error);
    //       $scope.messagebox = 2;
    //     }
    //   });
    // });
    // uploader.bind('completeall', function (event, items) {
    //   $scope.viewPage =0;
    //   uploader.clearQueue();
    // });
    // uploader.bind('beforeupload', function (event, item) {
    //   console.log(item);
    //   for(var i=0;i<item.uploader.queue.length;i++){
    //     item.uploader.queue[i].alias = 'file'+i;
    //   }
    // });
    // uploader.bind('cancel', function (event, xhr, item) {
    //   $scope.error = "Error(s) occurred updating your certificate file<br/>";
    //   $scope.error = $sce.trustAsHtml($scope.error);
    //   $scope.messagebox = 2;
    // });

    // uploader.bind('error', function (event, xhr, item, response) {
    //   $scope.error = "Error(s) occurred updating your certificate file<br/>";
    //   $scope.error = $sce.trustAsHtml($scope.error);
    //   $scope.messagebox = 2;
    // });
});