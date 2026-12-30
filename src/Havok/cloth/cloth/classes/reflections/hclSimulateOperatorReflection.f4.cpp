// Functions of Havok/cloth/cloth/classes/reflections/hclSimulateOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141e012b0  Havok/cloth/cloth/classes/reflections/hclSimulateOperatorReflection.cpp:71
namespace ns_finishLoadedObjecthclSimulateOperator {
// finishLoadedObjecthclSimulateOperator: finishes a loaded hclSimulateOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 1; }
    virtual ~hclSimulateOperator();
};

void finishLoadedObjecthclSimulateOperator(void* p, int finishing)
{
    ::new (p) hclSimulateOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclSimulateOperator

// @f4 0x141e01300  Havok/cloth/cloth/classes/reflections/hclSimulateOperatorReflection.cpp:81
namespace ns_getVtablehclSimulateOperator {
// getVtablehclSimulateOperator: returns the vtable of hclSimulateOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSimulateOperator();
};

const void* getVtablehclSimulateOperator()
{
    uint64_t u[10];
    hclSimulateOperator* object = ::new (u) hclSimulateOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclSimulateOperator
