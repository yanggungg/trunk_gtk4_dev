/**************************************************************************
    2013.08 - Seongjae
    ip, port, ttl 적용 
**************************************************************************/
'use strict';

angular.module('webraApp.validate',[])
  .factory('Validate', function () {
    var valid_module = {};

    valid_module.ip = function(ipaddress, type) {
      var valid = /^(22[0-3]|2[0-1][0-9]|[01]?[1-9][0-9]?|[1-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$/;
      
      if(valid.test(ipaddress) || ipaddress == undefined){
        // $('#' + type + '_tooltip').tooltip('hide');
        return false;
      } else {
        // $('#' + type + '_tooltip').tooltip('show');
        return true;
      }

    };

    valid_module.subnetmask = function(ipaddress, type) {
      var valid = /^(25[0-5]|2[0-4][0-9]|[01]?[1-9][0-9]?|[1-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$/;
      
      if(valid.test(ipaddress) || ipaddress == undefined){
        // $('#' + type + '_tooltip').tooltip('hide');
        return false;
      } else {
        // $('#' + type + '_tooltip').tooltip('show');
        return true;
      }

    };

    valid_module.port = function(port, type, min, max) {
      if(min == undefined || max == undefined)
        return false;

      if((port > min && port <= max) || port == undefined || port == 0){
        // $('#' + type + '_tooltip').tooltip('hide');
        return false;
      } else {
        // $('#' + type + '_tooltip').tooltip('show');
        return true;
      }

    };

    valid_module.ttl = function(value, type) {

      if((value > 0 && value <= 255) || value == undefined){
        // $('#' + type + '_tooltip').tooltip('hide');
        return false;
      } else {
        // $('#' + type + '_tooltip').tooltip('show');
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

    function containsCharsOnly(input,chars)
    {
        for (var inx = 0; inx < input.value.length; inx++)
        {
            if (chars.indexOf(input.value.charAt(inx)) == -1)
            {
                return false;
            }
        }
        return true;
    }


    function containsChars(input,chars)
    {
        for (var inx = 0; inx < input.value.length; inx++) 
        {
            if (chars.indexOf(input.value.charAt(inx)) != -1)
            {
            return true;
            }
        }
        return false;
    }

    valid_module.isNum = function(input)  //숫자 체크
    {
      var chars = "0123456789";
      return containsCharsOnly(input,chars);
    }

    valid_module.nameCheck = function(input) //이름체크 - 숫자나 특수문자가 들어가지 않은 값
    {
        var chars = '0123456789~!@#$%^&*()_-+=|{}[]<>,./?';
        return containsChars(input,chars);
    }

    valid_module.specialCharCheck = function(input) //특수문자체크
    {
        var chars = '~!@#$%^&*()_-+=|{}[]<>,./?';
        return containsChars(input,chars);
    }

    valid_module.isPhoneCheck = function(input) //영문체크
    { 
        var chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
        return containsCharsOnly(input,chars);
    }

    valid_module.isPhoneCheck = function(input) //영숫자체크
    { 
        var chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        return containsCharsOnly(input,chars);
    }

    valid_module.isEngNumCheck = function(input) //영숫자체크
    { 
        // var chars = "-.abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
        var pattern =/[^a-zA-Z0-9\-\.]/;
        console.log(input);
        // var pattern = /^[a-zA-Z0-9\-_]+(\.[a-zA-Z0-9\-_]+)*@[a-z0-9]+(\-[a-z0-9]+)*(\.[a-z0-9]+(\-[a-z0-9]+)*)*\.[a-z]{2,4}$/;
        if(pattern.test(input)){
            return true;
        }
        else{
            return false;
        }
        // return containsCharsOnly(input,chars);
    }

    valid_module.isNumDash = function(input) //숫자-체크 (전화번호체크)
    {
        var chars = "-0123456789";
        return containsCharsOnly(input,chars);
    }

    valid_module.isNumComma = function(input) //숫자, 마침표(.)체크
    {
        var chars = ".0123456789";
        return containsCharsOnly(input,chars);
    }
    return valid_module;
  });