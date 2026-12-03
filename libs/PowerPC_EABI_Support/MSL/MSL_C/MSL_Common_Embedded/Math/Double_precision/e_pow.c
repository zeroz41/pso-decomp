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

extern inline double sqrt(double x) {
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * FUSED_SUB_MUL_D(3.0, guess * guess, x);
        guess = .5 * guess * FUSED_SUB_MUL_D(3.0, guess * guess, x);
        guess = .5 * guess * FUSED_SUB_MUL_D(3.0, guess * guess, x);
        guess = .5 * guess * FUSED_SUB_MUL_D(3.0, guess * guess, x);
        return x * guess;
    } else if (x == 0.0f) {
        return 0.0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}
static const double
    bp[] =
        {
            1.0,
            1.5,
},
    dp_h[] =
        {
            0.0,
            5.84962487220764160156e-01,
},
    dp_l[] =
        {
            0.0,
            1.35003920212974897128e-08,
},
    zero = 0.0, one = 1.0, two = 2.0, two53 = 9007199254740992.0,
    big = 1.0e300, tiny = 1.0e-300,
    L1 = 5.99999999999994648725e-01,
    L2 = 4.28571428578550184252e-01,
    L3 = 3.33333329818377432918e-01,
    L4 = 2.72728123808534006489e-01,
    L5 = 2.30660745775561754067e-01,
    L6 = 2.06975017800338417784e-01,
    P1 = 1.66666666666666019037e-01,
    P2 = -2.77777777770155933842e-03,
    P3 = 6.61375632143793436117e-05,
    P4 = -1.65339022054652515390e-06,
    P5 = 4.13813679705723846039e-08,
    lg2 = 6.93147180559945286227e-01,
    lg2_h = 6.93147182464599609375e-01,
    lg2_l = -1.90465429995776804525e-09,
    ovt = 8.0085662595372944372e-0017,
    cp = 9.61796693925975554329e-01,
    cp_h = 9.61796700954437255859e-01,
    cp_l = -7.02846165095275826516e-09,
    ivln2 = 1.44269504088896338700e+00,
    ivln2_h = 1.44269502162933349609e+00,
    ivln2_l = 1.92596299112661746887e-08;

