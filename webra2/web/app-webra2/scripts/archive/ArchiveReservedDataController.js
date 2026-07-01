'use strict';

/*
 * Reserved data array format.
 *
 * [
 *   { reserved data object },
 *    ... ,
 *   { reserved data object },
 *   count
 * ]
 *
 * AVI data object format.
 * {
 *   arch_id: {number},
 *   end_time: {timestamp},
 *   startTime: {timestamp},
 *   tag: {string},
 *   total_size: {string},
 *   user: {string}
 * }
 *
 * SNAPSHOT data object format.
 * {
 *   arch_id: {number},
 *   end_time: {timestamp},
 *   startTime: {timestamp},
 *   tag: {string},
 *   total_size: {string},
 *   user: {string}
 * }
 *
 * PRESERVE data object format.
 * {
 *   arch_id: {number},
 *   end_time: {timestamp},
 *   startTime: {timestamp},
 *   tag: {string},
 *   total_size: {string},
 *   user: {string}
 * }
 */

angular.module('webra.archive.reservedData', [
    'webra.modal.export',
    'webra.modal.confirm',
    'webra.modal.wait',
    'webra.widget.pagination',
    'webra.module.browser',
    'webra.module.doublelogin',
    'webra.module.http'
  ])
  .controller('ArchiveReservedDataCtrl',
    function ($scope, $rootScope, $routeParams, $log, httpModule, $modal, $location, confirmModal, waitModal, exportContant, noticeModal, browserModule, doubleLoginModule, infoModule) {

      $scope.aviData = [];
      $scope.snapshotData = [];
      $scope.preserveData = [];

      $scope.itemsPerPage = 10;
      $scope.currentPage = 1;
      $scope.totalItems = 0;
      $scope.isIE = browserModule.isIE();

      $scope.init = function() {
        doubleLoginModule.startCheck();
        $scope.reservedType = 'avi';
        $scope.hideExport = infoModule.getMaxChannel() == 32 ? true : false;
        $scope.get();
      };

      $scope.hideData = function(index) {
        return parseInt(index / $scope.itemsPerPage) + 1 != $scope.currentPage;
      };

      $scope.tableClick = function(index) {
        $scope.selectedIndex = index;
      };

      $scope.get = function() {
        $scope.selectedIndex = undefined;
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;

        waitModal.show();
        httpModule.get('/cgi-bin/webra.fcgi?record/archive/' + $scope.reservedType + '_info' + '?' + timestamp + rand)
          .success(function(data, status, headers, conf) {
            if (data.status == 200) {
              waitModal.hide();
              switch ($scope.reservedType) {
                case 'avi':
                  $scope.aviData = [];
                  for (var i = 0 ; i < data.data.avi_info.count ; i += 1) {
                    data.data.avi_info[i].arch_type = exportContant.ARCH_TYPE.ARCH_TYPE_AVI;
                    $scope.aviData.push(data.data.avi_info[i]);
                  }
                  $scope.totalItems = data.data.avi_info.count;
                  break;
                case 'snapshot':
                  $scope.snapshotData = [];
                  for (var i = 0 ; i < data.data.snapshot_info.count ; i += 1) {
                    $scope.snapshotData.push(data.data.snapshot_info[i]);
                  }
                  $scope.totalItems = data.data.snapshot_info.count;
                  break;
                case 'preserve':
                  $scope.preserveData = [];
                  for (var i = 0 ; i < data.data.preserve_info.count ; i += 1) {
                    $scope.preserveData.push(data.data.preserve_info[i]);
                  }
                  $scope.totalItems = data.data.preserve_info.count;
                  break;
              }
            }
          })
          .error(function (data, status, headers, config) {
            waitModal.hide();
            noticeModal.show('ERROR', 'fail.');
          });
      };

      $scope.testDeviceStatus = function(successCallback, failCallback) {
        var timestamp = new Date().getTime() + new Date().getMilliseconds();
        var rand = Math.floor(Math.random() * 10000) + 1;
        //var url = '/cgi-bin/webra.fcgi?storage/media_list'+ '?' + timestamp + rand;
        var url = '/cgi-bin/webra.fcgi?device'+ '?' + timestamp + rand;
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

      $scope.release = function(index) {
        $scope.testDeviceStatus(
          function() {
            confirmModal.show('The item you have selected will be released.\nDo you want to continue?', 'sm')
              .then(
                function() {
                  waitModal.show();
                  var data = {};
                  switch ($scope.reservedType) {
                    case 'avi':
                      data.release_avi = {arch_id: $scope.aviData[index].arch_id}
                      break;

                    case 'snapshot':
                      data.release_snapshot = {arch_id: $scope.snapshotData[index].arch_id}
                      break;

                    case 'preserve':
                      break;

                    default:
                      break;
                  }
                  httpModule.post('record/archive/release_' + $scope.reservedType, data)
                    .success(function(data, status, headers, conf) {
                      $scope.get();
                    }).error(function(data, status, headers, conf) {
                      console.log('todo:delete fail');
                    });
                },
                function() {}
              )
          },
          function() {

          })
      };

      $scope.releaseAll = function() {

        $scope.testDeviceStatus(
          function() {
            confirmModal.show('All of items in this page will be released.\nDo you want to continue?', 'sm')
              .then(
                function() {
                  waitModal.show();
                  httpModule.post('record/archive/release_' + $scope.reservedType + '_all', {})
                    .success(function(data, status, headers, conf) {
                      $scope.get();
                    })
                    .error(function(data, status, headers, conf) {
                      console.log('todo:delete fail');
                    });
                },
                function() {}
              )
          },
          function() {});
      };

      $scope.exportEvt = function() {

        $scope.testDeviceStatus(
          function() {
            if (isNaN($scope.selectedIndex) == true) return;
            if ($scope.reservedType == 'avi') {
              var archiveReserveModalInstance = $modal.open({
                animation: $scope.animationsEnabled,
                templateUrl: 'views/modal/export.html',
                controller: 'modalExportCtrl',
                backdrop : 'static',
                keyboard : true,
                resolve: {
                  queryInfo: function() {
                    return angular.extend(
                      $scope.aviData[$scope.selectedIndex],
                      {disableTagAndMemo: true}
                      );
                  }
                }
              });
              archiveReserveModalInstance.result.then( function () {

              });
            } else if ($scope.reservedType == 'snapshot') {
              console.log('TODO: SNAPSHOT export');
            }
          },
          function() {});
      };

      $scope.playbackEvt = function() {

        if (isNaN($scope.selectedIndex) == true) return;
        if ($scope.reservedType == 'avi') {
          $location.path('/live').search({"playback" : $scope.aviData[$scope.selectedIndex].startTime});
        } else if ($scope.reservedType == 'snapshot') {
          //
        } else if ($scope.reservedType == 'preserve') {
          $location.path('/live').search({"playback" : $scope.preserveData[$scope.selectedIndex].startTime});
          // TODO :
        }
      };

      $scope.init();
    }
  );
