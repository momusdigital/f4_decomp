// Functions of Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTBOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfedc0  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTBOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclObjectSpaceSkinPNTBOperator {
// finishLoadedObjecthclObjectSpaceSkinPNTBOperator: finishes a loaded hclObjectSpaceSkinPNTBOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 25; }
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

void finishLoadedObjecthclObjectSpaceSkinPNTBOperator(void* p, int finishing)
{
    ::new (p) hclObjectSpaceSkinPNTBOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclObjectSpaceSkinPNTBOperator

// @f4 0x141dfee10  Havok/cloth/cloth/classes/reflections/hclObjectSpaceSkinPNTBOperatorReflection.cpp:82
namespace ns_getVtablehclObjectSpaceSkinPNTBOperator {
// getVtablehclObjectSpaceSkinPNTBOperator: returns the vtable of hclObjectSpaceSkinPNTBOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

const void* getVtablehclObjectSpaceSkinPNTBOperator()
{
    uint64_t u[24];
    hclObjectSpaceSkinPNTBOperator* object = ::new (u) hclObjectSpaceSkinPNTBOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclObjectSpaceSkinPNTBOperator
