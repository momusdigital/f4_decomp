// Functions of bshavok/hknpFixedClosestHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e1a9b0  bshavok/hknpFixedClosestHitCollector.cpp:25
struct hknpCollisionResult {
    struct BodyInfo {
        hkUint32 m_bodyId;
        hkUint16 m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        void* m_shapeUserData;

        __forceinline BodyInfo& operator=(const BodyInfo& o) {
            m_bodyId = o.m_bodyId;
            m_materialId = o.m_materialId;
            m_shapeKey = o.m_shapeKey;
            m_shapeCollisionFilterInfo = o.m_shapeCollisionFilterInfo;
            m_shapeUserData = o.m_shapeUserData;
            return *this;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkUint32 m_pad;
};

namespace hkAlgorithm {
    template <typename T>
    class less {};

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess) {
        if (iSize > 1) {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    __forceinline void quickSort(T* pArr, int iSize) {
        quickSort(pArr, iSize, less<T>());
    }
}

struct hknpCollector {
    hkUint8 m_pad0[0x10];
    hkVector4f m_earlyOut;
    hkArray<hknpCollisionResult> m_hits;
    int m_maxHitIdx;

    void addHit(const hknpCollisionResult& hit);
};

void hknpCollector::addHit(const hknpCollisionResult& hit) {
    if (m_hits.getSize() < m_hits.getCapacity()) {
        m_hits.pushBack(hit);
        return;
    }
    if (m_maxHitIdx == 0x7fffffff) {
        m_maxHitIdx = 0;
        for (int i = 1; i < m_hits.getSize(); ++i) {
            if (m_hits[i].m_fraction > m_hits[m_maxHitIdx].m_fraction) {
                m_maxHitIdx = i;
            }
        }
    }
    if (hit.m_fraction < m_hits[m_maxHitIdx].m_fraction) {
        m_hits[m_maxHitIdx] = hit;
    }
    hkAlgorithm::quickSort(m_hits.begin(), m_hits.getSize());
    m_maxHitIdx = m_hits.getSize() - 1;
    m_earlyOut.setAll(m_hits[m_maxHitIdx].m_fraction);
}
