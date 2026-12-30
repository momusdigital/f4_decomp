// Functions of Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141df47b0  Havok/cloth/cloth/classes/reflections/hclBendLinkConstraintSetMxReflection.cpp:176
// finishLoadedObjecthclBendLinkConstraintSetMx: finishes a loaded hclBendLinkConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    hclBendLinkConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 14; }
    virtual ~hclBendLinkConstraintSetMx();
};

void finishLoadedObjecthclBendLinkConstraintSetMx(void* p, int finishing)
{
    ::new (p) hclBendLinkConstraintSetMx(finishing);
}
