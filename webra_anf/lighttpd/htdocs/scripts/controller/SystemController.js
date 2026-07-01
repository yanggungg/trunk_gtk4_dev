/**
 * @author chcha
 */

$z.c({
  SystemDatetime: {
    actionUrl : '/cgi-bin/webra_fcgi.fcgi',
    tzoffset : Array(
      720, 660, 600, 540, 480,
      420, 360, 300, 240, 210,
      180, 120, 60,     0,   -60,
      -120, -120,  -180,  -210,  -240,
      -270,   -300,  -330,  -345,  -360,
      -390,   -420,  -480,  -540,  -540,
      -570,   -570,  -600,  -660,  -720,
      -480,   -120,  -120,  -120,  -180,
      -180,   -210,  -240,  -600,  -420
      ),
    origTime : null,
    origTimezone: null,
    time: {
      yyyy: null,
      mm: null,
      dd: null,
      hour : null,
      min : null,
      sec : null
    },

    index : function() {
      var c = this;

      var action = 'action=get_setup&menu=' + c.m.menu;

      c.form('form',
        function before() {
          var err = Validator.test("url", "#nettimeservsetup", 4, 64); 
          if( err ) {
            alert("Invalid URL");
            return -1;
          }

          orig_t = $z.current.origTime;
          targ_t = $z.current.m.data['curr_gmttime'];

          if (orig_t != targ_t) {
            $('#dialog_change_confirm').dialog('open');
            return -1;
          } else {
            return;
          }
        },
        function after() {
        }
      );

      if( $z.debug ) {
        action += '&debug=';
      }

      c.v.init();

      $('#dialog_change_confirm').dialog({
        autoOpen: false,
        modal: true,
        show: 'drop',
        hide: 'drop',
        title: langArray['LTXT_CONFIRM_PASSWORD'],
        draggable: false,
        resizable: false,
        closeOnescape: false,
        autoResize: true,
        open: function(event, ui) {
          $('#div_password_check').show();
          $('#div_confirm_msg').hide();
          $('#dialogOk').button({ disabled: false });
          $('#dialogClose').button({ disabled: false });
          cmd_t = new Date();
          cmd_t = cmd_t.getTime() / 1000;
          cmd_t = cmd_t.toFixed();

          this.orig_t = $z.current.origTime;
          this.targ_t = $z.current.m.data['curr_gmttime'];
          this.cmd_t = cmd_t;
          this.state = 'pass';
          $(this).dialog('option', 'title', langArray["LTXT_CONFIRM_PASSWORD"]);
        },
        close: function(event, ui) {
          c.updateTips('', true);
          $('#password').val('');
          this.state = 'pass'
          $.scm.UnregistCallback(SCMMSG['IRET_SCM_CHANGE_SYSTEM_TIME'], c.CbRetChangeSysTime);
        },
        buttons: [{
          id: "dialogOk",
          text: langArray["LTXT_OK"],
          click: function() {
            var me = this;
            switch (this.state) {
              case 'pass':
                var action = 'action=get_info&menu=login.passwd';

                $.ajax({
                  type: "POST",
                  url: "/cgi-bin/webra_fcgi.fcgi",
                  async: false,
                  data: action,
                  success: function(response) {
                    var p = encode_to_array(response);
                    if ( $('#password').val() == p['login_passwd'] ) {
                      me.state = 'confirm';
                      $(me).dialog('option', 'title', langArray["LTXT_WARNING"]);
                      $('#div_password_check').hide();
                      $('#div_confirm_msg').show();
                      c.updateTips('', true);
                      return true;
                    } else {
                      // update tip
                      c.updateTips(langArray['LTXT_ERR_USERPASSWD']);
                      return false;
                    }
                  },
                  fail: function(response) {
                    return false;
                  }
                });
                break;
              case 'confirm':
                me.state = 'done';
                $('#dialogOk').button({ disabled: true });
                $('#dialogClose').button({ disabled: true });
                var action = 'action=set_setup&menu=system.changetime';
                action += '&curr_gmttime=' +me.targ_t;
                action += '&cmd_gmttime=' + me.targ_t;
                action += '&change_flag=' + 1;

                $.ajax({
                  type: "POST",
                  url: "/cgi-bin/webra_fcgi.fcgi",
                  async: false,
                  data: action,
                  success: function(response) {
                    switch(response) {
                    case 'DVR In Setup!':
                        c.updateTips(langArray["LTXT_ERR_DVRINSETUP"]);
                        $('#dialogOk').button({ disabled: false });
                        $('#dialogClose').button({ disabled: false });
                        return;
                    case 'DVR In Arch!':
                      c.updateTips(langArray["LTXT_ERR_DVRINARCH"]);
                      $('#dialogOk').button({ disabled: false });
                      $('#dialogClose').button({ disabled: false });
                      return;
                    }
                    $('#div_password_check').hide();
                    $('#div_confirm_msg').hide();
                    c.updateTips(langArray['LTXT_SYSTIME_CHANGING']);
                    $(me).dialog('option', 'title', langArray["LTXT_WAITING"]);
                    $.scm.Start();
                    $.scm.RegistCallback(SCMMSG['IRET_SCM_CHANGE_SYSTEM_TIME'], c.CbRetChangeSysTime);
                    return true;
                  },
                  fail: function(response) {
                    return false;
                  }
                });
                break;
              case 'done':
                //if ($z.current.changeTime(c)) {
                $(this).dialog('close');
                break;
            }
          }
        }, {
          id: "dialogClose",
          text: langArray["LTXT_CANCEL"],
          click: function() {
            $('#div_password_check').show();
            $('#div_confirm_message').hide();
            $(this).dialog('close');
          }
        }]
      });
      $('#dialog_timesetting').dialog({
        autoOpen: false,
        modal: true,
        show: 'drop',
        hide: 'drop',
        title: langArray["LTXT_SETUPSYSDATETIME_DATETIMESETTING"],
        width: '320px',
        resizable: false,
        closeOnEscape: false,
        autoResize: true,
        me: null,
        time: null,

        open: function(event, ui) {
          time = $(this).data('time');
          date = '' + time.mm + '/' + time.dd + '/' + time.yyyy;
          $(".ui-dialog-titlebar-close").hide();
          $('#datepicker').datepicker({
            minDate: new Date(2008, 1 - 1, 1),
            maxDate: new Date(2036, 1 - 1, 1),
            showButtonPanel: true,
            changeMonth: true,
            changeYear: true
          });
          $('#datepicker').datepicker('setDate', date);
          switch($('#dateformat').val()) {
            case '0':
              $('#datepicker').datepicker('option', 'dateFormat', 'yy-mm-dd');
              break;
            case '1':
              $('#datepicker').datepicker('option', 'dateFormat', 'mm-dd-yy');
              break;
            case '2':
              $('#datepicker').datepicker('option', 'dateFormat', 'dd-mm-yy');
              break;
            default:
              $('#datepicker').datepicker('option', 'dateFormat', 'yy-mm-dd');
              break;
          }
          $('#hourpicker').val(time.hour);
          $('#minutepicker').val(time.min);
          $('#secondpicker').val(time.sec);
          $('#datePickerCancel').focus();
        },
        close: function(event, ui){
        },
        buttons: [{
          text: langArray["LTXT_OK"],
          click: function() {
            t = $z.current.time;
            picker = $('#datepicker').datepicker('getDate');
            t.yyyy = picker.getFullYear();
            t.mm = picker.getMonth() + 1;
            t.dd = picker.getDate();
            t.hour = parseInt($('#hourpicker').val());
            t.min = parseInt($('#minutepicker').val());
            t.sec = parseInt($('#secondpicker').val())
            $('#datepicker').datepicker('destroy');

            var utcTD = new Date();
            utcTD.setFullYear(t.yyyy);
            utcTD.setMonth(t.mm - 1);
            utcTD.setDate(t.dd);
            utcTD.setHours(t.hour);
            utcTD.setMinutes(t.min);
            utcTD.setSeconds(t.sec);
            utcTD.setMilliseconds(0);

            tz = $z.current.tzoffset[parseInt($('#timezone').val())];

            utcTD.setUTCMinutes(utcTD.getUTCMinutes() - tz);
            utcTD.setUTCMinutes(utcTD.getUTCMinutes() + utcTD.getTimezoneOffset());

            $z.current.m.data['curr_gmttime'] = utcTD.getTime() / 1000;
            var e = jQuery.Event("change");
            $('#dateformat').trigger(e);
            $(this).dialog('close');
          }
        }, {
          id: 'datePickerCancel',
          text: langArray["LTXT_CANCEL"],
          click: function() {
            $('#datepicker').datepicker('destroy');
            $(this).dialog('close');
          }
        }]
      });

      $('#dayandtime').button().click( function() {
        $( "#dialog_timesetting" ).data('time', c.time).dialog( "open" );
      });

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
      });

      $('input#nettimeservsetup').focusout(function(event) {
        if( !CheckDomailFormat($('input#nettimeservsetup').val()) ) {
          alert(errSpecialChar);
          $('input#nettimeservsetup').focus();
        }
        return true;
      });

      $('select#timezone').change( function(event) {
        if( $(this).val() == '99' ) {
          $('select[id^="userdst"]').prop('disabled', false);
        } else {
          $('select[id^="userdst"]').prop('disabled', true);
        }
      });

      $('#dateformat').change( function(event) {
        c.v.getDayTimeText( c.time, $('#dateformat').val(), $('#timeformat').val() );
      });

      $('#timeformat').change( function(event) {
        c.v.getDayTimeText( c.time, $('#dateformat').val(), $('#timeformat').val() );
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

        c.origTime = parseInt(array['curr_gmttime']);
        dt = c.tmpTime = new Date( c.origTime * 1000);
        c.origTimezone = c.tzoffset[ parseInt( array['timezone'] ) ];

        dt.setUTCMinutes(dt.getUTCMinutes() + dt.getTimezoneOffset() );
        dt.setUTCMinutes(dt.getUTCMinutes() - c.origTimezone);

        array['yyyy'] = c.time.yyyy = dt.getFullYear();
        array['mm'] = c.time.mm = dt.getMonth() + 1;
        array['dd'] = c.time.dd = dt.getDate();
        array['hour'] = c.time.hour = dt.getHours();
        array['min'] = c.time.min = dt.getMinutes();
        array['sec'] = c.time.sec = dt.getSeconds();

        c.v.update(array);
        c.m.initData(array);
      });
    },
    CbRetChangeSysTime : function (param) {
      $.scm.Stop();
      $z.current.origTime = $z.current.m.data['curr_gmttime'];
      $z.current.m.origData['curr_gmttime'] = '' + this.targ_t;
      switch(param) {
        case '0':
          $z.current.updateTips(langArray['LTXT_TIME_CHANGE_SUCCESS']);
          break;
        case '-2':
          $z.current.updateTips(langArray['LTXT_CANT_STOP_FILESYSTEM']);
          break;
        case '-4':
          $z.current.updateTips(langArray['LTXT_CANT_DELETE_RESERVED']);
          break;
        default:
          $z.current.updateTips(langArray['LTXT_ERROR']);
          break;
      }
      $('#dialogOk').button({ disabled: false });

      var e = jQuery.Event('click');
      $('#submit_button').trigger(e);
    },
    updateTips : function ( t , noEffect) {
      tips = $('.tips');
      if (noEffect == undefined) {
          tips
          .html( t );
        try {
          tips.addClass( "ui-state-highlight" );
          setTimeout(function() {
            tips.removeClass( "ui-state-highlight", 1500 );
          }, 500 );
        } catch (e) {
        }
      } else {
        tips
        .html( t );
      }
    }
  },
  SystemManage: {
    actionUrl : '/cgi-bin/webra_fcgi.fcgi',
    currVersion : "x.x.x.x",
    targetVersion :"x.x.x.y",
    index : function() {
      var c = this,
        tips = $('.tips');

      var action = 'action=get_setup&menu=' + c.m.menu;

      c.form('form',
        function before() {
            console.log($("#system_id").val());
            var err = Validator.usrName($("#system_id").val());
            if( err != Validator.ERR_VALID_OK ) {
              alert(Validator.errStr(err));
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





      $('#dialog_fw_upgrade').dialog({
        autoOpen: false,
        modal: true,
        show: 'drop',
        hide: 'drop',
        title: langArray["LTXT_SETUPSYSMANAGE_FWUP"],
        width: '450px',
        resizable: false,
        closeOnEscape: false,
        autoResize: true,
        me: null,




        open: function(event, ui) {
          me = $( this );
          $('#dialogUpgrade').button('option', 'disabled', 'false');
          $("#fwurl").removeClass( "ui-state-error" );
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERR1"], true);
          $(".ui-dialog-titlebar-close").hide();
        },
        buttons: [{
          id: "dialogUpgrade",
          text: langArray["LTXT_SETUPSYSMANAGE_FWUP"],
          click: function() {
            $('#div_fw_location input').attr('disabled', true)

            // check ones more
            $('#dialog_fw_upgrade').animate({height:'140px'});
            $('#div_confirm_upgrade').show('clip', null, 500, null);
            $('#dialogUpgrade').button({ disabled: true });
            if (INFO_VENDOR == 'S1') {
              c.updateTips(langArray['LTXT_SETUPSYSMANAGE_FWUP'] + ".. ");
            } else {
              c.updateTips(langArray['LTXT_SETUPSYSMANAGE_FWUP'] + ".. "+ c.currVersion + ' -> ' + c.targetVersion);
            }
          }
        },
        {
          id: "dialogClose",
          text: langArray["LTXT_CANCEL"],
          click: function() {
            // TODO: msg initialize
            $('#div_confirm_upgrade').hide();
            $('#div_update_progress').hide();
            $('#div_fw_location input').attr('disabled', false)
            $(this).dialog('close');
          }
        }]
      });

      $('#dialog_pleasewait').dialog({
        autoOpen: false,
        modal: true,
        show: 'drop',
        hide: 'drop',
        title: langArray["LTXT_SETUPSYSMANAGE_FACTORYDEFAULT"],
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
          $.scm.UnregistCallback(SCMMSG['IRET_FACTORY_DEFAULT_NOTIFY'], c.CbRetFactoryNotify);
        },
        buttons: [{
          id: "dialogFactoryOk",
          text: langArray["LTXT_OK"],
          click: function() {
            $('#dialog_pleasewait').dialog('close');
          }
        }]
      });

      $('#dialog_factory_default').dialog({
        autoOpen: false,
        modal: true,
        show: 'drop',
        hide: 'drop',
        title: langArray["LTXT_SETUPSYSMANAGE_FACTORYDEFAULT"],
        width: '450px',
        resizable: false,
        closeOnEscape: false,
        autoResize: true,
        me: null,

        open: function(event, ui) {
          $(".ui-dialog-titlebar-close").hide();
        },
        buttons: [{
          text: langArray["LTXT_OK"],
          click: function() {
            $(this).dialog('close');
            $('#dialog_pleasewait').dialog('open');
            $('#dialogFactoryOk').button({ disabled: true });

            var action = 'action=set_setup&menu=system.btn&btn=1';

            $.ajax({
              type: "POST",
              url: "/cgi-bin/webra_fcgi.fcgi",
              async: false,
              data: action,
              success: function(response) {
                switch(response) {
                case 'DVR In Setup!':
                  c.updateTips(langArray["LTXT_ERR_DVRINSETUP"]);
                  $('#dialogFactoryOk').button({ disabled: false });
                  return;
                case 'DVR In Arch!':
                  c.updateTips(langArray["LTXT_ERR_DVRINARCH"]);
                  $('#dialogFactoryOk').button({ disabled: false });
                  return;
                }
                setTimeout( function () {
                  $('#dialog_pleasewait').dialog('close');
                  $('#dialog_factory_default').dialog('close');
                }, 30000);
                $.scm.Start();
                $.scm.RegistCallback(SCMMSG['IRET_FACTORY_DEFAULT_NOTIFY'], c.CbRetFactoryNotify);
                return true;
              },
              fail: function(response) {
                return false;
              }
            });
          }
        },
        {
          text: langArray["LTXT_CANCEL"],
          click: function() {
            $(this).dialog('close');
          }
        }]
      });

      $('#dialog_sysdb_upload').dialog({
        autoOpen: false,
        modal: true,
        show: 'drop',
        hide: 'drop',
        title: langArray["LTXT_SYSTEM_DATA_LOAD"],
        width: '450px',
        resizable: false,
        closeOnEscape: false,
        autoResize: true,
        me: null,
        open: function () {
          $(".ui-dialog-titlebar-close").hide();
          c.updateTips('', true);
          $('input#setupFileUpload').change();
        },
        close: function() {
          $.scm.UnregistCallback(SCMMSG['IRET_SYSTEM_DATA_LOAD_NOTIFY'], c.CbRetSysdataLoadNotify);
          $.scm.Stop();
        },
        buttons: [{
          id : "sysdbUploadOk",
          text: langArray["LTXT_OK"],
          click: function() {
            if ( $('input#setupFileUpload').val() == '') {
              return;
            }
            var ret = confirm(langArray['LTXT_LOGOUT_AFTER_SYSDB_LOAD']);
            if (ret == false) {
              return;
            }
            c.updateTips(langArray["LTXT_MSG_WAIT"], true);
            $("#sysdbUploadOk").button({disabled: true});
            $("#sysdbUploadClose").button({disabled: true});
            $('input#uploadfile').attr('disabled' , 'true');
            var action = '';

            $('form#dbup').ajaxSubmit( {
              debug: true,
              beforeSend: function() {
              },
              uploadProgress: function(event, position, total, percentComplete) {
              },
              complete: function(xhr) {
                var action = 'action=set_setup&menu=system.db_upload';

                $.ajax({
                  type: "POST",
                  url: "/cgi-bin/webra_fcgi.fcgi",
                  async: false,
                  data: action,
                  success: function(response) {
                    switch(response) {
                    case 'DVR In Setup!':
                      c.updateTips(langArray["LTXT_ERR_DVRINSETUP"], true);
                      $('#sysdbUploadOk').button({ disabled: false });
                      $('#sysdbUploadClose').button({ disabled: false });
                      return;
                    case 'DVR In Arch!':
                      c.updateTips(langArray["LTXT_ERR_DVRINARCH"], true);
                      $('#sysdbUploadOk').button({ disabled: false });
                      $('#sysdbUploadClose').button({ disabled: false });
                      return;
                    }
                    if (response.indexOf('&error=0') < 0) {
                      c.updateTips(langArray["LTXT_ERR_SEND"], true);
                      $('#sysdbUploadOk').button({ disabled: false });
                      $('#sysdbUploadClose').button({ disabled: false });
                      return false;
                    }
                    setTimeout( function () {
                      $('#dialog_sysdb_upload').dialog('close');
                    }, 30000);
                    $.scm.Start();
                    $.scm.RegistCallback(SCMMSG['IRET_SYSTEM_DATA_LOAD_NOTIFY'], c.CbRetSysdataLoadNotify);
                    return true;
                  },
                  fail: function(response) {
                    $('#sysdbUploadOk').button({ disabled: false });
                    $('#sysdbUploadClose').button({ disabled: false });
                    return false;
                  }
                });
                return true;
              },
              error: function() {
                c.updateTips(langArray["LTXT_ERR_SEND"], true);
                $("#sysdbUploadOk").button({disabled: false});
                $("#sysdbUploadClose").button({disabled: false});
                $('input#uploadfile').removeAttr('disabled');
                return false;
              }
            });
          }
        },
        {
          id : "sysdbUploadClose",
          text: langArray["LTXT_CLOSE"],
          click: function() {
            $(this).dialog('close');
          }
        }]
      });

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
      });

      $('input#setupFileUpload').change( function (event) {
        var ret = Validator.test('sysdbfile', $('input#setupFileUpload').val(), 5, 255);
        if ( ret == Validator.ERR_VALID_OK) {
          $('#sysdbUploadOk').button({ disabled: false });
        } else {
          $('#sysdbUploadOk').button({ disabled: true });
        }
      });

      $('input#load').button().click( function (event) {
        $('#dialog_sysdb_upload').dialog('open');
      });

      $('input#save').button().click( function (event) {
        window.location = '/cgi-bin/webra_fcgi.fcgi?action=get_setup&menu=system.db_download';
      });

      $('#fwurl').keyup(function(event) {
        if ( !$('#dialogUpgrade').button('option','disabled')) {
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERR2"]);
        }
        $('#dialogUpgrade').button({ disabled: true });
      });

      $('#netfwupdate').button().click( function() {
        $( "#dialog_fw_upgrade" ).dialog( "open" );
      });

      $('#netfactorydefault').button().click( function() {
        $('#dialog_factory_default').dialog('open');
      });

      $('#upgrade_yes').button().click( function () {
        $('#div_confirm_upgrade').hide();
        $('#dialog_fw_upgrade').animate({height:'140px'});
        $('#div_update_progress').show('clip', null, 500, null);
        $('#dialogUpgrade').button({ disabled: true });
        $('#dialogClose').button({ disabled: true });
        c.updateTips(langArray["LTXT_REQ_UPDATE"]);
        c.updateCallback(c);
      });

      $('#upgrade_no').button().click( function () {
        $('#div_fw_location input').attr('disabled', false)
        $('#div_confirm_upgrade').hide('clip', null, 100, null);
        $('#dialog_fw_upgrade').animate({height:'115px'});
        $('#dialogUpgrade').button({ disabled: false });
        $('#dialogClose').button({ disabled: false });
        c.updateTips(langArray["LTXT_FW_UPGRADE_CANCELED"]);
      });

      $('#netfwverify').button().click( function() {

        c.updateTips(langArray["LTXT_VERIFYING"]);
        c.verifyCallback(c);
      });

      $("#passwd_enable").change( function () {
        c.v.passwordCheck();
      });

      $("#auto_logout").change( function () {
        c.v.autoLogoutCheck();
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
    },
    CbRetFactoryNotify : function (param) {
      $('#dialogFactoryOk').button({ disabled: false });
      $z.current.updateTips(langArray['LTXT_ERR_SUCCESS'], true);
      $('#dialogFactoryOk').button().click(function () {
          document.location.pathname = '/html/change_password.htm';
      });

    },
    CbRetSysdataLoadNotify: function (param) {
      $z.current.updateTips(langArray['LTXT_ERR_SUCCESS'], true);
      $('#sysdbUploadClose').button({ disabled: false });
    },
    verifyCallback : function (c) {
      var action = 'action=set_setup&menu=system.verify_fw_url&';
      action += "urlName=" + encodeURIComponent($("#fwurl").val());

      c.m.get('/cgi-bin/webra_fcgi.fcgi', action , function (response) {
        var array = encode_to_array(response);

        switch (response) {
        case 'DVR In Setup!':
          c.updateTips(langArray["LTXT_ERR_DVRINSETUP"]);
          $('#dialogUpgrade').button({ disabled: true });
          return;
        case 'DVR In Arch!':
          c.updateTips(langArray["LTXT_ERR_DVRINARCH"]);
          $('#dialogUpgrade').button({ disabled: true });
          return;
        }

        switch ( array['result'] ) {
        case '200':
          c.updateTips(langArray["LTXT_VERIFY_SUCCESS"]);
          c.currVersion = array['currentVersion'];
          c.targetVersion = array['targetVersion'];
          $('#dialogUpgrade').button({ disabled: false });
          break;
        case '300':
          c.updateTips(langArray["LTXT_VERIFY_FAIL"]);
          $('#dialogUpgrade').button({ disabled: true });
          break;
        case '301':
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERR4"]);
          $('#dialogUpgrade').button({ disabled: true });
          break;
        case '302':
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERR5"]);
          $('#dialogUpgrade').button({ disabled: true });
          break;
        case '303':
          c.updateTips(langArray["LTXT_FW_INVALID"]);
          $('#dialogUpgrade').button({ disabled: true });
          break;
        case '400':
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERR6"]);
          $('#dialogUpgrade').button({ disabled: true });
          break;
        default:
          setTimeout( function () {c.verifyCallback(c)}, 500);
          break;
        }
      });
    },
    updateCallback : function (c) {
      var action = 'action=set_setup&menu=system.network_fw_update&';
      action += "urlName=" + encodeURIComponent($("#fwurl").val());

      c.m.get('/cgi-bin/webra_fcgi.fcgi', action , function (response) {
        var array = encode_to_array(response),
          continue_request = false;

        switch (response) {
        case 'DVR In Setup!':
          c.updateTips(langArray["LTXT_ERR_DVRINSETUP"]);
          $('#dialogUpgrade').button({ disabled: false });
          $('#dialogClose').button({ disabled: false });
          $('#div_confirm_upgrade').hide();
          $('#div_update_progress').hide();
          $('#div_fw_location input').attr('disabled', false)
          $('#dialog_fw_upgrade').animate({height:'115px'});
          return;
        case 'DVR In Arch!':
          c.updateTips(langArray["LTXT_ERR_DVRINARCH"]);
          $('#dialogUpgrade').button({ disabled: false });
          $('#dialogClose').button({ disabled: false });
          $('#div_confirm_upgrade').hide();
          $('#div_update_progress').hide();
          $('#div_fw_location input').attr('disabled', false)
          $('#dialog_fw_upgrade').animate({height:'115px'});
          return;
        }

        switch ( array['result'] ) {
        case '200':
          $( "#progressbar" ).progressbar({
            value: 100
          });
          c.updateTips(langArray["LTXT_UPGRADE_SUCCESS"]);
          setTimeout( function () {c.dvrRestart(c , true)}, 200 );
          break;
        case '300':
          c.updateTips(langArray["LTXT_REQUEST_UPGRADE"], true);
          continue_request = true;
          break;
        case '301':
          c.updateTips(langArray["LTXT_FW_UPGRADING"]);
          continue_request = true;
          break;
        case '302':
          c.updateTips(langArray["LTXT_FW_APPLIED"], true);
          continue_request = true;
          break;
        case '400':
          c.updateTips(langArray["LTXT_NVR_NOT_LIVE"]);
          $('#dialogUpgrade').button({ disabled: false });
          $('#dialogClose').button({ disabled: false });
          $('#div_confirm_upgrade').hide();
          $('#div_update_progress').hide();
          $('#div_fw_location input').attr('disabled', false)
          $('#dialog_fw_upgrade').animate({height:'115px'});
          break;
        case '401':
          c.updateTips(langArray["LTXT_FW_REJECT"]);
          $('#dialogUpgrade').button({ disabled: false });
          $('#dialogClose').button({ disabled: false });
          $('#div_confirm_upgrade').hide();
          $('#div_update_progress').hide();
          $('#div_fw_location input').attr('disabled', false)
          $('#dialog_fw_upgrade').animate({height:'115px'});
          break;
        case '402':
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERROR"]);
          setTimeout( function () {c.dvrRestart(c, false)}, 200 );
          $('#div_confirm_upgrade').hide();
          $('#div_update_progress').hide();
          $('#div_fw_location input').attr('disabled', false)
          $('#dialog_fw_upgrade').animate({height:'115px'});
          break;
        case '404':
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERR7"]);
          $('#dialogUpgrade').button({ disabled: false });
          $('#dialogClose').button({ disabled: false });
          $('#div_confirm_upgrade').hide();
          $('#div_update_progress').hide();
          $('#div_fw_location input').attr('disabled', false)
          $('#dialog_fw_upgrade').animate({height:'115px'});
          break;
        default:
          if ( 0 <= parseInt(array['result'], 10) && parseInt(array['result'], 10) <= 100) {
            $( "#progressbar" ).progressbar({
              value: parseInt(array['result'], 10)
            });
            c.updateTips(langArray["LTXT_FW_UPGRADING"] + array['result'] + '%', true);
            continue_request = true;
          } else {
            c.updateTips(langArray["LTXT_FW_UPGRADE_ERROR"]);
            setTimeout( function () {c.dvrRestart(c, false)}, 200 );
            $('#div_confirm_upgrade').hide();
            $('#div_update_progress').hide();
            $('#div_fw_location input').attr('disabled', false)
            $('#dialog_fw_upgrade').animate({height:'115px'});
          }

          break;
        }

        if (continue_request) {
          setTimeout( function () {c.updateCallback(c)}, 500 );
        }
      });
    },
    updateTips : function ( t , noEffect) {
      tips = $('.tips');
      if (noEffect == undefined) {
          tips
          .html( t );
        try {
          tips.addClass( "ui-state-highlight" );
          setTimeout(function() {
            tips.removeClass( "ui-state-highlight", 1500 );
          }, 500 );
        } catch (e) {
        }
      } else {
        tips
        .html( t );
      }
    },
    dvrRestart : function( c , result) {
      if (result) {
        c.updateTips(langArray["LTXT_UPGRADE_SUCCESS"] + '<br/>' + langArray["LTXT_NVR_WILL_RESTART"]);
      } else {
        c.updateTips(langArray["LTXT_FW_UPGRADE_ERROR"] + '<br/>' + langArray["LTXT_NVR_WILL_RESTART"]);
      }

      setTimeout( function () {c.restartCount(c, 180000, result)}, 5000 );
    },
    restartCount : function (c, remain, result) {
      var sec = remain / 1000;
      remain -= 1000;
      if (sec != 0) {
        if (result) {
          c.updateTips(langArray["LTXT_UPGRADE_SUCCESS"] + '<br/>' + langArray["LTXT_NVR_RESTARTING_REMAIN"] + " " + sec , true);
          setTimeout( function () {c.restartCount(c, remain, result)}, 1000 );
        } else {
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERROR"] + '<br/>' + langArray["LTXT_NVR_RESTARTING_REMAIN"] + " " + sec , true);
          setTimeout( function () {c.restartCount(c, remain, result)}, 1000 );
        }

      } else {
        if (result) {
          c.updateTips(langArray["LTXT_UPGRADE_SUCCESS"] + '<br/>' + langArray["LTXT_FW_UPGRADE_FINISH"]);
          $('#dialogClose').button({ disabled: false });
        } else {
          c.updateTips(langArray["LTXT_FW_UPGRADE_ERROR"] + '<br/>' + langArray["LTXT_FW_UPGRADE_FINISH"]);
          $('#dialogClose').button({ disabled: false });
        }

      }
    }
  },
  SystemInfo: {
    actionUrl : '/cgi-bin/webra_fcgi.fcgi',
    index : function() {
      var c = this;

      var action = 'action=get_setup&menu=' + c.m.menu;

      if( $z.debug ) {
        action += '&debug=';
      }
      c.v.init();

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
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

        array = c.m.checkNvr(array);
        c.v.update(array);
        c.m.initData(array);
      });
    }
  },
  SystemControlDevice: {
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

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
      });

      $('#secom_dual_act').change( function (event) {
        c.v.enableSecomDual();
      });
      $('#secom_dual_ip').change( function (event) {
        if (Validator.test('ip', $('#secom_dual_ip').val(), 7, 15) != Validator.ERR_VALID_OK) {
          alert("Invalid IP");
          $('#secom_dual_ip').val(c.m.origData.secom_dual_ip);
        }
      });
      $('#secom_dual_port').change( function (event) {
        if (Validator.test('port', $('#secom_dual_port').val(), 1, 5) != Validator.ERR_VALID_OK) {
          alert("Invalid IP");
          $('#secom_dual_port').val(c.m.origData.secom_dual_port);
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
      });
    }
  },
  SystemSecurity : {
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

      $('input#cancel').click( function (event) {
        c.m.revert();
        c.v.update(c.m.data);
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
