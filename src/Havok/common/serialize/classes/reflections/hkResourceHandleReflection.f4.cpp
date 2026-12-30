// Functions of Havok/common/serialize/classes/reflections/hkResourceHandleReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141de9110  Havok/common/serialize/resourcedatabase/hkResourceHandle.h:263
// src: PC_PDB_2019 0x141de9110 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)



namespace hkMemoryResourceHandle {
class ExternalLink
{
public:
    ExternalLink(hkFinishLoadedObjectFlag);

    hkStringPtr m_memberName;   // 00
    hkStringPtr m_externalId;   // 08
};
}


hkMemoryResourceHandle::ExternalLink::ExternalLink(hkFinishLoadedObjectFlag f)
    : m_memberName(f), m_externalId(f)
{
}
