#ifndef _biz_config
#define _biz_config

#define UDS_IP			"biz.ppurio.com"    /* 다우기술 서버의 IP (biz.ppruio.com = 211.189.43.25) */
#define UDS_SEND_PORT	"5000"              /* 메시지를 전송할 포트 (5000 또는 15001) */
#define UDS_RECV_PORT	"5100"              /* 리포트를 수신할 포트 (5100 또는 15100) */
#define UDS_ID			"itxsecurity"           /* 계정. 아이디 */
#define UDS_PW			"#b6796880"           /* 계정. 비밀번호 */

#define FILE_PATH		"./UDS_LIB/spool"    /* 전송할 파일 경로 (절대 경로) */
#define BLK_PATH		"./UDS_LIB/blk"      /* 블랙리스트 파일 경로 (절대 경로) */

#define LOG_ENABLE		"Y"                 /* Console 로그 설정 */

#endif
