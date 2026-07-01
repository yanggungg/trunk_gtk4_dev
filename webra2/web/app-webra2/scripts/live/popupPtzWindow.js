angular.module('LivePopup', [
    'player',
    'webraApp.mjpeg',
    'webra.module.cookie',
    'webra.module.browser'
  ])
  .controller('popupPtzWindowCtrl', function ($scope, cookieModule, mjpeg, browserModule) {

  $scope.initSlider = function() {
  	$scope.slidertest = 100;

    $( "#slider" ).slider({
    	value: $scope.slidertest,
    	min : 1,
    	max : 256,
    	step: 1,
      	slide: function( event, ui ) {
          setTimeout(function(){
          	$scope.$apply(function() {
          	  $scope.slidertest = ui.value;
          	});


          },10);

      	},
      	stop: function(){
      		//console.log("stop slider");
      	}
    });
    $("#slider").width("400");

    $scope.slidertest = $( "#slider" ).slider( "value" );
  };

  $scope.sliderChange = function() {

  };

  $scope.ptzchange = function(){
  	//console.log("ptz value change")
	$( "#slider" ).slider( "value", $scope.slidertest);
  };

  $scope.ptzminus = function(){
  	//console.log("ptz minus click")
  	$scope.slidertest = parseInt($scope.slidertest - 1);

  	$( "#slider" ).slider( "value", $scope.slidertest);
  };

  $scope.ptzplus = function(){
  	//console.log("ptz plus click")
  	$scope.slidertest = parseInt($scope.slidertest) + 1;

  	$( "#slider" ).slider( "value", $scope.slidertest);
  };
});
