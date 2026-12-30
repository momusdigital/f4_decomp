// Functions of game/interface/hud/ScopedHUDInventoryChangeMessageHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "types/ExtraDataList.h"

// @f4 0x140ae1380  game/interface/hud/ScopedHUDInventoryChangeMessageHelper.cpp:86
namespace ns_ScopedHUDInventoryChangeMessageHelper_HandleRemoveFromStack {
class TESBoundObject;

class BGSInventoryItem {
public:
    static const char* GetDisplayFullName(TESBoundObject& arObject, const ExtraDataList& arExtra);
};

class BSFixedStringCS {
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();

    const char* pData;
};

struct HUDInventoryChangeMessageEvent {
    TESBoundObject* pObject;
    BSFixedStringCS DisplayName;
    unsigned int uiCount;
    unsigned int uiType;

private:
    static bool MatchesDisplayName(const HUDInventoryChangeMessageEvent& arA, const HUDInventoryChangeMessageEvent& arB);
    friend class ScopedHUDInventoryChangeMessageHelper;
};

template <int N>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? Data.cLocal : Data.pHeap; }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char cLocal[N];
    } Data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& arElement);
    T& operator[](unsigned int aIndex) { return static_cast<T*>(this->QBuffer())[aIndex]; }

    template <class Compare>
    int GetIndex(const T& value, Compare equal) {
        int found = -1;
        const unsigned int count = this->size;
        for (unsigned int i = 0; i < count && found == -1; ++i) {
            if (equal((*this)[i], value)) {
                found = i;
            }
        }
        return found;
    }
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

class ScopedHUDInventoryChangeMessageHelper {
public:
    void HandleRemoveFromStack(const ExtraDataList& arExtra, unsigned int aNumRemoved);

    TESBoundObject* pBoundObject;
    BSTSmallArray<HUDInventoryChangeMessageEvent, 4> RemoveItemDataA;
};

// src: PC_PDB_2019 0x140ae1380
void ScopedHUDInventoryChangeMessageHelper::HandleRemoveFromStack(const ExtraDataList& arExtra, unsigned int aNumRemoved)
{
    if (aNumRemoved) {
        const char* name = BGSInventoryItem::GetDisplayFullName(*pBoundObject, arExtra);
        HUDInventoryChangeMessageEvent newData = {pBoundObject, name, aNumRemoved, 1};
        int iFound = RemoveItemDataA.GetIndex(newData, HUDInventoryChangeMessageEvent::MatchesDisplayName);
        if (iFound == -1) {
            RemoveItemDataA.Add(newData);
        } else {
            RemoveItemDataA[iFound].uiCount += aNumRemoved;
        }
    }
}
}   // namespace ns_ScopedHUDInventoryChangeMessageHelper_HandleRemoveFromStack

// @f4 0x140ae1890  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDInventoryChangeMessageEvent_96 {
// src: PDB 1.10.155

extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

class BSFixedStringCS {
public:
    const char* s;
    BSFixedStringCS(const BSFixedStringCS& o);
};

struct HUDInventoryChangeMessageEvent {
    uint64_t pBoundObject;
    BSFixedStringCS name;
    uint32_t Count;
    uint32_t eChangeType;
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;
    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() { return (capacity & 0x80000000u) ? storage.local : storage.heap; }
};

struct LocalFunctor {
    void* vftable;
    BSTSmallArrayHeapAllocator<96>* allocator;
    __forceinline LocalFunctor(BSTSmallArrayHeapAllocator<96>* a) : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

template <>
uint32_t BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::Add(const HUDInventoryChangeMessageEvent& aValue) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), GetCapacity(), sizeof(HUDInventoryChangeMessageEvent));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<HUDInventoryChangeMessageEvent*>(GetData()) + idx) HUDInventoryChangeMessageEvent(aValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_HUDInventoryChangeMessageEvent_96
