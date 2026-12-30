// Functions of Havok/animation/animation/classes/reflections/hkaBoneAttachmentReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1419b3930  Havok/animation/animation/rig/hkaBoneAttachment.h:57
namespace ns_hkaBoneAttachment_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1419b3930 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x10];
};

class hkaBoneAttachment : public hkReferencedObject
{
public:
    hkaBoneAttachment(hkFinishLoadedObjectFlag);

    hkStringPtr m_originalSkeletonName;   // 10
    uint8_t m_boneFromAttachment[0x40];   // 20 hkMatrix4f
    uint8_t m_attachment[0x8];   // 60 hkRefVariant
    hkStringPtr m_name;   // 68
    short m_boneIndex;   // 70
};

hkaBoneAttachment::hkaBoneAttachment(hkFinishLoadedObjectFlag f)
    : m_originalSkeletonName(f), m_name(f)
{
}
}   // namespace ns_hkaBoneAttachment_ctor_hkFinishLoadedObjectFlag
