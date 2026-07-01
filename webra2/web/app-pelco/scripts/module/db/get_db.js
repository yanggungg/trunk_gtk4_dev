/**************************************************************************
    2013.08 - Seongjae
    get_db : 페이지 이름이 입력되면 해당 model-db를 연결하기전 define 하는 함수
    kind_key : DB Get시 define된 db중 db key를 매치시켜 값을 리턴해주는 함수
**************************************************************************/
'use strict';

angular.module('webraApp.get_db',['webraApp.ip'])
  .factory('Get_db', function (IpService, Modal_window) {
    var db_module = {};

    // json : $scope.data
    // findkey : db key --> ex) usr.UCNT
    var find_key = function(json,findkey) {
      var data;
      $.each(json,function(key,value){
        if(key == findkey){
          data = value;
        }
      });
      return data;
    };


    db_module.db = function(data, db){
      // data : cgi data
      // db : 선택된 page
      // data구조를 직접 그려서 넣어준다.
      // 처음에는 자동으로 넣는것을 작성하였으나 가독성도 떨어지고
      // 원하는 구조를 만들기도 어려워서 아래처럼 구조를 변경함.
      // 월씬 좋음.
      if(data != undefined){
        var tmp = data;   // tmp에 data 저장하여 module 전달함.
        switch(db){
            case 'cam_setup':
              data =  {
                      "exposuremode" : find_key(tmp, "camera.func.ae"),
                      "agc" : find_key(tmp, "camera.func.me_agc"),
                      "eshutter" : find_key(tmp, "camera.func.me_shutter"),
                      "slow" : find_key(tmp, "camera.func.ss"),
                      "maxagc" : find_key(tmp, "camera.func.max_agc"),
                      "dciris" : find_key(tmp, "camera.func.iris"),
                      "blc" : find_key(tmp, "camera.func.blc"),
                      "daynnight" : find_key(tmp, "camera.func.dnn"),
                      "daynnight_sec" : find_key(tmp, "camera.func.det_time"),
                      "first":{
                        "codec" : find_key(tmp, "camera.S0.codec"),
                        "size" : find_key(tmp, "camera.S0.resolution"),
                        "framerate" : find_key(tmp, "camera.S0.fps"),
                        "boostfps" : find_key(tmp, "camera.S0.bfps"),
                        "gop" : find_key(tmp, "camera.S0.gop_lenght"),
                        "mjpegquality" : find_key(tmp, "camera.S0.jpegqual"),
                        "bitrate" : find_key(tmp, "camera.S0.bitctl"),
                        "average" : find_key(tmp, "camera.S0.avrbit"),
                        "boostgop" : find_key(tmp, "camera.S0.bgop")
                      },
                      "second" : {
                        "codec" : find_key(tmp, "camera.S1.codec"),
                        "size" : find_key(tmp, "camera.S1.resolution"),
                        "framerate" : find_key(tmp, "camera.S1.fps"),
                        "boostfps" : find_key(tmp, "camera.S1.bfps"),
                        "gop" : find_key(tmp, "camera.S1.gop_lenght"),
                        "mjpegquality" : find_key(tmp, "camera.S1.jpegqual"),
                        "bitrate" : find_key(tmp, "camera.S1.bitctl"),
                        "average" : find_key(tmp, "camera.S1.avrbit"),
                        "boostgop" : find_key(tmp, "camera.S1.bgop")
                      },
                      "third" : {
                        "codec" : find_key(tmp, "camera.S2.codec"),
                        "size" : find_key(tmp, "camera.S2.resolution"),
                        "framerate" : find_key(tmp, "camera.S2.fps"),
                        "boostfps" : find_key(tmp, "camera.S2.bfps"),
                        "gop" : find_key(tmp, "camera.S2.gop_lenght"),
                        "mjpegquality" : find_key(tmp, "camera.S2.jpegqual"),
                        "bitrate" : find_key(tmp, "camera.S2.bitctl"),
                        "average" : find_key(tmp, "camera.S2.avrbit"),
                        "boostgop" : find_key(tmp, "camera.S2.bgop")
                      },
                      "camerasetup" : {
                        "mwbmode" : find_key(tmp, "camera.func.mwb"),
                        "sharpness" : find_key(tmp, "camera.image.sharpness"),
                        "brightness" : find_key(tmp, "camera.image.brightness"),
                        "contrast" : find_key(tmp, "camera.image.contrast"),
                        "color" : find_key(tmp, "camera.image.saturation"),
                        "hue" : find_key(tmp, "camera.image.hue"),
                        "wbmode" : parseInt(find_key(tmp, "camera.func.awb"))
                      },
                      "antiflicker" : find_key(tmp, "camera.func.ff"),
                      "videomirr" : find_key(tmp, "camera.ext.mirror"),
                      "bandwidth" : find_key(tmp, "camera.client.bw_on"),
                      "boostquality" : find_key(tmp, "camera.func.boost_mode"),
                      "maxbandwidth" : find_key(tmp, "camera.client.bw")
                      
                    }
              break;
            case 'motion_sensor':
              data = {
                "motionmode" : 1,
                "motion_area0": find_key(tmp, 'alarm.motion.M0.area'),
                "sense0": find_key(tmp, 'alarm.motion.M0.sense'),
                "motion_area1": find_key(tmp, 'alarm.motion.M1.area'),
                "sense1": find_key(tmp, 'alarm.motion.M1.sense'),
                "motion_area2": find_key(tmp, 'alarm.motion.M2.area'),
                "sense2": find_key(tmp, 'alarm.motion.M2.sense'),
                "motion_area3": find_key(tmp, 'alarm.motion.M3.area'),
                "sense3": find_key(tmp, 'alarm.motion.M3.sense'),
                "motion_area4": find_key(tmp, 'alarm.motion.M4.area'),
                "sense4": find_key(tmp, 'alarm.motion.M4.sense')
              }
              break;
            case 'privacy':
              data = {
                "color0" : parseInt(find_key(tmp, 'camera.client.PM0.color')),
                "areatx0" : parseInt(find_key(tmp, 'camera.client.PM0.areatx')),
                "areaty0" : parseInt(find_key(tmp, 'camera.client.PM0.areaty')),
                "areabx0" : parseInt(find_key(tmp, 'camera.client.PM0.areabx')),
                "areaby0" : parseInt(find_key(tmp, 'camera.client.PM0.areaby')),
                "color1" : parseInt(find_key(tmp, 'camera.client.PM1.color')),
                "areatx1" : parseInt(find_key(tmp, 'camera.client.PM1.areatx')),
                "areaty1" : parseInt(find_key(tmp, 'camera.client.PM1.areaty')),
                "areabx1" : parseInt(find_key(tmp, 'camera.client.PM1.areabx')),
                "areaby1" : parseInt(find_key(tmp, 'camera.client.PM1.areaby'))
              }
              break;
            case 'analogoutput':
              data =  {
                      "analogoutput" : find_key(tmp, "camera.func.video_format")
                    }
              break;
            case 'tamper':
              data =  {
                    }
              break;
            // Setup - Display
            case 'osd':
              data =  {
                      "resolution" : find_key(tmp, "camera.client.resolution"),
                      "dateTime" : find_key(tmp, "camera.client.date"),
                      "eventState" : find_key(tmp, "camera.client.event_state"),
                      "language" : find_key(tmp, "disp.osd.lang")
                    }
              break;
            case 'viewersetup':
              data =  {
                    "protocol" : find_key(tmp, "camera.client.proto"),
                    "buffer" : find_key(tmp, "camera.client.buffer_time")
                    }
              break;
            
            // Setup - Audio
            case 'audio':
              data =  {
                    }
              break;
            // Setup - User
            case 'usrmanage':
              data = {
                "maxuser":120,
                "userinfo":[

                ]} || {}
              var cnt = parseInt(find_key(tmp,'usr.UCNT'));
              for(var i=0;i<cnt;i++){
                data.userinfo.push(
                {
                  "id": find_key(tmp,'usr.U'+i+'.name'),
                  "passwd": find_key(tmp,'usr.U'+i+'.pass'),
                  "group": find_key(tmp,'usr.U'+i+'.grpname'),
                  "email": find_key(tmp,'usr.U'+i+'.email'),
                  "noti": parseInt(find_key(tmp,'usr.U'+i+'.email_notify'))
                });
              }
              break;
            case 'usrauth':
              data =  {
                      "manager" : {
                        "manager.search" : find_key(tmp, "usr.grp.G1.auth_search"),
                        "manager.archiving" : find_key(tmp, "usr.grp.G1.auth_archive"),
                        "manager.ptz" : find_key(tmp, "usr.grp.G1.auth_ptz"),
                        "manager.remote" : find_key(tmp, "usr.grp.G1.auth_remote")
                      },
                      "user" : {
                        "search" : find_key(tmp, "usr.grp.G2.auth_search"),
                        "archiving" : find_key(tmp, "usr.grp.G2.auth_archive"),
                        "ptz" : find_key(tmp, "usr.grp.G2.auth_ptz"),
                        "remote" : find_key(tmp, "usr.grp.G2.auth_remote")
                      }
                    }
              break;
            // Setup - Network
            case 'rtp':
              data =  {
                      "rtp_port" : {
                        "start" : find_key(tmp, "net.stream.rtpsport"),
                        "end" : find_key(tmp, "net.stream.rtpeport")
                      },
                      "first" : {
                        "streamip" : find_key(tmp, "net.rtp.multi.M0.vaddr"),
                        "videoport" : find_key(tmp, "net.rtp.multi.M0.vport"),
                        "audioport" : find_key(tmp, "net.rtp.multi.M0.aport"),
                        "ttl" : find_key(tmp, "net.rtp.multi.M0.ttl")
                      },
                      "second" : {
                        "streamip" : find_key(tmp, "net.rtp.multi.M1.vaddr"),
                        "videoport" : find_key(tmp, "net.rtp.multi.M1.vport"),
                        "audioport" : find_key(tmp, "net.rtp.multi.M1.aport"),
                        "ttl" : find_key(tmp, "net.rtp.multi.M1.ttl")
                      }
                    }
              break;
            case 'ddns':
              data =  {
                      "ddns" : find_key(tmp, "net.proto.ddnson"),
                      "url" : find_key(tmp, "net.ddns.hostname")
                    }
              break;
            case 'email':
              data =  {
                      "noti" : find_key(tmp, "net.dhcp.email_notify"),
                      "frequency" : find_key(tmp, "net.dhcp.lease_timer"),
                      "server" : find_key(tmp, "net.email.smtpsvr"),
                      "port" : find_key(tmp, "net.email.smtpport"),
                      "security" : find_key(tmp, "net.email.ssl"),
                      "user" : find_key(tmp, "net.email.id"),
                      "passwd" : find_key(tmp, "net.email.passwd"),
                      "from" : find_key(tmp, "net.email.from"),
                      "email" : find_key(tmp, "net.email.testmail")
                    }
              break;
            case 'ipsetup':
              
              data =  {
                      "ip" : {
                        "dhcp" : find_key(tmp, "net.proto.dhcpon"),
                        "ip" : find_key(tmp, "net.proto.ipaddr"),
                        "gateway" : find_key(tmp, "net.proto.gateway"),
                        "subnet" : find_key(tmp, "net.proto.subnet"),
                        "dns1" : find_key(tmp, "net.proto.dns1"),
                        "dns2" : find_key(tmp, "net.proto.dns2")
                      },
                      "port" : {
                        "http" : find_key(tmp, "net.stream.httpport"),
                        "rtsp" : find_key(tmp, "net.stream.rtspport")
                      }
                    }
              break;
            case 'ftp':
              data =  {
                      "ftpserver" : find_key(tmp, "act.rec.config.serverd"),
                      "serverip" : find_key(tmp, "act.ftp.config.ipaddr"),
                      "port" : find_key(tmp, "act.ftp.config.cport"),
                      "username" : find_key(tmp, "act.ftp.config.user"),
                      "passwd" : find_key(tmp, "act.ftp.config.passwd"),
                      "sendmode" : find_key(tmp, "act.ftp.config.mode")
                    }
              break;
            case 'netsecurity':
              data =  {
                    }
              break;
              // Setup - System
            case 'datetime':
              data =  {
                      // "dateformat" : "sys.date.dateform",
                      // "timeformat" : "sys.date.timeform",

                    }
              break;
            case 'sysmanage':
              data =  {
                      "name" : find_key(tmp, "sys.info.sysid")
                    }
              break;
            case 'sysinfo':
              data =  {
                      "name" : find_key(tmp, "sys.info.sysid"),
                      "swversion" : find_key(tmp, "sys.info.swver"),
                      "hwversion" : find_key(tmp, "sys.info.hwver"),
                      "mac" : find_key(tmp, "sys.info.mac"),
                      "ip" : find_key(tmp, "net.proto.ipaddr"),
                      "gateway" : find_key(tmp, "net.proto.gateway"),
                      "subnet" : find_key(tmp, "net.proto.subnet"),
                      "dns1" : find_key(tmp, "net.proto.dns1"),
                      "dns2" : find_key(tmp, "net.proto.dns2"),
                      "httpport" : find_key(tmp, "net.stream.httpport"),
                      "rtspport" : find_key(tmp, "net.stream.rtspport")
                    }
              break;
            case 'sysSecurity':
              data =  {
                    }
              break;
              // Setup - Storage
            case 'sdcard':
              data =  {

                    }
              break;
              // Setup - Event
            case 'handler':
              data =  {
                    }
              break;
            case 'source':
              data =  {
                    }
              break;
          default:
            break;
        }
        return data;
      }
    };


    // db추가를 해줄때에는 db_link에 db를 추가해줘야한다.
    // 좌측은 ng-model에 선언된 실제 이름
    // 우측은 연결해야할 db
    var db_link = function(db) {
      switch(db){
        // Setup - Camera
        case 'cam_setup':
          db =  {
                  "data.exposuremode" : "camera.func.ae",
                  "data.agc" : "camera.func.me_agc",
                  "data.eshutter" : "camera.func.me_shutter",
                  "data.slow" : "camera.func.ss",
                  "data.maxagc" : "camera.func.max_agc",
                  "data.dciris" : "camera.func.iris",
                  "data.blc" : "camera.func.blc",
                  "data.daynnight" : "camera.func.dnn",
                  "data.daynnight_sec" : "camera.func.det_time",
                  "data.first.codec" : "camera.S0.codec",
                  "data.first.size" : "camera.S0.resolution",
                  "data.first.framerate" : "camera.S0.fps",
                  "data.first.boostfps" : "camera.S0.bfps",
                  "data.first.gop" : "camera.S0.gop_lenght",
                  "data.first.mjpegquality" : "camera.S0.jpegqual",
                  "data.first.bitrate" : "camera.S0.bitctl",
                  "data.first.average" : "camera.S0.avrbit",
                  "data.first.boostgop" : "camera.S0.bgop",
                  "data.second.codec" : "camera.S1.codec",
                  "data.second.size" : "camera.S1.resolution",
                  "data.second.framerate" : "camera.S1.fps",
                  "data.second.boostfps" : "camera.S1.bfps",
                  "data.second.gop" : "camera.S1.gop_lenght",
                  "data.second.mjpegquality" : "camera.S1.jpegqual",
                  "data.second.bitrate" : "camera.S1.bitctl",
                  "data.second.average" : "camera.S1.avrbit",
                  "data.second.boostgop" : "camera.S1.bgop",
                  "data.antiflicker" : "camera.func.ff",
                  "data.videomirr" : "camera.ext.mirror",
                  "data.bandwidth" : "camera.client.bw_on",
                  "data.boostquality" : "camera.func.boost_mode",
                  "data.maxbandwidth" : "camera.client.bw",
                  "data.third.codec" : "camera.S2.codec",
                  "data.third.size" : "camera.S2.resolution",
                  "data.third.framerate" : "camera.S2.fps",
                  "data.third.boostfps" : "camera.S2.bfps",
                  "data.third.gop" : "camera.S2.gop_lenght",
                  "data.third.mjpegquality" : "camera.S2.jpegqual",
                  "data.third.bitrate" : "camera.S2.bitctl",
                  "data.third.average" : "camera.S2.avrbit",
                  "data.third.boostgop" : "camera.S2.bgop",
                  "data.camerasetup.wbmode" : "camera.func.awb",
                  "data.camerasetup.mwbmode" : "camera.func.mwb",
                  "data.camerasetup.sharpness" : "camera.image.sharpness",
                  "data.camerasetup.brightness" : "camera.image.brightness",
                  "data.camerasetup.contrast" : "camera.image.contrast",
                  "data.camerasetup.color" : "camera.image.saturation",
                  "data.camerasetup.hue" : "camera.image.hue"
                }
          break;
        case 'motion_sensor':
          // 해당부분은 직접 그려준다.
          db =  {
                }
          break;
        case 'privacy':
          // 해당부분은 직접 그려준다.
          db =  {
                }
          break;
        case 'analogoutput':
          db =  {
                  "data.analogoutput" : "camera.func.video_format"
                }
          break;
        case 'tamper':
          db =  {
                }
          break;
        // Setup - Display
        case 'osd':
          db =  {
                  "data.resolution" : "camera.client.resolution",
                  "data.dateTime" : "camera.client.date",
                  "data.eventState" : "camera.client.event_state",
                  "data.language" : "disp.osd.lang"
                }
          break;
        case 'viewersetup':
          db =  {
                "data.protocol" : "camera.client.proto",
                "data.buffer" : "camera.client.buffer_time"
                }
          break;
        
        // Setup - Audio
        case 'audio':
          db =  {
                }
          break;
        // Setup - User
        case 'usrmanage':
          // 해당부분은 직접 그려준다.
          db =  {
                }
          break;
        case 'usrauth':
          db =  {
                  "data.manager.search" : "usr.grp.G1.auth_search",
                  "data.manager.archiving" : "usr.grp.G1.auth_archive",
                  "data.manager.ptz" : "usr.grp.G1.auth_ptz",
                  "data.manager.remote" : "usr.grp.G1.auth_remote",
                  "data.user.search" : "usr.grp.G2.auth_search",
                  "data.user.archiving" : "usr.grp.G2.auth_archive",
                  "data.user.ptz" : "usr.grp.G2.auth_ptz",
                  "data.user.remote" : "usr.grp.G2.auth_remote"
                }
          break;
        // Setup - Network
        case 'rtp':
          db =  {
                  "data.rtp_port.start" : "net.stream.rtpsport",
                  "data.rtp_port.end" : "net.stream.rtpeport",
                  "data.first.streamip" : "net.rtp.multi.M0.vaddr",
                  "data.first.videoport" : "net.rtp.multi.M0.vport",
                  "data.first.audioport" : "net.rtp.multi.M0.aport",
                  "data.first.ttl" : "net.rtp.multi.M0.ttl",
                  "data.second.streamip" : "net.rtp.multi.M1.vaddr",
                  "data.second.videoport" : "net.rtp.multi.M1.vport",
                  "data.second.audioport" : "net.rtp.multi.M1.aport",
                  "data.second.ttl" : "net.rtp.multi.M1.ttl"
                }
          break;
        case 'ddns':
          db =  {
                  "data.ddns" : "net.proto.ddnson",
                  "data.url" : "net.ddns.hostname"
                }
          break;
        case 'email':
          db =  {
                  "data.noti" : "net.dhcp.email_notify",
                  "data.frequency" : "net.dhcp.lease_timer",
                  "data.server" : "net.email.smtpsvr",
                  "data.port" : "net.email.smtpport",
                  "data.security" : "net.email.ssl",
                  "data.user" : "net.email.id",
                  "data.passwd" : "net.email.passwd",
                  "data.from" : "net.email.from",
                  "data.email" : "net.email.testmail"
                }
          break;
        case 'ipsetup':
          // table_db = true;
          db =  {
                  "data.ip.dhcp" : "net.proto.dhcpon",
                  "data.ip.ip" : "net.proto.ipaddr",
                  "data.ip.gateway" : "net.proto.gateway",
                  "data.ip.subnet" : "net.proto.subnet",
                  "data.ip.dns1" : "net.proto.dns1",
                  "data.ip.dns2" : "net.proto.dns2",
                  "data.port.http" : "net.stream.httpport",
                  "data.port.rtsp" : "net.stream.rtspport"
                }
          break;
        case 'ftp':
          db =  {
                  "data.ftpserver" : "act.rec.config.serverd",
                  "data.serverip" : "act.ftp.config.ipaddr",
                  "data.port" : "act.ftp.config.cport",
                  "data.username" : "act.ftp.config.user",
                  "data.passwd" : "act.ftp.config.passwd",
                  "data.sendmode" : "act.ftp.config.mode"
                }
          break;
        case 'netsecurity':
          db =  {
                }
          break;
          // Setup - System
        case 'datetime':
          db =  {
                  // "data.dateformat" : "sys.date.dateform",
                  // "data.timeformat" : "sys.date.timeform",

                }
          break;
        case 'sysmanage':
          db =  {
                  "data.name" : "sys.info.sysid"
                }
          break;
        case 'sysinfo':
          db =  {
                  "data.name" : "sys.info.sysid",
                  "data.swversion" : "sys.info.swver",
                  "data.hwversion" : "sys.info.hwver",
                  "data.mac" : "sys.info.mac",
                  "data.ip" : "net.proto.ipaddr",
                  "data.gateway" : "net.proto.gateway",
                  "data.subnet" : "net.proto.subnet",
                  "data.dns1" : "net.proto.dns1",
                  "data.dns2" : "net.proto.dns2",
                  "data.httpport" : "net.stream.httpport",
                  "data.rtspport" : "net.stream.rtspport"
                }
          break;
        case 'sysSecurity':
          db =  {
                }
          break;
          // Setup - Storage
        case 'sdcard':
          db =  {

                }
          break;
          // Setup - Event
        case 'handler':
          db =  {
                }
          break;
        case 'source':
          db =  {
                }
          break;
        default :
          break;
      }

      return db;
    }



    // db이름과 ng-model간의 link를 위해 작성
    db_module.linker = function(db){
      var linker = db_link(db);
      var cnt = 0;
      $.each(linker,function(key,value){
        $('#setup-content :input').each(function(index) {
            if($(this).attr('ng-model')==key){
              $(this).attr('db',value);
          }
            if($(this).attr('ng-checked')==key){
              $(this).attr('db',value);
            }
        });
      });
    }


    return db_module;
  });