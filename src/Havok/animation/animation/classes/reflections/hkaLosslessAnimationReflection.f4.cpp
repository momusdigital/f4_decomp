// Functions of Havok/animation/animation/classes/reflections/hkaLosslessAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include "types/hkaAnimation.h"

// @f4 0x141e133e0
namespace ns_hkaLosslessCompressedAnimation_dtor {

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct hkVec16 {
    uint8_t unk00[0x10];
};


class hkaLosslessCompressedAnimation : public hkaAnimation {
public:
    hkPodArray<float> m_scalarValues;
    hkPodArray<uint32_t> m_scalarOffsets;
    hkPodArray<uint64_t> m_vecValues;
    hkPodArray<hkVec16> m_dynamicQuats;
    hkPodArray<hkVec16> m_staticQuats;
    hkPodArray<uint16_t> m_quatTypes;
    hkPodArray<float> m_dynamicFloats;
    hkPodArray<uint32_t> m_floatOffsets;
    hkPodArray<uint64_t> m_floatTracks;
    hkPodArray<float> m_staticFloats;
};

// src: PC_PDB_2019 0x141e133e0
template <class T>
void instantiateDestructor(T* p) {
    p->T::~T();
}
template void instantiateDestructor<hkaLosslessCompressedAnimation>(hkaLosslessCompressedAnimation*);
}   // namespace ns_hkaLosslessCompressedAnimation_dtor
