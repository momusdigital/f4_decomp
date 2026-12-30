// hkFreeList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkMemoryAllocator;

class hkFreeList
{
public:
    void init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *, hkMemoryAllocator *);
    void *alloc();
    void freeAllMemory();
    int findGarbage();
    void walkMemory(void *, int, void *);
    static unsigned __int64 bestBlockSize(unsigned __int64, unsigned __int64);
    void *addSpace();
    unsigned __int64 _calcNumFreeElements() const;
    static unsigned __int64 _calcTotalNumElements(void *);
    unsigned __int64 _calcTotalNumElements() const;
    int _freeBlocks(void *);
    unsigned __int64 _calculateBlockAllocatedSize(void *) const;
    void _init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator *, hkMemoryAllocator *);
    static hkBool _compareElements(void *, void *);
    void _addBlockElements(void *);
    void _walkMemoryBlockList(void *, void *, int, void *);
    hkBool _checkFreeBlocks();
    unsigned int _calcBlockFree(void *);
    void _moveTopToFree();

    void *m_free;   // hkFreeList::Element *, 0x0
    unsigned __int64 m_elementSize;   // 0x8
    void *m_lastIncrementalBlock;   // hkFreeList::Block *, 0x10
    void *m_activeBlocks;   // hkFreeList::Block *, 0x18
    void *m_freeBlocks;   // hkFreeList::Block *, 0x20
    unsigned __int64 m_blockSize;   // 0x28
    unsigned __int64 m_align;   // 0x30
    unsigned __int64 m_numBlockElements;   // 0x38
    unsigned char *m_top;   // 0x40
    unsigned char *m_blockEnd;   // 0x48
    hkMemoryAllocator *m_elementAllocator;   // 0x50
    hkMemoryAllocator *m_blockAllocator;   // 0x58
    unsigned __int64 m_totalNumElements;   // 0x60
    unsigned __int64 m_numFreeElements;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void freeAll();
    hkBool incrementalFindGarbage(int, int &);
    void garbageCollect();
    int freeAllFreeBlocks();
    static int calcNumBlocks(void *);
};   // 0x70
