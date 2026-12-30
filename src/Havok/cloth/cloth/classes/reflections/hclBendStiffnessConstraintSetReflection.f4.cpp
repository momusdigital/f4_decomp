// Functions of Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141df4d20  Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection.cpp:125
// finishLoadedObjecthclBendStiffnessConstraintSet: finishes a loaded hclBendStiffnessConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSet : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 4; }
    virtual ~hclBendStiffnessConstraintSet();
};

void finishLoadedObjecthclBendStiffnessConstraintSet(void* p, int finishing)
{
    ::new (p) hclBendStiffnessConstraintSet(finishing);
}
