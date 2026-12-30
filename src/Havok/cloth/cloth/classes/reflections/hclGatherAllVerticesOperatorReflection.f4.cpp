// Functions of Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include "shared/NameString.h"
#include "shared/hclOperator.h"
#include "havok_base.h"

// @f4 0x141dfb840  Havok/cloth/cloth/classes/reflections/hclGatherAllVerticesOperatorReflection.cpp:71
namespace ns_finishLoadedObjecthclGatherAllVerticesOperator {
// finishLoadedObjecthclGatherAllVerticesOperator: finishes a loaded hclGatherAllVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclGatherAllVerticesOperator : public hclOperator {
public:
    hclGatherAllVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 2; }
    virtual ~hclGatherAllVerticesOperator();
};

void finishLoadedObjecthclGatherAllVerticesOperator(void* p, int finishing)
{
    ::new (p) hclGatherAllVerticesOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclGatherAllVerticesOperator

// @f4 0x141dfb900  Havok/cloth/cloth/operator/vertexgather/hclGatherAllVerticesOperator.h:33
namespace ns_hclGatherAllVerticesOperator_dtor {
extern const unsigned char hkBaseObject_vftable[];
extern const unsigned char hclOperator_vftable[];
extern const unsigned char hclGatherAllVerticesOperator_vftable[];
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;
extern "C" void hkStringPtr_dtor(void* name);


// hkArray<short, hkContainerHeapAllocator>  // src: PDB 1.10.155
struct hkArrayShort
{
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArrayShort()
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        int capacity = m_capacityAndFlags;
        m_size = 0;
        if (capacity >= 0)
        {
            hkMemoryAllocator& allocator = *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, 2 * (capacity & 0x3FFFFFFF));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

// hclOperator  // src: PDB 1.10.155
struct hclOperator
{
    const unsigned char* __vftable; // 0x00
    unsigned __int64 reserved;      // 0x08
    char* m_name;                   // 0x10
    unsigned __int64 reserved2;     // 0x18

    __forceinline ~hclOperator()
    {
        __vftable = hclOperator_vftable;
        hkStringPtr_dtor(&m_name);
        __vftable = hkBaseObject_vftable;
    }
};

// hclGatherAllVerticesOperator  // src: PDB 1.10.155
struct hclGatherAllVerticesOperator : hclOperator
{
    hkArrayShort m_vertexInputFromVertexOutput; // 0x20
    unsigned int m_inputBufferIdx;    // 0x30
    unsigned int m_outputBufferIdx;   // 0x34
    unsigned char m_gatherNormals;    // 0x38
    unsigned char m_partialGather;    // 0x39

    __forceinline ~hclGatherAllVerticesOperator()
    {
        __vftable = hclGatherAllVerticesOperator_vftable;
    }
};

// hclGatherAllVerticesOperator::~hclGatherAllVerticesOperator  // src: PDB 1.10.155
void hclGatherAllVerticesOperator_dtor(hclGatherAllVerticesOperator* self)
{
    self->~hclGatherAllVerticesOperator();
}
}   // namespace ns_hclGatherAllVerticesOperator_dtor
