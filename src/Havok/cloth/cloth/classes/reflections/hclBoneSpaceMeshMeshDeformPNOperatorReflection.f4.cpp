// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df5e40  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator {
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator: finishes a loaded hclBoneSpaceMeshMeshDeformPNOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 27; }
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator(void* p, int finishing)
{
    ::new (p) hclBoneSpaceMeshMeshDeformPNOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPNOperator

// @f4 0x141df5e90  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNOperatorReflection.cpp:82
namespace ns_getVtablehclBoneSpaceMeshMeshDeformPNOperator {
// getVtablehclBoneSpaceMeshMeshDeformPNOperator: returns the vtable of hclBoneSpaceMeshMeshDeformPNOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

const void* getVtablehclBoneSpaceMeshMeshDeformPNOperator()
{
    uint64_t u[24];
    hclBoneSpaceMeshMeshDeformPNOperator* object = ::new (u) hclBoneSpaceMeshMeshDeformPNOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBoneSpaceMeshMeshDeformPNOperator
