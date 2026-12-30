// Functions of Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dff270  Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclOutputConvertOperator {
// finishLoadedObjecthclOutputConvertOperator: finishes a loaded hclOutputConvertOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 15; }
    virtual ~hclOutputConvertOperator();
};

void finishLoadedObjecthclOutputConvertOperator(void* p, int finishing)
{
    ::new (p) hclOutputConvertOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclOutputConvertOperator

// @f4 0x141dff2c0  Havok/cloth/cloth/classes/reflections/hclOutputConvertOperatorReflection.cpp:82
namespace ns_getVtablehclOutputConvertOperator {
// getVtablehclOutputConvertOperator: returns the vtable of hclOutputConvertOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclOutputConvertOperator();
};

const void* getVtablehclOutputConvertOperator()
{
    uint64_t u[12];
    hclOutputConvertOperator* object = ::new (u) hclOutputConvertOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclOutputConvertOperator
