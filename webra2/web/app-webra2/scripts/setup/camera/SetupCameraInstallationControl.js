'use strict';

angular.module('webra.setup.camera.installation', [
    'webra.module.http',
    'webra.module.ip',
    'webra.modal.notice',
    'webra.modal.wait',
    'webra.module.cookie',
    'webra.module.language'
  ])
  .controller('SetupCameraInstallationCtrl', function ($scope, $rootScope, $location, $modal, $log, httpModule, ipModule, waitModal, noticeModal, cookieModule, $q, languageModule, infoModule ) {
    $scope.showAutoAssign = true;
    $scope.ipcam_auto_assign_btn = true;
    

    var ASCENDING = 1;
    var DESCENDING = -1;

    var action_name = "";

    document.onclick = function(){
      $scope.toggleDropdown();
    }

    var swapAnB = function(ds, a, b){
      var tmp = ds[a];
      ds[a] = ds[b];
      ds[b] = tmp;
    }


    var orderByValue = function( direction, attr ){
      var text = direction > 0 ? "ASCENDING" : "DESCENDING";

      // console.log( "["+text+"] order by "+ attr);

      
      var limit = $scope.real_cnt;
      var itemList = $scope.add_device_list;

      
      for( var i = 0; i < limit-1 ; i++ ){
        for ( var j = i+1; j < limit ; j++ ){
          switch( direction ){
            case ASCENDING :
              if( itemList[i][attr] > itemList[j][attr] ){
                swapAnB(itemList, i, j);
              }
              break;
            case DESCENDING : 
              if( itemList[i][attr] < itemList[j][attr] ){
                swapAnB(itemList, i, j);
              }
              break;
          }
        }
      }
         

    }

    var setNotAssignAll = function(param){
      var limit = $scope.real_cnt;

      for( var i=0; i < limit; i++ ){
        $scope.add_device_list[i].ch = -1;
        $scope.changeChannel(i,  $scope.add_device_list[i].ori_ch,$scope.add_device_list[i].ch);
      }

    }


    var getOrderByTypeFunction = function(direction){
      return function(param){
        var typeId = param;
        var attr = "";

        switch( typeId ){
          case type.MODEL :
            attr = "model";
            break;
          case type.ADDRESS : 
            attr = "ipaddr";
            break;
          case type.ETHERNET : 
            attr = "eth_dev";
            break;
          case type.STATUS : 
            attr = "state";
            break;
          case type.CHANNEL : 
            attr = "ch";
            break;
        }

        orderByValue(direction, attr);

        var limit = $scope.real_cnt;
        var itemList = $scope.add_device_list;

        for( var i=0; i<limit; i++ ){
          itemList[i].page_num =  parseInt(i/$scope.show_list_page_item_limit);
        }
        
      }
    }


    var MenuObject = function(text, onClickHandler, isSupport){
      return {
        text : text,
        onClick : onClickHandler,
        isSupport : isSupport // default : not support 
      }
    }

    var TypeObject = function(title, id, isSupport){
      return {
        title :  languageModule.getString(title),
        id :  id,
        isSupport :  isSupport, // default : not support 
        isShow :  false, 
        supportMenu :  {
          asc : MenuObject(languageModule.getString("ASCENDING"), getOrderByTypeFunction(ASCENDING), true), 
          desc :MenuObject(languageModule.getString("DESCENDING"), getOrderByTypeFunction(DESCENDING), true)
        }
      }
    }

    //header type ids
    var type = {
      MODEL : 0,
      ADDRESS : 1,
      ETHERNET : 2,
      STATUS : 3,
      CHANNEL : 4
    };


    $scope.types = [
      TypeObject("MODEL", type.MODEL, true, { "width":"20%" } ),
      TypeObject("ADDRESS", type.ADDRESS, true, { "width":"25%" }),
      TypeObject("ETHERNET", type.ETHERNET, true, { "width":"15%" }),
      TypeObject("STATUS", type.STATUS, true, { "width":"15%" }),
      TypeObject("ASSIGNED CHANNEL", type.CHANNEL, true, { "width":"20%" })
    ];

    // Add special menu
    $scope.types[type.CHANNEL].supportMenu.notAssignAll = 
      new MenuObject(languageModule.getString("NOT ASSIGNED"), setNotAssignAll, true);

    $scope.toggleDropdown = function(paramType){
      for( var i in $scope.types ){
        if( $scope.types[i] == paramType ){
          $scope.types[i].isShow = !$scope.types[i].isShow;
        }else{
          $scope.types[i].isShow = false;
        }
      }
    }

    // 0 : 진입
    // 1 : add camera page 진입
    var status = 0;
    $scope.show_player = parseInt(cookieModule.getCookie('player'));

    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $rootScope.$on('$locationChangeSuccess', function(event) {
      $scope.$broadcast("setup:openmode:closecamera");
      $scope.finalize_installation();
    });

    var finallize_beforeunload = function () {
      $scope.cancelAction();
      $scope.finalize_installation( infoModule.isBeforeUnloadSendByAsync );
    };

    if(window.addEventListener == undefined) {
      window.attachEvent('onbeforeunload', finallize_beforeunload);
    } 
    else {
      window.addEventListener('beforeunload', finallize_beforeunload);
    }


    $rootScope.$on('$destroy', function() {
      $scope.finalize_installation();
    });

    $scope.$on("login:before_auto_logout", function(e){
      $scope.finalize_installation();
    });

    $scope.$on('setup:cancel:openmode', function(event) {
      if(status < 1)
        return;

      $scope.cancelAction();
      status = 0;
    });

    $scope.testDeviceStatus = function(successCallback, failCallback) {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      //var url = '/cgi-bin/webra.fcgi?storage/media_list'+ '?' + timestamp + rand;
      var url = '/cgi-bin/webra.fcgi?device'+ '?' + timestamp + rand;
      httpModule.get(url, "").
        then(
          function(data) {
            if (data.data.data.device.status.status == 1) {
              successCallback();
            } else {
              if (data.data.data.device.status.status == 5) {
                // arch
                noticeModal.show('NOTICE', 'NVR Archiving is being configured by local administrator.!', 'sm');
              } else {
                noticeModal.show('NOTICE', 'NVR setup is being configured by local administrator.!', 'sm');
              }
              failCallback();
            }
          }
        );
    };

    $scope.$on('setup:set:openmode', function(event) {
      if(status < 1) {
        $rootScope.$broadcast('setup:save:complete');
        return;
      }
      // $scope.applyAction();

      status = 0;


      var params = {};
      params.openmode = {};
      params.openmode.set_cam = {};
      for( var i = 0 ; i < $scope.MaxChannel ; i++ ) {
        if($scope.channel_list[i].hostname != "-") {
          params.openmode.set_cam["cam"+i+"_u"] = $scope.channel_list[i].u;
          params.openmode.set_cam["cam"+i+"_p"] = $scope.channel_list[i].p;
          params.openmode.set_cam["cam"+i+"_hostname"] = $scope.channel_list[i].hostname;
          params.openmode.set_cam["cam"+i+"_http_port"] = $scope.channel_list[i].http_port;
          params.openmode.set_cam["cam"+i+"_rtsp_port"] = $scope.channel_list[i].rtsp_port;
          params.openmode.set_cam["cam"+i+"_rtsp_addr_main"] = $scope.channel_list[i].vcam_rtsp_addr0;
          params.openmode.set_cam["cam"+i+"_rtsp_addr_second"] = $scope.channel_list[i].vcam_rtsp_addr1;
          params.openmode.set_cam["cam"+i+"_vcam_model"] = $scope.channel_list[i].model;
          params.openmode.set_cam["cam"+i+"_vcam"] = $scope.channel_list[i].virtual_camera;
          params.openmode.set_cam["cam"+i+"_vcam_cnt"] = $scope.channel_list[i].vcam_cnt;
          params.openmode.set_cam["cam"+i+"_mac_addr"] = $scope.channel_list[i].macaddr.replace(/\:/gi, "");
          params.openmode.set_cam["cam"+i+"_eth_str"] = $scope.channel_list[i].eth_str;
        } else {
          params.openmode.set_cam["cam"+i+"_u"] = "";
          params.openmode.set_cam["cam"+i+"_p"] = "";
          params.openmode.set_cam["cam"+i+"_hostname"] = "";
          params.openmode.set_cam["cam"+i+"_http_port"] = 0;
          params.openmode.set_cam["cam"+i+"_rtsp_port"] = 0;
          params.openmode.set_cam["cam"+i+"_rtsp_addr_main"] = "";
          params.openmode.set_cam["cam"+i+"_rtsp_addr_second"] = "";
          params.openmode.set_cam["cam"+i+"_vcam_model"] = "";
          params.openmode.set_cam["cam"+i+"_vcam"] = 0;
          params.openmode.set_cam["cam"+i+"_vcam_cnt"] = 0;
          params.openmode.set_cam["cam"+i+"_mac_addr"] = "000000000000";
          params.openmode.set_cam["cam"+i+"_eth_str"] = "";
        }
      }

      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/set_cam"

      httpModule.put(url + "?" + timestamp + rand, params)
        .then(setCameraController, setCameraDataError);
      //
    });
    var setCameraController = function(data) {
      //console.log(data);
      $rootScope.$broadcast('setup:save:complete');
      $scope.applyAction();

    };
    var setCameraDataError = function(data) {
      status = 1;
      var modalInstance = init_modal('views/modal/save_fail.html', 'SetupSaveFailCtrl', 'sm', data.status);  
      $rootScope.$broadcast('setup:save:complete');    
    };

    $scope.$on("setup:openmode:closeaddcamera", function(event,data) {
      $scope.show_disp = 0;
      $scope.initOpenmode();
    });

    var ethToLan = function(str) {
      if(str === "eth0") {
        return "LAN1";
      } else if(str === "eth1") {
        return "LAN2";
      } else {
        return "-";
      }
    };

    var errMsg = function(state) {
      var ret = "";
      
      parseInt(state)
      switch(parseInt(state)){
        case 1:
          ret = "CONNECTING";
          break;
        case 3:
        case 4:
          ret = "OK";
          break;
        case 5:
          ret = "ASSIGNED CHANNEL";
          break;
        case 6:
          ret = "OK";
          break;
        case 7:
          ret = "INVALID IP";
          break;
        case 8:
          ret = "NEED TO CHANGE PASSWORD";
          break;
        case 9:
          ret = "CONNECTION FAIL";
          break;
        case 10:
          ret = "LOGIN FAIL";
          break;
        case 11:
          ret = "STREAM FAIL";
          break;
        case 12:
          ret = "UNSUPPORTED CAMERA";
          break;
        case 13:
          ret = "OK";
          break;
        default:
          break;
      }
      return ret;
    };

    $scope.initOpenmode = function(){
      $scope.show_disp = 0;
      $scope.search_option = 0;
      $scope.search_btn = false;
      $scope.initGetChannelList();
    };

    $scope.changeCameraDispMode = function() {
      $scope.show_disp = !$scope.show_disp;
    }

    $scope.initGetChannelList = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/chlist"
      httpModule.put(url + "?" + timestamp + rand)
        .then($scope.initController, $scope.handleSetDataError);
    };

    $scope.initGetList = function(selectedItem) {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/list"

      $scope.ipcam_auto_assign_btn = false;
      $scope.show_sub_menu_btn = false;


      httpModule.put(url + "?" + timestamp + rand)
        .then(GetList, $scope.handleSetDataError)
        .then(function(){

          if(selectedItem != undefined) {
            var url = 'views/modal/cameraConfiguration.html';
            var ctrl = 'CameraConfiguration';
            var size = 'lg';
            var index = selectedItem.index;
            var item = selectedItem.item;

            var modalInstance = $modal.open({
              animation: $scope.animationsEnabled,
              templateUrl: url,
              controller: ctrl,
              size : size,
              backdrop : 'static',
              keyboard : true,
              windowClass: 'cam_configration_modal',
              resolve: {
                item: function () {
                  return item;
                },
                index: function() {
                  return index;
                }
              }
            });

            modalInstance.result.then(function (ret_item, idx) {
              action_name = "search";
              $rootScope.$broadcast("player:jpeg:stop");
              $scope.initCameraScan(idx, ret_item);
            // $scope.selected = selectedItem;
            }, function () {
              $log.info('Modal dismissed at: ' + new Date());
              $rootScope.$broadcast("player:jpeg:stop");
            });
          }
        })
        .finally(function() {
          waitModal.hide();
        });
    };

    $scope.pageDown = function() {
      if($scope.show_page_num > 0 && $scope.show_page_num <= 60) {
        $scope.show_page_num--;
      }
    };

    $scope.pageUp = function() {
      if($scope.show_page_num >= 0 && $scope.show_page_num < 60) {
        if($scope.real_cnt > $scope.show_list_page_item_limit * ($scope.show_page_num+1)) {
          $scope.show_page_num++;
        }
      }
    };


    var GetList = function(data) {
      $rootScope.$broadcast("notice:hide");
      $scope.show_sub_menu_btn = true;
      // add camera 진입 알림.
      status = 1;

      //console.log(data);
      var list_data = data.data.data.openmode.list;
      var before_real_cnt = $scope.real_cnt;
      var tmp_page_num = 0;
      //console.log(list_data);

      $scope.add_device_list = new Array();
      $scope.show_list_page_item_limit = 18;
      $scope.show_page_num = 0;
      $scope.real_cnt = 0;

      var i = 0 ;
      while( list_data[i] != undefined ){
          list_data[i].state_str = errMsg(list_data[i].state);
          list_data[i].eth_str = ethToLan(list_data[i].eth_dev);

          if(list_data[i].state == 0) {
            list_data[i].state_str = "-";
            list_data[i].model = "-";
            list_data[i].hostname = "-";
          }

          list_data[i].ori_ch = list_data[i].ch;

          $scope.add_device_list.push(list_data[i]);
          $scope.add_device_list[i].page_num = parseInt(i/$scope.show_list_page_item_limit);
          $scope.real_cnt++;

          i++;
      }

      var max_item_count = ($scope.add_device_list[$scope.real_cnt-1].page_num+1) * $scope.show_list_page_item_limit;
      
      // Add empty row 
      for( var i = $scope.real_cnt; i < max_item_count; i++ ){
        $scope.add_device_list.push(generator_list_data());
        $scope.add_device_list[i].page_num = parseInt(i/$scope.show_list_page_item_limit);
      }


      // $scope.list_assigned_cnt = list_data.assigned_cnt;
      // $scope.list_entry_cnt = list_data.entry_cnt;
      // $scope.list_setup_needed_cnt = list_data.setup_needed_cnt;
      // $scope.list_recognized_cnt = list_data.recognized_cnt;
      $scope.list_entry_cnt = sprintf(languageModule.getString("# OF FOUND CAMERAS : %d"), list_data.entry_cnt);
      $scope.list_setup_needed_cnt = sprintf(languageModule.getString("# OF CAMERAS NEEDED TO BE SET : %d"), list_data.setup_needed_cnt);
      //$scope.list_recognized_cnt = sprintf(languageModule.getString(""), list_data.recognized_cnt);
      $scope.list_assigned_cnt = sprintf(languageModule.getString("# OF ASSIGNED CAMERAS : %d"), list_data.assigned_cnt);

      if(action_name != "search" && $scope.real_cnt != before_real_cnt) {
        tmp_page_num = Math.floor(($scope.real_cnt-1) / $scope.show_list_page_item_limit);
        if(tmp_page_num >= 0) {
          $scope.show_page_num = tmp_page_num;
        }
      }
    };

    $scope.handleSetDataError = function(data) {
      //console.log("fail");
      //console.log(data);
    };

    // Classified by State str
    // Oder by state sequence
    var enableState = ["CONNECTING", "OK","ASSIGNED CHANNEL"];
    var disabledState = ["INVALID IP","NEED TO CHANGE PASSWORD","CONNECTION FAIL",
                        "LOGIN FAIL","STREAM FAIL","UNSUPPORTED CAMERA"];

    $scope.auto_assign = function(){
      var limit = $scope.real_cnt,
          maxch = infoModule.max_channel;
      var indexStore = {};
      var k=0;

      for( var i=0; i < limit; i++ ){
        var strState = $scope.add_device_list[i].state_str;
        for( var j in enableState ){
          if( strState == enableState[j] ){
            if( k < maxch ){
             $scope.add_device_list[i].ch = k++;
             break;
           }else{
             $scope.add_device_list[i].ch = -1;
             break;
           }
          }
        }
        for( var d in disabledState){
          if( strState == disabledState[d] ){
             $scope.add_device_list[i].ch = -1;
             break;
          }
        }
      }

      for( var i=0; i<limit; i++ ){
        $scope.changeChannel($scope.add_device_list[i].index,  $scope.add_device_list[i].ori_ch,$scope.add_device_list[i].ch);
      }

      //state로 색인구조 생성
      /*for ( var i=0; i<limit ; i++ ){
        var strState = ""+$scope.add_device_list[i].state;
        if( indexStore[strState] == undefined ){
          indexStore[strState] = new Array();
        }
        indexStore[strState].push(i);
      }

      var keys = Object.keys(indexStore);

      var k=0;
      for( var i in enableState ){
        for( var j in indexStore[enableState[i]] ){
          var idx = indexStore[enableState[i]][j];
            if( !( k >= maxch ) ){
              $scope.add_device_list[idx].ch = k;
              k++;
            }else{
              $scope.add_device_list[idx].ch = -1;
            }
        }
      }
      for( var i in disabledState ){
        for( var j in indexStore[disabledState[i]] ){
          var idx = indexStore[disabledState[i]][j];
          $scope.add_device_list[idx].ch = -1;
        }
      }

      for( var i=0; i<limit; i++ ){
        $scope.changeChannel(i,  $scope.add_device_list[i].ori_ch,$scope.add_device_list[i].ch);
      }

      */



    }

    var generator_list_data = function() {
      var tmp = {
        "model" : '-',
        "hostname" : '-',
        "eth_str" : '-',
        "state_str" : '-',
        "ch" : -2
      };
      return tmp;
    }

    $scope.initController = function(data) {
      //console.log("init View Controller - Camera Installation");
      var chlist_data = data.data.data.openmode.chlist;
      //console.log(chlist_data);
      $scope.channel_list = new Array();

      $scope.dualLanStatus = infoModule.getDeviceCapability().openmode.dual_lan_status;
      $scope.types[2].isSupport = $scope.dualLanStatus;

      var is_connecting = false;

      for(var i = 0 ; i < $scope.MaxChannel ; i++ ) {
        if(chlist_data[i] != undefined){
          chlist_data[i].state_str = errMsg(chlist_data[i].state);
          chlist_data[i].eth_str = ethToLan(chlist_data[i].eth_dev);
          if(chlist_data[i].state == 0) {
            chlist_data[i].state_str = "-";
            chlist_data[i].model = "-";
            chlist_data[i].hostname = "-";
          }

          $scope.channel_list.push(chlist_data[i]);

          if(chlist_data[i].state == 1) {
            is_connecting = true;
          }

        } else {
          $scope.channel_list.push(generator_list_data());
        }
      }

      if(is_connecting) {
        setTimeout(function(){$scope.initGetChannelList();}, 1000)
      }

      $scope.ssigned_cnt = chlist_data.ssigned_cnt;
      $scope.entry_cnt = chlist_data.entry_cnt;
      $scope.setup_needed_cnt = chlist_data.setup_needed_cnt;
      $scope.recognized_cnt = chlist_data.recognized_cnt;

      $scope.pageInit($scope.data);
    };
    $scope.showVirtualCameraDialog = function() {
      //console.log("open ADD Virtual Camera dialog");
      var url = 'views/modal/addVirtualCamera.html';
      var ctrl = 'AddVirtualCameraController';
      // var size = 'lg';
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        controller: ctrl,
        // size : size,
        backdrop : 'static',
        keyboard : true
        // windowClass: 'cam_configration_modal',
        // resolve: {
        //   item: function () {
        //     return item;
        //   },
        //   index: function() {
        //     return index;
        //   }
        // }
      });


      modalInstance.result.then(function () {
        action_name = "virtual";
        $scope.initCameraScan();
      // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
      
    };



    $scope.addDeviceManual = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/add_device_manual"
      //console.log($scope.manual_ipaddr);
      //console.log($scope.manual_port);
      var params = {
        "openmode" : {
          "add_device_manual" : {
            "host" : $scope.manual_ipaddr,
            "port" : $scope.manual_port
          }
        }
      }

      httpModule.put(url + "?" + timestamp + rand, params)
        .then(addDeviceController, function(data) {
          noticeModal.show("FAIL", "Failed to add ip camera. Please check ip address or host name.", "sm", function(){
            $scope.initCameraScan();
          })
          //console.log(data);
        });
    };

    var addDeviceController  = function(data) {
      //console.log(data);
      action_name = "specific";
      $scope.initCameraScan();
      // $scope.applyAction();
    };

    $scope.search_event = function() {
      if($scope.search_option == 1) {
        var flag = false;
        for(var i in $scope.add_device_list){
          if($scope.manual_ipaddr == $scope.add_device_list[i].hostname)
            flag = true;
        }
        
        if(!flag)
          $scope.addDeviceManual();

      } else if($scope.search_option == 2) {
        $scope.showVirtualCameraDialog();

      } else {
        action_name = "search";
        $scope.initCameraScan();
      }

      $scope.ipcam_auto_assign_btn = true;
      $scope.show_sub_menu_btn = false;
    };

    var domainAddrCheck = function ( addr ){
      // return /^((http|https|ftp|rtsp):\/\/)?([a-zA-Z0-9]{1}[a-zA-Z0-9\-]{0,61}[a-zA-Z0-9]?[\.]{1}){1,}([a-zA-Z0-9]{1}[a-zA-Z0-9\-]{0,61}[a-zA-Z0-9]?)$/.test(addr);
      return /^.{1,255}$/.test(addr);
    }

    $scope.search_option_change = function( btnType ) {
      if($scope.search_option == 1) {
        $scope.search_btn = true;
        $scope.search_msg = "ADD";
        
        if ( btnType == "PORT" ){
          if( $scope.manual_port > 65535 ) $scope.manual_port = 65535 ;
          if( $scope.manual_port < 0 ) $scope.manual_port = "";
        }
        if( $scope.manual_ipaddr != undefined && domainAddrCheck ( $scope.manual_ipaddr ) ){
          $scope.search_btn = false;
          if($scope.manual_port >= 0 && $scope.manual_port <= 65535 && $scope.manual_port != null ){
            $scope.search_btn = false;
          } else {
            $scope.search_btn = true;
          }
        }
      } else if($scope.search_option == 2) {
        $scope.search_btn = false;
        $scope.search_msg = "CAMERA ADD";
      } else {
        $scope.search_btn = false;
        $scope.search_msg = "SEARCH";
      }
    };

    $scope.ipCameraPlay = function(index, item) {
      //console.log(index);

      //console.log(item.index);

      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/set_preview"

      var params = {
        "openmode" : {
          "set_preview" : {
            "index" : item.index
          }
        }
      }

      httpModule.put(url + "?" + timestamp + rand, params)
        .then(setPreviewController, setPreviewSetDataError);

    };
    
    var setPreviewController = function(data) {
      //console.log(data);
    }
    
    var setPreviewSetDataError = function(data) {
      //console.log(data);
    }
    
    $scope.ipCameraChannelConfiguration = function(index, item){
      //console.log(index);
      //console.log(item);
      $scope.testDeviceStatus(
        function(){
          $scope.modal_open('warn', index, item );
        }, 
        function(){

        });
    };

    $scope.ipCameraConfiguration = function(index, item){
      //console.log(index);
      //console.log(item);
      var url = 'views/modal/cameraConfiguration.html';
      var ctrl = 'CameraConfiguration';
      var size = 'lg';

      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        windowClass: 'cam_configration_modal',
        resolve: {
          item: function () {
            return item;
          },
          index: function() {
            return index;
          }
        }
      });

      modalInstance.result.then(function (idx, ret_item) {
        //console.log(idx);
        //console.log(ret_item);
        $rootScope.$broadcast("player:jpeg:stop");
        action_name = "search";
        $scope.initCameraScan();
      // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
        $rootScope.$broadcast("player:jpeg:stop");
      });
    };

    $scope.changeChannel = function(index, ori_ch, changeCh){
      // if(changeCh == -1)
      //   return;
      // //console.log(index)
      // //console.log(ori_ch)
      // //console.log(changeCh)
      for(var item in $scope.add_device_list){
        if(changeCh != -1){
          if($scope.add_device_list[item].ch == changeCh){
            if($scope.add_device_list[item].ori_ch == changeCh)
              $scope.add_device_list[item].ch = ori_ch;
          }
        }
        
      }

      for(var item in $scope.add_device_list){
        $scope.add_device_list[item].ori_ch = $scope.add_device_list[item].ch;
      }

      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/set_channel"
      //console.log(index);
      //console.log(changeCh);
      if(changeCh == -1) changeCh = 256;
      var params = {
        "openmode" : {
          "set_channel" : {
            "index" : index,
            "ch" : changeCh
          }
        }
      }

      httpModule.put(url + "?" + timestamp + rand, params)
        .then(setCameraChannelController, addDeviceSetDataError);
    };

    var setCameraChannelController = function(data) {
      var assigned_cnt = 0; 
      for ( var i = 0; i < $scope.real_cnt; i++ ){
        $scope.add_device_list[i].ch != -1 ? assigned_cnt++ : assigned_cnt;
      }
      // $scope.list_entry_cnt = sprintf(languageModule.getString("# OF FOUND CAMERAS : %d"), list_data.entry_cnt);
      // $scope.list_setup_needed_cnt = sprintf(languageModule.getString("# OF CAMERAS NEEDED TO BE SET : %d"), $scope.real_cnt - assigned_cnt);
      //$scope.list_recognized_cnt = sprintf(languageModule.getString(""), list_data.recognized_cnt);
      $scope.list_assigned_cnt = sprintf(languageModule.getString("# OF ASSIGNED CAMERAS : %d"), assigned_cnt);
    };

    var addDeviceSetDataError = function(data) {

    };

    $scope.updateData = function() {

      for(var item in $scope.add_device_list){
        if($scope.add_device_list[item].ch > -1){

        }
      }

    };

    $scope.go = function (path) {
      $location.path(path);
    };

    $scope.chs = new Array($scope.MaxChannel);
    for(var i = 0; i < $scope.MaxChannel; i++) {
      $scope.chs[i] = {
        admin: '',
        manager: '',
        user: '',
        logout: ''
      };
    }

  var init_modal = function(url, ctrl, size, errcode, index, item) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        resolve: {
          errcode: function () {
            return errcode;
          },
          item: function () {
            return item;
          },
          index: function() {
            return index;
          }
        }
      });

      return modalInstance;
    };

    $scope.modal_open = function (name, index, item) {
      var modalInstance;
      var status = infoModule.getStatus();

      switch(status) {
        case 3:
        case 4:
        case 5:
          noticeModal.show("FAIL", "DVR is not live mode.");
          $scope.flag_saving = false;
        break;
        case 7:
          noticeModal.show("FAIL", "NVR setup is being configured by local administrator.!");
          $scope.flag_saving = false;
        break;
        case 1:
        default:
          //device status is live.
          switch(name) {
            case 'warn':
              modalInstance = init_modal('views/modal/cam_add_delete_warning.html', 'WarnCtrl', 'sm', null, index, item);
              break;
            default :
              return;
              break;
          }

          modalInstance.result.then(function (selectedItem) {
            var status = infoModule.getStatus();

            switch(status) {
              case 3:
              case 4:
              case 5:
                noticeModal.show("FAIL", "DVR is not live mode.");
                $scope.flag_saving = false;
              break;
              case 7:
                noticeModal.show("FAIL", "NVR setup is being configured by local administrator.!");
                $scope.flag_saving = false;
              break;
              case 1:
              default:
                //device status is live.
                action_name = "search";
                $scope.stop_streaming();
                $scope.changeCameraDispMode();
                $scope.initCameraScan(selectedItem);
                $rootScope.$broadcast("setup:openmode:addcamera");
              break;
            }

          // $scope.selected = selectedItem;
          }, function () {
            $log.info('Modal dismissed at: ' + new Date());
          });
        break;
      }

    };

    $scope.initCameraScan = function(selectedItem) {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/scan_camera"
      var params = {};

      if(selectedItem != undefined) {
        httpModule.put(url + "?" + timestamp + rand, params)
          .then(function(data) {
              CameraScanAndConfiguration(data, selectedItem);
            }, 
            CameraScanDataError
          );
      } else {
        httpModule.put(url + "?" + timestamp + rand, params)
          .then(CameraScanController, CameraScanDataError);
      }
    };

    var CameraScanController = function(data) {
      waitModal.show("NOTIFICATION", "Please wait.", null, null, null, {
        showOk : false
      });
      setTimeout(function(){
        $scope.initGetList();
      },2000);

    };

    var CameraScanAndConfiguration = function(data, item) {
      waitModal.show("NOTIFICATION", "Please wait.", null, null, null, {
        showOk : false
      });
      setTimeout(function(){
        $scope.initGetList(item);
      },2000);
    }

    var CameraScanDataError = function(data) {

    };


    $scope.stop_streaming = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/stop_streaming"
      var params = {};

      httpModule.put(url + "?" + timestamp + rand, params)
        .then(stopStreamingController, stopStreamingDataError);
    };

    var stopStreamingController = function(data) {
      //console.log(data);
    };
    var stopStreamingDataError = function(data) {
      //console.log(data);
    };

    $scope.cancelAction = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/cancel"
      var params = {};

      httpModule.put(url + "?" + timestamp + rand, params)
        .then(cancelController, cancelDataError);
    };


    var cancelController = function(data) {
      //console.log(data);
      $scope.initOpenmode();
    };
    var cancelDataError = function(data) {
      //console.log(data);

    };


    $scope.applyAction = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "camera/openmode/apply"
      var params = {};

      httpModule.put(url + "?" + timestamp + rand, params)
        .then(applyController, applyDataError);
    };

    var applyController = function(data) {
      //console.log(data);

      var modalInstance = init_modal('views/modal/save_success.html', 'SetupApplySuccessCtrl', 'sm');
    };
    var applyDataError = function(data) {
      //console.log(data);

      var modalInstance = init_modal('views/modal/save_fail.html', 'SetupSaveFailCtrl', 'sm');
    };


    $scope.finalize_installation = function( aync ) {

      //var timestamp = new Date().getTime() + new Date().getMilliseconds();
      //var rand = Math.floor(Math.random() * 10000) + 1;
      //var url = "camera/openmode/finalize_installation"
      //var params = {};
      //httpModule.put(url + "?" + timestamp + rand, params);
        //.then(finalizeController, finalizeDataError)

      //beforeunload 내에서 api의 전송을 하지 않고 브라우져 종료되는 현상으로 인해 xmlhttprequest 사용

      if( aync == undefined ){
        aync = false;
      }
      var xmlhttp = new XMLHttpRequest();
      xmlhttp.open("PUT", "/cgi-bin/webra.fcgi?camera/openmode/finalize_installation", aync);//the false is for making the call synchronous
      xmlhttp.setRequestHeader("Content-type", "application/json");
      xmlhttp.send();
    };
    var finalizeController = function(data){
      // //console.log(data);
    };
    var finalizeDataError = function(data){
      // //console.log(data);
    };

    $scope.get_style_for_dual_lan = function() {
      return {
        'width':'720px'
      }
    };
 })

