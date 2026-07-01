'use strict';

angular.module('webra.setup.network.rtp',[
    'webra.module.http',
    'webra.module.validate',
    'webra.module.language',
    'webra.module.ip',
    'webra.module.info'
  ])
  .controller('SetupNetworkRtpCtrl',
    function ($scope, httpModule, languageModule, $modal, ipModule, validateModule, infoModule) {
      //receiver
      $scope.$on('setup:get:data', function(event, data) {
        $scope.initController(data);
      });

      //for IE8
      //IE8에는 Array에 indexOf 메소드가 없기 때문에, 직접 구현해줘야 한다.
      if(!Array.indexOf){
        Array.prototype.indexOf = function(obj){
          for(var i=0; i<this.length; i++){
            if(this[i]==obj){
              return i;
            }
          }
          return -1;
        }
      }

      //init
      $scope.initController = function(data) {
        $scope.pageInit($scope.data);

        $scope.audio_backch_port_end = parseInt($scope.data.audio_backch_port) + 1;

        $scope.chs = new Array($scope.MaxChannel);

        for(var i=0; i<$scope.MaxChannel; i++) {
          $scope.chs[i] = {
            "camtitle": infoModule.getCameraTitle()["name"+i],
            //"1st_multicast": $scope.data.multi[i].S0.vaddr,
            "1st_multicast": $scope.convert_integer_to_ipaddress($scope.data.multi[i].S0.vaddr),
            "1st_videoport": $scope.data.multi[i].S0.vport,
            "1st_audioport": $scope.data.multi[i].S0.aport,
            //"2nd_multicast": $scope.data.multi[i].S1.vaddr,
            "2nd_multicast": $scope.convert_integer_to_ipaddress($scope.data.multi[i].S1.vaddr),
            "2nd_videoport": $scope.data.multi[i].S1.vport,
            "2nd_audioport": $scope.data.multi[i].S1.aport
          }
        }
      };

      //callback function
      $scope.callback_change_audio_backch_port = function() {
        $scope.audio_backch_port_end = parseInt($scope.data.audio_backch_port)+1;
        $scope.check_port_duplicate();
      }

      $scope.callback_change_udp_port = function(param_udp_ui_index) {
        if($scope.data.rtpsport>=$scope.data.rtpeport) {
          switch(param_udp_ui_index) {
            case 0:
            default:
              $scope.$emit('setup:validate', true, "Final port number must be higher than the initial port number.");
              return false;
            break;
            case 1:
              $scope.$emit('setup:validate', true, "Initial port number must be lower than the final port number.");
              return false;
            break;
          }
        }

        if($scope.data.rtpsport != 0 && $scope.data.rtpsport < 1025) {
          $scope.$emit('setup:validate', true, "Port number must be larger than 1024.");
          return false;
        }

        if($scope.data.rtpeport != 0 && $scope.data.rtpeport > 65535) {
          $scope.$emit('setup:validate', true, "The port number must be less than 65535.");
          return false;
        }

        $scope.$emit('setup:validate', false, "");
        return true;
      }

      $scope.callback_change_ttl = function() {
        if($scope.data.ttl < 0
            || $scope.data.ttl > 255
            || isNaN(parseInt($scope.data.ttl))) {
          $scope.$emit('setup:validate', true, "TTL number must be higher than 0 and less than 256.");
          return false;
        }

        $scope.data.ttl = parseInt($scope.data.ttl);
        $scope.$emit('setup:validate', false, "");
        return true;
      }

      //inner function
      //convert ipaddress: integer(bitmask) -> string
      $scope.convert_integer_to_ipaddress = function(param_integer) {
        var tmp_addr = [0, 0, 0, 0];
        var tmp_addr_string = "";

        for(var index_addr=4; index_addr>0; index_addr--) {
          for(var i=8; i>0; i--) {
            //(8-m+1) bit of n class(4:A, 1:D): 2^(8*n-(8-m+1)), n[4..1], m[8..1]. n->index_addr, m->i.
            if((param_integer & 1<<(8*index_addr)-(8-i+1)) != 0) {
              tmp_addr[index_addr-1] |= (1 << (i-1));
            }
          }

          //translate array to string
          tmp_addr_string += ""+tmp_addr[index_addr-1];
          if(index_addr > 1) {
            tmp_addr_string += ".";
          }
        }

        return tmp_addr_string;
      }

      //convert ipaddress: string -> integer(bitmask)
      $scope.convert_string_to_ipaddress = function(param_string) {
        var tmp_addr = 0;
        var tmp_split_address = [];

        //split address. -> [A].[B].[C].[D]
        tmp_split_address = param_string.split('.');

        //bitmasking...
        for(var index_class=4; index_class>0; index_class--) {
          for(var index_bit=8; index_bit>0; index_bit--) {
            if((tmp_split_address[4-index_class] & 1<<(index_bit-1)) != 0) {
              tmp_addr |= 1<<((8*index_class)-(8-index_bit+1));
            }
          }
        }

        return tmp_addr;
      }

      //check function
      //check rtp out of range (All Channel)
      $scope.check_rtp_out_of_range = function() {
        var tmp_split_address = [];
        var enum_index_stream = ['1st', '2nd'];

        for(var ch=0; ch<$scope.MaxChannel; ch++) {
          //init array.
          tmp_split_address.length = 0;
          for(var stream=0; stream<enum_index_stream; stream++) {
            tmp_split_address = $scope.chs[ch][enum_index_stream[stream]+'_'+'multicast'].split('.');

            if((tmp_split_address[0] & (1<<7)) != 0
              && (tmp_split_address[0] & (1<<6)) != 0
              && (tmp_split_address[0] & (1<<5)) != 0
              && (tmp_split_address[0] & (1<<4)) == 0) {
              //A class must be 1110xxxx.
              return true;
            }

            return false;
          }
        }
      }

      $scope.check_port_duplicate = function() {
        var list_port = [];
        var index_1st_vport = -1;
        var index_1st_aport = -1;
        var index_2nd_vport = -1;
        var index_2nd_aport = -1;



        for(var i=0; i<$scope.MaxChannel; i++) {
          //port number check.
          if(isNaN(parseInt($scope.chs[i]["1st_videoport"]))
            || isNaN(parseInt($scope.chs[i]["2nd_videoport"]))
            || isNaN(parseInt($scope.chs[i]["1st_audioport"]))
            || isNaN(parseInt($scope.chs[i]["2nd_audioport"]))
            || isNaN(parseInt($scope.data.audio_backch_port))) {
            $scope.$emit('setup:validate', true, "Please input valid port number.");
            return false;
          }

          //port range check.
          if($scope.chs[i]["1st_videoport"] > 65535
            || $scope.chs[i]["2nd_videoport"] > 65535
            || $scope.chs[i]["1st_audioport"] > 65535
            || $scope.chs[i]["2nd_audioport"] > 65535
            || $scope.data.audio_backch_port > 65534) {
            $scope.$emit('setup:validate', true, "The port number must be less than 65535.");
            return false;
          }

          if($scope.chs[i]["1st_videoport"] < 1025
            || $scope.chs[i]["2nd_videoport"] < 1025
            || $scope.chs[i]["1st_audioport"] < 1025
            || $scope.chs[i]["2nd_audioport"] < 1025
            || $scope.data.audio_backch_port < 1025) {
            $scope.$emit('setup:validate', true, "Port number must be larger than 1024.");
            return false;
          }

          //port even check.
          if($scope.chs[i]["1st_videoport"]%2 != 0
            || $scope.chs[i]["2nd_videoport"]%2 != 0
            || $scope.chs[i]["1st_audioport"]%2 != 0
            || $scope.chs[i]["2nd_audioport"]%2 != 0) {
            $scope.$emit('setup:validate', true, "Only even port numbers can be entered.");
            return false;
          }

          list_port.push($scope.data.webport);
          list_port.push($scope.data.rtspport);

          //port duplicate check.
          if(list_port.indexOf($scope.chs[i]["1st_videoport"]) < 0) {
            list_port.push($scope.chs[i]["1st_videoport"]);

            //sync data & ui value
            $scope.data.multi[i].S0.vport = $scope.chs[i]["1st_videoport"];
          } else {
            $scope.$emit('setup:validate', true, "It's a port number used already.");
            return false;
          }

          if(list_port.indexOf($scope.chs[i]["1st_audioport"]) < 0) {
            list_port.push($scope.chs[i]["1st_audioport"]);

            //sync data & ui value
            $scope.data.multi[i].S0.aport = $scope.chs[i]["1st_audioport"];
          } else {
            $scope.$emit('setup:validate', true, "It's a port number used already.");
            return false;
          }

          if(list_port.indexOf($scope.chs[i]["2nd_videoport"]) < 0) {
            list_port.push($scope.chs[i]["2nd_videoport"]);

            //sync data & ui value
            $scope.data.multi[i].S1.vport = $scope.chs[i]["2nd_videoport"];
          } else {
            $scope.$emit('setup:validate', true, "It's a port number used already.");
            return false;
          }

          if(list_port.indexOf($scope.chs[i]["2nd_audioport"]) < 0) {
            list_port.push($scope.chs[i]["2nd_audioport"]);

            //sync data & ui value
            $scope.data.multi[i].S1.aport = $scope.chs[i]["2nd_audioport"];
          } else {
            $scope.$emit('setup:validate', true, "It's a port number used already.");
            return false;
          }
        }

        if(list_port.indexOf($scope.data.audio_backch_port) < 0 && list_port.indexOf($scope.audio_backch_port_end) < 0) {
          list_port.push($scope.data.audio_backch_port);
          list_port.push($scope.audio_backch_port_end);
          $scope.data.audio_backch_port = parseInt($scope.data.audio_backch_port);
        } else {
          $scope.$emit('setup:validate', true, "It's a port number used already.");
          return false;
        }

        //no error!
        $scope.$emit('setup:validate', false, "");
        return true; //check end with no duplicated port.
      }

      $scope.check_multicast_duplicate = function() {
        var list_multicast = [];
        var tmp_split_1st_address = [];
        var tmp_split_2nd_address = [];
        var index_1st_multicast = -1;
        var index_2nd_multicast = -1;

        for(var i=0; i<$scope.MaxChannel; i++) {
          //init tmp array.
          tmp_split_1st_address.length = 0;
          tmp_split_2nd_address.length = 0;

          //split
          tmp_split_1st_address = $scope.chs[i]["1st_multicast"].split(".");
          tmp_split_2nd_address = $scope.chs[i]["2nd_multicast"].split(".");

          //multicast range check
          if(((tmp_split_1st_address[0] & (1<<7)) != 0
              &&(tmp_split_1st_address[0] & (1<<6)) != 0
              &&(tmp_split_1st_address[0] & (1<<5)) != 0
              &&(tmp_split_1st_address[0] & (1<<4)) == 0)
            &&((tmp_split_2nd_address[0] & (1<<7)) != 0
              &&(tmp_split_2nd_address[0] & (1<<6)) != 0
              &&(tmp_split_2nd_address[0] & (1<<5)) != 0
              &&(tmp_split_2nd_address[0] & (1<<4)) == 0)) {
            //A class must be 1110xxxx.
          } else {
            $scope.$emit('setup:validate', true, "Acceptable Multicast IP Address Range: [224.0.0.0 ~ 239.255.255.255]");
            return false;
          }

          //multicast ip validate check
          if(validateModule.ip($scope.chs[i]["1st_multicast"])) {
            $scope.$emit('setup:validate', true, "Please Input Valid IP address.");
            return false;
          }

          if(validateModule.ip($scope.chs[i]["2nd_multicast"])) {
            $scope.$emit('setup:validate', true, "Please Input Valid IP address.");
            return false;
          }

          //multicast ip duplicated check
          if(list_multicast.indexOf($scope.chs[i]["1st_multicast"]) < 0) {
            list_multicast.push($scope.chs[i]["1st_multicast"]);
          } else {
            $scope.$emit('setup:validate', true, "Please check the IP Address.");
            return false;
          }

          if(list_multicast.indexOf($scope.chs[i]["2nd_multicast"]) < 0) {
            list_multicast.push($scope.chs[i]["2nd_multicast"]);
          } else {
            $scope.$emit('setup:validate', true, "Please check the IP Address.");
            return false;
          }
        }

        //sync
        for(var i=0; i<$scope.MaxChannel; i++) {
          $scope.data.multi[i].S0.vaddr = $scope.convert_string_to_ipaddress($scope.chs[i]["1st_multicast"]);
          $scope.data.multi[i].S1.vaddr = $scope.convert_string_to_ipaddress($scope.chs[i]["2nd_multicast"]);
        }

        $scope.$emit('setup:validate', false, "");
        return true; //check end with no duplicated multicast.
      }

    }
  );
