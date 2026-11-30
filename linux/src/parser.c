#include "parser.h"
#include <string.h>
#include <errno.h>
#include <stdlib.h>


parse_result_t parse_line(const char *line, reading_t *out) {
  const char *prefix = "TEMP=";
  size_t prefix_len = strlen(prefix);

  if (strncmp(line, prefix, prefix_len) != 0)
    return PARSE_NOT_DATA;

  const char *p = line + prefix_len;

  char *end;
  errno = 0;
  long temp = strtol(p, &end, 10);

  if (end == p)
    return PARSE_MALFORMED;
  if (errno == ERANGE)
    return PARSE_MALFORMED;
  if (temp < INT32_MIN || temp > INT32_MAX)
    return PARSE_MALFORMED;
  
  const char *hum_label = ",HUM=";
  size_t hum_len = strlen(hum_label);

  if (strncmp(end, hum_label, hum_len) != 0)
    return PARSE_MALFORMED;
  
  p = end + hum_len;

  if (*p < '0' || *p > '9')
    return PARSE_MALFORMED;

  errno = 0;
  unsigned long hum = strtoul(p, &end, 10);

  if (end == p)
    return PARSE_MALFORMED;
  if (errno == ERANGE)
    return PARSE_MALFORMED;
  if (hum > UINT32_MAX)
    return PARSE_MALFORMED;

  const char *press_label = ",PRESS=";
  size_t press_len = strlen(press_label);

  if (strncmp(end, press_label, press_len) != 0)
    return PARSE_MALFORMED;

  p = end + press_len;

  if (*p < '0' || *p > '9')
    return PARSE_MALFORMED;

  errno = 0;
  unsigned long press = strtoul(p, &end, 10);

  if (end == p)
    return PARSE_MALFORMED;
  if (errno == ERANGE)
    return PARSE_MALFORMED;
  if (press > UINT32_MAX)
    return PARSE_MALFORMED;
  
  if (*end != '\0')
    return PARSE_MALFORMED;

  out->temp_centi_c = temp;
  out->hum_milli_pct = hum;
  out->press_pa = press;

  return PARSE_OK;
}
