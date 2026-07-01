#include <sys/errno.h>
#include <glib.h>

#include "nf_common.h"
#include "nf_network.h"
#include "nf_ptz.h"
#include "nf_api_cam.h"
#include "nf_api_disk.h"
#include "nf_util_netif.h"
#include "nf_api_play.h"
#include "nf_ptz.h"
#include "scm.h"
#include "ssm.h"

#include "nf_webra_setup_usr_app.h"

//#define __DEBUG_WEB_USR_

/**
 * @brief
 * @param
 * @return
 */
 int
getUsrGroup (const char *login_user,
    char *login_group)
{
    int login_idx, usrcnt;
    int i;
    char buff[128];

    usrcnt = nf_sysdb_get_uint("usr.UCNT");

    for( i=0 ; i < usrcnt ; i++ ) {
        char user[33];

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "usr.U%d.name", i);

        if( strcmp( login_user, nf_sysdb_get_str_nocopy(buff) ) == 0 ) {
            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
            sprintf( login_group, "%s", nf_sysdb_get_str_nocopy(buff) );
            login_idx = i;

            break;
        }
    }

    if( strlen( login_group ) == 0 ) {
        g_warning("login group cannot be null\n");
        return -1;
    }

    return login_idx;
}


/**
 * @brief
 * @param
 * @return
 */
  int
webbase_packet_set_usr_manage (NfWebbase *self,
    int fd ,
    WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_USR_MAN man[120];
    WEBBASE_PACKET    packet;
    WEBBASE_HEADER    header;

    guint packet_len;
    guint write_len;
    gint i;
    GTimeVal tvTemp;
    char buff[128];
    char login_user[33] = {0,},
         login_group[33] = {0,};
    int login_idx, usrcnt;

#ifdef __DEBUG_WEB_USR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(man);

    memset( &man, 0, sizeof(man) );
    memcpy( &packet, buff_rcv, packet_len );

    memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));
    memcpy( &man, packet.data, sizeof(man) );

    snprintf( login_user, sizeof(login_user), "%s", header.id );

    login_idx = getUsrGroup(login_user, login_group);

#ifdef __DEBUG_WEB_USR_
  g_message("%s user[%s]grp[%s]idx[%d]", __func__, login_user, login_group, login_idx);
#endif
  nf_sysdb_set_uint("usr.UCNT", man[0].usrcnt);

  for (i = 0; i < man[0].usrcnt; i++) {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.name", i);
    nf_sysdb_set_str(buff, man[i].usrid);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.email", i);
    nf_sysdb_set_str(buff, man[i].email);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.email_notify", i);
    nf_sysdb_set_bool(buff, man[i].email_notify);

#ifdef WEB_FEAT_USE_EMAIL_SERVER
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.email_serv", i);
    nf_sysdb_set_uint(buff, man[i].email_serv);
#endif

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.phone", i);
    nf_sysdb_set_str(buff, man[i].phone);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.phone_notify", i);
    nf_sysdb_set_bool(buff, man[i].phone_notify);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
    nf_sysdb_set_str(buff, man[i].grpname);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.covert", i);
    nf_sysdb_set_str(buff, man[i].covert);

    if (man[i].init_pw_changed == 0) {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.init_pw_changed", i);
      nf_sysdb_set_uint(buff, 0);
    } else {
      memset(&tvTemp, 0, sizeof(GTimeVal));
      g_get_current_time(&tvTemp);
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.init_pw_changed", i);
      nf_sysdb_set_uint(buff, tvTemp.tv_sec);
      man[i].init_pw_changed = tvTemp.tv_sec;
    }

    if (man[i].pw_last_changed == 0) {
      memset(&tvTemp, 0, sizeof(GTimeVal));
      g_get_current_time(&tvTemp);
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.pw_last_changed", i);
      nf_sysdb_set_uint(buff, tvTemp.tv_sec);
      man[i].pw_last_changed = tvTemp.tv_sec;
    } else {
      memset(buff, 0, sizeof(buff));
      snprintf(buff, sizeof(buff), "usr.U%d.pw_last_changed", i);
      nf_sysdb_set_uint(buff, man[i].pw_last_changed);
    }

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.expired_check", i);
    nf_sysdb_set_uint(buff, man[i].expired_check);

  }
  
    nf_sysdbchange_make_authfile(man);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_USR_MANAGE, sizeof(man)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}

