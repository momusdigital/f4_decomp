// Functions of Havok/cloth/cloth/classes/reflections/hclMoveParticlesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfcb10  Havok/cloth/cloth/classes/reflections/hclMoveParticlesOperatorReflection.cpp:130
// finishLoadedObjecthclMoveParticlesOperator: finishes a loaded hclMoveParticlesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclMoveParticlesOperator : public hclOperator {
public:
    hclMoveParticlesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 11; }
    virtual ~hclMoveParticlesOperator();
};

void finishLoadedObjecthclMoveParticlesOperator(void* p, int finishing)
{
    ::new (p) hclMoveParticlesOperator(finishing);
}
