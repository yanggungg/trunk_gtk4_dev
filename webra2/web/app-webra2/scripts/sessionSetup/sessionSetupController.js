'use strict';

angular.module('webra.sessionsetup', [
    'webra.module.cookie',
    'webra.module.language',
    'webra.module.info',
    'webra.module.browser',
    'webra.module.browser',
    'webra.widget.player.activex.service',
    'webra.widget.player.value'
  ])
  .controller('SessionSetupCtrl',
    function ($scope, $cookies, cookieModule, languageModule, infoModule, browserModule, $log, $modal, activexWidget, PLAYER_TYPE) {
      $scope.playerType = PLAYER_TYPE;

      $scope.isNonActivexSupportBrowser = browserModule.isNonActivexSupportBrowser();
      
      $scope.$on("device:info:maxchannel", function(event, data) {
        $scope.MaxChannel = infoModule.getMaxChannel();
      });

      $scope.$on("system:language", function(event, data) {
        $scope.LanguageList = languageModule.lang_list;

        for(var lang in $scope.LanguageList){
          $scope.LanguageList[lang].value = languageModule.getString($scope.LanguageList[lang].key);
        }
      });

      $scope.initPage = function() {
        cookieModule.initCookie();
        $scope.MaxChannel = infoModule.getMaxChannel();
        $scope.cookieData = cookieModule.getCookieList();

        $scope.isIE = browserModule.isIE();

        getLanguage();

        $scope.changePlayer();

      };

      $scope.changePlayer = function() {
        if($scope.cookieData.player != PLAYER_TYPE.ACTIVEX){
          $scope.isAxPlayer = false;
        } else {
          $scope.isAxPlayer = true;
        }
      };

      var getLanguage = function() {
        if(infoModule.getSystemLanguage() != "" && languageModule.getlang != null) {
          $scope.LanguageList = languageModule.lang_list;

          for(var lang in $scope.LanguageList){
            $scope.LanguageList[lang].value = languageModule.getString($scope.LanguageList[lang].key);
          }
          $scope.systemLang = infoModule.getSystemLanguage();
          if($scope.cookieData != undefined)
            $scope.cookieData.sessionLang = languageModule.getlang.toUpperCase();
        } else {
          setTimeout(getLanguage,100);
        }
      }

      $scope.submit = function() {
        var refresh = false;

        //modified check start.
        var cookie_keys = ["player", "render", "file_format", "audio_sync", "audio_channel", "AspectRatio", "iframe", "stream", "snapshotLocation", "videoLocation", "pos_display", "pos_display_time", "pos_font_size", "ptz", "timeline"];
        var flag_changed = false;

        for(var index_key in cookie_keys) {
          if (cookieModule.getCookie(cookie_keys[index_key]) != $scope.cookieData[cookie_keys[index_key]]) {
            flag_changed = true;
          }
        }

        if(cookieModule.getCookie("Language") != $scope.cookieData.sessionLang){
          flag_changed = true;
        }

        if(flag_changed == false) {
          return;
        }
        //modified check end.

        cookieModule.setCookie("player" , $scope.cookieData.player, 100000);
        cookieModule.setCookie("render" , $scope.cookieData.render, 100000);
        cookieModule.setCookie("file_format" , $scope.cookieData.file_format, 100000);
        cookieModule.setCookie("audio_sync" , $scope.cookieData.audio_sync, 100000);
        cookieModule.setCookie("audio_channel" , $scope.cookieData.audio_channel, 100000);
        cookieModule.setCookie("AspectRatio" , $scope.cookieData.AspectRatio, 100000);
        cookieModule.setCookie("iframe" , $scope.cookieData.iframe, 100000);
        cookieModule.setCookie("stream" , $scope.cookieData.stream, 100000);
        cookieModule.setCookie("snapshotLocation" , $scope.cookieData.snapshotLocation, 100000);
        cookieModule.setCookie("videoLocation" , $scope.cookieData.videoLocation, 100000);
        cookieModule.setCookie("pos_display", $scope.cookieData.pos_display, 100000);
        cookieModule.setCookie("pos_display_time", $scope.cookieData.pos_display_time, 100000);
        cookieModule.setCookie("pos_font_size", $scope.cookieData.pos_font_size, 100000);
        cookieModule.setCookie("ptz" , $scope.cookieData.ptz, 100000);
        cookieModule.setCookie("timeline", $scope.cookieData.timeline, 100000);

        if(cookieModule.getCookie("Language") != $scope.cookieData.sessionLang){
          refresh = true;
        }

        if($scope.cookieData.ptz == 1)
            $scope.showLeftMenu ='show';
        else $scope.showLeftMenu = 'hide';
        if($scope.cookieData.timeline == 1)
            $scope.showRightMenu = 'show';
        else $scope.showRightMenu = 'hide';

        cookieModule.setCookie("Language" , $scope.cookieData.sessionLang, 100000);

        var modalInstance = init_modal('views/modal/save_success.html', 'SessionSaveSuccessCtrl', 'sm');

        if(refresh){
          modalInstance.result.then(function () {
            window.location.reload();
          }, function () {
            window.location.reload();
            $log.info('Modal dismissed at: ' + new Date());
          });
        }

      };

      var init_modal = function(url, ctrl, size) {
        var modalInstance = $modal.open({
          animation: $scope.animationsEnabled,
          templateUrl: url,
          controller: ctrl,
          size : size,
          backdrop : 'static'
        });

        return modalInstance;
      };

      $scope.changeAudioChannel = function() {
      };

      $scope.setDownloadLocation_snapshot = function(){
        var path = activexWidget.SelectFolder('c:\\');
        if(path != "")
          $scope.cookieData.snapshotLocation = path;

      }

      $scope.setDownloadLocation_video = function(){
        var path = activexWidget.SelectFolder('c:\\');
        if(path != "")
          $scope.cookieData.videoLocation = path;
      }
  })
  .controller('SessionSaveSuccessCtrl', function ($scope, $modalInstance) {
    $scope.close = function () {
      $modalInstance.dismiss('cancel');
    };
  });
