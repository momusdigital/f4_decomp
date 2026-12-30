// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df6b20  Havok/cloth/cloth/classes/reflections/hclBoneSpaceMeshMeshDeformPNTBOperatorReflection.cpp:82
// getVtablehclBoneSpaceMeshMeshDeformPNTBOperator: returns the vtable of hclBoneSpaceMeshMeshDeformPNTBOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNTBOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceMeshMeshDeformPNTBOperator();
};

const void* getVtablehclBoneSpaceMeshMeshDeformPNTBOperator()
{
    uint64_t u[24];
    hclBoneSpaceMeshMeshDeformPNTBOperator* object = ::new (u) hclBoneSpaceMeshMeshDeformPNTBOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
