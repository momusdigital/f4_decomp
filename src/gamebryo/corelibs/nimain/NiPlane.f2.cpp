// Functions of gamebryo/corelibs/nimain/NiPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141baad10  gamebryo/corelibs/nimain/NiPlane.cpp:39
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& p) const {
        NiPoint3 difference(*this);
        difference.x -= p.x;
        difference.y -= p.y;
        difference.z -= p.z;
        return difference;
    }
    float Dot(const NiPoint3& p) const { return x * p.x + y * p.y + z * p.z; }
    NiPoint3 UnitCross(const NiPoint3& p) const {
        NiPoint3 cross(y * p.z - z * p.y, z * p.x - x * p.z, x * p.y - y * p.x);
        float length = sqrtf(cross.Dot(cross));
        if (length > 1.0e-6f) {
            float inverse = 1.0f / length;
            cross.x *= inverse;
            cross.y *= inverse;
            cross.z *= inverse;
        } else {
            cross.x = 0.0f;
            cross.y = 0.0f;
            cross.z = 0.0f;
        }
        return cross;
    }
};
class NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
public:
    NiPlane(const NiPoint3& kP0, const NiPoint3& kP1, const NiPoint3& kP2);
};

// src: PC_PDB_2019 0x141baad10
NiPlane::NiPlane(const NiPoint3& kP0, const NiPoint3& kP1, const NiPoint3& kP2)
{
    NiPoint3 edge0 = kP1 - kP0;
    NiPoint3 edge1 = kP2 - kP1;
    m_kNormal = edge0.UnitCross(edge1);
    m_fConstant = m_kNormal.Dot(kP0);
}
