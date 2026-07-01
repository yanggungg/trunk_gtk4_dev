'use strict';

angular.module('webra.setup.display.osd', [
    'webra.module.language'
  ])
  .controller('SetupDisplayOsdCtrl', function ($scope, languageModule, cookieModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.initController = function(data) {
      $scope.language_list = new Array(languageModule.lang_list.length);
      for(var i = 0; i < languageModule.lang_list.length; i++){
        $scope.language_list[i] = {
          'key': languageModule.lang_list[i].key,
          'value': languageModule.getString(languageModule.lang_list[i].key)
        };
      }

      $scope.pageInit($scope.data);
    };
    $scope.set_lang = function(val){
      $scope.data.lang = val;
      cookieModule.setCookie("Language", val, 100000);
    }
  });
