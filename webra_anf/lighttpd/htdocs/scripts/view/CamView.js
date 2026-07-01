/**
 * @author chcha
 */

function fillWindowForModal(id) {
//  var height = $(document).height();
//  var width = $(window).width();
//  
//  if ($(document.getElementById("dialog_background")).css("display") != 'none')
//    return;
//  
//  $('#dialog_background').css({'width':width, 'height':height});
//  $('#dialog_background').fadeTo("slow",0.3);
  var offset = $("#focus_position").offset();
  $('#' + id).css({'left': offset.left, 'top':offset.top});
  $('#' + id).fadeTo("slow",0.95);
}

function hideModal() {
  //$('#dialog_background').hide();
  $('#dialog_wait').hide();
}

$z.v({
  CamTitle : {
    init: function() {
      $('input#iAllTextTitle').change(function(event){
        $('input[name^="cam_title"]').val($(this).val());
      });
    },
    update: function(array) {
      $z.log('array = ' + array);

      for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
        $('#cam_title'+i).val(array['cam_title'+i]);
      }

      $("input[id^='iAllText']").val('');

      $('#cam_usenum').val(array['cam_usenum']);
    }
  },
  CamImage : {
    init: function() {
      $("input:text").keypress(function(event) {
        if( !isValidKeyNumber(event.which) ) {
          event.preventDefault();
        }
      }).change(function(event) {
        if( !isValidNumRange(this , 0, 100) ) {
          event.preventDefault();
          return;
        }
      });
      /*
            $("input#iAllTextBright").change(function(event) {
                if( !isValidNumRange(this , 0, 100, false) ) {
                    event.preventDefault();
                    return;
                }
                $('input[name^="brightness"]').val($(this).val());
            });

            $("input#iAllTextCont").change(function(event) {
                if( !isValidNumRange(this , 0, 100, false) ) {
                    event.preventDefault();
                    return;
                }
                $('input[name^="contrast"]').val($(this).val());
            });

            $("input#iAllTextTint").change(function(event) {
                if( !isValidNumRange(this , 0, 100, false) ) {
                    event.preventDefault();
                    return;
                }
                $('input[name^="tint"]').val($(this).val());
            });

            $("input#iAllTextColor").change(function(event) {
                if( !isValidNumRange(this , 0, 100, false) ) {
                    event.preventDefault();
                    return;
                }
                $('input[name^="color"]').val($(this).val());
            });
       */

    },
    update: function(array) {
      $z.log('array = ' + array);

      //$("input[id^='iAllText']").val('');
      //$("input[id^='iAllText']").removeAttr('disabled');

      for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
        $('#brightness'+i).val(array['brightness'+i]);        
        $('#contrast'+i).val(array['contrast'+i]);        
        $('#tint'+i).val(array['tint'+i]);        
        $('#color'+i).val(array['color'+i]);
        if (!(array['support'+i] & 1<<1))
          $('#brightness'+i).attr('disabled', 'disabled');
        if (!(array['support'+i] & 1<<2))
          $('#contrast'+i).attr('disabled', 'disabled');
        if (!(array['support'+i] & 1<<4))
          $('#tint'+i).attr('disabled', 'disabled');
        if (!(array['support'+i] & 1<<3))
          $('#color'+i).attr('disabled', 'disabled');
        /*
         * if (parseInt(_flag))
			this.my.removeAttr('disabled');
		else
			this.my.attr('disabled', 'disabled');
         * "IPCAM_IMAGE_BRIGHTNESS" : 1<<1,
		"IPCAM_IMAGE_CONTRAST" : 1<<2,
		"IPCAM_IMAGE_COLOR" : 1<<3,
		"IPCAM_IMAGE_TINT" : 1<<4,*/
      }
    }
  },
  CamImageAdvanced : {
    // TODO: fix all
    cameraImageAdvancedInfo: null,
    c: {},

    init: function() {
      this.cameraImageAdvancedInfo = new CameraImageAdvancedInfo(),
      $z.log('in View, camImageAdvanced init called.');
      c = $z.current;
      this.cameraImageAdvancedInfo.init(this);

    },
    update: function(_array) {
      $z.log('in View, camImageAdvanced update called.');
      this.cameraImageAdvancedInfo.update(_array);
    },
    updateAdvancedSetupInfo: function(_array) {
      // TODO: from control. setup info upload.
      $z.log('in View, UploadAdvancedSetupInfo update called.');
      this.cameraImageAdvancedInfo.ipcamInfoUpdate(_array);
    },
    updateIpcamEnable: function(_array) {
      $z.log('in View, updateIpcamEnable update called.');
      this.cameraImageAdvancedInfo.ipcamEnableUpdate(_array);
    },
    getCurrentChannel: function () {
      return this.cameraImageAdvancedInfo.getChannel();
    },
    refreshHandler: function(_ch, _flag) {
      c.refreshHandler(_ch, _flag);
    },
    sendButtonCmd: function(_ch, _btnCmd) {
      c.sendButtonCmd(_ch, _btnCmd, '1');
    },
    updateSnapshot: function(url) {
      $("#mimgid").attr("src", url);
    }
  },
  CamCompatibility : {
    c: {},
    me: null,
    ch: null,
    select_ch: null,
    model: null,
    onvif_support: null,
    supported_image: null,
    supported_exposure: null,
    imageObject: null,
    exposureObject: null,
    interval: null,
    btnCmd: false,
    copy_setting: null,
    saveflag:0,
    saveArray:{},
    init: function() {
      $('#c_sp_div_menubar_sub').show();
      $('#c_sp_div_contents').show();
      c = $z.current;
      me = this;
      
      this.ch = new DropdownBox("ch");
      this.select_ch = 0;
      for (var i = 0; i < INFO_DVRCHANNEL; i++)
      {
        this.ch.addItem(i, "CH" + (i + 1) + " - " + INFO_CAMTITLE[i]);
      }
      this.ch.setChangeCallback(this.callbackCh);
      this.model = $("#model");
      
      this.copy_setting = new Button("copy_setting");
      this.copy_setting.setClickCallback(this.callbackCopySettingButton);
      $("#dialog_copy_setting").dialog({
        autoOpen : false,
        modal : true,
        resizable :false,
        draggable: false,
        width:350,
        show: "drop",
        hide: "drop",
        title: langArray["LTXT_SETUPCAMCAMSETUP_COPY_SETTINGS_TO"],
        create: function (event,ui) {
          var table = $('<table id="popup_copy_setting">');
          
          var titleLow = $("<tr>");
          table.append(titleLow);
          titleLow.append("<th><input type='checkbox' id='cpCheckBoxAll'>");
          titleLow.append("<th class='popup_cam_title'>" + langArray["LTXT_SETUP_CH"] + "</th>");
          titleLow.append("<th>" + langArray["LTXT_MODEL"] + "</th>");
          titleLow.append("<th>" + langArray["LTXT_FW_VERSION"] + "</th>");
          
          
          for (var i = 0 ; i < INFO_DVRCHANNEL; i++) {
            var tr = $("<tr>");
            tr.append("<td><input type='checkbox' id='cpCheckBox" + i + "'>");
            tr.append("<td>CH" + (i+1) + " - "+ INFO_CAMTITLE[i]);
            tr.append("<td id='cpModel"+ i +"'>" + langArray["LTXT_SETUPCAMCAMSETUP_NOT_CONNECTED"] + "</td>");
            tr.append("<td id='cpSwver"+ i +"'>N/A" + "</td>");
            table.append(tr);
          }
          $(this).append(table);
          
          $(this).append("<div id='copy_to_progress'>");
          
          $("#cpCheckBoxAll").change(function() { // ALL
            $("#copy_to_progress").text("");
            for (var i = 0; i < INFO_DVRCHANNEL; i++) {
              if (!$("#cpCheckBox"+i).prop("disabled")) {
                if( $(this).prop('checked') ) {
                  $("#cpCheckBox"+i).prop('checked', true);
                } else {
                  $("#cpCheckBox"+i).prop('checked', false);
                }
              }
            }
          });
          
          for (var i = 0; i < INFO_DVRCHANNEL; i++) {
            $("#cpCheckBox"+i).change(function() {
              $("#copy_to_progress").text("");
            });
          }
          
        },
        open: function (event, ui) {
          axHandler.hide(true);
          $("#cpCheckBoxAll").prop('checked',false);
          $("#copy_to_progress").text("");
          for (var i = 0; i < INFO_DVRCHANNEL; i++) {
            $("#cpCheckBox"+i).prop('disabled',"disabled");
            $("#cpCheckBox"+i).prop('checked',false);
          }
          c.getCamModelInfo(me.select_ch);
        },       
        close: function (event, ui) {
          var activex = document.getElementById("itxview");
          if (activex) {
            if ($(".cam_image_setup #tab").tabs("option","selected") == 0) {
              axHandler.setForce(false);
              axHandler.appendTo("#image_preview");
              c.connectActivex(c.activex_i, c.activex_p);
            } else if ($(".cam_image_setup #tab").tabs("option","selected") == 1) {
              axHandler.setForce(false);
              axHandler.appendTo("#exposure_preview");
              c.connectActivex(c.activex_i, c.activex_p);
            }            
          }
        },
        buttons: [{
          text : langArray["LTXT_SETUP_APPLY"],
          click : function() {
            var a = new Array()
            for (var i = 0; i < INFO_DVRCHANNEL; i++) {
              if ($("#cpCheckBox"+i).prop('checked')) {
                a.push(i);
              }
            }
            if (a.length == 0)
              return;
            me.sendCopyTo(a);
          }
        }, {
          text : langArray["LTXT_CANCEL"],
          click : function() {
            $(this).dialog('close');
          }
        }]
      });
      
      { //image
        this.imageObject = CompatibilityImageObject;
        
        this.imageObject["IMAGE_ONVIF_BRIGHTNESS"] = new SliderSpinner("brightness");
        this.imageObject["IMAGE_ONVIF_CONTRAST"] = new SliderSpinner("contrast");
        this.imageObject["IMAGE_ONVIF_SHARPNESS"] = new SliderSpinner("sharpness");
        this.imageObject["IMAGE_ONVIF_COLOR"] = new SliderSpinner("color");
        this.imageObject["IMAGE_ONVIF_TINT"] = new SliderSpinner("tint");
        this.imageObject["IMAGE_ONVIF_ROTATION"] = new DropdownBox("mirror");
        this.imageObject["IMAGE_ONVIF_ROTATION"].setChangeCallback(this.callbackImageDropboxChange);
        
        this.imageObject["IMAGE_ONVIF_FOCUS_NEARLIMIT"] = new SliderSpinner("nearlimit");
        this.imageObject["IMAGE_ONVIF_FOCUS_FARLIMIT"] = new SliderSpinner("farlimit");
        this.imageObject["IMAGE_ONVIF_FOCUS_DEFAULTSPEED"] = new SliderSpinner("defaultspeed");
        this.imageObject["IMAGE_ONVIF_FOCUS_ABPOSITION"] = new SliderSpinner("abposition");
        this.imageObject["IMAGE_ONVIF_FOCUS_ABSPEED"] = new SliderSpinner("abspeed");
        this.imageObject["IMAGE_ONVIF_FOCUS_REDISTANCE"] = new SliderSpinner("redistance");
        this.imageObject["IMAGE_ONVIF_FOCUS_RESPEED"] = new SliderSpinner("respeed");
        this.imageObject["IMAGE_ONVIF_FOCUS_COSPEED"] = new SliderSpinner("cospeed");
        this.imageObject["IMAGE_ONVIF_FOCUS_NEAR"] = new Button("focusnear");
        this.imageObject["IMAGE_ONVIF_FOCUS_NEAR"].setClickCallback(this.callbackFocusNearButton);
        this.imageObject["IMAGE_ONVIF_FOCUS_FAR"] = new Button("focusfar");
        this.imageObject["IMAGE_ONVIF_FOCUS_FAR"].setClickCallback(this.callbackFocusFarButton);
        
        this.imageObject["IMAGE_ONVIF_FOCUS_MODE"] = new DropdownBox("focus");
        this.imageObject["IMAGE_ONVIF_FOCUS_MODE"].setChangeCallback(this.callbackImageDropboxChange);
        
        this.imageObject["IMAGE_ONVIF_FOCUS_ONEPUSH"] = new Button("onepush");
        this.imageObject["IMAGE_ONVIF_FOCUS_ONEPUSH"].setClickCallback(this.callbackOneButton);
        this.imageObject["IMAGE_ONVIF_FOCUS_HOME"] = new Button("home");
        this.imageObject["IMAGE_ONVIF_FOCUS_HOME"].setClickCallback(this.callbackHomeButton);
        
        this.imageObject["IMAGE_ONVIF_WB_MODE"] = new DropdownBox("wb");
        this.imageObject["IMAGE_ONVIF_WB_MODE"].setChangeCallback(this.callbackImageDropboxChange);
        this.imageObject["IMAGE_ONVIF_WB_CRGAIN"] = new SliderSpinner("crgain");
        this.imageObject["IMAGE_ONVIF_WB_CBGAIN"] = new SliderSpinner("cbgain");
        this.imageObject["IMAGE_ONVIF_WB_PRESET"] = new DropdownBox("mwb");
        this.imageObject["IMAGE_ONVIF_WB_PRESET"].setChangeCallback(this.callbackImageDropboxChange);
        
        this.imageObject["IMAGE_ONVIF_WDR_MODE"] = new DropdownBox("wdr");
        this.imageObject["IMAGE_ONVIF_WDR_MODE"].setChangeCallback(this.callbackImageDropboxChange);
        this.imageObject["IMAGE_ONVIF_WDR_LEVEL"] = new SliderSpinner("wdrlevel");
        
        this.imageObject["IMAGE_ONVIF_IRCUT"] = new DropdownBox("ircut");
        this.imageObject["IMAGE_ONVIF_IRCUT"].setChangeCallback(this.callbackImageDropboxChange);
        
        this.imageObject["IMAGE_ONVIF_DNN_TOGGLE"] = new DropdownBox("dnn_toggle");
        this.imageObject["IMAGE_ONVIF_DNN_TOGGLE"].setChangeCallback(this.callbackImageDropboxChange);
      }
      
      { // exposure
        this.exposureObject = CompatibilityExposureObject;
        $(".cam_image_setup #tab").tabs("select", 1);
        
        this.exposureObject["EXPOSURE_ONVIF_MODE"] = new DropdownBox("mode");
        this.exposureObject["EXPOSURE_ONVIF_MODE"].setChangeCallback(this.callbackExposureDropboxChange);
        
        this.exposureObject["EXPOSURE_ONVIF_PRIORITY"] = new DropdownBox("priority");
        this.exposureObject["EXPOSURE_ONVIF_PRIORITY"].setChangeCallback(this.callbackExposureDropboxChange);
        
        this.exposureObject["EXPOSURE_ONVIF_MINETIME"] = new SliderSpinner("minetime");
        this.exposureObject["EXPOSURE_ONVIF_MAXETIME"] = new SliderSpinner("maxetime");
        this.exposureObject["EXPOSURE_ONVIF_ETIME"] = new SliderSpinner("etime");
        this.exposureObject["EXPOSURE_ONVIF_MINGAIN"] = new SliderSpinner("mingain");
        this.exposureObject["EXPOSURE_ONVIF_MAXGAIN"] = new SliderSpinner("maxgain");
        this.exposureObject["EXPOSURE_ONVIF_GAIN"] = new SliderSpinner("gain");
        this.exposureObject["EXPOSURE_ONVIF_MINIRIS"] = new SliderSpinner("maxiris");
        this.exposureObject["EXPOSURE_ONVIF_MAXIRIS"] = new SliderSpinner("miniris");
        this.exposureObject["EXPOSURE_ONVIF_IRIS"] = new SliderSpinner("iris");
        /*this.exposureObject["EXPOSURE_ONVIF_BOTTOM"] = new SliderSpinner("bottom");
        this.exposureObject["EXPOSURE_ONVIF_TOP"] = new SliderSpinner("top");
        this.exposureObject["EXPOSURE_ONVIF_RIGHT"] = new SliderSpinner("right");
        this.exposureObject["EXPOSURE_ONVIF_LEFT"] = new SliderSpinner("left");*/
        
        this.exposureObject["EXPOSURE_SLOWSHUTTER"] = new DropdownBox("slowshutter");
        this.exposureObject["EXPOSURE_SLOWSHUTTER"].setChangeCallback(this.callbackExposureDropboxChange);
        this.exposureObject["EXPOSURE_MAXAGC"] = new DropdownBox("maxagc");
        this.exposureObject["EXPOSURE_MAXAGC"].setChangeCallback(this.callbackExposureDropboxChange);
        this.exposureObject["EXPOSURE_DCIRIS"] = new DropdownBox("dc_iris");
        this.exposureObject["EXPOSURE_DCIRIS"].setChangeCallback(this.callbackExposureDropboxChange);
        
        this.exposureObject["EXPOSURE_ONVIF_BLC_MODE"] = new DropdownBox("blc");
        this.exposureObject["EXPOSURE_ONVIF_BLC_MODE"].setChangeCallback(this.callbackExposureDropboxChange);
        this.exposureObject["EXPOSURE_ONVIF_BLC_LEVEL"] = new SliderSpinner("blclevel");
        
        this.exposureObject["EXPOSURE_ANTI_FLICKER"] = new DropdownBox("antiflicker");
        this.exposureObject["EXPOSURE_ANTI_FLICKER"].setChangeCallback(this.callbackExposureDropboxChange);
        this.exposureObject["EXPOSURE_MAX_SHUTTER_50"] = new DropdownBox("max_shutter_50");
        this.exposureObject["EXPOSURE_MAX_SHUTTER_50"].setChangeCallback(this.callbackExposureDropboxChange);
        this.exposureObject["EXPOSURE_MAX_SHUTTER_60"] = new DropdownBox("max_shutter_60");
        this.exposureObject["EXPOSURE_MAX_SHUTTER_60"].setChangeCallback(this.callbackExposureDropboxChange);
        this.exposureObject["EXPOSURE_MAX_SHUTTER_OFF"] = new DropdownBox("max_shutter_off");
        this.exposureObject["EXPOSURE_MAX_SHUTTER_OFF"].setChangeCallback(this.callbackExposureDropboxChange);
      }
      
      { // video stream
        var video_stream_preview = new Button("video_stream_preview");
        video_stream_preview.setClickCallback(this.callbackStreamPresetButton);
      }
      $(".cam_image_setup #tab").tabs("select", 0);
      
      //*
      $('#c_sp_div_menubar_sub').hide();
      $('#c_sp_div_contents').hide();
      //*/
    },
    update: function(array) {
      this.initView();
      this.updateModel(array);
      
      this.supported_image = array["supported_image"];
      this.supported_exposure = array["supported_exposure"];
      this.updateView(array);
      this.supportCheck(this.imageObject, this.supported_image);
      this.supportCheck(this.exposureObject, this.supported_exposure);
      this.updateViewValue(this.imageObject, array);
      this.updateViewValue(this.exposureObject, array);
      
      array = {};
      for (var i in this.imageObject) {
        array[this.imageObject[i].id] = this.imageObject[i].getValue();
      }
      for (var i in this.exposureObject) {
        array[this.exposureObject[i].id] = this.exposureObject[i].getValue();
      }
      return array;
    },
    updateSnapshot: function(url) {
      $(".preview_jpeg").attr("src", url);
    },
    updateModel: function(array) {
      if (array["model"] == "Not connected" || array["model" == undefined]) {
        // for support NOT CONNECT multi lang
        this.model.text(langArray['LTXT_SETUPCAMCAMSETUP_NOT_CONNECTED']);
        this.copy_setting.setEnable(false);
      }
      else {
        this.model.text(array["model"]);
        this.copy_setting.setEnable(true);
      }
    },
    supportCheck: function(objects, supportMask) {
      for (var i in objects) {
        if (objects[i] == null || objects[i] == undefined)
          continue;
        if (objects[i].getObject() == null || objects[i].getObject() == undefined)
          continue;
        
        if ((parseInt(objects[i].getObject().category) & parseInt(supportMask)) != 0)
          objects[i].setEnable(true);
        else {
          objects[i].setEnable(false);
        }
      }
    },
    updateView: function(array) {
      { // image
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_BRIGHTNESS"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_CONTRAST"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_SHARPNESS"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_COLOR"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_TINT"], array);
        this.updateViewDropdown(this.imageObject["IMAGE_ONVIF_ROTATION"], array);
        this.updateViewDropdown(this.imageObject["IMAGE_ONVIF_FOCUS_MODE"], array);
        this.imageObject["IMAGE_ONVIF_FOCUS_ONEPUSH"].setObject(new CompatibilityValueObject(1<<8, 0));
        this.imageObject["IMAGE_ONVIF_FOCUS_HOME"].setObject(new CompatibilityValueObject(1<<21, 0));
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_FOCUS_DEFAULTSPEED"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_FOCUS_NEARLIMIT"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_FOCUS_FARLIMIT"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_FOCUS_ABPOSITION"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_FOCUS_ABSPEED"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_FOCUS_REDISTANCE"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_FOCUS_RESPEED"], array);
        this.imageObject["IMAGE_ONVIF_FOCUS_NEAR"].setObject(new CompatibilityValueObject(1<<27, 0));
        this.imageObject["IMAGE_ONVIF_FOCUS_FAR"].setObject(new CompatibilityValueObject(1<<27, 0));
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_FOCUS_COSPEED"], array);
        this.updateViewDropdown(this.imageObject["IMAGE_ONVIF_WB_MODE"], array);        
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_WB_CRGAIN"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_WB_CBGAIN"], array);
        this.updateViewDropdown(this.imageObject["IMAGE_ONVIF_WB_PRESET"], array);
        this.updateViewDropdown(this.imageObject["IMAGE_ONVIF_WDR_MODE"], array);
        this.updateViewSpinner(this.imageObject["IMAGE_ONVIF_WDR_LEVEL"], array);
        this.updateViewDropdown(this.imageObject["IMAGE_ONVIF_IRCUT"], array);
        this.updateViewDropdown(this.imageObject["IMAGE_ONVIF_DNN_TOGGLE"], array);
      }
      
      { // exposure
        this.updateViewDropdown(this.exposureObject["EXPOSURE_ONVIF_MODE"], array);
        this.updateViewDropdown(this.exposureObject["EXPOSURE_ONVIF_PRIORITY"], array);
        this.updateViewDropdown(this.exposureObject["EXPOSURE_ONVIF_BLC_MODE"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_BLC_LEVEL"], array);
        this.updateViewDropdown(this.exposureObject["EXPOSURE_ANTI_FLICKER"], array);
        this.updateViewDropdown(this.exposureObject["EXPOSURE_MAX_SHUTTER_50"], array);
        this.updateViewDropdown(this.exposureObject["EXPOSURE_MAX_SHUTTER_60"], array);
        this.updateViewDropdown(this.exposureObject["EXPOSURE_MAX_SHUTTER_OFF"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_MINETIME"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_MAXETIME"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_ETIME"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_MINGAIN"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_MAXGAIN"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_GAIN"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_MINIRIS"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_MAXIRIS"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_IRIS"], array);
        /*this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_BOTTOM"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_TOP"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_RIGHT"], array);
        this.updateViewSpinner(this.exposureObject["EXPOSURE_ONVIF_LEFT"], array);*/
        this.updateViewDropdown(this.exposureObject["EXPOSURE_SLOWSHUTTER"], array);
        this.updateViewDropdown(this.exposureObject["EXPOSURE_MAXAGC"], array);
        this.updateViewDropdown(this.exposureObject["EXPOSURE_DCIRIS"], array);
      }
    },
    updateViewSpinner: function(spinner, array) {
      if (spinner == undefined)
        return false;
      if (spinner.id == null || spinner.id == undefined)
        return false;
      spinner.setMinMaxValue(array[spinner.id+"_min"], array[spinner.id+"_max"]);
      
      var object = new CompatibilityValueObject();
      object.category = array[spinner.id+"_category"];
      object.value = array[spinner.id+"_value"];
      object.dependent_category = array[spinner.id+"_dependent_category"];
      spinner.setObject(object);
    },
    updateViewDropdown: function(dropdown, array) {
      if (dropdown == undefined)
        return false;
      if (dropdown.id == null || dropdown.id == undefined)
        return false;
      
      var selected = null;
      var multilang = null;
      
      if (parseInt(array[dropdown.id+"_cnt"]) == 0)
      {
        $("." + dropdown.id).hide();
      }
      for (var i = 0; i < parseInt(array[dropdown.id+"_cnt"]); i++) {
        var object = new CompatibilityOptionObject();
        
        object.category = array[dropdown.id+i+"_category"];
        object.value = array[dropdown.id+i+"_value"];
        object.selected = array[dropdown.id+i+"_selected"];
        if (parseInt(object.selected) == true)
          dropdown.selected = object.value;
        object.dependent_category = array[dropdown.id+i+"_dependent_category"];
        object.enable_category = array[dropdown.id+i+"_enable_category"];
        object.disable_category = array[dropdown.id+i+"_disable_category"];
        object.visible_category = array[dropdown.id+i+"_visible_category"];
        object.invisible_category = array[dropdown.id+i+"_invisible_category"];
        multilang = this.supportMultiLanguage(array[dropdown.id+i+"_caption"]);
        object.caption = multilang;
        
        dropdown.addItem(array[dropdown.id+i+"_value"], multilang, object);
      }
    },
    updateViewValue: function(objects, array) {
      for (var i in objects) {
        if (objects[i] == undefined)
          continue;
        if (objects[i].getObject() == undefined)
          continue;
        
        switch (objects[i].getType()) {
        case "button":
          break;
        case "spinner":
          if (array[objects[i].id] == undefined)
            objects[i].setValue(parseInt(objects[i].getObject().value));
          else
            objects[i].setValue(parseInt(array[objects[i].id]));
          break;
        case "dropdownbox":
          if (array[objects[i].id] == undefined)
            objects[i].setValue(objects[i].selected);
          else
            objects[i].setValue(parseInt(array[objects[i].id]));
          break;
        default:
          break;
        }
      }
    },
    supportMultiLanguage: function(caption) {
      var retstr = '';
      switch (caption) {
      case "NONE":
        retstr = langArray["LTXT_NONE"];
        break;
      case "HORIZONTAL":
        retstr = langArray["LTXT_HORIZONTAL"];
        break;
      case "VERTICAL":
        retstr = langArray["LTXT_VERTICAL"];
        break;
      case "FLIP":
        retstr = langArray["LTXT_FLIP"];
        break;
      case "CONTINUOUS":
        retstr = langArray["LTXT_CONTINUOUS"];
        break;
      case "DAYTIME":
        retstr = langArray["LTXT_DAYTIME"];
        break;
      case "NIGHTTIME":
        retstr = langArray["LTXT_NIGHTTIME"];
        break;
      case "ON":
        retstr = langArray["LTXT_ON"];
        break;
      case "OFF":
        retstr = langArray["LTXT_OFF"];
        break;
      case "AUTO":
        retstr = langArray["LTXT_AUTO"];
        break;
      case "MANUAL":
        retstr = langArray["LTXT_MANUAL"];
        break;
      case "AUTO(WIDE MODE)":
        retstr = langArray["LTXT_AUTO_WIDE_MODE"];
        break;
      case "POSITION":
        retstr = langArray["LTXT_POSITION"];
        break;
      case "DISTANCE":
        retstr = langArray["LTXT_DISTANCE"];
        break;
      case "SPEED":
        retstr = langArray["LTXT_SPEED"];
        break;
      case "HIGH":
        retstr = langArray["LTXT_COMBO_MENU_HIGH"];
        break;
      case "LOW":
        retstr = langArray["LTXT_COMBO_MENU_LOW"];
        break;
      case '0 SEC':
        retstr = langArray['LTXT_0SEC'];
        break;
      case '5 SEC':
        retstr = langArray['LTXT_5SEC'];
        break;
      case '10 SEC':
        retstr = langArray['LTXT_10SEC'];
        break;
      case '15 SEC':
        retstr = langArray['LTXT_15SEC'];
        break;
      case '30 SEC':
        retstr = langArray['LTXT_30SEC'];
        break;
      case '60 SEC':
        retstr = langArray['LTXT_60SEC'];
        break;
      }
      return retstr != '' ? retstr : caption;
    },
    findObjectUseBitmask: function(objects, bitmask){
      var objectArray = new Array(); 
      for (var i in objects) {
        if (objects[i] == undefined)
          continue;
        if (objects[i].getObject() == undefined)
          continue;
        
        if ((parseInt(objects[i].getObject().category) & parseInt(bitmask) ) != 0)
          objectArray.push(objects[i]);
      }
      return objectArray;
    },
    initView: function(){
      for (var i in this.imageObject) {
        $("." + this.imageObject[i].id).show();
        if (this.imageObject[i] != undefined)
          this.imageObject[i].clearObject();
      }
      
      for (var i in this.exposureObject) {
        $("." + this.exposureObject[i].id).show();
        if (this.exposureObject[i] != undefined)
          this.exposureObject[i].clearObject();
      }
    },
    callbackCh: function(index, dummy) {
      if (parseInt(index) != parseInt(me.select_ch))
        if (c.refreshHandler(index) )
          me.select_ch = me.ch.getValue();
        else
          me.ch.setValue(me.select_ch.toString());
    },
    callbackImageDropboxChange: function(index, object) {
      if (object.getObject() == null || object.getObject() == undefined)
        return;
      if (object.getObject().category == null)
        return;
      var targetObject;
      
      targetObject = me.findObjectUseBitmask(me.imageObject, object.getObject().invisible_category);
      for (var i in targetObject) {
        if ( (targetObject[i].getObject().category & object.getObject().dependent_category) > 0)
          $("." + targetObject[i].id).hide();
      }
      targetObject = me.findObjectUseBitmask(me.imageObject, object.getObject().visible_category);
      for (var i in targetObject) {
        if ( (targetObject[i].getObject().category & object.getObject().dependent_category) > 0)
          $("." + targetObject[i].id).show();
      }
      targetObject = me.findObjectUseBitmask(me.imageObject, object.getObject().disable_category);
      for (var i in targetObject) {
        if ( (targetObject[i].getObject().category & object.getObject().dependent_category) > 0)
        targetObject[i].setEnable(false);
      }
      targetObject = me.findObjectUseBitmask(me.imageObject, object.getObject().enable_category);
      for (var i in targetObject) {
        if ( ((targetObject[i].getObject().category & me.supported_image) > 0) &&
        ((targetObject[i].getObject().category & object.getObject().dependent_category) > 0))
        targetObject[i].setEnable(true);
      }
    },
    callbackExposureDropboxChange: function(index, object) {
      if (object.getObject() == null || object.getObject() == undefined)
        return;
      if (object.getObject().category == null)
        return;
      
      targetObject = me.findObjectUseBitmask(me.exposureObject, object.getObject().invisible_category);
      for (var i in targetObject) {
        if ( (targetObject[i].getObject().category & object.getObject().dependent_category) > 0)
          $("." + targetObject[i].id).hide();
      }
      targetObject = me.findObjectUseBitmask(me.exposureObject, object.getObject().visible_category);
      for (var i in targetObject) {
        if ( (targetObject[i].getObject().category & object.getObject().dependent_category) > 0)
          $("." + targetObject[i].id).show();
      }
      targetObject = me.findObjectUseBitmask(me.exposureObject, object.getObject().disable_category);
      for (var i in targetObject) {
        if ( (targetObject[i].getObject().category & object.getObject().dependent_category) > 0)
        targetObject[i].setEnable(false);
      }
      targetObject = me.findObjectUseBitmask(me.exposureObject, object.getObject().enable_category);
      for (var i in targetObject) {
        if ( ((targetObject[i].getObject().category & me.supported_exposure) > 0) &&
        ((targetObject[i].getObject().category & object.getObject().dependent_category) > 0))
        targetObject[i].setEnable(true);
      }
    },
    callbackOneButton:function(_id) {
      me.callButtonCmd("image_focus_one_push");
    },
    callbackHomeButton:function(_id) {
      me.callButtonCmd("image_focus_home");
    },
    callbackFocusNearButton:function(_id) {
      me.callButtonCmd("image_focus_near");
    },
    callbackFocusFarButton:function(_id) {
      me.callButtonCmd("image_focus_far");
    },
    callbackCopySettingButton:function(_id) {
      var activex = document.getElementById("itxview");
      if (activex) {
        try {
          var ret = activex.SessionClose();
        } catch (e) {}
      }
      $("#dialog_copy_setting").dialog('open');
    },
    callbackStreamPresetButton:function(_id) {
      alert("callbackStreamPresetButton");
    },
    callbackConfigureStartButton:function(_id) {
      alert("callbackConfigureStartButton");
    },
    callButtonCmd: function(_cmd) {
      var my = this;
      if (this.btnCmd)
        return false;

      c.sendButtonCmd(me.select_ch, _cmd);

      // var func = function() {c.sendButtonCmd(me.select_ch, _cmd)};
      // if (this.interval != undefined)
      //   return false;
      // this.test = 30;
      // this.btnCmd = true;
      // this.interval = setInterval(func ,1000);
      // setTimeout(this.clearButtonCmd, 30000);
    },
    checkResponse:function(response) {
      if (response == null || response == undefined)
        return true;
      
      if (response == 'DVR In Setup!') {
        alert(langArray['LTXT_ERR_DVRINSETUP']);
        this.clearButtonCmd();
        return true;
      }
      if (response == 'DVR In Arch!') {
        alert(langArray['LTXT_ERR_DVRINARCH']);
        this.clearButtonCmd();
        return true;
      }
      if (response == 'fail') {
        alert("FAIL!");
        this.clearButtonCmd();
        return true;
      }
      //$("#test_text").text(this.test--);
      if (this.test < 0) {
        this.clearButtonCmd();
        return true;
      }
      switch (response) {
      case 0:
        this.clearButtonCmd();
        return true;
      case '1':
        this.clearButtonCmd();
        return true;
      case '2':
        if (this.interval == null)
          return true;
        //axHandler.hide(true);
        //fillWindowForModal("dialog_wait");
        
        return false;
      case '3':
        if (this.interval == null)
          return true;
        //axHandler.hide(true);
        //fillWindowForModal("dialog_wait");
        return false;
      case '4':
        this.clearButtonCmd();
        //alert("REQUIREMENT FAILED!");
      case '5':
        this.clearButtonCmd();
        //alert("TIME OUT!");
        return true;
      default:
        this.clearButtonCmd();
        return true;
      }
    },
    clearButtonCmd: function () {
      if (this.btnCmd) {
        if (this.interval != undefined && this.interval != null) {
          clearInterval(this.interval);
          this.interval = null;
          hideModal();
          //axHandler.setForce(false);
          //axHandler.appendTo("#image_preview");
        }
        this.btnCmd = false;
      }
    },
    cpSettingOpenHandler: function (response) {
      $("#cpCheckBoxAll").removeAttr("disabled");
      for ( var i = 0; i < INFO_DVRCHANNEL; i++) {
        if (response["model" + i ] == "Not connected") {
          $("#cpModel" + i).text(langArray["LTXT_SETUPCAMCAMSETUP_NOT_CONNECTED"]);
        } else {
          $("#cpModel" + i).text(response["model"+i]);
        }
        $("#cpSwver" + i).text(response["swver"+i]);
        if (i != parseInt(response['ch'])) {
          if (parseInt(response['enable'+i])) {
            $("#cpCheckBox" + i).removeAttr("disabled");
          }
        }
        else {
          $("#cpCheckBox"+i).prop('checked', true);
        }
      }
    },
    sendCopyTo: function(array) {
      if (this.saveflag != 0)
        return;
      
      me.saveflag = array.length;
      this.saveArray = array;
      setTimeout(this.sendCopyTimer, 50);
    },
    sendCopyToPrintResult: function (response) {
      if (response == 'DVR In Setup!') {
        $("#copy_to_progress").text(langArray['LTXT_ERR_DVRINSETUP']);
        this.saveflag = -1;
        return false;
      }
      if (response == 'DVR In Arch!') {
        $("#copy_to_progress").text(langArray['LTXT_ERR_DVRINARCH']);
        this.saveflag = -1;
        return false;
      }
    },
    sendCopyTimer : function () {
      if (me.saveflag < 0 ) {
        me.saveflag = 0;
        return;
      }
      else if (me.saveflag == 0) {
        $("#copy_to_progress").text(langArray["LTXT_ERR_SUCCESS"]);
      }
      else if (me.saveflag > 0) {
        $("#copy_to_progress").text(langArray["LTXT_MSG_RUN"] + (me.saveArray[(me.saveArray.length - me.saveflag)] + 1));
        c.sendCopyTo(me.saveArray[(me.saveArray.length - me.saveflag)]);
        me.saveflag--;
        setTimeout(me.sendCopyTimer, 50);
      }
    }
  },
  CamCovert : {
    init: function() {
      $('input[id^="iAllChk"]').prop('checked', false);
    },
    update: function(array) {
      for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
        $('#cv_admin'+i).prop('checked', array['cv_admin'+i] == '1' ? true : false );        
        $('#cv_manager'+i).prop('checked', array['cv_manager'+i] == '1' ? true : false );        
        $('#cv_user'+i).prop('checked', array['cv_user'+i] == '1' ? true : false );        
        $('#cv_logoff'+i).prop('checked', array['cv_logoff'+i] == '1' ? true : false );        
      }

      $('#cvt_disp0').val(array['cvt_disp0']);
      $('#cvt_disp1').val(array['cvt_disp1']);
      $('#cvt_disp2').val(array['cvt_disp2']);
      $('#cvt_disp3').val(array['cvt_disp3']);
    }
  },
  CamMotion : {
    col : 12,
    row : 6,
    area_interval: null,

    motionWidget: {},

    init: function() {
      var chlist = [];

      $("#motion-tab").tabs();

      $("#motion-tab").tabs("select", 1);
      
      $('#c_sp_div_menubar_sub').show();
      $('#c_sp_div_contents').show();
      area_interval = new SliderSpinner("interval");
      $("#motion-tab").tabs("select", 0);
      $('#c_sp_div_menubar_sub').hide();
      $('#c_sp_div_contents').hide();
      
      area_interval.setMinMaxValue(1, 100);
      area_interval.setValue(1); // init
      
/*
      $("#slider-sense_d").slider({
        min: 1,
        max: 10,
        slide: function( event, ui ) {
          $( "#sense_d" ).spinner("value", ui.value );
        }
      });

      $("#sense_d").spinner({
        min: 1,
        max: 10,
        spinner: function( event, ui ) {
          $( "#slider-sense_d" ).slider("value", ui.value );
        }
      });

      $("#slider-sense_n").slider({
        min: 1,
        max: 10,
        slide: function( event, ui ) {
          $( "#sense_d" ).spinner("value", ui.value );
        }
      });

      $("#sense_n").spinner({
        min: 1,
        max: 10,
        increment: 'fast',
        spinner: function( event, ui ) {
          $( "#slider-sense_n" ).slider("value", ui.value );
        }
      });

      
      $('#c_sp_div_menubar_sub').show();
      $('#c_sp_div_contents').show();
      $("#motion-tab").tabs("select", 1);

      var sense_n = new SliderSpinner("sense_n").setMinMaxValue(1,10);

      $('#c_sp_div_menubar_sub').hide();
      $('#c_sp_div_contents').hide();     
      $("#motion-tab").tabs("select", 0);
*/

      for( var ch=0 ; ch < INFO_DVRCHANNEL ; ch++ ) {
        chlist[ch] = ch+1;                
      }            
      makeSelectOptions($('select#chno'), chlist);

      this.registerEvent();
    },
    registerEvent: function(len) {
      var v = this;
      var len = len;

      $('#chno').change(function(event, ui) {
        var c = $z.current;
        var ch = parseInt($(event.target).val());
        c.refreshHandler(ch);
      });

      $('#selectall').click(function(event,ui) {
        v.motionWidget.updateMblockAll('1');
      });

      $('#reverseall').click(function(event,ui) {
        v.motionWidget._updateMblockReverse();
      });

      $('#deleteall').click(function(event,ui) {
        v.motionWidget.updateMblockAll('0');
      });

    },
    updateSnapshot: function(url) {
      $("#mimgid").attr("src", url);
    },
    update: function(array) {
      var ch = parseInt(array['chno']);

      $('select#chno').val(ch);
      $('select#act').val(array['act']);
      $('select#detect').val(array['detect']);

      for( var i=0 ; i < INFO_DVRCHANNEL; i++ ) {
        var c = i+1;
        $('select#act'+c).val(array['act'+c]);
        $('select#detect'+c).val(array['detect'+c]);
      }


        $("#sense_d").empty();
        $("#sense_n").empty();
        // cam_sensmin0
        for( var i=array['cam_sensmin'+ch] ; i <= array['cam_sensmax'+ch] ; i++ ) {
          $("#sense_d").append($("<option>", { value: i, text: i}));
          $("#sense_n").append($("<option>", { value: i, text: i}));
        }

        $("#mini_d").empty();
        $("#mini_n").empty();
        for( var i=array['cam_bl_min'+ch] ; i <= array['cam_bl_num'+ch] ; i++ ) {
          $("#mini_d").append($("<option>", { value: i, text: i}));
          $("#mini_n").append($("<option>", { value: i, text: i}));
        }


      $('select#time_start').val(array['time_start']);
      $('select#time_end').val(array['time_end']);

      $('select#sense_d').val(array['sense_d']);
      $('select#mini_d').val(array['mini_d']);

      $('select#spatial_d').val(array['spatial_d']);
      $('select#temporal_d').val(array['temporal_d']);
      $('select#velocity_d').val(array['velocity_d']);

      $('select#sense_n').val(array['sense_n']);
      $('select#mini_n').val(array['mini_n']);
      
      area_interval.setValue(array['interval']);

      $('select#spatial_n').val(array['spatial_n']);
      $('select#temporal_n').val(array['temporal_n']);
      $('select#velocity_n').val(array['velocity_n']);

      // draw motion blocks
      var area = array['area'];
      var cols = parseInt(array['cam_blockw'+ch]);
      var rows = parseInt(array['cam_blockh'+ch]);
      var mam = parseInt(array['cam_area_method'+ch]);

      if( INFO_MODEL.indexOf("_HDI") >= 0 ) {
        cols = 20;
        rows = 18;
      } else if (INFO_MODEL == "_ANF_0824D" ||
          INFO_MODEL == "_ANF_1648D" ||
          INFO_MODEL == "_ATM_0824D" ||
          INFO_MODEL == "_ATM_1648D") {
        cols = 16;
        rows = 12;
      } else if (INFO_MODEL.indexOf("_HDS") >= 0 ) {
        cols = 48;
        rows = 24;
      } else {
        if ( cols == 0 || rows == 0 ) {
          cols = 12;
          rows = 8;
        }
      }

      $('.area_setup').removeAttr('disabled');
      area_interval.setEnable(true);

      switch(mam) {
      case 1: // rect
      case 3: // cell
        //case 4: // raw stream // TODO test
        this.motionWidget = new MotionLayerWidget(
            '#mblock',
            {
              cols:cols,
              rows:rows,
              selectLimit:4,
              img:$("#mimgid"),
              msgOverflow: langArray['LTXT_MOTION_OVERFLOW'],
              callback: this.updateArea
            }
        );

        $('#mini_d').attr('disabled', 'disabled');
        $('#mini_n').attr('disabled', 'disabled');
        
        this.motionWidget.updateMblock(array);
        break;
      case 2: // polygon (yet)
        //TODO
        break;
      case 0:
        if (this.motionWidget.elem) {
          this.motionWidget.updateMblockAll('0');
          this.motionWidget.elem.selectable('destroy');
        }
        $('.area_setup').attr('disabled', 'disabled');
        area_interval.setEnable(false);
        break;
      case 4: // raw stream
      default:
        this.motionWidget = new MotionCellWidget(
            '#mblock',
            {
              cols:cols,
              rows:rows,
              selectLimit:0,
              img:$("#mimgid"),
              callback: this.updateArea
            }
        );
        this.motionWidget.updateMblock(array);
      break;
      }
    },
    updateArea: function(data) {
      var c = $z.current;
      c.blockChanged(data);
    }
  },
  CamPrivMask : {
    col : 12,
    row : 6,
    area_interval: null,

    init: function() {
      var chlist = [];

      $("#privmask-tab").tabs();

      $("#privmask-tab").tabs("select", 1);
      
      $('#c_sp_div_menubar_sub').show();
      $('#c_sp_div_contents').show();
      $("#privmask-tab").tabs("select", 0);
      $('#c_sp_div_menubar_sub').hide();
      $('#c_sp_div_contents').hide();
      
      /* multilang here for sprintf */
      $("span.lang_area").each( function(i, e) {
        $(e).html(sprintf(langArray['LTXT_AREA_N'], (i+1)));
      });

      langArray['LTXT_AREA_N']
      for( var ch=0 ; ch < INFO_DVRCHANNEL ; ch++ ) {
        chlist[ch] = ch+1;                
      }            
      makeSelectOptions($('select#chno'), chlist);
    },
    updateSnapshot: function(url) {
      $("img#privmaskimg").attr("src", url);
    },
    update: function(array) {
      for( var i=0 ; i < INFO_DVRCHANNEL; i++ ) {
        var c = i+1;
        $('select#act'+c).val(array['act'+c]);
        $('select#maskcolor'+c).val(array['maskcolor'+c]);
        $('select#detect'+c).val(array['detect'+c]);
      }
    }
  },
  CamType : {
    init: function() {
    },
    update: function(array) {
      for( var i=0 ; i < INFO_DVRCHANNEL ; i ++ ) {
        var ch = i+1;

        $('#camtype'+ch).val(array['camtype'+i]);
      }
    }
  },
  CamPTZ : {
    init: function() {
      //adress validate 0~255
      // p/t speed, zoom speed, focus speed, iris speed 0~ 100 term 10
      for (var i = 1 ; i <= 10 ; i++)
      {
        $(".set_speed").append($("<option>").val(i * 10).html(i));
      }
    },
    update: function(array) {
      // protocol list
      var protocolCount = array['prtlstcnt'];
      for (var i = 0 ; i < protocolCount ; i++)
      {
        $(".cam_protocol").append($("<option>").val(array['prtlst' + i]).html(array['prtlst' + i]));
      } 

      for (var i = 0 ; i < INFO_DVRCHANNEL ; i++)
      {
        $("#address" +i).val(array['address' + i]);
        $("#protocol" + i).val(array['protocol' + i]);
        $("#baudrate" + i).val(array['baudrate' + i]);
        
        $("#rs485_" + i).prop("checked", array['rs485_' + i] == "1").trigger('change');

        if ( INFO_MODEL.indexOf("IPX") < 0 ) {
          $("#address" + i).val(array['address' + i]);
          $("#autofocus" + i).val(array['autofocus' + i]);
          $("#ptspeed" + i).val(array['ptspeed' + i]);
          $("#focusspeed" + i).val(array['focusspeed' + i]);
          $("#autoiris" + i).val(array['autoiris' + i]);
          $("#zoomspeed" + i).val(array['zoomspeed' + i]);
          $("#irisspeed" + i).val(array['irisspeed' + i]);
        }
      }
    }
  },
  CamTamper : {
    col : 16,
    row : 12,

    motionWidget: {},

    init: function() {
      var chlist = [];

      for( var ch=0 ; ch < INFO_DVRCHANNEL ; ch++ ) {
        chlist[ch] = ch+1;                
      }            
      makeSelectOptions($('select#chno'), chlist);

      this.registerEvent();
    },
    registerEvent: function(len) {
      var v = this;
      var len = len;

      $('#chno').change(function(event, ui) {
        var c = $z.current;
        var ch = parseInt($(event.target).val());
        c.refreshHandler(ch);
      });

      $('#selectall').click(function(event,ui) {
        v.motionWidget.updateMblockAll('1');
      });

      $('#reverseall').click(function(event,ui) {
        v.motionWidget._updateMblockReverse();
      });

      $('#deleteall').click(function(event,ui) {
        v.motionWidget.updateMblockAll('0');
      });

    },
    updateSnapshot: function(url) {
      $("#tamper_jpegarea").attr("src", url);
    },
    update: function(array) {
      var ch = parseInt(array['chno']);

      $('select#chno').val(ch);

      $('select#rebl_act').val(array['rebl_act']);
      $('select#rebl_time_start').val(array['rebl_time_start']);
      $('select#rebl_time_end').val(array['rebl_time_end']);

      $('select#redirect_mark').val(array['redirect_mark']);
      $('select#redirect_level_d').val(array['redirect_level_d']);
      $('select#redirect_spatial_d').val(array['redirect_spatial_d']);
      $('select#redirect_temporal_d').val(array['redirect_temporal_d']);

      $('select#redirect_level_n').val(array['redirect_level_n']);
      $('select#redirect_spatial_n').val(array['redirect_spatial_n']);
      $('select#redirect_temporal_n').val(array['redirect_temporal_n']);

      $('select#blockage_mark').val(array['blockage_mark']);
      $('select#blockage_level_d').val(array['blockage_level_d']);
      $('select#blockage_spatial_d').val(array['blockage_spatial_d']);
      $('select#blockage_temporal_d').val(array['blockage_temporal_d']);

      $('select#blockage_level_n').val(array['blockage_level_n']);
      $('select#blockage_spatial_n').val(array['blockage_spatial_n']);
      $('select#blockage_temporal_n').val(array['blockage_temporal_n']);

      $('select#defocus_act').val(array['defocus_act']);
      $('select#defocus_time_start').val(array['defocus_time_start']);
      $('select#defocus_time_end').val(array['defocus_time_end']);

      $('select#defocus_mark').val(array['defocus_mark']);
      $('select#defocus_level_d').val(array['defocus_level_d']);
      $('select#defocus_spatial_d').val(array['defocus_spatial_d']);
      $('select#defocus_temporal_d').val(array['defocus_temporal_d']);

      $('select#defocus_level_n').val(array['defocus_level_n']);
      $('select#defocus_spatial_n').val(array['defocus_spatial_n']);
      $('select#defocus_temporal_n').val(array['defocus_temporal_n']);

      // draw motion blocks
      var area = array['rebl_area'];
      var cols = 16;
      var rows = 12;

      this.motionWidget = new MotionCellWidget(
        '#tblock',
        {
          cols:cols,
          rows:rows,
          selectLimit:0,
          img:$("#tamper_jpegarea"),
          callback: this.updateArea
        }
      );
      this.motionWidget.updateMblock(array);
    },
    updateArea: function(data) {
      var c = $z.current;
      c.blockChanged(data);
    }
  }
});
