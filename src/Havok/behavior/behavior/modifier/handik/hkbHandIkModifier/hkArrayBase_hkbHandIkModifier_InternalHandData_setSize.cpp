// src: PC_PDB_2019 0x141ee4da0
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

template <>
class hkArrayBase<hkbHandIkModifier::InternalHandData> {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };
    hkbHandIkModifier::InternalHandData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n);
};

void hkArrayBase<hkbHandIkModifier::InternalHandData>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & CAPACITY_MASK;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, sizeof(hkbHandIkModifier::InternalHandData));
    }
    hkArrayUtil::destruct(m_data + n, m_size - n, hkTrait::TypeIsClass());
    hkArrayUtil::construct(m_data + m_size, n - m_size, hkTrait::TypeIsClass());
    m_size = n;
}
