'use strict';

angular.module('webra.widget.canvas', [])
.value('canvasConfigValue', {
  DIRECTION : {
    BOTTOM_TO_TOP : -1,
    TOP_TO_BOTTOM : 1
  }
})
.directive( 'layableCanvas',
          ['$document',
          '$compile',
          '$rootScope',
          'infoModule',
          'scmModule',
          'httpModule',
          'browserModule',
          'loginModule',
          'languageModule',
          'canvasConfigValue',
  function( $document, $compile, $rootScope, infoModule ,scmModule, httpModule, browserModule, loginModule, languageModule , canvasConfigValue){
    return {
      restrict : 'A',
      link : function( scope , element, iAttrs ){
        var config = null;


        function _getLayer( layerConfig, layerLevel ) {
          var layer = document.createElement("DIV");
          layer.style.position = "absolute";
          layer.style.left = "0";
          layer.style.top = "0";

          var canvas = document.createElement("CANVAS");
          canvas.width = iAttrs.width;
          canvas.height = iAttrs.height;

          
          layer.appendChild( canvas );
          
          return layer;
        }

        function _makeTopToBottom(){
          var layerLevel = 0;
          for ( var i = 0; i < config.layers.length; i++ ){
            element.append( _getLayer( config.layers[i], layerLevel ) );
            layerLevel++;
          }
        }

        function _makeBottomToTop(){
          var layerLevel = 0;
          for ( var i = config.layers.length - 1; i >= 0; i-- ){
            element.append( _getLayer( config.layers[i], layerLevel ) );
            layerLevel++;
          }
        }

        var init = function(){
          config = scope[iAttrs.config];
          
          element[0].style.position = "relative";
          element[0].style.width = iAttrs.width + "px";
          element[0].style.height = iAttrs.height + "px";
          element[0].style.overflow = "hidden";

          // BROWSER CHECK 
          var ieVersion = browserModule.getInternetExplorerVersion();
          if(0<ieVersion && ieVersion<10) { //not support canvas
            template = "<span>not support Internet Explorer "+ieVersion+". Please using Chrome Browser.</span>";
            element.html( template );
            return;
          }

          if( config.direction == canvasConfigValue.DIRECTION.BOTTOM_TO_TOP ){
            _makeBottomToTop();
          }else{
            _makeTopToBottom();
          }

        }

        init();
      }
    }
}] )