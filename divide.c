#include "giopi.h"

// logging.c
void logthis(char *filename, char *fmt, ...);

void divide(mpf_t r, mpf_t y, mpf_t x) {
  mpf_div(r, y, x);
}
