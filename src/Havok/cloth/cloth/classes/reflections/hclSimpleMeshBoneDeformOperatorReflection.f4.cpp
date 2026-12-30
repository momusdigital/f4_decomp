// Functions of Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"
#include "havok_base.h"

// @f4 0x141e00d40  Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection.cpp:120
namespace ns_finishLoadedObjecthclSimpleMeshBoneDeformOperator {
// finishLoadedObjecthclSimpleMeshBoneDeformOperator: finishes a loaded hclSimpleMeshBoneDeformOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 17; }
    virtual ~hclSimpleMeshBoneDeformOperator();
};

void finishLoadedObjecthclSimpleMeshBoneDeformOperator(void* p, int finishing)
{
    ::new (p) hclSimpleMeshBoneDeformOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclSimpleMeshBoneDeformOperator

// @f4 0x141e00d90  Havok/cloth/cloth/classes/reflections/hclSimpleMeshBoneDeformOperatorReflection.cpp:130
namespace ns_getVtablehclSimpleMeshBoneDeformOperator {
// getVtablehclSimpleMeshBoneDeformOperator: returns the vtable of hclSimpleMeshBoneDeformOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclSimpleMeshBoneDeformOperator : public hclOperator {
public:
    hclSimpleMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSimpleMeshBoneDeformOperator();
};

const void* getVtablehclSimpleMeshBoneDeformOperator()
{
    uint64_t u[10];
    hclSimpleMeshBoneDeformOperator* object = ::new (u) hclSimpleMeshBoneDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclSimpleMeshBoneDeformOperator

// @f4 0x141e00ea0  Havok/cloth/cloth/operator/meshbonedeform/hclSimpleMeshBoneDeformOperator.h:35
namespace ns_hclSimpleMeshBoneDeformOperator_dtor {
// Reference: saved FNV hkxsparselyanimatedenumclass.cpp array teardown; target allocator helper adapted from task-0828.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,int);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count,capacity;void Clear(hkMemoryAllocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
// src: target vtable sequence hclObjectSpaceSkinOperator -> hclOperator -> hkBaseObject.
struct BaseMember {void* field0;void hkStringPtr_dtor();};
struct hclOperator:hkBaseObject {void* field8;BaseMember member;void* field18;virtual ~hclOperator(){member.hkStringPtr_dtor();}};
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28,field30,field38;};
// src: original RTTI vtable symbols hclSimpleMeshBoneDeformOperator, hclOperator, hkBaseObject.
struct hclSimpleMeshBoneDeformOperator:hclOperator {void* field20;Array<int> indices;Array<Entry> entries;virtual ~hclSimpleMeshBoneDeformOperator();};
hclSimpleMeshBoneDeformOperator::~hclSimpleMeshBoneDeformOperator(){entries.Clear(hkContainerHeapAllocator_s_alloc);indices.Clear(hkContainerHeapAllocator_s_alloc);}
}   // namespace ns_hclSimpleMeshBoneDeformOperator_dtor
