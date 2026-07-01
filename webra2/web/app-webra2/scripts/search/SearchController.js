'use strict';

angular.module('webra.search', [
    'webra.search.time',
    // 'webra.search.thumbnail',
    'webra.search.event',
    'webra.search.pos',
    'webra.search.aidetect',
    'webra.widget.player.value',
    'webra.module.cookie'
  ])
  .controller('SearchCtrl',
    function ($scope, $location, $routeParams, infoModule, cookieModule, PLAYER_TYPE) {
      $scope.tabs = [
        {
          id: 'time',
          lang: 'TIME',
          page: 'search/time.html',
          active: true,
          disable: false,
          hide: false
        },
        // {
        //   id: 'thumbnail',
        //   lang: 'THUMBNAIL SEARCH',
        //   page: 'search/thumbnail.html',
        //   active: false,
        //   disable: true
        // },
        {
          id: 'event',
          lang: 'EVENT',
          page: 'search/event.html',
          active: false,
          disable: false,
          hide: false
        },
        {
          id: 'pos',
          lang: 'TEXT',
          page: 'search/pos.html',
          active: false,
          disable: false,
          hide: false
        },
        {
          id: 'aidetect',
          lang: 'AI ANALYTICS',
          page: 'search/ai_detection.html',
          active: false,
          disable: false,
          hide: false
        }
      ];

      $scope.playerType = PLAYER_TYPE; 
      $scope.show_player = parseInt(cookieModule.getCookie('player'));

      //va = dmva + dlva + aibox + aicam
      $scope.supported_va = infoModule.supported_va;
      $scope.is_activated_dlva = infoModule.activated_license.is_activated_dlva;
      $scope.currSearchPage = $scope.tabs[0].page;
      
      $scope.init = function() {
        $scope.route();
      };
      
      $scope.route = function() {
        var routeTab = null;
        if ($routeParams.submenu) {
          for (var i in $scope.tabs) {
            if ($scope.tabs[i].id == $routeParams.submenu) {
              routeTab = i;
              break;
            }
          }

          if (routeTab != null) {
            $scope.currSearchPage = $scope.tabs[routeTab].page;
            $scope.tabs[routeTab].active = true;
          } else {
            if($routeParams.starttime && $routeParams.endtime) {
              $location.path('search/' + $scope.tabs[0].id+"?starttime="+$routeParams.starttime+"&endtime="+$routeParams.endtime);
            } else {
              $location.path('search/' + $scope.tabs[0].id);
            }
            
          }
        }
        
        if(!( $scope.supported_va.is_supported_dlva || $scope.supported_va.is_supported_aibox || $scope.supported_va.is_supported_aicam ) ) {
          $scope.tabs[3].hide = true;
        }
        // if(!$scope.is_activated_dlva) {
        //   // $scope.tabs[3].active = false;
        //   $scope.tabs[3].disable = true;
        // }
      };

      $scope.selectTab = function(id) {
        $location.path('search/' + id);
      };

      $scope.init();
    }
  );

