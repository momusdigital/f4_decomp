// hkbNodeInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbBehaviorGraph;
class hkbNode;

struct hkbNodeInfo
{
public:
    bool ignoreEvents() const;
    bool isGenerator() const;
    void assignIsGenerator(bool);
    bool hasActivateBeenCalled() const;
    void setHasActivateBeenCalled();
    void clearHasActivateBeenCalled();
    void assignHasActivateBeenCalled(bool);
    bool touched() const;
    void setTouched();
    void clearTouched();
    bool isModifierEnabled() const;
    void setIsModifierEnabled();
    void clearIsModifierEnabled();
    void assignIsModifierEnabled(bool);

    hkbNode *m_nodeTemplate;   // 0x0
    hkbNode *m_nodeClone;   // 0x8
    hkbBehaviorGraph *m_behavior;   // 0x10
    hkbNode *m_rootwardmostParentClone;   // 0x18
    hkbNode *m_parentClone;   // 0x20
    __declspec(align(8)) uint8_t m_activeChildren[0x10];   // hkArray<hkbNodeChildInfo,hkContainerHeapAllocator>, 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    uint8_t m_flags[0x1];   // hkFlags<enum hkbNodeInfo::Flags,signed char>, 0x3c
};   // 0x40
