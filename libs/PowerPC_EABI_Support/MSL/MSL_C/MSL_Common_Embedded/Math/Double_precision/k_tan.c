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

static const double
    one = 1.00000000000000000000e+00,
    pio4 = 7.85398163397448278999e-01,
    pio4lo = 3.06161699786838301793e-17,
    T[] = {
        3.33333333333334091986e-01,
        1.33333333333201242699e-01,
        5.39682539762260521377e-02,
        2.18694882948595424599e-02,
        8.86323982359930005737e-03,
        3.59207910759131235356e-03,
        1.45620945432529025516e-03,
        5.88041240820264096874e-04,
        2.46463134818469906812e-04,
        7.81794442939557092300e-05,
        7.14072491382608190305e-05,
        -1.85586374855275456654e-05,
        2.59073051863633712884e-05,
};

#pragma fp_contract on
double __kernel_tan(double x, double y, int iy)
{
  double z, r, v, w, s;
  int ix, hx;
  hx = __HI(x);
  ix = hx & 0x7fffffff;
  if (ix < 0x3e300000)
  {
    if ((int)x == 0) {
      if (((ix | __LO(x)) | (iy + 1)) == 0)
        return one / fabs(x);
      else
        return (iy == 1) ? x : -one / x;
    }
  }
  if (ix >= 0x3FE59428) {
    if (hx < 0) {
      x = -x;
      y = -y;
    }
    z = pio4 - x;
    w = pio4lo - y;
    x = z + w;
    y = 0.0;
  }
  z = x * x;
  w = z * z;
  r = FUSED_ADD_MUL_D(T[1], w, (FUSED_ADD_MUL_D(T[3], w, (FUSED_ADD_MUL_D(T[5], w, (FUSED_ADD_MUL_D(T[7], w, (FUSED_ADD_MUL_D(T[9], w, T[11])))))))));
  v = z * (FUSED_ADD_MUL_D(T[2], w, (FUSED_ADD_MUL_D(T[4], w, (FUSED_ADD_MUL_D(T[6], w, (FUSED_ADD_MUL_D(T[8], w, (FUSED_ADD_MUL_D(T[10], w, T[12]))))))))));
  s = z * x;
  r = FUSED_ADD_MUL_D(y, z, (FUSED_MUL_ADD_D(s, (r + v), y)));
  FUSED_ADD_TO_D(r, T[0], s);
  w = x + r;
  if (ix >= 0x3FE59428) {
    v = (double)iy;
    return (double)(1 - ((hx >> 30) & 2)) * (FUSED_SUB_MUL_D(v, 2.0, (x - (w * w / (w + v) - r))));
  }
  if (iy == 1)
    return w;
  else {
    double a, t;
    z = w;
    __LO(z) = 0;
    v = r - (z - x);
    t = a = -1.0 / w;
    __LO(t) = 0;
    s = FUSED_ADD_MUL_D(1.0, t, z);
    return FUSED_ADD_MUL_D(t, a, (FUSED_ADD_MUL_D(s, t, v)));
  }
}
#pragma fp_contract reset
