/**************************************************************************

**************************************************************************/
'use strict';

angular.module('webra.module.scm.service', [
    'webra.module.scm.value',
    'webra.module.time'
  ])
  .factory('scmModule', [
                   'scmIntervalSecond',
                   'scmMessageMaxIndex',
                   'scmMessageMaxSize',
                   'scmRunning',
                   'scmCallbackList',
                   'scmMessageIndex',
                   '$http',
                   'infoModule',
                   'timeService',
  function (intervalTime, maxIndex, maxSize, running, callbackList, index, $http, infoModule, timeService) {

    var _scm = {};

    _scm.start = function() {
      ////console.log("scm service scmStart");
      var me = this;

      var intervalFunc = function() {
        me._httpRequest(me);
      }

      if (running == 0) {
        running = setTimeout(intervalFunc, intervalTime);
      }

      return true;
    };

    _scm.stop = function() {
      ////console.log("scm service scmStop");
      running = false;
      return true;
    };

    _scm.getRegistList = function() {
      //console.log(callbackList);
    }

    _scm.regist = function(msgid, callback) {
      ////console.log("scm service scmRegest");

      if (callbackList[msgid] == undefined) {
        callbackList[msgid] = [];
      }

      callbackList[msgid].length > 0 ? {/*Do not pushing if aleady callback exist in array.*/} : callbackList[msgid].push(callback);
      return true;
    };
    _scm.unregist = function(msgid, callback) {
      ////console.log("scm service scmUnregest");

      var ret = false;

      if (callbackList[msgid] != undefined) {
        var listLength = callbackList[msgid].length;

        for (var i = 0; i < listLength; i += 1) {
          if (callbackList[msgid][i] == callback) {
            callbackList[msgid].splice(i, 1);
            ret = true;
            break;
          }
        }
        if (callbackList[msgid].length == 0) {
          callbackList[msgid] = undefined;
        }
      }

      return ret;
    };

    _scm.clearCallback = function() {
      callbackList = {};
    };

    _scm._httpRequest = function(me) {

      var intervalFunc = function() {
        me._httpRequest(me);
      }

      var params = {
        'notify': {
          'index': index % 1000
        }
      };
      var option = "";
      var timestamp = new Date().getTime();
      var url = "./cgi-bin/webra.fcgi?notify?" + timestamp;

      $http.post(url, params, option)
      .success(function (response) {
        var data;
        ////console.log(response);

        if (response.message == 'Success') {
          data = response.data.notify;

          me._callback(data);
          index = data.start + data.count - 1;

          // time sync
          timeService.sync(response.data.time);
        }

        if (running) {
          setTimeout(intervalFunc, intervalTime);
        }

        return;
      }).error(function (response) {
        index = -1;
        setTimeout(intervalFunc, intervalTime);
      });
    };

    _scm._callback = function(data) {
      // //console.log("_callback");
      // //console.log(data);
      var first = data.start;
      var last  = (data.start + data.count );
      var index;
      var currMessage, callbackLength, callback, data;

      for (var i = first ; i < last ; i += 1) {
        index = i % 1000;
        currMessage = data[index];
        ////console.log("[" + index + "] msgid : ", currMessage.msgid);
        callback = callbackList[currMessage.msg];

        // //console.log(this.getString(currMessage.msgid));
        // //console.log(callback);
        // //console.log(callbackList);
        if (callback != undefined) {
          // //console.log(callback.length);
          callbackLength = callback.length;

          for (var j = 0 ; j < callbackLength ; j += 1) {
            if (typeof callback[j] == 'function') {
              callback[j].call(undefined, {
                'result': currMessage.param,
                'type'  : currMessage.dataType,
                'data'  : currMessage.data
              });
            }
          }
        }
      }
    };

    // _scm.getString = function (msgValue) {
    //   for (var i in scmMessageDefine) {
    //     if (scmMessageDefine[i] == msgValue) {

    //       return i;
    //     }
    //   }
    //   return null;
    // };

    // _scm.getValue = function (msgString) {
    //   if (this.isMessage(msgString)) {
    //     return scmMessageDefine[msgString];
    //   } else {
    //     return 0;
    //   }
    // };

    // _scm.isMessage = function (msgString) {
    //   if (typeof scmMessageDefine[msgString] == 'number') {
    //     return true;
    //   } else {
    //     return false;
    //   }
    // };

    return _scm;
  }]);

angular.module('webra.module.scm.value', [])
  .constant('scmIntervalSecond', 1000)
  .constant('scmMessageMaxIndex', 1000)
  .constant('scmMessageMaxSize',  50)
  .value('scmMessageIndex', -1)
  .value('scmRunning', 0)
  .value('scmCallbackList', []);

angular.module('webra.module.scm.directive', []);

angular.module('webra.module.scm.filter', []);

angular.module('webra.module.scm',
                ['webra.module.scm.value',
                'webra.module.scm.service',
                'webra.module.scm.directive',
                'webra.module.scm.filter'])
  .run(function (scmModule) {
    // //console.log("scm module start");
    scmModule.start();
    //scm.stop();

    window.scmModule = scmModule;
  });
