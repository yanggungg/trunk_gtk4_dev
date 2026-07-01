/**************************************************************************
    2013.08 - Seongjae
    get_db : 페이지 이름이 입력되면 해당 model-db를 연결하기전 define 하는 함수
    kind_key : DB Get시 define된 db중 db key를 매치시켜 값을 리턴해주는 함수
**************************************************************************/
'use strict';

angular.module('webraApp.set_db',['webraApp.ip'])
  .factory('Set_db', function (IpService, Modal_window, Nf_Api) {
    var db_module = {};

    // set_db는 input element중 ng-model, ng-checked 중에서 value가 있는경우에 해당 값을 가지고와서 db로
    // set을 시켜준다.
    db_module.db = function(menumap) {
      var result = "";
      var cnt=0;
      var currentPageId = menumap;
      $('#setup-content :input').each(function(index) {
        if(($(this).attr('ng-model') != undefined || $(this).attr('ng-checked') != undefined) && $(this).get(0).value != "" && $(this).get(0).value != "? undefined:undefined ?"){
          if(cnt>0){
            if($(this).attr('ng-model')){
              switch(menumap){ 
                // 실제 DB값과 사용자에게 보여지는 값이 다를경우 저장할때 형 변환을 해준뒤 넣어줘야 하기 때문에 추가
                case "/setup/network/ip":
                  if($(this).attr('db') == 'net.proto.ipaddr'|| $(this).attr('db') == 'net.proto.gateway'|| $(this).attr('db') == 'net.proto.subnet'|| $(this).attr('db') == 'net.proto.dns1'|| $(this).attr('db') == 'net.proto.dns2')
                    result += "&" + $(this).attr('db') + "=" +IpService.stringToUint($(this).get(0).value);
                  else
                    result += "&" + $(this).attr('db') + "=" +$(this).get(0).value;
                  break;
                case "/setup/network/rtp":
                  if($(this).attr('db') == 'net.rtp.multi.M0.vaddr'|| $(this).attr('db') == 'net.rtp.multi.M1.vaddr')
                    result += "&" + $(this).attr('db') + "=" +IpService.stringToUint($(this).get(0).value);
                  else
                    result += "&" + $(this).attr('db') + "=" +$(this).get(0).value;
                  break;
                case "/setup/system/information":
                    // system information 과 같은 메뉴는 저장기능이 없어야 하기 때문에 
                    // result를 비워주면 http module에서 전송을 하지 않는다.
                    result = "";
                  break;
                default:
                  result += "&" + $(this).attr('db') + "=" +$(this).get(0).value;
                  break;
              }
            }
            if($(this).attr('ng-checked')){
              if($(this).is(':checked'))
                result += "&" + $(this).attr('db') + "=" + 1;
              else
                result += "&" + $(this).attr('db') + "=" + 0;
            }
          } else {
            if($(this).attr('ng-model')){
              result += $(this).attr('db') + "=" +$(this).get(0).value;
            }
            if($(this).attr('ng-checked')){
              if($(this).is(':checked'))
                result += $(this).attr('db') + "=" + 1;
              else
                result += $(this).attr('db') + "=" + 0;

              // NETWORK IPSETUP
              if($(this).attr('ng-checked') == 'data.ip.dhcp'){
                if($(this).is(':checked'))
                  Nf_Api.call("dhcp=1");
                return true;
              }
              

            }
          }
          cnt++;
        }
      });
      

      //이부분은 특정 메뉴에서 계산해서 db에 기록해야하는것들을 추가한다.
      // 예를들어 management(user) 페이지는 사용자가 몇명이나 추가된건지 계산하여 db에 입력해줘야 하기때문에
      // result 문구에 계산된 결과를 추가해서 넣어준다.
      switch(menumap) {
        case "/setup/user/management":
          var usrcnt;
          $('#setup-content #idx').each(function(index){
            usrcnt = $(this).html();
          });
          result += "&usr.UCNT=" + usrcnt;
          break;
        case "/setup/camera/motion":
          var motion_activex = document.getElementById("motion_video");
          for(var i=0;i<4;i++){
            result += "&alarm.motion.M" + i + ".area=" + motion_activex.StpGetAreadata(i+1);
          }          
          break;
        case "/setup/camera/mask":
        //activex set : self.SetPrivacyMaskAreaPos(1,1,1,5,5)
        var mask_activex = document.getElementById("privacy_video");
        var privacy_color = document.getElementsByName('privacy_color');

        var mask_activex0 = mask_activex.GetPrivacySelectArea(1);
        var result0 = mask_activex0.split('|');
        var mask_activex1 = mask_activex.GetPrivacySelectArea(2);
        var result1 = mask_activex1.split('|');

        for(var i=0;i<4;i++){
          if(result0[i] == undefined) {
            result0[i] = -1;
          } else if (result1[i] == undefined) {
            result1[i] = -1;
          }
        }
        
        result += "camera.client.PM0.areatx=" + result0[0] + "&camera.client.PM0.areaty=" + result0[1] + "&camera.client.PM0.areabx=" + result0[2] + "&camera.client.PM0.areaby=" + result0[3] + "&camera.client.PM1.areatx=" + result1[0] + "&camera.client.PM1.areaty=" + result1[1] + "&camera.client.PM1.areabx=" + result1[2] + "&camera.client.PM1.areaby=" + result1[3] + "&camera.client.PM0.color=" + privacy_color[0].value + "&camera.client.PM1.color=" + privacy_color[1].value; 
        for(var i=0;i<4;i++) {
          console.log(result0[i]);
          console.log(result1[i]);
        }
          break;
        default:          
          break;
      }


      var dbname = currentPageId;
      var array_dbname = dbname.split("/");

      console.log("pageid : " + array_dbname[2]);
      switch(array_dbname[2]) {
        case "camera":
          result += "&" + "setdb=6" + "&setdb=3";
          break;
        case "display":
          result += "&" + "setdb=5" + "&setdb=6";
          break;
        case "audio":
          // result += "&" + "setdb=" + "0";
          break;
        case "user":
          result += "&" + "setdb=" + "2";
          break;
        case "network":
          result += "&" + "setdb=" + "1";
          break;
        case "system":
          result += "&" + "setdb=" + "0";
          break;
        case "storage":
          // result += "&" + "setdb=" + "0";
          break;
        case "event":
          result += "&" + "setdb=3" + "&setdb=4";
          break;
        default:
          
          break;
      }
      return result;
    };

    return db_module;
  });