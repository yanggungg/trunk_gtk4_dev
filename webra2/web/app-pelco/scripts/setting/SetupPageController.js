'use strict';

angular.module('setup.page', [/*'setup.service',*/ 'http.service'])
  .controller('SetupPageCtrl', function ($scope, HttpService,  Get_db, Set_db, Modal_window) {
    // webraApp.ip 는 ip를 db에서 받아와 형변환을 해주기 위해 추가한 모듈 IpService는 컨트롤러

    //$scope.setupService = SetupService;
    //SetupService.init($scope);
    var db;

    var tmpstr = new Array();

    $scope.init = function(action) {
      console.log('SetupPageCtrl - init');
      if (!$scope.action) {
        $scope.action = action;
        console.log($scope.action);
      }
      // 이건 모델에 들어가야 함.
      $scope.urlRoot = '';
      $scope.data = {};


      // TODO: 페이지 블록
      $scope.data = HttpService.get($scope.action.get)
        .then($scope.handleLoadDataSuccess, $scope.handleLoadDataError);
      //HttpService.put('!', $scope.data, null);
      // 여기까지 모델로.
      
    };

    $scope.handleLoadDataSuccess = function(httpReturn) {
      console.log('SetupPageCtrl - success get data');
      console.log(httpReturn.data);
      if(!$scope.action.db )
        Modal_window.hide("loading");



      $scope.data = httpReturn.data;
      
      // cgi에서 data를 수신하면 db 모듈에 전달하여 $scope.data 안에 원하는 구조로 다시 그려준다.
      // linker는 ng-model 이름과 같은 이름을 찾아 value를 넣어준다.
      // input의 attribute중 db를 추가하여 실제 사용하는 db를 그려주게 된다. 선언하지 않았으면 진행하지 않는다.
      if($scope.action.db){
        $scope.data = Get_db.db($scope.data, $scope.action.db);
        Get_db.linker($scope.action.db);
        console.log("get! data");
        console.log($scope.data);
      }
      
      Modal_window.hide("loading");
      // 페이지 블록 해제
    };

    $scope.handleLoadDataError = function(httpReturn) {
      console.log('SetupPageCtrl - error get data');
      // 다시 init call. 몇번 (약 3번?) 재시도 후에도 에러나면 사용자에게 알림.
    };




    // 여기까지 setupService로 기본적인 method inject.
    // 모델 안에서 httpService로 data 불러옴. 여기의 http.service는 모델에 넣고 여기엔 모델을 인젝션.

    // 모델용 service를 만들어야 할까?
    // revert와 checkChange 등은 모델안에 있는게 맞고.
    // fetch & save 된 데이터를 scope에 넣는것도 모델.
    // 말로만 모델이지 모델역할하는 controller인듯.
  }).directive('integer', function(){
    return {
        require: 'ngModel',
        link: function(scope, ele, attr, ctrl){
            
            ctrl.$parsers.unshift(function(viewValue){
              console.log(scope);
              console.log(viewValue);

              if(viewValue == true) return 1;
              if(viewValue == false) return 0;

                return parseInt(viewValue);
            });
        }
    };

  }).directive('boolean', function(){
    return {
        require: 'ngModel',
        link: function(scope, ele, attr, ctrl){
            ctrl.$parsers.unshift(function(viewValue){
              console.log(scope);
              console.log(viewValue);
              if(viewValue == true || viewValue == 1)
                return true;
              if(viewValue == false || viewValue == 0)
                return false;
            });
        }
    };

  }).directive('string', function(){
    return {
        require: 'ngModel',
        link: function(scope, ele, attr, ctrl){
            ctrl.$parsers.unshift(function(viewValue){
              return viewValue.toString();
            });
        }
    };

  });

  // .directive('myMaxlength', function() {
  //   return {
  //     require: 'ngModel',
  //     link: function (scope, element, attrs, ngModelCtrl) {
  //       var maxlength = Number(attrs.myMaxlength);
  //       function fromUser(text) {
  //           var text_langth = getUTF8Length(text);

  //           if (text_langth > maxlength) {

  //             var transformedInput = substr_utf8_bytes(text, 0, maxlength);
  //             ngModelCtrl.$setViewValue(transformedInput);
  //             ngModelCtrl.$render();

  //             return transformedInput;
  //           } 
  //           return text;
  //       }
  //       ngModelCtrl.$parsers.push(fromUser);
  //     }
  //   }; 
  // });

  // var getUTF8Length = function(string) {
  //   var utf8length = 0;
  //   for (var n = 0; n < string.length; n++) {
  //       var c = string.charCodeAt(n);
  //       if (c < 128) {
  //           utf8length++;
  //       }
  //       else if((c > 127) && (c < 2048)) {
  //           utf8length = utf8length+2;
  //       }
  //       else {
  //           utf8length = utf8length+3;
  //       }
  //   }
  //   return utf8length;
  // }

  // var encode_utf8 = function(s)
  // {
  //   return unescape(encodeURIComponent(s));
  // }

  // var substr_utf8_bytes = function(str, startInBytes, lengthInBytes) {
  //     var resultStr = '';
  //     var startInChars = 0;
  //     var bytePos;
  //     var end;
  //     var ch;

  //     for (bytePos = 0; bytePos < startInBytes; startInChars++) {

  //         ch = str.charCodeAt(startInChars);
  //         bytePos += (ch < 128) ? 1 : encode_utf8(str[startInChars]).length;
  //     }
  //     end = startInChars + lengthInBytes - 1;

  //     for (var n = startInChars; startInChars <= end; n++) {
  //         ch = str.charCodeAt(n);
  //         end -= (ch < 128) ? 1 : encode_utf8(str[n]).length;

  //         resultStr += str[n];
  //     }

  //     return resultStr;
  // }

  // 내일 할일.
  /*
    파일 정리.
    Apply에 이벤트 연결
    cancel에 이벤트 연결.
    unload에 이벤트 연결.

    아이디어. 편법으로 parent $scope에 고유한 변수를 만들어놓고,
    child에서 init할때 그 변수에 자기 $scope를 id와 같이 등록하기.
    또, 예전 바퀴에서 그 scope로 바로 접근 할 수 있도록, (이번에는 디버깅만을 위해서,)
    rootscope에 해당 컨트롤러의 scope를 접근 할 수 있도록 연결 해놓기,
    사용하지 말라고 강조 합시다.


    이벤트 브로드케스팅 & 이벤트 핸들러쪽 add & delete(없어도 될듯 delete는)
    시리얼라이즈 이런거 없음. fcgi(?) 와의 통신은 json으로 한다.
    시리얼라이즈로.. 해도 상관 없지만.

    모델쪽 코드 작성.
    위에 있는 모델쪽 코드나
    checkchange라던지
    afterload, beforesave, aftersave 등. 준비하기.

    페이지 불러올때 로딩 될때까지 페이지 블록하기.

    저장할때 페이지 블록하고, 테스트로 모달 띄워보기.


    기타 남은일?
    다국어처리.
    http 처리 하는 부분 완성해야지?
    코드에 주석 처리 전부 다 하기.
    jsdoc 처리.
    gruntfile 정리.
    yo scaffold sub compiler 작성?

    인터넷에서 본 계정 처리,
    login 화면 처리.+-
    간단한 페이지들 만들어진것 연결해보기.. 하지만 fcgi 네이밍 이 끝나기 전에 하면 일 두번할지도.
    쿠키관련 서비스 만들기
    scm 관련 서비스 만들기.
    infojs....... shit
    player관련 서비스 만들기.
    디렉티브는 언제 사용해야 할 것인가 고민. - 아마 복잡한 페이지들? 텝 이런것. ㅋㅋ이나 위젯들 ㅋㅋ
    슬라이더가 병신이더라. 없네... 대체할것 찾기.
    기존 바퀴의 모듈들 가져오기. angular가 좋아서 가져올 것은 많이 없을 듯 하다.

    또 뭐가 있을까?... 

    이번엔 쉬운 페이지는 가장 먼저 만들어서 예전 같은 일이 없도록.. UI가 달라서 그럴일은 없을테지만.
    페이지의 구성요소까지 json으로 만들어서 올려준다? 는 됐고,
    client파트의 구성요소는 전부 다 구현 해놓는걸 기본으로 host에서 올라오는 데이터 (enable/disable, hide/show) 를 기반으로 

  */


