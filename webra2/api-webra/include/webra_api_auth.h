#ifndef __WEBRA_HOST_AUTH_H__
#define __WEBRA_HOST_AUTH_H__

#include "webra_host.h"
#include "webra_host_db.h"

// bitmask
typedef enum _WEBRA_GROUP_E {
  WEBRA_GROUP_NONE    = 1 << 0,
  WEBRA_GROUP_USER    = 1 << 1,
  WEBRA_GROUP_MANAGER = 1 << 2,
  WEBRA_GROUP_ADMIN   = 1 << 3
} WEBRA_GROUP;

// bitmask
typedef enum _WEBRA_GROUP_AUTHORITY_E {
  WEBRA_GROUP_AUTH_NONE           = 0,
  WEBRA_GROUP_AUTH_SEARCH         = 1 << 0,
  WEBRA_GROUP_AUTH_ARCHIVING      = 1 << 1,
  WEBRA_GROUP_AUTH_SYSTEM_SETUP   = 1 << 2,
  WEBRA_GROUP_AUTH_RECORD_SETUP   = 1 << 3,
  WEBRA_GROUP_AUTH_EVENT_CONTROL  = 1 << 4,
  WEBRA_GROUP_AUTH_LISTEN_AUDIO   = 1 << 5,
  WEBRA_GROUP_AUTH_MIC            = 1 << 6,
  WEBRA_GROUP_AUTH_REMOTE_LOG_IN  = 1 << 7,
  WEBRA_GROUP_AUTH_SHUTDOWN       = 1 << 8
} WEBRA_GROUP_AUTH;


#endif // __WEBRA_HOST_AUTH_H__