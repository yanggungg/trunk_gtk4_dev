'use strict';

////////////////////////////////////////////////////////////////////////////////
// dependency injection
angular.module('webra.setup.camera', [
    'webra.setup.camera.title',
    'webra.setup.camera.setup',
    'webra.setup.camera.covert',
    'webra.setup.camera.motion',
    'webra.setup.camera.vca',
    'webra.setup.camera.ptz',
    'webra.setup.camera.privacy',
    'webra.setup.camera.installation',
    'webra.setup.camera.fisheye',
    'webra.setup.camera.installationmode',
    'webra.setup.camera.ai_detection',
    'webra.setup.camera.aibox'
  ]);

angular.module('webra.setup.display', [
    'webra.setup.display.monitor',
    'webra.setup.display.osd',
    'webra.setup.display.sequence'
  ]);

angular.module('webra.setup.audio', [
    'webra.setup.audio.audio',
    'webra.setup.audio.buzzer'
  ]);

angular.module('webra.setup.user', [
    'webra.setup.user.management',
    'webra.setup.user.authority'
  ]);

angular.module('webra.setup.network', [
    'webra.setup.network.ipsetup',
    'webra.setup.network.ddns',
    'webra.setup.network.email',
    'webra.setup.network.status',
    'webra.setup.network.security',
    'webra.setup.network.snmp',
    'webra.setup.network.rtp'
  ]);

angular.module('webra.setup.system', [
    'webra.setup.system.datetime',
    'webra.setup.system.management',
    'webra.setup.system.information',
    'webra.setup.system.controldevice',
    'webra.setup.system.security',
    'webra.setup.system.license'
  ]);

angular.module('webra.setup.storage', [
    'webra.setup.storage.information',
    'webra.setup.storage.operations',
    'webra.setup.storage.configuration',
    'webra.setup.storage.smart'
  ]);

angular.module('webra.setup.event', [
    'webra.setup.event.alarmout',
    'webra.setup.event.notification',
    'webra.setup.event.alarmsensor',
    'webra.setup.event.motionsensor',
    'webra.setup.event.videoloss',
    'webra.setup.event.posatm',
    'webra.setup.event.system',
    'webra.setup.event.vca',
    'webra.setup.event.analytics',
    'webra.setup.event.ai_detection'
  ]);

angular.module('webra.setup.record', [
    'webra.serup.record.operation',
    'webra.setup.record.continuous',
    'webra.setup.record.motion',
    'webra.setup.record.alarm',
    'webra.setup.record.panic',
    'webra.setup.record.streaming',
    'webra.setup.record.storagecalc'
  ]);

