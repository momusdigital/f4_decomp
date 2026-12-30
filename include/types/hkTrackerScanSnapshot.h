// hkTrackerScanSnapshot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkFreeList.h"
#include "types/hkMemorySnapshot.h"

class hkMemorySnapshot;
class hkTrackerTypeTreeNode;

class hkTrackerScanSnapshot : public hkReferencedObject
{
public:
    virtual ~hkTrackerScanSnapshot();
    void *addBlock(const hkTrackerTypeTreeNode *, const void *, unsigned __int64);
    void *getBlock(const void *) const;
    static void orderBlocks(void **, int);
    void orderBlocks();
    static unsigned __int64 calcTotalUsed(void **, int);
    unsigned __int64 calcTotalUsed() const;
    const hkMemorySnapshot &getRawSnapshot() const;
    void **getBlockReferences(void *) const;
    void setTraceText(unsigned __int64, const char *);
    const char *getMemorySystemStatistics() const;
    static unsigned __int64 calcOrderedTotalUsed(void **, int);

    __declspec(align(8)) uint8_t m_blocks[0x10];   // hkArray<hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_blockMap[0x10];   // hkPointerMap<void const *,hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>, 0x20
    hkMemorySnapshot m_rawSnapshot;   // 0x30
    __declspec(align(8)) uint8_t m_references[0x10];   // hkArray<hkTrackerScanSnapshot::Block *,hkContainerHeapAllocator>, 0x90
    hkFreeList m_blockFreeList;   // 0xa0
    __declspec(align(8)) uint8_t m_layoutCalc[0x8];   // hkRefPtr<hkTrackerLayoutCalculator>, 0x110
    __declspec(align(8)) uint8_t m_traceMap[0x10];   // hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator>, 0x118
    __declspec(align(8)) uint8_t m_traceText[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x128
    __declspec(align(8)) uint8_t m_typeText[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x138
    __declspec(align(8)) uint8_t m_memSysStatistics[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x148

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void *findBlock(const void *) const;
    void clear();
    const char *getTraceText(unsigned __int64) const;
};   // 0x158
