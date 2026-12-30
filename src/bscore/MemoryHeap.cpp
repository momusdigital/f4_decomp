// Functions of bscore/MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "types/HeapBlock.h"

// @f4 0x141b1a1d0  bscore/MemoryHeap.cpp:57
namespace ns_MemoryHeap_ctor_bool {
struct MemoryHeap;

struct MemoryHeap
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char bDeletingHeap;
};

extern void* MemoryHeap_vftable[];
void AbstractHeap_ctor(MemoryHeap*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);
void AbstractHeap_InitHeap(MemoryHeap*);

MemoryHeap* MemoryHeap_ctor_bool(MemoryHeap* apThis, unsigned __int64 aiSize, unsigned __int64 aiInitialSize, unsigned __int64 apName, bool abSupportsSwapping, bool abAllowDecommits)
{
	AbstractHeap_ctor(apThis, aiSize, aiInitialSize, apName, 0x10000, (unsigned char)((unsigned char)abSupportsSwapping), (unsigned char)((unsigned char)abAllowDecommits));
	apThis->bDeletingHeap = 0;
	apThis->pVtable = MemoryHeap_vftable;
	AbstractHeap_InitHeap(apThis);
	return apThis;
}
}   // namespace ns_MemoryHeap_ctor_bool

// @f4 0x141b1a220  bscore/MemoryHeap.cpp:67
namespace ns_MemoryHeap_ctor_uint {
struct MemoryHeap;

struct MemoryHeap
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char bDeletingHeap;
};

extern void* MemoryHeap_vftable[];
void AbstractHeap_ctor(MemoryHeap*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);

MemoryHeap* MemoryHeap_ctor_uint(MemoryHeap* apThis, unsigned __int64 aiSize, unsigned __int64 aiInitialSize, unsigned __int64 apName)
{
	AbstractHeap_ctor(apThis, aiSize, aiInitialSize, apName, 0x10000, 0, 1);
	apThis->pVtable = MemoryHeap_vftable;
	apThis->bDeletingHeap = 0;
	return apThis;
}
}   // namespace ns_MemoryHeap_ctor_uint

// @f4 0x141b1a260  bscore/MemoryHeap.cpp:75
extern "C" {
    void AbstractHeap_DeleteHeap(void* param);
    void AbstractHeap_dtor(void* param);
}

extern "C" {
    const void* MemoryHeap_vftable[];
}

void MemoryHeap_dtor(void* param) {
    *(const void**)param = MemoryHeap_vftable;
    AbstractHeap_DeleteHeap(param);
    ((uint8_t*)param)[0x2a8] = 1;
    AbstractHeap_dtor(param);
}

// @f4 0x141b1a2a0  bscore/MemoryHeap.cpp:166
void* AbstractHeap_BaseAllocate(void* heap, void* memory, unsigned long long size, bool flag);

// src: reasoned; AbstractHeap_BaseAllocate with the 32-bit size widened and the flag set. Name unknown.
void* MemoryHeap_Allocate(void* heap, void* memory, unsigned int size)
{
    return AbstractHeap_BaseAllocate(heap, memory, size, true);
}

// @f4 0x141b1a2c0  bscore/MemoryHeap.cpp:171
namespace ns_MemoryHeap_Deallocate {
// Frees a block back to the heap, when there is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMemoryStore, IMemoryHeap); slots 00-09 after CommonLibF4 MemoryManager.h
class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* block) const;
    virtual void GetMemoryStats(void* stats);
    virtual bool ContainsBlockImpl(const void* block) const;
    virtual void* AllocateAlignImpl(size_t size, uint32_t alignment);
    virtual void DeallocateAlignImpl(void*& block);
    virtual void* TryAllocateImpl(size_t size, uint32_t alignment);
    virtual const char* GetName() const;
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void Deallocate(void* memory, uint32_t);
};

// src: RTTI (AbstractHeap)
class AbstractHeap : public IMemoryHeap
{
};

// src: RTTI (MemoryHeap)
class MemoryHeap : public AbstractHeap
{
public:
    void MemoryHeap_Deallocate(void* memory, uint32_t);   // MemoryHeap's Deallocate (slot 09)
    void AbstractHeap_BaseFree(void* memory);              // the heap's own free
};

void MemoryHeap::MemoryHeap_Deallocate(void* apPointer, uint32_t)
{
    if (apPointer)
        AbstractHeap_BaseFree(apPointer);
}
}   // namespace ns_MemoryHeap_Deallocate

// @f4 0x141b1a2e0  bscore/MemoryHeap.cpp:193
extern "C" uint64_t MemoryHeap_Size(void* unk_rcx, uint64_t* unk_rdx_minus_0x20)
{
    uint64_t value = unk_rdx_minus_0x20[-4];
    uint64_t mask = 0x1fffffffffffffff;

    return value & mask;
}

// @f4 0x141b1a300  bscore/MemoryHeap.cpp:203
namespace ns_MemoryHeap_TotalSize {
// The bookkeeping header the heap keeps immediately in front of every block it hands out.
// src: RTTI (IMemoryHeap/MemoryHeap); the 0x20-byte layout and the size word are read from the machine code.
struct MemoryHeapBlockHeader {
    uint64_t sizeAndFlags;  // low 61 bits hold the requested size, the top three bits are flags
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// MemoryHeap, virtual function slot 11: the total size of a heap block, header included.
// src: RTTI (MemoryHeap vtable, slot 11)
class MemoryHeap {
public:
    uint64_t GetSize(const void* block);
};

uint64_t MemoryHeap::GetSize(const void* apPointer)
{
    const MemoryHeapBlockHeader* header =
        reinterpret_cast<const MemoryHeapBlockHeader*>(apPointer) - 1;
    uint64_t size = header->sizeAndFlags & 0x1fffffffffffffffULL;
    return ((size + 0xf) & ~0xfULL) + 0x20;
}
}   // namespace ns_MemoryHeap_TotalSize

// @f4 0x141b1a330  bscore/MemoryHeap.cpp:230
void AbstractHeap_GetHeapStats();

void MemoryHeap_GetHeapStats(void)
{
    AbstractHeap_GetHeapStats();
    return;
}

// @f4 0x141b1a340  bscore/MemoryHeap.cpp:212
int MemoryHeap_GetCalculatedMemoryUsed()
{
    return 0;
}

// @f4 0x141b1a350  bscore/MemoryHeap.cpp:221
// Null stub: returns zero.
int MemoryHeap_GetReportedMemoryUsed() { return 0; }

// @f4 0x141b1a360  bscore/MemoryHeap.cpp:86
namespace ns_MemoryHeap_DoHeapAllocation {
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* lpAddress, size_t dwSize, uint32_t flAllocationType, uint32_t flProtect);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, size_t dwSize, uint32_t dwFreeType);

struct MemoryHeap
{
    virtual void v0();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void Hook();
};

void* MemoryHeap_DoHeapAllocation(MemoryHeap* alloc, size_t aiSize, size_t aiInitialSize)
{
    void* base = VirtualAlloc(nullptr, aiSize, 0x2000, 4);
    if (base && aiInitialSize)
    {
        alloc->Hook();
        void* result = VirtualAlloc(base, aiInitialSize, 0x1000, 4);
        if (!result)
        {
            VirtualFree(base, 0, 0x8000);
            return nullptr;
        }
        return base;
    }
    return base;
}
}   // namespace ns_MemoryHeap_DoHeapAllocation

// @f4 0x141b1a400  bscore/MemoryHeap.cpp:109
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, unsigned long long size, unsigned long freeType);

// src: Windows import (VirtualFree with MEM_RELEASE); releases the whole reservation. Name unknown.
int MemoryHeap_DoHeapFree(void* unused, void* address)
{
    return VirtualFree(address, 0, 0x8000);
}

// @f4 0x141b1a420  bscore/MemoryHeap.cpp:122
namespace ns_MemoryHeap_CreateMorePages {
// src: reasoned MemoryHeap::CreateMorePages
extern "C" __declspec(dllimport) void* __stdcall VirtualAlloc(void* addr, unsigned long long size, unsigned long type, unsigned long prot);
class AbstractHeap {
public:
  virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
  virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6();
  virtual void Lock();
  char pad[0x38];
  unsigned int uiPageSize;
};
class MemoryHeap : public AbstractHeap {
public:
  virtual unsigned long long CreateMorePages(void* apMem, unsigned long long aiCurrentSize, unsigned long long aiRequestedBytes);
};
unsigned long long MemoryHeap::CreateMorePages(void* apMem, unsigned long long aiCurrentSize, unsigned long long aiRequestedBytes)
{
  unsigned long long size = (aiRequestedBytes - 1 + uiPageSize) & ~(uiPageSize - 1);
  Lock();
  if (!VirtualAlloc((char*)apMem + aiCurrentSize, size, 0x1000, 4))
    size = 0;
  return size;
}
}   // namespace ns_MemoryHeap_CreateMorePages

// @f4 0x141b1a490  bscore/MemoryHeap.cpp:144
namespace ns_MemoryHeap_CleanExtraPages {
typedef int BOOL;
typedef unsigned long DWORD;

extern "C" __declspec(dllimport) BOOL VirtualFree(void* lpAddress, size_t dwSize, DWORD dwFreeType);

// Page based heap from the game's memory manager; only the members used here are named.
class MemoryHeap // src: PDB 1.10.155
{
public:
    void* vtable;                       // 0x00
    char criticalSection[0x28];         // 0x08
    const char* pName;                  // 0x30
    unsigned __int64 minFreeBlockSize;  // 0x38
    unsigned int iPageSize;             // 0x40

    size_t CleanExtraPages(char* apMem, unsigned __int64 aiCurrentSize, unsigned __int64 aiFreeBytes);
};

// Decommits the whole free pages at the end of the heap and returns the bytes given back, 0 when nothing went.
size_t MemoryHeap::CleanExtraPages(char* apMem, unsigned __int64 aiCurrentSize, unsigned __int64 aiFreeBytes) // src: PDB 1.10.155
{
    unsigned int iPageSize = this->iPageSize;
    size_t currentSize = aiCurrentSize;

    aiFreeBytes &= ~(iPageSize - 1);
    if (aiFreeBytes >= iPageSize && VirtualFree(&apMem[currentSize - aiFreeBytes], aiFreeBytes, 0x4000) == 1)
        return aiFreeBytes;
    return 0;
}
}   // namespace ns_MemoryHeap_CleanExtraPages

// @f4 0x141b1a4e0  bscore/MemoryHeap.cpp:291
namespace ns_MemoryHeap_DecommitPages {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, uint32_t freeType);
extern "C" void* imp_VirtualFree;

struct MemoryHeap {
    uint64_t unk00;
    uint8_t unk08[0x38];
    uint32_t iPageSize;
};

extern "C" void MemoryHeap_DecommitPages(MemoryHeap* self, HeapBlock* apBlock)
{
    uint64_t rax = apBlock->uiMemSize;
    uint32_t r8d = self->iPageSize;
    uint8_t* rcx = reinterpret_cast<unsigned char*>(apBlock) + 0x3f;
    uint32_t r9d = ~(r8d - 1);
    rax &= 0x1fffffffffffffffULL;
    rcx += r8d;
    uint8_t* rdx = reinterpret_cast<unsigned char*>(apBlock) + 0x20;
    rcx = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(rcx) & r9d);
    rdx += rax;
    rdx = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(rdx) & r9d);
    if (rcx < rdx) {
        VirtualFree(rcx, static_cast<size_t>(rdx - rcx), 0x4000);
        apBlock->uiMemSize |= 0x2000000000000000ULL;
    }
}
}   // namespace ns_MemoryHeap_DecommitPages

// @f4 0x141b1a550  bscore/MemoryHeap.cpp:184
namespace ns_MemoryHeap_BlockIsInHeap {
    struct MemoryHeap { void** m_pVtable;
    bool BlockIsInHeap(uint8_t* apPointer);
};
typedef bool (*VFunc)(void* self);
bool MemoryHeap::BlockIsInHeap(uint8_t* apPointer)
{
    if (((VFunc*)*(void***)this)[10](this))
    {
        uint64_t flags = *(uint64_t*)(apPointer - 0x20);
        uint32_t hi = (uint32_t)(flags >> 0x3e);
        if ((hi & 1) == 0)
            return true;
    }
    return false;
}
}   // namespace ns_MemoryHeap_BlockIsInHeap

// @f4 0x141b1a590  bscore/MemoryHeap.cpp:319
namespace ns_UnitTestMemoryHeap_ctor {
struct UnitTestMemoryHeap;

struct UnitTestMemoryHeap
{
	void** pVtable;
	char pad08[0x2a0];
	unsigned char bDeletingHeap;
};

extern void* MemoryHeap_vftable[];
extern void* UnitTestMemoryHeap_vftable[];
void AbstractHeap_ctor(UnitTestMemoryHeap*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);
void AbstractHeap_InitHeap(UnitTestMemoryHeap*);

UnitTestMemoryHeap* UnitTestMemoryHeap_ctor(UnitTestMemoryHeap* apThis, unsigned __int64 aiSize, unsigned __int64 aiInitialSize, unsigned __int64 apName, bool abSupportsSwapping, bool abAllowDecommits)
{
	AbstractHeap_ctor(apThis, aiSize, aiInitialSize, apName, 0x10000, (unsigned char)((unsigned char)abSupportsSwapping), (unsigned char)((unsigned char)abAllowDecommits));
	apThis->bDeletingHeap = 0;
	apThis->pVtable = MemoryHeap_vftable;
	AbstractHeap_InitHeap(apThis);
	apThis->pVtable = UnitTestMemoryHeap_vftable;
	return apThis;
}
}   // namespace ns_UnitTestMemoryHeap_ctor

// @f4 0x141b1a5f0  bscore/MemoryHeap.cpp:323
extern "C" {
    void AbstractHeap_DeleteHeap(void* param);
    void AbstractHeap_dtor(void* param);
}

extern "C" {
    const void* MemoryHeap_vftable[];
}

void UnitTestMemoryHeap_dtor(void* param) {
    *(const void**)param = MemoryHeap_vftable;
    AbstractHeap_DeleteHeap(param);
    ((uint8_t*)param)[0x2a8] = 1;
    AbstractHeap_dtor(param);
}

// @f4 0x141b1a630  bscore/MemoryHeap.cpp:327
namespace ns_UnitTestMemoryHeap_TestMergeFreeBlocks {
// src: PC_PDB_2019 0x141b1a630 (UnitTestMemoryHeap::TestMergeFreeBlocks, BSCore/MemoryHeap.cpp)
// Unit test: merges two neighbouring free blocks and checks the merged block covers both (the second block's
// 16-byte-aligned size plus its header) and that the heap counts one block less.

// src: PC_PDB_2019 (HeapBlock, reduced: the header sits right before the memory it hands out)
class HeapBlock
{
public:
    enum
    {
        HEADER_SIZE = 0x20,
        ALIGNMENT = 16
    };

    static HeapBlock* FromMemory(void* apMemory)
    {
        return reinterpret_cast<HeapBlock*>(static_cast<char*>(apMemory) - HEADER_SIZE);
    }

    unsigned __int64 GetSize() const { return uiSize; }
    bool IsFree() const { return bFree; }
    HeapBlock* GetNext() { return reinterpret_cast<HeapBlock*>(reinterpret_cast<char*>(this) + HEADER_SIZE + GetSize()); }

    unsigned __int64 uiSize : 61;   // 00
    unsigned __int64 bUnknown : 1;
    unsigned __int64 bFree : 1;
    unsigned __int64 bUnknown2 : 1;
    HeapBlock* pPrev;               // 08
};

// src: PC_PDB_2019 (AbstractHeap, reduced)
class AbstractHeap
{
protected:
    void MergeFreeBlocks(HeapBlock* apFirst, HeapBlock* apSecond);

public:
    char unk00[0x88];
    unsigned int uiBlockCount;   // 88
};

class MemoryHeap : public AbstractHeap
{
};

class UnitTestMemoryHeap : public MemoryHeap
{
public:
    bool TestMergeFreeBlocks(void* apFirstBlock, void* apSecondBlock);
};

bool UnitTestMemoryHeap::TestMergeFreeBlocks(void* apFirstBlock, void* apSecondBlock)
{
    unsigned int uiOldBlockCount = uiBlockCount;
    bool bResult = false;
    HeapBlock* pFirst;
    HeapBlock* pSecond;
    if (apFirstBlock < apSecondBlock)
    {
        pFirst = HeapBlock::FromMemory(apFirstBlock);
        pSecond = HeapBlock::FromMemory(apSecondBlock);
    }
    else
    {
        pFirst = HeapBlock::FromMemory(apSecondBlock);
        pSecond = HeapBlock::FromMemory(apFirstBlock);
    }

    if (pFirst->GetNext() == pSecond && pSecond->pPrev == pFirst)
    {
        unsigned __int64 uiExpectedSize = pFirst->GetSize() + HeapBlock::HEADER_SIZE
            + ((pSecond->GetSize() + HeapBlock::ALIGNMENT - 1) & ~static_cast<unsigned __int64>(HeapBlock::ALIGNMENT - 1));
        if (pFirst->IsFree() && pSecond->IsFree())
            MergeFreeBlocks(pFirst, pSecond);
        if (pFirst->GetSize() == uiExpectedSize)
        {
            if (uiOldBlockCount == uiBlockCount + 1)
                bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_UnitTestMemoryHeap_TestMergeFreeBlocks

// @f4 0x141b1a710  bscore/MemoryHeap.cpp:364
namespace ns_UnitTestMemoryHeap_DeallocateWithoutDefragment {
// UnitTestMemoryHeap::DeallocateWithoutDefragment  // src: PDB 1.10.155

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);


struct UnitTestMemoryHeap;
extern "C" void AbstractHeap_AddBlockToFreeList(UnitTestMemoryHeap* self, HeapBlock* block);

struct BSCriticalSection {
    char CriticalSection[0x28];
};

struct CriticalSectionGuard {
    void* section;
    CriticalSectionGuard(void* s) : section(s) { EnterCriticalSection(section); }
    ~CriticalSectionGuard() { if (section != nullptr) LeaveCriticalSection(section); }
};

struct UnitTestMemoryHeap {
    void* vftable;                        // 0x00
    BSCriticalSection CriticalSectionO;   // 0x08
    char pad30[0x48];                     // 0x30
    uint64_t iBlockMemAllocated;          // 0x78

    void DeallocateWithoutDefragment(HeapBlock* apPointer);
};

void UnitTestMemoryHeap::DeallocateWithoutDefragment(HeapBlock* apPointer)
{
    if (apPointer != nullptr)
    {
        CriticalSectionGuard guard(&this->CriticalSectionO);
        iBlockMemAllocated += -32 - (((apPointer[-1].uiMemSize & 0x1fffffffffffffffULL) + 15) & ~15ULL);
        AbstractHeap_AddBlockToFreeList(this, apPointer - 1);
    }
}
}   // namespace ns_UnitTestMemoryHeap_DeallocateWithoutDefragment

// @f4 0x141b1a7a0  bscore/MemoryHeap.cpp:389
unsigned long long AbstractHeap_GetLargeFreeTreeForSize(unsigned int size);

// src: reasoned layout: a table of pointers at +0x1a8
struct Heap_141b1a7a0 {
    char unk000[0x1a8];
    void* bins[1];  // 1a8
};

// src: reasoned; the bin for the size (AbstractHeap_GetLargeFreeTreeForSize gives the bin index). Name unknown.
void* UnitTestMemoryHeap_QLargeBlockTree(const Heap_141b1a7a0* heap, unsigned int size)
{
    return heap->bins[AbstractHeap_GetLargeFreeTreeForSize(size)];
}

// @f4 0x141b1a820
namespace ns_MemoryHeap_scalar_deleting_dtor {
extern "C" void* MemoryHeap_vftable;
extern "C" void AbstractHeap_DeleteHeap(void* self);
extern "C" void AbstractHeap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct MemoryHeap {
    void* vtable;
    uint8_t unk08[0x2a0];
    uint8_t bDeletingHeap;
};

extern "C" MemoryHeap* MemoryHeap_scalar_deleting_dtor(MemoryHeap* self, int flags)
{
    self->vtable = &MemoryHeap_vftable;
    AbstractHeap_DeleteHeap(self);
    self->bDeletingHeap = 1;
    AbstractHeap_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_MemoryHeap_scalar_deleting_dtor

// @f4 0x141b1a890
namespace ns_UnitTestMemoryHeap_scalar_deleting_dtor {
extern "C" void* MemoryHeap_vftable;
extern "C" void AbstractHeap_DeleteHeap(void* self);
extern "C" void AbstractHeap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct UnitTestMemoryHeap {
    void* vtable;
    uint8_t unk08[0x2a0];
    uint8_t bDeletingHeap;
};

extern "C" UnitTestMemoryHeap* UnitTestMemoryHeap_scalar_deleting_dtor(UnitTestMemoryHeap* self, int flags)
{
    self->vtable = &MemoryHeap_vftable;
    AbstractHeap_DeleteHeap(self);
    self->bDeletingHeap = 1;
    AbstractHeap_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_UnitTestMemoryHeap_scalar_deleting_dtor

// @f4 0x141b1a9c0  bscore/AbstractHeap.h:60
// src: reasoned layout: a block base at +0x80 and its size at +0x48
struct Heap_141b1a9c0 {
    char unk00[0x48];
    unsigned long long size;  // 48
    char unk50[0x30];
    char* base;               // 80
};

// src: reasoned; true when the address lies inside the block. Name unknown.
bool AbstractHeap_PointerInHeap(const Heap_141b1a9c0* heap, const char* address)
{
    return address >= heap->base && address < heap->base + heap->size;
}

// @f4 0x141b1a9e0  bscore/HeapBlocks.h:95
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* HeapBlock_Prev(UnkObject* self) {
    return self->unk08;
}

// @f4 0x141b1a9f0  bscore/HeapBlocks.h:123
// src: reasoned; sets bit 61 of the word. Name unknown.
void HeapBlock_SetAsDecommitted(unsigned long long* word)
{
    *word |= 0x2000000000000000;
}

// @f4 0x141b1aa00  bscore/HeapBlocks.h:155
// src: reasoned; the size rounded up to 16 bytes plus a 32-byte header. Name unknown.
unsigned long long HeapBlock_TotalSize(unsigned long long size)
{
    return ((size + 15) & ~15ull) + 0x20;
}
