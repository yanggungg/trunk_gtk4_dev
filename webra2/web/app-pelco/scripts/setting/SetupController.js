'use strict';

angular.module('setup', ['http.service', 'setup.page'])
  .controller('SetupCtrl', function ($scope, $routeParams, HttpService, $http, Get_db, Set_db, Modal_window,$location,LoginService,UserService) {
    $scope.ver = "1.0.0";
    $scope._handleLoadDataSuccess = function(httpReturn) {
      // console.log('SetupController - success get data');
      // console.log(httpReturn.data);
      $scope.navData = httpReturn.data;
      $scope.pageTitle = $scope.getPageTitle();
      
    };


    $scope._handleLoadDataError = function(httpReturn) {
      // console.log('SetupController - error');
      // console.log(httpReturn);
    };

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
      var submenu = $scope.currentPageId.split('/')[2];
      if (id === submenu) {
        return 'in';
      } else {
        return '';
      }
    };

    $scope.activePage = function(id) {
      if (!$scope.navData) {
        return;
      }
      var submenu = $scope.currentPageId.split('/')[2];

      if(LoginService.loginGroup == "ADMIN"){
        if(submenu == id) {
          // console.log(submenu);
          if(id == 'system')
            return 'menushow_left';
          else
            return 'menushow';
            
        } else {
          if(id == 'system')
            return 'menuhide_left';
          else
            return 'menuhide';
        }
      } else if(LoginService.loginGroup == "OPERATOR") {
        if(submenu == id) {
          // console.log(submenu);
          if(id == 'system')
            return 'menushow_left';
          else
            return 'menushow';
            
        } else {
          if(id == 'system')
            return 'menuhide_left';
          else if(id == 'stream')
            return 'menuhide_n_admin';
          else
            return 'menuhide';
        }
      } else {
        if(submenu == id) {
          // console.log(submenu);
          if(id == 'system')
            return 'menushow_left';
          else
            return 'menushow';
            
        } else {
          if(id == 'system')
            return 'menuhide_left';
          else if(id == 'event')
            return 'menuhide_n_admin';
          else
            return 'menuhide';
        }
      }
      
      
      
      // var submenu = $scope.currentPageId;
      if (id === submenu) {
        return 'active';
      } else {
        return '';
      }
    }

  
    $scope.clickedSubNav = function (submenuid , menuid) {
      $scope.hideMenu(menuid);
        
        if(LoginService.pagemodified == false){
        
          // $scope.currentPageId = submenuid;
          $scope.selectedPageId= menuid;
          $location.path(submenuid);
          
          // console.log($scope.selectedPageId);
          // $('#'+menuid+'_li').css({"border-weight":"0px"});
        }
        else{
            setTimeout(function() {
              var answer = confirm($scope.Lang["There are unsaved changes on this page."] + "\n" + $scope.Lang["Are you sure you want to leave this page?"]);
            
              if (answer) {
                // $scope.currentPageId = submenuid;
                // $scope.selectedPageId= menuid;
                // console.log($scope.selectedPageId);
                // $('#'+menuid+'_li').css({"border-weight":"0px"});
                $scope.$apply(function(){
                $scope.selectedPageId= menuid;
                $location.path(submenuid);
                });
                
                LoginService.pagemodified = false;
                // window.location.hash='#'+$scope.currentPageId;
              }
              else{
                console.log($scope.currentPageId);
                console.log($scope.selectedPageId);
                // $location.path(submenuid);
                // window.location = '/#'+$scope.currentPageId;
              }
            },10);
        }
      
      
      
    };

    var pageTimer = function() {

    };

    $scope.myBold = function(id) {

      if($scope.selectedPageId == id)
      {
        
        // return 'dropdown-selected';
        return 'active';
      }  
      else
        return 'dropdown';
    };

    

    $scope.checkGroup = function(id) {
      if(LoginService.loginGroup != "ADMIN" && id == "user"){
        return true;
      }
      else if(id=="event"&&(LoginService.loginGroup == "VIEWER"||LoginService.loginGroup == "OPERATOR")){
        return true;
      }
      else {
        return false;
      }
    };
    $scope.checkGroup_for_submenu = function(id){
      if(LoginService.loginGroup!="ADMIN"&&id=='/setup/system/backup'){
        return true;
      }
      else if($scope.audioch == 0&&id=='/setup/stream/audio'){
        return true;
      }
      else if($scope.relaych == 0&&id=='/setup/event/relay'){
        return true;
      }
      else if($scope.alarmch == 0&&id=='/setup/event/alarm'){
        return true;
      }
      else{
        return false;
      }

    }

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

    $scope.init = function () {
      // console.log('init called');
      $scope.audioch = UserService.audioMaxch;
      $scope.relaych = UserService.relayMaxch;
      $scope.alarmch = UserService.alarmMaxch;
      // Modal_window.show("loading");
      // $('.loadingfixed ').appendTo($("body"));
    };

    $scope.submit = function() {
      // console.log('submit called');
      var result = "";

      //DB set하기전 db attribute에서 값을 가지고와서 cgi에 전달할 string을 만든다.
      result = Set_db.db($scope.menumap);

      // console.log(result);


      if (result == 'undefined' || result == "") return;
      // result에 완성된 query를 http post방식 전송
      HttpService.post(result);
    };

    var FuncSuccessRegist = function() {
      alert('ajax 처리완료');
    };

    var FuncFailRegist = function() {
      alert('ajax 처리불가');
    };


    $scope.reset = function() {
      // console.log('reset called');
    };

    $scope.showMenu = function(id) {
      if(id == "system")
        $scope.system_menu_over();
      else if(id == "network")
        $scope.network_menu_over();
      else if(id == "camconfig")
        $scope.camconfig_menu_over();
      else if(id == "stream")
        $scope.stream_menu_over();
      else if(id == "user")
        $scope.user_menu_over();
      else if(id == "event")
        $scope.event_menu_over();
      // $scope.selectedPageId
    };

    $scope.hideMenu = function(id) {
      $scope.system_menu_leave();
      $scope.network_menu_leave();
      $scope.camconfig_menu_leave();
      $scope.stream_menu_leave();
      $scope.user_menu_leave();
      $scope.event_menu_leave();
    };

    $scope.system_menu_over = function(){
      $('#system_dropdown').show();
    };

    $scope.system_menu_leave = function() {
      $('#system_dropdown').hide();
    };


    $scope.network_menu_over = function(){
      $('#network_dropdown').show();
    };

    $scope.network_menu_leave = function() {
      $('#network_dropdown').hide();
    };

    $scope.camconfig_menu_over = function(){
      $('#camconfig_dropdown').show();
    };

    $scope.camconfig_menu_leave = function() {
      $('#camconfig_dropdown').hide();
    };

    $scope.stream_menu_over = function(){
      $('#stream_dropdown').show();
    };

    $scope.stream_menu_leave = function() {
      $('#stream_dropdown').hide();
    };

    $scope.user_menu_over = function(){
      $('#user_dropdown').show();
    };

    $scope.user_menu_leave = function() {
      $('#user_dropdown').hide();
    };

    $scope.event_menu_over = function(){
      $('#event_dropdown').show();
    };

    $scope.event_menu_leave = function() {
      $('#event_dropdown').hide();
    };
    
    HttpService.get('mock/setup.json')
      .then($scope._handleLoadDataSuccess, $scope._handleLoadDataError);

    window.onbeforeunload = function (event) {
      if(LoginService.pagemodified == false){


      }
      else{
        var message = 'Sure you want to leave?';
        if (typeof event == 'undefined') {
          event = window.event;
        }
        if (event) {
          event.returnValue = message;
        }  
        LoginService.pagemodified = true;
      }
      
      return message;
    }

    $scope.$on('settingChanged',function(){
      // console.log("data changed!");
      LoginService.pagemodified = true;
      UserService.broadcastSessionExpire();
    });
    // $scope.$on('$locationChangeStart', function (event, next, current) {
    //     event.preventDefault();
    //     var answer = confirm("Are you sure you want to leave this page?")
    //     if (answer) {
    //         $location.url($location.url(next).hash());
    //     }
    // });
  });
