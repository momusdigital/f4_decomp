// hkbBehaviorEventsInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkbBehaviorEventsInfo : public hkReferencedObject
{
public:
    virtual ~hkbBehaviorEventsInfo();

    unsigned __int64 m_characterId;   // 0x10
    __declspec(align(8)) uint8_t m_externalEventIds[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x18
    int m_padding;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
