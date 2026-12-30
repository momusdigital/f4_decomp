// Functions of game/ai/combat/BeamProjectile in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"

// @f4 0x140fa5a80  game/ai/combat/BeamProjectile.cpp:184
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// ScaleBeamUtil::ScaleYRotation: scales the local Y axis of a beam geometry's rotation by afScale (the beam's length over
// the length its mesh was built for). The axis is unitised first; a degenerate axis (UnitizeGetLength returns 0) is
// rebuilt as Z x X from the other two rows so the mesh keeps its orientation. The scaled axis goes back into row 1 with a
// zero fourth component, the matrix is assigned to the object member by member and its world data is updated.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiRTTI;
class NiStream;
struct NiCloningProcess;
struct NiUpdateData;
class NiNode;
class NiCollisionObject;

namespace
{
    // The engine's NiMatrix3::operator= (0x140042ab0), inlined: row by row, float by float.
    // Q14: written as loops over the entries. Twelve plain statements compile to the same copies but let the
    // compiler pull row 1's zero fourth component ahead and push its three scaled components behind row 2.
    void AssignRows(NiMatrix3& kDest, const NiMatrix3& kSrc)
    {
        for (unsigned int uiRow = 0; uiRow < 3; ++uiRow)
        {
            for (unsigned int ui = 0; ui < 4; ++ui)
                kDest.m_pEntry[uiRow].m_pt[ui] = kSrc.m_pEntry[uiRow].m_pt[ui];
        }
    }
}

namespace ScaleBeamUtil
{
// src: PC_PDB_2019 0x140fa5a80
void ScaleYRotation(NiAVObject& arGeometry, float afScale)
{
    // Q14: the copy is taken through a reference to the transform; taken straight from the object it leaves the tail
    // call's vtable load behind the member stores.
    const NiTransform& kLocal = arGeometry.m_kLocal;
    NiMatrix3 localRot = kLocal.m_Rotate;

    // Q14: the three rows are built with the three-float constructor from the entries named one by one (a helper
    // returning the row, or the engine's copy constructor in between, pairs the cross product's products differently).
    NiPoint3 kY(localRot.m_pEntry[1].v.x, localRot.m_pEntry[1].v.y, localRot.m_pEntry[1].v.z);
    if (kY.UnitizeGetLength() == 0.0f)
    {
        NiPoint3 kX(kLocal.m_Rotate.m_pEntry[0].v.x, kLocal.m_Rotate.m_pEntry[0].v.y, kLocal.m_Rotate.m_pEntry[0].v.z);
        NiPoint3 kZ(kLocal.m_Rotate.m_pEntry[2].v.x, kLocal.m_Rotate.m_pEntry[2].v.y, kLocal.m_Rotate.m_pEntry[2].v.z);
        kY = kZ.Cross(kX);
    }
    kY *= afScale;

    localRot.m_pEntry[1].v.x = kY.x;
    localRot.m_pEntry[1].v.y = kY.y;
    localRot.m_pEntry[1].v.z = kY.z;
    localRot.m_pEntry[1].v.w = 0.0f;

    AssignRows(arGeometry.m_kLocal.m_Rotate, localRot);
    arGeometry.UpdateWorldData(0);
}
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
