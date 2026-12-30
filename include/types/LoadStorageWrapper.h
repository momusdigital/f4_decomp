// LoadStorageWrapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSStorage.h"

class LoadStorageWrapper : public BSStorage
{
public:
    virtual ~LoadStorageWrapper();

    __declspec(align(8)) uint8_t rFile[0x8];   // BGSSaveLoadFile &, 0x20
    unsigned int uiStartingFilePosition;   // 0x28
};   // 0x30
