// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include <xaudio2.h>
#include <xaudio2fx.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <xapo.h>
#include "types/ScrapHeap.h"

// @f4 0x141af2ea0  bscore/BSTArray.inl:584
namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Add {
struct IXAudio2Voice;

#pragma pack(push, 1)
struct XAUDIO2_SEND_DESCRIPTOR
{
    uint32_t Flags;
    IXAudio2Voice* pOutputVoice;
};
#pragma pack(pop)

class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    XAUDIO2_SEND_DESCRIPTOR* data;
    uint32_t capacity;
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;

    uint32_t Add(const XAUDIO2_SEND_DESCRIPTOR& aValue);
};

uint32_t ScrapArray::Add(const XAUDIO2_SEND_DESCRIPTOR& aValue)
{
    uint32_t capacity = this->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(XAUDIO2_SEND_DESCRIPTOR));
    if (index != 0xffffffff)
        new (data + index) XAUDIO2_SEND_DESCRIPTOR(aValue);
    return index;
}
}   // namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Add

// @f4 0x141af2f10  bscore/BSTArray.inl:584
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Add {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct XAudio2Monitor
{
    uint64_t pDSP;
    uint64_t pSubmixVoice;
};

struct ElementArray : public BSTSmallArrayHeapAllocator<0x80>
{
    BSTArrayBase base;          // 0x88

    uint32_t BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Add(const XAudio2Monitor* source);
};

uint32_t ElementArray::BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Add(const XAudio2Monitor* aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(XAudio2Monitor));
    if (index != 0xFFFFFFFF)
    {
        XAudio2Monitor* element = &((XAudio2Monitor*)GetData())[index];
        if (element)
        {
            element->pDSP = aValue->pDSP;
            element->pSubmixVoice = aValue->pSubmixVoice;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Add

// @f4 0x141af2fb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_AddUninitialized {
struct XAUDIO2_SEND_DESCRIPTOR;  // XAUDIO2_SEND_DESCRIPTOR
class ScrapHeap;

// BSTArray<XAUDIO2_SEND_DESCRIPTOR, BSScrapArrayAllocator>
struct XAUDIO2_SEND_DESCRIPTORArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t XAUDIO2_SEND_DESCRIPTORArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(XAUDIO2_SEND_DESCRIPTOR) */);
}
}   // namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141af2ff0  bscore/BSTArray.inl:731
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
public:
    uint32_t BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    return AddUninitialized(functor, oldCapacity, 16);
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_AddUninitialized

// @f4 0x141af4720  bscore/BSTArray.inl:451
namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_SetAllocSize {
struct ScrapArray_141af4720 : public BSScrapArrayAllocator, public BSTArrayBase
{
    void BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_SetAllocSize(uint32_t newCapacity);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

void ScrapArray_141af4720::BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, cap, aiAllocSize, 0xc);
}
}   // namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_SetAllocSize