.controller('WarnCtrl', function ($rootScope, $scope, $log, $modal, $modalInstance, index, item) {
  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    if(index != undefined && item != undefined) {
      /*var url = 'views/modal/cameraChannelConfiguration.html';
      var ctrl = 'CameraChannelConfiguration';
      var size = 'lg';

      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        windowClass: 'cam_configration_modal',
        resolve: {
          item: function () {
            return item;
          },
          index: function() {
            return index;
          }
        }
      });

      modalInstance.result.then(function (idx, ret_item) {
        //console.log(idx);
        //console.log(ret_item);
        $rootScope.$broadcast("player:jpeg:stop");
        $scope.initCameraScan(idx, ret_item);
      // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
        $rootScope.$broadcast("player:jpeg:stop");
      });*/
      $modalInstance.close({'item': item,'index': index});
    } else {
      $modalInstance.close();
    }
  };
})
.controller('CameraConfiguration', function ($scope, $rootScope, $modalInstance, item, index, httpModule, cookieModule, languageModule, infoModule, PLAYER_TYPE) {
  $scope.buff = item;
  $scope.buff_index = index;
  $scope.playerType = PLAYER_TYPE;

  if(infoModule.getDevBlock()) {
    $scope.show_player = 2;
  } else {
    $scope.show_player = parseInt(cookieModule.getCookie('player'));
  }
  /*(function(param_index){
    setTimeout(function(){
      $rootScope.$broadcast("player:changeChannel", param_index);
    },2000);
  }(index));*/
  $rootScope.$broadcast("player:changeChannel", $scope.buff_index);
  /*setTimeout(function(){
    $rootScope.$broadcast("player:changeChannel", $scope.buff_index);
  }, 1000);*/

  $scope.cancel = function() {
    $scope.$broadcast('ax_destroy');
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    $scope.$broadcast('ax_destroy');
    $modalInstance.close($scope.buff_index, $scope.buff);
  };

  $scope.pingTest = function(host) {
    var timestamp = new Date().getTime() + new Date().getMilliseconds();
    var rand = Math.floor(Math.random() * 10000) + 1;
    var url = "camera/openmode/ping_test"
    var params = {
      "openmode" : {
        "ping_test" : {
          "host" : host
        }
      }
    }

    httpModule.put(url + "?" + timestamp + rand, params)
      .then(pingTestController, handleSetDataError);
  }

  var handleSetDataError = function(data) {
    var msg = data.data.data.openmode.ping_test.test_ret;

  };
  var pingTestController = function(data) {
    var msg = data.data.data.openmode.ping_test.test_ret;
    alert(msg);
  };

  $scope.cameraLogin = function(buff) {
    var timestamp = new Date().getTime() + new Date().getMilliseconds();
    var rand = Math.floor(Math.random() * 10000) + 1;
    var url = "camera/openmode/set_login_info"

    var params = {
      "openmode" : {
        "set_login_info" : {
          "index" : buff.index,
          "u" : buff.u,
          "p" : buff.p
        }
      }
    }

    httpModule.put(url + "?" + timestamp + rand, params)
      .then(setLoginInfoController, setLoginInfoSetDataError);

  };

  var setLoginInfoController = function(data) {
    if( parseInt(data.data.data.openmode.set_login_info.param_result) == 2) {
      alert(languageModule.getString("LOGIN FAIL"));
    } else {
      alert(languageModule.getString("Success"));

      $scope.ok();
    }
    //console.log(data);
  };
  
  var setLoginInfoSetDataError = function(data) {
    //console.log(data);
  };

  $scope.ipCameraPlay = function(index, item) {
    //console.log(index);

    //console.log(item.index);

    var timestamp = new Date().getTime() + new Date().getMilliseconds();
    var rand = Math.floor(Math.random() * 10000) + 1;
    var url = "camera/openmode/set_preview"

    var params = {
      "openmode" : {
        "set_preview" : {
          "index" : item.index
        }
      }
    }

    httpModule.put(url + "?" + timestamp + rand, params)
      .then(setPreviewController, setPreviewSetDataError);

  };
  
  var setPreviewController = function(data) {
    //console.log(data);
  };
  
  var setPreviewSetDataError = function(data) {
    //console.log(data);
  };

  $scope.ipCameraPlay($scope.buff.index, $scope.buff);

})

