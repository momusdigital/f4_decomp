// BGSSaveLoadFormInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"

struct BGSSaveLoadFormInfo
{
public:
    ENUM_FORM_ID GetFormType();
    void SetFormType(ENUM_FORM_ID);
    int GetSizeType() const;
    void SetSizeType(int);
    static void InitSaveGameFormTypes();

    unsigned char cData;   // 0x0
};   // 0x1
