// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfe040  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator {
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator: finishes a loaded hclObjectSpaceMeshMeshDeformPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 32; }
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator(void* p, int finishing)
{
    ::new (p) hclObjectSpaceMeshMeshDeformPNTOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTOperator

// @f4 0x141dfe090  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTOperatorReflection.cpp:82
namespace ns_getVtablehclObjectSpaceMeshMeshDeformPNTOperator {
// getVtablehclObjectSpaceMeshMeshDeformPNTOperator: returns the vtable of hclObjectSpaceMeshMeshDeformPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

const void* getVtablehclObjectSpaceMeshMeshDeformPNTOperator()
{
    uint64_t u[26];
    hclObjectSpaceMeshMeshDeformPNTOperator* object = ::new (u) hclObjectSpaceMeshMeshDeformPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclObjectSpaceMeshMeshDeformPNTOperator
