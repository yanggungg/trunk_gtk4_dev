'use strict';

angular.module('webra.setup.camera.title', [
  ])
  .controller('SetupCameraTitleCtrl', function ($scope, $rootScope, languageModule) {
    $scope.$on('setup:get:data', function(event, data) {
      // $scope.data = data;
      // $scope.initController(data);
    });

    $scope.initController = function(data) {
      //console.log("init View Controller - Camera Title");

      $scope.chs = new Array();
      $scope.originalData = angular.copy(data);
      for(var i = 0; i < $scope.MaxChannel; i++) {
        //console.log($scope.data[i]);
        $scope.chs.push($scope.data[i]);
      }

      $scope.pageInit($scope.data);
    };

    $scope.table_row = function(ch){
      return {'camera_table_header_even': (ch % 2 == 0), 'camera_table_header': (ch % 2 == 1)};
    }

    $scope.name_check = function(value) {
      var pattern = /[\`\~\!\$\%\^\&\*\+\=\|\\\{\}\[\]\"\'\:\'\<\>\,\?\;\/]+/gi;

      if(pattern.test(value)){
        //$scope.$emit('setup:validate', true, languageModule.getString("Please Enter valid name"));
        return false;
      }

      //$scope.$emit('setup:validate', false, "");
      return true;
    };

    $scope.updateTitle = function(index, val){
      if(val == undefined){
        //$scope.valid_name = true;
        $scope.data[index].name = $scope.originalData[index].name;
        return;
      }else {
        var is_all_title_valid = true;
        var is_all_title_not_empty = true;
        for(var i=0; i<$scope.MaxChannel; i++) {
          // console.log(i + ' ' +$scope.chs[i].name + ' ' +$scope.name_check($scope.chs[i].name));
          is_all_title_valid = Boolean(is_all_title_valid & $scope.name_check($scope.chs[i].name));
        }

        if(is_all_title_valid === true) {
          $scope.$emit('setup:validate', false, "");
        } else {
          $scope.$emit('setup:validate', true, languageModule.getString("Contains special characters in field!"));
        }

        //$scope.name_check(val);
        $scope.data[index].name = $scope.chs[index].name;
      }
    };

    // $scope.changeData = function() {
    //   for(var i = 0 ; i < $scope.MaxChannel ; i++ ) {
    //     $scope.data[i] = $scope.data.title[i];
    //   }
    // }

    // var init_parse = function() {
    //   $scope.data.title = new Array();
    //   for(var i = 0 ; i < $scope.MaxChannel ; i++ ) {
    //     $scope.data.title.push($scope.data[i]);
    //   }
    // };

    // $scope.check = function() {
    //   //console.log($scope.data);
    // };


    // //테스트 코드 지울것.
    // $scope.showCircles = true;
    // $scope.circles = [];
    // $scope.circleRenderer = function(el, data) {
    //   // Set the data for some circles
    //   var d = el.selectAll('circle').data($scope.circles);
    //   d.enter()
    //   .append('circle')
    //   .attr('cx', 500 / 2)
    //   .attr('cy', 500 / 2)
    //   .style('fill', function() {
    //     return 'rgb(' + parseInt(Math.random() * 255) + ','
    //       + parseInt(Math.random() * 255) + ','
    //       + parseInt(Math.random() * 255) + ')';
    //   })
    //   .transition().duration(1000)
    //   .attr('cx', function(d) {
    //     return d.cx;
    //   }).attr('cy', function(d) {
    //     return d.cy;
    //   }).attr('r', function(d) {
    //     return d.r;
    //   });
    //   d.exit()
    //   .transition().duration(1000)
    //   .attr('cx', 500 / 2)
    //   .attr('cy', 500 / 2)
    //   .attr('r', 0)
    //   .remove();
    // };
    // $scope.addCircles = function() {
    //   for (var i = 0; i < 100; i++) {
    //     $scope.circles.push({
    //       cx: Math.random() * 500,
    //       cy: Math.random() * 500,
    //       r: Math.random() * 5
    //     });
    //   }
    // };
    // $scope.clearCircles = function() {
    //   $scope.circles = [];
    // };
    // $scope.toggleCircleVisibility = function() {
    //   $scope.showCircles = !$scope.showCircles;
    // };


  });
