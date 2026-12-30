// IStream: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ISequentialStream.h"

union _LARGE_INTEGER;
union _ULARGE_INTEGER;
struct tagSTATSTG;

struct IStream : public ISequentialStream
{
public:
    virtual long Seek(_LARGE_INTEGER, unsigned long, _ULARGE_INTEGER *);
    virtual long SetSize(_ULARGE_INTEGER);
    virtual long CopyTo(IStream *, _ULARGE_INTEGER, _ULARGE_INTEGER *, _ULARGE_INTEGER *);
    virtual long Commit(unsigned long);
    virtual long Revert();
    virtual long LockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long);
    virtual long UnlockRegion(_ULARGE_INTEGER, _ULARGE_INTEGER, unsigned long);
    virtual long Stat(tagSTATSTG *, unsigned long);
    virtual long Clone(IStream **);
};   // 0x8
