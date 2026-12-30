// Functions of Havok/cloth/cloth/classes/reflections/hclUpdateSomeVertexFramesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141e04560  Havok/cloth/cloth/classes/reflections/hclUpdateSomeVertexFramesOperatorReflection.cpp:128
namespace ns_finishLoadedObjecthclUpdateSomeVertexFramesOperator {
// finishLoadedObjecthclUpdateSomeVertexFramesOperator: finishes a loaded hclUpdateSomeVertexFramesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 13; }
    virtual ~hclUpdateSomeVertexFramesOperator();
};

void finishLoadedObjecthclUpdateSomeVertexFramesOperator(void* p, int finishing)
{
    ::new (p) hclUpdateSomeVertexFramesOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclUpdateSomeVertexFramesOperator

// @f4 0x141e045b0  Havok/cloth/cloth/classes/reflections/hclUpdateSomeVertexFramesOperatorReflection.cpp:138
namespace ns_getVtablehclUpdateSomeVertexFramesOperator {
// getVtablehclUpdateSomeVertexFramesOperator: returns the vtable of hclUpdateSomeVertexFramesOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclUpdateSomeVertexFramesOperator();
};

const void* getVtablehclUpdateSomeVertexFramesOperator()
{
    uint64_t u[24];
    hclUpdateSomeVertexFramesOperator* object = ::new (u) hclUpdateSomeVertexFramesOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclUpdateSomeVertexFramesOperator
