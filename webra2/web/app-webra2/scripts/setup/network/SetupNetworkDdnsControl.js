'use strict';

angular.module('webra.setup.network.ddns',[
    'webra.module.http',
    'webra.module.language'
  ])
  .controller('SetupNetworkDdnsCtrl', function ($scope, httpModule, $modal, infoModule, notificationWidget, $rootScope , new_api_url, languageModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      //console.log("init View Controller - Network DDNS");

      $scope.isDayou = ( infoModule.vendor == "DAYOU" );
      $scope.previousHostname = $scope.data.hostname;
      $scope.checkerstatus ;

      if ( infoModule.vendor == "SEQURINET" ){
        $scope.p2p_settings_lang = languageModule.getString("SEQURINET SETTING");
        $scope.p2p_lang = languageModule.getString("SEQURINET");
      }else{
        $scope.p2p_settings_lang = languageModule.getString("P2P SETTINGS");
        $scope.p2p_lang = languageModule.getString("P2P");
      }

      $scope.update_server();
      //$scope.get_network_unimo_checker_status();

      if($scope.isDayou){
        $scope.unimo_status_init($scope.data.unimo_checker_status);
      }
      $scope.pageInit($scope.data);
    };

    $scope.unimo_status_init = function(data) {
      console.log("unimo_checker_status_event");
      //console.log(data);
      switch(data.unimo_checker_status){
        case 0:
             $scope.checkerstatus = languageModule.getString("SUCCESS");
         break;
         case 1:
              $scope.checkerstatus = languageModule.getString("INITIALIZING");
          break;
         case 2:
             $scope.checkerstatus = languageModule.getString("INTERNAL ERROR");
         break;
          case 3:
             $scope.checkerstatus = languageModule.getString("NETWORK ERROR");
         break;
          case 4:
             $scope.checkerstatus = languageModule.getString("DATA SEND ERROR");
         break;
          case 5:         // 데이터 수신 오류
             $scope.checkerstatus = languageModule.getString("DATA RECEIVE ERROR");
         break;
          case 6:                       // 실패
             $scope.checkerstatus = languageModule.getString("FAIL");
         break;
          case 7:             // 권한 없음
             $scope.checkerstatus = languageModule.getString("BAD AUTHORITY ERROR");
         break;
          case 8:           // 알수없는 오류
             $scope.checkerstatus = languageModule.getString("UNKNOWN ERROR");
         break;
      }
    };
    $scope.update_server = function() {
      $scope.server_options = new Array();

      for( var i = 0; i < $scope.data.server.count ; i++ ) {
        $scope.data.server["server_" + i].index = i;
        $scope.data.server["server_" + i].value = $scope.data.server["server_" + i].server.toLowerCase();

        //console.log($scope.data.server["server_" + i]);
        $scope.server_options.push($scope.data.server["server_" + i]);
      }

      $scope.server_option_update();
    };

    $scope.server_option_update = function(){
      //console.log($scope.data.ddnssvr);
      for( var i = 0 ; i < $scope.server_options.length ; i++ ) {
        if( $scope.server_options[i].value == $scope.data.ddnssvr ) {
          $scope.on_pwd = !$scope.server_options[i].on_pwd;
          $scope.on_id  = !$scope.server_options[i].on_id;
          $scope.on_nvr = !$scope.server_options[i].on_nvr;
          $scope.on_mac = !$scope.server_options[i].on_mac;

          if( $scope.isDayou ){

            if(  $scope.data.ddnssvr ==  "udrdns.net" ){
              $scope.previousHostname = $scope.data.hostname;
              $scope.data.hostname = $scope.data.mac;
              $scope.on_mac = true;
              //console.log( "yo im in ");
            }else{
              if( $scope.data.hostname != $scope.data.mac )
                $scope.previousHostname = $scope.data.hostname;
              $scope.data.hostname = $scope.previousHostname;
            }

          }
        }
      }
    };

    $scope.ddns_reg_test = function() {
      //console.log("ddns_reg_test");
      var params = {
        "ddns_reg_test" : {
          "ddnssvr" : $scope.data.ddnssvr,
          "hostname" : $scope.data.hostname,
          "username" : $scope.data.username,
          "passwd" : $scope.data.passwd
        }
      };

      var url = "network/setup_ddns/ddns_reg_test";

      httpModule.put(url, params)
        .then(ddns_reg_test_event, failed_event);

      $scope.open_dialog("Please wait...", true, "reg");
    };

    $scope.unimo_manual_reg = function() {

      var params = {
        "unimo_manual_reg" : {
          "unimo_server" : $scope.data.unimo.server,
          "unimo_port" : $scope.data.unimo.port
        }
      };

      var url = "network/setup_ddns/unimo_manual_reg";

      $scope.notice_btn_disable = true;
      $scope.open_dialog("Please wait...", true , "unimostatus");

      httpModule.put(url, params)
      .then(unimo_manual_regtest_event, unimo_manual_regtest_fail);
    };

    $scope.open_dialog = function(string, flag, mode) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: 'views/modal/notice.html',
        controller: 'NetworkNoticeinputField',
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

    $scope.open_dialog = function(string, flag, mode) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: 'views/modal/notice.html',
        controller: 'NetworkNoticeinputField',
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

    $scope.ddns_connection_test = function() {

      if(!$scope.on_id && ($scope.data.username == "" || $scope.data.username == undefined)){
        $scope.open_dialog("User name is empty\nFill and save the user name.", false);
        return;
      }
      if(!$scope.on_pwd && ($scope.data.passwd == "" || $scope.data.passwd == undefined)) {
        $scope.open_dialog("password is empty\nFill and save the password.", false);
        return;
      }

      var params = {
        "ddns_connection_test" : {
          "ddnssvr" : $scope.data.ddnssvr,
          "hostname" : $scope.data.hostname,
          "username" : $scope.data.username,
          "passwd" : $scope.data.passwd
        }
      };

      var url = "network/setup_ddns/ddns_connection_test";
      $scope.notice_btn_disable = true;
      httpModule.put(url, params)
        .then(ddns_connection_test_event, failed_event);

      $scope.open_dialog("Please wait...", true, "con");
    };

    var ddns_reg_test_event = function(data) {
      //console.log("ddns_reg_test_event");
      //console.log(data);
    };

    var ddns_connection_test_event = function(data) {
      //console.log("ddns_connection_test_event");
      //console.log(data);

    };

    var failed_event = function(data) {
      //console.log("failed_event");
      //console.log(data);
    };
    var unimo_manual_regtest_event = function(data) {
      console.log("unimo_manual_regtest_event");
      switch(data.data.data.unimo_manual_reg.unimo_checker_status){
        case 0:
             $scope.checkerstatus = languageModule.getString("SUCCESS");
             $scope.disabled_ok_btn = false;
             $scope.open_dialog(languageModule.ddns_errorCode(200), false);
         break;
         case 1:
              $scope.checkerstatus = languageModule.getString("INITIALIZING");
              $scope.disabled_ok_btn = false;
              $scope.open_dialog(languageModule.getString("UNIMO CHECKER registration is failed."), false);
          break;
         case 2:
             $scope.checkerstatus = languageModule.getString("INTERNAL ERROR");
             $scope.disabled_ok_btn = false;
             $scope.open_dialog(languageModule.getString("UNIMO CHECKER registration is failed."), false);
         break;
          case 3:
             $scope.checkerstatus = languageModule.getString("NETWORK ERROR");
             $scope.disabled_ok_btn = false;
             $scope.open_dialog(languageModule.getString("UNIMO CHECKER registration is failed."), false);
         break;
          case 4:
             $scope.checkerstatus = languageModule.getString("DATA SEND ERROR");
             $scope.disabled_ok_btn = false;
             $scope.open_dialog(languageModule.getString("UNIMO CHECKER registration is failed."), false);
         break;
          case 5:         // 데이터 수신 오류
             $scope.checkerstatus = languageModule.getString("DATA RECEIVE ERROR");
             $scope.disabled_ok_btn = false;
             $scope.open_dialog(languageModule.getString("UNIMO CHECKER registration is failed."), false);
         break;
          case 6:                       // 실패
             $scope.checkerstatus = languageModule.getString("FAIL");
             $scope.disabled_ok_btn = false;
             $scope.open_dialog(languageModule.getString("UNIMO CHECKER registration is failed."), false);
         break;
          case 7:             // 권한 없음
             $scope.checkerstatus = languageModule.getString("BAD AUTHORITY ERROR");
             $scope.disabled_ok_btn = false;
             $scope.open_dialog(languageModule.getString("UNIMO CHECKER registration is failed."), false);
         break;
          case 8:           // 알수없는 오류
             $scope.checkerstatus = languageModule.getString("UNKNOWN ERROR");
             $scope.disabled_ok_btn = false;
             $scope.open_dialog(languageModule.getString("UNIMO CHECKER registration is failed."), false);
         break;
      }
    };

    var unimo_manual_regtest_fail = function(data) {
      $scope.disabled_ok_btn = false;
      $scope.alert_msg = languageModule.getString("UNIMO CHECKER registration is failed.");
    };
  })

  .controller('NetworkNoticeinputField', function ($scope, $modalInstance, string, flag, languageModule, mode, httpModule ) {
    var initController = function(mode){
      switch(mode) {
        case 'reg':
          scmModule.regist("IRET_SCM_REG_DDNS", $scope.scmRegDdnsCallback);
        break;
        case 'con':
          scmModule.regist("IRET_SCM_TST_DDNS", $scope.scmTstDdnsCallback);
        break;
        case 'unimostatus':
          //$scope.$broadcast('unimo_status_event' , $scope.data);
          setTimeout(function() {
            $scope.cancel();
          }, 1000);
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

    $scope.scmRegDdnsCallback = function(data) {
      $scope.disabled_ok_btn = false;
      $scope.alert_msg = languageModule.ddns_errorCode(data.result);
      scmModule.unregist("IRET_SCM_REG_DDNS", $scope.scmRegDdnsCallback);
    };

    $scope.scmTstDdnsCallback = function(data) {
      //console.log(data);
      $scope.disabled_ok_btn = false;
      if(data.result != -1){
        $scope.alert_msg = "DDNS connection test is success.";
      } else {
        $scope.alert_msg = "DDNS connection test is failed.";
      }

      scmModule.unregist("IRET_SCM_TST_DDNS", $scope.scmTstDdnsCallback);
    }

    /*$scope.$on('unimo_status_event', function($event) {
      console.log("unimo_status_event");
      switch(data.data.data.unimo_manual_reg.unimo_checker_status){
        case 0:
             $scope.checkerstatus = languageModule.getString("SUCCESS");
             $scope.disabled_ok_btn = false;
             $scope.alert_msg =languageModule.ddns_errorCode(200);
         break;
         case 1:
              $scope.checkerstatus = languageModule.getString("INITIALIZING");
              $scope.disabled_ok_btn = false;
              $scope.alert_msg =languageModule.getString("UNIMO CHECKER registration is failed.");
          break;
         case 2:
             $scope.checkerstatus = languageModule.getString("INTERNAL ERROR");
             $scope.disabled_ok_btn = false;
             $scope.alert_msg =languageModule.getString("UNIMO CHECKER registration is failed.");
         break;
          case 3:
             $scope.checkerstatus = languageModule.getString("NETWORK ERROR");
             $scope.disabled_ok_btn = false;
             $scope.alert_msg =languageModule.getString("UNIMO CHECKER registration is failed.");
         break;
          case 4:
             $scope.checkerstatus = languageModule.getString("DATA SEND ERROR");
             $scope.disabled_ok_btn = false;
             $scope.alert_msg =languageModule.getString("UNIMO CHECKER registration is failed.");
         break;
          case 5:         // 데이터 수신 오류
             $scope.checkerstatus = languageModule.getString("DATA RECEIVE ERROR");
             $scope.disabled_ok_btn = false;
             $scope.alert_msg =languageModule.getString("UNIMO CHECKER registration is failed.");
         break;
          case 6:                       // 실패
             $scope.checkerstatus = languageModule.getString("FAIL");
             $scope.disabled_ok_btn = false;
             $scope.alert_msg =languageModule.getString("UNIMO CHECKER registration is failed.");
         break;
          case 7:             // 권한 없음
             $scope.checkerstatus = languageModule.getString("BAD AUTHORITY ERROR");
             $scope.disabled_ok_btn = false;
             $scope.alert_msg =languageModule.getString("UNIMO CHECKER registration is failed.");
         break;
          case 8:           // 알수없는 오류
             $scope.checkerstatus = languageModule.getString("UNKNOWN ERROR");
             $scope.disabled_ok_btn = false;
             $scope.alert_msg =languageModule.getString("UNIMO CHECKER registration is failed.");
         break;
      }
    });*/


    var unimo_status_fail = function(data) {
      $scope.disabled_ok_btn = false;
      $scope.alert_msg = languageModule.getString("UNIMO CHECKER registration is failed.");
    };

    initController(mode);
  })
  ;
