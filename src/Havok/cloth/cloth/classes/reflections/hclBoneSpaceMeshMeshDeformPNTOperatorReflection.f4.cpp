// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df6f50  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator {
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator: finishes a loaded hclBoneSpaceMeshMeshDeformPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 28; }
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator(void* p, int finishing)
{
    ::new (p) hclBoneSpaceMeshMeshDeformPNTOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPNTOperator

// @f4 0x141df6fa0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTOperatorReflection.cpp:82
namespace ns_getVtablehclBoneSpaceMeshMeshDeformPNTOperator {
// getVtablehclBoneSpaceMeshMeshDeformPNTOperator: returns the vtable of hclBoneSpaceMeshMeshDeformPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceMeshMeshDeformPNTOperator();
};

const void* getVtablehclBoneSpaceMeshMeshDeformPNTOperator()
{
    uint64_t u[24];
    hclBoneSpaceMeshMeshDeformPNTOperator* object = ::new (u) hclBoneSpaceMeshMeshDeformPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBoneSpaceMeshMeshDeformPNTOperator
