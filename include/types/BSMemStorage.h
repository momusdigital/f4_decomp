// BSMemStorage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSStorage.h"

class BSMemStorage : public BSStorage
{
public:
    virtual ~BSMemStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual int Read(unsigned __int64, unsigned char *) const;

    unsigned __int64 uiBufferSize;   // 0x20
    unsigned __int64 uiCurrentPos;   // 0x28
    unsigned char *pBuffer;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned char *QBuffer();
    const unsigned char *QBuffer() const;
};   // 0x38
