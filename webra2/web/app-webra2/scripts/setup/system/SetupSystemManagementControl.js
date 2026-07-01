'use strict';

angular.module('webra.setup.system.management', [
    'ngFileUpload',
    'webra.module.http'
  ])
  .controller('SetupSystemManagementCtrl', function ($rootScope, $scope, $modal, $log, httpModule, noticeModal, loginModule, infoModule,validateModule, languageModule) {
    $scope.isFirmwareUpdateProgressing=false;

    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });



    $scope.initController = function(data) {
      //console.log("init View Controller - System Management");
      $scope.isDayou = ( infoModule.vendor == "DAYOU" );
      $scope.is_disable_poe_power_limit = infoModule.getFixedPoePowerLimit() || infoModule.getNotSupportPoeCheck();
      $scope.pageInit($scope.data);
      httpModule.get("/cgi-bin/webra.fcgi?system/management/fw_mntinfo")
      .then(function(result){
        infoModule.setMntInfo(result.data.data.mntinfo);
        
        $scope.showFileuploadUpgrade = ( result.data.data.mntinfo.status == 1 );  
      }, function(){
        console.log("fail getting mount info");
      });

      $scope.isFirmwareUpdateProgressing=false;
    };

    var zeroPad = function(nr,base){
      var  len = (String(base).length - String(nr).length)+1;
      return len > 0? new Array(len).join('0')+nr : nr;
    };

    $scope.isSupportFixedPowerLimit = function(){
      return infoModule.getFixedPoePowerLimit();
    }

    var get_currenttime = function() {
      var now = new Date();
      var currenttime = now.getFullYear()
                      + zeroPad(parseInt(now.getMonth()+1),10)
                      + zeroPad(now.getDate() , 10)
                      + "_"
                      + zeroPad(now.getHours() , 10)
                      + zeroPad(now.getMinutes() , 10)
                      + zeroPad(now.getSeconds() , 10);

      return currenttime;
    };

    var init_modal = function(url, ctrl, size) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : false,
        resolve: {
          items: function () {
            return $scope.items;
          }
        }
      });

      return modalInstance;
    };

    var _sysdata_save = function(){
      loginModule.lockAutoLogout();
      var sysdb_url = "/cgi-bin/webra.fcgi?system/management/get_sysdb?filename=system_data_" + get_currenttime() + ".ndb";
      window.location = sysdb_url;
    }

    var _init_modal_without_autologout_lock = function(param_template_path, param_ctrl_name){
      return init_modal(param_template_path, param_ctrl_name);
    }

    var _init_modal_with_autologout_lock = function(param_template_path, param_ctrl_name){
      loginModule.lockAutoLogout();
      return init_modal(param_template_path, param_ctrl_name);
    }

    var _convert_underscore_to_carmel = function(param_underscore){
      var split_with_underscore = [];
      var result_string = "";
      var i=0;

      if(param_underscore.indexOf("_") < 0) {return null;};

      split_with_underscore = param_underscore.split("_");

      for(i=0; i<split_with_underscore.length; i++) {
        result_string += split_with_underscore[i].charAt(0).toUpperCase()+split_with_underscore[i].slice(1);
      }

      return result_string;

    }

    var _is_not_support_ping_pong_in_this_model = function(param_model_name) {
      var result = false;

      //In IPX Series.
      param_model_name.indexOf("IPX")>=0 ?
        param_model_name.indexOf("M4")>=0 || param_model_name.indexOf("P4E")>=0
        || param_model_name.indexOf("M5")>=0 || param_model_name.indexOf("P5")>=0 ? result=true //IPX M4 is not supported ping-pong, so update is working nand-flash way.
        : result=false //Default value of IPX Series.
      //In UTM Series.
      : param_model_name.indexOf("UTM")>=0 ?
        param_model_name.indexOf("5G")>=0 ? result=true //UTM 5G is not supported ping-pong, so update is working nand-flash way.
        : result=false //Defalut value of UTM Series.
      : result = false; //Default value.

      return result;
    }

    $scope.is_support_poe_limit = function(){
      if( infoModule.vendor.indexOf("VIDECON") ){
        return $scope.is_support_poe_hub_limit();
      }else{
        return true;
      }
    }

    $scope.is_support_poe_hub_limit = function(){
      var result = true;
      infoModule.getNotSupportPoeHubLimit()==true ? result=false
        :result=true;
      return result;
    }

      $scope.modal_open = function (name) {
      var modalInstance = null;
      var modelName = infoModule.getModelName();
      var templatePath = 'view/modal/'+name+'.html';
      var defaultControllerName = _convert_underscore_to_carmel(name)+'Ctrl';

      if(_is_not_support_ping_pong_in_this_model(modelName)) {
        if(name=='fwupdate_nvr') {
          if( $scope.showFileuploadUpgrade ){
            name='fwupdate_nand_upgrade_use_fileupload';
          }else{
            name='fwupdate_nand_upgrade_use_network_url';
            var message = 
            // languageModule.getString("The file can not be uploaded because the hard disk is not connected normally.")+'\n'+
            languageModule.getString("Confirm whether the hard disk is connected and proceed the upgrade.")+'\n'+
            languageModule.getString("You can use the server upgrade method.")+'\n'+
            languageModule.getString("Do you want to continue?");

            if( !confirm(message) ){
              return false;
            }
          }
        }
      }

      

      name=='sysdata_save' ? _sysdata_save()
        //call init modal function without auto logout lock.
        : name=='syslog_create' ? modalInstance=_init_modal_without_autologout_lock('views/modal/syslog_create.html', 'SysLogCreateCtrl')
        : name=='self_diagnosis' ? modalInstance=_init_modal_without_autologout_lock('views/modal/self_diagnosis.html', 'selfDiagnosisCtrl')
        : name=='net_wizard' ? modalInstance=_init_modal_without_autologout_lock('views/modal/net_wizard.html', 'NetWizardCtrl')
        : name=='reboot' ? modalInstance=_init_modal_without_autologout_lock('views/modal/reboot.html', 'SystemRebootCtrl')
        //call init modal function with auto logout lock.
        : name=='fwupdate_nvr' ? modalInstance=_init_modal_with_autologout_lock('views/modal/fwupdate_nvr.html', 'FwUpdateNvrCtrl')
        : name=='fwupdate_nand_upgrade_use_fileupload' ? modalInstance=_init_modal_with_autologout_lock('views/modal/fwupdate_nand/fwupdate_nand_upgrade_use_fileupload.html', 'FwupdateNandUpgradeCtrl')
        : name=='fwupdate_nand_upgrade_use_network_url' ? modalInstance=_init_modal_with_autologout_lock('views/modal/fwupdate_nand/fwupdate_nand_upgrade_use_network_url.html', 'FwupdateNandUpgradeCtrl')
        : name=='fwupdate_ipcam' ? modalInstance=_init_modal_with_autologout_lock('views/modal/fwupdate_ipcam.html', 'FwUpdateIPCAMCtrl')
        : name=='factory' ? modalInstance=_init_modal_with_autologout_lock('views/modal/factory.html', 'FactoryCtrl')
        : name=='sysdata_load' ? modalInstance=_init_modal_with_autologout_lock('views/modal/sysdata_load.html', 'SysDataLoadCtrl')
        //call init modal default setting(with auto logout lock).
        : modalInstance=_init_modal_with_autologout_lock(templatePath, defaultControllerName);

      if (modalInstance != null) {
        modalInstance.result.then(function (selectedItem) {
          // $scope.selected = selectedItem;
          loginModule.unlockAutoLogout();
        }, function () {
          loginModule.unlockAutoLogout();
          $log.info('Modal dismissed at: ' + new Date());
        });
      }
    };

    $scope.syslog_load = function()
    {
      httpModule.put("system/management/get_syslog")
        .then(
          function (data) {
            //success
            //console.log(data);
            if(data.data.data.syslog.result == true)
            {
              //syslog file is exist
              var syslog_url = "/cgi-bin/webra.fcgi?system/management/get_syslog?filename=" + 'system_log_' + get_currenttime() + '.tar.gz';
              window.location = syslog_url;
              //$location.path(syslog_url);
              //$location.replace();
            }
            else
            {
              //syslog file is not exist
              noticeModal.show("INFORMATION", "It's failed to save the system data.", "sm");
            }
          },
          function (data) {
            //error
            //console.log(data);
          }
        );
    }

    $scope.scm_manager = function() {
      scmModule.regist("INFY_SYSTEM_DATA_LOAD_NOTIFY", function(data) {
        if(data.result == 0) {
          $rootScope.$broadcast('INFY_SYSTEM_DATA_LOAD_NOTIFY', true);
        } else {
          $rootScope.$broadcast('INFY_SYSTEM_DATA_LOAD_NOTIFY', false);
        }
      });

      scmModule.regist("IRET_FACTORY_DEFAULT_NOTIFY", function(data) {
        if(data.result == 0) {
          $rootScope.$broadcast('IRET_FACTORY_DEFAULT_NOTIFY', true);
        } else {
          $rootScope.$broadcast('IRET_FACTORY_DEFAULT_NOTIFY', false);
        }
      });
    };

  })
  .controller('FwupdateNandUpgradeCtrl', function ($scope, $modalInstance, items, Upload, httpModule, languageModule, infoModule, noticeModal, loginModule){

    //inner function
    var _initController = function(){
      $scope.firmwarePath = "http://";
      $scope.error_occured_because_str =  "Not connected to the network.";
      $scope.isFirmwareUpdateProgressing = false;
      $scope.showUpgradeBtn = true;

      $scope.isFileuploadEnable = ( infoModule.getMntInfo().status == 1 );
      $scope.mntpath = infoModule.getMntInfo().mntpath;


      if ( $scope.isFileuploadEnable ){
        $scope.isLowVersionIE = (browserModule.isIE() && (browserModule.getInternetExplorerVersion() < 10));        
        $scope.isFirmwareUploading = false;
        $scope.isNotFirmwareUploaded = true;

        $scope.showFileUploadStatusMsg =false;
        $scope.showFileUploadErrorMsg =false;
        $scope.showFileuploadStatus = true;
        $scope.showUpgradeBtn = false;
      }
    }

    $scope.getStyle = function(){
      return {
        width: $scope.progressbar +"%"
      }
    }

    $scope.onFileSelect = function($files) {
      $scope.selectedFile = $files[0];
    };

    $scope.send = function (param_menu) {
      $scope.disable = true;
      $scope.showFileUploadStatusMsg = true;
      $scope.msg = "Uploading firmware file...";

      //_showGuideMessageWithContent($scope.msg);

      if($scope.selectedFile !== undefined){
        $scope.isFirmwareUploading = true;
        $scope.guide_show = false;
        $scope.progressbar = 0;
        $scope.showFileUploadErrorMsg = false;
        $scope.upload = Upload.upload({
          url: '/upload', // to /tmp/webra
          method: 'POST',
          file:$scope.selectedFile,
          data : {
          },
          fileFormDataName : 'fileField1'
        }).then(
          function( res ){
          //console.log(res);
          var filename = {
            "upload" : {
              "filepath" : res.data.file0
            }
          }

          $scope.msg = "FW is uploaded successfully.";
          var filepath = res.data.file0.split("/");

          $scope.firmwarePath = $scope.mntpath + "/" + filepath[filepath.length-1];
          
          $scope.isNotFirmwareUploaded = false;
          $scope.isFirmwareUploading = false;
          
          $scope.onClickNandUpgrade();

        },function( res ) {
          $scope.showFileUploadErrorMsg = true;
          $scope.showFileUploadStatusMsg = false;
          $scope.isFirmwareUploading = false;
          $scope.disable = false;
          if( res.status == 413 ){
            $scope.errmsg = "Uploaded file size checking Error.";
            $scope.errmsg_2 = "Uploaded file size too big.";
          }else{
            $scope.errmsg = "File Upload fail!";

          }

        },function( evt ){
          $scope.progressbar = ( evt.loaded / evt.total ) * 100;
        });
      }
    };

    var _showGuideMessageWithContent = function(param_message) {
      $scope.guide_show = true;
      $scope.guide_msg = param_message;
      

      return false;
    }

    var _hideGuideMessage = function() {
      $scope.guide_show = false;
      $scope.guide_msg = "";

      return true;
    }

    var _get_current_local_ui_location = function(){
      var result = "live";

      infoModule.getStatus()===1 ? result="live"
      : infoModule.getStatus()===5 ? result="archive"
      : result="setup"

      return result;
    }

    var _error_occured_during_update = function(){
      $scope.isFirmwareUpdateProgressing=false;
      loginModule.resume_check_session();
    }

    var _error_occured_because = function(param_reason){
      loginModule.resume_check_session();
      noticeModal.show("FAIL", param_reason);
      $modalInstance.dismiss();
    }

    var _call_update_clear_api = function(){
      //inner function
      var __api_return_success = function(){
        //window.location.reload();
        loginModule.resume_check_session();
      }

      var __api_return_fail = function(){
        setTimeout(_call_update_clear_api(), 5000);
      }

      //operating
      httpModule.put("system/management/fwupgrade_nand_clear")
        .then(__api_return_success, __api_return_fail);
    }

    var _call_update_check_api = function(){

      //inner function
      var __update_is_success = function(){
        //display message or result dialog
        noticeModal.show("SUCCESS", "Upgrade Success!");
        //close dialog
        $modalInstance.dismiss();
        //call clear api
        _call_update_clear_api();
      }

      var __update_is_fail = function(){
        //display message or result dialog
        noticeModal.show("FAIL", "An error occurred while installing the firmware.\nPlease check the network cable connection and try again.\nIf this error continues to occur please contact your service center or dealer.");
        //close dialog
        $modalInstance.dismiss();
        //call clear api
        _call_update_clear_api();
      }

      var __api_return_success = function(param_result){
        var updateLog = param_result.data.log;
        var updateResult = null;
        var isUpdateResultSuccess = null;

        if(param_result.data.data == null || param_result.data.data.check == null) {
          __api_return_fail();
          return false;
        } else {
          updateResult = param_result.data.data.check.result;
        }

        if(updateLog.length>0) {
          if(console & console.log) {
            console.log("api return is success but error occured. :"+updateLog[0]);
          }

          __api_return_fail();

          return false;
        }

        // nf_util_fw_single.h - NF_FWUP_STATUS_E
        updateResult=='64' ? isUpdateResultSuccess="success"
        : updateResult=='65' ? isUpdateResultSuccess="fail"
        : updateResult=='66' ? isUpdateResultSuccess="fail"
        : updateResult=='96' ? isUpdateResultSuccess="success"
        : updateResult=='97' ? isUpdateResultSuccess="fail"
        : updateResult=='98' ? isUpdateResultSuccess="fail"
        : isUpdateResultSuccess=null;

        isUpdateResultSuccess=="success" ? __update_is_success()
        : isUpdateResultSuccess=="fail" ? __update_is_fail()
        : setTimeout(function(){
            _call_update_check_api();
          }, 2000);
      };

      var __api_return_fail = function(param_result){
        setTimeout(function(){
          _call_update_check_api();
        }, 2000);
      };

      //operating
      httpModule.put("system/management/fwupgrade_nand_check")
        .then(
          function(result){
            __api_return_success(result);
          },
          function(result){
            __api_return_fail(result);
          });
    }

    var _scm_callback_update_complete = function(return_data){
      //inner function
      var __upgrade_error_occured = function(){
        _showGuideMessageWithContent("Failed to prepare for firmware installation.\nPlease restart the device and try again.");
        _error_occured_during_update();
      }

      var __call_update_reboot_api = function(){
        _showGuideMessageWithContent("Firmware installation preparations complete.\nThe device will automatically restart and proceed with firmware installation shortly.");

        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var params = {};
        var url = "system/management/fwupgrade_nand_reboot"
        httpModule.get(url,  params);
      }

      //default value
      var updateResult = return_data.result;

      updateResult=='0' ? __call_update_reboot_api() : __upgrade_error_occured();

      //operating
     scmModule.unregist("IRET_SCM_PREPARE_FWUP_CMPL");
    }

    var _scm_callback_update_backup = function(return_data){
      //inner function
      var __backup_error_occured = function(){
        _showGuideMessageWithContent("Data backup did not run properly.\nPlease try to upgrade again.\nIf this error occurs again please reboot the device and try again.");
        $scope.disable = false;
        _error_occured_during_update();
      }

      var __call_update_start_api = function(){

        var param={
          "upgrade":{
            "urlName": $scope.firmwarePath
          }
        }

        _showGuideMessageWithContent("Preparing to install firmware. Please wait.");
        if($scope.currentFirmwareUpdatePhase=="backup") {
          $scope.currentFirmwareUpdatePhase="update"
        } else {
          return false;
        }

        httpModule.put("system/management/fwupgrade_nand_upgrade", param)
          .then(function(data){
            $scope.showFileuploadStatus = false;
            scmModule.regist("IRET_SCM_PREPARE_FWUP_CMPL", _scm_callback_update_complete);
          }, function(data) {
            _error_occured_because($scope.error_occured_because_str);
            scmModule.unregist("IRPL_SCM_CONFIRM_FWUP_BY_WEB");
          });
      }

      //default value
      var backupResult = return_data.result;

      
      
      $scope.showUpgradeBtn = ($scope.isFileuploadEnable && backupResult!='0');
      backupResult=='0' ? __call_update_start_api() : __backup_error_occured();

      scmModule.unregist("IRET_SCM_PREPARE_FWUP_DATABACKUP");

      return true;
    }

    var _scm_callback_update_validate = function(return_data){
      //inner function
      var __validate_error_occured = function(){
        _showGuideMessageWithContent("The selected firmware file could not be validated.\nPlease check the firmware file and try again.");
        $scope.disable = false;
        $scope.showFileUploadStatusMsg = false;
        $scope.progressbar = 0;
        _error_occured_during_update();
      };

      var __call_update_backup_api = function(){
        var param={
          "backup":{
            "urlName": $scope.firmwarePath
          }
        }

        _showGuideMessageWithContent("Backing up data.\nPlease do not remove any power or network cables while back-up is in progress.");

        if($scope.currentFirmwareUpdatePhase=="validate") {
          $scope.currentFirmwareUpdatePhase="backup";
          setTimeout(function(){
            _call_update_check_api();
          }, 20000);
        } else {
          return false;
        }


        httpModule.put("system/management/fwupgrade_nand_backup", param)
          .then(function(data){
            scmModule.regist("IRET_SCM_PREPARE_FWUP_DATABACKUP", _scm_callback_update_backup);
          }, function(data) {
            _error_occured_because($scope.error_occured_because_str);
            scmModule.unregist("IRPL_SCM_CONFIRM_FWUP_BY_WEB");
          });
      };

      //default value
      var validateResult = return_data.result;

      validateResult=='0' ? __call_update_backup_api() //validate success
        : __validate_error_occured();

      scmModule.unregist("IRET_SCM_PREPARE_FWUP_VALIDATE");


      return true;
    }

    var _scm_callback_update_prepare = function(return_data){
      //inner function
      var __call_update_verify_api = function(){
        var param={
          "validate":{
            "urlName": $scope.firmwarePath
          }
        }

        _showGuideMessageWithContent("Validating the selected firmware file.\nPlease wait.");
        if($scope.currentFirmwareUpdatePhase=="prepare") {
          $scope.currentFirmwareUpdatePhase="validate";
        } else {
          return false;
        }

        httpModule.put("system/management/fwupgrade_nand_validate", param)
          .then(function(data){
            scmModule.regist("IRET_SCM_PREPARE_FWUP_VALIDATE", _scm_callback_update_validate);
          }, function(data) {
            _error_occured_because($scope.error_occured_because_str);
            scmModule.unregist("IRPL_SCM_CONFIRM_FWUP_BY_WEB");
          });

        return true;
      };

      var __call_update_open_api = function(){
        httpModule.put("system/management/fwupgrade_nand_open")
          .then(function(data){
            __call_update_verify_api();
          }, function(data) {
            _error_occured_because($scope.error_occured_because_str);
            scmModule.unregist("IRPL_SCM_CONFIRM_FWUP_BY_WEB");
          });
        return true;
      };

      var __canceled_by_local_administrator = function(){
        _showGuideMessageWithContent("Firmware upgrade process cancelled by Local Administrator.");
        _error_occured_during_update();
        return false;
      }

      //setting default value
      var prepareResult = return_data.result;
      var result = true;

      $scope.showUpgradeBtn = ($scope.isFileuploadEnable && prepareResult=='-1');

      prepareResult=='-1' ? result=_showGuideMessageWithContent("NVR setup is being configured by local administrator.!")
      : prepareResult=='1' ? __call_update_open_api()
      : result=__canceled_by_local_administrator();

      return result;
    }

    //initializing
    _initController();

    //function for UI Control
    $scope.onClickNandUpgrade = function(){
      var _now_local_ui_is_working_on = _get_current_local_ui_location();

      

      _now_local_ui_is_working_on==="live" ? _hideGuideMessage()
      : _now_local_ui_is_working_on==="archive" ? _showGuideMessageWithContent("NVR Archiving is being configured by local administrator.!")
      : _showGuideMessageWithContent("NVR setup is being configured by local administrator.!");
     
      $scope.showUpgradeBtn = ($scope.isFileuploadEnable && ( _now_local_ui_is_working_on!="live"  ));
      
      //error exception
      if($scope.guide_show){
        return false;
      }

      //start nand-flash firmware update.
      $scope.isFirmwareUpdateProgressing=true;
      loginModule.pause_check_session();

      $scope.currentFirmwareUpdatePhase="prepare";

      httpModule.put("system/management/fwupgrade_nand_prepare")
        .then(function(data){
          scmModule.regist("IRPL_SCM_CONFIRM_FWUP_BY_WEB", _scm_callback_update_prepare);
          _showGuideMessageWithContent("Checking device status for firmware upgrade.\nPlease wait.");
        }, function(data){
          loginModule.resume_check_session();
          noticeModal.show("FAIL",$scope.error_occured_because_str);
          $modalInstance.dismiss();
          scmModule.unregist("IRPL_SCM_CONFIRM_FWUP_BY_WEB", _scm_callback_update_prepare);
        });

    }

    $scope.ok = function () {
      $modalInstance.close();
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };

  })
  .controller('FwUpdateNvrCtrl', function ($scope, $modalInstance, items, Upload, httpModule, languageModule) {
    var changeNoticeMsg = function(param_msg)
    {
      $scope.flag_warning = false;
      $scope.flag_notice = true;
      $scope.flag_confrim_fwupgrade = false;

      $scope.msg = param_msg;
    }

    var changeWarningMsg = function(param_msg)
    {
      $scope.flag_warning = true;
      $scope.flag_notice = false;

      $scope.msg = param_msg;
    }

    $scope.$on('logout:success', function(event, data){
      $modalInstance.dismiss('close');
    });

    var endInterval = function()
    {
      if($scope.interval_verifying != null)
      {
        clearInterval($scope.interval_verifying);
        $scope.interval_verifying = null;
      }

      if($scope.interval_upgrading != null)
      {
        clearInterval($scope.interval_upgrading);
        $scope.interval_upgrading = null;
      }
    }

    //init start
    $scope.fileurl = "http://";
    $scope.flag_warning = false;
    $scope.flag_notice = false;
    $scope.flag_confrim_fwupgrade = false;
    $scope.flag_upgrade_progress = false;
    $scope.flag_verifying = false;

    $scope.btn_cancel_lock = false;
    $scope.btn_upgrade_lock = true;


    $scope.interval_verifying = null;

    changeNoticeMsg(languageModule.getString("Verifed 'F/W Location' field is required."));


    //init end
    var verify = function()
    {
      var timestamp = new Date().getTime();

      var param = {
        "path": {
          "fileurl": $scope.fileurl
        }
      }

      changeNoticeMsg(languageModule.getString("Verifying."));
      $scope.flag_verifying = true;

      httpModule.post("system/management/fwupdate_verify" + "?" + timestamp, param)
        .success(function(result){
          $scope.flag_verifying = false;
          if(result.status == 200)
          {
            //success
            if(result.data.path.result >= 0 && result.data.path.result <= 100)
            {
              changeWarningMsg("Verify Fail!");
            }
            else
            {
              clearInterval($scope.interval_verifying);
              $scope.interval_verifying = null;

              switch(result.data.path.result)
              {
                case 200:
                  changeNoticeMsg(languageModule.getString("Verify Success!"));
                  $scope.btn_upgrade_lock = false;
                  $scope.currentVersion = result.data.path.currentVersion;
                  $scope.targetVersion = result.data.path.targetVersion;
                break;
                case 300:
                  changeWarningMsg("Verify Fail!");
                break;
                case 301:
                  changeWarningMsg("There is No File in URL!");
                break;
                case 302:
                  changeWarningMsg("Network request Fail!");
                break;
                case 303:
                  setTimeout(function(){changeWarningMsg("F/W is Invalid!");}, 500);
                break;
                case 400:
                  changeWarningMsg("Verifing by another user!");
                break;
              }
            }
          }
          else
          {
            //fail
            changeWarningMsg("Network request Fail!");
          }
        });
    }

    var restartCount = function(remain, result)
    {
      var sec = remain / 1000;
      remain -= 1000;

      if(sec != 0)
      {
        if(result)
        {
          changeNoticeMsg(languageModule.getString("Upgrade Success!")+" "+languageModule.getString("NVR restarting.. remain")+" "+sec);
          setTimeout(function(){restartCount(remain, result)}, 1000);
        }
        else
        {
          changeWarningMsg(languageModule.getString("F/W Upgrade error.")+" "+languageModule.getString("NVR restarting.. remain")+" "+sec);
          setTimeout(function(){restartCount(remain, result)}, 1000);
        }
      }
      else
      {
        if(result)
        {
          changeNoticeMsg(languageModule.getString("Upgrade Success!")+" "+languageModule.getString("F/W upgrade finished."));
          $scope.btn_cancel_lock = false;
        }
        else
        {
          changeWarningMsg(languageModule.getString("F/W Upgrade error.")+" "+languageModule.getString("F/W upgrade finished."));
          $scope.btn_cancel_lock = false;
        }
      }
    }

    var fwupgrade = function()
    {
      var timestamp = new Date().getTime();

      var param = {
        "path": {
          "fileurl": $scope.fileurl
        }
      }

      httpModule.post("system/management/fwupdate_nvr"+"?"+timestamp, param)
        .success(function(result){
          if(result.status == 200)
          {
            switch(parseInt(result.data.path.result))
            {
              case 200:
                //upgrade complete.
                clearInterval($scope.interval_upgrading);
                $scope.interval_upgrading = null;

                $scope.value_progress = 100;
                changeNoticeMsg(languageModule.getString("Upgrade Success!"));

                setTimeout(function(){
                  changeNoticeMsg(languageModule.getString("Upgrade Success!")+" "+languageModule.getString("NVR will be restart.."));
                  restartCount(180000, true);
                }, 3000);
                //reboot.
              break;
              case 300:
                //request upgrade.
                changeNoticeMsg(languageModule.getString("Requesting upgrade"));
                $scope.btn_cancel_lock = true;
                $scope.btn_upgrade_lock = true;
              break;
              case 301:
                //fw upgrading....
                changeNoticeMsg(languageModule.getString("F/W Upgrading."));
                $scope.btn_cancel_lock = true;
                $scope.btn_upgrade_lock = true;
              break;
              case 302:
                //fw applied.
                changeNoticeMsg(languageModule.getString("F/W Update Applied."));
                $scope.btn_cancel_lock = true;
                $scope.btn_upgrade_lock = true;
              break;
              case 400:
                //device is not in live.
                clearInterval($scope.interval_upgrading);
                $scope.interval_upgrading = null;

                changeWarningMsg(languageModule.getString("NVR is not live mode."));
                $scope.btn_cancel_lock = false;
              break;
              case 401:
                //fw reject.
                clearInterval($scope.interval_upgrading);
                $scope.interval_upgrading = null;

                changeWarningMsg(languageModule.getString("F/W Upgrade rejected."));
                $scope.btn_cancel_lock = false;
              break;
              case 402:
                //fw upgrade error.
                clearInterval($scope.interval_upgrading);
                $scope.interval_upgrading = null;

                setTimeout(function(){
                  restartCount(180000, false);
                  changeWarningMsg(languageModule.getString("F/W Upgrade error."));
                  //$scope.btn_cancel_lock = false;
                }, 3000)
              break;
              case 404:
                //fw upgrade err 7.
                clearInterval($scope.interval_upgrading);
                $scope.interval_upgrading = null;

                changeWarningMsg(languageModule.getString("Upgrading by another user!"));
                $scope.btn_cancel_lock = false;
              break;
              default:
                //progressing...
                if(result.data.path.result > 0 && result.data.path.result <= 100)
                {
                  //upgrading...
                  $scope.value_progress = parseInt(result.data.path.result, 10);
                  changeNoticeMsg(languageModule.getString("F/W Upgrading.")+" ["+$scope.value_progress+"%]");
                }
              break;
            }
        }
        else  //error
        {
        }
      });
    }

    $scope.onSuccess = function(res) {
      /*$scope.msg = "Upload�??�료?��??�니?? ?�스?�에 ?�용중이???�시�?기다?�주??��??";
      $scope.disable = true;
      $scope.btn_lock = true;*/
    };

    $scope.onError = function(res) {
    };

    $scope.onFileSelect = function($files) {
      $scope.selectedFile = $files[0];
    };

    $scope.send = function (param_menu) {
      if($scope.selectedFile !== undefined){



        /*$scope.upload = Upload.upload({
          url: '/upload',
          method: 'POST',
          file:$scope.selectedFile,
          //data ?�성?�로 별도???�이?��? 보냄.
          data : {
          },
          fileFormDataName : 'fileField1',
        }).success(function(res, status, headers, config) {
          //console.log(res);
          var filename = {
            "upload" : {
              "filepath" : res.file0
            }
          }
          httpModule.put("system/management/set_sysdb", filename)
            .then($scope.onSuccess, $scope.onError);

        }).error(function(data) {
          //console.log("failed upload.")
        });*/
      }
    };


    $scope.$on('IRET_FWUP_CMPL', function(event, data) {
      if(data) {
        $scope.msg = "SUCCESS";
        $scope.btn_lock = false;
        //console.log("?�공");
      } else {
        $scope.msg = "FAIL";
        $scope.btn_lock = false;
        //console.log("Fail");
      }
    });

    $scope.ok = function () {
      $modalInstance.close();
    };

    $scope.onClickVerify = function()
    {
      changeNoticeMsg("Verifying.");
      $scope.flag_verifying = true;
      if($scope.interval_verifying == null)
      {
        $scope.interval_verifying = setInterval(
          function()
          {
            verify();
          }, 1000);
      }
    }

    $scope.onClickUpgrade = function()
    {
      $scope.flag_confrim_fwupgrade = true;
      $scope.flag_warning = false;
      $scope.flag_notice = false;
    }

    $scope.onclickUpgradeConfrim = function()
    {
      $scope.flag_upgrade_progress = true;
      $scope.flag_confrim_fwupgrade = false;
      $scope.btn_upgrade_lock = true;
      $scope.btn_cancel_lock = true;

      $scope.interval_upgrading = setInterval(function()
      {
        fwupgrade();
      }, 1000);
    }

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  })


  .controller('FwUpdateIPCAMCtrl', function ($scope, $modalInstance, items) {
    $scope.ok = function () {
      $modalInstance.close();
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  })


  .controller('FactoryCtrl', function ($scope, $rootScope, $modalInstance, items, httpModule, infoModule, browserModule, loginModule) {
    $scope.msg = "All configurations are initialized.\nDo you want to continue?";
    if(browserModule.getInternetExplorerVersion() <= 8) {
      $scope.msg = "All configurations are initialized. Do you want to continue?";
    }
    $scope.start_btn_status = false;
    $scope.close_btn_status = false;

    $scope.$on('logout:success', function(event, data){
      $modalInstance.dismiss('close');
      // $location.url("/login");
      window.location.reload();
    });

    $scope.$on('IRET_FACTORY_DEFAULT_NOTIFY', function(event, data) {
      if(data) {
        $scope.msg = "SUCCESS";
        $scope.start_btn_status = false;
        $scope.close_btn_status = false;
        // setTimeout(function(){
        //   window.location.reload();
        // }, 10000);
        loginModule.logoutRequest();
      } else {
        $scope.msg = "FAIL";
        $scope.start_btn_status = false;
        $scope.close_btn_status = false;
      }

      $modalInstance.close();
    });

    $scope.onSuccess = function(data) {
      // timeout
      setTimeout(function(){
        // window.location.reload();
        loginModule.logoutRequest();
      }, 15000);
    };

    $scope.onError = function(data) {
    };

    var zeroPad = function(nr,base){
      var  len = (String(base).length - String(nr).length)+1;
      return len > 0? new Array(len).join('0')+nr : nr;
    };

    $scope.get_nand_log = function() {
      var filename = "";
      var now = new Date();
      var filename = "nandlog_" + now.getFullYear()
                                + zeroPad(parseInt(now.getMonth()+1),10)
                                + zeroPad(now.getDate() , 10)
                                + "_"
                                + zeroPad(now.getHours() , 10)
                                + zeroPad(now.getMinutes() , 10)
                                + zeroPad(now.getSeconds() , 10)
                                + ".log";
      window.location = '/cgi-bin/webra.fcgi?system/management/get_nandlog?filename=' + filename;
    }

    $scope.start = function () {
      if(infoModule.getStatus() == 1) {
        $scope.msg = "During restoring factory default, recording is stopped.\nPlease wait...";
        if(browserModule.getInternetExplorerVersion() <= 8) {
          $scope.msg = "During restoring factory default, recording is stopped. Please wait...";
        }
        $scope.start_btn_status = true;
        $scope.close_btn_status = true;

        var param = {};
        httpModule.put("system/management/factory", param)
          .then($scope.onSuccess, $scope.onError);
      } else if(infoModule.getStatus() === 5 || infoModule.getStatus() === 3 || infoModule.getStatus() === 4) {
        $scope.msg = "DVR is not live mode.";
        $scope.start_btn_status = true;
      } else {
        $scope.msg = "NVR setup is being configured by local administrator.!";
        $scope.start_btn_status = true;
      }
    };

    $scope.close = function () {
      $modalInstance.dismiss('cancel');
    };
  })


  .controller('SysDataSaveCtrl', function ($scope, $modalInstance, items) {
    $scope.ok = function () {
      $modalInstance.close();
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  })

  .controller('SysLogCreateCtrl', function ($scope, $modalInstance, httpModule, infoModule){
    $scope.disabled_ok_btn = false;
    if( infoModule.vendor == "DAYOU" ){
     $scope.modal_text = "Please note that the ANALYSIS LOG will include all device information including e-mail addresses, log information, etc.\nDo you want to continue?";
    }else{
      $scope.modal_text = 'Please note that the SYSTEM LOG will include all device information including e-mail addresses, log information, etc.\nDo you want to continue?';
    }


    $scope.onSuccess = function(data)
    {
      if(data.data.data.syslog.result == true)
      {
        //logfile create success
        $modalInstance.dismiss('cancel');
      }
      else
      {
        $scope.modal_text = 'FAIL';
        $scope.disabled_ok_btn = false;
      }
    };

    $scope.onError = function(data)
    {
      $scope.modal_text = 'FAIL';
      $scope.disabled_ok_btn = false;
    };

    $scope.ok = function () {
      $scope.disabled_ok_btn = true;
      httpModule.put('system/management/create_syslog')
      .then($scope.onSuccess, $scope.onError);
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  })

  .controller('SysDataLoadCtrl', function ($scope, $modalInstance, items, Upload, httpModule, languageModule, browserModule, infoModule) {
    $scope.disable = false;
    $scope.btn_lock = false;

    $scope.isLowVersionIE = (browserModule.isIE() && (browserModule.getInternetExplorerVersion() < 10));

    $scope.onSuccess = function(res) {
      $scope.msg = "Loading Data..";

      $scope.disable = true;
      $scope.btn_lock = true;
    };

    $scope.$on('INFY_SYSTEM_DATA_LOAD_NOTIFY', function(event, data) {
      if(data) {
        $scope.msg = "SUCCESS";
        $scope.btn_lock = false;
        //console.log("?�공");
      } else {
        $scope.msg = "FAIL";
        $scope.btn_lock = false;
        //console.log("Fail");
      }
    });

    $scope.onError = function(res) {
    };

    $scope.onFileSelect = function($files) {
      $scope.selectedFile = $files[0];
    };

    $scope.send = function () {
      if($scope.selectedFile !== undefined && infoModule.getStatus() === 1){
        $scope.upload = Upload.upload({
          url: '/upload',
          method: 'POST',
          file:$scope.selectedFile,
          //data ?�성?�로 별도???�이?��? 보냄.
          data : {
          },
          fileFormDataName : 'fileField1'
        }).success(function(res, status, headers, config) {
          //console.log(res);
          var filename = {
            "upload" : {
              "filepath" : res.file0
            }
          }
          httpModule.put("system/management/set_sysdb", filename)
            .then($scope.onSuccess, $scope.onError);

        }).error(function(data) {
          //console.log("failed upload.")
        });
      } else {
        if(infoModule.getStatus() === 5 || infoModule.getStatus() === 3 || infoModule.getStatus() === 4){
          $scope.msg = "DVR is not live mode.";
          $scope.disable = true;
        } else {
          $scope.msg = "NVR setup is being configured by local administrator.!";
          $scope.disable = true;
        }
      }
    };

    $scope.ok = function () {
      $modalInstance.close();
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  })


  .controller('SelfDiagnosisCtrl', function ($scope, $modalInstance, items) {
    $scope.ok = function () {
      $modalInstance.close();
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  })


  .controller('NetWizardCtrl', function ($scope, $modalInstance, items) {
    $scope.ok = function () {
      $modalInstance.close();
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };
  })

  .controller('SystemRebootCtrl', function ($scope, $modalInstance, items, httpModule, infoModule, loginModule, confirmModal) {
    $scope.alert_msg  = "";
    $scope.alert_show = false;
    $scope.goodtogo = false;
    $scope.value_progress = 0;
    

    $scope.ok = function () {
      get_pass();
    };

    $scope.cancel = function () {
      $modalInstance.dismiss('cancel');
    };

    var get_pass = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;

      var params = {
        "check_pass":{
          "passwd":$scope.old_passwd
        }
      }

      if(loginModule.pageAuthCheck('SHUTDOWN') == 0) {
        httpModule.post("check_pass" + "?" + timestamp + rand,  params)
          .then(getPassSuccess, getPassFail);
      } else {
        $scope.alert_msg = "No Permission!";
        $scope.alert_show = true;
      }
    };

    var getPassSuccess = function(data) {
      var correct = data.data.data._session.correct;
      if(correct == true) {
        $scope.alert_show = false;
        $scope.alert_msg = "";
        confirmModal
          .show('The System will be reboot.Do you want to contienue?')
          .then(function() {
              $scope.goodtogo = true;

              if(infoModule.getStatus() === 1) {
                // httpModule.get(url + "?" + timestamp + rand,  params)
                //   .then(systemRebootSuccess, systemRebootFail);
                systemReboot();
                setTimeout(function(){
                  $scope.progress_counting(0);
                }, 9000);

              } else if(infoModule.getStatus() === 5){
                $scope.alert_show = true;
                $scope.alert_msg = "NVR Archiving is being configured by local administrator.!";
                $scope.goodtogo=false;
              } else {
                $scope.alert_show = true;
                $scope.alert_msg = "NVR setup is being configured by local administrator.!";
                $scope.goodtogo=false;
              }
          }, function() {

          })
      } else {
        $scope.alert_show = true;
        $scope.alert_msg = "Please input valid password.";
      }
    };

    $scope.progress_counting = function(rate) {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var params = {};

      if(rate == 100){
        window.location.reload();
      }else {
        setTimeout(function(){
             httpModule.get("/info/info.js")
             .then(function(result){
                  var arr = result.data.split(";");
                  for(var i = 0; i < arr.length; i++){
                    var tmp = arr[i].split("=");
                    if(tmp[0].indexOf("INFO_DVRREADY") != -1){
                      if(tmp[1].indexOf("2") != -1){
                        $scope.value_progress = 100;
                        setTimeout(function(){
                            window.location.reload();
                            }, 2000);
                      }
                    }
                  }
                 }, function(){

                 });
            $scope.value_progress = rate;
            $scope.progress_counting(rate + 1);
        }, 3000);
      }
    }

    var getPassFail = function(data) {
      if(data.status == 505) {
        $scope.alert_show = true;
        $scope.alert_msg = "Please Enter A Password.";
      } else if(data.status == 401) {
        $scope.alert_show = true;
        $scope.alert_msg = "No Permission!";
        setTimeout(function(){
          $modalInstance.dismiss('cancel');
        },1000);
      }
    };

    var systemReboot = function() {
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var params = {};

      var url = "/cgi-bin/webra.fcgi?system/management/reboot"
      if(infoModule.getStatus() === 1) {
        httpModule.get(url + "?" + timestamp + rand,  params)
          .then(systemRebootSuccess, systemRebootFail);
      } else if(infoModule.getStatus() === 5){
        $scope.alert_show = true;
        $scope.alert_msg = "NVR Archiving is being configured by local administrator.!";
      } else {
        $scope.alert_show = true;
        $scope.alert_msg = "NVR setup is being configured by local administrator.!";
      }

    };

    var systemRebootSuccess = function(data) {
      $scope.alert_show = true;
      $scope.alert_msg = "This system will reboot.";
      //console.log(data);
    };

    var systemRebootFail = function(data) {

    };

  });
