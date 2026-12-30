// Functions of bshavok/bhkThreadMemorySource in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/CriticalSection.h"
#include "types/HeapStats.h"
#include "types/HeapBlock.h"

// @f4 0x141e21cd0  bshavok/bhkThreadMemorySource.cpp:338
namespace ns_bhkThreadMemorySource_dtor {
extern "C" void MemoryManager_UpdateInitState(void* self, void* other);
extern "C" void* MemoryManager_QExternalHavokAllocator(void* self);
extern "C" void MemoryManager_SetExternalHavokAllocator(void* self, void* arg);
extern "C" void IMemoryHeap_dtor(void* self);
extern "C" void hkMemoryAllocator_dtor(void* self);
extern "C" void* imp_VirtualFree;
extern "C" void* imp_DeleteCriticalSection;
extern "C" uint8_t bhkThreadMemorySource_vftable_hkMemoryAllocator[];
extern "C" uint8_t bhkThreadMemorySource_vftable_IMemoryHeap[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

struct bhkThreadMemorySource {
    void* vtbl0;
    void* vtbl8;
    uint8_t unk10[0x60];
    void* pMemoryRoot;
};

extern "C" void bhkThreadMemorySource_dtor(bhkThreadMemorySource* self)
{
    self->vtbl0 = bhkThreadMemorySource_vftable_hkMemoryAllocator;
    self->vtbl8 = bhkThreadMemorySource_vftable_IMemoryHeap;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* rax = MemoryManager_QExternalHavokAllocator(MemoryManager_Instance_cbuffer);
    if (rax == &self->vtbl8) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_SetExternalHavokAllocator(MemoryManager_Instance_cbuffer, nullptr);
    }
    if (self->pMemoryRoot != nullptr) {
        reinterpret_cast<void(*)(void*, void*, uint32_t)>(imp_VirtualFree)(self->pMemoryRoot, nullptr, 0x8000U);
    }
    reinterpret_cast<void(*)(void*)>(imp_DeleteCriticalSection)(&self->unk10);
    IMemoryHeap_dtor(&self->vtbl8);
    hkMemoryAllocator_dtor(self);
}
}   // namespace ns_bhkThreadMemorySource_dtor

// @f4 0x141e21d90  bshavok/bhkThreadMemorySource.cpp:1504
namespace ns_bhkThreadMemorySource_blockAlloc {
class bhkThreadMemorySource;

void bhkThreadMemorySource_bufAlloc(bhkThreadMemorySource* object, const uint32_t* value);

// src: RTTI (slot 1 of bhkThreadMemorySource's vtable); the function's name is not known. Hands the 32-bit value it is
// given, by address, to bhkThreadMemorySource_bufAlloc.
void bhkThreadMemorySource_blockAlloc(bhkThreadMemorySource* object, uint32_t ainBytes)
{
    bhkThreadMemorySource_bufAlloc(object, &ainBytes);
}
}   // namespace ns_bhkThreadMemorySource_blockAlloc

// @f4 0x141e21db0  bshavok/bhkThreadMemorySource.cpp:1511
namespace ns_bhkThreadMemorySource_blockFree {
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t index);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct bhkThreadMemorySource {
    uint8_t unk00[0x78];
    void* pAllocBase;
    uint8_t unk80[0x20];
    void* pAddressSpaceEnd;
};

extern "C" void bhkThreadMemorySource_blockFree(bhkThreadMemorySource* self, void* apPtr, int ainBytes)
{
    if (apPtr >= self->pAllocBase && apPtr < self->pAddressSpaceEnd) {
        bhkThreadMemorySource_BaseFree(self, apPtr, static_cast<int64_t>(static_cast<int32_t>(ainBytes)));
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, true);
}
}   // namespace ns_bhkThreadMemorySource_blockFree

// @f4 0x141e21f70  bshavok/bhkThreadMemorySource.cpp:1552
namespace ns_bhkThreadMemorySource_bufFree {
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t index);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct bhkThreadMemorySource {
    uint8_t unk00[0x78];
    void* pAllocBase;
    uint8_t unk80[0x20];
    void* pAddressSpaceEnd;
};

extern "C" void bhkThreadMemorySource_bufFree(bhkThreadMemorySource* self, void* apPtr, int aiNumBytes)
{
    if (apPtr >= self->pAllocBase && apPtr < self->pAddressSpaceEnd) {
        bhkThreadMemorySource_BaseFree(self, apPtr, static_cast<int64_t>(static_cast<int32_t>(aiNumBytes)));
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, true);
}
}   // namespace ns_bhkThreadMemorySource_bufFree

// @f4 0x141e21fd0  bshavok/bhkThreadMemorySource.cpp:1561
namespace ns_bhkThreadMemorySource_bufRealloc {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);
extern "C" void bhkThreadMemorySource_BaseFree(void* self, void* ptr, int64_t size);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct bhkThreadMemorySource {
    uint8_t unk00[0x78];
    void* pAllocBase;
    uint8_t unk80[0x20];
    void* pAddressSpaceEnd;
};

extern "C" void* bhkThreadMemorySource_bufRealloc(bhkThreadMemorySource* self, void* pold, int32_t oldNumBytes, int& reqNumBytesInOut)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* buf = reinterpret_cast<void*(*)(void*, int32_t*)>(vtbl[3])(self, &reqNumBytesInOut);
    int32_t n = reqNumBytesInOut;
    if (oldNumBytes < n) {
        n = oldNumBytes;
    }
    memcpy_s(buf, static_cast<size_t>(n), pold, static_cast<size_t>(n));
    if (pold >= self->pAllocBase && pold < self->pAddressSpaceEnd) {
        bhkThreadMemorySource_BaseFree(self, pold, static_cast<int64_t>(oldNumBytes));
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pold, true);
    }
    return buf;
}
}   // namespace ns_bhkThreadMemorySource_bufRealloc

// @f4 0x141e22450  bshavok/bhkThreadMemorySource.cpp:1672
class bhkThreadMemorySource;

// src: RTTI (slot 8 of bhkThreadMemorySource's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkThreadMemorySource_getMemoryStatistics(bhkThreadMemorySource* object)
{
}

// @f4 0x141e22460  bshavok/bhkThreadMemorySource.cpp:1679
namespace ns_bhkThreadMemorySource_getAllocatedSize {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();
uint32_t MemoryManager_Size(MemoryManager*, void*) throw();

class bhkThreadMemorySource
{
public:
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree();
    virtual void bufRealloc();
    virtual void blockAllocBatch();
    virtual void blockFreeBatch();
    virtual void getMemoryStatistics();
    virtual uint32_t getAllocatedSize(void* ptr, int size);

    char pad08[0x70];
    char* begin;    // 0x78
    char pad80[0x20];
    char* end;      // 0xa0
};

uint32_t bhkThreadMemorySource::getAllocatedSize(void* apPtr, int ainBytes)
{
    if (apPtr >= begin && apPtr < end)
        return (ainBytes + 15) & ~15u;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Size(&MemoryManager_Instance_cbuffer, apPtr);
}
}   // namespace ns_bhkThreadMemorySource_getAllocatedSize

// @f4 0x141e224c0  bshavok/bhkThreadMemorySource.cpp:1735
namespace ns_bhkThreadMemorySource_AttemptMergeAndDecommit {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

struct bhkThreadMemorySource;
struct Guard
{
    void* cs;
    Guard(void* c) throw() : cs(c) { EnterCriticalSection(cs); }
    ~Guard() throw() { if (cs) LeaveCriticalSection(cs); }
};
struct HeapBlock
{
    uint64_t uiMemSize;        // 0x00
    char pad08[0x18];
    struct HeapBlock* Next() { HeapBlock* after = this + 1; return (HeapBlock*)((uint8_t*)after + (uiMemSize & 0x1fffffffffffffffULL)); }
    bool IsMarked() const { return (uiMemSize >> 62) & 1; }
};

void bhkThreadMemorySource_ClearFullPages(bhkThreadMemorySource* self, void* item) throw();
void bhkThreadMemorySource_MergeBlocksAdjacentToUpwards(bhkThreadMemorySource* self, HeapBlock* entry) throw();
void bhkThreadMemorySource_CleanEndBlocks(bhkThreadMemorySource* self) throw();

struct bhkThreadMemorySource
{
    char pad00[0x10];
    char lock[0x28];                // 0x10
    char* pRowA;                    // 0x38
    char pad40[0x20];
    HeapBlock* pFirstBlock;         // 0x60
    HeapBlock* pLastBlock;           // 0x68
    char pad70[0x50];
    uint32_t uiUsedRows;             // 0xc0

    void bhkThreadMemorySource_AttemptMergeAndDecommit();
};

void bhkThreadMemorySource::bhkThreadMemorySource_AttemptMergeAndDecommit()
{
    Guard guard(lock);
    uint32_t count = uiUsedRows;
    char* item = pRowA;
    if (count)
    {
        do
        {
            bhkThreadMemorySource_ClearFullPages(this, item);
            --count;
            item += 0x20;
        } while (count);
    }
    for (HeapBlock* e = pFirstBlock; e != pLastBlock; )
    {
        if (e->IsMarked())
            bhkThreadMemorySource_MergeBlocksAdjacentToUpwards(this, e);
        e = e->Next();
    }
    bhkThreadMemorySource_CleanEndBlocks(this);
}
}   // namespace ns_bhkThreadMemorySource_AttemptMergeAndDecommit

// @f4 0x141e22580  bshavok/bhkThreadMemorySource.cpp:1881
extern void* pname_bhkThreadMemorySource_3;

void* bhkThreadMemorySource_GetName()
{
    return pname_bhkThreadMemorySource_3;
}

// @f4 0x141e22590  bshavok/bhkThreadMemorySource.cpp:1886
class bhkThreadMemorySource;

unsigned int bhkThreadMemorySource_GetPageSize(const bhkThreadMemorySource*)
{
    return 0x40000u;
}

// @f4 0x141e225a0  bshavok/bhkThreadMemorySource.cpp:1762
uint64_t bhkThreadMemorySource_Size(void *, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint64_t *>(bytes - 0x20) &
         0x1fffffffffffffffULL;
}

// @f4 0x141e225c0  bshavok/bhkThreadMemorySource.cpp:1871
namespace ns_bhkThreadMemorySource_GetMemoryStats {
extern uint64_t pname_bhkThreadMemorySource_2;

struct bhkThreadMemorySource
{
    uint8_t unk00[0x70];
    int32_t field70;
    uint8_t unk74[0x04];
    int32_t field78;
    uint8_t unk7c[0x0c];
    int32_t field88;
    uint8_t unk8c[0x04];
    int32_t field90;
    uint8_t unk94[0x04];
    int32_t field98;
    uint8_t unk9c[0x14];
    int32_t fieldb0;
    uint8_t unkb4[0x08];
    int32_t iTotalFreeBlockPages;
    uint8_t unkc0[0x04];
    int32_t iTotalAllocated;
};

struct MemoryStats
{
    uint64_t pName;
    uint64_t uiUsedSize;
    uint64_t uiCommittedSize;
    uint64_t uiReservedSize;
    int32_t uiOverhead;
    uint8_t unk24[0x04];
    uint64_t uiFreeSize;
};

void bhkThreadMemorySource_GetMemoryStats(bhkThreadMemorySource* src, MemoryStats* apStats)
{
    apStats->pName = pname_bhkThreadMemorySource_2;
    apStats->uiUsedSize = (uint64_t)(uint32_t)src->iTotalFreeBlockPages;
    apStats->uiCommittedSize = (uint64_t)(uint32_t)(src->field98 - src->field90 - src->field70 + src->field88);
    apStats->uiReservedSize = (uint64_t)(uint32_t)src->fieldb0;
    apStats->uiOverhead = (src->iTotalAllocated << 5) + src->field78 - src->field70 + 0xd8;
    apStats->uiFreeSize = (uint64_t)(uint32_t)(src->field88 - (src->iTotalAllocated << 5) - src->field70 - src->iTotalFreeBlockPages);
}
}   // namespace ns_bhkThreadMemorySource_GetMemoryStats

// @f4 0x141e22640  bshavok/bhkThreadMemorySource.cpp:1767
namespace ns_bhkThreadMemorySource_Allocate {
struct BSCriticalSection { uint8_t pad[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(BSCriticalSection* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(BSCriticalSection* lpCriticalSection);

struct AutoCriticalSection
{
    BSCriticalSection* pSection;
    void Lock(BSCriticalSection* apSection) { pSection = apSection; EnterCriticalSection(pSection); }
    void Unlock() { if (pSection) LeaveCriticalSection(pSection); }
};

struct HeapBlock
{
    union { uint64_t uiHeader; uint32_t uiSize; };
    uint8_t pad08[0x18];
};

class bhkThreadMemorySource;
extern "C" HeapBlock* bhkThreadMemorySource_RequestHeapBlock(bhkThreadMemorySource* apThis, int32_t aiSize);
extern "C" bool bhkThreadMemorySource_TryUseBlockForAllocation(bhkThreadMemorySource* apThis, HeapBlock* apBlock, uint64_t aiSize, int32_t aiMinSplit);
extern "C" HeapBlock* bhkThreadMemorySource_ExtendUsedSpace(bhkThreadMemorySource* apThis, uint64_t aiSize);

class BaseAllocator { public: virtual ~BaseAllocator(); };
class IMemoryStoreBase { public: virtual void* Allocate(uint64_t aiSize, uint32_t auiAlign) = 0; };

class bhkThreadMemorySource : public BaseAllocator, public IMemoryStoreBase
{
public:
    BSCriticalSection kLock;
    uint8_t pad38[0x8C];
    uint32_t uiUsedSpace;
    virtual void* Allocate(uint64_t aiSize, uint32_t);
};

// src: PC_PDB_2019 0x141e22640
void* bhkThreadMemorySource::Allocate(uint64_t aiSize, uint32_t)
{
    AutoCriticalSection kLockGuard;
    kLockGuard.Lock(&kLock);
    bhkThreadMemorySource* pSelf = this;
    void* pResult = 0;
    HeapBlock* pBlock = bhkThreadMemorySource_RequestHeapBlock(pSelf, static_cast<int32_t>(aiSize));
    if (!pBlock || !bhkThreadMemorySource_TryUseBlockForAllocation(pSelf, pBlock, aiSize, 0x40))
        pBlock = bhkThreadMemorySource_ExtendUsedSpace(pSelf, aiSize);
    if (pBlock)
    {
        pBlock->uiHeader &= 0xBFFFFFFFFFFFFFFFULL;
        pSelf->uiUsedSpace += pBlock->uiSize;
        pResult = pBlock + 1;
    }
    kLockGuard.Unlock();
    return pResult;
}
}   // namespace ns_bhkThreadMemorySource_Allocate

// @f4 0x141e22700  bshavok/bhkThreadMemorySource.cpp:1777
namespace ns_bhkThreadMemorySource_Deallocate {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section) throw();
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section) throw();


struct BSCriticalSection
{
    explicit BSCriticalSection(CriticalSection* s) throw() : section(s) { EnterCriticalSection(section); }
    ~BSCriticalSection() throw()
    {
        if (section)
            LeaveCriticalSection(section);
    }

    CriticalSection* section;
};


class bhkThreadMemorySource;

class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    void bhkThreadMemorySource_Deallocate(void* apMem);

    CriticalSection Lock;     // 0x10 of bhkThreadMemorySource
    char pad30[0xd8 - 0x38];
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap
{
public:
private:
    friend class IMemoryHeap;
    void BaseNonRowBlockFree(void* apMem) throw();
};

void IMemoryHeap::bhkThreadMemorySource_Deallocate(void* apMem)
{
    bhkThreadMemorySource* self = (bhkThreadMemorySource*)((char*)this - 8);
    BSCriticalSection guard(&Lock);
    self->BaseNonRowBlockFree(apMem);
}
}   // namespace ns_bhkThreadMemorySource_Deallocate

// @f4 0x141e22760  bshavok/bhkThreadMemorySource.cpp:1782
namespace ns_bhkThreadMemorySource_PointerInHeap {
class bhkThreadMemorySource
{
public:
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree();
    virtual void bufRealloc();
    virtual void blockAllocBatch();
    virtual void blockFreeBatch();
    virtual void getMemoryStatistics();
    virtual void getAllocatedSize();
    virtual bool Owns(void* ptr);

    char pad08[0x68];
    char* begin;    // 0x70
    char pad78[0x20];
    char* end;      // 0x98
};

bool bhkThreadMemorySource::Owns(void* apPointer)
{
    return apPointer >= begin && apPointer < end;
}
}   // namespace ns_bhkThreadMemorySource_PointerInHeap

// @f4 0x141e22780  bshavok/bhkThreadMemorySource.cpp:1786
extern "C" uint64_t bhkThreadMemorySource_TotalSize(void* unk_rcx, uint64_t* unk_rdx_minus_0x20)
{
    uint64_t value = unk_rdx_minus_0x20[-4];
    uint64_t mask = 0x1fffffffffffffff;

    return value & mask;
}

// @f4 0x141e227a0  bshavok/bhkThreadMemorySource.cpp:1791
namespace ns_bhkThreadMemorySource_GetHeapStats {
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION {
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

// src: PC_PDB_2019 0x141e227a0


struct HeapBlock {
	unsigned __int64 uiMemSize;
	HeapBlock* pPrevious;
	HeapBlock* pFreeOrUsed;
	HeapBlock* pNextFree;

	unsigned __int64 GetSize() const { return uiMemSize & 0x1fffffffffffffffull; }
	HeapBlock* GetNext() { return (HeapBlock*)((char*)(this + 1) + GetSize()); }
	bool IsFree() const { return ((uiMemSize >> 62) & 1) != 0; }
	bool IsMega() const { return ((uiMemSize >> 61) & 1) != 0; }
};

struct BSCriticalSection {
	_RTL_CRITICAL_SECTION CriticalSection;
};

struct BSAutoLockCS {
	BSCriticalSection* m_lock;
	BSAutoLockCS(BSCriticalSection* aLock) : m_lock(aLock) { EnterCriticalSection(&m_lock->CriticalSection); }
	~BSAutoLockCS() { if (m_lock) LeaveCriticalSection(&m_lock->CriticalSection); }
};

extern const char* pname_bhkThreadMemorySource;

class bhkThreadMemorySource {
public:
	virtual void GetHeapStats(HeapStats* apStats, bool abFullBlockInfo);

	BSCriticalSection Lock;
	void* pRowA;
	void* pSmallRowIndexA;
	void* pLargeRowIndexA;
	void* pListA;
	void* pLargeFreeTreeA;
	HeapBlock* pFirstBlock;
	HeapBlock* pLastBlock;
	HeapBlock* pMemoryRoot;
	char* pAllocBase;
	char* pBlockStart;
	char* pAllocEnd;
	char* pCommitEnd;
	char* pBlockPageCommit;
	char* pAddressSpaceEnd;
	void* pMegaBlockPageList;
	void* pCurrMegaBlockPageAlloc;
	int iAddressSpaceSize;
	int iTotalFreeBlockPages;
	unsigned int uiUsedRows;
	int iTotalAllocated;
	int iTotalFreeBlocks;
	int iTotalBlocks;
	bool bAllowDecommits;
};

void bhkThreadMemorySource::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo)
{
	BSAutoLockCS kLock(&Lock);

	apStats->pHeapName = pname_bhkThreadMemorySource;
	apStats->MemHeapSize = iAddressSpaceSize;
	apStats->MemHeapCommitted = (unsigned __int64)(pAddressSpaceEnd - pBlockPageCommit) - (unsigned __int64)pAllocBase + (unsigned __int64)pCommitEnd;
	apStats->iMemAllocatedToBlocks = iTotalAllocated;
	apStats->iNumBlocks = iTotalBlocks;
	apStats->iNumFreeBlocks = iTotalFreeBlocks;
	apStats->iHeapOverhead = 0xd8;
	apStats->iFreeListOverhead = (unsigned __int64)(pBlockStart - pAllocBase);
	apStats->iBlockOverhead = iTotalBlocks * 32;
	HeapBlock* pBlock = pFirstBlock;
	apStats->iMemFreeInBlocks = (unsigned __int64)pCommitEnd - ((long long)(iTotalBlocks - iTotalFreeBlocks) << 5) - iTotalAllocated - (unsigned __int64)pBlockStart;
	apStats->iMemUsedInBlocks = ((long long)(iTotalBlocks - iTotalFreeBlocks) << 5) + iTotalAllocated;
	apStats->iSmallestFreeBlock = 0xfffffff;
	apStats->iLargestFreeBlock = 0;

	if (abFullBlockInfo) {
		apStats->iMemFreeInBlocks = 0;
		apStats->iMemUsedInBlocks = 0;
		if (pBlock) {
			do {
				unsigned __int64 size = pBlock->GetSize();
				if (pBlock->IsFree()) {
					apStats->iMemFreeInBlocks += size + 32;
					if (size < apStats->iSmallestFreeBlock)
						apStats->iSmallestFreeBlock = size;
					if (size > apStats->iLargestFreeBlock)
						apStats->iLargestFreeBlock = size;
					if (pBlock->IsMega())
						apStats->MemHeapCommitted -= (((unsigned int)size + 32 + (unsigned int)(size_t)pBlock) & 0xfffc0000) - (((unsigned int)(size_t)pBlock + 0x3ffff) & 0xfffc0000);
				} else {
					apStats->iMemUsedInBlocks += size + 32;
				}
				if (pBlock == pLastBlock)
					break;
				pBlock = pBlock->GetNext();
			} while (pBlock);
		}
		if (apStats->iNumFreeBlocks == 0)
			apStats->iSmallestFreeBlock = 0;
	}
	apStats->iTotalFree = apStats->iMemFreeInBlocks - apStats->iMemAllocatedToBlocks + apStats->MemHeapSize;
}
}   // namespace ns_bhkThreadMemorySource_GetHeapStats

// @f4 0x141e22990  bshavok/bhkThreadMemorySource.cpp:1863
namespace ns_bhkThreadMemorySource_ShouldTrySmallBlockPools {
class bhkThreadMemorySource;

// src: RTTI (slot 13 of bhkThreadMemorySource's vtable); the function's name is not known. Answers whether a block of
// the given size is small enough (at most 0x200 bytes) for this source.
bool bhkThreadMemorySource_ShouldTrySmallBlockPools(bhkThreadMemorySource* object, size_t auiSize)
{
    return auiSize <= 0x200;
}
}   // namespace ns_bhkThreadMemorySource_ShouldTrySmallBlockPools

// @f4 0x141e229b0  bshavok/bhkThreadMemorySource.cpp:122
uint64_t bhkThreadMemorySource_BlockPage_PopBlock(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value2;
    *reinterpret_cast<uint16_t*>(self + 0x1a) = (*reinterpret_cast<const uint16_t*>(self + 0x1a) + static_cast<uint16_t>(0xffff));
    return value1;
}

// @f4 0x141e229d0  bshavok/bhkThreadMemorySource.cpp:132
struct FreeList {
    char unused0[0x10];
    void* head;
    char unused18[2];
    uint16_t count;
};

// Pushes a free block onto the list: links it to the old head, counts it and makes it the new head.
void bhkThreadMemorySource_BlockPage_PushBlock(FreeList* list, void** block)
{
    *block = list->head;
    ++list->count;
    list->head = block;
}

// @f4 0x141e229f0  bshavok/bhkThreadMemorySource.cpp:171
struct Node {
    Node* next;
    Node* prev;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint16_t unk1a;
    uint32_t unk1c;
};

struct List {
    Node* head;
    Node* tail;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void bhkThreadMemorySource_Row_RemoveFullPage(List* self, Node* node)
{
    Node* next = node->prev;
    if (next == node) {
        self->head = nullptr;
        self->tail = nullptr;
    } else {
        if (node == self->tail) {
            self->tail = nullptr;
        }
        if (node == self->head) {
            self->head = next;
        }
        Node* prev = node->next;
        next->next = prev;
        Node* prev2 = node->next;
        prev2->prev = next;
    }
    uint32_t size = node->unk18;
    node->prev = nullptr;
    node->next = nullptr;
    self->unk10 -= size;
    self->unk18 += 0xFFFFE000U;
}

// @f4 0x141e22a40  bshavok/bhkThreadMemorySource.cpp:230
struct bhkThreadMemorySource_Row_AddPage_Item {
    bhkThreadMemorySource_Row_AddPage_Item* next;
};

struct bhkThreadMemorySource_Row_AddPage_Block {
    bhkThreadMemorySource_Row_AddPage_Block* next;
    bhkThreadMemorySource_Row_AddPage_Block* prev;
    bhkThreadMemorySource_Row_AddPage_Item* freeItems;
    uint16_t itemCount;
    uint16_t freeCount;
};

struct bhkThreadMemorySource_Row_AddPage_Pool {
    bhkThreadMemorySource_Row_AddPage_Block* head;
    bhkThreadMemorySource_Row_AddPage_Block* current;
    uint32_t freeTotal;
    uint32_t pad;
    uint32_t totalBytes;
    int32_t itemSize;
};

// Links a fresh block into the pool's block ring and threads its memory into a list of free items.
void bhkThreadMemorySource_Row_AddPage(bhkThreadMemorySource_Row_AddPage_Pool* pool, bhkThreadMemorySource_Row_AddPage_Block* block, int bytes, bhkThreadMemorySource_Row_AddPage_Item* memory)
{
    pool->totalBytes += 0x2000;
    if (pool->head) {
        block->prev = pool->head;
        block->next = pool->head->next;
        pool->head->next->prev = block;
        pool->head->next = block;
    } else {
        block->next = block;
        block->prev = block;
    }
    bhkThreadMemorySource_Row_AddPage_Item* freeItems = 0;
    uint16_t count = 0;
    while (bytes >= pool->itemSize) {
        memory->next = freeItems;
        freeItems = memory;
        bytes -= pool->itemSize;
        memory = (bhkThreadMemorySource_Row_AddPage_Item*)((char*)memory + pool->itemSize);
        ++count;
    }
    block->freeItems = freeItems;
    block->freeCount = count;
    block->itemCount = count;
    pool->current = block;
    pool->freeTotal += count;
    pool->head = block;
}

// @f4 0x141e22bf0  bshavok/bhkThreadMemorySource.cpp:387
namespace ns_bhkThreadMemorySource_ConstructTables {
struct HeapBlock;
struct HeapBlockFreeHead;

class bhkThreadMemorySource
{
    struct Row
    {
        HeapBlock* pFreeBlock;
        HeapBlock* pFirstBlock;
        HeapBlock* pLastBlock;
        unsigned int uiFreeBlocks;
        unsigned int uiBlockSize;
    };

    unsigned char allocatorBasesAndLock[0x38];
    Row* pRowA;
    unsigned short* pSmallRowIndexA;
    unsigned short* pLargeRowIndexA;
    HeapBlock** pListA;
    HeapBlockFreeHead** pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    void* pMemoryRoot;
    char* pAllocBase;
    char* pBlockStart;
    char* pAllocEnd;
    char* pCommitEnd;
    char* pBlockPageCommit;
    char* pAddressSpaceEnd;
    unsigned char megaBlockPages[0x10];
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;

    void ConstructTables();

    void AddRow(unsigned int blockSize)
    {
        memset(pRowA + uiUsedRows, 0, sizeof(Row));
        pRowA[uiUsedRows].uiBlockSize = blockSize;
        ++uiUsedRows;
    }
};

// src: PC_PDB_2019 0x141e22bf0
void bhkThreadMemorySource::ConstructTables()
{
    const unsigned int smallCount = 41;
    const unsigned int largeCount = 8;
    pSmallRowIndexA = reinterpret_cast<unsigned short*>(pAllocBase);
    pLargeRowIndexA = pSmallRowIndexA + smallCount;
    char* cursor = reinterpret_cast<char*>(
        (reinterpret_cast<uintptr_t>(pLargeRowIndexA + largeCount) + 7) & ~uintptr_t(7));
    pRowA = reinterpret_cast<Row*>(cursor);

    unsigned int remaining = smallCount;
    unsigned int previousSmallRow = smallCount;
    for (; remaining != 0; --remaining)
    {
        const size_t smallIndex = size_t(remaining) - 1;
        size_t size = smallIndex << 4;
        size_t alignment;
        if (size > 512)
        {
            size = 640;
            alignment = 128;
        }
        else if (size == 512)
            alignment = 128;
        else if (size >= 256)
            alignment = 64;
        else
            alignment = size >= 64 ? 32 : 16;

        const size_t blockSize = (size - 1 + alignment) & ~(alignment - 1);
        const unsigned int row = static_cast<unsigned int>(blockSize >> 4);
        if (row != previousSmallRow)
        {
            AddRow(static_cast<unsigned int>(blockSize));
            cursor += sizeof(Row);
            previousSmallRow = row;
        }

        const unsigned short rowIndex = static_cast<unsigned short>(uiUsedRows) - 1;
        unsigned short* table = pSmallRowIndexA;
        table[smallIndex] = rowIndex;
    }

    remaining = largeCount;
    unsigned int previousLargeRow = largeCount;
    for (; remaining != 0; --remaining)
    {
        const size_t size = size_t(remaining) << 10;
        size_t blockSize;
        if (size > 4096)
            blockSize = 8192;
        else if (size > 2048)
            blockSize = 4096;
        else
            blockSize = size > 1024 ? 2048 : 1024;

        const unsigned int row = (static_cast<unsigned int>(blockSize) - 1) >> 10;
        if (row != previousLargeRow)
        {
            AddRow(static_cast<unsigned int>(blockSize));
            cursor += sizeof(Row);
            previousLargeRow = row;
        }

        const unsigned short rowIndex = static_cast<unsigned short>(uiUsedRows) - 1;
        pLargeRowIndexA[remaining - 1] = rowIndex;
    }

    pListA = reinterpret_cast<HeapBlock**>(cursor);
    cursor += smallCount * sizeof(*pListA);
    char* listStart = reinterpret_cast<char*>(pListA);
    memset(listStart, 0, cursor - listStart);

    pLargeFreeTreeA = reinterpret_cast<HeapBlockFreeHead**>(cursor);
    cursor += 32 * sizeof(*pLargeFreeTreeA);
    char* treeStart = reinterpret_cast<char*>(pLargeFreeTreeA);
    memset(treeStart, 0, cursor - treeStart);

    pBlockStart = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(cursor) + 127) & ~uintptr_t(127));
    pAllocEnd = pBlockStart;
}
}   // namespace ns_bhkThreadMemorySource_ConstructTables

// @f4 0x141e22e20  bshavok/bhkThreadMemorySource.cpp:916
namespace ns_bhkThreadMemorySource_RequestHeapBlock {
struct HeapBlock;          // src: PDB 1.10.155
struct HeapBlockFreeHead;  // src: PDB 1.10.155

// Header in front of every block the thread memory source hands out.
struct HeapBlock  // src: PDB 1.10.155
{
    unsigned __int64 uiMemSize;
    HeapBlock* pPrevious;
    union
    {
        struct { HeapBlock* pPrevFree; } Free;
        struct
        {
            unsigned int uiMemContext : 8;
            unsigned int uiStackTrace : 22;
            unsigned int uiCheckPoint : 2;
        } Used;
    } FreeOrUsed;
    HeapBlock* pNextFree;

    // Marks a block that carries a stack trace request on its current context.
    bool IsContinuation() const  // src: reasoned
    {
        return ((uiMemSize >> 61) & 1) != 0;
    }
};

// First free block of a run; also a node of the large free tree.
struct HeapBlockFreeHead : HeapBlock  // src: PDB 1.10.155
{
    unsigned __int64 uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;
};

// Per-thread block cache in front of the main Havok memory source.
struct bhkThreadMemorySource  // src: PDB 1.10.155
{
    char m_header[0x50];                  // allocator bases, lock and row index tables
    HeapBlock** pListA;                   // 0x50  free block heads by sixteen-byte row
    HeapBlockFreeHead** pLargeFreeTreeA;  // 0x58  free trees by kilobyte row
    HeapBlock* pFirstBlock;               // 0x60
    HeapBlock* pLastBlock;                // 0x68
    void* pMemoryRoot;                    // 0x70
    char* pAllocBase;                     // 0x78
    char* pBlockStart;                    // 0x80
    char* pAllocEnd;                      // 0x88

private:
    HeapBlock* RequestHeapBlock(int ainBytes);  // src: PC_PDB_2019 0x141e22e20
};

HeapBlockFreeHead* HeapBlockFreeHead_TreeSearch(HeapBlockFreeHead* pNode, unsigned __int64 uiBytes);

// src: PC_PDB_2019 0x141e22e20
HeapBlock* bhkThreadMemorySource::RequestHeapBlock(int ainBytes)
{
    unsigned __int64 uiBytes = ainBytes;
    HeapBlock* pResult = nullptr;
    __int64 iRow = (int)((uiBytes + 15) >> 4);

    // Small blocks: first non-empty free list at or above the requested row.
    if (iRow < 41)
    {
        HeapBlock** ppFree = &this->pListA[iRow];
        do
        {
            pResult = *ppFree;
            ++iRow;
            ++ppFree;
            if (pResult != nullptr)
                return pResult;
        } while (iRow < 41);
    }

    // Large blocks: search the free trees, starting at the tree for this size.
    int iBit = 0;
    _BitScanReverse((unsigned long*)&iBit, (unsigned long)((uiBytes + 1023) >> 10));
    __int64 iTree = iBit;
    HeapBlockFreeHead* pRun;
    HeapBlockFreeHead* pRunStart;
    do
    {
        pRun = HeapBlockFreeHead_TreeSearch(this->pLargeFreeTreeA[iTree], uiBytes);
        pRunStart = pRun;
        if (pRun != nullptr)
            goto ScanRun;
    } while (++iTree < 32);
    goto Done;

ScanRun:
    for (HeapBlock* pBlock = pRun; pBlock != nullptr; pBlock = pBlock->pNextFree)
    {
        // The first block of the run and a traced block each score one higher;
        // an offset of all ones marks a block that must not be handed out.
        unsigned int uiOffset = (unsigned int)(__int64)pBlock - (unsigned int)(__int64)this->pBlockStart;
        if (pBlock == pRunStart)
            ++uiOffset;
        if (pBlock->IsContinuation())
            ++uiOffset;
        if (uiOffset < 0xFFFFFFFFu)
            pResult = pBlock;
    }

Done:
    return pResult;
}
}   // namespace ns_bhkThreadMemorySource_RequestHeapBlock

// @f4 0x141e22f10  bshavok/bhkThreadMemorySource.cpp:761
namespace ns_bhkThreadMemorySource_TryUseBlockForAllocation {
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *lpAddress, unsigned __int64 dwSize,
                                                             unsigned long flAllocationType, unsigned long flProtect);

extern BSFixedString AllocNameC_bhkThreadMemorySource;

class HeapBlock {
public:
  enum : unsigned __int64 {
    SIZE_MASK = 0x1fffffffffffffffULL,
    FLAG_MASK = 0xe000000000000000ULL,
    UNCOMMITTED = 0x2000000000000000ULL,
  };
  unsigned __int64 uiSizeAndFlags;
  HeapBlock *pPrevBlock;
  void *pad10[2];

  unsigned __int64 GetSize() const { return uiSizeAndFlags & SIZE_MASK; }
  char *GetData() { return reinterpret_cast<char *>(this + 1); }
  HeapBlock *GetNextBlock() { return reinterpret_cast<HeapBlock *>(GetData() + GetSize()); }
  void InitAsFree(unsigned __int64 aiSize);
};

class bhkThreadMemorySource {
public:
  char pad00[0x68];
  HeapBlock *pLastBlock;
  char pad70[0xcc - 0x70];
  int iTotalBlocks;
  bool bAllowDecommits;

private:
  void RemoveFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
  void AddFreeBlock(HeapBlock *apBlock, unsigned __int64 ainBytes);
  void MergeBlocksAdjacentToUpwards(HeapBlock *apBlock);
  void DecommitPages(HeapBlock *apBlock);
  void CleanEndBlocks();
  bool TryCommitPages(HeapBlock *apBlock);
  bool TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin);
};

static __forceinline char *AlignUp(char *p) {
  return reinterpret_cast<char *>((reinterpret_cast<unsigned __int64>(p) + 0x3ffff) & ~0x3ffffULL);
}
static __forceinline char *AlignDown(char *p) {
  return reinterpret_cast<char *>(reinterpret_cast<unsigned __int64>(p) & ~0x3ffffULL);
}
// src: PC_PDB_2019 0x141e22f10
bool bhkThreadMemorySource::TryUseBlockForAllocation(HeapBlock *apBlock, unsigned __int64 ainBytes, int aiSplitMin) {
  bool bResult = false;
  int iSize = static_cast<int>(apBlock->GetSize());
  unsigned __int64 uiRemaining = iSize - ainBytes;
  RemoveFreeBlock(apBlock, iSize);
  if (static_cast<unsigned int>(uiRemaining) >= aiSplitMin + sizeof(HeapBlock)) {
    HeapBlock *pNewBlock = reinterpret_cast<HeapBlock *>(apBlock->GetData() + ainBytes);
    unsigned __int64 uiNewSize = uiRemaining - sizeof(HeapBlock);
    unsigned __int64 uiUncommitted = apBlock->uiSizeAndFlags & HeapBlock::UNCOMMITTED;
    bool bCommitted = true;
    if (uiUncommitted) {
      char *pEnd = apBlock->GetData() + iSize;
      char *pNewEnd = pNewBlock->GetData() + sizeof(HeapBlock);
      char *pCommitEnd = AlignUp(pEnd < pNewEnd ? pEnd : pNewEnd);
      char *pCommitStart = AlignDown(reinterpret_cast<char *>(apBlock));
      AllocNameC_bhkThreadMemorySource.QString();
      if (!VirtualAlloc(pCommitStart, pCommitEnd - pCommitStart, 0x1000, 4)) {
        bCommitted = false;
      } else {
        if (pCommitEnd == reinterpret_cast<char *>(pNewBlock) + uiRemaining)
          uiUncommitted = 0;
        apBlock->uiSizeAndFlags &= ~HeapBlock::UNCOMMITTED;
      }
    }
    if (bCommitted) {
      pNewBlock->InitAsFree(uiNewSize);
      pNewBlock->pPrevBlock = apBlock;
      pNewBlock->uiSizeAndFlags |= uiUncommitted & HeapBlock::UNCOMMITTED;
      if (apBlock == pLastBlock)
        pLastBlock = pNewBlock;
      else
        pNewBlock->GetNextBlock()->pPrevBlock = pNewBlock;
      AddFreeBlock(pNewBlock, uiNewSize);
      ++iTotalBlocks;
      apBlock->uiSizeAndFlags &= HeapBlock::FLAG_MASK;
      apBlock->uiSizeAndFlags |= ainBytes;
      MergeBlocksAdjacentToUpwards(pNewBlock);
      if (bAllowDecommits)
        DecommitPages(pNewBlock);
      CleanEndBlocks();
      bResult = true;
    }
  } else {
    bResult = TryCommitPages(apBlock);
  }
  if (!bResult)
    AddFreeBlock(apBlock, iSize);
  return bResult;
}
}   // namespace ns_bhkThreadMemorySource_TryUseBlockForAllocation

// @f4 0x141e23290  bshavok/bhkThreadMemorySource.cpp:990
namespace ns_bhkThreadMemorySource_BaseNonRowBlockAllocate {
// The header of a block of memory; the payload starts 0x20 bytes in.
struct Block {
    union {
        uint64_t header;
        uint32_t size;
    };
};

struct bhkThreadMemorySource;
Block* bhkThreadMemorySource_RequestHeapBlock(bhkThreadMemorySource* heap) throw();
bool bhkThreadMemorySource_TryUseBlockForAllocation(bhkThreadMemorySource* heap, Block* block, size_t size, uint32_t alignment) throw();
Block* bhkThreadMemorySource_ExtendUsedSpace(bhkThreadMemorySource* heap, size_t size) throw();

struct bhkThreadMemorySource {
    void* bhkThreadMemorySource_BaseNonRowBlockAllocate(size_t size, uint32_t* granted) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t Lock_CriticalSection_DebugInfo;
    uint64_t unk18;
    uint64_t Lock_CriticalSection_OwningThread;
    uint64_t Lock_CriticalSection_LockSemaphore;
    uint64_t Lock_CriticalSection_SpinCount;
    uint64_t pRowA;
    uint64_t pSmallRowIndexA;
    uint64_t pLargeRowIndexA;
    uint64_t pListA;
    uint64_t pLargeFreeTreeA;
    uint64_t pFirstBlock;
    uint64_t pLastBlock;
    uint64_t pMemoryRoot;
    uint64_t pAllocBase;
    uint64_t pBlockStart;
    uint64_t pAllocEnd;
    uint64_t pCommitEnd;
    uint64_t pBlockPageCommit;
    uint64_t pAddressSpaceEnd;
    uint64_t pMegaBlockPageList;
    uint64_t pCurrMegaBlockPageAlloc;
    uint64_t unkB8;
    uint32_t uiUsedRows;
    uint32_t iTotalAllocated;
};

// Gets a block that fits the request, marks it taken, and returns its payload; null when none could be had.
void* bhkThreadMemorySource::bhkThreadMemorySource_BaseNonRowBlockAllocate(size_t ainBytes, uint32_t* arOutBytes) throw()
{
    Block* block = bhkThreadMemorySource_RequestHeapBlock(this);
    if (!block || !bhkThreadMemorySource_TryUseBlockForAllocation(this, block, ainBytes, 0x40)) {
        block = bhkThreadMemorySource_ExtendUsedSpace(this, ainBytes);
    }
    void* result;
    if (block) {
        block->header &= 0xBFFFFFFFFFFFFFFFULL;
        uint32_t blockSize = block->size;
        *arOutBytes = blockSize;
        iTotalAllocated += blockSize;
        result = reinterpret_cast<uint8_t*>(block) + 0x20;
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_bhkThreadMemorySource_BaseNonRowBlockAllocate

// @f4 0x141e23330  bshavok/bhkThreadMemorySource.cpp:1014
namespace ns_bhkThreadMemorySource_BaseRowBlockAllocate {
class bhkThreadMemorySource
{
public:
    struct BlockPage
    {
        BlockPage* pPrev;              // 00
        BlockPage* pNext;              // 08
        void* pFreeList;               // 10
        unsigned short usTotalBlocks;  // 18
        unsigned short usFreeBlocks;   // 1A
    };

    struct Row
    {
        BlockPage* pPageList;  // 00
        BlockPage* pCurrPage;  // 08
        int iFreeBlocks;       // 10
        int iUsedBlocks;       // 14
        int iTotalBytes;       // 18
        int iBlockSize;        // 1C
    };

private:
    BlockPage* AllocBlockPage(char*& arpOutBuffer, bool abAddPages);
    void* BaseRowBlockAllocate(Row& arRow, int& arOutBytes, bool abAddPages);
};

static __forceinline void AddPageToRow(bhkThreadMemorySource::Row& arRow, bhkThreadMemorySource::BlockPage* apPage)
{
    if (arRow.pPageList)
    {
        apPage->pNext = arRow.pPageList;
        apPage->pPrev = arRow.pPageList->pPrev;
        arRow.pPageList->pPrev->pNext = apPage;
        arRow.pPageList->pPrev = apPage;
    }
    else
    {
        apPage->pNext = apPage;
        apPage->pPrev = apPage;
        arRow.pPageList = apPage;
    }
}

static __forceinline void BuildFreeList(bhkThreadMemorySource::Row& arRow, bhkThreadMemorySource::BlockPage* apPage, char* apBuffer)
{
    void* pFree = 0;
    unsigned short usCount = 0;
    int iRemaining = 0x2000;
    while (iRemaining >= arRow.iBlockSize)
    {
        *(void**)apBuffer = pFree;
        pFree = apBuffer;
        iRemaining -= arRow.iBlockSize;
        apBuffer += arRow.iBlockSize;
        ++usCount;
    }
    apPage->pFreeList = pFree;
    apPage->usFreeBlocks = usCount;
    apPage->usTotalBlocks = usCount;
    arRow.pCurrPage = apPage;
    arRow.pPageList = apPage;
    arRow.iFreeBlocks += usCount;
}

// src: PC_PDB_2019 0x141e23330
void* bhkThreadMemorySource::BaseRowBlockAllocate(Row& arRow, int& arOutBytes, bool abAddPages)
{
    void* pResult = 0;
    BlockPage* pPage;
    if (arRow.iFreeBlocks != 0)
    {
        pPage = arRow.pCurrPage;
        if (!pPage)
        {
            BlockPage* pHead = arRow.pPageList;
            pPage = pHead;
            for (BlockPage* pIter = pHead->pNext; pIter != pHead; pIter = pIter->pNext)
            {
                if (pIter->usFreeBlocks == 0)
                    break;
                if (pIter->usFreeBlocks < pPage->usFreeBlocks
                    || (pIter->usFreeBlocks == pPage->usFreeBlocks && pIter > pPage))
                    pPage = pIter;
            }
        }
    }
    else
    {
        char* pbuffer = 0;
        pPage = AllocBlockPage(pbuffer, abAddPages);
        if (pPage)
        {
            arRow.iTotalBytes += 0x2000;
            if (arRow.pPageList)
            {
                pPage->pNext = arRow.pPageList;
                pPage->pPrev = arRow.pPageList->pPrev;
                arRow.pPageList->pPrev->pNext = pPage;
                arRow.pPageList->pPrev = pPage;
            }
            else
            {
                pPage->pPrev = pPage;
                pPage->pNext = pPage;
            }
            BuildFreeList(arRow, pPage, pbuffer);
        }
    }
    if (pPage)
    {
        pResult = pPage->pFreeList;
        pPage->pFreeList = *(void**)pResult;
        --pPage->usFreeBlocks;
        --arRow.iFreeBlocks;
        ++arRow.iUsedBlocks;
        arOutBytes = arRow.iBlockSize;
        if (pPage->usFreeBlocks == 0)
        {
            BlockPage* pNext = pPage->pNext;
            if (pNext == pPage)
            {
                arRow.pPageList = 0;
                arRow.pCurrPage = 0;
            }
            else
            {
                if (pPage == arRow.pCurrPage)
                    arRow.pCurrPage = 0;
                if (pPage == arRow.pPageList)
                    arRow.pPageList = pNext;
                pNext->pPrev = pPage->pPrev;
                pPage->pPrev->pNext = pNext;
            }
            pPage->pNext = 0;
            pPage->pPrev = 0;
            AddPageToRow(arRow, pPage);
        }
        else
        {
            arRow.pCurrPage = pPage;
        }
    }
    return pResult;
}
}   // namespace ns_bhkThreadMemorySource_BaseRowBlockAllocate

// @f4 0x141e23540  bshavok/bhkThreadMemorySource.cpp:1087
namespace ns_bhkThreadMemorySource_BaseBlockAllocate {
struct Row
{
    uint8_t unk00[0x20];
};


struct bhkThreadMemorySource
{
    uint8_t unk00[0x38];
    Row* pRowA;
    uint16_t* pSmallRowIndexA;
    uint16_t* pLargeRowIndexA;
    HeapBlock** pListA;
    uint8_t unk58[0x6c];
    int32_t iTotalAllocated;
    void* BaseBlockAllocate(uint64_t size, int& alignment);
};

void* bhkThreadMemorySource_BaseRowBlockAllocate(bhkThreadMemorySource* source, Row& row, int& alignment, bool reuse);
bool bhkThreadMemorySource_TryUseBlockForAllocation(bhkThreadMemorySource* source, HeapBlock* block, uint64_t size, int flags);
void* bhkThreadMemorySource_BaseNonRowBlockAllocate(bhkThreadMemorySource* source, uint64_t size, int& alignment);

void*bhkThreadMemorySource::BaseBlockAllocate(uint64_t ainBytes, int& arOutBytes)
{
    int rowCount = (int)((ainBytes + 15) >> 4);
    void* result = 0;

    if (rowCount < 41)
    {
        result = bhkThreadMemorySource_BaseRowBlockAllocate(this, pRowA[pSmallRowIndexA[rowCount]], arOutBytes, false);
        if (result != 0)
            return result;

        HeapBlock* block = 0;
        int i = rowCount;
        do
        {
            block = pListA[i++];
            while (block != 0 && (block->uiMemSize & 0x2000000000000000ull) != 0)
                block = block->pNextFree;
            if (block != 0)
                break;
        } while (i < 41);

        if (block != 0 && bhkThreadMemorySource_TryUseBlockForAllocation(this, block, ainBytes, 64))
        {
            block->uiMemSize &= 0xbfffffffffffffffull;
            int32_t amount = (int32_t)block->uiMemSize;
            arOutBytes = amount;
            iTotalAllocated += amount;
            result = (uint8_t*)block + 0x20;
        }
        else
        {
            result = bhkThreadMemorySource_BaseRowBlockAllocate(this, pRowA[pSmallRowIndexA[rowCount]], arOutBytes, true);
        }
    }
    else
    {
        int bucketIndex = (int)((ainBytes - 1) >> 10);
        if (bucketIndex < 8)
        {
            if ((uint32_t)ainBytes == 0x400 || (uint32_t)ainBytes == 0x800 || (uint32_t)ainBytes == 0x1000 || (uint32_t)ainBytes == 0x2000)
                result = bhkThreadMemorySource_BaseRowBlockAllocate(this, pRowA[pLargeRowIndexA[bucketIndex]], arOutBytes, false);
            else
                result = bhkThreadMemorySource_BaseNonRowBlockAllocate(this, ainBytes, arOutBytes);
        }
    }

    if (result == 0)
        result = bhkThreadMemorySource_BaseNonRowBlockAllocate(this, ainBytes, arOutBytes);
    return result;
}
}   // namespace ns_bhkThreadMemorySource_BaseBlockAllocate

// @f4 0x141e236b0  bshavok/bhkThreadMemorySource.cpp:1159
namespace ns_bhkThreadMemorySource_BaseAllocate {
class _RTL_CRITICAL_SECTION_DEBUG;
struct BSCriticalSection {
    _RTL_CRITICAL_SECTION_DEBUG* CriticalSection;
};


struct IMemoryHeap {
    void* vtable;
};

struct bhkThreadMemorySource : hkMemoryAllocator, IMemoryHeap {
    BSCriticalSection Lock;
};

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

extern "C" HeapBlock* __fastcall bhkThreadMemorySource_BaseBlockAllocate(bhkThreadMemorySource* thisPtr, unsigned __int64 alignedSize, int* arOutBytes);

struct CriticalSectionGuard {
    BSCriticalSection* section;
    explicit CriticalSectionGuard(BSCriticalSection* p) : section(p) { EnterCriticalSection(&p->CriticalSection); }
};

HeapBlock* __fastcall bhkThreadMemorySource_BaseAllocate(bhkThreadMemorySource* thisPtr, unsigned __int64 ainBytes, int& arOutBytes) {
    CriticalSectionGuard guard(&thisPtr->Lock);
    HeapBlock* result = bhkThreadMemorySource_BaseBlockAllocate(thisPtr, (ainBytes + 15) & 0xFFFFFFFFFFFFFFF0ULL, &arOutBytes);
    HeapBlock* v8 = result;
    if (guard.section != nullptr) {
        LeaveCriticalSection(&guard.section->CriticalSection);
        return v8;
    }
    return result;
}
}   // namespace ns_bhkThreadMemorySource_BaseAllocate

// @f4 0x141e23720  bshavok/bhkThreadMemorySource.cpp:1407
namespace ns_bhkThreadMemorySource_BaseNonRowBlockFree {
extern "C" void bhkThreadMemorySource_AddFreeBlock(void* self, void* block, int64_t size);
extern "C" void* bhkThreadMemorySource_MergeBlocksAdjacentTo(void* self, void* block);
extern "C" void bhkThreadMemorySource_CleanEndBlocks(void* self);
extern "C" void* imp_VirtualFree;

typedef int (__stdcall *VirtualFreeFn)(void*, size_t, uint32_t);

struct bhkThreadMemorySource {
    uint8_t unk00[0xc4];
    uint32_t iTotalAllocated;
    uint8_t unk_c8[8];
    uint8_t bAllowDecommits;
};

extern "C" void bhkThreadMemorySource_BaseNonRowBlockFree(bhkThreadMemorySource* self, uint8_t* apPtr)
{
    uint8_t* header = apPtr - 0x20;
    int64_t size = *reinterpret_cast<int32_t*>(header);
    *reinterpret_cast<uint64_t*>(header) |= 0x4000000000000000ULL;
    bhkThreadMemorySource_AddFreeBlock(self, header, size);
    self->iTotalAllocated -= static_cast<uint32_t>(size);
    if (self->bAllowDecommits != 0) {
        uint8_t* base = static_cast<uint8_t*>(bhkThreadMemorySource_MergeBlocksAdjacentTo(self, header));
        uint64_t start = *reinterpret_cast<uint64_t*>(base) & 0x1fffffffffffffffULL;
        uint64_t end = reinterpret_cast<uint64_t>(base + 0x4003f) & 0xfffffffffffc0000ULL;
        start += 0x20;
        start += reinterpret_cast<uint64_t>(base);
        start &= 0xfffffffffffc0000ULL;
        if (end < start) {
            uint64_t regionSize = start - end;
            reinterpret_cast<VirtualFreeFn>(imp_VirtualFree)(reinterpret_cast<void*>(end), static_cast<size_t>(regionSize), 0x4000);
            *reinterpret_cast<uint64_t*>(base) |= 0x2000000000000000ULL;
        }
    } else {
        bhkThreadMemorySource_MergeBlocksAdjacentTo(self, header);
    }
    bhkThreadMemorySource_CleanEndBlocks(self);
}
}   // namespace ns_bhkThreadMemorySource_BaseNonRowBlockFree

// @f4 0x141e237e0  bshavok/bhkThreadMemorySource.cpp:1434
namespace ns_bhkThreadMemorySource_BaseRowBlockFree {
class bhkThreadMemorySource;
class bhkThreadMemorySource {
public:
    struct BlockPage;
    struct MegaBlockPage;
    struct Row;
private:
    void BaseRowBlockFree(bhkThreadMemorySource::Row & arRow, void * apPtr);
    void FreeBlockPage(bhkThreadMemorySource::BlockPage *, bhkThreadMemorySource::MegaBlockPage *);
};

// src: PC_PDB_2019 0x141e237e0
void bhkThreadMemorySource::BaseRowBlockFree(bhkThreadMemorySource::Row & arRow, void * apPtr)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arRow;
    uint8_t * a2 = (uint8_t *)apPtr;
    uint16_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;

    v4 = (uint8_t *)(((int64_t)a2 - *(int64_t *)(self + 0x78) & 0xffffffffffe00000U) + *(int64_t *)(self + 0x78));
    v3 = (uint8_t *)(v4 + ((((int64_t)a2 - (int64_t)v4) >> 0xd) + 0xff00) * 0x20);
    *(uint64_t *)a2 = *(uint64_t *)(v3 + 0x10);
    *(short *)(v3 + 0x1a) = *(short *)(v3 + 0x1a) + 1;
    *(uint8_t **)(v3 + 0x10) = a2;
    *(int *)(a1 + 0x10) = *(int *)(a1 + 0x10) + 1;
    *(int *)(a1 + 0x14) = *(int *)(a1 + 0x14) + -1;
    if ((*(uint16_t *)(v3 + 0x1a) == *(uint16_t *)(v3 + 0x18)) && (0 < (int)(*(int *)(a1 + 0x10) - (uint32_t)*(uint16_t *)(v3 + 0x18)))) {
        v2 = *(uint8_t **)(v3 + 8);
        if (v2 == v3) {
            *(uint64_t *)a1 = 0;
            *(uint64_t *)(a1 + 8) = 0;
        }
        else {
            if (v3 == *(uint8_t **)(a1 + 8)) {
                *(uint64_t *)(a1 + 8) = 0;
            }
            if (v3 == *(uint8_t **)a1) {
                *(uint8_t **)a1 = v2;
            }
            *(uint64_t *)v2 = *(uint64_t *)v3;
            *(uint8_t **)(*(int64_t *)v3 + 8) = v2;
        }
        v1 = *(uint16_t *)(v3 + 0x18);
        *(uint64_t *)(v3 + 8) = 0;
        *(uint64_t *)v3 = 0;
        *(int *)(a1 + 0x18) = *(int *)(a1 + 0x18) + -0x2000;
        *(uint32_t *)(a1 + 0x10) = *(int *)(a1 + 0x10) - (uint32_t)v1;
        ((bhkThreadMemorySource *)(self))->FreeBlockPage((bhkThreadMemorySource::BlockPage *)(v3), (bhkThreadMemorySource::MegaBlockPage *)(v4));
        return;
    }
    if (*(uint16_t *)(v3 + 0x1a) == 1) {
        v2 = *(uint8_t **)(v3 + 8);
        if (v2 == v3) {
            *(uint64_t *)a1 = 0;
            *(uint64_t *)(a1 + 8) = 0;
        }
        else {
            if (v3 == *(uint8_t **)(a1 + 8)) {
                *(uint64_t *)(a1 + 8) = 0;
            }
            if (v3 == *(uint8_t **)a1) {
                *(uint8_t **)a1 = v2;
            }
            *(uint64_t *)v2 = *(uint64_t *)v3;
            *(uint8_t **)(*(int64_t *)v3 + 8) = v2;
        }
        *(uint64_t *)(v3 + 8) = 0;
        *(uint64_t *)v3 = 0;
        if (*(int64_t *)a1 != 0) {
            *(int64_t *)(v3 + 8) = *(int64_t *)a1;
            *(uint64_t *)v3 = **(uint64_t **)a1;
            *(uint8_t **)(**(int64_t **)a1 + 8) = v3;
            **(uint64_t **)a1 = (uint64_t)(v3);
        }
        else {
            *(uint8_t **)v3 = v3;
            *(uint8_t **)(v3 + 8) = v3;
        }
        *(uint8_t **)a1 = v3;
        if (*(int64_t *)(a1 + 8) == 0) {
            *(uint8_t **)(a1 + 8) = v3;
        }
    }
    return;
}
}   // namespace ns_bhkThreadMemorySource_BaseRowBlockFree

// @f4 0x141e23920  bshavok/bhkThreadMemorySource.cpp:1469
namespace ns_bhkThreadMemorySource_BaseBlockFree {
struct bhkThreadMemorySource {
    uint8_t unk00[0x38];
    uint8_t* pRowA;
    uint16_t* pSmallRowIndexA;
    uint16_t* pLargeRowIndexA;
    uint8_t unk50[0x98 - 0x50];
    uint64_t pBlockPageCommit;
    uint64_t pAddressSpaceEnd;
};

extern void* bhkThreadMemorySource_BaseNonRowBlockFree(bhkThreadMemorySource* mgr, uint64_t ptr, uint64_t sz);
extern void* bhkThreadMemorySource_BaseRowBlockFree(bhkThreadMemorySource* mgr, void* bin, uint64_t ptr);

void* free_block(bhkThreadMemorySource* mgr, uint64_t apPtr, uint64_t ainBytes) {
    if (apPtr < mgr->pBlockPageCommit || apPtr >= mgr->pAddressSpaceEnd) {
        return bhkThreadMemorySource_BaseNonRowBlockFree(mgr, apPtr, ainBytes);
    }
    int32_t idx = (int32_t)((ainBytes + 0xf) >> 4);
    if (idx < 0x29) {
        return bhkThreadMemorySource_BaseRowBlockFree(mgr, mgr->pRowA + ((uint64_t)mgr->pSmallRowIndexA[idx] << 5), apPtr);
    }
    return bhkThreadMemorySource_BaseRowBlockFree(mgr, mgr->pRowA + ((uint64_t)mgr->pLargeRowIndexA[(int32_t)((ainBytes - 1) >> 10)] << 5), apPtr);
}
}   // namespace ns_bhkThreadMemorySource_BaseBlockFree

// @f4 0x141e23b00  bshavok/bhkThreadMemorySource.cpp:532
namespace ns_bhkThreadMemorySource_RemoveFreeBlock {
struct HeapBlock
{
    char pad00[0x10];
    HeapBlock* FreeOrUsed;      // 0x10
    HeapBlock* pNextFree;      // 0x18
};

void HeapBlockFreeHead_TreeRemove(HeapBlock* block);

class bhkThreadMemorySource
{
public:
    void bhkThreadMemorySource_RemoveFreeBlock(HeapBlock* block, int size);

    char pad00[0x50];
    HeapBlock** pListA;  // 0x50
    char pad58[0xc8 - 0x58];
    int iTotalFreeBlocks;                  // 0xc8
};

void bhkThreadMemorySource::bhkThreadMemorySource_RemoveFreeBlock(HeapBlock* apBlock, int ainBytes)
{
    int bucket = (int)((uint64_t)((int64_t)ainBytes + 15) >> 4);
    if (bucket < 41)
    {
        HeapBlock** head = &pListA[bucket];
        if (*head == apBlock)
            *head = apBlock->pNextFree;
        HeapBlock* prev = apBlock->FreeOrUsed;
        HeapBlock* next = apBlock->pNextFree;
        if (prev)
            prev->pNextFree = next;
        if (next)
            next->FreeOrUsed = prev;
        apBlock->FreeOrUsed = 0;
        apBlock->pNextFree = 0;
    }
    else
    {
        HeapBlockFreeHead_TreeRemove(apBlock);
    }
    --iTotalFreeBlocks;
}
}   // namespace ns_bhkThreadMemorySource_RemoveFreeBlock

// @f4 0x141e23b80  bshavok/bhkThreadMemorySource.cpp:680
namespace ns_bhkThreadMemorySource_MergeBlocksAdjacentTo {
static const uint64_t kBlockSizeMask = 0x1FFFFFFFFFFFFFFFull;
static const uint64_t kBlockSizeFlag = 0x2000000000000000ull;
static const uint64_t kBlockFlagBits = 0xE000000000000000ull;
static const int kSmallBinCount = 0x29;

struct HeapBlock
{
    uint64_t header;          // size in the low 61 bits, flags above
    HeapBlock* previous;      // block immediately before this one in memory
    HeapBlock* freePrevious;  // links within a free bin
    HeapBlock* freeNext;

    int GetSize() const { return (int)header; }
    bool IsFree() const { return ((header >> 62) & 1) != 0; }
    HeapBlock* GetNext() { return (HeapBlock*)((char*)this + (header & kBlockSizeMask) + sizeof(HeapBlock)); }
};

void HeapBlockFreeHead_TreeRemove(HeapBlock* block);

struct bhkThreadMemorySource
{
    char field_00[0x50];
    HeapBlock** pListA;
    char field_58[0x10];
    HeapBlock* pLastBlock;
    char field_70[0x18];
    HeapBlock* pAllocEnd;
    char field_90[0x38];
    int iTotalFreeBlocks;
    int iTotalBlocks;

    void RemoveFreeBlock(HeapBlock* block, int size)
    {
        int bin = (int)(((size_t)size + 15) >> 4);
        if (bin < kSmallBinCount)
        {
            HeapBlock** slot = &pListA[bin];
            if (*slot == block)
                *slot = block->freeNext;
            HeapBlock* before = block->freePrevious;
            HeapBlock* after = block->freeNext;
            if (before)
                before->freeNext = after;
            if (after)
                after->freePrevious = before;
            block->freePrevious = 0;
            block->freeNext = 0;
        }
        else
        {
            HeapBlockFreeHead_TreeRemove(block);
        }
        --iTotalFreeBlocks;
    }
    HeapBlock* MergeBlocksAdjacentTo(HeapBlock* block);
};

void bhkThreadMemorySource_RemoveFreeBlock(bhkThreadMemorySource* heap, HeapBlock* block, size_t size);
void bhkThreadMemorySource_AddFreeBlock(bhkThreadMemorySource* heap, HeapBlock* block, size_t size);

HeapBlock*bhkThreadMemorySource::MergeBlocksAdjacentTo(HeapBlock* apBlock)
{
    uint64_t header = apBlock->header;
    HeapBlock* merged = apBlock;
    HeapBlock* previous = apBlock->previous;
    HeapBlock* next = apBlock->GetNext();
    HeapBlock* lastBlock = pLastBlock;
    int originalSize = apBlock->GetSize();
    uint64_t sizeFlag = header & kBlockSizeFlag;
    int size = originalSize;

    if (previous && previous->IsFree())
    {
        bhkThreadMemorySource_RemoveFreeBlock(this, apBlock, originalSize);
        do
        {
            RemoveFreeBlock(previous, previous->GetSize());
            --iTotalBlocks;
            size += ((previous->GetSize() + 15) & ~15) + (int)sizeof(HeapBlock);
            sizeFlag |= previous->header & kBlockSizeFlag;
            if (merged == lastBlock)
                lastBlock = previous;
            else
                next->previous = previous;
            merged = previous;
            previous = previous->previous;
        } while (previous && previous->IsFree());
    }

    HeapBlock* following = next;
    if (following <= lastBlock && following->IsFree())
    {
        if (merged == apBlock)
            bhkThreadMemorySource_RemoveFreeBlock(this, merged, originalSize);
        do
        {
            next = following->GetNext();
            RemoveFreeBlock(following, following->GetSize());
            --iTotalBlocks;
            size += ((following->GetSize() + 15) & ~15) + (int)sizeof(HeapBlock);
            sizeFlag |= following->header & kBlockSizeFlag;
            if (following == lastBlock)
                lastBlock = merged;
            else
                next->previous = merged;
            following = next;
        } while (following <= lastBlock && following->IsFree());
    }

    if (size > originalSize)
    {
        merged->header &= kBlockFlagBits;
        merged->header |= (sizeFlag & kBlockSizeFlag) | size;
        bhkThreadMemorySource_AddFreeBlock(this, merged, size);
        pLastBlock = lastBlock;
        pAllocEnd = lastBlock->GetNext();
    }
    return merged;
}
}   // namespace ns_bhkThreadMemorySource_MergeBlocksAdjacentTo

// @f4 0x141e23e30  bshavok/bhkThreadMemorySource.cpp:636
namespace ns_bhkThreadMemorySource_MergeBlocksAdjacentToUpwards {
class HeapBlock  // src: PC_PDB_2019 0x141e23e30
{
public:
    unsigned __int64 uiMemSize;
    HeapBlock* pPrevious;
    union
    {
        HeapBlock* pPrevFree;
        unsigned __int64 uiUsedBits;
    } FreeOrUsed;
    HeapBlock* pNextFree;
};

class HeapBlockFreeHead : public HeapBlock  // src: PC_PDB_2019 0x141e23e30
{
public:
    unsigned __int64 uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;

    static void TreeRemove(HeapBlock* pBlock);
};

class bhkThreadMemorySource  // src: PC_PDB_2019 0x141e23e30
{
    char pad0[0x50];
    HeapBlock** pListA;
    char pad1[0x10];
    HeapBlock* pLastBlock;
    char pad2[0x58];
    int iTotalFreeBlocks;
    int iTotalBlocks;

    void MergeBlocksAdjacentToUpwards(HeapBlock* apBlock);
    void AddFreeBlock(HeapBlock* apBlock, unsigned __int64 uiMemSize);
    void RemoveFreeBlock(HeapBlock* apBlock, unsigned __int64 uiMemSize);
};

// bhkThreadMemorySource::MergeBlocksAdjacentToUpwards  // src: PC_PDB_2019 0x141e23e30
void bhkThreadMemorySource::MergeBlocksAdjacentToUpwards(HeapBlock* apBlock)
{
    int iMemSize;
    unsigned __int64 uiFlags;
    const HeapBlock* pConstBlock = apBlock;
    HeapBlock* pLastBlock = this->pLastBlock;
    HeapBlock* pBlock = (HeapBlock*)((char*)&((HeapBlockFreeHead*)apBlock)->uiParentPtrAndBlackBit
                                     + (pConstBlock->uiMemSize & 0x1FFFFFFFFFFFFFFFULL));
    if (pBlock > pLastBlock)
        return;
    if (((unsigned char)(pBlock->uiMemSize >> 62) & 1) == 0)
        return;

    iMemSize = (int)pConstBlock->uiMemSize;
    uiFlags = pConstBlock->uiMemSize & 0x2000000000000000ULL;
    unsigned __int64 uiSizeArg = (unsigned __int64)iMemSize;
    this->RemoveFreeBlock(apBlock, uiSizeArg);

    for (;;)
    {
        HeapBlock* pNextBlock = (HeapBlock*)((char*)pBlock
                                             + ((pBlock->uiMemSize & 0x1FFFFFFFFFFFFFFFULL) + 0x20));
        unsigned __int64 uiRow = ((unsigned __int64)((int)pBlock->uiMemSize + 15LL)) >> 4;
        if ((int)uiRow < 41)
        {
            HeapBlock** pSlot = &this->pListA[(int)uiRow];
            if (*pSlot == pBlock)
                *pSlot = pBlock->pNextFree;
            HeapBlock* pPrevFree = pBlock->FreeOrUsed.pPrevFree;
            HeapBlock* pNextFree = pBlock->pNextFree;
            if (pPrevFree != nullptr)
                pPrevFree->pNextFree = pNextFree;
            if (pNextFree != nullptr)
                pNextFree->FreeOrUsed.pPrevFree = pPrevFree;
            pBlock->FreeOrUsed.pPrevFree = nullptr;
            pBlock->pNextFree = nullptr;
        }
        else
        {
            HeapBlockFreeHead::TreeRemove(pBlock);
        }
        --this->iTotalFreeBlocks;
        --this->iTotalBlocks;
        iMemSize += (((unsigned int)pBlock->uiMemSize + 15u) & 0xFFFFFFF0u) + 32u;
        uiFlags |= pBlock->uiMemSize & 0x2000000000000000ULL;
        if (pBlock == pLastBlock)
            pLastBlock = apBlock;
        else
            pNextBlock->pPrevious = apBlock;
        pBlock = pNextBlock;
        if (pBlock > pLastBlock)
            break;
        if (((unsigned char)(pBlock->uiMemSize >> 62) & 1) == 0)
            break;
    }

    apBlock->uiMemSize &= 0xE000000000000000ULL;
    apBlock->uiMemSize |= (unsigned __int64)iMemSize | (uiFlags & 0x2000000000000000ULL);
    this->AddFreeBlock(apBlock, (unsigned __int64)iMemSize);
    this->pLastBlock = pLastBlock;
}
}   // namespace ns_bhkThreadMemorySource_MergeBlocksAdjacentToUpwards

// @f4 0x141e23fc0  bshavok/bhkThreadMemorySource.cpp:551
namespace ns_bhkThreadMemorySource_CleanEndBlocks {
// src: PC_PDB_2019 0x141e23fc0 — bhkThreadMemorySource::CleanEndBlocks
typedef int BOOL;
typedef unsigned long DWORD;
typedef size_t SIZE_T;
typedef void* LPVOID;
extern "C" __declspec(dllimport) BOOL VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType);

class HeapBlock;

// src: shared symbol map 0x141b1f780 (HeapBlockFreeHead::TreeRemove)
void HeapBlockFreeHead_TreeRemove(HeapBlock* block);

class HeapBlock {
public:
    union {
        int32_t size;
        uint64_t flags;
    };
    HeapBlock* pNextEnd;
    HeapBlock* pPrev;
    HeapBlock* pNext;
};

struct BhkAllocatorBase { void* vftable; };
struct BhkHeapBase { void* vftable; };

// src: PC_PDB_2019 0x141e23fc0
class bhkThreadMemorySource : public BhkAllocatorBase, public BhkHeapBase {
public:
private:
    void CleanEndBlocks();
    unsigned char pad0[0x40];
    HeapBlock** pListA;
    void* pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    unsigned char pad1[0x18];
    char* pAllocEnd;
    char* pCommitEnd;
    char* pAllocBase;
    unsigned char pad2[0x28];
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
};

void bhkThreadMemorySource::CleanEndBlocks()
{
    HeapBlock* block = pLastBlock;
    char* allocEnd = pAllocEnd;

    while (block) {
        if ((int)((block->flags >> 62) & 1) == 0)
            break;

        const int index = (int)(((uint64_t)block->size + 15) >> 4);
        if (index < 41) {
            if (pListA[index] == block)
                pListA[index] = block->pNext;
            HeapBlock* prev = block->pPrev;
            HeapBlock* next = block->pNext;
            if (prev)
                prev->pNext = next;
            if (next)
                next->pPrev = prev;
            block->pPrev = 0;
            block->pNext = 0;
        } else {
            HeapBlockFreeHead_TreeRemove(block);
        }

        --iTotalFreeBlocks;
        --iTotalBlocks;
        allocEnd = (char*)block;
        block = block->pNextEnd;
    }

    if (!block)
        pFirstBlock = 0;

    if (bAllowDecommits) {
        char* limit = (pCommitEnd <= pAllocBase) ? pCommitEnd : pAllocBase;
        int amount = ((int)limit - (int)allocEnd) & 0xFFFC0000;
        if (amount) {
            limit -= amount;
            VirtualFree(limit, amount, 0x4000);
            pCommitEnd = limit;
        }
    }

    pLastBlock = block;
    pAllocEnd = allocEnd;
}
}   // namespace ns_bhkThreadMemorySource_CleanEndBlocks

// @f4 0x141e240e0  bshavok/bhkThreadMemorySource.cpp:593
extern "C" {
__declspec(dllimport) int VirtualFree(void* lpAddress, size_t dwSize, unsigned long dwFreeType);
}

// DecommitRegionTail: releases the decommitable tail of a growable region and
// marks the region released.  src: reasoned name from VirtualFree(MEM_DECOMMIT)
// and the packed release bit in the region's state word.
void DecommitRegionTail(int /* managerState */, uint64_t* state) {
    uint64_t used = *state & 0x1fffffffffffffffULL;
    uintptr_t start = ((uintptr_t)state + 0x4003fULL) & ~0x3ffffULL;
    uintptr_t end = ((uintptr_t)state + 0x20ULL + used) & ~0x3ffffULL;
    if (start < end) {
        VirtualFree((void*)start, end - start, 0x4000UL);
        *state |= 0x2000000000000000ULL;
    }
}

// @f4 0x141e24150  bshavok/bhkThreadMemorySource.cpp:615
namespace ns_bhkThreadMemorySource_TryCommitPages {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, uint32_t type, uint32_t protect);

extern BSFixedString AllocNameC_bhkThreadMemorySource;     // AllocNameC

class HeapBlock
{
public:
    uint64_t uiMemSize;
    bool IsUncommitted() const { return (uiMemSize >> 61) & 1; }
    HeapBlock* pPrevious;
    uint64_t FreeOrUsed;
    HeapBlock* pNextFree;
};

class bhkThreadMemorySource
{
public:
    bool TryCommitPages(HeapBlock* apBlock);
};

// src: PC_PDB_2019 0x141e24150
bool bhkThreadMemorySource::TryCommitPages(HeapBlock* apBlock)
{
    bool bResult = true;
    if (apBlock->IsUncommitted())
    {
        uint64_t start = (uint64_t)apBlock & ~0x3ffffull;
        uint64_t end = ((uint64_t)apBlock + 0x4001f + (apBlock->uiMemSize & 0x1fffffffffffffffull)) & ~0x3ffffull;
        AllocNameC_bhkThreadMemorySource.QString();
        if (VirtualAlloc((void*)start, end - start, 0x1000, 4))
            apBlock->uiMemSize &= 0xdfffffffffffffffull;
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace ns_bhkThreadMemorySource_TryCommitPages

// @f4 0x141e24230  bshavok/bhkThreadMemorySource.cpp:1174
namespace ns_bhkThreadMemorySource_AllocBlockPage {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* address, size_t size, unsigned long allocationType,
                                                          unsigned long protect);

// Page allocator that commits 2 MB blocks downwards from the top of a reserved range. Each block holds 255
// pages of 8 KB, one 32-byte descriptor per page and a header; blocks with free pages sit on a circular list.

struct BlockPage
{
    void* pLeft;              // 0x00
    BlockPage* next;     // 0x08 next free descriptor
    uint64_t pBlocks;          // 0x10
    uint64_t data18;          // 0x18
};

struct Page
{
    char bytes[0x2000];
};

struct MegaBlockPage
{
    Page pages[255];                    // 0x000000
    BlockPage descriptors[255];    // 0x1fe000
    MegaBlockPage* prev;                    // 0x1fffe0
    MegaBlockPage* next;                    // 0x1fffe8
    BlockPage* pFreeBlockPages;    // 0x1ffff0
    uint16_t freePages;                 // 0x1ffff8
    uint16_t NextBlockPageAlloc;                 // 0x1ffffa
    bool bDecommitted;                        // 0x1ffffc
};

struct LockStats;
extern LockStats AllocNameC_bhkThreadMemorySource;
void BSFixedString_QString(LockStats* stats);

struct bhkThreadMemorySource
{
    char base00[0x90];
    MegaBlockPage* pCommitEnd;          // 0x90 lowest address of the reserved range
    MegaBlockPage* pBlockPageCommit;             // 0x98 lowest committed block
    uint64_t pAddressSpaceEnd;      // 0xa0
    MegaBlockPage* pMegaBlockPageList;          // 0xa8 blocks with free pages, fullest first
    MegaBlockPage* pCurrMegaBlockPageAlloc;         // 0xb0
    uint32_t iAddressSpaceSize;        // 0xb8
    uint32_t freePages;         // 0xbc
    uint32_t uiUsedRows;     // 0xc0
    uint32_t iTotalAllocated;    // 0xc4

    BlockPage* bhkThreadMemorySource_AllocBlockPage(void** page, bool grow);
};

BlockPage* bhkThreadMemorySource::bhkThreadMemorySource_AllocBlockPage(void** arpOutBuffer, bool abAddPages)
{
    BlockPage* result = 0;
    MegaBlockPage* block = 0;
    if (freePages != 0) {
        block = pCurrMegaBlockPageAlloc;
        if (!block) {
            MegaBlockPage* head = pMegaBlockPageList;
            block = head;
            for (MegaBlockPage* candidate = head->next; candidate != head; candidate = candidate->next) {
                const uint16_t count = candidate->freePages;
                if (count == 0)
                    break;
                const uint16_t best = block->freePages;
                if (count < best || (count == best && candidate > block))
                    block = candidate;
            }
        }
    } else if (abAddPages) {
        MegaBlockPage* const newBlock = pBlockPageCommit - 1;
        if (newBlock >= pCommitEnd) {
            BSFixedString_QString(&AllocNameC_bhkThreadMemorySource);
            if (VirtualAlloc(newBlock, sizeof(MegaBlockPage), 0x1000, 4)) {
                block = newBlock;
                pBlockPageCommit = block;
                if (pMegaBlockPageList) {
                    block->next = pMegaBlockPageList;
                    block->prev = pMegaBlockPageList->prev;
                    pMegaBlockPageList->prev->next = block;
                    pMegaBlockPageList->prev = block;
                } else {
                    block->prev = block;
                    block->next = block;
                }
                pMegaBlockPageList = block;
                block->pFreeBlockPages = 0;
                block->NextBlockPageAlloc = 0;
                block->freePages = 255;
                block->bDecommitted = false;
                iTotalAllocated += sizeof(MegaBlockPage);
                freePages += 255;
            }
        }
    }

    if (block) {
        BlockPage* descriptor = block->pFreeBlockPages;
        if (descriptor) {
            const ptrdiff_t offset = reinterpret_cast<char*>(descriptor) - reinterpret_cast<char*>(block) - 0x1fe000;
            *arpOutBuffer = reinterpret_cast<char*>(block) + ((offset << 8) & ~static_cast<ptrdiff_t>(0x1fff));
            block->pFreeBlockPages = descriptor->next;
        } else {
            *arpOutBuffer = reinterpret_cast<char*>(block) + block->NextBlockPageAlloc * static_cast<int>(sizeof(Page));
            descriptor = &block->descriptors[block->NextBlockPageAlloc];
            ++block->NextBlockPageAlloc;
        }

        if (--block->freePages != 0) {
            --freePages;
            pCurrMegaBlockPageAlloc = block;
        } else if (pMegaBlockPageList) {
            MegaBlockPage* next = block->next;
            if (next == block) {
                --freePages;
                pCurrMegaBlockPageAlloc = 0;
            } else {
                if (block == pCurrMegaBlockPageAlloc)
                    pCurrMegaBlockPageAlloc = 0;
                if (block == pMegaBlockPageList)
                    pMegaBlockPageList = next;
                next->prev = block->prev;
                block->prev->next = next;
                block->next = pMegaBlockPageList;
                block->prev = pMegaBlockPageList->prev;
                pMegaBlockPageList->prev->next = block;
                pMegaBlockPageList->prev = block;
                --freePages;
            }
        } else {
            block->next = block;
            block->prev = block;
            --freePages;
            pMegaBlockPageList = block;
        }
        result = descriptor;
    }
    return result;
}
}   // namespace ns_bhkThreadMemorySource_AllocBlockPage

// @f4 0x141e24550  bshavok/bhkThreadMemorySource.cpp:1320
namespace ns_bhkThreadMemorySource_FreeBlockPage {
struct PageFreeBlock {
    void* unk00;
    PageFreeBlock* next;
};

// A 2 MB page of equal blocks; its bookkeeping sits at the end of the page.
struct BlockPage {
    char blocks[0x1fffe0];
    BlockPage* prev;
    BlockPage* next;
    PageFreeBlock* freeList;
    unsigned short freeCount;
};

struct BlockPageAllocator {
    char pad00[0x98];
    BlockPage* decommitPage;
    char pad0a0[0x8];
    BlockPage* currentPage;
    BlockPage* firstFreePage;
    char pad0b8[0x4];
    int freeBlocks;
    char pad0c0[0x4];
    unsigned int committedBytes;
    char pad0c8[0x8];
    bool decommitEmptyPages;
};

// src: reasoned name (returns a block to its 2 MB page: free-list push, re-links a page that was full, decommits an emptied page)
void BlockPageAllocator_FreeBlock(BlockPageAllocator* allocator, PageFreeBlock* apPage, BlockPage* apOwner)
{
    apPage->next = apOwner->freeList;
    ++apOwner->freeCount;
    apOwner->freeList = apPage;
    ++allocator->freeBlocks;
    if (apOwner->freeCount == 1) {
        BlockPage* next = apOwner->next;
        if (next != apOwner && apOwner != allocator->currentPage) {
            next->prev = apOwner->prev;
            apOwner->prev->next = next;
            apOwner->next = allocator->currentPage;
            apOwner->prev = allocator->currentPage->prev;
            allocator->currentPage->prev->next = apOwner;
            allocator->currentPage->prev = apOwner;
            allocator->currentPage = apOwner;
        }
        if (allocator->firstFreePage == 0) {
            allocator->firstFreePage = apOwner;
        }
    } else if (apOwner->freeCount == 0xff && allocator->decommitEmptyPages) {
        BlockPage* next = apOwner->next;
        if (next != apOwner && allocator->freeBlocks - 0xff > 0 && apOwner == allocator->decommitPage) {
            if (apOwner == allocator->firstFreePage) {
                allocator->firstFreePage = 0;
            }
            if (apOwner == allocator->currentPage) {
                allocator->currentPage = next;
            }
            next->prev = apOwner->prev;
            apOwner->prev->next = next;
            allocator->decommitPage = (BlockPage*)((char*)allocator->decommitPage + 0x200000);
            VirtualFree(apOwner, 0x200000, MEM_DECOMMIT);
            allocator->freeBlocks -= 0xff;
            allocator->committedBytes -= 0x200000;
        }
    }
}
}   // namespace ns_bhkThreadMemorySource_FreeBlockPage

// @f4 0x141e246f0  bshavok/bhkThreadMemorySource.cpp:1695
namespace ns_bhkThreadMemorySource_ClearFullPages {
struct BlockPage;

struct BlockPage
{
    BlockPage* pLeft;        // 0x00
    BlockPage* pRight;        // 0x08
    char pad10[8];
    uint16_t usTotalElem;        // 0x18
    uint16_t usFreeElem;         // 0x1a
};

struct Row
{
    BlockPage* pPageList;        // 0x00
    BlockPage* pCurrAlloc;        // 0x08
    uint32_t iTotalFreeBlocks;        // 0x10
    uint32_t iTotalAllocatedBlocks;
    uint32_t iTotalBytes;         // 0x18
};

struct bhkThreadMemorySource
{
    char pad00[0x78];
    char* pAllocBase;                 // 0x78
    void ClearFullPages(Row* list);
};

void BlockPageAllocator_FreeBlock(bhkThreadMemorySource* a, BlockPage* block, BlockPage* page);

void bhkThreadMemorySource::ClearFullPages(Row* apRow)
{
    BlockPage* first = apRow->pPageList;
    if (!first)
        return;
    BlockPage* cur = first;
    do {
        if (cur->usFreeElem == cur->usTotalElem) {
            BlockPage* page = cur;
            BlockPage* prev = page->pLeft;
            if (cur == prev) {
                cur = 0;
            } else {
                if (cur == first)
                    first = prev;
                cur = cur->pRight;
            }
            BlockPage* next = page->pRight;
            if (next == page) {
                apRow->pPageList = 0;
                apRow->pCurrAlloc = 0;
            } else {
                if (page == apRow->pCurrAlloc)
                    apRow->pCurrAlloc = 0;
                if (page == apRow->pPageList)
                    apRow->pPageList = next;
                next->pLeft = page->pLeft;
                page->pLeft->pRight = next;
            }
            uint32_t count = page->usTotalElem;
            page->pRight = 0;
            page->pLeft = 0;
            apRow->iTotalBytes -= 0x2000;
            apRow->iTotalFreeBlocks -= count;
            BlockPageAllocator_FreeBlock(this, page,
                (BlockPage*)((((char*)page - pAllocBase) & 0xffffffffffe00000ULL) + (uintptr_t)pAllocBase));
        } else {
            cur = cur->pRight;
        }
    } while (cur && cur != first);
}
}   // namespace ns_bhkThreadMemorySource_ClearFullPages

// @f4 0x141e247e0  bshavok/bhkThreadMemorySource.cpp:79
namespace ns_bhkThreadMemorySourceRunPMP {
struct Local20;

struct Local20
{
	unsigned char u0;
	char pad01[0x7];
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_ProcessMemoryProblem(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void bhkThreadMemorySourceRunPMP(unsigned __int64 apHeap, unsigned int auiMemoryPass, unsigned __int64 aDesiredSize)
{
	Local20 ballowSystemAlloc;
	ballowSystemAlloc.u0 = 0;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_ProcessMemoryProblem(MemoryManager_Instance_cbuffer, apHeap, (unsigned int)auiMemoryPass, &ballowSystemAlloc, aDesiredSize);
}
}   // namespace ns_bhkThreadMemorySourceRunPMP

// @f4 0x141e24850  bshavok/bhkThreadMemorySource.cpp:98
// True for 1024, 2048, 4096 and 8192.  src: reasoned name
// What the sizes are used for is not known yet.
bool IsSize1KTo8K(int size)
{
    switch (size) {
    case 0x400:
    case 0x800:
    case 0x1000:
    case 0x2000:
        return true;
    default:
        return false;
    }
}

// @f4 0x141e24880  bscore/MemoryManager.h:405
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

bool MemoryManager_EnableFailedAlloc(bool flag);

// Returns MemoryManager_EnableFailedAlloc's answer for `true` as a one-byte boolean returned by value.
Bool MemoryManager_AutoEnableFailedAlloc_ctor()
{
    return Bool(MemoryManager_EnableFailedAlloc(true));
}

// @f4 0x141e248c0
namespace ns_bhkThreadMemorySource_scalar_deleting_dtor {
void bhkThreadMemorySource_dtor(void* apThis);

void* bhkThreadMemorySource_scalar_deleting_dtor(void* apThis)
{
	bhkThreadMemorySource_dtor(apThis);
	return apThis;
}
}   // namespace ns_bhkThreadMemorySource_scalar_deleting_dtor

// @f4 0x142b14dd0  bshavok/bhkThreadMemorySource.cpp:56
class BSFixedString;

extern BSFixedString AllocNameC_bhkThreadMemorySource;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_AllocNameC_bhkThreadMemorySource();
extern int atexit_atonexit(void (*cleanup)());

void init_AllocNameC()
{
    BSFixedString_ctor_char(&AllocNameC_bhkThreadMemorySource, "bhkThreadMemorySource");
    atexit_atonexit(atexit_AllocNameC_bhkThreadMemorySource);
}

// @f4 0x142c00aa0
namespace ns_atexit_AllocNameC_bhkThreadMemorySource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllocNameC_bhkThreadMemorySource;
void BSFixedString_dtor(void *object);

void atexit_AllocNameC_bhkThreadMemorySource() { BSFixedString_dtor(&AllocNameC_bhkThreadMemorySource); }
}   // namespace ns_atexit_AllocNameC_bhkThreadMemorySource
