// src: PC_PDB_2019 0x141ee0ed0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbHandle.h"


struct hkbHandIkControlData {
    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkbHandle* m_targetHandle;
    float m_transformOnFraction;
    float m_normalOnFraction;
    float m_fadeInDuration;
    float m_fadeOutDuration;
    float m_extrapolationTimeStep;
    float m_handleChangeSpeed;
    int8_t m_handleChangeMode;
    hkBool m_fixUp;
};

struct hkbHandIkControlsModifier {
    struct Hand {
        hkbHandIkControlData m_controlData;
        int m_handIndex;
        hkBool m_enable;
    };
};

typedef hkbHandIkControlsModifier::Hand HandElem;

template <>
class hkArrayBase<HandElem> {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };
    HandElem* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline static void __cdecl copy(HandElem* dst, const HandElem* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    hkArrayBase<HandElem>& copyFromArray(
        hkMemoryAllocator& alloc,
        const hkArrayBase<HandElem>& a,
        hkTrait::TypeIsClass);
};

hkArrayBase<HandElem>& hkArrayBase<HandElem>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<HandElem>& a,
    hkTrait::TypeIsClass) {
    int oldSize = m_size;
    int newSize = a.m_size;
    int copiedSize = newSize > oldSize ? oldSize : newSize;
    int cap = m_capacityAndFlags & CAPACITY_MASK;
    if (cap < newSize) {
        int cap2 = 2 * cap;
        int newCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, newCap, sizeof(HandElem));
    }
    hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTrait::TypeIsClass());
    copy(m_data, a.m_data, copiedSize);
    hkArrayUtil::constructWithArray(
        m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize, hkTrait::TypeIsClass());
    m_size = newSize;
    return *this;
}
