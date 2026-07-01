'use strict';

angular.module('webra.module.draw', [
  ])
  .factory('Draw', function($timeout, httpModule) {
    var draw = {};
    draw.CUSTOM_DRAW = -1;
    draw.THUMBNAIL_DRAW_DFAULT = 0;
    draw.THUMBNAIL_CROP_DEFAULT = 1;
    draw.THUMBNAIL_CROP_ORIGINAL_RATIO = 2;

    draw.FILL_CANVAS = 3;
    draw.FILL_IMG = 4;

    draw.getThumbnail = function(ch,time){
      var thumbnail = {
        "ch" : 
        {
          "channel": ch,
          "year": time.localYear(),
          "month": time.localMonth(),
          "day": time.localDate(),
          "hour": time.localHours(),
          "minute": time.localMinutes(),
          "second": time.localSeconds()
        }
      }

      return httpModule.post("jpeg/raw", thumbnail);
    }

    function _get_scaled_canvas(source, ratio){
      var c = document.createElement('canvas');
      var ctx = c.getContext('2d');
      var w = source.width*ratio.x;
      var h = source.height*ratio.y;
      c.width = w;
      c.height = h;
      ctx.drawImage(source,0,0,w,h);
      return(c);
    }

    function _get_XY_ratio( orig, compare ){
      // orig, compare is canvas or img( or has width/height attr)
      // result is orig * ratio == compare 
      var ratio = {
        x : 0,
        y : 0
      };

      ratio.x = compare.width/orig.width ;
      ratio.y = compare.height/orig.height;

      return ratio;

    }


    
    function _thumbnail_draw_default(param_img, canvas, coords, after_draw) {
      return function() {
        var context = canvas.getContext("2d");

        context.drawImage(param_img, 0, 0,  canvas.width, canvas.height);
        context.strokeStyle = "#ff0000"
        context.lineWidth = 3;
        context.strokeRect(
          coords[0].x*canvas.width, 
          coords[0].y*canvas.height, 
          (coords[1].x-coords[0].x)*canvas.width, 
          (coords[1].y-coords[0].y)*canvas.height);
        
        if( after_draw != undefined ){
          after_draw();
        } 
      }
    }

    function _thumbnail_crop_default(param_img, canvas, coords, after_draw) {
      return function() {
        var context = canvas.getContext("2d");
        
        if(coords[0].x*100 > 20 || coords[1].x*100 < 80 || coords[0].y*100 > 20 || coords[1].y*100 < 80) {
          context.drawImage(
            param_img, 
            coords[0].x*param_img.width, 
            coords[0].y*param_img.height, 
            (coords[1].x-coords[0].x)*param_img.width, 
            (coords[1].y-coords[0].y)*param_img.height,
            (canvas.width*0.2), 
            0, 
            (canvas.width*0.6), 
            canvas.height);
        } else {
          context.drawImage(
            param_img, 
            coords[0].x*param_img.width, 
            coords[0].y*param_img.height, 
            (coords[1].x-coords[0].x)*param_img.width, 
            (coords[1].y-coords[0].y)*param_img.height,
            coords[0].x*canvas.width, 
            coords[0].y*canvas.height, 
            (coords[1].x-coords[0].x)*canvas.width, 
            (coords[1].y-coords[0].y)*canvas.height);
        }

        if( after_draw != undefined ){
          after_draw();
        } 
      }
    }

    function _thumbnail_crop_original_ratio(param_img, canvas, coords, after_draw){
      return function() {
        var context = canvas.getContext("2d");
        var crop_original_width = ( coords[1].x * param_img.width ) - ( coords[0].x * param_img.width ),
        crop_original_height = ( coords[1].y * param_img.height ) - ( coords[0].y * param_img.height );

        var drawing_width = 0 , drawing_height = 0;


        //x기준으로 확대/축소
        var x_ratio = canvas.width / crop_original_width;
        drawing_width = x_ratio * crop_original_width;
        drawing_height = x_ratio * crop_original_height;
        canvas.height = drawing_height;

        
        context.drawImage(
          param_img, 
          coords[0].x*param_img.width, 
          coords[0].y*param_img.height, 
          crop_original_width, 
          crop_original_height,
          0, 
          0, 
          drawing_width, 
          drawing_height);
        
        if( after_draw != undefined ){
          after_draw();
        } 
      }
    }

    function _fill_canvas(param_img, canvas, coords, after_draw) {
      return function() {
        var context = canvas.getContext("2d");

        var ratio  = _get_XY_ratio(canvas ,param_img);
        var scaled_canvas = _get_scaled_canvas(param_img , ratio);

        // context.imageSmoothingEnabled = true;
        context.drawImage(
          scaled_canvas,
          0,0,
          canvas.width,canvas.height
        );
        
        if( after_draw != undefined ){
          after_draw();
        } 
      }
    }

    function _fill_img(param_img, img, coords, after_draw) {
      return function() {
        img.src = param_img.src;

        if( after_draw != undefined ){
          after_draw();
        } 
      }
    }

    draw.drawBase64Image =  function(drawingData){
      /*
        drawingData
        {
          image,  : drawing image(base64) * 
          mode,  : drawing mode constant
          canvas, : painted canvas object( vanila javascript obejct ) * 
          coords, : crop or paint sqaure area( [ { x : n , y : m }... ])
          after_draw : after drawing event
          onload : onload function
          draw_fail : draw faile function => wrong image
        }
      */
      var img = new Image();
      switch ( drawingData.mode ){
        case draw.THUMBNAIL_DRAW_DFAULT :
          img.onload = _thumbnail_draw_default(img, drawingData.canvas, drawingData.coords, drawingData.after_draw); 
          break;
        case draw.THUMBNAIL_CROP_DEFAULT : 
          img.onload = _thumbnail_crop_default(img, drawingData.canvas, drawingData.coords, drawingData.after_draw);
          break;
        case draw.THUMBNAIL_CROP_ORIGINAL_RATIO : 
          img.onload = _thumbnail_crop_original_ratio(img, drawingData.canvas, drawingData.coords, drawingData.after_draw);
          break;
        case draw.FILL_CANVAS : 
          img.onload = _fill_canvas(img, drawingData.canvas, drawingData.coords, drawingData.after_draw);
          break;
        case draw.FILL_IMG : 
          img.onload = _fill_img(img, drawingData.canvas, drawingData.coords, drawingData.after_draw);
          break;
        case draw.CUSTOM_DRAW :
        default :
          if( !drawingData.onload ){
            console.warn("you should contain onload function in param");
            return false;
          }
          img.onload = drawingData.onload(img, canvas, coords, after_draw);
          break;
      }
      
      img.onerror = function(){
        console.warn("image load fail! please check image source.");
        if( drawingData.draw_fail ){
          drawingData.draw_fail();
        }
      }

      img.src = "data:image/jpg;base64," + drawingData.image;
      
      
    }

    return draw;
  })
