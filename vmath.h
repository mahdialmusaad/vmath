/*
   vmath - Mathematical functions for graphical software development.
   Copyright (C) 2026 Mahdi Almusaad

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License along
   with this program; if not, write to the Free Software Foundation, Inc.,
   51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
*/

#ifndef VMATH_H
#define VMATH_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __GNUC__
# define V_THREADLOCAL __thread
#elif defined(_MSC_VER)
# define V_THREADLOCAL __declspec(thread)
#elif __STDC_VERSION__ >= 202311L
# define V_THREADLOCAL thread_local
#else
# define V_THREADLOCAL _Thread_local
#endif

#ifdef VMATH_STATIC
# define VMATH_API static
#else
# define VMATH_API extern
#endif

#ifdef __cplusplus
# define VMATH_STINL inline
#elif defined(__STDC_VERSION__)
# define VMATH_STINL static inline
#elif defined(_MSC_VER)
# define VMATH_STINL static __inline
#elif defined(__GNUC__)
# define VMATH_STINL static __inline__
#else
# define VMATH_STINL static
#endif

#ifdef __GNUC__
# define VMATH_MFUNC VMATH_STINL __attribute__((__const__))
#else
# define VMATH_MFUNC VMATH_STINL
#endif

# define V_TYPE_PAIR(a, b) ((void(*)(__typeof__(a),__typeof__(b)))0)

#ifndef _MSC_VER
# if defined(__cplusplus) || __STDC_VERSION__ >= 202311L
#  define V_AUTOTYPE auto
# else
#  define V_AUTOTYPE __auto_type
# endif
# if defined(__clang__) && !defined(VMATH_NO_IGNORE_WARNINGS)
#  pragma clang diagnostic ignored "-Wc2y-extensions"
# endif
# define G_CONCAT_IMPL(a, b) a##b
# define G_CONCAT(a, b) G_CONCAT_IMPL(a, b)
# define V_GENERIC_N1_IMPL(selector, x, xn) __extension__({ V_AUTOTYPE G_CONCAT(G_PARAM_x,xn) = (x); selector(G_CONCAT(G_PARAM_x,xn))(G_CONCAT(G_PARAM_x,xn)); })
# define V_GENERIC_S2_IMPL(selector, x, xn, y, yn) __extension__({ V_AUTOTYPE G_CONCAT(G_PARAM_x,xn) = (x); V_AUTOTYPE G_CONCAT(G_PARAM_y,yn) = (y); selector(G_CONCAT(G_PARAM_x,xn))(G_CONCAT(G_PARAM_x,xn), G_CONCAT(G_PARAM_y,yn)); })
# define V_GENERIC_P2_IMPL(selector, x, xn, y, yn) __extension__({ V_AUTOTYPE G_CONCAT(G_PARAM_x,xn) = (x); V_AUTOTYPE G_CONCAT(G_PARAM_y,yn) = (y); selector(V_TYPE_PAIR(G_CONCAT(G_PARAM_x,xn), G_CONCAT(G_PARAM_y,yn)))(G_CONCAT(G_PARAM_x,xn), G_CONCAT(G_PARAM_y,yn)); })
# define V_GENERIC_N2_IMPL(selector, x, xn, y, yn) __extension__({ V_AUTOTYPE G_CONCAT(G_PARAM_x,xn) = (x); V_AUTOTYPE G_CONCAT(G_PARAM_y,yn) = (y); selector(G_CONCAT(G_PARAM_x,xn) + G_CONCAT(G_PARAM_y,yn))(G_CONCAT(G_PARAM_x,xn), G_CONCAT(G_PARAM_y,yn)); })
# define V_GENERIC_N3_IMPL(selector, x, xn, y, yn, z, zn) __extension__({ V_AUTOTYPE G_CONCAT(G_PARAM_x,xn) = (x); V_AUTOTYPE G_CONCAT(G_PARAM_y,yn) = (y); V_AUTOTYPE G_CONCAT(G_PARAM_z,zn) = (z); selector(G_CONCAT(G_PARAM_x,xn) + G_CONCAT(G_PARAM_y,yn) + G_CONCAT(G_PARAM_z,zn))(G_CONCAT(G_PARAM_x,xn), G_CONCAT(G_PARAM_y,yn), G_CONCAT(G_PARAM_z,zn)); })
# define V_GENERIC_S3_IMPL(selector, x, xn, y, yn, z, zn) __extension__({ V_AUTOTYPE G_CONCAT(G_PARAM_x,xn) = (x); V_AUTOTYPE G_CONCAT(G_PARAM_y,yn) = (y); V_AUTOTYPE G_CONCAT(G_PARAM_z,zn) = (z); selector(G_CONCAT(G_PARAM_x,xn))(G_CONCAT(G_PARAM_x,xn), G_CONCAT(G_PARAM_y,yn), G_CONCAT(G_PARAM_z,zn)); })
# define V_GENERIC_N1(selector, x) V_GENERIC_N1_IMPL(selector, x, __COUNTER__)
# define V_GENERIC_S2(selector, x, y) V_GENERIC_S2_IMPL(selector, x, __COUNTER__, y, __COUNTER__)
# define V_GENERIC_P2(selector, x, y) V_GENERIC_P2_IMPL(selector, x, __COUNTER__, y, __COUNTER__)
# define V_GENERIC_N2(selector, x, y) V_GENERIC_N2_IMPL(selector, x, __COUNTER__, y, __COUNTER__)
# define V_GENERIC_N3(selector, x, y, z) V_GENERIC_N3_IMPL(selector, x, __COUNTER__, y, __COUNTER__, z, __COUNTER__)
# define V_GENERIC_S3(selector, x, y, z) V_GENERIC_S3_IMPL(selector, x, __COUNTER__, y, __COUNTER__, z, __COUNTER__)
#else
# define V_GENERIC_N1(selector, x) selector((x))((x))
# define V_GENERIC_S2(selector, x, y) selector((x))((x), (y))
# define V_GENERIC_P2(selector, x, y) selector(V_TYPE_PAIR((x), (y)))((x), (y))
# define V_GENERIC_N2(selector, x, y) selector((x) + (y))((x), (y))
# define V_GENERIC_N3(selector, x, y, z) selector(((x) + (y) + (z)))((x), (y), (z))
# define V_GENERIC_S3(selector, x, y, z) selector(((x)))((x), (y), (z))
#endif

#ifdef __cplusplus
# define VMATH_INIT(t, ...) t __VA_ARGS__
# define VMATH_CAST(t, ...) static_cast<t>(__VA_ARGS__)
# define VMATH_RCAST(t, ...) reinterpret_cast<t>(__VA_ARGS__)
#else
# define VMATH_INIT(t, ...) (t)__VA_ARGS__
# define VMATH_CAST(t, ...) (t)__VA_ARGS__
# define VMATH_RCAST(t, ...) (t)__VA_ARGS__
#endif

#define V_EPSILON 1.0e-30
#define V_PI 3.14159265358979323846
#define V_SQRT2 1.41421356237309504880
#define V_RADIAN (V_PI / 180.0)
#define V_DEGREE (180.0 / V_PI)

#define V_EPSILONF (VMATH_CAST(float, V_EPSILON))
#define V_PIF (VMATH_CAST(float, V_PI))
#define V_SQRT2F (VMATH_CAST(float, V_SQRT2))
#define V_RADIANF (VMATH_CAST(float, V_RADIAN))
#define V_DEGREEF (VMATH_CAST(float, V_DEGREE))

VMATH_STINL float vexpf(float x) { return expf(x); }
VMATH_STINL double vexpd(double x) { return exp(x); }
VMATH_STINL long double vexpld(long double x) { return expl(x); }

VMATH_STINL float vexp2f(float x) { return exp2f(x); }
VMATH_STINL double vexp2d(double x) { return exp2(x); }
VMATH_STINL long double vexp2ld(long double x) { return exp2l(x); }

VMATH_STINL float vlogf(float x) { return logf(x); }
VMATH_STINL double vlogd(double x) { return log(x); }
VMATH_STINL long double vlogld(long double x) { return logl(x); }

VMATH_STINL float vlog10f(float x) { return log10f(x); }
VMATH_STINL double vlog10d(double x) { return log10(x); }
VMATH_STINL long double vlog10ld(long double x) { return log10l(x); }

VMATH_STINL float vlog2f(float x) { return log2f(x); }
VMATH_STINL double vlog2d(double x) { return log2(x); }
VMATH_STINL long double vlog2ld(long double x) { return log2l(x); }

VMATH_STINL float vpowf(float x, float y) { return powf(x, y); }
VMATH_STINL double vpowd(double x, double y) { return pow(x, y); }
VMATH_STINL long double vpowld(long double x, long double y) { return powl(x, y); }

VMATH_STINL float vsqrtf(float x) { return sqrtf(x); }
VMATH_STINL double vsqrtd(double x) { return sqrt(x); }
VMATH_STINL long double vsqrtld(long double x) { return sqrtl(x); }

VMATH_STINL float vhypotf(float x, float y) { return hypotf(x, y); }
VMATH_STINL double vhypotd(double x, double y) { return hypot(x, y); }
VMATH_STINL long double vhypotld(long double x, long double y) { return hypotl(x, y); }

VMATH_STINL float vsinf(float x) { return sinf(x); }
VMATH_STINL double vsind(double x) { return sin(x); }
VMATH_STINL long double vsinld(long double x) { return sinl(x); }

VMATH_STINL float vcosf(float x) { return cosf(x); }
VMATH_STINL double vcosd(double x) { return cos(x); }
VMATH_STINL long double vcosld(long double x) { return cosl(x); }

VMATH_STINL float vtanf(float x) { return tanf(x); }
VMATH_STINL double vtand(double x) { return tan(x); }
VMATH_STINL long double vtanld(long double x) { return tanl(x); }

VMATH_STINL float vasinf(float x) { return asinf(x); }
VMATH_STINL double vasind(double x) { return asin(x); }
VMATH_STINL long double vasinld(long double x) { return asinl(x); }

VMATH_STINL float vacosf(float x) { return acosf(x); }
VMATH_STINL double vacosd(double x) { return acos(x); }
VMATH_STINL long double vacosld(long double x) { return acosl(x); }

VMATH_STINL float vatanf(float x) { return atanf(x); }
VMATH_STINL double vatand(double x) { return atan(x); }
VMATH_STINL long double vatanld(long double x) { return atanl(x); }

VMATH_STINL float vatan2f(float y, float x) { return atan2f(y, x); }
VMATH_STINL double vatan2d(double y, double x) { return atan2(y, x); }
VMATH_STINL long double vatan2ld(long double y, long double x) { return atan2l(y, x); }

VMATH_STINL float vsinhf(float x) { return sinhf(x); }
VMATH_STINL double vsinhd(double x) { return sinh(x); }
VMATH_STINL long double vsinhld(long double x) { return sinhl(x); }

VMATH_STINL float vcoshf(float x) { return coshf(x); }
VMATH_STINL double vcoshd(double x) { return cosh(x); }
VMATH_STINL long double vcoshld(long double x) { return coshl(x); }

VMATH_STINL float vtanhf(float x) { return tanhf(x); }
VMATH_STINL double vtanhd(double x) { return tanh(x); }
VMATH_STINL long double vtanhld(long double x) { return tanhl(x); }

VMATH_STINL float vasinhf(float x) { return asinhf(x); }
VMATH_STINL double vasinhd(double x) { return asinh(x); }
VMATH_STINL long double vasinhld(long double x) { return asinhl(x); }

VMATH_STINL float vacoshf(float x) { return acoshf(x); }
VMATH_STINL double vacoshd(double x) { return acosh(x); }
VMATH_STINL long double vacoshld(long double x) { return acoshl(x); }

VMATH_STINL float vatanhf(float x) { return atanhf(x); }
VMATH_STINL double vatanhd(double x) { return atanh(x); }
VMATH_STINL long double vatanhld(long double x) { return atanhl(x); }

VMATH_STINL float vceilf(float x) { return ceilf(x); }
VMATH_STINL double vceild(double x) { return ceil(x); }
VMATH_STINL long double vceilld(long double x) { return ceill(x); }

VMATH_STINL float vfloorf(float x) { return floorf(x); }
VMATH_STINL double vfloord(double x) { return floor(x); }
VMATH_STINL long double vfloorld(long double x) { return floorl(x); }

VMATH_STINL float vtruncf(float x) { return truncf(x); }
VMATH_STINL double vtruncd(double x) { return trunc(x); }
VMATH_STINL long double vtruncld(long double x) { return truncl(x); }

#define VMATH_EXP_SELECTOR(t) _Generic(t, long double: vexpld, float: vexpf, default: vexpd)
#define VMATH_EXP2_SELECTOR(t) _Generic(t, long double: vexp2ld, float: vexp2f, default: vexp2d)
#define VMATH_LOG_SELECTOR(t) _Generic(t, long double: vlogld, float: vlogf, default: vlogd)
#define VMATH_LOG10_SELECTOR(t) _Generic(t, long double: vlog10ld, float: vlog10f, default: vlog10d)
#define VMATH_LOG2_SELECTOR(t) _Generic(t, long double: vlog2ld, float: vlog2f, default: vlog2d)
#define VMATH_POW_SELECTOR(t) _Generic(t, long double: vpowld, float: vpowf, default: vpowd)
#define VMATH_SQRT_SELECTOR(t) _Generic(t, long double: vsqrtld, float: vsqrtf, default: vsqrtd)
#define VMATH_HYPOT_SELECTOR(t) _Generic(t, long double: vhypotld, float: vhypotf, default: vhypotd)
#define VMATH_SIN_SELECTOR(t) _Generic(t, long double: vsinld, float: vsinf, default: vsind)
#define VMATH_COS_SELECTOR(t) _Generic(t, long double: vcosld, float: vcosf, default: vcosd)
#define VMATH_TAN_SELECTOR(t) _Generic(t, long double: vtanld, float: vtanf, default: vtand)
#define VMATH_ASIN_SELECTOR(t) _Generic(t, long double: vasinld, float: vasinf, default: vasind)
#define VMATH_ACOS_SELECTOR(t) _Generic(t, long double: vacosld, float: vacosf, default: vacosd)
#define VMATH_ATAN_SELECTOR(t) _Generic(t, long double: vatanld, float: vatanf, default: vatand)
#define VMATH_ATAN2_SELECTOR(t) _Generic(t, long double: vatan2ld, float: vatan2f, default: vatan2d)
#define VMATH_SINH_SELECTOR(t) _Generic(t, long double: vsinhld, float: vsinhf, default: vsinhd)
#define VMATH_COSH_SELECTOR(t) _Generic(t, long double: vcoshld, float: vcoshf, default: vcoshd)
#define VMATH_TANH_SELECTOR(t) _Generic(t, long double: vtanhld, float: vtanhf, default: vtanhd)
#define VMATH_ASINH_SELECTOR(t) _Generic(t, long double: vasinhld, float: vasinhf, default: vasinhd)
#define VMATH_ACOSH_SELECTOR(t) _Generic(t, long double: vacoshld, float: vacoshf, default: vacoshd)
#define VMATH_ATANH_SELECTOR(t) _Generic(t, long double: vatanhld, float: vatanhf, default: vatanhd)
#define VMATH_CEIL_SELECTOR(t) _Generic(t, long double: vceilld, float: vceilf, default: vceild)
#define VMATH_FLOOR_SELECTOR(t) _Generic(t, long double: vfloorld, float: vfloorf, default: vfloord)
#define VMATH_TRUNC_SELECTOR(t) _Generic(t, long double: vtruncld, float: vtruncf, default: vtruncd)

#define vexp(x) V_GENERIC_N1(VMATH_EXP_SELECTOR, x)
#define vexp2(x) V_GENERIC_N1(VMATH_EXP2_SELECTOR, x)
#define vlog(x) V_GENERIC_N1(VMATH_LOG_SELECTOR, x)
#define vlog10(x) V_GENERIC_N1(VMATH_LOG10_SELECTOR, x)
#define vlog2(x) V_GENERIC_N1(VMATH_LOG2_SELECTOR, x)
#define vpow(x, y) V_GENERIC_N2(VMATH_POW_SELECTOR, x, y)
#define vsqrt(x) V_GENERIC_N1(VMATH_SQRT_SELECTOR, x)
#define vhypot(x, y) V_GENERIC_N2(VMATH_HYPOT_SELECTOR, x, y)
#define vsin(x) V_GENERIC_N1(VMATH_SIN_SELECTOR, x)
#define vcos(x) V_GENERIC_N1(VMATH_COS_SELECTOR, x)
#define vtan(x) V_GENERIC_N1(VMATH_TAN_SELECTOR, x)
#define vasin(x) V_GENERIC_N1(VMATH_ASIN_SELECTOR, x)
#define vacos(x) V_GENERIC_N1(VMATH_ACOS_SELECTOR, x)
#define vatan(x) V_GENERIC_N1(VMATH_ATAN_SELECTOR, x)
#define vatan2(y, x) V_GENERIC_N2(VMATH_ATAN2_SELECTOR, y, x)
#define vsinh(x) V_GENERIC_N1(VMATH_SINH_SELECTOR, x)
#define vcosh(x) V_GENERIC_N1(VMATH_COSH_SELECTOR, x)
#define vtanh(x) V_GENERIC_N1(VMATH_TANH_SELECTOR, x)
#define vasinh(x) V_GENERIC_N1(VMATH_ASINH_SELECTOR, x)
#define vacosh(x) V_GENERIC_N1(VMATH_ACOSH_SELECTOR, x)
#define vatanh(x) V_GENERIC_N1(VMATH_ATANH_SELECTOR, x)
#define vceil(x) V_GENERIC_N1(VMATH_CEIL_SELECTOR, x)
#define vfloor(x) V_GENERIC_N1(VMATH_FLOOR_SELECTOR, x)
#define vtrunc(x) V_GENERIC_N1(VMATH_TRUNC_SELECTOR, x)

VMATH_MFUNC int visnanf(float x) { return isnanf(x); }
VMATH_MFUNC int visnand(double x) { return isnanf(x); }
VMATH_MFUNC int visnanld(long double x) { return isnanl(x); }

VMATH_MFUNC int visinff(float x) { return isinff(x); }
VMATH_MFUNC int visinfd(double x) { return isinff(x); }
VMATH_MFUNC int visinfld(long double x) { return isinfl(x); }

#define VMATH_ISNAN_SELECTOR(t) _Generic(t, long double: visnanld, float: visnanf, default: visnand)
#define VMATH_ISINF_SELECTOR(t) _Generic(t, long double: visinfld, float: visinff, default: visinfd)

#define visnan(x) V_GENERIC_N1(VMATH_ISNAN_SELECTOR, x)
#define visinf(x) V_GENERIC_N1(VMATH_ISINF_SELECTOR, x)

VMATH_MFUNC int vabsi(int x) { return x < 0 ? -x : x; }
VMATH_MFUNC long vabsl(long x) { return x < 0L ? -x : x; }
VMATH_MFUNC long long vabsll(long long x) { return x < 0LL ? -x : x; }
VMATH_MFUNC unsigned vabsu(unsigned x) { return x; }
VMATH_MFUNC unsigned long vabsul(unsigned long x) { return x; }
VMATH_MFUNC unsigned long long vabsull(unsigned long long x) { return x; }
VMATH_MFUNC float vabsf(float x) { return x < 0.0f ? -x : x; }
VMATH_MFUNC double vabsd(double x) { return x < 0.0 ? -x : x; }
VMATH_MFUNC long double vabsld(long double x) { return x < 0.0L ? -x : x; }

VMATH_MFUNC int vmini(int x, int y) { return x < y ? x : y; }
VMATH_MFUNC long vminl(long x, long y) { return x < y ? x : y; }
VMATH_MFUNC long long vminll(long long x, long long y) { return x < y ? x : y; }
VMATH_MFUNC unsigned vminu(unsigned x, unsigned y) { return x < y ? x : y; }
VMATH_MFUNC unsigned long vminul(unsigned long x, unsigned long y) { return x < y ? x : y; }
VMATH_MFUNC unsigned long long vminull(unsigned long long x, unsigned long long y) { return x < y ? x : y; }
VMATH_MFUNC float vminf(float x, float y) { return x < y ? x : y; }
VMATH_MFUNC double vmind(double x, double y) { return x < y ? x : y; }
VMATH_MFUNC long double vminld(long double x, long double y) { return x < y ? x : y; }

VMATH_MFUNC int vmaxi(int x, int y) { return x > y ? x : y; }
VMATH_MFUNC long vmaxl(long x, long y) { return x > y ? x : y; }
VMATH_MFUNC long long vmaxll(long long x, long long y) { return x > y ? x : y; }
VMATH_MFUNC unsigned vmaxu(unsigned x, unsigned y) { return x > y ? x : y; }
VMATH_MFUNC unsigned long vmaxul(unsigned long x, unsigned long y) { return x > y ? x : y; }
VMATH_MFUNC unsigned long long vmaxull(unsigned long long x, unsigned long long y) { return x > y ? x : y; }
VMATH_MFUNC float vmaxf(float x, float y) { return x > y ? x : y; }
VMATH_MFUNC double vmaxd(double x, double y) { return x > y ? x : y; }
VMATH_MFUNC long double vmaxld(long double x, long double y) { return x > y ? x : y; }

VMATH_MFUNC int vclampi(int x, int min, int max) { return x > max ? max : (x < min ? min : x); }
VMATH_MFUNC long vclampl(long x, long min, long max) { return x > max ? max : (x < min ? min : x); }
VMATH_MFUNC long long vclampll(long long x, long long min, long long max) { return x > max ? max : (x < min ? min : x); }
VMATH_MFUNC unsigned vclampu(unsigned x, unsigned min, unsigned max) { return x > max ? max : (x < min ? min : x); }
VMATH_MFUNC unsigned long vclampul(unsigned long x, unsigned long min, unsigned long max) { return x > max ? max : (x < min ? min : x); }
VMATH_MFUNC unsigned long long vclampull(unsigned long long x, unsigned long long min, unsigned long long max) { return x > max ? max : (x < min ? min : x); }
VMATH_MFUNC float vclampf(float x, float min, float max) { return x > max ? max : (x < min ? min : x); }
VMATH_MFUNC double vclampd(double x, double min, double max) { return x > max ? max : (x < min ? min : x); }
VMATH_MFUNC long double vclampld(long double x, long double min, long double max) { return x > max ? max : (x < min ? min : x); }

VMATH_MFUNC int vequalf(float x, float y) { return vabsf(x - y) <= VMATH_CAST(float, V_EPSILON); }
VMATH_MFUNC int vequald(double x, double y) { return vabsd(x - y) <= V_EPSILON; }
VMATH_MFUNC int vequalld(long double x, long double y) { return vabsld(x - y) <= VMATH_CAST(long double, V_EPSILON); }

VMATH_MFUNC float vmixf(float x, float y, float t) { return x * (1.0f - t) + y * t; }
VMATH_MFUNC double vmixd(double x, double y, double t) { return x * (1.0 - t) + y * t; }
VMATH_MFUNC long double vmixld(long double x, long double y, long double t) { return x * (1.0L - t) + y * t; }

VMATH_MFUNC int vsigni(int x) { return x != 0 ? (x < 0 ? -1 : 1) : 0; }
VMATH_MFUNC long vsignl(long x) { return x != 0 ? (x < 0 ? -1 : 1) : 0; }
VMATH_MFUNC long long vsignll(long long x) { return x != 0 ? (x < 0 ? -1 : 1) : 0; }
VMATH_MFUNC unsigned vsignu(unsigned x) { return x != 0 ? 1 : 0; }
VMATH_MFUNC unsigned long vsignul(unsigned long x) { return x != 0 ? 1 : 0; }
VMATH_MFUNC unsigned long long vsignull(unsigned long long x) { return x != 0 ? 1 : 0; }
VMATH_MFUNC float vsignf(float x) { return !vequalf(x, 0.0f) ? (x < 0.0f ? -1.0f : 1.0f) : 0.0f; }
VMATH_MFUNC double vsignd(double x) { return !vequald(x, 0.0) ? (x < 0.0 ? -1.0 : 1.0) : 0.0; }
VMATH_MFUNC long double vsignld(long double x) { return !vequalld(x, 0.0L) ? (x < 0.0L ? -1.0L : 1.0L) : 0.0L; }

#define VMATH_ABS_SELECTOR(t) _Generic(t,\
	int: vabsi, long: vabsl, long long: vabsll, unsigned: vabsu, unsigned long: vabsul, unsigned long long: vabsull, float: vabsf, double: vabsd, long double: vabsld,\
	vec2: vec2abs, vec3: vec3abs, vec4: vec4abs, dvec2: dvec2abs, dvec3: dvec3abs, dvec4: dvec4abs, ivec2: ivec2abs, ivec3: ivec3abs, ivec4: ivec4abs\
)
#define VMATH_MIN_SELECTOR(t) _Generic(t,\
	int: vmini, long: vminl, long long: vminll, unsigned: vminu, unsigned long: vminul, unsigned long long: vminull, float: vminf, double: vmind, long double: vminld,\
	vec2: vec2min, vec3: vec3min, vec4: vec4min, dvec2: dvec2min, dvec3: dvec3min, dvec4: dvec4min, ivec2: ivec2min, ivec3: ivec3min, ivec4: ivec4min, uvec2: uvec2min, uvec3: uvec3min, uvec4: uvec4min\
)
#define VMATH_MAX_SELECTOR(t) _Generic(t,\
	int: vmaxi, long: vmaxl, long long: vmaxll, unsigned: vmaxu, unsigned long: vmaxul, unsigned long long: vmaxull, float: vmaxf, double: vmaxd, long double: vmaxld,\
	vec2: vec2max, vec3: vec3max, vec4: vec4max, dvec2: dvec2max, dvec3: dvec3max, dvec4: dvec4max, ivec2: ivec2max, ivec3: ivec3max, ivec4: ivec4max, uvec2: uvec2max, uvec3: uvec3max, uvec4: uvec4max\
)
#define VMATH_CLAMP_SELECTOR(t) _Generic(t, int: vclampi, long: vclampl, long long: vclampll, unsigned: vclampu, unsigned long: vclampul, unsigned long long: vclampull, float: vclampf, double: vclampd, long double: vclampld)
#define VMATH_EQUAL_SELECTOR(t) _Generic(t,\
	float: vequalf, double: vequald, long double: vequalld,\
	vec2: vec2equal, vec3: vec3equal, vec4: vec4equal, dvec2: dvec2equal, dvec3: dvec3equal, dvec4: dvec4equal, ivec2: ivec2equal, ivec3: ivec3equal, ivec4: ivec4equal, uvec2: uvec2equal, uvec3: uvec3equal, uvec4: uvec4equal, quat: quatequal, mat3: mat3equal, mat4: mat4equal\
)
#define VMATH_MIX_SELECTOR(t) _Generic(t,\
	float: vmixf, double: vmixd, long double: vmixld,\
	vec2: vec2mix, vec3: vec3mix, vec4: vec4mix, dvec2: dvec2mix, dvec3: dvec3mix, dvec4: dvec4mix, quat: quatmix\
)
#define VMATH_SIGN_SELECTOR(t) _Generic(t, int: vsigni, long: vsignl, long long: vsignll, unsigned: vsignu, unsigned long: vsignul, unsigned long long: vsignull, float: vsignf, double: vsignd, long double: vsignld)

#define vabs(x) V_GENERIC_N1(VMATH_ABS_SELECTOR, x)
#define vmin(x,y) V_GENERIC_N2(VMATH_MIN_SELECTOR, x, y)
#define vmax(x,y) V_GENERIC_N2(VMATH_MAX_SELECTOR, x, y)
#define vclamp(x,min,max) V_GENERIC_N3(VMATH_CLAMP_SELECTOR, x, min, max)
#define vequal(x, y) V_GENERIC_N2(VMATH_EQUAL_SELECTOR, x, y)
#define vsign(x) V_GENERIC_N1(VMATH_SIGN_SELECTOR, x)
#define vmix(x, y, t) V_GENERIC_S3(VMATH_MIX_SELECTOR, x, y, t)

typedef struct vec2 { float x, y; } vec2;
typedef struct vec3 { float x, y, z; } vec3;
typedef struct vec4 { float x, y, z, w; } vec4;

typedef struct dvec2 { double x, y; } dvec2;
typedef struct dvec3 { double x, y, z; } dvec3;
typedef struct dvec4 { double x, y, z, w; } dvec4;

typedef struct ivec2 { int x, y; } ivec2;
typedef struct ivec3 { int x, y, z; } ivec3;
typedef struct ivec4 { int x, y, z, w; } ivec4;

typedef struct uvec2 { unsigned x, y; } uvec2;
typedef struct uvec3 { unsigned x, y, z; } uvec3;
typedef struct uvec4 { unsigned x, y, z, w; } uvec4;

typedef struct quat { float w, x, y, z; } quat;

#if !defined(VMATH_NO_IGNORE_WARNINGS)
# if defined(__clang__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wc11-extensions"
#  ifdef __cplusplus
#   pragma clang diagnostic ignored "-Wgnu-anonymous-struct"
#  endif
# elif defined(_MSC_VER)
#  pragma warning(push)
#  pragma warning(disable:4201)
# endif
#endif

typedef union mat3 {
	struct { float m00, m01, m02, m10, m11, m12, m20, m21, m22; };
	struct { vec3 v0, v1, v2; };
	float d[9]; float m[3][3]; vec3 v[3];
} mat3;

typedef union mat4 {
	struct { float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33; };
	struct { vec4 v0, v1, v2, v3; };
	float d[16]; float m[4][4]; vec4 v[4];
} mat4;

#if !defined(VMATH_NO_IGNORE_WARNINGS)
# ifdef __clang__
#  pragma clang diagnostic pop
# elif defined(_MSC_VER)
#  pragma warning(pop)
# endif
#endif

#define vec2(x, y) (VMATH_INIT(vec2, { VMATH_CAST(float, x), VMATH_CAST(float, y) }))
#define vec3(x, y, z) (VMATH_INIT(vec3, { VMATH_CAST(float, x), VMATH_CAST(float, y), VMATH_CAST(float, z) }))
#define vec4(x, y, z, w) (VMATH_INIT(vec4, { VMATH_CAST(float, x), VMATH_CAST(float, y), VMATH_CAST(float, z), VMATH_CAST(float, w) }))

#define dvec2(x, y) (VMATH_INIT(dvec2, { VMATH_CAST(double, x), VMATH_CAST(double, y) }))
#define dvec3(x, y, z) (VMATH_INIT(dvec3, { VMATH_CAST(double, x), VMATH_CAST(double, y), VMATH_CAST(double, z) }))
#define dvec4(x, y, z, w) (VMATH_INIT(dvec4, { VMATH_CAST(double, x), VMATH_CAST(double, y), VMATH_CAST(double, z), VMATH_CAST(double, w) }))

#define ivec2(x, y) (VMATH_INIT(ivec2, { VMATH_CAST(int, x), VMATH_CAST(int, y) }))
#define ivec3(x, y, z) (VMATH_INIT(ivec3, { VMATH_CAST(int, x), VMATH_CAST(int, y), VMATH_CAST(int, z) }))
#define ivec4(x, y, z, w) (VMATH_INIT(ivec4, { VMATH_CAST(int, x), VMATH_CAST(int, y), VMATH_CAST(int, z), VMATH_CAST(int, w) }))

#define uvec2(x, y) (VMATH_INIT(uvec2, { VMATH_CAST(unsigned, x), VMATH_CAST(unsigned, y) }))
#define uvec3(x, y, z) (VMATH_INIT(uvec3, { VMATH_CAST(unsigned, x), VMATH_CAST(unsigned, y), VMATH_CAST(unsigned, z) }))
#define uvec4(x, y, z, w) (VMATH_INIT(uvec4, { VMATH_CAST(unsigned, x), VMATH_CAST(unsigned, y), VMATH_CAST(unsigned, z), VMATH_CAST(unsigned, w) }))

#define quat(w, x, y, z) (VMATH_INIT(quat, { VMATH_CAST(float, w), VMATH_CAST(float, x), VMATH_CAST(float, y), VMATH_CAST(float, z) }))

#define mat3(x) (VMATH_INIT(mat3, {{ VMATH_CAST(float, x), 0.0f, 0.0f, 0.0f, VMATH_CAST(float, x), 0.0f, 0.0f, 0.0f, VMATH_CAST(float, x) }}))
#define mat4(x) (VMATH_INIT(mat4, {{ VMATH_CAST(float, x), 0.0f, 0.0f, 0.0f, 0.0f, VMATH_CAST(float, x), 0.0f, 0.0f, 0.0f, 0.0f, VMATH_CAST(float, x), 0.0f, 0.0f, 0.0f, 0.0f, VMATH_CAST(float, x) }}))

#define vec2i (VMATH_INIT(vec2, { 0.0f, 0.0f }))
#define vec3i (VMATH_INIT(vec3, { 0.0f, 0.0f, 0.0f }))
#define vec4i (VMATH_INIT(vec4, { 0.0f, 0.0f, 0.0f, 0.0f }))

#define dvec2i (VMATH_INIT(dvec2, { 0.0, 0.0 }))
#define dvec3i (VMATH_INIT(dvec3, { 0.0, 0.0, 0.0 }))
#define dvec4i (VMATH_INIT(dvec4, { 0.0, 0.0, 0.0, 0.0 }))

#define ivec2i (VMATH_INIT(ivec2, { 0, 0 }))
#define ivec3i (VMATH_INIT(ivec3, { 0, 0, 0 }))
#define ivec4i (VMATH_INIT(ivec4, { 0, 0, 0, 0 }))

#define uvec2i (VMATH_INIT(uvec2, { 0u, 0u }))
#define uvec3i (VMATH_INIT(uvec3, { 0u, 0u, 0u }))
#define uvec4i (VMATH_INIT(uvec4, { 0u, 0u, 0u, 0u }))

#define quati (VMATH_INIT(quat, { 1.0f, 0.0f, 0.0f, 0.0f }))

#define mat3i (VMATH_INIT(mat3, {{ 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f }}))
#define mat4i (VMATH_INIT(mat4, {{ 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f }}))

VMATH_MFUNC vec2 vec2s(float scalar) { return VMATH_INIT(vec2, { scalar, scalar }); }
VMATH_MFUNC vec3 vec3s(float scalar) { return VMATH_INIT(vec3, { scalar, scalar, scalar }); }
VMATH_MFUNC vec4 vec4s(float scalar) { return VMATH_INIT(vec4, { scalar, scalar, scalar, scalar }); }
VMATH_MFUNC dvec2 dvec2s(double scalar) { return VMATH_INIT(dvec2, { scalar, scalar }); }
VMATH_MFUNC dvec3 dvec3s(double scalar) { return VMATH_INIT(dvec3, { scalar, scalar, scalar }); }
VMATH_MFUNC dvec4 dvec4s(double scalar) { return VMATH_INIT(dvec4, { scalar, scalar, scalar, scalar }); }
VMATH_MFUNC ivec2 ivec2s(int scalar) { return VMATH_INIT(ivec2, { scalar, scalar }); }
VMATH_MFUNC ivec3 ivec3s(int scalar) { return VMATH_INIT(ivec3, { scalar, scalar, scalar }); }
VMATH_MFUNC ivec4 ivec4s(int scalar) { return VMATH_INIT(ivec4, { scalar, scalar, scalar, scalar }); }
VMATH_MFUNC uvec2 uvec2s(unsigned scalar) { return VMATH_INIT(uvec2, { scalar, scalar }); }
VMATH_MFUNC uvec3 uvec3s(unsigned scalar) { return VMATH_INIT(uvec3, { scalar, scalar, scalar }); }
VMATH_MFUNC uvec4 uvec4s(unsigned scalar) { return VMATH_INIT(uvec4, { scalar, scalar, scalar, scalar }); }

VMATH_MFUNC vec3 vec3v(vec2 v, float z) { return VMATH_INIT(vec3, { v.x, v.y, z }); }
VMATH_MFUNC vec4 vec4v(vec3 v, float w) { return VMATH_INIT(vec4, { v.x, v.y, v.z, w }); }
VMATH_MFUNC vec4 vec4v2(vec2 xy, vec2 zw) { return VMATH_INIT(vec4, { xy.x, xy.y, zw.x, zw.y }); }
VMATH_MFUNC dvec3 dvec3v(dvec2 v, double z) { return VMATH_INIT(dvec3, { v.x, v.y, z }); }
VMATH_MFUNC dvec4 dvec4v(dvec3 v, double w) { return VMATH_INIT(dvec4, { v.x, v.y, v.z, w }); }
VMATH_MFUNC dvec4 dvec4v2(dvec2 xy, dvec2 zw) { return VMATH_INIT(dvec4, { xy.x, xy.y, zw.x, zw.y }); }
VMATH_MFUNC ivec3 ivec3v(ivec2 v, int z) { return VMATH_INIT(ivec3, { v.x, v.y, z }); }
VMATH_MFUNC ivec4 ivec4v(ivec3 v, int w) { return VMATH_INIT(ivec4, { v.x, v.y, v.z, w }); }
VMATH_MFUNC ivec4 ivec4v2(ivec2 xy, ivec2 zw) { return VMATH_INIT(ivec4, { xy.x, xy.y, zw.x, zw.y }); }
VMATH_MFUNC uvec3 uvec3v(uvec2 v, unsigned z) { return VMATH_INIT(uvec3, { v.x, v.y, z }); }
VMATH_MFUNC uvec4 uvec4v(uvec3 v, unsigned w) { return VMATH_INIT(uvec4, { v.x, v.y, v.z, w }); }
VMATH_MFUNC uvec4 uvec4v2(uvec2 xy, uvec2 zw) { return VMATH_INIT(uvec4, { xy.x, xy.y, zw.x, zw.y }); }
VMATH_MFUNC quat quatv(float w, vec3 v) { return VMATH_INIT(quat, { w, v.x, v.y, v.z }); }

VMATH_MFUNC mat3 mat3a(float a, float b, float c, float d, float e, float f, float g, float h, float i) { return VMATH_INIT(mat3, {{ a, b, c, d, e, f, g, h, i }}); }
VMATH_MFUNC mat4 mat4a(float a, float b, float c, float d, float e, float f, float g, float h, float i, float j, float k, float l, float m, float n, float o, float p) { return VMATH_INIT(mat4, {{ a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p }}); }

VMATH_MFUNC mat3 mat3v(vec3 r0, vec3 r1, vec3 r2) { mat3 a; a.v0 = r0; a.v1 = r1; a.v2 = r2; return a; }
VMATH_MFUNC mat4 mat4v(vec4 r0, vec4 r1, vec4 r2, vec4 r3) { mat4 a; a.v0 = r0; a.v1 = r1; a.v2 = r2; a.v3 = r3; return a; }

VMATH_MFUNC vec2 vec2add(vec2 a, vec2 b) { return VMATH_INIT(vec2, { a.x + b.x, a.y + b.y }); }
VMATH_MFUNC vec3 vec3add(vec3 a, vec3 b) { return VMATH_INIT(vec3, { a.x + b.x, a.y + b.y, a.z + b.z }); }
VMATH_MFUNC vec4 vec4add(vec4 a, vec4 b) { return VMATH_INIT(vec4, { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }); }
VMATH_MFUNC dvec2 dvec2add(dvec2 a, dvec2 b) { return VMATH_INIT(dvec2, { a.x + b.x, a.y + b.y }); }
VMATH_MFUNC dvec3 dvec3add(dvec3 a, dvec3 b) { return VMATH_INIT(dvec3, { a.x + b.x, a.y + b.y, a.z + b.z }); }
VMATH_MFUNC dvec4 dvec4add(dvec4 a, dvec4 b) { return VMATH_INIT(dvec4, { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }); }
VMATH_MFUNC ivec2 ivec2add(ivec2 a, ivec2 b) { return VMATH_INIT(ivec2, { a.x + b.x, a.y + b.y }); }
VMATH_MFUNC ivec3 ivec3add(ivec3 a, ivec3 b) { return VMATH_INIT(ivec3, { a.x + b.x, a.y + b.y, a.z + b.z }); }
VMATH_MFUNC ivec4 ivec4add(ivec4 a, ivec4 b) { return VMATH_INIT(ivec4, { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }); }
VMATH_MFUNC uvec2 uvec2add(uvec2 a, uvec2 b) { return VMATH_INIT(uvec2, { a.x + b.x, a.y + b.y }); }
VMATH_MFUNC uvec3 uvec3add(uvec3 a, uvec3 b) { return VMATH_INIT(uvec3, { a.x + b.x, a.y + b.y, a.z + b.z }); }
VMATH_MFUNC uvec4 uvec4add(uvec4 a, uvec4 b) { return VMATH_INIT(uvec4, { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }); }
VMATH_MFUNC quat quatadd(quat a, quat b) { return VMATH_INIT(quat, { a.w + b.w, a.x + b.x, a.y + b.y, a.z + b.z }); }
VMATH_MFUNC mat3 mat3add(mat3 a, mat3 b) { for (int i = 0; i < 9; ++i) { a.d[i] += b.d[i]; } return a; }
VMATH_MFUNC mat4 mat4add(mat4 a, mat4 b) { for (int i = 0; i < 16; ++i) { a.d[i] += b.d[i]; } return a; }
VMATH_MFUNC vec2 vec2adds(vec2 a, float scalar) { return VMATH_INIT(vec2, { a.x + scalar, a.y + scalar }); }
VMATH_MFUNC vec3 vec3adds(vec3 a, float scalar) { return VMATH_INIT(vec3, { a.x + scalar, a.y + scalar, a.z + scalar }); }
VMATH_MFUNC vec4 vec4adds(vec4 a, float scalar) { return VMATH_INIT(vec4, { a.x + scalar, a.y + scalar, a.z + scalar, a.w + scalar }); }
VMATH_MFUNC dvec2 dvec2adds(dvec2 a, double scalar) { return VMATH_INIT(dvec2, { a.x + scalar, a.y + scalar }); }
VMATH_MFUNC dvec3 dvec3adds(dvec3 a, double scalar) { return VMATH_INIT(dvec3, { a.x + scalar, a.y + scalar, a.z + scalar }); }
VMATH_MFUNC dvec4 dvec4adds(dvec4 a, double scalar) { return VMATH_INIT(dvec4, { a.x + scalar, a.y + scalar, a.z + scalar, a.w + scalar }); }
VMATH_MFUNC ivec2 ivec2adds(ivec2 a, int scalar) { return VMATH_INIT(ivec2, { a.x + scalar, a.y + scalar }); }
VMATH_MFUNC ivec3 ivec3adds(ivec3 a, int scalar) { return VMATH_INIT(ivec3, { a.x + scalar, a.y + scalar, a.z + scalar }); }
VMATH_MFUNC ivec4 ivec4adds(ivec4 a, int scalar) { return VMATH_INIT(ivec4, { a.x + scalar, a.y + scalar, a.z + scalar, a.w + scalar }); }
VMATH_MFUNC uvec2 uvec2adds(uvec2 a, unsigned scalar) { return VMATH_INIT(uvec2, { a.x + scalar, a.y + scalar }); }
VMATH_MFUNC uvec3 uvec3adds(uvec3 a, unsigned scalar) { return VMATH_INIT(uvec3, { a.x + scalar, a.y + scalar, a.z + scalar }); }
VMATH_MFUNC uvec4 uvec4adds(uvec4 a, unsigned scalar) { return VMATH_INIT(uvec4, { a.x + scalar, a.y + scalar, a.z + scalar, a.w + scalar }); }
VMATH_MFUNC quat quatadds(quat a, float scalar) { return VMATH_INIT(quat, { a.w + scalar, a.x + scalar, a.y + scalar, a.z + scalar }); }
VMATH_MFUNC mat3 mat3adds(mat3 a, float scalar) { for (int i = 0; i < 9; ++i) { a.d[i] += scalar; } return a; }
VMATH_MFUNC mat4 mat4adds(mat4 a, float scalar) { for (int i = 0; i < 16; ++i) { a.d[i] += scalar; } return a; }

VMATH_MFUNC vec2 vec2sub(vec2 a, vec2 b) { return VMATH_INIT(vec2, { a.x - b.x, a.y - b.y }); }
VMATH_MFUNC vec3 vec3sub(vec3 a, vec3 b) { return VMATH_INIT(vec3, { a.x - b.x, a.y - b.y, a.z - b.z }); }
VMATH_MFUNC vec4 vec4sub(vec4 a, vec4 b) { return VMATH_INIT(vec4, { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }); }
VMATH_MFUNC dvec2 dvec2sub(dvec2 a, dvec2 b) { return VMATH_INIT(dvec2, { a.x - b.x, a.y - b.y }); }
VMATH_MFUNC dvec3 dvec3sub(dvec3 a, dvec3 b) { return VMATH_INIT(dvec3, { a.x - b.x, a.y - b.y, a.z - b.z }); }
VMATH_MFUNC dvec4 dvec4sub(dvec4 a, dvec4 b) { return VMATH_INIT(dvec4, { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }); }
VMATH_MFUNC ivec2 ivec2sub(ivec2 a, ivec2 b) { return VMATH_INIT(ivec2, { a.x - b.x, a.y - b.y }); }
VMATH_MFUNC ivec3 ivec3sub(ivec3 a, ivec3 b) { return VMATH_INIT(ivec3, { a.x - b.x, a.y - b.y, a.z - b.z }); }
VMATH_MFUNC ivec4 ivec4sub(ivec4 a, ivec4 b) { return VMATH_INIT(ivec4, { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }); }
VMATH_MFUNC uvec2 uvec2sub(uvec2 a, uvec2 b) { return VMATH_INIT(uvec2, { a.x - b.x, a.y - b.y }); }
VMATH_MFUNC uvec3 uvec3sub(uvec3 a, uvec3 b) { return VMATH_INIT(uvec3, { a.x - b.x, a.y - b.y, a.z - b.z }); }
VMATH_MFUNC uvec4 uvec4sub(uvec4 a, uvec4 b) { return VMATH_INIT(uvec4, { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }); }
VMATH_MFUNC quat quatsub(quat a, quat b) { return VMATH_INIT(quat, { a.w - b.w, a.x - b.x, a.y - b.y, a.z - b.z }); }
VMATH_MFUNC mat3 mat3sub(mat3 a, mat3 b) { for (int i = 0; i < 9; ++i) { a.d[i] -= b.d[i]; } return a; }
VMATH_MFUNC mat4 mat4sub(mat4 a, mat4 b) { for (int i = 0; i < 16; ++i) { a.d[i] -= b.d[i]; } return a; }
VMATH_MFUNC vec2 vec2subs(vec2 a, float scalar) { return VMATH_INIT(vec2, { a.x - scalar, a.y - scalar }); }
VMATH_MFUNC vec3 vec3subs(vec3 a, float scalar) { return VMATH_INIT(vec3, { a.x - scalar, a.y - scalar, a.z - scalar }); }
VMATH_MFUNC vec4 vec4subs(vec4 a, float scalar) { return VMATH_INIT(vec4, { a.x - scalar, a.y - scalar, a.z - scalar, a.w - scalar }); }
VMATH_MFUNC dvec2 dvec2subs(dvec2 a, double scalar) { return VMATH_INIT(dvec2, { a.x - scalar, a.y - scalar }); }
VMATH_MFUNC dvec3 dvec3subs(dvec3 a, double scalar) { return VMATH_INIT(dvec3, { a.x - scalar, a.y - scalar, a.z - scalar }); }
VMATH_MFUNC dvec4 dvec4subs(dvec4 a, double scalar) { return VMATH_INIT(dvec4, { a.x - scalar, a.y - scalar, a.z - scalar, a.w - scalar }); }
VMATH_MFUNC ivec2 ivec2subs(ivec2 a, int scalar) { return VMATH_INIT(ivec2, { a.x - scalar, a.y - scalar }); }
VMATH_MFUNC ivec3 ivec3subs(ivec3 a, int scalar) { return VMATH_INIT(ivec3, { a.x - scalar, a.y - scalar, a.z - scalar }); }
VMATH_MFUNC ivec4 ivec4subs(ivec4 a, int scalar) { return VMATH_INIT(ivec4, { a.x - scalar, a.y - scalar, a.z - scalar, a.w - scalar }); }
VMATH_MFUNC uvec2 uvec2subs(uvec2 a, unsigned scalar) { return VMATH_INIT(uvec2, { a.x - scalar, a.y - scalar }); }
VMATH_MFUNC uvec3 uvec3subs(uvec3 a, unsigned scalar) { return VMATH_INIT(uvec3, { a.x - scalar, a.y - scalar, a.z - scalar }); }
VMATH_MFUNC uvec4 uvec4subs(uvec4 a, unsigned scalar) { return VMATH_INIT(uvec4, { a.x - scalar, a.y - scalar, a.z - scalar, a.w - scalar }); }
VMATH_MFUNC quat quatsubs(quat a, float scalar) { return VMATH_INIT(quat, { a.w - scalar, a.x - scalar, a.y - scalar, a.z - scalar }); }
VMATH_MFUNC mat3 mat3subs(mat3 a, float scalar) { for (int i = 0; i < 9; ++i) { a.d[i] -= scalar; } return a; }
VMATH_MFUNC mat4 mat4subs(mat4 a, float scalar) { for (int i = 0; i < 16; ++i) { a.d[i] -= scalar; } return a; }

VMATH_MFUNC vec2 vec2mul(vec2 a, vec2 b) { return VMATH_INIT(vec2, { a.x * b.x, a.y * b.y }); }
VMATH_MFUNC vec3 vec3mul(vec3 a, vec3 b) { return VMATH_INIT(vec3, { a.x * b.x, a.y * b.y, a.z * b.z }); }
/* inverse vector rotation */ VMATH_API vec3 vec3mulquat(vec3 a, quat b);
/* inverse vector rotation */ VMATH_API vec4 vec4mulquat(vec4 a, quat b);
VMATH_MFUNC vec4 vec4mul(vec4 a, vec4 b) { return VMATH_INIT(vec4, { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w }); }
VMATH_MFUNC dvec2 dvec2mul(dvec2 a, dvec2 b) { return VMATH_INIT(dvec2, { a.x * b.x, a.y * b.y }); }
VMATH_MFUNC dvec3 dvec3mul(dvec3 a, dvec3 b) { return VMATH_INIT(dvec3, { a.x * b.x, a.y * b.y, a.z * b.z }); }
VMATH_MFUNC dvec4 dvec4mul(dvec4 a, dvec4 b) { return VMATH_INIT(dvec4, { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w }); }
VMATH_MFUNC ivec2 ivec2mul(ivec2 a, ivec2 b) { return VMATH_INIT(ivec2, { a.x * b.x, a.y * b.y }); }
VMATH_MFUNC ivec3 ivec3mul(ivec3 a, ivec3 b) { return VMATH_INIT(ivec3, { a.x * b.x, a.y * b.y, a.z * b.z }); }
VMATH_MFUNC ivec4 ivec4mul(ivec4 a, ivec4 b) { return VMATH_INIT(ivec4, { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w }); }
VMATH_MFUNC uvec2 uvec2mul(uvec2 a, uvec2 b) { return VMATH_INIT(uvec2, { a.x * b.x, a.y * b.y }); }
VMATH_MFUNC uvec3 uvec3mul(uvec3 a, uvec3 b) { return VMATH_INIT(uvec3, { a.x * b.x, a.y * b.y, a.z * b.z }); }
VMATH_MFUNC uvec4 uvec4mul(uvec4 a, uvec4 b) { return VMATH_INIT(uvec4, { a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w }); }
/* hamilton product */ VMATH_API quat quatmul(quat a, quat b);
/* vector rotation */ VMATH_API vec3 quatmulvec3(quat a, vec3 b);
/* vector rotation */ VMATH_API vec4 quatmulvec4(quat a, vec4 b);
/* matrix product */ VMATH_API mat3 mat3mul(mat3 a, mat3 b);
/* matrix multiplication */ VMATH_API vec3 mat3mulvec3(mat3 a, vec3 b);
/* matrix product */ VMATH_API mat4 mat4mul(mat4 a, mat4 b);
/* matrix multiplication */ VMATH_API vec4 mat4mulvec4(mat4 a, vec4 b);
VMATH_MFUNC vec2 vec2muls(vec2 a, float scalar) { return VMATH_INIT(vec2, { a.x * scalar, a.y * scalar }); }
VMATH_MFUNC vec3 vec3muls(vec3 a, float scalar) { return VMATH_INIT(vec3, { a.x * scalar, a.y * scalar, a.z * scalar }); }
VMATH_MFUNC vec4 vec4muls(vec4 a, float scalar) { return VMATH_INIT(vec4, { a.x * scalar, a.y * scalar, a.z * scalar, a.w * scalar }); }
VMATH_MFUNC dvec2 dvec2muls(dvec2 a, double scalar) { return VMATH_INIT(dvec2, { a.x * scalar, a.y * scalar }); }
VMATH_MFUNC dvec3 dvec3muls(dvec3 a, double scalar) { return VMATH_INIT(dvec3, { a.x * scalar, a.y * scalar, a.z * scalar }); }
VMATH_MFUNC dvec4 dvec4muls(dvec4 a, double scalar) { return VMATH_INIT(dvec4, { a.x * scalar, a.y * scalar, a.z * scalar, a.w * scalar }); }
VMATH_MFUNC ivec2 ivec2muls(ivec2 a, int scalar) { return VMATH_INIT(ivec2, { a.x * scalar, a.y * scalar }); }
VMATH_MFUNC ivec3 ivec3muls(ivec3 a, int scalar) { return VMATH_INIT(ivec3, { a.x * scalar, a.y * scalar, a.z * scalar }); }
VMATH_MFUNC ivec4 ivec4muls(ivec4 a, int scalar) { return VMATH_INIT(ivec4, { a.x * scalar, a.y * scalar, a.z * scalar, a.w * scalar }); }
VMATH_MFUNC uvec2 uvec2muls(uvec2 a, unsigned scalar) { return VMATH_INIT(uvec2, { a.x * scalar, a.y * scalar }); }
VMATH_MFUNC uvec3 uvec3muls(uvec3 a, unsigned scalar) { return VMATH_INIT(uvec3, { a.x * scalar, a.y * scalar, a.z * scalar }); }
VMATH_MFUNC uvec4 uvec4muls(uvec4 a, unsigned scalar) { return VMATH_INIT(uvec4, { a.x * scalar, a.y * scalar, a.z * scalar, a.w * scalar }); }
VMATH_MFUNC quat quatmuls(quat a, float scalar) { return VMATH_INIT(quat, { a.w * scalar, a.x * scalar, a.y * scalar, a.z * scalar }); }
VMATH_MFUNC mat3 mat3muls(mat3 a, float scalar) { for (int i = 0; i < 9; ++i) { a.d[i] *= scalar; } return a; }
VMATH_MFUNC mat4 mat4muls(mat4 a, float scalar) { for (int i = 0; i < 16; ++i) { a.d[i] *= scalar; } return a; }

VMATH_MFUNC vec2 vec2div(vec2 a, vec2 b) { return VMATH_INIT(vec2, { a.x / b.x, a.y / b.y }); }
VMATH_MFUNC vec3 vec3div(vec3 a, vec3 b) { return VMATH_INIT(vec3, { a.x / b.x, a.y / b.y, a.z / b.z }); }
VMATH_MFUNC vec4 vec4div(vec4 a, vec4 b) { return VMATH_INIT(vec4, { a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w }); }
VMATH_MFUNC dvec2 dvec2div(dvec2 a, dvec2 b) { return VMATH_INIT(dvec2, { a.x / b.x, a.y / b.y }); }
VMATH_MFUNC dvec3 dvec3div(dvec3 a, dvec3 b) { return VMATH_INIT(dvec3, { a.x / b.x, a.y / b.y, a.z / b.z }); }
VMATH_MFUNC dvec4 dvec4div(dvec4 a, dvec4 b) { return VMATH_INIT(dvec4, { a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w }); }
VMATH_MFUNC ivec2 ivec2div(ivec2 a, ivec2 b) { return VMATH_INIT(ivec2, { a.x / b.x, a.y / b.y }); }
VMATH_MFUNC ivec3 ivec3div(ivec3 a, ivec3 b) { return VMATH_INIT(ivec3, { a.x / b.x, a.y / b.y, a.z / b.z }); }
VMATH_MFUNC ivec4 ivec4div(ivec4 a, ivec4 b) { return VMATH_INIT(ivec4, { a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w }); }
VMATH_MFUNC uvec2 uvec2div(uvec2 a, uvec2 b) { return VMATH_INIT(uvec2, { a.x / b.x, a.y / b.y }); }
VMATH_MFUNC uvec3 uvec3div(uvec3 a, uvec3 b) { return VMATH_INIT(uvec3, { a.x / b.x, a.y / b.y, a.z / b.z }); }
VMATH_MFUNC uvec4 uvec4div(uvec4 a, uvec4 b) { return VMATH_INIT(uvec4, { a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w }); }
/* multiply a by inverse b */ VMATH_API quat quatdiv(quat a, quat b);
/* multiply a by inverse b */ VMATH_API mat3 mat3div(mat3 a, mat3 b);
/* inverse matrix multiplication */ VMATH_API vec3 mat3divvec3(mat3 a, vec3 b);
/* multiply a by inverse b */ VMATH_API mat4 mat4div(mat4 a, mat4 b);
/* inverse matrix multiplication */ VMATH_API vec4 mat4divvec4(mat4 a, vec4 b);
VMATH_MFUNC vec2 vec2divs(vec2 a, float scalar) { return VMATH_INIT(vec2, { a.x / scalar, a.y / scalar }); }
VMATH_MFUNC vec3 vec3divs(vec3 a, float scalar) { return VMATH_INIT(vec3, { a.x / scalar, a.y / scalar, a.z / scalar }); }
VMATH_MFUNC vec4 vec4divs(vec4 a, float scalar) { return VMATH_INIT(vec4, { a.x / scalar, a.y / scalar, a.z / scalar, a.w / scalar }); }
VMATH_MFUNC dvec2 dvec2divs(dvec2 a, double scalar) { return VMATH_INIT(dvec2, { a.x / scalar, a.y / scalar }); }
VMATH_MFUNC dvec3 dvec3divs(dvec3 a, double scalar) { return VMATH_INIT(dvec3, { a.x / scalar, a.y / scalar, a.z / scalar }); }
VMATH_MFUNC dvec4 dvec4divs(dvec4 a, double scalar) { return VMATH_INIT(dvec4, { a.x / scalar, a.y / scalar, a.z / scalar, a.w / scalar }); }
VMATH_MFUNC ivec2 ivec2divs(ivec2 a, int scalar) { return VMATH_INIT(ivec2, { a.x / scalar, a.y / scalar }); }
VMATH_MFUNC ivec3 ivec3divs(ivec3 a, int scalar) { return VMATH_INIT(ivec3, { a.x / scalar, a.y / scalar, a.z / scalar }); }
VMATH_MFUNC ivec4 ivec4divs(ivec4 a, int scalar) { return VMATH_INIT(ivec4, { a.x / scalar, a.y / scalar, a.z / scalar, a.w / scalar }); }
VMATH_MFUNC uvec2 uvec2divs(uvec2 a, unsigned scalar) { return VMATH_INIT(uvec2, { a.x / scalar, a.y / scalar }); }
VMATH_MFUNC uvec3 uvec3divs(uvec3 a, unsigned scalar) { return VMATH_INIT(uvec3, { a.x / scalar, a.y / scalar, a.z / scalar }); }
VMATH_MFUNC uvec4 uvec4divs(uvec4 a, unsigned scalar) { return VMATH_INIT(uvec4, { a.x / scalar, a.y / scalar, a.z / scalar, a.w / scalar }); }
VMATH_MFUNC quat quatdivs(quat a, float scalar) { return VMATH_INIT(quat, { a.w / scalar, a.x / scalar, a.y / scalar, a.z / scalar }); }
VMATH_MFUNC mat3 mat3divs(mat3 a, float scalar) { for (int i = 0; i < 9; ++i) { a.d[i] /= scalar; } return a; }
VMATH_MFUNC mat4 mat4divs(mat4 a, float scalar) { for (int i = 0; i < 16; ++i) { a.d[i] /= scalar; } return a; }

VMATH_MFUNC vec2 vec2negate(vec2 a) { return VMATH_INIT(vec2, { -a.x, -a.y }); }
VMATH_MFUNC vec3 vec3negate(vec3 a) { return VMATH_INIT(vec3, { -a.x, -a.y, -a.z }); }
VMATH_MFUNC vec4 vec4negate(vec4 a) { return VMATH_INIT(vec4, { -a.x, -a.y, -a.z, -a.w }); }
VMATH_MFUNC dvec2 dvec2negate(dvec2 a) { return VMATH_INIT(dvec2, { -a.x, -a.y }); }
VMATH_MFUNC dvec3 dvec3negate(dvec3 a) { return VMATH_INIT(dvec3, { -a.x, -a.y, -a.z }); }
VMATH_MFUNC dvec4 dvec4negate(dvec4 a) { return VMATH_INIT(dvec4, { -a.x, -a.y, -a.z, -a.w }); }
VMATH_MFUNC ivec2 ivec2negate(ivec2 a) { return VMATH_INIT(ivec2, { -a.x, -a.y }); }
VMATH_MFUNC ivec3 ivec3negate(ivec3 a) { return VMATH_INIT(ivec3, { -a.x, -a.y, -a.z }); }
VMATH_MFUNC ivec4 ivec4negate(ivec4 a) { return VMATH_INIT(ivec4, { -a.x, -a.y, -a.z, -a.w }); }
VMATH_MFUNC quat quatnegate(quat a) { return VMATH_INIT(quat, { -a.w, -a.x, -a.y, -a.z }); }
VMATH_MFUNC mat3 mat3negate(mat3 a) { for (int i = 0; i < 9; ++i) { a.d[i] = -a.d[i]; } return a; }
VMATH_MFUNC mat4 mat4negate(mat4 a) { for (int i = 0; i < 16; ++i) { a.d[i] = -a.d[i]; } return a; }

