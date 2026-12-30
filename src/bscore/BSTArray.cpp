// Functions of bscore/BSTArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <stddef.h>
#include "types/ScrapHeap.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include "types/BSTAlignedScrapArrayAllocatorBase.h"

// @f4 0x141b10d00  bscore/BSTArray.cpp:505
struct Integer {
    int value;
};

Integer* BSTArrayBase_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}

// @f4 0x141b10d10  bscore/BSTArray.cpp:514
void BSTArrayBase_MoveItems(uint64_t self, uint64_t apBuffer, uint32_t auiDestIndex, uint32_t auiSrcIndex, uint32_t auiCount, uint32_t auiElemSize)
{
    static_cast<uint32_t>(memmove_s(reinterpret_cast<void*>((static_cast<uint64_t>((auiElemSize * auiDestIndex)) + apBuffer)), static_cast<size_t>((auiCount * auiElemSize)), reinterpret_cast<const void*>((static_cast<uint64_t>((auiSrcIndex * auiElemSize)) + apBuffer)), static_cast<size_t>((auiCount * auiElemSize))));
    return;
}

// @f4 0x141b10d50  bscore/BSTArray.cpp:531
class Arg1;

class Arg1
{

public:
	virtual unsigned char V0(unsigned int, unsigned int);
};

unsigned char BSTArrayBase_InitialReserve(void*, Arg1* apArg1, unsigned int auiArg2, unsigned int auiArg3)
{
	if ((unsigned int)auiArg2)
	{
	return apArg1->V0((unsigned int)auiArg2, (unsigned int)auiArg3);

	}
	return 1;
}

// @f4 0x141b10d80  bscore/BSTArray.cpp:553
class DispatchInterface_60 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
};
class DispatchInterface_38 {
public:

    virtual uint64_t Invoke(uint32_t, uint32_t) = 0;
};

uint32_t BSTArrayBase_AddUninitialized(uint64_t self, uint64_t arFunctor, uint32_t auiAllocSize, uint32_t auiElemSize)
{
    const uint32_t value91 = *reinterpret_cast<const uint32_t*>(self);
    if (!(value91 >= auiAllocSize)) {
        *reinterpret_cast<uint32_t*>(self) = static_cast<uint32_t>(static_cast<uint64_t>(value91) + 0x1);
        return value91;
    } else {
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(arFunctor);
        if (!(auiAllocSize != 0)) {
            const uint64_t callResult561 = reinterpret_cast<DispatchInterface_38*>(arFunctor)->Invoke(1, auiElemSize);
            if (!(static_cast<uint8_t>(callResult561) == 0)) {
                *reinterpret_cast<uint32_t*>(self) = 1;
                return 0;
            } else {
                return (static_cast<uint32_t>(callResult561) | 0xffffffffu);
            }
        } else {
            const uint64_t callResult961 = reinterpret_cast<DispatchInterface_60*>(arFunctor)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(value91) + 0x1), value91, 0, 0, auiElemSize);
            if (!(static_cast<uint8_t>(callResult961) == 0)) {
                *reinterpret_cast<uint32_t*>(self) = (*reinterpret_cast<const uint32_t*>(self) + 1);
                const uint32_t value1051 = *reinterpret_cast<const uint32_t*>(self);
                return (value1051 - 1);
            } else {
                return (static_cast<uint32_t>(callResult961) | 0xffffffffu);
            }
        }
    }
}

// @f4 0x141b10f40  bscore/BSTArray.cpp:646
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiAllocSize, uint32_t auiNewAllocSize, uint32_t auiElemSize)
{
    bool bResult = true;
    uint32_t uiSize = apArray->size;
    if (auiNewAllocSize < uiSize)
    {
        auiNewAllocSize = uiSize;
    }

    if (auiNewAllocSize != auiAllocSize)
    {
        if (auiNewAllocSize == 0)
        {
            arFunctor.Deallocate();
        }
        else if (auiNewAllocSize > auiAllocSize)
        {
            if (auiAllocSize == 0)
            {
                bResult = arFunctor.Allocate(auiNewAllocSize, auiElemSize);
            }
            else
            {
                bResult = arFunctor.Reallocate(auiNewAllocSize, uiSize, 0, 0, auiElemSize);
            }
        }
    }

    return bResult;
}

