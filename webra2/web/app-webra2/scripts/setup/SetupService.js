'use strict';

angular.module('setup.service', [])
  .factory('SetupService', function() {
    var SetupService = {};

    SetupService.$scope = null;
    SetupService._listeners = {};

    /**
     * Initialize Notes Controller
     * @param $scope, current controller scope
     */
    SetupService.init = function($scope) {
      //console.log('init in service');
      this.$scope = $scope;
      //this.addEventListener - submit, cancel, unload
      this.$scope.$on('$destroy', this.destory.bind(this));
    };

    /**
     * Initialize listeners needs to be overrided by the subclass.
     * Don't forget to call _super() to activate
     */
    SetupService.addEventListener = function(type, listener) {
      //console.log('addEventListener in service');
      if (!this._listeners[type]) {
        this._listeneres[type] = [];
      }
      this._listeners[type].push(listener);
      this.$scope.$on(type, listener);
    };

    SetupService.removeEventListener = function(type, listener) {
      //console.log('removeEventListener in service');
      // 기본적으로 $scope가 제거될때 해당 $scope의 EventListener가 제거됨.
      // $on했을 때 return 값인 function을 실행시키면 해당하는 eventListener가 제거됨.
      //this.$scope.$(type, listener);
    };

    /**
     * Use this function to define all scope objects.
     * Give a way to instantaly view whats available
     * publicly on the scope.
     */
    SetupService.defineScope = function() {
      //console.log('defineScope in service');
    };

    /**
     * Triggered when controller is about
     * to be destroyed, clear all remaining values.
     */
    SetupService.destory = function() {
      //console.log('destroy in service');
      //this.removeEventListener - submit, cancel, unload
    };
    return SetupService;
  });