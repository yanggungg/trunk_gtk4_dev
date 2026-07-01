'use strict';

angular.module('webra.modal.algorithm', [])
.factory('aiboxAlgorithmSetting', function($modal, loginModule){
  var module = {};

  var init_modal = function(param_aibox_data,
                            param_activate_data,
                            param_target_aibox_mac,
                            param_cam_data,
                            param_define_analysistype,
                            param_support_algorithm_list,
                            param_cancel_callback,
                            param_ok_callback) {
    return $modal.open({
      templateUrl: 'views/modal/analytics/aibox_algorithm_setting.html',
      controller: 'aiboxAlgorithmSettingControl',
      size: "lg",
      backdrop: "static",
      keyboard: false,
      resolve: {
        param_aibox_data: function(){
          return param_aibox_data;
        },
        param_activate_data: function(){
          return param_activate_data;
        },
        param_target_aibox_mac: function(){
          return param_target_aibox_mac;
        },
        param_define_analysistype: function(){
          return param_define_analysistype;
        },
        param_support_algorithm_list : function(){
          return param_support_algorithm_list;
        },
        param_cam_data: function(){
          return param_cam_data;
        },
        param_cancel_callback: function(){
          return param_cancel_callback;
        },
        param_ok_callback: function(){
          return param_ok_callback;
        }
      }
    });
  }

  module.show = function(param_aibox_data,
                         param_activate_data, 
                         param_target_aibox_mac, 
                         param_cam_data, 
                         param_define_analysistype,
                         param_support_algorithm_list,
                         param_cancel_callback,
                         param_ok_callback){
    loginModule.hidePlayer();
    return init_modal(param_aibox_data, 
                      param_activate_data, 
                      param_target_aibox_mac,
                      param_cam_data,
                      param_define_analysistype,
                      param_support_algorithm_list,
                      param_cancel_callback,
                      param_ok_callback).result;
  };

  return module;
})
.controller('aiboxAlgorithmSettingControl', function($scope, 
                                                     $modalInstance, 
                                                     $timeout,
                                                     param_aibox_data, 
                                                     param_activate_data, 
                                                     param_target_aibox_mac, 
                                                     param_cam_data, 
                                                     param_define_analysistype,
                                                     param_cancel_callback,
                                                     param_ok_callback,
                                                     param_support_algorithm_list,
                                                     loginModule,
                                                     languageModule,
                                                     httpModule,
                                                     noticeModal,
                                                     callAfterRendering) {
  var ANALYTICS_TYPE = param_define_analysistype;
  
  $scope.isAlgorithmChange = false;
  $scope.activate_data = param_activate_data;
  // $scope.aibox_data = param_aibox_data;
  //hard copy... angular.copy is not working.
  $scope.aibox_data = new Array();
  $scope.backup_aibox_data = new Array();

  for(var ch=0; ch<$scope.MaxChannel; ch++) {
    $scope.aibox_data.push({
      algorithm: param_aibox_data[ch].algorithm,
      owner: param_aibox_data[ch].owner,
      addr: param_aibox_data[ch].addr,
      mac: param_aibox_data[ch].mac
    });

    $scope.backup_aibox_data.push({
      algorithm: param_aibox_data[ch].algorithm,
      owner: param_aibox_data[ch].owner,
      addr: param_aibox_data[ch].addr,
      mac: param_aibox_data[ch].mac
    });

  }

  $scope.cam_data = param_cam_data;
  $scope.cancel_callback = param_cancel_callback;
  $scope.ok_callback = param_ok_callback;

  var _is_support_algorithm = function(type){
    for( var i in param_support_algorithm_list ){
      if( param_support_algorithm_list[i] == type )
        return true;
    }
    return false;
  }

  var _generate_support_algorithm_list = function( algorithm_list ){
    var tmp_count = 0;
    var tmp_list = {};
    for( var i = 0; i <  algorithm_list.count ; i++ ){
      if ( _is_support_algorithm( algorithm_list[i].type ) ){
        tmp_list[tmp_count] = algorithm_list[i];
        tmp_count++;
      }
    }

    tmp_list.count = tmp_count;

    return tmp_list;
  }

  //fetch aibox data from set
  $scope.isAlgorithmChange=true;
  var date = new Date();
  var timestamp = date.getTime() + date.getMilliseconds();
  var rand = Math.floor(Math.random() * 10000) + 1;
  var url = "/cgi-bin/webra.fcgi?camera/analysis/load_aibox";
  httpModule.get(url+ "?" +timestamp+rand)
            .then(function(response){
              var resp_aibox_data = response.data.data.aibox;
              if ($scope.optionAlgorithm == undefined) {
                $scope.optionAlgorithm = new Array();
              }
              
              for(var ch=0; ch<$scope.MaxChannel; ch++) {
                if($scope.optionAlgorithm[ch]) {$scope.optionAlgorithm[ch].length=0;}
                
                if($scope.optionAlgorithm[ch] == undefined) {
                  $scope.optionAlgorithm[ch] = new Array();
                } else {
                  $scope.optionAlgorithm[ch].length = 0;
                }
                
                for(var index_algorithm=0; index_algorithm<resp_aibox_data[ch].support_algorithm.count; index_algorithm++) {
                  for( var j in param_support_algorithm_list ){
                    if ( param_support_algorithm_list[j] == resp_aibox_data[ch].support_algorithm[index_algorithm].type ){
                      $scope.optionAlgorithm[ch].push(resp_aibox_data[ch].support_algorithm[index_algorithm]);
                }
              }
                }

                if ( !_is_support_algorithm(resp_aibox_data[ch].algorithm_type) ){
                  $scope.aibox_data[ch].algorithm = "";
                }
              }

              

              callAfterRendering.apply($scope, function(){
                _allocateAlgorithm(resp_aibox_data);

                $scope.isAlgorithmChange=false;
              });

            }, function(error) {
              //console.log(error);
              if (error.status == 506) { // WEBRA_HOST_RETURN_DVR_IN_SETUP
                noticeModal.show("NOTICE", "NVR setup is being configured by local administrator.!", "sm");
              } else {
                noticeModal.show("NOTICE", "Network Error occured.", "sm");
              }

              for(var ch=0; ch<$scope.MaxChannel; ch++) {
                $scope.aibox_data[ch].algorithm = $scope.backup_aibox_data[ch].algorithm;
              }
              $scope.isAlgorithmChange=false;

              $modalInstance.dismiss('cancel');
            })

  function _allocateAlgorithm(param_data) {
    for(var ch=0; ch<$scope.MaxChannel; ch++) {
      if($scope.aibox_data[ch] != undefined) {
        $scope.aibox_data[ch].algorithm = "";

        if(param_data[ch].algorithm != undefined) {
          //asign algorithm value
          $scope.aibox_data[ch].algorithm = param_data[ch].algorithm;
          
          //control current algorithm with vanilla JS.
          //this code handle angularJS rendering bug.
          var index_of_option = 0;
          var text = "";

          for(var i=0; i<$scope.optionAlgorithm[ch].length; i++) {
            if($scope.optionAlgorithm[ch][i].value == $scope.aibox_data[ch].algorithm) {
              text = $scope.optionAlgorithm[ch][i].text;
            }
          }

          for(var i=0; i<document.getElementById("select_algorithm_"+ch).options.length; i++) {
            if(document.getElementById("select_algorithm_"+ch).options[i].text == text) {
              index_of_option = i;
            }
          }
          
          document.getElementById("select_algorithm_"+ch).value = ""+index_of_option;
        }

      }
    }

  }

  $scope.isAvailableChannel = function(param_channel){
    return ($scope.aibox_data[param_channel].mac == param_target_aibox_mac);
  }

  $scope.getEngineLabel = function(param_channel){
    var type = $scope.activate_data[param_channel].type;
    var result = "NONE";

     type == ANALYTICS_TYPE.AI_BOX ? result = languageModule.getString("AI BOX")
    :type == ANALYTICS_TYPE.AI_CAMERA ? result = languageModule.getString("AI CAM")
    :type == ANALYTICS_TYPE.BUILT_IN ? result = languageModule.getString("BUILT IN")
    :type == ANALYTICS_TYPE.CLASSIC_VA ? result = languageModule.getString("CLASSIC VA")
    : result = languageModule.getString("NONE");

    return result;
  }

  $scope.algorithmChangeHandler = function(param_channel){
    $scope.isAlgorithmChange = true;
    
    var url = "camera/analysis/save_aibox_algorithm";

    // var params = {
    //   aibox: $scope.aibox_data
    // }
    var data_aibox = $scope.aibox_data[param_channel];
    var params = {
      aibox: {
        channel: param_channel,
        addr: data_aibox.addr,
        mac: data_aibox.mac,
        algorithm: data_aibox.algorithm
      }
    }

    httpModule.post(url, params)
              .then(function(response) {
                var resp_aibox_data = response.data.data.aibox;
                if ($scope.optionAlgorithm == undefined) {
                  $scope.optionAlgorithm = new Array();
                }
                
                for(var ch=0; ch<$scope.MaxChannel; ch++) {
                  if($scope.optionAlgorithm[ch]) {$scope.optionAlgorithm[ch].length=0;}
                  
                  if($scope.optionAlgorithm[ch] == undefined) {
                    $scope.optionAlgorithm[ch] = new Array();
                  } else {
                    $scope.optionAlgorithm[ch].length = 0;
                  }
                  
                  var algorithm_list = _generate_support_algorithm_list(resp_aibox_data[ch].support_algorithm);
                  for(var index_algorithm=0; index_algorithm<algorithm_list.count; index_algorithm++) {
                    // $scope.optionAlgorithm[ch].push(resp_aibox_data[ch].support_algorithm[index_algorithm]);
                    $scope.optionAlgorithm[ch][index_algorithm] = algorithm_list[index_algorithm];
                  }
                }

                callAfterRendering.apply($scope, function(){
                  _allocateAlgorithm(resp_aibox_data);

                  $scope.isAlgorithmChange=false;
                });

              }, function(error) {
                //console.log(error);
                if (error.status == 506) { // WEBRA_HOST_RETURN_DVR_IN_SETUP
                  noticeModal.show("NOTICE", "NVR setup is being configured by local administrator.!", "sm");
                } else {
                  noticeModal.show("NOTICE", "Network Error occured.", "sm");
                }

                for(var ch=0; ch<$scope.MaxChannel; ch++) {
                  $scope.aibox_data[ch].algorithm = $scope.backup_aibox_data[ch].algorithm;
                }
                $scope.isAlgorithmChange=false;

                $modalInstance.dismiss('cancel');
              });
  }

  $scope.cantSelectableAlgorithm = function(param_algorithm){
    if (param_algorithm.disable == 1) return false;
    else return true;
  }

  $scope.close = function() {
    if(typeof $scope.cancel_callback == 'function') {
      $scope.cancel_callback($scope.backup_aibox_data);
    }

    $modalInstance.dismiss('cancel');
  };

  $scope.ok = function() {
    if(typeof $scope.ok_callback == 'function') {
      $scope.ok_callback($scope.aibox_data);
    }

    $modalInstance.close(param_aibox_data, param_activate_data, param_target_aibox_mac);
    loginModule.showPlayer();
  };
});