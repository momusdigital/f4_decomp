// Functions of gamebryo/corelibs/nianimation/NiLookAtController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <math.h>
#include <xmmintrin.h>
#include <cmath>
#include "NiObjectNET.h"
#include "types/NiUpdateData.h"

// @f4 0x141c3d5e0  gamebryo/corelibs/nianimation/NiLookAtController.cpp:27
class NiNode;
class NiTimeController;

inline float NiSqrt(float value)
{
    return sqrtf(value);
}

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    void Set(float newX, float newY, float newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }

    NiPoint3& operator-=(const NiPoint3& rhs)
    {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }

    NiPoint3 Cross(const NiPoint3& rhs) const
    {
        return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z, x * rhs.y - y * rhs.x);
    }

    float SqrLength() const { return y * y + x * x + z * z; }

    void Unitize() { Unitize(NiSqrt(SqrLength())); }

    void Unitize(float length)
    {
        if (length > 0.000001f)
            *this *= 1.0f / length;
        else
            Set(0.0f, 0.0f, 0.0f);
    }
};

struct __declspec(align(16)) NiPoint3A {
    NiPoint3 point;

    __m128 GetPacked() const
    {
        // The fourth lane is alignment padding; callers use only x, y, and z.
        return _mm_load_ps(&point.x);
    }
};

static_assert(sizeof(NiPoint3A) == sizeof(__m128), "Aligned point layout");

class __declspec(align(16)) NiPoint4 {
public:
    union {
        struct {
            float x, y, z, w;
        };
        __m128 packed;
    };

    NiPoint4& operator=(const NiPoint4& rhs)
    {
        Set(rhs.x, rhs.y, rhs.z, rhs.w);
        return *this;
    }

    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }

    void Set(const NiPoint3& point) { Set(point.x, point.y, point.z, 0.0f); }
    void SetPacked(__m128 point) { packed = point; }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];

    NiMatrix3& operator=(const NiMatrix3& rhs)
    {
        for (unsigned int column = 0; column < 3; ++column)
            m_pEntry[column] = rhs.m_pEntry[column];
        return *this;
    }

    void SetIdentity()
    {
        m_pEntry[0].SetPacked(_mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f));
        m_pEntry[1].SetPacked(_mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
        m_pEntry[2].SetPacked(_mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f));
    }

    NiPoint3 operator*(const NiPoint3& point) const
    {
        return NiPoint3(
            m_pEntry[1].x * point.y + m_pEntry[0].x * point.x + m_pEntry[2].x * point.z,
            m_pEntry[1].y * point.y + m_pEntry[0].y * point.x + m_pEntry[2].y * point.z,
            m_pEntry[1].z * point.y + m_pEntry[0].z * point.x + m_pEntry[2].z * point.z);
    }

    NiMatrix3 TransposeTimes(const NiMatrix3& rhs) const;
};

extern const NiMatrix3 NiMatrix3_IDENTITY; // NiMatrix3::IDENTITY
extern const NiPoint3 NiPoint3_UNIT_Y; // NiPoint3::UNIT_Y
extern const NiPoint3 NiPoint3_UNIT_Z; // NiPoint3::UNIT_Z

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject {};

class NiTimeController : public NiObject {
protected:
    bool GetActive() const { return ((m_usFlags >> 3) & 1) != 0; }

    unsigned short m_usFlags;
    float m_fFrequency, m_fPhase, m_fLoKeyTime, m_fHiKeyTime;
    float m_fStartTime, m_fLastTime, m_fWeightedLastTime, m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

class NiLookAtController : public NiTimeController {
public:
    virtual void Update(NiUpdateData& update);

private:
    enum Axis { X_AXIS, Y_AXIS, Z_AXIS };

    bool GetFlip() const { return (m_usLookAtFlags & 1) != 0; }
    Axis GetAxis() const { return static_cast<Axis>((m_usLookAtFlags >> 1) & 3); }

    unsigned short m_usLookAtFlags;
    NiAVObject* m_pkLookAt;
};

// src: PC_PDB_2019 0x141c3d5e0
void NiLookAtController::Update(NiUpdateData&)
{
    if (!m_pkLookAt || !GetActive())
        return;

    NiPoint3 forward = m_pkLookAt->m_kWorld.m_Translate;
    NiAVObject* const target = static_cast<NiAVObject*>(m_pkTarget);

    NiMatrix3 kParentWorldRot;
    NiPoint3 origin;
    if (const NiNode* parent = target->m_pkParent) {
        kParentWorldRot = parent->m_kWorld.m_Rotate;
        const NiPoint3A rotated = {kParentWorldRot * target->m_kLocal.m_Translate};
        const __m128 scaled = _mm_mul_ps(_mm_set1_ps(parent->m_kWorld.m_fScale), rotated.GetPacked());
        const NiPoint3& translate = parent->m_kWorld.m_Translate;
        origin.Set(_mm_cvtss_f32(scaled) + translate.x,
            _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0x55)) + translate.y,
            _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0xaa)) + translate.z);
    } else {
        kParentWorldRot = NiMatrix3_IDENTITY;
        origin = target->m_kLocal.m_Translate;
    }

    forward -= origin;
    NiMatrix3 kRot;
    const float distanceSquared = forward.SqrLength();
    if (!(distanceSquared >= 0.001f)) {
        kRot.SetIdentity();
    } else {
        forward.Unitize(NiSqrt(distanceSquared));
        NiPoint3 up;
        float projection;
        if (!(forward.z >= 1.001f) && forward.z > 0.999f) {
            up = NiPoint3_UNIT_Y;
            projection = forward.y;
        } else {
            up = NiPoint3_UNIT_Z;
            projection = forward.z;
        }
        NiPoint3 projected = forward;
        projected *= projection;
        up -= projected;
        up.Unitize();
        if (!GetFlip())
            forward = -forward;
        const Axis axis = GetAxis();
        const NiPoint3 right = up.Cross(forward);

        switch (axis) {
        case X_AXIS:
            kRot.m_pEntry[0].Set(forward);
            kRot.m_pEntry[1].Set(up);
            kRot.m_pEntry[2].Set(-right);
            break;
        case Y_AXIS:
            kRot.m_pEntry[0].Set(right);
            kRot.m_pEntry[1].Set(forward);
            kRot.m_pEntry[2].Set(-up);
            break;
        case Z_AXIS:
            kRot.m_pEntry[0].Set(right);
            kRot.m_pEntry[1].Set(up);
            kRot.m_pEntry[2].Set(forward);
            break;
        }

        kRot = kParentWorldRot.TransposeTimes(kRot);
    }
    target->m_kLocal.m_Rotate = kRot;
}

// @f4 0x142af19f0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiLookAtController;

void init_ISQRT_ADDITIVE_CONSTANT_NiLookAtController()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiLookAtController = result;
}

// @f4 0x142af1a10  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiLookAtController;

void init_ISQRT_FACTOR_NiLookAtController()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiLookAtController = result;
}
