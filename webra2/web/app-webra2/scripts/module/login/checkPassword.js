'use strict';

angular.module('webra.module.checkPassword', [
  'webra.module.http'
]).factory('checkPasswordModule',
  function(httpModule) {
    var checkPassword = {};

    checkPassword.validCurrentUser = function(
      password, callbackSuccess, callbackError) {
        httpModule.put(
          "user/manage/check_password_current_user",
          {
            "manage": {
              "password": password
            }
          }).then(
            function _passwordCheckSuccess(response) {
              if (callbackSuccess && typeof callbackSuccess === "function") {
                callbackSuccess(response);
              }
            },
            function _passwordCheckError(response) {
              if (callbackError && typeof callbackError === "function") {
                callbackError(response);
              }
            }
          )
    }

    checkPassword.valid = function(
      userId, password, callbackSuccess, callbackError) {
        httpModule.put(
          "user/manage/check_password",
          {
            "manage": {
              "userId": userId,
              "password": password
            }
          }
        ).then(
          function _passwordCheckSuccess(response) {
            if (callbackSuccess && typeof callbackSuccess == "function") {
              callbackSuccess(response);
            }
          },
          function _passwordCheckError(response) {
            if (callbackError && typeof callbackError === "function") {
              callbackError(response);
            }
          }
        )
    }

    return checkPassword;
  }
)