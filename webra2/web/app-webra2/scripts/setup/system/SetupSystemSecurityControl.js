'use strict';

angular.module('webra.setup.system.security', [
  ])
  .controller('SetupSystemSecurityCtrl', function ($scope, infoModule) {
    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    $scope.support_id_selection_method = false;
    $scope.support_user_id_rule = false;
    $scope.support_pass_rule = false;
    $scope.display_account_security_title = false;
    $scope.display_data_security_title = false;

    var _layout_setting_to_ipxm4 = function(){
      $scope.support_id_selection_method = true;
      $scope.support_user_id_rule = true;
      $scope.support_pass_rule = true;
      $scope.display_account_security_title = true;
      $scope.display_data_security_title = true;
    }

    var _layout_setting_to_default = function(){
      $scope.support_id_selection_method = true;
      $scope.support_user_id_rule = true;
      $scope.support_pass_rule = true;
      $scope.display_account_security_title = true;
      $scope.display_data_security_title = true;
    }

    $scope._is_support_password_check_when_search = function() {
      var modelname = infoModule.getModelName();
      var vendor = infoModule.getVendorName();

      var result = false;

      vendor.indexOf("VIDECON")>=0 ? result=true : result=false;

      return result;
    }

    $scope._is_support_dual_login = function() {
      var modelname = infoModule.getModelName();
      var vendor = infoModule.getVendorName();

      var result = true;

      vendor.indexOf('CBC')>=0 ? result=true : result=false;

      return result;
    }

    $scope.initController = function(data) {
      $scope.audio = $scope.data.security.support_audio;
      $scope.snapshot = $scope.data.security.support_snapshot;
      // $scope.login_search = $scope.data.security.login_search_arch;
      // $scope.enhanced_pwd = $scope.data.security.enhanced_pw;
      // $scope.enhanced_id = $scope.data.security.enhanced_id;
      // $scope.id_input_method = $scope.data.security.id_input_method;

      $scope.support_password_check_when_search = $scope._is_support_password_check_when_search();
      $scope.init_values();

      $scope.pageInit($scope.data);

      var modelName = infoModule.getModelName();

      modelName.indexOf("IPX")>=0&&modelName.indexOf("M4")>=0 ? _layout_setting_to_ipxm4()
      : _layout_setting_to_default();
      
      $scope.support_pass_rule = !$scope._is_support_password_check_when_search();
    };
    $scope.init_values = function(){
      $scope.data.security.support_audio = Boolean($scope.audio);
      $scope.data.security.support_snapshot = Boolean($scope.snapshot);
      // $scope.data.security.login_search_arch = Boolean($scope.login_search);
      // $scope.data.security.enhanced_pw = Boolean($scope.enhanced_pwd);
      // $scope.data.security.enhanced_id = Boolean($scope.enhanced_id);
      // $scope.data.security.id_input_method = parseInt($scope.id_input_method);
    }

    $scope.set_audio = function(val){
      $scope.data.security.support_audio = Boolean(val);
    }
    $scope.set_snapshot = function(val){
      $scope.data.security.support_snapshot = Boolean(val);
    }
    // $scope.set_enhanced_pwd = function(val){
    //   $scope.data.security.enhanced_pw = Boolean(val);
    // }
    // $scope.set_enhanced_id = function(val){
    //   $scope.data.security.enhanced_id = Boolean(val);
    // }
    // $scope.set_id_input_method = function(val){
    //   $scope.data.security.id_input_method = parseInt(val);
    // }
    // $scope.set_login_search_arch = function(val){
    //   $scope.data.security.login_search_arch = Boolean(val);
    // }

  });