.controller('AddVirtualCameraController', function ($scope, $modalInstance, httpModule) {
  $scope.CameraInfo = {
    "main" : "",
    "second" : "",
    "model_name" : "VCAM"
  };
  
  $scope.err_msg = "";
  $scope.err_code = 0;

  $scope.cancel = function() {
    $modalInstance.dismiss('close');
  };

  $scope.ok = function () {
    $scope.addVirtualCamera();
  };


  $scope.addVirtualCamera = function(CamInfo) {
    if($scope.CameraInfo.model_name.length <= 0) {
      $scope.updateErrMsg(4);
      return;
    }
    if($scope.CameraInfo.main.length <= 0) {
      $scope.updateErrMsg(2);
      return;
    }
    var timestamp = new Date().getTime() + new Date().getMilliseconds();
    var rand = Math.floor(Math.random() * 10000) + 1;
    var url = "camera/openmode/add_virtual_camera"
    // //console.log($scope.manual_ipaddr);
    // //console.log($scope.manual_port);
    var CamInfo = angular.copy($scope.CameraInfo);
    var params = {
      "openmode" : {
        "add_virtual_camera" : {
          "main" : CamInfo.main,
          "second" : CamInfo.second,
          "model_name" : CamInfo.model_name
        }
      }
    }
    
    //console.log(params);
    httpModule.put(url + "?" + timestamp + rand, params)
      .then(addVirtualCamController, addVirtualCamSetDataError);
  };

  var addVirtualCamController = function(data) {
    //console.log(data);
    $scope.err_code = parseInt(data.data.data.openmode.add_virtual_camera.add_vstatus);
    $scope.updateErrMsg($scope.err_code);
    // typedef enum __OPENMODE_STATE_VIRTUAL_CAM_ADD_
         // OPENMODE_STATE_VIRTUAL_CAM_ADD_OK = 0,
         // OPENMODE_STATE_VIRTUAL_CAM_ADD_FAIL,
         // OPENMODE_STATE_VIRTUAL_CAM_ADD_MAIN_ADDR_FAIL,
         // OPENMODE_STATE_VIRTUAL_CAM_ADD_SECOND_ADDR_FAIL,
    // } OPENMODE_STATE_VIRTUAL_CAM_ADD;
  };

  $scope.updateErrMsg = function(status) {
    switch(parseInt(status)) {
      case 0:
        $scope.err_msg = "";
        $modalInstance.close();
        break;
      case 1:
        $scope.err_msg = "ADD FAIL";
        break;
      case 2:
        $scope.err_msg = "Please check RTSP 1 address";
        break;
      case 3:
        $scope.err_msg = "Please check RTSP 2 address";
        break;
      default:
        $scope.err_code = 4;
        $scope.err_msg = "Please input a name.";
        break;
    }
  }

  var addVirtualCamSetDataError = function(data) {
    //console.log(data);
    if(data.status == 505) {
      $scope.err_msg = "ADD FAIL";
      $scope.err_code = 1;
    }
  };

})
.controller('CameraChannelConfiguration', function ($scope, $modalInstance, item, index, httpModule, cookieModule, $rootScope, languageModule) {
  //console.log(item);
  $scope.buff = item;
  $scope.buff_index = index;
  $scope.show_player = parseInt(cookieModule.getCookie('player'));
  $scope.cancel = function() {
    $scope.$broadcast('ax_destroy');
    $modalInstance.dismiss('close');
  };
  $scope.ok = function () {
    $scope.$broadcast('ax_destroy');
    $modalInstance.close($scope.buff_index, $scope.buff);
  };

  $scope.cameraLogin = function(buff) {


    var timestamp = new Date().getTime() + new Date().getMilliseconds();
    var rand = Math.floor(Math.random() * 10000) + 1;
    var url = "camera/openmode/set_login_info"

    var params = {
      "openmode" : {
        "set_login_info" : {
          "index" : buff.index,
          "u" : buff.u,
          "p" : buff.p
        }
      }
    }

    httpModule.put(url + "?" + timestamp + rand, params)
      .then(setLoginInfoController, setLoginInfoSetDataError);

  };

  var setLoginInfoController = function(data) {
    if( parseInt(data.data.data.openmode.set_login_info.param_result) == 2) {
      alert(languageModule.getString("LOGIN FAIL"));
    } else {
      alert(languageModule.getString("Success"));
    }
    //console.log(data);
  };
  
  var setLoginInfoSetDataError = function(data) {
    //console.log(data);
  };

  $scope.pingTest = function(host) {
    var timestamp = new Date().getTime() + new Date().getMilliseconds();
    var rand = Math.floor(Math.random() * 10000) + 1;
    var url = "camera/openmode/ping_test"
    var params = {
      "openmode" : {
        "ping_test" : {
          "host" : host
        }
      }
    }

    httpModule.put(url + "?" + timestamp + rand, params)
      .then(pingTestController, handleSetDataError);
  }

  var handleSetDataError = function(data) {
    var msg = data.data.data.openmode.ping_test.test_ret;

  };
  var pingTestController = function(data) {
    var msg = data.data.data.openmode.ping_test.test_ret;
    alert(msg);
  };

  $scope.ipCameraPlay = function(index, item) {
    //console.log(index);
    setTimeout(function(){
      $rootScope.$broadcast("player:changeChannel", index);
    },500);
    
  };
  
  var setPreviewController = function(data) {
    //console.log(data);
  };
  
  var setPreviewSetDataError = function(data) {
    //console.log(data);
  };

  $scope.ipCameraPlay($scope.buff.index, $scope.buff);

})
.controller('SetupApplySuccessCtrl', function ($scope, $modalInstance) {
  $scope.close = function () {
    $modalInstance.dismiss('cancel');
  };
});
