#include "giopi.h"

// logging.c
char * longform(char *fmt, ...);
void logthis(char  * filename, char  * fmt, ...);

// tmpfiles.c
void raw_export(LONGTYPE pass, mpz_t p, mpz_t q, mpz_t t);
void raw_import(LONGTYPE pass, mpz_t p, mpz_t q, mpz_t t);
void tidy_pass_files(LONGTYPE first, LONGTYPE final);

LONGTYPE splitcurrent, splitreached, splitpercent, splitmaxterm;

#ifndef __atarist__
#define min(x, y) ((x) < (y) ? (x) : (y))
#define max(x, y) ((x) > (y) ? (x) : (y))

typedef struct {
  LONGTYPE max_facs;
  LONGTYPE num_facs;
  LONGTYPE *fac;
  LONGTYPE *pow;
} fac_t[1];

typedef struct {
  long int fac;
  long int pow;
  long int nxt;
} sieve_t;

LONGTYPE  top, sieve_size;
mpz_t     gcd;
sieve_t   *sieve;
fac_t     *fpstack, *fgstack, my_ftmp, my_fmul;

#define fp1 (fpstack[top])
#define fp2 (fpstack[top + 1])
#define fg1 (fgstack[top])
#define fg2 (fgstack[top + 1])

#define INIT_FACS 16

void fac_reset(fac_t f) {
  f[0].num_facs = 0;
}

void fac_init_size(fac_t f, long int s) {
  if (s < INIT_FACS) {
    s = INIT_FACS;
  }

  f[0].fac = malloc(s * sizeof(LONGTYPE) * 2);
  f[0].pow = f[0].fac + s;
  f[0].max_facs = s;

  fac_reset(f);
}

void fac_init(fac_t f) {
  fac_init_size(f, INIT_FACS);
}

void fac_clear(fac_t f) {
  free(f[0].fac);
}

void fac_resize(fac_t f, long int s) {
  if (f[0].max_facs < s) {
    fac_clear(f);
    fac_init_size(f, s);
  }
}

//f = base^pow
void fac_set_bp(fac_t f, LONGTYPE base, long int pow) {
  long int i;
  assert(base < sieve_size);
  for (i = 0, base /= 2; base > 0; i++, base = sieve[base].nxt) {
    f[0].fac[i] = sieve[base].fac;
    f[0].pow[i] = sieve[base].pow * pow;
  }
  f[0].num_facs = i;
  assert(i <= f[0].max_facs);
}

//r = f*g
void fac_mul2(fac_t r, fac_t f, fac_t g) {
  long int i, j, k;

  for (i = j = k = 0; i < f[0].num_facs && j < g[0].num_facs; k++) {
    if (f[0].fac[i] == g[0].fac[j]) {
      r[0].fac[k] = f[0].fac[i];
      r[0].pow[k] = f[0].pow[i] + g[0].pow[j];
      i++;
      j++;
    } else if (f[0].fac[i] < g[0].fac[j]) {
      r[0].fac[k] = f[0].fac[i];
      r[0].pow[k] = f[0].pow[i];
      i++;
    } else {
      r[0].fac[k] = g[0].fac[j];
      r[0].pow[k] = g[0].pow[j];
      j++;
    }
  }
  for (; i < f[0].num_facs; i++, k++) {
    r[0].fac[k] = f[0].fac[i];
    r[0].pow[k] = f[0].pow[i];
  }
  for (; j < g[0].num_facs; j++, k++) {
    r[0].fac[k] = g[0].fac[j];
    r[0].pow[k] = g[0].pow[j];
  }
  r[0].num_facs = k;
  assert(k <= r[0].max_facs);
}

//f *= g
void fac_mul(fac_t f, fac_t g) {
  fac_t tmp;
  fac_resize(my_fmul, f[0].num_facs + g[0].num_facs);
  fac_mul2(my_fmul, f, g);
  tmp[0] = f[0];
  f[0] = my_fmul[0];
  my_fmul[0] = tmp[0];
}

//f *= base^pow
void fac_mul_bp(fac_t f, LONGTYPE base, LONGTYPE pow) {
  fac_set_bp(my_ftmp, base, pow);
  fac_mul(f, my_ftmp);
}

//remove factors of power 0
void fac_compact(fac_t f) {
  long int i, j;
  for (i = 0, j = 0; i < f[0].num_facs; i++) {
    if (f[0].pow[i] > 0) {
      if (j < i) {
        f[0].fac[j] = f[0].fac[i];
        f[0].pow[j] = f[0].pow[i];
      }
      j++;
    }
  }
  f[0].num_facs = j;
}

//convert factorized form to number
void bs_mul(mpz_t r, long int a, long int b) {
  long int i, j;
  if (b - a <= 32) {
    mpz_set_ui(r, 1);
    for (i = a; i < b; i++) {
      for (j = 0; j < my_fmul[0].pow[i]; j++) {
        mpz_mul_ui(r, r, my_fmul[0].fac[i]);
      }
    }
  } else {
    mpz_t r2;
    mpz_init(r2);
    bs_mul(r2, a, (a + b) / 2);
    bs_mul(r, (a + b) / 2, b);
    mpz_mul(r, r, r2);
    mpz_clear(r2);
  }
}

//f /= gcd(f,g), g /= gcd(f,g)
void fac_remove_gcd(mpz_t p, fac_t fp, mpz_t g, fac_t fg) {
  long int i, j, k, c;
  fac_resize(my_fmul, min(fp->num_facs, fg->num_facs));
  for (i = j = k = 0; i < fp->num_facs && j < fg->num_facs;) {
    if (fp->fac[i] == fg->fac[j]) {
      c = min(fp->pow[i], fg->pow[j]);
      fp->pow[i] -= c;
      fg->pow[j] -= c;
      my_fmul->fac[k] = fp->fac[i];
      my_fmul->pow[k] = c;
      i++;
      j++;
      k++;
    } else if (fp->fac[i] < fg->fac[j]) {
      i++;
    } else {
      j++;
    }
  }
  my_fmul->num_facs = k;
  assert(k <= my_fmul->max_facs);

  if (my_fmul->num_facs) {
    bs_mul(gcd, 0, my_fmul->num_facs);
    // #define SIZ(x) x->_mp_size
    mpz_divexact(p, p, gcd);
    mpz_divexact(g, g, gcd);
    fac_compact(fp);
    fac_compact(fg);
  }
}

void build_sieve(long int n, sieve_t *s) {
  long int m, i, j, k;

    sieve_size = n;
  m = (long int)sqrt(n);
  memset(s, 0, sizeof(sieve_t) * n / 2);

  s[1 / 2].fac = 1;
  s[1 / 2].pow = 1;

  for (i = 3; i <= n; i += 2) {
    if (s[i / 2].fac == 0) {
      s[i / 2].fac = i;
      s[i / 2].pow = 1;
      if (i <= m) {
        for (j = i * i, k = i / 2; j <= n; j += i + i, k++) {
          if (s[j / 2].fac == 0) {
            s[j / 2].fac = i;
            if (s[k].fac == i) {
              s[j / 2].pow = s[k].pow + 1;
              s[j / 2].nxt = s[k].nxt;
            } else {
              s[j / 2].pow = 1;
              s[j / 2].nxt = k;
            }
          }
        }
      }
    }
  }
}
#endif

void bs(LONGTYPE a, LONGTYPE b, unsigned gflag, long int level, mpz_t p1, mpz_t q1, mpz_t g1) {
  LONGTYPE  i, mid;
  mpz_t     p2, q2, g2;

  if (b - a == 1) {
    mpz_set_ui(p1, b);
    mpz_mul_ui(p1, p1, b);
    mpz_mul_ui(p1, p1, b);
    mpz_mul_ui(p1, p1, C24);  // (C/24)*(C/24) = 711822400
    mpz_mul_ui(p1, p1, D24);  // (C*24)        = 15367680

    mpz_set_ui(g1, 2 * b - 1);
    mpz_mul_ui(g1, g1, 6 * b - 1);
    mpz_mul_ui(g1, g1, 6 * b - 5);

    mpz_set_ui(q1, b);
    mpz_mul_ui(q1, q1, A);
    mpz_add_ui(q1, q1, B);
    mpz_mul(q1, q1, g1);
    if (b & 1) { mpz_neg(q1, q1); }

#ifndef __atarist__
    i = b;
    while ((i & 1) == 0) { i >>= 1; }

    fac_set_bp(fp1, i, 3); //b^3
    fac_mul_bp(fp1, 3 * 5 * 23 * 29, 3);
    fp1[0].pow[0]--;

    fac_set_bp(fg1, 2 * b - 1, 1); //2b-1
    fac_mul_bp(fg1, 6 * b - 1, 1); //6b-1
    fac_mul_bp(fg1, 6 * b - 5, 1); //6b-5
#endif
  } else {
    mid = (a + b) >> 1;
    bs(a, mid, 1, level + 1, p1, q1, g1);
#ifndef __atarist__
    top++;
#endif
    mpz_inits(p2, q2, g2, NULL);
    bs(mid, b, gflag, level + 1, p2, q2, g2);
    if (! gflag) { mpz_clear(g2); }
#ifndef __atarist__
    top--;

    if (level >= 3) { //tuning parameter
      fac_remove_gcd(p2, fp2, g1, fg1);
    }
#endif
    mpz_mul(p1, p1, p2);
    mpz_mul(q1, q1, p2);
    mpz_clear(p2);

    mpz_mul(q2, q2, g1);
    mpz_add(q1, q1, q2);
    mpz_clear(q2);

#ifndef __atarist__
    fac_mul(fp1, fp2);
    fac_resize(fp2, 0);
#endif

    if (gflag) {
      mpz_mul(g1, g1, g2);
#ifndef __atarist__
      fac_mul(fg1, fg2);
#endif
      mpz_clear(g2);
    }
#ifndef __atarist__
    fac_resize(fg2, 0);
#endif
  }

  // progress marker
  splitcurrent += 1;
  splitpercent = (splitcurrent * 100) / splitmaxterm;
  if (splitpercent > splitreached) {
    splitreached = splitpercent;
    logthis(NULL, longform("Split:   (%%2%s%%%%)\r", LONGFORM), splitreached);
  }
}

