/**
 * @author chcha
 */

$z.v({
    EventAlarmOut : {
        schedWidget: new SchedWidget( {
            indices : [
                {name: langArray["LTXT_OFF"],   style_cls: 'arout_color1',     button: 'dlg_off'},
                {name: langArray["LTXT_ON"],    style_cls: 'arout_color2',      button: 'dlg_on'},
                {name: langArray["LTXT_SETUPEVENT_EVENT"], style_cls: 'arout_color3',   button: 'dlg_event'},
            ]},
            function schedcb(widget) {
                var c = $z.current;
                var v = c.v;
                var m = c.m;

                var data = widget.getBindData();
                var array = v.getSchedArray(data);
                var day = widget.currentDay;

                // notify event occur
                $.event.trigger("EVT_SCHED_CHANGE", [ array, day ] );
            }
        ),

        init: function() {
          this.schedWidget.init();

          // Schedule Select by Day Event
          var schedWidget = this.schedWidget;
          $('#schmodeSelect').change(function() {
            var day = parseInt($(this).val());

            schedWidget.updateByDay(day);
          });

          var reg_anf1648 = /_ANF.*1648.*/;
          var reg_anf0824 = /_ANF.*0824.*/;
          var reg_anf0412 = /_ANF.*0412.*/;

          for( var i=0, alarm=1, relay=1 ; i < NUM_ALARMS ; i++ ) {
            if( reg_anf1648.test(INFO_MODEL) ) {
              if( i < 8 ) {
                $("span.lbl" + (i+1)).text(
                    "R" + (relay++) );
              } else {
                $("span.lbl" + (i+1)).text(
                    "AO" + (alarm++) );
              }
            } else if( reg_anf0824.test(INFO_MODEL) ) {
              if( i < 4 ) {
                $("span.lbl" + (i+1)).text(
                    "R" + (relay++) );
              } else {
                $("span.lbl" + (i+1)).text(
                    "AO" + (alarm++) );
              }
            } else if( reg_anf0412.test(INFO_MODEL) ) {
              if( i < 4 ) {
                $("span.lbl" + (i+1)).text(
                    "R" + (relay++) );
              } else {
                $("span.lbl" + (i+1)).text(
                    "AO" + (alarm++) );
              }
            } else if (INFO_MODEL.indexOf("UTM") >= 0 ||
                  INFO_MODEL.indexOf("ATM") >= 0) {
              $("span.lbl" + (i+1)).text( "R" + (relay++) );
            } else {
              if( i < NUM_ALARM_IPCAM ) {
                $("span.lbl" + (i+1)).text( i+1 );
                if( INFO_MODEL.indexOf("IPX") >= 0 ) {
                  $("#op_type"+i).prop('disabled', 'disabled');
                }
              } else {
                $("span.lbl" + (i+1)).text(
                    "AO" + (alarm++) );
              }
            }
          }
        },

        /*
         * Make Array for Schedwidget
         * Mon[ '(Ch1:24hr)(Ch2:24hr)' ]
         * Tue[ '(Ch1:24hr)(Ch2:24hr)' ]  ...
         */
        parseSched: function(array) {
            var sched = [];

            for( var day=0 ; day < 7 ; day++ ) {
                sched[day] = '';

                for( var ch=0 ; ch < NUM_ALARMS ; ch++) {
                    sched[day] += array['sched'+ch].substr(day*24, 24);
                }
            }

            return sched;
        },
        // Schedule Widget Function
        /*
         * Make Array for Event Sysdb
         * Ch1['(Mon24h)(Tue24h)']
         * Ch2['(Mon24h)(Tue24h)']  ...
         */
        getSchedArray: function() {
            var sched = this.schedWidget.getBindData();
            var array = [];

            for( var i=0 ; i < NUM_ALARMS ; i++ ) {
                array[i] = '';
            }

            for( var day=0 ; day < 7 ; day++ ) {
                for( var ch=0 ; ch < NUM_ALARMS ; ch++) {
                    array[ch] += sched[day].substr(ch*24, 24);
                }
            }

            return array;
        },

        update: function(array) {
            for( var ch=0 ; ch < NUM_ALARMS ; ch++ ) {
                this.updateName(ch, array['name'+ch]);
                this.updateRelayType(ch, array['relay_type'+ch]);
                this.updateOperation(ch, array['op_type'+ch]);
                this.updateDuration(ch, array['duration'+ch]);
                //this.updateSchedule(ch, array['sched' + ch]);
            }

            var day2;

            day2 = parseInt($('#schmodeSelect').val());

            var sched = this.parseSched(array);
            this.schedWidget.bind(sched, day2);
            this.schedWidget.updateByDay(day2);
        },
        updateName: function(ch, val) {
            $('#name' + ch).val(val);
        },
        updateRelayType: function(ch, val) {
        },
        updateOperation: function(ch, val) {
            var jqobj = $('#op_type' + ch);
            setListOne(jqobj, val);

            //jqobj.multiselect("update");
        },
        updateDuration: function(ch, val) {
            var jqobj = $('#duration' + ch);
            setListOne(jqobj, val);
        }
    },
    EventNoti : {
        checks : [
            'vpopup_spot',
            'opopup_spot',
            'ftp_jpeg',
            'ftp_weblink',
            'email_serv'
        ],
        lists : [
            'buzzer_duration',
            'vpopup_duration',
            'vpopup_multi',
            'opopup_duration',
            'email_freq',
            'ftp_dir_mode',
            'ftp_fname_mode',
            'ftp_freq',
            'sms_server',
            'sms_sched_from',
            'sms_sched_to',
            'sms_server',
            'sms_sched_from',
            'sms_sched_to',
            'push_freq',
            'push_pushservice'
        ],
        texts : [
            'ftp_dir_path',
            'ftp_fname_prefix',
            'ftp_host',
            'ftp_port',
            'ftp_username',
            'ftp_passwd',
            'sms_appid',
            'sms_user',
            'sms_password',
            'lang_sms_limit_count'
        ],
        init: function() {
          if (INFO_SNAPSHOT_SUPPORT == '1') {
            $('#email_jpeg').removeAttr('disabled');
            $('#ftp_jpeg').removeAttr('disabled');
          } else {
            $('#email_jpeg').attr('disabled', 'disabled');
            $('#ftp_jpeg').attr('disabled', 'disabled');
          }

          $("#ftp_dir_mode").change( function (event) {
            if ($("#ftp_dir_mode").val() == '2' || $("#ftp_dir_mode").val() == '3') {
              $("#ftp_dir_path").prop("disabled", "disabled");
            } else {
              $("#ftp_dir_path").removeAttr("disabled");
            }
          });

          $("#ftp_fname_mode").change( function (event) {
            if ($("#ftp_fname_mode").val() == '2' || $("#ftp_fname_mode").val() == '3') {
              $("#ftp_fname_prefix").prop("disabled", "disabled");
            } else {
              $("#ftp_fname_prefix").removeAttr("disabled");
            }
          });


          $("#ftp_dir_mode").change( function (event) {
            if ($("#ftp_dir_mode").val() == '2' || $("#ftp_dir_mode").val() == '3') {
              $("#ftp_dir_path").prop("disabled", "disabled");
            } else {
              $("#ftp_dir_path").removeAttr("disabled");
            }
          });

          $("#ftp_fname_mode").change( function (event) {
            if ($("#ftp_fname_mode").val() == '2' || $("#ftp_fname_mode").val() == '3') {
              $("#ftp_fname_prefix").prop("disabled", "disabled");
            } else {
              $("#ftp_fname_prefix").removeAttr("disabled");
            }
          });


          if ( INFO_MODEL.indexOf("ATM") || INFO_MODEL.indexOf("ANF") ) {
            $("#inc_snapshot").remove();
          }

          $("#ftp_dir_mode").change( function (event) {
            if ($("#ftp_dir_mode").val() == '2' || $("#ftp_dir_mode").val() == '3') {
              $("#ftp_dir_path").prop("disabled", "disabled");
            } else {
              $("#ftp_dir_path").removeAttr("disabled");
            }
          });

          $("#ftp_fname_mode").change( function (event) {
            if ($("#ftp_fname_mode").val() == '2' || $("#ftp_fname_mode").val() == '3') {
              $("#ftp_fname_prefix").prop("disabled", "disabled");
            } else {
              $("#ftp_fname_prefix").removeAttr("disabled");
            }
          });

          

        },
        update: function(arr) {
          var my = this;
          for( i in this.lists ) {
              var jqobj = $('#' + this.lists[i]);
              if (jqobj == undefined) continue;
              setListOne(jqobj, arr[this.lists[i]]);
          }

          for( i in this.checks ) {
              var jqobj = $('#' + this.checks[i]);
              if (jqobj == undefined) continue;
              setCheckByChar(jqobj, arr[this.checks[i]]);
          }
          for (i in this.texts) {
            var jqobj = $('#' + this.texts[i]);
            if (jqobj == undefined) continue;
            jqobj.val(arr[this.texts[i]]);
          }
          for( var i=0 ; i < parseInt(arr['email_cnt']) ; i++ ) {
              $('select#email_list').append(
                  $('<option>').attr('value', arr['email_address'+i])
                               .html(arr['email_address'+i])
              );

              $('input#email_address'+i).val(arr['email_address'+i]);
          }

          $("input[name=email_serv]").eq(arr['email_serv']).attr("checked", true);

          $('input#email_cnt').val(arr['email_cnt']);
          if( arr['email_jpeg'] == '0' ) {
            $('input#email_jpeg').prop('checked', false);
          } else {
            $('input#email_jpeg').prop('checked', true);
          }

          if ($("#ftp_dir_mode").val() == '2' || $("#ftp_dir_mode").val() == '3') {
            $("#ftp_dir_path").prop("disabled", "disabled");
          } else {
            $("#ftp_dir_path").removeAttr("disabled");
          }

          if ($("#ftp_fname_mode").val() == '2' || $("#ftp_fname_mode").val() == '3') {
            $("#ftp_fname_prefix").prop("disabled", "disabled");
          } else {
            $("#ftp_fname_prefix").removeAttr("disabled");
          }

          $('#sms_server').change(function(event) {
            my.changeSmsServer();
          });
          my.changeSmsServer();
        },
        changeSmsServer: function() {
          var server = $('#sms_server').val();
          if (server == 'BIZ PPURIO') {
            $('#sms_appid').attr('disabled', 'disabled');
          } else {
            $('#sms_appid').removeAttr("disabled");
          }
        }
    },
    EventSensor : {
        init: function() {

            // arrays for camera dropdown list
            var camarray = {};
            for( var i=0 ; i < INFO_DVRCHANNEL ; i ++ ) {
                camarray[i] = i+1;
            }

            // arrays for alarm dropdown list
            var aroutarray = {};
            var reg_anf1648 = /_ANF.*1648.*/;
            var reg_anf0824 = /_ANF.*0824.*/;
            var reg_anf0412 = /_ANF.*0412.*/;

            for( var i=0, alarm=1, relay=1 ; i < NUM_ALARMS ; i ++ ) {
                if( i < NUM_ALARM_IPCAM ) {
                    aroutarray[i] = i+1;
                } else {
                  if (INFO_MODEL.indexOf("UTM") >= 0 ||
                      INFO_MODEL.indexOf("ATM") >= 0) {
                    aroutarray[i] = 'R'+(relay++);
                  } else if( reg_anf1648.test(INFO_MODEL) ) {
                    if( i < 8 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0824.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0412.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( INFO_MODEL == "_ATM_0412H" ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else {
                    aroutarray[i] = 'A'+(alarm++);
                  }
                }

            }

            makeSelectOptions('#lcamera_all', camarray);
            $("#lcamera_all").multiselect({
              noneSelectedText: "----",
              horizontal: true,
              width : '90%'
            });

            makeSelectOptions('#arout_all', aroutarray);
            $("#arout_all").multiselect({
              noneSelectedText: "----",
              horizontal: true,
              width : '90%'
            });

            for( var i=0, sensor=1 ; i < NUM_SENSORS ; i++ ) {
                // table row title
                if( i < NUM_SENSOR_IPCAM ) {
                    $("span.lbl" + (i+1)).text( (i+1) );
                } else {
                    $("span.lbl" + (i+1)).text( 'AI ' + (sensor++) );
                }

                // make dropdown list
                makeSelectOptions('#lcamera' + i, camarray);
                makeSelectOptions('#arout' + i, aroutarray);

                $("#lcamera"+i).multiselect({
                    horizontal: true,
                    width : '90%'
                });
                $("#arout" + i).multiselect({
                    horizontal: true,
                    width : '90%'
                });
            }

            if( (typeof(INFO_ALARM_SENSOR) != 'undefined') && (INFO_ALARM_SENSOR.aout_dvr == 0) ){
              $("#arout_all").multiselect('disable');
              for(var ch=0; ch<INFO_DVRCHANNEL; ch++) {
                $("#arout"+ch).multiselect('disable');
              }
            }


        },

        updateName: function(ch, val) {
            $('#name' + ch).val(val);
        },

        updateOperation: function(ch, val) {
            makeSelectSelected('#op_type'+ch, val);
        },

        updateLinkedCamera: function(ch, val) {
            var jqobj = $('#lcamera' + ch);
            setListByStr(jqobj, val);
            $("#lcamera" + ch).multiselect("refresh");
        },
        getLinkedCamera: function(ch) {
            var str = '0000000000000000';
            var jqobj = $('#lcamera' + ch);
            str = getStrByList(jqobj, str);

            return str;
        },
        updateAlarmOut: function(ch, val) {
            var jqobj = $('#arout' + ch);

            var correct_str;
            if( NUM_ALARM_IPCAM > 0 ) {
              correct_str = val.substr(0, NUM_ALARM_IPCAM) + val.substr(16, NUM_ALARM_DVR);
            } else {
              correct_str = val.substr(0, NUM_ALARM_DVR);
            }

            setListByStr(jqobj, correct_str);

            $("#arout" + ch).multiselect("refresh");
        },
        getAlarmOut: function(ch) {
            var str = '00000000000000000000000000000000';
            var jqobj = $('#arout' + ch);
            str = getStrByList(jqobj, str);

            return str;
        },
        updateBuzzer: function(ch, val) {
            setCheckByChar($('#buzzer'+ch), val);
        },
        updateVpopup: function(ch, val) {
            setCheckByChar($('#vpopup'+ch), val);
        },
        updateOpopup: function(ch, val) {
            setCheckByChar($('#opopup'+ch), val);
        },
        updateEmail: function(ch, val) {
            setCheckByChar($('#email'+ch), val);
        },
        updateFtp: function(ch, val) {
          setCheckByChar($('#ftp'+ch), val);
        },
        updateMobile: function(ch, val) {
          setCheckByChar($('#mobile'+ch), val);
        },
        updateMobilePush: function(ch, val) {
          setCheckByChar($('#mobilepush'+ch), val);
        },
        update: function(array) {
          var v = this;

          for( var ch=0 ; ch < NUM_SENSORS ; ch++ ) {
            v.updateName(ch, array['name'+ch]);
            v.updateOperation(ch, array['op_type'+ch]);

            v.updateLinkedCamera(ch, array['lcamera'+ch]);
            v.updateAlarmOut(ch, array['arout'+ch]);

            v.updateBuzzer(ch, array['buzzer'+ch]);
            v.updateVpopup(ch, array['vpopup'+ch]);
            v.updateOpopup(ch, array['opopup'+ch]);
            v.updateEmail(ch, array['email'+ch]);
            if (typeof array['ftp' + ch] != undefined) {
              v.updateFtp(ch, array['ftp'+ch]);
            }
            if (typeof array['mobile'] != undefined) {
              v.updateMobile(ch, array['mobile'+ch]);
              v.updateMobilePush(ch, array['mobilepush'+ch]);
            }

            var ptzPresets = makePtzPresets(array);
            var ptzPresetArr = makePtzPresetPick(array, ch);
            window.ptzAct[ch].update(ptzPresetArr);
          }

        }
    },
    EventMotion : {
        init: function() {

            for( var i=NUM_SENSORS ; i < MAX_SENSORS ; i++ ) {
                $("tr#sensor"+i).remove();
            }

            // arrays for dropdown list
            var camarray = {};
            for( var i=0 ; i < INFO_DVRCHANNEL ; i ++ ) {
                camarray[i] = i+1;
            }

            var aroutarray = {};
            var reg_anf1648 = /_ANF.*1648.*/;
            var reg_anf0824 = /_ANF.*0824.*/;
            var reg_anf0412 = /_ANF.*0412.*/;

            for( var i=0, alarm=1, relay=1 ; i < NUM_ALARMS ; i ++ ) {
                if( i < NUM_ALARM_IPCAM ) {
                    aroutarray[i] = i+1;
                } else {
                  if (INFO_MODEL.indexOf("UTM") >= 0 ||
                      INFO_MODEL.indexOf("ATM") >= 0) {
                    aroutarray[i] = 'R'+(relay++);
                  } else if( reg_anf1648.test(INFO_MODEL) ) {
                    if( i < 8 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0824.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0412.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( INFO_MODEL == "_ATM_0412H" ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  }else {
                    aroutarray[i] = 'A'+(alarm++);
                  }
                }
            }
            makeSelectOptions('#lcamera_all', camarray);
            $("#lcamera_all").multiselect({
              noneSelectedText: "----",
              horizontal: true,
              width : '90%'
            });

            makeSelectOptions('#arout_all', aroutarray);
            $("#arout_all").multiselect({
              noneSelectedText: "----",
              horizontal: true,
              width : '90%'
            });

            for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
                // make dropdown list
                makeSelectOptions('#lcamera' + i, camarray);
                makeSelectOptions('#arout' + i, aroutarray);

                $("#lcamera"+i).multiselect({
                    horizontal: true,
                    width : '90%'
                });
                $("#arout" + i).multiselect({
                    horizontal: true,
                    width : '90%'
                });
            }

          //remove alarm out rows from table when model is not support alarm out.
          /*if(INFO_MODEL.indexOf('UTM4G') > -1)
          {
            var elem_th_alarmout = document.getElementById('lang_alarmout').parentNode;
            elem_th_alarmout.parentNode.removeChild(elem_th_alarmout);
            
            elem_th_alarmout = document.getElementById('arout_all').parentNode;
            elem_th_alarmout.parentNode.removeChild(elem_th_alarmout);

            for(var ch=0; ch<INFO_DVRCHANNEL; ch++) {
              elem_th_alarmout = document.getElementById('arout'+ch).parentNode;
              elem_th_alarmout.parentNode.removeChild(elem_th_alarmout);              
            }

            document.getElementById('lang_action').parentNode.colSpan--;
          }*/

          //if( (typeof(INFO_ALARM_SENSOR) != 'undefined') && (INFO_ALARM_SENSOR.ain_dvr == 0) ){
          //
          //}

          if( (typeof(INFO_ALARM_SENSOR) != 'undefined') && (INFO_ALARM_SENSOR.aout_dvr == 0) ){
            $("#arout_all").multiselect('disable');
            for(var ch=0; ch<INFO_DVRCHANNEL; ch++) {
              $("#arout"+ch).multiselect('disable');
            }
          }          

        },

        updateInterval: function(ch, val) {
            var op = $("#interval" + ch).children('option');

            for( var i=0 ; i < op.length ; i++ ) {
                if( val == $(op[i]).val() ) {
                    $(op[i]).prop('selected', true);
                }
            }

            //$("#interval" + ch).multiselect("update");


            //$('interval'+ch).val(val);
        },
        updateAlarmOut: function(ch, val) {
            var jqobj = $('#arout' + ch);
            var correct_str;
            if( NUM_ALARM_IPCAM > 0 ) {
              correct_str = val.substr(0, NUM_ALARM_IPCAM) + val.substr(16, NUM_ALARM_DVR);
            } else {
              correct_str = val.substr(0, NUM_ALARM_DVR);
            }

            setListByStr(jqobj, correct_str);

            $("#arout" + ch).multiselect("refresh");
        },
        updateBuzzer: function(ch, val) {
            setCheckByChar($('#buzzer'+ch), val);
        },
        updateVpopup: function(ch, val) {
            setCheckByChar($('#vpopup'+ch), val);
        },
        updateEmail: function(ch, val) {
            setCheckByChar($('#email'+ch), val);
        },
        updateFtp: function(ch, val) {
          setCheckByChar($('#ftp'+ch), val);
        },
        updateMobile: function(ch, val) {
          setCheckByChar($('#mobile'+ch), val);
        },
        updateMobilePush: function(ch, val) {
          setCheckByChar($('#mobilepush'+ch), val);
        },
        update: function(array) {
          var v = this;

          for( var ch=0 ; ch < INFO_DVRCHANNEL ; ch++ ) {
            v.updateInterval(ch, array['interval'+ch]);
            v.updateAlarmOut(ch, array['arout'+ch]);

            v.updateBuzzer(ch, array['buzzer'+ch]);
            v.updateVpopup(ch, array['vpopup'+ch]);
            v.updateEmail(ch, array['email'+ch]);
            v.updateFtp(ch, array['ftp'+ch]);
            v.updateMobile(ch, array['mobile'+ch]);
            v.updateMobilePush(ch, array['mobilepush'+ch]);
            var ptzPresets = makePtzPresets(array);
            var ptzPresetArr = makePtzPresetPick(array, ch);
            window.ptzAct[ch].update(ptzPresetArr);
          }
        }

    },
    EventVloss : {
        init: function() {
            var aroutarray = {};
            var reg_anf1648 = /_ANF.*1648.*/;
            var reg_anf0824 = /_ANF.*0824.*/;
            var reg_anf0412 = /_ANF.*0412.*/;

            for( var i=0, alarm=1, relay=1 ; i < NUM_ALARMS ; i ++ ) {
                if( i < NUM_ALARM_IPCAM ) {
                    aroutarray[i] = i+1;
                } else {
                  if (INFO_MODEL.indexOf("UTM") >= 0 ||
                      INFO_MODEL.indexOf("ATM") >= 0) {
                    aroutarray[i] = 'R'+(relay++);
                  } else if( reg_anf1648.test(INFO_MODEL) ) {
                    if( i < 8 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0824.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0412.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( INFO_MODEL == "_ATM_0412H" ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  }else {
                    aroutarray[i] = 'A'+(alarm++);
                  }
                }
            }

            makeSelectOptions('#arout_all', aroutarray);
            $("#arout_all").multiselect({
              noneSelectedText: "----",
              horizontal: true,
              width : '90%'
            });

            for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
                // make dropdown list
                makeSelectOptions('#arout' + i, aroutarray);

                $("#arout" + i).multiselect({
                    horizontal: true,
                    width : '90%'
                });
            }

            if(false && INFO_MODEL.indexOf("ANF4G") > 0) {
              $(".vlossIgnoreInterval").show();
              $("table.event_vloss col.col2").css("width", "20%");
              $("table.event_vloss col.col3").css("width", "20%");
              $("table.event_vloss col.col4").css("width", "20%");
            }

            $('input:button.c_sp_btn_okcancel').click( function () {
                $("#arout" + 1).multiselect("refresh");
            });

            //remove alarm out rows from table when model is not support alarm out.
            /*if(INFO_MODEL.indexOf('UTM4G') > -1)
            {
              var elem_th_alarmout = document.getElementById('lang_alarmout').parentNode;
              elem_th_alarmout.parentNode.removeChild(elem_th_alarmout);
              
              elem_th_alarmout = document.getElementById('arout_all').parentNode;
              elem_th_alarmout.parentNode.removeChild(elem_th_alarmout);

              for(var ch=0; ch<INFO_DVRCHANNEL; ch++) {
                elem_th_alarmout = document.getElementById('arout'+ch).parentNode;
                elem_th_alarmout.parentNode.removeChild(elem_th_alarmout);              
              }

              document.getElementById('lang_action').parentNode.colSpan--;
            }*/

            if( (typeof(INFO_ALARM_SENSOR) != 'undefined') && (INFO_ALARM_SENSOR.aout_dvr == 0) ){
              $("#arout_all").multiselect('disable');
              for(var ch=0; ch<INFO_DVRCHANNEL; ch++) {
                $("#arout"+ch).multiselect('disable');
              }
            }

        },
        updateAlarmOut: function(ch, val) {
            var jqobj = $('#arout' + ch);
            var correct_str;
            if( NUM_ALARM_IPCAM > 0 ) {
              correct_str = val.substr(0, NUM_ALARM_IPCAM) + val.substr(16, NUM_ALARM_DVR);
            } else {
              correct_str = val.substr(0, NUM_ALARM_DVR);
            }

            setListByStr(jqobj, correct_str);

            $("#arout" + ch).multiselect("refresh");
        },
        updateVlossIgnoreInterval: function(ch, val) {
          var jqobj = $('#vlossIgnoreInterval' + ch);
          jqobj.val(val);
        },
        updateBuzzer: function(ch, val) {
            setCheckByChar($('#buzzer'+ch), val);
        },
        updateEmail: function(ch, val) {
            setCheckByChar($('#email'+ch), val);
        },
        updateFtp: function(ch, val) {
          setCheckByChar($('#ftp'+ch), val);
        },
        updateMobile: function(ch, val) {
          setCheckByChar($('#mobile'+ch), val);
        },
        updateMobilePush: function(ch, val) {
          setCheckByChar($('#mobilepush'+ch), val);
        },
        update: function(array) {
          var v = this;

          for( var ch=0 ; ch < INFO_DVRCHANNEL ; ch++ ) {
            v.updateAlarmOut(ch, array['arout'+ch]);
            v.updateVlossIgnoreInterval(ch, array['vlossIgnoreInterval'+ch]);

            v.updateBuzzer(ch, array['buzzer'+ch]);
            v.updateEmail(ch, array['email'+ch]);
            v.updateFtp(ch, array['ftp'+ch]);
            v.updateMobile(ch, array['mobile'+ch]);
            v.updateMobilePush(ch, array['mobilepush'+ch]);

            var ptzPresets = makePtzPresets(array);
            var ptzPresetArr = makePtzPresetPick(array, ch);
            window.ptzAct[ch].update(ptzPresetArr);
          }
        }

    },
    EventTamper : {
        init: function() {
            // arrays for dropdown list
            var camarray = {};
            for( var i=0 ; i < INFO_DVRCHANNEL ; i ++ ) {
                camarray[i] = i+1;
            }

            var aroutarray = {};
            var reg_anf1648 = /_ANF.*1648.*/;
            var reg_anf0824 = /_ANF.*0824.*/;
            var reg_anf0412 = /_ANF.*0412.*/;

            for( var i=0, alarm=1, relay=1 ; i < NUM_ALARMS ; i ++ ) {
                if( i < NUM_ALARM_IPCAM ) {
                    aroutarray[i] = i+1;
                } else {
                  if (INFO_MODEL.indexOf("UTM") >= 0 ||
                      INFO_MODEL.indexOf("ATM") >= 0) {
                    aroutarray[i] = 'R'+(relay++);
                  } else if( reg_anf1648.test(INFO_MODEL) ) {
                    if( i < 8 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0824.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0412.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( INFO_MODEL == "_ATM_0412H" ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else {
                    aroutarray[i] = 'A'+(alarm++);
                  }
                }
            }

            makeSelectOptions('#lcamera_all', camarray);
            $("#lcamera_all").multiselect({
              noneSelectedText: "----",
              horizontal: true,
              width : '90%'
            });

            makeSelectOptions('#arout_all', aroutarray);
            $("#arout_all").multiselect({
              noneSelectedText: "----",
              horizontal: true,
              width : '90%'
            });

            for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
                // make dropdown list
                makeSelectOptions('#lcamera' + i, camarray);
                makeSelectOptions('#arout' + i, aroutarray);

                $("#lcamera"+i).multiselect({
                    horizontal: true,
                    width : '90%'
                });
                $("#arout" + i).multiselect({
                    horizontal: true,
                    width : '90%'
                });
            }

        },

        updateInterval: function(ch, val) {
            var op = $("#interval" + ch).children('option');

            for( var i=0 ; i < op.length ; i++ ) {
                if( val == $(op[i]).val() ) {
                    $(op[i]).prop('selected', true);
                }
            }

        },
        updateLinkedCamera: function(ch, val) {
            var jqobj = $('#lcamera' + ch);
            setListByStr(jqobj, val);
            $("#lcamera" + ch).multiselect("refresh");
        },
        getLinkedCamera: function(ch) {
            var str = '0000000000000000';
            var jqobj = $('#lcamera' + ch);
            str = getStrByList(jqobj, str);

            return str;
        },
        updateAlarmOut: function(ch, val) {
            var jqobj = $('#arout' + ch);

            var correct_str;
            if( NUM_ALARM_IPCAM > 0 ) {
              correct_str = val.substr(0, NUM_ALARM_IPCAM) + val.substr(16, NUM_ALARM_DVR);
            } else {
              correct_str = val.substr(0, NUM_ALARM_DVR);
            }

            setListByStr(jqobj, correct_str);

            $("#arout" + ch).multiselect("refresh");
        },
        updateBuzzer: function(ch, val) {
            setCheckByChar($('#buzzer'+ch), val);
        },
        updateVpopup: function(ch, val) {
            setCheckByChar($('#vpopup'+ch), val);
        },
        updateEmail: function(ch, val) {
            setCheckByChar($('#email'+ch), val);
        },
        updateFtp: function(ch, val) {
          setCheckByChar($('#ftp'+ch), val);
        },
        updateMobile: function(ch, val) {
          setCheckByChar($('#mobile'+ch), val);
        },
        updateMobilePush: function(ch, val) {
          setCheckByChar($('#mobilepush'+ch), val);
        },
        update: function(array) {
          var v = this;

          for( var ch=0 ; ch < INFO_DVRCHANNEL ; ch++ ) {
            v.updateInterval(ch, array['interval'+ch]);
            v.updateLinkedCamera(ch, array['lcamera'+ch]);
            v.updateAlarmOut(ch, array['arout'+ch]);

            v.updateBuzzer(ch, array['buzzer'+ch]);
            v.updateVpopup(ch, array['vpopup'+ch]);
            v.updateEmail(ch, array['email'+ch]);
            v.updateFtp(ch, array['ftp'+ch]);
            v.updateMobile(ch, array['mobile'+ch]);
            v.updateMobilePush(ch, array['mobilepush'+ch]);
          }
        }

    },
    EventVCA : {
        init: function() {
            var aroutarray = {};
        },
        updateBuzzer: function(ch, val) {
            setCheckByChar($('#buzzer'+ch), val);
        },
        updateVpopup: function(ch, val) {
            setCheckByChar($('#vpopup'+ch), val);
        },
        updateEmail: function(ch, val) {
            setCheckByChar($('#email'+ch), val);
        },
        updateFtp: function(ch, val) {
          setCheckByChar($('#ftp'+ch), val);
        },
        updateMobile: function(ch, val) {
          setCheckByChar($('#mobile'+ch), val);
        },
        updateMobilePush: function(ch, val) {
          setCheckByChar($('#mobilepush'+ch), val);
        },
        update: function(array) {
          var v = this;

          for( var ch=0 ; ch < INFO_DVRCHANNEL ; ch++ ) {
            v.updateBuzzer(ch, array['buzzer'+ch]);
            v.updateVpopup(ch, array['vpopup'+ch]);
            v.updateEmail(ch, array['email'+ch]);
            v.updateFtp(ch, array['ftp'+ch]);
            v.updateMobile(ch, array['mobile'+ch]);
            v.updateMobilePush(ch, array['mobilepush'+ch]);
          }
        }

    },
    EventSystem : {
        checks : [
            'disk_over_buzzer',
            'disk_over_opopup',
            'disk_over_email',
            'disk_over_ftp',
            'disk_over_mobile',
            'disk_over_mobilepush',
            'disk_full_buzzer',
            'disk_full_opopup',
            'disk_full_email',
            'disk_full_ftp',
            'disk_full_mobile',
            'disk_full_mobilepush',
            'disk_exhau_buzzer',
            'disk_exhau_opopup',
            'disk_exhau_email',
            'disk_exhau_ftp',
            'disk_exhau_mobile',
            'disk_exhau_mobilepush',
            'disk_smart_buzzer',
            'disk_smart_opopup',
            'disk_smart_email',
            'disk_smart_ftp',
            'disk_smart_mobile',
            'disk_smart_mobilepush',
            'disk_nodisk_buzzer',
            'disk_nodisk_opopup',
            'disk_nodisk_email',
            'disk_nodisk_ftp',
            'disk_nodisk_mobile',
            'disk_nodisk_mobilepush',
            'rec_pstart_buzzer',
            'rec_pstart_email',
            'rec_pstart_ftp',
            'rec_pstart_mobile',
            'rec_pstart_mobilepush',
            'sys_booting_buzzer',
            'sys_booting_email',
            'sys_booting_ftp',
            'sys_booting_mobile',
            'sys_booting_mobilepush',
            'sys_logon_fail_buzzer',
            'sys_logon_fail_opopup',
            'sys_logon_fail_email',
            'sys_logon_fail_ftp',
            'sys_logon_fail_mobile',
            'sys_logon_fail_mobilepush',
            'sys_fan_fail_buzzer',
            'sys_fan_fail_opopup',
            'sys_fan_fail_email',
            'sys_fan_fail_ftp',
            'sys_fan_fail_mobile',
            'sys_fan_fail_mobilepush',
            'sys_temper_fail_buzzer',
            'sys_temper_fail_opopup',
            'sys_temper_fail_email',
            'sys_temper_fail_ftp',
            'sys_temper_fail_mobile',
            'sys_temper_fail_mobilepush',
            'sys_POE_fail_buzzer',
            'sys_POE_fail_opopup',
            'sys_POE_fail_email',
            'sys_POE_fail_ftp',
            'sys_POE_fail_mobile',
            'sys_POE_fail_mobilepush',
            'net_eth_trouble_buzzer',
            'net_eth_trouble_opopup',
            'net_eth_trouble_email',
            'net_eth_trouble_ftp',
            'net_eth_trouble_mobile',
            'net_eth_trouble_mobilepush',
            'net_rfail_buzzer',
            'net_rfail_opopup',
            'net_rfail_email',
            'net_rfail_ftp',
            'net_rfail_mobile',
            'net_rfail_mobilepush',
            'net_ddns_fail_buzzer',
            'net_ddns_fail_opopup',
            'net_ddns_fail_email',
            'net_ddns_fail_ftp',
            'net_ddns_fail_mobile',
            'net_ddns_fail_mobilepush',
            'net_dhcp_fail_buzzer',
            'net_dhcp_fail_opopup',
            'net_dhcp_fail_email',
            'net_dhcp_fail_ftp',
            'net_dhcp_fail_mobile',
            'net_dhcp_fail_mobilepush'
        ],
        init: function() {
            var aroutarray = {};
            var reg_anf1648 = /_ANF.*1648.*/;
            var reg_anf0824 = /_ANF.*0824.*/;
            var reg_anf0412 = /_ANF.*0412.*/;

            for( var i=0, alarm=1, relay=1 ; i < NUM_ALARMS ; i ++ ) {
                if( i < NUM_ALARM_IPCAM ) {
                    aroutarray[i] = i+1;
                } else {
                  if (INFO_MODEL.indexOf("UTM") >= 0 ||
                      INFO_MODEL.indexOf("ATM") >= 0) {
                    aroutarray[i] = 'R'+(relay++);
                  } else if( reg_anf1648.test(INFO_MODEL) ) {
                    if( i < 8 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0824.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( reg_anf0412.test(INFO_MODEL) ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else if( INFO_MODEL == "_ATM_0412H" ) {
                    if( i < 4 ) {
                      aroutarray[i] = 'R'+(relay++);
                    } else {
                      aroutarray[i] = 'A'+(alarm++);
                    }
                  } else {
                    aroutarray[i] = 'A'+(alarm++);
                  }
                }
            }
            var c = $z.current;
            var ml = c.multilists;
            var mlAll = c.multilistAll;

            for ( i in c.multilistAll ) {
              var id = '#' + mlAll[i];

              makeSelectOptions(id, aroutarray);

              $(id).multiselect({
                noneSelectedText: "----",
                horizontal: true,
                width : '90%'
              });
            }

            for( i in ml ) {
                var id = '#' + ml[i];

                makeSelectOptions(id, aroutarray);

                $(id).multiselect({
                    horizontal: true,
                    width : '90%'
                });
            }

            if( INFO_MODEL.indexOf("IPX") >= 0 ) {
              $(".foripx").show();
            } else if( INFO_MODEL.indexOf("UTM") >= 0 ) {
              $(".exceptUTM").hide();
              $(".forANF").hide();
            } else if( INFO_MODEL.indexOf("ANF") >= 0 ) {
              $(".forANF").show();
            } else {
              $(".forANF").hide();
            }

            var patt = /IPX.*VE/;

            if( patt.exec(INFO_MODEL) != null ) {
              $("#sys_fan_fail_arout").multiselect("disable");
              $("#sys_fan_fail_buzzer").prop("disabled", true);
              $("#sys_fan_fail_opopup").prop("disabled", true);
              $("#sys_fan_fail_email").prop("disabled", true);
              $("#sys_fan_fail_ftp").prop("disabled", true);
              $("#sys_fan_fail_mobile").prop("disabled", true);
            }

            patt = /IPX.*ECO/;

            if( patt.exec(INFO_MODEL) != null ) {
              $("#sys_fan_fail_arout").multiselect("disable");
              $("#sys_fan_fail_buzzer").prop("disabled", true);
              $("#sys_fan_fail_opopup").prop("disabled", true);
              $("#sys_fan_fail_email").prop("disabled", true);
              $("#sys_fan_fail_ftp").prop("disabled", true);
              $("#sys_fan_fail_mobile").prop("disabled", true);

              $("#sys_POE_fail_arout").multiselect("disable");
              $("#sys_POE_fail_threshold").prop("disabled", true);
              $("#sys_POE_fail_buzzer").prop("disabled", true);
              $("#sys_POE_fail_opopup").prop("disabled", true);
              $("#sys_POE_fail_email").prop("disabled", true);
              $("#sys_POE_fail_ftp").prop("disabled", true);
              $("#sys_POE_fail_mobile").prop("disabled", true);
            }
            
            $("#net_dhcp_fail_email").prop("disabled", true);
            $("#net_dhcp_fail_ftp").prop("disabled", true);

          //disable alarm out rows from table when model is not support alarm out.
          if( (typeof(INFO_ALARM_SENSOR) != 'undefined') && (INFO_ALARM_SENSOR.aout_dvr == 0) ){

            var event_title = {
              'disk': ['over', 'full', 'exhau', 'smart', 'nodisk'],
              'rec': ['pstart'],
              'sys': ['booting', 'logon_fail', 'fan_fail', 'temper_fail', 'POE_fail'],
              'net': ['eth_trouble', 'rfail', 'ddns_fail']
            }

            for(var title in event_title)
            {
              $("#"+title+"_arout_all").multiselect('disable');

              //remove *title*_*event*_arout from table.
              for(var event_name in event_title[title])
              {
                $("#"+title+"_"+event_title[title][event_name]+"_arout").multiselect('disable');
              }
            }
          }

        },
        update: function(arr) {
            var c = $z.current;
            var ml = c.multilists;

            for( i in ml ) {
                var jqobj = $('#' + ml[i]);
                var liststr = arr[ml[i]];

                if( liststr ) {
                  var correct_str;


                  if( NUM_ALARM_IPCAM > 0 ) {
                    correct_str = liststr.substr(0, NUM_ALARM_IPCAM) + liststr.substr(16, NUM_ALARM_DVR);
                  } else {
                    correct_str = liststr.substr(0, NUM_ALARM_DVR);
                  }

                  setListByStr(jqobj, correct_str);
                  jqobj.multiselect("refresh");
                }
            }

            for( i in this.checks ) {
                var jqobj = $('#' + this.checks[i]);
                console.log(this.checks[i]+" "+arr[this.checks[i]]);
                setCheckByChar(jqobj, arr[this.checks[i]]);
            }

            $("#disk_exhau_threshold").val(arr["disk_exhau_threshold"]);
            $("#sys_logon_fail_count").val(arr["sys_logon_fail_count"]);
            $("#sys_POE_fail_threshold").val(arr["sys_POE_fail_threshold"]);
            $("#net_rfail_count").val(arr["net_rfail_count"]);
            $("#net_ddns_fail_count").val(arr["net_ddns_fail_count"]);


        }

    }

});
