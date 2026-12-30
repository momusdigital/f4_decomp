// Functions of Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141dfa3b0  Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection.cpp:119
namespace ns_finishLoadedObjecthclCompressibleLinkConstraintSet {
// finishLoadedObjecthclCompressibleLinkConstraintSet: finishes a loaded hclCompressibleLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 20; }
    virtual ~hclCompressibleLinkConstraintSet();
};

void finishLoadedObjecthclCompressibleLinkConstraintSet(void* p, int finishing)
{
    ::new (p) hclCompressibleLinkConstraintSet(finishing);
}
}   // namespace ns_finishLoadedObjecthclCompressibleLinkConstraintSet

// @f4 0x141dfa400  Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetReflection.cpp:129
namespace ns_getVtablehclCompressibleLinkConstraintSet {
// getVtablehclCompressibleLinkConstraintSet: returns the vtable of hclCompressibleLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclCompressibleLinkConstraintSet();
};

const void* getVtablehclCompressibleLinkConstraintSet()
{
    uint64_t u[5];
    hclCompressibleLinkConstraintSet* object = ::new (u) hclCompressibleLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclCompressibleLinkConstraintSet
