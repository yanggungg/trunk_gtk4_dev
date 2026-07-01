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
#include "jansson.h"
#include <fcgi_stdio.h>
#include <stdarg.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#include <glib.h>
#include <glib/gstdio.h>

#include "qdecoder.h"

#define MAX_FILES   10

#define BASEPATH    "/tmp/upload"

  ssize_t
savefile(const char *filepath, const void *buf, size_t size)
{

  int fd = open(filepath,
      O_CREAT|O_WRONLY|O_TRUNC, S_IRUSR|S_IWUSR|S_IRGRP|S_IROTH);
  if (fd < 0) return -1;

  ssize_t count = write(fd, buf, size);
  close(fd);

  return count;
}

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

  void
myres_response(qentry_t *req, const char *fmt, ...) {
  char buff[512] = {0,};

  va_list arg;
  va_start(arg, fmt);
  vsprintf(buff, fmt, arg);
  va_end(arg);

  printf("Content-type: text/html\r\nStatus: 200 OK\r\n\r\n");
  printf(buff);

  return;
}

  void
myres_error(qentry_t *req, const char *fmt, ...) {
  char buff[512] = {0,};

  va_list arg;
  va_start(arg, fmt);
  vsprintf(buff, fmt, arg);
  va_end(arg);

  printf("Content-type: text/html\r\nStatus: 400 Bad Request\r\n\r\n");
  printf(buff);

  return;
}

int main(int argc, char *argv[])
{
  int i;
  json_t *json_uploads;

  if (g_file_test(BASEPATH, G_FILE_TEST_EXISTS))
  {
    g_remove(BASEPATH);
  }

  g_mkdir(BASEPATH, 0700);

  while (FCGI_Accept() >= 0)
  {
    json_uploads = json_object();

    qentry_t *req = qcgireq_setoption(NULL, false, BASEPATH, 300);
    if (req == NULL) {
      myres_error(req, "Can't set option.");
      goto error;
    }

    req = qcgireq_parse(req, Q_CGI_ALL);
    if (req == NULL) {
      myres_error(req, "Server error.");
      goto error;
    }

    /*
    // get queries
    const char *text = req->getstr(req, "text", false);
    if (text == NULL) myres_error(req, "Invalid usages.");
    */

    int numFiles = 0;
    for (i = 0; i < MAX_FILES; i++) {
      char name[32+1];
      sprintf(name, "file%d.length", i);
      int length =  req->getint(req, name);
      sprintf(name, "file%d.filename", i);
      const char *filename = req->getstr(req, name, false);

      if (length > 0) {
        sprintf(name, "file%d", i);
        const char *filedata = req->getstr(req, name, false);
        sprintf(name, "file%d.contenttype", i);
        // const char *contenttype = req->getstr(req, name, false);

        char newpath[1024];
        sprintf(newpath, "%s/%s", BASEPATH, filename);

        log_message("%s FILE[%d] DATA[%p] NEWPATH[%s] length  %d", argv[0], i, filedata, newpath, length);

        if (savefile(newpath, filedata, length) < 0) {
          myres_error(req, "File(%s) open fail. Please make sure CGI or directory has right permission.",
              newpath);
          goto error;
        }
        /*
        if (rename(savepath, newpath) == -1) {
          myres_error(req, "Can't move uploaded file %s to %s", savepath, newpath);
          goto error;
        }
        */

        sprintf(name, "file%d", i);
        json_object_set(json_uploads, name, json_string(newpath));

        numFiles++;
      } else {
        log_message("%s FILE[%d] name[%s] length  %d", argv[0], i, filename, length);
      }
    }
    gchar *dump = json_dumps(json_uploads, JSON_COMPACT);
    log_message(dump);

    myres_response(req, dump);
    g_free(dump);

    json_decref(json_uploads);

error:
    req->free(req);
    req = NULL;
  }
  return 0;
}

