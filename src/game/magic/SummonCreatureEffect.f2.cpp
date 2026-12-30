// Functions of game/magic/SummonCreatureEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140c86110  game/magic/SummonCreatureEffect.cpp:677
struct NiPoint3 {
    float x, y, z;
    float length() const { return sqrtf(x*x + y*y + z*z); }
    void normalize() {
        float magnitude = length();
        if (magnitude > 1.0e-6f) {
            float reciprocal = 1.0f / magnitude;
            x *= reciprocal;
            y *= reciprocal;
            z *= reciprocal;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};
extern void DirectX_XMScalarSinCos(float* sine, float* cosine, float radians);
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
struct Rotation4 {
    __m128 rows[4];
    static Rotation4 aroundZ(float angle) {
        float sine, cosine;
        DirectX_XMScalarSinCos(&sine, &cosine, angle);
        __m128 sinRow = _mm_set_ss(sine);
        __m128 cosRow = _mm_set_ss(cosine);
        cosRow = _mm_unpacklo_ps(cosRow, sinRow);
        Rotation4 value;
        value.rows[0] = cosRow;
        cosRow = _mm_shuffle_ps(cosRow,cosRow,0xe1);
        value.rows[1] = _mm_mul_ps(cosRow, DirectX_g_XMNegateX);
        value.rows[2] = DirectX_g_XMIdentityR2;
        value.rows[3] = _mm_setr_ps(0,0,0,1);
        return value;
    }
};
struct NiMatrix3 {
    union { __m128 rows[3]; float m[3][4]; };
    void set(const Rotation4& v) {
        rows[0] = v.rows[0];
        rows[1] = v.rows[1];
        rows[2] = v.rows[2];
    }
    bool Inverse(NiMatrix3& inverse) const;
    NiMatrix3 inverse() const {
        NiMatrix3 result;
        if (!Inverse(result)) {
            _mm_store_ps(result.m[0], _mm_setzero_ps());
            _mm_store_ps(result.m[1], _mm_setzero_ps());
            _mm_store_ps(result.m[2], _mm_setzero_ps());
        }
        return result;
    }
    NiPoint3 transposeMultiply(const NiPoint3& p) const {
        NiPoint3 v = {m[0][0]*p.x + m[0][1]*p.y + m[0][2]*p.z,
                      m[1][0]*p.x + m[1][1]*p.y + m[1][2]*p.z,
                      m[2][0]*p.x + m[2][1]*p.y + m[2][2]*p.z};
        return v;
    }
};
extern NiMatrix3 NiMatrix3_IDENTITY;
struct Actor {
    char state[0xc8];
    float heading, pitch;
    NiPoint3 data_Location;
};
float SummonCreatureEffect_computeDesirability(Actor* summoner, const NiPoint3& aLocation) {
    NiPoint3 delta = {aLocation.x - summoner->data_Location.x, aLocation.y - summoner->data_Location.y,
                      aLocation.z - summoner->data_Location.z};
    float distance = delta.length();
    float weight;
    if (distance < 250.0f) weight = distance * 0.004f;
    else if (distance < 500.0f) weight = (500.0f - distance) * 0.004f;
    else weight = 0.0f;
    NiMatrix3 worldToCasterBody = NiMatrix3_IDENTITY;
    worldToCasterBody.set(Rotation4::aroundZ(-summoner->heading));
    worldToCasterBody.inverse();
    NiPoint3 direction = worldToCasterBody.transposeMultiply(delta);
    direction.normalize();
    float center = 1.0f - fabsf(direction.x);
    return center * center * weight * ((direction.y + 1.0f) * 0.5f);
}
