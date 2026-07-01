/**************************************************************************
    2014.03 - Seongjae
	getLiveJpeg(ch) - LiveJpeg 영상 path return
**************************************************************************/
'use strict';

angular.module('webraApp.mjpeg',['webraApp.ip'])
  .factory('mjpeg', function (IpService, HttpService, Modal_window,$http) {
    var mjpeg = {};
    mjpeg.sync = 0;

    mjpeg.getLiveJpeg = function(ch) {
    	var path;
	   //  $.ajax({
	   //  	//http://192.168.130.32:8080/jpeg.fcgi?api=url&chno=1&q=8 
	  	// 	url: '/jpeg.fcgi?api=url&q=8&chno='+ch,

	  	// 	async : false,
	  	// 	success: function (data) {
	  	// 		var parseData = data.split('=');
	  	// 		path = parseData[3];
	  	// 	
	  	// });
  	  var timestamp = new Date().getTime();
      
	  var urlpath='/cgi-bin/jpeg.fcgi?api=raw&q=8&chno='+ch+"&timestamp="+timestamp;
      // console.log(urlpath);
      // var option = {cache:false};
	  return urlpath;


    };

    return mjpeg;
  });