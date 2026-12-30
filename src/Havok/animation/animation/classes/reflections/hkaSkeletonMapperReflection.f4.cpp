// Functions of Havok/animation/animation/classes/reflections/hkaSkeletonMapperReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba910  Havok/animation/animation/mapper/hkaSkeletonMapper.h:255
namespace ns_hkaSkeletonMapper_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1418ba910 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkaSkeletonMapperData
{
public:
    hkaSkeletonMapperData(hkFinishLoadedObjectFlag);
    ~hkaSkeletonMapperData();

    uint8_t data[0xb0];
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapper(hkFinishLoadedObjectFlag);

    hkaSkeletonMapperData m_mapping;   // 10
};

hkaSkeletonMapper::hkaSkeletonMapper(hkFinishLoadedObjectFlag f)
    : m_mapping(f)
{
}
}   // namespace ns_hkaSkeletonMapper_ctor_hkFinishLoadedObjectFlag
