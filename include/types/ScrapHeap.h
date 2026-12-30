// ScrapHeap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IMemoryStore.h"

struct MemoryStats;

class ScrapHeap : public IMemoryStore
{
public:
    virtual ~ScrapHeap();
    virtual void *AllocateAlignImpl(unsigned __int64, unsigned int);
    virtual void DeallocateAlignImpl(void *&);
    virtual bool ContainsBlockImpl(const void *) const;
    void *Allocate(unsigned __int64, const char *, int, unsigned __int64);
    void *Allocate(unsigned __int64, unsigned __int64);
    void Deallocate(void *);
    virtual void GetMemoryStats(MemoryStats *);
    virtual unsigned __int64 Size(const void *) const;
    void ClearKeepPages();
    static unsigned int QMaxMemory();
    static void SetMaxMemory(unsigned int);
    void InsertFreeBlock(void *);
    void RemoveFreeBlock(void *);

    void *pSmallBlockA[6];   // ScrapHeap::FreeBlock *, 0x8
    void *pFreeList;   // ScrapHeap::FreeTreeNode *, 0x38
    void *pLastBlock;   // ScrapHeap::Block *, 0x40
    void *pBaseAddress;   // 0x48
    char *pEndAddress;   // 0x50
    char *pCommitEnd;   // 0x58
    unsigned __int64 ReserveSize;   // 0x60
    unsigned __int64 MinCommit;   // 0x68
    unsigned __int64 TotalAllocated;   // 0x70
    unsigned int KeepPagesRequest;   // 0x78
    unsigned int TotalFreeBlocks;   // 0x7c
    unsigned int FreeSmallBlocks;   // 0x80
    unsigned int TotalAllocatedBlocks;   // 0x84
    unsigned int PMPBarrier;   // 0x88

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsHeapOf(const void *) const;
    void SetKeepPages();
    void Clean();
    static unsigned int GetSmallBlockIndex(unsigned __int64);
    void *GetSuccessor(void *) const;
};   // 0x90
