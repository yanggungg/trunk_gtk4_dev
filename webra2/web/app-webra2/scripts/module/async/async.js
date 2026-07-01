/**************************************************************************

**************************************************************************/
'use strict';

angular.module('webra.module.async',[])
  .service('asyncModule', function() {
    return {
      loadData: function(url, callbackFunc) {
        var request;
        
        function handler() {
          if(this.readyState == 4) {
            if(this.status == 200) {
              var jsonObj = JSON.parse(this.responseText);
              // json으로만 돌려줌.... 일반 text처리가 필요할땐 어쩌지...
              callbackFunc(jsonObj);
            }
          }
        }

        if (window.XMLHttpRequest) {
          try {
            request = new XMLHttpRequest();
          } catch (ex) {
            request = new window.ActiveXObject("Microsoft.XMLHTTP");
          }
        } else {
        }
        if(window.addEventListener) {
          request.addEventListener("load", function(data) {  
            var jsonObj = JSON.parse(request.responseText);
            // json으로만 돌려줌.... 일반 text처리가 필요할땐 어쩌지...
            callbackFunc(jsonObj);
          }, false);
          
          request.addEventListener("error", function() {  
            
          }, false);
        } else if(window.attachEvent) {
          request.onreadystatechange = handler;
        }

        request.open("GET", url, false);
        request.send();  
      }
    };
  });
