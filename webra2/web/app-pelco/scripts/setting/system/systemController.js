	'use strict';

angular.module('webraApp')
  .controller('SystemCtrl', function ($scope,$route,$http,$sce,$window,$location,LoginService,UserService, multiLanguage, Nf_Api) {

  	//Channelcount를 넣으면 json을 자동으로 생성.
	$scope.channelCount = UserService.dvrMaxCH;
  
	$scope.devicename = "";
	$scope.country = 0;
	$scope.city = 0;
	$scope.currentDate = "";

  $scope.messagebox = 0;
  $scope.confirmation = "";
  $scope.error = "";
  $scope.warning = "";

  
  $scope.AllChannelSystemGeneralData ; 

  $scope.group_permission = "VIEWER";
  var copyData;
	$scope.channelInfo = new Array();
  $scope.gmt_info = "";
	$scope.init = function(){
      var auth = LoginService.checkAuth(12);
      if(auth==1)
      {
        // alert("No permission. Return to the previous page.");
        $window.history.back();
      }
      else if(auth == 2){
        $location.url('/login');
      }
    $scope.group_permission = LoginService.loginGroup;
		for (var i = 0 ; i < $scope.channelCount ; i += 1) {
      if(i<9){
        $scope.channelInfo.push({
          'num' : '0'+(i+1),
          'channelName' : 'camName' + i
        });
      }
      else{
        $scope.channelInfo.push({
          'num' : (i+1),
          'channelName' : 'camName' + i
        });
      }
			
		}

    
    $scope.initValues();

	}

  $scope.initValues = function(){

    $scope.country = $scope.zone[0];
    $scope.change_timezone();
    var timestamp = new Date().getTime();
    var urlpath="cgi-bin/webra.fcgi?system/info2"+"?timestamp="+timestamp;
    var option = {cache:false};
    $http.get(urlpath,option).success(function(data){

      $scope.AllChannelSystemGeneralData = data.data;
      $scope.setSystemInfo();
      copyData = JSON.stringify($scope.AllChannelSystemGeneralData);
      // console.log($scope.AllChannelSystemGeneralData);
      $scope.gmt_info = $scope.AllChannelSystemGeneralData.systemLocalTime.gmt;
      // if($scope.AllChannelSystemGeneralData.systemLocalTime.is_dst){
        // $scope.gmt_info+=1;
      // }
      // if($scope.gmt_info > 0){
        // $scope.gmt_info = "+" + $scope.gmt_info;
      // }

    });

  };
  $scope.getSystemLog = function(){
    if(LoginService.loginGroup != "ADMIN"){
      
      return;
    }
    // window.location = '/cgi-bin/webra_fcgi.fcgi?action=get_log&menu=nand';
    var param = {'createlog':true};
    var timestamp = new Date().getTime();
    
    var url = "cgi-bin/webra.fcgi?system/management/log"+"?timestamp="+timestamp;
    $http.put(url,param).success(function(data,status){
        console.log(data);
        window.location = "/info/"+UserService.serial+"_log.tgz";
    });

  

  };

  $scope.reset = function(){
    LoginService.pagemodified = false;
    $scope.AllChannelSystemGeneralData = JSON.parse(copyData);
    $scope.setSystemInfo();
    
  };

  var progressbar;
  $scope.progressMessage = $scope.Lang["Restore All setting Default Now. Please wait."];
  var progressDialog = new BootstrapDialog({
       title:$scope.Lang["Please wait"],
       message: function(dialogRef){
           var $message =$('<div>'+$scope.progressMessage+'</div>');
           var $progressdiv=$('<div class="progress progress-striped active"></div>');
           progressbar = $('<div class="bar" style="width:0%"></div>');
           $progressdiv.append(progressbar);
           $message.append($progressdiv);
           return $message;
       },
       closable: false
   });
   progressDialog.realize();
  $scope.factoryDefault = function(){
    if(LoginService.loginGroup != "ADMIN"){
      
      return;
    }
    var param = {'factory':true};
    var timestamp = new Date().getTime();
    
    var url = "cgi-bin/webra.fcgi?system/management/factory"+"?timestamp="+timestamp;;
    $http.put(url,param).success(function(data,status){
      progressDialog.open();
      var progress = 0;
      var upgradeInterval = setInterval(function(){
        progressbar.css('width',progress+'%');  
       
        if(progress == 110){
          clearInterval(upgradeInterval);
          $route.reload();
          progressDialog.close();
          // $scope.reboot();
         
        }
        progress+=1;
      },1300);
     
    });
   
    
   };
  $scope.change_channelName = function(ch){
    console.log($('#chName'+ch).val());
    $scope.AllChannelSystemGeneralData['ch'+ch+'_title'] = $('#chName'+ch).val();
  };
  $scope.setSystemInfo = function(){
     $scope.devicename = $scope.AllChannelSystemGeneralData.devicename;
      if($scope.AllChannelSystemGeneralData.timeServer == "none"){
        $scope.timeserver = "none";
      }
      else if($scope.AllChannelSystemGeneralData.timeServer == "auto"){
        $scope.timeserver = "auto";
      }
      else{
        $scope.timeserver = "manual";
        $scope.timeServerText = $scope.AllChannelSystemGeneralData.timeServer;
      }
      var date = new Date($scope.AllChannelSystemGeneralData.systemTime*1000);
      $scope.currentDate = (1900+date.getYear())+"/"+date.getMonth()+"/"+date.getDay()+" "+date.getHours()+":"+date.getMinutes()+":"+date.getSeconds();
      for(var i=0 ; i < $scope.channelCount ; i++){
        $scope.channelInfo[i].channelName = $scope.AllChannelSystemGeneralData['ch'+i+'_title'];
      }
      
      for(var i=0;i<$scope.zone.length;i++){

        for(var j=0;j<$scope.zone[i].sub.length;j++){
          
          if($scope.AllChannelSystemGeneralData.timezoneIndex == $scope.zone[i].sub[j].index*1){
            // console.log($scope.zone[i].sub[j]);
            $scope.country = $scope.zone[i];
            $scope.change_timezone();
            // $scope.city = $scope.country.sub[j];
            // $("#city option:eq("+$scope.country.sub[j].index+")").attr("selected", "selected");
            $('#city').val($scope.country.sub[j].index);
            break;
          }
        }
      }

  }
	
  

  var loadingDialog = new BootstrapDialog({
            title:$scope.Lang["Please wait"],
            message: function(dialogRef){
               var $message =$('<div style="display:inline-block"><span style="padding-top:50px;height:100px;">'+$scope.Lang["Your changes are being applied. This process may take up to 2 munutes."]+'</span></div>');
               return $message;
            },
            cssClass:'stream-copy-to-dialog',
            closable: false,
            buttons:[{
              label:$scope.Lang['Ok'],
              cssClass:'btn-primary',
              action: function(dialog){
                var timestamp = new Date().getTime();
    
               var url = "cgi-bin/webra.fcgi?system/management/reboot"+"?timestamp="+timestamp;;
               var param={'reboot':true}
               $http.put(url,param).success(function(data,status){
                 loadingDialog.close();
               });
              }
            },
            {
              label:$scope.Lang['Close'],
              cssClass:'btn-primary',
              action: function(dialog){
                loadingDialog.close();
              }
            }]

        });
  

  
  $scope.reboot= function(){
  
    var progressbar_reboot;
    $scope.progressMessage = $scope.Lang["Please wait while the encoder reboots. This may take several minutes."];
    var progressDialog_reboot = new BootstrapDialog({
         title:"Please wait",
         message: function(dialogRef){
             var $message =$('<div>'+$scope.progressMessage+'</div>');
             var $progressdiv=$('<div class="progress progress-striped active"></div>');
             progressbar_reboot = $('<div class="bar" style="width:0%"></div>');
             $progressdiv.append(progressbar_reboot);
             $message.append($progressdiv);
             return $message;
         },
         closable: false
     });


     var timestamp = new Date().getTime();

     var url = "cgi-bin/webra.fcgi?system/management/reboot"+"?timestamp="+timestamp;;
     var param={'reboot':true}
     $http.put(url,param).success(function(data,status){
       // dialog.close();
       progressDialog_reboot.realize();
       progressDialog_reboot.open();
       var progress = 0;
       var upgradeInterval = setInterval(function(){
          progressbar_reboot.css('width',progress+'%');  
         
          if(progress == 100){
            clearInterval(upgradeInterval);
            progressDialog_reboot.close();
           
          }
          progress+=1;
        },1200);
     });

       
  };

  $scope.validate_devicename  =function(){
    
    if($scope.devicename.length <2 || $scope.devicename.length >63)
    {
      $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/><span style='margin-left:20px;'>ㆍ"+$scope.Lang["The device name must be at least two (2) characters and no more than 63characters."]+"</span>";
      $scope.messagebox =2;
      $scope.error = $sce.trustAsHtml($scope.error);
      return ;
    }
    else {
      $scope.messagebox =0;
    }
  };

  $scope.validate_camname = function(){
    // if($scope.devicename.length <2 || $scope.devicename.length >63)
    // {
    //   $scope.error = "Unable to save changes due to the following errors:<br/><span style='margin-left:20px;'>ㆍThe device name must be at least two (2) characters and no more than 63characters.</span>";
    //   $scope.messagebox =2;
    //   $scope.error = $sce.trustAsHtml($scope.error);
    //   return ;
    // }
    // else {
    //   $scope.messagebox =0;
    // }
  };

  $scope.validate_ntp  =function(){
    $scope.messagebox =0;
    $scope.error = $scope.Lang["Unable to save changes due to the following errors:"]+"<br/>";
    var length = 3;
    if($scope.timeserver == "manual"){
      var length = $scope.timeServerText.split(".");
      // console.log(length);  
      if($scope.timeServerText==""||$scope.timeServerText.length <2 || $scope.timeServerText.length >63||length.length<3)
      {
        
        $scope.error +="<span style='margin-left:20px;'>ㆍ"+$scope.Lang["NTP server must be a valid hostname, IPv4 or IPv6 address."]+"</span>";
        $scope.messagebox =2;
      }
    }
    
    $scope.error = $sce.trustAsHtml($scope.error);
  };


	$scope.save_setting = function(){
		
		// //장비명
		$scope.messagebox = 0;

		if($scope.devicename.length <2 || $scope.devicename.length >63)
		{
      return ;
    }
    else {
      $scope.AllChannelSystemGeneralData.devicename= $scope.devicename;
    }


    //TODO: timezone
		if($scope.country !=null){
			// country = $scope.country;
		}

		if($scope.city !=null){
			// city = $scope.city;
		}


    if($scope.timeserver == "none"){
      $scope.AllChannelSystemGeneralData.timeServer = "none";
    }
    else if($scope.timeserver == "auto")
    {
      $scope.AllChannelSystemGeneralData.timeServer = "auto";
    }
    else
    {
      $scope.AllChannelSystemGeneralData.timeServer = $scope.timeServerText ;
    }
	
    for(var i=0 ; i < $scope.channelCount ; i++){
      $scope.AllChannelSystemGeneralData['ch'+i+'_title'] = $scope.channelInfo[i].channelName ;
    }
    $scope.AllChannelSystemGeneralData.timezoneIndex = $scope.city*1;

    var timestamp = new Date().getTime();
    
    var url = "cgi-bin/webra.fcgi?system/info2"+"?timestamp="+timestamp;;
    
    var params = $scope.AllChannelSystemGeneralData;
    var option = {cache:false};
    $http.post(url,params,option).success(function(data,status){
      console.log(data);
      $scope.confirmation = $scope.Lang["Your settings have been saved successfully."];
      $scope.messagebox = 1;
      $scope.confirmation = $sce.trustAsHtml($scope.confirmation);
      LoginService.pagemodified = false;
      UserService.setModelName(data.data.devicename);
      setTimeout($scope.initValues,1000);
      
      // alert("System Info Saved");
    });
	}

  $scope.change_timezone = function(){
    var options = '';
    for(var i=0;i < $scope.country.sub.length; i++){
      options += '<option value="'+$scope.country.sub[i].index+'"">'+$scope.country.sub[i].value+'</option>';
    }
    $('#city').html(options);

  };
  $scope.zone = [{
    'num':0,
    'main':'',
    'sub': [
        {"index": "000", "value":"GMT"},
        {"index": "001", "value":"GMT+0.5"},
        {"index": "002", "value":"GMT+1"},
        {"index": "003", "value":"GMT+1.5"},
        {"index": "004", "value":"GMT+2"},
        {"index": "005", "value":"GMT+2.5"},
        {"index": "006", "value":"GMT+3"},
        {"index": "007", "value":"GMT+3.5"},
        {"index": "008", "value":"GMT+4"},
        {"index": "009", "value":"GMT+4.5"},
        {"index": "010", "value":"GMT+5"},
        {"index": "011", "value":"GMT+5.5"},
        {"index": "012", "value":"GMT+6"},
        {"index": "013", "value":"GMT+6.5"},
        {"index": "014", "value":"GMT+7"},
        {"index": "015", "value":"GMT+7.5"},
        {"index": "016", "value":"GMT+8"},
        {"index": "017", "value":"GMT+8.5"},
        {"index": "018", "value":"GMT+9"},
        {"index": "019", "value":"GMT+9.5"},
        {"index": "020", "value":"GMT+10"},
        {"index": "021", "value":"GMT+10.5"},
        {"index": "022", "value":"GMT+11"},
        {"index": "023", "value":"GMT+11.5"},
        {"index": "024", "value":"GMT+12"},
        {"index": "025", "value":"GMT+12.5"},
        {"index": "026", "value":"GMT+12.75"},
        {"index": "027", "value":"GMT+13"},
        {"index": "028", "value":"GMT+13.75"},
        {"index": "029", "value":"GMT+14"},
        {"index": "030", "value":"GMT-0.5"},
        {"index": "031", "value":"GMT-1"},
        {"index": "032", "value":"GMT-1.5"},
        {"index": "033", "value":"GMT-2"},
        {"index": "034", "value":"GMT-2.5"},
        {"index": "035", "value":"GMT-3"},
        {"index": "036", "value":"GMT-3.5"},
        {"index": "037", "value":"GMT-4"},
        {"index": "038", "value":"GMT-4.5"},
        {"index": "039", "value":"GMT-5"},
        {"index": "040", "value":"GMT-5.5"},
        {"index": "041", "value":"GMT-6"},
        {"index": "042", "value":"GMT-6.5"},
        {"index": "043", "value":"GMT-7"},
        {"index": "044", "value":"GMT-7.5"},
        {"index": "045", "value":"GMT-8"},
        {"index": "046", "value":"GMT-8.5"},
        {"index": "047", "value":"GMT-9"},
        {"index": "048", "value":"GMT-9.5"},
        {"index": "049", "value":"GMT-10"},
        {"index": "050", "value":"GMT-10.5"},
        {"index": "051", "value":"GMT-11"},
        {"index": "052", "value":"GMT-11.5"},
        {"index": "053", "value":"GMT-12"}
      ]
    },
    {
      'num':1,
      'main':'Africa',
      'sub': [
        {"index":"054", "value":"Abidjan"},
        {"index":"055", "value":"Accra"},
        {"index":"056", "value":"Addis_Ababa"},
        {"index":"057", "value":"Algiers"},
        {"index":"058", "value":"Asmara"},
        {"index":"059", "value":"Asmera"},
        {"index":"060", "value":"Bamako"},
        {"index":"061", "value":"Bangui"},
        {"index":"062", "value":"Banjul"},
        {"index":"063", "value":"Bissau"},
        {"index":"064", "value":"Blantyre"},
        {"index":"065", "value":"Brazzaville"},
        {"index":"066", "value":"Bujumbura"},
        {"index":"067", "value":"Cairo"},
        {"index":"068", "value":"Casablanca"},
        {"index":"069", "value":"Ceuta"},
        {"index":"070", "value":"Conakry"},
        {"index":"071", "value":"Dakar"},
        {"index":"072", "value":"Dar_es_Salaam"},
        {"index":"073", "value":"Djibouti"},
        {"index":"074", "value":"Douala"},
        {"index":"075", "value":"El_Aaiun"},
        {"index":"076", "value":"Freetown"},
        {"index":"077", "value":"Gaborone"},
        {"index":"078", "value":"Harare"},
        {"index":"079", "value":"Johannesburg"},
        {"index":"080", "value":"Juba"},
        {"index":"081", "value":"Kampala"},
        {"index":"082", "value":"Khartoum"},
        {"index":"083", "value":"Kigali"},
        {"index":"084", "value":"Kinshasa"},
        {"index":"085", "value":"Lagos"},
        {"index":"086", "value":"Libreville"},
        {"index":"087", "value":"Lome"},
        {"index":"088", "value":"Luanda"},
        {"index":"089", "value":"Lubumbashi"},
        {"index":"090", "value":"Lusaka"},
        {"index":"091", "value":"Malabo"},
        {"index":"092", "value":"Maputo"},
        {"index":"093", "value":"Maseru"},
        {"index":"094", "value":"Mbabane"},
        {"index":"095", "value":"Mogadishu"},
        {"index":"096", "value":"Monrovia"},
        {"index":"097", "value":"Nairobi"},
        {"index":"098", "value":"Ndjamena"},
        {"index":"099", "value":"Niamey"},
        {"index":"100", "value":"Nouakchott"},
        {"index":"101", "value":"Ouagadougou"},
        {"index":"102", "value":"Porto-Novo"},
        {"index":"103", "value":"Sao_Tome"},
        {"index":"104", "value":"Timbuktu"},
        {"index":"105", "value":"Tripoli"},
        {"index":"106", "value":"Tunis"},
        {"index":"107", "value":"Windhoek"}
      ]
    },
    {
      'num':2,
      'main':'America',
      'sub': [
        {"index":"108", "value":"Adak"},
        {"index":"109", "value":"Anchorage"},
        {"index":"110", "value":"Anguilla"},
        {"index":"111", "value":"Antigua"},
        {"index":"112", "value":"Araguaina"},
        {"index":"113", "value":"Argentina"},
        {"index":"114", "value":"Argentina/Buenos_Aires"},
        {"index":"115", "value":"Argentina/Catamarca"},
        {"index":"116", "value":"Argentina/ComodRivadavia"},
        {"index":"117", "value":"Argentina/Cordoba"},
        {"index":"118", "value":"Argentina/Jujuy"},
        {"index":"119", "value":"Argentina/La_Rioja"},
        {"index":"120", "value":"Argentina/Mendoza"},
        {"index":"121", "value":"Argentina/Rio_Gallegos"},
        {"index":"122", "value":"Argentina/Salta"},
        {"index":"123", "value":"Argentina/San_Juan"},
        {"index":"124", "value":"Argentina/San_Luis"},
        {"index":"125", "value":"Argentina/Tucuman"},
        {"index":"126", "value":"Argentina/Ushuaia"},
        {"index":"127", "value":"Aruba"},
        {"index":"128", "value":"Asuncion"},
        {"index":"129", "value":"Atikokan"},
        {"index":"130", "value":"Atka"},
        {"index":"131", "value":"Bahia"},
        {"index":"132", "value":"Bahia_Banderas"},
        {"index":"133", "value":"Barbados"},
        {"index":"134", "value":"Belem"},
        {"index":"135", "value":"Belize"},
        {"index":"136", "value":"Blanc-Sablon"},
        {"index":"137", "value":"Boa_Vista"},
        {"index":"138", "value":"Bogota"},
        {"index":"139", "value":"Boise"},
        {"index":"140", "value":"Buenos_Aires"},
        {"index":"141", "value":"Cambridge_Bay"},
        {"index":"142", "value":"Campo_Grande"},
        {"index":"143", "value":"Cancun"},
        {"index":"144", "value":"Caracas"},
        {"index":"145", "value":"Catamarca"},
        {"index":"146", "value":"Cayenne"},
        {"index":"147", "value":"Cayman"},
        {"index":"148", "value":"Chicago"},
        {"index":"149", "value":"Chihuahua"},
        {"index":"150", "value":"Coral_Harbour"},
        {"index":"151", "value":"Cordoba"},
        {"index":"152", "value":"Costa_Rica"},
        {"index":"153", "value":"Creston"},
        {"index":"154", "value":"Cuiaba"},
        {"index":"155", "value":"Curacao"},
        {"index":"156", "value":"Danmarkshavn"},
        {"index":"157", "value":"Dawson"},
        {"index":"158", "value":"Dawson_Creek"},
        {"index":"159", "value":"Denver"},
        {"index":"160", "value":"Detroit"},
        {"index":"161", "value":"Dominica"},
        {"index":"162", "value":"Edmonton"},
        {"index":"163", "value":"Eirunepe"},
        {"index":"164", "value":"El_Salvador"},
        {"index":"165", "value":"Ensenada"},
        {"index":"166", "value":"Fort_Wayne"},
        {"index":"167", "value":"Fortaleza"},
        {"index":"168", "value":"Glace_Bay"},
        {"index":"169", "value":"Godthab"},
        {"index":"170", "value":"Goose_Bay"},
        {"index":"171", "value":"Grand_Turk"},
        {"index":"172", "value":"Grenada"},
        {"index":"173", "value":"Guadeloupe"},
        {"index":"174", "value":"Guatemala"},
        {"index":"175", "value":"Guayaquil"},
        {"index":"176", "value":"Guyana"},
        {"index":"177", "value":"Halifax"},
        {"index":"178", "value":"Havana"},
        {"index":"179", "value":"Hermosillo"},
        {"index":"180", "value":"Indiana"},
        {"index":"181", "value":"Indiana/Indianapolis"},
        {"index":"182", "value":"Indiana/Knox"},
        {"index":"183", "value":"Indiana/Marengo"},
        {"index":"184", "value":"Indiana/Petersburg"},
        {"index":"185", "value":"Indiana/Tell_City"},
        {"index":"186", "value":"Indiana/Vevay"},
        {"index":"187", "value":"Indiana/Vincennes"},
        {"index":"188", "value":"Indiana/Winamac"},
        {"index":"189", "value":"Indianapolis"},
        {"index":"190", "value":"Inuvik"},
        {"index":"191", "value":"Iqaluit"},
        {"index":"192", "value":"Jamaica"},
        {"index":"193", "value":"Jujuy"},
        {"index":"194", "value":"Juneau"},
        {"index":"195", "value":"Kentucky"},
        {"index":"196", "value":"Kentucky/Louisville"},
        {"index":"197", "value":"Kentucky/Monticello"},
        {"index":"198", "value":"Knox_IN"},
        {"index":"199", "value":"Kralendijk"},
        {"index":"200", "value":"La_Paz"},
        {"index":"201", "value":"Lima"},
        {"index":"202", "value":"Los_Angeles"},
        {"index":"203", "value":"Louisville"},
        {"index":"204", "value":"Lower_Princes"},
        {"index":"205", "value":"Maceio"},
        {"index":"206", "value":"Managua"},
        {"index":"207", "value":"Manaus"},
        {"index":"208", "value":"Marigot"},
        {"index":"209", "value":"Martinique"},
        {"index":"210", "value":"Matamoros"},
        {"index":"211", "value":"Mazatlan"},
        {"index":"212", "value":"Mendoza"},
        {"index":"213", "value":"Menominee"},
        {"index":"214", "value":"Merida"},
        {"index":"215", "value":"Metlakatla"},
        {"index":"216", "value":"Mexico_City"},
        {"index":"217", "value":"Miquelon"},
        {"index":"218", "value":"Moncton"},
        {"index":"219", "value":"Monterrey"},
        {"index":"220", "value":"Montevideo"},
        {"index":"221", "value":"Montreal"},
        {"index":"222", "value":"Montserrat"},
        {"index":"223", "value":"Nassau"},
        {"index":"224", "value":"New_York"},
        {"index":"225", "value":"Nipigon"},
        {"index":"226", "value":"Nome"},
        {"index":"227", "value":"Noronha"},
        {"index":"228", "value":"North_Dakota"},
        {"index":"229", "value":"North_Dakota/Beulah"},
        {"index":"230", "value":"North_Dakota/Center"},
        {"index":"231", "value":"North_Dakota/New_Salem"},
        {"index":"232", "value":"Ojinaga"},
        {"index":"233", "value":"Panama"},
        {"index":"234", "value":"Pangnirtung"},
        {"index":"235", "value":"Paramaribo"},
        {"index":"236", "value":"Phoenix"},
        {"index":"237", "value":"Port_of_Spain"},
        {"index":"238", "value":"Port-au-Prince"},
        {"index":"239", "value":"Porto_Acre"},
        {"index":"240", "value":"Porto_Velho"},
        {"index":"241", "value":"Puerto_Rico"},
        {"index":"242", "value":"Rainy_River"},
        {"index":"243", "value":"Rankin_Inlet"},
        {"index":"244", "value":"Recife"},
        {"index":"245", "value":"Regina"},
        {"index":"246", "value":"Resolute"},
        {"index":"247", "value":"Rio_Branco"},
        {"index":"248", "value":"Rosario"},
        {"index":"249", "value":"Santa_Isabel"},
        {"index":"250", "value":"Santarem"},
        {"index":"251", "value":"Santiago"},
        {"index":"252", "value":"Santo_Domingo"},
        {"index":"253", "value":"Sao_Paulo"},
        {"index":"254", "value":"Scoresbysund"},
        {"index":"255", "value":"Shiprock"},
        {"index":"256", "value":"Sitka"},
        {"index":"257", "value":"St_Barthelemy"},
        {"index":"258", "value":"St_Johns"},
        {"index":"259", "value":"St_Kitts"},
        {"index":"260", "value":"St_Lucia"},
        {"index":"261", "value":"St_Thomas"},
        {"index":"262", "value":"St_Vincent"},
        {"index":"263", "value":"Swift_Current"},
        {"index":"264", "value":"Tegucigalpa"},
        {"index":"265", "value":"Thule"},
        {"index":"266", "value":"Thunder_Bay"},
        {"index":"267", "value":"Tijuana"},
        {"index":"268", "value":"Toronto"},
        {"index":"269", "value":"Tortola"},
        {"index":"270", "value":"Vancouver"},
        {"index":"271", "value":"Virgin"},
        {"index":"272", "value":"Whitehorse"},
        {"index":"273", "value":"Winnipeg"},
        {"index":"274", "value":"Yakutat"},
        {"index":"275", "value":"Yellowknife"}
      ]
    },
    {
      'num':3,
      'main':'Antarctica',
      'sub': [
        {"index":"276", "value":"Casey"},
        {"index":"277", "value":"Davis"},
        {"index":"278", "value":"DumontDUrville"},
        {"index":"279", "value":"Macquarie"},
        {"index":"280", "value":"Mawson"},
        {"index":"281", "value":"McMurdo"},
        {"index":"282", "value":"Palmer"},
        {"index":"283", "value":"Rothera"},
        {"index":"284", "value":"South_Pole"},
        {"index":"285", "value":"Syowa"},
        {"index":"286", "value":"Troll"},
        {"index":"287", "value":"Vostok"}
      ]
    },
    {
      'num':4,
      'main':'Arctic',
      'sub': [
        {"index":"288", "value":"Longyearbyen"}
      ]
    },
    {
      'num':5,
      'main':'Asia',
      'sub': [
        {"index":"289", "value":"Aden"},
        {"index":"290", "value":"Almaty"},
        {"index":"291", "value":"Amman"},
        {"index":"292", "value":"Anadyr"},
        {"index":"293", "value":"Aqtau"},
        {"index":"294", "value":"Aqtobe"},
        {"index":"295", "value":"Ashgabat"},
        {"index":"296", "value":"Ashkhabad"},
        {"index":"297", "value":"Baghdad"},
        {"index":"298", "value":"Bahrain"},
        {"index":"299", "value":"Baku"},
        {"index":"300", "value":"Bangkok"},
        {"index":"301", "value":"Beirut"},
        {"index":"302", "value":"Bishkek"},
        {"index":"303", "value":"Brunei"},
        {"index":"304", "value":"Calcutta"},
        {"index":"305", "value":"Choibalsan"},
        {"index":"306", "value":"Chongqing"},
        {"index":"307", "value":"Chungking"},
        {"index":"308", "value":"Colombo"},
        {"index":"309", "value":"Dacca"},
        {"index":"310", "value":"Damascus"},
        {"index":"311", "value":"Dhaka"},
        {"index":"312", "value":"Dili"},
        {"index":"313", "value":"Dubai"},
        {"index":"314", "value":"Dushanbe"},
        {"index":"315", "value":"Gaza"},
        {"index":"316", "value":"Harbin"},
        {"index":"317", "value":"Hebron"},
        {"index":"318", "value":"Ho_Chi_Minh"},
        {"index":"319", "value":"Hong_Kong"},
        {"index":"320", "value":"Hovd"},
        {"index":"321", "value":"Irkutsk"},
        {"index":"322", "value":"Istanbul"},
        {"index":"323", "value":"Jakarta"},
        {"index":"324", "value":"Jayapura"},
        {"index":"325", "value":"Jerusalem"},
        {"index":"326", "value":"Kabul"},
        {"index":"327", "value":"Kamchatka"},
        {"index":"328", "value":"Karachi"},
        {"index":"329", "value":"Kashgar"},
        {"index":"330", "value":"Kathmandu"},
        {"index":"331", "value":"Katmandu"},
        {"index":"332", "value":"Khandyga"},
        {"index":"333", "value":"Kolkata"},
        {"index":"334", "value":"Krasnoyarsk"},
        {"index":"335", "value":"Kuala_Lumpur"},
        {"index":"336", "value":"Kuching"},
        {"index":"337", "value":"Kuwait"},
        {"index":"338", "value":"Macao"},
        {"index":"339", "value":"Macau"},
        {"index":"340", "value":"Magadan"},
        {"index":"341", "value":"Makassar"},
        {"index":"342", "value":"Manila"},
        {"index":"343", "value":"Muscat"},
        {"index":"344", "value":"Nicosia"},
        {"index":"345", "value":"Novokuznetsk"},
        {"index":"346", "value":"Novosibirsk"},
        {"index":"347", "value":"Omsk"},
        {"index":"348", "value":"Oral"},
        {"index":"349", "value":"Phnom_Penh"},
        {"index":"350", "value":"Pontianak"},
        {"index":"351", "value":"Pyongyang"},
        {"index":"352", "value":"Qatar"},
        {"index":"353", "value":"Qyzylorda"},
        {"index":"354", "value":"Rangoon"},
        {"index":"355", "value":"Riyadh"},
        {"index":"356", "value":"Saigon"},
        {"index":"357", "value":"Sakhalin"},
        {"index":"358", "value":"Samarkand"},
        {"index":"359", "value":"Seoul"},
        {"index":"360", "value":"Shanghai"},
        {"index":"361", "value":"Singapore"},
        {"index":"362", "value":"Taipei"},
        {"index":"363", "value":"Tashkent"},
        {"index":"364", "value":"Tbilisi"},
        {"index":"365", "value":"Tehran"},
        {"index":"366", "value":"Tel_Aviv"},
        {"index":"367", "value":"Thimbu"},
        {"index":"368", "value":"Thimphu"},
        {"index":"369", "value":"Tokyo"},
        {"index":"370", "value":"Ujung_Pandang"},
        {"index":"371", "value":"Ulaanbaatar"},
        {"index":"372", "value":"Ulan_Bator"},
        {"index":"373", "value":"Urumqi"},
        {"index":"374", "value":"Ust-Nera"},
        {"index":"375", "value":"Vientiane"},
        {"index":"376", "value":"Vladivostok"},
        {"index":"377", "value":"Yakutsk"},
        {"index":"378", "value":"Yekaterinburg"},
        {"index":"379", "value":"Yerevan"}
      ]
    },
    {
      'num':6,
      'main':'Atlantic',
      'sub': [
        {"index":"380", "value":"Azores"},
        {"index":"381", "value":"Bermuda"},
        {"index":"382", "value":"Canary"},
        {"index":"383", "value":"Cape_Verde"},
        {"index":"384", "value":"Faeroe"},
        {"index":"385", "value":"Faroe"},
        {"index":"386", "value":"Jan_Mayen"},
        {"index":"387", "value":"Madeira"},
        {"index":"388", "value":"Reykjavik"},
        {"index":"389", "value":"South_Georgia"},
        {"index":"390", "value":"St_Helena"},
        {"index":"391", "value":"Stanley"}
      ]
    },
    {
      'num':7,
      'main':'Australia',
      'sub': [
        {"index":"392", "value":"ACT"},
        {"index":"393", "value":"Adelaide"},
        {"index":"394", "value":"Brisbane"},
        {"index":"395", "value":"Broken_Hill"},
        {"index":"396", "value":"Canberra"},
        {"index":"397", "value":"Currie"},
        {"index":"398", "value":"Darwin"},
        {"index":"399", "value":"Eucla"},
        {"index":"400", "value":"Hobart"},
        {"index":"401", "value":"LHI"},
        {"index":"402", "value":"Lindeman"},
        {"index":"403", "value":"Lord_Howe"},
        {"index":"404", "value":"Melbourne"},
        {"index":"405", "value":"North"},
        {"index":"406", "value":"NSW"},
        {"index":"407", "value":"Perth"},
        {"index":"408", "value":"Queensland"},
        {"index":"409", "value":"South"},
        {"index":"410", "value":"Sydney"},
        {"index":"411", "value":"Tasmania"},
        {"index":"412", "value":"Victoria"},
        {"index":"413", "value":"West"},
        {"index":"414", "value":"Yancowinna"}
      ]
    },
    {
      'num':8,
      'main':'Europe',
      'sub': [
        {"index":"415", "value":"Amsterdam"},
        {"index":"416", "value":"Andorra"},
        {"index":"417", "value":"Athens"},
        {"index":"418", "value":"Belfast"},
        {"index":"419", "value":"Belgrade"},
        {"index":"420", "value":"Berlin"},
        {"index":"421", "value":"Bratislava"},
        {"index":"422", "value":"Brussels"},
        {"index":"423", "value":"Bucharest"},
        {"index":"424", "value":"Budapest"},
        {"index":"425", "value":"Busingen"},
        {"index":"426", "value":"Chisinau"},
        {"index":"427", "value":"Copenhagen"},
        {"index":"428", "value":"Dublin"},
        {"index":"429", "value":"Gibraltar"},
        {"index":"430", "value":"Guernsey"},
        {"index":"431", "value":"Helsinki"},
        {"index":"432", "value":"Isle_of_Man"},
        {"index":"433", "value":"Istanbul"},
        {"index":"434", "value":"Jersey"},
        {"index":"435", "value":"Kaliningrad"},
        {"index":"436", "value":"Kiev"},
        {"index":"437", "value":"Lisbon"},
        {"index":"438", "value":"Ljubljana"},
        {"index":"439", "value":"London"},
        {"index":"440", "value":"Luxembourg"},
        {"index":"441", "value":"Madrid"},
        {"index":"442", "value":"Malta"},
        {"index":"443", "value":"Mariehamn"},
        {"index":"444", "value":"Minsk"},
        {"index":"445", "value":"Monaco"},
        {"index":"446", "value":"Moscow"},
        {"index":"447", "value":"Nicosia"},
        {"index":"448", "value":"Oslo"},
        {"index":"449", "value":"Paris"},
        {"index":"450", "value":"Podgorica"},
        {"index":"451", "value":"Prague"},
        {"index":"452", "value":"Riga"},
        {"index":"453", "value":"Rome"},
        {"index":"454", "value":"Samara"},
        {"index":"455", "value":"San_Marino"},
        {"index":"456", "value":"Sarajevo"},
        {"index":"457", "value":"Simferopol"},
        {"index":"458", "value":"Skopje"},
        {"index":"459", "value":"Sofia"},
        {"index":"460", "value":"Stockholm"},
        {"index":"461", "value":"Tallinn"},
        {"index":"462", "value":"Tirane"},
        {"index":"463", "value":"Tiraspol"},
        {"index":"464", "value":"Uzhgorod"},
        {"index":"465", "value":"Vaduz"},
        {"index":"466", "value":"Vatican"},
        {"index":"467", "value":"Vienna"},
        {"index":"468", "value":"Vilnius"},
        {"index":"469", "value":"Volgograd"},
        {"index":"470", "value":"Warsaw"},
        {"index":"471", "value":"Zagreb"},
        {"index":"472", "value":"Zaporozhye"},
        {"index":"473", "value":"Zurich"}
      ]
    },
    {
      'num':9,
      'main':'Indian',
      'sub': [
        {"index":"474", "value":"Antananarivo"},
        {"index":"475", "value":"Chagos"},
        {"index":"476", "value":"Christmas"},
        {"index":"477", "value":"Cocos"},
        {"index":"478", "value":"Comoro"},
        {"index":"479", "value":"Kerguelen"},
        {"index":"480", "value":"Mahe"},
        {"index":"481", "value":"Maldives"},
        {"index":"482", "value":"Mauritius"},
        {"index":"483", "value":"Mayotte"},
        {"index":"484", "value":"Reunion"}
      ]
    },
    {
      'num':10,
      'main':'Pacific',
      'sub': [
        {"index":"485", "value":"Apia"},
        {"index":"486", "value":"Auckland"},
        {"index":"487", "value":"Chatham"},
        {"index":"488", "value":"Chuuk"},
        {"index":"489", "value":"Easter"},
        {"index":"490", "value":"Efate"},
        {"index":"491", "value":"Enderbury"},
        {"index":"492", "value":"Fakaofo"},
        {"index":"493", "value":"Fiji"},
        {"index":"494", "value":"Funafuti"},
        {"index":"495", "value":"Galapagos"},
        {"index":"496", "value":"Gambier"},
        {"index":"497", "value":"Guadalcanal"},
        {"index":"498", "value":"Guam"},
        {"index":"499", "value":"Honolulu"},
        {"index":"500", "value":"Johnston"},
        {"index":"501", "value":"Kiritimati"},
        {"index":"502", "value":"Kosrae"},
        {"index":"503", "value":"Kwajalein"},
        {"index":"504", "value":"Majuro"},
        {"index":"505", "value":"Marquesas"},
        {"index":"506", "value":"Midway"},
        {"index":"507", "value":"Nauru"},
        {"index":"508", "value":"Niue"},
        {"index":"509", "value":"Norfolk"},
        {"index":"510", "value":"Noumea"},
        {"index":"511", "value":"Pago_Pago"},
        {"index":"512", "value":"Palau"},
        {"index":"513", "value":"Pitcairn"},
        {"index":"514", "value":"Pohnpei"},
        {"index":"515", "value":"Ponape"},
        {"index":"516", "value":"Port_Moresby"},
        {"index":"517", "value":"Rarotonga"},
        {"index":"518", "value":"Saipan"},
        {"index":"519", "value":"Samoa"},
        {"index":"520", "value":"Tahiti"},
        {"index":"521", "value":"Tarawa"},
        {"index":"522", "value":"Tongatapu"},
        {"index":"523", "value":"Truk"},
        {"index":"524", "value":"Wake"},
        {"index":"525", "value":"Wallis"},
        {"index":"526", "value":"Yap"}
      ]
    }];
    


    //언어 설정을 위해 만든 영역.
    $scope.initLanguage = function() {
      $scope.language = Nf_Api.getCookie('Language');
    };

    $scope.ChangeLanguage = function() {
      Nf_Api.setCookie('Language',$scope.language, 10000);
      //$scope.setLanguage();
      location.reload();
    };
});