// Functions of Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfc6f0  Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection.cpp:183
namespace ns_finishLoadedObjecthclMeshMeshDeformOperator {
// finishLoadedObjecthclMeshMeshDeformOperator: finishes a loaded hclMeshMeshDeformOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 5; }
    virtual ~hclMeshMeshDeformOperator();
};

void finishLoadedObjecthclMeshMeshDeformOperator(void* p, int finishing)
{
    ::new (p) hclMeshMeshDeformOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclMeshMeshDeformOperator

// @f4 0x141dfc740  Havok/cloth/cloth/classes/reflections/hclMeshMeshDeformOperatorReflection.cpp:193
namespace ns_getVtablehclMeshMeshDeformOperator {
// getVtablehclMeshMeshDeformOperator: returns the vtable of hclMeshMeshDeformOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclMeshMeshDeformOperator();
};

const void* getVtablehclMeshMeshDeformOperator()
{
    uint64_t u[14];
    hclMeshMeshDeformOperator* object = ::new (u) hclMeshMeshDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclMeshMeshDeformOperator
