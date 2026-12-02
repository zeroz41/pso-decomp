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

static const double
    half = 5.00000000000000000000e-01,
    S1 = -1.66666666666666324348e-01,
    S2 = 8.33333333332248946124e-03,
    S3 = -1.98412698298579493134e-04,
    S4 = 2.75573137070700676789e-06,
    S5 = -2.50507602534068634195e-08,
    S6 = 1.58969099521155010221e-10;

#pragma fp_contract on
double __kernel_sin(double x, double y, int iy)
{
    double z, r, v;
    int ix;
    ix = __HI(x) & 0x7fffffff;
    if (ix < 0x3e400000)
    {
        if ((int)x == 0)
            return x;
    }
    z = x * x;
    v = z * x;
    r = FUSED_ADD_MUL_D(S2, z, (FUSED_ADD_MUL_D(S3, z, (FUSED_ADD_MUL_D(S4, z, (FUSED_ADD_MUL_D(S5, z, S6)))))));
    if (iy == 0)
        return FUSED_ADD_MUL_D(x, v, (FUSED_ADD_MUL_D(S1, z, r)));
    else
        return x - (FUSED_SUB_MUL_D((FUSED_MUL_SUB_D(z, (FUSED_MUL_SUB_D(half, y, v * r)), y)), v, S1));
}
#pragma fp_contract reset
