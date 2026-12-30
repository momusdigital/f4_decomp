// Functions of Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141e02580  Havok/cloth/cloth/classes/reflections/hclStandardLinkConstraintSetMxReflection.cpp:170
// finishLoadedObjecthclStandardLinkConstraintSetMx: finishes a loaded hclStandardLinkConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStandardLinkConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 13; }
    virtual ~hclStandardLinkConstraintSetMx();
};

void finishLoadedObjecthclStandardLinkConstraintSetMx(void* p, int finishing)
{
    ::new (p) hclStandardLinkConstraintSetMx(finishing);
}
