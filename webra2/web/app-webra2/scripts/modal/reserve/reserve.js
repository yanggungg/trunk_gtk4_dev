'use strict';

angular.module('webra.modal.reserve', [
    'webra.modal.notice',
    "webra.module.validate"
  ])

  .controller('modalReserveCtrl', function($scope, $modalInstance, $http, noticeModal, loginModule) {
    $scope.tagName = '';
    $scope.cancel = function() {
      $modalInstance.dismiss('close');
    };

    $scope.ok = function() {
      if ($scope.tagName.length < 1 || $scope.reserveform.$error.charecter) {
        noticeModal.show('NOTICE', 'Please insert a tag name.', 'sm');
        return;
      }

      var url = '/cgi-bin/webra.fcgi?record/archive/reserve_data';
      var data = {
        reserve_data: {
          user: loginModule.getID(),
          tag: $scope.tagName
        }
      };

      $http.post(url, data)
        .success(function(data, status, headers, config) {
          //console.log('success :');
          //console.log(data);
          //console.log(status);
          //console.log(headers);
          //console.log(config);

          switch(data.data.reserve_data.result) {
            case 'RSV_SUCCESS':
              noticeModal.show('NOTICE', 'Data is reserved successfully.', 'sm');
              break;
            case 'RSV_CODE_FULL_LIST':
              noticeModal.show('NOTICE', 'It\'s unable to reserve the data\nbecause the archiving list is full.', 'sm');
              break;
            case 'RSV_CODE_FAIL_LOCK':
              noticeModal.show('ERROR', 'Fail to reserve because of too many locked data.', 'sm');
              break;
            case 'RSV_CODE_INV_COMMAND':
            case 'RSV_CODE_INV_DEV':
            case 'RSV_CODE_INV_PARAM':
            case 'RSV_CODE_INV_MEDIA':
            case 'RSV_CODE_FAIL':
              noticeModal.show('ERROR', 'Fail to reserve as internal error.', 'sm');
              break;
            case 'UNKNOWN_ERROR':
              noticeModal.show('ERROR', 'Unknown error.', 'sm');
              break;
          };
          $modalInstance.close();
        })
        .error(function (data, status, headers, config) {
          //console.log('error');
          //console.log(data);
          //console.log(status);
          //console.log(headers);
          //console.log(config);

          noticeModal.show('ERROR', 'Unknown error.', 'sm');
          $modalInstance.close();
        });
    };
  })
