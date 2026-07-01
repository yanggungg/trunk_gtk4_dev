'use strict';
// TODO.
// 나중에 위젯과 서비스를 분리 해야함.
angular.module('webra.widget.player.service', [
  'webra.module.language'
])
  .factory('playerModule', [
    '$rootScope',
    'gettextCatalog',
    function($rootScope, gettextCatalog) {

      var _module = {};
      $rootScope.watcherchannel = 0;
      $rootScope.isFisheyeCam = false;

      _module.init = function() {
        _module.WatcherChannel();
        //setInterval(function(){
        //  _module.WatcherChannel();
        //},500);
        _module.IsFisheyeCam();
      };

      $rootScope.$watchCollection('watcherchannel', function() {
        $rootScope.$broadcast("player:layout:changeChannel", $rootScope.watcherchannel);
        // $rootScope.$broadcast("player:changeChannel", $rootScope.watcherchannel);
        // console.log($rootScope.watcherchannel);
      });

      _module.WatcherChannel = function() {
        var activex = document.getElementById("ActivexPlayerObject");
        var channel;
        try {
          var layout = activex.GetLayout();
          // console.log(layout);
          if(layout){
            $rootScope.watcherchannel = activex.GetSelectedChannel();
          } else {
            $rootScope.watcherchannel = activex.GetSelectedChannel();;
          }

          // console.log($rootScope.watcherchannel);

        } catch (e) {

        }
      };

      _module.IsFisheyeCam =  function(){
        var activex = document.getElementById("ActivexPlayer");
        var channel;
        try {
          var layout = activex.GetLayout();
          // console.log(layout);
          if(layout){
            $rootScope.isFisheyeCam = activex.GetSelectedChannel();
          } else {
            $rootScope.isFisheyeCam = activex.GetSelectedChannel();;
          }
        } catch (e) {

        }
      };

      _module.GetChannel = function(){
        var activex = document.getElementById("ActivexPlayerObject");
        var channel;
        if (activex) {
          try {
            channel = activex.GetSelectedChannel();
            // console.log(channel);
            return channel;
          } catch (e) {

          }
        }
      };

      _module.getChannelCovertInfo = function( covertData, ch ){
        var grpid = cookieModule.getCookie('grpid');
        
        // var DataOverlap = gettextCatalog.getString("OVERLAPPED"); // ?
        // var NoData = gettextCatalog.getString("NO DATA"); // ?
        
        var channelCovert = {
          isCoverted : false,
          showCovertMessage : true,
          msg : ""
        }

        switch( grpid ){
          case "ADMIN" :
            channelCovert.isCoverted = covertData[ ch ].cv_admin
            channelCovert.showCovertMessage = covertData.cvt_disp.admin
            break;
          case "MANAGER" :
            channelCovert.isCoverted = covertData[ ch ].cv_manager
            channelCovert.showCovertMessage = covertData.cvt_disp.manager
            break;
          case "USER" :
            channelCovert.isCoverted = covertData[ ch ].cv_user
            channelCovert.showCovertMessage = covertData.cvt_disp.user
            break;
          default :

        }

        if( window.location.hash.indexOf("/setup/camera/installation") != -1 ) {
          channelCovert.isCoverted = false
        }
        channelCovert.msg = gettextCatalog.getString( channelCovert.showCovertMessage ? "COVERT" : "NO VIDEO" );
        
        return channelCovert
      }

      return _module;
    }
  ]);


  angular.module('webra.widget.player.value', [])
  .value( "PLAYER_TYPE", {
    NONE : -1,
    ACTIVEX : 0,
    JPEG : 1,
    EMBEDDED : 3
  })
  .value( "PROTOCOL", {
    STANDARD : 0,
    CUSTOM : 1
  })
  .value( "LAYOUT_MODE", {
    LAYOUT_1x1 : 1,
    LAYOUT_2x2 : 2,
    LAYOUT_3x3 : 3,
    LAYOUT_4x4 : 4,
    LAYOUT_MAIN1_SUB7_8CH : 5,
    LAYOUT_6x6: 6
  })
  .value( "STREAM_TYPE", {
    AUTO : 0,
    HIGH_1ST : 1,
    LOW_2ND  : 2,
    NR : 3
  });

