#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiRefObject.h"
#include <math.h>
#include "NiTransform.h"
#include "NiPointer.h"

// src: PC_PDB_2019 0x1401e0850, inline transpose product.
// Q14: Cache Y and Z and name each row's Y product. Finish all three
// dot products before storing, since the input and output can alias.
inline void NiMatrix3::MultiplyTranspose(const NiPoint3& kPt, NiPoint3& kResult) const
{
    float fY = kPt.y;
    float fZ = kPt.z;
    float productX = fY * m_pEntry[0].v.y;
    float fRX = kPt.x * m_pEntry[0].v.x + productX + fZ * m_pEntry[0].v.z;
    float productY = fY * m_pEntry[1].v.y;
    float fRY = kPt.x * m_pEntry[1].v.x + productY + fZ * m_pEntry[1].v.z;
    float productZ = fY * m_pEntry[2].v.y;
    float fRZ = kPt.x * m_pEntry[2].v.x + productZ + fZ * m_pEntry[2].v.z;
    kResult.x = fRX;
    kResult.y = fRY;
    kResult.z = fRZ;
}

template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (NiNode, partial layout)
class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
    NiAVObject* GetAt(unsigned int index) const
    {
        if (m_kChildren.m_usSize <= index)
            return nullptr;
        return m_kChildren.m_pBase[index];
    }
};

static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "world transform");
static_assert(offsetof(NiAVObject, m_kWorldBound) == 0xb0, "world bounds");
static_assert(offsetof(NiNode, m_kChildren) == 0x120, "children");
static_assert(offsetof(NiAVObject, m_kWorld) + offsetof(NiTransform, m_Translate) == 0xa0, "world translation");
static_assert(offsetof(NiNode, m_kChildren) + offsetof(NiTArray<NiPointer<NiAVObject> >, m_pBase) == 0x128, "child base");
static_assert(offsetof(NiNode, m_kChildren) + offsetof(NiTArray<NiPointer<NiAVObject> >, m_usSize) == 0x132, "child count");

extern unsigned short EyeTrackingState[];
extern NiPoint3 WorldSaccadeTargets[];
extern bool EyeTrackingService_bLookAtCamera;
extern NiPointer<NiNode> Main_spWorldRoot;

namespace
{
// src: PC_PDB_2019 0x1409be500
void GetNormalizedEyeToTargetInEyeSpace(const NiPointer<NiAVObject>* apTargets,
                                        const NiPoint3* apEyeTranslations,
                                        const NiMatrix3** apEyeParentWorldMatrices,
                                        unsigned int uiNumTargets,
                                        NiPoint3* apNormalized)
{
    for (unsigned int i = 0; i < uiNumTargets; i++)
    {
        NiPoint3& kNorm = apNormalized[i];
        const NiPoint3& kSaccadeTarget = WorldSaccadeTargets[i];
        if ((static_cast<unsigned char>(EyeTrackingState[i]) & 0xF0) == 0x10 ||
            kSaccadeTarget == NiPoint3::ZERO)
        {
            const NiAVObject* pTarget = apTargets[i];
            if (pTarget)
            {
                kNorm = pTarget->m_kWorldBound.m_kCenter;
            }
            else if (EyeTrackingService_bLookAtCamera)
            {
                kNorm = Main_spWorldRoot->GetAt(0)->m_kWorld.m_Translate;
            }
            else
            {
                kNorm = NiPoint3::ZERO;
            }
        }
        else
        {
            // Q14: Copy the three coordinates individually.
            kNorm.x = kSaccadeTarget.x;
            kNorm.y = kSaccadeTarget.y;
            kNorm.z = kSaccadeTarget.z;
        }
        // Q14: Test the indexed point and subtract through its named reference.
        if (apNormalized[i] != NiPoint3::ZERO)
        {
            kNorm.x -= apEyeTranslations[i].x;
            kNorm.y -= apEyeTranslations[i].y;
            kNorm.z -= apEyeTranslations[i].z;
        }
        kNorm.Unitize();
        apEyeParentWorldMatrices[i]->MultiplyTranspose(kNorm, kNorm);
    }
}
}
