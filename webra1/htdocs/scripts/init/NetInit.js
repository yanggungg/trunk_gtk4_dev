/**
 * @author chcha
 */

var ShowInit = function(menu) {
    toptab_visible();
    switch( menu ) {
        case 'NetIPSetup':
            lang_file(INFO_LANGUAGE,'SETUPUSERIPSETUP');
            if ( typeof INFO_IPSETSUPPORT == 'undefined'  ) { // if ip setup is not supported
              $('.c_sp_div_net input[type="button"]').hide();
              $('#dhcp').attr('disabled', 'disabled');
              $('.ipsetting').attr('disabled', 'disabled');
              $('.portsetting').attr('disabled', 'disabled');
            }
            break;
        case 'NetDDNS':
            lang_file(INFO_LANGUAGE,'SETUPUSERDDNS');
            if (INFO_VENDOR === 'S1') {
              $(".hidden_s1").hide();
              $('.show_s1').show();
              $("#dvraddress").attr("disabled", "disabled");
            } else {
              $(".hidden_s1").show();
              $('.show_s1').hide();
            }
            break;
        case 'NetEmail':
            lang_file(INFO_LANGUAGE,'SETUPUSEREMAIL');
            if (INFO_VENDOR != 'VIDECON') {
              $(".mail_header").remove();
              $(".using_email2").remove();
            }
            break;
        case 'NetStatus':
            break;
        case 'NetSecurity':
          $(".network_security_setup #tab").tabs();
          lang_file(INFO_LANGUAGE,'SETUPNETWORKSECURITY');
          break;
        case 'NetSNMP':
          $(".network_security_setup #tab").tabs();
          lang_file(INFO_LANGUAGE,'SETUPNETWORKSECURITY');
          break;
        default:
    }

    var a = $('option');
    for (var i in a) {
      if (a[i].text == 'Off') {
        a[i].text = langArray['LTXT_OFF'];
      }
      if (a[i].text == 'On') {
        a[i].text = langArray['LTXT_ON'];
      }
      if (a[i].text == 'MAX') {
        a[i].text = langArray['LTXT_MAX'];
      }
      if (a[i].text == 'ALLOW LIST') {
        a[i].text = langArray['LTXT_ALLOW_LIST'];
      }
      if (a[i].text == 'DENY LIST') {
        a[i].text = langArray['LTXT_DENY_LIST'];
      }
    }
};
