// Functions of Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfba70  Havok/cloth/cloth/classes/reflections/hclGatherSomeVerticesOperatorReflection.cpp:119
// finishLoadedObjecthclGatherSomeVerticesOperator: finishes a loaded hclGatherSomeVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclGatherSomeVerticesOperator : public hclOperator {
public:
    hclGatherSomeVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 3; }
    virtual ~hclGatherSomeVerticesOperator();
};

void finishLoadedObjecthclGatherSomeVerticesOperator(void* p, int finishing)
{
    ::new (p) hclGatherSomeVerticesOperator(finishing);
}
