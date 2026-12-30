// Functions of Havok/cloth/cloth/classes/reflections/hclMeshBoneDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfc320  Havok/cloth/cloth/classes/reflections/hclMeshBoneDeformOperatorReflection.cpp:120
namespace ns_finishLoadedObjecthclMeshBoneDeformOperator {
// finishLoadedObjecthclMeshBoneDeformOperator: finishes a loaded hclMeshBoneDeformOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 16; }
    virtual ~hclMeshBoneDeformOperator();
};

void finishLoadedObjecthclMeshBoneDeformOperator(void* p, int finishing)
{
    ::new (p) hclMeshBoneDeformOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclMeshBoneDeformOperator

// @f4 0x141dfc370  Havok/cloth/cloth/classes/reflections/hclMeshBoneDeformOperatorReflection.cpp:130
namespace ns_getVtablehclMeshBoneDeformOperator {
// getVtablehclMeshBoneDeformOperator: returns the vtable of hclMeshBoneDeformOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclMeshBoneDeformOperator();
};

const void* getVtablehclMeshBoneDeformOperator()
{
    uint64_t u[10];
    hclMeshBoneDeformOperator* object = ::new (u) hclMeshBoneDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclMeshBoneDeformOperator
