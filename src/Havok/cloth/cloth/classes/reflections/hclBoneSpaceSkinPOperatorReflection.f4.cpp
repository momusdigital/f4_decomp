// Functions of Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df7e00  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclBoneSpaceSkinPOperator {
// finishLoadedObjecthclBoneSpaceSkinPOperator: finishes a loaded hclBoneSpaceSkinPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPOperator : public hclOperator {
public:
    hclBoneSpaceSkinPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 18; }
    virtual ~hclBoneSpaceSkinPOperator();
};

void finishLoadedObjecthclBoneSpaceSkinPOperator(void* p, int finishing)
{
    ::new (p) hclBoneSpaceSkinPOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclBoneSpaceSkinPOperator

// @f4 0x141df7e50  Havok/cloth/cloth/classes/reflections/hclBoneSpaceSkinPOperatorReflection.cpp:82
namespace ns_getVtablehclBoneSpaceSkinPOperator {
// getVtablehclBoneSpaceSkinPOperator: returns the vtable of hclBoneSpaceSkinPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBoneSpaceSkinPOperator : public hclOperator {
public:
    hclBoneSpaceSkinPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceSkinPOperator();
};

const void* getVtablehclBoneSpaceSkinPOperator()
{
    uint64_t u[22];
    hclBoneSpaceSkinPOperator* object = ::new (u) hclBoneSpaceSkinPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBoneSpaceSkinPOperator
