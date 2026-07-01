'use strict';

angular.module('webra.ptz', [
  ])
  .controller('PtzCtrl', function ($scope) {

  $scope.init = function() {
    $scope.selChannel = 0;
    $scope.radioModel = 0;
    $scope.presetData = new Array();
    for( var i = 0 ; i < 16 ; i++ ) {
      var tmp = {
        "no" : i,
        "name" : "PRESET"+i
      }
      $scope.presetData.push(tmp);
    }
    //console.log($scope.presetData);
  };

  $scope.changeChannel = function() {

  };

  $scope.removePreset = function(index) {
    //console.log("removePreset : " + index);
  };

  $scope.goPreset = function(index) {
    //console.log("goPreset : " + index);
  };

});
