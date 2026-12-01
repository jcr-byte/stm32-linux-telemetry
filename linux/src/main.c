#include "serial.h"
#include "linebuf.h"
#include "parser.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  const char *path = argc > 1 ? argv[1] : "/dev/ttyACM0";

  int fd = serial_open(path);
  if (fd < 0) {
    perror(path);
    return EXIT_FAILURE;
  }
  fprintf(stderr, "opened %s\n", path);

  char buf[256];
  linebuf_t lb;
  linebuf_init(&lb);
  for (;;) {
    size_t n;
    serial_result_t r = serial_read(fd, buf, sizeof buf, 1000, &n);

    switch (r) {
    case SERIAL_DATA:
      for (size_t i = 0; i < n; ++i) {
          const char *line;
          linebuf_result_t r2 = linebuf_feed(&lb, buf[i], &line);
          if (r2 == LINEBUF_LINE) {
            reading_t reading;

            parse_result_t pr = parse_line(line, &reading);
            if (pr == PARSE_NOT_DATA) {
              fprintf(stderr, "firmware: \"%s\"\n", line);
            }
            if (pr == PARSE_MALFORMED) {
              fprintf(stderr, "malformed: \"%s\"\n", line);
            }
            if (pr == PARSE_OK) {
              if (!reading_valid(&reading)) {
                fprintf(stderr, "out of range: \"%s\"\n", line);
              } else {
                  int32_t t = reading.temp_centi_c;
                  const char *sign = t < 0 ? "-" : "";
                  uint32_t t_abs = t < 0 ? (uint32_t)-t : (uint32_t)t;

                  fprintf(stdout,
                          "%s%" PRIu32 ".%02" PRIu32 " C  "
                          "%" PRIu32 ".%03" PRIu32 " %%RH  "
                          "%" PRIu32 ".%02" PRIu32 " hPa\n",
                          sign, t_abs / 100, t_abs % 100,
                          reading.hum_milli_pct / 1000, reading.hum_milli_pct % 1000,
                          reading.press_pa / 100, reading.press_pa % 100);
                }
              }
          }
          if (r2 == LINEBUF_OVERFLOW) {
            fprintf(stderr, "overflow\n");
          }
        }
      break;
    case SERIAL_TIMEOUT:
      fprintf(stderr, "(timeout)\n");
      break;
    case SERIAL_DISCONNECTED:
      fprintf(stderr, "disconnected\n");
      serial_close(fd);
      return EXIT_FAILURE;
    case SERIAL_ERROR:
      perror("serial_read");
      serial_close(fd);
      return EXIT_FAILURE;
    }
  }
}
