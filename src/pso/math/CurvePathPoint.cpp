#include "types.h"
#include "pso/math/BinomialCoefficient.h"
#include "pso/system/vector.h"
#include "pso/system/MatrixStack.h"
#include "pso/effect/TDuelEffectString.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/math/CurvePathPoint.h"
#include "fused.h"

s32 compute_bezier_curve_point(CurvePathPoint *points, f32 scale, s32 count, s32 step, s32 closed, Vec *out, s32) {
    f32 sum;
    f32 total;
    f32 ratio;
    s32 i;

    if (points == NULL || count <= 1) {
        return 0;
    }
    sum = 0.0f;
    for (i = 0; i < count; i++) {
        sum += points[i].length;
    }
    if (0.0f == sum) {
        return 0;
    }
    if (closed == 0) {
        total = (s32) (sum - points[count - 1].length);
    } else {
        total = (s32) sum;
    }
    ratio = scale * step; ratio /= total;
    if (ratio >= 1.0f) {
        return 1;
    }
    return TBoss8Dragon::eval_bezier_curve(points, count, closed, out, ratio);
}

s32 TBoss8Dragon::eval_bezier_curve(CurvePathPoint *pts, int count, int closed, Vec *out, f32 t) {
    s32 n;
    s32 i;
    f32 u;
    f32 w;
    f32 a;
    f32 b;
    s32 k;
    if (count <= 2) {
        return 0;
    }
    n = count - 1;
    u = 1.0f - t;
    out->z = out->y = out->x = 0.0f;
    if (closed == 0) {
        for (i = 0; i <= n; i++) {
            k = calc_binomial_coefficient(n, i);
            a = pow(t, (f32)i);
            b = pow(u, (f32)(n - i));
            w = ((f32)k * a) * b;
            out->x = __fmadds(w, pts[i].pos.x, out->x);
            out->y = __fmadds(w, pts[i].pos.y, out->y);
            out->z = __fmadds(w, pts[i].pos.z, out->z);
        }
    } else {
        count = n + 1;
        for (i = 0; i <= n; i++) {
            k = calc_binomial_coefficient(count, i);
            a = pow(t, (f32)i);
            b = pow(u, (f32)(count - i));
            w = ((f32)k * a) * b;
            if (i == n) {
                out->x = __fmadds(w, pts[0].pos.x, out->x);
                out->y = __fmadds(w, pts[0].pos.y, out->y);
                out->z = __fmadds(w, pts[0].pos.z, out->z);
            } else {
                out->x = __fmadds(w, pts[i].pos.x, out->x);
                out->y = __fmadds(w, pts[i].pos.y, out->y);
                out->z = __fmadds(w, pts[i].pos.z, out->z);
            }
        }
    }
    if (1.0f == t) {
        return 1;
    }
    return 0;
}

#pragma fp_contract on
s32 get_vector_from_path(CurvePathPoint *points, f32 scale, s32 count, s32 step, s32 closed, Vec *out) {
    Vec a;
    Vec b;
    Vec d;
    f32 sum;
    f32 pos;
    f32 acc;
    f32 prev;
    s32 total;
    s32 seg;
    s32 i;
    s32 idx;

    if (points == NULL || count <= 1) {
        return 0;
    }
    sum = 0.0f;
    for (i = 0; i < count; i++) {
        sum += points[i].length;
    }
    if (0.0f == sum) {
        return 0;
    }
    pos = scale * step;
    if (closed == 0) {
        total = (s32)(sum - points[count - 1].length);
    } else {
        total = (s32)sum;
    }
    seg = (s32)pos / total;
    FUSED_SUB_FROM(pos, seg, sum);
    if (closed == 0 && seg != 0) {
        VecCopy(out, &points[count - 1].pos);
        return 1;
    }
    acc = 0.0f;
    prev = acc;
    for (i = 0; i < count; i++) {
        acc += points[i].length;
        if (pos <= acc) {
            pos -= prev;
            idx = i;
            break;
        }
        prev = acc;
    }
    if (idx == count - 1) {
        VecCopy(&a, &points[idx].pos);
        VecCopy(&b, &points[0].pos);
    } else {
        VecCopy(&a, &points[idx].pos);
        VecCopy(&b, &points[idx + 1].pos);
    }
    d.x = b.x - a.x;
    d.y = b.y - a.y;
    d.z = b.z - a.z;
    normalize_vector(&d);
    out->x = __fmadds(d.x, pos, a.x);
    out->y = __fmadds(d.y, pos, a.y);
    out->z = __fmadds(d.z, pos, a.z);
    return 0;
}
#pragma fp_contract reset
