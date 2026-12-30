// Functions of gamebryo/corelibs/nianimation/NiTCBPosKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141c53550  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:198
struct CurvePoint {
    float x, y, z;
    CurvePoint() {}
    CurvePoint &operator=(const CurvePoint &r) {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
    CurvePoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CurvePoint operator*(float s) const { return CurvePoint(x * s, y * s, z * s); }
    CurvePoint operator+(const CurvePoint &r) const {
        return CurvePoint(x + r.x, y + r.y, z + r.z);
    }
    CurvePoint cross(const CurvePoint &r) const {
        return CurvePoint(y * r.z - z * r.y, z * r.x - x * r.z, x * r.y - y * r.x);
    }
    float squaredLength() const { return x * x + y * y + z * z; }
};

struct CubicPositionKey {
    float time;
    CurvePoint position;
    float tension, continuity, bias;
    CurvePoint incoming, outgoing, quadratic, cubic;
};

extern int NiPosKey_ms_iSampleSize;
extern float NiPosKey_ms_fSampleDelta;

float NiTCBPosKey_ComputeMaxCurvature(const CubicPositionKey *pkKeys, unsigned uiNumKeys) {
    float maximum = 0.0f;
    for (unsigned i = 0; i < uiNumKeys - 1; ++i) {
        const CubicPositionKey &key = pkKeys[i];
        CurvePoint velocity, acceleration, normal;
        for (int sample = 0; sample <= NiPosKey_ms_iSampleSize; ++sample) {
            float t = sample * NiPosKey_ms_fSampleDelta;
            velocity = key.outgoing + (key.quadratic * 2.0f + key.cubic * (3.0f * t)) * t;
            acceleration = key.quadratic * 2.0f + key.cubic * (6.0f * t);
            normal = velocity.cross(acceleration);
            float speedSquared = velocity.squaredLength();
            float value = sqrtf(normal.squaredLength()) / speedSquared;
            if (value > maximum)
                maximum = value;
        }
    }
    return maximum;
}

// @f4 0x141c53920  gamebryo/corelibs/nianimation/NiTCBPosKey.cpp:37
class Data;
bool NiPosKey_Equal(const Data* a, const Data* b) throw();

class Data
{
public:
    bool NiTCBPosKey_Equal(const Data* other) const;

    char pad00[0x10];
    float v[15];        // 0x10
};

bool Data::NiTCBPosKey_Equal(const Data* key1) const
{
    if (!NiPosKey_Equal(this, key1))
        return false;
    return v[0] == key1->v[0] &&
        v[1] == key1->v[1] &&
        v[2] == key1->v[2] &&
        v[3] == key1->v[3] &&
        v[4] == key1->v[4] &&
        v[5] == key1->v[5] &&
        v[6] == key1->v[6] &&
        v[7] == key1->v[7] &&
        v[8] == key1->v[8] &&
        v[9] == key1->v[9] &&
        v[10] == key1->v[10] &&
        v[11] == key1->v[11] &&
        v[12] == key1->v[12] &&
        v[13] == key1->v[13] &&
        v[14] == key1->v[14];
}
