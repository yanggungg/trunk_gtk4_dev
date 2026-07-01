#ifndef __WEBRA_API_LIST_NETWORK_H__
#define __WEBRA_API_LIST_NETWORK_H__

////////////////////////////////////////////////////////////////////////////////
WEBRA_HOST_RETURN_CODE webra_api_network_ddns_status_func();
WEBRA_HOST_RETURN_CODE webra_api_network_unimo_checker_status_func();
WEBRA_HOST_RETURN_CODE webra_api_network_external_ip_func();
WEBRA_HOST_RETURN_CODE webra_api_server_network_email_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ipsetup_auto_port_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ipsetup_confirm_conflict_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ipsetup_remove_port_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ipsetup_crash_port_check_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ipsetup_renew_ip_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ipsetup_update_ip_func();
WEBRA_HOST_RETURN_CODE webra_api_server_network_get_ipsetup_func();
WEBRA_HOST_RETURN_CODE webra_api_server_network_set_ipv6_func();
WEBRA_HOST_RETURN_CODE webra_api_server_network_set_ipv4_func();
WEBRA_HOST_RETURN_CODE webra_api_server_network_set_lan2_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ddns_get_server_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ddns_reg_test_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ddns_connection_test_func();
WEBRA_HOST_RETURN_CODE webra_api_network_ddns_reg_func();
WEBRA_HOST_RETURN_CODE webra_api_network_unimo_manual_reg_func();
WEBRA_HOST_RETURN_CODE webra_api_network_security_ipfilter_func();
WEBRA_HOST_RETURN_CODE webra_api_network_connection_status_info_func();
WEBRA_HOST_RETURN_CODE webra_api_network_connection_status_info_refresh_func();
WEBRA_HOST_RETURN_CODE webra_api_network_set_agr_policy_func();
WEBRA_HOST_RETURN_CODE webra_api_network_rtsp_over_ws_check_and_reset_func();
WEBRA_HOST_RETURN_CODE webra_api_network_install_certification_func();
WEBRA_HOST_RETURN_CODE webra_api_network_delete_certification_func();
WEBRA_HOST_RETURN_CODE webra_api_network_get_certification_info_func();
WEBRA_HOST_RETURN_CODE webra_api_network_check_private_key_pass_func();
WEBRA_HOST_RETURN_CODE webra_api_network_delete_key_file_func();
WEBRA_HOST_RETURN_CODE webra_api_network_set_nac_func();
WEBRA_HOST_RETURN_CODE webra_api_network_cancel_nac_certification_func();
WEBRA_HOST_RETURN_CODE webra_api_network_delete_nac_certification_func();
WEBRA_HOST_RETURN_CODE webra_api_network_get_nac_certification_list_func();
WEBRA_HOST_RETURN_CODE webra_api_network_get_nac_certification_info_func();

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PARAM webra_api_network_ddns_status_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_unimo_checker_status_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_external_ip_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_network_email_param[] = {
  {"emailid",  WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 1, 64, WEBRA_VALID_NONE},
  {"emailpwd", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 1, 64, WEBRA_VALID_NONE},
  {"smtpsvr",  WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 1, 64, WEBRA_VALID_NONE},
  {"smtpport", WEBRA_PARAM_UINT,   WEBRA_NOT_OPTIONAL, 0, 9999, WEBRA_VALID_NONE},
  {"ssl",      WEBRA_PARAM_UINT ,WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"testmail", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 1, 64, WEBRA_VALID_NONE},
  {"from",     WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ipsetup_auto_port_param[] = {
  {"type", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 5, WEBRA_VALID_NONE},
  {"rtsp_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  {"web_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ipsetup_confirm_conflict_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ipsetup_remove_port_param[] = {
  {"type", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 5, WEBRA_VALID_NONE},
  {"rtsp_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  {"web_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ipsetup_crash_port_check_param[] = {
  // {"type", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 5, WEBRA_VALID_NONE},
  // {"rtsp_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  // {"web_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ipsetup_renew_ip_param[] = {
  // {"type", WEBRA_PARAM_INT, WEBRA_NOT_OPTIONAL, 0, 5, WEBRA_VALID_NONE},
  // {"rtsp_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  // {"web_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ipsetup_update_ip_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_network_get_ipsetup_param[] = {
  {NULL,}
};


WEBRA_API_PARAM webra_api_server_network_set_ipv6_param[] = {
  {"dns1",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"dns2",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"gateway",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"addr0",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"addr1",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"addr2",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"addr3",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},

  {"prefix_length0",  WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 128, WEBRA_VALID_NONE},
  {"prefix_length1",  WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 128, WEBRA_VALID_NONE},
  {"prefix_length2",  WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 128, WEBRA_VALID_NONE},
  {"prefix_length3",  WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 128, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_network_set_ipv4_param[] = {
  {"ipaddr",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"subnet",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"gateway",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"dns1",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"dns2",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_server_network_set_lan2_param[] = {
  {"dhcpsvr", WEBRA_PARAM_BOOLEAN, WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"ipaddr",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"pool_start",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {"pool_end",  WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 40, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ddns_get_server_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ddns_reg_test_param[] = {
  {"ddnssvr", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"hostname", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"username", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"passwd", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};
WEBRA_API_PARAM webra_api_network_ddns_connection_test_param[] = {
  {"ddnssvr", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"hostname", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"username", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"passwd", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_ddns_reg_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_unimo_manual_reg_param[] = {
  {"unimo_server", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"unimo_port", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 65535, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_security_ipfilter_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_connection_status_info_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_connection_status_info_refresh_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_set_agr_policy_param[] = {
  {"agr_policy", WEBRA_PARAM_BOOLEAN, WEBRA_NOT_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {NULL,}
};


WEBRA_API_PARAM webra_api_network_rtsp_over_ws_check_and_reset_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_install_certification_param[] = {
  {"type", WEBRA_PARAM_STRING, WEBRA_NOT_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"key_pass", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_delete_certification_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_get_certification_info_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_check_private_key_pass_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_delete_key_file_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_set_nac_param[] = {
  {"use", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 1, WEBRA_VALID_NONE},
  {"eap_type", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 6, WEBRA_VALID_NONE},
  {"eapol_ver", WEBRA_PARAM_UINT, WEBRA_IS_OPTIONAL, 0, 4, WEBRA_VALID_NONE},
  {"id", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 64, WEBRA_VALID_NONE},
  {"pw", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 128, WEBRA_VALID_NONE},
  {"anonymous", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 128, WEBRA_VALID_NONE},
  {"inner_auth", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 128, WEBRA_VALID_NONE},
  {"prikey_pw", WEBRA_PARAM_STRING, WEBRA_IS_OPTIONAL, 0, 128, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_cancel_nac_certification_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_delete_nac_certification_param[] = {
  {"type", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 4, WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_get_nac_certification_list_param[] = {
  {NULL,}
};

WEBRA_API_PARAM webra_api_network_get_nac_certification_info_param[] = {
  {"type", WEBRA_PARAM_UINT, WEBRA_NOT_OPTIONAL, 0, 4, WEBRA_VALID_NONE},
  {NULL,}
};

////////////////////////////////////////////////////////////////////////////////
WEBRA_API_PROC webra_api_network_ddns_status_proc = {
  webra_api_network_ddns_status_param,
  &webra_api_network_ddns_status_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER | WEBRA_GROUP_USER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_unimo_checker_status_proc = {
  webra_api_network_unimo_checker_status_param,
  &webra_api_network_unimo_checker_status_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER | WEBRA_GROUP_USER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_external_ip_proc = {
  webra_api_network_external_ip_param,
  &webra_api_network_external_ip_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER | WEBRA_GROUP_USER,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_server_network_email_proc = {
  webra_api_server_network_email_param,
  &webra_api_server_network_email_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_network_ipsetup_auto_port_proc = {
  webra_api_network_ipsetup_auto_port_param,
  &webra_api_network_ipsetup_auto_port_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_network_ipsetup_confirm_conflict_proc = {
  webra_api_network_ipsetup_confirm_conflict_param,
  &webra_api_network_ipsetup_confirm_conflict_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_network_ipsetup_remove_port_proc = {
  webra_api_network_ipsetup_remove_port_param,
  &webra_api_network_ipsetup_remove_port_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_network_ipsetup_crash_port_check_proc = {
  webra_api_network_ipsetup_crash_port_check_param,
  &webra_api_network_ipsetup_crash_port_check_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_network_ipsetup_renew_ip_proc = {
  webra_api_network_ipsetup_renew_ip_param,
  &webra_api_network_ipsetup_renew_ip_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_network_ipsetup_update_ip_proc = {
  webra_api_network_ipsetup_update_ip_param,
  &webra_api_network_ipsetup_update_ip_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};
WEBRA_API_PROC webra_api_server_network_get_ipsetup_proc = {
  webra_api_server_network_get_ipsetup_param,
  &webra_api_server_network_get_ipsetup_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_network_set_ipv6_proc = {
  webra_api_server_network_set_ipv6_param,
  &webra_api_server_network_set_ipv6_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_network_set_ipv4_proc = {
  webra_api_server_network_set_ipv4_param,
  &webra_api_server_network_set_ipv4_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_server_network_set_lan2_proc = {
  webra_api_server_network_set_lan2_param,
  &webra_api_server_network_set_lan2_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_ddns_get_server_proc = {
  webra_api_network_ddns_get_server_param,
  &webra_api_network_ddns_get_server_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_ddns_reg_test_proc = {
  webra_api_network_ddns_reg_test_param,
  &webra_api_network_ddns_reg_test_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_ddns_connection_test_proc = {
  webra_api_network_ddns_connection_test_param,
  &webra_api_network_ddns_connection_test_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_ddns_reg_proc = {
  webra_api_network_ddns_reg_param,
  &webra_api_network_ddns_reg_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_unimo_manual_reg_proc = {
  webra_api_network_unimo_manual_reg_param,
  &webra_api_network_unimo_manual_reg_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_security_ipfilter_proc = {
  webra_api_network_security_ipfilter_param,
  &webra_api_network_security_ipfilter_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};


WEBRA_API_PROC webra_api_network_connection_status_info_proc = {
  webra_api_network_connection_status_info_param,
  &webra_api_network_connection_status_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};


WEBRA_API_PROC webra_api_network_connection_status_info_refresh_proc = {
  webra_api_network_connection_status_info_refresh_param,
  &webra_api_network_connection_status_info_refresh_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_set_agr_policy_proc = {
  webra_api_network_set_agr_policy_param,
  &webra_api_network_set_agr_policy_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_install_certification_proc = {
  webra_api_network_install_certification_param,
  &webra_api_network_install_certification_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_delete_certification_proc = {
  webra_api_network_delete_certification_param,
  &webra_api_network_delete_certification_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_get_certification_info_proc = {
  webra_api_network_get_certification_info_param,
  &webra_api_network_get_certification_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_check_private_key_pass_proc = {
  webra_api_network_check_private_key_pass_param,
  &webra_api_network_check_private_key_pass_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_delete_key_file_proc = {
  webra_api_network_delete_key_file_param,
  &webra_api_network_delete_key_file_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_set_nac_proc = {
  webra_api_network_set_nac_param,
  &webra_api_network_set_nac_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_cancel_nac_certification_proc = {
  webra_api_network_cancel_nac_certification_param,
  &webra_api_network_cancel_nac_certification_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_delete_nac_certification_proc = {
  webra_api_network_delete_nac_certification_param,
  &webra_api_network_delete_nac_certification_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_get_nac_certification_list_proc = {
  webra_api_network_get_nac_certification_list_param,
  &webra_api_network_get_nac_certification_list_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_get_nac_certification_info_proc = {
  webra_api_network_get_nac_certification_info_param,
  &webra_api_network_get_nac_certification_info_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};

////////////////////////////////////////////////////////////////////////////////
/// webra_api_network_ftp.c
///
WEBRA_HOST_RETURN_CODE webra_api_network_ftp_connection_test();

WEBRA_API_PARAM webra_api_network_ftp_connection_test_param[] = {
  {"host",  WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL, 0, 256,   WEBRA_VALID_NONE},
  {"port",      WEBRA_PARAM_INT,      WEBRA_NOT_OPTIONAL, 0, 65536, WEBRA_VALID_NONE},
  {"username",  WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL, 0, 64,    WEBRA_VALID_NONE},
  {"passwd",    WEBRA_PARAM_STRING,   WEBRA_NOT_OPTIONAL, 0, 32,    WEBRA_VALID_NONE},
  {NULL,}
};

WEBRA_API_PROC webra_api_network_ftp_connection_test_proc = {
  webra_api_network_ftp_connection_test_param,
  &webra_api_network_ftp_connection_test,
  WEBRA_DONT_SAVE_DB,
  WEBRA_AUTH_NONE
};

WEBRA_API_PROC webra_api_network_rtsp_over_ws_check_and_reset_proc = {
  webra_api_network_rtsp_over_ws_check_and_reset_param,
  &webra_api_network_rtsp_over_ws_check_and_reset_func,
  WEBRA_DONT_SAVE_DB,
  WEBRA_GROUP_ADMIN | WEBRA_GROUP_MANAGER,
  WEBRA_AUTH_NONE
};
////////////////////////////////////////////////////////////////////////////////

#endif // __WEBRA_API_LIST_NETWORK_H__
