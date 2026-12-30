// Functions of Havok/cloth/cloth/classes/reflections/hclInputConvertOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <atomic>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141dfbe00  Havok/cloth/cloth/classes/reflections/hclInputConvertOperatorReflection.cpp:72
namespace ns_finishLoadedObjecthclInputConvertOperator {
// finishLoadedObjecthclInputConvertOperator: finishes a loaded hclInputConvertOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 14; }
    virtual ~hclInputConvertOperator();
};

void finishLoadedObjecthclInputConvertOperator(void* p, int finishing)
{
    ::new (p) hclInputConvertOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclInputConvertOperator

// @f4 0x141dfbe50  Havok/cloth/cloth/classes/reflections/hclInputConvertOperatorReflection.cpp:82
namespace ns_getVtablehclInputConvertOperator {
// getVtablehclInputConvertOperator: returns the vtable of hclInputConvertOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclInputConvertOperator : public hclOperator {
public:
    hclInputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclInputConvertOperator();
};

const void* getVtablehclInputConvertOperator()
{
    uint64_t u[12];
    hclInputConvertOperator* object = ::new (u) hclInputConvertOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclInputConvertOperator
