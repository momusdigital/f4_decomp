// Functions of Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141df5b30  Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection.cpp:119
// finishLoadedObjecthclBonePlanesConstraintSet: finishes a loaded hclBonePlanesConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBonePlanesConstraintSet : public hclConstraintSet {
public:
    hclBonePlanesConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 10; }
    virtual ~hclBonePlanesConstraintSet();
};

void finishLoadedObjecthclBonePlanesConstraintSet(void* p, int finishing)
{
    ::new (p) hclBonePlanesConstraintSet(finishing);
}
