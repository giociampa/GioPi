#include "giopi.h"

// logging.c
char * longform(char *fmt, ...);
void logthis(char  * filename, char  * fmt, ...);

void raw_export(LONGTYPE pass, mpz_t p, mpz_t q, mpz_t t) {
  char  tmpfile[NAMESIZE];
  FILE  *tmphand;

  if (p) {
    sprintf(tmpfile, longform("pass-%%%s-p.tmp", LONGFORM), pass);
    tmphand = fopen(tmpfile, "wb");
    mpz_out_raw(tmphand, p);
    fclose(tmphand);
  }

  if (q) {
    sprintf(tmpfile, longform("pass-%%%s-q.tmp", LONGFORM), pass);
    tmphand = fopen(tmpfile, "wb");
    mpz_out_raw(tmphand, q);
    fclose(tmphand);
  }

  if (t) {
    sprintf(tmpfile, longform("pass-%%%s-t.tmp", LONGFORM), pass);
    tmphand = fopen(tmpfile, "wb");
    mpz_out_raw(tmphand, t);
    fclose(tmphand);
  }
}

void raw_import(LONGTYPE pass, mpz_t p, mpz_t q, mpz_t t) {
  char  tmpfile[NAMESIZE];
  FILE  *tmphand;

  if (p) {
    sprintf(tmpfile, longform("pass-%%%s-p.tmp", LONGFORM), pass);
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
    sprintf(tmpfile, longform("pass-%%%s-q.tmp", LONGFORM), pass);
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
    sprintf(tmpfile, longform("pass-%%%s-t.tmp", LONGFORM), pass);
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

void tidy_pass_files(LONGTYPE first, LONGTYPE final) {
  char      tmpfile[NAMESIZE];
  LONGTYPE  pass;
  if (! (final > first)) {final = first + 1;}
  for (pass = first ; pass < final ; pass++) {
    sprintf(tmpfile, longform("pass-%%%s-p.tmp", LONGFORM), pass);
    remove(tmpfile);

    sprintf(tmpfile, longform("pass-%%%s-q.tmp", LONGFORM), pass);
    remove(tmpfile);

    sprintf(tmpfile, longform("pass-%%%s-t.tmp", LONGFORM), pass);
    remove(tmpfile);
  }
}
