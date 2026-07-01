#include "webra_host.h"
#include "webra_host_api.h"

#include "scm.h"

    WEBRA_HOST_RETURN_CODE
webra_api_server_system_get_license_func()
{
    NF_SYSDB_LICENSE_INFO lic_info;
    LicenseData license_data;
    CAM_PROFILE_T caminfo[WEBRA_FEATURE_CH];
    gchar buf[256] = {0, };
    guint license_cnt = 0, i = 0;
    gint ch = 0;

    memset(&license_data, 0x00, sizeof(LicenseData));
    memset(&caminfo, 0x00, (sizeof(CAM_PROFILE_T)*WEBRA_FEATURE_CH));

    for(ch = 0; ch < WEBRA_FEATURE_CH; ch++) {
        scm_get_cam_profile(ch, &caminfo[ch]);

        if(caminfo[ch].connected == TRUE) {
            webra_return_boolean("caminfo/%d/connected", caminfo[ch].connected, ch);

            memset(buf,0x00, sizeof(buf));
            snprintf(buf, sizeof(buf), "%s", caminfo[ch].model.name);
            webra_return_string("caminfo/%d/name", buf, ch);

            memset(buf, 0x00, sizeof(buf));
            snprintf(buf, sizeof(buf), "%02x:%02x:%02x:%02x:%02x:%02x", caminfo[ch].model.mac[0], caminfo[ch].model.mac[1],
                    caminfo[ch].model.mac[2], caminfo[ch].model.mac[3], caminfo[ch].model.mac[4], caminfo[ch].model.mac[5]);
            webra_return_string("caminfo/%d/mac", buf, ch);

            memset(buf, 0x00, sizeof(buf));
            snprintf(buf, sizeof(buf), "%s", caminfo[ch].model.swver);
            webra_return_string("caminfo/%d/swver", buf, ch);
        } else {
            webra_return_boolean("caminfo/%d/connected", caminfo[ch].connected, ch);
            webra_return_string("caminfo/%d/name", "N/A", ch);
            webra_return_string("caminfo/%d/mac", "N/A", ch);
            webra_return_string("caminfo/%d/swver", "N/A", ch);
        }
    }

    license_cnt = webra_db_get_uint("sys.lic.key_count");
    webra_return_uint("key_count", license_cnt);

    for(i = 0; i < license_cnt; i++) {
        memset(&lic_info, 0x00, sizeof(NF_SYSDB_LICENSE_INFO));
        memset(buf, 0x00, sizeof(buf));
        snprintf(buf, sizeof(buf), "sys.lic.L%d.key", i);
        webra_return_string("%d/license_key", webra_db_get_string(buf), i);
        scm_license_decoding_key(-1, webra_db_get_string(buf), &lic_info);
        
        if(scm_license_decoding_key(-1, webra_db_get_string(buf), &lic_info) == 0) {
            webra_return_string("%d/name", lic_info.name, i);

            memset(buf, 0x00, sizeof(buf));
            snprintf(buf, sizeof(buf), "sys.lic.L%d.acquired_date", i);
            webra_return_uint("%d/acquired_date", webra_db_get_uint(buf), i);

            memset(buf, 0x00, sizeof(buf));
            snprintf(buf, sizeof(buf), "sys.lic.L%d.expired_date", i);
            webra_return_uint("%d/expired_date", webra_db_get_uint(buf), i);
        }
    }

    return WEBRA_HOST_RETURN_SUCCESS;
} 

    WEBRA_HOST_RETURN_CODE
webra_api_server_system_set_license_func()
{
    gchar buf[256] = {0, };
    gchar lic_key[64] = {0, };
    guint i = 0, license_cnt = 0;
    guint db_license_cnt = webra_db_get_uint("sys.lic.key_count");
    
    /*
    memset(lic_key, 0x00, sizeof(lic_key));
    memset(buf, 0x00, sizeof(buf));

    
    // for(i = db_license_cnt; i < MAX_LICENSE_CNT; i++) {
        snprintf(lic_key, sizeof(lic_key), "%s", webra_param_string("license_key"));
        webra_db_set_string("sys.lic.L%d.key", lic_key, db_license_cnt);
    // }

    webra_db_set_uint("sys.lic.L%d.acquired_date", webra_param_uint("acquired_date"), db_license_cnt);
    webra_db_set_uint("sys.lic.L%d.expired_date", webra_param_uint("expired_date"), db_license_cnt);

    // license_cnt = webra_param_uint("key_count");
    webra_db_set_uint("sys.lic.key_count", webra_param_uint("key_count"));
    */

   license_cnt = webra_param_uint("key_count");
   webra_db_set_uint("sys.lic.key_count", license_cnt);
   for(i = 0; i < license_cnt; i++) {
        memset(lic_key, 0x00, sizeof(lic_key));
        snprintf(lic_key, sizeof(lic_key), "%s", webra_param_string("%d/license_key", i));
        webra_db_set_string("sys.lic.L%d.key", lic_key, i);

        webra_db_set_uint("sys.lic.L%d.acquired_date", webra_param_uint("%d/acquired_date", i), i);
        webra_db_set_uint("sys.lic.L%d.expired_date", webra_param_uint("%d/expired_date", i), i);
   }

    return WEBRA_HOST_RETURN_SUCCESS;
}

    WEBRA_HOST_RETURN_CODE
