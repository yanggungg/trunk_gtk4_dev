/**************************************************************************
    2013.08 - Seongjae - IPX 소스 적용
**************************************************************************/
'use strict';

angular.module('webra.module.ip',[])
  .factory('ipModule', function () {
    var ipService = {};

  // '1.1.1.1' -> { 1, 1, 1, 1 }
  ipService.stringToArray = function(string) {
    var array = string.split('.');

    if (typeof string != 'string') return false;
    if (!ipService.checkArray(array)) return false;

    return array;
  };

  // { 1, 1, 1, 1 } -> '1.1.1.1'
  ipService.arrayToString = function(array) {
    if (!ipService.checkArray(array)) return false;

    return array[0] + '.' + array[1] + '.' + array[2] + '.' + array[3];
  };

  // { 1, 1, 1, 1 } -> 16843009
  ipService.arrayToUint = function(array) {
    if (!ipService.checkArray(array)) return false;
    return ((((((+array[0])*256)+(+array[1]))*256)+(+array[2]))*256)+(+array[3]);
  };

  // 16843009 -> { 1, 1, 1, 1 }
  ipService.uintToArray = function(uint) {
    var array = new Array();

    if (isNaN(parseInt(uint))) return false;

    array[3] = uint % 256; uint = Math.floor(uint/256);
    array[2] = uint % 256; uint = Math.floor(uint/256);
    array[1] = uint % 256; uint = Math.floor(uint/256);
    array[0] = uint % 256;

    return array;
  };

  // '1.1.1.1' -> 16843009
  ipService.stringToUint = function(string) {
    return ipService.arrayToUint(ipService.stringToArray(string));
  };

  // 16843009 -> '1.1.1.1'
  ipService.uintToString = function(uint) {
    var array = ipService.uintToArray(uint);
    return ipService.arrayToString(array);
  };

  ipService.checkArray = function(array) {

    if (array.length != 4) return false;
    for (var i in array) {
      array[i] = parseInt(array[i]);
      // IE 8에서 왜 isNaN 동작을 안하지...
      // if (isNaN(array[i])) return false;
      if (array[i] > 0xff) return false;
    }
    return true;
  };

    return ipService;
  });