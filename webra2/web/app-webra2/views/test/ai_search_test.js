var log_count = 0;

function encode_to_array(encode) {
    var sn = '&'; 
    var se = '='; 
    var partdata;
    var retdata = Array();
    var data;

    if (encode == null) {
        return null;
    }    

    if ( (encode.indexOf(sn) < 0) || (encode.indexOf(se) < 0) ) {
        return null;
    }    

    partdata = encode.split(sn);

    for (var i=0, len=partdata.length; i < len; i++) {
        data = partdata[i].split(se);
        //data[1] = URLDecode(data[1]);
        //data[1] = decodeURI(data[1]);
        data[1] = decodeURIComponent(data[1]);
        retdata[data[0]] = data[1];
    }
    
    return retdata;
}

function search_event_list() {
  var query_data = "action=get_search.search&menu=event.list";
  $.ajax({
    type: "POST",
    url: "/cgi-bin/webra_fcgi.fcgi",
    async: false,
    data: query_data,
    success: function(response) {
      var response_arr = encode_to_array(response);
      $("#event_list_type").val(response_arr["search_event_list"]);
    },
    fail: function(response) {
      alert(errReceive)
    }
  });
}

function search_ai() {

  for(var i = 0; i < log_count; i++) {
    $('#tbl_search_result > tbody:last > tr:last').remove();
  }
  
  var chmask = $("#input_chmask").val();
  var logid = $("#input_logid").val();
  var start_time = $("#input_start_time").val();
  var end_time = $("#input_end_time").val();
  var keyword = $("#input_keyword").val();
  var search_type = $("#input_search_type").val();
  var filter_type = $("#input_filter_type").val();
  var sorting = $("#input_sorting").val();

  var query_data = "action=get_search&menu=search.searchbyai&ch_mask=" + chmask;
  query_data = query_data + "&search_logid=" + logid;
  query_data = query_data + "&start_time=" + start_time;
  query_data = query_data + "&end_time=" + end_time;
  query_data = query_data + "&logsort=" + sorting;
  query_data = query_data + "&search_keyword=" + keyword;
  query_data = query_data + "&search_type=" + search_type;
  query_data = query_data + "&filter_type=" + filter_type;
  
  $.ajax({
    type: "POST",
    url: "/cgi-bin/webra_fcgi.fcgi",
    async: false,
    data: query_data,
    success: function(response) {
      result_viewing(response);
    },
    fail: function(response) {
      alert(errReceive)
    }
  });
}

function result_viewing(response) {
  var response_arr = encode_to_array(response);


  if(response_arr["log_count"] == 0) {
    alert("Log count is 0!!!");
    return;
  }

  var table = document.getElementById("tbl_search_result");

//  $('#tbl_search_result > tbody:last').append('<tr><td> No. </td><td> ch </td><td> log id </td><td> data </td></tr>');

  for(var i = 0; i < response_arr["log_count"]; i++) {
    var encode_data = response_arr["encode_data"+i];
    var decode_data = atob(encode_data);
    $('#tbl_search_result > tbody:last').append('<tr><td>'+ (i+1)  + '</td><td>' + response_arr["log"+i+"_ch"] + '</td><td>' + response_arr["log"+i+"_id"] + '</td><td>' + decode_data +'</td></tr>');
  }

  log_count = response_arr["log_count"];

  alert("Success!!!");
}
