'use strict';
// TODO.
// 나중에 위젯과 서비스를 분리 해야함.
angular.module('webra.widget.trustsite.service', [
    'gettext',
    'webra.module.http',
    'webra.module.browser',
    'webra.module.info',
    'webra.module.login',
    'webra.module.language',
    'webra.module.cookie',
    'webra.module.time',
    'webra.module.validate'
  ])
  .factory('trustsiteWidget', [
      'loginModule',
      '$http',
      '$rootScope',
      'infoModule',
      'gettextCatalog',
      'httpModule',
      '$routeParams',
      'languageModule',
      'cookieModule',
      'timeModule1',
      'validateModule',
    function(loginModule, $http, $rootScope, infoModule, gettextCatalog, httpModule, $routeParams, languageModule, cookieModule, timeModule1, validateModule) {
      var _module = {};
      
      var _connection = new ConnectionInfo();

      _module.getString = function(string) {
        return languageModule.getString(string);
      };

      _module.getActivexInfo = function() {
        var timestamp = new Date().getTime();
        var activexjson = {};
        var params = "";
        var option = "";
        return $http.get("./activex/AxManifest.json?" + timestamp,params, option);
      };

      _module.get_connectionInfo = function() {
        return _connection;
      };

      _module.check_validate = function(ip) {
        if(ip == null || ip == undefined){
          return;
        }
        
        var check_ip = validateModule.ip(ip);
        if(check_ip) {
          return 1;
        } else {
          return 0;
        }
      };

      return _module;
    }
  ]);

var player_activex = angular.module('webra.widget.trustsite.directive', []);

player_activex.controller('TrustSiteController', [
  '$scope',
  '$window',
  'trustsiteWidget',
  'timeModule1',
  function($scope, $window, trustsiteWidget, timeModule1, loginModule) {
    
  }]);



player_activex.directive('trustSite',
  function($compile, trustsiteWidget, cookieModule) {
    return {
      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      controller: 'TrustSiteController',
      transclude: true,
      link: function($scope, iElm, iAttrs, controller) {

        function trust_check() {
          var activex = document.getElementById("trustsite");
          if(activex){
            var host = window.location.hostname;
            var protocol = window.location.protocol;
            if(protocol.indexOf("https") >= 0){
              protocol = "https";
            } else {
              protocol = "http";
            }
            var port = window.location.port;

            var check_host = trustsiteWidget.check_validate(host);
            try {
              document.getElementById('trustsite').style.display = "none";
              var status = activex.CheckTrustSite(check_host, protocol, host, port);
              if(status == 2) {
                window.open('about:blank', '_top').close();
              } else if(status == 1) {
                window.location.reload();
              }

            } catch(ERR) {
              setTimeout(trust_check, 1000);
            }
            
          }
        }

        var info = trustsiteWidget.get_connectionInfo();

        var RenderHtml = function(info, iAttrs) {
          var Player = cookieModule.getCookie('player');
          if(Player == 0) {
            if(info.get_ActivexVersion() == undefined){
              trustsiteWidget.getActivexInfo().success(function(data) {
                var TrustInfo = data.data.regtrustsite;
                var template = TrustSiteTemplate(TrustInfo);

                iElm.html(template);
                $compile(iElm.contents())($scope);
                // playVideo(iAttrs.page);
                var urlhost = location.hostname;
                var Trustax = document.getElementById("trustsite");
                if(Trustax != null) {
                  trust_check();
                }

              }).error(function() {
              });
            } else {
              iElm.html(ActivexTemplate(info, iAttrs.page, iAttrs.hide));
              $compile(iElm.contents())($scope);
              // playVideo(iAttrs.page);
            }
          } else {
            setTimeout(function() {
              RenderHtml(info, iAttrs);
            },1000);
          }

        };

        var TrustSiteTemplate = function(info) {
          var tmp = "";

          tmp += "<div style='width : 100%; height : 0px; margin-top:80px; position: absolute;' >";
          tmp += '  <object' + ' classid="CLSID:' + info.ClassId + '"' + ' id="trustsite"' + ' codebase="./activex/WebViewer.exe#version=' + info.VersionString + '"' + ' width="100%" height="0"' + ' hspace="0"' + ' vspace="0">'
            + "<div style='text-align: center;'><a href='/activex/WebViewer.exe'>"
            + trustsiteWidget.getString("If the player does not automatically download, please click here to download and manually install the player.");
            + "</a></div>"
            + '</object>';
          tmp += "</div>";
          return tmp;
        };

        RenderHtml(info, iAttrs);

      }
    };
  });

angular.module('webra.widget.trustsite', [
    'webra.widget.trustsite.service',
    'webra.widget.trustsite.directive'
  ])
  .run(function(trustsiteWidget) {


  });
