/**
 * @author chcha
 */

$z.v({
  NetIPSetup : {
    init: function() {
      $('#renew').button();
      $('input[type="button"].portsetting').button();
    },
    update: function(array) {
      var dhcp = (array['dhcp'] == '1');
      $('#dhcp').prop('checked', dhcp);
      $('#ipaddress').val(array['ipaddress']);
      ipaddr = array['ipaddress'].split('.');
      $('#ipaddressA').val(ipaddr[0]);
      $('#ipaddressB').val(ipaddr[1]);
      $('#ipaddressC').val(ipaddr[2]);
      $('#ipaddressD').val(ipaddr[3]);

      $('#subnetmask').val(array['subnetmask']);
      subnetmask = array['subnetmask'].split('.');
      $('#subnetmaskA').val(subnetmask[0]);
      $('#subnetmaskB').val(subnetmask[1]);
      $('#subnetmaskC').val(subnetmask[2]);
      $('#subnetmaskD').val(subnetmask[3]);

      $('#gateway').val(array['gateway']);
      gateway = array['gateway'].split('.');
      $('#gatewayA').val(gateway[0]);
      $('#gatewayB').val(gateway[1]);
      $('#gatewayC').val(gateway[2]);
      $('#gatewayD').val(gateway[3]);

      $('#ddns1server').val(array['ddns1server']);
      ddns1server = array['ddns1server'].split('.');
      $('#ddns1serverA').val(ddns1server[0]);
      $('#ddns1serverB').val(ddns1server[1]);
      $('#ddns1serverC').val(ddns1server[2]);
      $('#ddns1serverD').val(ddns1server[3]);

      $('#ddns2server').val(array['ddns2server']);
      ddns2server = array['ddns2server'].split('.');
      $('#ddns2serverA').val(ddns2server[0]);
      $('#ddns2serverB').val(ddns2server[1]);
      $('#ddns2serverC').val(ddns2server[2]);
      $('#ddns2serverD').val(ddns2server[3]);

      $('#rtspport').val(array['rtspport']);
      $('#netserviceport').val(array['netserviceport']);

      $('#maxtx').val(array['maxtx']);
      $('#ddns').val(array['ddns']);

      $('#dhcp').trigger($.Event('change'));
    },
    EnableIpsetup: function() {
      $('#renew').attr('disabled', 'disabled');
      $('.ipsetting').removeAttr('disabled');
    },
    DisableIpsetup: function() {
      $('#renew').removeAttr('disabled');
      $('.ipsetting').attr('disabled', 'disabled');
    }
  },
    NetDDNS : {
        init: function() {
        },
        update: function(array) {
          ddnsServerIndex = 0;

          if (INFO_VENDOR === 'S1') {
            $('#ddnson').val(array['ddnson']);
            $('#ddnsservers1').val(array['ddnsserver']);
            $('#dvraddress').val(array['hostname']);
            $('#s1_p2pEnable').val(array['s1_p2pEnable']);
          } else {
            $('#ddnsserver').empty();
            for (i = 0 ; i < array['cfg_count'] ; i += 1) {
              if (array['ddnsserver'] == array['cfg_' + i + '_server']) {
                ddnsServerIndex = i;
              }
              option = $('<option>')
                .val(i)
                .html(array['cfg_' + i + '_server'].toLowerCase());
              $('#ddnsserver').append(option);
            }

            $('#ddnson').val(array['ddnson']);
            $('#ddnsserver').val(ddnsServerIndex );
            $('#ddnsservers1').val(array['ddnsserver']);

            $('#ddnsserver').trigger($.Event('change'));
          }
        },
        showCurrentDdnsServer: function (array) {
          $('#hostname').val(array['hostname']);
          $('#username').val(array['username']);
          $('#passwd').val(array['passwd']);

          array['hostname_on'] == '0' ? $('#hostname').attr('disabled', 'disabled') : $('#hostname').removeAttr('disabled');
          array['username_on'] == '0' ? $('#username').attr('disabled', 'disabled') : $('#username').removeAttr('disabled');
          array['passwd_on'] == '0' ? $('#passwd').attr('disabled', 'disabled') : $('#passwd').removeAttr('disabled');
          $('#dvraddress').attr('disabled', 'disabled');
          if (INFO_MODEL.indexOf('IPX') < 0) {
            $('#ddnsserver').hide();
            $('#hostname').removeAttr('disabled');
          }
          this.changeNVRAddress()
        },
        changeNVRAddress: function() {
          if( $('#dvraddress').val.length >= 1 ) {
            $('#dvraddress').val( $('#hostname').val() + "."
                + $('#ddnsserver option')[$('#ddnsserver').val()].text.toLowerCase() );
          }
        }
    },
    NetEmail : {
        init: function() {
        },
        update: function(array) {
            $('#server').val(array['server']);
            $('#port').val(array['port']);
            
            $('#security').val(array['security']);
            
            $('#user').val(array['user']);
            $('#password').val(array['password']);
            $('#testmailto').val(array['testmailto']);            
        }
        
    },
    NetStatus : {
        init: function() {
            
        },
        update: function(array) {
        }        
    },
    NetSecurity: {
      init: function() {
        $('#table_filter input').attr('disabled', 'disabled');
        
        $('#dialog_filter').dialog({
          autoOpen: false,
          modal: true,
          resizable: false,
          draggable: false,
          show: "drop",
          hide: "drop",
          me: null,
          c: null,
          mode: null,
          filterIdx: null,
          
          open: function(event, ui) {
            me = $(this);
            mode = me.data('mode');
            c = me.data('c');
            filterIdx = $(this).data('filterIdx');
            if(mode == 'add') {
              me.dialog('option', 'title', langArray["LTXT_SETUP_ADD"]);
              $('#diag_filter_type').val('8');
              $('#dialog_filter .addr').val('0');
            } else if (mode == 'edit') {
              me.dialog('option', 'title', langArray["LTXT_EDIT"]);
              $('#diag_filter_type').val(c.m.data['filter_type' + filterIdx]);
              ipaddr = c.m.data['filter_addr' + filterIdx].split('.');
              $('#diag_filter_addr_a').val(ipaddr[0]);
              $('#diag_filter_addr_b').val(ipaddr[1]);
              $('#diag_filter_addr_c').val(ipaddr[2]);
              $('#diag_filter_addr_d').val(ipaddr[3]);
            } else {
              me.dialog('close');
            }
          },
          buttons: [{
            text: langArray['LTXT_OK'],
            click: function() {
              addr = $('#diag_filter_addr_a').val() + '.'
                   + $('#diag_filter_addr_b').val() + '.'
                   + $('#diag_filter_addr_c').val() + '.'
                   + $('#diag_filter_addr_d').val();
              if(mode == 'add') {
                c.m.addFilter(filterIdx, $('#diag_filter_type').val(), addr);
              } else {
                // edit
                c.m.editFilter(filterIdx, $('#diag_filter_type').val(), addr);
              }
              c.v.update(c.m.data);
              $(this).dialog('close');
            }
          },
          {
            text: langArray['LTXT_CANCEL'],
            click: function() {
              $(this).dialog('close');
            }
          }]
        });
      },
      update: function(array) {
        $('#srtspon').val(array['srtspon']);
        $('#srtsp_method').val("SEED_128")
          .keypress( function(e) {
            return false;
          })
          .focus( function(e) {
            $(this).blur();
          });
        //$('#srtsp_method').val(array['srtsp_method']);
        $('#httpson').val(array['httpson']);
        $('#httpauth_method').val(array['httpauth_method']);
        $('#filter_enable').val(array['filter_enable']);
        $('#filter_opmode').val(array['filter_opmode']);
        
        for (var i = 0 ; i < 8 ; i += 1) {
          switch (array['filter_type' + i]) {
          case '0':
            $('#filter_type' + i).val("");
            break;
          case '8':
            $('#filter_type' + i).val("NETWORK(A CLASS)");
            break;
          case '16':
            $('#filter_type' + i).val("NETWORK(B CLASS)");
            break;
          case '24':
            $('#filter_type' + i).val("NETWORK(C CLASS)");
            break;
          case '32':
            $('#filter_type' + i).val("IP ADDRESS");
            break;
          case undefined:
          case '':
            $('#filter_type' + i).val("");
            $('#filter_addr' + i).val("");
            continue;
          }
          
          $('#filter_addr' + i).val(array['filter_addr' + i]);
        }
        
        var e = jQuery.Event("change");
        $('#filter_enable').trigger(e);
      },
      ipfilterEnable: function(onOff) {
        if ($('#filter_enable').val() == 0) {
          // OFF
          $('#filter_opmode').attr('disabled', 'disabled');
          $('#table_filter td').attr('disabled', 'disabled');
          $('#table_filter input:button').attr('disabled', 'disabled');
        } else {
          // ON
          $('#filter_opmode').removeAttr('disabled');
          $('#table_filter td').removeAttr('disabled');
          $('#table_filter input:button').removeAttr('disabled');
        }
      },
      displayButtons: function(cnt) {
        cnt = parseInt(cnt);
        $('#table_filter input:button').hide();
        for (var i = 0; i < cnt ; i += 1) {
          
          $('#table_filter #edit' + i).show();
          $('#table_filter #delete' + i).show();
        }
        $('#table_filter #add' + (cnt)).show();
      }
    }
});
