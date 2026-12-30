// Functions of Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141df5630  Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection.cpp:135
// finishLoadedObjecthclBlendSomeVerticesOperator: finishes a loaded hclBlendSomeVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclBlendSomeVerticesOperator : public hclOperator {
public:
    hclBlendSomeVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 10; }
    virtual ~hclBlendSomeVerticesOperator();
};

void finishLoadedObjecthclBlendSomeVerticesOperator(void* p, int finishing)
{
    ::new (p) hclBlendSomeVerticesOperator(finishing);
}
