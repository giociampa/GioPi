#include "giopi.h"

void square_root(mpf_t r, unsigned long x) {
  unsigned long prec, bits, prec0, bit;
  mpf_t         t1, t2;

  prec0 = mpf_get_prec(r);
  if (prec0<=DOUBLE_PREC) {
    mpf_set_d(r, sqrt(x));
    return;
  }

  bits = 0;
  for (prec = prec0 ; prec > DOUBLE_PREC ;) {
    bit = prec & 1;
    prec = (prec + bit) >> 1;
    bits = (bits << 1) + bit;
  }

  mpf_init(t1);
  mpf_set_prec_raw(t1, DOUBLE_PREC);
  mpf_set_d(t1, 1/sqrt(x));

  mpf_init(t2);
  while (prec < prec0)
  {
    prec <<= 1;
    if (prec < prec0)
    {
      // t1 = t1 + t1*(1 - x*t1*t1)/2;
      mpf_set_prec_raw(t2, prec);
      mpf_mul(t2, t1, t1);         // half x half -> full
      mpf_mul_ui(t2, t2, x);
      mpf_ui_sub(t2, 1, t2);
      mpf_set_prec_raw(t2, prec/2);
      mpf_div_2exp(t2, t2, 1);
      mpf_mul(t2, t2, t1);         // half x half -> half
      mpf_set_prec_raw(t1, prec);
      mpf_add(t1, t1, t2);
    }
    else
    {
      break;
    }
    prec -= (bits&1);
    bits >>= 1;
  }
  // t2 = x * t1, t1 = t2 + t1*(x - t2*t2)/2;
  mpf_set_prec_raw(t2, prec0 >> 1);
  mpf_mul_ui(t2, t1, x);
  mpf_mul(r, t2, t2);          // half x half -> full
  mpf_ui_sub(r, x, r);
  mpf_mul(t1, t1, r);          // half x half -> half
  mpf_div_2exp(t1, t1, 1);
  mpf_add(r, t1, t2);
}
