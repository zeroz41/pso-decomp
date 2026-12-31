#ifndef _MATH_H_
#define _MATH_H_

#ifdef __cplusplus
extern "C" {
#endif

double acos(double x);
double asin(double x);
double atan(double x);
double atan2(double y, double x);
double ceil(double x);
double cos(double x);
double floor(double x);
double log(double x);
double pow(double x, double y);
double sin(double x);
double tan(double x);

// MSL defines fabs inline, on the compiler's __fabs.
inline double fabs(double x) {
    return __fabs(x);
}

float cosf(float x);
float logf(float x);
float powf(float x, float y);
float sinf(float x);
float tanf(float x);

#ifdef __cplusplus
}

// The f32 forms of acos and asin. Each one sits at the end of the first file
// that calls it: acosf in TBoss2Fin.cpp, asinf in TBoss6Mine.cpp.
float acosf(float x);
float asinf(float x);

// MSL defines the float square root inline. The game's callers use newton_sqrtf (pso/system/newton_sqrt.h).
// types.h includes this header because the definition must come before a file's first constant.
inline float sqrtf(float x) {
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#endif

#endif
