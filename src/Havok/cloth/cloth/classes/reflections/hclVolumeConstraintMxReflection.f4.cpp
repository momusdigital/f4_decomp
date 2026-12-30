// Functions of Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/NameString.h"
#include "shared/hclConstraintSet.h"

// @f4 0x141e05110  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:264
namespace ns_finishLoadedObjecthclVolumeConstraintMx {
// finishLoadedObjecthclVolumeConstraintMx: finishes a loaded hclVolumeConstraintMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 17; }
    virtual ~hclVolumeConstraintMx();
};

void finishLoadedObjecthclVolumeConstraintMx(void* p, int finishing)
{
    ::new (p) hclVolumeConstraintMx(finishing);
}
}   // namespace ns_finishLoadedObjecthclVolumeConstraintMx

// @f4 0x141e05160  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:274
namespace ns_getVtablehclVolumeConstraintMx {
// getVtablehclVolumeConstraintMx: returns the vtable of hclVolumeConstraintMx (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// src: RTTI (Havok cloth)
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclVolumeConstraintMx();
};

const void* getVtablehclVolumeConstraintMx()
{
    uint64_t u[12];
    hclVolumeConstraintMx* object = ::new (u) hclVolumeConstraintMx(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace ns_getVtablehclVolumeConstraintMx
