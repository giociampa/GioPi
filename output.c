#include "giopi.h"

// logging.c
char * longform(char *fmt, ...);
void logthis(char *filename, char *fmt, ...);

// convert.c
void convert(char *inpfile, char *outfile, LONGTYPE digits, bool giopi, bool point);

void mpf2mpz(mpz_t result, mpf_t source, LONGTYPE places) {
  LONGTYPE  partsize, count;
  mpf_t     factor;

  mpf_init(factor);
  partsize = (places >> 2);

  logthis(NULL, "Write: Factor\r");
  mpz_ui_pow_ui(result, 10, partsize);
  mpf_set_z(factor, result);
  mpz_realloc2(result, 0);

  for (count = 0 ; count < 4 ; count++) {
    logthis(NULL, longform("Write: Scale (%%2%s%%%%)\r", LONGFORM), (count * 25));
    mpf_mul(source, source, factor);
  }
  mpf_clear(factor);
  
  logthis(NULL, "Write: Convert\r");
  mpz_set_f(result, source);
  mpf_clear(source);
}

void writeraw(mpf_t result, char *outfile, LONGTYPE digits) {
  mpz_t scaled;
  FILE  *rawhand;
  
  mpz_init(scaled);
  mpf2mpz(scaled, result, digits);
  
  logthis(NULL, "Write: Raw File\r");
  rawhand = fopen(outfile, "wb");
  mpz_out_raw(rawhand, scaled);
  fclose(rawhand);

  mpz_clear(scaled);
}

void writegmp(mpf_t result, char *outfile, LONGTYPE digits) {
  char tmpfile[NAMESIZE];
  FILE *tmphand;

  sprintf(tmpfile, longform("%%%s.tmp", LONGFORM), digits);

  logthis(NULL, "Write: Temp\r");
  tmphand = fopen(tmpfile, "wb");
  gmp_fprintf(tmphand, "%.*Ff\n", digits + LEEWAY, result);
  fclose(tmphand);

  logthis(NULL, "Write: Convert\r");
  convert(tmpfile, outfile, digits, true, true);
  remove(tmpfile);
}

void writetxt(mpf_t result, char *outfile, LONGTYPE digits) {
  LONGTYPE  dig_limb, max_limb, count, pow_powers, pow_digits, power, calc_done, progress, percent;
  mpz_t     remainder, quotient, divisor;
  char      tmpfile[NAMESIZE];
  FILE      *tmphand;

  dig_limb = (LONGTYPE)((double) mp_bits_per_limb / BITS_PER_DIGIT);

  max_limb = 1;
  for (count = 0 ; count < dig_limb ; count++) { max_limb *= 10; }

  pow_powers = 0;
  pow_digits = dig_limb;
  while (pow_digits < digits) {
    pow_powers++;
    pow_digits <<= 1;
  }

  sprintf(tmpfile, longform("%%%s.tmp", LONGFORM), digits);
  tmphand = fopen(tmpfile, "wb");
  
  mpz_inits(remainder, quotient, divisor, NULL);
  mpf2mpz(remainder, result, digits);

  calc_done = 0;
  progress = 0;
  percent = 0;
  logthis(NULL, longform("Write:  Calc (%%2%s%%%%)\r", LONGFORM), 0);
  
  for (power = 0 ; power < pow_powers ; power++) {
    pow_digits >>= 1;
    mpz_realloc2(divisor, 0);
    mpz_realloc2(quotient, 0);
    mpz_ui_pow_ui(divisor, 10, pow_digits);

    calc_done++;
    percent = (33 * calc_done) / pow_powers;
    if (percent > progress) {
      progress = percent;
      logthis(NULL, longform("Write:  Calc (%%2%s%%%%)\r", LONGFORM), percent);
    }

    mpz_tdiv_qr(quotient, remainder, remainder, divisor);
    
    calc_done++;
    percent = (33 * calc_done) / pow_powers;
    if (percent > progress) {
      progress = percent;
      logthis(NULL, longform("Write:  Calc (%%2%s%%%%)\r", LONGFORM), percent);
    }

    if (power > 0) {
      gmp_fprintf(tmphand, "%0*Zd", pow_digits, quotient);
    } else {
      gmp_fprintf(tmphand, "%Zd", quotient);
    }

    calc_done++;
    percent = (33 * calc_done) / pow_powers;
    if (percent > progress) {
      progress = percent;
      logthis(NULL, longform("Write:  Calc (%%2%s%%%%)\r", LONGFORM), percent);
    }
  }

  gmp_fprintf(tmphand, "%0*Zd\n", dig_limb, remainder);
  fclose(tmphand);

  mpz_clears(remainder, quotient, divisor, NULL);

  logthis(NULL, longform("Write: Write (%%2%s%%%%)\r", LONGFORM), percent);
  convert(tmpfile, outfile, digits, true, true);
  remove(tmpfile);
}
