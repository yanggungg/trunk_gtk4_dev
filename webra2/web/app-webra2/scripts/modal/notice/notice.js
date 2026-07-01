/**************************************************************************
  title : parameter from caller
  text  : parameter from caller
**************************************************************************/
'use strict';

angular.module('webra.modal.notice',[])
  .factory('noticeModal', function ($modal, loginModule, browserModule) {
    var module = {};

    var init_modal = function(url, ctrl, size, title, modal_texts, callback_ok, callback_close, data, btn_disable) {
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
          modal_texts: function () {
            return modal_texts;
          },
          callback_close: function() {
            return callback_close;
          },
          callback_ok: function() {
            return callback_ok;
          },
          data : function(){
            return data;
          },
          btn_disable: function() {
            return btn_disable;
          }
        }
      });

      loginModule.hidePlayer();

      return modalInstance;
    };

    module.show = function(title, modal_texts, size, param_callback_ok, param_callback_close, data, btn_disable) {
      size==undefined ? size="sm" : {};
      if ( typeof modal_texts  == "string" ){
        if( browserModule.isIE() ){
         browserModule.getInternetExplorerVersion()<=8 ? modal_texts=modal_texts.replace(/\n/gi, " ") : {/*Do nothing*/};
        }
        modal_texts = [modal_texts];
      }

      var modalInstance = init_modal('views/modal/notice_temp.html', 'ShowNoticeCtrl', size, title, modal_texts, param_callback_ok, param_callback_close, data, btn_disable);
      return modalInstance;
    };

    return module;
  })
  .controller('ShowNoticeCtrl', function ($rootScope, $scope, $modalInstance, title, modal_texts, callback_ok, callback_close, data,loginModule, btn_disable) {
    $scope.modal_title = title
    $scope.modal_texts = modal_texts;
    $scope.showOk = true;
	$scope.notice_btn_disable = btn_disable;

    if( data != null ){
      var keys = Object.keys(data);

      for ( var i in keys ){
        if( data[keys[i]] != null ){
          $scope[keys[i]] = data[keys[i]];
        }
      }
    }

    $scope.close = function () {
      $rootScope.$broadcast("notice:dismiss");

      if (typeof callback_close === "function") {callback_close();}

      $modalInstance.dismiss('cancel');

    };
    $scope.ok = function () {
      $rootScope.$broadcast("notice:dismiss");

      if (typeof callback_ok === "function") {callback_ok();}

      $modalInstance.close();
    };

    $scope.$on("notice:hide", function(event, data) {
      $scope.ok();
    });

  });
