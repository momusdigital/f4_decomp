// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df7ae0  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTBOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclBoneSpaceSkinPNTBOperator {
// finishLoadedObjecthclBoneSpaceSkinPNTBOperator: finishes a loaded hclBoneSpaceSkinPNTBOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNTBOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 21; }
    virtual ~hclBoneSpaceSkinPNTBOperator();
};

void finishLoadedObjecthclBoneSpaceSkinPNTBOperator(void* p, int finishing)
{
    ::new (p) hclBoneSpaceSkinPNTBOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceSkinPNTBOperator

// @f4 0x141df7b30  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPNTBOperatorReflection.cpp:82
namespace ns_getVtablehclBoneSpaceSkinPNTBOperator {
// getVtablehclBoneSpaceSkinPNTBOperator: returns the vtable of hclBoneSpaceSkinPNTBOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPNTBOperator : public hclOperator {
public:
    hclBoneSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceSkinPNTBOperator();
};

const void* getVtablehclBoneSpaceSkinPNTBOperator()
{
    uint64_t u[22];
    hclBoneSpaceSkinPNTBOperator* object = ::new (u) hclBoneSpaceSkinPNTBOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBoneSpaceSkinPNTBOperator
