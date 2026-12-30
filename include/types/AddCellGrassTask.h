// AddCellGrassTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/QueuedFile.h"

class TESObjectCELL;

class AddCellGrassTask : public QueuedFile
{
public:
    virtual ~AddCellGrassTask();
    static void CreateGrassLoadTaskForCell(TESObjectCELL &);
    virtual bool GetDescription(char *, unsigned int) const;

    __declspec(align(8)) uint8_t rCell[0x8];   // TESObjectCELL &, 0x60
    int x;   // 0x68
    int y;   // 0x6c
    bool bCancel;   // 0x70
};   // 0x78
