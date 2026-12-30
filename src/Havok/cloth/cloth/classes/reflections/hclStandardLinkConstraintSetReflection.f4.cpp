// Functions of Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141e02180  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetReflection.cpp:118
namespace ns_finishLoadedObjecthclStandardLinkConstraintSet {
// finishLoadedObjecthclStandardLinkConstraintSet: finishes a loaded hclStandardLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 1; }
    virtual ~hclStandardLinkConstraintSet();
};

void finishLoadedObjecthclStandardLinkConstraintSet(void* p, int finishing)
{
    ::new (p) hclStandardLinkConstraintSet(finishing);
}
}   // namespace ns_finishLoadedObjecthclStandardLinkConstraintSet

// @f4 0x141e021d0  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetReflection.cpp:128
namespace ns_getVtablehclStandardLinkConstraintSet {
// getVtablehclStandardLinkConstraintSet: returns the vtable of hclStandardLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclStandardLinkConstraintSet();
};

const void* getVtablehclStandardLinkConstraintSet()
{
    uint64_t u[5];
    hclStandardLinkConstraintSet* object = ::new (u) hclStandardLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclStandardLinkConstraintSet
