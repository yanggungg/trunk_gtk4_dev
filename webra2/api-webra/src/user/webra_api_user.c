#include "webra_host.h"
#include "webra_host_api.h"

#include "scm.h"

#define MAX_USER_CNT     120
#ifndef QNA_COUNT
#define QNA_COUNT       3
#endif

// #define __DEBUG_WEB_USR_

typedef struct _WEBRA_USER_DATA_T {
  gchar userid[32];
  gchar pass[32];
  gchar group_name[32];
  gchar covert[33];
  gchar email[64];
  gchar phone[32];
  uint auth_popup;
  uint email_notify;
  uint email_certification;

  uint email_server;
  uint phone_certification;

  uint permission;
  uint pw_last_changed;
  uint expired_check;
  uint phone_notify;
  uint init_pw_changed;
} USER_DATA;


static gchar g_veriCode[64];
static gchar g_userId[64];

////////////////////////////////////////////////////////////////////////////////

  WEBRA_HOST_RETURN_CODE
webra_api_user_get_manage_func()
{
  guint user_count = 0;
  guint i = 0;

  //get user count from D.B.
  user_count = webra_db_get_uint("usr.UCNT");
  webra_return_uint("user_count", user_count);

  /*if(strcmp(webra_db_get_string("usr.U0.pass"), "1234") == 0){
    webra_return_boolean("firstUserPwd",TRUE);
  } else {
    webra_return_boolean("firstUserPwd",FALSE);
  }*/

  for(i=0; i<user_count; i++){
    webra_return_string("userid_%d", webra_db_get_string("usr.U%d.name", i), i);
    webra_return_string("email_%d", webra_db_get_string("usr.U%d.email", i), i);
    webra_return_boolean("email_notify_%d", webra_db_get_boolean("usr.U%d.email_notify", i), i);

//#ifdef WEB_FEAT_USE_EMAIL_SERVER
    webra_return_uint("email_server_%d", webra_db_get_uint("usr.U%d.email_serv", i), i);
//#endif

    webra_return_string("phone_%d", webra_db_get_string("usr.U%d.phone", i), i);
    webra_return_uint("phone_notify_%d", webra_db_get_uint("usr.U%d.phone_notify", i), i);
    webra_return_string("group_name_%d", webra_db_get_string("usr.U%d.grpname", i), i);
    webra_return_string("covert_%d", webra_db_get_string("usr.U%d.covert", i), i);
    webra_return_uint("pw_last_changed_%d", webra_db_get_uint("usr.U%d.pw_last_changed", i), i);
    webra_return_uint("expired_check_%d", webra_db_get_uint("usr.U%d.expired_check", i), i);
    webra_return_uint("init_pw_changed_%d", webra_db_get_uint("usr.U%d.init_pw_changed", i), i);
    webra_return_boolean("email_certification_%d",webra_db_get_boolean("usr.U%d.email_certification",i),i);
    webra_return_boolean("auth_popup_%d",webra_db_get_boolean("usr.U%d.certi_popup_hide",i),i); /*ZICOM*/
    webra_return_uint("question0_%d", webra_db_get_uint("usr.U%d.question0", i), i);
    webra_return_uint("question1_%d", webra_db_get_uint("usr.U%d.question1", i), i);
    webra_return_uint("question2_%d", webra_db_get_uint("usr.U%d.question2", i), i);
    webra_return_string("answer0_%d", webra_db_get_string("usr.U%d.answer0", i), i);
    webra_return_string("answer1_%d", webra_db_get_string("usr.U%d.answer1", i), i);
    webra_return_string("answer2_%d", webra_db_get_string("usr.U%d.answer2", i), i);

  }

  return WEBRA_HOST_RETURN_SUCCESS;
}


void logging_user_info(USER_DATA usr){
    g_message("[%s] [%d] user data ", __FUNCTION__, __LINE__);
    g_message("name : %s ", usr.userid);
    g_message("passwd : %s ", usr.pass);
    g_message("email : %s ", usr.email);
    g_message("email_notify : %d ", usr.email_notify);
    g_message("phone : %s ", usr.phone);
    // g_message("phone_notify : %d ", usr.phone_notify);
    g_message("grpname : %s ", usr.group_name);
    g_message("covert : %s ", usr.covert);
    // g_message("pw_last_changed : %u ", usr.pw_last_changed);
    // g_message("init_pw_changed : %u ", usr.init_pw_changed);
}

int 
is_change_usr_info(USER_DATA changed_data, int usr_index){
  char buff[256] = {0,};
  int buff_size = 0;

  buff_size = sizeof( "usr.U%d.",usr_index );
  
#ifdef __DEBUG_WEB_USR_
  logging_user_info(changed_data);
#endif
  
  //check start
  if( strcmp( webra_db_get_string( "usr.U%d.name",usr_index ), changed_data.userid) != 0 ){
    return TRUE;
  }
  
  if( changed_data.pass[0] != NULL && strcmp( webra_db_get_string( "usr.U%d.pass",usr_index ), changed_data.pass) != 0 ){
    return TRUE;
  }
  
  if( strcmp( webra_db_get_string( "usr.U%d.email",usr_index ), changed_data.email) != 0 ){
    return TRUE;
  }
  
  if( webra_db_get_boolean( "usr.U%d.email_notify",usr_index ) != changed_data.email_notify ){
    return TRUE;
  }
  
#ifdef WEB_FEAT_USE_EMAIL_SERVER
  
  if( webra_db_get_uint( "usr.U%d.email_serv",usr_index ) != changed_data.email_server ){
    return TRUE;
  }
#endif
  
  // if( strcmp( webra_db_get_string( "usr.U%d.phone",usr_index ), changed_data.phone) != 0 ){
  //   return TRUE;
  // }
  // 
  
  if( strcmp( webra_db_get_string( "usr.U%d.grpname",usr_index ), changed_data.group_name) != 0 ){
    return TRUE;
  }
  
  
  
  if( strcmp( webra_db_get_string( "usr.U%d.covert",usr_index ), changed_data.covert) != 0 ){
    return TRUE;
  }
  
  // if( webra_db_get_uint( "usr.U%d.pw_last_changed",usr_index ) != changed_data.pw_last_changed ){
  //   return TRUE;
  // }
  
  // if( webra_db_get_uint( "usr.U%d.init_pw_changed",usr_index ) != changed_data.init_pw_changed ){
  //   return TRUE;
  // }
  
  if( webra_db_get_boolean( "usr.U%d.certi_popup_hide",usr_index ) != changed_data.auth_popup ){
    return TRUE;
  }
  
  // if( webra_db_get_boolean( "usr.U%d.phone_notify",usr_index ) != changed_data.phone_notify ){
  //   return TRUE;
  // }
  

  return FALSE;

}


/**
 * @brief
 * @param
 * @return
 */
//  int
// getUsrGroup_ (const char *login_user,
//     char *login_group)
// {
//     int login_idx, usrcnt;
//     int i;
//     char buff[128];

//     usrcnt = webra_db_get_uint("usr.UCNT");

//     for( i=0 ; i < usrcnt ; i++ ) {
//         char user[33];

//         memset(buff, 0, sizeof(buff));
//         snprintf(buff, sizeof(buff), "usr.U%d.name", i);

//         if( strcmp( login_user,  webra_db_get_string(buff) ) == 0 ) {
//             memset(buff, 0, sizeof(buff));
//             snprintf(buff, sizeof(buff), "usr.U%d.grpname", i);
//             snprintf( login_group, sizeof( login_group), "%s",  webra_db_get_string(buff) );
//             login_idx = i;

//             break;
//         }
//     }

//     if( strlen( login_group ) == 0 ) {
//         g_warning("login group cannot be null\n");
//         return -1;
//     }

//     return login_idx;
// }

int
getUsrIndexAndGroup (const char *user_name,
    char *group)
{
    int login_idx = -1, usrcnt;
    int i;
    char buff[128];
    
    usrcnt = webra_db_get_uint("usr.UCNT");
    
    for( i=0 ; i < usrcnt ; i++ ) {
        char user[33];

        if( strcmp( user_name, webra_db_get_string("usr.U%d.name",i) ) == 0 ) {
            sprintf( group, "%s",  webra_db_get_string("usr.U%d.grpname",i) );
            login_idx = i;

            break;
        }
    }
    
    if( strlen( group ) == 0 ) {
        g_warning("login group cannot be null\n");
        return -1;
    }
    if( i == usrcnt ){
        g_warning("[%s][%d] login user not found\n", __FUNCTION__, __LINE__);
        return -1;
    }
    
    return login_idx;
}

int
getLoginUserIndex(char* userid, char* usergroup){
  int login_idx = -1;
  char login_user[33] = {0,}, login_group[33] = {0,};
  NfSessionManager *sessMan = nf_session_manager_getInstance();
  NfSession *sess;
  GTimeVal curr_time;

  gchar *sessid = webra_host_socket_get_header_sessid();
  if(sessid == NULL) {
    return -1;
  }

  sess = nf_session_manager_findSession(sessMan, sessid);
  if( sess != NULL) {
    snprintf(login_user, sizeof(login_user), nf_session_get_usrid(sess));
  }

  login_idx = getUsrIndexAndGroup(login_user, login_group);

  if( userid != 0 ){
    memcpy( userid, login_user, sizeof(login_user) );
  }

  if( usergroup != 0 ){
    memcpy( usergroup, login_group, sizeof(login_group) );
  }

  return login_idx;

}

  WEBRA_HOST_RETURN_CODE
webra_api_user_set_manage_func()
{
  guint user_count = 0,
        old_user_count = 0;
  guint i = 0, j = 0, k=0;
  GTimeVal tvTemp;

  char old_passwd[128];
  int new_user_indexes[MAX_USER_CNT]={0,}, is_new_user = TRUE;

  USER_DATA new_users[120];
  int login_idx, is_login_user_admin=0, is_login_user_admin_group=0;
  unsigned int login_usr_index_in_new_userset=-1;
  char login_user[33] = {0,}, login_group[33] = {0,};

  NfSessionManager *sessMan = nf_session_manager_getInstance();
  NfSession *sess;
  GTimeVal curr_time;

  gchar *sessid;
  gchar remote_host[128] = {0, };
  gchar remote_user[128] = {0, };

  

  sessid = webra_host_socket_get_header_sessid();
  if(sessid == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  sess = nf_session_manager_findSession(sessMan, sessid);
  if( sess != NULL) {
    snprintf(login_user, sizeof(login_user), nf_session_get_usrid(sess));
  }
  
  login_idx = getUsrIndexAndGroup(login_user, login_group);
  
  is_login_user_admin = ( strcmp( login_user, webra_db_get_string("usr.U0.name") ) == 0 );
  
  is_login_user_admin_group = ( strcmp( login_group, webra_db_get_string("usr.U0.grpname") ) == 0 );
  
  login_usr_index_in_new_userset = webra_param_uint("login_usr_index_in_new_userset");
  
  
  //get user count form param
  old_user_count = webra_db_get_uint("usr.UCNT");
  user_count = webra_param_uint("user_count");
  
  memset(new_user_indexes, -1, sizeof(new_user_indexes));
  memset(&new_users, 0x00, sizeof(new_users));
  




  for ( i = 0; i < user_count; i++ ){
    
    memcpy(new_users[i].userid, webra_param_string("userid_%d", i), sizeof(new_users[i].userid));
    
    if (webra_param_string("passwd_%d", i) != NULL) {
      memcpy(new_users[i].pass, webra_param_string("passwd_%d", i), sizeof(new_users[i].pass));
    }    
    memcpy(new_users[i].email, webra_param_string("email_%d", i), sizeof(new_users[i].email));

    memcpy(new_users[i].group_name, webra_param_string("group_name_%d", i), sizeof(new_users[i].group_name));
    
    memcpy(new_users[i].phone, webra_param_string("phone_%d", i), sizeof(new_users[i].phone));
    
    memcpy(new_users[i].covert, webra_param_string("covert_%d", i), sizeof(new_users[i].covert));
    
    new_users[i].auth_popup = webra_param_boolean("auth_popup_%d", i);
    
    new_users[i].email_notify= webra_param_boolean("email_notify_%d", i);
    
    new_users[i].email_certification= webra_param_boolean("email_certification_%d", i);
    
    new_users[i].email_server= webra_param_boolean("email_server_%d", i);
    
    new_users[i].phone_certification= webra_param_boolean("phone_certification_%d", i);   
    
  }
  
  
  // 유저아이디가 중복되어 있는 데이터셋인지 확인
  for (i = 0; i < user_count - 1 ; i++){
      for( j = i+1; j < user_count; j++ ){
          if( strcmp( new_users[i].userid, new_users[j].userid ) == 0 ){
              return WEBRA_HOST_RETURN_INTERNEL_ERROR;
          }
      }
  }
  

  // 등록된 유저가 아닌데 user정보 변경 시도함
  if( login_idx == -1 ){
    //TRYING_SETUP_BY_ANONYMOUS
    g_message("[%s][%d] TRYING_SETUP_BY_ANONYMOUS", __FUNCTION__, __LINE__);
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  

  // admin계정(0번 유저) ID변경 시도함 / 권한그룹 변경 시도함
  if ( ( strcmp( new_users[0].userid, webra_db_get_string("usr.U0.name") ) != 0 )
  || ( strcmp( new_users[0].group_name, webra_db_get_string("usr.U0.grpname") ) != 0 ) ){
    //TRYING_ADMIN_ID_CHANGING
    g_message("[%s][%d] TRYING_ADMIN_ID_OR_AUTHORITY_CHANGING", __FUNCTION__, __LINE__);
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  

  // admin이 아닌데 admin정보 변경시도함.
  if( !is_login_user_admin ){
    if ( is_change_usr_info(new_users[0], 0) ){
      //TRYING_NOT_ADMIN_CHANGE_ADMIN_INFO
      g_message("[%s][%d] TRYING_NOT_ADMIN_CHANGE_ADMIN_INFO", __FUNCTION__, __LINE__);
      return WEBRA_HOST_RETURN_INTERNEL_ERROR;
    }
  }

  

  // ADMIN/ADMIN GROUP권한이 없는 사용자가 유저정보를 저장할때 이미 다른사람에 의해
  // LOGIN USER보다 작은 인덱스의 사용자가 삭제되어 USER SET의 배치가 변경되어 있는 경우
  // 즉, 삭제된 사용자 원상복구 시도
  if( !is_login_user_admin_group || !is_login_user_admin ){
    if( login_usr_index_in_new_userset != login_idx ){
      //TRYING_OVERRIDE_USERSET
      g_message("[%s][%d] TRYING_OVERRIDE_USERSET", __FUNCTION__, __LINE__);
      return WEBRA_HOST_RETURN_INTERNEL_ERROR;
    }
  }

  

  // Webra에서 저장을 시도하는 NEW USER SET과 DB에 저장되어있는 OLD USER SET의 크기가 동일하거나 OLD USER SET의 크기가 더 큰경우
  // Login한 유저의 인덱스가 동일한 상태. USER/MANAGER는 자기정보(그룹정보 제외)만 수정이 가능해야하고, ADMIN/ADMIN GROUP은 다른 사용자의 정보수정 가능.
  // ( 정보수정 : NEW USER SET크기만큼 OLD USER SET에 OVERRIDE )

  // ADMIN/ADMIN GROUP이 아닌데 다른 유저의 정보를 수정하는지 검사
  // ADMIN/ADMIN GROUP이 아닌데 자기자신의 그룹정보를 수정하는지 검사
  if( !is_login_user_admin_group ){
    
    for (i = 0; i < user_count; i++ ){
      if( i != login_idx ){
        
        if ( is_change_usr_info(new_users[i], i) ){
          
          // 다른 유저의 정보변경을 시도함.
          //TRYING_NOT_ADMIN_CHANGE_ANOTHER_USER_INFO
          g_message("[%s][%d] TRYING_NOT_ADMIN_CHANGE_ANOTHER_USER_INFO", __FUNCTION__, __LINE__);
          return WEBRA_HOST_RETURN_INTERNEL_ERROR;
        }
      }else{
        
        if( strcmp( new_users[i].group_name, login_group) != 0 ) {
          
          // 자기자신의 권한정보를 변경하려함.
          //TRYING_NOT_ADMIN_CHANGE_SELF_AUTHORITY
          g_message("[%s][%d] TRYING_NOT_ADMIN_CHANGE_SELF_AUTHORITY", __FUNCTION__, __LINE__);
          return WEBRA_HOST_RETURN_INTERNEL_ERROR;
        }
      }
    }
  }

  //정상 유저정보 저장 시나리오 시작 
  webra_db_set_uint("usr.UCNT", user_count);


  /* 
    변경된 사용자 set(from web client)과, 해당사용자의 기존 데이터가 남아있는 사용자 set( on db )을 비교해서 해당사용자의 변경사항을 
    변경된 사용자 set에 해당 사용자가 할당된 db index에 저장
    *사용자 key = name

    -패스워드 변경정보
    -email 변경정보
  */
  for(i=0; i<user_count; i++){

    is_new_user=TRUE;

    for( j=0; j<old_user_count; j++ ){
      if( strcmp(webra_param_string("userid_%d", i), webra_db_get_string("usr.U%d.name", j) ) == 0 ){
        is_new_user=FALSE;

        // 사용자 인덱스가 변경된경우 old데이터에서 새로할당된 인덱스로 데이터 이전 
        if( i != j ){
          webra_db_set_uint("usr.U%d.pw_last_changed", webra_db_get_uint("usr.U%d.pw_last_changed", j), i);
          webra_db_set_uint("usr.U%d.init_pw_changed", webra_db_get_uint("usr.U%d.init_pw_changed", j), i);
          webra_db_set_boolean("usr.U%d.email_certification", webra_db_get_boolean("usr.U%d.email_certification", j), i);
        }

        g_message("%s :::: original user infomation chagne :: %s[%d] vs %s[%d] ", __FUNCTION__, webra_param_string("userid_%d", i),i,webra_db_get_string("usr.U%d.name", j),j);
        //해당사용자의 비밀번호가 변경된경우 해당사용자가 새롭게 할당되는 사용자 인덱스에 변경된날짜 남김
        if(webra_param_string("passwd_%d", i) != NULL
          && strcmp( webra_db_get_string("usr.U%d.pass", j), webra_param_string("passwd_%d", i) ) != 0)        {
          g_message("%s :::: original user password changed :: %s[%d] vs %s[%d] :: \"%s\" to \"%s\" ", __FUNCTION__, webra_param_string("userid_%d", i),i,webra_db_get_string("usr.U%d.name", j),j, webra_db_get_string("usr.U%d.pass", j),webra_param_string("passwd_%d", i) );
          //password changed.
          memset(&tvTemp, 0x00, sizeof(GTimeVal));
          g_get_current_time(&tvTemp);
          g_message("%s :::: %d ", __FUNCTION__, 1);
          if( webra_db_get_uint("usr.U%d.pw_last_changed", j) > 0) {
            g_message("%s :::: %d ", __FUNCTION__, 2);
            webra_db_set_uint("usr.U%d.init_pw_changed", tvTemp.tv_sec, i);
          }
          g_message("%s :::: %d ", __FUNCTION__, 3);

          webra_db_set_uint("usr.U%d.pw_last_changed", tvTemp.tv_sec, i);
          g_message("%s :::: %d ", __FUNCTION__, 4);
        }

        //email 인증을 받은 사용자의 email이 변경된 경우, email 인증상태를 초기화시킨다(FALSE)
        if( 
          ( webra_db_get_boolean("usr.U%d.email_certification", j) == TRUE ) 
          && 
          ( strcmp(webra_param_string("email_%d", i),webra_db_get_string("usr.U%d.email", j)) != 0 )
          ){
            webra_return_boolean("email_certification_%d",FALSE,i);
            webra_db_set_boolean("usr.U%d.email_certification",FALSE, i);
          }
        break;
      }
    }

    // 새로운 유저 인덱스를 저장하는 배열, 변경된 사용자 set에 포함된 이름이 old_users에 없으면 해당인덱스 추가
    if( is_new_user == TRUE ){
      new_user_indexes[k++]=i;
    }
  }

  /*
    새로 생성된 유저의 패스워드 변경정보, email 인증정보를 초기화
  */
  for( k=0; new_user_indexes[k] != -1; k++ ){
    webra_db_set_uint("usr.U%d.pw_last_changed", 0, new_user_indexes[k]);
    webra_db_set_uint("usr.U%d.init_pw_changed", 0, new_user_indexes[k]);
    webra_db_set_boolean("usr.U%d.email_certification",FALSE, new_user_indexes[k]);
    webra_db_set_boolean("usr.U%d.use_pin", 0, new_user_indexes[k]);
  }


  //사용자정보 저장
  for(i=0; i<MAX_USER_CNT; i++)
  {
    if(i < user_count){
      g_message("%s :::: user data save %d_%d [%d]", __FUNCTION__, 5,i,1);
      
      //webra_db_set_boolean("usr.U%d.email_certification",webra_param_boolean("email_certification_%d",i), i);

      webra_db_set_string("usr.U%d.name", webra_param_string("userid_%d", i), i);
      if( webra_param_string("passwd_%d", i) != NULL && strcmp( webra_param_string("passwd_%d", i), "" ) != 0) {
        webra_db_set_string("usr.U%d.pass", webra_param_string("passwd_%d", i), i);
      }

      if(i != 0) {  //do not change admin group.
        webra_db_set_string("usr.U%d.grpname", webra_param_string("group_name_%d", i), i);
      }
      webra_db_set_string("usr.U%d.email", webra_param_string("email_%d", i), i);
      webra_db_set_uint("usr.U%d.email_serv", webra_param_uint("email_server_%d", i), i);
      webra_db_set_boolean("usr.U%d.email_notify", webra_param_boolean("email_notify_%d", i), i);
      webra_db_set_string("usr.U%d.phone", webra_param_string("phone_%d", i), i);
      webra_db_set_uint("usr.U%d.phone_notify", webra_param_uint("phone_notify_%d", i), i);
      webra_db_set_string("usr.U%d.covert", webra_param_string("covert_%d", i), i);
      webra_db_set_boolean("usr.U%d.certi_popup_hide", webra_param_boolean("auth_popup_%d", i), i);

      if(webra_param_string("answer0_%d", i)) {
        webra_db_set_uint("usr.U%d.question0", webra_param_uint("question0_%d", i), i);
        webra_db_set_uint("usr.U%d.question1", webra_param_uint("question1_%d", i), i);
        webra_db_set_uint("usr.U%d.question2", webra_param_uint("question2_%d", i), i);
        webra_db_set_string("usr.U%d.answer0", webra_param_string("answer0_%d", i), i);
        webra_db_set_string("usr.U%d.answer1", webra_param_string("answer1_%d", i), i);
        webra_db_set_string("usr.U%d.answer2", webra_param_string("answer2_%d", i), i);
      } else {
        webra_db_set_uint("usr.U%d.question0", 0, i);
        webra_db_set_uint("usr.U%d.question1", 0, i);
        webra_db_set_uint("usr.U%d.question2", 0, i);
        webra_db_set_string("usr.U%d.answer0", "", i);
        webra_db_set_string("usr.U%d.answer1", "", i);
        webra_db_set_string("usr.U%d.answer2", "", i);
      }

      g_message("%s :::: user data save %d_%d [%d]", __FUNCTION__, 5,i,2);


    } else {
      g_message("%s :::: user data save %d_%d [%d]", __FUNCTION__, 5,i,3);
      // DB?�서 ?�용 ??��.
      webra_db_set_string("usr.U%d.name", "", i);
      webra_db_set_string("usr.U%d.pass", "", i);
      webra_db_set_string("usr.U%d.grpname", "", i);
      webra_db_set_string("usr.U%d.email", "", i);
      webra_db_set_uint("usr.U%d.email_serv", 0, i);
      webra_db_set_boolean("usr.U%d.email_notify", FALSE, i);
      webra_db_set_string("usr.U%d.phone", "", i);
      webra_db_set_uint("usr.U%d.phone_notify", 0, i);
      webra_db_set_string("usr.U%d.covert", "00000000000000000000000000000000", i);
      webra_db_set_uint("usr.U%d.pw_last_changed", 0, i);
      webra_db_set_uint("usr.U%d.init_pw_changed", 0, i);
      webra_db_set_boolean("usr.U%d.email_certification", FALSE, i);
      webra_db_set_boolean("usr.U%d.certi_popup_hide", FALSE, i);
      webra_db_set_uint("usr.U%d.question0", 0, i);
      webra_db_set_uint("usr.U%d.question1", 0, i);
      webra_db_set_uint("usr.U%d.question2", 0, i);
      webra_db_set_string("usr.U%d.answer0", "", i);
      webra_db_set_string("usr.U%d.answer1", "", i);
      webra_db_set_string("usr.U%d.answer2", "", i);

      g_message("%s :::: user data save %d_%d [%d]", __FUNCTION__, 5,i,4);
    }

  }

  return WEBRA_HOST_RETURN_SUCCESS;
}


static char *_trans_string_lang(char *str)
{
    gchar lang[64];

    memset(lang, 0x00, sizeof(lang));
    DAL_get_language(lang);

    if (!strcmp(lang, "KOREAN"))
    {
        if (!strcmp(str, "[vendor] Please enter the certification number[%s].")) {
            return "인증번호[%s]를 입력해 주세요.";
        }
        else
            return lookup_string(str);
    }
    else
    {
        return lookup_string(str);
    }

    return 0;
}
static gint _generate_verification_code(gchar *code)
{
	time_t ger_num = 0;
	GTimeVal time;

	g_get_current_time(&time);

	ger_num = (time.tv_sec * 2 * 8502) % 100000;

	if (ger_num < 0)
		ger_num *= -1;

//	g_message("%s, %d, %05ld", __FUNCTION__, __LINE__, ger_num);
	g_sprintf(code, "%05ld", ger_num);

	return 0;
}

  static gboolean
_initialize_auth_info() {
  g_sprintf(g_veriCode, "%s", "N/A");
  g_sprintf(g_userId, "%s", "N/A");
  g_message("[WebRA] AUTH INFO initialized! CODE : [%s] ID : [%s]", g_veriCode, g_userId);
  return FALSE;
}


  WEBRA_HOST_RETURN_CODE
webra_api_user_change_pass_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;

  GTimeVal tvTemp;
  gchar login_group[128] = {0, };

  memset(&tvTemp, 0x00, sizeof(GTimeVal));
  memset(login_group, 0x00, sizeof(login_group));

  g_get_current_time(&tvTemp);

  guint login_idx = getUsrIndexAndGroup(webra_param_string("login_user"), login_group);
  guint pw_last_changed = webra_db_get_uint("usr.U%d.pw_last_changed", login_idx);
  guint init_pw_changed = webra_db_get_uint("usr.U%d.init_pw_changed", login_idx);
  gchar *password = webra_param_string("login_pass");

  gchar *old_pass = webra_param_string("old_login_pass");

  if(old_pass != NULL){
    gchar *old_db_pass = webra_db_get_string("usr.U%d.pass", login_idx);

    if( strcmp( old_db_pass, old_pass ) == 0 ){
      ;
    } else {
      return WEBRA_HOST_NOT_INITIALIZED_PASSWORD;
    }
  }

  webra_db_set_string("usr.U%d.pass", password, login_idx);
  webra_db_set_uint("usr.U%d.pw_last_changed", tvTemp.tv_sec, login_idx);
  webra_db_set_uint("usr.U%d.init_pw_changed", tvTemp.tv_sec, login_idx);

  webra_host_db_save(NF_SYSDB_CATE_USR);
  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_user_change_pass_status_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;

  gchar login_group[128] = {0, };
  memset(login_group, 0x00, sizeof(login_group));

  guint login_idx = getUsrIndexAndGroup(webra_param_string("login_user"), login_group);

  guint init_time = webra_db_get_uint("usr.U%d.init_pw_changed",login_idx);


  int usrcnt = webra_db_get_uint("usr.UCNT");
  int i = 0;
  int found = FALSE;
  gchar *userid = webra_param_string("login_user");

  if(userid == NULL){
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  for( i = 0 ; i < usrcnt ; i ++ ) {
    gchar *username = webra_db_get_string("usr.U%d.name", i);
    if( strcmp(username, userid) == 0 ){
      found = TRUE;
    }
  }

  if(found) {
    webra_return_uint("init_pw_changed", init_time);

    if(login_idx && init_time <= 0){
      webra_return_boolean("need_change",TRUE);
    } else {
      webra_return_boolean("need_change",FALSE);
    }
  } else {
    webra_return_uint("init_pw_changed", 0);
    webra_return_boolean("need_change",FALSE);
  }


  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_user_password_expired_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;

  gchar *login_user = webra_param_string("login_user");

  if(login_user == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  int pwexpired = scm_check_expired_user(login_user);
  //    pwexpired = 0; // FIXME!!!!
  webra_return_int("pwexpired", pwexpired);

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_user_send_auth_code_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar *email_address = webra_param_string("address");
  gchar text[512] = {0,};
  int login_idx;
  char userId[33] = {0,};

  login_idx = getLoginUserIndex(userId, 0);

  if(email_address == NULL || login_idx == -1 ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  memset(text, 0x00, sizeof(text));
  memset(g_veriCode, 0x00, sizeof(g_veriCode));
  memset(g_userId, 0x00, sizeof(g_userId));

  if( email_address != NULL ){
    _generate_verification_code(g_veriCode);
    g_sprintf(text, _trans_string_lang("[vendor] Please enter the certification number[%s]."), g_veriCode);
    scm_send_mail_verification_code(email_address,email_address, text);
    g_timeout_add_seconds(600, _initialize_auth_info, NULL);
  } else {
    _initialize_auth_info();
  }
  return ret;
}

WEBRA_HOST_RETURN_CODE
webra_api_user_init_send_auth_code_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar *email_address = webra_param_string("address");
  gchar text[512] = {0,};
  int result = 0;

  if(email_address == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  memset(text, 0x00, sizeof(text));
  memset(g_veriCode, 0x00, sizeof(g_veriCode));

  if( email_address != NULL ){
    _generate_verification_code(g_veriCode);
    g_sprintf(text, _trans_string_lang("[vendor] Please enter the certification number[%s]."), g_veriCode);
    result = scm_send_mail_verification_code(email_address,email_address, text);
    g_timeout_add_seconds(600, _initialize_auth_info, NULL);
  } else {
    _initialize_auth_info();
  }
  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_user_send_auth_code_for_findpw_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar *email_address = webra_param_string("address");
  gchar *userId = webra_param_string("userId");
  gchar *vendor = "";
  gchar userGroup[33] = {0,};
  gchar text[512] = {0,};
  gint user_idx = 0;

  gint fail_status = 0;

  user_idx = getUsrIndexAndGroup(userId, userGroup);
  vendor = webra_db_get_string("sys.info.vendor"); // get vendor
  
  if(email_address == NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  if( user_idx == -1 ){
    fail_status = -1; // fail : not registed user id 
    webra_return_int("fail_status", fail_status);
    return ret;
  }
  
  if( webra_db_get_boolean("usr.U%d.email_certification", user_idx) == FALSE && strcmp(vendor, "VIDECON") != 0) {
    fail_status = -2; // fail : not certified user 
    webra_return_int("fail_status", fail_status);
    return ret;
  }


  if( strcmp( email_address, webra_db_get_string("usr.U%d.email", user_idx) ) != 0 ){
    fail_status = -3; // fail : not correct registed email 
    webra_return_int("fail_status", fail_status);
    return ret;
  }

  webra_return_int("fail_status", 0);

  memset(text, 0x00, sizeof(text));
  memset(g_veriCode, 0x00, sizeof(g_veriCode));
  memset(g_userId, 0x00, sizeof(g_userId));

  _generate_verification_code(g_veriCode);
  g_sprintf(g_userId, "%s", userId);
  g_sprintf(text, _trans_string_lang("[vendor] Please enter the certification number[%s]."),g_veriCode);
  scm_send_mail_verification_code(email_address,email_address,text);
  g_timeout_add_seconds(600, _initialize_auth_info, NULL);
  
  return ret;
}



  WEBRA_HOST_RETURN_CODE
webra_api_user_check_auth_code_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar input_auth_codes[64] = {0, };
  int user_idx, is_save;
  char userId[33] = {0,};


  user_idx = getLoginUserIndex(userId, 0);

  memset(input_auth_codes, 0x00, sizeof(input_auth_codes));
  snprintf(input_auth_codes, sizeof(input_auth_codes), "%s", webra_param_string("input_auth_codes"));

  if(input_auth_codes==NULL ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  is_save = webra_param_boolean("is_save");

  if( strcmp( input_auth_codes, g_veriCode )==0 ){
    webra_return_boolean("authCodeFlag",TRUE);

    if( is_save == TRUE && user_idx != -1 ){ 
      // logined user email certifying at save
      if( webra_param_string("address") == NULL ){
        return WEBRA_HOST_RETURN_INTERNEL_ERROR;
      }
      webra_db_set_boolean("usr.U%d.email_certification", TRUE, user_idx);
      webra_db_set_string("usr.U%d.email", webra_param_string("address"), user_idx);
    }
  }else{
    webra_return_boolean("authCodeFlag", FALSE);
  } 


  webra_host_db_save(NF_SYSDB_CATE_USR);


  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_user_init_check_auth_code_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar input_auth_codes[64] = {0, };
  int is_save;

  memset(input_auth_codes, 0x00, sizeof(input_auth_codes));
  snprintf(input_auth_codes, sizeof(input_auth_codes), "%s", webra_param_string("input_auth_codes"));

  if(input_auth_codes==NULL ) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  is_save = webra_param_boolean("is_save");

  if( strcmp( input_auth_codes, g_veriCode )==0 ){
    webra_return_boolean("authCodeFlag",TRUE);

    if( is_save == TRUE){ 
      // logined user email certifying at save
      if( webra_param_string("address") == NULL ){
        return WEBRA_HOST_RETURN_INTERNEL_ERROR;
      }
      webra_db_set_boolean("usr.U%d.email_certification", TRUE, 0);
      webra_db_set_string("usr.U%d.email", webra_param_string("address"), 0);
    }
  }else{
    webra_return_boolean("authCodeFlag", FALSE);
  } 

  webra_host_db_save(NF_SYSDB_CATE_USR);

  return ret;
}

 WEBRA_HOST_RETURN_CODE
webra_api_user_get_question_data_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  int i;
  int user_count;
  int user_idx = -1;
  char buff[128];

  user_count = webra_db_get_uint("usr.UCNT");
  for (i = 0; i < user_count; i++) {
    if (webra_db_get_string("usr.U%d.name", i)){
      if (strcmp(webra_param_string("userId"), webra_db_get_string("usr.U%d.name", i)) == 0){
        user_idx = i;
        break;
      }
    }
  }

  if (user_idx < 0) {
    return WEBRA_HOST_NOT_EXIST_ID;
  }
  
  for (i = 0; i < QNA_COUNT; i++) {
    memset(buff, 0, sizeof(buff));
    sprintf(buff, "usr.U%d.question%d", user_idx, i);
    webra_return_uint("question%d", webra_db_get_uint(buff), i);
  }
  
  return ret;
}

 WEBRA_HOST_RETURN_CODE
webra_api_user_validate_question_data_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar answer_tmp[QNA_COUNT][65];
  int i, j;
  int user_count;
  int user_idx = -1;
  char buff[128];
  user_count = webra_db_get_uint("usr.UCNT");

  for (i = 0; i < user_count; i++) {
    if (webra_db_get_string("usr.U%d.name", i)){
      if (strcmp(webra_param_string("userId"), webra_db_get_string("usr.U%d.name", i)) == 0){
        user_idx = i;
        break;
      }
    }
  }

  if (user_idx < 0) {
    return WEBRA_HOST_NOT_EXIST_ID;
  }

  for (i = 0; i < QNA_COUNT; i++) {
    memset(&answer_tmp[i], 0x00, sizeof(65));
    for (j = 0; j < QNA_COUNT; j++) {
      memset(buff, 0, sizeof(buff));
      sprintf(buff, "usr.U%d.question%d", user_idx, i);
      if (webra_db_get_uint(buff) == webra_param_uint("question%d", j)) {
        g_stpcpy(answer_tmp[i], webra_param_string("answer%d", j));
        break;
      }
    }
  }

  for (i = 0; i < QNA_COUNT; i++) {
    if (!strlen(answer_tmp[i])) {
      return WEBRA_HOST_NOT_INITIALIZED_QUESTION;
    } 
  }

  for (i = 0; i < QNA_COUNT; i++) {
    memset(buff, 0, sizeof(buff));
    sprintf(buff, "usr.U%d.answer%d", user_idx, i);
    if (strcmp(webra_db_get_string(buff), answer_tmp[i]) != 0) {
      return WEBRA_HOST_NOT_INITIALIZED_ANSWER;
    }
  }

  memset(g_userId, 0x00, sizeof(g_userId));
  g_sprintf(g_userId, "%s", webra_db_get_string("usr.U%d.name", user_idx));
  
  return ret;
}

 WEBRA_HOST_RETURN_CODE
webra_api_user_change_email_status_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  int i;
  gint user_count=0;
  user_count = webra_db_get_uint("usr.UCNT");

  if(webra_param_boolean("change_email")==NULL) {
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }
  if(webra_param_boolean("change_email")){//?�메?�이 바뀌면 ?�증 받�? ?�음
      for(i=0; i<user_count; i++){
        webra_db_set_boolean("usr.U%d.email_certification", FALSE, i);
        //webra_return_boolean("email_certification_%d",FALSE,i);
        //webra_return_boolean("change_email",TRUE);
      }
    }

  return ret;
}

 WEBRA_HOST_RETURN_CODE
webra_api_user_put_log_func()
{
  GTimeVal curr_time;
  gchar log_param[128] = {0, };
  gchar remote_host[128] = {0, };
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  int i;
  guint change_count = 0;
  char *status = NULL;

  memset(remote_host, 0x00, sizeof(remote_host));

  g_get_current_time(&curr_time);
  g_snprintf(remote_host, sizeof(remote_host), "%s", webra_host_socket_get_header_remote_host());

  change_count = webra_param_uint("cnt");

  for(i = 0; i < change_count; i++) {
    memset(log_param, 0x00, sizeof(log_param));
    snprintf(log_param, sizeof(log_param), "%s@%s", webra_param_string("userid_%d", i), remote_host);
    
    status = webra_param_string("status_%d", i);

    if ( status != NULL ) {
      if( strcmp(status, "ADD") == 0 ) {
        nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_USER_ADD, log_param);
      } else if( strcmp(status, "DEL") == 0 ) {
        nf_eventlog_put_param( &curr_time, LT_SYSTEM_SETUP_CHANGED, 1, LP2_SYSTEM_SETUP_CHANGED_USER_DEL, log_param);
      }
    }

  }

  return ret;
}


 
 WEBRA_HOST_RETURN_CODE
 webra_api_user_auth_popup_hide_func()
 {
    int ret = WEBRA_HOST_RETURN_SUCCESS;
    int login_idx;
    char userId[33] = {0,};

    login_idx = getLoginUserIndex(userId, 0);
    g_message("[%s][%d] %s", __FUNCTION__, __LINE__);

    if( login_idx == -1 ){
      return WEBRA_HOST_RETURN_INTERNEL_ERROR;
    }

    webra_db_set_boolean("usr.U%d.certi_popup_hide", TRUE, login_idx);
        
    webra_host_db_save(NF_SYSDB_CATE_USR);

 
    return ret;
 }
 

  WEBRA_HOST_RETURN_CODE
webra_api_user_is_default_pw_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;
  gchar *pass = "";
  gboolean _enhanced_pw = FALSE;

  pass = webra_db_get_string("usr.U0.pass"); //get ADMIN PASSWORD

  if(strcmp(pass, "1234") == 0) {
    webra_return_boolean("is_default_pw", TRUE);
  } else {
    webra_return_boolean("is_default_pw", FALSE);
  }

  return ret;
}

  WEBRA_HOST_RETURN_CODE
webra_api_user_set_pass_for_initpw_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;

  GTimeVal tvTemp;
  gchar login_group[128] = {0, };
  int i;

  memset(&tvTemp, 0x00, sizeof(GTimeVal));
  memset(login_group, 0x00, sizeof(login_group));

  g_get_current_time(&tvTemp);
  
  // guint login_idx = getUsrIndexAndGroup(webra_param_string("login_user"), login_group);
  guint login_idx = 0;
  guint pw_last_changed = webra_db_get_uint("usr.U%d.pw_last_changed", login_idx);
  guint init_pw_changed = webra_db_get_uint("usr.U%d.init_pw_changed", login_idx);
  gchar *password = webra_param_string("login_pass");
  gchar *old_db_pass = webra_db_get_string("usr.U%d.pass", login_idx);
  gchar *email = webra_param_string("login_email");

  if(pw_last_changed == 0 && init_pw_changed == 0 && strcmp(old_db_pass, "1234") == 0) {
    scm_boot_service(INFY_USERINFO_INIT_BY_WEB);
  } else {
    return WEBRA_HOST_NOT_INITIALIZED_PASSWORD;
  }

  webra_db_set_string("usr.U%d.pass", password, login_idx);
  webra_db_set_uint("usr.U%d.pw_last_changed", tvTemp.tv_sec, login_idx);
  webra_db_set_uint("usr.U%d.init_pw_changed", tvTemp.tv_sec, login_idx);
  if(email != NULL) {
    webra_db_set_string("usr.U%d.email", email, login_idx);
  }

  if(webra_param_string("answer0") != NULL) {
    if(strlen(webra_param_string("answer0"))){
      for(i = 0; i < QNA_COUNT; i++) {
        webra_db_set_uint("usr.U%d.question%d", webra_param_uint("question%d", i), 0, i);
        webra_db_set_string("usr.U%d.answer%d", webra_param_string("answer%d", i), 0, i);
      }
    }
  }

  webra_host_db_save(NF_SYSDB_CATE_USR);
  return ret;
}


  WEBRA_HOST_RETURN_CODE
webra_api_user_set_pass_for_findpw_func()
{
  int ret = WEBRA_HOST_RETURN_SUCCESS;

  GTimeVal tvTemp;
  gchar login_group[128] = {0, };

  memset(&tvTemp, 0x00, sizeof(GTimeVal));
  memset(login_group, 0x00, sizeof(login_group));

  g_get_current_time(&tvTemp);

  gchar *password = webra_param_string("user_pass");
  gchar *auth_codes = webra_param_string("auth_codes");
  gchar *user_id = webra_param_string("user_id");
  gboolean recoveryType = webra_param_boolean("recoveryType");
  guint login_idx = getUsrIndexAndGroup(user_id, login_group);
  guint pw_last_changed = webra_db_get_uint("usr.U%d.pw_last_changed", login_idx);
  guint init_pw_changed = webra_db_get_uint("usr.U%d.init_pw_changed", login_idx);
  guint codes_len;
  gboolean id_check = FALSE;
  gboolean code_check = FALSE;

  if(strcmp(user_id, g_userId) == 0) {
    id_check = TRUE;
  }

  if(strlen(auth_codes)) {
    codes_len = strlen(auth_codes);
    if(strcmp(auth_codes, g_veriCode) == 0) {
      code_check = TRUE;
    }
  } else {
    if(recoveryType) {
      code_check = TRUE;
      codes_len = 0;
    }
  }

  if((codes_len == 0 || codes_len == 5) && (id_check == TRUE) && (code_check == TRUE) ) {
    webra_db_set_string("usr.U%d.pass", password, login_idx);
    webra_db_set_uint("usr.U%d.pw_last_changed", tvTemp.tv_sec, login_idx);
    webra_db_set_uint("usr.U%d.init_pw_changed", tvTemp.tv_sec, login_idx);
  } else {
    _initialize_auth_info();
    return WEBRA_HOST_RETURN_INTERNEL_ERROR;
  }

  _initialize_auth_info();

  webra_host_db_save(NF_SYSDB_CATE_USR);
  return ret;
}
  WEBRA_HOST_RETURN_CODE
webra_api_user_check_password_func()
{
  guint userIndex = -1;
  gchar userId[33] = {0,};
  gchar userGroup[33] = {0,};
  gchar paramPassword[33] = {0,};
  gchar databasePassword[33] = {0,};
  WEBRA_HOST_RETURN_CODE returnCode = WEBRA_HOST_RETURN_NO_AUTH;

  snprintf(userId, sizeof(userId), webra_param_string("userId"));
  userIndex = getUsrIndexAndGroup(userId, userGroup);

  if(userIndex >= 0) {
    snprintf(paramPassword, sizeof(paramPassword), webra_param_string("password"));
    snprintf(databasePassword, sizeof(databasePassword), webra_db_get_string("usr.U%d.pass", userIndex));

    if (strcmp(paramPassword, databasePassword) == 0) {
      returnCode = WEBRA_HOST_RETURN_SUCCESS;
    }
  };

  return returnCode;
}

  WEBRA_HOST_RETURN_CODE
webra_api_user_check_password_current_user_func()
{
  guint loginUserIndex = -1;
  gchar loginUserId[33] = {0,};
  gchar loginUserGroup[33] = {0,};
  gchar paramPassword[33] = {0,};
  gchar databasePassword[33] = {0,};
  WEBRA_HOST_RETURN_CODE returnCode = WEBRA_HOST_RETURN_NO_AUTH;

  loginUserIndex = getLoginUserIndex(loginUserId, loginUserGroup);

  if(loginUserIndex >= 0) {
    snprintf(paramPassword, sizeof(paramPassword), webra_param_string("password"));
    snprintf(databasePassword, sizeof(databasePassword), webra_db_get_string("usr.U%d.pass", loginUserIndex));

    if (strcmp(paramPassword, databasePassword) == 0) {
      returnCode = WEBRA_HOST_RETURN_SUCCESS;
    }
  };

  return returnCode;
}