#pragma fp_contract on
double __ieee754_pow(double x, double y)
{
  double z, ax, z_h, z_l, p_h, p_l;
  double y1, t1, t2, r, s, t, u, v, w;
  int i, j, k, yisint, n;
  int hx, hy, ix, iy;
  unsigned int lx, ly;

  hx = __HI(x);
  lx = __LO(x);
  hy = __HI(y);
  ly = __LO(y);
  ix = hx & 0x7fffffff;
  iy = hy & 0x7fffffff;

  if ((iy | ly) == 0)
    return one;

  if (ix > 0x7ff00000 || ((ix == 0x7ff00000) && (lx != 0)) || iy > 0x7ff00000 ||
      ((iy == 0x7ff00000) && (ly != 0))) {
    return x + y;
#ifdef __STDC__
    errno = EDOM;
#endif
  }

  yisint = 0;
  if (hx < 0) {
    if (iy >= 0x43400000)
      yisint = 2;
    else if (iy >= 0x3ff00000) {
      k = (iy >> 20) - 0x3ff;
      if (k > 20) {
        j = ly >> (52 - k);
        if ((j << (52 - k)) == ly)
          yisint = 2 - (j & 1);
      } else if (ly == 0) {
        j = iy >> (20 - k);
        if ((j << (20 - k)) == iy)
          yisint = 2 - (j & 1);
      }
    }
  }

  if (ly == 0) {
    if (iy == 0x7ff00000) {

      if (((ix - 0x3ff00000) | lx) == 0)
        return y - y;
      else if (ix >= 0x3ff00000)
        return (hy >= 0) ? y : zero;
      else
        return (hy < 0) ? -y : zero;
    }
    if (iy == 0x3ff00000) {
      if (hy < 0)
        return one / x;
      else
        return x;
    }
    if (hy == 0x40000000)
      return x * x;
    if (hy == 0x3fe00000) {
      if (hx >= 0)
        return sqrt(x);
    }
  }

  ax = fabs(x);
  if (lx == 0) {
    if (ix == 0x7ff00000 || ix == 0 || ix == 0x3ff00000) {
      z = ax;
      if (hy < 0)
        z = one / z;
      if (hx < 0) {
        if (((ix - 0x3ff00000) | yisint) == 0) {
          z = (z - z) / (z - z);
        } else if (yisint == 1)
          z = -z;
      }
      return z;
    }
  }

  if ((((hx >> 31) + 1) | yisint) == 0) {
#ifdef __STDC__
    errno = EDOM;
#endif
    return NAN;
  }

  if (iy > 0x41e00000) {
    if (iy > 0x43f00000) {
      if (ix <= 0x3fefffff)
        return (hy < 0) ? big * big : tiny * tiny;
      if (ix >= 0x3ff00000)
        return (hy > 0) ? big * big : tiny * tiny;
    }
    if (ix < 0x3fefffff)
      return (hy < 0) ? big * big : tiny * tiny;
    if (ix > 0x3ff00000)
      return (hy > 0) ? big * big : tiny * tiny;
    t = x - 1;
    w = (t * t) * (FUSED_SUB_MUL_D(0.5, t, (FUSED_SUB_MUL_D(0.3333333333333333333333, t, 0.25))));
    u = ivln2_h * t;
    v = FUSED_MUL_SUB_D(t, ivln2_l, w * ivln2);
    t1 = u + v;
    __LO(t1) = 0;
    t2 = v - (t1 - u);
  } else {
    double s2, s_h, s_l, t_h, t_l;
    n = 0;
    if (ix < 0x00100000) {
      ax *= two53;
      n -= 53;
      ix = __HI(ax);
    }
    n += ((ix) >> 20) - 0x3ff;
    j = ix & 0x000fffff;
    ix = j | 0x3ff00000;
    if (j <= 0x3988E)
      k = 0;
    else if (j < 0xBB67A)
      k = 1;
    else {
      k = 0;
      n += 1;
      ix -= 0x00100000;
    }
    __HI(ax) = ix;

    u = ax - bp[k];
    v = one / (ax + bp[k]);
    s = u * v;
    s_h = s;
    __LO(s_h) = 0;
    t_h = zero;
    __HI(t_h) = ((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18);
    t_l = ax - (t_h - bp[k]);
    s_l = v * (FUSED_SUB_MUL_D((FUSED_SUB_MUL_D(u, s_h, t_h)), s_h, t_l));
    s2 = s * s;
    r = s2 * s2 * (FUSED_ADD_MUL_D(L1, s2, (FUSED_ADD_MUL_D(L2, s2, (FUSED_ADD_MUL_D(L3, s2, (FUSED_ADD_MUL_D(L4, s2, (FUSED_ADD_MUL_D(L5, s2, L6))))))))));
    FUSED_ADD_TO_D(r, s_l, (s_h + s));
    s2 = s_h * s_h;
    t_h = 3.0 + s2 + r;
    __LO(t_h) = 0;
    t_l = r - ((t_h - 3.0) - s2);
    u = s_h * t_h;
    v = FUSED_MUL_ADD_D(s_l, t_h, t_l * s);
    p_h = u + v;
    __LO(p_h) = 0;
    p_l = v - (p_h - u);
    z_h = cp_h * p_h;
    z_l = FUSED_MUL_ADD_D(cp_l, p_h, p_l * cp) + dp_l[k];
    t = (double)n;
    t1 = (((z_h + z_l) + dp_h[k]) + t);
    __LO(t1) = 0;
    t2 = z_l - (((t1 - t) - dp_h[k]) - z_h);
  }

  s = one;
  if ((((hx >> 31) + 1) | (yisint - 1)) == 0)
    s = -one;

  y1 = y;
  __LO(y1) = 0;
  p_l = FUSED_MUL_ADD_D((y - y1), t1, y * t2);
  p_h = y1 * t1;
  z = p_l + p_h;
  j = __HI(z);
  i = __LO(z);
  if (j >= 0x40900000) {
    if (((j - 0x40900000) | i) != 0)
      return s * big * big;
    else {
      if (p_l + ovt > z - p_h)
        return s * big * big;
    }
  } else if ((j & 0x7fffffff) >= 0x4090cc00) {
    if (((j - 0xc090cc00) | i) != 0)
      return s * tiny * tiny;
    else {
      if (p_l <= z - p_h)
        return s * tiny * tiny;
    }
  }
  i = j & 0x7fffffff;
  k = (i >> 20) - 0x3ff;
  n = 0;
  if (i > 0x3fe00000) {
    n = j + (0x00100000 >> (k + 1));
    k = ((n & 0x7fffffff) >> 20) - 0x3ff;
    t = zero;
    __HI(t) = (n & ~(0x000fffff >> k));
    n = ((n & 0x000fffff) | 0x00100000) >> (20 - k);
    if (j < 0)
      n = -n;
    p_h -= t;
  }
  t = p_l + p_h;
  __LO(t) = 0;
  u = t * lg2_h;
  v = FUSED_MUL_ADD_D((p_l - (t - p_h)), lg2, t * lg2_l);
  z = u + v;
  w = v - (z - u);
  t = z * z;
  t1 = z - t * (FUSED_ADD_MUL_D(P1, t, (FUSED_ADD_MUL_D(P2, t, (FUSED_ADD_MUL_D(P3, t, (FUSED_ADD_MUL_D(P4, t, P5))))))));
  r = (z * t1) / (t1 - two) - (FUSED_ADD_MUL_D(w, z, w));
  z = one - (r - z);
  j = __HI(z);
  j += (n << 20);
  if ((j >> 20) <= 0)
    z = ldexp(z, n);
  else
    __HI(z) += (n << 20);
  return s * z;
}
#pragma fp_contract reset
