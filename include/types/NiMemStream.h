// NiMemStream: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiBinaryStream.h"

class NiMemStream : public NiBinaryStream
{
public:
    virtual ~NiMemStream();
    virtual void Seek(__int64);
    virtual unsigned __int64 DoRead(void *, unsigned __int64);
    virtual unsigned __int64 DoWrite(const void *, unsigned __int64);

    char *m_pBuffer;   // 0x10
    unsigned __int64 m_uiPos;   // 0x18
    unsigned __int64 m_uiEnd;   // 0x20
    unsigned __int64 m_uiAllocSize;   // 0x28
    bool m_bUserMemory;   // 0x30
    bool m_bFreeze;   // 0x31

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Freeze(bool);
};   // 0x38
