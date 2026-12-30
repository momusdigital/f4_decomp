// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include "Actor.h"
#include "types/NiNode.h"
#include "types/NiRTTI.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiPoint4.h"
#include "shared/NiQuaternion.h"

// @f4 0x1402001f0  shared/misc/Workshop.cpp:1531
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Workshop_lambda_711f7a2c_operator_call {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1402001f0 (function name, parameter and captures)
// src: PDB 1.10.155 (class, struct, enum, member, method and parameter names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}


// src: PDB 1.10.155 (base; the size, 0x110)
class TESObjectREFR : public TESForm
{
public:
    const Actor* IsActor() const { return cFormType == 0x41 ? reinterpret_cast<const Actor*>(this) : 0; }

    uint8_t unknown020[0xf0];
};




// src: PDB 1.10.155 (base, the conversion to __m128, the constructor from __m128, the operators; the size, 0x10)
class __declspec(align(16)) NiPoint3A : public NiPoint3 // aligned point, as in the game's 16-byte aligned copies (without alignment 487 vs 484 bytes)
{
public:
    NiPoint3A() {}
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(pt, *this)); }
};


// src: PDB 1.10.155 (member)
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(
            m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
            m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
            m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members and the point product)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const
    {
        return (((m_Rotate * arPoint) * m_fScale) + m_Translate);
    }

    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3c
};

// src: PDB 1.10.155 (base, virtual slots 2 to 4, members; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    NiNode* m_pkParent;          // 28
    NiTransform m_kLocal;        // 30
    NiTransform m_kWorld;        // 70
    uint8_t unknown0b0[0x70];
};



namespace BSConnectPoint
{
    // src: PDB 1.10.155 (base, members, FindParent and its parameters, the name accessor)
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        NiNode* FindParent(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot) const;
        const BSFixedString& QName() const { return Name; }

        BSFixedString ParentName;  // 08
        BSFixedString Name;        // 10
        NiQuaternion Rot;          // 18
        NiPoint3 Pos;              // 28
        float fScale;              // 34
    };
}

// src: PDB 1.10.155 (member and the dereference)
template <class PointeeType, class RefCountPolicy>
class BSTSmartPointer
{
public:
    PointeeType* operator->() const { return pPtr; }

    PointeeType* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

// The workshop power/snap point name strings (src: PDB 1.10.155, FixedStrings' strWorkshopPowerInputString,
// strWorkshopPowerOutputString and strWorkshopSnapPointString): globals the shared map does not name, read through
// their placeholders.
extern const BSFixedString FixedStrings_strWorkshopPowerInputString;
extern const BSFixedString FixedStrings_strWorkshopPowerOutputString;
extern const BSFixedString FixedStrings_strWorkshopSnapPointString;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside SplineUtils::GetSplineSnapPointLocation: its captures in their order and its call operator)
class lambda_711f7a2c204187dfe096886a41265be1
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& snapPoint) const;

    unsigned int& aLinkType;
    NiAVObject*& p3d;
    const TESObjectREFR& arRefr;
    NiPoint3& arSnapLocationWS;
    NiTransform& transf;
};

// src: PDB 1.10.155 0x1402001f0 (the lambda's call operator)
BSContainer::ForEachResult lambda_711f7a2c204187dfe096886a41265be1::operator()(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& snapPoint) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    unsigned int uiWantedType = aLinkType; // Q14: wanted link type, kept for the bytes (the PDB lists no such local; without it 485 vs 484 bytes, 460 differing bytes)
    unsigned int uiLinkType = (snapPoint->Name.pData == FixedStrings_strWorkshopPowerInputString.pData) ? 1 : (snapPoint->Name.pData == FixedStrings_strWorkshopPowerOutputString.pData) ? 2 : 0;
    if ((uiLinkType != 0 || snapPoint->Name.pData == FixedStrings_strWorkshopSnapPointString.pData) && uiLinkType == uiWantedType)
    {
        NiNode* pNode = p3d->IsNode();
        if (arRefr.IsActor() && pNode)
        {
            const char* pcParentName = snapPoint->ParentName.QString(); // Q14: parent-name string, kept for the bytes (the PDB lists no such local; without it 494 vs 484 bytes, 352 differing bytes)
            NiNode* pParent = snapPoint->FindParent(pNode, pcParentName, 0);
            if (pParent)
                arSnapLocationWS = pParent->m_kWorld * snapPoint->Pos;
        }
        else
            arSnapLocationWS = transf * snapPoint->Pos;
        eResult = BSContainer::Stop;
    }
    return eResult;
}
}   // namespace ns_Workshop_lambda_711f7a2c_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
