'use strict';
// TODO.
// �중�젯곜비�� 분리 �야
angular.module('webra.widget.player.activex.service', [
    'gettext',
    'webra.module.http',
    'webra.module.browser',
    'webra.module.info',
    'webra.module.login',
    'webra.module.language',
    'webra.module.cookie',
    'webra.module.time',
    'webra.widget.player.service'
  ])
  .factory('activexWidget', [
    'loginModule',
    '$http',
    '$rootScope',
    '$location',
    'infoModule',
    'gettextCatalog',
    'httpModule',
    '$routeParams',
    'languageModule',
    'cookieModule',
    'timeModule1',
    'playerModule',
    function(loginModule, $http, $rootScope, $location, infoModule, gettextCatalog, httpModule, $routeParams, languageModule, cookieModule, timeModule1, playerModule) {
      var _module = {};

      var _CamInfo = new CameraInfo()
      for(var i = 0 ; i < infoModule.getMaxChannel() ; i ++ ) {
        _CamInfo.save_avi_status[i] = false;
      }
      var _connection = new ConnectionInfo();
      var _location = "";

      _module.starttime = 0;
      _module.endtime = 0;
      _module.channel = -1;
      _module.list_of_pos_data = [];
      _module.posBeforeTime = null;
      _module.support_vca_camera = [];
      _module.act_vca_camera = [];
      _module.before_vca_data = [];

      $rootScope.$on('$locationChangeSuccess', function(event) {
        loginModule.unlockAutoLogout();
        clearInterval(_axControl.get_decode_time);
        clearInterval(_axControl.led_on);
      });

      // activex control
      function activex() {
        this.current_ch = 0;
        this.get_decode_time = false;
        this.led_on = false;
      }

      activex.prototype = {

        init_live : function(ch) {
        },
        getObject : function() {
          // activex_object = document.getElementById("ActivexPlayerObject");

          // if(activex_object != undefined)
          //   return activex_object;
          // else
          //   return false;
        },

        currentDecodeTime : function() {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");
            var time = activex_object.GetCurrentPlayTime();

            if( time > 0 ) {
              var decodeTime = {
                "time" : time,
                "mode" : ""
              };

              if(_module._location == "search"){
                decodeTime.mode = "playback";
              } else if(_module._location == "live") {
                decodeTime.mode = "live";
              } else {
                decodeTime.mode = "unknown";
              }

              $rootScope.$broadcast('player:current:time', decodeTime);
              //console.log(decodeTime);
            }
          } catch (ERR) {
          }
        },

        SelectFolder : function(path) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            return activex_object.SelectFolder(path);
          } catch (ERR) {

          }
        },

        setOSD2 : function(flag) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");
            // OSD2 �시 �용 �거
            activex_object.SetEnableOSD2(false);
          } catch (ERR) {

          }
        },
        /////////////// �규 추�.

        SetRenderType : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetRenderType(val);
          } catch(ERR) {
          }
        },
        SetCaptureType : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetCaptureType(val);
          } catch(ERR) {
          }
        },
        SetSaveFolderBackup : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetSaveFolderBackup(val);
          } catch(ERR) {
          }
        },
        SetSaveFolderCapture : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetSaveFolderCapture(val);
          } catch(ERR) {
          }
        },
        SetLiveAudioChannel : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetLiveAudioChannel(val);
          } catch(ERR) {
          }
        },
        SetAudioSync : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetAudioSync(val);
          } catch(ERR) {
          }
        },
        SetIFrameOnly : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetIFrameOnly(val);
          } catch(ERR) {
          }
        },
        SetStreamType : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetStreamType(val);
          } catch(ERR) {
          }
        },
        SetCounterData : function(param_channel, param_id, param_count) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetInitDLVACountBox(param_channel, param_id, param_count);
          } catch(ERR) {
          }
        },
        SetAiBoxRuleData : function(param_channel, rules_str) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetAIBoxRuleList(rules_str, param_channel);
          } catch(ERR) {
          }
        },
        KeepAspectRatio : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.KeepAspectRatio(val);
          } catch(ERR) {
          }
        },
        BackupCancel : function() {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.BackupCancel();
          } catch(ERR) {
          }
        },
        BackupWebRa2 : function(filename, starttime, endtime, chmask, videotype, tagname, memo) {
          // console.log("BackupWebRa2");
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");
            // chmask = 0xff;
            // videotype = 0;
            // tagname = "test tag";
            // memo = "memo test";
            var ax_protocol = parseInt(_connection.get_protocol());

            this.SetTimeZoneTable(infoModule.getAxTimezoneInfo());

            activex_object.SetAccount(_connection.get_userid(), _connection.get_userpw());
            activex_object.SetMacAddress(_connection.get_macAddr());

            activex_object.SetOEMCode(_connection.get_vendor(), _connection.get_model());

            // 3 : chmask > string 
            activex_object.BackupWebRa3(location.hostname+"/playback", parseInt(_connection.get_rtspPort(), 10)+"", ax_protocol, infoModule.getTimezoneIndex()+"", infoModule.getDst()+"", infoModule.getMaxChannel()+"", "movie", parseInt(starttime), parseInt(endtime), "", chmask, videotype, tagname, memo);
            // activex_object.BackupWebRa2(location.hostname+"/playback", parseInt(_connection.get_rtspPort(), 10)+"", ax_protocol, infoModule.getTimezoneIndex()+"", infoModule.getDst()+"", infoModule.getMaxChannel()+"", "movie", parseInt(starttime), parseInt(endtime), "", chmask, videotype, tagname, memo);
            // activex_object.BackupEx(location.hostname+"/playback", parseInt(_connection.get_rtspPort(), 10)+"", ax_protocol, infoModule.getTimezoneIndex()+"", infoModule.getDst()+"", infoModule.getMaxChannel()+"", "movie", parseInt(starttime), parseInt(endtime), "");
          } catch(ERR) {
            console.log(ERR);
          }
        },
        BackupEx : function(filename, starttime, endtime) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");
            var ax_protocol = parseInt(_connection.get_protocol());

            this.SetTimeZoneTable(infoModule.getAxTimezoneInfo());
            activex_object.BackupEx(location.hostname+"/playback", parseInt(_connection.get_rtspPort(), 10)+"", ax_protocol, infoModule.getTimezoneIndex()+"", infoModule.getDst()+"", infoModule.getMaxChannel()+"", "movie", parseInt(starttime), parseInt(endtime), "");
          } catch(ERR) {
          }
        },
        SetTimeZoneTable : function(val) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetTimeZoneTable(val);
          } catch(ERR) {
          }
        },
        play_live : function(ch) {
          try {
            if(window.location.hash.indexOf("/live") == -1) return;
            var activex_object = document.getElementById("ActivexPlayerObject");

            if (activex_object.IsConnected() == true) {
              this.video_stop();
            }

            activex_object.SetAccount(_connection.get_userid(), _connection.get_userpw());
            activex_object.SetMacAddress(_connection.get_macAddr());

            activex_object.SetOEMCode(_connection.get_vendor(), _connection.get_model());

            //TODO Max Channel 부��분리.
            if (parseInt(infoModule.getMaxChannel()) == 4 ) {
              activex_object.SetMaxLayout(1);
            } else if (parseInt(infoModule.getMaxChannel()) == 8 ) {
              activex_object.SetMaxLayout(5);
            } else if (parseInt(infoModule.getMaxChannel()) == 16 ) {
              activex_object.SetMaxLayout(6);
            } else if (parseInt(infoModule.getMaxChannel()) == 32 ) {
              activex_object.SetMaxLayout(7);
            } else {
              activex_object.SetMaxLayout(1);
            }
            this.SetRenderType(_connection.get_ActivexRender());
            this.SetCaptureType(_connection.get_ActivexCaptureType());
            this.SetSaveFolderBackup(_connection.get_ActivexDownloadLocationVideo());
            // this.SetSaveFolderCapture(_connection.get_ActivexDownloadLocationSnapshot());
            this.SetAudioSync(_connection.get_AudioSync());
            this.SetLiveAudioChannel(_connection.get_AudioChannel());
            this.SetIFrameOnly(_connection.get_StreamIFrame());
            this.SetStreamType(_connection.get_stream());
            this.KeepAspectRatio(_connection.get_AspectRatio());

                  
            /// �규

            _axControl.SetOSDString();
            _axControl.SetDLVACounter(infoModule.getDLVACounter());
            _module.OnDataInitial();

            if(ch != undefined){
              this.current_ch = parseInt(ch);
              activex_object.SetSplitMode(0, parseInt(this.current_ch+1));
              this.current_ch = activex_object.GetSelectedChannel();
            }

            var ax_protocol = parseInt(_connection.get_protocol());
            // var ax_buffer = parseInt(_connection.get_bufferTime());
            // activex_object.SetBufferTime(ax_buffer);
            activex_object.SetDateTimeFormat(_connection.get_timeFormat(), _connection.get_dateFormat());

            // get vca status
            var getSupportVCA = function() {
              var timestamp = new Date().getTime() + new Date().getMilliseconds();
              var rand = Math.floor(Math.random() * 10000) + 1;
              var url = "/cgi-bin/webra.fcgi?camera/vcasetup";

              httpModule.get(url + "?" + timestamp + rand)
                .then(getVcaSupportData, ErrorGetVcaSupportData);
            };

            var getVcaSupportData = function(data) {
              _module.support_vca_camera = data.data.data.support;
              delete data.data.data.support;
              _module.act_vca_camera = data.data.data;
            }

            var ErrorGetVcaSupportData = function(data) {
              // console.log("Error");
            }

            // get xml
            _module.before_vca_data = [];
            var getXmlData = function() {
              var selch = activex_object.GetSelectedChannel();
              var params = {
                "xml" : {
                  "ch" : selch
                }
              }
              var timestamp = new Date().getTime() + new Date().getMilliseconds();
              var rand = Math.floor(Math.random() * 10000) + 1;
              var url = "camera/vcasetup/get_dmva";

              httpModule.put(url + "?" + timestamp + rand, params)
                .then(setVcaData, ErrorSetVcaData);
            };

            var setVcaData = function(data){
              var selch = activex_object.GetSelectedChannel();
              var xml = data.data.data.xml.xml;

              if(_module.before_vca_data.length == 0) {
                _module.before_vca_data = xml;
                activex_object.VCASetConfig(xml, selch);
              } else {
                if(_module.before_vca_data != xml) {
                  _module.before_vca_data = xml;
                  activex_object.VCASetConfig(xml, selch);
                }
              }
            }

            var ErrorSetVcaData = function(data) {
              // console.log("error");
            }

            //set OSD
            _CamInfo.osd_timestamp2 = true;
            this.setOSD2(_CamInfo.osd_timestamp2);
            this.SetTimeZoneTable(infoModule.getAxTimezoneInfo());
            activex_object.SessionOpen(location.hostname + "/live", parseInt(_connection.get_rtspPort(), 10), ax_protocol, 1, 1, 0, 0);
            if(this.get_decode_time != false){
              clearInterval(this.get_decode_time);
            }
            // if(this.led_on != false) {
            //   clearInterval(this.led_on);
            // }
            // this.led_on = setInterval(function(){
            //   httpModule.post_old("api=dvr.dvrledon", loginModule.getBase64Token());
            // }, 5000);
            this.get_decode_time = setInterval(function() {
              var a = _axControl.currentDecodeTime();
              var capability = infoModule.getDeviceCapability();
              var selch = activex_object.GetSelectedChannel();

              // if(capability.support_dmva) {
              //   getSupportVCA();
              //   if(activex_object.GetLayout == 0 && _module.support_vca_camera[selch].sup_va == true && _module.act_vca_camera[selch].act == true) {
              //     activex_object.KeepAspectRatio(false); //Adjust the aspect ratio to window size
              //     getXmlData();
              //   } else {
              //     activex_object.KeepAspectRatio(_connection.get_AspectRatio());
              //   }
              // }
            },1000);
            if(_axControl.playLiveTimeoutManager!=null || _axControl.playLiveTimeoutManager!=undefined) {
              clearInterval(_axControl.playLiveTimeoutManager);
              _axControl.playLiveTimeoutManager=null;
            }
          } catch (No_Activex_Download) {
            //console.log("Activex Download");
            //console.log(No_Activex_Download);
            if (_axControl.playLiveTimeoutManager==undefined || _axControl.playLiveTimeoutManager==null) {
              _axControl.playLiveTimeoutManager=setTimeout(function(){
                _axControl.play_live();
              }, 5000);
            }
          }
        },
        init_osd_string : function() {
          // 0 : connect
          // 1 : video loss
          // 2 : no video
          // 3 : covert - no video
          // 4 : covert - covert

          var status = infoModule.getCameraStatus();
          var activex_object = document.getElementById("ActivexPlayerObject");

          var novideo = languageModule.getString("NO VIDEO");
          var covert = languageModule.getString("COVERT");
          var vloss = languageModule.getString("VIDEO LOSS");
          var norecord = languageModule.getString("NO RECORD")
          var endvideo = languageModule.getString("END VIDEO")
          var overlap = languageModule.getString("OVERLAPPED")
          // LIVE SET LANG
          activex_object.SetVideoLiveOsdString(0, "");
          activex_object.SetVideoLiveOsdString(1, vloss);
          activex_object.SetVideoLiveOsdString(2, novideo);
          activex_object.SetVideoLiveOsdString(3, novideo);
          activex_object.SetVideoLiveOsdString(4, covert);

          // PLAYBACK SET LANG
          activex_object.SetVideoPlayBackOsdString(0, "");
          activex_object.SetVideoPlayBackOsdString(1, norecord);
          activex_object.SetVideoPlayBackOsdString(2, endvideo);
          activex_object.SetVideoPlayBackOsdString(3, covert);
          activex_object.SetVideoPlayBackOsdString(4, overlap);
        },
        play_setup_live : function(ch) {
          //console.log("play_live");
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            if (activex_object.IsConnected() == true) {
              this.video_stop();
            }

            activex_object.SetAccount(_connection.get_userid(), _connection.get_userpw());
            activex_object.SetMacAddress(_connection.get_macAddr());

            activex_object.SetOEMCode(_connection.get_vendor(), _connection.get_model());

            // //TODO Max Channel 부��분리.
            // if (parseInt(infoModule.max_channel) == 4 ) {
            //   activex_object.SetMaxLayout(1);
            // } else if (parseInt(infoModule.max_channel) == 8 ) {
            //   activex_object.SetMaxLayout(5);
            // } else if (parseInt(infoModule.max_channel) == 16 ){
            //   activex_object.SetMaxLayout(6);
            // } else {
            //   activex_object.SetMaxLayout(1);
            // }

            // SetSplitMode1(parseInt(ch)+1);

            activex_object.SetSetupMode(1);

            this.SetRenderType(_connection.get_ActivexRender());
            this.SetCaptureType(_connection.get_ActivexCaptureType());
            this.SetSaveFolderBackup(_connection.get_ActivexDownloadLocationVideo());
            // this.SetSaveFolderCapture(_connection.get_ActivexDownloadLocationSnapshot());
            this.SetAudioSync(_connection.get_AudioSync());
            this.SetLiveAudioChannel(_connection.get_AudioChannel());
            this.SetIFrameOnly(_connection.get_StreamIFrame());
            this.SetStreamType(_connection.get_stream());
            this.KeepAspectRatio(_connection.get_AspectRatio());


            _axControl.SetOSDString();

            // stream type 결정�는 부분인��분� notification �로 변경할��
            // if(playerType == "ActivexMain")
            // activex_object.SetStreamType(0);
            // else
            //   activex_object.SetStreamType(2);
            if(ch != undefined){
              this.current_ch = parseInt(ch);
              activex_object.SetSplitMode(0, parseInt(this.current_ch+1));
              this.current_ch = activex_object.GetSelectedChannel();
            }
            var ax_protocol = parseInt(_connection.get_protocol());
            var ax_buffer = parseInt(_connection.get_bufferTime());
            // activex_object.SetBufferTime(ax_buffer);
            activex_object.SetDateTimeFormat(_connection.get_timeFormat(), _connection.get_dateFormat());

            //set OSD
            _CamInfo.osd_timestamp2 = true;
            this.setOSD2(_CamInfo.osd_timestamp2);
            this.SetTimeZoneTable(infoModule.getAxTimezoneInfo());
            activex_object.SessionOpen(location.hostname + "/live", parseInt(_connection.get_rtspPort(), 10), ax_protocol, 1, 1, 0, 0);

            if(this.get_decode_time != false){
              clearInterval(this.get_decode_time);
            }
            // if(this.led_on != false) {
            //   clearInterval(this.led_on);
            // }
            this.get_decode_time = setInterval(function() {
              _axControl.currentDecodeTime();
            },1000);
            // this.led_on = setInterval(function(){
            //   httpModule.post_old("api=dvr.dvrledon", loginModule.getBase64Token());
            // }, 5000);
          } catch (No_Activex_Download) {
            //console.log("Activex Download");
            //console.log(No_Activex_Download);
          }
        },
        play_setup_openmode : function(ch) {
          console.log("play_live");
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            if (activex_object.IsConnected() == true) {
              this.video_stop();
            }

            activex_object.SetAccount(_connection.get_userid(), _connection.get_userpw());
            activex_object.SetMacAddress(_connection.get_macAddr());

            activex_object.SetOEMCode(_connection.get_vendor(), _connection.get_model());

            // //TODO Max Channel 부��분리.
            // if (parseInt(infoModule.max_channel) == 4 ) {
            //   activex_object.SetMaxLayout(1);
            // } else if (parseInt(infoModule.max_channel) == 8 ) {
            //   activex_object.SetMaxLayout(5);
            // } else if (parseInt(infoModule.max_channel) == 16 ){
            //   activex_object.SetMaxLayout(6);
            // } else {
            //   activex_object.SetMaxLayout(1);
            // }

            // SetSplitMode1(parseInt(ch)+1);

            activex_object.SetSetupMode(1);

            this.SetRenderType(_connection.get_ActivexRender());
            this.SetCaptureType(_connection.get_ActivexCaptureType());
            this.SetSaveFolderBackup(_connection.get_ActivexDownloadLocationVideo());
            // this.SetSaveFolderCapture(_connection.get_ActivexDownloadLocationSnapshot());
            this.SetAudioSync(_connection.get_AudioSync());
            this.SetLiveAudioChannel(_connection.get_AudioChannel());
            this.SetIFrameOnly(_connection.get_StreamIFrame());
            this.SetStreamType(_connection.get_stream());
            this.KeepAspectRatio(_connection.get_AspectRatio());
            activex_object.SetEnableOSD(0, 0, 0, 0);

            // stream type 결정�는 부분인��분� notification �로 변경할��
            // if(playerType == "ActivexMain")
            // activex_object.SetStreamType(0);
            // else
            //   activex_object.SetStreamType(2);
            if(ch != undefined){
              this.current_ch = parseInt(ch);
              activex_object.SetSplitMode(0, parseInt(this.current_ch+1));
              this.current_ch = activex_object.GetSelectedChannel();
            }
            var ax_protocol = parseInt(_connection.get_protocol());
            var ax_buffer = parseInt(_connection.get_bufferTime());
            // activex_object.SetBufferTime(ax_buffer);
            activex_object.SetDateTimeFormat(_connection.get_timeFormat(), _connection.get_dateFormat());

            //set OSD
            _CamInfo.osd_timestamp2 = false;
            this.setOSD2(_CamInfo.osd_timestamp2);
            this.SetTimeZoneTable(infoModule.getAxTimezoneInfo());
            activex_object.SessionOpen(location.hostname + "/live", parseInt(_connection.get_rtspPort(), 10), ax_protocol, 1, 1, 0, 0);

            if(this.get_decode_time != false){
              clearInterval(this.get_decode_time);
            }
            // if(this.led_on != false) {
            //   clearInterval(this.led_on);
            // }
            this.get_decode_time = setInterval(function() {
              _axControl.currentDecodeTime();
            },1000);
            // this.led_on = setInterval(function(){
            //   httpModule.post_old("api=dvr.dvrledon", loginModule.getBase64Token());
            // }, 5000);
          } catch (No_Activex_Download) {
            setTimeout(function(){
              _axControl.play_setup_openmode(ch);
            }, 1000)
            //console.log("Activex Download");
            //console.log(No_Activex_Download);
          }
        },
        play_vca_setup_live : function(ch) {
          //console.log("play_live");
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            if (activex_object.IsConnected() == true) {
              this.video_stop();
            }

            activex_object.SetAccount(_connection.get_userid(), _connection.get_userpw());
            activex_object.SetMacAddress(_connection.get_macAddr());

            activex_object.SetOEMCode(_connection.get_vendor(), _connection.get_model());

            // //TODO Max Channel 부��분리.
            // if (parseInt(infoModule.max_channel) == 4 ) {
            //   activex_object.SetMaxLayout(1);
            // } else if (parseInt(infoModule.max_channel) == 8 ) {
            //   activex_object.SetMaxLayout(5);
            // } else if (parseInt(infoModule.max_channel) == 16 ){
            //   activex_object.SetMaxLayout(6);
            // } else {
            //   activex_object.SetMaxLayout(1);
            // }

            // SetSplitMode1(parseInt(ch)+1);

            activex_object.SetSetupMode(2);

            this.SetRenderType(_connection.get_ActivexRender());
            this.SetCaptureType(_connection.get_ActivexCaptureType());
            this.SetSaveFolderBackup(_connection.get_ActivexDownloadLocationVideo());
            // this.SetSaveFolderCapture(_connection.get_ActivexDownloadLocationSnapshot());
            this.SetAudioSync(_connection.get_AudioSync());
            this.SetLiveAudioChannel(_connection.get_AudioChannel());
            this.SetIFrameOnly(_connection.get_StreamIFrame());
            this.SetStreamType(_connection.get_stream());
            this.KeepAspectRatio(_connection.get_AspectRatio());


            _axControl.SetOSDString();

            // stream type 결정�는 부분인��분� notification �로 변경할��
            // if(playerType == "ActivexMain")
            // activex_object.SetStreamType(0);
            // else
            //   activex_object.SetStreamType(2);
            if(ch != undefined){
              this.current_ch = parseInt(ch);
              activex_object.SetSplitMode(0, parseInt(this.current_ch+1));
              this.current_ch = activex_object.GetSelectedChannel();
            }
            var ax_protocol = parseInt(_connection.get_protocol());
            var ax_buffer = parseInt(_connection.get_bufferTime());
            // activex_object.SetBufferTime(ax_buffer);
            activex_object.SetDateTimeFormat(_connection.get_timeFormat(), _connection.get_dateFormat());

            //set OSD
            _CamInfo.osd_timestamp2 = true;
            this.setOSD2(_CamInfo.osd_timestamp2);
            this.SetTimeZoneTable(infoModule.getAxTimezoneInfo());
            activex_object.SessionOpen(location.hostname + "/live", parseInt(_connection.get_rtspPort(), 10), ax_protocol, 1, 1, 0, 0);

            if(this.get_decode_time != false){
              clearInterval(this.get_decode_time);
            }
            // if(this.led_on != false) {
            //   clearInterval(this.led_on);
            // }
            this.get_decode_time = setInterval(function() {
              _axControl.currentDecodeTime();
            },1000);
            // this.led_on = setInterval(function(){
            //   httpModule.post_old("api=dvr.dvrledon", loginModule.getBase64Token());
            // }, 5000);
          } catch (No_Activex_Download) {
            //console.log("Activex Download");
            //console.log(No_Activex_Download);
          }
        },
        play_fisheye_setup_live : function(ch) {
          console.log("play_live_fisyeye");
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            if (activex_object.IsConnected() == true) {
              this.video_stop();
            }

            activex_object.SetAccount(_connection.get_userid(), _connection.get_userpw());
            activex_object.SetMacAddress(_connection.get_macAddr());

            activex_object.SetOEMCode(_connection.get_vendor(), _connection.get_model());

            activex_object.SetSetupMode(2);

            this.SetRenderType(_connection.get_ActivexRender());
            this.SetCaptureType(_connection.get_ActivexCaptureType());
            this.SetSaveFolderBackup(_connection.get_ActivexDownloadLocationVideo());
            // this.SetSaveFolderCapture(_connection.get_ActivexDownloadLocationSnapshot());
            this.SetAudioSync(_connection.get_AudioSync());
            this.SetLiveAudioChannel(_connection.get_AudioChannel());
            this.SetIFrameOnly(_connection.get_StreamIFrame());
            this.SetStreamType(_connection.get_stream());
            this.KeepAspectRatio(_connection.get_AspectRatio());


            _axControl.SetOSDString();

            if(ch != undefined){
              this.current_ch = parseInt(ch);
              activex_object.SetSplitMode(0, parseInt(this.current_ch+1));
              this.current_ch = activex_object.GetSelectedChannel();
            }
            var ax_protocol = parseInt(_connection.get_protocol());
            var ax_buffer = parseInt(_connection.get_bufferTime());
            var default_view = cookieModule.getCookie("fisheyeViewType" + $rootScope.watcherchannel) == undefined ?
                              infoModule.data.data[$rootScope.watcherchannel].default_view
                              : cookieModule.getCookie("fisheyeViewType" + $rootScope.watcherchannel)

            // activex_object.SetBufferTime(ax_buffer);
            activex_object.SetDateTimeFormat(_connection.get_timeFormat(), _connection.get_dateFormat());

            //set OSD
            _CamInfo.osd_timestamp2 = true;
            this.setOSD2(_CamInfo.osd_timestamp2);
            this.SetTimeZoneTable(infoModule.getAxTimezoneInfo());
            activex_object.SessionOpen(location.hostname + "/live", parseInt(_connection.get_rtspPort(), 10), ax_protocol, 1, 1, 0, 0);
            // activex_object.SetFisheyeParam(this.current_ch, infoModule.data[this.current_ch].mount_mode, infoModule.data[this.current_ch].default_view);
            activex_object.SetFisheyeParam(this.current_ch, infoModule.data[this.current_ch].mount_mode, default_view);

            if(this.get_decode_time != false){
              clearInterval(this.get_decode_time);
            }

            this.get_decode_time = setInterval(function() {
              _axControl.currentDecodeTime();
            },1000);

          } catch (No_Activex_Download) {
            //console.log("Activex Download");
            //console.log(No_Activex_Download);
          }
        },
        video_stop : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            //// //console.log("ACTIVEX session close");
            activex_object.SessionClose();
          }
          catch (e)
          {

          }
        },
        SetLanguage : function(lang) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            return activex_object.SetJsonLanguage(lang);
          }
          catch (e)
          {
            //console.log(e);
          }
        },
        SetOSDString : function(data) {
          //console.log(ch);
          try {
            for(var i = 0 ; i < infoModule.getMaxChannel() ; i ++ ) {
              if( window.location.hash.indexOf("/setup/camera/installation") != -1 ) {
                activex_object.SetVideoStatusFlag(0, status[i]);
              } else {
                activex_object.SetVideoStatusFlag(i, status[i]);
              }

            }
            // return activex_object.VCASetConfig(xmlstr, ch);
          }
          catch (e)
          {
            //console.log(e);
          }
        },
        SetDLVACounter : function(data, beforedata) {
          //console.log(ch);
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");
            if( window.location.hash.indexOf("/live") == 1 ) {
              for(var ch = 0; ch < infoModule.getMaxChannel(); ch++) {
                if(_module._location == "live") {
                  if(beforedata == null) {
                    // init
                    if(data[ch].dlva_act && data[ch].dlva_idz_act && data[ch].active && data[ch].d_color) {
                      if(data[ch].person_act) activex_object.SetDLVAObjectCount(ch, data[ch].person_act, data[ch].d_color, data[ch].person, "person");
                      if(data[ch].vehicle_act) activex_object.SetDLVAObjectCount(ch, data[ch].vehicle_act, data[ch].d_color, data[ch].vehicle, "vehicle");
                      if(data[ch].animal_act) activex_object.SetDLVAObjectCount(ch, data[ch].animal_act, data[ch].d_color, data[ch].animal, "animal");
                    }
                  } else {
                    var change_act_type = (beforedata[ch].dlva_act != data[ch].dlva_act) || (beforedata[ch].dlva_idz_act != data[ch].dlva_idz_act) ? true : false;
                    var change_counter_act = (beforedata[ch].active != data[ch].active) ? true : false;
                    var change_d_color = beforedata[ch].d_color != data[ch].d_color ? true : false;
                    var change_object_act = (beforedata[ch].person_act != data[ch].person_act) 
                                            || (beforedata[ch].vehicle_act != data[ch].vehicle_act)
                                            || (beforedata[ch].animal_act != data[ch].animal_act) 
                                            ? true : false;
                    var change_object_person_act = (beforedata[ch].person_act != data[ch].person_act) ? true : false;
                    var change_object_vehicle_act = (beforedata[ch].vehicle_act != data[ch].vehicle_act) ? true : false;
                    var change_object_animal_act = (beforedata[ch].animal_act != data[ch].animal_act) ? true : false;
                    var change_person_counter = (beforedata[ch].person != data[ch].person) ? true : false;
                    var change_vehicle_counter = (beforedata[ch].vehicle != data[ch].vehicle) ? true : false;
                    var change_animal_counter = (beforedata[ch].animal != data[ch].animal) ? true : false;
                    if(data[ch].dlva_act && data[ch].dlva_idz_act) { // dlva activation = true && detection type = true
                      if(change_act_type) { // change dlva activation || detection type
                        if(data[ch].d_color != 0) {
                          // display = true
                          if(data[ch].person_act) activex_object.SetDLVAObjectCount(ch, data[ch].person_act, data[ch].d_color, data[ch].person, "person");
                          if(data[ch].vehicle_act) activex_object.SetDLVAObjectCount(ch, data[ch].vehicle_act, data[ch].d_color, data[ch].vehicle, "vehicle");
                          if(data[ch].animal_act) activex_object.SetDLVAObjectCount(ch, data[ch].animal_act, data[ch].d_color, data[ch].animal, "animal");
                        } else {
                          // display = false
                          activex_object.SetDLVAObjectCount(ch, false, data[ch].d_color, 0, "");    
                        }
                      } else {
                        if(data[ch].active && data[ch].d_color) { // counter_active = true && counter_d_color = true 
                          if(change_d_color || change_counter_act) { // change d_color || change counter active
                            if(data[ch].person_act) activex_object.SetDLVAObjectCount(ch, data[ch].person_act, data[ch].d_color, data[ch].person, "person");
                            if(data[ch].vehicle_act) activex_object.SetDLVAObjectCount(ch, data[ch].vehicle_act, data[ch].d_color, data[ch].vehicle, "vehicle");
                            if(data[ch].animal_act) activex_object.SetDLVAObjectCount(ch, data[ch].animal_act, data[ch].d_color, data[ch].animal, "animal");
                          } else {
                            if(change_object_act) { // change object active
                              if(change_object_person_act) activex_object.SetDLVAObjectCount(ch, data[ch].person_act, data[ch].d_color, data[ch].person, "person");
                              if(change_object_vehicle_act) activex_object.SetDLVAObjectCount(ch, data[ch].vehicle_act, data[ch].d_color, data[ch].vehicle, "vehicle");
                              if(change_object_animal_act) activex_object.SetDLVAObjectCount(ch, data[ch].animal_act, data[ch].d_color, data[ch].animal, "animal");
                            } else {
                              // change counter value 
                              if(change_person_counter) activex_object.SetDLVAObjectCount(ch, data[ch].person_act, data[ch].d_color, data[ch].person, "person");
                              if(change_vehicle_counter) activex_object.SetDLVAObjectCount(ch, data[ch].vehicle_act, data[ch].d_color, data[ch].vehicle, "vehicle");
                              if(change_animal_counter) activex_object.SetDLVAObjectCount(ch, data[ch].animal_act, data[ch].d_color, data[ch].animal, "animal");
                            }
                          }
                        } else {
                          // display = false
                          if(change_d_color || change_counter_act) activex_object.SetDLVAObjectCount(ch, false, 0, 0, "");    
                        }
                      }
                    } else {
                      // display = false
                      if(change_act_type) activex_object.SetDLVAObjectCount(ch, false, 0, 0, "");
                    }
                  }
                } else if(_module._location == "search") {
                  if(data[ch].dlva_act) activex_object.SetDLVAObjectCount(ch, false, 0, 0, "");
                }
              }
            }
          }
          catch (e)
          {
            //console.log(e);
          }
        },
        EnableVA : function(ch, flag) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");
            if ( ch != null ){
              return activex_object.EnableVA2(ch, flag);
            }else{
            return activex_object.EnableVA(flag);
          }
          }
          catch (e)
          {
            // console.log(e);
          }
        },
        SetVaLicense : function(ch, flag, type) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            return activex_object.SetVaLicense(ch, flag, type);
          }
          catch (e)
          {

          }
        },
        VCASetConfig : function(ch, xmlstr) {
          //console.log(ch);
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");
            // var base64_xml_data = btoa(xmlstr);

            return activex_object.VCASetConfig(xmlstr, ch);
          }
          catch (e)
          {

          }
        },
        VCAGetConfig : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            return activex_object.VCAGetConfig(ch);
          }
          catch (e)
          {

          }
        },
        StartWizard : function(){
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            return activex_object.StartWizard();
          }
          catch (e)
          {

          }
        },
        SetupSubmenu : function() {
          //console.log("SetupSubmenu");
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            return activex_object.SetupSubmenu();
          }
          catch (e)
          {
            //console.log(e);
          }
        },
        GetDLVAModifyConfig: function(param_channel) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            return activex_object.GetDLVAModifyConfig(param_channel);
          } catch(e) {

          }
        },
        // ActiveX Playback
        init_playback : function(ch) {

        },
        // ActiveX Event
        set_border : function(ch) {
          var BORDER_ALPHA = "000000";
          var BORDER_WHITE = "FFFFFF";
          var BORDER_GRAY = "384E4A";
          var BORDER_YELLOW = "FFFF00";
          var BORDER_BLUE = "0000FF";
          var BORDER_GREEN = "00FF00";
          var BORDER_RED = "FF0000";
        },
        AuthCh_CheckCovert : function(ch) {
          var tmp = _CamInfo.get_covert();
          //console.log(tmp[ch]);
          if(tmp[ch] == undefined)
            return false;

          var userid = cookieModule.getCookie('userid');
          var grpid = cookieModule.getCookie('grpid');

          if( window.location.hash.indexOf("/setup/camera/installation") != -1 ) {
            return false
          }

          if(grpid == "ADMIN") {
            if(tmp[ch].cv_admin)
              return true;
          } else if(grpid == "MANAGER") {
            if(tmp[ch].cv_manager)
              return true;
          } else if(grpid == "USER") {
            if(tmp[ch].cv_user)
              return true;
          } else {
            if(tmp[ch].cv_logoff)
              return true;
          }

          if(tmp[ch].usr_covert)
            return true;

          return false;
        },
        set_title : function(data) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            for (var ch = 0; ch < infoModule.getMaxChannel(); ch++) {
              if (_CamInfo.title_on) {
                // TODO
                // �용Auth �라 체크�는 부붣어�함. (covert �거 같� 권한뭔� �런거인)
                var cv = this.AuthCh_CheckCovert(ch);
                if (cv == false) {
                  activex_object.SetCameraName(ch, data["name" + ch]);
                } else {
                  if (infoModule.model.indexOf("IPX_") != -1) {
                    // activex_object.SetCameraName(ch, "CAM" + parseInt(ch + 1));
                    activex_object.SetCameraName(ch, data["name" + ch]);
                  } else {
                    activex_object.SetCameraName(ch, data["name" + ch]);
                  }
                }
              } else {
                activex_object.SetCameraName(ch, "");
              }
            }
          } catch (No_Activex_Download) {
          }
        },
        set_maxchannel : function(ch) {
          _connection.maxchannel = ch;
        },
        set_title_option : function(ch) {
          //title on
        },
        set_dmva_role : function(ch, vadata) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            var SetVCA = activex_object.VCASetConfig(vadata, ch);
            if(!SetVCA)
              return false;
          } catch(ERROR) {
            return false;
          }

          return true;
        },
        get_dmva_role : function(ch) {

        },
        set_covert : function(data) {
          var bOSDEnable = 1;
          var lColor = parseInt("0000ff", 16);

          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            var covert = _CamInfo.get_covert();

            var COVERT_DISP = 1;

            for ( var ch = 0; ch < infoModule.getMaxChannel(); ch++) {
                var channelCovert = playerModule.getChannelCovertInfo( covert, ch );
                
                if (infoModule.model.indexOf("IPX_") != -1) {
                    var lColor = parseInt("000000", 16);
                    activex_object.SetCovertV2(ch, channelCovert.isCoverted, bOSDEnable, lColor, channelCovert.msg, parseInt(COVERT_DISP, 10), true);
                } else {
                    var lColor = parseInt("0000ff", 16);
                    activex_object.SetCovert(ch, channelCovert.isCoverted, bOSDEnable, lColor, channelCovert.msg, parseInt(COVERT_DISP, 10));
                }
            }
          } catch(ERROR) {

          }
        },
        set_model : function(ch) {

        },
        set_vloss : function(data) {
          var CovertMsg0 = gettextCatalog.getString("NO VIDEO");
          var CovertMsg1 = gettextCatalog.getString("COVERT");
          var CovertMsg2 = gettextCatalog.getString("VIDEO LOSS");
          var DataOverlap = gettextCatalog.getString("OVERLAPPED");
          var NoData = gettextCatalog.getString("NO DATA");
          var status = infoModule.getCameraStatus();

          try {
            var activex_object = document.getElementById("ActivexPlayerObject");
            var CovertMsg = CovertMsg0;

            if(_module._location == "live" && $location.path() != "/setup/camera/installation") {
              for (var ch = 0; ch < infoModule.getMaxChannel(); ch++) {
                //decide covert massage.
                status[ch]==1 ? CovertMsg=CovertMsg2
                : status[ch]==2 ? CovertMsg=CovertMsg0
                : CovertMsg="";

                //set video status.
                activex_object.SetVideoLoss(ch, parseInt(status[ch]), 1, CovertMsg);
              }
            }
          } catch (No_Activex_Download) {
          }
          this.set_covert();
        },
        set_event_osd_option : function(data) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetEventOSD(data);
          } catch (No_Activex_Download) {
            ////console.log("activex not load");
          }
        },
        set_stream_option : function(data) {
          try{
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetStreamType(data);
          } catch(ERROR) {

          }
        },
        run_snapshot : function(data) {
          loginModule.lockAutoLogout();

          if(!infoModule.getSupportSnapshot()) {
            alert(languageModule.getString('Snapshots cannot be saved because the snapshot support option in the System -> Security menu is turned off.'));
            return false;
          }

          try{
            var activex_object = document.getElementById("ActivexPlayerObject");

            var path = cookieModule.getCookie('snapshotLocation');
            var timestamp = new Date().getTime() + new Date().getMilliseconds();
            var time = new Date();
            var rand = Math.floor(Math.random() * 10000) + 1;

            var time = new timeModule1();

            var time_str = time.dateString2();
            time_str += "_" + time.timeString2();

            var file_format = cookieModule.getCookie('file_format');
            if(!file_format) {
              file_format = ".jpg";
            } else {
              file_format = ".bmp";
            }

            //TODO � 0- _- 채널�겠지....
            var filename = path + "\\" + parseInt(this.get_channel()+1) + "ch" + time_str + "_" + rand + file_format;
            // alert("TTTT");
            //console.log(ax);

            activex_object.CaptureImage(this.get_channel(), filename);
          } catch(ERROR) {

          }

          loginModule.unlockAutoLogout();
        },
        run_print : function(ch) {
          try{
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.print();
          } catch(ERROR) {

          }
        },
        run_save_avi : function(ch) {

          try{
            var activex_object = document.getElementById("ActivexPlayerObject");

            var path = cookieModule.getCookie('videoLocation');
            var timestamp = new Date().getTime() + new Date().getMilliseconds();
            var rand = Math.floor(Math.random() * 10000) + 1;
            var time = new timeModule1();
            var time_str = time.dateString2();
            var activex_channel = this.get_channel();

            time_str += "_" + time.timeString2();

            _CamInfo.save_avi_status[activex_channel] = !_CamInfo.save_avi_status[activex_channel];

            if(_CamInfo.save_avi_status[activex_channel]){
              //TODO � 0- _- 채널�겠지....
              var filename = path + "\\"+ parseInt(activex_channel+1) +"ch_" + time_str + "_" + rand + ".avi";

              activex_object.StartBackup(this.get_channel(), filename, 0, 0);
              loginModule.lockAutoLogout();
            } else {
              activex_object.StopBackup(this.get_channel());
              loginModule.unlockAutoLogout();
            }

          } catch(ERROR) {

          }
        },
        run_panic : function(ch) {

        },
        run_audio : function(ch) {
          _CamInfo.audio_status = !_CamInfo.audio_status;
          //console.log(_CamInfo.audio_status);
          try{
            var activex_object = document.getElementById("ActivexPlayerObject");

            if(!_CamInfo.audio_status){
              activex_object.SetMute("true");
            } else {
              activex_object.SetMute("false");
            }
          } catch(ERROR) {

          }
        },
        run_mic : function(ch) {
          _CamInfo.mic_status = !_CamInfo.mic_status;
          //console.log(_CamInfo.mic_status);
          try{
            var activex_object = document.getElementById("ActivexPlayerObject");

            if(_CamInfo.mic_status){
              activex_object.SetDuplexAudio("true");
            } else {
              activex_object.SetDuplexAudio("false");
            }
          } catch(ERROR) {

          }
        },
        run_zoom : function(ch) {

        },
        set_osd_option : function(ch) {

          if(_module._location == 'live'){
            if(infoModule.getOSDTitle()){
              _CamInfo.osd_title  = !_CamInfo.osd_title;
            } else {
              _CamInfo.osd_title = infoModule.getOSDTitle();
            }

            _CamInfo.osd_record  = !_CamInfo.osd_record;
            _CamInfo.osd_timestamp  = !_CamInfo.osd_timestamp;
            _CamInfo.osd_timestamp2  = !_CamInfo.osd_timestamp2;
            _CamInfo.osd_resolution  = !_CamInfo.osd_resolution;
          } else {
            if(infoModule.getOSDTitle()){
              _CamInfo.osd_title  = !_CamInfo.osd_title;
            } else {
              _CamInfo.osd_title = infoModule.getOSDTitle();
            }

            _CamInfo.osd_record  = !_CamInfo.osd_record;
            _CamInfo.osd_timestamp  = !_CamInfo.osd_timestamp;
            _CamInfo.osd_timestamp2  = !_CamInfo.osd_timestamp2;
            _CamInfo.osd_resolution  = !_CamInfo.osd_resolution;
          }

          try {
            var activex_object = document.getElementById("ActivexPlayerObject");


            activex_object.SetEnableOSD(_CamInfo.osd_title, _CamInfo.osd_record, _CamInfo.osd_timestamp, _CamInfo.osd_resolution);
            this.setOSD2(_CamInfo.osd_timestamp2);
          } catch(ERROR) {

          }
        },
        set_osd_title_option : function() {
          if(_CamInfo.osd_record){
            _CamInfo.osd_title =  infoModule.getOSDTitle();
          }

          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetEnableOSD(_CamInfo.osd_title, _CamInfo.osd_record, _CamInfo.osd_timestamp, _CamInfo.osd_resolution);
          } catch(ERROR) {

          }
        },
        run_freeze : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.PlayPause();
          } catch(ERROR) {

          }
        },
        run_fullscreen : function(ch) {

        },
        is_connected: function() {
          var activex_object = document.getElementById("ActivexPlayerObject");
          return activex_object.isConnected();
        },
        set_channel : function(ch) {
          this.current_ch = parseInt(ch);
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetSplitMode(0, parseInt(this.current_ch+1));
            this.current_ch = activex_object.GetSelectedChannel();
          } catch (ERROR) {
            if (_axControl.chTimeoutManager==undefined || _axControl.chTimeoutManager==null) {
              _axControl.chTimeoutManager = setTimeout(
                function(){
                  _axControl.set_channel(ch)
                }, 1000);
            }

          }
        },
        get_channel : function(ch) {
          var activex_object = document.getElementById("ActivexPlayerObject");

          this.current_ch = activex_object.GetSelectedChannel();
          return this.current_ch;
        },
        run_sequence : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetSplitMode(1, 0);
          } catch (ERROR) {

          }
        },
        run_shift : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SetSplitModeManual();

          } catch (ERROR) {

          }
        },
        set_view_mode : function(mode, data) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            switch(mode){
              case 1:
                activex_object.SetSplitMode(0, parseInt(data+1));
                break;
              case 4:
                activex_object.SetSplitMode(1, 0);
                break;
              case 8:
                activex_object.SetSplitMode(4, 0);
                break;
              case 9:
                activex_object.SetSplitMode(5, 0);
                break;
              case 16:
              case 32:
                activex_object.SetSplitMode(6, 0);
                break;
              default:
                break;
            }
          } catch (ERROR) {

          }
        },
        playback_play : function(StartTime, EndTime, ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            if (activex_object.IsConnected() == true) {
              this.video_stop();
            }
            ////console.log(activex_object);
            // //console.log(StartTime);
            activex_object.SetAccount(_connection.get_userid(), _connection.get_userpw());
            activex_object.SetMacAddress(_connection.get_macAddr());

            activex_object.SetOEMCode(_connection.get_vendor(), _connection.get_model());

            //TODO Max Channel 부��분리.
            if (parseInt(infoModule.getMaxChannel()) == 4 ) {
              activex_object.SetMaxLayout(1);
            } else if (parseInt(infoModule.getMaxChannel()) == 8 ) {
              activex_object.SetMaxLayout(5);
            } else if (parseInt(infoModule.getMaxChannel()) == 16 ) {
              activex_object.SetMaxLayout(6);
            } else if (parseInt(infoModule.getMaxChannel()) == 32 ) {
              activex_object.SetMaxLayout(7);
            } else {
              activex_object.SetMaxLayout(1);
            }

            this.SetRenderType(_connection.get_ActivexRender());
            this.SetCaptureType(_connection.get_ActivexCaptureType());
            this.SetSaveFolderBackup(_connection.get_ActivexDownloadLocationVideo());
            this.SetSaveFolderCapture(_connection.get_ActivexDownloadLocationSnapshot());
            this.SetAudioSync(_connection.get_AudioSync());
            this.SetLiveAudioChannel(_connection.get_AudioChannel());
            this.SetIFrameOnly(_connection.get_StreamIFrame());
            this.SetStreamType(_connection.get_stream());
            this.KeepAspectRatio(_connection.get_AspectRatio());

            // _axControl.SetOSDString();
            _axControl.SetDLVACounter(infoModule.getDLVACounter());

            var ax_protocol = parseInt(_connection.get_protocol());
            var ax_buffer = parseInt(_connection.get_bufferTime());
            // activex_object.SetBufferTime(ax_buffer);
            activex_object.SetDateTimeFormat(_connection.get_timeFormat(), _connection.get_dateFormat());

            // set PosDataOption
            activex_object.PosDataOption(_connection.get_ActivexPosDisplay(), _connection.get_ActivexPosDisplayTime(), _connection.get_ActivexPosFontSize());

            //set OSD
            // _CamInfo.osd_timestamp2 = false;
            // this.setOSD2(_CamInfo.osd_timestamp2);
            //console.log(parseInt(EndTime));
            this.SetTimeZoneTable(infoModule.getAxTimezoneInfo());
            activex_object.SessionOpen(location.hostname + "/playback", parseInt(_connection.get_rtspPort(), 10), ax_protocol, 1, 1, parseInt(StartTime), parseInt(EndTime));

            ///////////////////////web_pos////////////////////////
            // 1. Get text data for displaying activex.

              var _get_pos_log = function(starttime) {

                var fromTime = new timeModule1(parseInt(starttime));
                var toTime   = new timeModule1(parseInt(starttime + 120));

                var set_log = {
                  "event": {
                    "alarmevent": 0,
                    "motionevent": 0,
                    "recordevent": 0,
                    "setupevent": 0,
                    "smartevent": 0,
                    "systemevent": 0,
                    "vlossevent": 0,
                    "netevent": 0,
                    "ipcamevent": 0,
                    "vaevent": 0,
                    "posevent": 1,
                    "tamperevent": 0,
                    "debugevent": 0,
                    "fromyear": fromTime.localYear(),
                    "frommonth": fromTime.localMonth(),
                    "fromday": fromTime.localDate(),
                    "fromhour": fromTime.localHours(),
                    "fromminute": fromTime.localMinutes(),
                    "fromsecond": fromTime.localSeconds(),
                    "toyear": toTime.localYear(),
                    "tomonth": toTime.localMonth(),
                    "today": toTime.localDate(),
                    "tohour": toTime.localHours(),
                    "tominute": toTime.localMinutes(),
                    "tosecond": toTime.localSeconds(),
                    "dst": infoModule.getDst(),
                    "logsort": 0,
                    "mode": 0,
                    "log_id": 0,
                    "log_id_overflow": 0,
                    "chmask": -1
                  }
                };

                httpModule.put("log/eventlog_search" , set_log)
                  .then(_getPosDataSuccess, _getPosDataError);
              };

            // }
            var _getPosDataSuccess = function(data) {

              // var activex_object = document.getElementById("ActivexPlayerObject");
              // var playback_currenttime = activex_object.GetCurrentPlayTime();
              // var selectedch = activex_object.GetSelectedChannel();

              var _pos_data = data.data.data.event;
              var _pos_cnt = data.data.data.event.log_count;

              // search of posdata and copy to _module.list_of_pos_data
              // if(_module.list_of_pos_data.length == 0) {
                for(var i = 0; i < _pos_cnt; i++) {
                  _module.list_of_pos_data.push( _pos_data["log" + i] );
                }
              // }
              //   else {
              //   for (var i = 0; i < _pos_cnt; i++) {
              //     if(_module.list_of_pos_data[_module.list_of_pos_data.length - 1].log_id < _pos_data["log" + i].log_id) {
              //       _module.list_of_pos_data.push( _pos_data["log" + i]);
              //     }
              //   }
              // }
            }

            var _getPosDataError = function(data) {
              console.log(data);
            }

            _get_pos_log(StartTime);

            if(this.get_decode_time != false){
              clearInterval(this.get_decode_time);
            }
            // if(this.led_on != false) {
            //   clearInterval(this.led_on);
            // }

            this.get_decode_time = setInterval(function() {
              _axControl.currentDecodeTime();
              var activex_object = document.getElementById("ActivexPlayerObject");

              try {

                var playback_currenttime = activex_object.GetCurrentPlayTime();
                var selectedch = activex_object.GetSelectedChannel();
                var lastTimestamp = _module.list_of_pos_data[_module.list_of_pos_data.length - 1].timestamp;
                var firstTimestamp = _module.list_of_pos_data[0].timestamp;

                if(playback_currenttime == 0
                  || playback_currenttime == null) {
                  return;
                }

                // console.log("Get Activex Time : " + playback_currenttime);
                // console.log("POS DATA StartTime : " + _module.list_of_pos_data[0].timestamp);
                // console.log("POS DATA EndTime : " + _module.list_of_pos_data[_module.list_of_pos_data.length - 1].timestamp);

                ///////////////////////////////ch1 Send data to activex and Refresh text data//////////////////////////////////////
                if(activex_object.GetLayout() == 0) {
                  var text_result = "";

                  for(var i = 0 ; i < _module.list_of_pos_data.length; i++) {
                    if( (_module.list_of_pos_data[i].timestamp == playback_currenttime) && (_module.list_of_pos_data[i].channel == (selectedch + 1)) ) {
                      text_result != 0 ? text_result += "\n" : text_result += "";
                      text_result += _module.list_of_pos_data[i].text;
                    }

                    if( _module.list_of_pos_data[i].timestamp > playback_currenttime ) {
                      break;
                    }
                  }

                  // console.log("POS TEXT : " + text_result);
                  if(text_result != 0 && _connection.get_ActivexPosDisplay() == 1 && playback_currenttime != _module.posBeforeTime) {
                    activex_object.PosDataUpdate(playback_currenttime, text_result, selectedch);
                  }

                  _module.posBeforeTime = playback_currenttime;

                  for(var i = _module.list_of_pos_data.length - 1; i >= 0; i--) {
                    if( _module.list_of_pos_data[i].timestamp < playback_currenttime ) {
                      _module.list_of_pos_data.shift();
                    }
                  }
                }

                if(_module.list_of_pos_data.length <= 40
                  || playback_currenttime <= firstTimestamp
                  || playback_currenttime >= lastTimestamp
                  || _module.posBeforeTime == playback_currenttime) {
                    _module.list_of_pos_data.length = 0;
                    _get_pos_log(playback_currenttime+1);
                }

              } catch(e) {
              }
            },900);
            // this.led_on = setInterval(function(){
            //   httpModule.post_old("api=dvr.dvrledon", loginModule.getBase64Token());
            // }, 5000);


            if(ch > -1) {
              activex_object.SetSplitMode(0, parseInt(ch+1));
            }

            if(_axControl.playbackPlayTimeoutManager!=undefined||_axControl.playbackPlayTimeoutManager!=null) {
              clearInterval(_axControl.playbackPlayTimeoutManager);
              _axControl.playbackPlayTimeoutManager=null;
            }
          } catch (No_Activex_Download) {
            //console.log("Activex Download");
            //console.log(No_Activex_Download);
            if(_axControl.playbackPlayTimeoutManager==undefined||_axControl.playbackPlayTimeoutManager==null) {
              _axControl.playbackPlayTimeoutManager=setTimeout(function(){
                _axControl.playback_play(StartTime, EndTime, ch);
              }, 5000);
            }
          }

        },
        playback_forward : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.FPlay();
          } catch( ERROR ) {

          }
        },
        playback_fastforward : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.FFPlay();
          } catch( ERROR ) {

          }
        },
        playback_backward : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.BPlay();
          } catch( ERROR ) {

          }
        },
        playback_fastbackward : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.FBPlay();
          } catch( ERROR ) {

          }
        },
        playback_pause : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.PlayPause();
          } catch( ERROR ) {

          }
        },
        playback_stop : function(ch) {
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            activex_object.SessionClose();
          } catch( ERROR ) {

          }
        },
        playback_exit : function(ch) {
          //console.log(ch);
          try {
            var activex_object = document.getElementById("ActivexPlayerObject");

            // TODO
            // 코드 �리
            if(activex_object.IsConnected() == true){
              activex_object.SessionClose();
            }

            this.play_live(undefined);
          } catch (ERROR) {
              //console.log(ERROR);
          }
        }
      };

      _module.getString = function(string) {
        return languageModule.getString(string);
      };

      _module.isSupportFisheyeChannel = function(param_channel){
        var activex = document.getElementById("ActivexPlayerObject");
        var result = false;
        try {
          result = activex.IsFisheyeCam(param_channel);
        } catch(e){

        }

        return result;
      }

      _module.showPlayer = function(param_setup) {
        var activex_player = document.getElementById("activexplayer");
        if(parseInt(cookieModule.getCookie('player')) != 0 || infoModule.getDevBlock() == true) {
          return;
        }

        if(activex_player && param_setup == 1) {
          if(activex_player.className.indexOf("hide-new-player") >= 0) {
            activex_player.className = activex_player.className.replace("hide-new-player", "setup-new-player");
          } else {
            activex_player.className = "setup-new-player";
          }
        } else if(activex_player && param_setup == 2) {
          if(activex_player.className.indexOf("hide-new-player") >= 0) {
            activex_player.className = activex_player.className.replace("hide-new-player", "new-dmva-player");
          } else {
            activex_player.className = "new-dmva-player";
          }

        } else if(activex_player && param_setup == 3) {
          if(activex_player.className.indexOf("hide-new-player") >= 0) {
            activex_player.className = activex_player.className.replace("hide-new-player", "new-fisheye-player");
          } else {
            activex_player.className = "new-fisheye-player";
          }
        } else if(activex_player) {
          activex_player.className = "new-player";
        }

      };

      _module.hidePlayer = function() {
        if(parseInt(cookieModule.getCookie('player')) != 0) {
          return;
        }

        var activex_player = document.getElementById("activexplayer");
        if(activex_player){
          // setTimeout(function() {
          //   $rootScope.$apply(function() {
              activex_player.className = "hide-new-player";
            // });

          // }, 100);

        }

      };


      _module.get_connectionInfo = function() {
        return _connection;
      };

      _module.getActivexInfo = function() {
        var timestamp = new Date().getTime();
        var activexjson = {};
        var params = "";
        var option = "";
        return $http.get("./activex/AxManifest.json?" + timestamp,params, option);
      };

      _module.isConnected = function(){
        var activex = document.getElementById("ActivexPlayerObject");
        if(activex != null) {
          return activex.isConnected();
        }
      }

      _module.set_model = function() {
        var model = infoModule.activex_model.substr(1,infoModule.activex_model.length);
        //console.log("SetModel : " + model);
        _connection.set_model(model);
      };

      _module.set_port = function() {
        _connection.set_port(infoModule.webport,infoModule.rtspport);
      };

      _module.set_mac = function() {
        _connection.set_macAddr(infoModule.macaddr);
      };

      _module.SelectFolder = function(path) {
        return _axControl.SelectFolder(path);
      };

      // cam->analysis->obejct detector
      _module.show_dlva_3d_calibration_popup = function(){
        try {
          var activex_object = document.getElementById("ActivexPlayerObject");

          activex_object.OpenDLVA3DCalibrationDlg();
        } catch( ERROR ) {

        }
      }

      _module.show_dlva_rule_list_popup = function(){
        try {
          var activex_object = document.getElementById("ActivexPlayerObject");

          activex_object.OpenDLVARuleListDlg();
        } catch( ERROR ) {

        }
      }

      _module.show_dlva_option_popup = function(){
        try {
          var activex_object = document.getElementById("ActivexPlayerObject");

          activex_object.OpenDLVAOptionDlg();
        } catch( ERROR ) {

        }
      }

      _module.show_dlva_live_log_popup = function(){
        try {
          var activex_object = document.getElementById("ActivexPlayerObject");

          activex_object.OpenDLVALiveEventDlg();
        } catch( ERROR ) {

        }
      }

      _module.show_aibox_option_popup = function(){
        try {
          var activex_object = document.getElementById("ActivexPlayerObject");
          activex_object.OpenAIBOXOptionDlg();
        } catch( ERROR ) {

        }
      }


      var playVideo = function(type) {
        if(type == "live"){
          // �채preview
          _module.init_live();
        } else if(type == "preview_live") {
          //0��채널 preview
          _module.init_setup_live(0);
        } else if(type == "preview_openmode") {
          //0��채널 preview
          _module.init_setup_openmode(0);
        } else if(type == "preview_vca_live") {
          //0��채널 preview
          _module.init_vca_setup_live(0);
        } else if(type == "preview_fisheye") {
          _module.init_fisheye(0);
        } else if(type == "search") {
          _module.init_search();
        } else if(type == "preview_search") {
          _module.init_search();
        }
      };

      var get_pass = function() {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var cgi_url = "/cgi-bin/webra.fcgi?get_pass";

        httpModule.get(cgi_url + "?" + timestamp + rand)
          .then(getPassSuccess, getPassFail);
      };

      var getPassSuccess = function(data) {
        //console.log(data);
        var passwd = data.data.data.get_pass.passwd;
        // alert(passwd);
        loginModule.setPass(passwd);
      };

      var getPassFail = function(data) {

      };

      _module.init_connInfo = function(type) {
        // _connection.set_userInfo(loginModule.getID(), loginModule.getPass());
        //
        if(loginModule.getPass() == undefined || loginModule.getPass() == "") {
          get_pass();
          setTimeout(function(){
            _module.init_connInfo(type);
          }, 500);
        } else {
          _connection.set_userInfo(loginModule.getID(), loginModule.getPass());
          // _connection.set_userInfo(loginModule.getSessionToken(), loginModule.getSessionToken());
          //
          _module.set_mac();
          _module.set_port();
          // _connection.set_bufferTime('0');
          _connection.set_protocol('1');

          _module.set_model();
          _connection.set_vendor(infoModule.vendor);


          _connection.set_stream(cookieModule.getCookie("stream"));
          // _connection.set_resolution('0');
          _connection.set_AspectRatio(cookieModule.getCookie("AspectRatio"));
          _connection.set_timeFormat(infoModule.getTimeFormat());
          _connection.set_dateFormat(infoModule.getDateFormat());


          /// �규
          _connection.set_ActivexRender(cookieModule.getCookie("render"));
          _connection.set_ActivexCaptureType(cookieModule.getCookie("file_format"));
          _connection.set_AudioSync(cookieModule.getCookie("audio_sync"));
          _connection.set_AudioChannel(cookieModule.getCookie("audio_channel"));
          _connection.set_StreamIFrame(cookieModule.getCookie("iframe"));
          _connection.set_ActivexDownloadLocationSnapshot(cookieModule.getCookie("snapshotLocation"));
          _connection.set_ActivexDownloadLocationVideo(cookieModule.getCookie("videoLocation"));
          _connection.set_ActivexPosDisplay(cookieModule.getCookie("pos_display"));
          _connection.set_ActivexPosDisplayTime(cookieModule.getCookie("pos_display_time"));
          _connection.set_ActivexPosFontSize(cookieModule.getCookie("pos_font_size"));
          //

          _module.getActivexInfo().success(function(data){
            _connection.set_ActivexInfo = data.data.WebViewer;
            _connection.set_ActivexVersion = data.data.WebViewer.VersionString;
            _connection.set_ActivexClassId = data.data.WebViewer.ClassId;
            _connection.set_TrustSiteInfo = data.data.regtrustsite;
            _connection.set_TrustSiteVersion = data.data.regtrustsite.VersionString;
            _connection.set_TrustSiteClassId = data.data.regtrustsite.ClassId;
          }).error(function(data){
            //console.log("failed get activex info");
          });

          playVideo(type);
          //console.log(_connection);
        }



      };

      var _axControl = new activex();
      _module.activexObject;

      _module.setMultiLangData = null;

      _module.setMultiLang = function() {
        if(_module.setMultiLangData != null){
          return _axControl.SetLanguage(_module.setMultiLangData);
        } else {
          _module.setMultiLangData = languageModule.ori_lang;
          return _axControl.SetLanguage(_module.setMultiLangData);
        }
      };

      //@type: 0=CLASSIC VA/1=AI CAMERA/BOX
      _module.vca_set_license = function(ch, flag, type) {
        return _axControl.SetVaLicense(ch, flag, type);
      };

      _module.vca_set_player = function(ch, xml) {
        return _axControl.VCASetConfig(ch, xml);
      };

      _module.xml_set_player = function(ch, xml_data) {
        return _axControl.xmlSetPlayer(ch, xml_data);
      }

      _module.vca_get_player = function(ch) {
        return _axControl.VCAGetConfig(ch);
      };

      _module.vca_enable = function(ch, flag) {
        return _axControl.EnableVA(ch, flag);
      };

      _module.vca_wizard = function() {
        return _axControl.StartWizard();
      };

      _module.vca_show_submenu = function() {
        return _axControl.SetupSubmenu();
      };

      _module.is_xml_modified = function(param_channel){
        return _axControl.GetDLVAModifyConfig(param_channel);
      };

      _module.set_counter_data = function(param_channel, param_id, param_count) {
        return _axControl.SetCounterData(param_channel, param_id, param_count);
      }

      _module.set_aibox_rule_data = function( param_channel, rules ){
        return _axControl.SetAiBoxRuleData(param_channel, JSON.stringify(rules) );
      }

      _module.get_vca_data = function(ch) {
        if(window.location.hash.indexOf("/login") == -1){
          var params = {
            "getxml" : {
              "ch" : ch
            }
          }

          var option = "";
          var timestamp = new Date().getTime();
          // var url = "mock/device.json" + "?" + timestamp;
          var url = "dmva/get_xml";
          httpModule.put(url, params)
            .then(GetXmlDataSuccess, GetXmlDataError);
        }
      };

      var GetXmlDataSuccess = function(data) {
        var tmp = data.data.data.getxml;

        var ret = _axControl.set_dmva_role(tmp.ch, tmp.xml);
        if(!ret){
          setTimeout(function() {
            GetXmlDataSuccess(data);
          }, 500);
        }
      };
      var GetXmlDataError = function(data) {
        //console.log(data);
      };

      _module.OnBackupNewStatus = function(iStatus, nPercent, currFile, totalFile) {
        //BACKUP_STATUS_FAIL = 0,       /**< 백업�패. */
        //BACKUP_STATUS_SUCCESS,        /**< 백업�공. */
        //BACKUP_STATUS_NO_FOLDER,      /**< �더 �음. */
        //BACKUP_STATUS_NO_FREESPACE,   /**< �용�량�어중단. */
        //BACKUP_STATUS_ERROR,        /**< �상(불명중단. */
        //NETWORK_STATUS_DISCONNECT = 5,    /**< �트�크 �결��. */
        //NETWORK_STATUS_NOPLAYBACK,    /**< �른 �용�에 �해 Playback�음. */
        //NETWORK_STATUS_OVERSESSION,   /**< �용�� 많아�이브� �결�수 �음. */
        //DISPLAY_STATUS_CHANGE,        /**< �블 �릭�로 �면 분할변경될 경우. */
        //ACCOUNT_UNAUTHORIZED,       /**< RSTP�증 �패. */
        //CAPTURE_PRINT = 10,         /**< �면 출력 �료. */
        //CAPTURE_SAVE_JPG,         /**< �면 캡쳐 ��료. */
        //CAPTURE_SAVE_BMP,         /**< �면 캡쳐 ��료. */
        //AVI_SAVE,             /**< Live AVI ��료. */
        //CAPTURE_FAIL,           /**< �면 캡쳐 �패. */
        //WRONG_VENDOR_CODE = 15,       /**< 벤더코드 �류. */
        //WRONG_MODEL_CODE,         /**< 모델코드 �류. */
        //NETWORK_STATUS_TIMEOUT,     /**< �트�크 ��아 */
        //NO_AVAILABLE_WAVE_DEVICE,     /**< PC마이�바�스가 �음(duplex audio. */
        //BACKUP_STATUS_CODEC_MJPEG,      /**< MJPEG모드�때 백업 막음. */
        //STREAM_TYPE_AUTO,         /**< Stream type is decided accoring to NVR or DVR. */
        //STREAM_TYPE_HIGH,         /**< Stream type is first channel. */
        //STREAM_TYPE_LOW,          /**< Stream type is second channel. */
        //BACKUP_STATUS_CANCLE,   /**< Cancel by user */
        //BACKUP_STATUS_PROGRESS,   /**< To display progress bar with percent unit(1 ~ 100) */

        switch(parseInt(iStatus)) {
          case 0 :
            $rootScope.$broadcast('player:status:newBackup', 'BACKUP_STATUS_FAIL', iStatus, nPercent, currFile, totalFile);
            break;
          case 1 :
            $rootScope.$broadcast('player:status:newBackup', 'BACKUP_STATUS_SUCCESS', iStatus, nPercent, currFile, totalFile);
            break;
          case 2 :
            $rootScope.$broadcast('player:status:newBackup', 'BACKUP_STATUS_NO_FOLDER', iStatus, nPercent, currFile, totalFile);
            break;
          case 3 :
            $rootScope.$broadcast('player:status:newBackup', 'BACKUP_STATUS_NO_FREESPACE', iStatus, nPercent, currFile, totalFile);
            break;
          case 4 :
            $rootScope.$broadcast('player:status:newBackup', 'BACKUP_STATUS_ERROR', iStatus, nPercent, currFile, totalFile);
            break;
          case 5 :
            $rootScope.$broadcast('player:status:newBackup', 'NETWORK_STATUS_DISCONNECT', iStatus, nPercent, currFile, totalFile);
            break;
          case 6 :
            $rootScope.$broadcast('player:status:newBackup', 'NETWORK_STATUS_NOPLAYBACK', iStatus, nPercent, currFile, totalFile);
            break;
          case 7 :
            $rootScope.$broadcast('player:status:newBackup', 'NETWORK_STATUS_OVERSESSION', iStatus, nPercent, currFile, totalFile);
            break;
          case 8 :
            $rootScope.$broadcast('player:status:newBackup', 'DISPLAY_STATUS_CHANGE', iStatus, nPercent, currFile, totalFile);
            break;
          case 9 :
            $rootScope.$broadcast('player:status:newBackup', 'ACCOUNT_UNAUTHORIZED', iStatus, nPercent, currFile, totalFile);
            break;
          case 10 :
            $rootScope.$broadcast('player:status:newBackup', 'CAPTURE_PRINT', iStatus, nPercent, currFile, totalFile);
            break;
          case 11 :
            $rootScope.$broadcast('player:status:newBackup', 'CAPTURE_SAVE_JPG', iStatus, nPercent, currFile, totalFile);
            break;
          case 12 :
            $rootScope.$broadcast('player:status:newBackup', 'CAPTURE_SAVE_BMP', iStatus, nPercent, currFile, totalFile);
            break;
          case 13 :
            $rootScope.$broadcast('player:status:newBackup', 'AVI_SAVE', iStatus, nPercent, currFile, totalFile);
            break;
          case 14 :
            $rootScope.$broadcast('player:status:newBackup', 'CAPTURE_FAIL', iStatus, nPercent, currFile, totalFile);
            break;
          case 15 :
            $rootScope.$broadcast('player:status:newBackup', 'WRONG_VENDOR_CODE', iStatus, nPercent, currFile, totalFile);
            break;
          case 16 :
            $rootScope.$broadcast('player:status:newBackup', 'WRONG_MODEL_CODE', iStatus, nPercent, currFile, totalFile);
            break;
          case 17 :
            $rootScope.$broadcast('player:status:newBackup', 'NETWORK_STATUS_TIMEOUT', iStatus, nPercent, currFile, totalFile);
            break;
          case 18 :
            $rootScope.$broadcast('player:status:newBackup', 'NO_AVAILABLE_WAVE_DEVICE', iStatus, nPercent, currFile, totalFile);
            break;
          case 19 :
            $rootScope.$broadcast('player:status:newBackup', 'BACKUP_STATUS_CODEC_MJPEG', iStatus, nPercent, currFile, totalFile);
            break;
          case 20 :
            $rootScope.$broadcast('player:status:newBackup', 'STREAM_TYPE_AUTO', iStatus, nPercent, currFile, totalFile);
            break;
          case 21 :
            $rootScope.$broadcast('player:status:newBackup', 'STREAM_TYPE_HIGH', iStatus, nPercent, currFile, totalFile);
            break;
          case 22 :
            $rootScope.$broadcast('player:status:newBackup', 'STREAM_TYPE_LOW', iStatus, nPercent, currFile, totalFile);
            break;
          case 23 :
            $rootScope.$broadcast('player:status:newBackup', 'BACKUP_STATUS_CANCLE', iStatus, nPercent, currFile, totalFile);
            break;
          case 24 :
            $rootScope.$broadcast('player:status:newBackup', 'BACKUP_STATUS_PROGRESS', iStatus, nPercent, currFile, totalFile);
            break;
          default :
            break;
        }
      };
      _module.OnBackupStatus = function(type) {
        //BACKUP_STATUS_FAIL = 0,       /**< 백업�패. */
        //BACKUP_STATUS_SUCCESS,        /**< 백업�공. */
        //BACKUP_STATUS_NO_FOLDER,      /**< �더 �음. */
        //BACKUP_STATUS_NO_FREESPACE,   /**< �용�량�어중단. */
        //BACKUP_STATUS_ERROR,        /**< �상(불명중단. */
        //NETWORK_STATUS_DISCONNECT = 5,    /**< �트�크 �결��. */
        //NETWORK_STATUS_NOPLAYBACK,    /**< �른 �용�에 �해 Playback�음. */
        //NETWORK_STATUS_OVERSESSION,   /**< �용�� 많아�이브� �결�수 �음. */
        //DISPLAY_STATUS_CHANGE,        /**< �블 �릭�로 �면 분할변경될 경우. */
        //ACCOUNT_UNAUTHORIZED,       /**< RSTP�증 �패. */
        //CAPTURE_PRINT = 10,         /**< �면 출력 �료. */
        //CAPTURE_SAVE_JPG,         /**< �면 캡쳐 ��료. */
        //CAPTURE_SAVE_BMP,         /**< �면 캡쳐 ��료. */
        //AVI_SAVE,             /**< Live AVI ��료. */
        //CAPTURE_FAIL,           /**< �면 캡쳐 �패. */
        //WRONG_VENDOR_CODE = 15,       /**< 벤더코드 �류. */
        //WRONG_MODEL_CODE,         /**< 모델코드 �류. */
        //NETWORK_STATUS_TIMEOUT,     /**< �트�크 ��아 */
        //NO_AVAILABLE_WAVE_DEVICE,     /**< PC마이�바�스가 �음(duplex audio. */
        //BACKUP_STATUS_CODEC_MJPEG,      /**< MJPEG모드�때 백업 막음. */
        //STREAM_TYPE_AUTO,         /**< Stream type is decided accoring to NVR or DVR. */
        //STREAM_TYPE_HIGH,         /**< Stream type is first channel. */
        //STREAM_TYPE_LOW,          /**< Stream type is second channel. */
        //BACKUP_STATUS_CANCLE,   /**< Cancel by user */
        //BACKUP_STATUS_PROGRESS,   /**< To display progress bar with percent unit(1 ~ 100) */

        var PLAYER_LOGGING = false;
        
        switch(parseInt(type)) {
          case 0 :
            $rootScope.$broadcast('player:status:BACKUP_STATUS_FAIL');
            if( PLAYER_LOGGING ) console.log('player:status:BACKUP_STATUS_FAIL');
            break;
          case 1 :
            $rootScope.$broadcast('player:status:BACKUP_STATUS_SUCCESS');
            if( PLAYER_LOGGING ) console.log('player:status:BACKUP_STATUS_SUCCESS');
            break;
          case 2 :
            $rootScope.$broadcast('player:status:BACKUP_STATUS_NO_FOLDER');
            if( PLAYER_LOGGING ) console.log('player:status:BACKUP_STATUS_NO_FOLDER');
            break;
          case 3 :
            $rootScope.$broadcast('player:status:BACKUP_STATUS_NO_FREESPACE');
            if( PLAYER_LOGGING ) console.log('player:status:BACKUP_STATUS_NO_FREESPACE');
            break;
          case 4 :
            $rootScope.$broadcast('player:status:BACKUP_STATUS_ERROR');
            if( PLAYER_LOGGING ) console.log('player:status:BACKUP_STATUS_ERROR');
            break;
          case 5 :
            $rootScope.$broadcast('player:status:NETWORK_STATUS_DISCONNECT');
            if( PLAYER_LOGGING ) console.log('player:status:NETWORK_STATUS_DISCONNECT');
            break;
          case 6 :
            $rootScope.$broadcast('player:status:NETWORK_STATUS_NOPLAYBACK');
            if( PLAYER_LOGGING ) console.log('player:status:NETWORK_STATUS_NOPLAYBACK');
            break;
          case 7 :
            $rootScope.$broadcast('player:status:NETWORK_STATUS_OVERSESSION');
            if( PLAYER_LOGGING ) console.log('player:status:NETWORK_STATUS_OVERSESSION');
            break;
          case 8 :
            $rootScope.$broadcast('player:status:DISPLAY_STATUS_CHANGE');
            if( PLAYER_LOGGING ) console.log('player:status:DISPLAY_STATUS_CHANGE');
            break;
          case 9 :
            $rootScope.$broadcast('player:status:ACCOUNT_UNAUTHORIZED');
            if( PLAYER_LOGGING ) console.log('player:status:ACCOUNT_UNAUTHORIZED');
            break;
          case 10 :
            $rootScope.$broadcast('player:status:CAPTURE_PRINT');
            if( PLAYER_LOGGING ) console.log('player:status:CAPTURE_PRINT');
            break;
          case 11 :
            $rootScope.$broadcast('player:status:CAPTURE_SAVE_JPG');
            if( PLAYER_LOGGING ) console.log('player:status:CAPTURE_SAVE_JPG');
            break;
          case 12 :
            $rootScope.$broadcast('player:status:CAPTURE_SAVE_BMP');
            if( PLAYER_LOGGING ) console.log('player:status:CAPTURE_SAVE_BMP');
            break;
          case 13 :
            $rootScope.$broadcast('player:status:AVI_SAVE');
            if( PLAYER_LOGGING ) console.log('player:status:AVI_SAVE');
            break;
          case 14 :
            $rootScope.$broadcast('player:status:CAPTURE_FAIL');
            if( PLAYER_LOGGING ) console.log('player:status:CAPTURE_FAIL');
            break;
          case 15 :
            $rootScope.$broadcast('player:status:WRONG_VENDOR_CODE');
            if( PLAYER_LOGGING ) console.log('player:status:WRONG_VENDOR_CODE');
            break;
          case 16 :
            $rootScope.$broadcast('player:status:WRONG_MODEL_CODE');
            if( PLAYER_LOGGING ) console.log('player:status:WRONG_MODEL_CODE');
            break;
          case 17 :
            $rootScope.$broadcast('player:status:NETWORK_STATUS_TIMEOUT');
            if( PLAYER_LOGGING ) console.log('player:status:NETWORK_STATUS_TIMEOUT');
            break;
          case 18 :
            $rootScope.$broadcast('player:status:NO_AVAILABLE_WAVE_DEVICE');
            if( PLAYER_LOGGING ) console.log('player:status:NO_AVAILABLE_WAVE_DEVICE');
            break;
          case 19 :
            $rootScope.$broadcast('player:status:BACKUP_STATUS_CODEC_MJPEG');
            if( PLAYER_LOGGING ) console.log('player:status:BACKUP_STATUS_CODEC_MJPEG');
            break;
          case 20 :
            $rootScope.$broadcast('player:status:STREAM_TYPE_AUTO');
            if( PLAYER_LOGGING ) console.log('player:status:STREAM_TYPE_AUTO');
            break;
          case 21 :
            $rootScope.$broadcast('player:status:STREAM_TYPE_HIGH');
            if( PLAYER_LOGGING ) console.log('player:status:STREAM_TYPE_HIGH');
            break;
          case 22 :
            $rootScope.$broadcast('player:status:STREAM_TYPE_LOW');
            if( PLAYER_LOGGING ) console.log('player:status:STREAM_TYPE_LOW');
            break;
          case 23 :
            $rootScope.$broadcast('player:status:BACKUP_STATUS_CANCLE');
            if( PLAYER_LOGGING ) console.log('player:status:BACKUP_STATUS_CANCLE');
            break;
          case 24 :
            $rootScope.$broadcast('player:status:BACKUP_STATUS_PROGRESS');
            if( PLAYER_LOGGING ) console.log('player:status:BACKUP_STATUS_PROGRESS');
            break;
          default :
            break;
        }
      };
      _module.OnChannelChange = function(sCh){
        var activex = document.getElementById("ActivexPlayerObject");
        var channel;
        try {
          var layout = activex.GetLayout();

          if(layout){
            $rootScope.watcherchannel = activex.GetSelectedChannel();
            //$rootScope.isFisheyeCam=activex.IsFisheyeCam($rootScope.watcherchannel);

          } else {
            $rootScope.watcherchannel = activex.GetSelectedChannel();
            //$rootScope.isFisheyeCam=activex.IsFisheyeCam($rootScope.watcherchannel);
          }
        } catch (e) {

        }
      }

      _module.OnSelectedChannel = function(sCh){
        var activex = document.getElementById("ActivexPlayerObject");
        var channel;
        try {
          var layout = activex.GetLayout();

          if(layout){
            $rootScope.watcherchannel = activex.GetSelectedChannel();
          } else {
            $rootScope.watcherchannel = activex.GetSelectedChannel();;
          }
        } catch (e) {

        }
      }

      _module.OnDataInitial = function(){
        var info_title_count = 0;
        var is_title_on = _CamInfo.get_title_on();
        for(var i in infoModule.getCameraTitle()){
          info_title_count++;
        }

        if(info_title_count === 0 || infoModule.getCameraTitleStatus() < 0 || infoModule.getVlossStatus() < 0) {
          //in case of camera title is not initializied
          setTimeout(function(){_module.OnDataInitial()}, 1000);
        } else {
          _CamInfo.set_title_on(infoModule.getCameraTitleStatus());
          _axControl.set_vloss(infoModule.getVlossStatus());
          _axControl.set_title(infoModule.getCameraTitle());
          _axControl.set_event_osd_option(infoModule.getEventOSD());
        }

        _axControl.init_osd_string();
      }

      _module.init_live = function(ch) {
        if($routeParams.playback){
          _module.init_search();

          _module._location = "search";
          _module.starttime = parseInt($routeParams.playback);
          _module.endtime = 0;
          _module.channel = -1;

          if(_module.channel == undefined){
            _module.channel = -1;
          }

          _axControl.playback_play(_module.starttime, _module.endtime, _module.channel);


          // $rootScope.$broadcast('player:playback:play', $scope.playtime, 0);
        } else {
          _module._location = "live";

          _CamInfo.osd_title = infoModule.getOSDTitle();
          _CamInfo.osd_record = 1;
          _CamInfo.osd_timestamp = 1;
          _CamInfo.osd_resolution = 1;


          if(browserModule.isIE() == false){
            //console.log("not sopport browser.");
            return false;
          }
          var ax = document.getElementById("ActivexPlayerObject");
          _axControl.video_stop();
          //console.log("init_live");

          _axControl.play_live(ch);
        }

        _module.setMultiLang();
      };

      _module.init_setup_live = function(ch) {
        _module._location = "live";

        _CamInfo.osd_title = infoModule.getOSDTitle();;
        _CamInfo.osd_record = 1;
        _CamInfo.osd_timestamp = 0;
        _CamInfo.osd_resolution = 1;


        if(browserModule.isIE() == false){
          //console.log("not sopport browser.");
          return false;
        }
        var ax = document.getElementById("ActivexPlayerObject");
        _axControl.video_stop();
        //console.log("init_live");

        _axControl.play_setup_live(ch);

        _module.setMultiLang();
      };

      _module.init_setup_openmode = function(ch) {
        _module._location = "live";

        _CamInfo.osd_title = 0;
        _CamInfo.osd_record = 0;
        _CamInfo.osd_timestamp = 0;
        _CamInfo.osd_resolution = 0;

        if(browserModule.isIE() == false){
          //console.log("not sopport browser.");
          return false;
        }
        var ax = document.getElementById("ActivexPlayerObject");
        _axControl.video_stop();
        //console.log("init_live");

        _axControl.play_setup_openmode(ch);

        _module.setMultiLang();
      };

      _module.init_vca_setup_live = function(ch) {
        _module._location = "live";

        _CamInfo.osd_title = infoModule.getOSDTitle();
        _CamInfo.osd_record = 1;
        _CamInfo.osd_timestamp = 0;
        _CamInfo.osd_resolution = 1;

        if(browserModule.isIE() == false){
          //console.log("not sopport browser.");
          return false;
        }
        var ax = document.getElementById("ActivexPlayerObject");
        _axControl.video_stop();
        //console.log("init_live");

        _axControl.play_vca_setup_live(ch);

        // Adjust the aspect ratio to window size
        ax.KeepAspectRatio(false);

        _module.setMultiLang();
      };

      _module.init_search = function() {
        _module._location = "search";
        if(browserModule.isIE() == false){
          //console.log("not sopport browser.");
          return false;
        }
        _axControl.video_stop();
        var ax = document.getElementById("ActivexPlayerObject");

        _CamInfo.osd_title = infoModule.getOSDTitle();;
        _CamInfo.osd_record = 1;
        if($routeParams.playback){
          _CamInfo.osd_timestamp = 1;
        } else {
          _CamInfo.osd_timestamp = 0;
        }
        _CamInfo.osd_resolution = 1;

        try {
          ax.SetEnableOSD(_CamInfo.osd_title,_CamInfo.osd_record,_CamInfo.osd_timestamp,_CamInfo.osd_resolution);
        } catch(ERROR) {

        }

        //console.log("init_eventlog");

        // _axControl.play_live();
        _module.setMultiLang();
      };

      _module.init_fisheye = function(ch) {
        _module._location = "live";

        _CamInfo.osd_title = infoModule.getOSDTitle();
        _CamInfo.osd_record = 1;
        _CamInfo.osd_timestamp = 0;
        _CamInfo.osd_resolution = 1;


        if(browserModule.isIE() == false){
          //console.log("not sopport browser.");
          return false;
        }
        var ax = document.getElementById("ActivexPlayerObject");
        _axControl.video_stop();
        //console.log("init_live");

        _axControl.play_fisheye_setup_live(ch);

        _module.setMultiLang();
      };

      // broadcast
      _module.listenerDeviceInfoPort=$rootScope.$on('device:info:port', function(event, web,rtsp) {
        //console.log(web);
        //console.log(rtsp);
        _module.set_port(web,rtsp);
      });

      _module.listenerDeviceInfoAxModel=$rootScope.$on('device:info:ax_model', function(event, data) {
        _module.set_model();
      });

      _module.listenerDeviceInfoMacAddr=$rootScope.$on('device:info:macaddr', function(event, data) {
        _module.set_mac();
      });
      _module.listenerDeviceOsdTitle=$rootScope.$on('device:OSD:title', function(event, data) {
        _axControl.set_osd_title_option(data);
      });

      _module.listenerDeviceCameraStatus=$rootScope.$on('device:camera:status', function(event, data) {
        _axControl.SetOSDString(data);
      });

      _module.listenerDeviceDLVACounter=$rootScope.$on('device:dlva:counter', function(event, data, beforedata) {
        if(_module._location == "live") _axControl.SetDLVACounter(data, beforedata);
      });

      _module.listenerDevicePlayerBorderColor=$rootScope.$on('device:player:border_color', function(event, data) {
        _axControl.set_border(data);
      });

      _module.listenerDeviceCameraTitle=$rootScope.$on('device:camera:title', function(event, data) {
        _axControl.set_title(data);
      });

      _module.listenerDeviceCameraCovert=$rootScope.$on('device:camera:covert', function(event, data) {
        _CamInfo.set_covert(data);
        _axControl.set_covert(data);

      });

      _module.listenerDeviceInfoMaxChannel=$rootScope.$on('device:info:maxchannel', function(event, data) {

        _connection.set_maxchannel(data);
      });

      _module.listenerDeviceCameraTitleOn=$rootScope.$on('device:camera:title_on', function(event, data) {
        _CamInfo.set_title_on(data);
      });

      _module.listenerDeviceInfoModel=$rootScope.$on('device:info:model', function(event, data) {
        var tmp = data.split("_");

        if(tmp[2].indexOf("P") != -1) {
          var ch_fps = tmp[2].split("P");
          tmp[2] = ch_fps[0];
        }
        var model =  tmp[1] + "_" + tmp[2];
        _connection.set_model(model);
      });

      _module.listenerDeviceCameraVloss=$rootScope.$on('device:camera:vloss', function(event, data) {
        _axControl.set_vloss(data);
      });

      _module.listenerDeviceCameraEventOSD=$rootScope.$on('device:camera:event_osd', function(event, data) {
        _axControl.set_event_osd_option(data);
      });

      _module.listenerDevicePlayerStream=$rootScope.$on('player:stream', function(event, data) {
        _axControl.set_stream_option(data);
      });

      _module.listenerPlayerSnapshot=$rootScope.$on('player:snapshot', function(event, data) {
        _axControl.run_snapshot(data);
      });

      _module.listenerPlayerPrint=$rootScope.$on('player:print', function(event, data) {
        _axControl.run_print(data);
      });

      _module.listenerPlayerSaveAVI=$rootScope.$on('player:save_avi', function(event, data) {
        _axControl.run_save_avi(data);
      });

      _module.listenerPlayerPanic=$rootScope.$on('player:panic', function(event, data) {
        _axControl.run_panic(data);
      });

      _module.listenerPlayerAudio=$rootScope.$on('player:audio', function(event, data) {
        _axControl.run_audio(data);
      });

      _module.listenerPlayerMic=$rootScope.$on('player:mic', function(event, data) {
        _axControl.run_mic(data);
      });

      _module.listenerPlayerZoom=$rootScope.$on('player:zoom', function(event, data) {
        _axControl.run_zoom(data);
      });

      _module.listenerPlayerOSD=$rootScope.$on('player:osd', function(event, data) {
        _axControl.set_osd_option(data);
      });

      _module.listenerPlayerFreeze=$rootScope.$on('player:freeze', function(event, data) {
        _axControl.run_freeze(data);
      });

      _module.listenerPlayerFullscreen=$rootScope.$on('player:fullscreen', function(event, data) {
        _axControl.run_fullscreen(data);
      });

      _module.listenerPlayerSequence=$rootScope.$on('player:sequence', function(event, data) {
        _axControl.run_sequence(data);
      });

      _module.listenerPlayerShift=$rootScope.$on('player:shift', function(event, data) {
        _axControl.run_shift(data);
      });
      _module.listenerPlayerChangeViewEvent1ch=$rootScope.$on('player:change_view_event_1ch', function(event, data) {
        _axControl.set_view_mode(1, data);
      });

      _module.listenerPlayerChangeViewEvent4ch=$rootScope.$on('player:change_view_event_4ch', function(event, data) {
        _axControl.set_view_mode(4, data);
      });

      _module.listenerPlayerChangeViewEvent8ch=$rootScope.$on('player:change_view_event_8ch', function(event, data) {
        _axControl.set_view_mode(8, data);
      });

      _module.listenerPlayerChangeViewEvent9ch=$rootScope.$on('player:change_view_event_9ch', function(event, data) {
        _axControl.set_view_mode(9, data);
      });

      _module.listenerPlayerChangeViewEvent16ch=$rootScope.$on('player:change_view_event_16ch', function(event, data) {
        _axControl.set_view_mode(16, data);
      });

      _module.listenerChangeChannel=$rootScope.$on('player:changeChannel', function(event, data) {
        var ch = 0;
        
        if( typeof(data) == "number" ){
          ch = data;
        }else{
          ch = data.ch;
        }
        
        (ch<0) ? _axControl.set_view_mode(infoModule.getMaxChannel(), ch) //change layout to max layout.
        : _axControl.set_channel(ch); //original logic - change channel to data.

        if( angular.isFunction( data.after ) ){
          data.after();
        }

      });

      _module.listenerLayoutChangeChannel=$rootScope.$on('player:layout:changeChannel', function(event, data) {
        // var capability = infoModule.getDeviceCapability();

        // if(capability.support_dmva){
        //   _module.get_vca_data(data);
        // }
      });

      _module.listenerPlayerPlaybackPlay=$rootScope.$on('player:playback:play', function(event, StartTime, EndTime, Ch) {
        _module._location = "search";
        _module.starttime = StartTime;
        _module.endtime = EndTime;
        _module.channel = Ch;



        if(Ch == undefined){
          Ch = -1;
        }
        _axControl.playback_play(StartTime, EndTime, Ch);
      });

      _module.listenerPlayerPlaybackForward=$rootScope.$on('player:playback:forward', function(event, data) {
        _module._location = "search";
        _axControl.playback_forward(data);
      });

      _module.listenerPlayerPlaybackFastforward=$rootScope.$on('player:playback:fastforward', function(event, data) {
        _module._location = "search";
        _axControl.playback_fastforward(data);
      });

      _module.listenerPlayerPlaybackBackward=$rootScope.$on('player:playback:backward', function(event, data) {
        _module._location = "search";
        _axControl.playback_backward(data);
      });

      _module.listenerPlayerPlaybackFastbackward=$rootScope.$on('player:playback:fastbackward', function(event, data) {
        _module._location = "search";
        _axControl.playback_fastbackward(data);
      });

      _module.listenerPlayerPlaybackPause=$rootScope.$on('player:playback:pause', function(event, data) {
        _module._location = "search";
        _axControl.playback_pause(data);
      });

      _module.listenerPlayerPlaybackStop=$rootScope.$on('player:playback:stop', function(event, data) {
        _module._location = "search";
        _axControl.playback_stop(data);
      });

      _module.listenerPlayerPlaybackExit=$rootScope.$on('player:playback:exit', function(event, data) {
        _module._location = "live";
        _axControl.playback_exit(data);
      });

      _module.listenerPlayerShow=$rootScope.$on('player:show', function(event, data) {
        _module.showPlayer(data);
      });

      _module.listenerPlayerHide=$rootScope.$on('player:hide', function(event, data) {
        _module.hidePlayer();
      });

      _module.listenerPlayerBackupStart=$rootScope.$on('player:backup:start', function(event, filename, starttime, endtime, chmask, videotype, tagname, memo) {
        _axControl.BackupWebRa2(filename, starttime, endtime, chmask, videotype, tagname, memo);
      });
      _module.listenerPlayerBackupCancel=$rootScope.$on('player:backup:cancel', function(event) {
        _axControl.BackupCancel();
      });
      _module.listenerPlayerBackupStartOld=$rootScope.$on('player:backup:start_old', function(event, filename, starttime, endtime) {
        _axControl.BackupEx(filename, starttime, endtime);
      });

      return _module;
    }
  ]);

