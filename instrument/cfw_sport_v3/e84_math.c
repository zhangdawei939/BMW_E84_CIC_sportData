/* Freestanding pure-C IEEE-754 double math helpers for SH-4 CFW app.so (zero libm NEEDED). */
#include <stdint.h>

static const double PI = 3.14159265358979323846;
static const double TWO_PI = 6.28318530717958647692;
static const double HALF_PI = 1.57079632679489661923;

double fabs(double x) {
    return x < 0.0 ? -x : x;
}

double floor(double x) {
    if (x >= 4503599627370496.0 || x <= -4503599627370496.0) return x;
    int64_t i = (int64_t)x;
    return ((double)i > x) ? (double)(i - 1) : (double)i;
}

double ceil(double x) {
    if (x >= 4503599627370496.0 || x <= -4503599627370496.0) return x;
    int64_t i = (int64_t)x;
    return ((double)i < x) ? (double)(i + 1) : (double)i;
}

double fmod(double x, double y) {
    if (y == 0.0) return 0.0;
    double q = x / y;
    int64_t i = (int64_t)q;
    return x - (double)i * y;
}

double sqrt(double x) {
    if (x <= 0.0) return 0.0;
    union { double d; uint64_t u; } v;
    v.d = x;
    v.u = 0x1ff7a3bea91d9b1bULL + (v.u >> 1);
    double r = v.d;
    r = 0.5 * (r + x / r);
    r = 0.5 * (r + x / r);
    r = 0.5 * (r + x / r);
    r = 0.5 * (r + x / r);
    return r;
}

static double sin_core(double x) {
    double x2 = x * x;
    return x * (1.0 + x2 * (-1.0/6.0 + x2 * (1.0/120.0 + x2 * (-1.0/5040.0 +
           x2 * (1.0/362880.0 + x2 * (-1.0/39916800.0))))));
}

static double cos_core(double x) {
    double x2 = x * x;
    return 1.0 + x2 * (-0.5 + x2 * (1.0/24.0 + x2 * (-1.0/720.0 +
           x2 * (1.0/40320.0 + x2 * (-1.0/3628800.0 + x2 * (1.0/479001600.0))))));
}

double sin(double x) {
    x = fmod(x, TWO_PI);
    if (x > PI) x -= TWO_PI;
    if (x < -PI) x += TWO_PI;
    int sgn = 1;
    if (x < 0.0) { sgn = -1; x = -x; }
    if (x > HALF_PI) x = PI - x;
    double r;
    if (x <= 0.7853981633974483) r = sin_core(x);
    else r = cos_core(HALF_PI - x);
    return sgn * r;
}

double cos(double x) {
    return sin(x + HALF_PI);
}

static double atan_unit(double z) {
    /* Rational minimax-like + series valid for |z| <= 1 */
    if (z > 0.4142135623730950) {
        return 0.7853981633974483 + atan_unit((z - 1.0) / (z + 1.0));
    }
    double z2 = z * z;
    return z * (1.0 + z2 * (-1.0/3.0 + z2 * (1.0/5.0 + z2 * (-1.0/7.0 +
           z2 * (1.0/9.0 + z2 * (-1.0/11.0 + z2 * (1.0/13.0)))))));
}

double atan2(double y, double x) {
    if (x == 0.0) return y > 0.0 ? HALF_PI : (y < 0.0 ? -HALF_PI : 0.0);
    double ax = fabs(x), ay = fabs(y);
    double a;
    if (ay <= ax) a = atan_unit(ay / ax);
    else a = HALF_PI - atan_unit(ax / ay);
    if (x < 0.0) a = PI - a;
    if (y < 0.0) a = -a;
    return a;
}

static double ln_pos(double x) {
    if (x <= 0.0) return -1e300;
    int k = 0;
    while (x > 1.41421356237) { x *= 0.5; k++; }
    while (x < 0.70710678118) { x *= 2.0; k--; }
    double t = (x - 1.0) / (x + 1.0);
    double t2 = t * t;
    double s = t * (1.0 + t2 * (1.0/3.0 + t2 * (1.0/5.0 + t2 * (1.0/7.0 + t2 * (1.0/9.0 + t2 * (1.0/11.0))))));
    return 2.0 * s + (double)k * 0.69314718055994530942;
}

static double exp_d(double x) {
    if (x < -700.0) return 0.0;
    if (x > 700.0) return 1e304;
    int k = (int)floor(x * 1.4426950408889634 + 0.5);
    double r = x - (double)k * 0.69314718055994530942;
    double p = 1.0 + r * (1.0 + r * (0.5 + r * (1.0/6.0 + r * (1.0/24.0 +
               r * (1.0/120.0 + r * (1.0/720.0 + r * (1.0/5040.0)))))));
    if (k >= 0) {
        while (k-- > 0) p *= 2.0;
    } else {
        while (k++ < 0) p *= 0.5;
    }
    return p;
}

double pow(double x, double y) {
    if (y == 0.0) return 1.0;
    if (x <= 0.0) return 0.0;
    if (y == 0.5) return sqrt(x);
    if (y == 1.0) return x;
    if (y == 2.0) return x * x;
    return exp_d(y * ln_pos(x));
}

int abs(int x) { return x < 0 ? -x : x; }
long long llround(double x) {
    return (x >= 0.0) ? (long long)(x + 0.5) : (long long)(x - 0.5);
}
unsigned long strlen(const char *s) {
    unsigned long n = 0;
    while (s && s[n]) n++;
    return n;
}
