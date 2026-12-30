// IWICStream: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IStream.h"

struct IStream;
union _ULARGE_INTEGER;

struct IWICStream : public IStream
{
public:
    virtual long InitializeFromIStream(IStream *);
    virtual long InitializeFromFilename(const wchar_t *, unsigned long);
    virtual long InitializeFromMemory(unsigned char *, unsigned long);
    virtual long InitializeFromIStreamRegion(IStream *, _ULARGE_INTEGER, _ULARGE_INTEGER);
};   // 0x8