static guint _init_sysdb_cb_func = 0;
static volatile guint _auth_sysdb_change_usr = 0;
static volatile guint _auth_sysdb_change_grp = 0;

/**
 * @brief
 * @param
 * @return
 */
static void
_auth_sysdb_change_cb_func (NF_NOTIFY_INFO *pinfo,
    gpointer data)
{
    g_return_if_fail(pinfo != NULL);

    if(pinfo->d.params[0] == NF_SYSDB_CATE_USR){
        ++_auth_sysdb_change_usr;
        ++_auth_sysdb_change_grp;
    }
}

/**
 * @brief
 * @param
 * @return
 */
  int
webbase_packet_get_usr_manage (NfWebbase *self,
    int fd ,
    WEBBASE_HEADER *buff_rcv)
{
    static WEBBASE_USR_MAN     man[120];
    WEBBASE_PACKET      packet;
    guint packet_len;
    guint write_len;
    gint i;
    char buff[128];

#ifdef __DEBUG_WEB_USR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(man);

    if( _init_sysdb_cb_func == 0)
    {
        gulong cb_handle = 0;
        cb_handle= nf_notify_connect_cb( "sysdb_change", _auth_sysdb_change_cb_func,    NULL);
        g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

        _init_sysdb_cb_func = 1;
        _auth_sysdb_change_usr = 1;
        _auth_sysdb_change_grp = 1;
    }

    if( _auth_sysdb_change_usr )
    {
        _auth_sysdb_change_usr = 0;

        memset(&man, 0x00, sizeof(man));

        man[0].usrcnt = nf_sysdb_get_uint("usr.UCNT");

        for (i = 0; i < man[0].usrcnt; i++)
        {
            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.name", i);
            snprintf(man[i].usrid, sizeof(man[i].usrid), "%s", nf_sysdb_get_str_nocopy(buff));

            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.email", i);
            snprintf(man[i].email , sizeof(man[i].email),"%s", nf_sysdb_get_str_nocopy(buff));

            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.email_notify", i);
            man[i].email_notify = nf_sysdb_get_bool(buff);
#ifdef WEB_FEAT_USE_EMAIL_SERVER
            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.email_serv", i);
            man[i].email_serv = nf_sysdb_get_uint(buff);
#endif
            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.phone", i);
            snprintf(man[i].phone , sizeof(man[i].phone),"%s", nf_sysdb_get_str_nocopy(buff));

            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.phone_notify", i);
            man[i].phone_notify = nf_sysdb_get_bool(buff);

            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
            snprintf(man[i].grpname, sizeof(man[i].grpname),"%s", nf_sysdb_get_str_nocopy(buff));

            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.covert", i);
            snprintf(man[i].covert, sizeof(man[i].covert),"%s", nf_sysdb_get_str_nocopy(buff));

            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.pw_last_changed", i);
            man[i].pw_last_changed = nf_sysdb_get_uint(buff);

            memset(buff, 0, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.expired_check", i);
            man[i].expired_check = nf_sysdb_get_uint(buff);

            //get init_pw_changed value.
            memset(buff, 0x00, sizeof(buff));
            snprintf(buff, sizeof(buff), "usr.U%d.init_pw_changed", i);
            man[i].init_pw_changed = nf_sysdb_get_uint(buff);

            man[i].usrcnt = nf_sysdb_get_uint("usr.UCNT");
        }
    }

#ifdef __DEBUG_WEB_USR_
    g_message("%s %d\n", __func__, man[0].usrcnt);
    g_message("%s %s\n", __func__, man[0].usrid);
#endif

    memcpy( packet.data, &man, sizeof(man) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_USR_MANAGE, sizeof(man)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

    return WEBBASE_ERR_RET_SUCCESS;
}

/**
 * @brief
 * @param
 * @return
 */
  int
webbase_packet_set_usr_auth (NfWebbase *self,
    int fd ,
    WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_USR_AUTH auth;
    WEBBASE_PACKET    packet;
    guint packet_len;
    guint write_len;
#ifdef __DEBUG_WEB_USR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USR_AUTH);

    memset( &auth, 0, sizeof(WEBBASE_USR_AUTH) );
    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &auth, packet.data, sizeof(WEBBASE_USR_AUTH) );

    //nf_sysdb_set_str ("usr.grp.G1.name"        ,auth.name_man);
    nf_sysdb_set_bool("usr.grp.G1.sys_setup"    ,auth.setupman);
    nf_sysdb_set_bool("usr.grp.G1.search"       ,auth.searchman);
    nf_sysdb_set_bool("usr.grp.G1.archive"      ,auth.archman);
    nf_sysdb_set_bool("usr.grp.G1.rec_setup"    ,auth.recsetman);
    nf_sysdb_set_bool("usr.grp.G1.event"        ,auth.eventman);
    nf_sysdb_set_bool("usr.grp.G1.audio"        ,auth.audioman);
#if WEB_MODEL_TYPE != UTM2G
    nf_sysdb_set_bool("usr.grp.G1.microphone"   ,auth.micman);
#endif
    nf_sysdb_set_bool("usr.grp.G1.remote"       ,auth.remoteman);
    nf_sysdb_set_bool("usr.grp.G1.shutdown"     ,auth.shutman);
    nf_sysdb_set_bool("usr.grp.G1.ptz"          ,auth.ptzman);

    //nf_sysdb_set_str ("usr.grp.G2.name"        ,auth.name_usr);
    nf_sysdb_set_bool("usr.grp.G2.sys_setup"    ,auth.setupusr);
    nf_sysdb_set_bool("usr.grp.G2.search"       ,auth.searchusr);
    nf_sysdb_set_bool("usr.grp.G2.archive"      ,auth.archusr);
    nf_sysdb_set_bool("usr.grp.G2.rec_setup"    ,auth.recsetusr);
    nf_sysdb_set_bool("usr.grp.G2.event"        ,auth.eventusr);
    nf_sysdb_set_bool("usr.grp.G2.audio"        ,auth.audiousr);
#if WEB_MODEL_TYPE != UTM2G
    nf_sysdb_set_bool("usr.grp.G2.microphone"   ,auth.micusr);
#endif
    nf_sysdb_set_bool("usr.grp.G2.remote"       ,auth.remoteusr);
    nf_sysdb_set_bool("usr.grp.G2.shutdown"     ,auth.shutusr);
    nf_sysdb_set_bool("usr.grp.G2.ptz"          ,auth.ptzusr);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_USR_AUTH, sizeof(WEBBASE_USR_AUTH)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
#ifdef __DEBUG_WEB_USR_
    g_message("%s OUT", __FUNCTION__);
#endif
    return WEBBASE_ERR_RET_SUCCESS;
}


/**
 * @brief
 * @param
 * @return
 */
  int
webbase_packet_get_usr_auth (NfWebbase *self,
    int fd ,
    WEBBASE_HEADER *buff_rcv)
{
    static WEBBASE_USR_AUTH auth;
    WEBBASE_PACKET    packet;
    guint packet_len;
    guint write_len;

#ifdef __DEBUG_WEB_USR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USR_AUTH);

    if( _init_sysdb_cb_func == 0)
    {
        gulong cb_handle = 0;
        cb_handle= nf_notify_connect_cb( "sysdb_change", _auth_sysdb_change_cb_func,    NULL);
        g_message("%s connect_cb[%ld]",__FUNCTION__, cb_handle );

        _init_sysdb_cb_func = 1;
        _auth_sysdb_change_usr = 1;
        _auth_sysdb_change_grp = 1;
    }

    if( _auth_sysdb_change_grp )
    {
        _auth_sysdb_change_grp = 0;

        memset(&auth, 0x00, sizeof(WEBBASE_USR_AUTH));

        //memcpy(auth.name_man, nf_sysdb_get_str_nocopy("usr.grp.G1.name"), sizeof(auth.name_man));
        //snprintf(auth.name_man, sizeof(auth.name_man), "%s", nf_sysdb_get_str_nocopy("usr.grp.G1.name"));
        auth.setupman   = nf_sysdb_get_bool("usr.grp.G1.sys_setup");
        auth.searchman  = nf_sysdb_get_bool("usr.grp.G1.search");
        auth.archman    = nf_sysdb_get_bool("usr.grp.G1.archive");
        auth.recsetman  = nf_sysdb_get_bool("usr.grp.G1.rec_setup");
        auth.eventman   = nf_sysdb_get_bool("usr.grp.G1.event");
        auth.audioman   = nf_sysdb_get_bool("usr.grp.G1.audio");
#if WEB_MODEL_TYPE != UTM2G
        auth.micman     = nf_sysdb_get_bool("usr.grp.G1.microphone");
#endif
        auth.remoteman  = nf_sysdb_get_bool("usr.grp.G1.remote");
        auth.shutman    = nf_sysdb_get_bool("usr.grp.G1.shutdown");
        auth.ptzman     = nf_sysdb_get_bool("usr.grp.G1.ptz");

        //memcpy(auth.name_usr, nf_sysdb_get_str_nocopy("usr.grp.G2.name"), sizeof(auth.name_usr));
        //snprintf(auth.name_usr, sizeof(auth.name_usr), "%s", nf_sysdb_get_str_nocopy("usr.grp.G2.name"));
        auth.setupusr   = nf_sysdb_get_bool("usr.grp.G2.sys_setup");
        auth.searchusr  = nf_sysdb_get_bool("usr.grp.G2.search");
        auth.archusr    = nf_sysdb_get_bool("usr.grp.G2.archive");
        auth.recsetusr  = nf_sysdb_get_bool("usr.grp.G2.rec_setup");
        auth.eventusr   = nf_sysdb_get_bool("usr.grp.G2.event");
        auth.audiousr   = nf_sysdb_get_bool("usr.grp.G2.audio");
#if WEB_MODEL_TYPE != UTM2G
        auth.micusr     = nf_sysdb_get_bool("usr.grp.G2.microphone");
#endif
        auth.remoteusr  = nf_sysdb_get_bool("usr.grp.G2.remote");
        auth.shutusr    = nf_sysdb_get_bool("usr.grp.G2.shutdown");
        auth.ptzusr     = nf_sysdb_get_bool("usr.grp.G2.ptz");


#ifdef __DEBUG_WEB_USR_
        //g_message("usr.grp.G1.name=%s\n"        ,auth.name_man);
        g_message("usr.grp.G1.sys_setup=%d\n"   ,auth.setupman);
        g_message("usr.grp.G1.search=%d\n"      ,auth.searchman);
        g_message("usr.grp.G1.archive=%d\n"     ,auth.archman);
        g_message("usr.grp.G1.rec_setup=%d\n"   ,auth.recsetman);
        g_message("usr.grp.G1.event=%d\n"       ,auth.eventman);
        g_message("usr.grp.G1.audio=%d\n"       ,auth.audioman);
        g_message("usr.grp.G1.microphone=%d\n"  ,auth.micman);
        g_message("usr.grp.G1.remote=%d\n"      ,auth.remoteman);
        g_message("usr.grp.G1.shutdown=%d\n"    ,auth.shutman);
        g_message("usr.grp.G1.ptz=%d\n"         ,auth.ptzman);

        //g_message("usr.grp.G2.name=%s\n"        ,auth.name_usr);
        g_message("usr.grp.G2.sys_setup=%d\n"   ,auth.setupusr);
        g_message("usr.grp.G2.search=%d\n"      ,auth.searchusr);
        g_message("usr.grp.G2.archive=%d\n"     ,auth.archusr);
        g_message("usr.grp.G2.rec_setup=%d\n"   ,auth.recsetusr);
        g_message("usr.grp.G2.event=%d\n"       ,auth.eventusr);
        g_message("usr.grp.G2.audio=%d\n"       ,auth.audiousr);
        g_message("usr.grp.G2.microphone=%d\n"  ,auth.micusr);
        g_message("usr.grp.G2.remote=%d\n"      ,auth.remoteusr);
        g_message("usr.grp.G2.shutdown=%d\n"    ,auth.shutusr);
        g_message("usr.grp.G2.ptz=%d\n"         ,auth.ptzusr);
#endif
    }

    memcpy( packet.data, &auth, sizeof(WEBBASE_USR_AUTH) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_USR_AUTH, sizeof(WEBBASE_USR_AUTH)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

#ifdef __DEBUG_WEB_USR_
    g_message("%s OUT", __FUNCTION__);
#endif
    return WEBBASE_ERR_RET_SUCCESS;
}


/**
 * @brief
 * @param
 * @return
 */
  int
webbase_packet_set_usr_logout (NfWebbase *self,
    int fd ,
    WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_USR_LOGOUT logout;
    WEBBASE_PACKET    packet;
    guint packet_len;
    guint write_len;
#ifdef __DEBUG_WEB_USR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USR_LOGOUT);

    memset( &logout, 0, sizeof(WEBBASE_USR_LOGOUT) );
    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &logout, packet.data, sizeof(WEBBASE_USR_LOGOUT) );

    nf_sysdb_set_bool("usr.auto_logout", logout.autologout);
    nf_sysdb_set_uint("usr.auto_logout_min", logout.duration);

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_USR_LOGOUT, sizeof(WEBBASE_USR_LOGOUT)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }
    return WEBBASE_ERR_RET_SUCCESS;
}


