// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14163fd10  bscore/BSTArray.inl:1313
extern const hkVector4 xmm_00000000000000003f80000000000000;

namespace BShkbUtils {

// A Havok vector kept as raw bytes, so a saved struct needs no 16-byte alignment.
struct SavedHavokVectorData {
    void Set(const hkVector4& vector) { memcpy_s(VectorData, sizeof(VectorData), &vector, sizeof(vector)); }

    char VectorData[16];
};

// A Havok quaternion kept as raw bytes.
struct SavedHavokQuaternionData {
    void Set(const hkQuaternion& quaternion) { memcpy_s(QuaternionData, sizeof(QuaternionData), &quaternion, sizeof(quaternion)); }

    char QuaternionData[16];
};

// A Havok transform kept as raw bytes.
struct SavedHavokQsTransformData {
    void Set(const hkQsTransform& transform) { memcpy_s(TransformData, sizeof(TransformData), &transform, sizeof(transform)); }

    char TransformData[48];
};

// One bone of a saved look-at modifier.
struct SavedLookAtModifierBoneData {
    SavedLookAtModifierBoneData()
    {
        hkVector4 fwdAxis = xmm_00000000000000003f80000000000000;
        fCurrentGain = 0.0f;
        fDefaultOffsetFwd = 0.0f;
        fDefaultOffsetVert = 0.0f;
        fCustomOffsetFwd = 0.0f;
        fCustomOffsetVert = 0.0f;
        fCurrentOffsetFwd = 0.0f;
        fCurrentOffsetVert = 0.0f;
        CurrentFwdAxisLS.Set(fwdAxis);
        hkQuaternion rotation;
        rotation.setIdentity();
        CurrentRotMS.Set(rotation);
        hkQsTransform customMS;
        customMS.setIdentity();
        CustomRefTransformMS.Set(customMS);
        hkQsTransform customLS;
        customLS.setIdentity();
        CustomRefTransformLS.Set(customLS);
        hkQsTransform currentMS;
        currentMS.setIdentity();
        CurrentRefTransformMS.Set(currentMS);
        hkQsTransform currentLS;
        currentLS.setIdentity();
        CurrentRefTransformLS.Set(currentLS);
    }

    SavedHavokVectorData CurrentFwdAxisLS;           // 0x00
    SavedHavokQuaternionData CurrentRotMS;           // 0x10
    float fCurrentGain;                              // 0x20
    float fDefaultOffsetFwd;                         // 0x24
    float fDefaultOffsetVert;                        // 0x28
    SavedHavokQsTransformData CustomRefTransformMS;  // 0x2c
    SavedHavokQsTransformData CustomRefTransformLS;  // 0x5c
    float fCustomOffsetFwd;                          // 0x8c
    float fCustomOffsetVert;                         // 0x90
    SavedHavokQsTransformData CurrentRefTransformMS; // 0x94
    SavedHavokQsTransformData CurrentRefTransformLS; // 0xc4
    float fCurrentOffsetFwd;                         // 0xf4
    float fCurrentOffsetVert;                        // 0xf8
};

}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
};

// src: PC_PDB_2019 0x14163fd10
template <>
void BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BShkbUtils::SavedLookAtModifierBoneData* item = static_cast<BShkbUtils::SavedLookAtModifierBoneData*>(QBuffer()) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++item)
        new (item) BShkbUtils::SavedLookAtModifierBoneData;
}
