// BSArchiveHeader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSArchiveHeader
{
public:
    unsigned int uiTag;   // 0x0
    unsigned int uiVersion;   // 0x4
    unsigned int uiHeaderSize;   // 0x8
    __declspec(align(4)) uint8_t oFlags[0x4];   // BSArchiveHeader::ArchiveFlag, 0xc
    unsigned int uiDirectories;   // 0x10
    unsigned int uiFiles;   // 0x14
    unsigned int uiDirectoryNamesLength;   // 0x18
    unsigned int uiFileNamesLength;   // 0x1c
    unsigned short usArchiveType;   // 0x20
};   // 0x24
