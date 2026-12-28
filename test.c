#include "vmath.h"
#include <stdio.h>
#include <limits.h>

static inline int aeq(double x, double y) { return vabsd(x - y) <= 0.0; }

#define STR_IMPL(a) #a
#define STR(a) STR_IMPL(a)
#define T(...) do { ++total; if (!(__VA_ARGS__)) printf("L" STR(__LINE__) ": " #__VA_ARGS__ "\n"); else ++passed; } while (0)
static int total, passed;

int main(void)
{
	vec3 add = vadd(vec3i, 2.0f);
	vec3 sub = vsub(vec3i, 2.0f);
	vec3 mul = vmul(vec3i, 2.0f);
	vec3 div = vdiv(vec3i, 2.0f);
	vec3 negate = vnegate(vec3i);
	float dot = vdot(vec3i, vec3i);
	float length2 = vlength2(vec3i);
	float length = vlength(vec3i);
	vec3 normalize = vnormalize(vec3i);
	vec3 cross = vcross(vec3i, vec3i);
	uint64_t hash = vhash(vec3i);
	quat inverse = vinverse(quati);
	mat3 transpose = vtranspose(mat3i);
	float determinant = vdeterminant(mat3i);

	T(aeq(vexp(0.123), exp(0.123)));
	T(aeq(vexp2(0.123), exp2(0.123)));
	T(aeq(vlog(0.123), log(0.123)));
	T(aeq(vlog10(0.123), log10(0.123)));
	T(aeq(vlog2(0.123), log2(0.123)));
	T(aeq(vpow(0.123, 4.5), pow(0.123, 4.5)));
	T(aeq(vsqrt(0.123), sqrt(0.123)));
	T(aeq(vhypot(0.123, 4.5), hypot(0.123, 4.5)));
	T(aeq(vsin(0.123), sin(0.123)));
	T(aeq(vcos(0.123), cos(0.123)));
	T(aeq(vtan(0.123), tan(0.123)));
	T(aeq(vasin(0.123), asin(0.123)));
	T(aeq(vacos(0.123), acos(0.123)));
	T(aeq(vatan(0.123), atan(0.123)));
	T(aeq(vatan2(0.123, 4.5), atan2(0.123, 4.5)));
	T(aeq(vsinh(0.123), sinh(0.123)));
	T(aeq(vcosh(0.123), cosh(0.123)));
	T(aeq(vtanh(0.123), tanh(0.123)));
	T(aeq(vasinh(0.123), asinh(0.123)));
	T(aeq(vacosh(1.23), acosh(1.23)));
	T(aeq(vatanh(0.123), atanh(0.123)));
	T(aeq(vceil(0.123), ceil(0.123)));
	T(aeq(vfloor(0.123), floor(0.123)));
	T(aeq(vtrunc(0.123), trunc(0.123)));

	T(aeq(vabs(-2.0), 2.0));
	T(aeq(vabs(-0.0), 0.0));
	T(aeq(vabs(2.0), 2.0));
	T(aeq(vabs(0.0), 0.0));
	T(aeq(vmin(2.0, 3.0), 2.0));
	T(aeq(vmin(-10.0, -10.0), -10.0));
	T(aeq(vmax(1.0, 2.0), 2.0));
	T(aeq(vclamp(2.0, 0.0, 10.0), 2.0));
	T(aeq(vclamp(0.0, 2.0, 10.0), 2.0));
	T(aeq(vclamp(10.0, 1.0, 2.0), 2.0));
	T(aeq(vequal(2.0, 2.0), 1));
	T(aeq(vequal(2.0, 2.0001), 0));
	T(aeq(vsign(-10.0), -1.0));
	T(aeq(vsign(10.0), 1.0));
	T(aeq(vsign(0.0), 0.0));
	T(aeq(vmix(0.0, 10.0, 0.2), 2.0));
	T(aeq(vmix(-10.0, 10.0, 0.5), 0.0));

	T(visnan(NAN) == 1);
	T(visinf(NAN) == 0);
	T(visnan(INFINITY) == 0);
	T(visinf(INFINITY) == 1);

	(void)add;
	(void)sub;
	(void)mul;
	(void)div;
	(void)negate;
	(void)dot;
	(void)length2;
	(void)length;
	(void)normalize;
	(void)cross;
	(void)hash;
	(void)inverse;
	(void)transpose;
	(void)determinant;

	printf("%d/%d (%s)\n", passed, total, passed == total ? "success" : "failed");
	return passed != total;
}
