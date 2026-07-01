'use strict';

angular.module('webra.module.callAfterRendering', [
  ])
  .factory('callAfterRendering', function($timeout) {
    var render = {};

    render.apply = function(param_scope, param_callback) {
      if (typeof param_callback != "function") {return false;}
      
      //Call callback function after $apply or $digest.
      if(param_scope.$$phase == '$apply' || param_scope.$$phase == '$digest') {
        $timeout(function(){
          render.apply(param_scope, param_callback);
        }, 300);
      } else {
        param_callback();
      }
    }

    return render;
  })