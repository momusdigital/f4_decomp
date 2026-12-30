// Functions of bspathfinding/MovementPathManagerAgentAvoidBox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <intrin.h>
#include <DirectXMath.h>
#include "NiAVObject.h"

// @f4 0x14254d4d0  bspathfinding/MovementPathManagerAgentAvoidBox.cpp:460
namespace ns_IsClosedDoorOnPath_ValidateDoorBetweenPoints {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    explicit NiPoint3A(DirectX::FXMVECTOR aValue) { _mm_store_ps(&x, aValue); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};

class BSPathingDoor;
class BSNavmesh;
template <class Key, class Value> class BSTScrapHashMap;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// Slot names from the Pathing vtable in the symbol map; unnamed slots are placeholders.
class BSPathing
{
public:
    virtual ~BSPathing();
    virtual void UnknownVirtual08();
    virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& arNavmeshes);
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual unsigned int GetSelectedDebugRef() const;
    virtual bool GetPathingDoorFromCollision(NiAVObject* apObject, BSTSmartPointer<BSPathingDoor>& aspDoor);
    virtual bool GetPathingDoorRefrAngle(const BSTSmartPointer<BSPathingDoor>& aspDoor, NiPoint3A& arAngle);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;            // BSPathing::pInstanceS
extern const float DEG_90_MovementPathManagerAgentAvoidBox;           // DEG_90
extern const float fValidDoorAngleRangeC;           // fValidDoorAngleRangeC
extern const DirectX::XMVECTORF32 DirectX_g_XMInfinity;  // DirectX::g_XMInfinity

namespace MovementUtils
{
void ComputeDirectionFromEulerAngles(const NiPoint3& arAngles, NiPoint3& arDirection);
}

// Arc cosine clamped to [-1, 1].
inline float NiACos(float fValue)
{
    if (fValue > -1.0f)
    {
        if (fValue < 1.0f)
            return acosf(fValue);
        return 0.0f;
    }
    return 3.1415927f;
}

// Unit vector, or zero when the length is zero or infinite (helper name is a guess).
inline DirectX::XMVECTOR SafeNormalize3(DirectX::FXMVECTOR aVector)
{
    using namespace DirectX;
    XMVECTOR length = XMVectorSqrt(XMVector3Dot(aVector, aVector));
    XMVECTOR result = XMVectorAndInt(XMVectorDivide(aVector, length), XMVectorNotEqual(XMVectorZero(), length));
    return XMVectorAndInt(result, XMVectorNotEqual(length, DirectX_g_XMInfinity));
}

namespace
{
struct IsClosedDoorOnPath
{
    static bool ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>& aspDoor, const NiPoint3A& aPreviousNodeLoc, const NiPoint3A& aNextNodeLoc);
};

// src: PC_PDB_2019 0x14254d4d0
bool IsClosedDoorOnPath::ValidateDoorBetweenPoints(const BSTSmartPointer<BSPathingDoor>& aspDoor, const NiPoint3A& aPreviousNodeLoc, const NiPoint3A& aNextNodeLoc)
{
    using namespace DirectX;
    bool bValid = false;
    NiPoint3A doorAngle;
    if (aspDoor.pPtr && BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetPathingDoorRefrAngle(aspDoor, doorAngle))
    {
        NiPoint3A doorDirection;
        MovementUtils::ComputeDirectionFromEulerAngles(doorAngle, doorDirection);
        XMVECTOR cosAngle = XMVector3Dot(NiPoint3A(SafeNormalize3(XMVectorSubtract(aNextNodeLoc, aPreviousNodeLoc))), NiPoint3A(SafeNormalize3(doorDirection)));
        if (fabsf(NiACos(XMVectorGetX(cosAngle)) - DEG_90_MovementPathManagerAgentAvoidBox) > fValidDoorAngleRangeC)
            bValid = true;
    }
    return bValid;
}
}
}   // namespace ns_IsClosedDoorOnPath_ValidateDoorBetweenPoints
