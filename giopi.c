// GioPi - Chudnovsky binary split algorithm Pi calculation
//         Based on the gmp-chudnovsky.c code created/modified as below

/* Pi computation using Chudnovsky's algortithm.
 *
 * Copyright 2002, 2005 Hanhong Xue (macroxue at yahoo dot com)
 *
 * Slightly modified 2005 by Torbjorn Granlund to allow more than 2G digits
 * to be computed.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHORS ``AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO
 * EVENT SHALL THE AUTHORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "giopi.h"

char *prog_name;

// getdigits.c
void getdigits(char *input, LONGTYPE *result);

// logging.c
void loginit(char *logfile, bool keeplog);
char * longform(char *fmt, ...);
void logthis(char *filename, char *fmt, ...);
void logdone();

// split.c
void split(LONGTYPE digits, LONGTYPE terms, LONGTYPE depth);

// tmpfiles.c
void raw_import(LONGTYPE pass, mpz_t p, mpz_t q, mpz_t t);
void tidy_pass_files(LONGTYPE first, LONGTYPE final);

// divide.c
void divide(mpf_t r, mpf_t y, mpf_t x);

// root10005.c
void square_root(mpf_t r, LONGTYPE x);

// output.c
void writeraw(mpf_t result, char *outfile, LONGTYPE digits);
void writegmp(mpf_t result, char *outfile, LONGTYPE digits);
void writetxt(mpf_t result, char *outfile, LONGTYPE digits);

// getopt_long structures
char          *short_options = "d:ngrkh?";
struct option long_options[] = {
  {"digits",  required_argument,  0,  'd'},
  {"DIGITS",  required_argument,  0,  'd'},
  {"noout",   no_argument,        0,  'n'},
  {"NOOUT",   no_argument,        0,  'n'},
  {"raw",     no_argument,        0,  'r'},
  {"RAW",     no_argument,        0,  'r'},
  {"gmp",     no_argument,        0,  'g'},
  {"GMP",     no_argument,        0,  'g'},
  {"help",    no_argument,        0,  'h'},
  {"HELP",    no_argument,        0,  'h'},
  {0,         0,                  0,  0}
};

void usage() {
  printf("%s [-d/--digits] digits [-n|--noout] [-r|--raw] [-h|--help]\n", prog_name);
  printf("\n");
  printf("-d digits / --digits digits / digits\n");
  printf("  Desired digits (prompted if digits not specified)\n");
  printf("  (digit-only used in preference to others, otherwise last value specified used)\n");
  printf("\n");
  printf("-n / --noout\n");
  printf("  Skip output file (useful for timing runs)\n");
  printf("\n");
  printf("-r / --raw\n");
  printf("  Generate raw output rather than text (for raw2txt to handle)\n");
  printf("\n");
  printf("-h / --help\n");
  printf("  Print this help text\n");
}

int main(int argc, char *argv[]) {
  LONGTYPE  digits, bits, depth, terms, count, value;
  clock_t   start_time, inter_time;
  char      logfile[NAMESIZE], outfile[NAMESIZE];
  bool      savevalue, rawoutput, gmpoutput;
  int       option, option_index;
  mpf_t     tmpfloat, result;
  mpz_t     pp, qq;

  prog_name = argv[0];

  digits = 0;
  savevalue = true;
  rawoutput = false;
  gmpoutput = false;

  while((option = getopt_long(argc, argv, short_options, long_options, &option_index)) != -1) {
    switch(option) {
      case 'd':
        getdigits(optarg, &value);
        if (value > 0) { digits = value; }
        break;
      case 'n':
        savevalue = false;
        break;
      case 'r':
        rawoutput = true;
        break;
      case 'g':
        gmpoutput = true;
        break;
      case 'h':
      case '?':
      default:
        usage();
        return EXIT_SUCCESS;
    }
  }

  for ( ; optind < argc ; optind++) {
    getdigits(argv[optind], &value);
    if (value > 0) { digits = value; }
  }

  if (digits == 0) {
    printf("Digits? ");
    scanf(longform("%%%s", LONGFORM), &digits);
    if (digits == 0) {
      printf("ERROR: Invalid digit count specified\n\n");
      usage();
      return EXIT_FAILURE;
    }
  }

  if (rawoutput) {
    sprintf(outfile, longform("%%%s.raw", LONGFORM), digits);
  } else {
    sprintf(outfile, longform("%%%s.txt", LONGFORM), digits);
  }
  sprintf(logfile, longform("%%%s.log", LONGFORM), digits);
  loginit(logfile, false);

  terms = (digits / DIGITS_PER_ITER) + 1;
  depth = 1;
  while ((1L << depth) < terms) { depth++; }
  depth++;

  // prepare
  tidy_pass_files(0,10);

  logthis(logfile, "Build:  %s (%s - %s)\n", BUILDNAME, BUILDDATE, BUILDTYPE);
  logthis(logfile, longform("Digits: %%%s\n", LONGFORM), digits);
  logthis(logfile, longform("Terms:  %%%s\n", LONGFORM), terms);

  // binary split
  start_time = clock();
  logthis(logfile, "Split:\r");
  split(digits, terms, depth);
  logthis(logfile, "Split:    %12.2f seconds\n", (double)(clock() - inter_time) / CLOCKS_PER_SEC);

  // final steps
  inter_time = clock();
  logthis(NULL, "Divide:\r");

  // convert integers to floats
  mpf_set_default_prec(digits * BITS_PER_DIGIT + LEEWAY);
  mpz_inits(pp, qq, NULL);
  raw_import(9, pp, qq, NULL);

  // big divide
  mpz_addmul_ui(qq, pp, B);
  mpf_init(result);
  mpf_set_z(result, qq);
  mpz_clear(qq);

  mpf_init(tmpfloat);
  mpz_mul_ui(pp, pp, C12);
  mpf_set_z(tmpfloat, pp);
  mpz_clear(pp);

  divide(result, tmpfloat, result);
  logthis(logfile, "Divide:   %12.2f seconds\n", (double)(clock() - inter_time) / CLOCKS_PER_SEC);

  // big square root
  inter_time = clock();
  logthis(NULL, "Root:\r");
  square_root(tmpfloat, C);
  logthis(logfile, "Root:     %12.2f seconds\n", (double)(clock() - inter_time) / CLOCKS_PER_SEC);

  // big multiply
  logthis(NULL, "Multiply:\r");
  mpf_mul(result, tmpfloat, result);
  mpf_clear(tmpfloat);
  logthis(logfile, "Multiply: %12.2f seconds\n", (double)(clock() - inter_time) / CLOCKS_PER_SEC);
  logthis(logfile, "Result:   %12.2f seconds\n", (double)(clock() - start_time) / CLOCKS_PER_SEC);

  // output pi
  if (savevalue) {
    inter_time = clock();
    logthis(logfile, "\n");
    logthis(NULL, "Write:\r");
    if (rawoutput) {
      writeraw(result, outfile, digits);
    } else if (gmpoutput) {
      writegmp(result, outfile, digits);
    } else {
      writetxt(result, outfile, digits);
    }
    logthis(logfile, "Write:    %12.2f seconds\n", (double) (clock() - inter_time) / CLOCKS_PER_SEC);
    logthis(logfile, "Total:    %12.2f seconds\n", (double) (clock() - start_time) / CLOCKS_PER_SEC);
  }

  // tidy up
  tidy_pass_files(0,10);
  logdone();

  exit(EXIT_SUCCESS);
}
