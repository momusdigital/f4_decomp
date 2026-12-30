// Functions of Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclOperator.h"

// @f4 0x141e01510  Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection.cpp:147
namespace ns_finishLoadedObjecthclSkinOperator {
// finishLoadedObjecthclSkinOperator: finishes a loaded hclSkinOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 8; }
    virtual ~hclSkinOperator();
};

void finishLoadedObjecthclSkinOperator(void* p, int finishing)
{
    ::new (p) hclSkinOperator(finishing);
}
}   // namespace ns_finishLoadedObjecthclSkinOperator

// @f4 0x141e01560  Havok/cloth/cloth/classes/reflections/hclSkinOperatorReflection.cpp:157
namespace ns_getVtablehclSkinOperator {
// getVtablehclSkinOperator: returns the vtable of hclSkinOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSkinOperator();
};

const void* getVtablehclSkinOperator()
{
    uint64_t u[16];
    hclSkinOperator* object = ::new (u) hclSkinOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclSkinOperator
