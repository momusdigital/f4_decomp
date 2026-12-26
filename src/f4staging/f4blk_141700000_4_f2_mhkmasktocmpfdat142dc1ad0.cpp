// src/f4staging/f4blk_141700000_4_f2_mhkmasktocmpfdat142dc1ad0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dc1ad0
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int DAT_142dc1ad0[16*4]; }

// @f4 0x141704940
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141704940 {
#define HK_MASKTOCMP_F DAT_142dc1ad0


// src: PC_PDB_2019 0x141704940


class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiQuaternion {
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z) : m_fW(w), m_fX(x), m_fY(y), m_fZ(z) {}
    void ToRotation(NiMatrix3& kRot) const;
    void Normalize()
    {
        float fLength = m_fW * m_fW;
        fLength += m_fX * m_fX;
        fLength += m_fY * m_fY;
        fLength += m_fZ * m_fZ;
        float fInvLength = 1.0f / sqrtf(fLength);
        m_fW *= fInvLength;
        m_fX *= fInvLength;
        m_fY *= fInvLength;
        m_fZ *= fInvLength;
    }
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiAVObject {
public:
    char pad0[0x30];
    NiTransform m_kLocal;
    char pad70[0x108 - 0x70];
    unsigned __int64 m_uFlags;
    bool GetFlag16() const { return ((m_uFlags >> 16) & 1) != 0; }
    bool GetFlag17() const { return ((m_uFlags >> 17) & 1) != 0; }
    bool GetFlag18() const { return ((m_uFlags >> 18) & 1) != 0; }
    bool GetFlag19() const { return ((m_uFlags >> 19) & 1) != 0; }
};

class BSFlattenedBoneTree : public NiAVObject {
public:
    struct BoneData {
        NiTransform kLocal;
        NiTransform kWorld;
        char pad80[0x88 - 0x80];
        NiAVObject* pNode;
        char pad90[0xa0 - 0x90];
    };
    char pad110[0x148 - 0x110];
    BoneData* pBones;
};

extern NiTransform DAT_145c08db0;

class BSFlattenedBoneRef {
public:
    NiTransform& GetLocalTransform() const
    {
        NiTransform* pResult = &DAT_145c08db0;
        if (pTree) {
            if (iIndex >= 0) {
                BSFlattenedBoneTree::BoneData& rBone = pTree->pBones[iIndex];
                if (rBone.pNode)
                    pResult = &rBone.pNode->m_kLocal;
                else
                    pResult = &rBone.kLocal;
            }
            else
                pResult = &pTree->m_kLocal;
        }
        return *pResult;
    }
    BSFlattenedBoneTree* pTree;
    int iIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((const T*)this->data)[i]; }
};

extern bool DAT_14382e0a0;

class BShkbUtils {
public:
    static void SyncSceneGraphs(const hkQsTransformf* apSourceTransformsA, const BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>& arBoneMappingA, int aiNumBones, const BSFixedString& arProjectName);
};

void BShkbUtils::SyncSceneGraphs(const hkQsTransformf* apSourceTransformsA, const BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>& arBoneMappingA, int aiNumBones, const BSFixedString& arProjectName)
{
    if (aiNumBones < 0 || aiNumBones > (int)arBoneMappingA.GetSize())
        aiNumBones = arBoneMappingA.GetSize();
    for (int i = 0; i < aiNumBones; ++i, ++apSourceTransformsA) {
        if (arBoneMappingA[i].pTree) {
            NiTransform& kTransform = arBoneMappingA[i].GetLocalTransform();
            const hkQsTransformf& kSource = *apSourceTransformsA;
            NiQuaternion niq;
            niq.m_fX = kSource.m_rotation.m_vec(0);
            niq.m_fW = kSource.m_rotation.m_vec(3);
            niq.m_fY = kSource.m_rotation.m_vec(1);
            niq.m_fZ = kSource.m_rotation.m_vec(2);
            niq.Normalize();
            niq.ToRotation(kTransform.m_Rotate);
            if (!DAT_14382e0a0 && (arBoneMappingA[i].pTree->GetFlag16() || arBoneMappingA[i].pTree->GetFlag17() || arBoneMappingA[i].pTree->GetFlag18())) {
                float fX = kSource.m_translation.getComponent(0).getReal();
                float fY = kSource.m_translation.getComponent(1).getReal();
                float fZ = kSource.m_translation.getComponent(2).getReal();
                kTransform.m_Translate.x = arBoneMappingA[i].pTree->GetFlag16() ? kTransform.m_Translate.x : fX;
                kTransform.m_Translate.y = arBoneMappingA[i].pTree->GetFlag17() ? kTransform.m_Translate.y : fY;
                kTransform.m_Translate.z = arBoneMappingA[i].pTree->GetFlag18() ? kTransform.m_Translate.z : fZ;
            } else {
                kTransform.m_Translate.x = kSource.m_translation.getComponent(0).getReal();
                kTransform.m_Translate.y = kSource.m_translation.getComponent(1).getReal();
                kTransform.m_Translate.z = kSource.m_translation.getComponent(2).getReal();
            }
            if (DAT_14382e0a0 || !arBoneMappingA[i].pTree->GetFlag19())
                kTransform.m_fScale = kSource.m_scale(0);
        }
    }
}
}   // namespace f4m_141704940
#pragma pop_macro("HK_MASKTOCMP_F")
