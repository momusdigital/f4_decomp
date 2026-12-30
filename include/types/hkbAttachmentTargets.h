// hkbAttachmentTargets: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbHandle.h"

struct hkbAttachmentTargets
{
public:
    hkbHandle m_attacherHandle;   // 0x0
    hkbHandle m_attacheeHandle;   // 0x30
};   // 0x60
