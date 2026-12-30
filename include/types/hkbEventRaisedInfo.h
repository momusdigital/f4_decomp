// hkbEventRaisedInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkbEventRaisedInfo : public hkReferencedObject
{
public:
    virtual ~hkbEventRaisedInfo();

    unsigned __int64 m_characterId;   // 0x10
    hkStringPtr m_eventName;   // 0x18
    hkBool m_raisedBySdk;   // 0x20
    int m_senderId;   // 0x24
    int m_padding;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
