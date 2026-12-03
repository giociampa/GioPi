// GioPi - Chudnovsky binary split algorithm Pi calculation
//         Based on the gmp-chudnovsky.c code created/modified as below

/* Pi computation using Chudnovsky's algortithm.
 *
 * Copyright 2002, 2005 Hanhong Xue (macroxue at yahoo dot com)
 *
 * Slightly modified 2005 by Torbjorn Granlund to allow more than 2G digits
 *   to be computed.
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

/*///////////////////////////////////////////////////////////////////////////*/

// getdigits.c
void getdigits(char *input, unsigned long *result);
void getsplits(char *input, unsigned long *result);

// logging.c
void loginit(char *logfile, bool keeplog);
void logthis(char *filename, char *fmt, ...);
void logdone();

// split.c
void split(unsigned long digits, unsigned long terms, unsigned long depth, unsigned long splits);

// tmpfiles.c
void raw_import(unsigned long pass, mpz_t p, mpz_t q, mpz_t t);
void tidy_pass_files(unsigned long limit);

// divide.c
void divide(mpf_t r, mpf_t y, mpf_t x);

// root10005.c
void square_root(mpf_t r, unsigned long x);

// output.c
void writeraw(mpf_t result, char *outfile, unsigned long digits);
void writegmp(mpf_t result, char *outfile, unsigned long digits);
void writetxt(mpf_t result, char *outfile, unsigned long digits);

// getopt_long structures
char          *short_options = "d:s:1248ngrh?";
struct option long_options[] = {
  {"digits",  required_argument,  0,  'd'},
  {"DIGITS",  required_argument,  0,  'd'},
  {"splits",  required_argument,  0,  's'},
  {"SPLITS",  required_argument,  0,  's'},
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
  printf("%s [-d/--digits] digits [-1/-2/-4/-8] [--splits splits] [-n] [--noout] [-r] [--raw] [-h] [--help]\n", prog_name);
  printf("\n");
  printf("-d digits / --digits digits / digits\n");
  printf("  Desired digits (prompted if digits not specified)\n");
  printf("  (digit-only used in preference to others, otherwise last value specified used)\n");
  printf("\n");
  printf("-1 / -2 / -4 / -8 / --splits splits\n");
  printf("  Use 1/2/4/8 way version of the binary split (default = 2, any other value ignored)\n");
  printf("\n");
  printf("-n / --noout\n");
  printf("  Skip output file (useful for timing runs)\n");
  printf("\n");
  printf("-r / --raw\n");
  printf("  Generate raw output rather than text\n");
  printf("\n");
  printf("-h / --help\n");
  printf("  Print this help text\n");
}

int main(int argc, char *argv[]) {
  unsigned long	digits, splits, bits, depth, terms, count, value;
  clock_t				start_time, inter_time;
  char					logfile[NAMESIZE], outfile[NAMESIZE];
  bool					savevalue, rawoutput, gmpoutput;
  int						option, option_index;
  mpf_t					tmpfloat, result;
  mpz_t					pp, qq;

  prog_name = argv[0];

  digits = 0;
  splits = 2;
  savevalue = true;
  rawoutput = false;
  gmpoutput = false;

  while((option = getopt_long(argc, argv, short_options, long_options, &option_index)) != -1) {
    switch(option) {
      case 'd':
        getdigits(optarg, &value);
        if (value > 0) { digits = value; }
        break;
      case 's':
        getsplits(optarg, &value);
        if (value > 0) { splits = value; }
        break;
      case '1':
        splits = 1;
        break;
      case '2':
        splits = 2;
        break;
      case '4':
        splits = 4;
        break;
      case '8':
        splits = 8;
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
    scanf("%lu", &digits);
    if (digits == 0) {
      printf("ERROR: Invalid digit count specified\n\n");
      usage();
      return EXIT_FAILURE;
    }
  }

  sprintf(logfile, "%lu.log", digits);
  loginit(logfile, false);
  if (rawoutput) {
    sprintf(outfile, "%lu.raw", digits);
  } else {
    sprintf(outfile, "%lu.txt", digits);
  }

  terms = digits / DIGITS_PER_ITER;
  depth = 1;
  while ((1L << depth) < terms) { depth++; }
  depth++;

  logthis(logfile, "Build:  %s (%s - %s)\n", BUILDNAME, BUILDDATE, BUILDTYPE);
  logthis(logfile, "Digits: %lu\n", digits);
  logthis(logfile, "Terms:  %lu\n\n", terms);

  //binary split
  start_time = clock();
  logthis(logfile, "Split:\r");
  split(digits, terms, depth, splits);
  logthis(logfile, "Split:    %12.2f seconds\n", (double)(clock() - inter_time) / CLOCKS_PER_SEC);

  //final steps
  inter_time = clock();
  logthis(NULL, "Divide:\r");

  //convert integers to floats
  mpf_set_default_prec((long int)(digits * BITS_PER_DIGIT + LEEWAY));
  mpz_inits(pp, qq, NULL);
  raw_import(9, pp, qq, NULL);
  // final divide
  mpz_addmul_ui(qq, pp, B);
  mpz_mul_ui(pp, pp, C / D);
  mpf_init(tmpfloat);
  mpf_set_z(tmpfloat, pp);
  mpz_clear(pp);
  mpf_init(result);
  mpf_set_z(result, qq);
  mpz_clear(qq);
  divide(result, tmpfloat, result);
  logthis(logfile, "Divide:   %12.2f seconds\n", (double)(clock() - inter_time) / CLOCKS_PER_SEC);

  // final square root
  inter_time = clock();
  logthis(NULL, "Root:\r");
  square_root(tmpfloat, C);
  logthis(logfile, "Root:     %12.2f seconds\n", (double)(clock() - inter_time) / CLOCKS_PER_SEC);

  // final multiply
  logthis(NULL, "Multiply:\r");
  mpf_mul(result, tmpfloat, result);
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
  logdone();

  exit(EXIT_SUCCESS);
}