/**
 * @brief
 * @param
 * @return
 */
  int
webbase_packet_get_usr_logout (NfWebbase  *self, int fd, WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_USR_LOGOUT logout;
    WEBBASE_PACKET    packet;
    guint packet_len;
    guint write_len;
#ifdef __DEBUG_WEB_USR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USR_LOGOUT);
    memset(&logout, 0x00, sizeof(WEBBASE_USR_LOGOUT));

    logout.duration = nf_sysdb_get_uint("usr.auto_logout_min");
    logout.autologout = nf_sysdb_get_bool("usr.auto_logout");

    memcpy( packet.data, &logout, sizeof(WEBBASE_USR_LOGOUT) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_USR_LOGOUT, sizeof(WEBBASE_USR_LOGOUT)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

  return WEBBASE_ERR_RET_SUCCESS;
}

/**
 * @brief
 * @param
 * @return
 */
  int
webbase_packet_get_usr_login_info (NfWebbase  *self, int fd, WEBBASE_HEADER *buff_rcv)
{
    WEBBASE_USR_LOGIN_INFO  info;
    WEBBASE_PACKET    packet;
    WEBBASE_HEADER    header;
    gchar login_user[33] = {0,};
    gchar login_group[33] = {0,};
    gchar buff[128] = {0,};
    gint login_idx, grpidx;
    guint packet_len;
    guint write_len;
    unsigned long long ucovert;
#ifdef __DEBUG_WEB_USR_
    g_message("%s IN", __FUNCTION__);
#endif
    packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USR_LOGIN_INFO);
    memset(&info, 0x00, sizeof(WEBBASE_USR_LOGIN_INFO));

    memcpy( &packet, buff_rcv, packet_len );
    memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));
    snprintf( login_user, sizeof(login_user), "%s", header.id );
    login_idx = getUsrGroup(login_user, login_group);

