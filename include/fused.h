#ifndef FUSED_H
#define FUSED_H

/*
 * A fused multiply-add rounds once. Each one in the game is written as CodeWarrior's intrinsic:
 *     __fmadds(a, c, b)   a * c + b
 *     __fmsubs(a, c, b)   a * c - b
 *     __fnmadds(a, c, b)  -(a * c + b)
 *     __fnmsubs(a, c, b)  b - a * c
 * (__fmadd, __fmsub, __fnmadd and __fnmsub in double), so every compiler computes what the original does.
 * Another compiler maps these to fmaf/fma and must build with contraction off (-ffp-contract=off): a
 * multiply-add the source does not spell this way rounds twice in the original too.
 *
 * A contracted a * c + b evaluates its addend first and the intrinsic evaluates it last, so in a few
 * functions the intrinsic pools literals or allocates registers differently. Those functions keep
 * #pragma fp_contract on and spell each fused operation with one of these macros, named after the
 * expression as written: CodeWarrior contracts the expression, every other compiler gets the intrinsic.
 * Assignments keep their compound form (x += a * c compiles differently from x = x + a * c).
 * CodeWarrior also fuses a division by a power of two (it becomes a multiply by the exact reciprocal), so
 * FUSED_ADD_DIV and FUSED_DIV_ADD take only such a divisor.
 * The _D forms are the same in double. MSL's fdlibm.h defines the _D forms for the C library's math.
 */
#ifdef __MWERKS__
#define FUSED_MUL_ADD(a, c, b)       ((a) * (c) + (b))
#define FUSED_ADD_MUL(b, a, c)       ((b) + (a) * (c))
#define FUSED_MUL_SUB(a, c, b)       ((a) * (c) - (b))
#define FUSED_SUB_MUL(b, a, c)       ((b) - (a) * (c))
#define FUSED_NEG_MUL_ADD(a, c, b)   (-((a) * (c) + (b)))
#define FUSED_NEG_ADD_MUL(b, a, c)   (-((b) + (a) * (c)))
#define FUSED_ADD_TO(x, a, c)        ((x) += (a) * (c))
#define FUSED_SUB_FROM(x, a, c)      ((x) -= (a) * (c))
#define FUSED_ADD_DIV(b, a, d)       ((b) + (a) / (d))
#define FUSED_DIV_ADD(a, d, b)       ((a) / (d) + (b))
#define FUSED_MUL_ADD_D(a, c, b)     ((a) * (c) + (b))
#define FUSED_ADD_MUL_D(b, a, c)     ((b) + (a) * (c))
#define FUSED_MUL_SUB_D(a, c, b)     ((a) * (c) - (b))
#define FUSED_SUB_MUL_D(b, a, c)     ((b) - (a) * (c))
#define FUSED_NEG_MUL_ADD_D(a, c, b) (-((a) * (c) + (b)))
#define FUSED_NEG_ADD_MUL_D(b, a, c) (-((b) + (a) * (c)))
#define FUSED_ADD_TO_D(x, a, c)      ((x) += (a) * (c))
#define FUSED_SUB_FROM_D(x, a, c)    ((x) -= (a) * (c))
#else
#define FUSED_MUL_ADD(a, c, b)       __fmadds(a, c, b)
#define FUSED_ADD_MUL(b, a, c)       __fmadds(a, c, b)
#define FUSED_MUL_SUB(a, c, b)       __fmsubs(a, c, b)
#define FUSED_SUB_MUL(b, a, c)       __fnmsubs(a, c, b)
#define FUSED_NEG_MUL_ADD(a, c, b)   __fnmadds(a, c, b)
#define FUSED_NEG_ADD_MUL(b, a, c)   __fnmadds(a, c, b)
#define FUSED_ADD_TO(x, a, c)        ((x) = __fmadds(a, c, x))
#define FUSED_SUB_FROM(x, a, c)      ((x) = __fnmsubs(a, c, x))
#define FUSED_ADD_DIV(b, a, d)       __fmadds(a, 1.0f / (d), b)
#define FUSED_DIV_ADD(a, d, b)       __fmadds(a, 1.0f / (d), b)
#define FUSED_MUL_ADD_D(a, c, b)     __fmadd(a, c, b)
#define FUSED_ADD_MUL_D(b, a, c)     __fmadd(a, c, b)
#define FUSED_MUL_SUB_D(a, c, b)     __fmsub(a, c, b)
#define FUSED_SUB_MUL_D(b, a, c)     __fnmsub(a, c, b)
#define FUSED_NEG_MUL_ADD_D(a, c, b) __fnmadd(a, c, b)
#define FUSED_NEG_ADD_MUL_D(b, a, c) __fnmadd(a, c, b)
#define FUSED_ADD_TO_D(x, a, c)      ((x) = __fmadd(a, c, x))
#define FUSED_SUB_FROM_D(x, a, c)    ((x) = __fnmsub(a, c, x))
#endif

#endif
