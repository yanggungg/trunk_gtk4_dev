'use strict';

angular.module('webra.setup.system.license', [
      'webra.module.scm',
      'webra.module.time'
    ])
    .controller('SetupSystemLicenseCtrl', function($rootScope, $scope, infoModule, $modal, $log, httpModule, validateModule, confirmModal, $http, timeModule1, languageModule, noticeModal) {
        $scope.$on('setup:get:data', function(event, data) {
            $scope.initController(data);
        });

        $scope.license_data = {};
        $scope.chs = new Array();
        var _max_count_license = 16;

        var _convert_acquired_date = function(timestamp) {
          var current_date = new timeModule1(timestamp);
          var acquired_month = current_date.localMonth() + 1;
          var acquired_day = current_date.localDate();
          var acquired_year = current_date.localYear();
          var acquired_date = "";
    
          if(acquired_month/10 < 1)
            acquired_month = "0" + acquired_month;
          if(acquired_day/10 < 1)
            acquired_day = "0" + acquired_day;

          switch($scope.data.dateform) {
            case 0:
              acquired_date = acquired_year + "/" + acquired_month + "/" + acquired_day;
              break;
            case 1:
              acquired_date = acquired_month + "/" + acquired_day + "/" + acquired_year;
              break;
            case 2:
              acquired_date = acquired_day + "/" + acquired_month + "/" + acquired_year;
              break;
          }
          // acquired_date = acquired_year + "/" + acquired_month + "/" + acquired_day;
          return acquired_date;
        };


        $scope.initController = function(data) {
          // console.log("init View Controller - System license");
          $scope.data = data;
          $scope.chs = [];
          for(var i = 0; i < infoModule.getMaxChannel(); i++) {
            $scope.chs.push({
              title: infoModule.getCameraTitle()["name"+i],
              camera_status: infoModule.camera_status[i],
              // license_name: $scope.getLicenseStatus(infoModule.camera_status[i]),
              // acquired_date: $scope.getLicenseStatus(infoModule.camera_status[i]),
              license_name: $scope.data.cam_license_data[i].key_count == 0 ? $scope.getLicenseStatus(infoModule.camera_status[i]) : $scope.get_cam_license_name(i),
              acquired_date: $scope.data.cam_license_data[i].key_count == 0 ? $scope.getLicenseStatus(infoModule.camera_status[i]) : $scope.get_cam_license_acquired_date(i),
              swver: $scope.data.license_data.caminfo[i].swver,
              // hwver: $scope.getLicenseStatus(infoModule.camera_status[i]),
              macaddr: $scope.data.license_data.caminfo[i].mac,
              modelName: $scope.data.license_data.caminfo[i].name
            });
          }
          
          if(($scope.license_data.name = "-" || $scope.license_data.name == undefined) && $scope.data.license_data.key_count == 0) {
            $scope.license_data.name = "-";
            $scope.license_data.acquired_date = "-";
          } else if(($scope.license_data.name = "-" || $scope.license_data.name == undefined) && $scope.data.license_data.key_count == 1) {
            $scope.license_data.name = $scope.data.license_data[0].name;
            $scope.license_data.acquired_date = _convert_acquired_date($scope.data.license_data[0].acquired_date);
          } else {
            $scope.license_data.name = $scope.data.license_data[0].name;
            for(var i = 1; i < $scope.data.license_data.key_count; i++) {
              $scope.license_data.name += (", " + $scope.data.license_data[i].name);
            }
            $scope.license_data.acquired_date = _convert_acquired_date($scope.data.license_data[$scope.data.license_data.key_count-1].acquired_date);
          }

          // for(var i = 0; i < infoModule.getMaxChannel(); i++) {

          // }

          $rootScope.$on('license/server', function(event, data) {
            var license_data = data.data.nvr;
            var cam_license_data = data.data.cam;
            
            if($scope.data.license_data.key_count < license_data.key_count) {
              $scope.license_data.name = "";
              
              for(var i = $scope.data.license_data.key_count; i < license_data.key_count; i++) {
                $scope.data.license_data[i] = license_data[i];
                
                $scope.license_data.acquired_date = _convert_acquired_date(license_data[i].acquired_date);
  
                $scope.license_data.name == "" ? 
                  $scope.license_data.name = license_data[i].name
                : $scope.license_data.name += (', ' + license_data[i].name);
                
                $scope.data.license_data.key_count++;
              }
            } else if($scope.data.license_data.key_count > license_data.key_count) {
              $scope.data.license_data = license_data;
  
              $scope.license_data.acquired_date = _convert_acquired_date(license_data[license_data.key_count-1].acquired_date);
              $scope.license_data.name = license_data[0].name;
  
              if(license_data.key_count > 1) {
                for(var i = 1; i < license_data.key_count; i++) {
                  $scope.license_data.name += (', ' + license_data[i].name);
                }
              }
  
              $scope.data.license_data.key_count = license_data.key_count;
            }
  
            for(var ch = 0; ch < infoModule.getMaxChannel(); ch ++) {
              if($scope.data.cam_license_data[ch].key_count < cam_license_data[ch].key_count) {
                $scope.chs[ch].license_name = "";
                $scope.data.cam_license_data[ch] = cam_license_data[ch];

                for(var i = 0; i < cam_license_data[ch].key_count; i++) {
  
                  $scope.chs[ch].acquired_date = _convert_acquired_date(cam_license_data[ch][cam_license_data[ch].key_count-1].acquired_date);
  
                  $scope.chs[ch].license_name == "" ?
                    $scope.chs[ch].license_name = cam_license_data[ch][i].name
                  : $scope.chs[ch].license_name += (', ' + cam_license_data[ch][i].name);

                  // if($scope.chs[ch].license_name == '-' || $scope.chs[ch].license_name == undefined) {
                  //   $scope.chs[ch].license_name = cam_license_data[ch][i].name;
                  // } else {
                  //   $scope.chs[ch].license_name += (', ' + cam_license_data[ch][i].name);
                  // }
                }
  
                // $scope.data.cam_license_data[ch].key_count == cam_license_data[ch].key_count;
              } else if($scope.data.cam_license_data[ch].key_count > cam_license_data[ch].key_count) {
                $scope.data.cam_license_data[ch] = cam_license_data[ch];
  
                $scope.chs[ch].acquired_date = _convert_acquired_date(cam_license_data[ch][cam_license_data[ch].key_count-1].acquired_date);
                $scope.chs[ch].license_name = cam_license_data[ch][0].name;
  
                if(cam_license_data[ch].key_count > 1) {
                  for(var i = 1; i < cam_license_data[ch].key_count; i++) {
                    $scope.chs[ch].license_name += (', ' + cam_license_data[ch][i].name);
                  }
                }
  
                $scope.data.cam_license_data[ch].key_count = cam_license_data[ch].key_count;
              }
            }
            
          });

          $scope.pageInit($scope.data);
        };
        
        $scope.alert = {
          type: 'danger',
          msg: 'message',
          show: false
        };
        
        $scope.macaddr = infoModule.macaddr;
        
        $scope.getLicenseStatus = function(camera_status) {
          switch(camera_status) {
            case 0:
              return "-";
              break;
            case 1:
            case 2:
              return "N/A";
              break;
            default:
              return "N/A";
              break;
          }
        }

        $scope.get_cam_license_name = function(channel) {
          var key_count = $scope.data.cam_license_data[channel].key_count;
          var license_name = "";

          if(key_count == 1) {
            license_name = $scope.data.cam_license_data[channel][0].name;
          } else {
            for(var i = 0; i < key_count; i++) {
              i == 0 ? license_name = $scope.data.cam_license_data[channel][0].name : license_name += (', ' + $scope.data.cam_license_data[channel][i].name);
            }
          }

          return license_name;
        }

        $scope.get_cam_license_acquired_date = function(channel) {
          var key_count = $scope.data.cam_license_data[channel].key_count;
          var acquired_date = "";

          acquired_date = _convert_acquired_date($scope.data.cam_license_data[channel][key_count-1].acquired_date);

          return acquired_date;
        }

        var init_modal = function(url, ctrl, size, channel) {
          var modalInstance = $modal.open({
            animation: $scope.animationsEnabled,
            templateUrl: url,
            scope: $scope,
            controller: ctrl,
            size : size,
            backdrop : 'static',
            keyboard : true,
            resolve: {
              channel: function () {
                return channel;
              }
            }
          });
    
          return modalInstance;
        };

        $scope.modal_open = function (name, channel) {
          var modalInstance;
          switch(name) {
            case 'license_device_info':
              modalInstance = init_modal('views/modal/license_device_info.html', 'LicenseInfoCtrl', 'lg');
              break;
            case 'nvr_license_registration':
              modalInstance = init_modal('views/modal/license_registration.html', 'NvrLicenseRegiCtrl', 'md');
              break;
            case 'cam_license_registration':
              modalInstance = init_modal('views/modal/license_registration.html', 'CamLicenseRegiCtrl', 'md', channel);
              break;
            default :
              break;
          }
    
          modalInstance.result.then(function (result) {
            // $scope.license_key = result.license_key;
          }, function () {
            $log.info('Modal dismissed at: ' + new Date());
          });
        };

        $scope.decoding_license_key = function(type, channel) {

          if($scope.data.license_data.license_key == undefined || $scope.data.license_data.license_key == "") {
            noticeModal.show("ERROR", languageModule.getString("Please input a license key."), "sm");
            return;
          }

          if(validateModule.license_key($scope.data.license_data.license_key) == false) {
            noticeModal.show("ERROR", languageModule.getString("Invalid license key."));
            return;
          }

          if(channel == undefined) {
            for(var i = 0; i < $scope.data.license_data.key_count; i++) {
              if($scope.data.license_data[i].license_key == $scope.data.license_data.license_key) {
                // $scope.alert_msg = languageModule.getString("It is already registered license.\n(License : %s)", $scope.data.license_data[i].name);
                noticeModal.show("ERROR", languageModule.getString("It is already registered license.\n(License : ") + $scope.data.license_data[i].name + ")", "md");
                return;
              }
            }
          } else {
            for(var i = 0; i < $scope.data.cam_license_data[channel].key_count; i++) {
              if($scope.data.cam_license_data[channel][i].license_key == $scope.data.license_data.license_key) {
                noticeModal.show("ERROR", languageModule.getString("It is already registered license.\n(License : ") + $scope.data.cam_license_data[channel][i].name + ")", "md");
                return;
              }
            }
          }

          var params = {};
          var url = "system/license/decoding_license_key";
          var timestamp = new Date().getTime() + new Date().getMilliseconds();
          var rand = Math.floor(Math.random() * 10000) + 1;
          params = {
            "decoding_license_key": {
              // "license_key": "PGUUA-F4HMT-EQ4W5-NQBW2-JYPRQ-4Q7KA"
              channel: type == 'nvr' ? -1 : channel,
              license_key: $scope.data.license_data.license_key
            }
          };

          httpModule.put(url + "?" + timestamp + rand, params)
            .then(success_decoding, failed_decoding);

          var modalInstance = $modal.open({
            animation: $scope.animationsEnabled,
            templateUrl: 'views/modal/notice.html',
            controller: 'NoticeDecodingLicenseKey',
            backdrop: 'static',
            size: 'sm',
            keyboard: false
          });

          modalInstance.result.then(function(result) {
            $scope.result = result;
          }, function() {
            $log.info('Modal dismissed at: ' + new Date());
          });
        }

        var success_decoding = function(data) {
          console.log("success");
          var decoding_license_data = data.data.data.decoding_license_key;
          var decoding_result = decoding_license_data.decoding_result;
          var channel = decoding_license_data.channel;
          var license_cnt = 0;

          channel < 0 ? license_cnt = $scope.data.license_data.key_count
                      : license_cnt = $scope.data.cam_license_data[channel].key_count;
          
          if(decoding_result == 0) {
            if(_max_count_license < license_cnt) {
              noticeModal.show("ERROR", languageModule.getString("You have exceeded the number of licenses you can register.\n(Max number : %d)", _max_count_license), "md");
              return;
            }

            if(channel == -1) {
              // $scope.data.license_list[license_cnt] = {
              //   name: decoding_license_data.name,
              //   acquired_date: _convert_acquired_date(decoding_license_data.acquired_date)
              // }
              $scope.data.license_data[license_cnt] = {
                name: decoding_license_data.name,
                license_key: $scope.data.license_data.license_key,
                acquired_date: decoding_license_data.acquired_date,
                expired_date: 0
              }

              $scope.license_data.name == decoding_license_data.name ? {/*DO NOTHING*/} 
              : $scope.license_data.acquired_date = _convert_acquired_date(decoding_license_data.acquired_date);

              $scope.license_data.name == '-' || $scope.license_data.name == undefined ? $scope.license_data.name = decoding_license_data.name
              : $scope.license_data.name == decoding_license_data.name ? {/*DO NOTHING*/}
              : $scope.license_data.name += (', ' + decoding_license_data.name);
              
              $scope.data.license_data.key_count++;
            } else {

              $scope.data.cam_license_data[channel][license_cnt] = {
                name: decoding_license_data.name,
                license_key: $scope.data.license_data.license_key,
                acquired_date: decoding_license_data.acquired_date,
                expired_date: 0
              }
              
              $scope.chs[channel].license_name == decoding_license_data.name ? {/*DO NOTHING*/} 
              : $scope.chs[channel].acquired_date = _convert_acquired_date(decoding_license_data.acquired_date);

              $scope.chs[channel].license_name == '-' || $scope.license_data.name == undefined ? $scope.chs[channel].license_name = decoding_license_data.name
              : $scope.chs[channel].license_name == decoding_license_data.name ? {/*DO NOTHING*/}
              : $scope.chs[channel].license_name += (', ' + decoding_license_data.name);

              $scope.data.cam_license_data[channel].key_count++;
            }
            
            // $scope.data.license_data = data.data.data.decoding_license_key;
            noticeModal.show("NOTICE", languageModule.getString("ADD LICENSE"));
          } else {
            noticeModal.show("ERROR", languageModule.getString("Invalid license key."));
            $scope.data.license_data.license_key = undefined;
            return;
          }
        };

        var failed_decoding = function(data) {
          console.log("fail");
        };

        $scope.changedLicenseKey = function() {
          // if(validateModule.license_key($scope.data.license_data.license_key) == false) {
            // $scope.alert.msg = "Lowercase English letters, digits 0, 1, 8 are not allowed.";
          //   $scope.alert.show = true;
          //   return false;
          // } else {
          //   $scope.alert.show = false;
          //   return true;
          // }
          var result = $scope.data.license_data.license_key.replace(/0/gi,'O');
          result = result.replace(/1/gi,'I');
          result = result.replace(/8/gi,'B');
          $scope.data.license_data.license_key = result;
        };

        $scope.disabled_ok_btn = function() {
          if($scope.data.license_data.license_key == null || $scope.data.license_data.license_key == "" || $scope.data.license_data.license_key == undefined || $scope.changedLicenseKey() == false) {
            return true;
          } else {
            return false;
          }
        };

        $scope.import_from_server = function() {
          var params = {};
          var url = "system/license/import_from_server";

          httpModule.put(url, params)
            .then(success_import, failed_import);

          var modalInstance = $modal.open({
            animation: $scope.animationsEnabled,
            templateUrl: 'views/modal/notice.html',
            controller: 'ImportFromServer',
            // size : size,
            backdrop : 'static',
            keyboard : false
          });

          modalInstance.result.then(function () {
            // $scope.selected = selectedItem;
          }, function () {
            $log.info('Modal dismissed at: ' + new Date());
          });
        };

        var success_import = function(data) {
          console.log("success");
        };

        var failed_import = function(data) {
          console.log("fail");
        };

        $scope.renew = function() {
          var params = "";
          var url = "/cgi-bin/webra.fcgi?system/license";

          var timestamp = new Date().getTime() + new Date().getMilliseconds();
          var rand = Math.floor(Math.random() * 10000) + 1;
          url = url + "?" + timestamp + rand;

          httpModule.get(url, params)
            .then(success_renew, failed_renew);
        };

        var success_renew = function(data) {
          $scope.initController(data.data.data);
        }

        var failed_renew = function() {
          console.log("fail");
        }

        $scope.info_renew = function() {
          var ChildController = angular.element(document.getElementById('ViewController')).scope();
          var isChanged = $scope.isChanged(ChildController.data);
          var confirm_msg = "All unsaved license information will be initialized.";

          if(isChanged) {
            confirmModal.show(confirm_msg, "md").then(
              function() {
                $scope.renew();
              },
              function() {
                
              }
            );
            return false;
          } else {
            $scope.initController(ChildController.orig_data);
          }
          
        };

        
    })
    .controller('LicenseInfoCtrl', function ($rootScope, $scope, $modalInstance) {
      $scope.close = function() {
        $modalInstance.dismiss('close');
      }

      // $rootScope.$broadcast('Hello', 'Data');
    })

    .controller('NvrLicenseRegiCtrl', function ($scope, $modalInstance) {
      $scope.ok = function() {
        var type = "nvr";
        // if(!$scope.changedLicenseKey()) return;
        $scope.decoding_license_key(type);
        $modalInstance.dismiss('close');
      }
      $scope.close = function() {
        $modalInstance.dismiss('close');
      }
    })

    .controller('CamLicenseRegiCtrl', function ($scope, $modalInstance, channel) {
      $scope.ok = function() {
        var type = "cam";
        // if(!$scope.changedLicenseKey()) return;
        $scope.decoding_license_key(type, channel);
        $modalInstance.dismiss('close');
      };
      $scope.close = function() {
        $modalInstance.dismiss('close');
      };
    })
    
    .controller('NoticeDecodingLicenseKey', function ($scope, $modalInstance) {
      // if($scope.data.name == "") {
      //   $scope.alert_msg = "Invalid key.";
      // } else {
      //   $scope.alert_msg = "License added.";
      // }
      // $scope.alert_msg = "success";
      // $scope.ok = function() {
        setTimeout(function(){
          $modalInstance.dismiss('close');
        }, 0);
      // };
    })
    
    .controller('ImportFromServer', function ($rootScope, $scope, $modalInstance, languageModule) {
      var scm_status = false;

      $scope.alert_msg = languageModule.getString('Getting license from server...');
      $scope.disabled_ok_btn = true;

      setTimeout(function(){
        $scope.$apply(function() {
          if(!scm_status) {
            $scope.alert_msg = languageModule.getString("We did not receive a response due to network problem. Please refresh and try again."); 
            $scope.disabled_ok_btn = false;
          }
        });
      },30000);

      $scope.ok = function(data) {
        $modalInstance.dismiss('close');
      };
      
      $scope.scmRegImportCallback = function(data) {
        var result = data.result;

        scmModule.unregist("IRET_COMPLETED_GETTING_LICENSE", $scope.scmRegImportCallback);
        if(result == 0) {
          $scope.alert_msg = languageModule.getString('Complete!');
          $rootScope.$broadcast('license/server', data);
        } else {
          $scope.alert_msg = languageModule.getString("It can't connect license server.");
        }
        $scope.disabled_ok_btn = false;
        scm_status = true;
      }

      scmModule.regist("IRET_COMPLETED_GETTING_LICENSE", $scope.scmRegImportCallback);
    });