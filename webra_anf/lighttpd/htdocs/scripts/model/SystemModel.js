/**
 * @author chcha
 */

$z.m({
    SystemDatetime: {
        menu : 'system.datetime',
        
        compareTo: function(curArr) {
          for( name in curArr) {
            if (name == 'cmd_gmttime') continue;
            if( this.origData[name] != null && curArr[name] != this.origData[name] ) {
                if( $z.debug )
                    $z.log("compareTo[" + name + "]: curr[" + curArr[name] + "] <> orig[" + this.origData[name] + "]");
                return name;
            }
          }
          
          if( $z.debug )
              $z.log("compareTo [==]");
          
          return null;
        },

        makeupData: function(data) {
          data['curr_gmttime'] = '' + this.data['curr_gmttime'];
          cmd_t = new Date();
          cmd_t = cmd_t.getTime() / 1000;
          cmd_t = cmd_t.toFixed();

          data['cmd_gmttime'] = cmd_t;
          orig_t = $z.current.origTime;
          targ_t = $z.current.m.data['curr_gmttime'];

          if (orig_t != targ_t) {
            data['change_flag'] = '1';
          } else {
            data['change_flag'] = '0';
          }
          return data;
        },
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            if( !this.compareTo(data) ) {
                return false;
            }
            
            dvrpoke.stop();
            
            data['menu'] = this.menu;
            data['action'] = 'set_setup';
                        
            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            return data;
            
        },
        afterLoad : function(result) {
            this.data = encode_to_array(result);
            return result;
        },
        afterSave : function(result) {
            dvrpoke.start();
            return procResult(result);
        }
    },
    SystemManage: {
        menu : 'system.man',
        
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            if( !this.compareTo(data) ) {
                return false;
            }
            
            dvrpoke.stop();
            
            data['menu'] = this.menu;
            data['action'] = 'set_setup';
                        
            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            return data;
            
        },
        afterLoad : function(result) {
            this.data = encode_to_array(result);
            return result;
        },
        afterSave : function(result) {
            dvrpoke.start();
            return procResult(result);
        }
    },
    SystemInfo : {
        menu : 'system.info',

        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            if( !this.compareTo(data) ) {
                return false;
            }
            
            dvrpoke.stop();
            
            data['menu'] = this.menu;
            data['action'] = 'set_setup';
                        
            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            return data;
            
        },
        afterLoad : function(result) {
            return result;
        },
        afterSave : function(result) {
            dvrpoke.start();
            alert('Setting Done');
        },
        checkNvr : function(array) {
          if (INFO_MODEL.indexOf('_IPX_') < 0 ) {
            ain_cam = array['ain_dvr'];
            ain_cam_num = array['ain_dvr_num'];
            ain_dvr = array['ain_cam'];
            ain_dvr_num = array['ain_cam_num'];
            aout_cam = array['aout_dvr'];
            aout_cam_num = array['aout_dvr_num'];
            aout_dvr = array['aout_cam'];
            aout_dvr_num = array['aout_cam'];
            array['ain_cam'] = ain_cam;
            array['ain_cam_num'] = ain_cam_num;
            array['ain_dvr'] = ain_dvr;
            array['ain_dvr_num'] = ain_dvr_num;
            array['aout_cam'] = aout_cam;
            array['aout_cam_num'] = aout_cam_num;
            array['aout_dvr'] = aout_dvr;
            array['aout_dvr_num'] = aout_dvr_num;
          }
          if (INFO_MODEL.indexOf('_HDS_') >= 0) {
            array['ain_dvr_num'] = '4';
            array['aout_dvr_num'] = '2';
          }
          return array;
        }
    },
    SystemControlDevice: {
        menu : 'system.controldev',

        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            if( !this.compareTo(data) ) {
                return false;
            }
            
            dvrpoke.stop();
            
            data['menu'] = this.menu;
            data['action'] = 'set_setup';
                        
            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            return data;
            
        },
        afterLoad : function(result) {
            this.data = encode_to_array(result);
            return result;
        },
        afterSave : function(result) {
            dvrpoke.start();
            return procResult(result);
        }
    },
    SystemSecurity: {
      menu : 'system.security',
      
      beforeLoad : function(data) {
          return data;            
      },
      beforeSave : function(data) {
          if( !this.compareTo(data) ) {
              return false;
          }
          
          dvrpoke.stop();
          
          data['menu'] = this.menu;
          data['action'] = 'set_setup';
                      
          if( $z.debug ) {
              data['debug'] = '1';
          }
          
          return data;
          
      },
      afterLoad : function(result) {
          this.data = encode_to_array(result);
          return result;
      },
      afterSave : function(result) {
          resultData = encode_to_array(result);
          
          returnValue = procResult(result);
          if (this.origData.snapshot_support === '0' && resultData.snapshot_support === '1') {
            alert(langArray['LTXT_SETUPSYSSECURITY_SNAPSHOT_CHECK']);
          }
          if (this.origData.audio_support === '0' && resultData.audio_support === '1') {
            alert(langArray['LTXT_SETUPSYSSECURITY_AUDIO_CHECK']);
          }
          dvrpoke.start();
          
          return returnValue;
      }
    }
});
