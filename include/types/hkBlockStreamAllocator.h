// hkBlockStreamAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual ~hkBlockStreamAllocator();
    virtual void blockAllocBatch(void **, int);
    virtual void blockFreeBatch(void **, int);
    virtual int getBytesUsed() const;
    virtual int getMaxBytesUsed() const;
    virtual int getCapacity() const;
    virtual void freeAllRemainingAllocations();
    virtual void getMemoryStatistics();
};   // 0x10
