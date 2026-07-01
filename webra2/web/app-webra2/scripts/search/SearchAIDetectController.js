'use strict';

angular.module('webra.search.aidetect', [
    'webra.module.time',
    'webra.module.http',
    'webra.module.language',
    'webra.module.info',
    'webra.widget.timepicker',
    'webra.module.doublelogin',
    'webra.widget.pagination',
    'webra.module.callAfterRendering',
    'webra.module.draw'
  ])
  .controller('SearchAIDetectCtrl',
    function ($scope, timeModule1, $log, $rootScope, httpModule, languageModule, infoModule, $location, $routeParams, doubleLoginModule, $modal, $timeout, callAfterRendering, Draw) {
      $scope.printtest = function(){
        var fr_serach_name_vanila = document.getElementById("fr_search_name").value;

      }
      $scope.search_for_str = languageModule.getString("Search for...");

      $scope.turn_grey_items = function(value){
        if( value ){
          return "turn_grey_items";
        }
      }

      $scope.show_thumnail_change = function(value){
      if( value ){
        get_crop_thumbnail();
      }
    }
    
    $scope.get_group_name = function(){
      var timestamp = new Date().getTime();
      httpModule.get("/cgi-bin/webra.fcgi?camera/analysis/get_lpr_groups?"+timestamp)
      .then(function(data){
        var groups = data.data.data;
        var j = 0 ;
        for( var i=1 ; i <= 8; i++ ){
          $scope.filter.AI.LPR.GROUP[j].name = groups.lpr_groups['lpr_group_name_'+i];
          j++;  
        }
      },function(data){

      });

      httpModule.get("/cgi-bin/webra.fcgi?camera/analysis/get_fr_groups?"+timestamp)
        .then(function( data ){
          var fr_groups = {};
          var groups = data.data.data;

          for ( var i = 0 ; i < 32; i++){
            if( groups["fr_group_"+i] == "" ) continue;
            var fr_groups_arry = groups["fr_group_"+i].split(",");

            for( var j in fr_groups_arry ){
             if( fr_groups[fr_groups_arry[j]] == undefined ){
               if( fr_groups_arry[j] == "Unassigned"){
                  $scope.filter.AI.FR.GROUP_UNASSIGNED.name = languageModule.getString(fr_groups_arry[j]);
               }else if( fr_groups_arry[j] == "Unregistered"){
                $scope.filter.AI.FR.UNREGISTERED.name = languageModule.getString(fr_groups_arry[j]);
               }else{
                fr_groups[fr_groups_arry[j]] = fr_groups_arry[j];
              }
             }
            }
          }

          $scope.filter.AI.FR.GROUP = new Array();
          for( var i in fr_groups){
            $scope.filter.AI.FR.GROUP.push({
              selected : true,
              name : fr_groups[i]
            });
          }

          $scope.aiFRFilterChangeHandler();
        }, function( ){
          $scope.aiFRFilterChangeHandler();
          alert("groupname get error error");
        });
      }
      // define
    $scope.type = {
      BUILT_IN: {
        INTRUSION_DETECTION: 0,
        ILLEGAL_PARKING: 1
      },
      AI: {
        DETECTOR: 0,
        FR: 1,
        LPR: 2,
        GENERIC:999
      }
    };

    $scope.event_mask = {
      IVCA_ET_DIR_POS :	0x00000001, // Crossed positive direction.
      IVCA_ET_DIR_NEG :	0x00000002, // Crossed negative direction.
      // IVCA_ET_ENTER :	0x00000010, // Entered.
      // IVCA_ET_EXIT :	0x00000020, // Exited.
      IVCA_ET_STOPPED :	0x00000040, // Stopped.
      IVCA_ET_REMOVED :	0x00000100, // Removed.
      IVCA_ET_LOITERED :0x00000200, // Loitered.
      IVCA_ET_FALL :	0x00000400,  // Fall.
      IVCA_ET_INTRUSION :	0x00100000,	// Intrusion.
      IVCA_ET_FR : 0x00200000, // Face Reco.
      IVCA_ET_LPR : 0x00400000, // LPR.
      IVCA_ET_GENERIC : 0x10000000 // generic
    };

    $scope.gender_text = [
      "ALL",
      "MALE",
      "FEMALE"
    ];

    $scope.aiEngineOptions = [];

    $scope.engine = {
      AI: {
        title : "AI BOX/AI CAM",
        val : 0,
      },
      BUILT_IN: {
        title : "BUILT-IN AI",
        val : 1
      }
    };

    $scope.filter = {
      AI: {
        DETECTOR: {
          EVENT: {
            ALL: true,
            FORWARD: true,
            REVERSE: true,
            // ENTER: true,
            // EXIT: true,
            INTRUSION: true,
            REMOVED: true,
            LOITERING: true,
            STOPPED: true
          },
          OBJECT: {
            ALL: true,
            HUMAN: true,
            // BUS: true,
            // MOTORBIKE: true,
            CAR: true,
            // TRUCK: true,
            BIKE: true,
            TEXT: true
          }
        },
        FR:{
          UNREGISTERED : {
            selected : true,
            name : languageModule.getString("Unregistered")
          },
          GROUP_ENABLE : false,
          GROUP_ALL : false,
          GROUP_UNASSIGNED : {
            selected : true,
            name : languageModule.getString("Unassigned")
          },
          GROUP : [],
          CUSTOM_GROUP : [],
          NAME : "",
          GENDER :  0
        },
        LPR:{
          REGISTED_LICENSE : true,
          UNREGISTERED : {
            selected : true,
            name : languageModule.getString("Unregistered")
          },
          LICENSE_PLATE_NUMBER : "",
          COUNTRY : {
            selected : true,
            country : ""
          },
          GROUP_ALL : true,
          GROUP:[
            {
              selected : true,
              name : "GROUP1"
            },
            {
              selected : true,
              name : "GROUP2"
            },
            {
              selected : true,
              name : "GROUP3"
            },
            {
              selected : true,
              name : "GROUP4"
            },
            {
              selected : true,
              name : "GROUP5"
            },
            {
              selected : true,
              name : "GROUP6"
            },
            {
              selected : true,
              name : "GROUP7"
            },
            {
              selected : true,
              name : "GROUP8"
            }
            
          ],
        },
        GENERIC:{
          EVENT_ALL : true,
          EVENT : [],
          KEYWORD : {
            keyword0 : "",
            keyword1 : "",
            keyword2 : "",
            operation0 : 0,
            operation1 : 0,
            match_case : false,
            match_whole : false
          } 
        }
      }
    };

    $scope.show_thumbnail = false;

    var generateGenericSearchKeyword = function(){
      var tmp = "";
      var arr = $scope.filter.AI.GENERIC.EVENT;
      for( var i in arr ){
        if( arr[i].selected == true ){
          tmp += arr[i].name + ",";
        }
      }
      if( tmp.length != 0 ){
       tmp = tmp.substr(0, tmp.length-1);
      }
      return tmp;
    }

    var _setEventList = function(cslist){
      var listArr = cslist.split(",");
      $scope.filter.AI.GENERIC.EVENT = [];
      var list = $scope.filter.AI.GENERIC.EVENT;

      for( var i in listArr ){
        list.push({
          name : listArr[i],
          selected : true
        });
      }
    }

    var _getAiEventList = function(){
      var date = new Date();
      var timestamp = date.getTime() + date.getMilliseconds();
      var rand = Math.floor(Math.random() * 10000) + 1;
      var url = "/cgi-bin/webra.fcgi?log/ai_search/event_list";

      httpModule.get(url+"?"+timestamp+rand)
      .then(function(response){
        _setEventList(response.data.data.event_list.event_list_str);
        $scope.filter.AI.GENERIC.EVENT_ALL = true;
      },function(error){

      });
    }

    $scope.aiGenericFilterChangeHandler = function(){
      var count = 0;
      for( var idx in $scope.filter.AI.GENERIC.EVENT ){
        if ( $scope.filter.AI.GENERIC.EVENT[idx].selected == true ){
          count++;
        }
      }
      $scope.filter.AI.GENERIC.EVENT_ALL = ( ( $scope.filter.AI.GENERIC.EVENT.length ) == count );
      
    }

    $scope.genericAlgorithmAllCheck = function(value){
      for( var idx in $scope.filter.AI.GENERIC.EVENT ){
        $scope.filter.AI.GENERIC.EVENT[idx].selected = value;
      }
    }

    $scope.type_ai_detection = $scope.type.AI.GENERIC;
    $scope.type_built_in_detection = $scope.type.BUILT_IN.INTRUSION_DETECTION; // AI DETECTION TYPE DEFAULT VALUE IS 0
    $scope.type_ai_engine = $scope.engine.AI;
    $scope.option_channel = [];
    $scope.isAllChannelChecked = true;
    $scope.request_count = 11;
    $scope.eventTypeMask = 0;
    $scope.lpr_group_mask = 0;
    $scope.thdata1 = [];
    $scope.thdata2 = [];
    $scope.thdata3 = [];
    $scope.tg_thumbnail = false;
    $scope.thumb_index = 0;
    $scope.search_text = "";

    $scope.idz_human_detection = true;
    $scope.idz_vehicle_detection = false;
    // $scope.idz_vehicle_detection_bus = false;
    $scope.idz_vehicle_detection_car = false;
    $scope.idz_vehicle_detection_bike = false;
    $scope.idz_animal_detection = false;
    $scope.ipz_vehicle_detection = false;
    // $scope.ipz_vehicle_detection_bus = false;
    $scope.ipz_vehicle_detection_car = false;
    $scope.ipz_vehicle_detection_bike = false;

    $scope.fr_group_not_selected = false;
    $scope.fr_group_all = false;

    $scope.onObjectlist = [];

    var _option_category = {
      idz_human: [],
      idz_vehicle: ['car', 'bike'],
      idz_animal: [],
      ipz_vehicle: ['car', 'bike']
    };

    // initializing
    function init(){
      for(var i=0; i<infoModule.max_channel; i++) {
        $scope.option_channel[i] = true; // BASICALLY ALL CHANNEL OPTION IS CHECKED.
      }
      if( infoModule.vendor == 'DAYOU' ){
        $scope.isDayou = true;
      }

      $scope.engine.AI.title = "";
      $scope.engine.BUILT_IN.title = "";
      
      $scope.type_ai_engine = $scope.engine.AI;
      $scope.aiEngineOptions = [];

      if( infoModule.supported_va.is_supported_aibox || infoModule.supported_va.is_supported_aicam ){
        if( infoModule.supported_va.is_supported_aicam ){
          $scope.engine.AI.title += languageModule.getString("AI CAM")
        }
        if( infoModule.supported_va.is_supported_aibox && infoModule.supported_va.is_supported_aicam ){
          $scope.engine.AI.title += "/";
        }
        if( infoModule.supported_va.is_supported_aibox ){
          $scope.engine.AI.title += languageModule.getString("AI BOX");
        }
        $scope.aiEngineOptions.push( $scope.engine.AI );
      }

      if( infoModule.supported_va.is_supported_dlva ){
        $scope.engine.BUILT_IN.title = languageModule.getString("BUILT-IN AI");
        $scope.aiEngineOptions.push( $scope.engine.BUILT_IN );
      }

      if( infoModule.vendor.indexOf("VIDECON") >= 0 ){
        $scope.aiEngineOptions.forEach( function( engine ){ 
          if( engine == $scope.engine.BUILT_IN )
          $scope.type_ai_engine = $scope.engine.BUILT_IN;
        })
      }

      setTimeout(function () {
        $rootScope.$broadcast('player:change_view_event_1ch', 0);
        $rootScope.$broadcast('player:playback:stop');
      }, 1000);
    }

    _getAiEventList();
    // scope function
    $scope.changeHandlerChannel = function(param_index, param_value){
      var is_all_channel_checked = false;
      
      if(param_index >= 0) {
        $scope.option_channel[param_index] = param_value;
        is_all_channel_checked = _isAllChannelChecked();
        $scope.isAllChannelChecked = is_all_channel_checked;
      } else {
        for(var i=0; i<infoModule.max_channel; i++) {
          $scope.option_channel[i] = param_value;
        }
      }
    }

    $scope.changeHandlerOption = function(param_value, param_main, param_sub){
      var _key_main_category = null;
      var _key_sub_category = null;
      var _tmp_key = null;

      _key_main_category = param_main+'_detection';
      param_sub != undefined ? _key_sub_category = param_main+'_detection_'+param_sub 
                             : _key_sub_category = null;

      _key_sub_category != null ? $scope[_key_sub_category] = param_value //param_main + _detection_ + param_sub
                                : $scope[_key_main_category] = param_value; //param_main + _detection

      if(_key_sub_category != null) {
        $scope[_key_main_category] = _isAllSubCategoryChecked(param_main);
      } else {
        for(var i=0; i<_option_category[param_main].length; i++) {
          _tmp_key = param_main+"_detection_"+_option_category[param_main][i];
          $scope[_tmp_key] = param_value;
        }
      }
    }

    $scope.aiDetectorFilterAllChangeHandler = function(param_filter) {
      var filter_list = ['EVENT', 'OBJECT'];

      if(filter_list.indexOf(param_filter) < 0) {return false;}

      for(var title in $scope.filter.AI.DETECTOR[param_filter]) {
        if(title != undefined && title != "ALL") {
          $scope.filter.AI.DETECTOR[param_filter][title] = $scope.filter.AI.DETECTOR[param_filter].ALL;
        }
      }
    }

    $scope.aiDetectorFilterChangeHandler = function(param_filter) {
      var filter_list = ['EVENT', 'OBJECT'];

      if(filter_list.indexOf(param_filter) < 0) {return false;}

      $scope.filter.AI.DETECTOR[param_filter].ALL = true;

      for(var title in $scope.filter.AI.DETECTOR[param_filter]) {
        if(title != undefined && title != "ALL"
           && ($scope.filter.AI.DETECTOR[param_filter][title] == false)) {
          $scope.filter.AI.DETECTOR[param_filter].ALL = false;
        }
      }
    }

    
    $scope.frGroupAllCheck = function(value){
      for( var idx in $scope.filter.AI.FR.GROUP){
        $scope.filter.AI.FR.GROUP[idx].selected = value;
      }
      for( var idx in $scope.filter.AI.FR.CUSTOM_GROUP){
        $scope.filter.AI.FR.CUSTOM_GROUP[idx].selected = value;
      }
      $scope.filter.AI.FR.GROUP_UNASSIGNED.selected = value;

      $scope.filter.AI.FR.UNREGISTERED.selected = value;

    }

    $scope.aiFRFilterChangeHandler = function(){
      var count = 0;
      for( var idx in $scope.filter.AI.FR.GROUP ){
        if ( $scope.filter.AI.FR.GROUP[idx].selected == true ){
          count++;
        }
      }

      for( var idx in $scope.filter.AI.FR.CUSTOM_GROUP ){
        if ( $scope.filter.AI.FR.CUSTOM_GROUP[idx].selected == true ){
          count++;
        }
      }

      if ( $scope.filter.AI.FR.GROUP_UNASSIGNED.selected == true ){
        count++;
      }

      if ( $scope.filter.AI.FR.UNREGISTERED.selected == true ){
        count++;
      }
      $scope.filter.AI.FR.GROUP_ALL = ( ( $scope.filter.AI.FR.GROUP.length+2 + $scope.filter.AI.FR.CUSTOM_GROUP.length ) == count );
      
      
    }

    $scope.lprGroupAllCheck = function(value){
      for( var idx in $scope.filter.AI.LPR.GROUP){
        $scope.filter.AI.LPR.GROUP[idx].selected = value;
      }
      $scope.filter.AI.LPR.UNREGISTERED.selected = value;
    }

    $scope.aiLPRFilterChangeHandler = function(){
      var count = 0;
      for( var idx in $scope.filter.AI.LPR.GROUP ){
        if ( $scope.filter.AI.LPR.GROUP[idx].selected == true ){
          count++;
        }
      }
      $scope.filter.AI.LPR.GROUP_ALL = ( $scope.filter.AI.LPR.GROUP.length == count );
      
    }

    // inner function
    var _isAllChannelChecked = function(){
      var result = true;

      for(var i=0; i<infoModule.max_channel; i++) {
        if($scope.option_channel[i] == false) {
          result = false;
          break;
        }
      }

      return result;
    }

    var _isAllSubCategoryChecked = function(param_main){
      var result = true;
      var tmp_key = null;

      if(param_main == null || param_main == undefined) {return false;}

      for(var i=0; i<_option_category[param_main].length; i++) {
        tmp_key = param_main+"_detection_"+_option_category[param_main][i];
        if ($scope[tmp_key] == false) {
          result = false;
          break;
        }
      }

      return result;
    }

    //Event LOG
    $scope.dvalog = new Array();
    $scope.isOpenFromTimepicker = false;
    $scope.isOpenToTimepicker = false;
    $scope.showMeridian = infoModule.time_format==1?true:false;

    $scope.$on('$locationChangeSuccess', function(event) {
      $location.search('starttime', null);
      $location.search('endtime', null);
    });

    $scope.$watch('starttime', function(newValue, oldValue) {
      if($scope.endtime.timestamp < newValue.timestamp){
        $scope.starttime = angular.copy(oldValue);
      }
    });

    $scope.$watch('endtime', function(newValue, oldValue) {
      if($scope.starttime.timestamp > newValue.timestamp){
        $scope.endtime = angular.copy(oldValue);
      }
    });

    $scope.init_dvalog = function() {
      doubleLoginModule.startCheck();
      $scope.setTimeInit();
      $scope.get_group_name();
      $scope.init_pagination();
      $scope.last_log_id = 0;
      $scope.last_log_id_overflow = 0;
      $scope.sort_option = 0;
      $scope.mode = 0;
      $scope.max_channel = infoModule.max_channel;
      $scope.pb_starttime = 0;
      $scope.search_str = "";
    };

    $scope.$on('device:info:maxchannel', function(event, data) {
      $scope.max_channel = data;
    });

    $rootScope.$on('search:object:edit', function(event, data) {
      var text = ""
      $scope.onObjectlist = data;
      for(var i=0; i<data.length; i++) {
        if(i==0) {
          text += data[i].name;
        } else {
          text += "," + data[i].name;
        }
      }
      $scope.search_text = text;
    });

    $rootScope.$on('search:fr_group:edit', function(event, data) {
      $scope.filter.AI.FR.CUSTOM_GROUP = data;
    });

    $scope.setTimeInit = function() {
      $scope.endtime   = new timeModule1();
      $scope.starttime = new timeModule1($scope.endtime - 300);
    };

    $scope.init_pagination = function() {
      $scope.totalItems = $scope.dvalog.length;
      // $scope.itemsPerPage = 19;
      $scope.itemsPerPage = 10;
      $scope.currentPage = 1;
    };

    $scope.clearList = function(){
      clearData();
    }

    var swapData = function(ori){
      var tmp = new Array();

      for( var i = ori.length-1 ; i >= 0 ; i-- ) {
        tmp.push(ori[i]);
      }

      return tmp;
    };

    $scope.sort_option_change = function(){
      clearData();
      $scope.get_dvalog(0);
    };

    var clearData = function() {
      // $scope.mode = 0;
      $scope.dvalog = [];
      $scope.filtereddvalog = [];
      $scope.currentPage = 1;
      $scope.last_log_id = 0;
      $scope.last_log_id_overflow = 0;
      $scope.selectedIndex = undefined;

      update_data();
    };

    

    var get_crop_thumbnail = function(thumbnail) {
      $scope.thumb_index = 0;
      for(var i = 0; i < $scope.filtereddvalog.length; i++) {
        var ch = $scope.filtereddvalog[i].ch;
        Draw.getThumbnail(ch, $scope.filtereddvalog[i].time)
        .then($scope.GetThumbnailDataSuccess, $scope.GetThumbnailDataError);
      }

    };

    var update_data = function() {
      var begin = (($scope.currentPage - 1) * $scope.itemsPerPage),
          end = begin + $scope.itemsPerPage;

      $scope.filtereddvalog = $scope.dvalog.slice(begin, end);
      $scope.totalItems = $scope.dvalog.length;
      callAfterRendering.apply($scope, function(){
        if( $scope.show_thumbnail ){
          get_crop_thumbnail();
        }
      });

    };

    $scope.$watchCollection('currentPage + numPerPage', function() {
      update_data();
    });

    $rootScope.$on('search:dva:getLog', function() {
      $scope.get_dvalog(1);
    });

    var set_event_bitmask = function() {
      var eventTypeMask = 0;
        if( $scope.type_ai_engine == 0 && $scope.type_ai_detection == 0 ){
        if($scope.filter.AI.DETECTOR.EVENT.FORWARD) eventTypeMask |= $scope.event_mask.IVCA_ET_DIR_POS;
        if($scope.filter.AI.DETECTOR.EVENT.REVERSE) eventTypeMask |= $scope.event_mask.IVCA_ET_DIR_NEG;
        // if($scope.filter.AI.DETECTOR.EVENT.ENTER) eventTypeMask |= $scope.event_mask.IVCA_ET_ENTER;
        // if($scope.filter.AI.DETECTOR.EVENT.EXIT) eventTypeMask |= $scope.event_mask.IVCA_ET_EXIT;
        if($scope.filter.AI.DETECTOR.EVENT.STOPPED) eventTypeMask |= $scope.event_mask.IVCA_ET_STOPPED;
        if($scope.filter.AI.DETECTOR.EVENT.REMOVED) eventTypeMask |= $scope.event_mask.IVCA_ET_REMOVED;
        if($scope.filter.AI.DETECTOR.EVENT.LOITERING) eventTypeMask |= $scope.event_mask.IVCA_ET_LOITERED;
        if($scope.filter.AI.DETECTOR.EVENT.FALL) eventTypeMask |= $scope.event_mask.IVCA_ET_FALL;
        if($scope.filter.AI.DETECTOR.EVENT.INTRUSION) eventTypeMask |= $scope.event_mask.IVCA_ET_INTRUSION;
      }
	  $scope.eventTypeMask = eventTypeMask;
      if( $scope.type_ai_engine == 0 && $scope.type_ai_detection == 1 ){
        eventTypeMask |= $scope.event_mask.IVCA_ET_FR;
      }
      if( $scope.type_ai_engine == 0 && $scope.type_ai_detection == 2 ){
        eventTypeMask |= $scope.event_mask.IVCA_ET_LPR;
      }
      if( $scope.type_ai_engine == 0 && $scope.type_ai_detection == $scope.type.AI.GENERIC ){
        $scope.eventTypeMask = $scope.event_mask.IVCA_ET_GENERIC;
      }
    };

    var set_lpr_group_bitmask = function() {
      var lpr_group_mask = 0;

      for( var i = 0; i < $scope.filter.AI.LPR.GROUP.length; i++ ){
        if ( $scope.filter.AI.LPR.GROUP[i].selected ){
          lpr_group_mask |= 1<<i;
        }

      }
        
      $scope.lpr_group_mask = lpr_group_mask;
    };

    $scope.get_dvalog = function(search) {
      if(search == 2) {
        clearData();
        return;
      } 

      var human_detection = "person";
      var vehicle_detection_car = "car";
      // var vehicle_detection_bus = "bus";
      var vehicle_detection_bike = "bike";
      var animal_detection = "animal";
      
      var search_str = "";
      var str_search_fr_groups = "";
      var str_search_fr_name = "";
      var str_search_fr_gender = "";
      var str_search_lpr_license_number = "";
      var bool_fr_group_selected = $scope.filter.AI.FR.GROUP_ENABLE;
      var bool_fr_unassigned_selected = $scope.filter.AI.FR.GROUP_UNASSIGNED.selected ;
      var bool_fr_unregistered_selected = $scope.filter.AI.FR.UNREGISTERED.selected;
      
      
      // var search_lpr_country_str = "";
      var ch = [];
      

      set_event_bitmask();
      

      for(var i = 0; i < 32; i++) {
        if(i < infoModule.max_channel && $scope.option_channel[i] == true) {
          ch[i] = 1;
        } else {
          ch[i] = 0;
        }
      }

      // search_str == "" ? "ex" : "ex, ex1"
      if($scope.type_ai_engine == $scope.engine.AI) {
        if( $scope.type_ai_detection == 0 ){
          // OBJECT DETECT
          $scope.filter.AI.DETECTOR.OBJECT.HUMAN && search_str == "" ? search_str += "person"
          : $scope.filter.AI.DETECTOR.OBJECT.HUMAN ? search_str += "," + "person" : {};

          //  $scope.filter.AI.DETECTOR.OBJECT.BUS && search_str == "" ? search_str += "bus"
          //  : $scope.filter.AI.DETECTOR.OBJECT.BUS ? search_str += "," + "bus" : {};

          //  $scope.filter.AI.DETECTOR.OBJECT.MOTORBIKE && search_str == "" ? search_str += "motorbike"
          //  : $scope.filter.AI.DETECTOR.OBJECT.MOTORBIKE ? search_str += "," + "motorbike" : {};

          $scope.filter.AI.DETECTOR.OBJECT.CAR && search_str == "" ? search_str += "car"
          : $scope.filter.AI.DETECTOR.OBJECT.CAR ? search_str += "," + "car" : {};

          //  $scope.filter.AI.DETECTOR.OBJECT.TRUCK && search_str == "" ? search_str += "truck"
          //  : $scope.filter.AI.DETECTOR.OBJECT.TRUCK ? search_str += "," + "truck" : {};

          $scope.filter.AI.DETECTOR.OBJECT.BIKE && search_str == "" ? search_str += "bike"
          : $scope.filter.AI.DETECTOR.OBJECT.BIKE ? search_str += "," + "bike" : {};

          $scope.filter.AI.DETECTOR.OBJECT.TEXT && $scope.search_text != "" && search_str == "" ? search_str += $scope.search_text
          : $scope.filter.AI.DETECTOR.OBJECT.TEXT && $scope.search_text != "" && search_str != "" ? search_str += "," + $scope.search_text : {};
        }
        
        if( $scope.type_ai_detection == 1 ){
          //FR 
          if( $scope.filter.AI.FR.GROUP_ENABLE ){
            for ( var i in $scope.filter.AI.FR.GROUP ){ 
              if ( $scope.filter.AI.FR.GROUP[i].selected ){
                str_search_fr_groups += $scope.filter.AI.FR.GROUP[i].name + ",";
              }
            }
            for ( var i in $scope.filter.AI.FR.CUSTOM_GROUP ){ 
              if ( $scope.filter.AI.FR.CUSTOM_GROUP[i].selected ){
                str_search_fr_groups += $scope.filter.AI.FR.CUSTOM_GROUP[i].name + ",";
              }
            }
          }

          str_search_fr_groups = str_search_fr_groups.substring(0, str_search_fr_groups.length -1 );
          // angularjs not binding hangle in IE 
          str_search_fr_name = document.getElementById("fr_search_name").value;
          //$scope.filter.AI.FR.NAME.trim();
          str_search_fr_gender = $scope.gender_text[$scope.filter.AI.FR.GENDER];  
          if( str_search_fr_gender == "ALL" ) str_search_fr_gender = "";
          
          
        }

        if( $scope.type_ai_detection == 2 ){
          //LPR 
          
          // if( $scope.filter.AI.LPR.COUNTRY.selected ){
          //   search_lpr_country_str += $scope.filter.AI.LPR.COUNTRY.country;
          // }
          // angularjs not binding hangle in IE 
          str_search_lpr_license_number = document.getElementById("lpr_search_license").value;
          //$scope.filter.AI.LPR.LICENSE_PLATE_NUMBER;
          
          $scope.lpr_group_mask = 0;
          set_lpr_group_bitmask();

          if( $scope.filter.AI.LPR.UNREGISTERED.selected ){
            $scope.lpr_group_mask |= 1<<8;
          }
          
          if( $scope.lpr_group_mask == 0 ){
            //REGISTERED , UNREGISTERED both false
            clearData();
            return;
          }

        }
        
        if( $scope.type_ai_detection == $scope.type.AI.GENERIC){
          search_str = generateGenericSearchKeyword()
         }
          
      } else { // BUILT_IN
        if($scope.type_built_in_detection == 0) {
          $scope.idz_human_detection == true && search_str == "" ? search_str += human_detection
          : $scope.idz_human_detection == true ? search_str += "," + human_detection : {};
  
          $scope.idz_vehicle_detection_car == true && search_str == "" ? search_str += vehicle_detection_car
          : $scope.idz_vehicle_detection_car == true ? search_str += "," + vehicle_detection_car : {};
  
          // $scope.idz_vehicle_detection_bus == true && search_str == "" ? search_str += vehicle_detection_bus
          // : $scope.idz_vehicle_detection_bus == true ? search_str += "," + vehicle_detection_bus : {};
  
          $scope.idz_vehicle_detection_bike == true && search_str == "" ? search_str += vehicle_detection_bike 
          : $scope.idz_vehicle_detection_bike == true ? search_str += "," + vehicle_detection_bike : {};
          
          $scope.idz_animal_detection == true && search_str == "" ? search_str += animal_detection 
          : $scope.idz_animal_detection == true ? search_str += "," + animal_detection : {}
        } else if($scope.type_built_in_detection == 1) {
          $scope.ipz_vehicle_detection_car == true && search_str == "" ? search_str += vehicle_detection_car 
          : $scope.ipz_vehicle_detection_car == true ? search_str += "," + vehicle_detection_car : {};
          
          // $scope.ipz_vehicle_detection_bus == true && search_str == "" ? search_str += vehicle_detection_bus 
          // : $scope.ipz_vehicle_detection_bus == true ? search_str += "," + vehicle_detection_bus : {};
          
          $scope.ipz_vehicle_detection_bike == true && search_str == "" ? search_str += vehicle_detection_bike 
          : $scope.ipz_vehicle_detection_bike == true ? search_str += "," + vehicle_detection_bike : {};
        }
      }
      
      //search 0 first search
      //search 1
      if(search == 0){
        $scope.dvalog = [];
        $scope.filtereddvalog = [];
        $scope.currentPage = 1;
        $scope.last_log_id = 0;
        $scope.last_log_id_overflow = 0;
        $scope.selectedIndex = undefined;
        // clearData();
      }

      var curr_engine = $scope.type_ai_engine.val;
      var curr_type = 0;
      if($scope.type_ai_engine == $scope.engine.AI) {
        curr_type = $scope.type_ai_detection;
      } else {
        curr_type = $scope.type_built_in_detection;
      }


      var set_log = {
        "ai_search" :
        {
          "check_ch0" : ch[0],
          "check_ch1" : ch[1],
          "check_ch2" : ch[2],
          "check_ch3" : ch[3],
          "check_ch4" : ch[4],
          "check_ch5" : ch[5],
          "check_ch6" : ch[6],
          "check_ch7" : ch[7],
          "check_ch8" : ch[8],
          "check_ch9" : ch[9],
          "check_ch10" : ch[10],
          "check_ch11" : ch[11],
          "check_ch12" : ch[12],
          "check_ch13" : ch[13],
          "check_ch14" : ch[14],
          "check_ch15" : ch[15],
          "check_ch16" : ch[16],
          "check_ch17" : ch[17],
          "check_ch18" : ch[18],
          "check_ch19" : ch[19],
          "check_ch20" : ch[20],
          "check_ch21" : ch[21],
          "check_ch22" : ch[22],
          "check_ch23" : ch[23],
          "check_ch24" : ch[24],
          "check_ch25" : ch[25],
          "check_ch26" : ch[26],
          "check_ch27" : ch[27],
          "check_ch28" : ch[28],
          "check_ch29" : ch[29],
          "check_ch30" : ch[30],
          "check_ch31" : ch[31],
          "engine" : curr_engine,
          "type": curr_type,
          "event_type_mask": $scope.eventTypeMask,
          "search_str" : search_str,
          "fr_group_selected" : bool_fr_group_selected, 
          "fr_unregistered_selected" : bool_fr_unregistered_selected, 
          "fr_unassigned_group_selected" : bool_fr_unassigned_selected, 
          "fr_name_str" : str_search_fr_name,
          "fr_groups_str" : str_search_fr_groups,
          "fr_gender_str" : str_search_fr_gender,
          "lpr_plate_str" : str_search_lpr_license_number,
          "lpr_group_mask" : $scope.lpr_group_mask,
          // "lpr_country_selected" : $scope.filter.AI.LPR.COUNTRY.selected,
          // "lpr_country_str" : search_lpr_country_str,
          "keyword0" : $scope.filter.AI.GENERIC.KEYWORD.keyword0,
          "keyword1" : $scope.filter.AI.GENERIC.KEYWORD.keyword1,
          "keyword2" : $scope.filter.AI.GENERIC.KEYWORD.keyword2,
          "operation0" : $scope.filter.AI.GENERIC.KEYWORD.operation0,
          "operation1" : $scope.filter.AI.GENERIC.KEYWORD.operation1,
          "match_case" : $scope.filter.AI.GENERIC.KEYWORD.match_case,
          "match_whole" : $scope.filter.AI.GENERIC.KEYWORD.match_whole,
          "fromyear" : $scope.starttime.localYear(),
          "frommonth" : $scope.starttime.localMonth(),
          "fromday" : $scope.starttime.localDate(),
          "fromhour" : $scope.starttime.localHours(),
          "fromminute" : $scope.starttime.localMinutes(),
          "fromsecond" : $scope.starttime.localSeconds(),
          "toyear" : $scope.endtime.localYear(),
          "tomonth" : $scope.endtime.localMonth(),
          "today" : $scope.endtime.localDate(),
          "tohour" : $scope.endtime.localHours(),
          "tominute" : $scope.endtime.localMinutes(),
          "tosecond" : $scope.endtime.localSeconds(),
          "direction" : $scope.sort_option,
          "log_id" : $scope.last_log_id,
          "log_id_overflow" : $scope.last_log_id_overflow,
          "count" : $scope.request_count
        }
      };

      httpModule.put("log/ai_search" , set_log)
        .then($scope.GetLogDataSuccess, $scope.GetLogDataError);
    };

    $scope.GetLogDataSuccess = function(data) {
      //console.log("GetLogDataSuccess");

      var log_cnt = data.data.data.ai_search.result_count;
      var log_data = data.data.data.ai_search;
      //console.log(log_data);
      var thumb_index = 0;

      if($scope.type_ai_engine == $scope.engine.AI) {
        for(var i = 0; i < log_cnt; i++) {
          $scope.previewCh = log_data[i].ch;
          log_data[i].time = new timeModule1(parseInt(log_data[i].timestamp));
          log_data[i].topic = log_data[i].topic.toUpperCase();

          if( $scope.type_ai_detection == 0 ){
            log_data[i].contents = languageModule.logMsg(
              31,
              log_data[i].confidence,
              log_data[i].ch,
              log_data[i].log_id,
              log_data[i].object_class
              );
            }
          if( $scope.type_ai_detection == 1 ){
            log_data[i].group_name = log_data[i].name == "" ? languageModule.getString("Unregistered") : 
                                     log_data[i].group_name == "" ? languageModule.getString("Unassigned") : 
                                     log_data[i].group_name;
            log_data[i].name = log_data[i].name == "" ? languageModule.getString("Unregistered") : log_data[i].name;
            log_data[i].age = log_data[i].age == 0 ? languageModule.getString("Unknown") : log_data[i].age;
            log_data[i].gender = log_data[i].gender == "" ? languageModule.getString("Unknown") : languageModule.getString(log_data[i].gender);
            
            //[%s : %d%%] (CH%d)
            //FR
            log_data[i].contents = languageModule.logMsg(
              31,
              log_data[i].search_score, // %d%%
              log_data[i].ch, // CH%d
              log_data[i].log_id, 
              languageModule.getString("NAME") + ":" + log_data[i].name 
              + " / " +
              languageModule.getString("AGE") + ":" + log_data[i].age 
              + " / " + 
              languageModule.getString("GENDER") + ":" + log_data[i].gender // %s
              + ", " + languageModule.getString("MATCH RATE")
              );
          }
          if( $scope.type_ai_detection == 2 ){
            //LPR
            log_data[i].contents = languageModule.logMsg(
              31,
              log_data[i].confidence,
              log_data[i].ch,
              log_data[i].log_id,
              languageModule.getString("LICENSE NUMBER")+":"+log_data[i].lp_text
              + ", " + languageModule.getString("CONFIDENCE")
              );
          }

          if(log_data[i].log_id_overflow > 0) {
            var overflow = log_data[i].log_id_overflow * 100000000;
            log_data[i].sort_log_id = log_data[i].log_id + overflow;
          } else {
            log_data[i].sort_log_id = log_data[i].log_id;
          }

          $scope.dvalog.push(log_data[i]);
        }
      } else {
        for(var i = 0 ; i < log_cnt; i ++ ) {
          $scope.previewCh = log_data[i].ch;
          log_data[i].time = new timeModule1(parseInt(log_data[i].timestamp));
          log_data[i].contents = languageModule.logMsg(
            log_data[i].type,
            log_data[i].confidence,
            // log_data[i].param2,
            log_data[i].ch,
            log_data[i].log_id,
            log_data[i].name
            );
          
          log_data[i].typename = languageModule.logType(log_data[i].type , log_data[i].ch, log_data[i].param2);
          
          if(log_data[i].log_id_overflow > 0) {
            var overflow = log_data[i].log_id_overflow * 100000000;
            log_data[i].sort_log_id = log_data[i].log_id + overflow;
          } else {
            log_data[i].sort_log_id = log_data[i].log_id;
          }

          $scope.dvalog.push(log_data[i]);
        }
      }

      $scope.dvalog.sort(function(a, b)
      {
        return a.sort_log_id < b.sort_log_id ? -1 : a.sort_log_id > b.sort_log_id ? 1 : 0;
      });

      if($scope.sort_option){
        $scope.dvalog = swapData($scope.dvalog);
      }

      if($scope.dvalog.length > 0){
        // console.log("log_id : " + $scope.dvalog[$scope.dvalog.length-1].log_id);
        // console.log("log_id : " + $scope.dvalog[$scope.dvalog.length-1].log_id_overflow);
        $scope.last_log_id = $scope.dvalog[$scope.dvalog.length-1].log_id;
        $scope.last_log_id_overflow = $scope.dvalog[$scope.dvalog.length-1].log_id_overflow;
      }

        update_data();
    };

    $scope.GetLogDataError = function(data) {
      //console.log("GetLogDataError");
      //console.log(data);
    };

    $scope.goPlaybackTime = function(starttime, endtime, ch) {
      $location.path('/live').search({"playback" : starttime});
    };

    $scope.setPlaybackTime = function(starttime, endtime, ch, index) {
      $scope.selectedIndex = index;
      $scope.pb_starttime = parseInt(starttime);
      $rootScope.$broadcast('player:playback:play', starttime, endtime, ch);
    };


    $scope.openFromTimepicker = function($event) {
      $scope.isOpenFromTimepicker = !$scope.isOpenFromTimepicker;
    };

    $scope.openToTimepicker = function($event) {
      $scope.isOpenToTimepicker = !$scope.isOpenToTimepicker;
    };

    $scope.getTypeStyle = function() {
      if(cookieModule.getCookie('Language') == "KOREAN") {
        return {'width': '150px'}
      } else {
        return {'width': '215px'}
      }
    };

    // TODO: 밑에 정리

    $scope.starttime_open = function () {
      var modalInstance;
      modalInstance = init_modal('views/modal/search_set_datetime_nvr.html', 'SetDatetimeStartNvrCtrl', '', $scope.starttime);

      modalInstance.result.then(function (time) {

        if($scope.endtime.valueOf() < time.valueOf()){
          // TODO 다국어.
          alert(languageModule.getString("TO cannot be before FROM."));
        } else {
          $scope.starttime = time;
        }
        updateTimeString("start");
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };

    $scope.endtime_open = function () {
      var modalInstance;
      modalInstance = init_modal('views/modal/search_set_datetime_nvr.html', 'SetDatetimeEndNvrCtrl', '', $scope.endtime);

      modalInstance.result.then(function (time) {
        // console.log(time);
        if($scope.starttime.valueOf() > time.valueOf()){
          // TODO 다국어.
          alert(languageModule.getString("TO cannot be before FROM."));
        } else {
          $scope.endtime = time;
        }

        updateTimeString("end");
        // $scope.selected = selectedItem;
      }, function () {
        $log.info('Modal dismissed at: ' + new Date());
      });
    };


    $scope.GetThumbnailDataSuccess = function(data) {
      var thumbnail = data.data.data.ch.thumbnail;
      var index = $scope.thumb_index;
      var canvas = document.getElementById("canvas"+index);

      Draw.drawBase64Image({
        image : thumbnail, 
        canvas : canvas, 
        mode : Draw.THUMBNAIL_CROP_DEFAULT,
        coords : [
          {
            x : $scope.filtereddvalog[index].box[0],
            y : $scope.filtereddvalog[index].box[1]
          },
          {
            x : $scope.filtereddvalog[index].box[2],
            y : $scope.filtereddvalog[index].box[3]
          }
        ],
        after_draw : function(){
          // console.log("$scope.thumb_index : " + $scope.thumb_index);    
        }
      });
      
      if($scope.thumb_index < 9) $scope.thumb_index++;
    }

    $scope.GetThumbnailDataError = function() {
    }

    var init_modal = function(url, ctrl, size, data) {
  
      var modalInstance = $modal.open({
        animation: $scope.animationsEnabled,
        scope: $scope,
        templateUrl: url,
        controller: ctrl,
        size : size,
        backdrop : 'static',
        keyboard : true,
        resolve: {
          data: function () {
            return data;
          }
        }
      });

      return modalInstance;
    };

    $scope.modal_open = function (name, index) {
      switch(name) {
        case 'THUMBNAIL_ZOOM_IN':
          init_modal('views/modal/thumbnail_zoom_in.html', 'ThumbnailCtrl', 'lg', 
          { // data
            index : index,
            is_ai_type : $scope.type_ai_engine == $scope.engine.AI,
            ai_type : $scope.type_ai_detection
          }
          );
          break;
        case 'OBJECT_EDIT':
          init_modal('views/modal/ai_search_object_edit.html', 'ObjectEditCtrl', 'sm');
          break;
        case 'FR_GROUP_EDIT':
          console.log("hi1");
          init_modal('views/modal/ai_search_fr_group_edit.html', 'FrGroupEditCtrl', 'sm',
          {
            //data
            group_list : $scope.filter.AI.FR.GROUP,
            custom_group_list : $scope.filter.AI.FR.CUSTOM_GROUP
          });
          break;
        default :
          return;
      }
    };

    $scope.crop_bind = function(index) {
      var canvas = document.getElementById("canvas"+index);
      var sourceImg = new Image();
      sourceImg.src = "data:image/jpg;base64,"+$scope.filtereddvalog[index].thumbnail;
      canvas.width = sourceImg.width/2;
      canvas.height = sourceImg.height/2;
      if(canvas.getContext) {
        var context = canvas.getContext("2d");
  
        var image = new Image();
        image.onload = function() {
          context.drawImage(image, $scope.filtereddvalog[index].box[0]*sourceImg.width, $scope.filtereddvalog[index].box[1]*sourceImg.height,
                                   ($scope.filtereddvalog[index].box[2]-$scope.filtereddvalog[index].box[0])*sourceImg.width, ($scope.filtereddvalog[index].box[3]-$scope.filtereddvalog[index].box[1])*sourceImg.height, 
                                   $scope.filtereddvalog[index].box[0]*canvas.width, $scope.filtereddvalog[index].box[1]*canvas.height,
                                   ($scope.filtereddvalog[index].box[2]-$scope.filtereddvalog[index].box[0])*canvas.width, ($scope.filtereddvalog[index].box[3]-$scope.filtereddvalog[index].box[1])*canvas.height);
        };
        image.src = "data:image/jpg;base64,"+$scope.filtereddvalog[index].thumbnail;
      } else {
        alert("canvas-unsupported");
      }
    };
    init();

  })
  .controller('ThumbnailCtrl', function ($scope, $modalInstance, validateModule, infoModule, $location, $timeout, httpModule, callAfterRendering, data, Draw) {
    var th_index = data.index;
    $scope.index = th_index;
    var ai_type = {
      is_ai_type : data.is_ai_type,
      type : data.ai_type
    }

    $scope.related_top = {
      "position" : "relative",
      "top" : "20px"
    }
    
    var GetThumbnailDataSuccess = function(data) {
      var canvas;
      if( $scope.is_lpr || $scope.is_fr || $scope.is_generic ){
        canvas = document.getElementById("small_zoom_canvas")
      }else{
        canvas = document.getElementById("zoom_canvas")
      }
      Draw.drawBase64Image({
        image : data.data.data.ch.thumbnail,
        mode : Draw.THUMBNAIL_DRAW_DFAULT,
        canvas : canvas,
        coords : [
          {
            x : $scope.filtereddvalog[th_index].box[0],
            y : $scope.filtereddvalog[th_index].box[1]
          },
          {
            x : $scope.filtereddvalog[th_index].box[2],
            y : $scope.filtereddvalog[th_index].box[3]
          }
        ],
        after_draw:function(){
          //crop
          if( $scope.is_lpr || $scope.is_fr || $scope.is_generic ){
            // setTimeout(function(){
              var canvas = document.getElementById("croped_image");
              Draw.drawBase64Image({
                image : data.data.data.ch.thumbnail,
                mode : Draw.THUMBNAIL_CROP_ORIGINAL_RATIO,
                canvas : canvas,
                coords : [
                  {
                    x : $scope.filtereddvalog[th_index].box[0],
                    y : $scope.filtereddvalog[th_index].box[1]
                  },
                  {
                    x : $scope.filtereddvalog[th_index].box[2],
                    y : $scope.filtereddvalog[th_index].box[3]
                  }
                ],
                after_draw:function(){
                  // var top = (200/2) - (canvas.height/2);
                  // $scope.related_top.top = top+"px";
                }
              });
            
            // 500);
            
          }
        }
      });

    }

    var GetThumbnailDataError = function(data) {
      console.log("Error");
    }

    var get_zoom_thumbnail = function() {
      var ch = $scope.filtereddvalog[th_index].ch;
      Draw.getThumbnail(ch, $scope.filtereddvalog[th_index].time).then(GetThumbnailDataSuccess, GetThumbnailDataError);
    };

    var initController = function() {
      $scope.is_ai_type = ai_type.is_ai_type;
      //$scope.is_fr = ai_type.type == 1;
      //$scope.is_lpr = ai_type.type == 2;
      $scope.is_generic = true;

      callAfterRendering.apply($scope, function() {
        get_zoom_thumbnail();
      });
    };

    $scope.isWidth100 = function(){
      if( !$scope.is_ai_type ){
        return "width100per";
      }
    }
    $scope.complexSize = function(){
      if( !$scope.is_ai_type ){
        return "big_size_canvas";
      }else{
        return "original_size_canvase";
      }
    }

    $scope.get_crop_img_wrapper = function(){
      if( $scope.is_ai_type ){
        return "crop_img_wrapper";
      }
    }
    $scope.get_original_wrapper = function(){
      if( $scope.is_ai_type ){
        return "origin_wrapper";
      }
    }

    $scope.thumbnail_index = th_index;
    $scope.zoom_ch = $scope.filtereddvalog[th_index].ch;

    $scope.cancel = function() {
      $modalInstance.dismiss('close');
    };

    $scope.goPlayback = function(starttime, endtime, ch) {
      $modalInstance.dismiss('close');
      setTimeout(function() {
        $location.path('/live').search({"playback" : starttime});
      }, 300);
    };

    initController();
  })
  .controller('ObjectEditCtrl', function($scope, $modalInstance, $rootScope, validateModule) {
    $scope.objectlist = new Array($scope.onObjectlist.length);
    $scope.alert = {
      type: 'danger',
      msg: 'message',
      show: false
    };

    for(var i = 0; i < $scope.onObjectlist.length; i++){
      $scope.objectlist[i] = {
        'num' : i,
        'name' : $scope.onObjectlist[i].name
      };
    }

    $scope.add = function(newObject) {
      var len = 0;
      if(newObject == undefined) return;
      if($scope.validate(newObject)){
        for(var i = 0; i < $scope.objectlist.length; i++){
          if($scope.objectlist[i].name == newObject ||
            $scope.objectlist[i].name == newObject.toUpperCase() ||
            $scope.objectlist[i].name == newObject.toLowerCase() ){
              $scope.alert.msg = 'The same filter already exists.';
              $scope.alert.show = true;
              return;
          }
          len += $scope.objectlist[i].name.length;
        }

        if(newObject == 'person' || newObject == 'car' || newObject == 'bike'
        || newObject == 'PERSON' || newObject == 'CAR' || newObject == 'BIKE' ) {
          $scope.alert.msg = 'The same filter already exists.';
          $scope.alert.show = true;
          return;
        }

        if($scope.filter.AI.DETECTOR.OBJECT.HUMAN) len += 6;
        if($scope.filter.AI.DETECTOR.OBJECT.CAR)   len += 3;
        if($scope.filter.AI.DETECTOR.OBJECT.BIKE)  len += 4;

        if( (len + newObject.length + ($scope.objectlist.length*2) + 2 ) > 256 ) {
          $scope.alert.msg = 'You can not add a filter because the length of the search name that can be retrieved is exceeded.\nYou can add a new filter by removing unused filters from the list.';
          $scope.alert.show = true;
          return;
        }

        $scope.alert.show = false;
        $scope.objectlist.push({
          'num' : $scope.objectlist.length+1,
          'name' : newObject
        });
      } else {
        return;
      }
    };

    $scope.delete_item = function(index){
      $scope.objectlist.splice(index, 1);
    };

    $scope.validate = function(value){
      if(!validateModule.objectName_validate(value)){
        $scope.alert.msg = 'Only English language!';
        $scope.alert.show = true;
        return false;
      }else {
        $scope.alert.show = false;
        return true;
      }
    }

    $scope.apply = function() {
      var text = "";
      if($scope.objectlist.length < 1) {
        return;
      }
      $rootScope.$broadcast('search:object:edit', $scope.objectlist);
      $modalInstance.dismiss('close');
    };

    $scope.close = function() {
      $modalInstance.dismiss('close');
    };

  }).controller('FrGroupEditCtrl', function($scope, $modalInstance, $rootScope, validateModule, data) {
    $scope.customGroupList = angular.copy(data.custom_group_list);
    $scope.grouplist = data.group_list;
    $scope.alert = {
      type: 'danger',
      msg: 'message',
      show: false
    };
    
    $scope.newGroup = "";

    $scope.add = function() {
      var len = 0;
      var enable = false;
      var newGroup = document.getElementById("group_name").value;
      if(newGroup == undefined) return;
      if($scope.validate(newGroup)){
        for(var i = 0; i < $scope.customGroupList.length; i++){
          if($scope.customGroupList[i].name == newGroup ||
            $scope.customGroupList[i].name == newGroup.toUpperCase() ||
            $scope.customGroupList[i].name == newGroup.toLowerCase() ){
              $scope.alert.msg = 'The same filter already exists.';
              $scope.alert.show = true;
              return;
          }
          len += $scope.customGroupList[i].name.length;
        }

        for(var i = 0; i < $scope.grouplist.length; i++){
          if($scope.grouplist[i].name == newGroup ||
            $scope.grouplist[i].name == newGroup.toUpperCase() ||
            $scope.grouplist[i].name == newGroup.toLowerCase() ){
              $scope.alert.msg = 'The same filter already exists.';
              $scope.alert.show = true;
              return;
          }
          len += $scope.grouplist[i].name.length;
        }

        len -= "Unassigned".length

        if( (len + newGroup.length ) > 512 ) {
          $scope.alert.msg = 'You can not add a filter because the length of the search name that can be retrieved is exceeded.\nYou can add a new filter by removing unused filters from the list.';
          $scope.alert.show = true;
          return;
        }

        $scope.alert.show = false;
        $scope.customGroupList.push({
          'name' : newGroup,
          'selected' : true
        });

        $scope.newGroup = "";
      } else {
        return;
      }
    };

    $scope.delete_item = function(index){
      $scope.customGroupList.splice(index, 1);
    };

    $scope.validate = function(value){
      if(value != ""){
        $scope.alert.show = false;
        return true;
      }else{
        $scope.alert.msg = 'There is no input.';
        $scope.alert.show = true;
        return false;
      }
      // if(!validateModule.objectName_validate(value)){
      //   $scope.alert.msg = 'Only English language!';
      //   $scope.alert.show = true;
      //   return false;
      // }else {
      //   $scope.alert.show = false;
      //   return true;
      // }
    }

    $scope.apply = function() {
      var text = "";
      if($scope.customGroupList.length < 1) {
        return;
      }
      $rootScope.$broadcast('search:fr_group:edit', $scope.customGroupList);
      $modalInstance.dismiss('close');
    };

    $scope.close = function() {
      $modalInstance.dismiss('close');
    };

  }).directive('krInput', [ 
    '$parse', 
    function($parse) { 
      return { 
        priority : 2, 
        restrict : 'A', 
        compile : function(element) { 
          element.on('compositionstart', function(e) { 
            e.stopImmediatePropagation(); 
          }); 
        }, 
      }; 
    } ]);
