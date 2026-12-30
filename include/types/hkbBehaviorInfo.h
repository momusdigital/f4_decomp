// hkbBehaviorInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkbBehaviorInfo : public hkReferencedObject
{
public:
    virtual ~hkbBehaviorInfo();

    unsigned __int64 m_characterId;   // 0x10
    __declspec(align(8)) uint8_t m_data[0x8];   // hkRefPtr<hkbBehaviorGraphData>, 0x18
    __declspec(align(8)) uint8_t m_idToNamePairs[0x10];   // hkArray<hkbBehaviorInfo::IdToNamePair,hkContainerHeapAllocator>, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
