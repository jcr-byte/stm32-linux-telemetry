#ifndef PARSER_H
#define PARSER_H

#include <stdint.h>

typedef struct {
  int32_t temp_centi_c;    /* 2350   = 23.50 °C    */
  uint32_t press_pa;       /* 101280 = 1012.80 hPa */
  uint32_t hum_milli_pct;  /* 42100  = 42.100 %RH  */
} reading_t;

typedef enum {
  PARSE_OK,
  PARSE_NOT_DATA,
  PARSE_MALFORMED,
} parse_result_t;

parse_result_t parse_line(const char *line, reading_t *out);

#endif
