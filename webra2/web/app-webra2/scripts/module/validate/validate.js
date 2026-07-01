/**************************************************************************
    2013.08 - Seongjae
    ip, port, ttl 적용
**************************************************************************/
'use strict';

angular.module('webra.module.validate',[
    'webra.module.language'
  ])
  .factory('validateModule', function (languageModule, infoModule) {
    var valid_module = {};

    valid_module.test =false;

    valid_module.user_id_validate = function(text) {
      var userid = /^[a-zA-Z0-9]*$/i;
      if(text == "" || text == undefined)
        return false;

      return userid.test(text);
    };

    valid_module.user_passwd_validate = function(text) {
      var pass = /^[a-zA-Z0-9\#\+\\\|\:\"\'\`\/\?\s\>\<\~\,\!\@\$\%\^\&\*\(\)\-\_\{\}\[\]\;\=\.]*$/i;
      if(text == "" || text == undefined)
        return false;

      if(text.length < 1)
        return false;

      return pass.test(text);
    };

    valid_module.email_validate = function(text) {
      var email = /[0-9a-zA-Z][_0-9a-zA-Z-]*@[_0-9a-zA-Z-]+(\.[_0-9a-zA-Z-]+){1,2}$/;
      if(text == "" || text == undefined)
        return false;

      return email.test(text);
    };

    valid_module.email_passwd_validate = function(text) {
      var email = /^[a-zA-Z0-9\:\-\_\.\/\@\#\$\%\^\&\*\(\)\,]*$/i;

      return email.test(text);
    };

    valid_module.email_smtpport = function(port) {
      if(port <= 65535 && port >= 1)
        return true;
      else
        return false;
    };

    valid_module.email_smtpserver = function(text) {
      var server = /^[a-zA-Z0-9._-][a-zA-Z0-9._-]*$/i
      return server.test(text);
    };

    valid_module.codec_gopsize = function(value) {
      if(value <= 60 && value >= 1)
        return true;
      else
        return false;
    };

    valid_module.codec_Bitrate = function(value) {
      if(value <= 8000 && value >= 512)
        return true;
      else
        return false;
    };

    valid_module.codec_bandwidth = function(value) {
      if(value <= 30000 && value >= 1000)
        return true;
      else
        return false;
    };

    valid_module.system_name_validate = function(text) {
      var SystemName = /^[a-zA-Z0-9\s\:\!\-\_\.\/\@\#\$\^\*\(\)\+]*$/i;

      return SystemName.test(text);
    };

    valid_module.rtp_port_validate = function(port) {
      if((port%2))
        return true;

      if(port == 0 || (port <= 65534 && port >= 1024))
        return false;

      return true;
    };

    valid_module.rtp_start_port_validate = function(port) {
      if(port == 0 || (port <= 65524 && port >= 1024))
        return false;

      return true;
    };

    valid_module.rtp_end_port_validate = function(port) {
      if(port == 0 || (port <= 65535 && port >= 1035))
        return false;

      return true;
    };

    valid_module.rtp_ttl_validate = function(ttl) {
      if(ttl > 0 && ttl <= 255)
        return false;

      return true;
    };

    valid_module.numberkeyPress = function(e, min, max) {
      if (window.event) // IE코드
        var code = window.event.keyCode;
      else // 타브라우저
        var code = event.which;

      // if(e.shiftKey){
      //   console.log("shift");
      //   window.event.returnValue = false;
      //   event.preventDefault();
      // }

      if ((code > 34 && code < 41) || (code > 47 && code < 58) || (code > 95 && code < 106) || code == 8 || code == 9 || code == 13 || code == 46)
      {
        window.event.returnValue = true;
        return;
      }

      if (window.event) {
        window.event.returnValue = false;
        event.preventDefault();
      }
      else
        event.preventDefault();
    };

    var charskeyPress = function(input){
      var chars = "`~!@#$%^&*()-_=+{}[]|\:;\"'<>,/?";
      var len = input.length;
      for (var inx = 0; inx < len; inx++) {
        if (chars.indexOf(input.charAt(inx)) > -1){
          // f.userid.focus();
          return true; // 해당 문자가 있을 때
        }
      }
      return false;
    };

    valid_module.bufferingTime_validate = function(value) {
      if(value <= 90 && value >= 0){
        return true;
      } else {
        return false;
      }
    };

    valid_module.imageSetupAgc_gain = function(value) {
      if(value <= 36 && value >= 0){
        return true;
      } else {
        return false;
      }
    };

    valid_module.imageSetupShutter_speed = function(value) {
      if(value <= 2000 && value >= 4){
        return true;
      } else {
        return false;
      }
    };

    valid_module.imageSetupSens_d = function(value) {
      if(value <= 7 && value >= 0){
        return true;
      } else {
        return false;
      }
    };

    valid_module.imageSetupSens_n = function(value) {
      if(value <= 10 && value >= 3){
        return true;
      } else {
        return false;
      }
    };

    valid_module.imageSetupBright = function(value) {
      if(value <= 30 && value >= 0){
        return true;
      } else {
        return false;
      }
    };

    valid_module.imageSetupContrast = function(value) {
      if(value <= 30 && value >= 0){
        return true;
      } else {
        return false;
      }
    };

    valid_module.imageSetupColor = function(value) {
      if(value <= 30 && value >= 0){
        return true;
      } else {
        return false;
      }
    };

    valid_module.imageSetupSharpness = function(value) {
      if(value <= 15 && value >= 1){
        return true;
      } else {
        return false;
      }
    };

    valid_module.rtp_ip_validation = function(ipaddress) {
      var valid = /^(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$/;

      if(valid.test(ipaddress)){
        return false;
      } else {
        return true;
      }
    };

    valid_module.ip = function(ipaddress) {
      var valid = /^(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$/;
      if(ipaddress == "")
        return true;

      if(valid.test(ipaddress)){
        return false;
      } else {
        return true;
      }
    };

		valid_module.ipv6 = function(ipaddress) {
			var valid = /^(([0-9a-fA-F]{1,4}:){7,7}[0-9a-fA-F]{1,4}|([0-9a-fA-F]{1,4}:){1,7}:|([0-9a-fA-F]{1,4}:){1,6}:[0-9a-fA-F]{1,4}|([0-9a-fA-F]{1,4}:){1,5}(:[0-9a-fA-F]{1,4}){1,2}|([0-9a-fA-F]{1,4}:){1,4}(:[0-9a-fA-F]{1,4}){1,3}|([0-9a-fA-F]{1,4}:){1,3}(:[0-9a-fA-F]{1,4}){1,4}|([0-9a-fA-F]{1,4}:){1,2}(:[0-9a-fA-F]{1,4}){1,5}|[0-9a-fA-F]{1,4}:((:[0-9a-fA-F]{1,4}){1,6})|:((:[0-9a-fA-F]{1,4}){1,7}|:)|fe80:(:[0-9a-fA-F]{0,4}){0,4}%[0-9a-zA-Z]{1,}|::(ffff(:0{1,4}){0,1}:){0,1}((25[0-5]|(2[0-4]|1{0,1}[0-9]){0,1}[0-9]).){3,3}(25[0-5]|(2[0-4]|1{0,1}[0-9]){0,1}[0-9])|([0-9a-fA-F]{1,4}:){1,4}:((25[0-5]|(2[0-4]|1{0,1}[0-9]){0,1}[0-9]).){3,3}(25[0-5]|(2[0-4]|1{0,1}[0-9]){0,1}[0-9]))$/;
			if(ipaddress == "")
					return true;

			var result=false;

			result = valid.test(ipaddress);

      return result;
		};

    valid_module.port = function(port, type, min, max) {
      if(min == undefined || max == undefined)
        return false;

      if((port > min && port <= max) || port == undefined || port == 0){
        $('#' + type + '_tooltip').tooltip('hide');
        return false;
      } else {
        $('#' + type + '_tooltip').tooltip('show');
        return true;
      }
    };

    valid_module.ttl = function(value, type) {

      if((value > 0 && value <= 255) || value == undefined){
        $('#' + type + '_tooltip').tooltip('hide');
        return false;
      } else {
        $('#' + type + '_tooltip').tooltip('show');
        return true;
      }
    };

    valid_module.email = function(string) {
      var pattern = /^[a-zA-Z0-9\-_]+(\.[a-zA-Z0-9\-_]+)*@[a-z0-9]+(\-[a-z0-9]+)*(\.[a-z0-9]+(\-[a-z0-9]+)*)*\.[a-z]{2,4}$/;
      if(pattern.test(string))
        return true;
      else
        return false;
    };

    valid_module.objectName_validate = function(text) {
      var objectName = /^[a-zA-Z]*$/i;
      if(text == "" || text == undefined)
        return false;

      return objectName.test(text);
    };

    valid_module.ERR_VALID_LENGTH_SHORT =      1<<0;
    valid_module.ERR_VALID_LENGTH_LONG =       1<<1;
    valid_module.ERR_VALID_COMBINATION =       1<<2;
    valid_module.ERR_VALID_EQUAL_TO_ID =       1<<3;
    valid_module.ERR_VALID_SEQUENTIAL_NUMBER = 1<<4;
    valid_module.ERR_VALID_REPETITIVE_CHAR =   1<<5;
    valid_module.EER_VALID_INVALID_CHAR =      1<<6;

    // for VIDECON userid validation
    valid_module.ERR_VALID_ID_LENGTH_SHORT =   1<<7;

    var roopCount = 0;

    valid_module.enhancedPasswd = function(userIdelem, passelem, param_combination_count_limit) {
      var pass = passelem;
      var userId = userIdelem;

      if(pass == undefined)
      {
        return valid_module.ERR_VALID_LENGTH_SHORT;
      }

      var errorCode = 0,
          combinationCheck = 0,
          passLength  = pass.length,
          filter = /^[^\t\r\n]+$/,
          filterUpperCase = /[A-Z]+/,
          filterLowerCase = /[a-z]+/,
          filterNumeric = /[0-9]+/,
          filterSpecial = /[^0-9A-Za-z\[\]\;\'\,\/\t\r\n]+/;

      var combination_count_limit = 3;
      if(infoModule.vendor.indexOf("VIDECON") >= 0) {
        combination_count_limit = 4;
      }
      
      if(param_combination_count_limit != undefined && !isNaN(parseInt(param_combination_count_limit))) {
        combination_count_limit = param_combination_count_limit;
      }

      if (passLength < 8) {
        errorCode |= this.ERR_VALID_LENGTH_SHORT;
      }

      if (16 < passLength) {
        errorCode |= this.ERR_VALID_LENGTH_LONG;
      }

      if (pass.indexOf(userId) >= 0 && userId.length != 0) {
        errorCode |= this.ERR_VALID_EQUAL_TO_ID;
      }

      if (!filter.test(pass)) {
        errorCode |= this.EER_VALID_INVALID_CHAR;
      }

      if (filterUpperCase.test(pass)) {
        combinationCheck += 1;
      }

      if (filterLowerCase.test(pass)) {
        combinationCheck += 1;
      }

      if (filterNumeric.test(pass)) {
        combinationCheck += 1;
      }

      if (filterSpecial.test(pass)) {
        combinationCheck += 1;
      }

      if (combinationCheck < combination_count_limit) {
        errorCode |= this.ERR_VALID_COMBINATION;
      }

      if (this.sequenceNum(pass, 3)) {
        errorCode |= this.ERR_VALID_SEQUENTIAL_NUMBER;
      }

      if (this.sequenceAlphabet(pass, 3)) {
        errorCode |= this.ERR_VALID_SEQUENTIAL_NUMBER;
      }

      if (this.repetitiveChar(pass, 3)) {
        errorCode |= this.ERR_VALID_REPETITIVE_CHAR;
      }

      return errorCode;
    }

    valid_module.getEnhancedPasswordErrString = function(param_errcode) {
      var string_for_return="";

      (param_errcode&valid_module.ERR_VALID_LENGTH_SHORT)!=0 ? string_for_return="Must be greater than 8 characters and less than 16 characters long." 
      : (param_errcode&valid_module.ERR_VALID_LENGTH_LONG)!=0 ? string_for_return="Must be greater than 8 characters and less than 16 characters long."
      : (param_errcode&valid_module.ERR_VALID_COMBINATION)!=0 ? string_for_return="Must use that consist the English capital letters, English lowercase letters, special characters and Numerics."
      : (param_errcode&valid_module.ERR_VALID_EQUAL_TO_ID)!=0 ? string_for_return="The corresponding ID cannot be used as part of the password."
      : (param_errcode&valid_module.ERR_VALID_SEQUENTIAL_NUMBER)!=0 ? string_for_return="You cannot use more than three sequential numbers or letters."
      : (param_errcode&valid_module.ERR_VALID_REPETITIVE_CHAR)!=0 ? string_for_return="The same characters cannot be repeated more than 3 times."
      : (param_errcode&valid_module.EER_VALID_INVALID_CHAR)!=0 ? string_for_return="Password cannot include invalid characters."
      : string_for_return="VALIDATE ERROR";

      return languageModule.getString(string_for_return);
    }

    valid_module.enhancedUserid = function(userIdelem) {
      var userId = userIdelem;
      var errorCode = 0;

      if(userId.length < 5) {
        errorCode |= this.ERR_VALID_ID_LENGTH_SHORT;
      }

      return errorCode;
    }

    valid_module.sequenceNum = function(str, seqCnt) {
      var strLen = str.length,
          filterNumeric = /[0-9]+/,
          currentNumber;
      if (seqCnt == undefined || seqCnt == null) {
        return false;
      }

      if (!filterNumeric.test(str)) {
        return false;
      }

      if (strLen < seqCnt) {
        return false;
      }
      if (seqCnt < 2) {
        return false;
      }

      roopCount = strLen - seqCnt;
      for (var i = 0 ; i <= roopCount ; i += 1) {
        currentNumber = parseInt(str.charAt(i));
        if (!isNaN(currentNumber)) {
          for (var j = 1 ; j < seqCnt ; j += 1) {
            if ( (( parseInt(str.charAt(i)) + j) % 10) != ( parseInt(str.charAt(i+j)) % 10) ) {
              break;
            } else if (j == seqCnt - 1) {
              return true;
            }
          }
        }
      }

      for (var i = strLen - 1 ; i >= seqCnt - 1 ; i -= 1) {
        currentNumber = parseInt(str.charAt(i));
        if (!isNaN(currentNumber)) {
          for (var j = 1 ; j < seqCnt ; j += 1) {
            if ( (( parseInt(str.charAt(i)) + j) % 10) != ( parseInt(str.charAt(i-j)) % 10) ) {
              break;
            } else if (j == seqCnt - 1) {
              return true;
            }
          }
        }
      }
      return false;
    }

    valid_module.sequenceAlphabet = function(str, seqCnt) {
      var strLen = str.length,
          filterAlphabet = /[A-Za-z]+/,
          currentNumber;
      if (seqCnt == undefined || seqCnt == null) {
        return false;
      }

      if (!filterAlphabet.test(str)) {
        return false;
      }

      if (strLen < seqCnt) {
        return false;
      }
      if (seqCnt < 2) {
        return false;
      }

      roopCount = strLen - seqCnt;
      for (var i = 0 ; i <= roopCount ; i += 1) {
        if (!filterAlphabet.test(str.charAt(i)))
          continue;

        currentNumber = parseInt(str.charCodeAt(i));
        if (!isNaN(currentNumber)) {
          for (var j = 1 ; j < seqCnt ; j += 1) {

            if (!filterAlphabet.test(str.charAt(i+j))) {
              break;
            } else if ( ( parseInt(str.charCodeAt(i)) + j ) != ( parseInt(str.charCodeAt(i + j))) ) {
              break;
            } else if (j == seqCnt - 1) {
              return true;
            }
          }
        }
      }

      for (var i = strLen - 1 ; i >= seqCnt - 1 ; i -= 1) {
        if (!filterAlphabet.test(str.charAt(i)))
          continue;

        currentNumber = parseInt(str.charCodeAt(i));
        if (!isNaN(currentNumber)) {
          for (var j = 1 ; j < seqCnt ; j += 1) {
            if (!filterAlphabet.test(str.charAt(i))) {
              break;
            } else if ( ( parseInt(str.charCodeAt(i)) + j) != ( parseInt(str.charCodeAt(i-j))) ) {
              break;
            } else if (j == seqCnt - 1) {
              return true;
            }
          }
        }
      }
      return false;
    }

    valid_module.repetitiveChar = function(str, repCnt) {
      var strLen = str.length,
          roopCount;

      if (repCnt == undefined || repCnt == null) {
        return false;
      }
      if (strLen < repCnt) {
        return false;
      }
      if (repCnt < 2) {
        return false;
      }

      roopCount = strLen - repCnt;
      for (var i = 0 ; i <= roopCount ; i += 1) {
        for (var j = 1 ; j < repCnt ; j += 1) {
          if (str.charAt(i) != str.charAt(i+j)) {
            break;
          } else if (j == repCnt - 1) {
            return true;
          }
        }
      }

      return false;
    }

    valid_module.directory = function(str) {
      var filterAlphabet = /^[A-Za-z0-9\@\#\$\%\&\(\)\_\-]+$/;
      if (filterAlphabet.test(str)) return true;
      else return false;
    };

    valid_module.virtualKeyboard = function(str) {
      var filterAlphabet = /^[A-Za-z0-9\~\-\=\{\}\\\.\"\<\>\?\!\@\#\$\%\^\&\*\(\)\_\+\|\:]+$/;
      if (filterAlphabet.test(str)) return true;
      else return false;
    };

    valid_module.ipsetup_port = function(type, port) {
      if( port === 554 && type=="rtsp" )
        return true;

      if( port === 80 && type=="http" )
        return true;

      if( port <= 65535 && port > 1024 )
        return true;
      else
        return false;
    };

    valid_module.license_key = function(str) {
      var filter = /^[A-Z2345679\-]+$/;

      if(filter.test(str)) return true;
      else return false;
    };

    valid_module.not_support_external_disk_model = function(str) {
      var ipxmx = /^_IPX_[\d]{4}M[4]+$/; // Mx model

      if(ipxmx.test(str)) return true;
      else return false;
    };

    return valid_module;
  })

  .directive('virtualKeyboard', function() {
    return {
      restrict: 'A',
      replace: false,
      scope: {},
      require: 'ngModel',
      link: function (scope, elem, attrs, modelCtrl) {
        modelCtrl.$parsers.push(function(data) {
          var input = data || '';
          var filterAlphabet = /^[A-Za-z0-9\~\-\=\{\}\\\.\"\<\>\?\!\@\#\$\%\^\&\*\(\)\_\+\|\:]+$/;

          if (filterAlphabet.test(input) && input.length > 0) {
            modelCtrl.$setValidity('charecter', true);
          } else {
            modelCtrl.$setValidity('charecter', false);
          }

          return data;
        });

        modelCtrl.$formatters.push(function(data) {
        });
      }
    };
  });