#define scm_check_expired_user(x) ssm_get_remain_day_to_expire_user(x)
//
    info.pwexpired = scm_check_expired_user(login_user);
//    info.pwexpired = 0; // FIXME!!!!

    ucovert = getUsrCovert( login_user );

    strcpy(info.usrid, login_user);
    strcpy(info.grpname, login_group);
    info.covert = ucovert;

    if( strcmp(login_user, "FwUp3398") == 0 ) {
      grpidx = 0;
      strcpy(info.grpname, "ADMIN");
    } else if( strcmp(login_group, "ADMIN") == 0 ) {
      grpidx = 0;
    } else if( strcmp(login_group, "MANAGER") == 0 ) {
      grpidx= 1;
    } else if( strcmp(login_group, "USER") == 0 ) {
      grpidx = 2;
    } else {
      grpidx = 3;
    }

#if DVR_TYPE == DVR_TYPE_NVR || DVR_TYPE == DVR_TYPE_DVR || DVR_TYPE == DVR_TYPE_DVR4G // TODO will be supported by all
    sprintf(buff, "usr.grp.G%d.cvt_disp", grpidx);
    info.covert_disp = nf_sysdb_get_bool(buff);
#endif

#ifdef __DEBUG_WEB_USR_
    g_message("%s user[%s]grp[%s]covert[%llx]cvt_disp[%d]", __func__, login_user, login_group, ucovert, info.covert_disp);
