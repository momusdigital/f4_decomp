#include "f4_common.h"
#include "shared/IMemoryStore.h"
#include "types/BSCriticalSection.h"
extern void* imp_EnterCriticalSection;
extern void* imp_LeaveCriticalSection;
class BSAutoLockCS
{
public:
    BSCriticalSection* pLock;
    BSAutoLockCS(BSCriticalSection& arLock) { pLock = &arLock; ((void(__stdcall*)(void*))imp_EnterCriticalSection)(pLock); }
    ~BSAutoLockCS() { if (pLock) ((void(__stdcall*)(void*))imp_LeaveCriticalSection)(pLock); }
};
class BSSmallBlockAllocator;
namespace BSSmallBlockAllocatorUtil
{
struct BlockPage
{
    char unk00[0x1a];
    unsigned short usField;
};
struct Pool
{
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
    void* AllocateFromPage(BlockPage* apPage) throw();
private:
    void AddPage(BlockPage* apPage, char* apBuffer) throw();
public:
    friend class ::BSSmallBlockAllocator;
};
}
class BSSmallBlockAllocator : public IMemoryStore
{
public:
    char unk08[0x1200];
    BSCriticalSection Lock;
protected:
    void* AllocateFromPool(BSSmallBlockAllocatorUtil::Pool& arPool, bool abAddPages);
private:
    BSSmallBlockAllocatorUtil::BlockPage* AllocBlockPage(char*& arpBuffer, bool abAddPages) throw();
};
// src: PC_PDB_2019 0x141b1c640
void* BSSmallBlockAllocator::AllocateFromPool(BSSmallBlockAllocatorUtil::Pool& arPool, bool abAddPages)
{
    __declspec(align(16)) BSSmallBlockAllocatorUtil::BlockPage* __restrict pPage;
    if ((&arPool.TotalFreeBlocks)[0])
    {
        pPage = (&arPool.pCurrAlloc)[0];
        if (pPage == nullptr || !pPage->usField)
            pPage = (&arPool.pPageList)[0];
    }
    else
    {
        char* pbuffer = 0;
        {
            BSAutoLockCS kLock(Lock);
            pPage = AllocBlockPage(pbuffer, abAddPages);
        }
        if (pPage)
            arPool.AddPage(pPage, pbuffer);
    }
    if (!pPage)
        return 0;
    return arPool.AllocateFromPage(pPage);
}
