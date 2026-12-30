// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfe4b0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator {
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator: finishes a loaded hclObjectSpaceMeshMeshDeformPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 30; }
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator(void* p, int finishing)
{
    ::new (p) hclObjectSpaceMeshMeshDeformPOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPOperator

// @f4 0x141dfe500  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPOperatorReflection.cpp:82
namespace ns_getVtablehclObjectSpaceMeshMeshDeformPOperator {
// getVtablehclObjectSpaceMeshMeshDeformPOperator: returns the vtable of hclObjectSpaceMeshMeshDeformPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

const void* getVtablehclObjectSpaceMeshMeshDeformPOperator()
{
    uint64_t u[26];
    hclObjectSpaceMeshMeshDeformPOperator* object = ::new (u) hclObjectSpaceMeshMeshDeformPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclObjectSpaceMeshMeshDeformPOperator
