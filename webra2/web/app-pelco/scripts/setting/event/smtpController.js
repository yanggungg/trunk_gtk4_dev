

angular.module('webraApp')
  .controller('SMTPCtrl', function ($scope, Nf_Api, LoginService, UserService,$window,$location) {
  	$scope.dvrMaxCH = 16;
    $scope.dvrMaxCH = UserService.dvrMaxCH;
  	$scope.email_count= 10;
    $scope.channelCountSelected = 0;
    $scope.messagebox = 0;

  	$scope.init = function(){
      var auth = LoginService.checkAuth(4);
      if(auth==1)
      {
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }

      $scope.maxChannelInit();
  		$scope.dbGet();
  		
  	};


    $scope.maxChannelInit = function() {
      setTimeout( function() {
        $("#channel").empty();
        for(var i=0;i<$scope.dvrMaxCH;i++){
          $('#channel').append('<option value="' + i + '" >' + parseInt(i+1) + '</option>');
        }
        $('#channel').val(0);
      },10);
    };

  	$scope.channelChange = function(){
      $scope.updateData();
  		console.log($scope.channelCount);
  	};


    $scope.dbGet = function() {
      Nf_Api.dbGet("event/smtp").success(function(data) {
        // console.log(data.data);
        for(var datakey in data.data){
          for(var datakey1 in data.data[datakey]){
            if(data.data[datakey][datakey1] == true || data.data[datakey][datakey1] == false )
            {
              if(data.data[datakey][datakey1] == true)
                data.data[datakey][datakey1] = 1;
              if(data.data[datakey][datakey1] == false && data.data[datakey][datakey1] != "")
                data.data[datakey][datakey1] = 0;                
            }
          }
        }

        $scope.data = data.data;
        $scope.ori_data = JSON.stringify(data.data);
        // console.log($scope.data);
        $scope.updateData();
      });
    };

    $scope.dbSet = function() {
      console.log($('#textmessage').val());
      // console.log($scope.data[$scope.channelCountSelected].message);

      $scope.messagebox = 0;
      Nf_Api.dbSet("event/smtp",$scope.data).success(function(data) {
        $scope.confirmation = $scope.Lang["Your settings have been saved successfully."];
        $scope.messagebox = 1;
        $scope.ori_data = JSON.stringify($scope.data);
        LoginService.pagemodified = false;

      });
      
    };

    $scope.dbReset = function() {
      $scope.data = JSON.parse($scope.ori_data);
      $scope.updateData();
      LoginService.pagemodified = false;
    };

    $scope.updateData = function(){
      $scope.selectChannel_enable = $scope.data[$scope.channelCountSelected].enable;
      $scope.from = $scope.data[$scope.channelCountSelected].from;
      $scope.subject = $scope.data[$scope.channelCountSelected].subject;
      $scope.message = $scope.data[$scope.channelCountSelected].message;
      $scope.attachjpeg = $scope.data[$scope.channelCountSelected].attachjpeg;
      $scope.smtpsvr = $scope.data[$scope.channelCountSelected].smtpsvr;
      $scope.smtpport = $scope.data[$scope.channelCountSelected].smtpport;
      $scope.ssl = $scope.data[$scope.channelCountSelected].ssl;
      $scope.emailid = $scope.data[$scope.channelCountSelected].id;
      $scope.passwd = $scope.data[$scope.channelCountSelected].passwd;
      console.log($scope.data);
      $scope.emailList();
    };

    var checkEmail = function() {
      var re = /^(([^<>()[\]\\.,;:\s@\"]+(\.[^<>()[\]\\.,;:\s@\"]+)*)|(\".+\"))@((\[[0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}\.[0-9]{1,3}\])|(([a-zA-Z\-0-9]+\.)+[a-zA-Z]{2,}))$/;
      var check = true;

      for(var j=0;j<10;j++) {
        if($scope.email_data[j].addr != "")
          check = re.test($scope.email_data[j].addr);
      }

      return check;
    };

    var checkDomain = function(nname)
    {
    var arr = new Array(
    '.com','.net','.org','.biz','.coop','.info','.museum','.name',
    '.pro','.edu','.gov','.int','.mil','.ac','.ad','.ae','.af','.ag',
    '.ai','.al','.am','.an','.ao','.aq','.ar','.as','.at','.au','.aw',
    '.az','.ba','.bb','.bd','.be','.bf','.bg','.bh','.bi','.bj','.bm',
    '.bn','.bo','.br','.bs','.bt','.bv','.bw','.by','.bz','.ca','.cc',
    '.cd','.cf','.cg','.ch','.ci','.ck','.cl','.cm','.cn','.co','.cr',
    '.cu','.cv','.cx','.cy','.cz','.de','.dj','.dk','.dm','.do','.dz',
    '.ec','.ee','.eg','.eh','.er','.es','.et','.fi','.fj','.fk','.fm',
    '.fo','.fr','.ga','.gd','.ge','.gf','.gg','.gh','.gi','.gl','.gm',
    '.gn','.gp','.gq','.gr','.gs','.gt','.gu','.gv','.gy','.hk','.hm',
    '.hn','.hr','.ht','.hu','.id','.ie','.il','.im','.in','.io','.iq',
    '.ir','.is','.it','.je','.jm','.jo','.jp','.ke','.kg','.kh','.ki',
    '.km','.kn','.kp','.kr','.kw','.ky','.kz','.la','.lb','.lc','.li',
    '.lk','.lr','.ls','.lt','.lu','.lv','.ly','.ma','.mc','.md','.mg',
    '.mh','.mk','.ml','.mm','.mn','.mo','.mp','.mq','.mr','.ms','.mt',
    '.mu','.mv','.mw','.mx','.my','.mz','.na','.nc','.ne','.nf','.ng',
    '.ni','.nl','.no','.np','.nr','.nu','.nz','.om','.pa','.pe','.pf',
    '.pg','.ph','.pk','.pl','.pm','.pn','.pr','.ps','.pt','.pw','.py',
    '.qa','.re','.ro','.rw','.ru','.sa','.sb','.sc','.sd','.se','.sg',
    '.sh','.si','.sj','.sk','.sl','.sm','.sn','.so','.sr','.st','.sv',
    '.sy','.sz','.tc','.td','.tf','.tg','.th','.tj','.tk','.tm','.tn',
    '.to','.tp','.tr','.tt','.tv','.tw','.tz','.ua','.ug','.uk','.um',
    '.us','.uy','.uz','.va','.vc','.ve','.vg','.vi','.vn','.vu','.ws',
    '.wf','.ye','.yt','.yu','.za','.zm','.zw');

    var mai = nname;
    var val = true;

    var dot = mai.lastIndexOf(".");
    var dname = mai.substring(0,dot);
    var ext = mai.substring(dot,mai.length);
    //alert(ext);
      
    if(dot>2 && dot<57)
    {
      for(var i=0; i<arr.length; i++)
      {
        if(ext == arr[i])
        {
        val = true;
        break;
        } 
        else
        {
        val = false;
        }
      }
      if(val == false)
      {
           //alert("Your domain extension "+ext+" is not correct");
         return false;
      }
      else
      {
        for(var j=0; j<dname.length; j++)
        {
          var dh = dname.charAt(j);
          var hh = dh.charCodeAt(0);
          if((hh > 47 && hh<59) || (hh > 64 && hh<91) || (hh > 96 && hh<123) || hh==45 || hh==46)
          {
           if((j==0 || j==dname.length-1) && hh == 45)  
             {
               //alert("Domain name should not begin are end with '-'");
                return false;
           }
          }
        else  {
             //alert("Your domain name should not have special characters");
           return false;
          }
        }
      }
    }
    else
    {
     //alert("Your Domain name is too short/long");
     return false;
    } 

    return true;
    }

    var checkHostaddr = function() {
      var ipaddr = /^(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$/;

      var check = true;
      
      for(var j = 0 ; j < $scope.dvrMaxCH ; j++) {
        if($scope.data[j].smtpsvr != ""){
          check = ipaddr.test($scope.data[j].smtpsvr);
          
          if(!check)
            check = checkDomain($scope.data[j].smtpsvr);
        }
          
      }

      return check;
    };

    $scope.emailList = function() {
      $scope.email_data = [];

      for(var j=0;j<10;j++) {

        var value = parseInt($scope.data[$scope.channelCountSelected]['list' + j].trigger);
        var tmp = {};
        for(var i=0;i<3;i++){
          if(parseInt(value) & (1 << i)){
            tmp[i] = true;
          } else {
            tmp[i] = false;
          }
        }

        $scope.data[$scope.channelCountSelected]['list' + j]['alarm'] = tmp[0];
        $scope.data[$scope.channelCountSelected]['list' + j]['motion'] = tmp[1];
        $scope.data[$scope.channelCountSelected]['list' + j]['sabotage'] = tmp[2];


        $scope.email_data.push($scope.data[$scope.channelCountSelected]['list'+j]);

      }

    };

    $scope.callbackData = function() {
     
      // console.log($scope.channelCountSelected);
      $scope.data[$scope.channelCountSelected].enable = $scope.selectChannel_enable;
      $scope.data[$scope.channelCountSelected].from = $scope.from;
      $scope.data[$scope.channelCountSelected].subject = $('#subject').val();
      
      $scope.checkMaxLength('message', $scope.message, 512);
      console.log($scope.message);
      $scope.data[$scope.channelCountSelected].message = $('#textmessage').val();
      $scope.data[$scope.channelCountSelected].attachjpeg = $scope.attachjpeg;
      $scope.data[$scope.channelCountSelected].smtpsvr = $scope.smtpsvr;
      $scope.data[$scope.channelCountSelected].smtpport = $scope.smtpport;
      $scope.data[$scope.channelCountSelected].ssl = $scope.ssl;
      $scope.data[$scope.channelCountSelected].id = $scope.emailid;
      $scope.data[$scope.channelCountSelected].passwd = $scope.passwd;

      for(var i=0;i<10;i++){
        $scope.data[$scope.channelCountSelected]['list' + i] = $scope.email_data[i];

      }
      $scope.messagebox = 0;
      $scope.error = $scope.Lang["There was an error saving your settings."]+"<br/>";
      if(!checkEmail()){
        $scope.messagebox = 2;
        $scope.error += "<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["'From' email address is invalid."]+"<br/>";
       
      }

      if(!checkHostaddr()){
          $scope.messagebox = 2;
          $scope.error += "<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["'Host Address' must be specified when Handler is enabled."]+" <br/>";
       
      }
      $scope.error += "<br/>"+$scope.Lang["'Port' must be valid when Handler is enabled."];

      setTimeout(function(){
        $scope.triggerEvent();
      },50);
      console.log($scope.data[$scope.channelCountSelected].message);
    };

    $scope.triggerEvent = function() {
      for(var i=0;i<10;i++){
        var tmp = 0;
        if($scope.email_data[i]['alarm']) tmp += 1;
        if($scope.email_data[i]['motion']) tmp += 2;
        if($scope.email_data[i]['sabotage']) tmp += 4;
        $scope.data[$scope.channelCountSelected]['list' + i].trigger = tmp;
      }
      console.log($scope.data);

    };

    $scope.triggerChange = function() {
      $scope.channelInfo = [];

      for(var j = 0; j< $scope.dvrMaxCH ; j++){
        var value = parseInt($scope.data[$scope.channelCountSelected]['list' + j]);

        var tmp = {};
        for(var i=0;i<3;i++){
          if(parseInt(value) & (1 << i)){
            tmp[i] = true;
          } else {
            tmp[i] = false;
          }
        }
        $scope.channelInfo.push(struct);        
      }
    };

    $scope.checkMaxLength = function(area, text, maxlength) {
      if(area == 'message'){
        text = text.replace(/\n/g, "\\n");

        var length = Nf_Api.getUTF8Length(text);

        if(length > maxlength) {
          $scope.error ="<span style='margin-left:20px;'></span>ㆍ"+$scope.Lang["Message"]+" - "+$scope.Lang["Maximum of 512 characters allowed"]+"<br/>";
          $scope.messagebox = 2;
        } else {
          $scope.messagebox = 0;
        }

      }
      
    };



    $scope.copy_setting = function(){
       var dialog = new BootstrapDialog({
            title:$scope.Lang["Copy Settings To"],
            message: function(dialogRef){
              var $btn_selectAll = $('<button class="btn" style="margin:5px;">'+$scope.Lang['Select All']+'</button>');
                $btn_selectAll.on('click', {dialogRef: dialogRef}, function(event){
                    $(".copy_to input").prop('checked', true);
                });
              var $btn_clearAll = $('<button class="btn" style="margin:5px;">'+$scope.Lang['Deselect All']+'</button>');
                $btn_clearAll.on('click', {dialogRef: dialogRef}, function(event){
                    $(".copy_to input").prop('checked', false);//removeAttr("checked");//.attr('checked', false);
                });
              var script = '<div class="copy_to" style="margin:auto;"></div>';
              var contents='<table><tr>';
              for(var i=1;i<=$scope.dvrMaxCH;i++){
                contents+='<td><input type="checkbox" id="check_ch'+i+'" ng-model="copy_checkbox'+i+'" value="'+i+'" />ch'+i+'</td>';
                
                if(i == 8)
                {
                  contents+='</tr><tr>';
                }
              }
              contents+='</tr></table>';
                
                var $message = $(script);
                $message.append($btn_selectAll);
                $message.append($btn_clearAll);
                $message.append($(contents));

               
        
                return $message;
            },
            cssClass:'stream-copy-to-dialog',
            closable: false,
            buttons:[{
              label:$scope.Lang['Save'],
              cssClass:'btn-primary',
              action: function(dialog){
                
                $(".copy_to input:checked").each(function(){
                  console.log($(this).val());
                  var chno = parseInt($(this).val() - 1);
                  $scope.data[chno] = JSON.parse(JSON.stringify($scope.data[$scope.channelCountSelected]));
                });

      
                dialog.close();
                
              }
            },
            {
              label:$scope.Lang['Close'],
              cssClass:'btn-primary',
              action: function(dialog){
                dialog.close();
              }
            }]

        });
        dialog.realize();
        // dialog.getModalHeader().hide();
        // dialog.getModalFooter().hide();
        // dialog.getModalBody().css('background-color', '#0088cc');
        // dialog.getModalBody().css('color', '#fff');
        dialog.open();
    }

});