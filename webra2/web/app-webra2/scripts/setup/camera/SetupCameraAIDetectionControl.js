'use strict';

angular.module('webra.setup.camera.ai_detection', [
    'webra.module.http',
    'webra.widget.multipleselection',
    'webra.module.info'
  ])
  .controller('SetupCameraAIDetectionCtrl', function ($scope, $rootScope, $modal, $log, httpModule, infoModule, languageModule, noticeModal, confirmModal, $http, $location) {
    // define
    $scope.options_channel = new Array($scope.MaxChannel);
    $scope.options_detection_type = [
      {name: languageModule.getString("INTRUSION DETECTION"), value: "idz"},
      {name: languageModule.getString("ILLEGAL PARKING"), value: "ipz"}//,
      // {name: "LPR", value: "lpr"}
    ];
    
    // initializing
    $scope.current = {};
    $scope.current.detection_type = "idz";
    $scope.current.channel = 0;
    $scope.current.today = 0;
    $scope.is_init = false;

    $scope.current.idz = {};
    $scope.current.idz.human = {};
    $scope.current.idz.animal = {};
    $scope.current.idz.vehicle = {};
    $scope.is_closed = false;
    $scope.another_browser_check = false;

    $scope.is_zombie_controller = false;
    $scope.fisheye_status = false;

    var bufferedImage = null;

    infoModule.vendor.indexOf("VIDECON") >= 0 ? $scope.is_show_dlva_counter = true : $scope.is_show_dlva_counter = false;
    $scope.watcher_current_channel = $scope.$watch('current.channel', function(param_new_val, param_old_val){
      // console.log(param_old_val +' -> '+param_new_val);
      _set_dlva_activation(param_old_val, param_new_val, true);
    }, true);

    var _finallize_dlva_setting = function(param_path , aync){
      if ($scope.is_closed == true) {return false;}
      if ($scope.data.dlva == null) {return false;}
      if ($scope.another_browser_check == true) { $scope.another_browser_check = false; return false;}
      if ($rootScope.dlvaLocationChangeHandler != null) {$rootScope.dlvaLocationChangeHandler();}

      scmModule.unregist("INFY_DEEPLEARNING_EVENT_NOTIFY");
      scmModule.unregist("INFY_DEEPLEARNING_OBJECT_NOTIFY");
      scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
      scmModule.unregist("IRET_FACTORY_DEFAULT_NOTIFY");
      scmModule.unregist("INFY_SYSTEM_DATA_LOAD_NOTIFY");
      
      $scope.watcher_current_channel();
      $scope.is_closed = true;
      
      // console.log(param_path);

      var xmlhttp = new XMLHttpRequest();
      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var current_channel = parseInt(document.getElementById("dlva_channel").value);
      var data = {
        dlva: {
          channel: current_channel,
          activate: $scope.data.dlva[current_channel].act
        }
      };

      if( aync == undefined ){
        aync = false;
      }

      xmlhttp.open("POST", "/cgi-bin/webra.fcgi?camera/ai_detection/close?"+timestamp, aync);//the false is for making the call synchronous
      xmlhttp.setRequestHeader("Content-type", "application/json");
      xmlhttp.send(JSON.stringify(data));
    }

    if($rootScope.dlvaLocationChangeHandler == null) {
      if(window.addEventListener == undefined) {
        window.detachEvent('onbeforeunload', _finallize_dlva_setting);
        window.attachEvent('onbeforeunload', function(){_finallize_dlva_setting('addEventListener')});
      }
      else {
        window.removeEventListener('beforeunload', _finallize_dlva_setting);
        window.addEventListener('beforeunload', function(){_finallize_dlva_setting('addEventListener', infoModule.isBeforeUnloadSendByAsync)});
      }
    } else {
      $scope.is_closed = false;
    }

    //location change event.
    $rootScope.dlvaLocationChangeHandler != null ? $rootScope.dlvaLocationChangeHandler() : {};
    $rootScope.dlvaLocationChangeHandler = $rootScope.$on('$locationChangeSuccess', function(event) {
      $rootScope.dlvaLocationChangeHandler();
      _finallize_dlva_setting();
    });

    // dummy data
    var _track_group1_list = ["person"];
    var _track_group2_list = ["bike","car","bus"];
    var _track_group3_list = ["animal"];
    var _track_others_list = [""];

    // var _track_idz_list = ["person", "bicycle", "motorbike", "bus", "car", "bird", "cat", "dog", "others"];
    // var _track_ipz_list = ["bicycle", "motorbike", "bus", "car"];

    $scope.$on('setup:get:data', function(event, data) {
      $scope.initController(data);
    });

    var _converter_int_to_bool = function(param_int) {
      var result = true;

      param_int != 0 ? result = true : result = false;

      return result;
    }

    var _change_color_text_and_stroke = function(param_color) {
      var canvas = document.getElementById("preview");
      var context = canvas.getContext("2d");
      context.strokeStyle=param_color;
      context.fillStyle=param_color;
    }

    var _redraw_roi_area = function(param_canvas){
      var context = param_canvas.getContext("2d");
      var width = param_canvas.width;
      var height = param_canvas.height;
      var roi_data = $scope.data[parseInt(document.getElementById("dlva_channel").value)] == undefined ?
                      $scope.data[$scope.current.channel].roi.split(" ")
                    : $scope.data[parseInt(document.getElementById("dlva_channel").value)].roi.split(" ");
      var roi_converted_top_x = roi_data[0]*width;
      var roi_converted_top_y = roi_data[1]*height;
      var roi_converted_bottom_x = roi_data[2]*width;
      var roi_converted_bottom_y = roi_data[3]*height;
      var roi_converted_width = roi_converted_bottom_x - roi_converted_top_x;
      var roi_converted_height = roi_converted_bottom_y - roi_converted_top_y;

      // context.clearRect(0, 0, width, height);
      if(bufferedImage != null) {
        context.drawImage(bufferedImage, 0, 0, width, height);
      }
      context.beginPath();
      _change_color_text_and_stroke("rgba(0, 0, 0, 0.5)");
      context.fillRect(0, 0, width, height);
      context.clearRect(roi_converted_top_x, roi_converted_top_y, roi_converted_width, roi_converted_height);

      //fill grey out
      // context.fillRect(0, 0, width, roi_converted_top_y);
      // context.fillRect(0, roi_converted_top_y, roi_converted_top_x, roi_converted_height);
      // context.fillRect(roi_converted_top_x+roi_converted_width, roi_converted_top_y, roi_converted_bottom_y, roi_converted_height);
      // context.fillRect(0, roi_converted_bottom_y, width, height-roi_converted_height-roi_converted_top_y);

      context.beginPath();
      _change_color_text_and_stroke("#f9531c");
      context.rect(roi_converted_top_x,
                   roi_converted_top_y,
                   roi_converted_width,
                   roi_converted_height);
      context.stroke();

      context.fillRect(roi_converted_top_x, roi_converted_top_y, 10, 5);
      context.fillRect(roi_converted_top_x, roi_converted_top_y, 5, 10);
      context.fillRect(roi_converted_top_x, roi_converted_top_y+roi_converted_height-5, 10, 5);
      context.fillRect(roi_converted_top_x, roi_converted_top_y+roi_converted_height-10, 5, 10);
      context.fillRect(roi_converted_top_x+roi_converted_width-10, roi_converted_top_y, 10, 5);
      context.fillRect(roi_converted_top_x+roi_converted_width-5, roi_converted_top_y, 5, 10);
      context.fillRect(roi_converted_top_x+roi_converted_width-10, roi_converted_top_y+roi_converted_height-5, 10, 5);
      context.fillRect(roi_converted_top_x+roi_converted_width-5, roi_converted_top_y+roi_converted_height-10, 5, 10);
      context.stroke();
    }

    // canvas event regist
    $scope.is_key_down_left_top = false;
    $scope.is_key_down_right_top = false;
    $scope.is_key_down_left_bottom = false;
    $scope.is_key_down_right_bottom = false;
    $scope.is_key_down_moving = false;

    var _regist_canvas_event = function(){
      var canvas = document.getElementById("preview");

      canvas.addEventListener('mousedown', function(event) {
        var relative_position = canvas.getBoundingClientRect();

        var mouse_x = event.clientX - relative_position.left;
        var mouse_y = event.clientY - relative_position.top;
        var width = canvas.width;
        var height = canvas.height;
        var roi_data = $scope.data[$scope.current.channel].roi.split(" ");
        var roi_converted_top_x = roi_data[0]*width;
        var roi_converted_top_y = roi_data[1]*height;
        var roi_converted_bottom_x = roi_data[2]*width;
        var roi_converted_bottom_y = roi_data[3]*height;
        var roi_converted_width = roi_converted_bottom_x - roi_converted_top_x;
        var roi_converted_height = roi_converted_bottom_y - roi_converted_top_y;

        if((roi_converted_top_x-10 < mouse_x && mouse_x < roi_converted_top_x+10)
          && (roi_converted_top_y-10 < mouse_y && mouse_y < roi_converted_top_y+10)) {
          // fix left top
          $scope.is_key_down_left_top = true;
        }
        else if((roi_converted_top_x+roi_converted_width-10 < mouse_x && mouse_x < roi_converted_top_x+roi_converted_width+10)
          && (roi_converted_top_y-10 < mouse_y && mouse_y < roi_converted_top_y+10)) {
          // fix right top
          $scope.is_key_down_right_top = true;
        }
        else if((roi_converted_top_x-10 < mouse_x && mouse_x < roi_converted_top_x+10)
          && (roi_converted_top_y+roi_converted_height-10 < mouse_y && mouse_y < roi_converted_top_y+roi_converted_height+10)) {
          // fix left bottom
          $scope.is_key_down_left_bottom = true;
        } else if((roi_converted_top_x+roi_converted_width-10 < mouse_x && mouse_x < roi_converted_top_x+roi_converted_width+10)
          && (roi_converted_bottom_y-10 < mouse_y && mouse_y < roi_converted_bottom_y+10)) {
          // fix right bottom
          $scope.is_key_down_right_bottom = true;
        } else if((roi_converted_top_x-10 < mouse_x)
                  && (roi_converted_top_y+10 < mouse_y)
                  && (mouse_x < roi_converted_bottom_x+10)
                  && (mouse_y < roi_converted_bottom_y+10)) {
          $scope.is_key_down_moving = true;
        }

      });

      canvas.addEventListener('mouseup', function(event) {
        $scope.is_key_down_left_top = false;
        $scope.is_key_down_right_top = false;
        $scope.is_key_down_left_bottom = false;
        $scope.is_key_down_right_bottom = false;
        $scope.is_key_down_moving = false;
        // _redraw_roi_area();
      });

      canvas.addEventListener('mouseout', function(event) {
        $scope.is_key_down_left_top = false;
        $scope.is_key_down_right_top = false;
        $scope.is_key_down_left_bottom = false;
        $scope.is_key_down_right_bottom = false;
        $scope.is_key_down_moving = false;
        _redraw_roi_area(canvas);
      })

      canvas.addEventListener('mousemove', function(event) {
        var relative_position = canvas.getBoundingClientRect();
        var context = canvas.getContext("2d");

        var mouse_x = event.clientX - relative_position.left;
        var mouse_y = event.clientY - relative_position.top;
        var width = canvas.width;
        var height = canvas.height;

        if($scope.data[$scope.current.channel] == undefined || $scope.data[$scope.current.channel] == null) {return false;}

        var roi_data = $scope.data[$scope.current.channel].roi.split(" ");
        var roi_converted_top_x = roi_data[0]*width;
        var roi_converted_top_y = roi_data[1]*height;
        var roi_converted_bottom_x = roi_data[2]*width;
        var roi_converted_bottom_y = roi_data[3]*height;
        var roi_converted_width = roi_converted_bottom_x - roi_converted_top_x;
        var roi_converted_height = roi_converted_bottom_y - roi_converted_top_y;
        var roi_converted_width_min = width*(0.2);
        var roi_converted_height_min = height*(0.2);
        var tmp_top_x=0;
        var tmp_top_y=0;
        var tmp_bottom_x=0;
        var tmp_bottom_y=0;
        var tmp_width=0;
        var tmp_height=0;

        if($scope.is_key_down_left_top){
          // fix left top
          tmp_top_x = (mouse_x-5) < 0 ? 0 : (mouse_x-5)/width;
          tmp_top_y = (mouse_y-5) < 0 ? 0 : (mouse_y-5)/height;
          tmp_bottom_x = roi_data[2];
          tmp_bottom_y = roi_data[3];

          tmp_width = (tmp_bottom_x - tmp_top_x)*width;
          tmp_height = (tmp_bottom_y - tmp_top_y)*height;

          if(tmp_width < roi_converted_width_min) {tmp_top_x = roi_data[0];}
          if(tmp_height < roi_converted_height_min) {tmp_top_y = roi_data[1];}

          $scope.data[$scope.current.channel].roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        } else if($scope.is_key_down_right_top){
          // fix right top
          tmp_top_x = roi_data[0];
          tmp_top_y = (mouse_y-5) < 0 ? 0 : (mouse_y-5)/height;
          tmp_bottom_x = (mouse_x+5) > width ? 1 : (mouse_x+5)/width;
          tmp_bottom_y = roi_data[3];

          tmp_width = (tmp_bottom_x - tmp_top_x)*width;
          tmp_height = (tmp_bottom_y - tmp_top_y)*height;

          if(tmp_width < roi_converted_width_min) {tmp_bottom_x = roi_data[2];}
          if(tmp_height < roi_converted_height_min) {tmp_top_y = roi_data[1];}

          $scope.data[$scope.current.channel].roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        } else if($scope.is_key_down_left_bottom){
          //fix left bottom
          tmp_top_x = (mouse_x-5) < 0 ? 0 : (mouse_x-5)/width;
          tmp_top_y = roi_data[1];
          tmp_bottom_x = roi_data[2];
          tmp_bottom_y = (mouse_y+5) > height ? 1 : (mouse_y+5)/height;

          tmp_width = (tmp_bottom_x - tmp_top_x)*width;
          tmp_height = (tmp_bottom_y - tmp_top_y)*height;

          if(tmp_width < roi_converted_width_min) {tmp_top_x = roi_data[0];}
          if(tmp_height < roi_converted_height_min) {tmp_bottom_y = roi_data[3];}

          $scope.data[$scope.current.channel].roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        } else if($scope.is_key_down_right_bottom){
          // fix right bottom
          tmp_top_x = roi_data[0];
          tmp_top_y = roi_data[1];
          tmp_bottom_x = (mouse_x+5) > width ? 1 : (mouse_x+5)/width;
          tmp_bottom_y = (mouse_y+5) > height ? 1 : (mouse_y+5)/height;

          tmp_width = (tmp_bottom_x - tmp_top_x)*width;
          tmp_height = (tmp_bottom_y - tmp_top_y)*height;

          if(tmp_width < roi_converted_width_min) {tmp_bottom_x = roi_data[2];}
          if(tmp_height < roi_converted_height_min) {tmp_bottom_y = roi_data[3];}

          $scope.data[$scope.current.channel].roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        } else if($scope.is_key_down_moving) { 
          tmp_top_x = (mouse_x-(roi_converted_width/2));
          tmp_top_y = (mouse_y-(roi_converted_height/2));
          tmp_bottom_x = (mouse_x+(roi_converted_width/2));
          tmp_bottom_y = (mouse_y+(roi_converted_height/2));
          
          if(tmp_top_x < 0) {
            tmp_top_x = 0;
            tmp_bottom_x = roi_converted_width;
          } 
          
          if(tmp_top_y < 0) {
            tmp_top_y = 0;
            tmp_bottom_y = roi_converted_height;
          }
          
          if(tmp_bottom_x > width) {
            tmp_bottom_x = width;
            tmp_top_x = width-roi_converted_width;
          }
          
          if(tmp_bottom_y > height) {
            tmp_bottom_y = height;
            tmp_top_y = height-roi_converted_height;
          }

          tmp_top_x = tmp_top_x/width;
          tmp_top_y = tmp_top_y/height;
          tmp_bottom_x = tmp_bottom_x/width;
          tmp_bottom_y = tmp_bottom_y/height;

          $scope.data[$scope.current.channel].roi = tmp_top_x+" "+tmp_top_y+" "+tmp_bottom_x+" "+tmp_bottom_y;
        }

        _redraw_roi_area(canvas, bufferedImage);

      });
    }

    function _callback_history_back() {
      noticeModal.show("NOTICE", "The factory reset is executed and the screen returns to the previous page.", "sm");
      setTimeout(function _history_back(){
        window.history.back();
      }, 5000);
    }

    function _callback_switch_gpu_mode(data) {
      var result = data.data.msg;
      if(result == "GPU_FISHEYE" && $scope.data.dlva[$scope.current.channel].act == true) {
        $scope.modal_open('local_switch_wait');
      }
      scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
    }

    var _callback_deeplearning_object = function(data) {
      if($scope.is_key_down == true) {return false;}

      var canvas = document.getElementById("preview");
      var elem_channel = document.getElementById("dlva_channel");
      var elem_channel_val = 0;

      if(canvas == undefined || canvas == null) {return false;}
      if(data.data == undefined || data.data == null) {return false;}
      // if($scope.current.channel != data.data.ch) {return false;}

      var context = canvas.getContext("2d");
      var width = canvas.width;
      var height = canvas.height;

      var tmp_converted_top_x=0;
      var tmp_converted_top_y=0;
      var tmp_converted_bottom_x=0;
      var tmp_converted_bottom_y=0;
      var tmp_converted_width=0;
      var tmp_converted_height=0;
      var tmp_name="";
      var tmp_text="";
      var tmp_text_width=0;
      var tmp_detect_type="";
      var is_skip = false;
      var _enum_menu = ["human", "vehicle", "animal"];

      // get channel value from DOM element. if zombie controller is alive, then can't trust $scope.current.channel value.
      elem_channel == null ? elem_channel_val = 0 : elem_channel_val = parseInt(elem_channel.value);
      if(elem_channel_val != data.data.ch) {return false;}
      
      var previewImage = new Image(width, height);
      previewImage.onload = function(){
        context.clearRect(0, 0, width, height);
        context.drawImage(this, 0, 0, width, height);
        // context.clearRect(0, 0, width, height);
        bufferedImage = this;
        (data.data.ch != elem_channel_val) ? canvas.style.backgroundImage="url(/images/imgfail.jpg)"
        : canvas.style.backgroundImage="url("+data.data.path+")";
        
        canvas.style.backgroundSize = "100% 100%";

        _redraw_roi_area(canvas);

        if($scope.data.dlva == null) {return false;}
        if($scope.data.dlva[$scope.current.channel].act == 0) {return false;}
        for(var i=0; i<data.data.num; i++) {
          tmp_name = data.data[i].name;
          tmp_name=="bicycle" || tmp_name=="motorbike" ? tmp_name="bike"
          :tmp_name=="bird" || tmp_name=="cat" || tmp_name=="dog" || tmp_name=="cow" || tmp_name=="horse" ? tmp_name="animal"
          :tmp_name = data.data[i].name;

          if(_track_group1_list.indexOf(tmp_name) < 0
            && _track_group2_list.indexOf(tmp_name) < 0
            && _track_group3_list.indexOf(tmp_name) < 0) {
            is_skip = true;
          }

          if($scope.current.detection_type == "idz") {
            tmp_detect_type = $scope.data.dlva[$scope.current.channel][$scope.current.detection_type];
            for(var j=0; j<_enum_menu.length; j++) {
              if(tmp_detect_type[_enum_menu[j]] == undefined || tmp_detect_type[_enum_menu[j]] == null) {
                is_skip = true;
                break;
              } else {
                for(var key in tmp_detect_type[_enum_menu[j]].item_list) {
                  if(tmp_name == key && tmp_detect_type[_enum_menu[j]].item_list[key] != 1) {
                    // console.log("tmp_name: "+tmp_name+"\nkey: "+key+"\nis true?: "+tmp_detect_type[_enum_menu[j]].item_list[key]);
                    is_skip = true;
                    break;
                  }
                }
              }
            }
          } else {
            if(tmp_name == "person" || tmp_name == "animal") {
              is_skip = true;
              break;
            }
            tmp_detect_type = $scope.data.dlva[$scope.current.channel][$scope.current.detection_type].item_list;
            for(var key in tmp_detect_type) {
              if(tmp_name == key && tmp_detect_type[key] != 1) {
                is_skip = true;
                break;
              }
            }
          }

          if(is_skip == true) {continue;}
          tmp_converted_top_x=(width*data.data[i].image.top.x);
          tmp_converted_top_y=(height*data.data[i].image.top.y);
          tmp_converted_bottom_x=(width*data.data[i].image.bottom.x);
          tmp_converted_bottom_y=(height*data.data[i].image.bottom.y);
          tmp_converted_width=tmp_converted_bottom_x-tmp_converted_top_x;
          tmp_converted_height=tmp_converted_bottom_y-tmp_converted_top_y;

          tmp_text=tmp_name + "(" + data.data[i].confidence + "%)";
          tmp_text_width=context.measureText(tmp_name + "(" + data.data[i].confidence + "%)").width+2;

          context.beginPath();
          context.lineWidth = "1";

          _track_group1_list.indexOf(tmp_name) >= 0 ? _change_color_text_and_stroke("#ff0000")
          : _track_group2_list.indexOf(tmp_name) >= 0 ? _change_color_text_and_stroke("#ffff00")
          : _track_group3_list.indexOf(tmp_name) >= 0 ? _change_color_text_and_stroke("#00ff00")
          : _change_color_text_and_stroke("#0000ff");

          context.rect(tmp_converted_top_x,
            tmp_converted_top_y,
            tmp_converted_width,
            tmp_converted_height);

          context.stroke();

          context.fillRect(tmp_converted_top_x,
                          tmp_converted_top_y < 12 ? 0 : tmp_converted_top_y-12,
                          tmp_text_width+2, 12);

          context.fillStyle="#000000";

          context.fillText(tmp_text,
                          tmp_converted_top_x+2,
                          tmp_converted_top_y < 9 ? 9 : tmp_converted_top_y-2);
          context.stroke();
        }
      }

      if (data.data.ch != elem_channel_val) {
        previewImage.src = "/images/imgfail.jpg";
      } else {
        previewImage.src = data.data.path;
      }


    }

    var _callback_deeplearning_event = function(data) {
      if($scope.is_key_down == true) {return false;}

      var _change_color_text_and_stroke = function(param_color) {
        var canvas = document.getElementById("preview");
        var context = canvas.getContext("2d");
        context.strokeStyle=param_color;
        context.fillStyle=param_color;
      }

      var canvas = document.getElementById("preview");
      // var context = canvas.getContext("2d");
      
      if(canvas == undefined || canvas == null) {return false;}

      var width = canvas.width;
      var height = canvas.height;

      var tmp_converted_top_x=0;
      var tmp_converted_top_y=0;
      var tmp_converted_bottom_x=0;
      var tmp_converted_bottom_y=0;
      var tmp_converted_width=0;
      var tmp_converted_height=0;

      if (data.data.object.ch != $scope.current.channel) {
        // this event is not about current channel.
        return false;
      }

      canvas.style.backgroundImage="url("+data.data.image.path+")";
      canvas.style.backgroundSize = "100% 100%";

    }

    $scope.check_intrusion_animal = function(){
      // $scope.intrusion_animal != $scope.intrusion_animal;
      var is_intrusion_animal_checked = $scope.is_intrusion_animal_checked();
      var animal_item_cnt = $scope.current.idz.animal_item_cnt;
      for(var i=0; i<animal_item_cnt; i++) {
        $scope.current.idz.animal[i].value = !is_intrusion_animal_checked;
        // console.log($scope.current.idz.animal[i].key+" "+$scope.current.idz.animal[i].value);
      }
    }

    $scope.is_all_checked = function(param_category) {
      var result = true;

      for(var key in $scope.data.dlva[$scope.current.channel].idz[param_category].item_list) {
        if($scope.data.dlva[$scope.current.channel].idz[param_category].item_list[key] == false) {
          result = false;
          break;
        }
      }

      return result;
    }

    $scope.check_intrusion_vehicle_all = function(event){
      var is_intrusion_vehicle_checked = event.target.checked;

      for(var data in $scope.data.dlva[$scope.current.channel].idz.vehicle.item_list) {
        // $scope.data.dlva[$scope.current.channel].idz.vehicle.item_list[data] = is_intrusion_vehicle_checked;
        is_intrusion_vehicle_checked == true ? $scope.data.dlva[$scope.current.channel].idz.vehicle.item_list[data] = 1
         : $scope.data.dlva[$scope.current.channel].idz.vehicle.item_list[data] = 0;
      }
    }

    $scope.check_ipz_all = function(event) {
      var is_ipz_checked = event.target.checked;

      for(var data in $scope.data.dlva[$scope.current.channel].ipz.item_list) {
        console.log(data);
        // $scope.data.dlva[$scope.current.channel].ipz.item_list[data] = is_ipz_checked;
        is_ipz_checked == true ? $scope.data.dlva[$scope.current.channel].ipz.item_list[data] = 1
          : $scope.data.dlva[$scope.current.channel].ipz.item_list[data] = 0;
      }
    }

    function _open_0_channel(){
      setTimeout(function() {
        httpModule.post('camera/ai_detection/open', {
          dlva: {
            targ_channel: 0
          }
        }).then(function(response_success){
          console.log("dlva_ch_stored_in_sess: " + response_success.data.data.dlva.dlva_ch_stored_in_sess);
          if(response_success.data.data.dlva.dlva_ch_stored_in_sess >= 0) {
            noticeModal.show("NOTICE", 
                             "Can't change AI Detection setting because executing on another browser.",
                             "sm", function () {
                                setTimeout(function(){
                                  $scope.another_browser_check = true;
                                  history.back();
                                }, 500)}
                            );
          }
        }, function(response_error){
          setTimeout(function _open_after_500msec(){
            _open_0_channel()
          }, 500);
        });
      }, 500);
    }

    $scope.initController = function(data) {
      var canvas = document.getElementById("preview");
      $scope.is_activated_dlva = infoModule.activated_license.is_activated_dlva;

      for(var i = 0; i < $scope.MaxChannel; i++) {
        $scope.options_channel[i] = {
          value: i,
          label: 'CH'+(i+1)+' - '+infoModule.getCameraTitle()["name"+i],
          title: infoModule.getCameraTitle()["name"+i]
        };
      }
      $scope.current.today = 0;

      $scope.current.idz.human = $scope.data.dlva[$scope.current.channel].idz.human.item_list;
      $scope.current.idz.animal = $scope.data.dlva[$scope.current.channel].idz.animal.item_list;
      $scope.current.idz.vehicle = $scope.data.dlva[$scope.current.channel].idz.vehicle.item_list;

      $scope.data.dlva[$scope.current.channel].idz.vehicle.all_checked = $scope.is_all_checked("vehicle");

      $scope.change_channel();
      $scope.callback_change_day();

      scmModule.regist("INFY_DEEPLEARNING_EVENT_NOTIFY", _callback_deeplearning_event);
      scmModule.regist("INFY_DEEPLEARNING_OBJECT_NOTIFY", _callback_deeplearning_object);
      scmModule.regist("IRET_FACTORY_DEFAULT_NOTIFY", _callback_history_back);
      scmModule.regist("INFY_SYSTEM_DATA_LOAD_NOTIFY", _callback_history_back);
      scmModule.regist("INFY_SWITCH_UX_GPU_MODE", _callback_switch_gpu_mode);
      scmModule.start();

      // Select Sunday
      $scope.selectDays = 0;
      $scope.schedule_data = {};

      $scope.initDays();
      $scope.pageInit(data);

      _regist_canvas_event();
      _redraw_roi_area(canvas);
      if ($scope.is_init == false) {
        // _set_dlva_activation($scope.current.channel, $scope.current.channel, false);
        _open_0_channel();

        $scope.is_init = true;
      }
    }

    $scope.initDays = function() {
      for(var week = 0 ; week < 7 ; week ++ ) {
        $scope.schedule_data[week] = "";
        for(var ch = 0 ; ch < infoModule.max_channel ; ch ++ ) {
          for(var i = 0 ; i < 24 ; i ++ ) {
            $scope.schedule_data[week] += $scope.data[ch].sched[i + parseInt(week * 24)];
          }
        }
      }

      $scope.changeDays();
    };

    $scope.modal_open = function (name) {
      //param_menu: 0-image/exposure 1-stream
      var modalInstance;

      name == "dlva_guide" ? modalInstance = init_modal('views/modal/camerasetup/dlva_guide.html', 'dlvaGuideCtrl', 'md')
      : name == "route_license" ? modalInstance = init_modal('views/modal/route_license.html', 'routeLicenseCtrl', 'md')
      : name == "switch_ai_detection" ? modalInstance = init_modal('views/modal/confirm.html', 'switchAIDetectionCtrl', 'md')
      : name == "switch_wait" ? modalInstance = init_modal('views/modal/wait.html', 'switchWaitCtrl', 'sm')
      : name == "local_switch_wait" ? modalInstance = init_modal('views/modal/switch_gpu_mode.html', 'localSwitchWaitCtrl', 'md')
      : {};

      modalInstance.result.then(function () {
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };

    var init_modal = function(url, ctrl, size, text) {
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        scope: $scope,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        resolve: {
          text: function() {
            return text;
          }
        }
      })

      $rootScope.$broadcast('player:hide');

      return modalInstance;
    };

    var updatePixel = function() {
      for(var ch = 0 ; ch < infoModule.max_channel ; ch ++ ) {
        $scope.data[ch].sched = "";
        for(var week = 0 ; week < 7 ; week ++ ) {
          for(var i = 0 ; i < 24 ; i ++ ) {
            $scope.data[ch].sched += $scope.schedule_data[week][i + parseInt(ch*24)];
          }
        }
      }
    };

    $scope.callbackDLVAGuide = function(){
      $scope.modal_open('dlva_guide');
    }

    $scope.daysCallback_func = function(data) {
      $scope.schedule_data[$scope.selectDays] = data;
      updatePixel();
    };

    $scope.changeDays = function() {
      var data = {
        "data" : $scope.schedule_data[$scope.selectDays]
      }
      $scope.$broadcast("selectable:pixel_update:record", data);

      updatePixel();
    };

    $rootScope.$on('$locationChangeStart', function(event) {
      scmModule.unregist("INFY_DEEPLEARNING_EVENT_NOTIFY");
      scmModule.unregist("INFY_DEEPLEARNING_OBJECT_NOTIFY");
      scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
      scmModule.unregist("IRET_FACTORY_DEFAULT_NOTIFY");
      scmModule.unregist("INFY_SYSTEM_DATA_LOAD_NOTIFY");
    });

    $scope.change_channel = function(){
      // console.log($scope.current.channel);
      $scope.init_canvas();
      ($scope.data.profile.bm_support_camera & 1 << $scope.current.channel) == 0 ? $scope.itx_camera = false : $scope.itx_camera = true;

      var _list_detection_type = ['idz',
                                  'ipz'//,
                                  //'lpr'
                                 ];

      for(var i=0; i<_list_detection_type.length; i++) {
        if($scope.data.dlva[$scope.current.channel][_list_detection_type[i]].act == true) {
          $scope.current.detection_type = _list_detection_type[i];
        }
      }
    }

    $scope.init_canvas = function(){
      var canvas = document.getElementById("preview");
      var context = canvas.getContext("2d");

      canvas.style.backgroundImage="url(/images/imgfail.jpg)";
      canvas.style.backgroundSize = "100% 100%";

      context.fillStyle="#000000";
      context.fillRect(0, 0, canvas.width, canvas.height);
    }

    $scope.change_activation = function(){
      // if($scope.data[$scope.current.channel].act == 0) {return false;};
      var _list_detection_type = ['idz',
                                  'ipz'//,
                                  //'lpr'
                                 ];
      var _current_activate = $scope.data.dlva[$scope.current.channel].act;
      var _current_detection_type = $scope.current.detection_type;
      var _current_activation_cnt = 0;
      var activeString = "";
      var noticeString = languageModule.getString("The AI detection function supports up to %d cameras only.\nCurrently activated channel : %s");

      var timestamp = new Date().getTime() + new Date().getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = '/cgi-bin/webra.fcgi?camera/ai_detection/get_fisheye_act';
      url = url + "?" + timestamp + rand;
      httpModule.get(url, "")
        .then(function(data){
          // console.log(data);
          var fisheye_data = data.data.data.fisheye_act;
          for(var ch = 0; ch < $scope.MaxChannel; ch++) {
            if(fisheye_data[ch] == true) {
              $scope.fisheye_status = true;
            }

            if($scope.data.dlva[ch].act == true) {
              _current_activation_cnt++;
              if($scope.current.channel != ch) {
                activeString == "" || activeString == null ? activeString += ("CH"+(ch+1))
                                                            : activeString += (", CH"+(ch+1));
              }
            }
          }

          $scope.fisheye_status=true;

          //16CH : MAX 2 / 4/8CH : MAX 4
          if(_current_activation_cnt > 2) {
            noticeString = sprintf(noticeString, 2, activeString);
            noticeModal.show("NOTICE", noticeString, "md");
            $scope.data.dlva[$scope.current.channel].act = 0;
          }
          //  else if($scope.MaxChannel != 16 && _current_activation_cnt > 4) {
          //   noticeString = sprintf(noticeString, 4, activeString);
          //   noticeModal.show("NOTICE", noticeString, "md");
          //   $scope.data.dlva[$scope.current.channel].act = 0;
          // }

          if(!$scope.is_activated_dlva && _current_activate == true) {
            $scope.modal_open('route_license');
            $scope.data.dlva[$scope.current.channel].act = 0;
          }
    
          if($scope.data.dlva[$scope.current.channel].act == true && $scope.fisheye_status == true) {
            $scope.modal_open("switch_ai_detection");
            $scope.data.dlva[$scope.current.channel].act = 0;
          }
    
          if($scope.data.dlva[$scope.current.channel].act == true) {
            if(_current_detection_type == 'idz') {
              $scope.data.dlva[$scope.current.channel].idz.act = true;
              $scope.data.dlva[$scope.current.channel].ipz.act = false;
            } else {
              $scope.data.dlva[$scope.current.channel].idz.act = false;
              $scope.data.dlva[$scope.current.channel].ipz.act = true;
            }
          } else {
            $scope.data.dlva[$scope.current.channel].idz.act = false;
            $scope.data.dlva[$scope.current.channel].ipz.act = false;
          }
    
          // _set_dlva_activation($scope.current.channel, $scope.current.channel);
        }, function(data){
          // console.log(data);
          alert("Failed to Network communication");
        });

    }
    
    $rootScope.$on('switch:aidetection', function(event, data) {
      
      var params = {
        switch_data: {
          channel: $scope.current.channel,
          fisheye_act: 0,
          // dlva_act: $scope.data.dlva[$scope.current.channel].act
          dlva_act: 1
        }
      }
  
      httpModule.post('camera/switch_ai_detection', params)
      .then(function _success_switch_ai_detection() {
        scmModule.unregist("INFY_SWITCH_UX_GPU_MODE");
        $scope.modal_open("switch_wait");
      }, function _fail_switch_ai_detection() {
        /* DO NOTHING */
      });
    });

    var _set_dlva_activation = function(param_old_channel, param_new_channel, param_is_channel_changed){
      var _old_channel = param_old_channel;
      var _new_channel = param_new_channel;
      if($scope.data.dlva == null) {return false;}

      httpModule.post('camera/ai_detection/change', {
        dlva: {
          orig_channel: _old_channel,
          targ_channel: _new_channel
        }
      }).then(function(response_success){
        // console.log(response_success);
      }, function(response_error){
        setTimeout(function _change_after_500msec(){
          _set_dlva_activation(param_old_channel, param_new_channel);
        }, 500);
      });

    }

    $scope.current_detection_type = function() {
      $scope.data.dlva[$scope.current.channel].idz.act == true ? $scope.current.detection_type = 'idz'
      : $scope.data.dlva[$scope.current.channel].ipz.act == true ? $scope.current.detection_type = 'ipz'
      : $scope.data.dlva[$scope.current.channel].lpr.act == true ? $scope.current.detection_type = 'lpr'
      : {}
    }

    var _get_schedule = function(param_day) {
      var result = "";
      var start_day = param_day*24;
      var end_day = (param_day+1)*24;
      for(var ch=0; ch<$scope.MaxChannel; ch++) {
        for(var i=start_day; i<end_day; i++) {
          result += $scope.data[ch].sched[i];
        }
      }

      return result;
    }

    var _replaceAt = function(param_orig_data, param_data, ch, day) {
      var result = param_orig_data;
      var start_of_part_data = day*24;
      var end_of_part_data = (day+1)*24;

      result = param_orig_data.substring(0, start_of_part_data)
             + param_data.substring(ch*24, (ch+1)*24)
             + param_orig_data.substring(end_of_part_data, param_orig_data.length);
      return result;
    }

    $scope.callback_change_day = function(){
      $scope.$broadcast("selectable:area_change:ai_detection", _get_schedule($scope.current.today));
    }

    $scope.update_model = function(data){
      // $scope.$broadcast("selectable:pixel_update:event", $scope.data[$scope.current.channel].sched);

      for(var ch=0; ch<$scope.MaxChannel; ch++) {
        $scope.data[ch].sched = _replaceAt($scope.data[ch].sched, data, ch, $scope.current.today);
      }
    }

})
.controller('dlvaGuideCtrl', function($scope, $modalInstance, text) {
  $scope.close = function () {
    $modalInstance.dismiss('cancel');
  };

  $scope.ok = function () {
    $modalInstance.dismiss();
  };
})

