// Functions of Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141df43d0  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetReflection.cpp:120
namespace ns_finishLoadedObjecthclBendLinkConstraintSet {
// finishLoadedObjecthclBendLinkConstraintSet: finishes a loaded hclBendLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    hclBendLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 3; }
    virtual ~hclBendLinkConstraintSet();
};

void finishLoadedObjecthclBendLinkConstraintSet(void* p, int finishing)
{
    ::new (p) hclBendLinkConstraintSet(finishing);
}
}   // namespace ns_finishLoadedObjecthclBendLinkConstraintSet

// @f4 0x141df4420  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetReflection.cpp:130
namespace ns_getVtablehclBendLinkConstraintSet {
// getVtablehclBendLinkConstraintSet: returns the vtable of hclBendLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    hclBendLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBendLinkConstraintSet();
};

const void* getVtablehclBendLinkConstraintSet()
{
    uint64_t u[5];
    hclBendLinkConstraintSet* object = ::new (u) hclBendLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclBendLinkConstraintSet
