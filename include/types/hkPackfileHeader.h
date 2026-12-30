// hkPackfileHeader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkPackfileSectionHeader;
struct hkResult;
class hkStreamReader;

class hkPackfileHeader
{
public:
    hkPackfileSectionHeader *getSectionHeader(void *, int) const;
    const hkPackfileSectionHeader *getSectionHeader(const void *, int) const;
    static hkResult readHeader(hkStreamReader *, hkPackfileHeader &);

    int m_magic[2];   // 0x0
    int m_userTag;   // 0x8
    int m_fileVersion;   // 0xc
    unsigned char m_layoutRules[4];   // 0x10
    int m_numSections;   // 0x14
    int m_contentsSectionIndex;   // 0x18
    int m_contentsSectionOffset;   // 0x1c
    int m_contentsClassNameSectionIndex;   // 0x20
    int m_contentsClassNameSectionOffset;   // 0x24
    char m_contentsVersion[16];   // 0x28
    int m_flags;   // 0x38
    unsigned short m_maxpredicate;   // 0x3c
    unsigned short m_predicateArraySizePlusPadding;   // 0x3e
};   // 0x40