VMATH_MFUNC float vec2dot(vec2 a, vec2 b) { return a.x*b.x + a.y*b.y; }
VMATH_MFUNC float vec3dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
VMATH_MFUNC float vec4dot(vec4 a, vec4 b) { return a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w; }
VMATH_MFUNC double dvec2dot(dvec2 a, dvec2 b) { return a.x*b.x + a.y*b.y; }
VMATH_MFUNC double dvec3dot(dvec3 a, dvec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
VMATH_MFUNC double dvec4dot(dvec4 a, dvec4 b) { return a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w; }
VMATH_MFUNC float quatdot(quat a, quat b) { return a.w*b.w + a.x*b.x + a.y*b.y + a.z*b.z; }

VMATH_MFUNC float vec2length2(vec2 a) { return a.x*a.x + a.y*a.y; }
VMATH_MFUNC float vec3length2(vec3 a) { return a.x*a.x + a.y*a.y + a.z*a.z; }
VMATH_MFUNC float vec4length2(vec4 a) { return a.x*a.x + a.y*a.y + a.z*a.z + a.w*a.w; }
VMATH_MFUNC double dvec2length2(dvec2 a) { return a.x*a.x + a.y*a.y; }
VMATH_MFUNC double dvec3length2(dvec3 a) { return a.x*a.x + a.y*a.y + a.z*a.z; }
VMATH_MFUNC double dvec4length2(dvec4 a) { return a.x*a.x + a.y*a.y + a.z*a.z + a.w*a.w; }
VMATH_MFUNC float quatlength2(quat a) { return a.w*a.w + a.x*a.x + a.y*a.y + a.z*a.z; }

VMATH_API float vec2length(vec2 a);
VMATH_API float vec3length(vec3 a);
VMATH_API float vec4length(vec4 a);
VMATH_API double dvec2length(dvec2 a);
VMATH_API double dvec3length(dvec3 a);
VMATH_API double dvec4length(dvec4 a);
VMATH_API float quatlength(quat a);

VMATH_API vec2 vec2normalize(vec2 a);
VMATH_API vec3 vec3normalize(vec3 a);
VMATH_API vec4 vec4normalize(vec4 a);
VMATH_API dvec2 dvec2normalize(dvec2 a);
VMATH_API dvec3 dvec3normalize(dvec3 a);
VMATH_API dvec4 dvec4normalize(dvec4 a);
VMATH_API quat quatnormalize(quat a);

VMATH_API vec3 vec3cross(vec3 a, vec3 b);
VMATH_API dvec3 dvec3cross(dvec3 a, dvec3 b);
VMATH_API quat quatcross(quat a, quat b);

VMATH_API vec2 vec2abs(vec2 a);
VMATH_API vec3 vec3abs(vec3 a);
VMATH_API vec4 vec4abs(vec4 a);
VMATH_API dvec2 dvec2abs(dvec2 a);
VMATH_API dvec3 dvec3abs(dvec3 a);
VMATH_API dvec4 dvec4abs(dvec4 a);
VMATH_API ivec2 ivec2abs(ivec2 a);
VMATH_API ivec3 ivec3abs(ivec3 a);
VMATH_API ivec4 ivec4abs(ivec4 a);

VMATH_API vec2 vec2min(vec2 a, vec2 b);
VMATH_API vec3 vec3min(vec3 a, vec3 b);
VMATH_API vec4 vec4min(vec4 a, vec4 b);
VMATH_API dvec2 dvec2min(dvec2 a, dvec2 b);
VMATH_API dvec3 dvec3min(dvec3 a, dvec3 b);
VMATH_API dvec4 dvec4min(dvec4 a, dvec4 b);
VMATH_API ivec2 ivec2min(ivec2 a, ivec2 b);
VMATH_API ivec3 ivec3min(ivec3 a, ivec3 b);
VMATH_API ivec4 ivec4min(ivec4 a, ivec4 b);
VMATH_API uvec2 uvec2min(uvec2 a, uvec2 b);
VMATH_API uvec3 uvec3min(uvec3 a, uvec3 b);
VMATH_API uvec4 uvec4min(uvec4 a, uvec4 b);

VMATH_API vec2 vec2max(vec2 a, vec2 b);
VMATH_API vec3 vec3max(vec3 a, vec3 b);
VMATH_API vec4 vec4max(vec4 a, vec4 b);
VMATH_API dvec2 dvec2max(dvec2 a, dvec2 b);
VMATH_API dvec3 dvec3max(dvec3 a, dvec3 b);
VMATH_API dvec4 dvec4max(dvec4 a, dvec4 b);
VMATH_API ivec2 ivec2max(ivec2 a, ivec2 b);
VMATH_API ivec3 ivec3max(ivec3 a, ivec3 b);
VMATH_API ivec4 ivec4max(ivec4 a, ivec4 b);
VMATH_API uvec2 uvec2max(uvec2 a, uvec2 b);
VMATH_API uvec3 uvec3max(uvec3 a, uvec3 b);
VMATH_API uvec4 uvec4max(uvec4 a, uvec4 b);

VMATH_API int vec2equal(vec2 a, vec2 b);
VMATH_API int vec3equal(vec3 a, vec3 b);
VMATH_API int vec4equal(vec4 a, vec4 b);
VMATH_API int dvec2equal(dvec2 a, dvec2 b);
VMATH_API int dvec3equal(dvec3 a, dvec3 b);
VMATH_API int dvec4equal(dvec4 a, dvec4 b);
VMATH_MFUNC int ivec2equal(ivec2 a, ivec2 b) { return a.x == b.x && a.y == b.y; }
VMATH_MFUNC int ivec3equal(ivec3 a, ivec3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
VMATH_MFUNC int ivec4equal(ivec4 a, ivec4 b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }
VMATH_MFUNC int uvec2equal(uvec2 a, uvec2 b) { return a.x == b.x && a.y == b.y; }
VMATH_MFUNC int uvec3equal(uvec3 a, uvec3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
VMATH_MFUNC int uvec4equal(uvec4 a, uvec4 b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }
VMATH_API int quatequal(quat a, quat b);
VMATH_API int mat3equal(mat3 a, mat3 b);
VMATH_API int mat4equal(mat4 a, mat4 b);

VMATH_API vec2 vec2mix(vec2 a, vec2 b, float t);
VMATH_API vec3 vec3mix(vec3 a, vec3 b, float t);
VMATH_API vec4 vec4mix(vec4 a, vec4 b, float t);
VMATH_API dvec2 dvec2mix(dvec2 a, dvec2 b, double t);
VMATH_API dvec3 dvec3mix(dvec3 a, dvec3 b, double t);
VMATH_API dvec4 dvec4mix(dvec4 a, dvec4 b, double t);
VMATH_API quat quatmix(quat a, quat b, float t);

VMATH_API uint64_t vec2hash(vec2 a);
VMATH_API uint64_t vec3hash(vec3 a);
VMATH_API uint64_t vec4hash(vec4 a);
VMATH_API uint64_t dvec2hash(dvec2 a);
VMATH_API uint64_t dvec3hash(dvec3 a);
VMATH_API uint64_t dvec4hash(dvec4 a);
VMATH_API uint64_t ivec2hash(ivec2 a);
VMATH_API uint64_t ivec3hash(ivec3 a);
VMATH_API uint64_t ivec4hash(ivec4 a);
VMATH_API uint64_t uvec2hash(uvec2 a);
VMATH_API uint64_t uvec3hash(uvec3 a);
VMATH_API uint64_t uvec4hash(uvec4 a);
VMATH_API uint64_t quathash(quat a);

VMATH_API quat quatinverse(quat a);
VMATH_API mat3 mat3inverse(mat3 a);
VMATH_API mat4 mat4inverse(mat4 a);

VMATH_API quat quatslerp(quat a, quat b, float t);
VMATH_API quat quatconjugate(quat a);

VMATH_API mat3 quattomat3(quat a);
VMATH_API mat4 quattomat4(quat a);

VMATH_API vec3 quateulerangles(quat a);
VMATH_API quat quatangleaxis(vec3 axis, float radians);
VMATH_API vec3 quataxis(quat a);

VMATH_API float quatangle(quat a);
VMATH_API float quatpitch(quat a);
VMATH_API float quatyaw(quat a);
VMATH_API float quatroll(quat a);

VMATH_API mat3 mat3transpose(mat3 a);
VMATH_API mat4 mat4transpose(mat4 a);

VMATH_API float mat3determinant(mat3 a);
VMATH_API float mat4determinant(mat4 a);

VMATH_API mat4 mat4translate(mat4 a, vec3 v);
VMATH_API mat4 mat4rotate(mat4 a, vec3 axis, float radians);
VMATH_API mat4 mat4scale(mat4 a, vec3 v);

VMATH_API mat4 mat4perspective(float fovrad, float aspect, float znear, float zfar);
VMATH_API mat4 mat4orthographic(float left, float right, float bottom, float top, float znear, float zfar);
VMATH_API mat4 mat4lookat(vec3 position, vec3 target, vec3 up);
VMATH_API mat4 mat4model(vec3 position, quat rotation, vec3 scale);

VMATH_API void matcoordinatesystem(int right_handed, int depth_negative_to_one);

VMATH_API quat mat3toquat(mat3 a);
VMATH_API quat mat4toquat(mat4 a);

VMATH_API mat3 mat4tomat3(mat4 a);
VMATH_API mat4 mat3tomat4(mat3 a);

VMATH_MFUNC quat quatmulcw(quat a, quat b) { return VMATH_INIT(quat, { a.w * b.w, a.x * b.x, a.y * b.y, a.z * b.z }); }
VMATH_MFUNC mat3 mat3mulcw(mat3 a, mat3 b) { for (int i = 0; i < 9; ++i) a.d[i] *= b.d[i]; return a; }
VMATH_MFUNC mat4 mat4mulcw(mat4 a, mat4 b) { for (int i = 0; i < 16; ++i) a.d[i] *= b.d[i]; return a; }
VMATH_MFUNC quat quatdivcw(quat a, quat b) { return VMATH_INIT(quat, { a.w / b.w, a.x / b.x, a.y / b.y, a.z / b.z }); }
VMATH_MFUNC mat3 mat3divcw(mat3 a, mat3 b) { for (int i = 0; i < 9; ++i) a.d[i] /= b.d[i]; return a; }
VMATH_MFUNC mat4 mat4divcw(mat4 a, mat4 b) { for (int i = 0; i < 16; ++i) a.d[i] /= b.d[i]; return a; }

#define VMATH_ADD_SELECTOR(t) _Generic(t,\
	void(*)(vec2, vec2): vec2add,\
	void(*)(vec3, vec3): vec3add,\
	void(*)(vec4, vec4): vec4add,\
	void(*)(dvec2, dvec2): dvec2add,\
	void(*)(dvec3, dvec3): dvec3add,\
	void(*)(dvec4, dvec4): dvec4add,\
	void(*)(ivec2, ivec2): ivec2add,\
	void(*)(ivec3, ivec3): ivec3add,\
	void(*)(ivec4, ivec4): ivec4add,\
	void(*)(uvec2, uvec2): uvec2add,\
	void(*)(uvec3, uvec3): uvec3add,\
	void(*)(uvec4, uvec4): uvec4add,\
	void(*)(quat, quat): quatadd,\
	void(*)(mat3, mat3): mat3add,\
	void(*)(mat4, mat4): mat4add,\
	void(*)(vec2, float): vec2adds,\
	void(*)(vec3, float): vec3adds,\
	void(*)(vec4, float): vec4adds,\
	void(*)(dvec2, double): dvec2adds,\
	void(*)(dvec3, double): dvec3adds,\
	void(*)(dvec4, double): dvec4adds,\
	void(*)(ivec2, int): ivec2adds,\
	void(*)(ivec3, int): ivec3adds,\
	void(*)(ivec4, int): ivec4adds,\
	void(*)(uvec2, unsigned): uvec2adds,\
	void(*)(uvec3, unsigned): uvec3adds,\
	void(*)(uvec4, unsigned): uvec4adds,\
	void(*)(quat, float): quatadds,\
	void(*)(mat3, float): mat3adds,\
	void(*)(mat4, float): mat4adds\
)
#define VMATH_SUB_SELECTOR(t) _Generic(t,\
	void(*)(vec2, vec2): vec2sub,\
	void(*)(vec3, vec3): vec3sub,\
	void(*)(vec4, vec4): vec4sub,\
	void(*)(dvec2, dvec2): dvec2sub,\
	void(*)(dvec3, dvec3): dvec3sub,\
	void(*)(dvec4, dvec4): dvec4sub,\
	void(*)(ivec2, ivec2): ivec2sub,\
	void(*)(ivec3, ivec3): ivec3sub,\
	void(*)(ivec4, ivec4): ivec4sub,\
	void(*)(uvec2, uvec2): uvec2sub,\
	void(*)(uvec3, uvec3): uvec3sub,\
	void(*)(uvec4, uvec4): uvec4sub,\
	void(*)(quat, quat): quatsub,\
	void(*)(mat3, mat3): mat3sub,\
	void(*)(mat4, mat4): mat4sub,\
	void(*)(vec2, float): vec2subs,\
	void(*)(vec3, float): vec3subs,\
	void(*)(vec4, float): vec4subs,\
	void(*)(dvec2, double): dvec2subs,\
	void(*)(dvec3, double): dvec3subs,\
	void(*)(dvec4, double): dvec4subs,\
	void(*)(ivec2, int): ivec2subs,\
	void(*)(ivec3, int): ivec3subs,\
	void(*)(ivec4, int): ivec4subs,\
	void(*)(uvec2, unsigned): uvec2subs,\
	void(*)(uvec3, unsigned): uvec3subs,\
	void(*)(uvec4, unsigned): uvec4subs,\
	void(*)(quat, float): quatsubs,\
	void(*)(mat3, float): mat3subs,\
	void(*)(mat4, float): mat4subs\
)
#define VMATH_MUL_SELECTOR(t) _Generic(t,\
	void(*)(vec2, vec2): vec2mul,\
	void(*)(vec3, vec3): vec3mul,\
	void(*)(vec3, quat): vec3mulquat,\
	void(*)(vec4, vec4): vec4mul,\
	void(*)(vec4, quat): vec4mulquat,\
	void(*)(dvec2, dvec2): dvec2mul,\
	void(*)(dvec3, dvec3): dvec3mul,\
	void(*)(dvec4, dvec4): dvec4mul,\
	void(*)(ivec2, ivec2): ivec2mul,\
	void(*)(ivec3, ivec3): ivec3mul,\
	void(*)(ivec4, ivec4): ivec4mul,\
	void(*)(uvec2, uvec2): uvec2mul,\
	void(*)(uvec3, uvec3): uvec3mul,\
	void(*)(uvec4, uvec4): uvec4mul,\
	void(*)(quat, quat): quatmul,\
	void(*)(quat, vec3): quatmulvec3,\
	void(*)(quat, vec4): quatmulvec4,\
	void(*)(mat3, mat3): mat3mul,\
	void(*)(mat3, vec3): mat3mulvec3,\
	void(*)(mat4, mat4): mat4mul,\
	void(*)(mat4, vec4): mat4mulvec4,\
	void(*)(vec2, float): vec2muls,\
	void(*)(vec3, float): vec3muls,\
	void(*)(vec4, float): vec4muls,\
	void(*)(dvec2, double): dvec2muls,\
	void(*)(dvec3, double): dvec3muls,\
	void(*)(dvec4, double): dvec4muls,\
	void(*)(ivec2, int): ivec2muls,\
	void(*)(ivec3, int): ivec3muls,\
	void(*)(ivec4, int): ivec4muls,\
	void(*)(uvec2, unsigned): uvec2muls,\
	void(*)(uvec3, unsigned): uvec3muls,\
	void(*)(uvec4, unsigned): uvec4muls,\
	void(*)(quat, float): quatmuls,\
	void(*)(mat3, float): mat3muls,\
	void(*)(mat4, float): mat4muls\
)
#define VMATH_DIV_SELECTOR(t) _Generic(t,\
	void(*)(vec2, vec2): vec2div,\
	void(*)(vec3, vec3): vec3div,\
	void(*)(vec4, vec4): vec4div,\
	void(*)(dvec2, dvec2): dvec2div,\
	void(*)(dvec3, dvec3): dvec3div,\
	void(*)(dvec4, dvec4): dvec4div,\
	void(*)(ivec2, ivec2): ivec2div,\
	void(*)(ivec3, ivec3): ivec3div,\
	void(*)(ivec4, ivec4): ivec4div,\
	void(*)(uvec2, uvec2): uvec2div,\
	void(*)(uvec3, uvec3): uvec3div,\
	void(*)(uvec4, uvec4): uvec4div,\
	void(*)(quat, quat): quatdiv,\
	void(*)(mat3, mat3): mat3div,\
	void(*)(mat3, vec3): mat3divvec3,\
	void(*)(mat4, mat4): mat4div,\
	void(*)(mat4, vec4): mat4divvec4,\
	void(*)(vec2, float): vec2divs,\
	void(*)(vec3, float): vec3divs,\
	void(*)(vec4, float): vec4divs,\
	void(*)(dvec2, double): dvec2divs,\
	void(*)(dvec3, double): dvec3divs,\
	void(*)(dvec4, double): dvec4divs,\
	void(*)(ivec2, int): ivec2divs,\
	void(*)(ivec3, int): ivec3divs,\
	void(*)(ivec4, int): ivec4divs,\
	void(*)(uvec2, unsigned): uvec2divs,\
	void(*)(uvec3, unsigned): uvec3divs,\
	void(*)(uvec4, unsigned): uvec4divs,\
	void(*)(quat, float): quatdivs,\
	void(*)(mat3, float): mat3divs,\
	void(*)(mat4, float): mat4divs\
)
#define VMATH_NEGATE_SELECTOR(t) _Generic(t, \
	 vec2: vec2negate,\
	 vec3: vec3negate,\
	 vec4: vec4negate,\
	dvec2: dvec2negate,\
	dvec3: dvec3negate,\
	dvec4: dvec4negate,\
	ivec2: ivec2negate,\
	ivec3: ivec3negate,\
	ivec4: ivec4negate,\
	 quat: quatnegate,\
	 mat3: mat3negate,\
	 mat4: mat4negate\
)
#define VMATH_DOT_SELECTOR(t) _Generic(t, \
	 vec2: vec2dot,\
	 vec3: vec3dot,\
	 vec4: vec4dot,\
	dvec2: dvec2dot,\
	dvec3: dvec3dot,\
	dvec4: dvec4dot,\
	 quat: quatdot\
)
#define VMATH_LENGTH2_SELECTOR(t) _Generic(t, \
	 vec2: vec2length2,\
	 vec3: vec3length2,\
	 vec4: vec4length2,\
	dvec2: dvec2length2,\
	dvec3: dvec3length2,\
	dvec4: dvec4length2,\
	 quat: quatlength2\
)
#define VMATH_LENGTH_SELECTOR(t) _Generic(t, \
	 vec2: vec2length,\
	 vec3: vec3length,\
	 vec4: vec4length,\
	dvec2: dvec2length,\
	dvec3: dvec3length,\
	dvec4: dvec4length,\
	 quat: quatlength\
)
#define VMATH_NORMALIZE_SELECTOR(t) _Generic(t, \
	 vec2: vec2normalize,\
	 vec3: vec3normalize,\
	 vec4: vec4normalize,\
	dvec2: dvec2normalize,\
	dvec3: dvec3normalize,\
	dvec4: dvec4normalize,\
	 quat: quatnormalize\
)
#define VMATH_CROSS_SELECTOR(t) _Generic(t, \
	vec3: vec3cross,\
	dvec3: dvec3cross,\
	quat: quatcross\
)
#define VMATH_HASH_SELECTOR(t) _Generic(t, \
	 vec2: vec2hash,\
	 vec3: vec3hash,\
	 vec4: vec4hash,\
	dvec2: dvec2hash,\
	dvec3: dvec3hash,\
	dvec4: dvec4hash,\
	ivec2: ivec2hash,\
	ivec3: ivec3hash,\
	ivec4: ivec4hash,\
	uvec2: uvec2hash,\
	uvec3: uvec3hash,\
	uvec4: uvec4hash,\
	 quat: quathash\
)
#define VMATH_INVERSE_SELECTOR(t) _Generic(t, \
	quat: quatinverse,\
	mat3: mat3inverse,\
	mat4: mat4inverse\
)
#define VMATH_TRANSPOSE_SELECTOR(t) _Generic(t, \
	mat3: mat3transpose,\
	mat4: mat4transpose\
)
#define VMATH_DETERMINANT_SELECTOR(t) _Generic(t, \
	mat3: mat3determinant,\
	mat4: mat4determinant\
)

#define vadd(x, y) V_GENERIC_P2(VMATH_ADD_SELECTOR, x, y)
#define vsub(x, y) V_GENERIC_P2(VMATH_SUB_SELECTOR, x, y)
#define vmul(x, y) V_GENERIC_P2(VMATH_MUL_SELECTOR, x, y)
#define vdiv(x, y) V_GENERIC_P2(VMATH_DIV_SELECTOR, x, y)
#define vnegate(x) V_GENERIC_N1(VMATH_NEGATE_SELECTOR, x)
#define vdot(x, y) V_GENERIC_S2(VMATH_DOT_SELECTOR, x, y)
#define vlength2(x) V_GENERIC_N1(VMATH_LENGTH2_SELECTOR, x)
#define vlength(x) V_GENERIC_N1(VMATH_LENGTH_SELECTOR, x)
#define vnormalize(x) V_GENERIC_N1(VMATH_NORMALIZE_SELECTOR, x)
#define vcross(x, y) V_GENERIC_S2(VMATH_CROSS_SELECTOR, x, y)
#define vhash(x) V_GENERIC_N1(VMATH_HASH_SELECTOR, x)
#define vinverse(x) V_GENERIC_N1(VMATH_INVERSE_SELECTOR, x)
#define vtranspose(x) V_GENERIC_N1(VMATH_TRANSPOSE_SELECTOR, x)
#define vdeterminant(x) V_GENERIC_N1(VMATH_DETERMINANT_SELECTOR, x)

/* random state struct for PRNG functions */
typedef struct vrandom_s { uint64_t s[4]; } vrandom_s;
extern V_THREADLOCAL vrandom_s vrandom_global;

/* returns next uint64_t value from state */
VMATH_API uint64_t vrandom(vrandom_s *state);
/* returns next double in range [0,1] from state */
VMATH_API double vfrandom(vrandom_s *state);
/* seed PRNG state */
VMATH_API void vsrandom(vrandom_s *state, uint64_t seed);

/* returns next uint64_t value from global state */
#define vrand() vrandom(&vrandom_global)
/* returns next double in range [0,1] from global state */
#define vfrand() vfrandom(&vrandom_global)
/* seed global PRNG state */
#define vsrand(seed) vsrandom(&vrandom_global, seed)

/* cryptographic random state for vcrandom* functions */
typedef void *vcrandom_s;

/* CRPNG state init; returns NULL on failure */
VMATH_API vcrandom_s vcrandom_init(void);
/* fill buffer with random bytes; returns how many bytes filled */
VMATH_API size_t vcrandom(vcrandom_s state, void *buffer, size_t count);
/* deinit CRPNG state */
VMATH_API void vcrandom_deinit(vcrandom_s state);

/* noise state struct */
typedef struct vnoise_s { uint8_t p[512]; } vnoise_s;

/* noise state seeded init */
VMATH_API void vnoise_init(vnoise_s *n, uint64_t seed);
/* 3D perlin noise function in range [-1.0, 1.0] */
VMATH_API double vnoise(const vnoise_s *n, double x, double y, double z);
/* Fractal variant of 3d perlin noise function */
VMATH_API double vfractnoise(const vnoise_s *n, double x, double y, double z, int octaves, double lacunarity, double persistence);

#ifdef __cplusplus
}
#endif

#endif /* VMATH_H */

/* implementation section */
#ifdef VMATH_IMPLEMENTATION

#ifdef _WIN32
# include <windows.h>
# include <bcrypt.h>
#else
# include <stdio.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define VMATH_COORDINATE_SYSTEM_LH_BIT 0x1
#define VMATH_COORDINATE_SYSTEM_ZO_BIT 0x2
static int vmath_coordinate_system_bits;

VMATH_MFUNC vec3 vmath_internal_quat_xyz(quat a) { return VMATH_INIT(vec3, { a.x, a.y, a.z }); }

