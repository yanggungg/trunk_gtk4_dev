/* 
 * v.header.js
 * -------------
 * 
 */

define([], function () {

  'use strict';

  var view = WebView.View.extend({
    renderNavigation: function(global) {
      $('.globalNavigationMenu').removeClass('on');
      $('.globalNavigationMenu.' + global).addClass('on');
    },

    init: function() {
      var agt=navigator.userAgent.toLowerCase();
      if (agt.indexOf("msie") != -1) {
        
      } else {
        $('#gnbSearch').hide();
      }
    }
  });

  return view;
});

