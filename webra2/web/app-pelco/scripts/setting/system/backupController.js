'use strict';

angular.module('webraApp')
  .controller('BackupCtrl', function ($scope,$http,$fileUploader,$sce,LoginService,$window,$location,UserService) {
    $scope.messagebox = 0;
    $scope.confirmation = "";
    $scope.error = "";
    $scope.warning = "";
    var backupFilename = "";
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
        
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }


      var timestamp = new Date().getTime();
      
      var urlpath="cgi-bin/webra.fcgi?system/info3"+"?timestamp="+timestamp;
      var option = {cache:false};
      $http.get(urlpath,option).success(function(data){
        var tmp = "";
        for(var i=0;i<data.data.macaddr.length;i++){
          tmp += data.data.macaddr.charAt(i);
          if((i%2)==1){
            tmp+="-";
          }
        }
        console.log(tmp);

        backupFilename = data.data.model+"-"+tmp+"backup.ndb";
        console.log(backupFilename);
      });


    };
    $scope.backup = function(){
      window.location = '/cgi-bin/webra.fcgi?system/sysdb?filename='+backupFilename;
      
    }




    $scope.fileupload = function(){
      // console.log($('#fileupload').val());
      var name = $('#fileupload').val().split('.');
      if(name[name.length-1] == 'ndb'){
        $scope.readyToUpload = true;
        $scope.messagebox =0;

        $('form#dbup').ajaxSubmit( {
          debug: true,
          beforeSend: function() {
          },
          uploadProgress: function(event, position, total, percentComplete) {
          },
          complete: function(xhr) {
            
            console.log(xhr);
            
            $scope.messagebox = 1;
            $scope.confirmation = $sce.getTrustedHtml($scope.Lang["Your settings have been saved successfully."]);
            $scope.readyToUpload = false;

            // console.log(response.file0);
            progressDialog.realize();
              progressDialog.open();
              var progress = 0;
              var upgradeInterval = setInterval(function(){
                progressbar.css('width',progress+'%');  
               
                if(progress == 110){
                  clearInterval(upgradeInterval);
                  progressDialog.close();
                 
                }
                progress+=10;
              },500);
            var param = {'restore':{"filepath":JSON.parse(xhr.responseText).file0}};
            var url = "cgi-bin/webra.fcgi?network/util/restore";
            $http.put(url,param).success(function(data,status){
              console.log(data);
              
            });
            return true;
          },
          error: function() {
            return false;
          }
        });
      }
      else{
        $scope.readyToUpload = false;
        $scope.error = $scope.Lang["file extension must be 'ndb'"]+"<br/>";
        $scope.messagebox =2;
        $scope.error = $sce.trustAsHtml($scope.error);
      }
      

      
    }
   














    $scope.readyToUpload = false;
    // uploader.bind('afteraddingfile', function (event, item) {
    //   if(uploader.queue.length>=2){
    //     var tmp = uploader.queue.pop();
    //     uploader.clearQueue();
    //     uploader.queue.push(tmp);
    //     console.log(uploader.queue);


    //   }
    //   console.log(item.file);
    //   $scope.test = item.file.name;
    //   var name = item.file.name.split('.');
    //   if(name[1] == 'ndb'){
    //     $scope.readyToUpload = true;
    //     $scope.messagebox =0;
    //   }
    //   else{
    //     $scope.readyToUpload = false;
    //     $scope.error = "file extension must be 'ndb'<br/>";
    //     $scope.messagebox =2;
    //     $scope.error = $sce.trustAsHtml($scope.error);
    //   }
    // });


    // uploader.bind('success', function (event, xhr, item, response) {
    //   // console.info('Upload Success', xhr, item, response);
    //   // console.log(uploader);
     
    // });
    var progressbar;
    $scope.progressMessage = $scope.Lang["Your changes are being applied. This process may take up to 2 munutes."];
    var progressDialog = new BootstrapDialog({
         title:"Restore",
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
});