angular.module('webra.widget.player', [
    'webra.widget.player.service',
    'webra.widget.player.value'
  ])
  .run(function(playerModule) {
    playerModule.init();
  });


  function ConnectionInfo() {
    this.userid;
    this.userpw;
    this.mac;
    this.httpPort;
    this.rtspPort;
    this.bufferTime;
    this.protocol;
    this.model;
    this.vendor;
    this.stream;
    this.resolution;
    this.AspectRatio;
    this.timeFormat;
    this.dateFormat;
    this.maxchannel;
    this.ActivexInfo;
    this.ActivexVersion;
    this.ActivexClassId;
    this.ActivexRender;
    this.ActivexCaptureType;
    this.TrustSiteInfo;
    this.TrustSiteVersion;
    this.TrustSiteClassId;
    this.AudioSync;
    this.AudioChannel;
    this.StreamIFrame;
    this.ActivexDownloadLocationSnapshot;
    this.ActivexDownloadLocationVideo;
    this.ActivexPosDisplay;
    this.ActivexPosDisplayTime;
    this.ActivexPosFontSize;
  }

  ConnectionInfo.prototype = {
    // ActiveX live
    set_userid : function(id) {
      this.userid = id;
    },
    set_userpw : function(pw) {
      this.userpw = pw;
    },
    get_userid : function() {
      return this.userid;
    },
    get_userpw : function() {
      return this.userpw;
    },
    set_userInfo : function(id,pw) {
      this.set_userid(id);
      this.set_userpw(pw);
    },
    set_macAddr : function(mac) {
      this.mac = mac;
    },
    get_macAddr : function() {
      return this.mac;
    },
    set_httpPort : function(val) {
      this.httpPort = val;
    },
    get_httpPort : function() {
      return this.httpPort;
    },
    set_rtspPort : function(val) {
      this.rtspPort = val;
    },
    get_rtspPort : function() {
      return this.rtspPort;
    },
    set_port : function(http, rtsp) {
      this.set_httpPort(http);
      this.set_rtspPort(rtsp);
    },
    set_bufferTime : function(val) {
      this.bufferTime = val;
    },
    get_bufferTime : function() {
      return this.bufferTime;
    },
    set_protocol : function(val) {
      this.protocol = val;
    },
    get_protocol : function() {
      return this.protocol;
    },
    set_model : function(val) {
      this.model = val;
    },
    get_model : function() {
      return this.model;
    },
    set_vendor : function(val) {
      this.vendor = val;
    },
    get_vendor : function() {
      return this.vendor;
    },
    set_stream : function(val) {
      this.stream = val;
    },
    get_stream : function() {
      return this.stream;
    },
    set_resolution : function(val) {
      this.resolution = val;
    },
    get_resolution : function() {
      return this.resolution;
    },
    set_AspectRatio : function(val) {
      this.AspectRatio = val;
    },
    get_AspectRatio : function() {
      return this.AspectRatio;
    },
    set_timeFormat : function(val) {
      this.timeFormat = val;
    },
    get_timeFormat : function() {
      return this.timeFormat;
    },
    set_dateFormat : function(val) {
      this.dateFormat = val;
    },
    get_dateFormat : function() {
      return this.dateFormat;
    },
    set_maxchannel : function(val) {
      this.maxchannel = val;
    },
    get_maxchannel : function() {
      return this.maxchannel;
    },
    set_ActivexInfo : function(val) {
      this.ActivexInfo = val;
    },
    get_ActivexInfo : function() {
      return this.ActivexInfo;
    },
    set_ActivexVersion : function(val) {
      this.ActivexVersion = val;
    },
    get_ActivexVersion : function() {
      return this.ActivexVersion;
    },
    set_ActivexClassId : function(val) {
      this.ActivexClassId = val;
    },
    get_ActivexClassId : function() {
      return this.ActivexClassId;
    },

    set_TrustSiteInfo : function(val) {
      this.TrustSiteInfo = val;
    },
    get_TrustSiteInfo : function() {
      return this.TrustSiteInfo;
    },
    set_TrustSiteVersion : function(val) {
      this.TrustSiteVersion = val;
    },
    get_TrustSiteVersion : function() {
      return this.TrustSiteVersion;
    },
    set_TrustSiteClassId : function(val) {
      this.TrustSiteClassId = val;
    },
    get_TrustSiteClassId : function() {
      return this.TrustSiteClassId;
    },


    set_ActivexRender : function(val) {
      this.ActivexRender = val;
    },
    get_ActivexRender : function() {
      return this.ActivexRender;
    },
    set_ActivexCaptureType : function(val) {
      this.ActivexCaptureType = val;
    },
    get_ActivexCaptureType : function() {
      return this.ActivexCaptureType;
    },
    set_AudioSync : function(val) {
      this.AudioSync = val;
    },
    get_AudioSync : function() {
      return this.AudioSync;
    },
    set_AudioChannel : function(val) {
      this.AudioChannel = val;
    },
    get_AudioChannel : function() {
      return this.AudioChannel;
    },
    set_StreamIFrame : function(val) {
      this.StreamIFrame = val;
    },
    get_StreamIFrame : function() {
      return this.StreamIFrame;
    },
    set_ActivexDownloadLocationSnapshot : function(val) {
      this.ActivexDownloadLocationSnapshot = val;
    },
    get_ActivexDownloadLocationSnapshot : function() {
      return this.ActivexDownloadLocationSnapshot;
    },
    set_ActivexDownloadLocationVideo : function(val) {
      this.ActivexDownloadLocationVideo = val;
    },
    get_ActivexDownloadLocationVideo : function() {
      return this.ActivexDownloadLocationVideo;
    },
    set_ActivexPosDisplay : function(val) {
      this.ActivexPosDisplay = val;
    },
    get_ActivexPosDisplay : function() {
      return this.ActivexPosDisplay;
    },
    set_ActivexPosDisplayTime : function(val) {
      this.ActivexPosDisplayTime = val;
    },
    get_ActivexPosDisplayTime : function() {
      return this.ActivexPosDisplayTime;
    },
    set_ActivexPosFontSize : function(val) {
      this.ActivexPosFontSize = val;
    },
    get_ActivexPosFontSize : function() {
      return this.ActivexPosFontSize;
    }

  };

  // Camera information
  function CameraInfo() {
    this.covert = 0;
    this.title_on = 0;
    this.model;
    this.osd_status = 1;
    this.panic_status = 0;
    this.save_avi_status = new Array();
    this.audio_status = 0;
    this.mic_status = 0;
    this.osd_title = 1;
    this.osd_record = 1;
    this.osd_resolution = 1;
    this.osd_timestamp = 1;
    this.osd_timestamp2 = 1;
  }

  CameraInfo.prototype = {
    set_covert : function(data) {
      this.covert = data;
    },
    get_covert : function() {
      return this.covert;
    },
    set_title_on : function(data) {
      this.title_on = data;
    },
    get_title_on : function() {
      return this.title_on;
    }
  }