VMATH_API vec3 vec3mulquat(vec3 a, quat b) { vec3 uv = vec3cross(vmath_internal_quat_xyz(b = quatinverse(b)), a); return vec3add(a, vec3muls(vec3add(vec3muls(uv, b.w), vec3cross(vec3(b.x, b.y, b.z), uv)), 2.0f)); }
VMATH_API vec4 vec4mulquat(vec4 a, quat b) { return vec4v(quatmulvec3(quatinverse(b), vec3(a.x, a.y, a.z)), a.w); }
VMATH_API quat quatmul(quat a, quat b) { return quatcross(a, b); }
VMATH_API vec3 quatmulvec3(quat a, vec3 b) { vec3 uv = vec3cross(vec3(a.x, a.y, a.z), b); return vec3add(b, vec3muls(vec3add(vec3muls(uv, a.w), vec3cross(vec3(a.x, a.y, a.z), uv)), 2.0f)); }
VMATH_API vec4 quatmulvec4(quat a, vec4 b) { return vec4v(quatmulvec3(a, vec3(b.x, b.y, b.z)), b.w); }
VMATH_API mat3 mat3mul(mat3 a, mat3 b)
{
	return mat3v(
		vec3add(vec3add(vec3muls(a.v[0], b.v[0].x), vec3muls(a.v[1], b.v[0].y)), vec3muls(a.v[2], b.v[0].z)),
		vec3add(vec3add(vec3muls(a.v[0], b.v[1].x), vec3muls(a.v[1], b.v[1].y)), vec3muls(a.v[2], b.v[1].z)),
		vec3add(vec3add(vec3muls(a.v[0], b.v[2].x), vec3muls(a.v[1], b.v[2].y)), vec3muls(a.v[2], b.v[2].z))
	);
}
VMATH_API vec3 mat3mulvec3(mat3 a, vec3 b)
{
	return vec3add(vec3add(vec3muls(a.v[0], b.x), vec3muls(a.v[1], b.y)), vec3muls(a.v[2], b.z));
}
VMATH_API mat4 mat4mul(mat4 a, mat4 b)
{
	return mat4v(
		vec4add(vec4add(vec4add(vec4muls(a.v[0], b.v[0].x), vec4muls(a.v[1], b.v[0].y)), vec4muls(a.v[2], b.v[0].z)), vec4muls(a.v[3], b.v[0].w)),
		vec4add(vec4add(vec4add(vec4muls(a.v[0], b.v[1].x), vec4muls(a.v[1], b.v[1].y)), vec4muls(a.v[2], b.v[1].z)), vec4muls(a.v[3], b.v[1].w)),
		vec4add(vec4add(vec4add(vec4muls(a.v[0], b.v[2].x), vec4muls(a.v[1], b.v[2].y)), vec4muls(a.v[2], b.v[2].z)), vec4muls(a.v[3], b.v[2].w)),
		vec4add(vec4add(vec4add(vec4muls(a.v[0], b.v[3].x), vec4muls(a.v[1], b.v[3].y)), vec4muls(a.v[2], b.v[3].z)), vec4muls(a.v[3], b.v[3].w))
	);
}
VMATH_API vec4 mat4mulvec4(mat4 a, vec4 b)
{
	return vec4add(vec4add(vec4add(vec4muls(a.v[0], b.x), vec4muls(a.v[1], b.y)), vec4muls(a.v[2], b.z)), vec4muls(a.v[3], b.w));
}

VMATH_API quat quatdiv(quat a, quat b) { return quatmul(a, quatinverse(b)); }
VMATH_API mat3 mat3div(mat3 a, mat3 b) { return mat3mul(a, mat3inverse(b)); }
VMATH_API vec3 mat3divvec3(mat3 a, vec3 b) { return mat3mulvec3(mat3inverse(a), b); }
VMATH_API mat4 mat4div(mat4 a, mat4 b) { return mat4mul(a, mat4inverse(b)); }
VMATH_API vec4 mat4divvec4(mat4 a, vec4 b) { return mat4mulvec4(mat4inverse(a), b); }

VMATH_API float vec2length(vec2 a) { return sqrtf(vec2dot(a, a)); }
VMATH_API float vec3length(vec3 a) { return sqrtf(vec3dot(a, a)); }
VMATH_API float vec4length(vec4 a) { return sqrtf(vec4dot(a, a)); }
VMATH_API double dvec2length(dvec2 a) { return sqrt(dvec2dot(a, a)); }
VMATH_API double dvec3length(dvec3 a) { return sqrt(dvec3dot(a, a)); }
VMATH_API double dvec4length(dvec4 a) { return sqrt(dvec4dot(a, a)); }
VMATH_API float quatlength(quat a) { return sqrtf(quatdot(a, a)); }

VMATH_API vec2 vec2normalize(vec2 a) { float l = vec2length(a); if (l > VMATH_CAST(float, V_EPSILON)) return vec2muls(a, 1.0f / l); else return VMATH_INIT(vec2, { 0.0f, 0.0f }); }
VMATH_API vec3 vec3normalize(vec3 a) { float l = vec3length(a); if (l > VMATH_CAST(float, V_EPSILON)) return vec3muls(a, 1.0f / l); else return VMATH_INIT(vec3, { 0.0f, 0.0f, 0.0f }); }
VMATH_API vec4 vec4normalize(vec4 a) { float l = vec4length(a); if (l > VMATH_CAST(float, V_EPSILON)) return vec4muls(a, 1.0f / l); else return VMATH_INIT(vec4, { 0.0f, 0.0f, 0.0f, 0.0f }); }
VMATH_API dvec2 dvec2normalize(dvec2 a) { double l = dvec2length(a); if (l > V_EPSILON) return dvec2muls(a, 1.0 / l); else return VMATH_INIT(dvec2, { 0.0, 0.0 }); }
VMATH_API dvec3 dvec3normalize(dvec3 a) { double l = dvec3length(a); if (l > V_EPSILON) return dvec3muls(a, 1.0 / l); else return VMATH_INIT(dvec3, { 0.0, 0.0, 0.0 }); }
VMATH_API dvec4 dvec4normalize(dvec4 a) { double l = dvec4length(a); if (l > V_EPSILON) return dvec4muls(a, 1.0 / l); else return VMATH_INIT(dvec4, { 0.0, 0.0, 0.0, 0.0 }); }
VMATH_API quat quatnormalize(quat a) { float l = quatlength(a); if (l > VMATH_CAST(float, V_EPSILON)) return quatmuls(a, 1.0f / l); else return VMATH_INIT(quat, { 1.0f, 0.0f, 0.0f, 0.0f }); }

VMATH_API vec3 vec3cross(vec3 a, vec3 b) { return VMATH_INIT(vec3, { a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x }); }
VMATH_API dvec3 dvec3cross(dvec3 a, dvec3 b) { return VMATH_INIT(dvec3, { a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x }); }
VMATH_API quat quatcross(quat a, quat b) { return VMATH_INIT(quat, { a.w*b.w - a.x*b.x - a.y*b.y - a.z*b.z, a.w*b.x + a.x*b.w + a.y*b.z - a.z*b.y, a.w*b.y + a.y*b.w + a.z*b.x - a.x*b.z, a.w*b.z + a.z*b.w + a.x*b.y - a.y*b.x }); }

VMATH_API vec2 vec2abs(vec2 a) { return VMATH_INIT(vec2, { vabsf(a.x), vabsf(a.y) }); }
VMATH_API vec3 vec3abs(vec3 a) { return VMATH_INIT(vec3, { vabsf(a.x), vabsf(a.y), vabsf(a.z) }); }
VMATH_API vec4 vec4abs(vec4 a) { return VMATH_INIT(vec4, { vabsf(a.x), vabsf(a.y), vabsf(a.z), vabsf(a.w) }); }
VMATH_API dvec2 dvec2abs(dvec2 a) { return VMATH_INIT(dvec2, { vabsd(a.x), vabsd(a.y) }); }
VMATH_API dvec3 dvec3abs(dvec3 a) { return VMATH_INIT(dvec3, { vabsd(a.x), vabsd(a.y), vabsd(a.z) }); }
VMATH_API dvec4 dvec4abs(dvec4 a) { return VMATH_INIT(dvec4, { vabsd(a.x), vabsd(a.y), vabsd(a.z), vabsd(a.w) }); }
VMATH_API ivec2 ivec2abs(ivec2 a) { return VMATH_INIT(ivec2, { vabsi(a.x), vabsi(a.y) }); }
VMATH_API ivec3 ivec3abs(ivec3 a) { return VMATH_INIT(ivec3, { vabsi(a.x), vabsi(a.y), vabsi(a.z) }); }
VMATH_API ivec4 ivec4abs(ivec4 a) { return VMATH_INIT(ivec4, { vabsi(a.x), vabsi(a.y), vabsi(a.z), vabsi(a.w) }); }

VMATH_API vec2 vec2min(vec2 a, vec2 b) { return VMATH_INIT(vec2, { vminf(a.x, b.x), vminf(a.y, b.y) }); }
VMATH_API vec3 vec3min(vec3 a, vec3 b) { return VMATH_INIT(vec3, { vminf(a.x, b.x), vminf(a.y, b.y), vminf(a.z, b.z) }); }
VMATH_API vec4 vec4min(vec4 a, vec4 b) { return VMATH_INIT(vec4, { vminf(a.x, b.x), vminf(a.y, b.y), vminf(a.z, b.z), vminf(a.w, b.w) }); }
VMATH_API dvec2 dvec2min(dvec2 a, dvec2 b) { return VMATH_INIT(dvec2, { vmind(a.x, b.x), vmind(a.y, b.y) }); }
VMATH_API dvec3 dvec3min(dvec3 a, dvec3 b) { return VMATH_INIT(dvec3, { vmind(a.x, b.x), vmind(a.y, b.y), vmind(a.z, b.z) }); }
VMATH_API dvec4 dvec4min(dvec4 a, dvec4 b) { return VMATH_INIT(dvec4, { vmind(a.x, b.x), vmind(a.y, b.y), vmind(a.z, b.z), vmind(a.w, b.w) }); }
VMATH_API ivec2 ivec2min(ivec2 a, ivec2 b) { return VMATH_INIT(ivec2, { vmini(a.x, b.x), vmini(a.y, b.y) }); }
VMATH_API ivec3 ivec3min(ivec3 a, ivec3 b) { return VMATH_INIT(ivec3, { vmini(a.x, b.x), vmini(a.y, b.y), vmini(a.z, b.z) }); }
VMATH_API ivec4 ivec4min(ivec4 a, ivec4 b) { return VMATH_INIT(ivec4, { vmini(a.x, b.x), vmini(a.y, b.y), vmini(a.z, b.z), vmini(a.w, b.w) }); }
VMATH_API uvec2 uvec2min(uvec2 a, uvec2 b) { return VMATH_INIT(uvec2, { vminu(a.x, b.x), vminu(a.y, b.y) }); }
VMATH_API uvec3 uvec3min(uvec3 a, uvec3 b) { return VMATH_INIT(uvec3, { vminu(a.x, b.x), vminu(a.y, b.y), vminu(a.z, b.z) }); }
VMATH_API uvec4 uvec4min(uvec4 a, uvec4 b) { return VMATH_INIT(uvec4, { vminu(a.x, b.x), vminu(a.y, b.y), vminu(a.z, b.z), vminu(a.w, b.w) }); }

VMATH_API vec2 vec2max(vec2 a, vec2 b) { return VMATH_INIT(vec2, { vmaxf(a.x, b.x), vmaxf(a.y, b.y) }); }
VMATH_API vec3 vec3max(vec3 a, vec3 b) { return VMATH_INIT(vec3, { vmaxf(a.x, b.x), vmaxf(a.y, b.y), vmaxf(a.z, b.z) }); }
VMATH_API vec4 vec4max(vec4 a, vec4 b) { return VMATH_INIT(vec4, { vmaxf(a.x, b.x), vmaxf(a.y, b.y), vmaxf(a.z, b.z), vmaxf(a.w, b.w) }); }
VMATH_API dvec2 dvec2max(dvec2 a, dvec2 b) { return VMATH_INIT(dvec2, { vmaxd(a.x, b.x), vmaxd(a.y, b.y) }); }
VMATH_API dvec3 dvec3max(dvec3 a, dvec3 b) { return VMATH_INIT(dvec3, { vmaxd(a.x, b.x), vmaxd(a.y, b.y), vmaxd(a.z, b.z) }); }
VMATH_API dvec4 dvec4max(dvec4 a, dvec4 b) { return VMATH_INIT(dvec4, { vmaxd(a.x, b.x), vmaxd(a.y, b.y), vmaxd(a.z, b.z), vmaxd(a.w, b.w) }); }
VMATH_API ivec2 ivec2max(ivec2 a, ivec2 b) { return VMATH_INIT(ivec2, { vmaxi(a.x, b.x), vmaxi(a.y, b.y) }); }
VMATH_API ivec3 ivec3max(ivec3 a, ivec3 b) { return VMATH_INIT(ivec3, { vmaxi(a.x, b.x), vmaxi(a.y, b.y), vmaxi(a.z, b.z) }); }
VMATH_API ivec4 ivec4max(ivec4 a, ivec4 b) { return VMATH_INIT(ivec4, { vmaxi(a.x, b.x), vmaxi(a.y, b.y), vmaxi(a.z, b.z), vmaxi(a.w, b.w) }); }
VMATH_API uvec2 uvec2max(uvec2 a, uvec2 b) { return VMATH_INIT(uvec2, { vmaxu(a.x, b.x), vmaxu(a.y, b.y) }); }
VMATH_API uvec3 uvec3max(uvec3 a, uvec3 b) { return VMATH_INIT(uvec3, { vmaxu(a.x, b.x), vmaxu(a.y, b.y), vmaxu(a.z, b.z) }); }
VMATH_API uvec4 uvec4max(uvec4 a, uvec4 b) { return VMATH_INIT(uvec4, { vmaxu(a.x, b.x), vmaxu(a.y, b.y), vmaxu(a.z, b.z), vmaxu(a.w, b.w) }); }

VMATH_API int vec2equal(vec2 a, vec2 b) { return vequalf(a.x, b.x) && vequalf(a.y, b.y); }
VMATH_API int vec3equal(vec3 a, vec3 b) { return vequalf(a.x, b.x) && vequalf(a.y, b.y) && vequalf(a.z, b.z); }
VMATH_API int vec4equal(vec4 a, vec4 b) { return vequalf(a.x, b.x) && vequalf(a.y, b.y) && vequalf(a.z, b.z) && vequalf(a.w, b.w); }
VMATH_API int dvec2equal(dvec2 a, dvec2 b) { return vequald(a.x, b.x) && vequald(a.y, b.y); }
VMATH_API int dvec3equal(dvec3 a, dvec3 b) { return vequald(a.x, b.x) && vequald(a.y, b.y) && vequald(a.z, b.z); }
VMATH_API int dvec4equal(dvec4 a, dvec4 b) { return vequald(a.x, b.x) && vequald(a.y, b.y) && vequald(a.z, b.z) && vequald(a.w, b.w); }
VMATH_API int quatequal(quat a, quat b) { return vequalf(a.w, b.w) && vequalf(a.x, b.x) && vequalf(a.y, b.y) && vequalf(a.z, b.z); }
VMATH_API int mat3equal(mat3 a, mat3 b) { return vec3equal(a.v[0], b.v[0]) && vec3equal(a.v[1], b.v[1]) && vec3equal(a.v[2], b.v[2]); }
VMATH_API int mat4equal(mat4 a, mat4 b) { return vec4equal(a.v[0], b.v[0]) && vec4equal(a.v[1], b.v[1]) && vec4equal(a.v[2], b.v[2]) && vec4equal(a.v[3], b.v[3]); }

VMATH_API vec2 vec2mix(vec2 a, vec2 b, float t) { return vec2(vmixf(a.x, b.x, t), vmixf(a.y, b.y, t)); }
VMATH_API vec3 vec3mix(vec3 a, vec3 b, float t) { return vec3(vmixf(a.x, b.x, t), vmixf(a.y, b.y, t), vmixf(a.z, b.z, t)); }
VMATH_API vec4 vec4mix(vec4 a, vec4 b, float t) { return vec4(vmixf(a.x, b.x, t), vmixf(a.y, b.y, t), vmixf(a.z, b.z, t), vmixf(a.w, b.w, t)); }
VMATH_API dvec2 dvec2mix(dvec2 a, dvec2 b, double t) { return dvec2(vmixd(a.x, b.x, t), vmixd(a.y, b.y, t)); }
VMATH_API dvec3 dvec3mix(dvec3 a, dvec3 b, double t) { return dvec3(vmixd(a.x, b.x, t), vmixd(a.y, b.y, t), vmixd(a.z, b.z, t)); }
VMATH_API dvec4 dvec4mix(dvec4 a, dvec4 b, double t) { return dvec4(vmixd(a.x, b.x, t), vmixd(a.y, b.y, t), vmixd(a.z, b.z, t), vmixd(a.w, b.w, t)); }
VMATH_API quat quatmix(quat a, quat b, float t)
{
	float d = quatdot(a, b);
	if (d > 1.0f - V_EPSILONF) return quat(vmixf(a.w, b.w, t), vmixf(a.x, b.x, t), vmixf(a.y, b.y, t), vmixf(a.z, b.z, t));
	else {
		float c = acosf(d);
		return quatdivs(quatadd(quatmuls(a, sinf((1.0f - t) * c)), quatmuls(b,  sinf(t * c))), sinf(c));
	}
}

