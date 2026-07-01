/**
 * @author chcha
 */

$z.v({
    DispOSD : {
        init: function() {
            $('#border_color').change(function() {
                var css = $("select#border_color option:selected").attr('class');
                $(this).attr('class', css).blur();;
            });

            if( typeof LANGLIST != 'undefined' ) {
              $('#language').empty();
              for( var lang in LANGLIST ) {
                $('#language').append($('<option>').val(lang).html(lang).attr('id','lang_'+lang));
              }
            } else {
              
            }
        },
        update: function(array) {
            $z.log('array = ' + array);
            
            $('#cam_title').val(array['cam_title']);
            $('#recod_mode').val(array['recod_mode']);
            $('#audio_mode').val(array['audio_mode']);
            if (INFO_AUDIO_SUPPORT == '1') {
              $('#audio_mode').attr('disabled', false);
            } else {
              $('#audio_mode').attr('disabled', true);
            }
            
            $('#status_bar_timeout').val(array['status_bar_timeout']);
            $('#timeline_fs').val(array['timeline_fs']);
            $('#border').val(array['border']);
            $('#border_color').val(array['border_color']).trigger('change');
            
            $('#language').val(array['language']);
            lang_file('','SETUPDISPOSD');
        }
    },
    DispMonitor: {
        init: function() {
        },
        update: function(array) {
            $z.log('array = ' + array);                
            
            $('#seq_dwell').val(array['seq_dwell']);        
            $('#spot_dwell').val(array['spot_dwell']);        
            $('#aspect_ratio').val(array['aspect_ratio']);        
            
            $('#monitor_type').val(array['monitor_type']);        
        }
    },
  SoundAudio: {
    init: function() {
      audioCh = new Array();
      for( var ch=1 ; ch <= INFO_DVRCHANNEL ; ch++ ) {
          audioCh.push("CH" + (ch));
      }
      if (INFO_MODEL.indexOf('HDS') >= 0) {
        audioCh = new Array();

        if (INFO_MODEL.indexOf('0806') >= 0) {
          normalStart = 1;
          normalEnd = 4;
          sdiStart = 1;
          sdiEnd = 8;
        } else if (INFO_MODEL.indexOf('1609') >= 0) {
          normalStart = 1;
          normalEnd = 8;
          sdiStart = 9;
          sdiEnd = 16;
        }

        for (var ch = normalStart ; ch <= normalEnd ; ch += 1) {
          audioCh.push("CH " + ch);
        }

        for (var ch = sdiStart ; ch <= sdiEnd ; ch += 1) {
          audioCh.push("CH " + ch + '(SDI)');
        }
      }
      makeSelectOptions("#live" , audioCh);

      if (INFO_AUDIO_SUPPORT == '1') {
        $('#live').removeAttr('disabled');
        $('#mic').removeAttr('disabled');
        $('#netaudiotrans').removeAttr('disabled');
        $('#netaudiorecv').removeAttr('disabled');
      } else {
        $('#live').attr('disabled', 'disabled');
        $('#mic').attr('disabled', 'disabled');
        $('#netaudiotrans').attr('disabled', 'disabled');
        $('#netaudiorecv').attr('disabled', 'disabled');
      }
    },
    update: function(array) {
      $z.log('array = ' + array);
      $('#live').val(array['live']);
      $('#mic').val(array['mic']);
      $('#netaudiotrans').val(array['netaudiotrans']);
      $('#netaudiorecv').val(array['netaudiorecv']);
      $('#remote').val(array['remote']);
    }
  }
});
