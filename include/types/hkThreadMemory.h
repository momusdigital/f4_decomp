// hkThreadMemory: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkMemoryAllocator;

class hkThreadMemory : public hkMemoryAllocator
{
public:
    virtual ~hkThreadMemory();
    virtual void releaseCachedMemory();
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufRealloc(void *, int, int &);
    virtual void blockAllocBatch(void **, int, int);
    virtual void blockFreeBatch(void **, int, int);
    unsigned __int64 getCachedSizeUnchecked();
    virtual int getAllocatedSize(const void *, int) const;
    static int constSizeToRow(int);
    void *onRowEmpty(int);
    void onRowFull(int, void *);
    void clearRow(int);
    void initLookupTables();

    hkMemoryAllocator *m_memory;   // 0x8
    int m_maxNumElemsOnFreeList;   // 0x10
    __declspec(align(8)) uint8_t m_free_list[0x110];   // hkThreadMemory::FreeList[272], 0x18
    int m_row_to_size_lut[17];   // 0x128
    char m_small_size_to_row_lut[41];   // 0x16c
    int m_large_size_to_row_lut[8];   // 0x198

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setMemory(hkMemoryAllocator *, int);
    int getRow(int) const;
    int rowToSize(int) const;
};   // 0x1b8
