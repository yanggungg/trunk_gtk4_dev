/**************************************************************************
  title : parameter from caller
  text  : parameter from caller
**************************************************************************/
'use strict';

angular.module('webra.modal.notice2',[])
  .factory('noticeModal2', function ($modal) {
    var module = {};

    var init_modal = function(url, ctrl, size, title, text, text2) {
      var modalInstance = $modal.open({
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        resolve: {
          title: function () {
            return title;
          },
          text: function () {
            return text;
          },
          text2: function () {
            return text2;
          }
        }
      });

      return modalInstance;
    };

    module.show = function(title, text, text2, size) {
      if(size == undefined)
        size = "sm";

      var modalInstance = init_modal('views/modal/notice_temp2.html', 'ShowNoticeCtrl2', size, title, text, text2);

    };

    return module;
  })
  .controller('ShowNoticeCtrl2', function ($rootScope, $scope, $modalInstance, title, text, text2) {
    $scope.modal_title = title
    $scope.modal_text = text;
    $scope.modal_text2 = text2;

    $scope.close = function () {
      $rootScope.$broadcast('player:show', 1);
      $modalInstance.dismiss('cancel');
    };
    $scope.ok = function () {
      $rootScope.$broadcast('player:show', 1);
      $modalInstance.close();
    };
    
    $scope.$on("notice:hide", function(event, data) {
      $scope.ok();
    });

  });