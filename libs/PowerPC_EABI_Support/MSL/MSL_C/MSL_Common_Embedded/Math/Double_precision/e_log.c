/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

#include "MSL_C/MSL_Common_Embedded/Math/fdlibm.h"
#include "errno.h"

#ifndef EDOM
#define EDOM 33
#endif

static const double
    ln2_hi = 6.93147180369123816490e-01,
    ln2_lo = 1.90821492927058770002e-10,
    two54 = 1.80143985094819840000e+16,
    Lg1 = 6.666666666666735130e-01,
    Lg2 = 3.999999999940941908e-01,
    Lg3 = 2.857142874366239149e-01,
    Lg4 = 2.222219843214978396e-01,
    Lg5 = 1.818357216161805012e-01,
    Lg6 = 1.531383769920937332e-01,
    Lg7 = 1.479819860511658591e-01;

static double zero = 0.0;

#pragma fp_contract on
double __ieee754_log(double x)
{
  double hfsq, f, s, z, R, w, t1, t2, dk;
  int k, hx, i, j;
  unsigned int lx;

  hx = __HI(x);
  lx = __LO(x);

  k = 0;
  if (hx < 0x00100000) {
    if (((hx & 0x7fffffff) | lx) == 0)
      return -two54 / zero;
    if (hx < 0) {
#ifdef __STDC__
      errno = EDOM;
#endif
      return (x - x) / zero;
    }
    k -= 54;
    x *= two54;
    hx = __HI(x);
  }
  if (hx >= 0x7ff00000)
    return x + x;
  k += (hx >> 20) - 1023;
  hx &= 0x000fffff;
  i = (hx + 0x95f64) & 0x100000;
  __HI(x) = hx | (i ^ 0x3ff00000);
  k += (i >> 20);
  f = x - 1.0;
  if ((0x000fffff & (2 + hx)) < 3) {
    if (f == zero)
      if (k == 0)
        return zero;
      else {
        dk = (double)k;
        return FUSED_MUL_ADD_D(dk, ln2_hi, dk * ln2_lo);
      }
    R = f * f * (FUSED_SUB_MUL_D(0.5, 0.33333333333333333, f));
    if (k == 0)
      return f - R;
    else {
      dk = (double)k;
      return FUSED_MUL_SUB_D(dk, ln2_hi, ((FUSED_SUB_MUL_D(R, dk, ln2_lo)) - f));
    }
  }
  s = f / (2.0 + f);
  dk = (double)k;
  z = s * s;
  i = hx - 0x6147a;
  w = z * z;
  j = 0x6b851 - hx;
  t1 = w * (FUSED_ADD_MUL_D(Lg2, w, (FUSED_ADD_MUL_D(Lg4, w, Lg6))));
  t2 = z * (FUSED_ADD_MUL_D(Lg1, w, (FUSED_ADD_MUL_D(Lg3, w, (FUSED_ADD_MUL_D(Lg5, w, Lg7))))));
  i |= j;
  R = t2 + t1;
  if (i > 0) {
    hfsq = 0.5 * f * f;
    if (k == 0)
      return f - (FUSED_SUB_MUL_D(hfsq, s, (hfsq + R)));
    else
      return FUSED_MUL_SUB_D(dk, ln2_hi, ((hfsq - (FUSED_MUL_ADD_D(s, (hfsq + R), dk * ln2_lo))) - f));
  } else {
    if (k == 0)
      return FUSED_SUB_MUL_D(f, s, (f - R));
    else
      return FUSED_MUL_SUB_D(dk, ln2_hi, ((FUSED_MUL_SUB_D(s, (f - R), dk * ln2_lo)) - f));
  }
}
#pragma fp_contract reset
