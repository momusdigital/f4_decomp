// Functions of bsmain/BSMultiBoundCapsule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x141cfd260  bsmain/BSMultiBoundCapsule.cpp:124
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSMultiBoundCapsule@@); compared fields from this function
class BSMultiBoundCapsule {
public:
    virtual ~BSMultiBoundCapsule();

    uint32_t m_uiRefCount;
    uint32_t unkC;
    uint32_t kCullResult;
    uint32_t unk14;
    NiPoint3 pointA;  // 18
    NiPoint3 pointB;  // 24
    float radius;  // 30
};

bool BSMultiBoundShape_IsEqual(BSMultiBoundCapsule* bound, BSMultiBoundCapsule* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSMultiBoundCapsule) and RTTI. Equal when the base part is
// equal and the bound's geometry matches.
bool IsEqual(BSMultiBoundCapsule* bound, BSMultiBoundCapsule* apObject)
{
    bool equal = BSMultiBoundShape_IsEqual(bound, apObject);
    if (equal) {
        equal = SamePoint(bound->pointA, apObject->pointA);
        equal &= SamePoint(bound->pointB, apObject->pointB);
        equal &= bound->radius == apObject->radius;
    }
    return equal;
}
