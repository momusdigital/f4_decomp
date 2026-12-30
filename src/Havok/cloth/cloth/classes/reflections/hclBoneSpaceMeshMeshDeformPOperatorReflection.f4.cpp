// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df73d0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator {
// finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator: finishes a loaded hclBoneSpaceMeshMeshDeformPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 26; }
    virtual ~hclBoneSpaceMeshMeshDeformPOperator();
};

void finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator(void* p, int finishing)
{
    ::new (p) hclBoneSpaceMeshMeshDeformPOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceMeshMeshDeformPOperator

// @f4 0x141df7420  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPOperatorReflection.cpp:82
namespace ns_getVtablehclBoneSpaceMeshMeshDeformPOperator {
// getVtablehclBoneSpaceMeshMeshDeformPOperator: returns the vtable of hclBoneSpaceMeshMeshDeformPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceMeshMeshDeformPOperator();
};

const void* getVtablehclBoneSpaceMeshMeshDeformPOperator()
{
    uint64_t u[24];
    hclBoneSpaceMeshMeshDeformPOperator* object = ::new (u) hclBoneSpaceMeshMeshDeformPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBoneSpaceMeshMeshDeformPOperator
