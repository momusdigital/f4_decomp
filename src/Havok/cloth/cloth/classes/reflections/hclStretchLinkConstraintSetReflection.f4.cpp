// Functions of Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141e02ea0  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection.cpp:118
namespace ns_finishLoadedObjecthclStretchLinkConstraintSet {
// finishLoadedObjecthclStretchLinkConstraintSet: finishes a loaded hclStretchLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 2; }
    virtual ~hclStretchLinkConstraintSet();
};

void finishLoadedObjecthclStretchLinkConstraintSet(void* p, int finishing)
{
    ::new (p) hclStretchLinkConstraintSet(finishing);
}
}   // namespace ns_finishLoadedObjecthclStretchLinkConstraintSet

// @f4 0x141e02ef0  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection.cpp:128
namespace ns_getVtablehclStretchLinkConstraintSet {
// getVtablehclStretchLinkConstraintSet: returns the vtable of hclStretchLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclStretchLinkConstraintSet();
};

const void* getVtablehclStretchLinkConstraintSet()
{
    uint64_t u[5];
    hclStretchLinkConstraintSet* object = ::new (u) hclStretchLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclStretchLinkConstraintSet
