// hkbAttachmentInstance: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbAttachmentTargets.h"

class hkbAttachmentSetup;

struct hkbAttachmentInstance
{
public:
    hkbAttachmentSetup *m_setup;   // 0x0
    hkbAttachmentTargets m_targets;   // 0x8
    float m_timeAttached;   // 0x68
    __declspec(align(8)) uint8_t m_constraint[0x8];   // hkRefPtr<hkReferencedObject>, 0x70
};   // 0x78
