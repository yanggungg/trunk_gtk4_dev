/**
 * @author chcha
 */

$z.m({
    NetIPSetup: {
        menu : 'network.ipsetup',
        makeupData: function(data) {
          if ($('#dhcp').prop('checked') == true) {
            data['dhcp'] = '1';
          } else if ($('#dhcp').prop('checked') == false) {
            data['dhcp'] = '0';
          }else {
            return;
          }
          data['ipaddress'] = $('#ipaddressA').val() + '.'
                            + $('#ipaddressB').val() + '.'
                            + $('#ipaddressC').val() + '.'
                            + $('#ipaddressD').val();
          data['subnetmask'] = $('#subnetmaskA').val() + '.'
                             + $('#subnetmaskB').val() + '.'
                             + $('#subnetmaskC').val() + '.'
                             + $('#subnetmaskD').val();
          data['gateway'] = $('#gatewayA').val() + '.'
                          + $('#gatewayB').val() + '.'
                          + $('#gatewayC').val() + '.'
                          + $('#gatewayD').val();
          data['ddns1server'] = $('#ddns1serverA').val() + '.'
                              + $('#ddns1serverB').val() + '.'
                              + $('#ddns1serverC').val() + '.'
                              + $('#ddns1serverD').val();
          data['ddns2server'] = $('#ddns2serverA').val() + '.'
                              + $('#ddns2serverB').val() + '.'
                              + $('#ddns2serverC').val() + '.'
                              + $('#ddns2serverD').val();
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
            
            data['prevIpaddress'] = this.origData['ipaddress'];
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
    NetDDNS : {
        menu : 'network.ddns',

        beforeLoad : function(data) {
            return data;            
        },
        makeupData: function(data) {
          if (INFO_VENDOR ==='S1') {
            data['hostname'] = $('#dvraddress').val();
          } else {
            data['ddnsserver'] = this.data['cfg_' + $('#ddnsserver').val() + '_server'].toLowerCase();
          }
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
          if ( INFO_VENDOR.indexOf("S1") < 0 ) {
          this.data = encode_to_array(result);
          this.data['ddnsserver'] = this.data['ddnsserver'].toLowerCase();
          for (i = 0 ; i < this.data['cfg_count'] ; i += 1) {
            this.data['cfg_' + i + '_server'] = this.data['cfg_' + i + '_server'].toLowerCase();

            if (this.data['ddnsserver'] == this.data['cfg_' + i + '_server']) {
              // NVR NAME
              this.data['hostname' + i] = this.data['hostname'];
              
              // USER ID
              if (this.data['cfg_' + i + '_on_id'] == '0') {
                this.data['username' + i] = '';
              } else {
                this.data['username' + i] = this.data['username'];
              }
              
              // USER PASSWORD
              if (this.data['cfg_' + i + '_on_pwd'] == '0') {
                this.data['passwd' + i] = '';
              } else {
                this.data['passwd' + i] = this.data['passwd'];
              }
              
              // MAC ADDRESS
              if (this.data['cfg_' + i + '_on_mac'] == '0') {
                this.data['key' + i] = '';
              } else {
                this.data['key' + i] = this.data['key'];
              }
            } else {
              // NVR NAME
              this.data['hostname' + i] = this.data['hostname'];
              
              // USER ID
              this.data['username' + i] = '';
              
              // USER PASSWORD
              this.data['passwd' + i] = '';
              
              // MAC ADDRESS
              if (this.data['cfg_' + i + '_on_mac'] == '0') {
                this.data['key' + i] = '';
              } else {
                this.data['key' + i] = this.data['key'];
              }
            }
          }
          }
            return result;
        },
        afterSave : function(result) {
            dvrpoke.start();
            return procResult(result);
        },
        getDdnsInfo: function(idx) {
          info = {};
          
          info['hostname_on'] = this.data['cfg_' + idx + '_on_nvrname'];
          info['username_on'] = this.data['cfg_' + idx + '_on_id'];
          info['passwd_on'] = this.data['cfg_' + idx + '_on_pwd'];
          info['key_on'] = this.data['cfg_' + idx + '_on_mac'];
          
          info['ddnsserver'] = this.data['cfg_' + idx + '_server'];
          info['hostname'] = this.data['hostname' + idx];
          info['username'] = this.data['username' + idx];
          info['passwd'] = this.data['passwd' + idx];
          info['key'] = this.data['key' + idx];
          
          return info;
        },
        setDdnsInfo: function(idx, info) {
          if ( idx < 0 ) return false;
          this.data['hostname' + idx] = info['hostname'];
          this.data['username' + idx] = info['username'];
          this.data['passwd' + idx] = info['passwd'];
          
          return true;
        }
    },
    NetEmail: {
        menu : 'network.email',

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
    NetStatus: {
        menu : 'network.status',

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
    NetSecurity: {
      menu : 'network.security',

      beforeLoad : function(data) {
          return data;            
      },
      makeupData : function(data) {
        for ( var a in data ) {
          switch (data[a]) {
          case 'NETWORK(A CLASS)':
            data[a] = 8;
            break;
          case 'NETWORK(B CLASS)':
            data[a] = 16;
            break;
          case 'NETWORK(C CLASS)':
            data[a] = 24;
            break;
          case 'IP ADDRESS':
            data[a] = 32;
            break;
          }
        }
        data['filter_rcnt'] = this.data['filter_rcnt'];
        data['debug'] = '1';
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
      },
      addFilter : function(idx, type, addr) {
        this.data['filter_type' + idx] = type;
        this.data['filter_addr' + idx] = addr;
        this.data['filter_rcnt'] = (parseInt(this.data['filter_rcnt']) + 1).toString();
      },
      editFilter : function (idx, type, addr) {
        this.data['filter_type' + idx] = type;
        this.data['filter_addr' + idx] = addr;
      },
      removeFilter : function (idx) {
        for (var i = parseInt(idx) ; i < 7 ; i += 1) {
          this.data['filter_type' + i] = this.data['filter_type' + (i + 1)];
          this.data['filter_addr' + i] = this.data['filter_addr' + (i + 1)];
        }
        this.data['filter_type7'] = undefined;
        this.data['filter_addr7'] = undefined;
        this.data['filter_rcnt'] = (parseInt(this.data['filter_rcnt']) - 1).toString();
      }
    }
});
