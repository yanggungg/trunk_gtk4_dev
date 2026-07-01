/**
 * @author chcha
 */
$z.m({
    EventAlarmOut: {
        menu : 'event.alarm_output',
        
        makeupData : function(data) {
            var newdata = {};

            for( var name in data ) {
                if( ! /^multiselect/.test(name) ) {
                    newdata[name] = data[name];
                }
            }
            
            return newdata;            
        },
        
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            /*
            data = this.makeupData(data); 

            if( !this.compareTo(data) ) {
                return false;
            }
            */

            data['menu'] = this.menu;
            data['action'] = 'set_setup';
                        
            if( $z.debug ) {
                data['debug'] = '1';
            }
                                    
            dvrpoke.stop();
                        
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
    EventNoti : {
        menu : 'event.noti',
        
        makeupData: function(data) {
            var newdata = {};

            for( var name in data ) {
                if( ! /^multiselect/.test(name) ) {
                    newdata[name] = data[name];
                }
            }
            
            newdata['ftp_host'] = $('#ftp_host').val();
            newdata['ftp_port'] = $('#ftp_port').val();
            newdata['ftp_username'] = $('#ftp_username').val();
            newdata['ftp_passwd'] = $('#ftp_passwd').val();
            
            return newdata;            
        },
    
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            /*
            data = this.makeupData(data);
            
            if( !this.compareTo(data) ) {
                return false;
            }
            */

            data['menu'] = this.menu;
            data['action'] = 'set_setup';
                        
            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            dvrpoke.stop();
            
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
    EventSensor : {
        menu : 'event.alarm_sensor',
        
        makeupData: function(data) {
            var newdata = {};
            
            for( var i=0 ; i < NUM_SENSORS ; i++ ) {
                var strLcamera = '0000000000000000',
                    strArout = '00000000000000000000000000000000';
                    
                var lclen = this.origData['lcamera'+i].length,
                    aolen = this.origData['arout'+i].length;
                    
                strLcamera = strLcamera.substr(0, lclen);
                strArout = strArout.substr(0, aolen);    

                var lcamera = data['lcamera'+i];
                var arout = data['arout'+i];

                // make string for Linked Camera
                for( var idx in lcamera ) {
                    var pos = parseInt(lcamera[idx]);
                    
                    strLcamera = strLcamera.setCharAt(pos, '1');                     
                }
                data['lcamera'+i] = strLcamera;
            
                // make string for alarm out (data[arout#])
                for( var idx in arout ) {
                    var pos = parseInt(arout[idx]);
                    
                    if( pos >= NUM_ALARM_IPCAM ) {
                        pos = (pos - NUM_ALARM_IPCAM) + 16;
                    }
                    
                    strArout = strArout.setCharAt(pos, '1');                     
                }
                data['arout'+i] = strArout;                
            }
            
            for( var name in data ) {
                if( ! /^multiselect/.test(name) ) {
                    newdata[name] = data[name];
                }
            }
            
            return newdata;
        },
    
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            /*
            data = this.makeupData(data);

            if( !this.compareTo(data) ) {
                return false;
            }
            */

            data['menu'] = this.menu;
            data['action'] = 'set_setup';
            
            if( $z.debug ) {
                data['debug'] = '1';
            }            
            
            dvrpoke.stop();            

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
    EventMotion : {
        menu : 'event.motion',
        
        makeupData : function(data) {
            var newdata = {};
            
            for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
                var strArout = '00000000000000000000000000000000';
                var aolen = this.origData['arout'+i].length;
                strArout = strArout.substr(0, aolen);    
                
                var arout = data['arout'+i];
                // make string for alarm out (data[arout#])
                for( var idx in arout ) {
                    var pos = parseInt(arout[idx]);
                    
                    if( pos >= NUM_ALARM_IPCAM ) {
                        pos = (pos - NUM_ALARM_IPCAM) + 16;
                    }
                    
                    strArout = strArout.setCharAt(pos, '1');                     
                }
                data['arout'+i] = strArout;                
            }
            
            for( var name in data ) {
                if( ! /^multiselect/.test(name) ) {
                    newdata[name] = data[name];
                }
            }
            
            data = newdata;
            
            return data;            
        },
    
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            /*
            data = this.makeupData(data);
            
            if( !this.compareTo(data) ) {
                return false;
            }
            */

            data['menu'] = this.menu;
            data['action'] = 'set_setup';
            
            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            dvrpoke.stop();            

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
    EventVloss : {
        menu : 'event.vloss',
        
        makeupData: function(data) {
            var newdata = {};

            for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
                var strArout = '00000000000000000000000000000000';
                var aolen = this.origData['arout'+i].length;
                strArout.substr(0, aolen);
                var arout = data['arout'+i];
            
                // make string for alarm out (data[arout#])
                for( var idx in arout ) {
                    var pos = parseInt(arout[idx]);
                    
                    if( pos >= NUM_ALARM_IPCAM ) {
                        pos = (pos - NUM_ALARM_IPCAM) + 16;
                    }
                    
                    strArout = strArout.setCharAt(pos, '1');                     
                }
                data['arout'+i] = strArout;                                
            }
            
            // copy values
            for( var name in data ) {
                if( ! /^multiselect/.test(name) ) {
                    newdata[name] = data[name];
                }
            }
            
            data = newdata;
            
            return data;
        },
    
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            /*
            data = this.makeupData(data);
            
            if( !this.compareTo(data) ) {
                return false;
            }
            */

            data['menu'] = this.menu;
            data['action'] = 'set_setup';

            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            dvrpoke.stop();
            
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
    EventTamper : {
        menu : 'event.tamper',
        
        makeupData : function(data) {
            var newdata = {};
            

            for( var i=0 ; i < INFO_DVRCHANNEL ; i++ ) {
                var strLcamera = '0000000000000000',
                    strArout = '00000000000000000000000000000000';
                    
                var lclen = this.origData['lcamera'+i].length,
                    aolen = this.origData['arout'+i].length;
                    
                strLcamera = strLcamera.substr(0, lclen);
                strArout = strArout.substr(0, aolen);    

                var lcamera = data['lcamera'+i];
                var arout = data['arout'+i];

                // make string for Linked Camera
                for( var idx in lcamera ) {
                    var pos = parseInt(lcamera[idx]);
                    
                    strLcamera = strLcamera.setCharAt(pos, '1');                     
                }
                data['lcamera'+i] = strLcamera;
            
                // make string for alarm out (data[arout#])
                for( var idx in arout ) {
                    var pos = parseInt(arout[idx]);
                    
                    if( pos >= NUM_ALARM_IPCAM ) {
                        pos = (pos - NUM_ALARM_IPCAM) + 16;
                    }
                    
                    strArout = strArout.setCharAt(pos, '1');                     
                }
                data['arout'+i] = strArout;                
            }
            
            for( var name in data ) {
                if( ! /^multiselect/.test(name) ) {
                    newdata[name] = data[name];
                }
            }

            data = newdata;
            
            return data;            
        },
    
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            /*
            data = this.makeupData(data);
            
            if( !this.compareTo(data) ) {
                return false;
            }
            */

            data['menu'] = this.menu;
            data['action'] = 'set_setup';
            
            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            dvrpoke.stop();            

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
    EventSystem : {
        menu : 'event.system',
        makeupData: function(data) {
            var newdata = {};
            var c = $z.current;
            var ml = c.multilists;
            
            for( var i in ml ) {
                var listName = ml[i];
                
                if( !this.origData[listName] && !data[listName] ) 
                  continue;

                var strArout = '00000000000000000000000000000000';
                var arlen = this.origData[listName].length;
                strArout = strArout.substr(0, arlen);

                var vals = data[listName];
                
                if( vals ) {
                    // make string for alarm out (data[arout#])
                    for( var j in vals ) {
                        var pos = parseInt(vals[j]);
                        
                        if( pos >= NUM_ALARM_IPCAM ) {
                            pos = (pos - NUM_ALARM_IPCAM) + 16;
                        }
                        
                        strArout = strArout.setCharAt(pos, '1');
                    }
                }
                data[listName] = strArout;
            }

            // copy values
            for( var name in data ) {
                if( ! /^multiselect/.test(name) ) {
                    newdata[name] = data[name];
                }
            }
            
            data = newdata;
            
            return data;            
        }, 
        beforeLoad : function(data) {
            return data;            
        },
        beforeSave : function(data) {
            /*
            data = this.makeupData(data);
            
            if( !this.compareTo(data) ) {
                return false;
            }
            */

            data['menu'] = this.menu;
            data['action'] = 'set_setup';
                        
            if( $z.debug ) {
                data['debug'] = '1';
            }
            
            dvrpoke.stop();
            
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

    }
});
