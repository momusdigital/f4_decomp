// Functions of Havok/common/scenedata/classes/reflections/hkxMeshSectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkxVertexBuffer.h"
#include "types/hkxIndexBuffer.h"
#include "types/hkxVertexAnimation.h"

// @f4 0x141a86aa0
namespace ns_hkxMeshSection_dtor {
extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}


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

template <class T>
struct hkObjectArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjectArray() {
        T* p = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            p[i].~T();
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

class hkxMaterial : public hkReferencedObject {};

struct hkMeshBoneIndexMapping {
    hkPodArray<int16_t> m_mapping;
};

// src: PC_PDB_2019 0x141a86aa0
class __declspec(novtable) hkxMeshSection : public hkReferencedObject {
public:
    virtual ~hkxMeshSection();

    hkRefPtr<hkxVertexBuffer> m_vertexBuffer;
    hkObjectArray<hkRefPtr<hkxIndexBuffer> > m_indexBuffers;
    hkRefPtr<hkxMaterial> m_material;
    hkObjectArray<hkRefPtr<hkReferencedObject> > m_userChannels;
    hkObjectArray<hkRefPtr<hkxVertexAnimation> > m_vertexAnimations;
    hkPodArray<float> m_linearKeyFrameHints;
    hkObjectArray<hkMeshBoneIndexMapping> m_boneMatrixMap;
};

// src: PC_PDB_2019 0x141a86aa0
hkxMeshSection::~hkxMeshSection() {
}
}   // namespace ns_hkxMeshSection_dtor
