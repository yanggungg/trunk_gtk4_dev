'use strict';

angular.module('webraApp')
  .controller('FirmwareCtrl', function ($scope,$http,$fileUploader,LoginService,$window,$location,$sce) {

    $scope.progressMessage = $scope.Lang["Uploading File..."];
    var progressbar;
    // var uploader = $scope.uploader = $fileUploader.create({
    //   scope: $scope,                          // to automatically update the html. Default: $rootScope
    //   url: '/upload',
    //   alias : 'file0',
    //   formData: [
    //       { key: 'value' }
    //   ],
    //   filters: [
    //       function (item) {                    // first user filter
    //           console.info('filter1');
    //           return true;
    //       }
    //   ]

    // });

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
  	};

    $scope.fileupload = function(){
      $scope.messagebox =0;
      var name = $('#fileupload').val().split('.');
      if(name[name.length-1] == 'ppm'){
        $scope.readyToUpload = true;
        $scope.messagebox =0;

        $('form#dbup').ajaxSubmit( {
          debug: true,
          beforeSend: function() {
            progressDialog.open();
          },
          uploadProgress: function(event, position, total, percentComplete) {
            console.log(percentComplete);
            progressbar.css('width',percentComplete+'%');
          },
          complete: function(xhr) {
            
            // console.log(xhr);
            
            
            var param = {'firmware':{"filepath":JSON.parse(xhr.responseText).file0}};
            var timestamp = new Date().getTime();
            
            var url = "cgi-bin/webra.fcgi?system/management/firmware"+"?timestamp="+timestamp;;
            $http.put(url,param).success(function(data,status){
              // console.log(data);
              progressDialog.close();

              $scope.progressMessage = $scope.Lang["Firmware Update"];
              progressDialog.realize();
              progressDialog.open();
              $scope.startUpgrade();
               // $scope.$apply();
            });
           
            // var param = {'restore':{"filepath":JSON.parse(xhr.responseText).file0}};
            
            return true;
          },
          error: function() {
            return false;
          }
        });
      }
      else{
        $scope.readyToUpload = false;
        $scope.error = $scope.Lang["file extension must be 'ppm'"]+"<br/>";
        $scope.messagebox =2;
        $scope.error = $sce.trustAsHtml($scope.error);
      }
    }

    // uploader.bind('success', function (event, xhr, item, response) {
    //   // console.info('Upload Success', xhr, item, response);
    //   // console.log(response.file0);
    //   // progressDialog.getButton('dialog-upgrade').enable();
    //   $scope.progressMessage = $scope.Lang["Firmware Update"];
    //   progressDialog.close();
    //   var param = {'firmware':{"filepath":response.file0}};
    //   var timestamp = new Date().getTime();
      
    //   var url = "cgi-bin/webra.fcgi?system/management/firmware"+"?timestamp="+timestamp;;
    //   $http.put(url,param).success(function(data,status){
    //     // console.log(data);
    //     progressDialog.realize();
    //     progressDialog.open();
    //     $scope.startUpgrade();
    //      // $scope.$apply();
    //   });
    // });

    // uploader.bind('beforeupload', function (event, item) {
    //   // console.info('Before upload', item);
    //   progressDialog.open();
    //   // progressDialog.getButton('dialog-upgrade').disable();
    // });
    // uploader.bind('afteraddingfile', function (event, item) {
      
    //   if(uploader.queue.length>=2){
    //     var tmp = uploader.queue.pop();
    //     uploader.clearQueue();
    //     uploader.queue.push(tmp);
    //     // console.log(uploader.queue);
    //   }

    // });
    // uploader.bind('progress', function (event, item, progress) {
    //   // console.info('Progress: ' + progress, item);
    //   progressbar.css('width',progress+'%');
    // });
    
    var progressDialog = new BootstrapDialog({
       title:$scope.Lang["Firmware Update"],
       message: function(dialogRef){
           var $message =$('<div>'+$scope.progressMessage+'</div>');
           var $progressdiv=$('<div class="progress progress-striped active"></div>');
           progressbar = $('<div class="bar" style="width:0%"></div>');
           $progressdiv.append(progressbar);
           $message.append($progressdiv);
           return $message;
       },
       closable: false
       // buttons:[
       // {
         // id:'dialog-upgrade',
         // label:'Firmware Upgrade',
         // cssClass:'btn-primary',
         // action: function(dialog){
           
         //   dialog.close();
         // }
       // }]
     });
     progressDialog.realize();

      
    $scope.startUpgrade = function(){
      var progress = 0;
      var upgradeInterval = setInterval(function(){
        progressbar.css('width',progress+'%');  
        
        if(progress == 100){
          clearInterval(upgradeInterval);
          progressDialog.close();
          $scope.reboot();
        }
        else{
          var timestamp = new Date().getTime();
     
          var url = "cgi-bin/webra.fcgi?system/management/checkfw" +"?timestamp="+timestamp;;
          var param={'check':true}
          $http.put(url,param).success(function(data,status){
            // console.log(data.data);
            // data.data.check.type =7;
            if(data.data.check.state == 1){
              clearInterval(upgradeInterval);
              progressDialog.close();
              alert($scope.Lang["Firmware upgrade Error. please try again."]);
              $scope.reboot();
            }

            if(data.data.check.type == 7){
              progress = 99;
              clearInterval(upgradeInterval);
              progressDialog.close();
              $scope.reboot();
            }

            // alert("Reboot System.");
          }); 
        }
        progress++;
      },1200);
      
    } 

     $scope.reboot= function(){

      var progressbar_reboot;
      $scope.progressMessage = $scope.Lang["Please wait while the encoder reboots. This may take several minutes."];
      var progressDialog_reboot = new BootstrapDialog({
           title:$scope.Lang["Please wait"],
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
       var timestamp = new Date().getTime();
  
       var url = "cgi-bin/webra.fcgi?system/management/reboot"+"?timestamp="+timestamp;;
       var param={'reboot':true}
       $http.put(url,param).success(function(data,status){
         // dialog.close();
         
         var progress = 0;
         var upgradeInterval = setInterval(function(){
            progressbar_reboot.css('width',progress+'%');  
           
            if(progress == 100){
              clearInterval(upgradeInterval);
              progressDialog_reboot.close();
             
            }
            progress+=1;
          },1200);
       });

   };

    $scope.fw_updateOK = function(){
  
    };
});