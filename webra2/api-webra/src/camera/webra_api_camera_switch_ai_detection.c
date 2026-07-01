#include "webra_host.h"
#include "webra_host_api.h"
#include "scm.h"

//DLVA DETECTION TYPE
#define DLVA_INTRUSION_DETECTION 0
#define DLVA_ILLEGAL_PARKING 1

//ANALYSIS TYPE
#define ANALYSIS_NONE 0
#define ANALYSIS_AI_BOX 1
#define ANALYSIS_AI_CAMERA 2
#define ANALYSIS_BUILT_IN 3
#define ANALYSIS_CLASSIC_VA 4

    WEBRA_HOST_RETURN_CODE
webra_api_camera_switch_dlva_func() {
    guint ch = 0;
    gboolean fisheye_act = FALSE;
    
    for(ch = 0; ch < WEBRA_FEATURE_CH; ch++) {
        webra_db_set_boolean("cam.fisheye_itx.F%d.act", webra_param_boolean('fisheye_act'), ch);
    }

    webra_db_set_boolean("cam.dva.D%d.act", TRUE, webra_param_uint("channel"));

    scm_set_gpu_mode_function(GPU_DLVA);

    return WEBRA_HOST_RETURN_SUCCESS;
}

    WEBRA_HOST_RETURN_CODE
webra_api_camera_switch_dlva_in_analysis_func() {
    guint ch=0;
    guint analysis_type=0;

    gboolean dlva_act=FALSE, dmva_act=FALSE, ai_act=FALSE;
    gboolean dlva_idz_act=FALSE, dlva_ipz_act=FALSE;
    gboolean ai_box_act=FALSE, ai_camera_act=FALSE;
    
    for(ch = 0; ch < WEBRA_FEATURE_CH; ch++) {
        //initializing
        dlva_act=FALSE;
        dmva_act=FALSE;
        ai_act=FALSE;

        dlva_idz_act=FALSE;
        dlva_ipz_act=FALSE;

        ai_box_act=FALSE;
        ai_camera_act=FALSE;

        analysis_type=webra_param_uint("%d/type", ch);

        if(analysis_type == ANALYSIS_AI_BOX) {
            ai_act=TRUE;
            ai_box_act=TRUE;
        } else if(analysis_type == ANALYSIS_AI_CAMERA) {
            ai_act=TRUE;
            ai_camera_act=TRUE;
        } else if(analysis_type == ANALYSIS_BUILT_IN) {
            dlva_act=TRUE;
            dlva_idz_act=webra_db_get_boolean("cam.dva.D%d.idz.act", ch);
            dlva_ipz_act=webra_db_get_boolean("cam.dva.D%d.ipz.act", ch);

            if((dlva_idz_act == FALSE && dlva_ipz_act == FALSE)) {
                dlva_idz_act=TRUE; //default value
            } else {
                dlva_ipz_act=TRUE;
            }
        } else if(analysis_type == ANALYSIS_CLASSIC_VA) {
            dmva_act=TRUE;
        } else {/*analysis_type == ANALYSIS_NONE*/}

        //save current ANALYSIS ACTIVATE TYPE
        webra_db_set_boolean("cam.dvabx.cfg.R%d.act", ai_act, ch);
        webra_db_set_boolean("cam.dvabx.cfg.R%d.devbox", ai_box_act, ch);
        webra_db_set_boolean("cam.dvabx.cfg.R%d.devcam", ai_camera_act, ch);
        webra_db_set_boolean("cam.dva.D%d.act", dlva_act, ch);
        webra_db_set_boolean("cam.dva.D%d.idz.act", dlva_idz_act, ch);
        webra_db_set_boolean("cam.dva.D%d.ipz.act", dlva_ipz_act, ch);
        webra_db_set_boolean("cam.vca.cfg.R%d.act", dmva_act, ch);

        //TURN OF FISHEYE ACTIVATE
        webra_db_set_boolean("cam.fisheye_itx.F%d.act", FALSE, ch);
    }

    scm_set_gpu_mode_function(GPU_DLVA);

    return WEBRA_HOST_RETURN_SUCCESS;
}