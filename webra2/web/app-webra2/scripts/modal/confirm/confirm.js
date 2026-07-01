/**************************************************************************
  title : parameter from caller
  text  : parameter from caller

  usage : confirmModal.shoe('text', 'size')
            .then( success(), dismiss() )
**************************************************************************/
'use strict';

angular.module('webra.modal.confirm',[])
  .factory('confirmModal', function ($modal, browserModule) {
    var module = {};

    var init_modal = function(url, ctrl, size, text, callback_ok, callback_close) {
      var modalInstance = $modal.open({
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        resolve: {
          text: function () {
            return text;
          },
          callback_close: function() {
            return callback_close;
          },
          callback_ok: function() {
            return callback_ok;
          }
        }
      });

      return modalInstance;
    };

    module.show = function(text, size, param_callback_ok, param_callback_close) {
      size==undefined ? size="sm" : {};
      if( browserModule.isIE() ){
      browserModule.getInternetExplorerVersion()<=8 ? text=text.replace(/\n/gi, " ") : {/*Do nothing*/};
      }

      var modalInstance = init_modal('views/modal/confirm.html', 'ShowConfirmCtrl', size, text, param_callback_ok, param_callback_close);

      return modalInstance.result;
    };

    return module;
  })
  .controller('ShowConfirmCtrl', function ($scope, $modalInstance, languageModule, browserModule, text, callback_ok, callback_close) {
    $scope.modal_text = languageModule.getString(text);
    
    $scope.close = function () {

      if (typeof callback_close === "function") {callback_close();}

      $modalInstance.dismiss('cancel');
    };
    $scope.ok = function () {

      if (typeof callback_ok === "function") {callback_ok();}

      $modalInstance.close();
    };
  });
