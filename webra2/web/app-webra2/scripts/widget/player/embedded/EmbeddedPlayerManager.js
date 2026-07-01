'use strict';
angular.module('webra.widget.player.embedded.service', [
    'gettext',
    'webra.module.http',
    'webra.module.browser',
    'webra.module.info',
    'webra.module.login',
    'webra.module.language',
    'webra.module.cookie',
    'webra.module.time',
    'webra.widget.player.value',
    'webra.widget.player'
  ])
  .factory('embeddedWidget', [
    '$rootScope',
    '$location',
    'loginModule',
    'infoModule',
    'httpModule',
    '$routeParams',
    'languageModule',
    'cookieModule',
    'PROTOCOL',
    'timeService',
    'LAYOUT_MODE',
    'STREAM_TYPE',
    'playerModule',
    function($rootScope, 
      $location, 
      loginModule,  
      infoModule, 
      httpModule, 
      $routeParams, 
      languageModule, 
      cookieModule, 
      PROTOCOL, 
      timeService, 
      LAYOUT_MODE, 
      STREAM_TYPE, 
      playerModule ) {
      /**
       * {
       *  VIDEO_STATUS : VIDEO_STATUS,
       *  DEFAULT_LAYOUT : DEFAULT_LAYOUT,
       *  RTSP_TYPE : RTSP_TYPE
       * }
       */
      var playerValue = window.webraExternalModule.getPlayerValue() 

      var _module = {};

      var _connection = new ConnectionInfo();
      var _maxLayoutInfo = {
        mode : LAYOUT_MODE.LAYOUT_4x4,
        option : null,
        channel : null
      };
      var _nowLayoutInfo = {
        mode : LAYOUT_MODE.LAYOUT_1x1,
        option : null,
        channel : null
      };
      var _prevLayoutInfo = {
        mode : LAYOUT_MODE.LAYOUT_1x1,
        option : null,
        channel : null
      };

      var ALL_CHANNEL = -1 ;
      var MAX_SPEED = 64;
      var DIRECTION_BACK = -1, 
          DIRECTION_FORWARD = 1;
      if( playerValue && playerValue.PLAYBACK_DIRECTION ){
        DIRECTION_BACK = playerValue.PLAYBACK_DIRECTION.BACKWARD;
        DIRECTION_FORWARD = playerValue.PLAYBACK_DIRECTION.FORWARD;
      }

      var _nowPlayMode = 'live';
      var _nowPlayerType = '';
      var _nowDirectiveType = 'live';
      var _lastOrderedPlaybackOption = {
        startTime         :0,
        endTime           :0,
        direction         :DIRECTION_FORWARD,
        speed             :1
      };
      
      var _ctrlConf = {
        selectedChannel : ALL_CHANNEL
      };
      var _audioActive = false;
      var _streamType  = cookieModule.getCookie('stream');

      _module.terminated = true;

      var _nac = null;
      var checkAndDo = function( nacOper ){
        var isWaitInit = !_module.terminated;
        if( _nac && _nac.isReady( ) ){
          nacOper()
        }else{
          if( isWaitInit ){
            setTimeout( function() {
              checkAndDo( nacOper )
            }, 50 );  
          }
        }
      }
      
      function _reconnectOnly( ) {

        checkAndDo( function() {
          _nac.reconnect( 
            _getConnectOption( 
              convertToActiveChannelList( _nowLayoutInfo.channel ), 
              _nowLayoutInfo.mode
            )
          );
        })
      }

      var _getMaximumActiveVideoChannelList = function(){
        var videoChannelList = [];
        for( var i = 0 ; i < infoModule.max_channel; i++ ){
          videoChannelList.push( 1 );
        }
        return videoChannelList;
      }

      var _getConnectOption = function( chList, layoutMode ){
        var options = {};
        
        // Video Channel List
        options.itxVideoChannels = chList ? chList : _getMaximumActiveVideoChannelList();

        // Audio Channel List 
        // options.itxAudioChannels = convertToActiveChannelList( cookieModule.getCookie("audio_channel") )  // Activex Type
        options.itxAudioChannels = options.itxVideoChannels // Non-Activex Type
        options.audioSync = cookieModule.getCookie("audio_sync")
        
        // Set stream 1st(0) or 2nd(1)
        switch( _streamType ){
          case STREAM_TYPE.AUTO :
            if( layoutMode == LAYOUT_MODE.LAYOUT_1x1 ){
              options.stream = 0;
            }else{
              options.stream = 1;
            }
            break;
          case STREAM_TYPE.HIGH_1ST :
            options.stream = 0;
            break;
            case STREAM_TYPE.LOW_2ND : 
            options.stream = 1;
          break ;
          default :
            options.stream = 0
          }

          // Set iframe only true -> Rtp send iframe only, false -> Send all frame
          // options.isIFrameOnly = ( layoutMode != LAYOUT_MODE.LAYOUT_1x1 ) || cookieModule.getCookie("iframe");
          options.isIFrameOnly = cookieModule.getCookie("iframe");
          
          // Set playback mode decided by page attribute
          options.isPlayback = ( _nowPlayMode == 'playback' );

          // Allocate start or endtime when change starting playback time ( playback play operation )
          options.playbackOption    = {
            startTime         : null, // change layout , reconnect only( playback ctrl ) then continuous play now timestamp
            endTime           : null, // change layout , reconnect only( playback ctrl ) then continuous play now timestamp
            direction         : _lastOrderedPlaybackOption.direction,
            speed             : _lastOrderedPlaybackOption.speed
          }
          
          
          return options
      }
      var _nacCallback = function( type, data ){
        var maxHolderSize = infoModule.max_channel < 32 ? infoModule.max_channel : 32;
        switch( type ){
          // NAC module init done and ready 
          case "initDone" : {
            break;
          }
          case "readyDone" : {
            _nac.setActiveChannel(0);
            var activeChList = [];

            // Set connect channel list at first page loaded 
            if( $routeParams.playback ){ 
              _lastOrderedPlaybackOption.startTime = $routeParams.playback;
            };

            switch( _nowDirectiveType ){
              case 'preview_search' :
              case 'preview_setup' :
                activeChList.push(0);
                break;
              case 'live_playback_player' :
              default :
                for( var ch = 0 ; ch < maxHolderSize ; ch++ ) {activeChList.push( ch );}
                break;
            }
            var connOption = _getConnectOption( convertToActiveChannelList( activeChList ), _nowLayoutInfo.mode );
            if( connOption.isPlayback ){
              connOption.playbackOption.startTime = _lastOrderedPlaybackOption.startTime;
              connOption.playbackOption.endTime = 0;
            }

            switch( _nowPlayMode ){
              case "live" :
                for( var ch = 0; ch < infoModule.max_channel; ch++ ){
                  _nac.setVideoStatus( ch, playerValue.VIDEO_STATUS.LIVE_NOVIDEO )
                }
                break;
                case "playback" :
                for( var ch = 0; ch < infoModule.max_channel; ch++ ){
                  _nac.setVideoStatus( ch, playerValue.VIDEO_STATUS.PLAYBACK_NORECORD )
                }
                break;
            }

            switch( _nowDirectiveType ){
              case 'preview_search' : // Wait session connect
                break;
              case 'preview_setup' :
              case 'live_playback_player' :
              default :
              _nac.startSession( connOption );
            }


            break;
          }
          case "ws" : 
            var connect_state = data;
            switch( connect_state ){
              case 1 :
                _isStreamming = true;
                break;
              case 2 : 
                _isStreamming = false;
                break;
            }
            break;
          case "draw":
             
            break;
          case "initRtptime" :
            baseRtptime = data;
            break;
          case "initRange" :
            baseStartTime = data.start;
            baseStartTime = new Date( 
                      data.start["yyyyMMdd"].substring(0, 4), // YYYY
                      parseInt( data.start["yyyyMMdd"].substring(4, 6) ) - 1 , // MM
                      data.start["yyyyMMdd"].substring(6, 8), // DD
                      data.start["HHmmss.sss"].substring(0, 2), // HH
                      data.start["HHmmss.sss"].substring(2, 4), // mm
                      data.start["HHmmss.sss"].substring(4, 6), // ss
                      data.start["HHmmss.sss"].substring(6, 9) // sss
                    );
            break;
          case "videoClicked" :
            $rootScope.$broadcast("player:layout:changeChannel", data.selectedCh );
            break;
          case "videoDbClicked" :
            $rootScope.$broadcast("player:layout:changeChannel", data.selectedCh );
            if( _nowLayoutInfo.mode == LAYOUT_MODE.LAYOUT_1x1 ){
              _changeLayout( _prevLayoutInfo.mode, _prevLayoutInfo.option, _prevLayoutInfo.channel );
            }else{
              _changeLayout( LAYOUT_MODE.LAYOUT_1x1 , playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_1x1, data.selectedCh  );
            }
            break;
        }
      }
      
      var get_pass = function() {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var cgi_url = "/cgi-bin/webra.fcgi?get_pass";
        
        httpModule.get(cgi_url + "?" + timestamp + rand)
        .then( function( response ) {
          var passwd = response.data.data.get_pass.passwd;
          loginModule.setPass(passwd);
        }, function() { 

        });
      };

      var convertToActiveChannelList = function( channelParam ){
        var convertedChannelList = [ 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0 ];
        if( Array.isArray( channelParam ) ){
          for( var i = 0 ; i < channelParam.length; i++ ){
            convertedChannelList[ channelParam[i] ] = 1 ; 
          }
        }else{
          convertedChannelList[ channelParam ] = 1;
        }

        var activeChannelFound = false;
        convertedChannelList.forEach( function( ch ){
          activeChannelFound = activeChannelFound || ( ch == 1 );
        });

        if( !activeChannelFound ){
          throw new Error("converted channe not contain active ch  ");
        }
        return convertedChannelList;
      }

      var _shiftChannel = function(){
        checkAndDo( function() {
          var shiftCount =  0;
          switch( _nowLayoutInfo.mode ){
            case LAYOUT_MODE.LAYOUT_1x1 :
              shiftCount = 1;
              break;
            case LAYOUT_MODE.LAYOUT_2x2 :
              shiftCount = 4;
              break;
            case LAYOUT_MODE.LAYOUT_3x3 :
              shiftCount = 9;
              break;
            case LAYOUT_MODE.LAYOUT_4x4 :
              shiftCount = 16;
              break;
            case LAYOUT_MODE.LAYOUT_MAIN1_SUB7_8CH :
              shiftCount = 8;
              break;
          }
          var shiftActiveChList = _nac.shiftChannels( playerValue.CHANNEL_SHIFT_TYPE.POSITIVE, shiftCount );
  
          _nowLayoutInfo.channel = [];
          for( var ch = 0; ch < infoModule.max_channel; ch++ ){
            if( shiftActiveChList[ch] == 1 ){
              _nowLayoutInfo.channel.push( ch );
            }
          }

          _nac.setActiveChannel( _nowLayoutInfo.channel[ 0 ] );
          $rootScope.$broadcast("player:layout:changeChannel", _nowLayoutInfo.channel[ 0 ] );
          
        });
      }

      var _changeLayout = function( layoutMode, layoutOption, selectedChannel ){
        checkAndDo( function(){
          if( _nowLayoutInfo.mode == layoutMode ){
            
            _shiftChannel()

          }else{
            _prevLayoutInfo = {
              mode : _nowLayoutInfo.mode,
              option : _nowLayoutInfo.option,
              channel : _nowLayoutInfo.channel
            };
            _nowLayoutInfo = {
              mode : layoutMode,
              option : layoutOption,
              channel : selectedChannel
            };
  
            _nac.changeLayout( layoutOption, _getConnectOption( convertToActiveChannelList( selectedChannel ), layoutMode ) );
          }
        })
      }

      var _activeLayoutChannel = function( channel ){
        checkAndDo( function() {
          _nac.setActiveChannel( channel )
          _nac.turnAudio( _audioActive, convertToActiveChannelList( channel ) )
        })
      }

      var _changeChannel = function( selectedChannel ){
        checkAndDo( function() {
          var layoutInfo = _maxLayoutInfo

          if( selectedChannel != ALL_CHANNEL ){
            layoutInfo = {
              mode : LAYOUT_MODE.LAYOUT_1x1,
              option : playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_1x1,
              channel : selectedChannel 
            }; 
          }

          if( ( selectedChannel != ALL_CHANNEL ) && _nowLayoutInfo.mode == LAYOUT_MODE.LAYOUT_1x1 ) {
            // Not change previous multiple layout info
            _nac.changeLayout(
              layoutInfo.option,
              _getConnectOption( convertToActiveChannelList( selectedChannel ), layoutInfo.mode )
            )
            _nowLayoutInfo = layoutInfo;
            _activeLayoutChannel( selectedChannel );
          }else{
            _changeLayout( layoutInfo.mode, layoutInfo.option, layoutInfo.channel );
            _activeLayoutChannel( 0 );
            _ctrlConf.selectedChannel = ALL_CHANNEL;
          }

          _ctrlConf.selectedChannel = selectedChannel;

        }
        );
      }
      
      var getOSDOption = function(){
        // Get now( before update ) osd option

        // Set default by setup and session configuration
        var osdOption =  {
            enableCamTitle          : infoModule.getOSDTitle() == 1 ,
            camTitle              : infoModule.getCameraTitle(), // { "name#" : "<title>", ... }
            enableDateTime          : true,
            enableFps               : false,
            enableResolution        : false, 
            enableRecord            : infoModule.getEventOSD() == 1, 
            enableVideoStatus       : true,
            enableImageVideoStatus  : false,
            enableAiEvent           : true,
            enableAudio             : infoModule.getSupportAudio(),
            enableMic               : !infoModule.isSupportSpeakerOnly() && infoModule.getSupportAudio(),
            enableSpeed             : true,
            enableVideoStatusBar    : false,
            videoStatusText       : {
              live : {
                noVideo   : languageModule.getString("NO VIDEO"),
                covert    : languageModule.getString("COVERT"),
                videoLoss : languageModule.getString("VIDEO LOSS"),
              },
              playback : {
                covert    : languageModule.getString("COVERT"),
                noRecord  : languageModule.getString("NO RECORD"),
                endVideo  : languageModule.getString("END VIDEO"),
                overlap   : languageModule.getString("OVERLAPPED")
              }
            },
            dateTimeFormmater     : timeService.stringFilter, // Input param is Date object
            dateFormat : infoModule.getDateFormat(),
            timeFormat : infoModule.getTimeFormat()
          }
        
        // Set costom by page, vendor, now connection type
        switch( infoModule.vendor ){
          case "ITX" : 
            osdOption.showImageVideoStatus = true
            // todo : Somthing custom by vendor
            break;
          default : 
            break;
        }
        
        switch( _nowPlayerType ){
          case 'live_playback_player' :
            
            switch( _nowPlayMode ){
              case 'live' :
                break;
              case 'playback' :
                osdOption.enableRecord = false;
                break;
            }

            break;
          case 'setup' : 
          case 'ai_setup' :
          case 'preview_openmode' :
            osdOption.enableVideoStatus = false;
            osdOption.enableRecord = false;
            break;
        }

        switch( _nowDirectiveType ){
          case 'preview_search' :
            osdOption.enableVideoStatusBar = true;
            osdOption.enableDateTime = false;
            osdOption.enableResolution = false;
            osdOption.enableSpeed = false;
            break;
        }

        return osdOption
        
      }
      
      _module.setPlayerInfo = function(directiveType) {
        _nowDirectiveType = directiveType;
        _nowPlayMode = "live";

        switch( _nowDirectiveType ){
          case 'setup' :
            _nowPlayerType  = 'setup';
            break;
          case 'preview_openmode' :
            _nowPlayerType = 'preview_openmode';
            break;
          case 'ai_setup' :
            _nowPlayerType  = 'ai_setup';
            break;
          case 'preview_search' :
            _nowPlayMode = "playback";
            _nowPlayerType = 'live_playback_player';
            break;
          case 'preivew_setup' :
          case 'live' :
          default :
            _nowPlayerType = 'live_playback_player';
            break;
        }

        if( $routeParams.playback != null || $routeParams.playback != undefined ){
          _nowPlayMode = "playback";
        }

        

        if(loginModule.getPass() == undefined || loginModule.getPass() == "") {
          get_pass();
          setTimeout(function(){
            _module.setPlayerInfo(_nowDirectiveType);
          }, 500);
        } else {
          
          //Device 
          _connection['mac']                               = infoModule.macaddr;
          _connection['model']                             = infoModule.model;
          _connection['type']                              = infoModule.vendor;
          
          //Connection 
          _connection['userid']                            = loginModule.getID();
          _connection['userpw']                            = loginModule.getPass();
          _connection['httpPort']                          = location.port;
          _connection['rtspPort']                          = infoModule.rtspport;
          _connection['protocol']                          = PROTOCOL.CUSTOM;
          _connection['stream']                            = cookieModule.getCookie("stream");
          _connection['StreamIFrame']                      = cookieModule.getCookie("iframe"); // Iframe Only
          
          //Play 
          _connection['bufferTime']                        = 0;
          
          //Audio
          _connection['AudioSync']                         = cookieModule.getCookie("audio_sync");
          _connection['AudioChannel']                      = cookieModule.getCookie("audio_channel");
          
          //Display 
          _connection['AspectRatio']                       = cookieModule.getCookie("AspectRatio");
          if( _nowPlayerType == "ai_setup" ){
            _connection['AspectRatio'] = 1;
          }
          _connection['resolution']                        = 0;
          
          //OSD 
          _connection['maxchannel']                        = infoModule.getMaxChannel();
          _connection['ActivexPosDisplay']                 = cookieModule.getCookie("pos_display");
          _connection['ActivexPosDisplayTime']             = cookieModule.getCookie("pos_display_time");
          _connection['setRuleDrawModeActivexPosFontSize'] = cookieModule.getCookie("pos_font_size");
          
          //Render 
          _connection['ActivexRender']                     = cookieModule.getCookie("render");
          
          //Save
          _connection['ActivexCaptureType']                = cookieModule.getCookie("file_format");
          _connection['ActivexDownloadLocationSnapshot']   = cookieModule.getCookie("snapshotLocation");
          _connection['ActivexDownloadLocationVideo']      = cookieModule.getCookie("videoLocation");


          var nvrConfig = {
            connectType  : _nowPlayerType,
            connection  : _connection,
            nacCallback : _nacCallback,
            layout      : null, // lateinit
            osdOption   : getOSDOption()
          }

          var layoutParam = playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_2x2;

          switch( _nowDirectiveType ){
            case 'preview_openmode' :
              _nowLayoutInfo.mode = LAYOUT_MODE.LAYOUT_1x1;
              _nowLayoutInfo.option = playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_1x1;
              _nowLayoutInfo.channel = 0;
            break;
            case 'preview_search' :
            case 'preivew_setup':
            default : {
              switch( infoModule.max_channel ){
                case 32 : 
                _nowLayoutInfo.mode = LAYOUT_MODE.LAYOUT_6x6;
                _nowLayoutInfo.option = playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_6x6;
                _nowLayoutInfo.channel = [0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31];
                break;
                case 16 : 
                _nowLayoutInfo.mode = LAYOUT_MODE.LAYOUT_4x4;
                _nowLayoutInfo.option = playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_4x4;
                _nowLayoutInfo.channel = [0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15];
                break;
                case 8 : 
                _nowLayoutInfo.mode = LAYOUT_MODE.LAYOUT_3x3;
                _nowLayoutInfo.option = playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_3x3;
                _nowLayoutInfo.channel = [0,1,2,3,4,5,6,7];
                break;
                case 4 : 
                _nowLayoutInfo.mode = LAYOUT_MODE.LAYOUT_2x2;
                _nowLayoutInfo.option = playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_2x2;
                _nowLayoutInfo.channel = [0,1,2,3];
                break;
              }
            }
          }
          _maxLayoutInfo = angular.copy( _nowLayoutInfo );
          
          layoutParam = _nowLayoutInfo.option;
          layoutParam.resizeCallback = function( layoutManager ){
          }
          
          nvrConfig.layout = layoutParam;

          _nac = window.webraExternalModule.getNonActivexPlayer( "NVR", nvrConfig, languageModule.ori_lang, _nacCallback  )
          
        }
        
        
      };

      _module.getNac = function( returnCallback ) {
        checkAndDo( function(){
          returnCallback( _nac )
        }, true )
      }

      _module.terminate = function(){
        // init 
        _module.terminated = true;

        _ctrlConf.selectedChannel = ALL_CHANNEL; 
        _audioActive = false;
        _streamType  = cookieModule.getCookie('stream');
        _lastOrderedPlaybackOption = {
          startTime         :0,
          endTime           :0,
          direction         :DIRECTION_FORWARD,
          speed             :1
        }

        if( _nac != null ){
          _nac.terminate()
        }
      }

      
      _module.isConnected = function(){
        /* Return Streamming Connected Information */
      }
      
      _module.showPlayer = function(param_setup) {
        /* SHOW PLAYER */
      };

      _module.hidePlayer = function() {
        /* HIDE PLAYER */
      };
      
      _module.OnChannelChange = function( channel ){
        /* Channel UI changing event occurred */
      }
      
      _module.OnSelectedChannel = function( selectedCh ){
        /* Channel UI changing event occurred */
      }
     
      // broadcast
      $rootScope.$on('device:info:model', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('device:info:port', function(event, web,rtsp) {
        var testbreak = true;
      });
      $rootScope.$on('device:info:macaddr', function(event, data) {
        var testbreak = true;
      });      
      $rootScope.$on('device:camera:status', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('device:dlva:counter', function(event, data, beforedata) {
        var testbreak = true;
      });
      $rootScope.$on('device:player:border_color', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('device:info:maxchannel', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('device:OSD:title', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('device:camera:title', function(event, camTitle ) {
        
        checkAndDo( function(){
          var osdOption = getOSDOption() 
          osdOption.camTitle = camTitle
          _nac.setOsdOption( osdOption )
        });

      });
      $rootScope.$on('device:camera:title_on', function(event, enableCamTitle ) {
        
        checkAndDo( function(){
          var osdOption = getOSDOption() 
          osdOption.enableCamTitle = enableCamTitle
          _nac.setOsdOption( osdOption )
        });

      });
      
      // Video Loss 상태 갱신 / OSD 변경 상태 갱신 
      $rootScope.$on('device:camera:vloss', function(event, chList ) {
        if( _nowPlayMode == 'playback' ){
          return
        }

        checkAndDo( function() {  
          var status = infoModule.getCameraStatus();

          
          if( /* live or */ $location.path() != "/setup/camera/installation") {
            for (var ch = 0; ch < infoModule.getMaxChannel(); ch++) {
              //decide covert massage.
              var videoStatus = playerValue.VIDEO_STATUS.PLAYING;

              if( status[ch] == 1 ){
                videoStatus = playerValue.VIDEO_STATUS.LIVE_VIDEO_LOSS;
              }else if( status[ch] == 2 ){
                videoStatus = playerValue.VIDEO_STATUS.LIVE_NOVIDEO;
              }

              //set video status.
              _nac.setVideoStatus( ch, videoStatus ) ;
            }
          }
        })
      });
      $rootScope.$on('device:camera:covert', function(event, covertData ) {

        checkAndDo ( function() {
          for( var ch = 0; ch < infoModule.max_channel; ch++ ){
            
            var channelCovert = playerModule.getChannelCovertInfo( covertData, ch )
            var covertStatus = "";
            if( channelCovert.isCoverted ){
              covertStatus = channelCovert.showCovertMessage ? playerValue.VIDEO_STATUS.LIVE_COVERT : playerValue.VIDEO_STATUS.LIVE_NOVIDEO;
              _nac.setCovert( ch, channelCovert.isCoverted, covertStatus );
            }
            
          }
        });
      });
      $rootScope.$on('device:camera:event_osd', function(event, showEventOsd ) {
        
        checkAndDo( function(){
          var osdOption = getOSDOption() 
          osdOption.showRecord = showEventOsd
          _nac.setOsdOption( osdOption )
        });
        
      });

      // Stream type changed 
      $rootScope.$on('player:stream', function(event, paramStreamType) {
        _streamType = paramStreamType;
        _reconnectOnly();
      });
      $rootScope.$on('player:snapshot', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:print', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:save_avi', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:panic', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:audio', function(event, ch, paramAudioActive) {
        _audioActive = paramAudioActive
        _activeLayoutChannel( ch )
      });
      $rootScope.$on('player:mic', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:zoom', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:osd', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:freeze', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:fullscreen', function(event, data) {
        var testbreak = true;
      });
      $rootScope.$on('player:sequence', function(event, data) {
        var testbreak = true;
      });

      // 하단 툴바 채널 변경 이벤트 리스너
      // data는 selected channel
      $rootScope.$on('player:changeChannel', function(event, selectedChannel) {
        _changeChannel( selectedChannel );
      });
      $rootScope.$on('player:layout:changeChannel', function(event, selectedChannel) {
        _activeLayoutChannel( selectedChannel );
        _ctrlConf.selectedChannel = selectedChannel;
      });

      // 하단 툴바 shift 클릭 이벤트 리스너
      $rootScope.$on('player:shift', function(event, data) {
        _shiftChannel();
      });

      // 하단 툴바 분할화면 클릭 이벤트 리스너
      // data는 selected channel
      // 1 분할
      $rootScope.$on('player:change_view_event_1ch', function(event, selectedChannel) {
        _changeLayout( LAYOUT_MODE.LAYOUT_1x1, playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_1x1, selectedChannel );
      });
      // 4 분할
      $rootScope.$on('player:change_view_event_4ch', function(event, selectedChannel) {
        _changeLayout( LAYOUT_MODE.LAYOUT_2x2, playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_2x2,  [0,1,2,3]  );
      });
      // 8 분할 
      $rootScope.$on('player:change_view_event_8ch', function(event, selectedChannel) {
        _changeLayout( LAYOUT_MODE.LAYOUT_MAIN1_SUB7_8CH, playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_3x3, [0,1,2,3,4,5,6,7] );
      });
      // 9 분할
      $rootScope.$on('player:change_view_event_9ch', function(event, selectedChannel) {
        _changeLayout( LAYOUT_MODE.LAYOUT_3x3, playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_3x3, [0,1,2,3,4,5,6,7,8] );
      });
      // 16 분할
      $rootScope.$on('player:change_view_event_16ch', function(event, selectedChannel) {
        _changeLayout( LAYOUT_MODE.LAYOUT_4x4, playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_4x4, [0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15] );
      });
      // 32 분할
      $rootScope.$on('player:change_view_event_32ch', function (event, selectedChannel) {
        _changeLayout(LAYOUT_MODE.LAYOUT_6x6, playerValue.DEFAULT_LAYOUT.LAYOUT_TABLE_6x6, [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31]);
      });

      
      $rootScope.$on('player:playback:play', function(event, StartTime, EndTime, selectedChannel ) {
        _nowPlayMode = 'playback';
        _ctrlConf.selectedChannel = selectedChannel;
        

        _lastOrderedPlaybackOption.startTime = StartTime;
        _lastOrderedPlaybackOption.endTime = EndTime;

        checkAndDo( function() {
          _nac.setOsdOption( getOSDOption() );

          var connOption = _getConnectOption( 
            convertToActiveChannelList( _nowLayoutInfo.channel ), 
            _nowLayoutInfo.mode
          );

          connOption.playbackOption.startTime = ( _lastOrderedPlaybackOption.direction == DIRECTION_FORWARD ) ? _lastOrderedPlaybackOption.startTime : _lastOrderedPlaybackOption.endTime
          connOption.playbackOption.endTime = ( _lastOrderedPlaybackOption.direction == DIRECTION_FORWARD ) ? _lastOrderedPlaybackOption.endTime   : _lastOrderedPlaybackOption.startTime

          _nac.reconnect( connOption );

          if( _ctrlConf.selectedChannel != ALL_CHANNEL ){
            _changeChannel( _ctrlConf.selectedChannel );
          }
        })
      });

      $rootScope.$on('player:playback:forward', function(event, nodata) {
        _lastOrderedPlaybackOption.speed = 1;
        _lastOrderedPlaybackOption.direction = DIRECTION_FORWARD;
        _reconnectOnly();
      });
      
      $rootScope.$on('player:playback:fastforward', function(event, nodata) {
        _lastOrderedPlaybackOption.speed *= 2;
        if( _lastOrderedPlaybackOption.speed > MAX_SPEED ) _lastOrderedPlaybackOption.speed = MAX_SPEED;
        _lastOrderedPlaybackOption.direction = DIRECTION_FORWARD;
        _reconnectOnly();
      });
      $rootScope.$on('player:playback:backward', function(event, nodata) {
        _lastOrderedPlaybackOption.speed = 1;
        _lastOrderedPlaybackOption.direction = DIRECTION_BACK;
        _reconnectOnly();
      });
      $rootScope.$on('player:playback:fastbackward', function(event, nodata) {
        _lastOrderedPlaybackOption.speed *= 2;
        if( _lastOrderedPlaybackOption.speed > MAX_SPEED ) _lastOrderedPlaybackOption.speed = MAX_SPEED;
        _lastOrderedPlaybackOption.direction = DIRECTION_BACK;
        _reconnectOnly();
      });
      $rootScope.$on('player:playback:pause', function(event, nodata) {
        checkAndDo( function(){
          _nac.pause();
        })
      });
      $rootScope.$on('player:playback:stop', function(event, nodata) {
        checkAndDo( function(){
          _nac.stop();
        })
      });
      $rootScope.$on('player:playback:exit', function(event, nodata) {
        // To switch to live
        // timeline refresh
        var testbreak = true;
      });
      $rootScope.$on('player:backup:start', function(event, filename, starttime, endtime, chmask, videotype, tagname, memo) {
        var testbreak = true;
      });
      $rootScope.$on('player:backup:cancel', function(event) {
        var testbreak = true;
      });
      $rootScope.$on('player:backup:start_old', function(event, filename, starttime, endtime) {
        var testbreak = true;
      });

      //AI SETUP RULE DISPLAY
      $rootScope.$on("player.embedded.set_aidevice_analytics_rule", function( event, aiBoxRuleData ){
          var ch = aiBoxRuleData.ch;
          var rule = aiBoxRuleData.rule;

          checkAndDo( function(){
            _nac.setAIDeviceAnalyticsRuleData(
              ch,
              rule
            );
          })

         
      })

      $rootScope.$on("player.embedded.set_nvr_analytics_rule", function( event, nvrRuleData ){
        
        var ch = nvrRuleData.ch;
        var base64EndcodedNvrRuleSetupString = nvrRuleData.base64EncodedRuleSetupConfigXml;
        nvrRuleData.counterValues.length = nvrRuleData.setableCounterLimit
        

        checkAndDo( function(){
          _nac.setRecorderAnalyticsRuleData(
            ch,
            {
              base64EncodedRuleXml : base64EndcodedNvrRuleSetupString,
              nowCounterList : nvrRuleData.counterValues,
              setableCounterLimit : nvrRuleData.setableCounterLimit,
              setableZoneLimit :nvrRuleData.setableZoneLimit ,
              setableAreaPointLimit : nvrRuleData.setableAreaPointLimit,
              baseWidth                           : nvrRuleData.baseWidth,
              baseHeight                          : nvrRuleData.baseHeight,
              capaMaxHeight: parseInt( nvrRuleData.capaMaxHeight ),
              capaMaxWidth:  parseInt( nvrRuleData.capaMaxWidth )
            }
          );
        })

      })
      
      $rootScope.$on("player.embedded.enable_rule_layer", function( event, nvrRuleData ){
        
        var ch = nvrRuleData.ch;
        var ruleLayerType = nvrRuleData.layerType; // no need
        var ruleSetterValue = window.webraExternalModule.getAiSetterValue();

        checkAndDo( function(){
          _nac.setRuleLayerType( ch, ruleSetterValue.RULE_MODE.NONE )
        });
      })

      return _module;
    }
  ]);

var player_embedded = angular.module('webra.widget.player.embedded.directive', [
  'webra.widget.player.value'
]);
player_embedded.controller('EmbeddedPlayerController', [
  '$rootScope',
  '$scope',
  '$window',
  'embeddedWidget',
  'timeModule1',
  function($rootScope, $scope, $window, embeddedWidget, timeModule1, loginModule) {
    var listenerPlayerCurrentTime;
    listenerPlayerCurrentTime = $scope.$on('player:current:time', function(event, time) {
      $scope.current_time = time.time;
      // var datetime = new timeModule1(time.time);
      // $scope.current_time = datetime.toString();
    });

    $scope.decodedFramesPerSecond = 0;
    var _sum = 0;

    $scope.$on( "after_draw", function(){
      _sum++;
    });
    
    var interval = setInterval( function(){
      $scope.decodedFramesPerSecond = _sum;
      _sum = 0;
    }, 1000 );

    $scope.$on('$locationChangeStart', function() {
      clearInterval(interval);
    });

  }]);



  player_embedded.directive('embeddedPlayer',
  function($compile, embeddedWidget, cookieModule, PLAYER_TYPE) {
    return {
      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      controller: 'EmbeddedPlayerController',
      templateUrl : 'scripts/widget/player/embedded/EmbeddedPlayerTemplate.html',
      transclude: true,
      link: function($scope, iElm, iAttrs, controller) {
        embeddedWidget.terminated = false;
        var RenderHtml = function(iAttrs) {
          
          var Player = cookieModule.getCookie('player');
          if( Player == PLAYER_TYPE.EMBEDDED ) {
              $compile(iElm.contents())($scope);
              embeddedWidget.setPlayerInfo(iAttrs.page);

          } else {
            setTimeout(function() {
              RenderHtml(iAttrs);
            },1000);
          }

        };

        RenderHtml(iAttrs);

        $scope.$on('$destroy', function() {
          embeddedWidget.terminate();
        });

        $scope.$on('$locationChangeStart', function() {
          embeddedWidget.terminate();
        });
      }
    };
  });

angular.module('webra.widget.player.embedded', [
    'webra.widget.player.embedded.service',
    'webra.widget.player.embedded.directive'
  ])
  .run(function() {

  });
