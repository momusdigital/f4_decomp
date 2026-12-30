// Functions of Havok/physics/physics/classes/reflections/hknpPhysicsSceneDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e06f30  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSceneData.h:28
namespace ns_hknpRefWorldCinfo_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141e06f30 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hknpWorldCinfo
{
public:
    hknpWorldCinfo(hkFinishLoadedObjectFlag);
    ~hknpWorldCinfo();

    uint8_t data[0x100];
};

class hknpRefWorldCinfo : public hkReferencedObject
{
public:
    hknpRefWorldCinfo(hkFinishLoadedObjectFlag);

    hknpWorldCinfo m_info;   // 10
};

hknpRefWorldCinfo::hknpRefWorldCinfo(hkFinishLoadedObjectFlag flag)
    : m_info(flag)
{
}
}   // namespace ns_hknpRefWorldCinfo_ctor_hkFinishLoadedObjectFlag
