#define GLM_FORCE_XYZW_ONLY
#define GLM_ENABLE_EXPERIMENTAL
#include "vmath.h"
#include <glm/ext/vector_common.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/norm.hpp>
#include <stdlib.h>
#include <stdio.h>

static inline int aeq(float x, float y) { return vabsf(x - y) <= 0.0f; }
static inline int aeq(double x, double y) { return vabsd(x - y) <= 0.0; }
static inline int operator==(const vec2 &a, const glm::vec2 &b) { return aeq(a.x, b.x) && aeq(a.y, b.y); }
static inline int operator==(const vec3 &a, const glm::vec3 &b) { return aeq(a.x, b.x) && aeq(a.y, b.y) && aeq(a.z, b.z); }
static inline int operator==(const vec4 &a, const glm::vec4 &b) { return aeq(a.x, b.x) && aeq(a.y, b.y) && aeq(a.z, b.z) && aeq(a.w, b.w); }
static inline int operator==(const dvec2 &a, const glm::dvec2 &b) { return aeq(a.x, b.x) && aeq(a.y, b.y); }
static inline int operator==(const dvec3 &a, const glm::dvec3 &b) { return aeq(a.x, b.x) && aeq(a.y, b.y) && aeq(a.z, b.z); }
static inline int operator==(const dvec4 &a, const glm::dvec4 &b) { return aeq(a.x, b.x) && aeq(a.y, b.y) && aeq(a.z, b.z) && aeq(a.w, b.w); }
static inline int operator==(const quat &a, const glm::quat &b) { return aeq(a.w, b.w) && aeq(a.x, b.x) && aeq(a.y, b.y) && aeq(a.z, b.z); }
static inline int operator==(const mat3 &a, const glm::mat3 &b) { return a.v[0] == b[0] && a.v[1] == b[1] && a.v[2] == b[2]; }
static inline int operator==(const mat4 &a, const glm::mat4 &b) { return a.v[0] == b[0] && a.v[1] == b[1] && a.v[2] == b[2] && a.v[3] == b[3]; }

#define STR_IMPL(a) #a
#define STR(a) STR_IMPL(a)
#define T(...) do { ++total; if (!(__VA_ARGS__)) printf("L" STR(__LINE__) ": " #__VA_ARGS__ "\n"); else ++passed; } while (0)
static int total, passed;

#define GLMV2 glm::vec2{1,2}
#define GLM2V glm::vec2{3,4}
#define GLMV3 glm::vec3{1,2,3}
#define GLM3V glm::vec3{4,5,6}
#define GLMV4 glm::vec4{1,2,3,4}
#define GLM4V glm::vec4{5,6,7,8}
#define GLMD2 glm::dvec2{1,2}
#define GLM2D glm::dvec2{3,4}
#define GLMD3 glm::dvec3{1,2,3}
#define GLM3D glm::dvec3{4,5,6}
#define GLMD4 glm::dvec4{1,2,3,4}
#define GLM4D glm::dvec4{5,6,7,8}
#define GLMQU glm::quat{0.9659f, 0.2588f, 0.0f, 0.0f}
#define GLMUQ glm::quat{0.8629f, 0.3721f, 0.0f, 0.0f}
#define GLMQ5 glm::quat{5,5,5,5}
#define GLMM3 glm::mat3{-49,20,10,4,-39,28,22,20,-25}
#define GLMM4 glm::mat4{2,0,0,0,0,2,0.5,0,0,-0.5,2,0,10,20,30,1}

#define GMTV2 vec2(1,2)
#define GMT2V vec2(3,4)
#define GMTV3 vec3(1,2,3)
#define GMT3V vec3(4,5,6)
#define GMTV4 vec4(1,2,3,4)
#define GMT4V vec4(5,6,7,8)
#define GMTD2 dvec2(1,2)
#define GMT2D dvec2(3,4)
#define GMTD3 dvec3(1,2,3)
#define GMT3D dvec3(4,5,6)
#define GMTD4 dvec4(1,2,3,4)
#define GMT4D dvec4(5,6,7,8)
#define GMTQU quat(0.9659f, 0.2588f, 0.0f, 0.0f)
#define GMTUQ quat(0.8629f, 0.3721f, 0.0f, 0.0f)
#define GMTM3 mat3a(-49,20,10,4,-39,28,22,20,-25)
#define GMTM4 mat4a(2,0,0,0,0,2,0.5,0,0,-0.5,2,0,10,20,30,1)

