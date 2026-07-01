/**
 * @author chcha
 */

$z.v({
  NetIPSetup : {
    init: function() {
      $('#renew').button();
      $('input[type="button"].portsettingbtn').button();

      if(INFO_MODEL.indexOf("IPX") > 0)
      {
        $('#dhcp').click(
        function(){
          if ($("#dhcp").attr("checked") == "checked") {
            $('#dialog_dhcpmsg').dialog('open');  
          }
        });  
      }
    },
    update: function(array) {
      var dhcp = (array['dhcp'] == '1');
      var dhcp_changed = false;

      if ($("#dhcp").attr("checked") != "checked") {
        if (dhcp) {
          dhcp_changed = true;
        } else {
          dhcp_changed = false;
        }
      }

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

      if (dhcp_changed) {
        $('#dhcp').change();
        $('#dhcp').trigger($.Event('change'));
      }

      if ($('#dhcp').prop('checked') == false) {
        this.EnableIpsetup();
      }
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
          /* TODO : is this code ok for IPX, S1-IPX?
          if (INFO_MODEL.indexOf('IPX') < 0) {
            $('#ddnsserver').hide();
            $('#hostname').removeAttr('disabled');
          }
          */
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
          $('#server1').val(array['server1']);
          $('#port1').val(array['port1']);
          $('#security1').val(array['security1']);
          $('#user1').val(array['user1']);
          $('#password1').val(array['password1']);
          $('#testmailto1').val(array['testmailto1']);
        if (INFO_VENDOR =='VIDECON') {
          $('#server2').val(array['server2']);
          $('#port2').val(array['port2']);
          $('#security2').val(array['security2']);
          $('#user2').val(array['user2']);
          $('#password2').val(array['password2']);
          $('#testmailto2').val(array['testmailto2']);
          $('#individual1').val(array['individual1']);
          $('#individual2').val(array['individual2']);
        }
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
    },
    NetSNMP : {
        init: function() {
          $(":radio[name='version']").change(function()
          {
            var selected_value = parseInt($("input[name='version']:checked").val());
            switch(selected_value)
            {
              case 0:
                $z.v.NetSNMP.checkV2(true);
                $z.v.NetSNMP.checkV3(true);
              break;
              case 1:
                $z.v.NetSNMP.checkV2(false);
                $z.v.NetSNMP.checkV3(true);
              break;
              case 2:
                $z.v.NetSNMP.checkV2(true);
                $z.v.NetSNMP.checkV3(false);
              break;
            }
          });

          $('#v3_userid').keyup(function(event){
            var text_userid = this.value.replace(/ /g, '');
            if(text_userid.length > 0)
            {
              $('#v3_user_priv').prop('disabled', false);
              $('#authv3_user_auth').change();
            }
            else
            {
              $('#v3_user_auth').prop('disabled', true);
              $('#v3_user_auth_key').prop('disabled', true);
              $('#v3_user_priv').prop('disabled', true);
              $('#v3_user_priv_key').prop('disabled', true);
            }
          });

          $('#v3_user_priv').change(function(){
            if(this.value == 'NONE')
            {
              $('#v3_user_auth').prop('disabled', true);
              $('#v3_user_auth_key').prop('disabled', true);
              $('#v3_user_priv_key').prop('disabled', true);
            }
            else
            {
              $('#v3_user_auth').prop('disabled', false);
              $('#v3_user_priv_key').prop('disabled', false); 

              $('#v3_user_priv').change();
            }
          });

          $('#v3_user_auth').change(function(){
            if(this.value == 'NONE')
            {
              $('#v3_user_auth_key').prop('disabled', true);
            }
            else
            {
              $('#v3_user_auth_key').prop('disabled', false); 
            }
          });
        },
        update: function(array) {
          //$("input[name='version']:checked").val()
          $("input[name='version'][value="+array['version']+"]").prop('checked', true);
          $("#v2_communitystring").val(array['v2_communitystring']);
          $("#v2_trap_conf_address").val(array['v2_trap_conf_address']);
          $("#v2_trap_conf_communitystring").val(array['v2_trap_conf_communitystring']);
          $("#v3_engineid").text(array['v3_engineid']);
          $("#v3_engineid").val(array['v3_engineid']);
          $("#v3_userid").val(array['v3_userid']);
          $("#v3_user_auth").val(array['v3_user_auth']);
          $("#v3_user_auth_key").val(array['v3_user_auth_key']);
          $("#v3_user_priv").val(array['v3_user_priv']);
          $("#v3_user_priv_key").val(array['v3_user_priv_key']);
          $("#v3_receiver_address").val(array['v3_receiver_address']);

          //$("input[name='version'][value="+array['version']+"]").change();
          
          //$('#v3_userid').keyup();
          //$('#v3_user_priv').change();

          var selected_value = parseInt($("input[name='version']:checked").val());
            switch(selected_value)
            {
              case 0:
                $z.v.NetSNMP.checkV2(true);
                $z.v.NetSNMP.checkV3(true);
              break;
              case 1:
                $z.v.NetSNMP.checkV2(false);
                $z.v.NetSNMP.checkV3(true);
              break;
              case 2:
                $z.v.NetSNMP.checkV2(true);
                $z.v.NetSNMP.checkV3(false);
              break;
            }

          /*if(array['version'] == 2 && array['v3_userid'].length > 0) {
            $('#v3_user_priv').prop('disabled', false);
            if($('#v3_user_priv').val() != 'NONE') {
              $('#v3_user_priv_key').prop('disabled', false);
              $('#v3_user_auth').prop('disabled', false);
            }

            if($('#v3_user_auth').val() != 'NONE') {
              $('#v3_user_auth_key').prop('disabled', false);
            }
          }*/
        },
        userNameChanged: function(event){

        },
        checkV2: function(flag){
          if(typeof(flag) != 'boolean')
          {
            return false;
          }

          $('#v2_communitystring').prop('disabled', flag);
          $('#v2_trap_conf_address').prop('disabled', flag);
          $('#v2_trap_conf_communitystring').prop('disabled', flag);
        },
        checkV3: function(flag){
          if(typeof(flag) != 'boolean')
          {
            return false;
          }

          $('#v3_userid').prop('disabled', flag);
          //$('#v3_user_auth').prop('disabled', flag);
          /*$('#v3_user_auth_key').prop('disabled', flag);
          $('#v3_user_priv').prop('disabled', flag);
          $('#v3_user_priv_key').prop('disabled', flag);*/
          $('#v3_receiver_address').prop('disabled', flag);

          if( flag == true) {
            $('#v3_user_auth').prop('disabled', flag);
            $('#v3_user_auth_key').prop('disabled', flag);
            $('#v3_user_priv').prop('disabled', flag);
            $('#v3_user_priv_key').prop('disabled', flag);
          }

          if( flag == false && $('#v3_userid').val().length > 0) {
            $('#v3_user_priv').prop('disabled', false);
            if($('#v3_user_priv').val() != 'NONE') {
              $('#v3_user_priv_key').prop('disabled', false);
              $('#v3_user_auth').prop('disabled', false);

              if($('#v3_user_auth').val() != 'NONE') {
                $('#v3_user_auth_key').prop('disabled', false);
              }
            }

            
          }
        }
    }

});
