#define _POSIX_C_SOURCE 200809L

#include "logger.h"
#include <sys/stat.h>
#include <errno.h>

int logger_open(logger_t *lg, const char *path) {
  lg->fp = fopen(path, "a");
  if (lg->fp == NULL) {
    return -1;
  }

  struct stat st;
  if (fstat(fileno(lg->fp), &st) == -1) {
    goto fail;
  }

  if (st.st_size == 0) {
    if (fputs("timestamp,temp_c,hum_pct,press_hpa\n", lg->fp) == EOF) {
      goto fail;
    }
  }

  if (fflush(lg->fp) == EOF) {
    goto fail;
  }

  return 0;

fail:
  {
    int saved = errno;
    fclose(lg->fp);
    lg->fp = NULL;
    errno = saved;
  }
  return -1;
}

void logger_close(logger_t *lg) {
  if (lg->fp == NULL) {
    return;
  }

  fclose(lg->fp);
  lg->fp = NULL;
}
