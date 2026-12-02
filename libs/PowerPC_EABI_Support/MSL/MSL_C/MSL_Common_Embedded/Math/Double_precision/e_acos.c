/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunSoft, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

#include "MSL_C/MSL_Common_Embedded/Math/fdlibm.h"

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
    one = 1.00000000000000000000e+00,
    pi = 3.14159265358979311600e+00,
    pio2_hi = 1.57079632679489655800e+00,
    pio2_lo = 6.12323399573676603587e-17,
    pS0 = 1.66666666666666657415e-01,
    pS1 = -3.25565818622400915405e-01,
    pS2 = 2.01212532134862925881e-01,
    pS3 = -4.00555345006794114027e-02,
    pS4 = 7.91534994289814532176e-04,
    pS5 = 3.47933107596021167570e-05,
    qS1 = -2.40339491173441421878e+00,
    qS2 = 2.02094576023350569471e+00,
    qS3 = -6.88283971605453293030e-01,
    qS4 = 7.70381505559019352791e-02;

#pragma fp_contract on
double __ieee754_acos(double x)
{
    double z, p, q, r, w, s, c, df;
    int hx, ix;
    hx = __HI(x);
    ix = hx & 0x7fffffff;
    if (ix >= 0x3ff00000) {
        if (((ix - 0x3ff00000) | __LO(x)) == 0) {
            if (hx > 0)
                return 0.0;
            else
                return pi + 2.0 * pio2_lo;
        }
        return NAN;
    }
    if (ix < 0x3fe00000) {
        if (ix <= 0x3c600000)
            return pio2_hi + pio2_lo;
        z = x * x;
        p = z * (FUSED_ADD_MUL_D(pS0, z, (FUSED_ADD_MUL_D(pS1, z, (FUSED_ADD_MUL_D(pS2, z, (FUSED_ADD_MUL_D(pS3, z, (FUSED_ADD_MUL_D(pS4, z, pS5))))))))));
        q = FUSED_ADD_MUL_D(one, z, (FUSED_ADD_MUL_D(qS1, z, (FUSED_ADD_MUL_D(qS2, z, (FUSED_ADD_MUL_D(qS3, z, qS4)))))));
        r = p / q;
        return pio2_hi - (x - (FUSED_SUB_MUL_D(pio2_lo, x, r)));
    } else if (hx < 0) {
        z = (one + x) * 0.5;
        p = z * (FUSED_ADD_MUL_D(pS0, z, (FUSED_ADD_MUL_D(pS1, z, (FUSED_ADD_MUL_D(pS2, z, (FUSED_ADD_MUL_D(pS3, z, (FUSED_ADD_MUL_D(pS4, z, pS5))))))))));
        q = FUSED_ADD_MUL_D(one, z, (FUSED_ADD_MUL_D(qS1, z, (FUSED_ADD_MUL_D(qS2, z, (FUSED_ADD_MUL_D(qS3, z, qS4)))))));
        s = sqrt(z);
        r = p / q;
        w = FUSED_MUL_SUB_D(r, s, pio2_lo);
        return FUSED_SUB_MUL_D(pi, 2.0, (s + w));
    } else {
        z = (one - x) * 0.5;
        s = sqrt(z);
        df = s;
        __LO(df) = 0;
        c = (FUSED_SUB_MUL_D(z, df, df)) / (s + df);
        p = z * (FUSED_ADD_MUL_D(pS0, z, (FUSED_ADD_MUL_D(pS1, z, (FUSED_ADD_MUL_D(pS2, z, (FUSED_ADD_MUL_D(pS3, z, (FUSED_ADD_MUL_D(pS4, z, pS5))))))))));
        q = FUSED_ADD_MUL_D(one, z, (FUSED_ADD_MUL_D(qS1, z, (FUSED_ADD_MUL_D(qS2, z, (FUSED_ADD_MUL_D(qS3, z, qS4)))))));
        r = p / q;
        w = FUSED_MUL_ADD_D(r, s, c);
        return 2.0 * (df + w);
    }
}
#pragma fp_contract reset
