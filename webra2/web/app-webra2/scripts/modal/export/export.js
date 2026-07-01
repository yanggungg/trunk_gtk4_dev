'use strict';

/*
 * queryInfo : parameter from caller
 * queryInfo.arch_id needed.
 * queryInfo.arch_type optional NF_ARCH_TYPE_AVI
 */

angular.module('webra.modal.export', [
    'webra.module.scm',
    'webra.module.browser',
    'webra.modal.notice',
    'webra.modal.wait'
  ])
  .constant('exportContant', {
    ARCH_TYPE: {
      ARCH_TYPE_SNAP: 0,
      ARCH_TYPE_AVI: 1,
      ARCH_TYPE_RAW: 2
    }
  })
  .controller('modalExportCtrl',
    function($scope, $rootScope, $modalInstance, $http, httpModule, loginModule, queryInfo, deviceInfo, noticeModal, waitModal, scmModule, exportContant, languageModule, browserModule, validateModule, infoModule) {
      $scope.mediaList = [];
      $scope.formatList = [
        {id: 0, title: 'AVI'},
        {id: 1, title: 'RAW'}
      ];
      $scope.deviceName = null;
      $scope.dataFormat = 0;
      $scope.tag = '';
      $scope.memo = '';
      $scope.disableTagAndMemo = false;
      $scope.progress = 0;
      $scope.progressType = 'info';
      $scope.progressText = '';
      $scope.password = "";
      $scope.password_confirm = "";

      $scope.status = 'none';
      $scope.eventHandler = null;

      //inner values
      var _formatlist = {
        formatlist_for_activex: [
          {id: 0, title: 'AVI'}
        ],
        formatlist_for_local: [
          {id: 0, title: 'AVI'},
          {id: 1, title: 'RAW'},
          {id: 2, title: 'RAW(ENCRYPT)'}
        ]
      }

      $scope.$on('$locationChangeStart', function() {
        // scmModule.unregist('IRET_SCM_TST_FTP');
      });

      $scope.callback_mediadevice_change = function(){
        // //'RAW' option disappear from formatlist when user selected PC platform. Activex is not support 'RAW' format option.
        // $scope.deviceName.title == "PC" ? $scope.formatList=_formatlist.formatlist_for_activex
        //   : $scope.formatList=_formatlist.formatlist_for_local;

        // //initializing 'format list' option to first item in list.
        // $scope.dataFormat=$scope.formatList[0].id;
        // return true;
        deviceInfo.title == "PC" ? $scope.formatList=_formatlist.formatlist_for_activex
          : $scope.formatList=_formatlist.formatlist_for_local;

        //initializing 'format list' option to first item in list.
        $scope.dataFormat=$scope.formatList[0].id;

        return true;
      }

      $scope.callback_format_change = function(){
        //init password form

        $scope.password = "";
        $scope.password_confirm = "";

        return true;
      }

      $scope.init = function() {
        //console.log('init');
        // if(browserModule.isIE() == true){
        //   $scope.mediaList['PC'] = {
        //     id: 'pc',
        //     title: 'PC'
        //   }
        //   $scope.deviceName = $scope.mediaList['PC'];
        //   $scope.formatList = _formatlist.formatlist_for_activex;
        // } else {
        //   $scope.deviceName = $scope.mediaList['PC'];
        // }

        if(deviceInfo.title == 'PC') {
            $scope.formatList = _formatlist.formatlist_for_activex;
          } else {
            $scope.formatList=_formatlist.formatlist_for_local;
        }
        loginModule.lockAutoLogout();
        // $scope.refreshDeviceList();
        _scmMsgUnRegist();
        _scmMsgRegist();

        $scope.progressText = languageModule.getString('PROGRESS');

        if (queryInfo.dataFormat) {
          $scope.dataFormat = queryInfo.dataFormat;
        } else {
          $scope.dataFormat = 0
        }

        if (queryInfo.tag) {
          $scope.tag = queryInfo.tag;
        }

        if (queryInfo.memo) {
          $scope.tag = queryInfo.memo;
        }

        if (queryInfo.disableTagAndMemo) {
          $scope.disableTagAndMemo = queryInfo.disableTagAndMemo;
        }

        $scope.eventHandler = $scope.$on('burn:progress', function(event, param_progressInfo) {
          $scope.progressText = param_progressInfo.progressText;
          $scope.progressType = param_progressInfo.progressType;
          $scope.progress = param_progressInfo.progress;
          $scope.status = param_progressInfo.status;
        })
      };

      ////////////////////////////////////////////////////////////////////////////
      var _scmMsgRegist = function() {
        // scmModule.regist('INFY_MEDIA_STATUS_CHANGED', _scmCallbackMediaStatusChanged);
        scmModule.regist('INFY_BURN_ERASING', _scmCallbackBurnErasing);
        scmModule.regist('INFY_BURN_EXTRACTING', _scmCallbackBurnExtracting);
        scmModule.regist('INFY_BURN_PROG', _scmCallbackBurnProg);
        scmModule.regist('INFY_BURN_ERROR', _scmCallbackBurnError);
        scmModule.regist('INFY_BURN_SUCCESS', _scmCallbackBurnSuccess);
        scmModule.regist('INFY_BURN_CANCEL', _scmCallbackBurnCancel);
        // scmModule.regist('IRET_SCM_TST_FTP', _connectionTestResult);
      };

      var _scmMsgUnRegist = function() {
        // scmModule.unregist('INFY_MEDIA_STATUS_CHANGED', _scmCallbackMediaStatusChanged);
        scmModule.unregist('INFY_BURN_ERASING', _scmCallbackBurnErasing);
        scmModule.unregist('INFY_BURN_EXTRACTING', _scmCallbackBurnExtracting);
        scmModule.unregist('INFY_BURN_PROG', _scmCallbackBurnProg);
        scmModule.unregist('INFY_BURN_ERROR', _scmCallbackBurnError);
        scmModule.unregist('INFY_BURN_SUCCESS', _scmCallbackBurnSuccess);
        scmModule.unregist('INFY_BURN_CANCEL', _scmCallbackBurnCancel);
        // scmModule.unregist('IRET_SCM_TST_FTP', _connectionTestResult);
      };

      var _scmCallbackMediaStatusChanged = function(_data) {
        $scope.refreshDeviceList();
      };

      var _scmCallbackBurnErasing = function(_data) {
        var eraseString = languageModule.getString('PROGRESS (ERASING %d %%)');
        var burnProgressInfo = {
          progressText: sprintf(eraseString, _data.data.rate),
          progressType: 'warning',
          progress: _data.data.rate,
          status: 'erasing'
        }

        $rootScope.$broadcast('burn:progress', burnProgressInfo);
      };

      var _scmCallbackBurnExtracting = function(_data) {
        var extractString = languageModule.getString('PROGRESS (EXTRACTING %d %%)');
        var burnProgressInfo = {
          progressText: sprintf(extractString, _data.data.rate),
          progressType: 'info',
          progress: _data.data.rate,
          status: 'extracting'
        }

        $rootScope.$broadcast('burn:progress', burnProgressInfo);
      };

      var _scmCallbackBurnProg = function(_data) {
        var brunString = languageModule.getString('PROGRESS (BURNING %d %%)');
        var burnProgressInfo = {
          progressText: sprintf(brunString, _data.data.rate),
          progressType: 'info',
          progress: _data.data.rate,
          status: 'burning'
        };

        $rootScope.$broadcast('burn:progress', burnProgressInfo);
      };

      $scope.successModal = undefined;
      var _scmCallbackBurnSuccess = function(_data) {
        if ($scope.successModal) return;

        var brunString = languageModule.getString('PROGRESS (BURNING %d %%)');
        var burnProgressInfo = {
          progressText: sprintf(brunString, 100),
          status: 'none',
          progress: 100,
          progressType: 'success'
        }

        $rootScope.$broadcast('burn:progress', burnProgressInfo);

        var modalInstance = noticeModal.show('NOTICE', 'It has been successfully burned.', 'sm');
        modalInstance.result.then(function () {
          if (deviceInfo.id == 'pc') {
            $scope.cancel();
          } else {
            //var url = '/cgi-bin/webra.fcgi?record/archive/burning_end';
            var url = 'record/archive/burning_end';
            var data = { 'burning_end': {} };

            //$http.post(url, data)
            httpModule.post(url, data)
              .success(function(data, status, headers, config) {
                $modalInstance.dismiss();
              })
              .error(function (data, status, headers, config) {
                noticeModal.show('ERROR', 'Unknown error.', 'sm');
              });
          }
        });

      };

      $rootScope.$on('notice:dismiss', function(data) {
        $scope.eventHandler();
        $modalInstance.dismiss('cancel');
      });

      var _scmCallbackBurnCancel = function(_data) {
        //var url = '/cgi-bin/webra.fcgi?record/archive/burning_end';
        var url = 'record/archive/burning_end';
        var data = { 'burning_end': {} };

        //$http.post(url, data)
        httpModule.post(url, data)
          .success(function(data, status, headers, config) {
            waitModal.hide();
            $scope.progressText = languageModule.getString('PROGRESS');
            $scope.progressType = 'danger';
            $scope.progress = 0;
            $scope.status = 'none';
          })
          .error(function (data, status, headers, config) {
            noticeModal.show('ERROR', 'Unknown error.', 'sm');
            waitModal.hide();
            $scope.progressText = languageModule.getString('PROGRESS');
            $scope.progressType = 'danger';
            $scope.progress = 0;
            $scope.status = 'none';
          });
      };

      $scope.GetBurnErrorStringByErrorText = function(errorText) {
        var retText = "";
        switch(errorText) {
          case 'BRN_CODE_INV_COMMAND':
          case 'BRN_CODE_INV_PARAM':
          case 'BRN_CODE_FAIL':
          case 'BRN_CODE_FAIL_WRITING':
            retText = 'The burning operation occured an error.\nPlease retry.';
            break;

          case 'BRN_CODE_INV_MEDIA':
          case 'BRN_CODE_INV_DEV':
            retText = 'Can\'t write on device.\nPlease insert another device.';
            break;

          case 'BRN_CODE_NOTERASABLE_MEDIA':
            retText = "Can't erase and continue burning.\nPlease insert another device\nor change burning type.";
            break;

          case 'BRN_CODE_FULL_MEDIA':
            retText = "No space to write.\nPlease insert another device.";

          case 'BRN_CODE_NEXT_MEDIA':
            retText = 'The device is full.\nPlease insert another device.';
            break;

          case 'BRN_CODE_CANCELED':
            break;
          // destory
          case 'BRN_CODE_FTP_CONN':
            retText = "It is failed for testing of connection\nto the FTP server.";
            break;

          case 'BRN_CODE_FTP_AUTH':
            retText = "It is failed for testing of the authentication.";
            break;

          case 'BRN_CODE_FTP_FAIL':
            retText = "It is failed for testing of reading and writing.";
            break;

          case 'BRN_CODE_FAIL_MULTISESSION':
            retText = "The disk has a problem.\nPlease change or erase the disc.";
            break;

          case 'BRN_CODE_NOTSUPP_MULTISESSION':
            retText = "It's unable to support multi session media.\nPlease insert another media.";
            break;

          case 'BACKUP_STATUS_NO_FOLDER':
            retText = "There are no folders in the desired backup location."; // 폴더 없음
            break;

          case 'NETWORK_STATUS_DISCONNECT':
            retText = "NETWORK STATUS DISCONNECT"; // 네트워크 연결이 끊김.
            break;

          case 'NETWORK_STATUS_NOPLAYBACK':
            retText = "Playback cannot be performed by other users."; // 다른 사용자에 의해 Playback을 할 수 없음
            break;

          case 'NETWORK_STATUS_OVERSESSION':
            retText = "The maximum number of users are connected. Cannot connect to live view."; // 사용자가 많아서 라이브를 연결할수 없음
            break;

          case 'DISPLAY_STATUS_CHANGE':
            retText = "DISPLAY STATUS CHANGE"; // 더블 클릭으로 화면 분할이 변경될 경우.
            break;

          case 'ACCOUNT_UNAUTHORIZED':
            retText = "ACCOUNT UNAUTHORIZED"; // RSTP인증 실패
            break;

          case 'NETWORK_STATUS_TIMEOUT':
            retText = "Network timeout."; // 네트워크 타임아웃.
            break;

          case 'BRN_CODE_UNKNOWN_BUG':
          default:
            retText = 'Unknown error.';
            break;
        }
        return retText;
      }

      var _scmCallbackBurnError = function(_data) {
        var errorText = $scope.GetBurnErrorStringByErrorText(_data.data.error_msg);

        if (errorText.length > 0) {
          noticeModal.show('WARNING', errorText, 'sm');
        }

        $scope.progressText = languageModule.getString('PROGRESS');
        $scope.progressType = 'danger';
        $scope.status = 'none';
        $scope.progress = 0;
        //console.log('burn error');
        //console.log(_data);
      };

      ////////////////////////////////////////////////////////////////////////////
      $scope.refreshDeviceList = function() {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        //var url = '/cgi-bin/webra.fcgi?storage/media_list'+ '?' + timestamp + rand;
        var url = '/cgi-bin/webra.fcgi?storage/media_list'+ '?' + timestamp + rand;
        httpModule.get(url)
          .success(function(data, status, headers, config) {

            $scope.mediaList = data.data.media_list;

            if(browserModule.isIE() == true){
              $scope.mediaList['PC'] = {
                id: 'pc',
                title: 'PC'
              }
              $scope.deviceName = $scope.mediaList['PC'];
            } else {
              $scope.deviceName = $scope.mediaList[0];
            }
          })
          .error(function (data, status, headers, config) {
            //console.log('error');
          });
      };

      $scope.ftpConnectionTest = function(successCallback, errorCallback) {
        waitModal.show();
        //$http.post("cgi-bin/webra.fcgi?record/archive/ftp_connection_test", {
          httpModule.post("record/archive/ftp_connection_test", {
            ftp_connection_test: {}
          })
          .success(function(data) {
            // $scope.ftpConnectionTesting = true;
          })
          .error(function(data) {
            waitModal.hide();
            noticeModal.show('ERROR', 'FTP CONNECTION TEST ERROR.', 'sm');
          });
      };

      var _connectionTestResult = function(_data) {
        waitModal.hide();
          switch(_data.data.msg) {
            case "FTP_CODE_CONN":
              noticeModal.show("ERROR", "It has been failed for testing of connection\nto the FTP server.");
              break;

            case "FTP_CODE_AUTH":
              noticeModal.show("ERROR", "It has been failed for testing of the authentication.");
              break;

            case "BRN_CODE_FAIL_WRITING":
            case "FTP_CODE_FAIL":
              noticeModal.show("ERROR", "It has been failed for testing of reading and writing.");
              break;

            case "FTP_SUCCESS":
              _burning();
              break;
          }
          //$scope.ftpConnectionTesting = false;
      };

      $scope.$on('player:status:newBackup', function(event, message, status, percent, currFile, totalFile) {
        //console.log(message + ' ' + status + ' ' + percent + ' ' + currFile + '/' + totalFile);
        switch (message) {
          case 'BACKUP_STATUS_FAIL':
            _scmCallbackBurnError({data: {error_msg: 'BRN_CODE_FAIL'}});
            break;
          case 'BACKUP_STATUS_SUCCESS':
            $scope.status = 'none';
            var brunString = languageModule.getString('PROGRESS (BURNING %d %%)');
            $scope.progressText = sprintf(brunString, 100);
            $scope.progressType = 'success';
            $scope.progress = 100;
            $scope.successModal = noticeModal.show('NOTICE', 'It has been successfully burned.', 'sm');
            break;
          case 'BACKUP_STATUS_NO_FOLDER':
            _scmCallbackBurnError({data: {error_msg: 'BACKUP_STATUS_NO_FOLDER'}});
            break;
          case 'BACKUP_STATUS_NO_FREESPACE':
            _scmCallbackBurnError({data: {error_msg: 'BRN_CODE_FULL_MEDIA'}});
            break;
          case 'NETWORK_STATUS_DISCONNECT':
            _scmCallbackBurnError({data: {error_msg: 'NETWORK_STATUS_DISCONNECT'}});
            break;
          case 'NETWORK_STATUS_NOPLAYBACK':
            _scmCallbackBurnError({data: {error_msg: 'NETWORK_STATUS_NOPLAYBACK'}});
            break;
          case 'NETWORK_STATUS_OVERSESSION':
            _scmCallbackBurnError({data: {error_msg: 'NETWORK_STATUS_OVERSESSION'}});
            break;
          case 'DISPLAY_STATUS_CHANGE':
            _scmCallbackBurnError({data: {error_msg: 'DISPLAY_STATUS_CHANGE'}});
            break;
          case 'ACCOUNT_UNAUTHORIZED':
            _scmCallbackBurnError({data: {error_msg: 'ACCOUNT_UNAUTHORIZED'}});
            break;
          case 'NETWORK_STATUS_TIMEOUT':
            _scmCallbackBurnError({data: {error_msg: 'NETWORK_STATUS_TIMEOUT'}});
            break;
          case 'BACKUP_STATUS_ERROR':
          case 'CAPTURE_PRINT':
          case 'CAPTURE_SAVE_JPG':
          case 'CAPTURE_SAVE_BMP':
          case 'AVI_SAVE':
          case 'CAPTURE_FAIL':
          case 'WRONG_VENDOR_CODE':
          case 'WRONG_MODEL_CODE':
          case 'NO_AVAILABLE_WAVE_DEVICE':
          case 'BACKUP_STATUS_CODEC_MJPEG':
            _scmCallbackBurnError({data: {error_msg: 'BRN_CODE_UNKNOWN_BUG'}});
            break;
          case 'STREAM_TYPE_AUTO':
            break;
          case 'STREAM_TYPE_HIGH':
            break;
          case 'STREAM_TYPE_LOW':
            break;
          case 'BACKUP_STATUS_CANCLE':
            waitModal.hide();
            $scope.progressText = languageModule.getString('PROGRESS');
            $scope.progressType = 'danger';
            $scope.progress = 0;
            $scope.status = 'none';
            break;
          case 'BACKUP_STATUS_PROGRESS':
            var extractString = languageModule.getString('PROGRESS (BURNING %d %%)');
            $scope.progressText = sprintf(extractString, parseInt(percent, 10)) + ' (' + currFile + ' / ' + totalFile + ')';
            $scope.progressType = 'info';
            $scope.progress = parseInt(percent, 10);
            $scope.status = 'burning';
            break;
        }
      });

      var _burning = function() {
        //var url = '/cgi-bin/webra.fcgi?record/archive/burning_start';
        var url = 'record/archive/burning_start';

        var data = {
          'burning_start': {
            data_format : $scope.dataFormat,
            arch_type   : $scope.arch_type ? $scope.arch_type : 1,
            arch_id     : queryInfo.arch_id,
            // media_idx   : $scope.deviceName.id,
            media_idx   : deviceInfo.id,
            password    : $scope.password,
            erase       : $scope.erase,
            tag         : $scope.tag,
            memo        : $scope.memo,
            user        : loginModule.getID()
          }
        };

        //$http.post(url, data)
        httpModule.post(url, data)
          .success(function(data, status, headers, config) {
            // TODO: BRN_CODE
            //console.log(data.data.burning_start.result_msg);
            if (data.data.burning_start.result_msg == 'BRN_SUCCESS') {
              if ($scope.erase == true) {
                $scope.status = 'erasing';
              } else {
                $scope.status = 'burning';
              }
            } else {
              var errorText = $scope.GetBurnErrorStringByErrorText(data.data.burning_start.result_msg);

              if (errorText.length > 0) {
                noticeModal.show('ERROR', errorText, 'sm');
              }
            }

            loginModule.unlockAutoLogout();
          })
          .error(function (data, status, headers, config) {
            noticeModal.show('ERROR', 'Unknown error.', 'sm');
            loginModule.unlockAutoLogout();
          });
      }

      ////////////////////////////////////////////////////////////////////////////
      $scope.burn = function(erase) {
        var errCode = 0;
        if (infoModule.getEnhancedPassword() == true) {
          errCode = validateModule.enhancedPasswd(null, $scope.password, 4);
        } else {
          errCode = validateModule.user_passwd_validate($scope.password);
        }

        $scope.erase = erase;

        if ($scope.tag.length < 1) {
          noticeModal.show('WARNING', 'The tag name is empty.', 'sm');
          return;
        }

        if($scope.dataFormat == 2) {
          if($scope.password.length < 0) {
            alert($scope.Lang("Please input PW."));
            return false;
          }

          if($scope.password_confirm.length < 0) {
            alert($scope.Lang("Please input confirm PW."));
            return false;
          }
          if($scope.password != $scope.password_confirm) {

            alert($scope.Lang("Password doesn't match confirmation."));
            return false;
          }

          if(infoModule.getEnhancedPassword() && errCode != 0) {
            alert(validateModule.getEnhancedPasswordErrString(errCode));
            return false;
          }

          if(infoModule.getEnhancedPassword() == false && errCode == false) {
            alert("invalid password.");
            return false;
          }
        }

        // if ($scope.deviceName.title == 'FTP') {
        if (deviceInfo.title == 'FTP') {
          // $scope.ftpConnectionTest();
          _burning();
        // } else if ($scope.deviceName.id == 'pc') {
        } else if(deviceInfo.id == 'pc') {
          var startTime = 0;
          var endTime = 0;

          if(typeof queryInfo.startTime == 'object') {
            startTime = queryInfo.startTime.getTime();
          }
          else {
            startTime = queryInfo.startTime;
          }

          if(typeof queryInfo.endTime == 'object') {
            endTime = queryInfo.endTime.getTime();
          }
          else {
            endTime = queryInfo.endTime;
          }

          if(queryInfo.chmask == undefined) {
            var chMask = "";

            for (var i = 0 ; i < infoModule.max_channel ; i += 1) {
              chMask += 1;
            }

            queryInfo.chmask = chMask;
          }

          //if(queryInfo.startTime)

          $rootScope.$broadcast('player:backup:start',
            'test_arch',
            startTime,
            endTime,
            queryInfo.chmask,
            '0', // only support AVI
            $scope.tag,
            $scope.memo);
        } else {
          _burning();
        }
      };

      $scope.cancel = function() {
        //var url = '/cgi-bin/webra.fcgi?record/archive/burning_cancel';
        var url = 'record/archive/burning_cancel';
        var data = { 'burning_cancel': {} };

        if (deviceInfo.id == 'pc' && $scope.status == 'burning') {
          // if ($scope.deviceName.id == 'pc' && $scope.status == 'burning') {
          $rootScope.$broadcast('player:backup:cancel');
          waitModal.show();
        } else {
          //$http.post(url, data)
          httpModule.post(url, data)
            .success(function(data, status, headers, config) {
              if (data.data.burning_cancel.result == 0) {
                waitModal.show();
              } else {
                $scope.$broadcast('ax_destroy');
                _scmMsgUnRegist();
                $scope.eventHandler();
                $modalInstance.dismiss();
              }
              loginModule.unlockAutoLogout();
            })
            .error(function (data, status, headers, config) {
              //console.log('error');
              noticeModal.show('ERROR', 'Unknown error.', 'sm');
              loginModule.unlockAutoLogout();
            });
        }
      };

      $scope.init();
    }
  );
