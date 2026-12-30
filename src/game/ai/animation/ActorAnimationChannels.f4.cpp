// Functions of game/ai/animation/ActorAnimationChannels in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140f631e0  game/ai/animation/ActorAnimationChannels.cpp:345
// A reference-counted object deleted through its virtual destructor.
class TBO_InstanceData {
public:
    virtual void* DeleteThis(uint32_t flags);
    volatile long refCount;
};

// A lookup result holding a counted reference.
struct LookupResult {
    ~LookupResult() {
        TBO_InstanceData* held = ref;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    uint64_t key;
    TBO_InstanceData* ref;
};

class ScoredActor {
public:
    LookupResult Actor_GetCurrentWeapon(uint32_t mode);
    float CombatFormulas_CalcWeaponAnimationSpeed(const LookupResult& result, uint32_t mode);
};

// Scores actor against its own lookup result into score.
void ActorLeftWeaponSpeedChannel_Actor_float_operator_call(void* unused1, void* unused2, void* unused3, ScoredActor* arActorC, float* arfVal) {
    LookupResult result = arActorC->Actor_GetCurrentWeapon(1);
    *arfVal = arActorC->CombatFormulas_CalcWeaponAnimationSpeed(result, 1);
}

// @f4 0x140f64360  bscore/BSTObjectArena.h:149
// Destroys a paged object arena: destroys every queued item, frees every page and the free list.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* pString;
};

class ScrapHeap;

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void Deallocate(void* memory) const;
};

namespace AnimationSpeedInformationTypes
{
    // src: PC_PDB_2019 (class name)
    struct AnimationStateAdjustment
    {
        union Variable
        {
            float fValue;
            int32_t iValue;
        };

        AnimationStateAdjustment(const BSFixedString& name, int32_t value);

        BSFixedString AdjustmentName;
        Variable AdjustmentVariable;
        bool bUseFloat;
        bool bIsVariable;
    };
}

// Paged FIFO; each page holds PageSize items followed by the next-page link.  src: PC_PDB_2019 (class name)
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

private:
    void RemoveHeadPage(bool freePage)
    {
        Page* next = head->next;
        Page* page = head;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            head->next = freePages;
            freePages = head;
            head = next;
        }
    }

public:
    ~BSTObjectArena()
    {
        Clear(true);
    }

    void ClearFront(bool freePage)
    {
        readCursor->~T();
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    void Clear(bool abFreeMemory);

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

template <class T, class Allocator, unsigned int PageSize>
void BSTObjectArena<T, Allocator, PageSize>::Clear(bool abFreeMemory)
{
    while (count != 0) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        RemoveHeadPage(abFreeMemory);
    }
    tail = 0;
    writeCursor = 0;
    readCursor = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }
}

// src: PC_PDB_2019 0x140f64360
template BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::~BSTObjectArena();
