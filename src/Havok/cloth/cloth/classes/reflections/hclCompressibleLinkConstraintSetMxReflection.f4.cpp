// Functions of Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141dfa7a0  Havok/cloth/cloth/classes/reflections/hclCompressibleLinkConstraintSetMxReflection.cpp:172
// finishLoadedObjecthclCompressibleLinkConstraintSetMx: finishes a loaded hclCompressibleLinkConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSetMx : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 21; }
    virtual ~hclCompressibleLinkConstraintSetMx();
};

void finishLoadedObjecthclCompressibleLinkConstraintSetMx(void* p, int finishing)
{
    ::new (p) hclCompressibleLinkConstraintSetMx(finishing);
}
