// hkMonitorStreamColorTable: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkMonitorStreamColorTable : public hkReferencedObject
{
public:
    virtual ~hkMonitorStreamColorTable();
    void addColor(const char *, unsigned int);
    void setupDefaultColorTable();

    __declspec(align(8)) uint8_t m_colorPairs[0x10];   // hkArray<hkMonitorStreamColorTable::ColorPair,hkContainerHeapAllocator>, 0x10
    unsigned int m_defaultColor;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int findColor(const char *);
};   // 0x28
