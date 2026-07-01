/*
 * Copyright 2008 The qDecoder Project. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE QDECODER PROJECT ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE QDECODER PROJECT BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "qdecoder.h"

#define BASEPATH "/tmp/uploaded_sysdb.ndb"
#define FILE_MAX_SIZE (1024*1024) // 1 MB

  void
log_message(const char *fmt, ...) {
  char buff[512] = {0,};
  char sys_buff[600] = {0,};

  va_list arg;
  va_start(arg, fmt);
  vsprintf(buff, fmt, arg);
  va_end(arg);

  snprintf(sys_buff, sizeof(sys_buff)-1, "echo \"[WEBRA_DEBUG] %s\" > /dev/pts/0", buff);

  system(sys_buff);
}

void print_error(qentry_t *req, const char *errTxt)
{
  //qcgires_error(req, errTxt);

  qcgires_error(req, "<html><body>");
  qcgires_error(req, "<script type='text/javascript'>");
  qcgires_error(req, "alert('%s');", errTxt);
  qcgires_error(req, "parent.printErrorMsg('%s');", errTxt);
  qcgires_error(req, "</script>");
  qcgires_error(req, "</body>");
  qcgires_error(req, "</html>");
}

int main(void)
{
  while (FCGI_Accept() >= 0)
  {
    qentry_t *req = qcgireq_parse(NULL, Q_CGI_ALL);

    if( req == NULL ) {
      log_message("%d", __LINE__);
      return 1;
    }

    const char *filedata	= req->getstr(req, "setupFileUpload", false);

    int filelength			= req->getint(req, "setupFileUpload.length");

    const char *filename	= req->getstr(req, "setupFileUpload.filename", false);

    log_message("%s %d", filename, filelength);

    if (filename == NULL || filelength == 0) {
      print_error(req, "LTXT_ERR_SETUPIMPORT_NOTSELECTED");
      req->free(req);
      req = NULL;
    }

    if (filelength > FILE_MAX_SIZE) {
      print_error(req, "LTXT_ERR_SETUPIMPORT_TOOLARGE");

      req->free(req);
      req = NULL;
    }

    char filepath[50];
    sprintf(filepath, "%s", BASEPATH);

    if (qfile_save(filepath, filedata, filelength, false) < 0) {
      req->free(req);
      req = NULL;
    }

    qcgires_setcontenttype(req, "text/html");
#if 0
    qcgires_error(req, "<html><body>");
    qcgires_error(req, "<script type='text/javascript'>");
    qcgires_error(req, "parent.applySetupFile();");
    qcgires_error(req, "</script>");
    qcgires_error(req, "</body></html>");
#else
    printf("errcode=0");
#endif

    req->free(req);
    req = NULL;
  }

  return 0;
}
