#include "giopi.h"

// getdigits.c
void getdigits(char *input, LONGTYPE *result);

// logging.c
void loginit(char *filename);
char * longform(char *fmt, ...);
void logthis(char *filename, char *fmt, ...);
void logdone();

// convert.c
void convert(char *inpfile, char *outfile, LONGTYPE digits, bool giopi, bool point);

int main(int argc, char *argv[]) {
  LONGTYPE  digits, count;
  char      golfile[NAMESIZE], inpfile[NAMESIZE], outfile[NAMESIZE], tmpfile[NAMESIZE], *txtpos;
  FILE      *inphand, *tmphand;
  mpz_t     scaled;
  clock_t   start_time;
  bool      uppercase;
  
  if (argc < 2) {
    printf("ERROR: Invalid parameter list\n");
    return EXIT_FAILURE;
  }

  strcpy(inpfile, argv[1]);
  strcpy(outfile, argv[1]);
  strcpy(golfile, argv[1]);

  uppercase = false;
  txtpos = strstr(inpfile, ".raw");
  if (txtpos != NULL) {
    count = txtpos - inpfile;
    outfile[count] = 0;
    golfile[count] = 0;
    strcat(outfile, ".txt");
    strcat(golfile, ".gol");
  } else {
    txtpos = strstr(inpfile, ".RAW");
    if (txtpos != NULL) {
      count = txtpos - inpfile;
      outfile[count] = 0;
      golfile[count] = 0;
      strcat(outfile, ".TXT");
      strcat(golfile, ".GOL");
      uppercase = true;
    } else {
      strcat(outfile, ".txt");
      strcat(golfile, ".gol");
    }
  }
  
  digits = 0;
  if (argc > 2) {
    getdigits(argv[2], &digits);
    if (digits > 0) {
      if (uppercase) {
        sprintf(outfile, longform("%%%s.TXT", LONGFORM), digits);
        sprintf(golfile, longform("%%%s.GOL", LONGFORM), digits);
      } else {
        sprintf(outfile, longform("%%%s.txt", LONGFORM), digits);
        sprintf(golfile, longform("%%%s.gol", LONGFORM), digits);
      }
    }
  }
  if (digits == 0) {
    getdigits(inpfile, &digits);
  }
  if (digits == 0) {
    printf("Digits? ");
    scanf(longform("%%%s", LONGFORM), &digits);
    if (digits > 0) {
      if (uppercase) {
        sprintf(outfile, longform("%%%s.TXT", LONGFORM), digits);
        sprintf(golfile, longform("%%%s.GOL", LONGFORM), digits);
      } else {
        sprintf(outfile, longform("%%%s.txt", LONGFORM), digits);
        sprintf(golfile, longform("%%%s.gol", LONGFORM), digits);
      }
    } else {
      printf("ERROR: Invalid digit count\n");
      return EXIT_FAILURE;
    }
  }
  
  start_time = clock();

  inphand = fopen(inpfile, "rb");
  if (inphand == NULL) {
    printf("ERROR: Missing input file: %s\n", inpfile);
    exit(EXIT_FAILURE);
  }

  loginit(golfile);
  logthis(golfile, "Raw:   %s\n", inpfile);
  logthis(golfile, "Txt:   %s\n", outfile);
  mpz_init(scaled);
  mpz_inp_raw(scaled, inphand);
  fclose(inphand);
  
  logthis(NULL, "Write: Convert\r");
  sprintf(tmpfile, longform("%%%s.tmp", LONGFORM), digits);
  tmphand = fopen(tmpfile, "wb");
  gmp_fprintf(tmphand, "%Zd", scaled);
  fclose(tmphand);
  mpz_clear(scaled);

  logthis(NULL, longform("Write: Write (%%2%s%%%%)\r", LONGFORM), 0);
  convert(tmpfile, outfile, digits, true, false);
  logthis(golfile, "Write: %.2f seconds\n", (double) (clock() - start_time) / CLOCKS_PER_SEC);

  // tidy up
  remove(tmpfile);
  remove(golfile);
  logdone();

  return EXIT_SUCCESS;
}
