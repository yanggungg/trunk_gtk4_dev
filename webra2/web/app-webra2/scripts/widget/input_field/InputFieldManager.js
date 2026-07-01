'use strict';
// TODO. 
// 나중에 위젯과 서비스를 분리 해야함.
angular.module('InputFieldManager.service', [])
  .factory('TextInputField', [
                          '$rootScope',
    function ( $rootScope ) {
    var _module = {};
    
    _module.init = function(){
      //  
    };

    return _module;
  }]);


var InputFieldModule = angular.module('InputFieldManager.directive', []);

InputFieldModule.controller('InputFieldController', ['$scope','TextInputField', function($scope, TextInputField){


}]);


  var Template_make = function(type, ModelName, label, name, min, max) {
    // type : input field type
    // ModelName : ng-model name
    // label : label String
    // name : input tag name
    // min : input field minimum value
    // max : input field maximum value
    
    var tmp = "";

    // normal text field
    if(type == "text") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      
      if(name != undefined) {
        tmp += "<input type='text' class='form-control' name='" + name + "' ng-model='" + ModelName + "' maxlength='" + max + "' required/>";
        tmp += "<span ng-show='mainForm." + name + ".$error.required' >" + label + " field is empty.</span>";
      } else {
        tmp += "<input type='text' ng-model='" + ModelName + "' maxlength='" + max + "'/>";
      }
      tmp += "</div>";
      tmp += "</div>";
    }

    // ip address field
    if(type == "ip") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      
      tmp += "<input type='text' class='form-control' name='" + name + "' ng-model='" 
              + ModelName + 
              "' ng-pattern='/^(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$/' required/>";
      tmp += "<span ng-show='mainForm." + name + ".$error.required'>" + label + " field is empty.</span>";
      tmp += "<span ng-show='mainForm." + name + ".$error.pattern'>" + label + " - Invalid IP address</span>";
      // tmp += "value : {{ mainForm." + name + ".$error }} "
      tmp += "</div>";
      tmp += "</div>";
    }

    // user name field
    if(type == "username") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      
      tmp += "<input type='text' class='form-control' name='" + name + "' ng-model='" 
              + ModelName + 
              "' ng-pattern='/^[a-zA-Z0-9]*$/' maxlength='" + max + "' required/>";
      tmp += "<span ng-show='mainForm." + name + ".$error.required'>" + label + " field is empty.</span>";
      tmp += "<span ng-show='mainForm." + name + ".$error.pattern'>" + label + " - Invalid ID</span>";
      // tmp += "value : {{ mainForm." + name + ".$error }} "
      tmp += "</div>";
      tmp += "</div>";
    }

    // user password field
    if(type == "userpass") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      
      tmp += "<input type='password' class='form-control' name='" + name + "' ng-model='" 
              + ModelName + // \[\]\' 빠짐. 
              "' ng-pattern='/^[a-zA-Z0-9\#\+\\\|\:\`\/\?\s\~\,\!\@\$\%\^\&\"\*\(\)\<\>\-\_\{\}\;\=\.]*$/i' maxlength='" + max + "' required/>";
      tmp += "<span ng-show='mainForm." + name + ".$error.required'>" + label + " field is empty.</span>";
      tmp += "<span ng-show='mainForm." + name + ".$error.pattern'>" + label + " - Invalid Password</span>";
      // tmp += "value : {{ mainForm." + name + ".$error }} "
      tmp += "</div>";
      tmp += "</div>";
    }

    // smtp name field
    if(type == "smtpname") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      
      tmp += "<input type='text' class='form-control' name='" + name + "' ng-model='" 
              + ModelName + 
              "' ng-pattern='/^[a-zA-Z0-9._-][a-zA-Z0-9._-]*$/i' maxlength='" + max + "' required/>";
      tmp += "<span ng-show='mainForm." + name + ".$error.required'>" + label + " field is empty.</span>";
      tmp += "<span ng-show='mainForm." + name + ".$error.pattern'>" + label + " - Invalid SMTP name</span>";
      // tmp += "value : {{ mainForm." + name + ".$error }} "
      tmp += "</div>";
      tmp += "</div>";
    }

    // system name field
    if(type == "systemname") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'><translate>" + label + "</translate></label>";
      tmp += "<div class='controls'>";
      
      tmp += "<input type='text' class='form-control' name='" + name + "' ng-model='" 
              + ModelName + 
              "' ng-pattern='/^[a-zA-Z0-9\s\:\!\-\_\.\/\@\#\$\^\*\(\)\+]*$/i' maxlength='" + max + "' required/>";
      

      tmp += "<span ng-show='mainForm." + name + ".$error.required'><translate>" + label + "</translate> field is empty.</span>";
      tmp += "<span ng-show='mainForm." + name + ".$error.pattern'>Invalid <translate>" + label + "</translate> </span>";
      // tmp += "value : {{ mainForm." + name + ".$error }} "
      tmp += "</div>";
      tmp += "</div>";
    }

    // integer text field 
    if(type == "number") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      tmp += "<input type='number' class='form-control' name='" + name + "' ng-model='" + ModelName + "' min='" + min + "' max='" + max + "' integer required/>";
      tmp += "<span ng-show='mainForm." + name + ".$error.max'>" + label + " number must be large than " + max + ".</span>";
      tmp += "<span ng-show='mainForm." + name + ".$error.min'>" + label + " number must be less than " + min + ".</span>";
      tmp += "<span ng-show='mainForm." + name + ".$error.required'>" + label + " number must be " + min + " or large than " + max + ".</span>";
      tmp += "</div>";
      tmp += "</div>";
    }

    // checkbox field (boolean)
    if(type == "checkbox") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      tmp += "<input type='checkbox' ng-model='" + ModelName + "' ng-checked='" + ModelName + "' boolean/>";
      tmp += "</div>";
      tmp += "</div>";
    }

    // e-mail field
    if(type == "email") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      tmp += "<input type='email' class='form-control' name='" + name + "' ng-model='" + ModelName + "' min='" + min + "' max='" + max + "' required/>";
      tmp += "<span ng-show='mainForm." + name + ".$error.required'>Email field is empty.</span>";
      tmp += "<span ng-show='mainForm." + name + ".$error.email'>Invalid email address.</span>";
      tmp += "</div>";
      tmp += "</div>";
    }

    // TODO
    // radio input 인데 아직 미완성
    if(type == "radio") {
      tmp += "<div class='control-group'>";
      tmp += "<label class='control-label'>" + label + "</label>";
      tmp += "<div class='controls'>";
      tmp += "<label>";
      tmp += "<input type='radio' name='test1' value='0' ng-model='" + ModelName + "' integer/>";
      tmp +=  label + "</label>";
      tmp += "<label>";
      tmp += "<input type='radio' name='test1' value='1' ng-model='" + ModelName + "' integer/>";
      tmp +=  label + "</label>";
      tmp += "</div>";
      tmp += "</div>";
    }

    return tmp;
  }

  InputFieldModule.directive('inputField', function($compile, TextInputField){
    return {
      
      restrict: 'A', // E = Element, A = Attribute, C = Class, M = Comment
      controller : 'InputFieldController',
      transclude : true,
      
      link: function($scope, iElm, iAttrs, controller) {

        // $scope = setFunction($scope);
        iElm.html(Template_make(iAttrs.type, iAttrs.ngmodel, 
                  iAttrs.label, iAttrs.ngname, iAttrs.min, iAttrs.max));

        $compile(iElm.contents())($scope);
        
      }
    };
  });

  angular.module('InputFieldManager.filter', []);

  angular.module('InputFieldManager',
                  ['InputFieldManager.service',
                  'InputFieldManager.directive',
                  'InputFieldManager.filter'])
  .run(function (TextInputField) {
    TextInputField.init();
  });

