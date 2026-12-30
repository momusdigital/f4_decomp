// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfef50  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclObjectSpaceSkinPNTOperator {
// finishLoadedObjecthclObjectSpaceSkinPNTOperator: finishes a loaded hclObjectSpaceSkinPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 24; }
    virtual ~hclObjectSpaceSkinPNTOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPNTOperator(void* p, int finishing)
{
    ::new (p) hclObjectSpaceSkinPNTOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceSkinPNTOperator

// @f4 0x141dfefa0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTOperatorReflection.cpp:82
namespace ns_getVtablehclObjectSpaceSkinPNTOperator {
// getVtablehclObjectSpaceSkinPNTOperator: returns the vtable of hclObjectSpaceSkinPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNTOperator();
};

const void* getVtablehclObjectSpaceSkinPNTOperator()
{
    uint64_t u[24];
    hclObjectSpaceSkinPNTOperator* object = ::new (u) hclObjectSpaceSkinPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclObjectSpaceSkinPNTOperator
