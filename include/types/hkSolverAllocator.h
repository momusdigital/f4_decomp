// hkSolverAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkCriticalSection.h"

class hkSolverAllocator : public hkMemoryAllocator
{
public:
    virtual ~hkSolverAllocator();
    void setBuffer(void *, int);
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    bool canAllocSingleBlock(int);
    int getBufferSize() const;
    virtual int getAllocatedSize(const void *, int) const;
    virtual void resetPeakMemoryStatistics();
    void *allocate(int &, bool);

    char *m_bufferStart;   // 0x8
    char *m_bufferEnd;   // 0x10
    char *m_currentEnd;   // 0x18
    int m_numAllocatedBlocks;   // 0x20
    unsigned __int64 m_peakUse;   // 0x28
    __declspec(align(8)) uint8_t m_freeElems[0x10];   // hkArrayBase<hkSolverAllocator::Element>, 0x30
    __declspec(align(8)) uint8_t m_elemsBuf[0x400];   // hkSolverAllocator::Element[1024], 0x40
    hkCriticalSection m_criticalSection;   // 0x440
};   // 0x468
