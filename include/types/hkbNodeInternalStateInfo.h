// hkbNodeInternalStateInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkStringPtr.h"

class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    virtual ~hkbNodeInternalStateInfo();

    __declspec(align(8)) uint8_t m_syncInfo[0x8];   // hkRefPtr<hkbReferencedGeneratorSyncInfo>, 0x10
    hkStringPtr m_name;   // 0x18
    __declspec(align(8)) uint8_t m_internalState[0x8];   // hkRefPtr<hkReferencedObject>, 0x20
    unsigned short m_nodeId;   // 0x28
    hkBool m_hasActivateBeenCalled;   // 0x2a
    hkBool m_isModifierEnabled;   // 0x2b
};   // 0x30
