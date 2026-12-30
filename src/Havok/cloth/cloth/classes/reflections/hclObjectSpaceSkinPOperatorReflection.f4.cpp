// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dff0e0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclObjectSpaceSkinPOperator {
// finishLoadedObjecthclObjectSpaceSkinPOperator: finishes a loaded hclObjectSpaceSkinPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 22; }
    virtual ~hclObjectSpaceSkinPOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPOperator(void* p, int finishing)
{
    ::new (p) hclObjectSpaceSkinPOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceSkinPOperator

// @f4 0x141dff130  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPOperatorReflection.cpp:82
namespace ns_getVtablehclObjectSpaceSkinPOperator {
// getVtablehclObjectSpaceSkinPOperator: returns the vtable of hclObjectSpaceSkinPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPOperator();
};

const void* getVtablehclObjectSpaceSkinPOperator()
{
    uint64_t u[24];
    hclObjectSpaceSkinPOperator* object = ::new (u) hclObjectSpaceSkinPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclObjectSpaceSkinPOperator
