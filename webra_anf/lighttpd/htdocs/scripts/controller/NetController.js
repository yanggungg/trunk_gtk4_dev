/**
 * @author chcha
 */

var EmailTester = function(opts) {
  this.opts = {
    loading: '/images/images/busy.gif'
  };

  $.extend( this.opts, opts );

  this.init = function() {
  };

  this.run = function(arr) {
    this.test(arr);
  };

  this.test = function(arr) {
    var settings = {};
    var data = [];
    $.extend(data, arr);

    data.push({name:'menu', value:'network.testemail'});
    data.push({name:'action', value:'set_setup'});

    if( $z.debug ) {
      data.push({ name:'debug', value:1});
    }

    settings.url = '/cgi-bin/webra_fcgi.fcgi';
    settings.type = 'POST';
    settings.data = data;

    settings.beforeSend = function(xhr, setting) {
    };

    settings.success = function(response) {
      if( response ) {
        if( response.indexOf("Send Error") >= 0 ) {
          return false;
        } else {
          var array = encode_to_array(response);

          if( parseInt(array['test_message']) == 1) {
            alert(errSuccess);
          } else {
            alert(errFail);
          }
          return true;
        }
      }

      return false;
    };

    settings.complete = function() {
    };

    jQuery.ajax(settings);
  };
}

$z.c({
  NetIPSetup: {
    actionUrl : '/cgi-bin/webra_fcgi.fcgi',
    registerEvent : function() {
      var c = this;

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
      });

      $('#renew').click(function() {
         $('#dialog_pleasewait').dialog('option', 'title', langArray['LTXT_SETUPUSERIPSETUP_RENEW']);
         c.updateTips(langArray['LTXT_NETWORKSERVER_RESTART']);
         c.buttonCmdProc(1);
      });

      $('#rtsp_autoport').click(function() {
         c.buttonCmdProc(2);
      });

      $('#rtsp_removeport').click(function() {
         c.buttonCmdProc(3);
      });

      $('#net_autoport').click(function() {
         c.buttonCmdProc(4);
      });

      $('#net_removeport').click(function() {
         c.buttonCmdProc(5);
      });

      $('#dialog_dhcpmsg').dialog({
        autoOpen: false,
        modal: true,
        show: 'drop',
        hide: 'drop',
        title: langArray['LTXT_NOTICE'],
        width: '450px',
        resizable: false,
        draggable: false,
        closeOnEscape: false,
        autoResize: true,
        buttons: [{
          text: langArray['LTXT_OK'],
          click: function() {
           $('#dialog_dhcpmsg').dialog('close');
          }
        }]
      });

      $('#dialog_pleasewait').dialog({
        autoOpen: false,
        modal: true,
        show: 'drop',
        hide: 'drop',
        title: langArray["LTXT_WAIT"],
        width: '450px',
        resizable: false,
        draggable: false,
        closeOnEscape: false,
        autoResize: true,
        me: null,
        open: function(event, ui) {
          $('.ui-dialog-titlebar-close').hide();
          c.updateTips(langArray['LTXT_MSG_WAIT'], true);
        },
        close: function(event, ui) {
          $.scm.UnregistCallback(SCMMSG['IRET_SCM_REG_RTSP'], c.CbRetRegistRtsp);
          $.scm.UnregistCallback(SCMMSG['IRET_SCM_RMV_RTSP'], c.CbRetRemoveRtsp);
          $.scm.UnregistCallback(SCMMSG['IRET_SCM_REG_WEB'], c.CbRetRegistWeb);
          $.scm.UnregistCallback(SCMMSG['IRET_SCM_RMV_WEB'], c.CbRetRemoveWeb);
          $.scm.UnregistCallback(SCMMSG['IRET_SCM_DHCP_RENEW'], c.CbRetDhcpRenew);
          $.scm.UnregistCallback(SCMMSG['IRET_SCM_APPLY_NETINFO'], c.CbRetApplyNetinfo);
          $(this).dialog('option', 'title', langArray["LTXT_WAIT"]);
          c.updateTips(langArray['LTXT_MSG_WAIT'], true);
        },
        buttons: [{
          id: "dialogOk",
          text: langArray["LTXT_OK"],
          click: function() {
            var me = this;
          }
        }]
      });

      $('#dialogOk').click(function() {
        $('#dialog_pleasewait').dialog('close');
      });

    },
    updatePortCmdError : function(param, flag) {
      var errorCode = parseInt(param);
      switch(errorCode) {
      case 101:
        if (flag == true) {
          this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_101_REGISTER'], ''));
        } else {
          this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_101_REMOVE'], ''));
        }
        break;
      case 102:
        this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_102'], ''));
        break;
      case 103:
        this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_103'], ''));
        break;
      case 104:
        this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_104'], ''));
        break;
      case 105:
        this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_105'], ''));
        break;
      case 106:
        this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_106'], ''));
        break;
      case 107:
        this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_107'], ''));
        break;
      case 108:
        this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_108'], ''));
        break;
      default:
        this.updateTips(sprintf(langArray['LTXT_UPNP_ERROR_100'], errorCode));
        break;
      }
    },
    CbRetRegistRtsp : function(param) {
      $('#dialogOk').button({ disabled: false });
      $z.current.updatePortCmdError(param, true);
    },
    CbRetRemoveRtsp : function(param) {
      $('#dialogOk').button({ disabled: false });
      $z.current.updatePortCmdError(param, false);
    },
    CbRetRegistWeb : function(param) {
      $('#dialogOk').button({ disabled: false });
      $z.current.updatePortCmdError(param, true);
    },
    CbRetRemoveWeb : function(param) {
      $('#dialogOk').button({ disabled: false });
      $z.current.updatePortCmdError(param, false);
    },
    CbRetDhcpRenew : function(param) {
      $('#dialogOk').button({ disabled: false });
      $z.current.updateTips(langArray['LTXT_ERR_SUCCESS']);
    },
    CbRetApplyNetinfo : function(param) {
      $('#dialogOk').button({ disabled: false });
    },
    buttonCmdProc : function(btnId) {
      var c = this;
      $('#dialogOk').button({ disabled: false });
      data = this.getCurrData();
      data['btn'] = btnId.toString();
      data['action'] = 'set_setup';
      data['menu'] = 'network.ipsetup';

      data = $.param(data);

      $('#dialog_pleasewait').dialog('open');
      $('#dialogOk').button({ disabled: true });

      $.ajax({
        type: "POST",
        url: "/cgi-bin/webra_fcgi.fcgi",
        async: false,
        data: data,
        success: function(response) {
          switch(response) {
          case 'DVR In Setup!':
            c.updateTips(langArray["LTXT_ERR_DVRINSETUP"]);
            $('#dialogOk').button({ disabled: false });
            return;
          case 'DVR In Arch!':
            c.updateTips(langArray["LTXT_ERR_DVRINARCH"]);
            $('#dialogOk').button({ disabled: false });
            return;
          }
          $.scm.Start();
          setTimeout( function () {
            $('#dialog_pleasewait').dialog('close');
          }, 60000);
          switch(btnId) {
          case 1:
            $.scm.RegistCallback(SCMMSG['IRET_SCM_DHCP_RENEW'], c.CbRetDhcpRenew);
            break;
          case 2:
            $.scm.RegistCallback(SCMMSG['IRET_SCM_REG_RTSP'], c.CbRetRegistRtsp);
            break;
          case 3:
            $.scm.RegistCallback(SCMMSG['IRET_SCM_RMV_RTSP'], c.CbRetRemoveRtsp);
            break;
          case 4:
            $.scm.RegistCallback(SCMMSG['IRET_SCM_REG_WEB'], c.CbRetRegistWeb);
            break;
          case 5:
            $.scm.RegistCallback(SCMMSG['IRET_SCM_RMV_WEB'], c.CbRetRemoveWeb);
            break;
          }
          return true;
        },
        fail: function(response) {
          c.updateTips(langArray["LTXT_ERR_SEND"]);
          $('#dialogOk').button({ disabled: false });
          return false;
        }
      });
    },
    getCurrData : function() {
      data = form2Array('form');
      data = $z.current.m.makeupData(data);
      return data;
    },
    index : function() {
      var c = this;
      var action = 'action=get_setup&menu=' + c.m.menu;

      c.form('form',
      function before() {
      },
      function after() {
        prevIpaddress = $z.current.m.origData['prevIpaddress'];

        if ( prevIpaddress == document.location.hostname ) {
          ipaddr = $('#ipaddressA').val() + '.'
            + $('#ipaddressB').val() + '.'
            + $('#ipaddressC').val() + '.'
            + $('#ipaddressD').val();
        } else {
          ipaddr = document.location.hostname;
        }
        port = $('#netserviceport').val();


        if (ipaddr != document.location.hostname || port != document.location.port) {
          setTimeout(function () {document.location.host = '' + ipaddr + ':' + port}, 3000);
        }
      });

      if( $z.debug ) {
        action += '&debug=';
      }
      c.v.init();

      $('#dhcp').change(function (event) {
        if (INFO_MODEL.indexOf('IPX') < 0) {
          return;
        }

        if ($('#dhcp').prop('checked') == true) {
          $('#dialog_dhcpmsg').dialog('open');
          c.v.DisableIpsetup();
        } else if ($('#dhcp').prop('checked') == false) {
          c.v.EnableIpsetup();
        } else {
          c.v.DisableIpsetup();
          return;
        }
      });

      $('.iptextbox').focusin( function (event) {
        if ( $(this).val() == '0') $(this).val('');
      });

      $('.iptextbox').focusout( function (event) {
        var value;
        value = parseInt($(this).val());
        if (isNaN(value) || 
            Validator.test('number', this, 0, 255) == Validator.ERR_VALID_NUMBER) {
          $(this).val('0');
          return;
        }

        if ( value < 0 )
          $(this).val('0');
        else if (value > 255 )
          $(this).val('255');

      });

      $('.portsetting').focusout( function (event) {
        var rtsp = parseInt($('#rtspport').val()),
            net = parseInt($('#netserviceport').val());

        if (isNaN(rtsp) || isNaN(net) ||
          Validator.test('port', this, 0, 65535) != Validator.ERR_VALID_OK) {

          alert(langArray['LTXT_PORT_OUTOFRANGE']);
          $(this).focus();
          return;
        }

        if (rtsp == net) {
          alert(langArray['LTXT_PORT_ALREADY_USED']);
          $(this).focus();
          return;
        }

        if (this.id == 'rtspport') {
          if (rtsp != 554 & rtsp <= 1024) {
            alert(langArray['LTXT_PORT_RTSP_ERR']);
            $(this).focus();
            return;
          }
        } else {
          if (net != 80 && net <= 1024) {
            alert(langArray['LTXT_PORT_WEB_ERR']);
            $(this).focus();
            return;
          }
        }

      });

      c.m.get('/cgi-bin/webra_fcgi.fcgi', action , function (response) {
        var array = encode_to_array(response);
        var chk = [];
        authCheck = new AuthCheck(array);

        if( !authCheck.check('setup') ) {
          AuthorityNoPermission();
          history.back()
          return;
        }

        c.v.update(array);
        c.m.initData(array);
        c.registerEvent();
      });
    },
    updateTips : function ( t , noEffect) {
      tips = $('.tips');
      if (noEffect == undefined) {
        tips.html( t );
        
        try {
          tips.addClass( "ui-state-highlight" );
          setTimeout(function() {
            tips.removeClass( "ui-state-highlight", 1500 );
          }, 500 );
        } catch (e) {
          console.log(t + ' ' + noEffect);
        }
      } else {
        tips
        .html( t );
      }
    }
  },
  NetDDNS: {
    actionUrl : '/cgi-bin/webra_fcgi.fcgi',
    currServer : -1,
    index : function() {
      var c = this;

      var action = 'action=get_setup&menu=' + c.m.menu;

      c.form('form',
        function before() {
          var err = Validator.test(null, "input#hostname", 0, 63);

          if( err != Validator.ERR_VALID_OK ) {
            alert(Validator.errStr());
            return -1;
          }
        },
        function after() {
        }
      );

      if( $z.debug ) {
        action += '&debug=';
      }
      c.v.init();

      $('#checkDVRName').click(function() {
        alert("Not implemented");
      });

      $('#ddnsRegTest').click(function() {
        alert("Not implemented");
      });
      $('#ddnsConnTest').click(function() {
        alert("Not implemented");
      });
      // Key Validation Event Bind
      $('input:text').keypress(function(event) {
        if( !isValidKeyVirtualKeyboard(event.which) ) {
          event.preventDefault();
          return false;
        }
        return true;
      });

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
      });

      $('#hostname').focusout( function (event) {
        if ($('#hostname').val().length == 0){
          c.currServer = $('#ddnsserver').val();
          info = c.m.getDdnsInfo(c.currServer);
          $('#hostname').val(info['hostname']);
        }
        c.v.changeNVRAddress();
      });

      $('.alphanumeric').focusout( function (event) {
        if (Validator.test('usrName', this, 0, 64) != Validator.ERR_VALID_OK) {
          alert(langArray['LTXT_ERR_SPECIALCHAR']);
          info = c.m.getDdnsInfo(c.currServer);
          $(this).val(info[this.name]);
        }
      });
      $('#ddnsserver').change( function (event) {
        c.m.setDdnsInfo(c.currServer, {
          'hostname': $('#hostname').val(),
          'username': $('#username').val(),
          'passwd': $('#passwd').val()
        });
        c.currServer = $('#ddnsserver').val();
        info = c.m.getDdnsInfo(c.currServer);
        c.v.showCurrentDdnsServer(info);
      });

      c.m.get(this.actionUrl, action , function (response) {
        var array = encode_to_array(response);
        var chk = [];
        authCheck = new AuthCheck(array);

        if( !authCheck.check('setup') ) {
          AuthorityNoPermission();
          history.back()
          return;
        }

        array['ddnsserver'] = array['ddnsserver'].toLowerCase();
        for (i = 0 ; i < array['cfg_count'] ; i += 1) {
          array['cfg_' + i + '_server'] = array['cfg_' + i + '_server'].toLowerCase();
        }
        c.v.update(array);
        c.m.initData(array);
      });
    }
  },
  NetEmail: {
    actionUrl : '/cgi-bin/webra_fcgi.fcgi',
    //////////// Specific //////////////////////
    emailtest : function(form) {
    },
    index : function() {
      var c = this;

      var emailtest = new EmailTester();

      var action = 'action=get_setup&menu=' + c.m.menu;

      c.form('form',
        function before() {
          var err = Validator.test("email", "#testmailto", 0, 64);

          if( err != Validator.ERR_VALID_OK ) {
            alert(Validator.errStr(err));
            return -1;
          }

          var err = Validator.test("number", "#port");
          if (err != Validator.ERR_VALID_OK) {
            alert(langArray["LTXT_ERR_PORTNUM"]);
            $("#port").val('25');
            return -1;
          }
          var err = Validator.test("port", "#port", 0, 5);
          if( err != Validator.ERR_VALID_OK) {
            alert(langArray["LTXT_ERR_PORTNUM"]);
            $("#port").val('25');
            return -1;
          }
        },
        function after() {
        }
      );

      if( $z.debug ) {
        action += '&debug=';
      }
      c.v.init();

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
      });

      // Key Validation Event Bind
      $('input:text').keypress(function(event) {
        if (this.id == 'server') {
          return true;
        }
          if( !isValidKeyVirtualKeyboard(event.which) ) {
            event.preventDefault();
            return false;
          }
          return true;
      });

      $('#btntestemail').click(function() {
        emailtest.run($("form").serializeArray());
      });

      // Key Validation Event Bind
      $('input:text').keypress(function(event) {
        if( !isValidKeyVirtualKeyboard(event.which) ) {
          event.preventDefault();
          return false;
        }
        return true;
      });

      $('input#port').keypress(function(event) {
        if( !isValidKeyNumber(event.which) ) {
          event.preventDefault();
          return false;
        }
        return true;
      });

      $('input#port').change(function(event) {
        if( !isValidNumRange(this, 0, 65535) ) {
          event.preventDefault();
          return false;
        }
        return true;
      });

      $('input#server').focusout(function(event) {
        if( !CheckDomailFormat($('input#server').val()) ) {
          alert(errSpecialChar);
          $('input#server').focus();
        }
        return true;
      });

      c.m.get(this.actionUrl, action , function (response) {
        var array = encode_to_array(response);
        var chk = [];
        authCheck = new AuthCheck(array);

        if( !authCheck.check('setup') ) {
          AuthorityNoPermission();
          history.back()
          return;
        }

        c.v.update(array);
        c.m.initData(array);
      });
    }
  },
  NetStatus: {
    actionUrl : '/cgi-bin/webra_fcgi.fcgi',
    index : function() {
      var c = this;

      var action = 'action=get_setup&menu=' + c.m.menu;

      c.form('form',
        function before() {
        },
        function after() {
        }
      );

      if( $z.debug ) {
        action += '&debug=';
      }
      c.v.init();

      c.m.get(this.actionUrl, action , function (response) {
        var array = encode_to_array(response);
        var chk = [];
        authCheck = new AuthCheck(array);

        if( !authCheck.check('setup') ) {
          AuthorityNoPermission();
          history.back()
          return;
        }

        c.v.update(array);
        c.m.initData(array);
      });
    }
  },
  NetSecurity: {
    actionUrl : '/cgi-bin/webra_fcgi.fcgi',
    index : function() {
      var c = this;

      var action = 'action=get_setup&menu=' + c.m.menu;

      c.form('form', function before() {

      },
      function after() {

      });

      if( $z.debug ) {
        action += '&debug=';
      }
      c.v.init();

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
      });

      $('#filter_enable').change( function (event) {
        c.v.ipfilterEnable($('#filter_enable').val());
        c.v.displayButtons(c.m.data['filter_rcnt']);
      });

      $('#table_filter .add').click( function (event) {
        var idx = this.id.split('add')[1];
        $('#dialog_filter').data('mode', 'add').data('c', c).data('filterIdx', idx).dialog('open');
      });

      $('#table_filter .edit').click( function (event) {
        var idx = this.id.split('edit')[1];
        $('#dialog_filter').data('mode', 'edit').data('c', c).data('filterIdx', idx).dialog('open');
      });

      $('#table_filter .delete').click( function (event) {
        var idx = this.id.split('delete')[1];
        c.m.removeFilter(idx);
        c.v.update(c.m.data);
      });

      $('#dialog_filter .addr').focusin( function (event) {
        if ( $(this).val() == '0') $(this).val('');
      });

      $('#dialog_filter .addr').focusout( function (event) {
        var value;
        value = parseInt($(this).val());
        if (isNaN(value) || 
            Validator.test('number', this, 0, 255) == Validator.ERR_VALID_NUMBER) {
          $(this).val('0');
          return;
        }

        if ( value < 0 )
          $(this).val('0');
        else if (value > 255 )
          $(this).val('255');

      });

      c.m.get('/cgi-bin/webra_fcgi.fcgi', action , function (response) {
        var array = encode_to_array(response);
        var chk = [];
        authCheck = new AuthCheck(array);

        if( !authCheck.check('setup') ) {
          AuthorityNoPermission();
          history.back()
          return;
        }

        c.v.update(array);
        c.m.initData(array);
      });
    }
  }
});
