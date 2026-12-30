// hkArrayStreamWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStreamWriter.h"

class hkBool;
struct hkResult;

class hkArrayStreamWriter : public hkStreamWriter
{
public:
    virtual ~hkArrayStreamWriter();
    virtual void clear();
    void nullTerminate();
    virtual int write(const void *, int);
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, int);
    virtual int tell() const;

    void *m_arr;   // hkArrayBase<char> *, 0x10
    __declspec(align(8)) uint8_t m_allocator[0x8];   // hkMemoryAllocator &, 0x18
    int m_offset;   // 0x20
    int m_ownerShip;   // 0x24
};   // 0x28
