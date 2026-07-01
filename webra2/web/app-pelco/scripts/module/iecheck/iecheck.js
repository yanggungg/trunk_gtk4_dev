

angular.module('webraApp.iecheck',[])
  .factory('IEcheck', function () {
    var Check = {};

    Check.iecheck = function(){
      var name = navigator.userAgent.toLowerCase();
      // console.log(navigator.userAgent);
      // console.log(navigator.appName);
      if (name.indexOf("trident") != -1){
      // if (navigator.appName == 'Microsoft Internet Explorer'){
        return true; //IE
      }
      // else if (navigator.userAgent.indexOf('rv:11.0')){
        // return true;
      // } 
      else {
        return false;
      }
    };

    return Check;
  });


  // var _ua = navigator.userAgent;
         
  //       /* IE7,8,9,10,11 */
  //       if (navigator.appName == 'Microsoft Internet Explorer') {
  //           var rv = -1;
  //           var trident = _ua.match(/Trident\/(\d.\d)/i);
             
  //           //ie11에서는 MSIE토큰이 제거되고 rv:11 토큰으로 수정됨 (Trident표기는 유지)
  //           if(trident != null && trident[1]  == "7.0") return rv = "IE" + 11;
  //           if(trident != null && trident[1]  == "6.0") return rv = "IE" + 10;
  //           if(trident != null && trident[1]  == "5.0") return rv = "IE" + 9;
  //           if(trident != null && trident[1]  == "4.0") return rv = "IE" + 8;
  //           if(trident == null) return rv = "IE" + 7;
             
  //           var re = new RegExp("MSIE ([0-9]{1,}[\.0-9]{0,})");
  //           if (re.exec(_ua) != null) rv = parseFloat(RegExp.$1)
  //           return rv;
  //       }
         
  //       /* etc */
  //       var agt = _ua.toLowerCase();
  //       if (agt.indexOf("chrome") != -1) return 'Chrome';
  //       if (agt.indexOf("opera") != -1) return 'Opera'; 
  //       if (agt.indexOf("staroffice") != -1) return 'Star Office'; 
  //       if (agt.indexOf("webtv") != -1) return 'WebTV'; 
  //       if (agt.indexOf("beonex") != -1) return 'Beonex'; 
  //       if (agt.indexOf("chimera") != -1) return 'Chimera'; 
  //       if (agt.indexOf("netpositive") != -1) return 'NetPositive'; 
  //       if (agt.indexOf("phoenix") != -1) return 'Phoenix'; 
  //       if (agt.indexOf("firefox") != -1) return 'Firefox'; 
  //       if (agt.indexOf("safari") != -1) return 'Safari'; 
  //       if (agt.indexOf("skipstone") != -1) return 'SkipStone'; 
  //       if (agt.indexOf("netscape") != -1) return 'Netscape'; 
  //       if (agt.indexOf("mozilla/5.0") != -1) return 'Mozilla';