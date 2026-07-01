'use strict';

angular.module('webra.widget.serverlist.service', [
    'webra.widget.serverlist.value'
  ])
  .factory('ServerList', [
    '$rootScope',
    '$http',
    'new_api_url',
    'old_api_url',
    'old_cam_api_url',
    function ($rootScope, $http, new_api_url, old_api_url, old_cam_api_url) {
      var _module = {};
      // _ServerListRaw 에 원본 리스트를 담아두고 사용.
      var _ServerListRaw = new Array();

      _module.init = function() {
        //console.log('%c init Server List ', 'font-size: 200%; background: #222; color: #bada55');
      };

      _module.httpService = function(url, params, option, callback) {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        url = url + "?" + timestamp + rand;

        $http
          .get(url,params,option)
          .success(function(data) {
            //console.log("Connection success : " + url);
            // Network Status 는 1초마다 가지고 올 필요가 없음.
            // API Request 후 SCM Callback Msg 로 데이터가 오는 구조이다.
            callback(data);

            //_module.Network_status_Notification(_network_status);

            return true;
          })
          .error(function(data) {
            //console.log("Connection fail");
            //console.log(data);
          });

          return false;
      };

      _module.get_ServerList = function() {
        var params = "";
        var option = "";
        var url = "mock/serverlist.json";

        _module.httpService(url, params, option, _module.callback_serverlist)

      };

      _module.callback_serverlist = function(data) {
        $rootScope.$broadcast('Server_List', data);
      };

      return _module;
    }
  ]);

// webra.widget.serverlist value define
angular.module('webra.widget.serverlist.value', [])
  .value('new_api_url', '/cgi-bin/webra.fcgi?')
  .value('old_api_url', '/cgi-bin/webra_fcgi.fcgi?')
  .value('old_cam_api_url', '/cgi-bin/action.fcgi?');

var ServerListModule = angular.module('webra.widget.serverlist.directive', []);

ServerListModule.controller('ServerListModuleController', ['$scope','ServerList', function($scope, ServerList){
  //UI Controller
  // IP 정보.
  // RTSP, WEB PORT
  // ID , PASS 기억하기.
  // Label, unique key
  // node 연결관계
  // 각 채널별 정보.(따로 가지고 있어야 할듯.)
  // 카메라가 바뀌는건? 어떻게? 확인?
  // 지원 범위 모델은??
  //
  ServerList.get_ServerList();

  $scope.$on('Server_List', function(event, data) {
    ServerList._ServerListRaw = data;

    $scope.ServerListData = ServerList._ServerListRaw;
    //console.log($scope.ServerListData);
  });

  $scope.showitem = function(id) {
    //console.log(id);
  };

  $scope.initEvent = function(id) {
    setTimeout(function(){
      $scope.$apply(function() {
        $(".player_box").sortable({
          connectWith : '.player_box',
          revert: true,
          receive: function (event, ui) { // add this handler
            var getName = ui.item.context.innerText;
            if($(this).children().length > 1){
              for(var i = 0 ; i < $(this).children().length ; i++ ) {
                var nodeName = $(this).children()[i];
                //// console.log(nodeName);

                nodeName = $(nodeName).text();

                var check = nodeName.indexOf(getName, -1);

                if(check == -1){
                  $(this).children()[i].remove()
                }
              }

              if($(this).children().length > 1) {
                $(this).children()[0].remove()
              }
            }
          },
          change : function(event, ui) {
            //// console.log(ui);
          },
          update : function(event, ui) {
            //console.log("update");

            //어디서 받았는지 확인하기.
            //console.log(event.target.id);

            // 타겟이 NVR, DVR, 카메라 단독일때의 시나리오를 결정해야함.
            var ch = 0;
            if(ui.item[0].attributes.ch != undefined) {
              ch = ui.item[0].attributes.ch.value;
            }

            var info = {
              "target" : event.target.id,
              "device_type" : ui.item[0].attributes.device_type.value,
              "ip" : ui.item[0].attributes.ip.value,
              "rtsp" : ui.item[0].attributes.rtsp.value,
              "web" : ui.item[0].attributes.web.value,
              "ch" : ch
            }
            //어떤항목을 전달할건지
            //// console.log(ui.item[0].attributes);
            //
            //// console.log(ui.item[0].attributes.device_type.nodeName);
            //// console.log(ui.item[0].attributes.device_type.value);
            //// console.log(ui.item[0].attributes.ip.nodeName);
            //// console.log(ui.item[0].attributes.ip.value);
            //// console.log(ui.item[0].attributes.rtsp.nodeName);
            //// console.log(ui.item[0].attributes.rtsp.value);
            //// console.log(ui.item[0].attributes.web.nodeName);
            //// console.log(ui.item[0].attributes.web.value);
            //console.log(info);
          }

        });

        $( "#" + id ).draggable({
          connectToSortable : '.player_box',
          helper: 'clone',
          start: function(event, ui) {
            //Activex 숨기고
          },
          stop: function(event, ui) {
            //Activex 활성화
            //달라진건 connection 처리 해야함.
          },
          revert: "invalid"

        });
      });
    },10);
  };
}]);

  var ServerListControlTemplate_maker = function() {
    var tmp = "";
    tmp += "<div ng-repeat='server in ServerListData'>";
    tmp +=   "<div style='cursor:move;' ng-click='showitem(server.id)'>{{server.label}}({{server.id}})</div>";
    tmp +=   "<ul ng-repeat='device in server.children'>";
    tmp +=     "<div class='ui-state-default' style='cursor:move;' device_type='{{device.type}}' ip='{{device.ip}}' web='{{device.web}}' rtsp='{{device.rtsp}}' id='{{device.id}}' ng-click='showitem(device.id)' ng-init='initEvent(device.id)'>{{device.label}}({{device.id}})</div>"
    tmp +=     "<li ng-repeat='item in device.children'>";
    tmp +=       "<div class='ui-state-default' style='cursor:move;' ch='item.ch' device_type='{{item.type}}' ip='{{device.ip}}' web='{{device.web}}' rtsp='{{device.rtsp}}' id='{{item.id}}' ng-click='showitem(item.id)' ng-init='initEvent(item.id)'>{{item.label}} - ({{item.id}})</div>"
    tmp +=     "</li>";
    tmp +=   "</ul>";
    tmp += "</div>";

    return tmp;
  }

  ServerListModule.directive('toolbarServerList', function($compile, ServerList){
    return {
      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      controller : 'ServerListModuleController',
      transclude : true,

      link: function($scope, iElm, iAttrs, controller) {

        iElm.html(ServerListControlTemplate_maker());

        $compile(iElm.contents())($scope);

      }
    };
  });

  angular.module('webra.widget.serverlist.filter', []);

  angular.module('webra.widget.serverlist',
                  ['webra.widget.serverlist.value',
                  'webra.widget.serverlist.service',
                  'webra.widget.serverlist.directive',
                  'webra.widget.serverlist.filter'])
  .run(function (ServerList) {
    ServerList.init();
  });

