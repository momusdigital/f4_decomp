// Functions of Havok/animation/animation/mapper/hkaSkeletonMapperData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141988900  Havok/animation/animation/mapper/hkaSkeletonMapperData.cpp:32
namespace ns_hkaSkeletonMapperData_dtor {
// src: PC_PDB_2019 0x141988900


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

struct Elem64 {
    uint8_t b[64];
};

struct Elem112 {
    uint8_t b[112];
};

class hkaSkeletonMapperData {
public:
    ~hkaSkeletonMapperData();
    hkRefPtr<hkReferencedObject> m_unk00; // +0x00
    hkRefPtr<hkReferencedObject> m_unk08; // +0x08
    hkPodArray<uint16_t> m_unk10;         // +0x10
    hkPodArray<uint64_t> m_unk20;         // +0x20
    hkPodArray<uint64_t> m_unk30;         // +0x30
    hkPodArray<Elem64> m_unk40;           // +0x40
    hkPodArray<Elem112> m_unk50;          // +0x50
    hkPodArray<uint16_t> m_unk60;         // +0x60
};

hkaSkeletonMapperData::~hkaSkeletonMapperData() {
}
}   // namespace ns_hkaSkeletonMapperData_dtor