////////////////////////////////////////////////////////////////////////////////
angular.module('webra.setup', [
  'webra.module.http',
  'webra.setup.page',
  'webra.module.validate',

  'webra.setup.camera',
  'webra.setup.display',
  'webra.setup.audio',
  'webra.setup.user',
  'webra.setup.network',
  'webra.setup.system',
  'webra.setup.storage',
  'webra.setup.event',

  'webra.setup.record',
  'webra.module.language'
  ])
  .controller('SetupCtrl', function ($scope, $rootScope, $window, $routeParams, httpModule, $http, $location, $route, infoModule, confirmModal, loginModule, browserModule, languageModule, noticeModal, activexWidget, $timeout, doubleLoginModule) {
    var TAB_ACTIVATION = 0; //use for analysis
    var TAB_PROPERTY = 1;
    var TAB_SCHEDULE = 2;
    var TAB_FRDATABASE = 3;
    var TAB_LPRDATABASE = 4;
    
    $scope._handleLoadDataSuccess = function(httpReturn) {
      $scope.navData = httpReturn.data;
      $scope.pageNavigationTitle = $scope.getNavigationTitle();
      if($scope.currentPageId.indexOf("no_frame") > -1) $location.url($scope.currentPageId);
      //console.log($scope.pageNavigationTitle);
      $scope.pageTitle = $scope.getPageTitle();
      setHideMenu();

      if(infoModule.vendor == "VIDECON"){
        for(var nav in $scope.navData.menu){
          if($scope.navData.menu[nav].id == "camera"){
            for(var submenu in $scope.navData.menu[nav].submenu){
              if($scope.navData.menu[nav].submenu[submenu].id == "image"){
                $scope.navData.menu[nav].submenu[submenu].title = "CAMERA SETUP";
              }
            }
          }
        }
      }
    };

    $scope.$on("device:info:capability", function(event,data) {
      setHideMenu();
    });

    $scope.$on('$locationChangeStart', function(event) {
      
    
    });

    var setHideMenu = function() {
      if(infoModule.getDeviceCapability() != undefined){
        var capability = infoModule.getDeviceCapability();

        // OPENMODE
        var openmode_installation_show = false;
        var openmode_show = false;

        if(capability.openmode.WEBRA_FEATURE_OPENMODE){
          if(capability.openmode.WEBRA_FEATURE_ALWAYS_OPENMODE == true
            && capability.openmode.WEBRA_FEATURE_DUAL_LAN == true){
            openmode_show = true;
            openmode_installation_show = true;
          }
          else if(capability.openmode.WEBRA_FEATURE_ALWAYS_OPENMODE == true
            && capability.openmode.WEBRA_FEATURE_DUAL_LAN == false){
            openmode_show = false;
            openmode_installation_show = true;
          }
          else {
            openmode_show = true;
          }

          if(capability.openmode.status) {
            openmode_installation_show = true;
          }
        }

        // VCA SETUP
        var vcasetup_show = false;
        if(capability.support_dmva){
          vcasetup_show = true;
        }

        // VCA SETUP
        var rec_mode = false;
        if(capability.rec_mode > 0){
          rec_mode = true;
        }

        if($scope.navData == undefined)
          return;

        for(var nav in $scope.navData.menu){
          // CAMERA
          if($scope.navData.menu[nav].id == "camera"){
            for(var submenu in $scope.navData.menu[nav].submenu){
              if($scope.navData.menu[nav].submenu[submenu].id == "installation"){
                if(!openmode_installation_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }
              }

              if($scope.navData.menu[nav].submenu[submenu].id == "installation_mode"){
                if(!openmode_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }
              }

              if($scope.navData.menu[nav].submenu[submenu].id == "vcasetup"){
                if(!vcasetup_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }

              }
            }
          }

          // EVENT
          if($scope.navData.menu[nav].id == "event"){
            for(var submenu in $scope.navData.menu[nav].submenu) {
              if($scope.navData.menu[nav].submenu[submenu].id == "vca"){
                if(!vcasetup_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }
              }
            }
          }

          // RECORD
          if($scope.navData.menu[nav].id == "record"){
            for(var submenu in $scope.navData.menu[nav].submenu){
              if($scope.navData.menu[nav].submenu[submenu].id == "continuous"){
                if(rec_mode)
                  $scope.navData.menu[nav].submenu[submenu].disable = false;
                else
                  $scope.navData.menu[nav].submenu[submenu].disable = true;
              }

              if($scope.navData.menu[nav].submenu[submenu].id == "motion"){
                if(rec_mode)
                  $scope.navData.menu[nav].submenu[submenu].disable = false;
                else
                  $scope.navData.menu[nav].submenu[submenu].disable = true;
              }

              if($scope.navData.menu[nav].submenu[submenu].id == "alarm"){
                if(rec_mode)
                  $scope.navData.menu[nav].submenu[submenu].disable = false;
                else
                  $scope.navData.menu[nav].submenu[submenu].disable = true;
              }
            }
          }
          //////////////////

        }
      }

      if(infoModule.supported_va != undefined) {
        var supported_va = infoModule.supported_va;
        var is_activated_dlva = infoModule.activated_license.is_activated_dlva;
        var is_activated_aibox = infoModule.activated_license.is_activated_aibox;
        var is_activated_dmva = infoModule.activated_license.is_supported_dmva;
        var is_activated_aicam = infoModule.activated_license.is_supported_aicam;

        for(var ch = 0; ch < infoModule.max_channel; ch++) {
          if(infoModule.activated_license.is_activated_dmva[ch] == true) {
            is_activated_dmva = true;
            break;
          }
        }

        var vcasetup_show = false;
        if(supported_va.is_supported_dmva) {
          vcasetup_show = true;
        }

        var dvasetup_show = false;
        if(supported_va.is_supported_dlva) {
          dvasetup_show = true;
          if(infoModule.board_type == "B" && infoModule.vendor.indexOf("VIDECON") >= 0) {
            dvasetup_show = false;
          }
        }

        var aisetup_show = false;
        if(supported_va.is_supported_aicam || supported_va.is_supported_aibox) {
          aisetup_show = true;
        }

        for(var nav in $scope.navData.menu){
          // CAMERA
          if($scope.navData.menu[nav].id == "camera"){
            for(var submenu in $scope.navData.menu[nav].submenu){
              if($scope.navData.menu[nav].submenu[submenu].id == "vcasetup"){
                if(!vcasetup_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }
              }

              if($scope.navData.menu[nav].submenu[submenu].id == "ai_detection"){
                if(!dvasetup_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }
              }

              if($scope.navData.menu[nav].submenu[submenu].id == "analysis") {
                if(!aisetup_show) {
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }
              }
            }
          }

          // EVENT
          if($scope.navData.menu[nav].id == "event"){
            for(var submenu in $scope.navData.menu[nav].submenu) {
              if($scope.navData.menu[nav].submenu[submenu].id == "vca"){
                if(!vcasetup_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }

                if(is_activated_dmva == false){
                  $scope.navData.menu[nav].submenu[submenu].disable = true;
                } else {
                  $scope.navData.menu[nav].submenu[submenu].disable = false;
                }
              }

              if($scope.navData.menu[nav].submenu[submenu].id == "ai_detection"){
                if(!dvasetup_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }

                if(!is_activated_dlva){
                  $scope.navData.menu[nav].submenu[submenu].disable = true;
                } else {
                  $scope.navData.menu[nav].submenu[submenu].disable = false;
                }
              }

              if($scope.navData.menu[nav].submenu[submenu].id == "analytics"){
                if(!aisetup_show){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }

                if(!is_activated_aicam && !is_activated_aibox){
                  $scope.navData.menu[nav].submenu[submenu].disable = true;
                } else {
                  $scope.navData.menu[nav].submenu[submenu].disable = false;
                }
              }
            }
          }

          // SYSTEM
          if($scope.navData.menu[nav].id == "system"){
            for(var submenu in $scope.navData.menu[nav].submenu) {
              if($scope.navData.menu[nav].submenu[submenu].id == "license"){
                if(!supported_va.is_supported_dlva && !supported_va.is_supported_dmva){
                  $scope.navData.menu[nav].submenu[submenu].hide = true;
                }
              }
            }
          }
        }
      }
    };

    $scope.submitarea = function(){
      if(window.location.hash.indexOf("/setup/system/information") != -1 ||
        window.location.hash.indexOf("/setup/storage/disk_info") != -1 ||
        window.location.hash.indexOf("/setup/storage/smart") != -1 ||
        $scope.hideButtons) {
        return true;
      }
      else
        return false;
    };

    $scope._handleLoadDataError = function(httpReturn) {
      // //console.log('SetupController - success get data');
      // //console.log(httpReturn);
    };

    // Mobile 접근을 위해 미디어 쿼리 대신 처리 navigation 처리
    $scope.ShowNavi = false;
    // var window_width = angular.element($window);
    // window_width.bind('resize', function (event, data) {
    //   if( window.innerWidth > 900 ) {
    //     $scope.ShowNavi = false;
    //   }

    //   $scope.$apply();
    // });

    $scope.getSetupActiveXPreviewStyle = function() {
      if($scope.show_player == false) {
        return 'setup-hide-session-player';
      }

      if($scope.ShowNavi == true) {
        return 'setup-new-player-navigation';
      } else {
        return 'setup-new-player';
      }
    }

    $scope.getSetupPreviewStyle = function() {
      if($scope.ShowNavi == true) {
        return 'setup-new-player-navigation';
      } else {
        return 'setup-new-player';
      }
    }

    $rootScope.$on('player:rendering',function(){
      $scope.getSetupActiveXPreviewStyle();
    });

    $rootScope.$on('ai:database_tab:enter', function() {
      $scope.hideButtons = true;
    });

    $rootScope.$on('ai:database_tab:out', function() {
      $scope.hideButtons = false;
    });

    $scope.showNavigation = function() {
      if($scope.ShowNavi == false)
        $scope.ShowNavi = true;
      else
        $scope.ShowNavi = false;
    }


    $scope.activeCategory = function (id) {
      if (!$scope.navData) {
        return;
      }
      if (id === $scope.currentCategoryId) {
        return 'active';
      } else {
        return '';
      }
    };

    $scope.activeSubNav = function (id) {
      if (!$scope.navData) {
        return;
      }
      // var submenu = $scope.currentPageId.split('/')[2];
      // //console.log($scope.currentCategoryId);

      if (id === $scope.currentCategoryId) {
        return 'in';
      } else {
        return '';
      }
    };

    $scope.MainTitle = "";
    $scope.SubTitle = "";

    $scope.activePage = function(id) {
      if (!$scope.navData) {
        return;
      }
      var menu = $scope.navData.menu;
      var submenu = $scope.currentPageId;

      if (id === submenu) {
        if($scope.SubTitle == ""){
          for (var i = 0; i < menu.length ; i += 1) {
            for (var j = 0; j < menu[i].submenu.length ; j += 1) {
              if (menu[i].submenu[j].path === id) {
                $scope.SubTitle = menu[i].submenu[j].title;
                break;
              }
            }
          }
        }

        return 'active';
      } else {
        return '';
      }
    }

    $scope.clickedCategory = function (id) {
      $scope.currentCategoryId = id;
      // //console.log($scope.currentCategoryId);
    };

    $scope.orig_data;
    $scope.pageInit = function(data) {
      // 초기 데이터를 담는다.
      var hash = window.location.hash;
      hash = hash.replace("#", "");
      $scope.orig_data = angular.copy(data);

      // select를 다시 그린다. angularjs의 IE10 버그 중, option을 렌더링하지 못하는 문제에 대한 조치.
      var select = document.querySelectorAll('select');
      var select_display_status = '';
      for(var i = 0; i < select.length; i++) {
        select_display_status = select[i].style.display;
        select[i].style.display = 'none';
        select[i].style.display = select_display_status;
      }

      if(hash.indexOf("no_frame") > -1) {
        $rootScope.$broadcast('header:noframe');
      }
    };

    $scope.isChanged = function(data) {
      // 데이터를 비교한다.
      var page_data = angular.copy(data);

      if($scope.orig_data == undefined)
        return false;

      return !angular.equals($scope.orig_data, page_data);
    };

    var getSubmenuFromId = function(full_string) {
      var split_string = full_string.split('/');
      return split_string[2];
    }

    $scope.clickedSubNav = function (id, disable) {
      if(disable) {
        return;
      }

      //get child controller.
      var ChildController = angular.element(document.getElementById('ViewController')).scope();

      // if($scope.currentPageId.indexOf("/setup/camera/vcasetup") >= 0) {
      //   try{
      //     ChildController.data.xml = activexWidget.vca_get_player(ChildController.selChannel);
      //   } catch(exception) {
      //     alert("Failed to load VCA data from ActiveX Player.");
      //   }
      // }

      var isChanged = $scope.isChanged(ChildController.data);
      if($scope.currentPageId.indexOf('/setup/camera/analysis') == 0) {
        isChanged = ChildController.isChanged();
      }
      if( $scope.currentPageId.indexOf('/setup/camera/motion') == 0) {
        isChanged = ChildController.isChanged();
      }
      var modified_confirm_msg = 'Modified data is not saved if you change pages. \nAre you sure you want to move to a different page?';
      browserModule.getInternetExplorerVersion()<=8 ? modified_confirm_msg=modified_confirm_msg.replace(/\n/gi, "") : {/*Do nothing*/};

      if($scope.currentPageId != id && isChanged) {
        $rootScope.$broadcast('player:hide');
        confirmModal.show(modified_confirm_msg, 'sm').then(
          function(){
            if(getSubmenuFromId(id) == "record" && loginModule.pageAuthCheck("REC_SETUP") > 0) {
              alert(languageModule.getString("No Permission!"));
              return false;
            }

            //ok
            // $scope.currentPageId = id;
            $scope.pageNavigationTitle = $scope.getNavigationTitle();
            $scope.pageTitle = $scope.getPageTitle();
            $timeout(function(){
              $location.path(id);
            }, 500);
          },
          function(){
            //close
            if($scope.currentPageId.indexOf("/setup/camera/setup") >= 0 ) {
              var location = angular.element(document.getElementById('ViewController')).scope().tap_location;
              if(location != undefined && (location.indexOf("image") >= 0 || location.indexOf("exposure") >= 0)) {
                if(browserModule.isIE() && browserModule.getInternetExplorerVersion() != 9) {
                  $rootScope.$broadcast('player:show', 1);
                }
              }
            } else if($scope.currentPageId.indexOf("/setup/camera/vcasetup") >= 0 ) {
              var location = angular.element(document.getElementById('ViewController')).scope().tap_location;
              if(browserModule.isIE() && browserModule.getInternetExplorerVersion() != 9) {
                $rootScope.$broadcast('player:show', 2);
              }
            }
          }
        );
        return false;
      } else {
        if(getSubmenuFromId(id) == "record" && loginModule.pageAuthCheck("REC_SETUP") > 0) {
          alert(languageModule.getString("No Permission!"));
          return false;
        }

        $scope.pageNavigationTitle = $scope.getNavigationTitle();
        $scope.pageTitle = $scope.getPageTitle();


        // 검증용 임시.
        $location.path(id);
      }
    };

    $scope.nocache = function(){
      var d = new Date();
      $scope.timestamp_nocache = d.getTime();
      $scope.timestamp_nocache = "?" + $scope.timestamp_nocache;
    };

    $scope.getPageTitle = function () {
      if (!$scope.navData) {
        return;
      }
      var title = '',
          id = $scope.currentPageId,
          menu = $scope.navData.menu;
      $scope.menumap = $scope.currentPageId;

      for (var i = 0; i < menu.length ; i += 1) {
        for (var j = 0; j < menu[i].submenu.length ; j += 1) {
          if (menu[i].submenu[j].path === id) {
            if(infoModule.vendor == "VIDECON" && menu[i].submenu[j].title == "IMAGE SETUP")
              title = "CAMERA SETUP";
            else
              title = menu[i].submenu[j].title;
            break;
          }
        }
        if (title !== '') {
          break;
        }
      }
      return title;
    };

    if (!$scope.currentPageId) {
      if ($routeParams.category && $routeParams.page) {
        $scope.currentPageId = '/setup/' + $routeParams.category + '/' + $routeParams.page;
      } else {
        $scope.currentPageId = null;
      }
    }

    if (!$scope.currentCategoryId) {
      if ($routeParams.category) {
        $scope.currentCategoryId = $routeParams.category;
      } else {
        $scope.currentCategoryId = null;
      }
    }

    $scope.getNavigationTitle = function () {
      if (!$scope.navData) {
        return;
      }

      var title = '',
          id = $scope.currentPageId,
          menu = $scope.navData.menu;
      $scope.menumap = $scope.currentPageId;
      if(id.indexOf("no_frame") > -1) id = "/setup/camera/title";
          
      for (var i = 0; i < menu.length ; i += 1) {
        for (var j = 0; j < menu[i].submenu.length ; j += 1) {
          if (menu[i].submenu[j].path === id) {
            title = menu[i].title;
            break;
          }
        }
        if (title !== '') {
          break;
        }
        // //console.log(menu);
        $scope.MainTitle = menu[i+1].title;
      }

      return title;
    };

    if (!$scope.currentPageId) {
      if ($routeParams.category && $routeParams.page) {
        $scope.currentPageId = '/setup/' + $routeParams.category + '/' + $routeParams.page;
      } else {
        $scope.currentPageId = null;
      }
    }

    if (!$scope.currentCategoryId) {
      if ($routeParams.category) {
        $scope.currentCategoryId = $routeParams.category;
      } else {
        $scope.currentCategoryId = null;
      }
    }

    $scope.init = function () {
      $scope.showAddCamera = false;
      $scope.hideButtons = false;
    };

    $scope.$on('setup:validate', function(event, status, string) {
      $scope.validate_status = status;
      $scope.validate_string = string;
    });

    $scope.$on('setup:set:data', function(event, data) {
      //console.log($scope.data);
      var check_undefined = false;

      if($scope.data == undefined) {
        check_undefined = true;
      }

      for(var checkdata in $scope.data){
        if($scope.data[checkdata] == undefined) {
          check_undefined = true;
        }
      }

      if(check_undefined) {
        if(window.location.hash.indexOf("/setup/camera/installation") != -1) {
          //only work on camera installation page.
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
              //success
            break;
          }
        }
        //console.log("error");
      } else {
        //console.log("normal");
      }
      // httpModule.post($scope.action.api, $scope.data)
        // .then($scope.handleSetDataSuccess, $scope.handleSetDataError);
    });

    $scope.submit = function() {
      var ChildController = angular.element(document.getElementById('ViewController')).scope();

      if($scope.currentPageId.indexOf("/setup/camera/vcasetup") >= 0) {
        try{
          ChildController.data.xml = activexWidget.vca_get_player(ChildController.selChannel);
        } catch(exception) {
          alert("Failed to load VCA data from ActiveX Player.");
        }
      }

      if($scope.currentPageId.indexOf("/setup/network/ip") != -1) {
        ChildController.make_set_data();
        // ChildController.isChanged();
      }

      var isChanged = $scope.isChanged(ChildController.data);
      if($scope.currentPageId.indexOf('/setup/camera/analysis') == 0) {
        isChanged = ChildController.isChanged();
      }

      if( $scope.currentPageId.indexOf('/setup/camera/motion') == 0) {
        isChanged = isChanged || ChildController.isChanged();
      }

      if( $scope.currentPageId.indexOf('/setup/network/security') == 0) {
        isChanged = isChanged || ChildController.isChanged();
      }

      if(!isChanged
        && ($scope.currentPageId.indexOf('/setup/camera/installation') == -1)
        && ($scope.currentPageId.indexOf("/setup/storage/disk_oper") == -1)
        // && $scope.currentPageId.indexOf("/setup/camera/vcasetup") == -1
      ){
        return true;
      } else if($scope.currentPageId.indexOf("/setup/storage/disk_oper") != -1
        && (ChildController.converted_rtime_limit == undefined || ChildController.converted_rtime_limit == null || /^[0-9]+$/.test(ChildController.converted_rtime_limit) == false)) {
        noticeModal.show("WARNING", "Contains special characters in field!", "sm");
        return false;
      }
      $scope.data = angular.element(document.getElementById('ViewController')).scope().data;
      $scope.flag_saving = true;
      if($scope.currentPageId == "/setup/camera/installation" && (infoModule.getStatus() === 1)){
        $rootScope.$broadcast('setup:set:openmode');
      } else if($scope.currentPageId.indexOf("/setup/camera/vcasetup") != -1){
        $rootScope.$broadcast('setup:set:vcasetup');
      } else if($scope.currentPageId.indexOf("/setup/camera/installation_mode") != -1 && (infoModule.getStatus() === 1)){
        $rootScope.$broadcast('setup:set:installation_mode');
      } else if($scope.currentPageId.indexOf("/setup/camera/title") != -1 && (infoModule.getStatus() === 1)) {
        var is_empty_title = false;

        for(var i=0; i<infoModule.max_channel;i++) {
          if ($scope.data[i].name.replace(/ /gi, "").length <= 0) {
            is_empty_title = true;
          }
        }

        if(is_empty_title) {
          confirmModal.show("There is no input.\nDo you want to continue?").then(
            function(){
              //ok
              $rootScope.$broadcast('setup:set:data', $scope.data);
            },
            function(){
              //close
              $rootScope.$broadcast("setup:save:complete", false);
            }
          );
          return false;
        } else {
          $rootScope.$broadcast('setup:set:data', $scope.data);
        }

      } else if($scope.currentPageId.indexOf("/setup/camera/setup") != -1 && (infoModule.getStatus() === 1)) {
        var tmp_max_fps = 30;
        for(var i=0; i<$scope.data.stream.encoder_cnt; i++) {
          if(i==0 && $scope.data.stream.resolution.current[0] == $scope.data.stream.resolution.support[0].charAt(0)) {
            // 1st stream && 1st resolution is selected
            tmp_max_fps = tmp_max_fps=$scope.data.stream.fps.first_resol_maxfps;
          } else {
            tmp_max_fps = $scope.data.stream.fps.max[i];
          }

          if($scope.data.stream.fps.current[i] > tmp_max_fps) {
            noticeModal.show("NOTICE", "The available FPS is over. (" + "2~" + tmp_max_fps + ")");
            $scope.data.stream.fps.current[i] = tmp_max_fps;
            $scope.flag_saving = false;
            return;
          }

          if($scope.data.stream.fps.current[i] < 2) {
            noticeModal.show("NOTICE", "The available FPS is over. (" + "2~" + tmp_max_fps + ")");
            $scope.data.stream.fps.current[i] = 2;
            $scope.flag_saving = false;
            return;
          }
        }

        $rootScope.$broadcast('setup:set:data', $scope.data);
      } else if($scope.currentPageId.indexOf("/setup/camera/motion") != -1 && (infoModule.getStatus() === 1)) {
        
        $scope.data.smart_motion = ChildController.getSmartMotionData( ChildController.selChannel );
        $scope.data.motion = ChildController.getMotionData( ChildController.selChannel );

        $rootScope.$broadcast('setup:set:data', $scope.data);
      }else if($scope.currentPageId.indexOf("/setup/camera/analysis") != -1 && (infoModule.getStatus() === 1)) {
        
        var currentTab = ChildController.current_tabs;
        var currentChannel = ChildController.current_ch;

        if(currentTab == TAB_ACTIVATION) {
          // save activation tab
          ChildController.saveActivation();
          return true;
        } else if(currentTab == TAB_PROPERTY) {
          console.log("setupcontroller")
          if(ChildController.isCurrentAnalysisType("AI_BOX")
             || ChildController.isCurrentAnalysisType("AI_CAMERA")
             || ChildController.isCurrentAnalysisType("CLASSIC_VA")) {
               ChildController.saveXMLData(currentChannel);
               ChildController.saveProperty();
              //  return true;
             }
        } else if(currentTab == TAB_SCHEDULE) {
          ChildController.saveSchedule();
          // return true;
        } else if(currentTab == TAB_FRDATABASE) { 
          ChildController.saveFrDatabase();
          // return true;
        } else { // currentTab == TAB_LPRDATABASE
          ChildController.saveLprDatabase();
          // return true;
        }

        $rootScope.$broadcast('setup:set:data', $scope.data);
        return false;
      } else if($scope.currentPageId.indexOf("/setup/camera/motion") != -1 && (infoModule.getStatus() === 1)) {
        var selChannel = ChildController.selChannel;
        var clear_all  = "00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";

        if($scope.data[selChannel].area == clear_all) {
          noticeModal.show("WARNING", "If the motion sensor area is set to be fewer blocks than the minimum required,\nmotion detection does not register.", "sm");
          $scope.flag_saving = false;
          return false;
        } else {
          $rootScope.$broadcast('setup:set:data', $scope.data);
        }
        
      } else if($scope.currentPageId.indexOf("/setup/system/datetime") != -1 && (infoModule.getStatus() === 1)) {
        var scope = angular.element(document.getElementById('ViewController')).scope();
        var origTime = scope.datetime.timestamp;

        if(scope.origTime != undefined) {
          var origTime = scope.origTime.timestamp;
        }

        var targTime = scope.datetime.timestamp;
        var timeformat_original = null;
        var timeformat_current = null;
        var listener_checksession_success = null;

        if(origTime == targTime || scope.orig_data.timeform != scope.data.timeform){
          $rootScope.$broadcast('setup:set:data', $scope.data);
        }else {
          if(origTime < targTime) {
            loginModule.check_session_settime(targTime - origTime + 86400);

            httpModule.post('system/datetime/set_time', $scope.data)
            .then(function() {
              scope.origTime = angular.copy($scope.datetime);
            }, function() {
            });
          } else {
            httpModule.post('system/datetime/set_time', $scope.data)
           .then(function() {
             scope.origTime = angular.copy($scope.datetime);
            }, function() {
             ////console.log('fail');
            });
          }

        }

      } else if($scope.currentPageId.indexOf("/setup/event/notification") != -1) {
        var scope = angular.element(document.getElementById("ViewController")).scope();

        var index_sched = 0;
        var index_day = 0;

        for(var index_sched = 0; index_sched < 10; index_sched++){
          for(var index_day = 0; index_day < 7; index_day++){
            if(parseInt(scope.data.email.sched[index_sched].from_h) > parseInt(scope.data.email.sched[index_sched].to_h)
              || (parseInt(scope.data.email.sched[index_sched].from_h) == parseInt(scope.data.email.sched[index_sched].to_h)
                  && parseInt(scope.data.email.sched[index_sched].from_m) > parseInt(scope.data.email.sched[index_sched].to_m))){
              noticeModal.show("ERROR", "Start time cannot be set later than the end time.");
              $scope.flag_saving = false;
              return;
            }
          }
        }

        $rootScope.$broadcast('setup:set:data', $scope.data);
      } else if($scope.currentPageId.indexOf("/setup/user/management") != -1) {
        $scope.flag_saving = false;
        doubleLoginModule.loginUserCheck(0, 0, 0,
          function(){
            $rootScope.$broadcast('setup:set:data', $scope.data);
            $scope.flag_saving = true;
          });
        // confirmModal.show("There is no input.\nDo you want to continue?").then(
        //   function(){
        //     //ok
        //     $rootScope.$broadcast('setup:set:data', $scope.data);
        //   },
        //   function(){
        //     //close
        //     $rootScope.$broadcast("setup:save:complete", false);
        //   }
        // );
        //$rootScope.$broadcast('setup:set:data', $scope.data);
      } else if($scope.currentPageId.indexOf("/setup/network/ip") != -1) {
        if(ChildController.pool_start2 < 2 || ChildController.pool_start2 > 254) {
          noticeModal.show("NOTICE", "Check the pool address. (2 ~ 254)");
          $scope.flag_saving = false;
          return false;
        }
        if(ChildController.pool_end2 < 2 || ChildController.pool_end2 > 254) {
          noticeModal.show("NOTICE", "Check the pool address. (2 ~ 254)");
          $scope.flag_saving = false;
          return false;
        }
        if(ChildController.pool_start2 > ChildController.pool_end2) {
          noticeModal.show("NOTICE", "Setting is invalid.\nPlease resetting.");
          $scope.flag_saving = false;
          return false;
        }
        if(ChildController.pool_start2 == undefined || ChildController.pool_end2 == undefined) {
          noticeModal.show("NOTICE", "Setting is invalid.\nPlease resetting.");
          $scope.flag_saving = false;
          return false;
        }

        $rootScope.$broadcast('setup:set:data', $scope.data);
      } else {
        $rootScope.$broadcast('setup:set:data', $scope.data);
      }

    };

    var FuncSuccessRegist = function() {
      // alert('ajax 처리완료');
    };

    var FuncFailRegist = function() {
      // alert('ajax 처리불가');
    };

    $scope.setupPagereset = function() {
      if(window.location.hash.indexOf("/setup/camera/installation") != -1 && window.location.hash.indexOf("/setup/camera/installation_mode") == 0){
        $rootScope.$broadcast('setup:cancel:openmode');
      } else if(window.location.hash.indexOf("/setup/camera/setup") != -1) {
        var pageController = angular.element(document.getElementById('setupPage')).scope();
        pageController.initAPI(pageController.action);

        $rootScope.$broadcast('setup:cancel:camerasetup');
      } else if(window.location.hash.indexOf("/setup/camera/analysis") != -1) {
        // var pageController = angular.element(document.getElementById('setupPage')).scope();
        // pageController.initAPI(pageController.action);
        var ChildController = angular.element(document.getElementById('ViewController')).scope();
        ChildController.cancel();
      } else if(window.location.hash.indexOf("/setup/network/security") != -1) {
        var pageController = angular.element(document.getElementById('setupPage')).scope();
        var ChildController = angular.element(document.getElementById('ViewController')).scope();
        pageController.initAPI(pageController.action);
        ChildController.nac_cancel();
      } else {
        var pageController = angular.element(document.getElementById('setupPage')).scope();
        pageController.initAPI(pageController.action);
        // //console.log(pageController.action);
        // $rootScope.$broadcast('setup:set:data', $scope.data);
      }
    };

    $scope.$on("setup:openmode:addcamera", function(event,data) {
      $scope.showAddCamera = true;
      //console.log("setup:openmode:addcamera");

    });

    $scope.$on("setup:openmode:closecamera", function(event,data) {
      $scope.setupPageclose();
      //console.log("setup:openmode:closecamera");
    });

    $scope.$on("setup:save:complete", function(event, data) {
      $scope.flag_saving = false;
      if($scope.currentPageId.indexOf("/setup/camera/vcasetup") >= 0){
        $rootScope.$broadcast('player:show', 2);
      } else if ($scope.currentPageId.indexOf("/setup/camera/analysis") >= 0) {
        var ChildController = angular.element(document.getElementById('ViewController')).scope();
        if (ChildController.isCurrentAnalysisType("BUILT_IN") == true) {

        } else {
          if(ChildController.isCheckedFrLprAlgorithm()) {
            $rootScope.$broadcast('player:hide', 2);
            // console.log("setupc hide");
          } else {
            // console.log("setupc show");
            $rootScope.$broadcast('player:show', 2);
          }
        }

      }
      //$scope.setupPagereset();
    })

    $rootScope.$broadcast('setup:get:data', function(event, data) {
      $scope.origData = data;
    });

    $scope.setupPageclose = function() {
      $scope.showAddCamera = false;
      $scope.$broadcast("setup:openmode:closeaddcamera");
    };

    var set_model = "navigation/setup_ipx.json";

    if(infoModule.getModelName().indexOf("IPX") >= 0 && infoModule.getModelName().indexOf("M4") >= 0) {
      infoModule.getBoardType() === 'A' ? set_model = "navigation/setup_ipxm4_a_type.json"
        : set_model = "navigation/setup_ipxm4_b_type.json";
      if(infoModule.max_channel == 16){
        infoModule.getBoardType() === 'A' ? set_model = "navigation/setup_ipxm4_a_type_fisheye.json"
          : set_model = "navigation/setup_ipxm4_b_type_fisheye.json";
      }
    }

    if(infoModule.vendor.indexOf("VIDECON") >= 0) set_model = "navigation/setup_videcon.json";
    // NVR 에서 VA SETUP 복구전까진 아래 내용 삭제
    /*
        {
          "title": "VCA SETUP",
          "path": "/setup/camera/vcasetup",
          "id" : "vcasetup",
          "templateUrl": "",
          "controller": "",
          "disable" : false,
          "hide" : false
        }
    */
    httpModule.get(set_model)
      .then($scope._handleLoadDataSuccess, $scope._handleLoadDataError);
  });
