// Functions of Havok/cloth/cloth/classes/reflections/hclCopyVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfb660  Havok/cloth/cloth/classes/reflections/hclCopyVerticesOperatorReflection.cpp:72
// finishLoadedObjecthclCopyVerticesOperator: finishes a loaded hclCopyVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclCopyVerticesOperator : public hclOperator {
public:
    hclCopyVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 4; }
    virtual ~hclCopyVerticesOperator();
};

void finishLoadedObjecthclCopyVerticesOperator(void* p, int finishing)
{
    ::new (p) hclCopyVerticesOperator(finishing);
}
