// BSSmallBlockAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IMemoryStore.h"
#include "types/BSCriticalSection.h"

class MemoryPoolStats;
struct MemoryStats;

class BSSmallBlockAllocator : public IMemoryStore
{
public:
    virtual ~BSSmallBlockAllocator();
    virtual void GetMemoryStats(MemoryStats *);
    virtual unsigned __int64 Size(const void *) const;
    bool GetPoolStats(MemoryPoolStats *, unsigned int) const;
    bool QBlockInStore(const void *) const;
    virtual void *AllocateAlignImpl(unsigned __int64, unsigned int);
    virtual void *TryAllocateImpl(unsigned __int64, unsigned int);
    virtual void DeallocateAlignImpl(void *&);
    virtual bool ContainsBlockImpl(const void *) const;
    void *BaseAllocate(unsigned __int64, unsigned int, bool);
    void RegisterUserPool(void *, unsigned int);
    void PopUnusedBlockPages();
    void *AllocBlockPage(char *&, bool);
    void FreeBlockPage(void *, bool);
    void FreeBlockPage(void *, void *, bool);

    __declspec(align(8)) uint8_t PoolA[0x1200];   // BSSmallBlockAllocator::Pool[4608], 0x8
    BSCriticalSection Lock;   // 0x1208
    unsigned int AddressSpaceSize;   // 0x1230
    char *pAllocBase;   // 0x1238
    char *pBlockPageCommitMin;   // 0x1240
    char *pBlockPageCommit;   // 0x1248
    void *pMegaBlockPageList;   // BSSmallBlockAllocator::MegaBlockPage *, 0x1250
    void *pMegaBlockCurrAlloc;   // BSSmallBlockAllocator::MegaBlockPage *, 0x1258
    unsigned int TotalFreeBlockPages;   // 0x1260
    bool bAllowDecommits;   // 0x1264

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QTotalPools() const;
    void RequestDecommit();
};   // 0x1268
