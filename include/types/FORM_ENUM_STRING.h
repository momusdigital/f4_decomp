// FORM_ENUM_STRING: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FORM_ENUM_STRING
{
public:
    unsigned char cFormID;   // 0x0
    const char *pFormString;   // 0x8
    unsigned int iFormString;   // 0x10
};   // 0x18
