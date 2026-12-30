// Functions of gamebryo/corelibs/nimain/NiGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "NiTransform.h"
#include "types/NiProperty.h"

// @f4 0x141bc87e0  gamebryo/corelibs/nimain/NiGeometry.cpp:132
namespace ns_NiGeometry_UpdateWorldBound {
// src: PC_PDB_2019 0x141bc87e0
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    bool operator==(const NiPoint3& p) const
    {
        return x == p.x && y == p.y && z == p.z;
    }
    float x, y, z;
};
extern "C" const NiPoint3 NiPoint3_ZERO;

class NiBound
{
public:
    NiBound() : center(NiPoint3_ZERO), iRadius(0) {}
    void Update(const NiBound&, const NiTransform&);
    bool operator==(const NiBound& rhs) const
    {
        return center == rhs.center && fRadius == rhs.fRadius;
    }

    NiPoint3 center;
    union { float fRadius; int iRadius; };
};

class NiSkinInstance
{
public:
    void UpdateModelBound(NiBound&);
};

class NiGeometryData
{
public:
    unsigned char prefix[0x20];
    NiBound modelBound;
};
template<class T> class NiPointer
{
public:
    T* ptr;
};
template<class T, class Owner> class NiTFlags
{
public:
    T bits;
    bool Get(unsigned int bit) const { return ((bits >> bit) & 1) != 0; }
    void Set(unsigned int bit, bool value)
    {
        T mask = T(1) << bit;
        if (value)
            bits |= mask;
        else
            bits &= ~mask;
    }
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeWorld[0x68];
    NiTransform world;
    NiBound worldBound;
    unsigned char beforeFlags[0x48];
    NiTFlags<unsigned __int64, NiAVObject> flags;
    unsigned char remaining[0x10];
};
class NiGeometry : public NiAVObject
{
public:
    virtual void UpdateWorldBound();
    NiPointer<NiProperty> spProperties[2];
    NiPointer<NiGeometryData> m_spModelData;
    NiPointer<NiSkinInstance> m_spSkinInstance;
    void* pRendererData;
    unsigned char trailingStorage[8];
};
static_assert(sizeof(NiGeometry) == 0x150, "NiGeometry layout");

void NiGeometry::UpdateWorldBound()
{
    NiBound oldBound(worldBound);
    if (flags.Get(13) && oldBound.fRadius != 0.0f)
        return;

    if (m_spSkinInstance.ptr)
    {
        NiBound kskinBound;
        m_spSkinInstance.ptr->UpdateModelBound(kskinBound);
        worldBound.Update(kskinBound, world);
    }
    else
    {
        worldBound.Update(m_spModelData.ptr->modelBound, world);
    }

    if (flags.Get(30))
        flags.Set(30, oldBound == worldBound);
}
}   // namespace ns_NiGeometry_UpdateWorldBound

// @f4 0x142aefa80  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiGeometry;

void init_ISQRT_ADDITIVE_CONSTANT_NiGeometry()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiGeometry = result;
}

// @f4 0x142aefaa0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiGeometry;

void init_ISQRT_FACTOR_NiGeometry()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiGeometry = result;
}
