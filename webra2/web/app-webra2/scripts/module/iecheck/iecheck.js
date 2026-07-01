/**************************************************************************
    IE Browser Check module
**************************************************************************/
'use strict';

angular.module('webra.module.browser',[
  ])
  .factory('browserModule', function () {
    var Check = {};

    Check.getInternetExplorerVersion = function()
    {
      var rv = -1;
      if (navigator.appName == 'Microsoft Internet Explorer')
      {
        var ua = navigator.userAgent;
        var re  = new RegExp("MSIE ([0-9]{1,}[\.0-9]{0,})");
        if (re.exec(ua) != null)
          rv = parseFloat( RegExp.$1 );
      }
      else if (navigator.appName == 'Netscape')
      {
        var ua = navigator.userAgent;
        var re  = new RegExp("Trident/.*rv:([0-9]{1,}[\.0-9]{0,})");
        if (re.exec(ua) != null)
          rv = parseFloat( RegExp.$1 );
      }
      return rv;
    };

    Check.isIE = function() {
      return ((navigator.appName == 'Microsoft Internet Explorer') || ((navigator.appName == 'Netscape') && (new RegExp("Trident/.*rv:([0-9]{1,}[\.0-9]{0,})").exec(navigator.userAgent) != null)));
    };

    Check.isNonActivexSupportBrowser = function() {
      if( window.webraExternalModule ){
        return window.webraExternalModule.isModuleSupportBrowser !== undefined ? window.webraExternalModule.isModuleSupportBrowser : false 
      }

      return false
      ;
    };

    Check.getBrowserName = function(){
      var agt = navigator.userAgent.toLowerCase();
      if (agt.indexOf("chrome") != -1) return 'Chrome';
      if (agt.indexOf("opera") != -1) return 'Opera';
      if (agt.indexOf("staroffice") != -1) return 'Star Office';
      if (agt.indexOf("webtv") != -1) return 'WebTV';
      if (agt.indexOf("beonex") != -1) return 'Beonex';
      if (agt.indexOf("chimera") != -1) return 'Chimera';
      if (agt.indexOf("netpositive") != -1) return 'NetPositive';
      if (agt.indexOf("phoenix") != -1) return 'Phoenix';
      if (agt.indexOf("firefox") != -1) return 'Firefox';
      if (agt.indexOf("safari") != -1) return 'Safari';
      if (agt.indexOf("skipstone") != -1) return 'SkipStone';
      if (agt.indexOf("msie") != -1) return 'Internet Explorer';
      if (agt.indexOf("netscape") != -1) return 'Netscape';
      if (agt.indexOf("mozilla/5.0") != -1) return 'Mozilla';
    };

    return Check;
  }).run(function(browserModule) {
    window.browserModule = browserModule;
  });