webra_api_server_system_get_cam_license_func()
{
    NF_SYSDB_LICENSE_INFO lic_info;
    LicenseData license_data[WEBRA_FEATURE_CH];
    guint ch = 0, license_cnt = 0, decoding_result = 0;

    memset(license_data, 0x00, (sizeof(LicenseData)*WEBRA_FEATURE_CH));

    for(ch = 0; ch < WEBRA_FEATURE_CH; ch++) {
        scm_license_get_cam_license(ch, &license_data[ch]);

        webra_return_uint("%d/key_count", license_data[ch].count, ch);

        for(license_cnt = 0; license_cnt < license_data[ch].count; license_cnt++) {
            memset(&lic_info, 0x00, sizeof(NF_SYSDB_LICENSE_INFO));
            decoding_result = scm_license_decoding_key(ch, license_data[ch].key_data[license_cnt].key, &lic_info);

            if(decoding_result == 0) {
                webra_return_string("%d/%d/name", lic_info.name,ch, license_cnt);
                webra_return_string("%d/%d/license_key", license_data[ch].key_data[license_cnt].key, ch, license_cnt);
                webra_return_uint("%d/%d/acquired_date", license_data[ch].key_data[license_cnt].acquired_date, ch, license_cnt);
                webra_return_uint("%d/%d/expired_date", license_data[ch].key_data[license_cnt].expired_date, ch, license_cnt);
            }

            webra_return_uint("decoding_result", decoding_result);
        }
    }

    return WEBRA_HOST_RETURN_SUCCESS;
}

    WEBRA_HOST_RETURN_CODE
webra_api_server_system_set_cam_license_func()
{
    LicenseData license_data[WEBRA_FEATURE_CH];
    guint ch = 0, license_cnt = 0;
    
    memset(license_data, 0x00, (sizeof(LicenseData)*WEBRA_FEATURE_CH));

    for(ch = 0; ch < WEBRA_FEATURE_CH; ch++) {
        license_data[ch].count = webra_param_uint("%d/key_count",ch);

        for(license_cnt = 0; license_cnt < license_data[ch].count; license_cnt++) {
            snprintf(license_data[ch].key_data[license_cnt].key,
                    sizeof(license_data[ch].key_data[license_cnt].key),
                    "%s",
                    webra_param_string("%d/%d/license_key", ch, license_cnt));
            license_data[ch].key_data[license_cnt].acquired_date = webra_param_uint("%d/%d/acquired_date", ch, license_cnt);
            license_data[ch].key_data[license_cnt].expired_date = webra_param_uint("%d/%d/expired_date", ch, license_cnt);
        }
        
        scm_license_set_cam_license(ch, &license_data[ch]);
    }

    return WEBRA_HOST_RETURN_SUCCESS;
}

// 0  ok
// -1 wrong format
// -2 wrong model 
// -3 wrong mac_address
// -4 null  param
// -5 wrong lic
    WEBRA_HOST_RETURN_CODE
webra_api_server_system_decoding_license_key_func()
{
    NF_SYSDB_LICENSE_INFO lic_info;
    NF_SYSDB_LICENSE_INFO test_info;
    NF_NETIF_GET_INFO ret_net_info;
    gchar license_key[64] = {0, };
    guint decoding_result = 0;
    gint ch = 0;
    GTimeVal timestamp;
    // gchar test_key[64] = {"PGUUA-F4HMT-EQ4W5-NQBW2-JYPRQ-4Q7KA"};

    memset(&lic_info, 0x00, sizeof(NF_SYSDB_LICENSE_INFO));
    // memset(&test_info, 0x00, sizeof(NF_SYSDB_LICENSE_INFO));
    memset(&ret_net_info, 0x00, sizeof(NF_NETIF_GET_INFO));
    memset(&timestamp, 0x00, sizeof(GTimeVal));
    memset(license_key, 0x00, sizeof(license_key));

    g_get_current_time(&timestamp);

    snprintf(license_key, sizeof(license_key), "%s", webra_param_string("license_key"));
    ch = webra_param_int("channel");

    decoding_result = scm_license_decoding_key(ch, license_key, &lic_info);
    // scm_license_decoding_key(test_key, &test_info);

    if(decoding_result == 0) {
        webra_return_string("name", lic_info.name);
        // webra_return_string("key", lic_info.key);
        webra_return_string("key", license_key);
        // webra_return_uint("param1", lic_info.param1);
        // webra_return_uint("param2", lic_info.param2);
        webra_return_long("acquired_date", timestamp.tv_sec);
    }
    
    webra_return_int("channel", ch);
    webra_return_uint("decoding_result", decoding_result);

    // webra_return_string("test_name", test_info.name);
    // webra_return_string("test_key", test_info.key);
    // webra_return_uint("test_param1", test_info.param1);
    // webra_return_uint("test_param2", test_info.param2);

    return WEBRA_HOST_RETURN_SUCCESS;
}

    WEBRA_HOST_RETURN_CODE
webra_api_server_system_import_from_server_func()
{
    scm_license_get_from_server(IRET_COMPLETED_GETTING_LICENSE);

    return WEBRA_HOST_RETURN_SUCCESS;
}