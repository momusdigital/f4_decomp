// Functions of Havok/cloth/cloth/classes/reflections/hclUpdateAllVertexFramesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "shared/NameString.h"
#include "shared/hclOperator.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e040e0  Havok/cloth/cloth/classes/reflections/hclUpdateAllVertexFramesOperatorReflection.cpp:77
namespace ns_finishLoadedObjecthclUpdateAllVertexFramesOperator {
// finishLoadedObjecthclUpdateAllVertexFramesOperator: finishes a loaded hclUpdateAllVertexFramesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 12; }
    virtual ~hclUpdateAllVertexFramesOperator();
};

void finishLoadedObjecthclUpdateAllVertexFramesOperator(void* p, int finishing)
{
    ::new (p) hclUpdateAllVertexFramesOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclUpdateAllVertexFramesOperator

// @f4 0x141e04130  Havok/cloth/cloth/classes/reflections/hclUpdateAllVertexFramesOperatorReflection.cpp:87
namespace ns_getVtablehclUpdateAllVertexFramesOperator {
// getVtablehclUpdateAllVertexFramesOperator: returns the vtable of hclUpdateAllVertexFramesOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclUpdateAllVertexFramesOperator();
};

const void* getVtablehclUpdateAllVertexFramesOperator()
{
    uint64_t u[18];
    hclUpdateAllVertexFramesOperator* object = ::new (u) hclUpdateAllVertexFramesOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclUpdateAllVertexFramesOperator

// @f4 0x141e041a0  Havok/cloth/cloth/operator/updatevertexframes/hclUpdateAllVertexFramesOperator.h:34
namespace ns_hclUpdateAllVertexFramesOperator_dtor {
// src: PC_PDB_2019 0x141e041a0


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


class hclOperator : public hkReferencedObject {
public:
    virtual ~hclOperator() {}
    hkStringPtr m_name;                   // +0x10
    uint64_t unk18;                       // +0x18
};

class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    virtual ~hclUpdateAllVertexFramesOperator();
    hkPodArray<uint16_t> m_unk20;         // +0x20
    hkPodArray<uint8_t> m_unk30;          // +0x30
    hkPodArray<uint16_t> m_unk40;         // +0x40
    hkPodArray<uint32_t> m_unk50;         // +0x50
    hkPodArray<uint32_t> m_unk60;         // +0x60
    hkPodArray<uint32_t> m_unk70;         // +0x70
};

hclUpdateAllVertexFramesOperator::~hclUpdateAllVertexFramesOperator() {
}
}   // namespace ns_hclUpdateAllVertexFramesOperator_dtor
