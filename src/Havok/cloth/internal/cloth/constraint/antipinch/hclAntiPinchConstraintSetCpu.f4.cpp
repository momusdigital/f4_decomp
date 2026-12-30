// Functions of Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141f78390  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:27
class hclSimClothInstance;


class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    struct PerParticle {
        int m_particleIndex;
        int m_referenceVertex;
    };
    hkArray<PerParticle> m_perParticleData;
    float m_toAnimPeriod;
    float m_toSimPeriod;
    float m_toSimMaxDistance;
    int m_referenceMeshBufferIdx;
};

class hclAntiPinchConstraintInstanceData : public hkReferencedObject {
public:
    enum State { STATE_SIMULATED = 0, STATE_ANIMATED = 1 };

    hclAntiPinchConstraintInstanceData(const hclSimClothInstance *simClothInstance, const hclAntiPinchConstraintSet *owner);

    hkArray<float> m_maxDistance;
    hkArray<float> m_particleTimes;
    hkArray<hkEnum<State, hkUint8> > m_particleStates;
    const hclAntiPinchConstraintSet *m_owner;
};

// src: PC_PDB_2019 0x141f78390
hclAntiPinchConstraintInstanceData::hclAntiPinchConstraintInstanceData(const hclSimClothInstance *simClothInstance, const hclAntiPinchConstraintSet *owner)
    : m_owner(owner) {
    const int numParticles = owner->m_perParticleData.getSize();
    m_maxDistance.setSize(numParticles, 3.40282e+38f);
    m_particleTimes.setSize(numParticles, 0.0f);
    m_particleStates.setSize(numParticles, STATE_SIMULATED);
}

// @f4 0x141f785f0  Havok/cloth/internal/cloth/constraint/antipinch/hclAntiPinchConstraintSetCpu.cpp:73
namespace ns_hclAntiPinchConstraintSet_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<class T> struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if (capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hclConstraintSet_dtor(hclConstraintSet* set);


template<class T> struct hkOwnedArray : hkArray<T> {
    __forceinline ~hkOwnedArray() {
        this->clearAndDeallocate();
    }
};

class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    __forceinline virtual ~hclAntiPinchConstraintSet() {}

    void hclAntiPinchConstraintSet_dtor();

    hkOwnedArray<uint32_t> pairs;
};

// Destroys the constraint set's members, then the base.
void hclAntiPinchConstraintSet::hclAntiPinchConstraintSet_dtor() {
    this->hclAntiPinchConstraintSet::~hclAntiPinchConstraintSet();
}
}   // namespace ns_hclAntiPinchConstraintSet_dtor