var player_activex = angular.module('webra.widget.player.activex.directive', []);

player_activex.controller('ActiveXPlayerController', [
  '$rootScope',
  '$scope',
  '$window',
  'activexWidget',
  'timeModule1',
  function($rootScope, $scope, $window, activexWidget, timeModule1, loginModule) {
    var listenerPlayerCurrentTime;
    listenerPlayerCurrentTime = $scope.$on('player:current:time', function(event, time) {
      $scope.current_time = time.time;
      // var datetime = new timeModule1(time.time);
      // $scope.current_time = datetime.toString();
    });

  }]);



player_activex.directive('activexPlayer',
  function($compile, activexWidget, cookieModule) {
    return {
      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      controller: 'ActiveXPlayerController',
      transclude: true,
      link: function($scope, iElm, iAttrs, controller) {

        var info = activexWidget.get_connectionInfo();

        var RenderHtml = function(info, iAttrs) {
          var Player = cookieModule.getCookie('player');
          if(Player == 0) {
            if(info.get_ActivexVersion() == undefined){
              activexWidget.getActivexInfo().success(function(data) {
                var ActivexInfo = data.data.WebViewer;
                var template = ActivexTemplate(ActivexInfo, iAttrs.page, iAttrs.hide);

                iElm.html(template);
                $compile(iElm.contents())($scope);
                activexWidget.init_connInfo(iAttrs.page);
                // playVideo(iAttrs.page);
                var urlhost = location.hostname;

              }).error(function() {
              });
            } else {
              iElm.html(ActivexTemplate(info, iAttrs.page, iAttrs.hide));
              $compile(iElm.contents())($scope);
              activexWidget.init_connInfo(iAttrs.page);
              // playVideo(iAttrs.page);
            }
          } else {
            setTimeout(function() {
              RenderHtml(info, iAttrs);
            },1000);
          }

        };

        var ActivexTemplate = function(info, type, hide) {
          var tmp = "";

          if(type == "archive") {
            tmp += "<div style='width : 0.1%; height : 0.1%;' class='hide-new-player'>";
            tmp += '  <object' + ' classid="CLSID:' + info.ClassId + '"' + ' id="ActivexPlayerObject"' + ' codebase="./activex/WebViewer.exe#version=' + info.VersionString + '"' + ' width="0.1%" height="0.1%"' + ' hspace="0"' + ' vspace="0">'
            + "<div style='height:40px; line-height:40px;text-align: center;'><a href='/activex/WebViewer.exe'>"
            + activexWidget.getString("If the player does not automatically download, please click here to download and manually install the player.");
            + "</a></div>"
            + '</object>';
            tmp += "</div>";

            return tmp;
          }

          if(!parseInt(hide) || hide === undefined ){
            tmp += "<div style='width : 100%; height : 100%;' >";
            tmp += '  <object' + ' classid="CLSID:' + info.ClassId + '"' + ' id="ActivexPlayerObject"' + ' codebase="./activex/WebViewer.exe#version=' + info.VersionString + '"' + ' width="100%" height="99.98%"' + ' hspace="0"' + ' vspace="0" class="class_activex_object">'
            + "<div style='height:40px; line-height:40px;text-align: center;'><a href='/activex/WebViewer.exe'>"
            + activexWidget.getString("If the player does not automatically download, please click here to download and manually install the player.");
            + "</a></div>"
            + '</object>';
            tmp += "</div>";

            if(type == "preview_search") {
              tmp += "<div style='width : 100%; height : 100%; text-align: center;' >";
              tmp += "{{ current_time | webratime }}"
              tmp += "</div>";
            }


            if(type == "preview_fisheye") {
              tmp += "<div style='width : 100%; height : 100%; text-align: center;' >";
              tmp += "</div>";
            }
          }

          return tmp;
        };


        RenderHtml(info, iAttrs);

        $scope.$on('$destroy', function() {
          var activex = document.getElementById("ActivexPlayerObject");
          if (activex)
          {
            try {
              // activex.SessionClose();
              activex.parentNode.removeChild(activex);
              angular.element(activex).empty();
              // delete activex.prototype;
              activex.length = 0;
              activex.prototype = null;
              activex = null;
            }
            catch (e)
            {

            }
          }
        });

        $scope.$on('ax_destroy', function() {
          var activex = document.getElementById('ActivexPlayerObject');
          var class_activex = document.getElementsByClassName("class_activex_object");

          if (activex)
          {
            try {
              // activex.SessionClose();
              activex.parentNode.removeChild(activex);
              angular.element(activex).empty();
              // delete activex.prototype;
              activex.length = 0;
              activex.prototype = null;
              activex = null;
            }
            catch (e)
            {

            }
          }
        });

        // $scope.$on('$locationChangeStart', function() {
          // var activex = document.getElementById('ActivexPlayerObject');
        //   if(activex) {
        //     try {
        //       activex.SessionClose();
        //       activex.parentNode.removeChild(activex);
        //       angular.element(activex).empty();
        //       delete activex.prototype;
        //     }
        //     catch (e)
        //     {

        //     }
        //   }
        // });
      }
    };
  });

angular.module('webra.widget.player.activex', [
    'webra.widget.player.activex.service',
    'webra.widget.player.activex.directive'
  ])
  .run(function(activexWidget) {

    window.OnBackupStatus = function(type) {
      activexWidget.OnBackupStatus(type);
    };
    window.OnBackupNewStatus = function(iStatus, nPercent, currFile, totalFile) {
      activexWidget.OnBackupNewStatus(iStatus, nPercent, currFile, totalFile);
    };
    window.OnSelectedChannel = function(sCh) {
      activexWidget.OnSelectedChannel(sCh);
    };
    window.OnChannelChange = function(sCh) {
      activexWidget.OnChannelChange(sCh);
    };
    window.OnDataInitial = function(){
      activexWidget.OnDataInitial();
    };

  });
