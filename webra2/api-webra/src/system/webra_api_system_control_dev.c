#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"
#include "nf_keyctrl.h"

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_server_system_get_control_dev_func()
{
	gint protocol_cnt = 0;
  gint i = 0;

  protocol_cnt = nf_keyctrl_protocol_get_cnt();
  webra_return_uint("protocol_cnt", protocol_cnt);

  for(i=0; i<protocol_cnt; i++)
  {
    webra_return_string("protocol_name/%d", webra_db_get_string("sys.info.keyctrl.K%d.name", i), i);
  }

  webra_return_uint("systemid", webra_db_get_uint("sys.ctrl.addr"));
  webra_return_uint("protocol", webra_db_get_uint("sys.ctrl.protocol"));
  webra_return_uint("baudrate", webra_db_get_uint("sys.ctrl.baud"));

#if defined(__SUPPORT_POS__)
  webra_return_uint("posenable", webra_db_get_uint("sys.pos.enable"));
#else
  webra_return_uint("posenable", 100);
#endif

  webra_return_uint("rmcID", webra_db_get_uint("sys.ctrl.rmcID"));

  /*if( strcmp( webra_db_get_string("sys.info.vendor"), "S1" ) == 0 )
  {
    webra_return_boolean("secom_dual/act", webra_db_get_boolean("sys.secom_dual.act"));
    webra_return_uint("secom_dual/ipaddr", htonl((unsigned long)webra_db_get_uint("sys.secom_dual.ipaddr"));
    webra_return_uint("secom_dual/port", webra_db_get_uint("sys.secom_dual.port"));
  }*/

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////
  WEBRA_HOST_RETURN_CODE
webra_api_server_system_set_control_dev_func()
{
  gint protocol_cnt = 0;
  gint i = 0;
  gint posenable = 0;

#if defined(__SUPPORT_POS__)
  posenable = nf_sysdb_get_uint("sys.pos.enable");

  if(posenable == 1)
  {

  }
  else
  {
    webra_db_set_uint("sys.ctrl.addr", webra_param_uint("systemid"));
    webra_db_set_uint("sys.ctrl.protocol", webra_param_uint("protocol"));
    webra_db_set_uint("sys.ctrl.baud", webra_param_uint("baudrate"));
  }
#else
  posenable = 100;

  webra_db_set_uint("sys.ctrl.addr", webra_param_uint("systemid"));
  webra_db_set_uint("sys.ctrl.protocol", webra_param_uint("protocol"));
  webra_db_set_uint("sys.ctrl.baud", webra_param_uint("baudrate"));

#endif  

  webra_db_set_uint("sys.ctrl.rmcID", webra_param_uint("rmcID"));

  /*if( strcmp( webra_db_get_string("sys.info.vendor"), "S1" ) == 0 )
  {
    webra_db_set_boolean("sys.secom_dual.act", webra_param_boolean("secom_dual/act"));
    webra_db_set_uint("sys.secom_dual.ipaddr", ipStringToUint(webra_param_uint("secom_dual/ipaddr")));
    webra_db_set_uint("sys.secom_dual.port", webra_param_uint("secom_dual/port"));
  }*/

  return TRUE;
}

////////////////////////////////////////////////////////////////////////////////