static uint64_t vmath_internal_hash_final(uint64_t h)
{
	h = (h ^ (h >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
	h = (h ^ (h >> 27)) * UINT64_C(0x94d049bb133111eb);
	return h ^ (h >> 31);
}
static uint32_t vmath_internal_float_bits(float x)
{
	if (x == 0.0f) return 0;
	uint32_t r;
	memcpy(&r, &x, sizeof x);
	return r;
}
static uint64_t vmath_internal_double_bits(double x)
{
	if (x == 0.0) return 0;
	uint64_t r;
	memcpy(&r, &x, sizeof x);
	return r;
}

VMATH_API uint64_t vec2hash(vec2 a) { return uvec2hash(uvec2(vmath_internal_float_bits(a.x), vmath_internal_float_bits(a.y))); }
VMATH_API uint64_t vec3hash(vec3 a) { return uvec3hash(uvec3(vmath_internal_float_bits(a.x), vmath_internal_float_bits(a.y), vmath_internal_float_bits(a.z))); }
VMATH_API uint64_t vec4hash(vec4 a) { return uvec4hash(uvec4(vmath_internal_float_bits(a.x), vmath_internal_float_bits(a.y), vmath_internal_float_bits(a.z), vmath_internal_float_bits(a.w))); }
VMATH_API uint64_t dvec2hash(dvec2 a) { return vmath_internal_hash_final(vmath_internal_double_bits(a.x) ^ (vmath_internal_double_bits(a.y) * UINT64_C(0x9e3779b97f4a7c15))); }
VMATH_API uint64_t dvec3hash(dvec3 a) { return vmath_internal_hash_final((vmath_internal_double_bits(a.x) ^ (vmath_internal_double_bits(a.y) * UINT64_C(0x9e3779b97f4a7c15))) ^ (vmath_internal_double_bits(a.z) * UINT64_C(0xc2b2ae3d27d4eb4f))); }
VMATH_API uint64_t dvec4hash(dvec4 a) { return vmath_internal_hash_final(((vmath_internal_double_bits(a.x) ^ (vmath_internal_double_bits(a.y) * UINT64_C(0x9e3779b97f4a7c15))) ^ (vmath_internal_double_bits(a.z) * UINT64_C(0xc2b2ae3d27d4eb4f))) ^ (vmath_internal_double_bits(a.w) * UINT64_C(0x165667b19e3779f9))); }
VMATH_API uint64_t ivec2hash(ivec2 a) { return uvec2hash(uvec2(a.x, a.y)); }
VMATH_API uint64_t ivec3hash(ivec3 a) { return uvec3hash(uvec3(a.x, a.y, a.z)); }
VMATH_API uint64_t ivec4hash(ivec4 a) { return uvec4hash(uvec4(a.x, a.y, a.z, a.w)); }
VMATH_API uint64_t uvec2hash(uvec2 a) { return vmath_internal_hash_final((((uint64_t)a.x) << 32) | ((uint64_t)a.y)); }
VMATH_API uint64_t uvec3hash(uvec3 a) { return vmath_internal_hash_final(((((uint64_t)a.x) << 32) | ((uint64_t)a.y)) ^ (((uint64_t)a.z) * UINT64_C(0x9e3779b97f4a7c15))); }
VMATH_API uint64_t uvec4hash(uvec4 a) { return vmath_internal_hash_final(((((uint64_t)a.x) << 32) | ((uint64_t)a.y)) ^ (((((uint64_t)a.z) << 32) | ((uint64_t)a.w)) * UINT64_C(0x9e3779b97f4a7c15))); }
VMATH_API uint64_t quathash(quat a) { return uvec4hash(uvec4(vmath_internal_float_bits(a.w), vmath_internal_float_bits(a.x), vmath_internal_float_bits(a.y), vmath_internal_float_bits(a.z))); }

VMATH_API quat quatinverse(quat a) { return quatdivs(quatconjugate(a), quatdot(a, a)); }
VMATH_API mat3 mat3inverse(mat3 a)
{
	mat3 r;
	r.m[0][0] = a.m[1][1] * a.m[2][2] - a.m[2][1] * a.m[1][2];
	r.m[1][0] = -(a.m[1][0] * a.m[2][2] - a.m[2][0] * a.m[1][2]);
	r.m[2][0] = a.m[1][0] * a.m[2][1] - a.m[2][0] * a.m[1][1];
	r.m[0][1] = -(a.m[0][1] * a.m[2][2] - a.m[2][1] * a.m[0][2]);
	r.m[1][1] = a.m[0][0] * a.m[2][2] - a.m[2][0] * a.m[0][2];
	r.m[2][1] = -(a.m[0][0] * a.m[2][1] - a.m[2][0] * a.m[0][1]);
	r.m[0][2] = a.m[0][1] * a.m[1][2] - a.m[1][1] * a.m[0][2];
	r.m[1][2] = -(a.m[0][0] * a.m[1][2] - a.m[1][0] * a.m[0][2]);
	r.m[2][2] = a.m[0][0] * a.m[1][1] - a.m[1][0] * a.m[0][1];
	return mat3muls(r, 1.0f / mat3determinant(a));
}
VMATH_API mat4 mat4inverse(mat4 a)
{
	float cf00 = a.m[2][2] * a.m[3][3] - a.m[3][2] * a.m[2][3];
	float cf02 = a.m[1][2] * a.m[3][3] - a.m[3][2] * a.m[1][3];
	float cf03 = a.m[1][2] * a.m[2][3] - a.m[2][2] * a.m[1][3];
	float cf04 = a.m[2][1] * a.m[3][3] - a.m[3][1] * a.m[2][3];
	float cf06 = a.m[1][1] * a.m[3][3] - a.m[3][1] * a.m[1][3];
	float cf07 = a.m[1][1] * a.m[2][3] - a.m[2][1] * a.m[1][3];
	float cf08 = a.m[2][1] * a.m[3][2] - a.m[3][1] * a.m[2][2];
	float cf10 = a.m[1][1] * a.m[3][2] - a.m[3][1] * a.m[1][2];
	float cf11 = a.m[1][1] * a.m[2][2] - a.m[2][1] * a.m[1][2];
	float cf12 = a.m[2][0] * a.m[3][3] - a.m[3][0] * a.m[2][3];
	float cf14 = a.m[1][0] * a.m[3][3] - a.m[3][0] * a.m[1][3];
	float cf15 = a.m[1][0] * a.m[2][3] - a.m[2][0] * a.m[1][3];
	float cf16 = a.m[2][0] * a.m[3][2] - a.m[3][0] * a.m[2][2];
	float cf18 = a.m[1][0] * a.m[3][2] - a.m[3][0] * a.m[1][2];
	float cf19 = a.m[1][0] * a.m[2][2] - a.m[2][0] * a.m[1][2];
	float cf20 = a.m[2][0] * a.m[3][1] - a.m[3][0] * a.m[2][1];
	float cf22 = a.m[1][0] * a.m[3][1] - a.m[3][0] * a.m[1][1];
	float cf23 = a.m[1][0] * a.m[2][1] - a.m[2][0] * a.m[1][1];

	vec4 f0 = vec4(cf00, cf00, cf02, cf03);
	vec4 f1 = vec4(cf04, cf04, cf06, cf07);
	vec4 f2 = vec4(cf08, cf08, cf10, cf11);
	vec4 f3 = vec4(cf12, cf12, cf14, cf15);
	vec4 f4 = vec4(cf16, cf16, cf18, cf19);
	vec4 f5 = vec4(cf20, cf20, cf22, cf23);

	vec4 v0 = vec4(a.m[1][0], a.m[0][0], a.m[0][0], a.m[0][0]);
	vec4 v1 = vec4(a.m[1][1], a.m[0][1], a.m[0][1], a.m[0][1]);
	vec4 v2 = vec4(a.m[1][2], a.m[0][2], a.m[0][2], a.m[0][2]);
	vec4 v3 = vec4(a.m[1][3], a.m[0][3], a.m[0][3], a.m[0][3]);

	vec4 s0 = vec4( 1.0f, -1.0f,  1.0f, -1.0f);
	vec4 s1 = vec4(-1.0f,  1.0f, -1.0f,  1.0f);
	mat4 m = mat4v(
		vec4mul(vec4add(vec4sub(vec4mul(v1, f0), vec4mul(v2, f1)), vec4mul(v3, f2)), s0),
		vec4mul(vec4add(vec4sub(vec4mul(v0, f0), vec4mul(v2, f3)), vec4mul(v3, f4)), s1),
		vec4mul(vec4add(vec4sub(vec4mul(v0, f1), vec4mul(v1, f3)), vec4mul(v3, f5)), s0),
		vec4mul(vec4add(vec4sub(vec4mul(v0, f2), vec4mul(v1, f4)), vec4mul(v2, f5)), s1)
	);

	vec4 d0 = vec4mul(a.v[0], vec4(m.m[0][0], m.m[1][0], m.m[2][0], m.m[3][0]));

	return mat4muls(m, 1.0f / (d0.x + d0.y + d0.z + d0.w));
}

VMATH_API quat quatslerp(quat a, quat b, float t)
{
	float theta = quatdot(a, b);
	if (theta < 0.0f) {
		b = quatnegate(b);
		theta = -theta;
	}
	if (theta <= 1.0f - VMATH_CAST(float, V_EPSILON)) {
		float angle = acosf(theta);
		return quatdivs(quatadd(quatmuls(a, sinf((1.0f - t) * angle)), quatmuls(b, sinf(t * angle))), sinf(angle));
	} else return VMATH_INIT(quat, { vmixf(a.w, b.w, t), vmixf(a.x, b.x, t), vmixf(a.y, b.y, t), vmixf(a.z, b.z, t) });
}
VMATH_API quat quatconjugate(quat a) { return VMATH_INIT(quat, { a.w, -a.x, -a.y, -a.z }); }

VMATH_API mat3 quattomat3(quat a)
{
	mat3 r;
	float qxx = a.x * a.x, qxy = a.x * a.y, qxz = a.x * a.z;
	float qyy = a.y * a.y, qyz = a.y * a.z, qzz = a.z * a.z;
	float qwx = a.w * a.x, qwy = a.w * a.y, qwz = a.w * a.z;
	r.m[0][0] = 1.0f - 2.0f * (qyy +  qzz);
	r.m[0][1] = 2.0f * (qxy + qwz);
	r.m[0][2] = 2.0f * (qxz - qwy);
	r.m[1][0] = 2.0f * (qxy - qwz);
	r.m[1][1] = 1.0f - 2.0f * (qxx +  qzz);
	r.m[1][2] = 2.0f * (qyz + qwx);
	r.m[2][0] = 2.0f * (qxz + qwy);
	r.m[2][1] = 2.0f * (qyz - qwx);
	r.m[2][2] = 1.0f - 2.0f * (qxx +  qyy);
	return r;
}
VMATH_API mat4 quattomat4(quat a) { return mat3tomat4(quattomat3(a)); }

VMATH_API vec3 quateulerangles(quat a) { return VMATH_INIT(vec3, { quatpitch(a), quatyaw(a), quatroll(a) }); }
VMATH_API quat quatangleaxis(vec3 axis, float radians) { vec3 m = vec3muls(axis, sinf(radians * 0.5f)); return quat(cosf(radians * 0.5f), m.x, m.y, m.z); }
VMATH_API vec3 quataxis(quat a)
{
	float o = 1.0f - (a.w * a.w);
	if (o <= 0.0f) return vec3(0, 0, 1);
	return vec3muls(vec3(a.x, a.y, a.z), 1.0f / sqrtf(o));
}

VMATH_API float quatangle(quat a)
{
	if (vabsf(a.w) > cosf(0.5f)) {
		float r = asinf(sqrtf(a.x * a.x + a.y * a.y + a.z * a.z)) * 2.0f;
		return a.w < 0.0f ? (V_PIF * 2.0f - r) : r;
	} else return acosf(a.w) * 2.0f;
}
VMATH_API float quatpitch(quat a) { return atan2f(2.0f * (a.y * a.z + a.w * a.x), a.w * a.w - a.x * a.x - a.y * a.y + a.z * a.z); }
VMATH_API float quatyaw(quat a) { return asinf(vclampf(-2.0f * (a.x * a.z - a.w * a.y), -1.0f, 1.0f)); }
VMATH_API float quatroll(quat a) { return atan2f(2.0f * (a.x * a.y + a.w * a.z), a.w * a.w + a.x * a.x - a.y * a.y - a.z * a.z); }

VMATH_API mat3 mat3transpose(mat3 a)
{
	mat3 r;
	r.m[0][0] = a.m[0][0];
	r.m[0][1] = a.m[1][0];
	r.m[0][2] = a.m[2][0];
	r.m[1][0] = a.m[0][1];
	r.m[1][1] = a.m[1][1];
	r.m[1][2] = a.m[2][1];
	r.m[2][0] = a.m[0][2];
	r.m[2][1] = a.m[1][2];
	r.m[2][2] = a.m[2][2];
	return r;
}
VMATH_API mat4 mat4transpose(mat4 a)
{
	mat4 r;
	r.m[0][0] = a.m[0][0];
	r.m[0][1] = a.m[1][0];
	r.m[0][2] = a.m[2][0];
	r.m[0][3] = a.m[3][0];
	r.m[1][0] = a.m[0][1];
	r.m[1][1] = a.m[1][1];
	r.m[1][2] = a.m[2][1];
	r.m[1][3] = a.m[3][1];
	r.m[2][0] = a.m[0][2];
	r.m[2][1] = a.m[1][2];
	r.m[2][2] = a.m[2][2];
	r.m[2][3] = a.m[3][2];
	r.m[3][0] = a.m[0][3];
	r.m[3][1] = a.m[1][3];
	r.m[3][2] = a.m[2][3];
	r.m[3][3] = a.m[3][3];
	return r;
}

VMATH_API float mat3determinant(mat3 a)
{
	return a.m[0][0] * (a.m[1][1] * a.m[2][2] - a.m[2][1] * a.m[1][2]) - a.m[1][0] * (a.m[0][1] * a.m[2][2] - a.m[2][1] * a.m[0][2]) + a.m[2][0] * (a.m[0][1] * a.m[1][2] - a.m[1][1] * a.m[0][2]);
}
VMATH_API float mat4determinant(mat4 a)
{
	float sf00 = a.m[2][2] * a.m[3][3] - a.m[3][2] * a.m[2][3];
	float sf01 = a.m[2][1] * a.m[3][3] - a.m[3][1] * a.m[2][3];
	float sf02 = a.m[2][1] * a.m[3][2] - a.m[3][1] * a.m[2][2];
	float sf03 = a.m[2][0] * a.m[3][3] - a.m[3][0] * a.m[2][3];
	float sf04 = a.m[2][0] * a.m[3][2] - a.m[3][0] * a.m[2][2];
	float sf05 = a.m[2][0] * a.m[3][1] - a.m[3][0] * a.m[2][1];

	vec4 dc = {
		  (a.m[1][1] * sf00 - a.m[1][2] * sf01 + a.m[1][3] * sf02),
		- (a.m[1][0] * sf00 - a.m[1][2] * sf03 + a.m[1][3] * sf04),
		+ (a.m[1][0] * sf01 - a.m[1][1] * sf03 + a.m[1][3] * sf05),
		- (a.m[1][0] * sf02 - a.m[1][1] * sf04 + a.m[1][2] * sf05)
	};

	return a.m[0][0] * dc.x + a.m[0][1] * dc.y + a.m[0][2] * dc.z + a.m[0][3] * dc.w;
}

VMATH_API mat4 mat4translate(mat4 a, vec3 v)
{
	a.v[3] = vec4add(vec4add(vec4muls(a.v[0], v.x), vec4muls(a.v[1], v.y)), vec4add(vec4muls(a.v[2], v.z), a.v[3]));
	return a;
}
VMATH_API mat4 mat4rotate(mat4 a, vec3 axis, float radians)
{
	mat4 r;
	float c = cosf(radians), s = sinf(radians);
	vec3 v = vec3normalize(axis), t = vec3muls(v, 1.0f - c);
	r.v[0] = vec4add(vec4add(vec4muls(a.v[0], c + t.x * v.x), vec4muls(a.v[1], t.x * v.y + s * v.z)), vec4muls(a.v[2], t.x * v.z - s * v.y));
	r.v[1] = vec4add(vec4add(vec4muls(a.v[0], t.y * v.x - s * v.z), vec4muls(a.v[1], c + t.y * v.y)), vec4muls(a.v[2], t.y * v.z + s * v.x));
	r.v[2] = vec4add(vec4add(vec4muls(a.v[0], t.z * v.x + s * v.y), vec4muls(a.v[1], t.z * v.y - s * v.x)), vec4muls(a.v[2], c + t.z * v.z));
	r.v[3] = a.v[3];
	return r;
}
VMATH_API mat4 mat4scale(mat4 a, vec3 v)
{
	a.v[0] = vec4muls(a.v[0], v.x);
	a.v[1] = vec4muls(a.v[1], v.y);
	a.v[2] = vec4muls(a.v[2], v.z);
	return a;
}

VMATH_API mat4 mat4perspective(float fovrad, float aspect, float znear, float zfar)
{
	int lh = vmath_coordinate_system_bits & VMATH_COORDINATE_SYSTEM_LH_BIT;
	int zo = vmath_coordinate_system_bits & VMATH_COORDINATE_SYSTEM_ZO_BIT;

	float theta = tanf(fovrad * 0.5f);
	mat4 a = mat4(0.0f);

	a.m[0][0] = 1.0f / (aspect * theta);
	a.m[1][1] = 1.0f / theta;
	a.m[2][3] = lh ? 1.0f : -1.0f;
	a.m[3][2] = -((!zo ? 2.0f : 1.0f) * zfar * znear) / (zfar - znear);

	if (lh && zo) a.m[2][2] = zfar / (zfar - znear);
	else if (lh && !zo) a.m[2][2] = (zfar + znear) / (zfar - znear);
	else if (!lh && zo) a.m[2][2] = zfar / (znear - zfar);
	else a.m[2][2] = -(zfar + znear) / (zfar - znear);

	return a;
}
VMATH_API mat4 mat4orthographic(float left, float right, float bottom, float top, float znear, float zfar)
{
	mat4 a = mat4(1.0f);
	int lh = vmath_coordinate_system_bits & VMATH_COORDINATE_SYSTEM_LH_BIT;
	int zo = vmath_coordinate_system_bits & VMATH_COORDINATE_SYSTEM_ZO_BIT;

	a.m[0][0] = 2.0f / (right - left);
	a.m[1][1] = 2.0f / (top - bottom);
	a.m[3][0] = -(right + left) / (right - left);
	a.m[3][1] = -(top + bottom) / (top - bottom);
	a.m[3][2] = -(zo ? znear : (zfar + znear)) / (zfar - znear);

	if (lh && zo) a.m[2][2] = 1.0f / (zfar - znear);
	else if (lh && !zo) a.m[2][2] = 2.0f / (zfar - znear);
	else if (!lh && zo) a.m[2][2] = -1.0f / (zfar - znear);
	else a.m[2][2] = -2.0f / (zfar - znear);

	return a;
}
VMATH_API mat4 mat4lookat(vec3 position, vec3 target, vec3 up)
{
	mat4 a;
	int lh = vmath_coordinate_system_bits & VMATH_COORDINATE_SYSTEM_LH_BIT;
	vec3 f = vec3normalize(vec3sub(target, position)), s = vec3normalize(vec3cross(lh ? up : f, lh ? f : up)), u = vec3cross(lh ? f : s, lh ? s : f);
	a.v[0] = vec4(s.x, u.x, f.x * (lh ? 1.0f : -1.0f), 0.0f);
	a.v[1] = vec4(s.y, u.y, f.y * (lh ? 1.0f : -1.0f), 0.0f);
	a.v[2] = vec4(s.z, u.z, f.z * (lh ? 1.0f : -1.0f), 0.0f);
	a.v[3] = vec4(-vec3dot(s, position), -vec3dot(u, position), vec3dot(f, position) * (lh ? -1.0f : 1.0f), 1.0f);
	return a;
}
VMATH_API mat4 mat4model(vec3 position, quat rotation, vec3 scale)
{
	mat3 rot = quattomat3(quatnormalize(rotation));
	return mat4v(
		vec4v(vec3muls(rot.v[0], scale.x), 0.0f),
		vec4v(vec3muls(rot.v[1], scale.y), 0.0f),
		vec4v(vec3muls(rot.v[2], scale.z), 0.0f),
		vec4v(position, 1.0f)
	);
}

VMATH_API void matcoordinatesystem(int right_handed, int depth_negative_to_one)
{
	vmath_coordinate_system_bits = VMATH_COORDINATE_SYSTEM_LH_BIT * (!right_handed) + VMATH_COORDINATE_SYSTEM_ZO_BIT * (!depth_negative_to_one);
}

VMATH_API quat mat3toquat(mat3 a)
{
	float axis[4] = {
		a.m[0][0] + a.m[1][1] + a.m[2][2],
		a.m[0][0] - a.m[1][1] - a.m[2][2],
		a.m[1][1] - a.m[0][0] - a.m[2][2],
		a.m[2][2] - a.m[0][0] - a.m[1][1]
	};

	int i = 0;
	if (axis[1] > axis[i]) i = 1;
	if (axis[2] > axis[i]) i = 2;
	if (axis[3] > axis[i]) i = 3;

	float l = sqrtf(axis[i] + 1.0f) * 0.5f, mult = 0.25f / l;

	if (i == 0) return quat(l, (a.m[1][2] - a.m[2][1]) * mult, (a.m[2][0] - a.m[0][2]) * mult, (a.m[0][1] - a.m[1][0]) * mult);
	if (i == 1) return quat((a.m[1][2] - a.m[2][1]) * mult, l, (a.m[0][1] + a.m[1][0]) * mult, (a.m[2][0] + a.m[0][2]) * mult);
	if (i == 2) return quat((a.m[2][0] - a.m[0][2]) * mult, (a.m[0][1] + a.m[1][0]) * mult, l, (a.m[1][2] + a.m[2][1]) * mult);
	else return quat((a.m[0][1] - a.m[1][0]) * mult, (a.m[2][0] + a.m[0][2]) * mult, (a.m[1][2] + a.m[2][1]) * mult, l);
}
VMATH_API quat mat4toquat(mat4 a) { return mat3toquat(mat4tomat3(a)); }

VMATH_API mat3 mat4tomat3(mat4 a)
{
	return VMATH_INIT(mat3, {{
		a.m[0][0], a.m[0][1], a.m[0][2],
		a.m[1][0], a.m[1][1], a.m[1][2],
		a.m[2][0], a.m[2][1], a.m[2][2],
	}});
}
VMATH_API mat4 mat3tomat4(mat3 a)
{
	return VMATH_INIT(mat4, {{
		a.m[0][0], a.m[0][1], a.m[0][2], 0.0f,
		a.m[1][0], a.m[1][1], a.m[1][2], 0.0f,
		a.m[2][0], a.m[2][1], a.m[2][2], 0.0f,
		0.0f,      0.0f,      0.0f,      1.0f
	}});
}

V_THREADLOCAL vrandom_s vrandom_global = {
	{ UINT64_C(18396103567723650381), UINT64_C(16949579112299196916), UINT64_C(14974155592387081785), UINT64_C(6981522026073024744) }
};

VMATH_API uint64_t vrandom(vrandom_s *state)
{
	uint64_t x = state->s[0] + state->s[3], r = ((x << 23) | (x >> 41)) + state->s[0], t = state->s[1] << 17;
	state->s[2] ^= state->s[0];
	state->s[3] ^= state->s[1];
	state->s[1] ^= state->s[2];
	state->s[0] ^= state->s[3];
	state->s[3] = ((state->s[3] << 45) | (state->s[3] >> 19));
	state->s[2] ^= t;
	return r;
}
VMATH_API double vfrandom(vrandom_s *state)
{
	uint64_t r = vrandom(state);
	return (1.0 / VMATH_CAST(double, UINT64_MAX)) * VMATH_CAST(double, r);
}
VMATH_API void vsrandom(vrandom_s *state, uint64_t seed)
{
	uint64_t *p, *e = state->s + 4;
	for (p = state->s; p != e; ++p) {
		uint64_t r = (seed += UINT64_C(0x9E3779B97F4A7C15));
		r = (r ^ (r >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
		r = (r ^ (r >> 27)) * UINT64_C(0x94D049BB133111EB);
		*p = r ^ (r >> 31);
	}
}

#ifdef _WIN32
# ifdef _MSC_VER
#  pragma comment(lib, "bcrypt.lib")
# endif
VMATH_API vcrandom_s vcrandom_init(void) { return VMATH_RCAST(vcrandom_s, (VMATH_CAST(intptr_t, -1))); }
VMATH_API size_t vcrandom(vcrandom_s state, void *buffer, size_t count) { (void)state; return BCryptGenRandom(NULL, VMATH_CAST(PUCHAR, buffer), VMATH_CAST(ULONG, count), BCRYPT_USE_SYSTEM_PREFERRED_RNG); }
VMATH_API void vcrandom_deinit(vcrandom_s state) { (void)state; }
#else
VMATH_API vcrandom_s vcrandom_init(void) { return VMATH_CAST(vcrandom_s, fopen("/dev/urandom", "r")); }
VMATH_API size_t vcrandom(vcrandom_s state, void *buffer, size_t count) { return VMATH_CAST(size_t, fread(buffer, 1, count, VMATH_CAST(FILE *, state))); }
VMATH_API void vcrandom_deinit(vcrandom_s state) { if (state) fclose(VMATH_CAST(FILE *, state)); }
#endif

VMATH_API void vnoise_init(vnoise_s *n, uint64_t seed)
{
	static const uint8_t vnoise_default_permutation[256] = {
		23, 125, 161, 52, 103, 117, 70, 37, 247, 101, 203, 169, 124, 126, 44, 123,
		152, 238, 145, 45, 171, 114, 253, 10, 192, 136, 4, 157, 249, 30, 35, 72,
		175, 63, 77, 90, 181, 16, 96, 111, 133, 104, 75, 162, 93, 56, 66, 240,
		8, 50, 84, 229, 49, 210, 173, 239, 141, 1, 87, 18, 2, 198, 143, 57,
		225, 160, 58, 217, 168, 206, 245, 204, 199, 6, 73, 60, 20, 230, 211, 233,
		94, 200, 88, 9, 74, 155, 33, 15, 219, 130, 226, 202, 83, 236, 42, 172,
		165, 218, 55, 222, 46, 107, 98, 154, 109, 67, 196, 178, 127, 158, 13, 243,
		65, 79, 166, 248, 25, 224, 115, 80, 68, 51, 184, 128, 232, 208, 151, 122,
		26, 212, 105, 43, 179, 213, 235, 148, 146, 89, 14, 195, 28, 78, 112, 76,
		250, 47, 24, 251, 140, 108, 186, 190, 228, 170, 183, 139, 39, 188, 244, 246,
		132, 48, 119, 144, 180, 138, 134, 193, 82, 182, 120, 121, 86, 220, 209, 3,
		91, 241, 149, 85, 205, 150, 113, 216, 31, 100, 41, 164, 177, 214, 153, 231,
		38, 71, 185, 174, 97, 201, 29, 95, 7, 92, 54, 254, 191, 118, 34, 221,
		131, 11, 163, 99, 234, 81, 227, 147, 156, 176, 17, 142, 69, 12, 110, 62,
		27, 255, 0, 194, 59, 116, 242, 252, 19, 21, 187, 53, 207, 129, 64, 135,
		61, 40, 167, 237, 102, 223, 106, 159, 197, 189, 215, 137, 36, 32, 22, 5
	};

	vrandom_s s;
	vsrandom(&s, seed);
	memcpy(n->p, vnoise_default_permutation, sizeof vnoise_default_permutation);

	for (uint64_t i = 0; i < 256; ++i) {
		uint64_t r = vrandom(&s) % (i ? i : 1);
		uint8_t tmp = n->p[i];
		n->p[i + 256] = n->p[i] = n->p[r];
		n->p[r + 256] = n->p[r] = tmp;
	}
}
static double vmath_internal_noise_grad(int id, double x, double y, double z)
{
	static const uint8_t vnoise_grad_itable[512] = {
		7, 9, 5, 0, 11, 1, 6, 9, 3, 9, 11, 1, 8, 10, 4, 7,
		8, 6, 1, 5, 3, 10, 9, 10, 0, 8, 4, 1, 5, 2, 7, 8,
		7, 11, 9, 10, 1, 0, 4, 7, 5, 0, 11, 6, 1, 4, 2, 8,
		8, 10, 4, 9, 9, 2, 5, 7, 9, 1, 7, 2, 2, 6, 11, 5,
		5, 4, 6, 9, 0, 1, 1, 0, 7, 6, 9, 8, 4, 10, 3, 1,
		2, 8, 8, 9, 10, 11, 5, 11, 11, 2, 6, 10, 3, 4, 2, 4,
		9, 10, 3, 2, 6, 3, 6, 10, 5, 3, 4, 10, 11, 2, 9, 11,
		1, 11, 10, 4, 9, 4, 11, 0, 4, 11, 4, 0, 0, 0, 7, 6,
		10, 4, 1, 3, 11, 5, 3, 4, 2, 9, 1, 3, 0, 1, 8, 0,
		6, 7, 8, 7, 0, 4, 6, 10, 8, 2, 3, 11, 11, 8, 0, 2,
		4, 8, 3, 0, 0, 10, 6, 1, 2, 2, 4, 5, 6, 0, 1, 3,
		11, 9, 5, 5, 9, 6, 9, 8, 3, 8, 1, 8, 9, 6, 9, 11,
		10, 7, 5, 6, 5, 9, 1, 3, 7, 0, 2, 10, 11, 2, 6, 1,
		3, 11, 7, 7, 2, 1, 7, 3, 0, 8, 1, 1, 5, 0, 6, 10,
		11, 11, 0, 2, 7, 0, 10, 8, 3, 5, 7, 1, 11, 1, 0, 7,
		9, 0, 11, 5, 10, 3, 2, 3, 5, 9, 7, 9, 8, 4, 6, 5,
		7, 9, 5, 0, 11, 1, 6, 9, 3, 9, 11, 1, 8, 10, 4, 7,
		8, 6, 1, 5, 3, 10, 9, 10, 0, 8, 4, 1, 5, 2, 7, 8,
		7, 11, 9, 10, 1, 0, 4, 7, 5, 0, 11, 6, 1, 4, 2, 8,
		8, 10, 4, 9, 9, 2, 5, 7, 9, 1, 7, 2, 2, 6, 11, 5,
		5, 4, 6, 9, 0, 1, 1, 0, 7, 6, 9, 8, 4, 10, 3, 1,
		2, 8, 8, 9, 10, 11, 5, 11, 11, 2, 6, 10, 3, 4, 2, 4,
		9, 10, 3, 2, 6, 3, 6, 10, 5, 3, 4, 10, 11, 2, 9, 11,
		1, 11, 10, 4, 9, 4, 11, 0, 4, 11, 4, 0, 0, 0, 7, 6,
		10, 4, 1, 3, 11, 5, 3, 4, 2, 9, 1, 3, 0, 1, 8, 0,
		6, 7, 8, 7, 0, 4, 6, 10, 8, 2, 3, 11, 11, 8, 0, 2,
		4, 8, 3, 0, 0, 10, 6, 1, 2, 2, 4, 5, 6, 0, 1, 3,
		11, 9, 5, 5, 9, 6, 9, 8, 3, 8, 1, 8, 9, 6, 9, 11,
		10, 7, 5, 6, 5, 9, 1, 3, 7, 0, 2, 10, 11, 2, 6, 1,
		3, 11, 7, 7, 2, 1, 7, 3, 0, 8, 1, 1, 5, 0, 6, 10,
		11, 11, 0, 2, 7, 0, 10, 8, 3, 5, 7, 1, 11, 1, 0, 7,
		9, 0, 11, 5, 10, 3, 2, 3, 5, 9, 7, 9, 8, 4, 6, 5,
	};

	static const double vnoise_grad_ptable[12][4] = {
		{ 1.0,  1.0,  0.0 }, { -1.0,  1.0,  0.0 }, { 1.0, -1.0,  0.0 }, { -1.0, -1.0,  0.0 },
		{ 1.0,  0.0,  1.0 }, { -1.0,  0.0,  1.0 }, { 1.0,  0.0, -1.0 }, { -1.0,  0.0, -1.0 },
		{ 0.0,  1.0,  1.0 }, {  0.0, -1.0,  1.0 }, { 0.0,  1.0, -1.0 }, {  0.0, -1.0, -1.0 },
	};

	const double *g = vnoise_grad_ptable[vnoise_grad_itable[id]];
	return g[0] * x + g[1] * y + g[2] * z;
}
VMATH_MFUNC double vmath_internal_noise_ease(double x) { return x * x * x * ((x * 6.0 - 15.0) * x + 10.0); }
VMATH_MFUNC int64_t vmath_internal_noise_floor(double x) { int64_t i = VMATH_CAST(int64_t, x); return i - (VMATH_CAST(double, i) > x); }
VMATH_API double vnoise(const vnoise_s *n, double x, double y, double z)
{
	int64_t ix = vmath_internal_noise_floor(x), iy = vmath_internal_noise_floor(y), iz = vmath_internal_noise_floor(z);
	int x0 = ix & 255, x1 = (ix + 1) & 255, y0 = iy & 255, y1 = (iy + 1) & 255, z0 = iz & 255, z1 = (iz + 1) & 255;
	double fx = x - VMATH_CAST(double, ix), fy = y - VMATH_CAST(double, iy), fz = z - VMATH_CAST(double, iz);
	double u = vmath_internal_noise_ease(fx), v = vmath_internal_noise_ease(fy), w = vmath_internal_noise_ease(fz);
	int r0 = n->p[x0], r1 = n->p[x1];
	int r00 = n->p[r0+y0], r01 = n->p[r0+y1], r10 = n->p[r1+y0], r11 = n->p[r1+y1];

	double n000 = vmath_internal_noise_grad(r00+z0,fx,fy,fz);
	double n001 = vmath_internal_noise_grad(r00+z1,fx,fy,fz-1.0);
	double n010 = vmath_internal_noise_grad(r01+z0,fx,fy-1.0,fz);
	double n011 = vmath_internal_noise_grad(r01+z1,fx,fy-1.0,fz-1.0);
	double n100 = vmath_internal_noise_grad(r10+z0,fx-1.0,fy,fz);
	double n101 = vmath_internal_noise_grad(r10+z1,fx-1.0,fy,fz-1.0);
	double n110 = vmath_internal_noise_grad(r11+z0,fx-1.0,fy-1.0,fz);
	double n111 = vmath_internal_noise_grad(r11+z1,fx-1.0,fy-1.0,fz-1.0);

	double n00 = vmixd(n000,n001,w);
	double n01 = vmixd(n010,n011,w);
	double n10 = vmixd(n100,n101,w);
	double n11 = vmixd(n110,n111,w);

	double v0 = vmixd(n00,n01,v);
	double v1 = vmixd(n10,n11,v);

	return vmixd(v0, v1, u);
}
VMATH_API double vfractnoise(const vnoise_s *n, double x, double y, double z, int octaves, double lacunarity, double persistence)
{
	double total = 0.0, amplitude = 0.5, frequency = 0.5;
	while (octaves--) {
		total += amplitude * vnoise(n, x * frequency, y * frequency, z * frequency);
		frequency *= lacunarity;
		amplitude *= persistence;
	}
	return total;
}

#ifdef __cplusplus
}
#endif

#undef VMATH_IMPLEMENTATION
#endif /* VMATH_IMPLEMENTATION */
