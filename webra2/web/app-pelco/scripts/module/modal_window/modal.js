/**************************************************************************
    modal window module
**************************************************************************/
'use strict';

angular.module('webraApp.modal',[])
  .factory('Modal_window', function () {
    var Modal = {};

  Modal.show = function(target) {
    var init_player = setInterval(function() {
      if(document.getElementById('nlive_ax')) {
        $('#activex_window').hide();
        clearInterval(init_player);
      }

    },10);
    setTimeout(function() {
      clearInterval(init_player);
    },2000);
    
    $('#' + target).modal('show');
    $('.fixedVersion ').appendTo($("body"));
  };

  Modal.hide = function(target) {
    $('#' + target).modal('hide');
    $('#activex_window').show();
    
  };

    return Modal;
  });