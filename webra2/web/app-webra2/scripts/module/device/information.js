/**************************************************************************

**************************************************************************/
'use strict';

angular.module('webra.module.info',[
    'webra.module.http'
  ])
  .factory('infoModule',
   function ($http, $rootScope, httpModule, $window, browserModule) {
    var module = {};

    // ENUM_STATUS
    // 0: init
    // 1: live
    // 2: zoom
    // 3: playback, 4: run_playback, 5: archive, 6: run_archive
    // 7: setup
    // 8: shutdown
    // 9: live_run_archive, 10: auto_sync, 11: live_fwupgrade
    //12: ptz
    module.STATUS_INIT = 0;
    module.STATUS_LIVE = 1;
    module.STATUS_PLAYBACK = 3;
    module.STATUS_RUN_PLAYBACK = 4;
    module.STATUS_ARCHIVE = 5;
    module.STATUS_RUN_ARCHIVE = 6;

    module.max_channel = 0;
    module.model = "";
    module.vendor = "";
    module.status = 0;
    module.raid_status = null;
    module.boot_event_status = -1;
    module.webport = 0;
    module.rtspport = 0;
    module.macaddr = "";
    module.activex_model = "";
    module.board_type = "A";
    module.ALARM_DVR = 0;
    module.device_capability = {};
    module.device_capability.support_dmva = false;
    module.device_capability.openmode = {};
    module.device_capability.openmode.WEBRA_FEATURE_ALWAYS_OPENMODE = false;
    module.device_capability.openmode.WEBRA_FEATURE_OPENMODE = false;
    module.videotype = "";
    // ALARM 정보 담기
    module.sensor = {};

    module.auto_logout = false;
    module.auto_logout_min = 0;
    module.enhanced_pw = false;
    module.enhanced_pw = false;
    module.question_pw_reset = false;

    module.enhanced_id = false;
    module.id_input_mode = 0;
    module.double_login = false;
    module.login_search_arch = false;

    module.renew_passwd = false;
    //module.firstUserPwdFlag = false;
    module.system_language = '';
    module.data = null;
    module.date_format = -1;
    module.time_format = -1;
    module.osd_title = -1;
    module.event_osd = false;

    module.support_audio = false;
    module.support_snapshot = false;

    module.timezone_index = 0;
    module.dst_on = 0;

    module.cameraTitle = {};
    module.camera_status = {};
    module.dlva_counter = {};
    module.camera_title_status = -1;
    module.camera_support_ptz_bits = 0;
    module.vloss_status = -1;
    module.aibox_trouble = "";

    module.fixed_poe_power_limit = -1;
    module.not_support_poecheck = -1;
    module.not_support_poe_hub_limit = -1;
    module.not_support_poe_hub = -1;

    module.enable_sequrinet = 0;
    module.timezone_info = "";

    module.not_support_ptz = -1;
    module.analysis_type = [];
    module.nvr_rule_activation = [];

    module.ai_ruledata_changed = 0;

    module.mnt_info = null;

    module.agr_policy = false;
    module.dev_block = false;
    module.is_default_pw = false;
    module.completed_factroy_default = false;
    
    module.aibox_trouble_status = {
      NF_AIBOX_CONFIG_OFF : 0,
      NF_AIBOX_CONFIG_ON : 1,
      NF_AIBOX_CONNECTING : 2,
      NF_AIBOX_CONN_SUCCESS: 3,
      NF_AIBOX_CONN_FAILED : 4,
      NF_AIBOX_STREAM_CONN_FAILED : 5
    };


    // setInterval(function() {
    //   },1000);
    ////////////////////////////////////////
    ///
    // module.httpService = function(method, url, params, option, callback) {

    // };
    module.getInformationData = function() {
      return module.data;
    };

    $rootScope.$on('webra:time:timezoneIndex', function(event,data) {
      var params = "";
      var option = "";
      var url = "/cgi-bin/webra.fcgi?system/time/timezone/ax_info";

      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      url = url + "?" + timestamp + rand;

      httpModule.get(url, params)
        .then(module.setAxTimezoneInfo, CallbackDeviceInformationError);
    });

    module.get_device_info = function() {
      var params = "";
      var option = "";
      var url = "/cgi-bin/webra.fcgi?device";

      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      url = url + "?" + timestamp + rand;

      httpModule.get(url, params)
        .then(CallbackDeviceInformation, CallbackDeviceInformationError);
      // $http({method: method, url: url, cache:false, data: params}).
      // success(function(data, status, headers, config) {

      //   callback(data);

      //   return true;
      // }).
      // error(function(data, status, headers, config) {
      //   // DVR OFFLINE


      // });

      // return false;

      // module.httpService("GET", url, params, option, CallbackDeviceInformation);
    };
    module.set_device_info = function(data) {
      module.data = data;
      CallbackDeviceInformation(data);
    };
    var CallbackDeviceInformationError = function(data) {

    };
    var CallbackDeviceInformation = function(data){
      //Notification Manager 전달.
      var information = {};
      if (!data.data) { return false; }

      if(data.data.data == undefined){
        information = data.data;
        $rootScope.$broadcast('device:info', data);
      } else {
        information = data.data.data;
        $rootScope.$broadcast('device:info', data.data);
        $rootScope.$broadcast('device:info', data.data);
      }

      ///////////////////////////////////////////////////////////////////
      // psti 시나리오로 인해 최소한의 설정 먼저 취한 뒤 나머지 설정을 취함.
      module.setIsDefaultPw(information.init.is_default_pw);
      module.setEnhancedPassword(information);
      module.setVendorName(information.device.vendor);

      if(information.device.max_channel == undefined) { return; }
      ///////////////////////////////////////////////////////////////////

      module.setMaxChannel(information.device.max_channel);
      module.setModelName(information.device.model.name,
                          information.device.model.activex_name,
                          information.device.model.board_type);

      module.setVendorName(information.device.vendor);
      // module.setDeviceStatus(information.device.status.online);
      module.setNetworkPort(information.device.net.webport,information.device.net.rtspport);
      module.setMacAddress(information.device.mac);
      module.setAlarmLength(information.device.sensor.ALARM_DVR);
      module.setAlarmRelayLength (information.device.sensor.ALARM_LO16);
      module.setAlarmDigitalLength (information.device.sensor.ALARM_LO16_D);
      module.setDeviceSensor(information.device.sensor);
      module.setDeviceCapability(information.device.capability);
      module.setDeviceActivatedLicense(information.device.activated_license);
      module.setDeviceSupportedVA(information.device.supported_va);
      module.setVideoType(information.device.videotype);

      module.setRenewPassword(information);
      //module.setAdminRenewPWD(information.manage.firstUserPwd);
      module.setAutoLogout(information);
      module.setAutoLogoutMin(information);
      module.setEnhancedPassword(information);
      module.setEnhancedId(information);
      module.setQuestionPwReset(information);
      module.setDoubleLogin(information);
      module.setLoginSearchArch(information);
      module.setIdInputMode(information);
      module.setSystemLanguage(information);
      module.setTimeFormat(information);
      module.setStatus(information.device.status);
      module.setRaidStatus(information.device.status);
      module.setBootEventStatus(information.device.status);
      module.setOSDTitle(information.device.title_on);

      module.setSequrinetEnable(information.enable_sequrinet);

      module.setSupportAudio(information.support_audio);
      module.setSupportSnapshot(information.support_snapshot);
      module.setCameraStatus(information.device.notify.camera_status);
      if(module.vendor.indexOf("VIDECON") >= 0 ) module.setDLVACounter(information.device.notify.counter);
      module.setCameraTitleStatus(information.device.title_on);
      module.setCameraSupportPTZ(information.camera.bits_support_ptz);
      module.setVlossStatus(information.device.notify.vloss);
      module.setAiboxTroubleStatus(information.device.notify.aibox_trouble);

      module.setCameraTitle(information.device.title);
      module.setTimezoneIndex(information.tz_index);
      module.setDst(information.dst);
      module.setTitle(information.systemid);
      module.setEventOSD(information.device.event_osd_disp);

      module.setFixedPoePowerLimit(information.device.capability.FIXED_POE_POWER_LIMIT);
      module.setNotSupportPoeCheck(information.device.capability.NOT_SUPPORT_POECHECK);
      module.setNotSupportPoeHubLimit(information.device.capability.NOT_SUPPORT_POE_HUB_LIMIT);
      module.setNotSupportPoeHub(information.device.capability.NOT_SUPPORT_POE_HUB);

      module.setAnalysisType(information.analysis_type);
      module.setNvrRuleActivation(information);


      if(module.model.indexOf("IPXM") >= 0) {
        module.setNotSupportPTZ(true);
      } else {
        module.setNotSupportPTZ(false);
      }

      module.setAIRuleDataChanged(information.ai_analytics.ruledata_changed);

      module.setAgrPolicy(information.agr_policy);
      module.setDevBlock(information.dev_block);
      module.setIsDefaultPw(information.init.is_default_pw);
    };


    /////////////////////////////////////////
    module.setTitle = function(data) {
      $rootScope.title = data;
      $window.document.title = "WebRA 2.0 - " + $rootScope.title;
    };
    module.setAxTimezoneInfo = function(data) {
      var tmp;
      if(data.data.data != undefined){
        tmp = data.data.data.time.timezone.ax_info.data;
      } else {
        tmp = data.data.time.timezone.ax_info.data;
      }
      module.timezone_info = tmp;
    };
    module.setTimezoneIndex = function(data) {
      module.timezone_index = parseInt(data);

      $rootScope.$broadcast('device:time:timezone', module.timezone_index);
    };
    module.setDst = function(data) {
      if(data) {
        module.dst_on = 1;
      } else {
        module.dst_on = 0;
      }

      $rootScope.$broadcast('device:time:dst', module.dst_on);
    };
    module.setCameraStatus = function(data) {
      if(!angular.equals(data, module.camera_status)) {
        module.camera_status = data;
        $rootScope.$broadcast('device:camera:status', module.camera_status);
      }
    };
    module.setDLVACounter = function(data) {
      if(!angular.equals(data, module.dlva_counter)) {
        $rootScope.$broadcast('device:dlva:counter', data, module.dlva_counter);
        module.dlva_counter = data;
        // console.log("data0  " + data[0].person + " " + data[0].vehicle + " " + data[0].animal + "   data1    " + data[2].person + " " + data[2].vehicle + " " + data[2].animal);
      }
    };
    module.setCameraTitleStatus = function(data) {
      if(!angular.equals(data, module.camera_title_status)) {
        module.camera_title_status = data;
        $rootScope.$broadcast('device:camera:title_on', module.camera_title_status);
      }
    };
    module.setCameraSupportPTZ = function(data) {
      if(!angular.equals(data, module.camera_support_ptz_bits)) {
        module.camera_support_ptz_bits = data;
        $rootScope.$broadcast('device:camera:support_ptz_bits', module.camera_support_ptz_bits);
      }
    }
    module.setVlossStatus = function(data) {
      module.vloss_status = data;
      $rootScope.$broadcast('device:camera:vloss', module.vloss_status);
    }

    module.setAiboxTroubleStatus = function(data) {
      module.aibox_trouble = data;
      $rootScope.$broadcast('device:aibox_trouble:update', module.aibox_trouble);
    }

    
    module.setSupportAudio = function(flag) {
      module.support_audio = flag;

      $rootScope.$broadcast('device:audio:support', module.support_audio);
    };
    module.setSupportSnapshot = function(flag) {
      module.support_snapshot = flag;

      $rootScope.$broadcast('device:snapshot:support', module.support_snapshot);
    }
    module.setSequrinetEnable = function(flag) {
      module.enable_sequrinet = flag;

      $rootScope.$broadcast('device:sequrinet', module.enable_sequrinet);
    };

    module.setCameraTitle = function(title) {
      var status = module.getCameraStatus();

      for( var i = 0 ; i < module.getMaxChannel() ; i ++ ) {
        if(status != undefined && status[i] != 0 && status[i] != 1){ //0: connected / 1: video loss / 2: no video
          title["name"+i] = "CAM" + parseInt(i+1);
        }
      }

      if(!angular.equals(title, module.cameraTitle)) {
        $rootScope.$broadcast('device:camera:title', title);
        module.cameraTitle = title;
      }

    };

    module.setOSDTitle = function(Info) {
      if(module.osd_title != (Info ? 1 : 0)) {
        module.osd_title = (Info ? 1 : 0);
        $rootScope.$broadcast('device:OSD:title', module.osd_title);
      }
    };

    module.setStatus = function(Info) {
      module.status = Info.status;
    };

    module.setRaidStatus = function(Info) {
      module.raid_status = Info.raid_status;
    };

    module.setBootEventStatus = function(Info) {
      module.boot_event_status = Info.boot_event_status;
    };

    module.setTimeFormat = function(Info) {
      module.date_format = Info.date_format;
      module.time_format = Info.time_format;

      $rootScope.$broadcast('system:date_format', module.date_format);
      $rootScope.$broadcast('system:time_format', module.time_format);
    };
    module.setSystemLanguage = function(Info) {
      module.system_language = Info.device.language;

      $rootScope.$broadcast('system:language', module.system_language);
    };
    module.setRenewPassword = function(loginInfo) {
      module.renew_passwd = loginInfo.renew_password;
      $rootScope.$broadcast('login:renew_passwd', module.renew_passwd);
    };
    /*module.setAdminRenewPWD = function(data){
      module.firstUserPwdFlag = data;
      $rootScope.$broadcast('login:firstUserPwdFlag',module.firstUserPwdFlag);
    }*/
    module.setAutoLogout = function(loginInfo) {
      module.auto_logout = loginInfo.auto_logout;

      $rootScope.$broadcast('login:auto_logout', module.auto_logout);
    };

    module.setAutoLogoutMin = function(loginInfo) {
      module.auto_logout_min = loginInfo.auto_logout_min;

      $rootScope.$broadcast('login:auto_logout_min', module.auto_logout_min);
    };

    module.setEnhancedPassword = function(loginInfo) {
      module.enhanced_pw = loginInfo.enhanced_pw;

      $rootScope.$broadcast('login:enhanced_pw', module.enhanced_pw);
    };
    
    module.setQuestionPwReset = function(loginInfo) {
      module.question_pw_reset = loginInfo.question_pw_reset;

      $rootScope.$broadcast('login:question_pw_reset', module.question_pw_reset);
    };

    module.setEnhancedId = function(loginInfo) {
      module.enhanced_id = loginInfo.enhanced_id;

      $rootScope.$broadcast('login:enhanced_id', module.enhanced_id);
    }

    module.setIdInputMode = function(loginInfo) {
      module.id_input_mode = loginInfo.id_input_mode;

      $rootScope.$broadcast('login:id_input_mode', module.id_input_mode);
    }

    module.setDoubleLogin = function(loginInfo) {
      module.double_login = loginInfo.double_login;

      $rootScope.$broadcast('login:double_login', module.double_login);
    }

    module.setLoginSearchArch = function(loginInfo) {
      module.login_search_arch = loginInfo.login_search_arch;

      $rootScope.$broadcast('login:login_search_arch', module.login_search_arch);
    }

    module.setDeviceSensor = function(info){
      module.sensor = info;

      $rootScope.$broadcast('device:info:sensor', module.sensor);
    };
    module.setMacAddress = function(mac){
      module.macaddr = mac;

      $rootScope.$broadcast('device:info:macaddr', module.macaddr);
    };
    module.setAlarmLength = function(alarm){
      module.ALARM_DVR = alarm;

      $rootScope.$broadcast('device:info:ALARM_DVR', module.ALARM_DVR);
    };
    module.setAlarmRelayLength = function(alarmRelay){
      module.ALARM_DVR_R = alarmRelay;

      $rootScope.$broadcast('device:info:ALARM_DVR_R', module.ALARM_DVR_R);
    };
    module.setAlarmDigitalLength = function(alarmDigital){
      module.ALARM_DVR_D = alarmDigital;

      $rootScope.$broadcast('device:info:ALARM_DVR_D', module.ALARM_DVR_D);
    };
    module.setNetworkPort = function(web,rtsp){
      module.webport = web;
      module.rtspport = rtsp;

      $rootScope.$broadcast('device:info:webport', module.webport);
      $rootScope.$broadcast('device:info:rtspport', module.rtspport);
      $rootScope.$broadcast('device:info:port', module.webport, module.rtspport);
    };
    module.setVendorName = function(name) {
      module.vendor = name;

      $rootScope.$broadcast('device:info:vendor', module.vendor);
    };
    module.setModelName = function(name, activex_name, board_type) {
      module.model = name;
      module.activex_model = activex_name;
      module.board_type = board_type;
      $rootScope.$broadcast('device:info:model', module.model);
      $rootScope.$broadcast('device:info:ax_model', module.activex_model);
      //$rootScope.$broadcast('device:info:board_type', module.board_type);
    };
    module.setMaxChannel = function(ch) {
      module.max_channel = parseInt(ch);

      $rootScope.$broadcast('device:info:maxchannel', module.max_channel);
    };
    module.setDeviceCapability = function(data) {
      module.device_capability = data;
      $rootScope.$broadcast('device:info:capability', module.device_capability);
    };
    module.setDeviceActivatedLicense = function(data) {
      module.activated_license = data;
    };
    module.setDeviceSupportedVA = function(data) {
      module.supported_va = data;
    };
    module.setVideoType = function(data) {
      module.videotype = data;
      $rootScope.$broadcast('device:info.videotype', module.videotype);
    }
    module.setEventOSD = function(data) {
      module.event_osd = data;
    }
    module.setFixedPoePowerLimit = function(data) {
      module.fixed_poe_power_limit = data;
    }
    module.setNotSupportPoeCheck = function(data) {
      module.not_support_poecheck = data;
    }
    module.setNotSupportPoeHubLimit = function(data) {
      module.not_support_poe_hub_limit = data;
    }
    module.setNotSupportPoeHub = function(data) {
      module.not_support_poe_hub = data;
    }
    module.setNotSupportPTZ = function(data) {
      module.not_support_ptz = data;
    }
    module.setAnalysisType = function(data) {
      // module.analysis_type.length=0;
      var isChanged = false;

      for(var ch=0; ch<module.max_channel; ch++) {
        if((isChanged == false) && (module.analysis_type[ch] != undefined) && (module.analysis_type[ch] != data[ch].type)) {
          isChanged = true;
        }

        module.analysis_type[ch] = data[ch].type;
      }

      if(isChanged == true) {
        $rootScope.$broadcast("system:analysistype:changed");
      }
    }

    module.setNvrRuleActivation = function(data) {
      var isChanged = false;

      for(var ch=0; ch<module.max_channel; ch++) {
        // console.log("----- test ----- setNvrRuleActivation : "+data[ch].nvr_rule_activation);
        if((isChanged == false) && (module.nvr_rule_activation[ch] != undefined) && (module.nvr_rule_activation[ch] != data[ch].nvr_rule_activation)) {
          isChanged = true;
        }

        module.nvr_rule_activation[ch] = data[ch].nvr_rule_activation;
      }

      if(isChanged == true) {
        $rootScope.$broadcast("system:analysistype:changed");
      }


    }

    module.setAIRuleDataChanged = function(data) {
      module.ai_ruledata_changed = data;
    }

    module.setMntInfo = function(mntinfo){
      module.mnt_info = mntinfo;
    }

    module.setAgrPolicy = function(data) {
      module.agr_policy = data;
    }

    module.setDevBlock = function(data) {
      module.dev_block = data;
    }

    module.setIsDefaultPw = function(data) {
      module.is_default_pw = data;
    }
    
    // setInterval(function() {
    // },1000);

    ////////////////////////////////
    module.getAxTimezoneInfo = function() {
      return module.timezone_info;
    };
    module.getTimezoneIndex = function() {
      return module.timezone_index;
    };
    module.getDst = function() {
      return module.dst_on;
    };
    module.getCameraStatus = function() {
      return module.camera_status;
    };
    module.getDLVACounter = function() {
      return module.dlva_counter;
    };
    module.getCameraTitleStatus = function() {
      return module.camera_title_status;
    };
    module.getCameraSupportPTZ = function(ch) {
      var ch_bit = 0;
      if(ch<0 || ch>module.max_channel) {return module.camera_support_ptz_bits;}
      else {
        return ((module.camera_support_ptz_bits & (1<<ch)) != 0);
      }
    }
    module.getVlossStatus = function() {
      return module.vloss_status;
    };
    module.getAiboxTroubleStatus = function() {
      return module.aibox_trouble;
    };
    module.getSupportAudio = function() {
      return module.support_audio;
    };
    module.getSupportSnapshot = function() {
      return module.support_snapshot;
    };
    module.getSequrinetEnable = function() {
      return module.enable_sequrinet;
    };
    module.getCameraTitle = function() {
      return module.cameraTitle;
    };
    module.getOSDTitle = function() {
      return module.osd_title;
    };
    module.getRaidStatus = function() {
      return module.raid_status;
    };
    module.getStatus = function() {
      // 0: init
      // 1: live
      // 2: zoom
      // 3: playback, 4: run_playback, 5: archive, 6: run_archive
      // 7: setup
      // 8: shutdown
      // 9: live_run_archive, 10: auto_sync, 11: live_fwupgrade
      //12: ptz
      return module.status;
    };
    module.getBootEventStatus = function() {
      return module.boot_event_status;
    };
    module.getSystemLanguage = function() {
      return module.system_language;
    };
    module.getVideoType = function() {
      return module.videotype;
    };
    module.getEnhancedPassword = function() {
      return module.enhanced_pw;
    };
    module.getQuestionPwReset = function() {
      return module.question_pw_reset;
    };
    module.getEnhancedId = function() {
      return module.enhanced_id;
    }
    module.getEnhancedUserId = function() {
      return module.enhanced_id;
    };
    module.getIdInputMode = function() {
      return module.id_input_mode;
    };
    module.getDoubleLogin = function() {
      return module.double_login;
    };
    module.getLoginSearchArch = function() {
      return module.login_search_arch;
    };
    module.getDeviceSensor = function(){
      return module.sensor;
    };
    module.getVendorName = function() {
      return module.vendor;
    };
    module.getModelName = function() {
      return module.model;
    };
    module.getBoardType = function() {
      return module.board_type;
    };
    module.getMaxChannel = function() {
      return module.max_channel;
    };
    module.getDeviceCapability = function() {
      return module.device_capability;
    };
    module.getDateFormat = function() {
      return module.date_format;
    };
    module.getTimeFormat = function() {
      return module.time_format;
    };
    module.getEventOSD = function() {
      return module.event_osd;
    }
    module.getFixedPoePowerLimit = function() {
      return module.fixed_poe_power_limit;
    }
    module.getNotSupportPoeCheck = function() {
      return module.not_support_poecheck;
    }
    module.getNotSupportPoeHubLimit = function() {
      return module.not_support_poe_hub_limit;
    }
    module.getNotSupportPoeHub = function() {
      return module.not_support_poe_hub;
    }
    module.getNotSupportPTZ = function() {
      return module.not_support_ptz;
    }
    module.getAnalysisType = function() {
      return module.analysis_type;
    }

    module.getAIRuleDataChanged = function(data) {
      return module.ai_ruledata_changed;
    }

    module.getMntInfo = function() {
      return module.mnt_info;
    }

    module.getAgrPolicy = function() {
      return module.agr_policy;
    }

    module.getDevBlock = function() {
      return module.dev_block;
    }

    module.getIsDefaultPw = function() {
      return module.is_default_pw;
    }
           
    module.getCompletedFactoryDefault = function() {
      return module.completed_factroy_default;
    }

    module.isSupportSpeakerOnly = function() {
      var result = true;
      
      if(/((_IPXM)_\d*)/.test(module.model)) {
        result = true;
      } else {
        result = false;
      }

      return result;
    }

    module.init_device = function() {
      setInterval(function() {
        module.get_device_info();
      },5000);
    };
    module.isBeforeUnloadSendByAsync = true;
    if( browserModule.getBrowserName().indexOf("Chrome") >= 0 ){
      module.isBeforeUnloadSendByAsync = true;
    }else{
      module.isBeforeUnloadSendByAsync = false;
    }

    return module;
  });
