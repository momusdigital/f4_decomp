// BSStorage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class BSFixedString;
class BSFixedStringCS;

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual int Seek(__int64, int) const;
    virtual int Read(unsigned __int64, unsigned char *) const;
    virtual int Write(unsigned __int64, const unsigned char *);
    int ReadString(BSFixedString &, bool) const;
    int ReadString(BSFixedStringCS &, bool) const;
    int WriteString(const char *, bool);
    int PrepareStreamBuffer(unsigned __int64);
    int FlushStreamBuffer();

    __declspec(align(8)) uint8_t upStreamBuffer[0x8];   // std::unique_ptr<BSStorageDefs::StreamBuffer,std::default_delete<BSStorageDefs::StreamBuffe, 0x10
    bool UseStreamBuffer;   // 0x18
};   // 0x20