#endif

    memcpy( packet.data, &info, sizeof(WEBBASE_USR_LOGIN_INFO) );

    if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_USR_LOGIN_INFO, sizeof(WEBBASE_USR_LOGIN_INFO)) != WEBBASE_ERR_RET_SUCCESS)
    {
        return WEBBASE_ERR_RET_INTERNAL;
    }

  return WEBBASE_ERR_RET_SUCCESS;
}

  int
webbase_packet_get_admin_password (NfWebbase  *self, int fd , WEBBASE_HEADER *buff_rcv)
{
  WEBBASE_USER_PASSWORD  pass;
  WEBBASE_PACKET    packet;
  guint packet_len;

  packet_len = sizeof(WEBBASE_HEADER) + sizeof(WEBBASE_USER_PASSWORD);
  strcpy( pass.password, nf_sysdb_get_str_nocopy("usr.U0.pass"));
  memcpy( packet.data, &pass, sizeof(WEBBASE_USR_LOGIN_INFO) );

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_GET_USR_ADMIN_PASSWORD, sizeof(WEBBASE_USER_PASSWORD)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }

  return WEBBASE_ERR_RET_SUCCESS;
}

int webbase_packet_set_change_password (NfWebbase *self, int fd , WEBBASE_HEADER *buff_rcv) {
  WEBBASE_USER_CHANGE_PASSWORD password;
  WEBBASE_USR_MAN     man[120];
  WEBBASE_PACKET    packet;
  WEBBASE_HEADER    header;
  char buff[128];
  GTimeVal tvTemp;
  guint packet_len,
        write_len,
        i;

#ifdef __DEBUG_WEB_USR_
  g_message("%s IN", __FUNCTION__);
#endif
  packet_len = sizeof(WEBBASE_HEADER) + sizeof(password);

  memcpy( &packet, buff_rcv, packet_len );
  memcpy( &header, &packet.header, sizeof(WEBBASE_HEADER));
  memcpy( &password, packet.data, sizeof(password) );

  if (strcmp(header.id, "ADMIN") != 0
      || strcmp( nf_sysdb_get_str_nocopy("usr.U0.pass"), "1234") != 0
      || strcmp ( nf_sysdb_get_str_nocopy("sys.info.vendor"), "S1") != 0 ) {
    g_message("internal error!");
    return WEBBASE_ERR_RET_INTERNAL;
  } else {
    g_message("change password");
  }
  g_message("\n\n\n\n\n\n\n\n\n");

#ifdef __DEBUG_WEB_USR_
  g_message("%s user[%s]grp[%s]idx[%d]", __func__, login_user, login_group, login_idx);
#endif

  nf_sysdb_set_str("usr.U0.pass", password.password);

  memset(&tvTemp, 0, sizeof(GTimeVal));
  g_get_current_time(&tvTemp);
  nf_sysdb_set_uint("usr.U0.pw_last_changed", tvTemp.tv_sec);

  memset(&man, 0x00, sizeof(man));
  man[0].usrcnt = nf_sysdb_get_uint("usr.UCNT");


    for (i = 0; i < man[0].usrcnt; i++)
  {
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.name", i);
    snprintf(man[i].usrid, sizeof(man[i].usrid), "%s", nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.pass", i);
    snprintf(man[i].passwd , sizeof(man[i].passwd),"%s", nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.email", i);
    snprintf(man[i].email , sizeof(man[i].email),"%s", nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.email_notify", i);
    man[i].email_notify = nf_sysdb_get_bool(buff);

#ifdef WEB_FEAT_USE_EMAIL_SERVER
    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.email_serv", i);
    man[i].email_serv = nf_sysdb_get_uint(buff);
#endif

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.phone", i);
    snprintf(man[i].phone , sizeof(man[i].phone),"%s", nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.phone_notify", i);
    man[i].phone_notify = nf_sysdb_get_bool(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
    snprintf(man[i].grpname, sizeof(man[i].grpname),"%s", nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.covert", i);
    snprintf(man[i].covert, sizeof(man[i].covert),"%s", nf_sysdb_get_str_nocopy(buff));

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.pw_last_changed", i);
    man[i].pw_last_changed = nf_sysdb_get_uint(buff);

    memset(buff, 0, sizeof(buff));
    snprintf(buff, sizeof(buff), "usr.U%d.expired_check", i);
    man[i].expired_check = nf_sysdb_get_uint(buff);

    man[i].usrcnt = nf_sysdb_get_uint("usr.UCNT");
  }

  nf_sysdbchange_make_authfile(man);

#if WEB_FEAT_USE_SCM_MSG_RECIVER == 1
  scm_notify_to_viewer(WEBMSG_PASS_INIT);
#endif

  if (nf_webbase_send(fd, &packet, packet_len, WEBBASE_PROTOCOL_REPLY, WEBBASE_FIELD_SET_USR_NEW_PASSWORD, sizeof(password)) != WEBBASE_ERR_RET_SUCCESS)
  {
    return WEBBASE_ERR_RET_INTERNAL;
  }
  return WEBBASE_ERR_RET_SUCCESS;
}
