(function() {
  var nullFunction = function() {};

  if (!window.console) {
    window.console = {};
  }
  // union of Chrome, FF, IE, and Safari console methods
  var m = [
    'log', 'info', 'warn', 'error', 'debug', 'trace', 'dir', 'group',
    'groupCollapsed', 'groupEnd', 'time', 'timeEnd', 'profile', 'profileEnd',
    'dirxml', 'assert', 'count', 'markTimeline', 'timeStamp', 'clear'
  ];
  // define undefined methods as noops to prevent errors
  for (var i = 0; i < m.length; i++) {
    if (!window.console[m[i]]) {
      window.console[m[i]] = nullFunction;
    }
  }
})();

angular.module('LivePopup', [
    'player',
    'webraApp.mjpeg',
    'webraApp.iecheck',
    'webraApp.infojson',
    'webra.module.cookie'
  ])
  .controller('popupWindowCtrl',
    function ($scope, cookieModule, mjpeg, IEcheck, Nf_Api, infojson, $window) {

    var info;
    $scope.init = function() {

      setTimeout(function(){
        window.infojson = infojson;

        info = infojson.info = Nf_Api.getInfoJSON();
        infojson.username = $window.sessionStorage.loginID;

        $scope.getSession();
        $scope.initPlayer();
      },1000);

    };

    $scope.getSession = function() {
      if(infojson.username){
        var user = {
          "user" : {"user_id" : infojson.username}
        };

        Nf_Api.user_getpass(user).success(function(data){
          infojson.password = data.data.user.pass;
          //console.log("pass set -> " + infojson.password);
        });
      }

    };

    $scope.initPlayer = function(){

      $scope.CookieInit();


      switch($scope.Cookie.player){
        case 0:
          $scope.PlayerManager("ActivexMain");
          break;
        case 1:
          $scope.PlayerManager("VlcMain");
          break;
        case 2:
          $scope.PlayerManager("QuickMain");
          break;
        case 3:
          $scope.PlayerManager("Jpeg");
          break;

        default:
          break;
      }

    };

    $scope.CookieInit = function(){
      $scope.Cookie = cookieModule.getCookieList();
      if($scope.Cookie == undefined){
        cookieModule.initCookie();
      }
    };

    var activexObj = function(){
      if($scope.activexObj == undefined && $scope.IE_check == true){
        $scope.activexObj = document.getElementById("ax");
      }
    };

    var activex_reload =function() {
      if($scope.IE_check == true)
        $scope.activexObj = document.getElementById("ax");
    };

    var JpegInterval;
    $scope.PlayerManager = function(PlayerType){
      $scope.viewplayer = "";

      var loginGroup = $window.sessionStorage.loginGroup;

      //console.log("User Name : " + infojson.username);
      //console.log("User password : " + infojson.password);
      if(infojson.password == "" || infojson.password == undefined || loginGroup == "LOGOFF"){
        setTimeout(function() {
          $scope.PlayerManager(PlayerType);
        },1000);

        return false;
      }

      clearInterval(JpegInterval);
      JpegInterval = null;

      //console.log("PlayerManager Join");
      //console.log(PlayerType);
      var streamInfo = $scope.streamInfo;
      switch(PlayerType){
        case 'ActivexMain':
          $scope.viewplayer = "views/liveActivex.html";
          activexObj();
          activex_reload();
          var ActivexInterval = setInterval(function(){
            $scope.$apply(function() {
              if($scope.activexObj != undefined){
                //console.log("main");
                $scope.activexObj.SetStreamType(1);
                clearInterval(ActivexInterval);
              }
              var windowsize = $(window).height();
              $("#nlive_ax").height(windowsize);
            });
          },100);
          break;
        case 'ActivexSecond':
          $scope.viewplayer = "views/liveActivex_2nd.html";
          activexObj();
          //console.log("main");
          activexObj();
          activex_reload();
          var ActivexInterval = setInterval(function(){
            $scope.$apply(function() {

              //console.log("second");
              if($scope.activexObj != undefined){
                $scope.activexObj.SetStreamType(2);
                clearInterval(ActivexInterval);
              }
              var windowsize = $(window).height();
              $("#nlive_ax").height(windowsize);
            });
          },100);
          break;
        case 'VlcMain':
          var vlc = angular.element('#vlc')[0];
          if(vlc != undefined){
            $("#vlc").remove();
          }
          $scope.viewplayer = "views/liveVlc.html";

          var vlc = angular.element('#vlc')[0];
          var VlcInterval = setInterval(function(){
            $scope.$apply(function() {
              if(vlc != undefined){
                vlc.playlist.playItem(0);
                clearInterval(VlcInterval);

              }
            });
          },100);
            if(IEcheck.iecheck()){
              $("#vlc").width("100%");
              $("#vlc").height("98.98%");
            }
          break;
        case 'VlcSecond':
          var vlc = angular.element('#vlc')[0];
          if(vlc != undefined){
            $("#vlc").remove();
          }
          $scope.viewplayer = "views/liveVlcSecond.html";
          var vlc = angular.element('#vlc')[0];

          var VlcInterval = setInterval(function(){
            $scope.$apply(function() {
              if(vlc != undefined){
                vlc.playlist.playItem(0);
                clearInterval(VlcInterval);

              }
            });
          },100);
          break;
        case 'QuickMain':
        case 'QuickSecond':
          $scope.PlayerQuick = true;
          $scope.viewplayer = "views/liveQuickTime.html";
          break;
        case 'Jpeg':
          $scope.viewplayer = "views/liveJpeg.html";

          JpegInterval = setInterval(function(){
            $scope.$apply(function() {
              $scope.LiveJpeg = Nf_Api.GetLiveJpegPath(0);
            });
          },500);

          break;
        default:
          break;
      }
    };


}).directive('imageonload', function() {
  return {
      restrict: 'A',
      link: function(scope, element, attrs) {

          element.bind('load', function() {
            infojson.ImageLoad2++;
          });
      }
  };
});