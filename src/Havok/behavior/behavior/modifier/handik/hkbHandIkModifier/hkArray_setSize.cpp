// src: PC_PDB_2019 0x141ee54e0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkLocalFrame.h"

class hkbCharacter;

class hkbHandle : public hkReferencedObject {
public:
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    short m_animationBoneIndex;

    __forceinline hkbHandle() : m_rigidBody() {}
};

struct hkbHandIkModifier {
    struct InternalHandData {
        hkVector4f m_currentTargetMS;
        hkQuaternionf m_currentTargetRotationMS;
        hkVector4f m_currentTargetHandNormalMS;
        hkbHandle m_localFrameHandle;
        float m_currentPositionOnFraction;
        float m_targetPositionOnFraction;
        float m_currentNormalOnFraction;
        float m_targetNormalOnFraction;
        float m_fadeInDuration;
        float m_fadeOutDuration;
        float m_previousTrackOnFraction;
    };
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

template <>
class hkArray<hkbHandIkModifier::InternalHandData, hkContainerHeapAllocator> : public hkArrayBase<hkbHandIkModifier::InternalHandData> {
public:
    void setSize(int size);
};

void hkArray<hkbHandIkModifier::InternalHandData, hkContainerHeapAllocator>::setSize(int size) {
    hkArrayBase<hkbHandIkModifier::InternalHandData>::_setSize(hkContainerHeapAllocator_s_alloc, size);
}
