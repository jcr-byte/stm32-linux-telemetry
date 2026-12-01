#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>

typedef struct {
  FILE *fp;
} logger_t;

int logger_open(logger_t *lg, const char *path);
void logger_close(logger_t *lg);

#endif
