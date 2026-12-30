// FORM: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FORM
{
public:
    unsigned int form;   // 0x0
    unsigned int length;   // 0x4
    unsigned int flags;   // 0x8
    unsigned int iFormID;   // 0xc
    unsigned int iVersionControl;   // 0x10
    unsigned short sFormVersion;   // 0x14
    unsigned short sVCVersion;   // 0x16
};   // 0x18
