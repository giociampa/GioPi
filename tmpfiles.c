#include "giopi.h"

// logging.c
void logthis(char  * filename, char  * fmt, ...);

void raw_export(uint64_t pass, mpz_t p, mpz_t q, mpz_t t) {
  char  tmpfile[NAMESIZE];
  FILE  *tmphand;

  if (p) {
    sprintf(tmpfile, "pass-%llu-p.tmp", pass);
    tmphand = fopen(tmpfile, "wb");
    mpz_out_raw(tmphand, p);
    fclose(tmphand);
  }

  if (q) {
    sprintf(tmpfile, "pass-%llu-q.tmp", pass);
    tmphand = fopen(tmpfile, "wb");
    mpz_out_raw(tmphand, q);
    fclose(tmphand);
  }

  if (t) {
    sprintf(tmpfile, "pass-%llu-t.tmp", pass);
    tmphand = fopen(tmpfile, "wb");
    mpz_out_raw(tmphand, t);
    fclose(tmphand);
  }
}

void raw_import(uint64_t pass, mpz_t p, mpz_t q, mpz_t t) {
  char  tmpfile[NAMESIZE];
  FILE  *tmphand;

  if (p) {
    sprintf(tmpfile, "pass-%llu-p.tmp", pass);
    tmphand = fopen(tmpfile, "rb");
    if (tmphand == NULL) {
      logthis(DEBUG_FILE, "ERROR: Missing input file: %s\n", tmpfile);
      exit(EXIT_FAILURE);
    } else {
      mpz_inp_raw(p, tmphand);
      fclose(tmphand);
    }
  }

  if (q) {
    sprintf(tmpfile, "pass-%llu-q.tmp", pass);
    tmphand = fopen(tmpfile, "rb");
    if (tmphand == NULL) {
      logthis(DEBUG_FILE, "ERROR: Missing input file: %s\n", tmpfile);
      exit(EXIT_FAILURE);
    } else {
      mpz_inp_raw(q, tmphand);
      fclose(tmphand);
    }
  }

  if (t) {
    sprintf(tmpfile, "pass-%llu-t.tmp", pass);
    tmphand = fopen(tmpfile, "rb");
    if (tmphand == NULL) {
      logthis(DEBUG_FILE, "ERROR: Missing input file: %s\n", tmpfile);
      exit(EXIT_FAILURE);
    } else {
      mpz_inp_raw(t, tmphand);
      fclose(tmphand);
    }
  }
}

void tidy_pass_files(uint64_t limit) {
  char      tmpfile[NAMESIZE];
  uint64_t  pass;
  for (pass = 0 ; pass < limit ; pass++) {
    sprintf(tmpfile, "pass-%llu-p.tmp", pass);
    remove(tmpfile);

    sprintf(tmpfile, "pass-%llu-q.tmp", pass);
    remove(tmpfile);

    sprintf(tmpfile, "pass-%llu-t.tmp", pass);
    remove(tmpfile);
  }
}