.controller('routeLicenseCtrl', function($scope, $modalInstance, $location) {
  $scope.cancel = function () {
    $modalInstance.dismiss('cancel');
  };

  $scope.ok = function () {
    setTimeout(function _location_change_to_license(){
      $location.path('/setup/system/license');
    }, 500);

    $modalInstance.dismiss();
  };
})

.controller('switchAIDetectionCtrl', function($scope, $modalInstance, $http, $rootScope, languageModule, httpModule, noticeModal) {
  $scope.modal_text = languageModule.getString("You can not use the features such as the AI detection and the Fisheye Dewarping at the same time.\nThe configured Fisheye Dewarping will be automatically relieved in order to activate the feature of the AI detection.\nDo you want to continue?");

  $scope.close = function() {
    $modalInstance.dismiss('cancel');
  };

  $scope.ok = function() {
    $scope.testDeviceStatus(
        function() {
          $rootScope.$broadcast('switch:aidetection');
          $modalInstance.dismiss();
        },
        function() {

        });
  };

  $scope.testDeviceStatus = function(successCallback, failCallback) {
    var url = "/cgi-bin/webra.fcgi?device";

    var timestamp = new Date().getTime() + new Date().getMilliseconds();
    var rand = Math.floor(Math.random() * 10000) + 1;
    url = url + "?" + timestamp + rand;
    httpModule.get(url, "").
      then(
        function(data) {
          if (data.data.data.device.status.status == 1) {
            successCallback();
          } else {
            if (data.data.data.device.status.status == 5) {
              // arch
              noticeModal.show('NOTICE', 'NVR Archiving is being configured by local administrator.!', 'sm');
            } else {
              noticeModal.show('NOTICE', 'NVR setup is being configured by local administrator.!', 'sm');
            }
            failCallback();
          }
        }
      );
  };
})

.controller('switchWaitCtrl', function($scope, $modalInstance){
  setTimeout(function switch_reload(){
    window.location.reload();
  }, 3000);
})

.controller('localSwitchWaitCtrl', function($scope, $modalInstance){
  setTimeout(function switch_reload(){
    window.location.reload();
  }, 5000);
});
