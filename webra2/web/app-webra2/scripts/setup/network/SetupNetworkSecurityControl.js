'use strict';

angular.module('webra.setup.network.security', [
    'webra.module.ip',
    'webra.module.language',
    'webra.module.validate'
  ])
  .controller('SetupNetworkSecurityCtrl',
    function ($scope, $rootScope, ipModule, $modal, languageModule, httpModule) {
      $scope.$on('setup:get:data', function(event, data) {
        $scope.initController(data);
      });

      $scope.initController = function(data) {
        //console.log("init View Controller - Network Security");
        //console.log(data);

        $scope.nac_init();

        $scope.update_filter();

        $scope.pageInit($scope.data);
      };

      var filter_type_string = function(type) {
        var string = "";

        switch(type) {
          case 0 :
            string = "";
            break;
          case 8 :
            string = languageModule.getString("NETWORK(A CLASS)");
            break;
          case 16 :
            string = languageModule.getString("NETWORK(B CLASS)");
            break;
          case 24 :
            string = languageModule.getString("NETWORK(C CLASS)");
            break;
          case 32 :
            string = languageModule.getString("IP ADDRESS");
            break;
        }

        return string;
      }

      var init_modal = function(url, ctrl, size, type) {
        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: url,
          controller: ctrl,
          size : size,
          backdrop : 'static',
          keyboard : false,
          resolve: {
            type: function () {
              return type;
            }
          }
        });
  
        return modalInstance;
      };

      $scope.nac_init = function() {
        $scope.isFileChanged = false;
        $scope.ca_dir = languageModule.getString("No certificate.");
        $scope.client_dir = languageModule.getString("No certificate.");
        $scope.client_key_dir = languageModule.getString("No certificate.");
        $scope.ca_disabled = true;
        $scope.client_disabled = true;
        $scope.client_key_disabled = true;

        $scope.get_nac_certification_list();
      };

      $scope.update_filter = function() {
        $scope.filter_obj = new Array();

        for( var i = 0 ; i < 8 ; i ++ ) {

          if(i < $scope.data.filter.RCNT) {
            $scope.data.filter["R" + i].type_string = filter_type_string($scope.data.filter["R" + i].type);
            $scope.data.filter["R" + i].addr_string = ipModule.uintToString($scope.data.filter["R" + i].addr);
          } else {
            $scope.data.filter["R" + i].type = 0;
            $scope.data.filter["R" + i].addr = 0;

            $scope.data.filter["R" + i].type_string = "-";
            $scope.data.filter["R" + i].addr_string = "-";
          }

          $scope.filter_obj.push($scope.data.filter["R" + i]);
        }

        // //console.log($scope.filter_obj);
      };

      $scope.add_filter = function(index) {
        //console.log("add_filter : " + index);

        var data = $scope.filter_obj[index];
        var title = "ADD";

        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: 'views/modal/ip_filter.html',
          controller: 'ip_filter_controller',
          backdrop : 'static',
          keyboard : false,
          resolve: {
            index: function () {
              return index;
            },
            title: function () {
              return title;
            },
            data: function () {
              return data;
            }
          }
        });

        modalInstance.result.then(function (data) {

          $scope.filter_obj[index] = data;
          $scope.filter_obj[index].type_string = filter_type_string($scope.filter_obj[index].type);

          $scope.data.filter.RCNT++;
          $scope.data.filter["R" + index] = $scope.filter_obj[index];

        }, function () {
        });
      };

      $scope.edit_filter = function(index) {
        //console.log("edit_filter : " + index);

        //console.log("add_filter : " + index);

        var data = $scope.filter_obj[index];
        var title = "EDIT";

        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: 'views/modal/ip_filter.html',
          controller: 'ip_filter_controller',
          backdrop : 'static',
          keyboard : false,
          resolve: {
            index: function () {
              return index;
            },
            title: function () {
              return title;
            },
            data: function () {
              return data;
            }
          }
        });

        modalInstance.result.then(function (data) {
          $scope.filter_obj[index] = data;
          $scope.filter_obj[index].type_string = filter_type_string($scope.filter_obj[index].type);

          $scope.data.filter["R" + index] = $scope.filter_obj[index];

        }, function () {
          $log.info('Modal dismissed at: ' + new Date());
        });
      };

      $scope.del_filter = function(index) {
        //console.log("del_filter : " + index);

        for( var i = 0 ; i < 7 ; i ++ ) {
          if(index <= i) {
            $scope.filter_obj[i].type_string = $scope.filter_obj[i+1].type_string;
            $scope.filter_obj[i].type = $scope.filter_obj[i+1].type;
            $scope.filter_obj[i].addr_string = $scope.filter_obj[i+1].addr_string;
            $scope.filter_obj[i].addr = $scope.filter_obj[i+1].addr;
          }
        }

        $scope.filter_obj[7].type_string = "-";
        $scope.filter_obj[7].type = 0;
        $scope.filter_obj[7].addr_string = "-";
        $scope.filter_obj[7].addr = 0;


        $scope.data.filter.RCNT--;
        $scope.data.filter["R" + index] = $scope.filter_obj[index];

      };

      $scope.modal_open = function (name) {
        //param_menu: 0-image/exposure 1-stream
        var modalInstance;
  
        name == "install" ? modalInstance = init_modal('views/modal/ssl_certificate/install.html', 'sslInstallCtrl', 'md')
        : name == "delete" ? modalInstance = init_modal('views/modal/ssl_certificate/delete.html', 'sslDeleteCtrl', 'md')
        : name == "info" ? modalInstance = init_modal('views/modal/ssl_certificate/information.html', 'sslInfoCtrl', 'md')
        : name == "dcv" ? modalInstance = init_modal('views/modal/ssl_certificate/dcv_upload.html', 'sslDcvUploadCtrl', 'md')
        : name == "ca_dir" ? modalInstance = init_modal('views/modal/ssl_certificate/nac_upload.html', 'nacUploadCtrl', 'md', "nac_ca")
        : name == "client_dir" ? modalInstance = init_modal('views/modal/ssl_certificate/nac_upload.html', 'nacUploadCtrl', 'md', "nac_client")
        : name == "client_key_dir" ? modalInstance = init_modal('views/modal/ssl_certificate/nac_upload.html', 'nacUploadCtrl', 'md', "nac_client_key")
        : name == "ca_info" ? modalInstance = init_modal('views/modal/ssl_certificate/information.html', 'nacInfoCtrl', 'md', "ca_info")
        : name == "client_info" ? modalInstance = init_modal('views/modal/ssl_certificate/information.html', 'nacInfoCtrl', 'md', "client_info")
        : name == "client_key_info" ? modalInstance = init_modal('views/modal/ssl_certificate/information.html', 'nacInfoCtrl', 'md', "client_key_info")
        : name == "ca_del" ? modalInstance = init_modal('views/modal/ssl_certificate/delete.html', 'nacDeleteCtrl', 'md', "ca_del")
        : name == "client_del" ? modalInstance = init_modal('views/modal/ssl_certificate/delete.html', 'nacDeleteCtrl', 'md', "client_del")
        : name == "client_key_del" ? modalInstance = init_modal('views/modal/ssl_certificate/delete.html', 'nacDeleteCtrl', 'md', "client_key_del")
        : {};
  
        modalInstance.result.then(function () {
          // $scope.selected = selectedItem;
        }, function () {
          // $log.info('Modal dismissed at: ' + new Date());
        });
      };

      $rootScope.$on('nacUploadComplete', function(event, data) {
        if(data.type == "nac_ca") {
          $scope.ca_dir = data.fileName;
          $scope.ca_disabled = false;
        } else if(data.type == "nac_client") {
          $scope.client_dir = data.fileName;
          $scope.client_disabled = false;
        } else if(data.type == "nac_client_key") {
          $scope.client_key_dir = data.fileName;
          $scope.client_key_disabled = false;
        }

        $scope.isFileChanged = true;
      });

      $rootScope.$on('nacDeleteComplete', function(event, data) {
        if(data.type === "ca_del") {
          $scope.ca_dir = languageModule.getString("No certificate.");
          $scope.ca_disabled = true;
        } else if(data.type === "client_del") {
          $scope.client_dir = languageModule.getString("No certificate.");
          $scope.client_disabled = true;
        } else if(data.type === "client_key_del") {
          $scope.client_key_dir = languageModule.getString("No certificate.");
          $scope.client_key_disabled = true;
        }

        $scope.isFileChanged = true;
      });

      $scope.get_nac_certification_list = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "/cgi-bin/webra.fcgi?network/security/get_nac_certification_list";
        var params = {};

        httpModule.get(url + "?" + timestamp + rand, params)
        .then(function(response) {
          // console.log(response.data);
          var list = response.data.data.nac_list;
          if(list[0].filename != "") {
            $scope.ca_dir = list[0].filename;
            $scope.ca_disabled = false;
          }
          if(list[1].filename != "") {
            $scope.client_dir = list[1].filename;
            $scope.client_disabled = false;
          }
          if(list[2].filename != "") {
            $scope.client_key_dir = list[2].filename;
            $scope.client_key_disabled = false;
          }
        })
        .then(function(error) {
          // console.log(error);
        });
      };

      $scope.nac_cancel = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "network/security/cancel_nac_certification";
        var params = {};

        httpModule.put(url + "?" + timestamp + rand, params)
        .then(function(response) {
          // console.log(response.data);
          var result = response.data.data.nac_cancel.result;

          if(result == 1) {
            // 정보 가져오기.
            $scope.get_nac_certification_list();
          }
        })
        .then(function(error) {
          // console.log(error);
        });
      };

      $scope.isChanged = function() {
        return $scope.isFileChanged;
      };

    })

  .controller('ip_filter_controller',
    function ($scope, $modalInstance, index, title, data, languageModule, ipModule, validateModule) {
      $scope.modal_type = data.type;
      $scope.modal_addr_string = ipModule.uintToString(data.addr);
      $scope.title = title;

      $scope.type_options = [
        {val:8, label:"NETWORK(A CLASS)"},
        {val:16, label:"NETWORK(B CLASS)"},
        {val:24, label:"NETWORK(C CLASS)"},
        {val:32, label:"IP ADDRESS"}
      ];

      if(title == "ADD") {
        $scope.modal_type = 8;
      }
      $scope.disabled_ok_btn = false;
      $scope.ok = function () {
        //console.log(validateModule.ip($scope.modal_addr_string));
        if(validateModule.ip($scope.modal_addr_string)){
          $scope.dialog_error = validateModule.ip($scope.modal_addr_string);
          $scope.validate_string = "Please Input Valid IP address.";
          return;
        } else {
          $scope.dialog_error = validateModule.ip($scope.modal_addr_string);
          $scope.validate_string = "";
        }

        data.type = $scope.modal_type;

        data.addr_string = $scope.modal_addr_string;
        data.addr = ipModule.stringToUint($scope.modal_addr_string);
        $modalInstance.close(data);
      };

      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };

    })
    
    .controller('sslInstallCtrl', function($scope, $modal, $modalInstance, noticeModal, httpModule, infoModule, languageModule, Upload, waitModal) {
      $scope.certificate_type = 1;
      $scope.isInit = true;
      $scope.isBuiltIn = false;
      $scope.isCASigned = false;
      $scope.isSelfSigned = false;
      $scope.needKeyPass = false;
      $scope.privateKeyPass = "";
      $scope.privateFile = "";
      $scope.publicFile = "";
      
      var open_dialog = function(string, flag, mode, size) {
        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: 'views/modal/notice.html',
          controller: 'NoticeinputField',
          size: size,
          backdrop : 'static',
          keyboard : false,
          resolve: {
            string: function () {
              return string;
            },
            flag: function () {
              return flag;
            },
            mode: function() {
              return mode;
            }
          }
        });
  
        modalInstance.result.then(function (string) {
          $scope.notice_btn_disable = false;
        }, function () {
          $log.info('Modal dismissed at: ' + new Date());
        });
      };

      var certification_install = function(type) {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "network/security/install_certification";
        var params = {
          "install" : {
            "type" : type,
            "key_pass" : $scope.privateKeyPass
          }
        }

        httpModule.put(url + "?" + timestamp + rand, params)
        .then(function(response) {
          // console.log(response);
          var install = response.data.data.install;
          var protocol = window.location.protocol;

          if(install.result < 0) {
            $scope.deleteKeyFile();
          }

          if(install.result == -1) {
            noticeModal.show("ERROR", "Certificate file could not be found.", "md");
            return;
          }
          else if(install.result == -2) {
            noticeModal.show("ERROR", "It is not a valid private key file.", "md");
            return;
          }
          else if(install.result == -3) {
            noticeModal.show("ERROR", "Private key password is incorrect.", "md");
            return;
          }
          else if(install.result == -4) {
            noticeModal.show("ERROR", "Failed to copy the certificate file.", "md");
            return;
          }

          $scope.close();
          
          if(protocol.indexOf("https") >= 0) {
            open_dialog("Please wait...\nIn the case of the https protocol, network communication may be disconnected if certificates are installed or deleted.\nIn that case, please reconnect and refresh the page after a few minutes.", 
                        true, 
                        type, "md");
          } else {
            open_dialog("Please wait...", true, type, "sm");
          }
        })
        .then(function(error) {
          console.log(error);
        });
      }

      $scope.prev = function() {
        $scope.isInit = true;
        $scope.isBuiltIn = false;
        $scope.isCASigned = false;
        $scope.isSelfSigned = false;
      };

      $scope.next = function() {
        $scope.isInit = false;

        if($scope.certificate_type == 0) { // built-in
          $scope.isBuiltIn = true;
        } else if ($scope.certificate_type == 1) { // ca-signed
          $scope.isCASigned = true;
          noticeModal.show("WARNING", "Recommend to check the issuing company's certificate installation manual before installing the certificate.", "md");
        } else if ($scope.certificate_type == 2) { // self-signed
          $scope.isSelfSigned = true;
        }
      };

      $scope.install = function() {
        if($scope.isSelfSigned) {
          certification_install("self");
          $scope.close();
        } else if($scope.isCASigned) {
          if($scope.privateFile === "" || $scope.publicFile === "" || $scope.privateFile === undefined || $scope.publicFile === undefined) {
            noticeModal.show("ERROR", "Please select certificate files.", "md");
            return;
          }

          if($scope.needKeyPass == true && $scope.privateKeyPass == "") {
            noticeModal.show("ERROR", "Please enter your private key password.", "md");
            return;
          }

          certification_install("ca");
        }
      };

      $scope.onFileSelect = function($files, type) {
        $scope.fileType = type;
        $scope[type+"File"] = $files[0];
        // console.log($scope[type+"File"]);
        $scope.send(type);
      };
  
      $scope.send = function (type) {
        if($scope[type + "File"] === undefined) {
          // type == "private" ? noticeModal.show("ERROR", "Private key file could not be found.", "md") : 
          // type == "public" ? noticeModal.show("ERROR", "Public key file could not be found.", "md") : {};
          return;
        }

        if(infoModule.getStatus() === 1){
          waitModal.show();

          $scope.upload = Upload.upload({
            url: '/upload',
            method: 'POST',
            file : $scope[type + "File"],
            data : {
            },
            fileFormDataName : type
          }).success(function(res, status, headers, config) {
            setTimeout(function() {
              waitModal.hide();
  
              if(res.status === 500) {
                noticeModal.show("ERROR", "File upload failed.", "sm");
              } else {
                if(type == "private") {
                  $scope.checkedPrivateKeyPass();
                }
                noticeModal.show("SUCCESS", "File upload success.", "sm");
              }
            }, 1000);
          }).error(function(data) {
            setTimeout(function() {
              waitModal.hide();
              noticeModal.show("ERROR", "File upload failed.", "sm");
              return;
            }, 1000);
          });
        } else {
          if(infoModule.getStatus() === 5 || infoModule.getStatus() === 3 || infoModule.getStatus() === 4){
            noticeModal.show("NOTICE", "DVR is not live mode.");
          } else {
            noticeModal.show("NOTICE", "NVR setup is being configured by local administrator.!");
          }
        }
      };

      $scope.checkedPrivateKeyPass = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "network/security/check_private_key_pass";
        var params = {};

        httpModule.put(url + "?" + timestamp + rand, params)
        .then(function(response) {
          // console.log(response.data);
          var check = response.data.data.check;

          if(check.result == 1) {
            $scope.needKeyPass = true;
          }
        })
        .then(function(error) {
          // console.log(error);
        });
      };

      $scope.deleteKeyFile = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "network/security/delete_key_file";
        var params = {};
        
        httpModule.put(url + "?" + timestamp + rand, params)
        .then(function(response) {
          // console.log(response.data);
        })
        .then(function(error) {
          // console.log(error);
        });
      };

      $scope.close = function () {
        if($scope.isCASigned) {
          $scope.deleteKeyFile();
        }
        $modalInstance.dismiss('cancel');
      };
    
      $scope.ok = function () {
        $modalInstance.dismiss();
      };
    })
    .controller('NoticeinputField', function ($scope, $modalInstance, string, flag, languageModule, mode, httpModule ) {
      var initController = function(mode){
        switch(mode) {
          case 'self' :
            scmModule.regist("IRET_SSL_INSTALL", $scope.scmRegSelfSignedCallback);
            break;
          case 'ca' :
            scmModule.regist("IRET_SSL_INSTALL", $scope.scmRegCACallback);
            break;
          case 'delete' :
            scmModule.regist("IRET_SSL_DELETE", $scope.scmRegDeleteCallback);
            break;
          default:
          break;
        }
      }
  
      $scope.dt = "";
  
      $scope.alert_msg = string;
      $scope.disabled_ok_btn = flag;
  
      $scope.ok = function () {
        $modalInstance.close($scope.dt);
      };
  
      $scope.cancel = function () {
        $modalInstance.dismiss('cancel');
      };
  
      $scope.scmRegSelfSignedCallback = function(data) {
        $scope.disabled_ok_btn = false;
        $scope.alert_msg = languageModule.getString("Completed the installation of the SSL certificate.");
        scmModule.unregist("IRET_SSL_INSTALL", $scope.scmRegSelfSignedCallback);
      };

      $scope.scmRegCACallback = function(data) {
        $scope.disabled_ok_btn = false;
        $scope.alert_msg = languageModule.getString("Completed the installation of the SSL certificate.");
        scmModule.unregist("IRET_SSL_INSTALL", $scope.scmRegCACallback);
        $scope.deleteKeyFile();
      };

      $scope.scmRegDeleteCallback = function() {
        $scope.disabled_ok_btn = false;
        $scope.alert_msg = languageModule.getString("SSL certificate has been delete.");
        scmModule.unregist("IRET_SSL_DELETE", $scope.scmRegDeleteCallback);
      };

      $scope.deleteKeyFile = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "network/security/delete_key_file";
        var params = {};
        
        httpModule.put(url + "?" + timestamp + rand, params)
        .then(function(response) {
          // console.log(response.data);
        })
        .then(function(error) {
          // console.log(error);
        });
      };
  
      initController(mode);
    })
    .controller('sslDeleteCtrl', function($scope, $modal, $modalInstance, httpModule, languageModule, noticeModal) {
      $scope.title = languageModule.getString("DELETE SSL CERTIFICATE");
      $scope.contents = languageModule.getString("Are you sure to delete the SSL certificate?");

      var open_dialog = function(string, flag, mode, size) {
        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: 'views/modal/notice.html',
          controller: 'NoticeinputField',
          size: size,
          backdrop : 'static',
          keyboard : false,
          resolve: {
            string: function () {
              return string;
            },
            flag: function () {
              return flag;
            },
            mode: function() {
              return mode;
            }
          }
        });
  
        modalInstance.result.then(function (string) {
          $scope.notice_btn_disable = false;
        }, function () {
          $log.info('Modal dismissed at: ' + new Date());
        });
      };

      $scope.ok = function () {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "network/security/delete_certification";

        httpModule.put(url + "?" + timestamp + rand, "")
        .then(function(response) {
          // console.log(response);
          var data = response.data.data;

          if(data.delete.result == -1) {
            noticeModal.show("ERROR", "Self-signed certificates cannot be deleted.", "md");
          } else {
            var protocol = window.location.protocol;
            if(protocol.indexOf("https") >= 0) {
              open_dialog("Please wait...\nIn the case of the https protocol, network communication may be disconnected if certificates are installed or deleted.\nIn that case, please reconnect and refresh the page after a few minutes.", 
                          true, 
                          "delete", "md");
            } else {
              open_dialog("Please wait...", true, "delete", "sm");
            }
            $scope.close();
          }
        })
        .then(function(error) {
          // console.log(error);
        });
      };
  
      $scope.close = function () {
        $modalInstance.dismiss('cancel');
      };
    })
    .controller('sslInfoCtrl', function($scope, languageModule, $modalInstance, httpModule) {
      $scope.initController = function() {
        $scope.initData();
        $scope.title = languageModule.getString("SSL CERTIFICATE INFORMATION");
      };

      $scope.initData = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "/cgi-bin/webra.fcgi?network/security/certification_info";

        httpModule.get(url + "?" + timestamp + rand, "")
        .then(function(response) {
          $scope.info = response.data.data.info;
          // console.log($scope.info);
        })
        .then(function(error) {
          // console.log(error);
        });
      };

      $scope.close = function () {
        $modalInstance.dismiss('cancel');
      };

      $scope.initController();
    })
    .controller('sslDcvUploadCtrl', function($scope, $modalInstance, infoModule, languageModule, noticeModal, Upload, waitModal) {
      $scope.onFileSelect = function($files) {
        $scope.uploadFile = $files[0];
      };
      
      $scope.dcvUpload = function () {
        if($scope.uploadFile === undefined) {
          noticeModal.show("ERROR", "File could not be found.", "sm"); 
          return;
        }
        
        if(infoModule.getStatus() === 1){
          waitModal.show();

          $scope.upload = Upload.upload({
            url: '/upload',
            method: 'POST',
            file : $scope.uploadFile,
            data : {
            },
            fileFormDataName : 'dcv'
          }).success(function(res, status, headers, config) {
            setTimeout(function() {
              waitModal.hide();
              
              if(res.status === 500) {
                noticeModal.show("ERROR", "File upload failed.", "sm");
              } else {
                $scope.close();
                noticeModal.show("NOTICE", "The file has been successfully uploaded.\nPlease proceed with issuing SSL certificates.", "md");
              }
            }, 1000);
          }).error(function(data) {
            //console.log("failed upload.")
            setTimeout(function() {
              waitModal.hide();
              noticeModal.show("ERROR", "File upload failed.", "sm");
              return;
            }, 1000);
          });
        } else {
          if(infoModule.getStatus() === 5 || infoModule.getStatus() === 3 || infoModule.getStatus() === 4){
            noticeModal.show("NOTICE", "DVR is not live mode.");
          } else {
            noticeModal.show("NOTICE", "NVR setup is being configured by local administrator.!");
          }
        }
      };

      $scope.close = function () {
        $modalInstance.dismiss('cancel');
      };
    })
    .controller('nacUploadCtrl', function($scope, $rootScope, $modal, $modalInstance, httpModule, languageModule, noticeModal, infoModule, waitModal, type, Upload) {
      var initController = function() {
        $scope.type = type;
        $scope.title = "";

        $scope.setTitle();
      };

      $scope.setTitle = function() {
        if($scope.type === "nac_ca") {
          $scope.title = languageModule.getString("CA CERTIFICATE");
        } else if($scope.type === "nac_client") {
          $scope.title = languageModule.getString("CLIENT CERTIFICATE");
        } else if($scope.type === "nac_client_key") {
          $scope.title = languageModule.getString("CLIENT KEY");
        }
      };

      $scope.onFileSelect = function($files) {
        $scope.uploadFile = $files[0];
      };

      $scope.nacUpload = function () {
        if($scope.uploadFile === undefined) {
          noticeModal.show("ERROR", "File could not be found.", "sm");
          return;
        }

        if(infoModule.getStatus() === 1){
          waitModal.show();

          $scope.upload = Upload.upload({
            url: '/upload',
            method: 'POST',
            file : $scope.uploadFile,
            data : {
            },
            fileFormDataName : $scope.type
          }).success(function(res, status, headers, config) {
            setTimeout(function() {
              waitModal.hide();

              $rootScope.$broadcast('nacUploadComplete', {
                type: $scope.type,
                fileName: $scope.uploadFile.name
              });

              if(res.status === 500) {
                noticeModal.show("ERROR", "File upload failed.", "sm");
              } else {
                $scope.close();
                noticeModal.show("NOTICE", "The file has been successfully uploaded.", "md");
              }
            }, 1000);
          }).error(function(data) {
            //console.log("failed upload.")
            setTimeout(function() {
              waitModal.hide();
              noticeModal.show("ERROR", "File upload failed.", "sm");
              return;
            }, 1000);
          });
        } else {
          if(infoModule.getStatus() === 5 || infoModule.getStatus() === 3 || infoModule.getStatus() === 4){
            noticeModal.show("NOTICE", "DVR is not live mode.");
          } else {
            noticeModal.show("NOTICE", "NVR setup is being configured by local administrator.!");
          }
        }
      };

      $scope.close = function () {
        $modalInstance.dismiss('cancel');
      };

      initController();
    })
    .controller('nacInfoCtrl', function($scope, languageModule, $modalInstance, httpModule, type) {
      $scope.initController = function() {
        $scope.type = 0;
        $scope.title = "";
        $scope.setType();
        $scope.getInfo();
        $scope.setTitle();
        // console.log($scope.info);
      };

      $scope.setTitle = function() {
        if(type === "ca_info") {
          $scope.title = languageModule.getString("CA CERTIFICATE");
        } else if(type === "client_info") {
          $scope.title = languageModule.getString("CLIENT CERTIFICATE");
        } else if(type === "client_key_info") {
          $scope.title = languageModule.getString("CLIENT KEY");
        }
      };

      $scope.setType = function() {
        if(type === "ca_info") {
          $scope.type = 0;
        } else if(type === "client_info") {
          $scope.type = 1;
        } else if(type === "client_key_info") {
          $scope.type = 2;
        }
      };

      $scope.getInfo = function() {
        var date = new Date();
        var timestamp = date.getTime() + date.getMilliseconds();
        var rand = Math.floor(Math.random() *10000) +1;
        var url = "network/security/get_nac_certification_info";
        var param = {
          "nac_info": {
            "type": $scope.type
          }
        }

        httpModule.put(url + "?" + timestamp + rand, param)
        .then(function(response) {
          var info = response.data.data.nac_info;
          $scope.info = info;
          // console.log($scope.info);
        })
        .then(function(error) {
          // console.log(error);
        });
      };

      $scope.close = function () {
        $modalInstance.dismiss('cancel');
      };

      $scope.initController();
    })
    .controller('nacDeleteCtrl', function($scope, $rootScope, languageModule, $modalInstance, httpModule, type, noticeModal, waitModal, infoModule) {
      var initController = function() {
        $scope.type = type;
        $scope.title = "";
        $scope.contents = languageModule.getString("Deleting a certificate may result in loss of network connectivity.\nWould you like to continue?");
        $scope.setTitle();
        $scope.setType();
      }

      $scope.setTitle = function() {
        if($scope.type === "ca_del") {
          $scope.title = languageModule.getString("CA CERTIFICATE");
        } else if($scope.type === "client_del") {
          $scope.title = languageModule.getString("CLIENT CERTIFICATE");
        } else if($scope.type === "client_key_del") {
          $scope.title = languageModule.getString("CLIENT KEY");
        }
      };

      $scope.setType = function() {
        if(type === "ca_del") {
          $scope.type = 0;
        } else if(type === "client_del") {
          $scope.type = 1;
        } else if(type === "client_key_del") {
          $scope.type = 2;
        }
      };
      
      $scope.ok = function() {
        if(infoModule.getStatus() === 1){
          waitModal.show();
          
          var date = new Date();
          var timestamp = date.getTime() + date.getMilliseconds();
          var rand = Math.floor(Math.random() *10000) +1;
          var url = "network/security/delete_nac_certification";
          var param = {
            "nac_delete": {
              "type": $scope.type
            }
          }

          httpModule.put(url + "?" + timestamp + rand, param)
          .then(function(response) {
            setTimeout(function() {
              waitModal.hide();
              
              if(response.data.status === 500) {
                noticeModal.show("ERROR", "File delete failed.", "sm");
              } else {
                $rootScope.$broadcast('nacDeleteComplete', {
                  type: $scope.type
                });
                $scope.close();
                noticeModal.show("NOTICE", "The file has been successfully deleted.", "md");
              }
            }, 1000);
          })
          .then(function(error) {
            // console.log(error);
          });
        } else {
          if(infoModule.getStatus() === 5 || infoModule.getStatus() === 3 || infoModule.getStatus() === 4){
            noticeModal.show("NOTICE", "DVR is not live mode.");
          } else {
            noticeModal.show("NOTICE", "NVR setup is being configured by local administrator.!");
          }
        }
      };

      $scope.close = function () {
        $modalInstance.dismiss('cancel');
      };
      
      initController();
    })
    ;
