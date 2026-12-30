// Functions of gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <cmath>
#include <math.h>
#include "shared/NiColorA.h"
#include "types/NiPSysModifier.h"
#include "types/BSPSysInheritVelocityModifier.h"

// @f4 0x141c5c940  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:175
namespace ns_BSPSysInheritVelocityModifier_IsEqual {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSPSysInheritVelocityModifier@@); compared fields from this function
class NiParticleSystem;
class NiAVObject;
class BSPSysInheritVelocityModifier {
public:
    virtual ~BSPSysInheritVelocityModifier();

    void* unk08;
    void* m_kName_pData;
    void* unk18;
    NiParticleSystem* m_pkTarget;
    void* unk28;
    NiAVObject* pEmitter;
    NiPoint3 value38;   // 38
    NiPoint3 value44;   // 44
    float value50;      // 50
    float value54;      // 54
    float value58;      // 58
    float value5C;      // 5C
};

bool NiPSysModifier_IsEqual(BSPSysInheritVelocityModifier* modifier, BSPSysInheritVelocityModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysInheritVelocityModifier) and RTTI. Equal
// when the modifier base is equal and the two vectors and four factors match.
bool IsEqual(BSPSysInheritVelocityModifier* modifier, BSPSysInheritVelocityModifier* apObject)
{
    bool equal = NiPSysModifier_IsEqual(modifier, apObject);
    if (equal) {
        equal &= SamePoint(modifier->value38, apObject->value38);
        equal &= SamePoint(modifier->value44, apObject->value44);
        equal &= modifier->value50 == apObject->value50;
        equal &= modifier->value54 == apObject->value54;
        equal &= modifier->value58 == apObject->value58;
        equal &= modifier->value5C == apObject->value5C;
    }
    return equal;
}
}   // namespace ns_BSPSysInheritVelocityModifier_IsEqual

// @f4 0x141c5cbb0  gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier.cpp:45
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiPSysData;

// A rotation (three rows padded to four floats), a translation and a uniform scale.
class NiTransform
{
public:
    float rotate[3][4];   // 0x00
    NiPoint3 translate;   // 0x30
    float scale;          // 0x3c
};

// The part of NiAVObject this function reads: the world transform.
class NiAVObject
{
public:
    char unknown_0000[0x70];
    NiTransform world;   // 0x70
};



// Tracks the emitter's velocity: how far it moved since the previous update, over the time that passed. The first
// update (no previous time yet) only records the position.
// src: PC_PDB_2019 0x141c5cbb0
bool BSPSysInheritVelocityModifier::Update(float afTime, NiPSysData*, NiPoint3*, NiPoint3*, NiColorA*)
{
    if (pEmitter && fPreviousUpdateTime != afTime)
    {
        if (fPreviousUpdateTime != FLT_MAX)
        {
            NiPoint3 kMoved = pEmitter->world.translate - PreviousPosition;
            float fInverseElapsed = 1.0f / (afTime - fPreviousUpdateTime);
            CurrentVelocity = kMoved * fInverseElapsed;
        }
        PreviousPosition = pEmitter->world.translate;
        fPreviousUpdateTime = afTime;
    }
    return true;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x142af2490  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSPSysInheritVelocityModifier;

void init_ISQRT_ADDITIVE_CONSTANT_BSPSysInheritVelocityModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSPSysInheritVelocityModifier = result;
}

// @f4 0x142af24b0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSPSysInheritVelocityModifier;

void init_ISQRT_FACTOR_BSPSysInheritVelocityModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSPSysInheritVelocityModifier = result;
}
