'use strict';

angular.module('webra.archive.new', [
    'webra.modal.export',
    'webra.modal.reserve',
    'webra.modal.notice',
    'webra.modal.wait',
    'webra.module.time',
    'webra.module.scm',
    'webra.module.info',
    'webra.widget.timeline',
    'webra.widget.datepicker',
    'webra.widget.timepicker',
    'webra.module.browser',
    'webra.module.doublelogin',
    'ngResize'
  ])
  .controller('ArchiveNewCtrl',
    function ($scope, $rootScope, $routeParams, $http, $location, $modal, loginModule, timeModule1, scmModule, infoModule, noticeModal, waitModal, languageModule, browserModule, httpModule, doubleLoginModule) {

      var initialSectionGap = 300;

      $scope.deviceChannel        = [];
      $scope.checkChAll           = true;
      $scope.archiveOptionLog     = true;
      $scope.archiveOptionCodec   = true;
      $scope.archiveOptionPlayer  = true;
      $scope.archiveOptionPoslog  = true;
      $scope.status = 'none';
      //////////////////////////////////////////////////////////////////////////

      $scope.section = null;

      $scope.querying = false;
      $scope.queryInfo = null;
      $scope.validArchData = false;

      $scope.mediaList = [];

      $scope.callback_mediadevice_change = function(){
        //'RAW' option disappear from formatlist when user selected PC platform. Activex is not support 'RAW' format option.
        // $scope.deviceName.title == "PC" ? $scope.formatList=_formatlist.formatlist_for_activex
        //   : $scope.formatList=_formatlist.formatlist_for_local;

        //initializing 'format list' option to first item in list.
        // $scope.dataFormat=$scope.formatList[0].id;
        return true;
      }

      $scope.refreshDeviceList = function() {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        var url = '/cgi-bin/webra.fcgi?storage/media_list'+ '?' + timestamp + rand;
        httpModule.get(url)
          .success(function(data, status, headers, config) {
            if(data == null || data.data == null) {
              setTimeout(function(){
                $scope.refreshDeviceList();
              }, 1000);
              return false;
            }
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
          if(browserModule.isIE() == true){
            $scope.mediaList['PC'] = {
              id: 'pc',
              title: 'PC'
            }
            $scope.deviceName = $scope.mediaList['PC'];
          } else {
            $scope.deviceName = $scope.mediaList['PC'];
          }
      };

      $scope.init = function() {
        doubleLoginModule.startCheck();

        if( infoModule.vendor == 'DAYOU' ){
          $scope.sq_alarm = {"background-color":'#ffff00'};
          $scope.sq_motion = {"background-color":'#ff64ff'};
          $scope.sq_continuous = {"background-color":'#0000ff'}; 
          $scope.sq_panic = {"background-color":'#ff0000'}; 
          $scope.sq_prerecording = {"background-color":'#00ff00'}; 
        }

        var lastTime = new timeModule1();

        if(browserModule.isIE() == true){
          $scope.mediaList['PC'] = {
            id: 'pc',
            title: 'PC'
          }
          $scope.deviceName = $scope.mediaList['PC'];
          // $scope.formatList = _formatlist.formatlist_for_activex;
        } else {
          $scope.deviceName = $scope.mediaList[0];
        }

        $scope.refreshDeviceList();

        lastTime.localHours(23, 59, 59);
        $scope.ch = infoModule.max_channel;
        $scope.mode = 'liveSearch';
        $scope.searchTime = lastTime;

        $scope.isOpenSectionStartTimepicker = false;
        $scope.isOpenSectionEndTimepicker = false;
        $scope.showMeridian = infoModule.time_format==1?true:false;

        for (var i = 0 ; i < $scope.ch ; i += 1) {
          $scope.deviceChannel.push({
            index: i,
            checked: true
          });
        }

        $scope.scmMsgUnregest();
        $scope.scmMsgRegest();
      };

      $scope.hideExport = function() {
        var is32ch = infoModule.getMaxChannel() == 32;
        var isPC = $scope.deviceName == $scope.mediaList['PC'];
        
        return is32ch && isPC;
      };

      $scope.$on('$locationChangeStart', function() {
        $scope.scmMsgUnregest();
      });

      $scope.scmCallbackMediaStatusChanged = function(_data) {
        $scope.refreshDeviceList();
      };

      $scope.scmMsgRegest = function() {
        scmModule.regist('INFY_MEDIA_STATUS_CHANGED', $scope.scmCallbackMediaStatusChanged);
        scmModule.regist('INFY_QUERY_OVER', $scope.scmCallbackQueryOver);
        scmModule.regist('INFY_QUERY_SUCCESS', $scope.scmCallbackQuerySuccess);
        scmModule.regist('INFY_QUERY_NO_VIDEODATA', $scope.scmCallbackQueryNoVediodata);
        scmModule.regist('INFY_QUERY_ERROR', $scope.scmCallbackQueryError);
      };

      $scope.scmMsgUnregest = function() {
        scmModule.unregist('INFY_MEDIA_STATUS_CHANGED', $scope.scmCallbackMediaStatusChanged);
        scmModule.unregist('INFY_QUERY_OVER', $scope.scmCallbackQueryOver);
        scmModule.unregist('INFY_QUERY_SUCCESS', $scope.scmCallbackQuerySuccess);
        scmModule.unregist('INFY_QUERY_NO_VIDEODATA', $scope.scmCallbackQueryNoVediodata);
        scmModule.unregist('INFY_QUERY_ERROR', $scope.scmCallbackQueryError);
      };

      //////////////////////////////////////////////////////////////////////////
      $scope.scmCallbackQueryOver = function(_data) {
        //console.log('INFY_QUERY_OVER');
        if ($scope.querying == false) return;
        var errorString = languageModule.getString("Query operation is completed.\nThe end time is changed to %s,\nbecause limited size of 20GB has been exceeded.");
        $scope.setArchiveInfo(_data.data);
        $scope.querying = false;
        $scope.over = true;
        $scope.sectionEndTime = new timeModule1(_data.data.end_time);
        errorString = sprintf(errorString, $scope.sectionEndTime.toString());
        noticeModal.show('WARNING', errorString, 'sm');
      };

      $scope.scmCallbackQuerySuccess = function(_data) {
        //console.log('INFY_QUERY_SUCCESS');
        if ($scope.querying == false) return;
        $scope.setArchiveInfo(_data.data);
        $scope.querying = false;
      };

      $scope.scmCallbackQueryNoVediodata = function(_data) {
        //console.log('INFY_QUERY_NO_VIDEODATA');
        if ($scope.querying == false) return;
        $scope.setArchiveInfo(_data.data);
        noticeModal.show('NOTICE', 'There is no video data to query.', 'sm');
        $scope.querying = false;
      };

      $scope.scmCallbackQueryError = function(_data) {
        //console.log('INFY_QUERY_ERROR');
        if ($scope.querying == false) return;
        $scope.setArchiveInfo(_data.data);
        $scope.querying = false;
      };

      //////////////////////////////////////////////////////////////////////////

      $scope.resizeElement = function() {
        $rootScope.$broadcast(
          'timeline:resized'
        );
      };

      $scope.getFirstLastDate = function(callback, options) {
        //$http.post('/cgi-bin/webra.fcgi?record/firstlastdate', null)
        httpModule.post('record/firstlastdate', null)
          .success(function(data, status, headers, conf) {
            if (data.status == 200) {
              if (angular.isFunction(callback) == true) {
                callback(data.data.firstlastdate, options);
              }
            }
          })
          .error(function (data, status, headers, config) {
            //console.log('error');
          });
      };

      $scope.setSection = function(timestamp) {
        $scope.sectionStartTime = new timeModule1(timestamp.last_date);
        $scope.sectionEndTime = new timeModule1($scope.sectionStartTime.getTime() + initialSectionGap)

        $scope.$watch('sectionStartTime', function(newValue, oldValue) {
          if($scope.sectionStartTime == undefined ||
             $scope.sectionStartTime.timestamp == null ||
             newValue == null ||
             $scope.sectionEndTime == undefined ||
             $scope.sectionEndTime.timestamp == null )
            return;

          if($scope.sectionEndTime.timestamp <= newValue.timestamp){
            $scope.sectionStartTime = angular.copy(oldValue);
          }
        });

        $scope.$watch('sectionEndTime', function(newValue, oldValue) {
          if($scope.sectionStartTime == undefined ||
             $scope.sectionStartTime.timestamp == null ||
             newValue == null ||
             $scope.sectionEndTime == undefined ||
             $scope.sectionEndTime.timestamp == null )
            return;

          if($scope.sectionStartTime.timestamp >= newValue.timestamp || Math.abs(newValue.timestamp - $scope.sectionStartTime.timestamp) < 60){
            $scope.sectionEndTime = angular.copy(oldValue);
          }

        });
      }

      $scope.setDatepickerTimeCallback = function(timestamp, options) {
        //console.log("setDatepickerTimeCallback");
        //console.log(timestamp);
        //console.log(options);
        switch(options) {
          case 'first':
            $scope.playstickTime = null;
            $scope.sectionStartTime = new timeModule1(timestamp.first_date);
            $scope.sectionEndTime = new timeModule1($scope.sectionStartTime.getTime() + initialSectionGap);
            break;
          case 'last':
            $scope.playstickTime = null;
            $scope.sectionStartTime = new timeModule1(timestamp.last_date);
            $scope.sectionEndTime = new timeModule1($scope.sectionStartTime.getTime() + initialSectionGap);
          break;

          default:
            break;
        }
        var lastTime = new timeModule1($scope.sectionEndTime);
        lastTime.localHours(23, 59, 59);
        $scope.searchTime = lastTime;
      };

      $scope.changeCheckCh = function(ch) {
        //console.log(ch);
        var ret = true;
        for (var i = 0 ; i < $scope.deviceChannel.length ; i += 1) {
          ret &= $scope.deviceChannel[i].checked;
        }

        $scope.checkChAll = !!ret;
      };

      $scope.changeCheckChAll = function(data) {
        for (var i = 0 ; i < $scope.deviceChannel.length ; i += 1) {
          $scope.deviceChannel[i].checked = $scope.checkChAll;
        }
      };

      $scope.getStrChMask = function() {
        var chMask = "";

        for (var i = 0 ; i < $scope.deviceChannel.length ; i += 1) {
          if ($scope.deviceChannel[i].checked == true) {
            chMask += 1;
          } else {
            chMask += 0;
          }
        }

        return chMask;
      };

      $scope.getAxStrChMask = function() { // for activex
        var chMask = "";

        for (var i = ($scope.deviceChannel.length-1) ; i >= 0 ; i -= 1) {
          if ($scope.deviceChannel[i].checked == true) {
            chMask += 1;
          } else {
            chMask += 0;
          }
        }

        return chMask;
      };

      $scope.getChMask = function() {
        var chMask = 0;
        for (var i = 0 ; i < $scope.deviceChannel.length ; i += 1) {
          if ($scope.deviceChannel[i].checked == true) {
            chMask |= 1 << (i);
          }
        }

        return chMask;
      };

      $scope.playback = function() {
        if( !browserModule.isIE() )
          return;

        $location.path('/live').search({'playback' : $scope.sectionStartTime.getTime()});
      };

      $scope.testDeviceStatus = function(successCallback, failCallback) {
        var url = "/cgi-bin/webra.fcgi?device";

        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        url = url + "?" + timestamp + rand;
        httpModule.get(url, "").
          then(
            function(data) {
              if (data.data.data.device.status.status == 1) {
                successCallback();
              } else {
                if (data.data.data.device.status.status == 5) {
                  // arch
                  noticeModal.show('NOTICE', 'NVR Archiving is being configured by local administrator.!', 'sm');
                } else {
                  noticeModal.show('NOTICE', 'NVR setup is being configured by local administrator.!', 'sm');
                }
                failCallback();
              }
            }
          );
      };

      $scope.release = function() {
        $scope.testDeviceStatus(
          function() {
            //var url = '/cgi-bin/webra.fcgi?record/archive/query_end';
            var url = 'record/archive/query_end';
            var data = { query_end: {} };

            if ($scope.validArchData == false) {
              return;
            }

            //$http.post(url, data)
            httpModule.post(url, data)
              .success(function(data, status, headers, config) {
                $scope.archiveInfo = '';
                $scope.querying = false;
                $scope.validArchData = false;
                $scope.queryInfo = null;
              });
          },
          function() {

          });
      };

      $scope.query = function() {
        if (!$scope.sectionEndTime) {
          noticeModal.show('NOTICE', 'Please check the time of archiving section (from, to)');
          return;
        }

        $scope.testDeviceStatus(
          function() {
            //var url = '/cgi-bin/webra.fcgi?record/archive/query_start';
            var url = 'record/archive/query_start';
            var data = {
              query_start: {
                start_time: $scope.sectionStartTime.getTime(),
                end_time: $scope.sectionEndTime.getTime(),
                ch_mask: $scope.getStrChMask(),
                audio_mask: $scope.getStrChMask(),
                inc_log: $scope.archiveOptionLog,
                // inc_text: ,
                // inc_ri: ,
                inc_codec: $scope.archiveOptionCodec,
                inc_player: $scope.archiveOptionPlayer,
                // no_audio_text: ,
                inc_pos_log: $scope.archiveOptionPoslog,
                // tag: ,
                user: loginModule.getID()
                // memo:
                //timestamp: parseInt(startTime.getTime() / 1000),
              }
            };

            $scope.querying = true;

            //$http.post(url, data)
            httpModule.post(url, data)
              .success(function(data, status, headers, config) {
                //console.log(data.data.query_start.result);
                if(data.data.query_start.result == false) {
                  $scope.querying = false;
                }
              })
              .error(function (data, status, headers, config) {
                $scope.querying = false;
              });
          },
          function() {
          });

      };

      $scope.burn = function() {

        $scope.testDeviceStatus(
          function() {
            var archiveReserveModalInstance = $modal.open({
              animation: $scope.animationsEnabled,
              templateUrl: 'views/modal/export.html',
              controller: 'modalExportCtrl',
              backdrop : 'static',
              keyboard : true,
              resolve: {
                queryInfo: function() {
                  return $scope.queryInfo;
                },
                deviceInfo: function(){
                  return $scope.deviceName
                }
              }
            });

            archiveReserveModalInstance.result.then( function () {
            });
          },
          function() {

          });
      };

      $scope.reserve = function() {
        $scope.testDeviceStatus(
          function() {
            var archiveReserveModalInstance = $modal.open({
              animation: $scope.animationsEnabled,
              templateUrl: 'views/modal/reserve.html',
              controller: 'modalReserveCtrl',
              backdrop : 'static',
              keyboard : true
            });

            archiveReserveModalInstance.result.then( function () {
              $scope.release();
            });
          },
          function() {
          });
      };

      $scope.setArchiveInfo = function(data) {
        if (typeof data.total_size == undefined) {
          //debug code(alert and console.) for issue number SWIPXMFOUR-265.
          //this code must be removed before RC.
          //and release code must be removed if console or alert is occured.
          if(console && console.log) {
            console.log("setArchiveInfo: data.total_size if undefined! So webra2.0 release all of data.");
          }
          $scope.release();
          return;
        }

        if (parseFloat(data.total_size) <= 0) {
          noticeModal.show('NOTICE', 'There is no data.', 'sm');
          $scope.release();
        } else {
          $scope.archiveInfo = languageModule.getString('TOTAL SIZE') + ' : ' + data.total_size;
          $scope.validArchData = true;
          $scope.queryInfo = data;
          $scope.queryInfo['startTime'] = $scope.sectionStartTime;
          $scope.queryInfo['endTime'] = $scope.sectionEndTime;
          // $scope.queryInfo['chmask'] = $scope.getChMask();
          $scope.queryInfo['chmask'] = $scope.getAxStrChMask();
          $scope.queryInfo['disableTagAndMemo'] = false;
        }
      };

      //////////////////////////////////////////////////////////////////////////
      /// timeline callback
      $scope.timelinePlaystickDclicked = function (_data) {
        $scope.playback();
      };

      $scope.timelineSectionDclicked = function (_data) {
        $scope.playback();
      };

      //////////////////////////////////////////////////////////////////////////
      /// button handler
      $scope.btnCalendarFirst = function() {
        $scope.sectionEndTime = null;
        $scope.getFirstLastDate($scope.setDatepickerTimeCallback, 'first');
      };

      $scope.btnCalendarLast = function() {
        $scope.sectionEndTime = null;
        $scope.getFirstLastDate($scope.setDatepickerTimeCallback, 'last');
      };

      $scope.btnCalendarToday = function() {
        $scope.searchTime = new timeModule1();
      };

      $scope.btnRefresh = function() {
        $rootScope.$broadcast('timeline:refresh');
      };

      $scope.btnZoomOut = function() {
        $rootScope.$broadcast('timeline:zoomout');
      };

      $scope.btnZoomIn = function() {
        $rootScope.$broadcast('timeline:zoomin');
      };

      $scope.btnMoveLeft = function() {
        $rootScope.$broadcast('timeline:movedown');
      };

      $scope.btnMoveRight = function() {
        $rootScope.$broadcast('timeline:moveup');
      };

      $scope.btnRelease = function() {
        $scope.release();
      };

      $scope.btnQuery = function() {
        $scope.query();
      };

      $scope.btnBurn = function() {
        $scope.burn();
      };

      $scope.btnReserve = function() {
        $scope.reserve();
      };

      $scope.openSectionStartTimepicker = function() {
        $scope.isOpenSectionStartTimepicker = true;
      };

      $scope.openSectionEndTimepicker = function() {
        $scope.isOpenSectionEndTimepicker = true;
      };
      //////////////////////////////////////////////////////////////////////////
      /// event handler
      $scope.$on('resize', function($event){
        $scope.resizeElement($event);
      });

      $scope.$on('timeline:initialized', function() {
        $scope.getFirstLastDate($scope.setSection);
      });

      $scope.$on('burn:progress', function(event, burnProgressInfo) {
        burnProgressInfo.progressType == "success" ? $scope.release() : {};
      });

      $scope.$watch('datepickerTime', function(newValue, oldValue) {
        // TODO preview
      });

      $scope.$watch('sectionStartTime', function() {
        if ($scope.validArchData == true) {
          //$scope.release();
        }
      });

      $scope.$watch('sectionEndTime', function() {
        if ($scope.over == true) {
          $scope.over = undefined;
          return;
        }
        if ($scope.validArchData == true) {
          $scope.release();
        }
      });

      //////////////////////////////////////////////////////////////////////////
      /// controller init & start
      $scope.init();
    }
  );
