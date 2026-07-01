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
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "qDecoder.h"

#define BASEPATH "/tmp/uploaded_sysdb.ndb"
#define FILE_MAX_SIZE (1024*1024) // 1 MB

void print_error(const char *errTxt)
{
  printf("<html><body>");
  printf("<script type='text/javascript'>");
  printf("alert('%s');", errTxt);
  printf("parent.printErrorMsg('%s');", errTxt);
  printf("</script>");
  printf("</body>");
  printf("</html>");
}

int main(void)
{
  Q_ENTRY *req = qCgiRequestParseQueries(NULL,"POST");

  const char *filedata	= qEntryGetStr(req, "setupFileUpload");
  int filelength			= qEntryGetInt(req, "setupFileUpload.length");
  const char *filename	= qEntryGetStr(req, "setupFileUpload.filename");

  if (filename == NULL || filelength == 0) {
    print_error("LTXT_ERR_SETUPIMPORT_NOTSELECTED");
    qEntryFree(req);
    return 0;
  }

  if (filelength > FILE_MAX_SIZE) {
    print_error("LTXT_ERR_SETUPIMPORT_TOOLARGE");
    qEntryFree(req);
    return 0;
  }

  char filepath[50];
  sprintf(filepath, "%s", BASEPATH);

  if (qFileSave(filepath, filedata, filelength, false) < 0) {
    qEntryFree(req);
    return 0;
  }

  qEntryFree(req);

#if 0
  printf("<html><body>");
  printf("<script type='text/javascript'>");
  printf("parent.applySetupFile();");
  printf("</script>");
  printf("</body></html>");
#else
  printf("errcode=0");
#endif

  return 0;
}
