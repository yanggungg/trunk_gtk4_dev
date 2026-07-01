/**************************************************************************
  2014.03 - Seongjae

**************************************************************************/
'use strict';

angular.module('webra.module.language', [
    'webra.module.cookie',
    'webra.module.http',
    'gettext'
  ])
  .factory('languageModule', function ($rootScope, cookieModule, httpModule, gettextCatalog, asyncModule, infoModule) {
    var languageModule = {};

    languageModule.getlang = null;
    languageModule.lang_list = new Array();
    languageModule.getCount = 0;
    languageModule.ori_lang = {};

    $rootScope.$on('device:lang_list', function(event, data) {
      if(languageModule.getCount <= 0){
        for(var lang in data.lang){
            var lang = {
              'key' : lang,
              'value' : data.lang[lang],
              'jsonfile' : data.lang[lang]
            };
            languageModule.lang_list.push(lang);
        }
      }
    });

    $rootScope.$on('device:language', function(event, data) {

    });

    languageModule.loadLangData = function(url) {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;

      // asyncModule.
      asyncModule.loadData(url + "?" + timestamp + rand, function(data) {
        handleGetDataSuccess(data);
        // console.log(data);
      });
      // httpModule.get(url + "?" + timestamp + rand)
      //   .then(handleGetDataSuccess, handleGetDataError);
    };

    var handleGetDataSuccess = function(httpReturn) {
      // console.log(httpReturn);
      // console.log(httpReturn);
      var language = httpReturn;
      languageModule.ori_lang = httpReturn;

      for(var key in language) {
        // console.log(key);
        var langjson = {};
        langjson[key] =  language[key];

        gettextCatalog.setStrings(languageModule.getlang, langjson);
      }
      init_langdata();
    };

    var handleGetDataError = function(httpReturn) {
      console.log(httpReturn);
    };

    languageModule.init = function() {
      var cookielang = cookieModule.getCookie('Language');
      if(cookielang == undefined){
        cookieModule.initCookie();
        var lang = infoModule.getSystemLanguage().toLowerCase()
        languageModule.getlang = lang;
      } else {
        languageModule.getlang = cookielang.toLowerCase();
      }
      if(languageModule.getlang != cookielang || languageModule.getCount <= 0){
        languageModule.initLanguage();
      }
      languageModule.getCount++;
    };
    languageModule.setLanguage = function(getlang) {
      var key = getlang.toUpperCase();
      var jsonfile = "english";

      for(var i=0; i<languageModule.lang_list.length; i++) {
        if(languageModule.lang_list[i].key == key) {
          jsonfile = languageModule.lang_list[i].jsonfile;
        }
      }

      gettextCatalog.setCurrentLanguage(getlang);
      //this.loadLangData('/language/' + getlang + '/languageData.json');
      this.loadLangData('/language/' + jsonfile + '/languageData.json');
    };

    languageModule.getString = function(string) {
      return gettextCatalog.getString(string);
    };

    languageModule.initLanguage = function() {
      // gettextCatalog.debug = true;
      gettextCatalog.debugPrefix = "[Missing Language] : ";
      this.setLanguage(this.getlang);
    };

    // languageModule.setLanguage = function(getlang) {
    //   gettextCatalog.setCurrentLanguage(getlang);
    //   this.loadLangData('/language/' + getlang + '/languageData.json');
    // };

    // languageModule.initLanguage = function() {
    //   // gettextCatalog.debug = true;
    //   gettextCatalog.debugPrefix = "[Missing Language] : ";

    //   this.setLanguage(this.getlang);
    // };

    var langArray = new Array();
    var lang_log_type ;
    var lang_log_type_array = new Array();
    var lang_log_message = new Array();
    var lang_logonoff_str = new Array();
    var lang_recordsetup_str = new Array();
    var lang_systemsetup_str = new Array();
    var lang_sensor_str;
    var lang_motion_str;
    var lang_diskevt_str;
    var lang_log_netevt_str;
    var lang_log_ipcam_str;
    var lang_log_vca_str;
    var lang_log_dva_str;
    var lang_offon_str = new Array();
    var lang_device_str = new Array();
    var lang_rectype_str = new Array();
    var lang_recstart_str = new Array();
    var lang_recstop_str = new Array();
    var lang_sysevt_str = new Array();
    var lang_storage;
    var lang_log_errMsg;
    var lang_tamperevt_str = new Array();
    var lang_fwupdate_str = new Array();

    var lang_dvaMsg = function(msg) {
      var lang_DVA = "";
      switch(msg){
        case "bus":
          if( infoModule.vendor == 'DAYOU' ){
            lang_DVA = gettextCatalog.getString('BUS AND FULL-SIZE CAR');
          }else{
            lang_DVA = gettextCatalog.getString('bus');
          }
          break;
        default :
          lang_DVA = gettextCatalog.getString(msg);
          break;
      }

      return lang_DVA;
    }

    var lang_vcaMsg = function(msg) {
      var lang_IVCA = "";
      msg = parseInt(msg)
      switch(msg){
        case 0x00000001:
          lang_IVCA = gettextCatalog.getString('VCA Positive direction');
          break;
        case 0x00000002:
          lang_IVCA = gettextCatalog.getString("VCA Negative direction");
          break;
        case 0x00000010:
          lang_IVCA = gettextCatalog.getString('VCA Enter');
          break;
        case 0x00000020:
          lang_IVCA = gettextCatalog.getString('VCA Exit');
          break;
        case 0x00000040:
          lang_IVCA = gettextCatalog.getString('VCA Stopped');
          break;
        case 0x00000080:
          lang_IVCA = gettextCatalog.getString('VCA Abandoned');
          break;
        case 0x00000100:
          lang_IVCA = gettextCatalog.getString('VCA Removed');
          break;
        case 0x00000200:
          lang_IVCA = gettextCatalog.getString('VCA Loitering');
          break;
        case 0x00000400:
          lang_IVCA = gettextCatalog.getString('VCA Fall');
          break;
        case 0x00004000:
          lang_IVCA = gettextCatalog.getString('VCA Counter');
          break;
        case 0x00008000:
          lang_IVCA = gettextCatalog.getString('VCA Camera tamper');
          break;
        case 0x00010000:
          lang_IVCA = gettextCatalog.getString('VCA etc');
          break;
        case 0x00020000:
          lang_IVCA = gettextCatalog.getString('VCA etc');
          break;
        case 0x00040000:
          lang_IVCA = gettextCatalog.getString('VCA etc');
          break;
        case 0x00080000:
          lang_IVCA = gettextCatalog.getString('VCA etc');
          break;
        default:
          //ETC
          lang_IVCA = gettextCatalog.getString('VCA etc');
          break;
      }

      return lang_IVCA;
    }
    var init_langdata = function() {
      lang_log_type = {
        'SYSTEM'     : gettextCatalog.getString("SYSTEM"),
        'RECSET'     : gettextCatalog.getString("RECORD SETUP"),
        'SYSSET'     : gettextCatalog.getString("SYSTEM SETUP"),
        'SENSOR'     : gettextCatalog.getString("ALARM"),
        'MOTION'     : gettextCatalog.getString("MOTION"),
        'VIDIN'      : gettextCatalog.getString('VIDEO'),
        'VIDLOS'     : gettextCatalog.getString('VIDEO'),
        'SMART'      : gettextCatalog.getString('STORAGE'),
        'DISKEV'     : gettextCatalog.getString('STORAGE'),
        'DISKFU'     : gettextCatalog.getString('STORAGE'),
        'DISKOW'     : gettextCatalog.getString('STORAGE'),
        'RECSTA'     : gettextCatalog.getString('RECORD'),
        'RECSTP'     : gettextCatalog.getString('RECORD'),
        'SYSEVT'     : gettextCatalog.getString('SYSTEM'),
        'NETEVT'     : gettextCatalog.getString('NETWORK'),
        'IPCAM'      : gettextCatalog.getString("IP CAMERA"),
        'TAMPER'     : gettextCatalog.getString('TAMPER'),
        'VCA'        : gettextCatalog.getString('VCA'),

        'POS/ATM'    : gettextCatalog.getString('POS/ATM')
      };

      lang_log_type_array = Array(
      /* 00 */  gettextCatalog.getString("SYSTEM"),
      /* 01 */  gettextCatalog.getString("RECORD SETUP"),
      /* 02 */  gettextCatalog.getString("SYSTEM SETUP"),
      /* 03 */  gettextCatalog.getString("ALARM"),
      /* 04 */  gettextCatalog.getString("MOTION"),
      /* 05 */  gettextCatalog.getString('VIDEO'),
      /* 06 */  gettextCatalog.getString('VIDEO'),
      /* 07 */  gettextCatalog.getString('STORAGE'),
      /* 08 */  gettextCatalog.getString('STORAGE'),
      /* 09 */  gettextCatalog.getString('STORAGE'),
      /* 10 */  gettextCatalog.getString('STORAGE'),
      /* 11 */  gettextCatalog.getString('RECORD'),
      /* 12 */  gettextCatalog.getString('RECORD'),
      /* 13 */  gettextCatalog.getString('SYSTEM'),
      /* 14 */  gettextCatalog.getString('NETWORK'),
      /* 15 */  gettextCatalog.getString("IP CAMERA"),
      /* 16 */  gettextCatalog.getString('TAMPER'),
      /* 17 */  gettextCatalog.getString('VCA'),
      /* 18 */  gettextCatalog.getString('TEXT DEV.'),
      /* 18 */
      /* 19 */'NR'
      );

      lang_log_message = Array(
      /* 00 */ gettextCatalog.getString("System start."),
      /* 01 */ gettextCatalog.getString("System shutdown."),
      /* 02 */ gettextCatalog.getString("Abnormal shutdown is detected."),
      /* 03 */ gettextCatalog.getString("System is recovered during start up."),
      /* 04 */ gettextCatalog.getString("The system time is changed by %s."),
      /* 05 */ gettextCatalog.getString("The system firmware is upgraded by %s."),
      /* 06 */ gettextCatalog.getString("Disks are formatted by %s."),
      // /* 07 */ gettextCatalog.getString("Disk check is performed by %s."),
      /* 07 */ gettextCatalog.getString("System restart (%s)"),
      /* 08 */ gettextCatalog.getString("%s log on."),
      /* 09 */ gettextCatalog.getString("%s log off."),
      /* 10 */ gettextCatalog.getString("%s log on from %s."),
      /* 11 */ gettextCatalog.getString("%s log off from %s."),
      /* 12 */ gettextCatalog.getString(" Rec. Setup Changed:"),
      /* 13 */ gettextCatalog.getString(" Sys. Setup Changed:"),
      /* 14 */ gettextCatalog.getString(" Sensor "),
      /* 15 */ gettextCatalog.getString(" Motion Detection "),
      /* 16 */ gettextCatalog.getString("A video-in of #%02d is returned to normal state."),
      /* 17 */ gettextCatalog.getString("A video-loss is detected on #%02d."),
      /* 18 */ gettextCatalog.getString("Tamper Event on %02d"),
      /* 19 */ gettextCatalog.getString(" S.M.A.R.T. Warning : "),
      /* 20 */ gettextCatalog.getString("__DISK FULL : %s STORAGE"),
      /* 21 */ gettextCatalog.getString("The %s disk is full."),
      /* 22 */ gettextCatalog.getString("Overwriting is started in %s."),
      /* 23 */ gettextCatalog.getString(""),
      /* 24 */ gettextCatalog.getString(""),
      /* 25 */ gettextCatalog.getString(" "),
      /* 26 */ gettextCatalog.getString(" "),
      /* 27 */ gettextCatalog.getString("POS"),
      /* 28 */ gettextCatalog.getString("LTXT_LM_NETWORK_EVENT"),
      /* 29 */ gettextCatalog.getString("LTXT_LM_IPCAM"),
      "NR"
      );

      lang_logonoff_str = Array(
      /*0*/ gettextCatalog.getString('LIVE'),
      /*1*/ gettextCatalog.getString('SEARCH'),
      /*2*/ gettextCatalog.getString('ARCHIVING'),
      /*3*/ gettextCatalog.getString('SYSTEM SETUP'),
      /*4*/ gettextCatalog.getString('RECORD SETUP'),
      "NR"
      );

      lang_recordsetup_str = Array(
      /*00*/  gettextCatalog.getString("Record mode is changed by %s."),
      /*01*/  gettextCatalog.getString("NORMAL REC. PARAMETER"),
      /*02*/  gettextCatalog.getString("NORMAL REC. SCHEDULE"),
      /*03*/  gettextCatalog.getString("INTENSIVE REC. PARAMETER"),
      /*04*/  gettextCatalog.getString("INTENSIVE REC. SCHEDULE"),
      /*05*/  gettextCatalog.getString("SWITCHING REC. PARAMETER"),
      /*06*/  gettextCatalog.getString("LTXT_RECSET_SWITCHING_REC_SCHEDULE"),
      /*07*/  gettextCatalog.getString("The parameter of panic record is changed by %s."),
      /*08*/  gettextCatalog.getString("RECORD OPERATION"),
      /*09*/  gettextCatalog.getString("SIMPLE RECORD"),
      /*10*/  gettextCatalog.getString("ADV. REC. DAY PARAMETER"),
      /*11*/  gettextCatalog.getString("ADV. REC. DAY SCHEDULE"),
      /*12*/  gettextCatalog.getString("ADV. REC. WEEK PARAMETER"),
      /*13*/  gettextCatalog.getString("ADV. REC. WEEK SCHEDULE"),
      /*14*/  gettextCatalog.getString("The parameter of continuous record is changed by %s."),
      /*15*/  gettextCatalog.getString("The schedule of continuous record is changed by %s."),
      /*16*/  gettextCatalog.getString("The parameter of alarm record is changed by %s."),
      /*17*/  gettextCatalog.getString("The schedule of alarm record is changed by %s."),
      /*18*/  gettextCatalog.getString("CONT/MOTION REC. PARAMETER"),
      /*19*/  gettextCatalog.getString("CONT/MOTION REC. SCHEDULE"),
      /*20*/  gettextCatalog.getString("The parameter of motion record is changed by %s."),
      /*21*/  gettextCatalog.getString("The schedule of motion record is changed by %s."),
      /*22*/  gettextCatalog.getString("The parameter of network streaming is changed by %s."),
      /*23*/  gettextCatalog.getString("The schedule of network streaming is changed by %s."),
      "NR"
      );

      lang_systemsetup_str = Array(
      /*00*/  gettextCatalog.getString("The camera title is changed by %s."),
      /*01*/  gettextCatalog.getString("The camera image configuration is changed by %s."),
      /*02*/  gettextCatalog.getString("The PTZ configuration is changed by %s."),
      /*03*/  gettextCatalog.getString("CAMERA OSD"),
      /*04*/  gettextCatalog.getString("The alarm sensor configuration is changed by %s."),
      /*05*/  gettextCatalog.getString("The video-loss event configuration is changed by %s."),
      /*06*/  gettextCatalog.getString("The motion event configuration is changed by %s."),
      /*07*/  gettextCatalog.getString("HDD EVENT"),
      /*08*/  gettextCatalog.getString("USER DEFINED EVENT"),
      /*09*/  gettextCatalog.getString("ALARM OUTPUT"),
      /*10*/  gettextCatalog.getString("EMAIL NOTIFICATION"),
      /*11*/  gettextCatalog.getString("EVENT ACTION REMOTE CLIENT NOTI."),
      /*12*/  gettextCatalog.getString("EVENT ACTION VIDEO POPUP"),
      /*13*/  gettextCatalog.getString("BUZZER OUT"),
      /*14*/  gettextCatalog.getString("DISPLAY SCREEN TEMPLATE"),
      /*15*/  gettextCatalog.getString("LIVE SEQ SETUP"),
      /*16*/  gettextCatalog.getString("The SPOT configuration is changed by %s."),
      /*17*/  gettextCatalog.getString("LTXT_SYSSET_DISP_SPOT2_SEQ"),
      /*18*/  gettextCatalog.getString("LTXT_SYSSET_DISP_SPOT3_SEQ"),
      /*19*/  gettextCatalog.getString("LTXT_SYSSET_DISP_SPOT4_SEQ"),
      /*20*/  gettextCatalog.getString("The audio configuration is changed by %s."),
      /*21*/  gettextCatalog.getString("The user data is changed by %s."),
      /*22*/  gettextCatalog.getString("The user group data is changed by %s."),
      /*23*/  gettextCatalog.getString("NETWORK PROTOCOL"),
      /*24*/  gettextCatalog.getString("The email configuration is changed by %s."),
      /*25*/  gettextCatalog.getString("%s opened the system information."),
      /*26*/  gettextCatalog.getString("The date/time configuration is changed by %s."),
      /*27*/  gettextCatalog.getString("%s opened the information of the disk."),
      /*28*/  gettextCatalog.getString("The covert configuration is changed by %s."),
      /*29*/  gettextCatalog.getString("The motion detecting configuration is changed by %s."),
      /*30*/  gettextCatalog.getString("USER MANAGEMENT"),
      /*31*/  gettextCatalog.getString("The system management configuration is changed by %s."),
      /*32*/  gettextCatalog.getString("CAMERA AUDIO MAPPING"),
      /*33*/  gettextCatalog.getString("The OSD configuration is changed by %s."),
      /*34*/  gettextCatalog.getString("The monitor configuration is changed by %s."),
      /*35*/  gettextCatalog.getString("The buzzer configuration is changed by %s."),
      // /*36*/  gettextCatalog.getString("The buzzer configuration is changed by %s."),
      /*36*/  gettextCatalog.getString("The control device configuration is changed by %s."),
      /*37*/  gettextCatalog.getString("The configuration for auto-logout is changed by %s."),
      /*38*/  gettextCatalog.getString("The IP configuration is changed by %s."),
      /*39*/  gettextCatalog.getString("The DDNS configuration is changed by %s."),
      /*40*/  gettextCatalog.getString("The DDNS configuration is changed by %s."),
      /*41*/  gettextCatalog.getString("The display sequence configuration is changed by %s."),
      /*42*/  gettextCatalog.getString("The display sequence configuration is changed by %s."),
      /*43*/  gettextCatalog.getString("The S.M.A.R.T. configuration is changed by %s."),
      /*44*/  gettextCatalog.getString("The system event configuration is changed by %s."),
      /*45*/  gettextCatalog.getString("The system event configuration is changed by %s."),
      /*46*/  gettextCatalog.getString("The event configuration for notifying is changed by %s."),
      /*47*/  gettextCatalog.getString("The event configuration for notifying is changed by %s."),
      /*48*/  gettextCatalog.getString("The alarm out configuration is changed by %s."),
      /*49*/  gettextCatalog.getString("Reserved Message 49"),
      /*50*/  gettextCatalog.getString("The tamper configuration is changed by %s."),
      /*51*/  gettextCatalog.getString("The AI analytics camera configuration is changed by %s."),
      /*52*/  gettextCatalog.getString("The AI analytics event configuration is changed by %s."),
      /*53*/  gettextCatalog.getString(""),
      /*54*/  gettextCatalog.getString(""),
      /*55*/  gettextCatalog.getString(""),
      /*56*/  gettextCatalog.getString(""),
      /*57*/  gettextCatalog.getString(""),
      /*58*/  gettextCatalog.getString(""),
      /*59*/  gettextCatalog.getString(""),
      /*60*/  gettextCatalog.getString("Add user. (%s)"),
      /*61*/  gettextCatalog.getString("Delete user. (%s)"),
        "NR"
      );

      lang_sensor_str = {
        "0" : gettextCatalog.getString("An alarm signal of #%02d is returned to normal state."),
        "1" : gettextCatalog.getString("An alarm signal is detected on #%02d.")
      };

      lang_motion_str = {
        "0" : gettextCatalog.getString("A motion event of #%02d is returned to normal state."),
        "1" : gettextCatalog.getString("A motion event is detected on #%02d.")
      };

      lang_diskevt_str = [
      /*0*/  gettextCatalog.getString("No Disk."),
      /*1*/  gettextCatalog.getString("New HDD disk is added in %s."),
      /*2*/  gettextCatalog.getString("Some HDD is removed from %s."),
      /*3*/  gettextCatalog.getString("I/O interfaces occured an error in %s."),
      /*4*/  gettextCatalog.getString("HDD UNC error is detected in %s."),
      /*5*/  gettextCatalog.getString("HDD UNC error is recovered in %s."),
      /*6*/  gettextCatalog.getString("Storage space is exhausted."),
      /*7*/  gettextCatalog.getString("Disk write mode is changed to Limit mode."),
      /*8*/  gettextCatalog.getString("Disk write mode is changed to Overwrite mode."),
      /*9*/  gettextCatalog.getString("Disk write mode is changed to the Write once mode."),
      "NR"
      ];

      lang_log_netevt_str = [
      /* 0*/  gettextCatalog.getString("The WAN port is connected."),
      /* 1*/  gettextCatalog.getString("The WAN port is disconnected."),
      /* 2*/  gettextCatalog.getString("The LAN port is connected."),
      /* 3*/  gettextCatalog.getString("The LAN port is disconnected."),
      /* 4*/  gettextCatalog.getString("Camera #%02d is linked."),
      /* 5*/  gettextCatalog.getString("The camera #%02d is unlinked."),
      /* 6*/  gettextCatalog.getString("Camera connection #%02d is time-out."),
      /* 7*/  gettextCatalog.getString("Unknown device is detected in port #%02d"),
      /* 8*/  gettextCatalog.getString("IP address is conflicted with [%s]."),
      /* 9*/  gettextCatalog.getString("IP address is changed to %s."),
      /*10*/  gettextCatalog.getString("The IP address %s is allocated from DHCP server."),
      /*11*/  gettextCatalog.getString("The IP address %s is reallocated from DHCP server."),
      /*12*/  gettextCatalog.getString("Fail to get an IP address from DHCP server."),
      /*13*/  gettextCatalog.getString("Detected network attack."),
      /*14*/  gettextCatalog.getString("Detected DNS error."),
      /*15*/  gettextCatalog.getString("Detected gateway error."),
      /*16*/  gettextCatalog.getString("Fail to update DDNS information."),
      /*17*/  gettextCatalog.getString("Detected WAN connection failure."),
      /*18*/  gettextCatalog.getString("Fail to send EMAIL transmission."),
      /*19*/  gettextCatalog.getString("Fail to get time from NTP server."),
      /*20*/  gettextCatalog.getString("The remote user %s failed to log on from %s."),
      /*21*/  gettextCatalog.getString("IP address of CAM%d is conflicted with [%s]."),
      /*22*/  null,
      /*23*/  null,
      /*24*/  gettextCatalog.getString("The AI BOX set for camera #%02d is connected.(%s)"),
      /*25*/  gettextCatalog.getString("The AI BOX set for camera #%02d is disconnected.(%s)"),

      "NR"
      ];

      lang_log_ipcam_str = [
      /* 0*/  gettextCatalog.getString("IP camera device is ready on #%02d."),
      /* 1*/  gettextCatalog.getString("IP camera device is out from #%02d."),
      /* 2*/  gettextCatalog.getString("IP camera device is reset #%02d."),
      /* 3*/  gettextCatalog.getString("Unknown devices is detected on #%02d."),
      /* 4*/  gettextCatalog.getString("IP camera connection is failed on #%02d."),
      /* 5*/  gettextCatalog.getString("IP camera log in is failed on #%02d."),
      /* 6*/  gettextCatalog.getString("IP camera configuration is failed on #%02d."),
      /* 7*/  gettextCatalog.getString("Unsupported model is detected on #%02d."),
      /* 8*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_SOCK_FAIL"),
      /* 9*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_RING_FULL"),
      /*10*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_MAGIC_A"),
      /*11*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_MAGIC_B"),
      /*12*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_MAGIC_C"),
      /*13*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_MEM_FAIL"),
      /*14*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_CMEM_FAIL"),
      /*15*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_VLEN_FAIL"),
      /*16*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_SYSTIME"),
      /*17*/  gettextCatalog.getString("LTXT_IPCAM_RECONN_TIMESTAMP"),
      /*18*/  gettextCatalog.getString("LTXT_IPCAM_PKT_LOSS"),
      /*19*/  gettextCatalog.getString("LTXT_IPCAM_CTRLF_MEM"),
      /*20*/  gettextCatalog.getString("LTXT_IPCAM_CTRLF_CMEM"),
      "NR"
      ];

      lang_log_vca_str = [
      /*0*/  gettextCatalog.getString("A VCA event on camera #%02d: %s."),
      "NR"
      ];

      lang_log_dva_str = [
      /*0*/  gettextCatalog.getString("The occurrence of the AI detection event. [%s : %d%%]") +" (CH%d)",
      "NR"
      ];

      lang_offon_str = Array(
      /*0*/  gettextCatalog.getString('OFF'),
      /*1*/  gettextCatalog.getString('ON'),
      "NR"
      );

      lang_device_str = Array(
      /*0*/  gettextCatalog.getString("internal"),
      /*1*/  gettextCatalog.getString("external"),
      "NR"
      );

      lang_rectype_str = Array(
      /*0*/ gettextCatalog.getString("CONTINUOUS"),
      /*1*/ gettextCatalog.getString("SENSOR"),
      /*2*/ gettextCatalog.getString("MOTION"),
      /*3*/ gettextCatalog.getString("USER EVENT"),
      /*4*/ gettextCatalog.getString("PANIC"),
      'NR'
      );

      lang_recstart_str = Array(
        /*0*/ gettextCatalog.getString("Camera #%02d starts continuous recording."),
        /*1*/ gettextCatalog.getString("Camera #%02d starts alarm recording."),
        /*2*/ gettextCatalog.getString("Camera #%02d starts motion recording."),
        /*3*/ gettextCatalog.getString("Camera #%02d starts user-event recording."),
        /*4*/ gettextCatalog.getString("Camera #%02d starts panic recording."),
        'NR'
      );

      lang_recstop_str = Array(
        /*0*/ gettextCatalog.getString("Camera #%02d stops continuous recording."),
        /*1*/ gettextCatalog.getString("Camera #%02d stops alarm recording."),
        /*2*/ gettextCatalog.getString("Camera #%02d stops motion recording."),
        /*3*/ gettextCatalog.getString("Camera #%02d stops user-event recording."),
        /*4*/ gettextCatalog.getString("Camera #%02d stops panic recording."),
        'NR'
      );

      lang_sysevt_str = Array(
      /*0*/  gettextCatalog.getString("An email is sent to %s."),
      /*1*/  gettextCatalog.getString("Burning is started.(%s)"),
      /*2*/  gettextCatalog.getString("Burning is stopped.(%s)"),
      /*3*/  gettextCatalog.getString("Restoring to factory default is performed by %s."),
      /*4*/  gettextCatalog.getString("The system data are saved by %s."),
      /*5*/  gettextCatalog.getString("The system data are loaded by %s."),
      /*6*/  gettextCatalog.getString("No video input is detected on #%02d."),
      /*7*/  gettextCatalog.getString("Failure in CPU fan."),
      /*8*/  gettextCatalog.getString("Current RPM of CPU fan : %s."),
      /*9*/  gettextCatalog.getString("Failure in system fan."),
      /*10*/  gettextCatalog.getString("Current RPM of system fan : %s."),
      /*11*/  gettextCatalog.getString("Problem with CPU termperature."),
      /*12*/  gettextCatalog.getString("Current CPU temperature : %s."),
      /*13*/  gettextCatalog.getString("Problem with system temperature."),
      /*14*/  gettextCatalog.getString("Current system termperature: %s."),
      /*15*/  gettextCatalog.getString("RTC battery fail."),
      /*16*/  gettextCatalog.getString("Fail to synchronize the system time with NTP server. "),
      /*17*/  gettextCatalog.getString("System time is synchronized with NTP server."),
      /*18*/  gettextCatalog.getString("%s is failed to log on to system."),
      /*19*/  gettextCatalog.getString("All windows are automatically closed by auto-logout."),
      /*20*/  gettextCatalog.getString("The system timezone is changed to %s."),
      /*21*/  gettextCatalog.getString("The system language is changed to %s."),
      /*22*/  gettextCatalog.getString("The data is reserved.(%s)"),
      /*23*/  gettextCatalog.getString("The reserved data is released.(%s)"),
      /*24*/  gettextCatalog.getString("POE fail."),
      /*25*/  gettextCatalog.getString("Part of the data is erased."),
      /*26*/  gettextCatalog.getString("Erased range : (%s)"),
      /*27*/  gettextCatalog.getString('LTXT_SYSTEM_EVENT_ABNORMAL_REBOOT'),
      /*28*/  gettextCatalog.getString('Remote support session started.'),
      /*29*/  gettextCatalog.getString('LTXT_SYSTEM_EVENT_REMOTE_MNG_STOP'),
      /*30*/  gettextCatalog.getString('Remote support session ended.'),
      /*31*/  gettextCatalog.getString('The remote control has been tried by the authentication key %s.'),
      /*32*/  gettextCatalog.getString('Cable test start.'),
      /*33*/  gettextCatalog.getString('Cable issue detected. (%s)'),
      /*34*/  gettextCatalog.getString('The certification number was issued by %s.'),
      /*35*/  gettextCatalog.getString('POE power abnormal detection (%s)'),
      /*36*/  gettextCatalog.getString('POE total power abnormal detection (%s)'),
      /*37*/  gettextCatalog.getString('Alarm monitoring armed'),
      /*38*/  gettextCatalog.getString('Alarm monitoring disarmed'),
      'NR'
      );

      lang_storage = gettextCatalog.getString("STORAGE");
      lang_log_errMsg = gettextCatalog.getString("<Unknown Message. %s>");

      lang_tamperevt_str = Array(
      /*0*/  gettextCatalog.getString("Tamper Detected #%02d : REDIRECTION"),
      /*1*/  gettextCatalog.getString("Tamper Detected #%02d : BLOCKAGE"),
      /*2*/  gettextCatalog.getString("Tamper Detected #%02d : DEFOCUSING")
      );

      lang_fwupdate_str = Array(
      /*0*/  gettextCatalog.getString("The system firmware is upgraded by %s."),
      /*1*/  gettextCatalog.getString(""),
      /*2*/  gettextCatalog.getString("Firmware successfully upgraded."),
      /*3*/  gettextCatalog.getString("Firmware upgrade failed.")
      );

    };

    // Types for SYSTEM_LOGEVT category.
    var LT_SYSTEM_STARTED                           = 0;
    var LT_SYSTEM_SHUTDOWN                          = 1;
    var LT_ABNORMAL_SHUTDOWN_DETECTED               = 2;
    var LT_SYSTEM_RECOVERED                         = 3;
    var LT_SYSTEM_TIME_CHANGED                      = 4;
    var LT_SYSTEM_FW_UPGRADE                        = 5;
    var LT_SYSTEM_FORMAT                            = 6;
    var LT_SYSTEM_CHECKDISK                         = 7;
    // Types for LOGON_LOGEVT category.
    var LT_LOCAL_LOG_ON                             = 8;
    var LT_LOCAL_LOG_OFF                            = 9;
    var LT_REMOTE_LOG_ON                            = 10;
    var LT_REMOTE_LOG_OFF                           = 11;
    //Types for SETUP_LOGEVT category.
    var LT_RECORD_SETUP_CHANGED                     = 12;
    var LT_SYSTEM_SETUP_CHANGED                     = 13;
    //Types for EVENT_LOGEVT category.
    var LT_SENSOR_INPUT                             = 14;
    var LT_MOTION_DETECTION                         = 15;
    var LT_VIDEO_IN                                 = 16;
    var LT_VIDEO_LOSS                               = 17;
    var LT_TAMPER_EVENT                             = 18;

    var LT_SMART_WARNING                            = 19;
    var LT_DISK_EVENT                               = 20;
    var LT_HDD_FULL                                 = 21;
    var LT_HDD_OW                                   = 22;
    //Types for RECORD_LOGEVT category.
    var LT_RECORD_STARTED                           = 23;
    var LT_RECORD_STOPPED                           = 24;
    var LT_SYSTEM_EVENT                             = 25;
    var LT_SYSTEM_DEBUG                             = 26;
    var LT_SYSTEM_POS                               = 27;
    // IPX
    var LT_NETWORK_EVENT                            = 28;
    var LT_IPCAM                                    = 29;
    var LT_VCA_EVENT                                = 30;
    //Must not exceed 31
    var LT_DVA_EVENT                                = 31;

    languageModule.logType = function(log_type, param1, param2) {
      var strRet ="";

      switch(parseInt(log_type)){
        case LT_SYSTEM_STARTED:
          strRet  = lang_log_type['SYSTEM'];
          break;
        case LT_SYSTEM_SHUTDOWN:
          strRet  = lang_log_type['SYSTEM'];
          break;
        case LT_ABNORMAL_SHUTDOWN_DETECTED:
          strRet  = lang_log_type['SYSTEM'];
          break;
        case LT_SYSTEM_RECOVERED:
          strRet  = lang_log_type['SYSTEM'];
          break;
        case LT_SYSTEM_TIME_CHANGED:
          strRet  = lang_log_type['SYSTEM'];
          break;
        case LT_SYSTEM_FW_UPGRADE:
          strRet  = lang_log_type['SYSTEM'];
          break;
        case LT_SYSTEM_FORMAT:
          strRet  = lang_log_type['SYSTEM'];
          break;
        case LT_SYSTEM_CHECKDISK:
          strRet  = lang_log_type['SYSTEM'];
          break;
        case LT_LOCAL_LOG_ON:
          if(parseInt(param2) == 1){
            strRet  = gettextCatalog.getString('SEARCH');
          } else if(parseInt(param2) == 2){
            strRet  = gettextCatalog.getString('ARCHIVING');
          } else if(parseInt(param2) == 3){
            strRet  = gettextCatalog.getString('SYSTEM SETUP');
          } else {
            strRet  = gettextCatalog.getString('LIVE');
          }
          break;
        case LT_LOCAL_LOG_OFF:
          if(parseInt(param2) == 1){
            strRet  = gettextCatalog.getString('SEARCH');
          } else if(parseInt(param2) == 2){
            strRet  = gettextCatalog.getString('ARCHIVING');
          } else if(parseInt(param2) == 3){
            strRet  = gettextCatalog.getString('SYSTEM SETUP');
          } else {
            strRet  = gettextCatalog.getString('LIVE');
          }
          break;
        case LT_REMOTE_LOG_ON:
          if(parseInt(param2) == 1){
            strRet  = gettextCatalog.getString('SEARCH');
          } else if(parseInt(param2) == 2){
            strRet  = gettextCatalog.getString('ARCHIVING');
          } else if(parseInt(param2) == 3){
            strRet  = gettextCatalog.getString('SYSTEM SETUP');
          } else {
            strRet  = gettextCatalog.getString('LIVE');
          }
          break;
        case LT_REMOTE_LOG_OFF:
          if(parseInt(param2) == 1){
            strRet  = gettextCatalog.getString('SEARCH');
          } else if(parseInt(param2) == 2){
            strRet  = gettextCatalog.getString('ARCHIVING');
          } else if(parseInt(param2) == 3){
            strRet  = gettextCatalog.getString('SYSTEM SETUP');
          } else {
            strRet  = gettextCatalog.getString('LIVE');
          }
          break;
        case LT_SYSTEM_DEBUG:
          strRet  = gettextCatalog.getString('DEBUG');
          break;
        case LT_RECORD_SETUP_CHANGED:
          strRet  = lang_log_type['RECSET'];
          break;
        case LT_SYSTEM_SETUP_CHANGED:
          strRet  = lang_log_type['SYSSET'];
          break;
        case LT_SENSOR_INPUT:
          strRet  = lang_log_type['SENSOR'];
          break;
        case LT_MOTION_DETECTION:
          strRet  = lang_log_type['MOTION'];
          break;
        case LT_VIDEO_IN:
          strRet  = lang_log_type['VIDIN'];
          break;
        case LT_VIDEO_LOSS:
          strRet  = lang_log_type['VIDLOS'];
          break;
        case LT_TAMPER_EVENT:
          strRet  = lang_log_type['TAMPER'];
          break;
        case LT_SMART_WARNING:
          strRet  = lang_log_type['SMART'];
          break;
        case LT_DISK_EVENT:
          strRet  = lang_log_type['DISKEV'];
          break;
        case LT_HDD_FULL:
          strRet  = lang_log_type['DISKFU'];
          break;
        case LT_HDD_OW:
          strRet  = lang_log_type['DISKOW'];
          break;
        case LT_RECORD_STARTED:
          strRet  = lang_log_type['RECSTA'];
          break;
        case LT_RECORD_STOPPED:
          strRet  = lang_log_type['RECSTP'];
          break;
        case LT_SYSTEM_EVENT:
          strRet  = lang_log_type['SYSEVT'];
          break;
        case LT_SYSTEM_POS:
          strRet  = lang_log_type['POS/ATM'];
          break;
        case LT_NETWORK_EVENT:
          strRet  = lang_log_type['NETEVT'];
          break;
        case LT_IPCAM:
          strRet  = lang_log_type['IPCAM'];
          break;
        case LT_VCA_EVENT:
          strRet  = lang_log_type['VCA'];
          break;
        case LT_DVA_EVENT:
          if(parseInt(param2) == 0) {
            strRet  = gettextCatalog.getString('INTRUSION DETECTION');
          } else if(parseInt(param2) == 1) {
            strRet  = gettextCatalog.getString('ILLEGAL PARKING');
          }
          break;
      }
      // console.log(log_type + " : " + strRet);
      return strRet;
    };

    languageModule.logMsg = function(log_type, log_param1, log_param2, log_logid, log_text) {
      var strRet;

      if(lang_log_type == undefined) {
        return;
      }

      if (parseInt(log_type) == LT_SYSTEM_STARTED) {
        // strRet  = lang_log_type['SYSTEM'] + ": ";
        strRet = lang_log_message[log_type];
      } else if (parseInt(log_type) == LT_SYSTEM_SHUTDOWN) {
        // strRet  = lang_log_type['SYSTEM'] + ": ";
        strRet = lang_log_message[log_type];
      } else if (parseInt(log_type) == LT_ABNORMAL_SHUTDOWN_DETECTED) {
        // strRet  = lang_log_type['SYSTEM'] + ": ";
        strRet = lang_log_message[log_type];
      } else if (parseInt(log_type) == LT_SYSTEM_RECOVERED) {
        // strRet  = lang_log_type['SYSTEM'] + ": ";
        strRet = lang_log_message[log_type];
      } else if (parseInt(log_type) == LT_SYSTEM_TIME_CHANGED) {
        // strRet  = lang_log_type['SYSTEM'] + ": ";
        strRet = sprintf(lang_log_message[log_type], log_text);
      } else if (parseInt(log_type) == LT_SYSTEM_FW_UPGRADE) {
        // strRet  = lang_log_type['SYSTEM'] + ": ";
        // strRet = sprintf(lang_log_message[log_type], log_text);
        switch( parseInt(log_param2) )
        {
          case 0:
            strRet = sprintf(lang_fwupdate_str[log_param2], log_text);
            break;
          case 1:
            strRet = sprintf(lang_fwupdate_str[log_param2], log_text);
            break;
          case 2:
            strRet = sprintf(lang_fwupdate_str[log_param2], log_text);
            break;
          case 3:
            strRet = sprintf(lang_fwupdate_str[log_param2], log_text);
            break;
        }
      } else if (parseInt(log_type) == LT_SYSTEM_FORMAT) {
        // strRet  = lang_log_type['SYSTEM'] + ": ";
        strRet = sprintf(lang_log_message[log_type], log_text);
      } else if (parseInt(log_type) == LT_SYSTEM_CHECKDISK) {
        // strRet  = lang_log_type['SYSTEM'] + ": ";
        strRet = sprintf(lang_log_message[log_type], log_text);
      } else if (parseInt(log_type) == LT_LOCAL_LOG_ON) {
        // strRet  = lang_logonoff_str[log_param2] + ": ";
        strRet = sprintf(lang_log_message[log_type],  log_text);
      } else if (parseInt(log_type) == LT_LOCAL_LOG_OFF) {
        // strRet  = lang_logonoff_str[log_param2] + ": ";
        strRet = sprintf(lang_log_message[log_type],  log_text);
      } else if (parseInt(log_type) == LT_REMOTE_LOG_ON) {
        // strRet  = lang_logonoff_str[log_param2] + ": ";

        var arr = log_text.split(":");
        strRet = sprintf(lang_log_message[log_type],  arr[0], arr[1]);
      } else if (parseInt(log_type) == LT_REMOTE_LOG_OFF) {
        // strRet  = lang_logonoff_str[log_param2] + ": ";

        var arr = log_text.split(":");
        strRet = sprintf(lang_log_message[log_type],  arr[0], arr[1]);
      } else if (parseInt(log_type) == LT_RECORD_SETUP_CHANGED) {
        // strRet  = lang_log_type['RECSET'] + ": ";
        strRet = sprintf(lang_recordsetup_str[log_param2], log_text);
      } else if (parseInt(log_type) == LT_SYSTEM_SETUP_CHANGED) {/*13*/
        // strRet  = lang_log_type['SYSSET'] + ": ";
        strRet = sprintf(lang_systemsetup_str[log_param2], log_text);
      } else if (parseInt(log_type) == LT_SENSOR_INPUT) {
        // strRet  = lang_log_type['SENSOR'] + ": ";
        strRet = sprintf(lang_sensor_str[log_param2], parseInt(log_param1)+1);
      } else if (parseInt(log_type) == LT_MOTION_DETECTION) {
        // strRet  = lang_log_type['MOTION'] + ": ";
        strRet = sprintf(lang_motion_str[log_param2], parseInt(log_param1)+1);
      } else if (parseInt(log_type) == LT_VIDEO_IN) {
        // strRet  = lang_log_type['VIDIN'] + ": ";
        strRet = sprintf(lang_log_message[log_type], (parseInt(log_param1)+1));
      } else if (parseInt(log_type) == LT_VIDEO_LOSS) {
        // strRet  = lang_log_type['VIDLOS'] + ": ";
        strRet = sprintf(lang_log_message[log_type], (parseInt(log_param1)+1));
      } else if (parseInt(log_type) == LT_TAMPER_EVENT) {
        var ch = parseInt(log_param1) + 1;
        // strRet  = lang_log_type['TAMPER'] + ": ";
        //strRet += sprintf(lang_log_message[log_type], ch);
        switch( parseInt(log_param2) )
        {
          case 0:
            strRet = sprintf(lang_tamperevt_str[log_param2], (parseInt(log_param1)+1));
            break;
          case 1:
            strRet = sprintf(lang_tamperevt_str[log_param2], (parseInt(log_param1)+1));
            break;
          case 2:
            strRet = sprintf(lang_tamperevt_str[log_param2], (parseInt(log_param1)+1));
            break;
        }
      } else if (parseInt(log_type) == LT_SMART_WARNING) {
        // strRet  = lang_log_type['SMART'] + ": ";
        switch ( parseInt(log_param2) ) {
          case 0:
            strRet = sprintf(lang_log_message[log_type], log_param2);
            break;
          default:
            strRet = sprintf(lang_log_message[log_type], log_param2);
        }
      } else if (parseInt(log_type) == LT_DISK_EVENT) {
        //strRet = lang_log_message[log_type] + lang_diskevt_str[log_param2] + log_text;
        // strRet  = lang_log_type['DISKEV'] + ": ";
        switch ( parseInt(log_param2) ) {
          case 0:
          case 6:
          case 7:
          case 8:
          case 9:
            strRet = lang_diskevt_str[log_param2];
            break;
          case 1:
          case 2:
          case 3:
          case 4:
          case 5:
            strRet = sprintf(lang_diskevt_str[log_param2], log_text);
            break;

          }
      } else if (parseInt(log_type) == LT_HDD_FULL) {
        //strRet = lang_log_message[log_type] + lang_device_str[log_param1] + " " + lang_storage;
        // strRet  = lang_log_type['DISKFU'] + ": ";
        strRet = sprintf(lang_log_message[log_type], lang_device_str[log_param1]);
      } else if (parseInt(log_type) == LT_HDD_OW) {
        //strRet = lang_log_message[log_type] + lang_device_str[log_param1] + " " + lang_storage;
        // strRet  = lang_log_type['DISKOW'] + ": ";
        strRet = sprintf(lang_log_message[log_type], lang_device_str[log_param1]);
      } else if (parseInt(log_type) == LT_RECORD_STARTED) {
        //strRet = lang_rectype_str[log_param2] + " " + lang_log_message[log_type] + (parseInt(log_param1)+1);
        // strRet  = lang_log_type['RECSTA'] + ": ";
        strRet = sprintf(lang_recstart_str[log_param2], (parseInt(log_param1)+1));
      } else if (parseInt(log_type) == LT_RECORD_STOPPED) {
        //strRet = lang_rectype_str[log_param2] + " " + lang_log_message[log_type] + (parseInt(log_param1)+1);
        // strRet  = lang_log_type['RECSTP'] + ": ";
        strRet = sprintf(lang_recstop_str[log_param2], (parseInt(log_param1)+1));
      } else if (parseInt(log_type) == LT_SYSTEM_EVENT) {
        //strRet = lang_sysevt_str[log_param2] + lang_log_message[log_type] + log_text;
        // strRet  = lang_log_type['SYSEVT'] + ": ";

        switch( parseInt(log_param2)) {
          case 0:
          case 1: // Archive Start
          case 2:
          case 3:
          case 4:
          case 5:
          case 8:
          case 10:
          case 18:
          case 20:
          case 21:
          case 22:
          case 23:
            strRet = sprintf(lang_sysevt_str[log_param2], log_text);
            break;
          case 6: // No Video not used
            break;
          case 26:
            strRet = sprintf(lang_sysevt_str[log_param2], log_text);
            break;
          case 25:
            if( infoModule.vendor == "ITX" /*ZICOM*/ ) {
              strRet = sprintf(gettextCatalog.getString('Part of the data is erased by (%s).'), log_text);
            }else{
              strRet = lang_sysevt_str[log_param2];
            }
            break;
          default:
            strRet = lang_sysevt_str[log_param2];
        }
      } else if (parseInt(log_type) == LT_SYSTEM_DEBUG) {
        strRet = log_text;
      } else if (parseInt(log_type) == LT_SYSTEM_POS) {
        // strRet  = "POS : ";
        strRet = log_text;
      } else if (parseInt(log_type) == LT_NETWORK_EVENT) { /* IPX */
        // strRet  = lang_log_type['NETEVT'] + ": ";

        switch( parseInt(log_param2)) {
          case 4:
          case 5:
          case 6:
          case 7:
            strRet = sprintf(lang_log_netevt_str[log_param2], (parseInt(log_param1)+1));
            //strRet += sprintf(lang_log_netevt_str[log_type], (parseInt(log_param1)+1));
            break;
          case 8:
          case 9:
          case 10:
          case 11:
            strRet = sprintf(lang_log_netevt_str[log_param2], log_text);
            //strRet += sprintf(lang_log_netevt_str[log_type], log_text);
            break;
          case 20:
            var arr = log_text.split(":");
            strRet = sprintf(lang_log_netevt_str[log_param2],  arr[0], arr[1]);
          case 21:
            var arr = log_text.split(",");
            strRet = sprintf(lang_log_netevt_str[log_param2],  (parseInt(arr[0]) + 1), arr[1]);
            break;
          case 24:
          case 25:
            var arr = log_text.split(",");
            strRet = sprintf(lang_log_netevt_str[log_param2],  (parseInt(arr[0]) + 1), arr[1]);
            break;
          default:
            strRet = lang_log_netevt_str[log_param2];
            //strRet += lang_log_netevt_str[log_type];
        }
      } else if (parseInt(log_type) == LT_IPCAM) { /* IPX */
        //strRet = lang_log_ipcam_str[log_param2] + (parseInt(log_param1)+1);
        // strRet  = lang_log_type['IPCAM'] + ": ";
        strRet = sprintf(lang_log_ipcam_str[log_param2], (parseInt(log_param1)+1));
      } else if (parseInt(log_type) == LT_VCA_EVENT) { /* VCA */
        // strRet  = lang_log_type['VCA'] + ": ";
        strRet = sprintf(lang_log_vca_str[0], (parseInt(log_param1)+1),lang_vcaMsg(log_text));

      } else if (parseInt(log_type) == LT_DVA_EVENT) { /* DVA */
        // strRet  = lang_log_type['DVA'] + ": ";
        strRet = sprintf(lang_log_dva_str[0], lang_dvaMsg(log_text), parseInt(log_param1), parseInt(log_param2)+1);
      } else {
        strRet = lang_log_errMsg;
      }

      return strRet;
    }

    // UPNP
    languageModule.upnp_errorCode = function(err, flag) {
      var msg = "";

      switch(err) {
      case 101:
        if (flag == true) {
          msg = gettextCatalog.getString('The port has been registered successfully.');
        } else {
          msg = gettextCatalog.getString('The port has been removed successfully.');
        }
        break;
      case 102:
        msg = gettextCatalog.getString('Unknown error.');
        break;
      case 103:
        msg = gettextCatalog.getString('Unknown error.');
        break;
      case 104:
        msg = sprintf(gettextCatalog.getString('It can be failed to register as %d port have been used in other device.'), "");
        break;
      case 105:
        msg = gettextCatalog.getString('It is unable to remove the port number.');
        break;
      case 106:
        msg = gettextCatalog.getString('Unknown error.');
        break;
      case 107:
        msg = gettextCatalog.getString('NO DEVICE');
        break;
      case 108:
        msg = gettextCatalog.getString('It is invalid port number.');
        break;
      default:
        msg = sprintf(gettextCatalog.getString('The operation occured an error as a code %d.'), err);
        break;
      }

      return msg;
    }

    // DDNS
    languageModule.ddns_errorCode = function(err) {
      var DDNS2_RES_OK_GOOD = 200;
      var DDNS2_RES_BADREQUEST_ERR = 400;
      var DDNS2_RES_UNAUTHORIZED_ERR = 401;
      var DDNS2_RES_NOTFOUND_ERR = 404;
      var DDNS2_RES_NOTACCEPT_MSG_ERR = 406;
      var DDNS2_RES_HOST_CONFLICT_ERR = 409;
      var DDNS2_RES_INTERNEL_SERVER_ERR = 500;
      var DDNS2_RES_SOCKET_CREATE_ERR = 501;
      var DDNS2_RES_SERVER_CONNECT_ERR = 502;
      var DDNS2_RES_DATA_SEND_ERR = 503;
      var DDNS2_RES_DATA_SEND_NOT_REQUEST_ERR = 504;
      var DDNS2_RES_RECV_ERR = 505;
      var DDNS2_RES_RECV_IP_ERR = 506;
      var DDNS2_RES_GET_DNSHOST_ERR = 550;
      var S1_DDNS_ERR_NETORK = 600;
      var S1_DDNS_ERR_EXTERN_IP = 601;
      var S1_DDNS_ERR_UPDATE = 602;
      var S1_DDNS_STOP = 603;
      var DDNS2_RES_OK_GOOD = 200;
      var FUJIKODNS_RES_OK = 1;

      var msg = "";

      switch (err) {
        case DDNS2_RES_OK_GOOD:
        case FUJIKODNS_RES_OK :
          msg = sprintf(gettextCatalog.getString("It has been registered successfully."));
        break;
        case DDNS2_RES_NOTFOUND_ERR:
          msg = sprintf(gettextCatalog.getString("It's an invalid URL."));
        break;
        case DDNS2_RES_NOTACCEPT_MSG_ERR:
          msg = sprintf(gettextCatalog.getString("It's an invalid owner name."));
        break;
        case DDNS2_RES_HOST_CONFLICT_ERR:
          msg = sprintf(gettextCatalog.getString("The host name is conflicted."));
        break;
        case DDNS2_RES_BADREQUEST_ERR:
          msg = sprintf(gettextCatalog.getString("Already Registered"));
        break;
        default:
          msg = sprintf(gettextCatalog.getString("The operation occured an error as a code %d."), err);
        break;
      }
      return msg;
    }

    return languageModule;
    }).run(function(languageModule, cookieModule, infoModule) {


    });
