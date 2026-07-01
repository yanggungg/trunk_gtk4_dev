#include "webra_fcgi.h"

#define HIDDEN_PASS ""

///////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_usr_manage[] =
{

    {"usrid0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrid1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrid2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrid3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrid4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrid5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrid6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrid7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"firstuser0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"firstUserPwd",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"passwd7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"grpname0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"grpname1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"grpname2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"grpname3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"grpname4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"grpname5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"grpname6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"grpname7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"noti0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"noti1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"noti2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"noti3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"noti4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"noti5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"noti6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"noti7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#ifdef WEB_FEAT_USE_EMAIL_SERVER
    {"email_serv0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email_serv1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email_serv2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email_serv3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email_serv4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email_serv5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email_serv6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"email_serv7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif
    {"phone0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone_notify0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone_notify1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone_notify2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone_notify3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone_notify4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone_notify5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone_notify6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"phone_notify7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrcnt0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrcnt1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrcnt2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrcnt3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrcnt4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrcnt5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrcnt6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"usrcnt7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 64, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"covert0",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"covert1",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"covert2",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"covert3",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"covert4",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"covert5",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"covert6",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"covert7",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_N_OPTIONAL,  0, 16, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"pwlastchgd0",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400  , 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"pwlastchgd1",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400  , 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"pwlastchgd2",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400  , 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"pwlastchgd3",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400  , 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"pwlastchgd4",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400  , 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"pwlastchgd5",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400  , 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"pwlastchgd6",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400  , 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"pwlastchgd7",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_N_OPTIONAL,  0, 4102466400  , 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_usr_manage_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_USR_MAN man[8];
    char buff[128];
    gchar user_name[128];
    char  login_group[33] = {0,};

    gint i;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_USR_MANAGE, sizeof(man) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&man, 0x00, sizeof(man));

    snprintf(user_name, sizeof(user_name), "%s", getenv("REMOTE_USER"));
    man[0].usrcnt = websvr_get_int(field, "usrcnt0");

    for (i = 0; i < man[0].usrcnt; i++)
    {
        memset(buff, 0, sizeof(buff));

        snprintf(buff, sizeof(buff), "usrid%d", i);
        snprintf(man[i].usrid, sizeof(man[i].usrid), websvr_get_str(field, buff));

        if( i != 0 ) {
            memcpy(man[i].usrid, websvr_get_str(field, buff), sizeof(man[i].usrid));
        } else {
            memcpy(man[i].usrid, "ADMIN", sizeof(man[i].usrid));
        }

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "passwd%d", i);
        snprintf(man[i].passwd , sizeof(man[i].passwd), "%s", websvr_get_str(field, buff));
        //memcpy(man[i].passwd, websvr_get_str(field, buff), sizeof(man[i].passwd));
        log_message("ps : %s %d", man[i].passwd, strlen(man[i].passwd));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "email%d", i);
        snprintf(man[i].email , sizeof(man[i].email ), websvr_get_str(field, buff));
        //memcpy(man[i].email, websvr_get_str(field, buff), sizeof(man[i].email));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "noti%d", i);
        man[i].email_notify = websvr_get_int(field, buff);

#ifdef WEB_FEAT_USE_EMAIL_SERVER
        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "email_serv%d", i);
        man[i].email_serv = websvr_get_int(field, buff);
#endif

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "phone%d", i);
        snprintf(man[i].phone , sizeof(man[i].phone ), websvr_get_str(field, buff));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "phone_notify%d", i);
        man[i].phone_notify = websvr_get_int(field, buff);

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "grpname%d", i);
        snprintf(man[i].grpname , sizeof(man[i].grpname ), websvr_get_str(field, buff));
        //memcpy(man[i].grpname, websvr_get_str(field, buff), sizeof(man[i].grpname));

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "pwlastchgd%d", i);
        man[i].pw_last_changed = websvr_get_int(field, buff);

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "noti%d", i);
        man[i].email_notify = websvr_get_int(field, buff);

        memset(buff, 0, sizeof(buff));
        snprintf(buff, sizeof(buff), "covert%d", i);
        snprintf(man[i].covert , sizeof(man[i].covert ), websvr_get_str(field, buff));
        //memcpy(man[i].covert, websvr_get_str(field, buff), sizeof(man[i].covert));

        snprintf(buff, sizeof(buff), "usrcnt0");
        man[i].usrcnt = websvr_get_int(field, buff);
    }

    memcpy(packet->data, &man, sizeof(man));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_usr_manage_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_USR_MAN man[8];
    gint i;
    gchar user_name[128];
    gchar login_group[33] = {0,};
    gint flag = 0;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&man, 0, sizeof(man) );
    memcpy(&man, packet->data, sizeof(man) );

    snprintf(user_name, sizeof(user_name), "%s", getenv("REMOTE_USER"));
    websvr_print_field("login_user", -1, "%s", user_name);

    for (i = 0; i < man[0].usrcnt; i++) {
        if ( strcmp(user_name, man[i].usrid) == 0 ) {
            snprintf(login_group, sizeof(login_group), "%s", man[i].grpname);
            websvr_print_field("login_group", -1, "%s", man[i].grpname);
            flag = 1;
            break;
        }
    }

    if( !flag ) {
        websvr_print_field("login_group", -1, "%s", "");
    } else {
        flag = 0;
    }

    for (i = 0; i < man[0].usrcnt; i++) {
        websvr_print_field("usrid%d", i, "%s", man[i].usrid);
//
//        if( i < man[0].usrcnt ) {
//            if( strcmp(login_group, "ADMIN") == 0  ) {
//                // if ADMIN, put passwd always
//                websvr_print_field("passwd%d", i, "%s", man[i].passwd);
//            } else {
//                if ( strcmp(user_name, man[i].usrid) == 0 ) {
//                    websvr_print_field("passwd%d", i, "%s", man[i].passwd);
//                } else {
//                    websvr_print_field("passwd%d", i, "%s", HIDDEN_PASS);
//                }
//            }
//        } else {
//            websvr_print_field("passwd%d", i, "%s", "");
//        }
        websvr_print_field("passwd%d", i, "%s", man[i].passwd);

        websvr_print_field("email%d", i, "%s", man[i].email);
        websvr_print_field("noti%d", i, "%d", man[i].email_notify);
#ifdef WEB_FEAT_USE_EMAIL_SERVER
        websvr_print_field("email_serv%d", i, "%d", man[i].email_serv);
#endif
        websvr_print_field("phone%d", i, "%s", man[i].phone);
        websvr_print_field("phone_notify%d", i, "%d", man[i].phone_notify);
        websvr_print_field("grpname%d", i, "%s", man[i].grpname);
        websvr_print_field("covert%d", i, "%s", man[i].covert);
        websvr_print_field("pwlastchgd%d", i, "%d", man[i].pw_last_changed);
        websvr_print_field("expired%d", i, "%d", man[i].expired_check);
        websvr_print_field("usrcnt%d", i, "%d", man[i].usrcnt);
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_usr_manage_proc = {
    .field = websvr_set_usr_manage,
    .func_make = _websvr_set_usr_manage_make_proc,
    .func_output =   _websvr_set_usr_manage_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_usr_manage[] =
{
    {NULL,}
};

gint _websvr_get_usr_manage_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_USR_MANAGE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_usr_manage_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_USR_MAN man[8];
    gint i;
    gchar user_name[128] = {0,};
    gchar login_group[33] = {0,};

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&man, 0, sizeof(man) );
    memcpy(&man, packet->data, sizeof(man) );

    snprintf(user_name, sizeof(user_name), "%s", getenv("REMOTE_USER"));
    websvr_print_field("login_user", -1, "%s", user_name);

    for (i = 0; i < man[0].usrcnt; i++) {
        if ( strcmp(user_name, man[i].usrid) == 0 ) {
            snprintf(login_group, sizeof(login_group), "%s", man[i].grpname);
            websvr_print_field("login_group", -1, "%s", man[i].grpname);
            break;
        }
    }

    if( i == man[0].usrcnt ) {
        websvr_print_field("login_group", -1, "%s", "");
    }

    //for (i = 0; i < man[0].usrcnt; i++) {
    for (i = 0; i < 8; i++) {
        websvr_print_field("usrid%d", i, "%s", man[i].usrid);

//        if( i < man[0].usrcnt ) {
//            if( strcmp(login_group, "ADMIN") == 0  ) {
//                websvr_print_field("passwd%d", i, "%s", man[i].passwd);
//
//            } else if( strcmp(login_group, "MANAGER") == 0  ){
//                if ( strcmp(man[i].grpname, "ADMIN") == 0 ) {
//                  websvr_print_field("passwd%d", i, "%s", HIDDEN_PASS);
//                } else {
//                  websvr_print_field("passwd%d", i, "%s", man[i].passwd);
//                }
//            } else {
//              if ( strcmp(man[i].grpname, "ADMIN") == 0 ||
//                  strcmp(man[i].grpname, "MANAGER") == 0) {
//                websvr_print_field("passwd%d", i, "%s", HIDDEN_PASS);
//              } else {
//                websvr_print_field("passwd%d", i, "%s", man[i].passwd);
//              }
//            }
//        } else {
//            websvr_print_field("passwd%d", i, "%s", "");
//        }
        websvr_print_field("passwd%d", i, "%s", man[i].passwd);

        websvr_print_field("email%d", i, "%s", man[i].email);
        websvr_print_field("noti%d", i, "%d", man[i].email_notify);
#ifdef WEB_FEAT_USE_EMAIL_SERVER
        websvr_print_field("email_serv%d", i, "%d", man[i].email_serv);
#endif
        websvr_print_field("phone%d", i, "%s", man[i].phone);
        websvr_print_field("phone_notify%d", i, "%d", man[i].phone_notify);
        websvr_print_field("grpname%d", i, "%s", man[i].grpname);
        websvr_print_field("covert%d", i, "%s", man[i].covert);
        websvr_print_field("pwlastchgd%d", i, "%d", man[i].pw_last_changed);
        websvr_print_field("expired%d", i, "%d", man[i].expired_check);
        websvr_print_field("usrcnt%d", i, "%d", man[i].usrcnt);
    }
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_usr_manage_proc = {
    .field = websvr_get_usr_manage,
    .func_make = _websvr_get_usr_manage_make_proc,
    .func_output =   _websvr_get_usr_manage_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_usr_covert[] =
{
    {NULL,}
};

gint _websvr_get_usr_covert_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_USR_LOGIN_INFO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_usr_covert_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USR_LOGIN_INFO covert;
    gint i, ch;
    gchar user_name[128];
    int flag = 0;
    char cv[17] = {0,};

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&covert, 0, sizeof(covert) );
    memcpy(&covert, packet->data, sizeof(covert) );

    for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
      if( covert.covert & (1<<ch) ) {
        websvr_print_field("covert%d", ch, "%d", 1);
      } else {
        websvr_print_field("covert%d", ch, "%d", 0);
      }
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_usr_covert_proc = {
    .field          = websvr_get_usr_covert,
    .func_make      = _websvr_get_usr_covert_make_proc,
    .func_output    = _websvr_get_usr_covert_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};


////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_usr_login_info[] =
{
    {NULL,}
};

gint _websvr_get_usr_login_info_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_USR_LOGIN_INFO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_usr_login_info_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USR_LOGIN_INFO login_info;
    gint i, ch;
    gchar user_name[128];
    int flag = 0;
    char cv[17] = {0,};

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&login_info, 0, sizeof(login_info) );
    memcpy(&login_info, packet->data, sizeof(login_info) );

    websvr_print_field("login_user", -1, "%s", login_info.usrid);
    websvr_print_field("login_group", -1, "%s", login_info.grpname);
    websvr_print_field("pw_expired", -1, "%d", login_info.pwexpired);
    websvr_print_field("covert", -1, "%d", login_info.covert);
    websvr_print_field("covert_disp", -1, "%d", login_info.covert_disp);

    for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
      if( login_info.covert & (1<<ch) ) {
        cv[ch] = '1';
      } else {
        cv[ch] = '0';
      }
    }

    websvr_print_field("ucovert", -1, "%s", cv);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_usr_login_info_proc = {
    .field          = websvr_get_usr_login_info,
    .func_make      = _websvr_get_usr_login_info_make_proc,
    .func_output    = _websvr_get_usr_login_info_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

///////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_usr_auth[] =
{
    {"setupman",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"searchman",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"archman",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"recsetman",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"eventman",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audioman",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"remoteman",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"shutman",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {"setupusr",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"searchusr",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"archusr",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"recsetusr",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"eventusr",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"audiousr",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"remoteusr",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"shutusr",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

#if (DVR_TYPE == NVR || DVR_TYPE == DVR) && WEB_MODEL_TYPE != UTM2G
    {"micman",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"micusr",          WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
#endif

    {NULL,}
};

gint _websvr_set_usr_auth_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USR_AUTH auth;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_USR_AUTH, sizeof(WEBSVR_USR_AUTH) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&auth, 0, sizeof(WEBSVR_USR_AUTH));

    auth.setupman   = websvr_get_int(field, "setupman");
    auth.searchman  = websvr_get_int(field, "searchman");
    auth.archman    = websvr_get_int(field, "archman");
    auth.recsetman = websvr_get_int(field, "recsetman");
    auth.eventman   = websvr_get_int(field, "eventman");
    auth.audioman   = websvr_get_int(field, "audioman");
#if WEB_MODEL_TYPE != UTM2G
    auth.micman     = websvr_get_int(field, "micman");
#endif
    auth.remoteman  = websvr_get_int(field, "remoteman");
    auth.shutman    = websvr_get_int(field, "shutman");

    auth.setupusr   = websvr_get_int(field, "setupusr");
    auth.searchusr  = websvr_get_int(field, "searchusr");
    auth.archusr    = websvr_get_int(field, "archusr");
    auth.recsetusr = websvr_get_int(field, "recsetusr");
    auth.eventusr   = websvr_get_int(field, "eventusr");
    auth.audiousr   = websvr_get_int(field, "audiousr");
#if WEB_MODEL_TYPE != UTM2G
    auth.micusr     = websvr_get_int(field, "micusr");
#endif
    auth.remoteusr  = websvr_get_int(field, "remoteusr");
    auth.shutusr    = websvr_get_int(field, "shutusr");

    memcpy(packet->data, &auth, sizeof(WEBSVR_USR_AUTH));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_usr_auth_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USR_AUTH auth;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&auth, 0, sizeof(WEBSVR_USR_AUTH) );
    memcpy(&auth, packet->data, sizeof(WEBSVR_USR_AUTH) );

    //websvr_print_field("nameman",       -1, "%s", auth.name_man);
    websvr_print_field("setupman",      -1, "%d", auth.setupman);
    websvr_print_field("searchman",     -1, "%d", auth.searchman);
    websvr_print_field("archiveman",    -1, "%d", auth.archman);
    websvr_print_field("recsetman",     -1, "%d", auth.recsetman);
    websvr_print_field("eventman",      -1, "%d", auth.eventman);
    websvr_print_field("audioman",      -1, "%d", auth.audioman);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("micman",        -1, "%d", auth.micman);
#endif
    websvr_print_field("remoteman",     -1, "%d", auth.remoteman);
    websvr_print_field("shutman",   -1, "%d", auth.shutman);

    //websvr_print_field("nameusr",       -1, "%s", auth.name_usr);
    websvr_print_field("setupusr",      -1, "%d", auth.setupusr);
    websvr_print_field("searchusr",     -1, "%d", auth.searchusr);
    websvr_print_field("archiveusr",    -1, "%d", auth.archusr);
    websvr_print_field("recsetusr",  -1, "%d", auth.recsetusr);
    websvr_print_field("eventusr",      -1, "%d", auth.eventusr);
    websvr_print_field("audiousr",      -1, "%d", auth.audiousr);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("micusr",        -1, "%d", auth.micusr);
#endif
    websvr_print_field("remoteusr",     -1, "%d", auth.remoteusr);
    websvr_print_field("shutusr",   -1, "%d", auth.shutusr);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_usr_auth_proc = {
    .field          = websvr_set_usr_auth,
    .func_make      = _websvr_set_usr_auth_make_proc,
    .func_output    = _websvr_set_usr_auth_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_usr_auth[] =
{
    {NULL,}
};

gint _websvr_get_usr_auth_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_USR_AUTH, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_usr_auth_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USR_AUTH auth;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        log_message("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&auth, 0, sizeof(WEBSVR_USR_AUTH) );
    memcpy(&auth, packet->data, sizeof(WEBSVR_USR_AUTH) );

    //websvr_print_field("nameman",       -1, "%s", auth.name_man);
    websvr_print_field("setupman",      -1, "%d", auth.setupman);
    websvr_print_field("searchman",     -1, "%d", auth.searchman);
    websvr_print_field("archman",       -1, "%d", auth.archman);
    websvr_print_field("recsetman",     -1, "%d", auth.recsetman);
    websvr_print_field("eventman",      -1, "%d", auth.eventman);
    websvr_print_field("audioman",      -1, "%d", auth.audioman);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("micman",        -1, "%d", auth.micman);
#endif
    websvr_print_field("remoteman",     -1, "%d", auth.remoteman);
    websvr_print_field("shutman",       -1, "%d", auth.shutman);

    //websvr_print_field("nameusr",       -1, "%s", auth.name_usr);
    websvr_print_field("setupusr",      -1, "%d", auth.setupusr);
    websvr_print_field("searchusr",     -1, "%d", auth.searchusr);
    websvr_print_field("archusr",       -1, "%d", auth.archusr);
    websvr_print_field("recsetusr",     -1, "%d", auth.recsetusr);
    websvr_print_field("eventusr",      -1, "%d", auth.eventusr);
    websvr_print_field("audiousr",      -1, "%d", auth.audiousr);
#if WEB_MODEL_TYPE != UTM2G
    websvr_print_field("micusr",        -1, "%d", auth.micusr);
#endif
    websvr_print_field("remoteusr",     -1, "%d", auth.remoteusr);
    websvr_print_field("shutusr",       -1, "%d", auth.shutusr);


    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_usr_auth_proc = {
    .field          = websvr_get_usr_auth,
    .func_make      = _websvr_get_usr_auth_make_proc,
    .func_output    = _websvr_get_usr_auth_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

///////////////////////////////////////////////////////////////////////////////

WEBSVR_FIELD websvr_set_usr_logout[] =
{

    {"autologout",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {"duration",  WEBSVR_CHK_POST, WEBSVR_CHK_UINT,  WEBSVR_CHK_OPTIONAL,  0, 10, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},

    {NULL,}
};

gint _websvr_set_usr_logout_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USR_LOGOUT logout;

    if (websvr_make_header(packet, WEBSVR_FIELD_SET_USR_LOGOUT, sizeof(WEBSVR_USR_LOGOUT) ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&logout, 0, sizeof(WEBSVR_USR_LOGOUT));

    logout.autologout = websvr_get_int(field, "autologout");
    logout.duration = websvr_get_int(field, "duration");

    memcpy(packet->data, &logout, sizeof(WEBSVR_USR_LOGOUT));

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_usr_logout_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USR_LOGOUT logout;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&logout, 0, sizeof(WEBSVR_USR_LOGOUT) );
    memcpy(&logout, packet->data, sizeof(WEBSVR_USR_LOGOUT) );

    websvr_print_field("autologout", -1, "%d", logout.autologout);
    websvr_print_field("duration", -1, "%d", logout.duration);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_usr_logout_proc = {
    .field          = websvr_set_usr_logout,
    .func_make      = _websvr_set_usr_logout_make_proc,
    .func_output    = _websvr_set_usr_logout_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_usr_logout[] =
{
    {NULL,}
};

gint _websvr_get_usr_logout_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_USR_LOGOUT, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_usr_logout_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USR_LOGOUT logout;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&logout, 0, sizeof(WEBSVR_USR_LOGOUT) );
    memcpy(&logout, packet->data, sizeof(WEBSVR_USR_LOGOUT) );

    websvr_print_field("autologout", -1, "%d", logout.autologout);
    websvr_print_field("duration", -1, "%d", logout.duration);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_usr_logout_proc = {
    .field          = websvr_get_usr_logout,
    .func_make      = _websvr_get_usr_logout_make_proc,
    .func_output    = _websvr_get_usr_logout_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_usr_admin_password[] =
{
    {NULL,}
};

gint _websvr_get_usr_admin_password_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_USR_ADMIN_PASSWORD, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_usr_admin_password_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    WEBSVR_USER_PASSWORD passwd;

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&passwd, 0, sizeof(WEBSVR_USER_PASSWORD) );
    memcpy(&passwd, packet->data, sizeof(WEBSVR_USER_PASSWORD) );

    websvr_print_field("p", -1, "%s", passwd.password);

    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_usr_admin_password_proc = {
    .field          = websvr_get_usr_admin_password,
    .func_make      = _websvr_get_usr_admin_password_make_proc,
    .func_output    = _websvr_get_usr_admin_password_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};



#if 0
/*-----------------------------------------------------------------------------
 *  GET USER COVERT SET
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_usr_covert[] =
{
    {NULL,}
};

gint _websvr_get_usr_covert_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
    if (websvr_make_header(packet, WEBSVR_FIELD_GET_USR_MANAGE, 0 ) != WEBSVR_ERR_RET_SUCCESS )
    {
        return WEBSVR_ERR_RET_INTERNAL;
    }

    return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_usr_covert_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{

    WEBSVR_USR_MAN man[8];
    gint i, ch;
    gchar user_name[128];

    if (packet->data == NULL)
    {
        websvr_err_handler("%s input data error", __FUNCTION__);
        return WEBSVR_ERR_RET_INTERNAL;
    }

    memset(&man, 0, sizeof(man) );
    memcpy(&man, packet->data, sizeof(man) );

    snprintf(user_name, sizeof(user_name), "%s", getenv("REMOTE_USER"));
    websvr_print_field("login_user", -1, "%s", user_name);

    //for (i = 0; i < man[0].usrcnt; i++)
    for (i = 0; i < 8; i++)
    {
        if ( !strcmp(user_name, man[i].usrid) )
        {
            for( ch=0 ; ch < WEB_NUM_VIDEO_CH ; ch++ ) {
                websvr_print_field("covert%d", ch, "%c", man[i].covert[ch]);
            }
            break;
        }
    }
    return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_usr_covert_proc = {
    .field          = websvr_get_usr_covert,
    .func_make      = _websvr_get_usr_covert_make_proc,
    .func_output    = _websvr_get_usr_covert_output_proc,
    .func_send      = NULL,
    .func_receive   = NULL,
};

#endif

///////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_usr_change_password[] =
{
    {"passwd",  WEBSVR_CHK_POST, WEBSVR_CHK_STR,  WEBSVR_CHK_OPTIONAL,  1, 32, 0, WEBSVR_CHK_BOOLEAN,  NULL, {0,} ,   0},
    {NULL,}
};

gint _websvr_set_usr_change_password_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {

  WEBSVR_USER_CHANGE_PASSWORD password;
  if (websvr_make_header(packet, WEBSVR_FIELD_SET_USR_NEW_PASSWORD, sizeof(password) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }
  snprintf(password.password , sizeof(password.password), "%s", websvr_get_str(field, "passwd"));
  memcpy(packet->data, &password, sizeof(password));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_usr_change_password_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet) {

  WEBSVR_USER_CHANGE_PASSWORD password;

  if (packet->data == NULL) {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy( &password, packet->data, sizeof(password) );
  websvr_print_field("passwd", -1, "%s", password.password);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_usr_change_password_proc = {
    .field = websvr_set_usr_change_password,
    .func_make = _websvr_set_usr_change_password_make_proc,
    .func_output =   _websvr_set_usr_change_password_output_proc,
    .func_send =  NULL,
    .func_receive =   NULL,
};
