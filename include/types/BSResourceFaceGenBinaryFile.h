// BSResourceFaceGenBinaryFile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/FutBinaryFileC.h"

class BSResourceNiBinaryStream;

class BSResourceFaceGenBinaryFile : public FutBinaryFileC
{
public:
    virtual ~BSResourceFaceGenBinaryFile();
    virtual bool read(void *, unsigned int, unsigned int);
    virtual bool readHeader(void *, unsigned int, unsigned int);
    virtual void close();

    BSResourceNiBinaryStream *pStream;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetFileSize();
};   // 0x58
