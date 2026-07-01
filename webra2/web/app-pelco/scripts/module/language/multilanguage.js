/**************************************************************************
	2014.03 - Seongjae
	
**************************************************************************/
'use strict';

angular.module('webraApp.language',['webraApp.ip'])
  .factory('multiLanguage', function (IpService, HttpService, Nf_Api) {
	var multiLanguage = {};

	var langlist = {
		"en" : "english",
		"ar" : "arabic",
		"zh" : "chinese(t)",
		"fr" : "french",
		"de" : "german",
		"it" : "italian",
		"pt" : "portuguese",
		"ru" : "russian",
		"ko" : "korean",
		"es" : "spanish",
		"tr" : "turkish"
	};

	var checkBrowserLang = function() {
		var type = navigator.appName;
	  if (type == "Netscape")
      var Browser_lang = navigator.language;
    else
      var Browser_lang = navigator.userLanguage;
	  
	  Browser_lang = Browser_lang.substr(0, 2);

	  console.log("Browser language - " + Browser_lang);
	  return Browser_lang;
	};

	multiLanguage.getLanguage = function() {
		var Lang;
		//var GetLang = Nf_Api.getCookie('Language');
		
		var GetLang = checkBrowserLang();

    // console.log(GetLang);
		if(GetLang == undefined || GetLang == "" || langlist[GetLang] == undefined){
			GetLang = 'en';

      //Nf_Api.setCookie('Language',langlist[GetLang], 10000);
		}
		var jsonurl = '/language/' + langlist[GetLang] + '/languageData.json';
		// console.log(jsonurl);
		$.ajax({
				url: jsonurl,
				async: false,
				dataType: "text",
				success: function (data) {
					// console.log(data);
					
					// JSON으로 원래 된건데 왜이런건지
					var json = $.parseJSON(data);
					Lang = json;
				},error: function(data) {
					console.log("error");
				}
			});

		return Lang;
	};


	return multiLanguage;
  });
