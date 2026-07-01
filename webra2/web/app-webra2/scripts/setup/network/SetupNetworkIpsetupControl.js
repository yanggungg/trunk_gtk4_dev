'use strict';

angular.module('webra.setup.network.ipsetup',[
    'webra.module.http',
    'webra.module.validate',
    'webra.module.language',
    'webra.module.ip',
		'webra.module.info',
		'webra.widget.alarm'
  ])
  .controller('SetupNetworkIpSetupCtrl',
    function ($scope, $rootScope, $sce, httpModule, languageModule, infoModule, $modal, ipModule, validateModule , capacityModule) {
      var _options_max_tx_speed_640 = [
        {"val": 32, "label": "256 Kbps"},
        {"val": 64, "label": "512 Kbps"},
        {"val": 128, "label": "1 Mbps"},
        {"val": 256, "label": "2 Mbps"},
        {"val": 512, "label": "4 Mbps"},
        {"val": 1024, "label": "8 Mbps"},
        {"val": 2048, "label": "16 Mbps"},
        {"val": 4096, "label": "32 Mbps"},
        {"val": 8192, "label": "64 Mbps"},
        {"val": 16384, "label": "128 Mbps"},
        {"val": 32768, "label": "256 Mbps"},
        {"val": 65536, "label": "512 Mbps"},
        {"val": 0, "label": "MAX"}
      ]

      var _options_max_tx_speed_128 = [
        {"val": 32, "label": "256 Kbps"},
        {"val": 64, "label": "512 Kbps"},
        {"val": 128, "label": "1 Mbps"},
        {"val": 256, "label": "2 Mbps"},
        {"val": 512, "label": "4 Mbps"},
        {"val": 1024, "label": "8 Mbps"},
        {"val": 2048, "label": "16 Mbps"},
        {"val": 4096, "label": "32 Mbps"},
        {"val": 8192, "label": "64 Mbps"},
        {"val": 0, "label": "MAX"}
      ]

      var _options_max_tx_speed_64 = [
        {"val": 32, "label": "256 Kbps"},
        {"val": 64, "label": "512 Kbps"},
        {"val": 128, "label": "1 Mbps"},
        {"val": 256, "label": "2 Mbps"},
        {"val": 512, "label": "4 Mbps"},
        {"val": 1024, "label": "8 Mbps"},
        {"val": 2048, "label": "16 Mbps"},
        {"val": 4096, "label": "32 Mbps"},
        {"val": 8192, "label": "MAX"},
      ]

			var max_length_of_ipv6 = 4;

			$scope.ipv6Addr = [
				$scope.ipv6_addr0,
				$scope.ipv6_addr1,
				$scope.ipv6_addr2,
				$scope.ipv6_addr3
			];

			$scope.ipv6prefix = [
				$scope.ipv6_prefix0,
				$scope.ipv6_prefix1,
				$scope.ipv6_prefix2,
				$scope.ipv6_prefix3
			];


      $scope.interval_checkport = false;
      $scope.options_max_tx_speed = _options_max_tx_speed_64;

      $scope.initController = function(data) {
        //update_ip_uintToString();
        check_mode(data.openmode.get_mode.mode);
        update_check_port(data.check_port.upnp_status, data.check_port.is_conflict);

        infoModule.getModelName().indexOf("M4") >= 0 && infoModule.getModelName().indexOf("IPX") >= 0 ? $scope.options_max_tx_speed = _options_max_tx_speed_128
          : infoModule.getModelName().indexOf("P5") >= 0 && infoModule.getModelName().indexOf("IPX") >= 0 ? $scope.options_max_tx_speed = _options_max_tx_speed_128
          : infoModule.getModelName().indexOf("M5") >= 0 && infoModule.getModelName().indexOf("IPX") >= 0 ? $scope.options_max_tx_speed = _options_max_tx_speed_128
          : infoModule.getModelName().indexOf("P4") >= 0 && infoModule.getModelName().indexOf("IPX") >= 0 ? $scope.options_max_tx_speed = _options_max_tx_speed_640
          : infoModule.getModelName().indexOf("L4") >= 0 && infoModule.getModelName().indexOf("IPX") >= 0 ? $scope.options_max_tx_speed = _options_max_tx_speed_640
          : $scope.options_max_tx_speed = _options_max_tx_speed_64

        if(!infoModule.getAgrPolicy()) $rootScope.$broadcast('setup:check:agr_policy');

        $scope.make_pool_data();

        $scope.pageInit($scope.data);

      };

      $scope.make_pool_data = function(mode) {
        // console.log(data.data.lan2.pool_end);
        var pool_start = $scope.data.data.lan2.pool_start.split(".");
        var pool_end = $scope.data.data.lan2.pool_end.split(".");
        $scope.pool_start1 = "";
        $scope.pool_start2 = parseInt(pool_start[pool_start.length-1]);
        $scope.pool_end1 = "";
        $scope.pool_end2 = parseInt(pool_end[pool_end.length-1]);

        for(var i = 0; i < (pool_start.length-1); i++) {
          $scope.pool_start1 += ( pool_start[i] + "." );
          $scope.pool_end1 += ( pool_end[i] + "." );
        }

        if($scope.pool_start2 < 2) {
          $scope.pool_start2 = 2;
        }
        if($scope.pool_end2 < 2) {
          $scope.pool_end2 = 254;
        }
      };
      
			$scope.addDataToIPaddr = function(param_ipv6_address) {
				var isDataAdded=false;
				var cnt=0;

				if(validateModule.ipv6(param_ipv6_address)){
					$scope.$emit('setup:validate', false, "");
				} else {
					$scope.$emit('setup:validate', true, "Incorrect IP Address. ");
					return false;
				}

				for(var i=0; i <max_length_of_ipv6; i++) {
					$scope.ipv6Addr[i]=param_ipv6_address;
					isDataAdded=true;
				}

				//if(isDataAdded) { return true; }
				//else {return false;}
			}

			$scope.addDataToprefix = function(param_ipv6_address,param_ipv6_prefix) {
				var isDataAdded=false;
				var cnt=0;

				if(param_ipv6_prefix<0 || param_ipv6_prefix>128 || isNaN(parseInt(param_ipv6_prefix))){
					$scope.$emit('setup:validate', true, "Incorrect IPv6 prefix");
				} else {
					$scope.$emit('setup:validate', false, "");
				}

				for(var i=0; i <max_length_of_ipv6; i++) {
					$scope.ipv6prefix[i]=param_ipv6_prefix;
					isDataAdded=true;
				}

				if(param_ipv6_address)
				{
					param_ipv6_prefix=64;
				}
				//if(isDataAdded) { return true; }
				//else {return false;}
			}


			$scope.$on('setup:get:data', function(event, data) {
				$scope.initController(data);
			});

			$scope.$on('$locationChangeStart', function(event) {
				clearInterval($scope.interval_checkport);
				$scope.interval_checkport = false;
			});


			String.prototype.replaceAt = function(index, character,str) {
    		return str.substr(0, index) + character + str.substr(index+character.length);
			}

      /*var update_ip_uintToString = function() {
        $scope.data.data.ipv4.ipaddr = ipModule.uintToString($scope.data.data.ipv4.ipaddr);
        $scope.data.data.ipv4.gateway = ipModule.uintToString($scope.data.data.ipv4.gateway);
        $scope.data.data.ipv4.subnet = ipModule.uintToString($scope.data.data.ipv4.subnet);
        $scope.data.data.ipv4.dns1 = ipModule.uintToString($scope.data.data.ipv4.dns1);
        $scope.data.data.ipv4.dns2 = ipModule.uintToString($scope.data.data.ipv4.dns2);
      };*/

      $scope.update_ip_stringToUint = function() {
        /*$scope.data.data.ipv4.ipaddr = ipModule.stringToUint($scope.data.data.ipv4.ipaddr);
        $scope.data.data.ipv4.gateway = ipModule.stringToUint($scope.data.data.ipv4.gateway);
        $scope.data.data.ipv4.subnet = ipModule.stringToUint($scope.data.data.ipv4.subnet);
        $scope.data.data.ipv4.dns1 = ipModule.stringToUint($scope.data.data.ipv4.dns1);
        $scope.data.data.ipv4.dns2 = ipModule.stringToUint($scope.data.data.ipv4.dns2);
				$scope.data.data.ipv6.gateway = ipModule.stringToUint($scope.data.data.ipv6.gateway);*/

        if(validateModule.ip($scope.data.data.ipv4.ipaddr)){
          $scope.$emit('setup:validate', true, "Incorrect IP Address. ");
        } else if(validateModule.ip($scope.data.data.ipv4.gateway)){
          $scope.$emit('setup:validate', true, "Incorrect Gateway");
        } else if(validateModule.ip($scope.data.data.ipv4.subnet)){
          $scope.$emit('setup:validate', true, "Incorrect Subnet Mask");
        } else if(validateModule.ip($scope.data.data.ipv4.dns1)){
          $scope.$emit('setup:validate', true, "Incorrect 1ST DNS");
        } else if(validateModule.ip($scope.data.data.ipv4.dns2)){
          $scope.$emit('setup:validate', true, "Incorrect 2ND DNS");
        } else if(!validateModule.ipv6($scope.data.data.ipv6.gateway)){
					$scope.$emit('setup:validate', true, "Incorrect Gateway. ");
				} else {
          $scope.$emit('setup:validate', false, "");
				}
      };


      $scope.changedValuePort = function(){
        if($scope.data.webport == $scope.data.rtspport){
          $scope.$emit('setup:validate', true, "HTTP RTSP port is same.");
          return;
        } else {
          $scope.$emit('setup:validate', false, "");
        }

        if( validateModule.ipsetup_port("rtsp", $scope.data.rtspport) ){
          $scope.$emit('setup:validate', false, "");
        } else {
          $scope.$emit('setup:validate', true, "Port Number Must Be 554 Or\nlarge Than 1024.");
          return;
        }

        if( validateModule.ipsetup_port("http", $scope.data.webport) ){
          $scope.$emit('setup:validate', false, "");
        } else {
          $scope.$emit('setup:validate', true, "Port Number Must Be 80 Or\nlarge Than 1024.");
          return;
        }

      };

      $scope.changeLan2Addr = function() {
        if(validateModule.ip($scope.data.data.lan2.ipaddr)) {
          $scope.$emit('setup:validate', true, "Incorrect IP Address. ");
        } else {
          $scope.$emit('setup:validate', false, "");

          var split_addr = $scope.data.data.lan2.ipaddr.split(".");
          var temp_addr = "";

          for(var i = 0; i < (split_addr.length - 1); i++) {
            temp_addr += ( split_addr[i] + "." );
          }

          $scope.pool_start1 = $scope.pool_end1 = temp_addr;
        }
      };

      $scope.renew_ip = function() {
        var params = {};
        var option = "";
        var url = "network/ipsetup/renew_ip";

        httpModule.put(url, params)
          .then(success_event, failed_event);

        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: 'views/modal/notice.html',
          controller: 'NoticeRenewIP',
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

			$scope.ipv4onoff = function() {
				if(!$scope.data.data.ipv4.dhcpon){
					var modalInstance = $modal.open({
						animation: $scope.animationsEnabled,
						templateUrl: 'views/modal/notice.html',
						controller: 'NoticeDhcpOnOffController',
						// size : size,
						backdrop : 'static',
						keyboard : false
					});

					modalInstance.result.then(function () {
						// $scope.selected = selectedItem;
					}, function () {
						$log.info('Modal dismissed at: ' + new Date());
					});
				}
			};

    	$scope.ipv6onoff = function() {
				if($scope.data.data.ipv6.using!=2){
					var modalInstance = $modal.open({
						animation: $scope.animationsEnabled,
						templateUrl: 'views/modal/notice.html',
						controller: 'NoticeDhcpOnOffController',
						// size : size,
						backdrop : 'static',
						keyboard : false
					});

					modalInstance.result.then(function () {
						// $scope.selected = selectedItem;
					}, function () {
						$log.info('Modal dismissed at: ' + new Date());
					});
				}
      };

      // typedef enum _WEBRA_IPSETUP_BTN_TYPE_E {
      //   WEBRA_WEB_AUTO_PORT = 0,
      //   WEBRA_RTSP_AUTO_PORT,
      //   WEBRA_WEB_REMOVE_PORT,
      //   WEBRA_RTSP_REMOVE_PORT,
      //   WEBRA_CHECK_PORT,
      //   WEBRA_RTSP_RENEW_IP
      // } WEBRA_IPSETUP_BTN_TYPE;
      $scope.auto_port_forward = function(type) {
        var params = {};
        var option = "";
        var url = "network/ipsetup/auto_port_forward";
        if(type == 'web'){
          params = {
            "auto_port_forward" : {
              "type" : 0,
              "rtsp_port" : $scope.data.rtspport,
              "web_port" : $scope.data.webport
            }
          };
        } else if(type == 'rtsp') {
          params = {
            "auto_port_forward" : {
              "type" : 1,
              "rtsp_port" : $scope.data.rtspport,
              "web_port" : $scope.data.webport
            }
          };
        }

        httpModule.put(url, params)
          .then(success_event, failed_event);

        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: 'views/modal/notice.html',
          controller: 'NoticePortForwarding',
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

      $scope.remove_port = function(type) {
        var params = {};
        var option = "";
        var url = "network/ipsetup/remove_port_forward";
        if(type == 'web'){
          params = {
            "remove_port_forward" : {
              "type" : 2,
              "rtsp_port" : $scope.data.rtspport,
              "web_port" : $scope.data.webport
            }
          };
        } else if(type == 'rtsp') {
          params = {
            "remove_port_forward" : {
              "type" : 3,
              "rtsp_port" : $scope.data.rtspport,
              "web_port" : $scope.data.webport
            }
          };
        }

        httpModule.put(url, params)
          .then(success_event, failed_event);

        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: 'views/modal/notice.html',
          controller: 'NoticePortForwarding',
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

      var success_event = function(data) {
      };

      var failed_event = function(data) {
      };

      $scope.confirm_conflict = function() {
        var params = {};
        var option = "";
        var url = "network/ipsetup/confirm_conflict";

        httpModule.put(url, params)
          .then(update_check_port, failed_event);
      }

      $scope.port_check = function() {
        var params = {};
        var option = "";
        var url = "network/ipsetup/check_port";

        httpModule.put(url, params)
          .then(update_check_port, function(){
            if($scope.interval_checkport == false) {
              $scope.interval_checkport = setInterval(function(){
                $scope.port_check();
              }, 3000);
            }
          });
      };

      $scope.make_set_data = function() {
        $scope.data.data.lan2.pool_start = ($scope.pool_start1 + $scope.pool_start2);
        $scope.data.data.lan2.pool_end = ($scope.pool_end1 + $scope.pool_end2);
      };

      $scope.isChanged = function() {
        // $scope.make_set_data();
        
        return !angular.equals($scope.orig_data, $scope.data);
      };

      var check_mode = function(mode) {
        if(mode == 2) {
          $scope.lang_lan1_v4 = "LAN1v4";
          $scope.lang_lan1_v6 = "LAN1v6";
        } else {
          $scope.lang_lan1_v4 = "IPv4";
          $scope.lang_lan1_v6 = "IPv6";
        }
      }

      var update_check_port = function(data, param_is_conflict) {
        var check_data = (typeof data === 'number');

        var port_status;
        var is_conflict = false;

        if(check_data) {
          port_status = data;
          is_conflict = param_is_conflict;
        }
				else {
          if(typeof data.data.data.check_port.upnp_status === 'boolean') {
            data.data.data.check_port.upnp_status = data.data.data.check_port.upnp_status == true ? 1:0;
          }

          if(typeof data.data.data.check_port.is_conflict === 'boolean') {
            data.data.data.check_port.is_conflict = data.data.data.check_port.is_conflict == true ? 1:0;
          }

          port_status = data.data.data.check_port.upnp_status;
          is_conflict = data.data.data.check_port.is_conflict;

          $scope.data.check_port.upnp_status = port_status;
          $scope.data.check_port.is_conflict = is_conflict;
        }

        if($scope.interval_checkport == false) {
          $scope.interval_checkport = setInterval(function(){
            $scope.port_check();
          }, 3000);
        }

        if(is_conflict) {
          $scope.port_status = "Port conflict";
          return "Port conflict";
        } else {
          switch(port_status){
            case 1:
              $scope.port_status = "Success";
              return "Success";
              break;
            case 3:
              $scope.port_status = "Not connected to the network.";
              return "Not connected to the network.";
              break;
            case 4:
              $scope.port_status = "The router does not support UPNP.";
              return "The router does not support UPNP.";
              break;
            case 5:
              $scope.port_status = "Failed to update port";
              return "Failed to update port";
              break;
            case 6:
              $scope.port_status = "Stopped";
              break;
            default :
              $scope.port_status = "Port conflict";
              return "Port conflict";
              break;
          }
        }
      };
    })
  .controller('NoticeDhcpOnOffController',
    function ($scope, $modalInstance) {
      $scope.dt = "";

      $scope.alert_msg = 'Incase setting is done as DHCP,\nthe cameras could be reconnected if IP is changed\nwhile activation.\nFor safe use, static IP is recommended.';

      $scope.ok = function () {
        $modalInstance.close($scope.dt);
      };

    })
	.controller('NoticeIPv6OnOffController',
	    function ($scope, $modalInstance) {
	      $scope.dt = "";

	      $scope.alert_msg = 'Incase setting is done as IPv6,\nthe cameras could be reconnected if IP is changed\nwhile activation.\nFor safe use, static IP is recommended.';

	      $scope.ok = function () {
	        $modalInstance.close($scope.dt);
	      };

	    })
  .controller('NoticeRenewIP',
    function ($scope, $modalInstance, languageModule) {
      $scope.dt = "";

      $scope.alert_msg = languageModule.getString('Network server is restarting.\nPlease wait...');
      $scope.disabled_ok_btn = true;

      setTimeout(function(){
        $scope.$apply(function() {
          $scope.disabled_ok_btn = false;
        });
      },30000);

      $scope.ok = function () {
        scmModule.unregist("IRET_SCM_DHCP_RENEW", $scope.ok);
        $scope.disabled_ok_btn = false;
        $modalInstance.close($scope.dt);
      };


      scmModule.regist("IRET_SCM_DHCP_RENEW", $scope.ok);
    })

  .controller('NoticePortForwarding',
    function ($scope, $modalInstance, languageModule) {
      $scope.dt = "";

      $scope.alert_msg = 'Please Wait...';
      $scope.disabled_ok_btn = true;

      $scope.scmRegRtspCallback = function(data) {
        $scope.alert_msg = languageModule.upnp_errorCode(data.result, true);
        $scope.disabled_ok_btn = false;
      };

      $scope.scmRegWebCallback = function(data) {
        $scope.alert_msg = languageModule.upnp_errorCode(data.result, true);
        $scope.disabled_ok_btn = false;
      };

      $scope.scmRmvRtspCallback = function(data) {
        $scope.alert_msg = languageModule.upnp_errorCode(data.result, false);
        $scope.disabled_ok_btn = false;
      };

      $scope.scmRmvWebCallback = function(data) {
        $scope.alert_msg = languageModule.upnp_errorCode(data.result, false);
        $scope.disabled_ok_btn = false;
      };

      scmModule.regist("IRET_SCM_REG_RTSP", $scope.scmRegRtspCallback);
      scmModule.regist("IRET_SCM_REG_WEB", $scope.scmRegWebCallback);
      scmModule.regist("IRET_SCM_RMV_RTSP", $scope.scmRmvRtspCallback);
      scmModule.regist("IRET_SCM_RMV_WEB", $scope.scmRmvWebCallback);

      $scope.ok = function () {
        scmModule.unregist("IRET_SCM_REG_RTSP", $scope.scmRegRtspCallback);
        scmModule.unregist("IRET_SCM_REG_WEB", $scope.scmRegWebCallback);
        scmModule.unregist("IRET_SCM_RMV_RTSP", $scope.scmRmvRtspCallback);
        scmModule.unregist("IRET_SCM_RMV_WEB", $scope.scmRmvWebCallback);
        $scope.disabled_ok_btn = false;
        $modalInstance.close($scope.dt);
      };

    });