void partial(LONGTYPE out, LONGTYPE lo, LONGTYPE hi, LONGTYPE parts, LONGTYPE terms, LONGTYPE gflag) {
  mpz_t p, q, g;

  mpz_inits(p, q, g, NULL);
  bs((lo * terms) / parts, (hi * terms) / parts, gflag, 0, p, q, g);
  raw_export(out, p, q, g);
  mpz_clears(p, q, g, NULL);
}

void combine(LONGTYPE to, LONGTYPE lo, LONGTYPE hi, LONGTYPE gflag) {
  mpz_t p1, q1, g1, p2, q2, g2;

  logthis(NULL, longform("Combine: %%%s/%%%s/1\r", LONGFORM, LONGFORM), lo, hi);
  mpz_inits(p1, q1, g1, p2, q2, NULL);
  raw_import(lo, p1, NULL, NULL);
  raw_import(hi, p2, NULL, NULL);
  mpz_mul(p1, p1, p2);
  raw_export(to, p1, NULL, NULL);
  mpz_clear(p1);

  logthis(NULL, longform("Combine: %%%s/%%%s/2\r", LONGFORM, LONGFORM), lo, hi);
  raw_import(lo, NULL, q1, NULL);
  mpz_mul(q1, q1, p2);
  mpz_clear(p2);

  logthis(NULL, longform("Combine: %%%s/%%%s/3\r", LONGFORM, LONGFORM), lo, hi);
  raw_import(lo, NULL, NULL, g1);
  raw_import(hi, NULL, q2, NULL);
  mpz_mul(q2, q2, g1);

  logthis(NULL, longform("Combine: %%%s/%%%s/4\r", LONGFORM, LONGFORM), lo, hi);
  mpz_add(q1, q1, q2);
  mpz_clear(q2);
  raw_export(to, NULL, q1, NULL);
  mpz_clear(q1);

  logthis(NULL, longform("Combine: %%%s/%%%s/5\r", LONGFORM, LONGFORM), lo, hi);
  if (gflag) {
    mpz_init(g2);
    raw_import(hi, NULL, NULL, g2);
    mpz_mul(g1, g1, g2);
    raw_export(to, NULL, NULL, g1);
    mpz_clear(g2);
  }
  mpz_clear(g1);

  if (to != lo) { tidy_pass_files(lo, lo); }
  if (to != hi) { tidy_pass_files(hi, hi); }
}

void split(LONGTYPE digits, LONGTYPE terms, LONGTYPE depth) {
  LONGTYPE count;

  //build sieve
#ifndef __atarist__
  sieve_size = max(3 * 5 * 23 * 29 + 1, terms * 6);
  sieve = (sieve_t *)malloc(sizeof(sieve_t) * sieve_size / 2);
  build_sieve(sieve_size, sieve);
#endif

  // allocate stacks
#ifndef __atarist__
  fpstack = malloc(sizeof(fac_t) * depth);
  fgstack = malloc(sizeof(fac_t) * depth);
  for (count = 0; count < depth; count++) {
    fac_init(fpstack[count]);
    fac_init(fgstack[count]);
  }
  mpz_init(gcd);
  fac_init(my_ftmp);
  fac_init(my_fmul);
#endif

  // the split itself
  splitcurrent = 0;
  splitreached = 0;
  splitpercent = 0;
  splitmaxterm = 2 * terms;
#ifndef __atarist__
  top = 0;
#endif
//  // two way split
//  partial(0, 0, 1, 2, terms, 1);
//  partial(1, 1, 2, 2, terms, 1);
//  combine(9, 0, 1, 0);
//  // four way split
//  partial(0, 0, 1, 4, terms, 1);
//  partial(1, 1, 2, 4, terms, 1);
//  combine(0, 0, 1, 1);
//  partial(2, 2, 3, 4, terms, 1);
//  partial(3, 3, 4, 4, terms, 0);
//  combine(2, 2, 3, 1);
//  combine(9, 0, 2, 0);
//  // eight way split
  partial(0, 0, 1, 8, terms, 1);
  partial(1, 1, 2, 8, terms, 1);
  combine(0, 0, 1, 1);
  partial(2, 2, 3, 8, terms, 1);
  partial(3, 3, 4, 8, terms, 1);
  combine(2, 2, 3, 1);
  combine(0, 0, 2, 1);
  partial(4, 4, 5, 8, terms, 1);
  partial(5, 5, 6, 8, terms, 1);
  combine(4, 4, 5, 1);
  partial(6, 6, 7, 8, terms, 1);
  partial(7, 7, 8, 8, terms, 0);
  combine(6, 6, 7, 1);
  combine(4, 4, 6, 1);
  combine(9, 0, 4, 0);
#ifndef __atarist__
  mpz_clear(gcd);
  fac_clear(my_ftmp);
  fac_clear(my_fmul);
  for (count = 0; count < depth; count++) {
    fac_clear(fpstack[count]);
    fac_clear(fgstack[count]);
  }
#endif
}
