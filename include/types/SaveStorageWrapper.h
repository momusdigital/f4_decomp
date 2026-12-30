// SaveStorageWrapper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSStorage.h"

class SaveStorageWrapper : public BSStorage
{
public:
    virtual ~SaveStorageWrapper();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual int Seek(__int64, int) const;
    virtual int Read(unsigned __int64, unsigned char *) const;
    virtual int Write(unsigned __int64, const unsigned char *);

    __declspec(align(8)) uint8_t rFile[0x8];   // BGSSaveLoadFile &, 0x20
    unsigned int uiStartingFilePosition;   // 0x28
};   // 0x30
