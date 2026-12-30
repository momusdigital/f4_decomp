// hkPackfileSectionHeader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkPackfileSectionHeader
{
public:
    int getGlobalSize() const;
    int getFinishSize() const;
    int getExportsSize() const;
    int getImportsSize() const;

    char m_sectionTag[19];   // 0x0
    char m_nullByte;   // 0x13
    int m_absoluteDataStart;   // 0x14
    int m_localFixupsOffset;   // 0x18
    int m_globalFixupsOffset;   // 0x1c
    int m_virtualFixupsOffset;   // 0x20
    int m_exportsOffset;   // 0x24
    int m_importsOffset;   // 0x28
    int m_endOffset;   // 0x2c
    int m_pad[4];   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    int getLocalSize() const;
};   // 0x40
