var authCheck;

var AuthCheck = function(data, skip) {
    this.isinit = false;
    
    if( data ) {
        this.reset(data, skip);
    }
};

AuthCheck.prototype = {
    setupman: '',
    remoteman: '',
    recsetman: '',
    setupusr: '',
    remoteusr: '',
    recsetusr: '',
    
    login_user: '',
    login_group: '',
    
    _makeDialog: function(contents, before, after) {
      var div;
      div =  $("<div>").prop("id", "zpopup")
        .addClass("zpopup")
        .html(contents)
        .appendTo($("body"));
      
      div.dialog({
        modal: true,
        open: function(evt, ui) {
          before.call();
        },
        close: function(evt, ui) {
          after.call();
        }
      });
      
      btn = [{text: langArray["LTXT_OK"], click:function() { $(this).dialog("close");}}]
      div.dialog("option","buttons",btn);
    },
    checkPwExpired: function(before, after) {
      if( !this.isinit  ) {
        return false;
      }

      if( parseInt(this.pw_expired) == 0 ) {
        var no_pw_expire = getCookie("no_pw_expire");

        if( no_pw_expire != "1" ) {
          var content = "<p>" + langArray['LTXT_USER_PW_EXPIRED'] + "</p>";
          content += "<label><input type='checkbox' id='no_pw_expire' value='1'/>" + langArray['LTXT_USER_PW_DONT_SHOW'] + "</label>";
          this._makeDialog(content, 
            function() {
              if ( typeof before == 'function' ) {
                before.call();
              }
            }, 
            function() {
              if( $("#no_pw_expire:checked").val() == "1" ) {
                setCookie("no_pw_expire", "1", 1);
              }

              if ( typeof after == 'function' ) {
                after.call();
                $("#itxview").show();
              }
            }
          );
        }
      } else if( parseInt(this.pw_expired) > 0 ) {
        if ( typeof before == 'function' ) {
          beforeErr.call();
        }

        var no_pw_change = getCookie("no_pw_change");

        if( no_pw_change != "1" ) {
          var content = sprintf(langArray['LTXT_USER_PW_NEED_CHANGE'], this.pw_expired);
          content += "<label><input type='checkbox' id='no_pw_change' value='1'/>" + langArray['LTXT_USER_PW_DONT_SHOW'] + "</label>";
          this._makeDialog(content, 
            function() {
              if ( typeof before == 'function' ) {
                before.call();
                $("#itxview").hide();
              }
            }, 
            function() {
              if( $("#no_pw_change:checked").val() == "1" ) {
                setCookie("no_pw_change", "1", 1);
              }
              if ( typeof after == 'function' ) {
                after.call();
                $("#itxview").show();
              }
            }
          );
        }
      }

    },
    reset: function(data, skipexpire, before, after) {
        this.setupman = data['setupman'];
        this.remoteman = data['remoteman'];
        this.recsetman = data['recsetman'];
        this.setupusr = data['setupusr'];
        this.remoteusr = data['remoteusr'];
        this.recsetusr = data['recsetusr'];
        
        this.login_user = data['login_user'];
        this.login_group = data['login_group'];
        
        this.pw_expired = parseInt(data['pw_expired']);

        this.isinit = true;        

        if( typeof skipexpire == 'undefined' ) {
          this.checkPwExpired(before, after);
        }
    },
    grpVal : function() {
        if( this.login_group == 'ADMIN' ) {
            return 100;
        } else {
            if( this.login_group == 'MANAGER') {
                return 2;
            } else if( this.login_group == 'USER') {
                return 1;
            }
        }
        
        return 0;
    },
    check: function(type) {
        var ret = false;
        
        var setup;
        var remote;
        var recset;

        if( typeof type == 'undefined' ) {
            error('Group type is failed');
        }
        
        if( !this.isinit ) {
            return false;
        }        
        
        if( this.login_group == 'ADMIN' ) {
            return true;
        } else {
            if( this.login_group == 'MANAGER') {
                setup = this.setupman;
                remote = this.remoteman;
                recset = this.recsetman;
            } else if( this.login_group == 'USER') {
                setup = this.setupusr;
                remote = this.remoteusr;
                recset = this.recsetusr;
            }
        }
        
        if( type == 'setup' ) {
            if ( setup == '1') {
                ret = true;
            }
        } else if ( type == 'remote' ) {
            if ( remote == '1') {
                ret = true;
            }
        } else if ( type == 'recset' ) {
            if ( recset == '1') {
                ret = true;
            }
        } else {
            error('Group type is failed');
            history.back();
        }
        
        return ret;
    }
};