#define N 10000
#define D 256
#define S 0.1
#define RNGRATIO 0.1

int main(void)
{
	T(vec2i==glm::vec2{});
	T(vec3i==glm::vec3{});
	T(vec4i==glm::vec4{});
	T(quati==glm::identity<glm::quat>());
	T(mat3i==glm::identity<glm::mat3>());
	T(mat4i==glm::identity<glm::mat4>());

	T(vec2s(2) == glm::vec2{2});
	T(vec3s(3) == glm::vec3{3});
	T(vec4s(4) == glm::vec4{4});
	T(dvec2s(2) == glm::dvec2{2});
	T(dvec3s(3) == glm::dvec3{3});
	T(dvec4s(4) == glm::dvec4{4});
	T(vec3v(vec2s(3),3) == glm::vec3{glm::vec2{3},3});
	T(vec4v(vec3s(4),4) == glm::vec4{glm::vec3{4},4});
	T(vec4v2(vec2s(4),vec2s(4)) == glm::vec4{glm::vec2{4},glm::vec2{4}});
	T(dvec3v(dvec2s(3),3) == glm::dvec3{glm::dvec2{3},3});
	T(dvec4v(dvec3s(4),4) == glm::dvec4{glm::dvec3{4},4});
	T(dvec4v2(dvec2s(4),dvec2s(4)) == glm::vec4{glm::dvec2{4},glm::dvec2{4}});
	T(quatv(1,vec3s(1)) == glm::quat{1,glm::vec3{1}});
	T(mat3a(1,2,3,4,5,6,7,8,9) == glm::mat3{1,2,3,4,5,6,7,8,9});
	T(mat4a(1,2,3,4,5,6,7,8,9,1,2,3,4,5,6,7) == glm::mat4{1,2,3,4,5,6,7,8,9,1,2,3,4,5,6,7});
	T(mat3v(vec3s(1),vec3s(2),vec3s(3)) == glm::mat3{glm::vec3{1},glm::vec3{2},glm::vec3{3}});
	T(mat4v(vec4s(1),vec4s(2),vec4s(3),vec4s(4)) == glm::mat4{glm::vec4{1},glm::vec4{2},glm::vec4{3},glm::vec4{4}});

	T(vec2add(GMTV2,GMT2V) == (GLMV2+GLM2V));
	T(vec2sub(GMTV2,GMT2V) == (GLMV2-GLM2V));
	T(vec2mul(GMTV2,GMT2V) == (GLMV2*GLM2V));
	T(vec2div(GMTV2,GMT2V) == (GLMV2/GLM2V));
	T(vec2adds(GMTV2,3.0f) == (GLMV2+3.0f));
	T(vec2subs(GMTV2,3.0f) == (GLMV2-3.0f));
	T(vec2muls(GMTV2,3.0f) == (GLMV2*3.0f));
	T(vec2divs(GMTV2,3.0f) == (GLMV2/3.0f));
	T(vec3add(GMTV3,GMT3V) == (GLMV3+GLM3V));
	T(vec3sub(GMTV3,GMT3V) == (GLMV3-GLM3V));
	T(vec3mul(GMTV3,GMT3V) == (GLMV3*GLM3V));
	T(vec3div(GMTV3,GMT3V) == (GLMV3/GLM3V));
	T(vec3adds(GMTV3,4.0f) == (GLMV3+4.0f));
	T(vec3subs(GMTV3,4.0f) == (GLMV3-4.0f));
	T(vec3muls(GMTV3,4.0f) == (GLMV3*4.0f));
	T(vec3divs(GMTV3,4.0f) == (GLMV3/4.0f));
	T(vec4add(GMTV4,GMT4V) == (GLMV4+GLM4V));
	T(vec4sub(GMTV4,GMT4V) == (GLMV4-GLM4V));
	T(vec4mul(GMTV4,GMT4V) == (GLMV4*GLM4V));
	T(vec4div(GMTV4,GMT4V) == (GLMV4/GLM4V));
	T(vec4adds(GMTV4,5.0f) == (GLMV4+5.0f));
	T(vec4subs(GMTV4,5.0f) == (GLMV4-5.0f));
	T(vec4muls(GMTV4,5.0f) == (GLMV4*5.0f));
	T(vec4divs(GMTV4,5.0f) == (GLMV4/5.0f));

	T(dvec2add(GMTD2,GMT2D) == (GLMD2+GLM2D));
	T(dvec2sub(GMTD2,GMT2D) == (GLMD2-GLM2D));
	T(dvec2mul(GMTD2,GMT2D) == (GLMD2*GLM2D));
	T(dvec2div(GMTD2,GMT2D) == (GLMD2/GLM2D));
	T(dvec2adds(GMTD2,3.0) == (GLMD2+3.0));
	T(dvec2subs(GMTD2,3.0) == (GLMD2-3.0));
	T(dvec2muls(GMTD2,3.0) == (GLMD2*3.0));
	T(dvec2divs(GMTD2,3.0) == (GLMD2/3.0));
	T(dvec3add(GMTD3,GMT3D) == (GLMD3+GLM3D));
	T(dvec3sub(GMTD3,GMT3D) == (GLMD3-GLM3D));
	T(dvec3mul(GMTD3,GMT3D) == (GLMD3*GLM3D));
	T(dvec3div(GMTD3,GMT3D) == (GLMD3/GLM3D));
	T(dvec3adds(GMTD3,4.0) == (GLMD3+4.0));
	T(dvec3subs(GMTD3,4.0) == (GLMD3-4.0));
	T(dvec3muls(GMTD3,4.0) == (GLMD3*4.0));
	T(dvec3divs(GMTD3,4.0) == (GLMD3/4.0));
	T(dvec4add(GMTD4,GMT4D) == (GLMD4+GLM4D));
	T(dvec4sub(GMTD4,GMT4D) == (GLMD4-GLM4D));
	T(dvec4mul(GMTD4,GMT4D) == (GLMD4*GLM4D));
	T(dvec4div(GMTD4,GMT4D) == (GLMD4/GLM4D));
	T(dvec4adds(GMTD4,5.0) == (GLMD4+5.0));
	T(dvec4subs(GMTD4,5.0) == (GLMD4-5.0));
	T(dvec4muls(GMTD4,5.0) == (GLMD4*5.0));
	T(dvec4divs(GMTD4,5.0) == (GLMD4/5.0));

	T(quatadd(GMTQU,GMTUQ) == (GLMQU+GLMUQ));
	T(quatsub(GMTQU,GMTUQ) == (GLMQU-GLMUQ));
	T(quatmul(GMTQU,GMTUQ) == (GLMQU*GLMUQ));
	T(quatdiv(GMTQU,GMTUQ) == (GLMQU*glm::inverse(GLMUQ)));
	T(quatadds(GMTQU,5.0f) == (GLMQU+GLMQ5));
	T(quatsubs(GMTQU,5.0f) == (GLMQU-GLMQ5));

	T(vec2negate(GMTV2) == -GLMV2);
	T(vec3negate(GMTV3) == -GLMV3);
	T(vec4negate(GMTV4) == -GLMV4);
	T(dvec2negate(GMTD2) == -GLMD2);
	T(dvec3negate(GMTD3) == -GLMD3);
	T(dvec4negate(GMTD4) == -GLMD4);
	T(quatnegate(GMTQU) == -GLMQU);
	T(mat3negate(GMTM3) == -GLMM3);
	T(mat4negate(GMTM4) == -GLMM4);

	T(aeq(vec2dot(GMTV2,GMT2V), glm::dot(GLMV2,GLM2V)));
	T(aeq(vec3dot(GMTV3,GMT3V), glm::dot(GLMV3,GLM3V)));
	T(aeq(vec4dot(GMTV4,GMT4V), glm::dot(GLMV4,GLM4V)));
	T(aeq(dvec2dot(GMTD2,GMT2D), glm::dot(GLMD2,GLM2D)));
	T(aeq(dvec3dot(GMTD3,GMT3D), glm::dot(GLMD3,GLM3D)));
	T(aeq(dvec4dot(GMTD4,GMT4D), glm::dot(GLMD4,GLM4D)));
	T(aeq(quatdot(GMTQU,GMTUQ), glm::dot(GLMQU,GLMUQ)));

	T(aeq(vec2length2(GMTV2), glm::length2(GLMV2)));
	T(aeq(vec3length2(GMTV3), glm::length2(GLMV3)));
	T(aeq(vec4length2(GMTV4), glm::length2(GLMV4)));
	T(aeq(dvec2length2(GMTD2), glm::length2(GLMD2)));
	T(aeq(dvec3length2(GMTD3), glm::length2(GLMD3)));
	T(aeq(dvec4length2(GMTD4), glm::length2(GLMD4)));
	T(aeq(quatlength2(GMTQU), glm::length2(GLMQU)));

	T(aeq(vec2length(GMTV2), glm::length(GLMV2)));
	T(aeq(vec3length(GMTV3), glm::length(GLMV3)));
	T(aeq(vec4length(GMTV4), glm::length(GLMV4)));
	T(aeq(dvec2length(GMTD2), glm::length(GLMD2)));
	T(aeq(dvec3length(GMTD3), glm::length(GLMD3)));
	T(aeq(dvec4length(GMTD4), glm::length(GLMD4)));
	T(aeq(quatlength(GMTQU), glm::length(GLMQU)));

	T(vec2normalize(GMTV2) == glm::normalize(GLMV2));
	T(vec3normalize(GMTV3) == glm::normalize(GLMV3));
	T(vec4normalize(GMTV4) == glm::normalize(GLMV4));
	T(dvec2normalize(GMTD2) == glm::normalize(GLMD2));
	T(dvec3normalize(GMTD3) == glm::normalize(GLMD3));
	T(dvec4normalize(GMTD4) == glm::normalize(GLMD4));
	T(quatnormalize(GMTQU) == glm::normalize(GLMQU));

	T(vec3cross(GMTV3,GMT3V) == glm::cross(GLMV3,GLM3V));
	T(dvec3cross(GMTD3,GMT3D) == glm::cross(GLMD3,GLM3D));
	T(quatcross(GMTQU,GMTUQ) == glm::cross(GLMQU,GLMUQ));

	T(vec2abs(GMTV2) == glm::abs(GLMV2));
	T(vec3abs(GMTV3) == glm::abs(GLMV3));
	T(vec4abs(GMTV4) == glm::abs(GLMV4));
	T(dvec2abs(GMTD2) == glm::abs(GLMD2));
	T(dvec3abs(GMTD3) == glm::abs(GLMD3));
	T(dvec4abs(GMTD4) == glm::abs(GLMD4));

	T(vec2min(GMTV2, GMT2V) == glm::min(GLMV2, GLM2V));
	T(vec3min(GMTV3, GMT3V) == glm::min(GLMV3, GLM3V));
	T(vec4min(GMTV4, GMT4V) == glm::min(GLMV4, GLM4V));
	T(dvec2min(GMTD2, GMT2D) == glm::min(GLMD2, GLM2D));
	T(dvec3min(GMTD3, GMT3D) == glm::min(GLMD3, GLM3D));
	T(dvec4min(GMTD4, GMT4D) == glm::min(GLMD4, GLM4D));

	T(vec2max(GMTV2, GMT2V) == glm::max(GLMV2, GLM2V));
	T(vec3max(GMTV3, GMT3V) == glm::max(GLMV3, GLM3V));
	T(vec4max(GMTV4, GMT4V) == glm::max(GLMV4, GLM4V));
	T(dvec2max(GMTD2, GMT2D) == glm::max(GLMD2, GLM2D));
	T(dvec3max(GMTD3, GMT3D) == glm::max(GLMD3, GLM3D));
	T(dvec4max(GMTD4, GMT4D) == glm::max(GLMD4, GLM4D));

	T(vec2equal(GMTV2, GMTV2) == (GLMV2 == GLMV2));
	T(vec3equal(GMTV3, GMTV3) == (GLMV3 == GLMV3));
	T(vec4equal(GMTV4, GMTV4) == (GLMV4 == GLMV4));
	T(dvec2equal(GMTD2, GMTD2) == (GLMD2 == GLMD2));
	T(dvec3equal(GMTD3, GMTD3) == (GLMD3 == GLMD3));
	T(dvec4equal(GMTD4, GMTD4) == (GLMD4 == GLMD4));

	T(vec2mix(GMTV2, GMT2V, 0.5f) == glm::mix(GLMV2, GLM2V, 0.5f));
	T(vec3mix(GMTV3, GMT3V, 0.5f) == glm::mix(GLMV3, GLM3V, 0.5f));
	T(vec4mix(GMTV4, GMT4V, 0.5f) == glm::mix(GLMV4, GLM4V, 0.5f));
	T(dvec2mix(GMTD2, GMT2D, 0.5f) == glm::mix(GLMD2, GLM2D, 0.5f));
	T(dvec3mix(GMTD3, GMT3D, 0.5f) == glm::mix(GLMD3, GLM3D, 0.5f));
	T(dvec4mix(GMTD4, GMT4D, 0.5f) == glm::mix(GLMD4, GLM4D, 0.5f));
	T(quatmix(GMTQU, GMTUQ, 0.5f) == glm::mix(GLMQU, GLMUQ, 0.5f));

	T(vec2hash(GMTV2) != vec2hash(GMT2V));
	T(vec3hash(GMTV3) != vec3hash(GMT3V));
	T(vec4hash(GMTV4) != vec4hash(GMT4V));
	T(dvec2hash(GMTD2) != dvec2hash(GMT2D));
	T(dvec3hash(GMTD3) != dvec3hash(GMT3D));
	T(dvec4hash(GMTD4) != dvec4hash(GMT4D));
	T(quathash(GMTQU) != quathash(GMTUQ));

	T(quatslerp(GMTQU,GMTUQ,0.5f) == glm::slerp(GLMQU,GLMUQ,0.5f));
	T(quatconjugate(GMTQU) == glm::conjugate(GLMQU));

	T(quateulerangles(GMTQU) == glm::eulerAngles(GLMQU));
	T(quatangleaxis(GMTV3, V_RADIANF) == glm::angleAxis(V_RADIANF, GLMV3));
	T(quataxis(GMTQU) == glm::axis(GLMQU));

	T(aeq(quatangle(GMTQU), glm::angle(GLMQU)));
	T(aeq(quatpitch(GMTQU), glm::pitch(GLMQU)));
	T(aeq(quatyaw(GMTQU), glm::yaw(GLMQU)));
	T(aeq(quatroll(GMTQU), glm::roll(GLMQU)));

	T(quatmulvec3(GMTQU,GMTV3) == (GLMQU*GLMV3));
	T(quatmulvec4(GMTQU,GMTV4) == (GLMQU*GLMV4));
	T(vec3mulquat(GMTV3,GMTQU) == (glm::inverse(GLMQU)*GLMV3));
	T(vec4mulquat(GMTV4,GMTQU) == (glm::inverse(GLMQU)*GLMV4));

	T(mat3toquat(GMTM3) == glm::quat_cast(GLMM3));
	T(mat4toquat(GMTM4) == glm::quat_cast(GLMM4));

	T(mat3add(GMTM3,GMTM3) == (GLMM3+GLMM3));
	T(mat3sub(GMTM3,GMTM3) == (GLMM3-GLMM3));
	T(mat3mul(GMTM3,GMTM3) == (GLMM3*GLMM3));
	T(mat3div(GMTM3,GMTM3) == (GLMM3/GLMM3));
	T(mat3adds(GMTM3,10.0f) == (GLMM3+10.0f));
	T(mat3subs(GMTM3,10.0f) == (GLMM3-10.0f));
	T(mat3muls(GMTM3,10.0f) == (GLMM3*10.0f));
	T(mat3divs(GMTM3,10.0f) == (GLMM3/10.0f));

	T(mat4add(GMTM4,GMTM4) == (GLMM4+GLMM4));
	T(mat4sub(GMTM4,GMTM4) == (GLMM4-GLMM4));
	T(mat4mul(GMTM4,GMTM4) == (GLMM4*GLMM4));
	T(mat4div(GMTM4,GMTM4) == (GLMM4/GLMM4));
	T(mat4adds(GMTM4,17.0f) == (GLMM4+17.0f));
	T(mat4subs(GMTM4,17.0f) == (GLMM4-17.0f));
	T(mat4muls(GMTM4,17.0f) == (GLMM4*17.0f));
	T(mat4divs(GMTM4,17.0f) == (GLMM4/17.0f));

	T(mat3mulvec3(GMTM3,GMTV3) == (GLMM3 * GLMV3));
	T(mat4mulvec4(GMTM4,GMTV4) == (GLMM4 * GLMV4));
	T(mat3divvec3(GMTM3,GMTV3) == (GLMM3 / GLMV3));
	T(mat4divvec4(GMTM4,GMTV4) == (GLMM4 / GLMV4));

	T(quatinverse(GMTQU) == glm::inverse(GLMQU));
	T(mat3inverse(GMTM3) == glm::inverse(GLMM3));
	T(mat4inverse(GMTM4) == glm::inverse(GLMM4));

	T(mat3transpose(GMTM3) == glm::transpose(GLMM3));
	T(mat4transpose(GMTM4) == glm::transpose(GLMM4));

	T(aeq(mat3determinant(GMTM3), glm::determinant(GLMM3)));
	T(aeq(mat4determinant(GMTM4), glm::determinant(GLMM4)));

	T(mat4translate(GMTM4,GMT3V) == glm::translate(GLMM4,GLM3V));
	T(mat4rotate(GMTM4,GMT3V,V_RADIANF) == glm::rotate(GLMM4,V_RADIANF,GLM3V));
	T(mat4scale(GMTM4,GMT3V) == glm::scale(GLMM4,GLM3V));

	T(mat4perspective(V_RADIANF,1.5f,0.1f,100.0f) == glm::perspective(V_RADIANF,1.5f,0.1f,100.0f));
	T(mat4orthographic(0.0f,1000.0f,0.0f,1000.0f,0.1f,100.0f) == glm::ortho(0.0f,1000.0f,0.0f,1000.0f,0.1f,100.0f));
	T(mat4lookat(GMT3V,vec3i,vec3(0,1,0)) == glm::lookAt(GLM3V,{},{0,1,0}));

	T(quattomat3(GMTQU) == glm::mat3_cast(GLMQU));
	T(quattomat4(GMTQU) == glm::mat4_cast(GLMQU));
	T(mat4tomat3(GMTM4) == glm::mat3{GLMM4});
	T(mat3tomat4(GMTM3) == glm::mat4{GLMM3});

	int chance[2] = { 0, 0 };
	double ratio;
	uint64_t seed = 0;
	vcrandom_s cprng = vcrandom_init();
	T(cprng != NULL);
	vrandom_s prng;
	T(vcrandom(cprng, &seed, sizeof seed) == sizeof seed);
	vsrandom(&prng, seed);
	for (int i = 0; i < N; ++i) ++chance[vrandom(&prng) & 1];
	vcrandom_deinit(cprng);
	ratio = static_cast<double>(chance[0]) / static_cast<double>(chance[1]);
	T(vabsd(ratio - 1.0) < RNGRATIO);

	uint8_t *noise_1, *noise_1_start;
	noise_1_start = noise_1 = static_cast<uint8_t *>(malloc(D * D * 3));
	if (!noise_1) return 1;

	vnoise_s noise;
	vnoise_init(&noise, seed);
	double nmin = 1.0e+30, nmax = -1.0e-30;

	for (int x = 0; x < D; ++x) {
		for (int y = 0; y < D; ++y) {
			double n = vfractnoise(&noise, static_cast<double>(x) * S, static_cast<double>(y) * S, 0.2147, 8, 2.0, 0.5);
			nmin = vmind(nmin, n); nmax = vmaxd(nmax, n);
			uint8_t as_u8 = static_cast<uint8_t>(((n * 0.5) + 0.5) * 254.9);
			*noise_1++ = as_u8;
			*noise_1++ = as_u8;
			*noise_1++ = as_u8;
		}
	}

	T(nmax <= 1.0 && nmin >= -1.0);

	FILE *ppm = fopen("vnoise.ppm", "w");
	if (!ppm) return 1;
	fprintf(ppm, "P6 %d %d 255 ", D, D);
	fwrite(noise_1_start, D * D * 3, 1, ppm);
	fclose(ppm);
	free(noise_1_start);

	printf("random: %d/%d = %f\n", chance[0], chance[1], ratio);
	printf("noise: %dx%d [%.3f, %.3f]\n", D, D, nmin, nmax);
	printf("%d/%d (%s)\n", passed, total, passed == total ? "success" : "failed");
	return passed != total;
}
