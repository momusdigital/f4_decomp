// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfdbb0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTBOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator {
// finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator: finishes a loaded hclObjectSpaceMeshMeshDeformPNTBOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 33; }
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
};

void finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator(void* p, int finishing)
{
    ::new (p) hclObjectSpaceMeshMeshDeformPNTBOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceMeshMeshDeformPNTBOperator

// @f4 0x141dfdc00  Havok/cloth/cloth/classes/reflections/hclObjectSpaceMeshMeshDeformPNTBOperatorReflection.cpp:82
namespace ns_getVtablehclObjectSpaceMeshMeshDeformPNTBOperator {
// getVtablehclObjectSpaceMeshMeshDeformPNTBOperator: returns the vtable of hclObjectSpaceMeshMeshDeformPNTBOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceMeshMeshDeformPNTBOperator();
};

const void* getVtablehclObjectSpaceMeshMeshDeformPNTBOperator()
{
    uint64_t u[26];
    hclObjectSpaceMeshMeshDeformPNTBOperator* object = ::new (u) hclObjectSpaceMeshMeshDeformPNTBOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclObjectSpaceMeshMeshDeformPNTBOperator
