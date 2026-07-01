/**
 * @author chcha
 */

var ShowInit = function(menu) {
  toptab_visible();

  switch( menu ) {
  case 'CamTitle':
    lang_file(INFO_LANGUAGE,'SETUPCAMTITLE');
    channel_enable();
    break;
  case 'CamImage':
    lang_file(INFO_LANGUAGE,'SETUPCAMIMAGE');
    channel_enable();
    
    $(".cam_image_setup #tab").tabs();
    $(".cam_image_setup #tab").tabs("option","disabled", [2]);
    break;
  case 'CamImageAdvanced':
    lang_file(INFO_LANGUAGE,'SETUPCAMIMAGEADVANCED');
    channel_enable();
    break;
  case 'CamCovert':
    lang_file(INFO_LANGUAGE,'SETUPCAMCOVERT');
    
    var a = $('option');
    for (var i in a) {
      switch (a[i].text) {
      case "NO VIDEO":
        a[i].text = covertOSDMsg0;
        break;
      case "COVERT":
        a[i].text = covertOSDMsg1;
        break;
      }
    }
    channel_enable();
    break;
  case 'CamMotion':
    lang_file(INFO_LANGUAGE,'SETUPCAMMOTION');
    channel_enable();
    if (INFO_MODEL.indexOf('IPX') < 0) {
      $('.interval_setup').hide();
    }
    var a = $('option');
    for (var i in a) {
      if (a[i].text == 'Off') {
        a[i].text = langArray['LTXT_OFF'];
      }
      if (a[i].text == 'On') {
        a[i].text = langArray['LTXT_ON'];
      }
    }
    break;
  case 'CamType':
    lang_file(INFO_LANGUAGE,'SETUPCAMTITLE');
    channel_enable();
    break;
  case 'CamPTZ':
    lang_file(INFO_LANGUAGE,'SETUPCAMPTZ');
    if (INFO_MODEL.indexOf('IPX') < 0) {
      $('.rs485').hide();
    }
    channel_enable();
    break;
  case 'CamTamper':
    lang_file(INFO_LANGUAGE,'SETUPCAMTAMPER');
    channel_enable();
    
    $("#tamper-tabs").tabs();
    break;
  case 'CamPrivMask':
    lang_file(INFO_LANGUAGE,'SETUPCAMPRIVMASK');
    channel_enable();
    
    $("#privmask-tabs").tabs();

    var a = $('option');
    for (var i in a) {
      switch( a[i].text ) {
        case "OFF": 
          a[i].text = langArray['LTXT_OFF'];
          break;
        case "ON": 
          a[i].text = langArray['LTXT_ON'];
          break;
        case "Black": 
          a[i].text = langArray['LTXT_BLACK'];
          break;
        case "White": 
          a[i].text = langArray['LTXT_WHITE'];
          break;
        case "Light Gray": 
          a[i].text = langArray['LTXT_LIGHTGRAY'];
          break;
        case "Dark Gray": 
          a[i].text = langArray['LTXT_DARKGRAY'];
          break;
        case "Yellow": 
          a[i].text = langArray['LTXT_YELLOW'];
          break;
        case "Red": 
          a[i].text = langArray['LTXT_RED'];
          break;
        case "Blue": 
          a[i].text = langArray['LTXT_BLUE'];
          break;
        case "Green": 
          a[i].text = langArray['LTXT_GREEN'];
          break;
      }
    }
    break;
  default:
    break;
  }
};
