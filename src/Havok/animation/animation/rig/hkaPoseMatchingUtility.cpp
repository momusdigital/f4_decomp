// Functions of Havok/animation/animation/rig/hkaPoseMatchingUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a53b0  Havok/animation/animation/rig/hkaPoseMatchingUtility.cpp:51
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    __m128 m10; // +0x10
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    unsigned short m24; // +0x24
};

struct Object2
{
    __m128 m0; // +0x0
};

Object* hkaPoseMatchingUtility_ctor(Object* apArg1, unsigned short apArg2, unsigned short apArg3, unsigned short apArg4, Object2* apArg5)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    (&apArg1->m20)[0] = apArg2;
    (&apArg1->m8)[0] = 0;
    apArg1->m22 = apArg3;
    (&apArg1->m24)[0] = apArg4;
    (&apArg1->m10)[0] = (&apArg5->m0)[0];
    return apArg1;
}

// @f4 0x1418a5980  Havok/animation/animation/rig/hkaPoseMatchingUtility.cpp:162
namespace ns_hkaPoseMatchingUtility_computeReferenceFrame {
class hkaPoseMatchingUtility {
    char pad_00[0x10];
    hkVector4f m_upAxis;
    hkInt16 m_rootBone;

    void computeOrientation(const hkQsTransformf* pose, hkQuaternionf& qOut) const;
public:
    void computeAlignment(const hkQsTransformf* poseA, const hkQsTransformf* poseB, hkQsTransformf& alignAxisOut, hkQsTransformf& alignFullOut) const;
};

void hkaPoseMatchingUtility::computeAlignment(const hkQsTransformf* animPoseModelSpace, const hkQsTransformf* ragdollPoseWorldSpace, hkQsTransformf& animWorldFromModel, hkQsTransformf& ragdollWorldFromModel) const {
    hkQuaternionf refFrame;
    hkQuaternionf ragdollFrame;
    computeOrientation(animPoseModelSpace, refFrame);
    computeOrientation(ragdollPoseWorldSpace, ragdollFrame);
    ragdollWorldFromModel.setIdentity();
    const hkQsTransformf& rootB = ragdollPoseWorldSpace[m_rootBone];
    const hkQsTransformf& rootA = animPoseModelSpace[m_rootBone];
    ragdollWorldFromModel.m_translation = rootB.m_translation;
    ragdollWorldFromModel.m_rotation.setMulInverse(ragdollFrame, refFrame);
    hkVector4f rotatedA;
    rotatedA._setRotatedDir(ragdollWorldFromModel.m_rotation, rootA.m_translation);
    ragdollWorldFromModel.m_translation.sub(rotatedA);
    animWorldFromModel.setIdentity();
    animWorldFromModel = ragdollWorldFromModel;
    hkQuaternionf qOut;
    hkSimdFloat32 angOut;
    animWorldFromModel.m_rotation.decomposeRestAxis(m_upAxis, qOut, angOut);
    animWorldFromModel.m_rotation.setAxisAngle(m_upAxis, angOut);
}
}   // namespace ns_hkaPoseMatchingUtility_computeReferenceFrame

// @f4 0x1418a5b60  Havok/animation/animation/rig/hkaPoseMatchingUtility.cpp:60
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkaPoseMatchingUtility {
    struct CandidatePoseInfo;
    hkArray<CandidatePoseInfo> m_candidatePoses;
    hkVector4f m_rotationAxis;
    short m_rootBoneIdx, m_otherBoneIdx, m_anotherBoneIdx;
    void computeOrientation(const hkQsTransformf* poseModelSpace, hkQuaternionf& frameOut) const;
};

// src: PC_PDB_2019 0x1418a5b60
void hkaPoseMatchingUtility::computeOrientation(const hkQsTransformf* poseModelSpace, hkQuaternionf& frameOut) const
{
    const hkVector4f& root = poseModelSpace[m_rootBoneIdx].m_translation;
    hkVector4f axis, side, normal;
    axis.setSub(poseModelSpace[m_otherBoneIdx].m_translation, root);
    side = poseModelSpace[m_anotherBoneIdx].m_translation;
    axis.normalize<3>();
    side.sub(root);
    side.normalize<3>();
    normal.setCross(side, axis);
    normal.normalize<3>();
    side.setCross(normal, axis);
    side.normalize<3>();
    hkRotationf r;
    r.setColumn<0>(side);
    normal.setCross(axis, side);
    r.setColumn<1>(normal);
    r.setColumn<2>(axis);
    frameOut.set(r);
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418a6030  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaPoseMatchingUtility_CandidatePoseInfo_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow


struct hkArrayUtilBase {};

struct CandidatePoseInfo
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    CandidatePoseInfo* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hkaPoseMatchingUtility_CandidatePoseInfo_pushBack(EntryArray* array, hkMemoryAllocator& alloc, const CandidatePoseInfo* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, array, 0x20);

    CandidatePoseInfo* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = t->unk00;
        slot->unk10 = t->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkaPoseMatchingUtility_CandidatePoseInfo_pushBack

// @f4 0x1418a60a0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkaPoseMatchingUtility {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct CandidatePoseInfo
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    CandidatePoseInfo* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_hkaPoseMatchingUtility(EntryArray* array, const CandidatePoseInfo* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    CandidatePoseInfo* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = e->unk00;
        slot->unk10 = e->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_hkaPoseMatchingUtility
