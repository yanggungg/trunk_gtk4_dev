/**************************************************************************
    2013.09

**************************************************************************/
'use strict';

angular.module('webra.module.capacity',[
  ])
  .factory('capacityModule', function () {
    var Capacity = {};
    var tmp_msg = "";

    Capacity.Conversion = function(val) {
      var capa = {
        "value" : val,
        "unit" : ""
      };

      var num = parseInt(val);

      var b = 0;
      if(capa.value >= 1024*1024*1024) {
        capa.unit = "TB";
        b = num / 1024 / 1024 / 1024;
        //capa.value = Capacity.roundXL(capa.value/1024/1024/1024 , 1);
      } else if(capa.value >= 1024*1024){
        capa.unit = "GB";
        b = num / 1024 / 1024;
        //capa.value = Capacity.roundXL(capa.value/1024/1024 , 1);
      } else {
        capa.unit = "MB";
        b = num / 1024;
        //capa.value = Capacity.roundXL(capa.value/1024 , 1);
      }

      capa.value = b.toFixed(1);

      return capa;
    };

    return Capacity;
  });