// @f4 0x141b10fc0  bscore/BSTArray.cpp:506
// Does nothing (an empty override or callback).
void BSTArrayBase_dtor()
{
}

// @f4 0x141b10fd0  bscore/BSTArray.cpp:35
void** BSTArrayHeapAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}

// @f4 0x141b10ff0  bscore/BSTArray.cpp:43
namespace ns_BSTArrayHeapAllocator_Allocate {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t count, uint32_t itemSize, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTArrayHeapAllocator {
    void* pBuffer;
    uint32_t iAllocSize;
};

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* self, uint32_t aiMinNewSize, uint32_t aiElemSize)
{
    uint32_t cap = 4;
    if (aiMinNewSize > cap) {
        cap = aiMinNewSize;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* ptr = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, cap * aiElemSize, 0, false);
    self->pBuffer = ptr;
    if (ptr != nullptr) {
        self->iAllocSize = cap;
    }
    return ptr != nullptr;
}
}   // namespace ns_BSTArrayHeapAllocator_Allocate

// @f4 0x141b111f0  bscore/BSTArray.cpp:130
namespace ns_BSTArrayHeapAllocator_Deallocate {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator)
{
    void* data = allocator->data;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
    allocator->data = 0;
    allocator->capacity = 0;
}
}   // namespace ns_BSTArrayHeapAllocator_Deallocate

// @f4 0x141b11250  bscore/BSTArray.cpp:36
// Does nothing (an empty override or callback).
void BSTArrayHeapAllocator_dtor()
{
}

// @f4 0x141b11260  bscore/BSTArray.cpp:160
namespace ns_BSTArrayInternal_SwapElements {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void*, size_t, const void*, size_t);

void BSTArrayInternal_SwapElements(unsigned __int64 apBuffer1, unsigned __int64 apBuffer2, unsigned __int64 apBufferTemp, unsigned int aiElemSize)
{
	memmove_s((void*)apBufferTemp, (unsigned int)aiElemSize, (const void*)apBuffer1, (unsigned int)aiElemSize);
	memmove_s((void*)apBuffer1, (unsigned int)aiElemSize, (const void*)apBuffer2, (unsigned int)aiElemSize);
	memmove_s((void*)apBuffer2, (unsigned int)aiElemSize, (const void*)apBufferTemp, (unsigned int)aiElemSize);
}
}   // namespace ns_BSTArrayInternal_SwapElements

// @f4 0x141b112d0  bscore/BSTArray.cpp:171
namespace ns_BSScrapArrayAllocator_Allocate {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t count;
};

extern "C" bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* self, uint32_t auiMinNewSize, uint32_t auiElemSize)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    self->heap = heap;
    void* data = ScrapHeap_Allocate(heap, auiMinNewSize * auiElemSize, 8);
    self->data = data;
    if (data != nullptr) {
        self->count = auiMinNewSize;
        return true;
    }
    return false;
}
}   // namespace ns_BSScrapArrayAllocator_Allocate

// @f4 0x141b114b0  bscore/BSTArray.cpp:252

// Frees a block back to its scrap heap.
void ScrapHeap_Deallocate(ScrapHeap* pHeap, void* pBuffer);

// A scratch-pad array allocator that takes its blocks from a ScrapHeap.  src: PDB 1.10.155
struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;   // src: PDB 1.10.155
    void* pBuffer;           // src: PDB 1.10.155
    unsigned int uiAllocSize; // src: PDB 1.10.155

    void Deallocate();       // src: PDB 1.10.155
};

void BSScrapArrayAllocator::Deallocate()
{
    void* pBuffer = this->pBuffer;
    if (pBuffer != nullptr)
    {
        ScrapHeap_Deallocate(this->pScrapHeap, pBuffer);
        this->pBuffer = nullptr;
        this->pScrapHeap = nullptr;
        this->uiAllocSize = 0;
    }
    else
    {
        this->uiAllocSize = 0;
    }
}

// @f4 0x141b114f0  bscore/BSTArray.cpp:280
void** BSTAlignedHeapArrayAllocatorBase_ctor(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}

// @f4 0x141b11510  bscore/BSTArray.cpp:284
namespace ns_BSTAlignedHeapArrayAllocatorBase_Allocate {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint32_t, uint64_t, uint8_t);

bool BSTAlignedHeapArrayAllocatorBase_Allocate(int64_t *self,uint8_t aucAlignment,uint32_t aiMinNewSize,unsigned int aiElemSize)

{
  int64_t allocate;
  uint32_t value2;

  value2 = 4;
  if (4 < aiMinNewSize) {
    value2 = aiMinNewSize;
  }
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  allocate = MemoryManager_Allocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint32_t)(value2 * aiElemSize),(uint64_t)(aucAlignment),(uint8_t)(1));
  *self = allocate;
  if (allocate != 0) {
    *(uint32_t *)(self + 1) = value2;
  }
  return allocate != 0;
}
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_Allocate

// @f4 0x141b115a0  bscore/BSTArray.cpp:307

extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

struct MemoryManagerAccess : MemoryManager {
    static __forceinline void Init() { UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};

static __forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManagerAccess::Init();
    }
    return *(MemoryManager*)MemoryManager_Instance_cbuffer;
}


// src: PC_PDB_2019 0x141b115a0
bool BSTAlignedHeapArrayAllocatorBase::Reallocate(unsigned char aucAlignment, unsigned int aiMinNewSizeInItems,
                                                   unsigned int aiFrontCopyCount, unsigned int aiShiftCount,
                                                   unsigned int aiBackCopyCount, unsigned int aiElemSize)
{
    unsigned int iNewSize = aiMinNewSizeInItems;
    if (iAllocSize * 2 > iNewSize)
        iNewSize = iAllocSize * 2;

    bool bSuccess;
    if (!pBuffer) {
        unsigned int iInitialSize = 4;
        if (iNewSize > iInitialSize)
            iInitialSize = iNewSize;
        pBuffer = GetMemoryManager().Allocate(iInitialSize * aiElemSize, aucAlignment, true);
        if (pBuffer)
            iAllocSize = iInitialSize;
        bSuccess = pBuffer != 0;
    } else {
        char* pNewBuffer = (char*)GetMemoryManager().Allocate(iNewSize * aiElemSize, aucAlignment, true);
        bSuccess = pNewBuffer != 0;
        if (bSuccess) {
            if (aiFrontCopyCount)
                memmove_s(pNewBuffer, aiFrontCopyCount * aiElemSize, pBuffer, aiFrontCopyCount * aiElemSize);
            if (aiBackCopyCount)
                memmove_s(pNewBuffer + (aiFrontCopyCount + aiShiftCount) * aiElemSize, aiBackCopyCount * aiElemSize,
                          (char*)pBuffer + aiFrontCopyCount * aiElemSize, aiBackCopyCount * aiElemSize);
            void* pOldBuffer = pBuffer;
            if (pOldBuffer)
                GetMemoryManager().Deallocate(pOldBuffer, true);
            pBuffer = pNewBuffer;
            iAllocSize = iNewSize;
        }
    }
    return bSuccess;
}

// @f4 0x141b11720  bscore/BSTArray.cpp:365
namespace ns_BSTAlignedHeapArrayAllocatorBase_Deallocate {
struct BSTAlignedHeapArrayAllocatorBase;

struct BSTAlignedHeapArrayAllocatorBase
{
	unsigned __int64 pBuffer;
	unsigned int iAllocSize;
    void Deallocate();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSTAlignedHeapArrayAllocatorBase::Deallocate()
{
	unsigned __int64 v0 = pBuffer;
	if (v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, true);
	pBuffer = 0;
	iAllocSize = 0;
	return;
	}
	pBuffer = 0;
	iAllocSize = 0;
}
}   // namespace ns_BSTAlignedHeapArrayAllocatorBase_Deallocate

// @f4 0x141b11790  bscore/BSTArray.cpp:281
// Does nothing (an empty override or callback).
void BSTAlignedHeapArrayAllocatorBase_dtor()
{
}

// @f4 0x141b117a0  bscore/BSTArray.cpp:392
namespace ns_BSTAlignedScrapArrayAllocatorBase_ctor {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTAlignedScrapArrayAllocatorBase {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t iAllocSize;
};

extern "C" BSTAlignedScrapArrayAllocatorBase* BSTAlignedScrapArrayAllocatorBase_ctor(BSTAlignedScrapArrayAllocatorBase* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    self->pScrapHeap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    self->pBuffer = nullptr;
    self->iAllocSize = 0;
    return self;
}
}   // namespace ns_BSTAlignedScrapArrayAllocatorBase_ctor

// @f4 0x141b117f0  bscore/BSTArray.cpp:396
namespace ns_BSTAlignedScrapArrayAllocatorBase_Allocate {
uint64_t ScrapHeap_Allocate(uint64_t, uint64_t, uint64_t);

bool BSTAlignedScrapArrayAllocatorBase_Allocate(uint64_t *self,uint8_t aucAlignment,uint32_t aiMinNewSize,unsigned int aiElemSize)

{

  int64_t allocate;

  uint32_t value2;

  value2 = 4;

  if (4 < aiMinNewSize) {

    value2 = aiMinNewSize;

  }

  allocate = ScrapHeap_Allocate((uint64_t)(*self),(uint64_t)(value2 * aiElemSize),(uint64_t)(aucAlignment));

  self[1] = allocate;

  if (allocate != 0) {

    *(uint32_t *)(self + 2) = value2;

  }

  return allocate != 0;

}
}   // namespace ns_BSTAlignedScrapArrayAllocatorBase_Allocate

// @f4 0x141b11850  bscore/BSTArray.cpp:419
extern "C" {
__declspec(dllimport) int __cdecl memmove_s(void* dest, size_t numberOfElements, const void* src, size_t count);
void* ScrapHeap_Allocate(void*, size_t, size_t);
void ScrapHeap_Deallocate(void*, void*);
}

struct ScrapAlloc {
    void* heap;
    void* data;
    uint32_t capacity;
};

extern "C" bool BSTAlignedScrapArrayAllocatorBase_Reallocate(ScrapAlloc* self, uint8_t align, uint32_t minCap, uint32_t frontCount, uint32_t gapCount, uint32_t backCount, uint32_t elemSize) {
    uint32_t doubled = 2 * self->capacity;
    uint32_t newCap = (doubled > minCap) ? doubled : minCap;
    bool result;

    if (!self->data) {
        uint32_t allocCap = (newCap > 4) ? newCap : 4;
        self->data = ScrapHeap_Allocate(self->heap, allocCap * elemSize, align);
        if (self->data) {
            self->capacity = allocCap;
        }
        result = (self->data != 0);
    } else {
        void* newData = ScrapHeap_Allocate(self->heap, newCap * elemSize, align);
        result = (newData != 0);
        if (result) {
            if (frontCount) {
                uint32_t bytes = frontCount * elemSize;
                memmove_s(newData, bytes, self->data, bytes);
            }
            if (backCount) {
                uint32_t bytes = backCount * elemSize;
                memmove_s((char*)newData + (frontCount + gapCount) * elemSize, bytes, (char*)self->data + frontCount * elemSize, bytes);
            }
            ScrapHeap_Deallocate(self->heap, self->data);
            self->data = newData;
            self->capacity = newCap;
        }
    }
    return result;
}

// @f4 0x141b11960  bscore/BSTArray.cpp:476


void ScrapHeap_Deallocate(unsigned __int64, unsigned __int64);

void BSTAlignedScrapArrayAllocatorBase::Deallocate()
{
	ScrapHeap_Deallocate(pScrapHeap, pBuffer);
	pBuffer = 0;
	iAllocSize = 0;
}

// @f4 0x141b11990  bscore/BSTArray.cpp:393
// Does nothing (an empty override or callback).
void BSTAlignedScrapArrayAllocatorBase_dtor()
{
}
