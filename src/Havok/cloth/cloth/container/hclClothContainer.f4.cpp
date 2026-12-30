// Functions of Havok/cloth/cloth/container/hclClothContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f80ce0
namespace ns_hclClothContainer_dtor {
// src: PC_PDB_2019 0x141f80ce0


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class __declspec(novtable) hclClothContainer : public hkReferencedObject {
public:
    virtual ~hclClothContainer();
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk10; // +0x10
    hkObjArray<hkRefPtr<hkReferencedObject> > m_unk20; // +0x20
};

hclClothContainer::~hclClothContainer() {
}
}   // namespace ns_hclClothContainer_dtor
