/**************************************************************************
  title : parameter from caller
  text  : parameter from caller
**************************************************************************/
'use strict';

angular.module('webra.modal.aibox_connection_info',[])
  .factory('aiboxConnectionInfoModal', function ($modal, loginModule, browserModule) {
    var module = {};

    var init_modal = function(url, ctrl, callback_ok) {
      var modalInstance = $modal.open({
        templateUrl: url,
        controller: ctrl,
        size : 'hg',
        backdrop : 'static',
        keyboard : true,
        resolve: {
          modal_param: function() {
            return {
              ok : callback_ok
            };
          }
        }
      });

      loginModule.hidePlayer();

      return modalInstance;
    };

    module.show = function(param_callback_ok) {
      var modalInstance = init_modal('views/modal/aibox_connection_status.html', 'AiboxConnectionInfoCtrl', param_callback_ok);
      return modalInstance;
    };

    return module;
  })
  .controller('AiboxConnectionInfoCtrl', function($scope, $rootScope, $modalInstance, httpModule, infoModule,languageModule, modal_param){
    $scope.chs = [];
    $scope.is_loaded = false;
    $scope.is_loading = true;

    $scope.loading_img_style = function(){
      return {
        height:30*infoModule.max_channel+'px',
        'line-height':30*infoModule.max_channel+'px',
        'text-align':'center'
      }
    }

    var getStatusView = function( status ,host_url, mac , inner_ip ){
      status = parseInt(status);
      var view_obj = {
        status_text : "OFF",
        view_class : "",
        host_url : "-",
        mac : "-",
        use_link : false
      };

      switch( status ){
        case infoModule.aibox_trouble_status.NF_AIBOX_CONNECTING :
          view_obj.status_text = "CONNECTING"; //after fix
          view_obj.mac = mac;
          break;
        case infoModule.aibox_trouble_status.NF_AIBOX_CONN_SUCCESS :
          view_obj.status_text = "NORMAL";
          view_obj.host_url = host_url;
          view_obj.mac = mac;
          view_obj.use_link = true;
          break;
        case infoModule.aibox_trouble_status.NF_AIBOX_CONN_FAILED :
          view_obj.status_text = languageModule.getString("Please check the AI BOX's network connection.")+"("+inner_ip+")";
          view_obj.mac = mac;
          view_obj.host_url = "ERROR";
          view_obj.view_class = "status_disconnect";
          break;
        case infoModule.aibox_trouble_status.NF_AIBOX_STREAM_CONN_FAILED :
          view_obj.status_text = "Please check the video source settings by accessing the AI BOX via a web browser.";
          view_obj.host_url = host_url;
          view_obj.mac = mac;
          view_obj.use_link = true;
          view_obj.view_class = "status_stream_dismatch";
          break;
        case infoModule.aibox_trouble_status.NF_AIBOX_CONFIG_OFF :
        case infoModule.aibox_trouble_status.NF_AIBOX_CONFIG_ON :
        default :
          break;
      }

      return view_obj;
    }
    
    function ch(title, status, host_url, mac, inner_ip){
      this.title = title;
      this.status = status;

      var view = getStatusView(status, host_url, mac , inner_ip );
      this.status_text = view.status_text;
      this.view_class = view.view_class;
      this.host_url = view.host_url;
      this.mac = view.mac;
      this.use_link = view.use_link;
    };

    
    var onRequestSuccess = function(response){
      // console.log("success");
      // console.log(response);
      $scope.is_loaded = true;

      var tableInfo = response.data.data;

      $scope.chs = [];

      for( var i = 0 ; i < infoModule.max_channel; i++ ){

        var title     = tableInfo.cam[i],
            status    = tableInfo.aibox.aibox_trouble[i],
            host_url  = tableInfo.aibox[i].host_url,
            mac       = tableInfo.aibox[i].mac,
            inner_ip  = tableInfo.aibox[i].inner_ip;
        
        $scope.chs.push(
          new ch(title, status, host_url, mac, inner_ip)
        );
      }


    }

    var onRequestFail = function(response){
      // console.log("fail");
      // console.log(response);

    }

    $scope.getAiBoxConnectionStatus = function(){
      var fcgi = "/cgi-bin/webra.fcgi",
          timestamp = new Date().getTime() + new Date().getMilliseconds(),
          rand = Math.floor(Math.random() * 10000) + 1,
          query = "camera/analysis/aibox_trouble_info";

      var url = fcgi + "?" + query + "?" + ( timestamp + rand ) ;

      httpModule.get(url)
                .then(
                  onRequestSuccess,
                  onRequestFail
                );
    }

    $scope.ok = function(){
      if( typeof modal_param.ok == "function" ){
        modal_param.ok();
      }
      $modalInstance.dismiss('close');
    }

    
    $scope.$on('aibox:aibox_connection_info:update', function(event){
      $scope.getAiBoxConnectionStatus();
    });
    

    $scope.init = function(){
      $scope.getAiBoxConnectionStatus();
    }

    $scope.init();

  });

