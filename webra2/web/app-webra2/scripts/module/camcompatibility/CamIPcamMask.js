/*******************************
2015.08.19.
********************************/

'use strict';

angular.module('webra.module.ipcam', [])
  .factory('IpCamModule', function() {
//start
    var LOW = 0;
    var HIGH = 1;

    var IMAGE = 0;
    var EXPOSURE = 1;
    var FOCUS = 2;

    var IpCam = {};
    var support_exposure = [0, 0];
    var support_image = [0, 0];
    var support_focus = [0, 0];

    var base_shutter_table;
    var model_name = null;
    var flag_poe_on_off = true;

    IpCam.getModelName = function()
    {
      return model_name;
    }

    IpCam.getPoeOnOff = function()
    {
      return flag_poe_on_off;
    }

    IpCam.setPoeOnOff = function(param_flag)
    {
      flag_poe_on_off = param_flag;
    }

    IpCam.getBaseShutterTable = function()
    {
      return base_shutter_table;
    }

    IpCam.getSupportMask = function(param_tap, param_index)
    {
      switch(param_tap)
      {
        case 'exposure':
          return support_exposure[param_index];
        break;
        case 'image':
          return support_image[param_index];
        break;
        case 'focus':
          return support_focus[param_index];
        break;
      }
    }

    IpCam.findObjectUseBitmask = function(param_objects, param_category, param_index)
    {
      //param_objects: object list.
      //param_category: category or category high.
      //param_index: low, high
      //param_mode: visible, invisible, enable, disable.
      var objects = new Array();

      for(var index=0; index < param_objects.length; index++)
      {
        for(var key in param_objects[index])
        {
          if(param_objects[index][key] != null
            && param_objects[index][key].getObject() != null
            && (param_objects[index][key].getObject().getCategory(param_index) & param_category) != 0)
          {
            objects.push(param_objects[index][key]);
          }
        }
      }

      return objects;
    }

    IpCam.findObjectUseBitmask_reverse = function(param_objects, param_category, param_index, param_mode)
    {
      //param_objects: object list.
      //param_category: invisible category, visible category, enable category, disable category.
      //param_index: low, high.
      //param_mode: visible, invisible, enable, disable.
      var bit = "";
      var objects = new Array();

      if(param_index == HIGH)
      {
        bit = "_high";
      }
      else
      {
        bit = "";
      }

      for(var index=0; index < param_objects.length; index++)
      {
        for(var key in param_objects[index])
        {
          if(param_objects[index][key] != null
            && param_objects[index][key].getObject() != null
            && param_objects[index][key].isVisible()
            && (param_objects[index][key].getObject()[param_mode+"_category"+bit] & param_category) != 0)
          { 
            objects.push(param_objects[index][key]);
          }
        }
      }
    
      return objects;
    }

    IpCam.getExposureObject = function(param_key)
    {
      for(var i=0; i<CompatibilityExposureObject.length; i++)
      {
        if(CompatibilityExposureObject[i][param_key] != undefined)
        {
          return CompatibilityExposureObject[i][param_key];
        }
      }

      return undefined;
    }

    IpCam.getExposureObjectById = function(param_id)
    {
      for(var index in CompatibilityExposureObject)
      {
        for(var key in CompatibilityExposureObject[index])
        {
          if(CompatibilityExposureObject[index][key].getId != null && CompatibilityExposureObject[index][key].getId() == param_id)
          {
            return CompatibilityExposureObject[index][key];
          }
        }
      }
    }

    IpCam.getImageObject = function(param_key)
    {
      for(var i=0; i<ComaptibilityImageObject.length; i++)
      {
        if(ComaptibilityImageObject[i][param_key] != undefined)
        {
          return ComaptibilityImageObject[i][param_key];
        }
      }

      return undefined;
    }

    IpCam.getFocusObject = function(param_key)
    {
      for(var i=0; i<CompatibilityFocusObject.length; i++)
      {
        if(CompatibilityFocusObject[i][param_key] != undefined)
        {
          return CompatibilityFocusObject[i][param_key];
        }
      }
    }

    IpCam.initObjects = function()
    {
      initImageObjects();
      initExposureObjects();
      initFocusObjects();

      support_exposure = [0, 0];
      support_image = [0, 0];
      support_focus = [0, 0];
    }

    IpCam.updateImageView = function(data)
    {
      support_image[LOW] = data.supported.image.low;
      support_image[HIGH] = data.supported.image.high;
      model_name = data.model;
      flag_poe_on_off = data.poe_on_off;

      var index = null;
      var obj = null;

      if(support_image[LOW] == 0 && support_image[HIGH] == 0)
      {  //not connected.
        support_image[LOW] |= 1<<0; //sharpness
        support_image[LOW] |= 1<<1; //brightness
        support_image[LOW] |= 1<<2; //contrast
        support_image[LOW] |= 1<<3; //color
        support_image[LOW] |= 1<<20; //tint(hue)

        support_image[LOW] |= 1<<4; //auto focus
        support_image[LOW] |= 1<<14; //white balance
      }

      for(index=0; index < CompatibilityImageObject.length; index++)
      {
        for(obj in CompatibilityImageObject[index])
        {
          if(CompatibilityImageObject[index][obj] != null)
          {
            CompatibilityImageObject[index][obj].update(data);  

            if(data.supported.image.low == 0 && data.supported.image.high == 0)
            { 
              if(CompatibilityImageObject[index][obj].getObject() != undefined)
              {
                CompatibilityImageObject[index][obj].getObject().setDependentCategory(0, 0);
              }
              CompatibilityImageObject[index][obj].disable();

            }

            if(CompatibilityImageObject[index][obj].getObject() == null
              ||((CompatibilityImageObject[index][obj].getObject().getCategory(LOW) & support_image[LOW]) == 0
                && (CompatibilityImageObject[index][obj].getObject().getCategory(HIGH) & support_image[HIGH]) == 0))
            {
              CompatibilityImageObject[index][obj].flag_support = false;
            }
            else
            {
              CompatibilityImageObject[index][obj].visible();
            }

          }
        }
      }

      return CompatibilityImageObject;
    }

    IpCam.updateExposureView = function(data)
    {
      support_exposure[LOW] = data.supported.exposure.low;
      support_exposure[HIGH] = data.supported.exposure.high;
      
      var index = null;
      var obj = null;

      if(support_exposure[LOW] == 0 && support_exposure[HIGH] == 0)
      {  //not connected.
        support_exposure[LOW] |= 1<<0;  //exposure mode
        support_exposure[LOW] |= 1<<22; //blc mode
        support_exposure[LOW] |= 1<<23; //blc level

        support_exposure[HIGH] |= 1<<1; //defog
        support_exposure[HIGH] |= 1<<2; //hlc

        support_exposure[LOW] |= 1<<2; //minetime
        support_exposure[LOW] |= 1<<3; //maxetime

        support_exposure[LOW] |= 1<<5; //mingain
        support_exposure[LOW] |= 1<<6; //maxgain

        support_exposure[LOW] |= 1<<8; //miniris
        support_exposure[LOW] |= 1<<9; //maxiris

        support_exposure[LOW] |= 1<<26; //wdrmode
        support_exposure[LOW] |= 1<<28; //ircut

        data.defog = {
          flag_show: true,
          cnt: 1
        };

        data.hlc = {
          flag_show: true,
          cnt: 1
        };

        data.defog[0] = {
          caption: " ",
          category: 0,
          category_high: 2,
          dependent_category: 0,
          dependent_category_high: 0,
          disable_category: 0,
          disable_category_high: 0,
          enable_category: 0,
          enable_category_high: 0,
          invisible_category: 0,
          invisible_category_high: 0,
          visible_category: 0,
          visible_category_high: 0,
          selected: 1,
          value: 0
        }

        data.hlc[0] = {
          caption: " ",
          category: 0,
          category_high: 4,
          dependent_category: 0,
          dependent_category_high: 0,
          disable_category: 0,
          disable_category_high: 0,
          enable_category: 0,
          enable_category_high: 0,
          invisible_category: 0,
          invisible_category_high: 0,
          visible_category: 0,
          visible_category_high: 0,
          selected: 1,
          value: 0
        }
      }

      for(index = 0; index < CompatibilityExposureObject.length; index++)
      {
        for(obj in CompatibilityExposureObject[index])
        {
          if(CompatibilityExposureObject[index][obj] != null)
          {
            CompatibilityExposureObject[index][obj].update(data);  

            if(data.supported.exposure.low == 0 && data.supported.exposure.high == 0)
            { 
              if(CompatibilityExposureObject[index][obj].getObject != undefined && 
                CompatibilityExposureObject[index][obj].getObject() != undefined && CompatibilityExposureObject[index][obj].getType() == 'dropdownbox') {
                CompatibilityExposureObject[index][obj].getObject().setDependentCategory(0, 0);
                CompatibilityExposureObject[index][obj].getObject().setInvisibleCategory(0, 0);
              }
              else if(CompatibilityExposureObject[index][obj].getObject() != undefined) {
                CompatibilityExposureObject[index][obj].getObject().setDependentCategory(0, 0);
              }
              CompatibilityExposureObject[index][obj].disable();
            }

            if(CompatibilityExposureObject[index][obj].getObject() == null
              || ((CompatibilityExposureObject[index][obj].getObject().getCategory(LOW) & support_exposure[LOW]) == 0
                && (CompatibilityExposureObject[index][obj].getObject().getCategory(HIGH) & support_exposure[HIGH]) == 0))
            {
              if(obj.indexOf('BASE_SHUTTER') >= 0)
              {
                if(CompatibilityExposureObject[index][obj].options.length == 0)
                {
                  CompatibilityExposureObject[index][obj].flag_support = false;
                }
                else
                {
                  if(CompatibilityExposureObject[index][obj].selected == null)
                  {
                    CompatibilityExposureObject[index][obj].selected = CompatibilityExposureObject[index][obj].options[0].value;
                  }
                  
                  if(model_name != 'Not connected')
                  {
                    CompatibilityExposureObject[index][obj].flag_support = true;  
                  }
                  else
                  {
                    CompatibilityExposureObject[index][obj].flag_support = false;
                  }
                }  
                continue;
              }
              CompatibilityExposureObject[index][obj].flag_support = false;
            }
            else
            {
              CompatibilityExposureObject[index][obj].visible();
            }

          }
        }
      }

      base_shutter_table = data.base_shutter_table;

      return CompatibilityExposureObject;
    }


    IpCam.updateFocusView = function(data)
    {
      var index;
      var obj;
      var count = 0;

      if(data.supported == null) {
        data.supported = 0;
        data.dnn_comp_mode = 0;
        data.tem_comp_mode = 0;
      }

      if(data.supported != null)
      {
        support_focus = data.supported.focus;

        for(index=0; index < CompatibilityFocusObject.length; index++)
        {
          for(obj in CompatibilityFocusObject[index])
          {
            CompatibilityFocusObject[index][obj].options = new Array();
            CompatibilityFocusObject[index][obj].options[0] = new CompatibilityOptionObject();
            CompatibilityFocusObject[index][obj].options[1] = new CompatibilityOptionObject();
            CompatibilityFocusObject[index][obj].options[0].setValue(0);
            CompatibilityFocusObject[index][obj].options[1].setValue(1);
            CompatibilityFocusObject[index][obj].options[0].setCaption("OFF");
            CompatibilityFocusObject[index][obj].options[1].setCaption("ON");

            CompatibilityFocusObject[index][obj].flag_support = true;
            CompatibilityFocusObject[index][obj].visible();
            CompatibilityFocusObject[index][obj].setSelected(data[CompatibilityFocusObject[index][obj].id]);

            if(count < 32)
            {
              //LOW
              if((support_focus & (1 << count)) == 0)
              {
                CompatibilityFocusObject[index][obj].disable();
              }
            }
            else
            {
              //HIGH
            }

            count++;
          }
        }
      }

      return CompatibilityFocusObject;
    }

    var DropdownBox = function(param_id) 
    {
      if(param_id == null) return;

      this.type = "dropdownbox";
      this.id = param_id;
      this.callback = null;
      this.flag_show = false;
      this.flag_disable = false;
      this.flag_support = true;
      this.selected = null;
      this.options = new Array();
    }

    var TimeRangeDropdownBox = function(param_id) 
    {
      if(param_id == null) return;

      this.type = "timerangedropdownbox";
      this.id = param_id;
      this.callback = null;
      this.flag_show = false;
      this.flag_disable = false;
      this.flag_support = true;
      this.start_hour = null;
      this.start_min = null;
      this.end_hour = null;
      this.end_min = null;
    }

    var SliderSpinner = function(param_id) 
    {
      if(param_id == null) return;

      this.type = "sliderspinner";
      this.id = param_id;
      this.callback = null;
      this.flag_show = false;
      this.flag_disable = false;
      this.flag_support = true;
      this.object = null;

      this.min = 0;
      this.max = 0;
    }
  
    var Button = function(param_id)
    {
      if(param_id == null) return;

      this.type = "button";
      this.id = param_id;
      this.callback = null;
      this.flag_show = false;
      this.flag_disable = false;
      this.flag_support = true;
      this.object = null;
    }

    DropdownBox.prototype = {
      enable: function(){this.flag_disable = false;},
      disable: function(){this.flag_disable = true;},
      isDisable: function(){return this.flag_disable;},
      visible: function(){this.flag_show = true;},
      invisible: function(){this.flag_show = false;},
      isVisible: function(){return this.flag_show;},
      isSupport: function(){return this.flag_support;},
      findValueByCaption: function(param_caption)
      {
        for(var key in this.options)
        {
          if(this.options[key].caption.indexOf(param_caption) >= 0)
          {
            return this.options[key].value;
          }
        }

        return null;
      },
      update: function(data){
        if(this.id == null){return false;}
        if(data == null){return false;}

        //is not support.
        if(data[this.id] != null && data[this.id].cnt == 0)
        {
          this.flag_show = false;
          this.flag_support = false;
        }
        else if(data[this.id] == null)
        {
          this.flag_support = false;
          return false;
        }
        else
        {
          //this.flag_show = true;
          this.flag_support = true;
        }

        var option = null;
        for(var i=0; i < parseInt(data[this.id].cnt); i++)
        {
          option = new CompatibilityOptionObject();
          option.setCategory(data[this.id][i].category, data[this.id][i].category_high);
          option.setDependentCategory(data[this.id][i].dependent_category, data[this.id][i].dependent_category_high);
          option.setEnableCategory(data[this.id][i].enable_category, data[this.id][i].enable_category_high);
          option.setDisableCategory(data[this.id][i].disable_category, data[this.id][i].disable_category_high);
          option.setVisibleCategory(data[this.id][i].visible_category, data[this.id][i].visible_category_high);
          option.setInvisibleCategory(data[this.id][i].invisible_category, data[this.id][i].invisible_category_high);
          option.setValue(data[this.id][i].value);
          option.setSelected(data[this.id][i].selected);
          option.setCaption(data[this.id][i].caption);
          option.setVisible(true);
          this.options.push(option);

          if(parseInt(option.selected) == 1)
          {
            this.setSelected(option.value);
            //console.log(this.id +" selected: "+this.getSelected()+" "+option.selected);
          }
        }

      },
      getCaption: function(){return this.caption},
      getType: function(){return this.type;},
      getId: function(){return this.id;},
      getSelected: function(){return this.selected;},
      setSelected: function(param_selected){this.selected = param_selected;},
      getOptions: function(){return this.options;},
      getObject: function(){
        if(this.options.length > 0) {
          for(var i in this.options)
          {
            if(this.getSelected() != null && this.getSelected() == this.options[i].getValue())
            {
              return this.options[i];
            }
          }
        }
      },
      setCallback: function(param_callback)
      {
        this.callback = param_callback;
      }
    }

    TimeRangeDropdownBox.prototype = {
      enable: function(){this.flag_disable = false;},
      disable: function(){this.flag_disable = true;},
      isDisable: function(){return this.flag_disable;},
      visible: function(){this.flag_show = true;},
      invisible: function(){this.flag_show = false;},
      isVisible: function(){return this.flag_show;},
      isSupport: function(){return this.flag_support;},
      update: function(data){
        if(this.id == null){return false;}
        if(data == null){return false;}

        //is not support.
        if(data[this.id] != null && data[this.id].cnt == 0)
        {
          this.flag_show = false;
          this.flag_support = false;
        }
        else if(data[this.id] == null)
        {
          this.flag_support = false;
          return false;
        }
        else
        {
          //this.flag_show = true;
          this.flag_support = true;
        }

        this.start_hour = new CompatibilityOptionObject();
        this.start_min = new CompatibilityOptionObject();
        this.end_hour = new CompatibilityOptionObject();
        this.end_min = new CompatibilityOptionObject();

        this.start_hour.setCategory(data[this.id].category, data[this.id].category_high);
        this.start_min.setCategory(data[this.id].category, data[this.id].category_high);
        this.end_hour.setCategory(data[this.id].category, data[this.id].category_high);
        this.end_min.setCategory(data[this.id].category, data[this.id].category_high);

        this.start_hour.setValue(data[this.id].start.hour);
        this.start_min.setValue(data[this.id].start.min);
        this.end_hour.setValue(data[this.id].end.hour);
        this.end_min.setValue(data[this.id].end.min);
      },
      getType: function(){return this.type;},
      getId: function(){return this.id;},
      getSelectedStartHour: function(){
        return this.start_hour.getValue();
      },
      getSelectedStartMin: function(){
        return this.start_min.getValue();
      },
      getSelectedEndHour: function(){
        return this.end_hour.getValue();
      },
      getSelectedEndMin: function(){
        return this.end_min.getValue();
      },
      getObject: function(param_range_category, param_time_category){
        if(param_range_category == null) {param_range_category = 'start';};
        if(param_time_category == null) {param_time_category = 'hour';};

        return this[param_range_category+"_"+param_time_category];
      },
      setCallback: function(param_callback)
      {
        this.callback = param_callback;
      }
    }

    SliderSpinner.prototype = {
      enable: function(){this.flag_disable = false;},
      disable: function(){this.flag_disable = true;},
      isDisable: function(){return this.flag_disable;},
      visible: function(){this.flag_show = true;},
      invisible: function(){this.flag_show = false},
      isVisible: function(){return this.flag_show;},
      isSupport: function(){return this.flag_support;},

      setValue: function(param_value) {
        if(param_value < this.min)
        {
          param_value = this.min;
        }

        if(param_value > this.max)
        {
          param_value = this.max;
        }

        this.value = param_value;
      },
      update: function(data) {
        if(this.id == null)
        {
          return false;
        }

        this.object = new CompatibilityValueObject();

        if(data == null){
          this.flag_support = false;

          this.object.setMin(0);
          this.object.setMax(0);
          this.object.setDifference(0);
          this.object.setValue(0);
          return false;
        }
        else
        {
          this.flag_support = true;

          this.object.setCategory(data[this.id].category, data[this.id].category_high);
          this.object.setDependentCategory(data[this.id].dependent_category, data[this.id].dependent_category_high);
          this.object.setValue(data[this.id].value);

          this.object.setMin(data[this.id].min);
          this.object.setMax(data[this.id].max);
          this.object.setDifference(data[this.id].difference);

          return true;
        }
      },
      getObject: function(){/*console.log(this.object);*/ return this.object;},
      getType: function(){return this.type;},
      getId: function(){return this.id;}
    }

    Button.prototype = {
      enable: function(){this.flag_disable = false;},
      disable: function(){this.flag_disable = true;},
      isDisable: function(){return this.flag_disable;},
      visible: function(){this.flag_show = true;},
      invisible: function(){this.flag_show = false;},
      isVisible: function(){return this.flag_show;},
      isSupport: function(){return this.flag_support;},
      update: function(data){
        if(this.id == null){return false;}
        if(data == null){return false;}

        this.object = new CompatibilityValueObject();

        switch(this.getId())
        {
          case "onepush":
            this.object.setCategory(1<<8, 0);
          break;
          case "home":
            this.object.setCategory(1<<18, 0);
          break;
          case "focusnear":
            this.object.setCategory(1<<21, 0);
          break;
          case "focusfar":
            this.object.setCategory(1<<21, 0);
          break;
          case "calibration":
            this.object.setCategory(0, 1<<5);
          break;
        }
      },
      getObject: function(){return this.object;},
      getType: function(){return this.type;},
      getId: function(){return this.id;}
    }

    var CompatibilityValueObject = function() {
      this.category = null;
      this.category_high = null;
      this.dependent_category = null;
      this.dependent_category_high = null;
      this.difference = null;
      this.value = null;
    }

    var CompatibilityOptionObject = function() {
      this.category = null;
      this.category_high = null;
      this.value = null;
      this.selected = null; // 0= false; 1= true
      this.dependent_category = null;
      this.dependent_category_high = null;
      this.enable_category = null;
      this.enable_category_high = null;
      this.disable_category = null;
      this.disable_category_high = null;
      this.visible_category = null;
      this.visible_category_high = null;
      this.invisible_category = null;
      this.invisible_category_high = null;
      this.caption = null;
      this.difference = null;
      this.func_callback = null;
      this.visible = true;
    }

    CompatibilityValueObject.prototype = {
      setCategory: function(param_category0, param_category1)
      {
        this.category = param_category0;
        this.category_high = param_category1;
      },
      getCategory: function(param_index)
      {
        switch(param_index)
        {
          default:
          case LOW:
            return this.category;
          break;
          case HIGH:
            return this.category_high;
          break;
        }
      },
      setDependentCategory: function(param_category0, param_category1)
      {
        this.dependent_category = param_category0;
        this.dependent_category_high = param_category1;
      },
      getDependentCategory: function(param_index)
      {
        switch(param_index)
        {
          default:
          case LOW:
            return this.dependent_category;
          break;
          case HIGH:
            return this.dependent_category_high;
          break;
        }
      },
      setDifference: function(param_difference)
      {
        this.difference = param_difference;
      },
      getDifference: function()
      {
        return this.difference;
      },
      setValue: function(param_value)
      {
        this.value = param_value;
      },
      getValue: function()
      {
        return this.value;
      },
      setMin: function(param_min)
      {
        this.min = param_min;
      },
      getMin: function()
      {
        return this.min;
      },
      setMax: function(param_max)
      {
        this.max = param_max;
      },
      getMax: function()
      {
        return this.max;
      }
    }

    CompatibilityOptionObject.prototype = {
      setCategory: function(param_category0, param_category1)
      {
        this.category = param_category0;
        this.category_high = param_category1;
      },
      getCategory: function(param_index)
      {
        switch(param_index)
        {
          default:
          case LOW:
            return this.category;
          break;
          case HIGH:
            return this.category_high;
          break;
        }
      },
      setDependentCategory: function(param_category0, param_category1)
      {
        this.dependent_category = param_category0;
        this.dependent_category_high = param_category1;
      },
      getDependentCategory: function(param_index)
      {
        switch(param_index)
        {
          default:
          case LOW:
            return this.dependent_category;
          break;
          case HIGH:
            return this.dependent_category_high;
          break;
        }
      },
      setEnableCategory: function(param_category0, param_category1)
      {
        this.enable_category = param_category0;
        this.enable_category_high = param_category1;
      },
      getEnableCategory: function(param_index)
      {
        switch(param_index)
        {
          default:
          case LOW:
            return this.enable_category;
          break;
          case HIGH:
            return this.enable_category_high;
          break;
        }
      },
      setDisableCategory: function(param_category0, param_category1)
      {
        this.disable_category = param_category0;
        this.disable_category_high = param_category1;
      },
      getDisableCategory: function(param_index)
      {
        switch(param_index)
        {
          default:
          case LOW:
            return this.disable_category;
          break;
          case HIGH:
            return this.disable_category_high;
          break;
        }
      },
      setVisibleCategory: function(param_category0, param_category1)
      {
        this.visible_category = param_category0;
        this.visible_category_high = param_category1;
      },
      getVisibleCategory: function(param_index)
      {
        switch(param_index)
        {
          default:
          case LOW:
            return this.visible_category;
          break;
          case HIGH:
            return this.visible_category_high;
          break;
        }
      },
      setInvisibleCategory: function(param_category0, param_category1)
      {
        this.invisible_category = param_category0;
        this.invisible_category_high = param_category1;
      },
      getInvisibleCategory: function(param_index)
      {
        switch(param_index)
        {
          default:
          case LOW:
            return this.invisible_category;
          break;
          case HIGH:
            return this.invisible_category_high;
          break;
        }
      },
      setCaption: function(param_caption)
      {
        this.caption = param_caption;
      },
      getCaption: function() 
      {
        return this.caption;
      },
      setValue: function(param_value)
      {
        this.value = param_value;
        if(this.callback != null)
        {
          this.callback();
        }
      },
      getValue: function()
      {
        //console.log(this.caption+": "+this.value);
        return this.value;
      },
      setSelected: function(param_selected)
      {
        this.selected = param_selected;
      },
      getSelected: function()
      {
        return this.selected;
      },
      setVisible: function(param_visible)
      {
        this.visible = param_visible;
      },
      getVisible: function()
      {
        return this.visible;
      },
      setCallback: function(param_callback)
      {
        this.callback = param_callback;
      }
    }

  	var CompatibilityImageObject = 
    [
      /*low 32bits*/
	    {
  	  /*00*/  "IMAGE_ONVIF_BRIGHTNESS"         : null,
  	  /*01*/  "IMAGE_ONVIF_CONTRAST"           : null,
  	  /*02*/  "IMAGE_ONVIF_SHARPNESS"          : null,
  	  /*03*/  "IMAGE_ONVIF_COLOR"              : null,
  	  /*04*/  "IMAGE_ONVIF_FOCUS_MODE"         : null,
  	  /*05*/  "IMAGE_ONVIF_FOCUS_DEFAULTSPEED" : null,
  	  /*06*/  "IMAGE_ONVIF_FOCUS_NEARLIMIT"    : null,
  	  /*07*/  "IMAGE_ONVIF_FOCUS_FARLIMIT"     : null,
  	  /*08*/  "IMAGE_ONVIF_FOCUS_ONEPUSH"      : null,
  	  /*09*/  "IMAGE_ONVIF_FOCUS_ABPOSITION"   : null,
  	  /*10*/  "IMAGE_ONVIF_FOCUS_ABSPEED"      : null,
  	  /*11*/  "IMAGE_ONVIF_FOCUS_REDISTANCE"   : null,
  	  /*12*/  "IMAGE_ONVIF_FOCUS_RESPEED"      : null,
  	  /*13*/  "IMAGE_ONVIF_FOCUS_COSPEED"      : null,
  	  /*14*/  "IMAGE_ONVIF_WB_MODE"            : null,
  	  /*15*/  "IMAGE_ONVIF_WB_CRGAIN"          : null,
  	  /*16*/  "IMAGE_ONVIF_WB_CBGAIN"          : null,
  	  /*00*/   /*"IMAGE_ONVIF_IRCUT"              : null,*/
  	  /*17*/  "IMAGE_ONVIF_ROTATION"           : null,
  	  /*18*/  "IMAGE_ONVIF_FOCUS_HOME"         : null,
  	  /*19*/  /*"IMAGE_ONVIF_BLC_MODE"           : null,*/
  	  /*20*/  /*"IMAGE_ONVIF_BLC_LEVEL"          : null,*/
  	  /*21*/  "IMAGE_ONVIF_WB_PRESET"          : null,
  	  /*22*/  "IMAGE_ONVIF_TINT"               : null,
  	  /*00*/  /*"IMAGE_ONVIF_DNN_TOGGLE"         : null,*/
  	  /*23*/  "IMAGE_ONVIF_FOCUS_NEAR"         : null,
  	  /*24*/  "IMAGE_ONVIF_FOCUS_FAR"          : null,
  	  /*25*/  "IMAGE_ONVIF_FOCUS_LIMIT"        : null,
  	  /*26*/  "IMAGE_ONVIF_STABILIZER"         : null,
  	  /*27*/  "IMAGE_ONVIF_IRCORRECTION"       : null
	    }
	  ];

    var CompatibilityExposureObject = [
      /*low 32bits*/
      {
      /*00*/  "EXPOSURE_ONVIF_MODE"      : null,
      /*01*/  "EXPOSURE_ONVIF_PRIORITY"  : null,
      /*02*/  "EXPOSURE_ONVIF_MINETIME"  : null,
      /*03*/  "EXPOSURE_ONVIF_MAXETIME"  : null,
      /*04*/  "EXPOSURE_ONVIF_ETIME"     : null,
      /*05*/  "EXPOSURE_ONVIF_MINGAIN"   : null,
      /*06*/  "EXPOSURE_ONVIF_MAXGAIN"   : null,
      /*07*/  "EXPOSURE_ONVIF_GAIN"      : null,
      /*08*/  "EXPOSURE_ONVIF_MINIRIS"   : null,
      /*09*/  "EXPOSURE_ONVIF_MAXIRIS"   : null,
      /*10*/  "EXPOSURE_ONVIF_IRIS"      : null,
      /*11*/  "EXPOSURE_ONVIF_BOTTOM"    : null,
      /*12*/  "EXPOSURE_ONVIF_TOP"       : null,
      /*13*/  "EXPOSURE_ONVIF_RIGHT"     : null,
      /*14*/  "EXPOSURE_ONVIF_LEFT"      : null,
      /*15*/  "EXPOSURE_SLOWSHUTTER"     : null,
      /*16*/  "EXPOSURE_MAXAGC"          : null,
      /*17*/  "EXPOSURE_DCIRIS"          : null,
      /*18*/  "EXPOSURE_ANTI_FLICKER"           : null,
      /*19*/  "EXPOSURE_MAX_SHUTTER_50"         : null,
      /*20*/  "EXPOSURE_MAX_SHUTTER_60"         : null,
      /*21*/  "EXPOSURE_MAX_SHUTTER_OFF"        : null,
      /*22*/  "EXPOSURE_ONVIF_BLC_MODE"  : null,
      /*23*/  "EXPOSURE_ONVIF_BLC_LEVEL" : null,
      /*24*/  "EXPOSURE_ONVIF_WDR_MODE"  : null,
      /*25*/  "EXPOSURE_ONVIF_WDR_LEVEL" : null,
      /*26*/  "EXPOSURE_ONVIF_DNR_MODE"  : null,
      /*27*/  "EXPOSURE_ONVIF_IRCUT"     : null,
  
      /*28*/  "EXPOSURE_ONVIF_DNN_TOGGLE" : null,
      /*29*/  "EXPOSURE_ONVIF_ADAPTIVE_IR" : null,
  
      /*30*/  "EXPOSURE_ONVIF_DNN_SENSE_NTOD" : null
      },
      /*high 32bits*/
      {
      /*00(32)*/  "EXPOSURE_ONVIF_DNN_SENSE_DTON" : null,
      /*01(33)*/  "EXPOSURE_ONVIF_DEFOG" : null,
      /*02(34)*/  "EXPOSURE_ONVIF_HLC" : null,
      /*03(35)*/  "EXPOSURE_ONVIF_IRCUT_M"   : null,

      /*04(36)*/  "EXPOSURE_MAX_SHUTTER_MOTION_OFF": null,
      /*05(37)*/  "EXPOSURE_ONVIF_DC_IRIS_CAL": null,
      /*06(38)*/  "EXPOSURE_ANTI_FLICKER_MOTION": null,

      /*07(39)*/  "EXPOSURE_MAX_SHUTTER_MOTION_OFF_ON": null,
      /*08(40)*/  "EXPOSURE_MAX_SHUTTER_AUTO_OFF_OFF": null,
      /*09(41)*/  "EXPOSURE_MAX_SHUTTER_AUTO_OFF_ON_TV": null,
      /*10(42)*/  "EXPOSURE_MAX_SHUTTER_AUTO_OFF_ON": null,
      /*11(43)*/  "EXPOSURE_ANTI_FLICKER_MOTION_OFF": null,
      /*12(44)*/  "EXPOSURE_ANTI_FLICKER_AUTO_OFF": null,
      /*13(45)*/  "EXPOSURE_BASE_SHUTTER_50": null,
      /*14(46)*/  "EXPOSURE_BASE_SHUTTER_60": null,
      /*15(47)*/  "EXPOSURE_BASE_SHUTTER_100": null,
      /*16(48)*/  "EXPOSURE_BASE_SHUTTER_120": null,
      /*17(49)*/  "EXPOSURE_BASE_SHUTTER_100_300": null,
      /*18(50)*/  "EXPOSURE_BASE_SHUTTER_100_5000": null,
      /*19(51)*/  "EXPOSURE_BASE_SHUTTER_120_360": null,
      /*20(52)*/  "EXPOSURE_BASE_SHUTTER_120_5000": null,
      /*21(53)*/  "EXPOSURE_BASE_SHUTTER_120_262": null,
      /*22(54)*/  "EXPOSURE_BASE_SHUTTER_30_262": null,
      /*23(55)*/  "EXPOSURE_BASE_SHUTTER_25_100": null,
      /*24(56)*/  "EXPOSURE_BASE_SHUTTER_25_300": null,
      /*25(57)*/  "EXPOSURE_BASE_SHUTTER_25_5000": null,
      /*26(58)*/  "EXPOSURE_BASE_SHUTTER_30_120": null,
      /*27(59)*/  "EXPOSURE_BASE_SHUTTER_30_360": null,
      /*28(60)*/  "EXPOSURE_BASE_SHUTTER_30_5000": null,
      /*29(61)*/  "EXPOSURE_DCIRIS_MOTION": null,

      /*30(62)*/  "EXPOSURE_DNN_SCHEDULE": null
      },
      {
      /*reserved*/
      }
    ];

    var CompatibilityFocusObject = [
      {
      /*00*/"FOCUS_DNN_COMP" : null,
      /*01*/"FOCUS_TEM_COMP" : null
      }
    ];

    var initImageObjects = function()
    {
      /*low*/
      CompatibilityImageObject[0]["IMAGE_ONVIF_BRIGHTNESS"] = new SliderSpinner("brightness");
      CompatibilityImageObject[0]["IMAGE_ONVIF_CONTRAST"] = new SliderSpinner("contrast");
      CompatibilityImageObject[0]["IMAGE_ONVIF_SHARPNESS"] = new SliderSpinner("sharpness");
      CompatibilityImageObject[0]["IMAGE_ONVIF_COLOR"] = new SliderSpinner("color");
      CompatibilityImageObject[0]["IMAGE_ONVIF_TINT"] = new SliderSpinner("tint");
      CompatibilityImageObject[0]["IMAGE_ONVIF_ROTATION"] = new DropdownBox("mirror");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_NEARLIMIT"] = new SliderSpinner("nearlimit");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_FARLIMIT"] = new SliderSpinner("farlimit");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_DEFAULTSPEED"] = new SliderSpinner("defaultspeed");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_ABPOSITION"] = new SliderSpinner("abposition");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_ABSPEED"] = new SliderSpinner("abspeed");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_REDISTANCE"] = new SliderSpinner("redistance");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_RESPEED"] = new SliderSpinner("respeed");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_COSPEED"] = new SliderSpinner("cospeed");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_NEAR"] = new Button("focusnear");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_FAR"] = new Button("focusfar");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_MODE"] = new DropdownBox("focus");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_ONEPUSH"] = new Button("onepush");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_HOME"] = new Button("home");
      CompatibilityImageObject[0]["IMAGE_ONVIF_WB_MODE"] = new DropdownBox("wb");
      CompatibilityImageObject[0]["IMAGE_ONVIF_WB_CRGAIN"] = new SliderSpinner("crgain");
      CompatibilityImageObject[0]["IMAGE_ONVIF_WB_CBGAIN"] = new SliderSpinner("cbgain");
      CompatibilityImageObject[0]["IMAGE_ONVIF_WB_PRESET"] = new DropdownBox("mwb");
      CompatibilityImageObject[0]["IMAGE_ONVIF_FOCUS_LIMIT"] = new DropdownBox("focus_limit");
      CompatibilityImageObject[0]["IMAGE_ONVIF_STABILIZER"] = new DropdownBox("stabilizer");
      CompatibilityImageObject[0]["IMAGE_ONVIF_IRCORRECTION"] = new DropdownBox("ir_correction");
    }

    var initExposureObjects = function()
    {
      /*low*/
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_MODE"] = new DropdownBox("mode");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_PRIORITY"] = new DropdownBox("priority");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_MINETIME"] = new SliderSpinner("minetime");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_MAXETIME"] = new SliderSpinner("maxetime");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_ETIME"] = new SliderSpinner("etime");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_MINGAIN"] = new SliderSpinner("mingain");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_MAXGAIN"] = new SliderSpinner("maxgain");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_GAIN"] = new SliderSpinner("gain");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_MINIRIS"] = new SliderSpinner("maxiris");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_MAXIRIS"] = new SliderSpinner("miniris");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_IRIS"] = new SliderSpinner("iris");
      CompatibilityExposureObject[0]["EXPOSURE_SLOWSHUTTER"] = new DropdownBox("slowshutter");
      CompatibilityExposureObject[0]["EXPOSURE_MAXAGC"] = new DropdownBox("maxagc");
      CompatibilityExposureObject[0]["EXPOSURE_DCIRIS"] = new DropdownBox("dc_iris");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_WDR_MODE"] = new DropdownBox("wdr");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_WDR_LEVEL"] = new SliderSpinner("wdrlevel");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_DNR_MODE"] = new DropdownBox("dnr");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_BLC_MODE"] = new DropdownBox("blc");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_BLC_LEVEL"] = new SliderSpinner("blclevel");
      CompatibilityExposureObject[0]["EXPOSURE_ANTI_FLICKER"] = new DropdownBox("antiflicker");
      CompatibilityExposureObject[0]["EXPOSURE_MAX_SHUTTER_50"] = new DropdownBox("max_shutter_50");
      CompatibilityExposureObject[0]["EXPOSURE_MAX_SHUTTER_60"] = new DropdownBox("max_shutter_60");
      CompatibilityExposureObject[0]["EXPOSURE_MAX_SHUTTER_OFF"] = new DropdownBox("max_shutter_off");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_IRCUT"] = new DropdownBox("ircut");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_DNN_TOGGLE"] = new DropdownBox("dnn_toggle");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_ADAPTIVE_IR"] = new DropdownBox("adaptive_ir");
      CompatibilityExposureObject[0]["EXPOSURE_ONVIF_DNN_SENSE_NTOD"] = new SliderSpinner("dnn_sense_ntod");
        
      /*high*/
      CompatibilityExposureObject[1]["EXPOSURE_ONVIF_DNN_SENSE_DTON"] = new SliderSpinner("dnn_sense_dton");
      CompatibilityExposureObject[1]["EXPOSURE_ONVIF_DEFOG"] = new DropdownBox("defog");
      CompatibilityExposureObject[1]["EXPOSURE_ONVIF_HLC"] = new DropdownBox("hlc");
      CompatibilityExposureObject[1]["EXPOSURE_ONVIF_IRCUT_M"] = new DropdownBox("ircutm");
      CompatibilityExposureObject[1]["EXPOSURE_MAX_SHUTTER_MOTION_OFF"] = new DropdownBox("max_shutter_motion_off");
      CompatibilityExposureObject[1]["EXPOSURE_ONVIF_DC_IRIS_CAL"] = new Button("calibration");
      CompatibilityExposureObject[1]["EXPOSURE_ANTI_FLICKER_MOTION"] = new DropdownBox("antiflicker_motion");
        
      CompatibilityExposureObject[1]["EXPOSURE_MAX_SHUTTER_MOTION_OFF_ON"] = new DropdownBox("max_shutter_motion_off_on");
      CompatibilityExposureObject[1]["EXPOSURE_MAX_SHUTTER_AUTO_OFF_OFF"] = new DropdownBox("max_shutter_auto_off_off");
      CompatibilityExposureObject[1]["EXPOSURE_MAX_SHUTTER_AUTO_OFF_ON_TV"] = new DropdownBox("max_shutter_auto_off_on_tv");
      CompatibilityExposureObject[1]["EXPOSURE_MAX_SHUTTER_AUTO_OFF_ON"] = new DropdownBox("max_shutter_auto_off_on");
      CompatibilityExposureObject[1]["EXPOSURE_ANTI_FLICKER_MOTION_OFF"] = new DropdownBox("antiflicker_motion_off");
      CompatibilityExposureObject[1]["EXPOSURE_ANTI_FLICKER_AUTO_OFF"] = new DropdownBox("antiflicker_auto_off");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_50"] = new DropdownBox("base_shutter_50");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_60"] = new DropdownBox("base_shutter_60");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_100"] = new DropdownBox("base_shutter_100");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_120"] = new DropdownBox("base_shutter_120");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_100_300"] = new DropdownBox("base_shutter_100_300");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_100_5000"] = new DropdownBox("base_shutter_100_5000");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_120_360"] = new DropdownBox("base_shutter_120_360");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_120_5000"] = new DropdownBox("base_shutter_120_5000");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_120_262"] = new DropdownBox("base_shutter_120_262");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_30_262"] = new DropdownBox("base_shutter_30_262");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_25_100"] = new DropdownBox("base_shutter_25_100");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_25_300"] = new DropdownBox("base_shutter_25_300");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_25_5000"] = new DropdownBox("base_shutter_25_5000");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_30_120"] = new DropdownBox("base_shutter_30_120");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_30_360"] = new DropdownBox("base_shutter_30_360");
      CompatibilityExposureObject[1]["EXPOSURE_BASE_SHUTTER_30_5000"] = new DropdownBox("base_shutter_30_5000");
      CompatibilityExposureObject[1]["EXPOSURE_DCIRIS_MOTION"] = new DropdownBox("dc_iris_motion");

      CompatibilityExposureObject[1]["EXPOSURE_DNN_SCHEDULE"] = new TimeRangeDropdownBox("dnn_schedule");
      //this.exposureObject["EXPOSURE_ONVIF_BOTTOM"] = new SliderSpinner("bottom");
      //this.exposureObject["EXPOSURE_ONVIF_TOP"] = new SliderSpinner("top");
      //this.exposureObject["EXPOSURE_ONVIF_RIGHT"] = new SliderSpinner("right");
      //this.exposureObject["EXPOSURE_ONVIF_LEFT"] = new SliderSpinner("left");
    }

    var initFocusObjects = function()
    {
      /*low*/
      CompatibilityFocusObject[0]["FOCUS_TEM_COMP"] = new DropdownBox("tem_comp_mode");
      CompatibilityFocusObject[0]["FOCUS_DNN_COMP"] = new DropdownBox("dnn_comp_mode");
    }


    return IpCam;
//end
  });