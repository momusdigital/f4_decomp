// BGSLoadFormBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSLoadFormData.h"
#include "types/BGSLoadGameBuffer.h"

class BGSSaveLoadFile;

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData
{
public:
    virtual ~BGSLoadFormBuffer();
    virtual unsigned char GetVersion();
    void LoadDataFromFile(BGSSaveLoadFile *);
};   // 0x50
