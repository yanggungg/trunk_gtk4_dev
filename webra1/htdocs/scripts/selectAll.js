/**
          {
            "act_all": {
              "type": "select",
              "recv": [
                "act1",
                "act2",
                "act3",
                "act4"
            ]},
            "detect_all": {
              "type": "select",
              "recv": [
                "detect1",
                "detect2",
                "detect3",
                "detect4"
            ]},
          });
 **/

var selectAll = function() {
  var gobj;
  var me;

  function setval(elm, type, obj) {
    if( $(elm).prop("disabled") ) {
      return;
    }

    var v;

    switch( type ) {
      case 'select':
        v = $(obj).val();
        $(elm).val(v);
        break;
      case 'check':
        v = $(obj).prop('checked');
        $(elm).prop('checked', v);
        break;
      case 'multi':
        v = $(obj).parent().find("select").val();
        $(elm).val(v);
        $(elm).multiselect("refresh");
        break;
      default:
        break;
    }
  }

  function register(obj) {
    if( obj == undefined ||
        typeof obj != "object" ) {
      console && console.error("Argument is not ok!");
      return;
    };

    me = this;
    gobj = obj;

    for( id in obj ) {
      var set = obj[id];

      ////////////////////////////////
      /////// Initialize /////////////
      try {
        switch (set.type) {
          case "multi":
            break;
          case "select":
            $("<option value='NN'>-----</option>")
              .prependTo($("#"+id))
              .prop("selected", true);
            $('#' + id).val('NN');
            break;
          case "check":
            break;
          default:
            break;
        }

        ///////////////////////////
        ///// Event Occurs ////////
        switch (set.type) {
          case "multi":
            $("#"+id).parent().delegate("button", "blur", function(e) {
              var eid = $(this).parent().find('select').attr('id');
              var type = gobj[eid].type;
              var recv = gobj[eid].recv;

              if( $.isArray(recv) ) {
                // if receiver is array
                for( r in recv ) {
                  if( !$("#" + recv[r]).prop("disabled") ) {
                    me.setval("#"+recv[r], type, this);
                  }
                }
              } else if( typeof recv == 'object' ) {
                // if receiver is {} object
                for( var i=0, j=parseInt(recv["start"]) ; i < parseInt(recv["number"]) ; i++ , j++ ) {
                  me.setval("#"+recv["name"]+j, type, this);
                }
              }
            });
            break;
          default:
            $(document).delegate("#"+id, "change", function(e) {
              var eid = this.id;
              var type = gobj[eid].type;
              var recv = gobj[eid].recv;

              if( $.isArray(recv) ) {
                // if receiver is array
                for( r in recv ) {
                  if( !$("#" + recv[r]).prop("disabled") ) {
                    me.setval("#"+recv[r], type, this);
                  }
                }
              } else if( typeof recv == 'object' ) {
                // if receiver is {} object
                for( var i=0, j=parseInt(recv["start"]) ; i < parseInt(recv["number"]) ; i++ , j++ ) {
                  me.setval("#"+recv["name"]+j, type, this);
                }
              }
              for (var i in recv) {
                $('#' + recv[i]).change();
              }
            });
            break;
        }
      } catch (e) {
        console && console.error(e);
      }
    }
  }

  return {
    register: register,
    setval: setval
  };
}();

