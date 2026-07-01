/**
* @author chcha
*/

$z.m({
  CamTitle: {
    menu : 'camera.title',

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
  CamImage : {
    menu : 'camera.image',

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
  CamImageAdvanced: {
    menu : 'camera.advanced',

    beforeLoad : function(data) {
      $z.log('in Model, beforeLoad called.');
      return data;            
    },
    makeupData: function(data) {
      if (!data.cam_adv_btn_cmd)
        data.cam_adv_btn_cmd = '0';
      for (name in data)
      {
        if ( data[name] == null || data[name] == '' )
          data[name] =  this.origData[name];
        this.origData['flag'] = data['falg'];
      }
      return data;
    },
    beforeSave : function(data) {
      $z.log('in Model, beforeSave called.');
      data.flag = "0";
      if (!data.cam_adv_btn_cmd)
        data.cam_adv_btn_cmd = '0';
      for (name in data)
      {
        if ( data[name] == null || data[name] == '' )
          data[name] =  this.origData[name];
        this.origData['flag'] = data['falg'];
      }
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
    updateData: function(data, callback) {
      this.data = data;

      $.event.trigger("EVT_MODEL_UPDATE", [ this.data] );

      if( typeof callback == 'function' ) {
        callback.call();
      }
    },
    afterLoad : function(result) {
      $z.log('in Model, afterLoad called.');
      this.data = encode_to_array(result);
      return result;
    },
    afterSave : function(result) {
      $z.log('in Model, afterSave called.');
      dvrpoke.start();
      return procResult(result);
    }
  },
  CamCompatibility : {
    menu : 'camera.compatibility',
    beforeLoad : function(data) {
      return data;
    },
    makeupData: function(data) {
      for (var i in data) {
        if (data[i] == null)
          data[i] = "0";
      }
      switch(data.antiflicker) {
        case '1':
          data['max_shutter'] = data['max_shutter_60'];
          break;
        case '2':
          data['max_shutter'] = data['max_shutter_50'];
          break;
        case '4':
          data['max_shutter'] = data['max_shutter_off'];
          break;
        default:
          break;
      }
      return data;
    },
    compareTo: function(curArr) {
      for( name in curArr) {
        if (name == "ch")
          continue;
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
  CamCovert : {
    menu : 'camera.covert',
    checks : [
      'cv_admin',
      'cv_manager',
      'cv_user',
      'cv_logoff',
    ],        

    makeupData : function(data) {
      /*
      for( var i in this.checks ) {
      for( var j=0 ; j < INFO_DVRCHANNEL ; j++ ) {
      data[this.checks[i] + j ] = data[this.checks[i] + j] ? "1" : "0";
      }
      }
      */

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
  CamMotion : {
    menu : 'camera.motion',

    makeupData : function(data) {
      data['area' ] = this.data['area'];

      return data;            
    },
    beforeLoad : function(data) {
      return data;
    },
    beforeSave : function(data) {
      dvrpoke.stop();

      var d = $.extend(true, {}, this.data);
      $.extend(d, data);
      data = $.extend({}, d);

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
      return procResult(result);
    },
    update : function(data) {
      $.extend(this.data, data);
    }
  },
  CamPrivMask : {
    menu : 'camera.privmask',

    makeupData : function(data) {
      var d = $.extend(true, {}, this.data);
      $.extend(d, data);
      data = $.extend({}, d);

      return data;            
    },
    beforeLoad : function(data) {
      return data;
    },
    beforeSave : function(data) {
      dvrpoke.stop();

      var d = $.extend(true, {}, this.data);
      $.extend(d, data);
      data = $.extend({}, d);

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
    },
    update : function(data) {
      $.extend(this.data, data);
    }
  },
  CamType : {
    menu : 'camera.type',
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
  CamPTZ : {
    menu : 'camera.ptz',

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
  CamTamper : {
    menu : 'camera.tamper',

    makeupData : function(data) {
      data['area'] = this.data['area'];
      if (data['area'] == '')
        data['area'] = '111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111111'

      return data;            
    },
    beforeLoad : function(data) {
      return data;
    },
    beforeSave : function(data) {
      dvrpoke.stop();

      var d = $.extend(true, {}, this.data);
      $.extend(d, data);
      data = $.extend({}, d);

      data['rebl_area'] = this.data['area'];

      data['menu'] = this.menu;
      data['action'] = 'set_setup';

      if( $z.debug ) {
        data['debug'] = '1';
      }

      return data;

    },
    afterLoad : function(result) {
      this.data = encode_to_array(result);
      this.data['area'] = this.data['rebl_area'];
      return result;
    },
    afterSave : function(result) {
      dvrpoke.start();
      return procResult(result);
    },
    update : function(data) {
      $.extend(this.data, data);
    },
    CamPTZ : {
      menu : 'camera.ptz',

      beforeLoad : function(data) {
        $z.log('beforeLoad called.');
        return data;                        
      },
      beforeSave : function(data) {
        $z.log('beforeSave called.');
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
      makeupData: function(data) {
        $z.log('makeupData called.');
        return data;
      },
      afterLoad : function(result) {
        $z.log('afterLoad called.');
        this.data = encode_to_array(result);
        return result;
      },
      afterSave : function(result) {
        $z.log('afterSave called.');
        dvrpoke.start();
        return procResult(result);
      } 
    }
  }
});

