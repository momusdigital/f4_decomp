// BSSystemFileStorage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSSystemFile.h"
#include "types/BSStorage.h"

class BSSystemFileStorage : public BSStorage
{
public:
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
    virtual int Seek(__int64, int) const;
    virtual int Write(unsigned __int64, const unsigned char *);

    BSSystemFile TheFile;   // 0x20
    const bool ReadSupported;   // 0x30
    const bool WriteSupported;   // 0x31
    bool FileIsGood;   // 0x32
};   // 0x38
