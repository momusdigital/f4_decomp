// hkbReferencedGeneratorSyncInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkbGeneratorSyncInfo.h"

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject
{
public:
    virtual ~hkbReferencedGeneratorSyncInfo();

    hkbGeneratorSyncInfo m_syncInfo;   // 0x10
};   // 0xb8
