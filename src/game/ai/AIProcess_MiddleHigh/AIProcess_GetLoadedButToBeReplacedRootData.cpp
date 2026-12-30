#include "f4_common.h"
#include "AIProcess.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <type_traits>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// Collects the subgraph root data of an actor whose subgraphs were replaced while the game was loading them.
// src: PC_PDB_2019 0x140e71d60  (AIProcess::GetLoadedButToBeReplacedRootData)

// One engine handle for an animation subgraph.  src: PDB 1.10.155
struct SubgraphIdentifier
{
    bool operator==(const SubgraphIdentifier& arOther) const { return ulIdentifier == arOther.ulIdentifier; }

    unsigned __int64 ulIdentifier;   // 0x0
};

// The roots registered for one subgraph, as the idle manager keeps them.  src: PDB 1.10.155
struct SubGraphIdleRootData
{
    SubgraphIdentifier SubGraphID;   // 0x0
    BSFixedString IdleRootName;      // 0x8
    unsigned __int8 cCount;          // 0x10
    unsigned __int8 cActiveCount;    // 0x11
    bool bForFirstPerson;            // 0x12
};

// A root handed to the animation system for one subgraph.  src: PDB 1.10.155
struct BGSBehaviorRootData
{
    BSFixedString IdleManagerRootToUse;   // 0x0
    BSFixedString BehaviorRootFilename;   // 0x8
    SubgraphIdentifier Identifier;        // 0x10
    bool bFirstPerson;                    // 0x18
};

void BSTObjectArenaScrapAllocBase_ctor(void* apAllocator);   // BSTObjectArenaScrapAllocBase::BSTObjectArenaScrapAllocBase



// A queue of values kept in pages of N, walked with Begin() and End().  src: PDB 1.10.155
template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[N];     // 0x0
        Page* pNext;    // 0x100

        T* Begin() { return Items; }
        T* End() { return Items + N; }
    };

    class Iterator
    {
    public:
        Iterator() : pCurrPos(nullptr), pCurrPage(nullptr) {}
        Iterator(T* apPos, Page* apPage) : pCurrPos(apPos), pCurrPage(apPage) {}

        // A full page hands the walk on to the next one.
        __forceinline Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->End())
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage != nullptr)
                    pCurrPos = pCurrPage->Begin();
            }
            return *this;
        }

        T* pCurrPos;      // 0x0
        Page* pCurrPage;  // 0x8
    };

    BSTObjectArena()
        : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0)
    {
    }

    // Appends a copy of the value, taking a page from the free list or the scrap heap when the last one is full.
    void push_back(const T& arValue);

    // A position that has run past its page moves on to the first value of the next page.
    static __forceinline T* NormalizePos(Page* pPage, T* pPos)
    {
        if (pPage != nullptr && pPos >= pPage->End())
        {
            Page* pNextPage = pPage->pNext;
            if (pNextPage != nullptr)
                pPos = pNextPage->Begin();
        }
        return pPos;
    }

    // An empty queue has nothing to walk, so it yields the end position.
    __forceinline Iterator Begin()
    {
        return pCurrHeadPos == pCurrAddPos
                   ? Iterator(NormalizePos(pCurr, pCurrAddPos), nullptr)
                   : Iterator(pHead != nullptr ? pCurrHeadPos : nullptr, pHead);
    }

    __forceinline Iterator End() { return Iterator(NormalizePos(pCurr, pCurrAddPos), nullptr); }

    // True when the queue holds the value.
    // Q14: Read the lookup key after confirming that the arena has an item to compare.
    template <class Key>
    __forceinline bool Contains(Key getKey)
    {
        const Iterator first = Begin();
        Iterator it(first.pCurrPos, first.pCurrPage);
        const Iterator itEnd = End();
        if (it.pCurrPos != itEnd.pCurrPos)
        {
            const T& key = getKey();
            do
            {
                if (*it.pCurrPos == key)
                    return true;
                ++it;
            } while (it.pCurrPos != itEnd.pCurrPos);
        }
        return false;
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    T* pCurrAddPos;       // 0x28
    T* pCurrHeadPos;      // 0x30
    uint32_t Size;        // 0x38
};

// src: reasoned. The allocator holds the roots in a contiguous buffer.
inline const SubGraphIdleRootData& GetIdleRoot(const void* buffer, size_t elementOffset)
{
    const auto* entry = static_cast<const char*>(buffer) + elementOffset;
    return *reinterpret_cast<const SubGraphIdleRootData*>(entry);
}

// The middle/high process data of an actor, up to the subgraph tables this file walks.  src: PDB 1.10.155
struct MiddleHighProcessData
{
    std::aligned_storage<0x268, 8>::type precedingProcessData;
    BSTArray<SubGraphIdleRootData, BSTArrayHeapAllocator> SubGraphIdleManagerRootA;   // 0x268
    std::aligned_storage<0x50, 8>::type interveningProcessData;
    BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > CurrentDefaultSubGraphID;     // 0x2d0
    BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > RequestedDefaultSubGraphID;   // 0x2f0
    BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > CurrentWeaponSubGraphID;      // 0x310
    BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> > RequestedWeaponSubGraphID;    // 0x330
};

void BSTArray_ForEach_lambda_13756b5e(BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >* apIdentifiers, const void* apCollector);
void BSTArray_ForEach_lambda_78bb82ff(BSTArray<SubgraphIdentifier, BSTSmallArrayHeapAllocator<16> >* apIdentifiers, const void* apCollector);
void* BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Reserve(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>* apRoots);
void BGSBehaviorRootData_ctor_BSFixedString(BGSBehaviorRootData* apRoot, const BSFixedString* apIdleManagerRootToUse, const BSFixedString* apBehaviorRootFilename,
                   const SubgraphIdentifier* apIdentifier, bool abFirstPerson);
void BSFixedString_ctor_2(BSFixedString* apName, const BSFixedString* apSource);
namespace BehaviorNameRemappingSingleton
{
bool GetRemappedBehaviorName(BSFixedString& arName);  // src: PC_PDB_2019 0x14002af10
}
void BSFixedString_dtor(BSFixedString* apName);
void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_dtor(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32>* apIdentifiers);

bool AIProcess_GetLoadedButToBeReplacedRootData(const AIProcess* apProcess, BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>& arBehaviorRootA)
{
    bool bLoadedButToBeReplaced = false;

    if (apProcess->pMiddleHigh != nullptr)
    {
        BSTObjectArena<SubgraphIdentifier, BSTObjectArenaScrapAlloc, 32> identifiersToSaveDataFor;

        if (apProcess->pMiddleHigh->RequestedDefaultSubGraphID.size != 0)
        {
            auto collectDefaultIdentifier = [&identifiersToSaveDataFor](const SubgraphIdentifier& arIdentifier)
            {
                identifiersToSaveDataFor.push_back(arIdentifier);
            };
            BSTArray_ForEach_lambda_13756b5e(&apProcess->pMiddleHigh->CurrentDefaultSubGraphID, &collectDefaultIdentifier);
        }

        if (apProcess->pMiddleHigh->RequestedWeaponSubGraphID.size != 0)
        {
            auto collectWeaponIdentifier = [&identifiersToSaveDataFor](const SubgraphIdentifier& arIdentifier)
            {
                identifiersToSaveDataFor.push_back(arIdentifier);
            };
            BSTArray_ForEach_lambda_78bb82ff(&apProcess->pMiddleHigh->CurrentWeaponSubGraphID, &collectWeaponIdentifier);
        }

        for (uint32_t i = 0; identifiersToSaveDataFor.Size != 0; ++i)
        {
            if (i >= apProcess->pMiddleHigh->SubGraphIdleManagerRootA.size)
                break;

            const auto* idleRoots =
                static_cast<const SubGraphIdleRootData*>(apProcess->pMiddleHigh->SubGraphIdleManagerRootA.data);
            if (!identifiersToSaveDataFor.Contains([idleRoots, i]() -> const SubgraphIdentifier& { return idleRoots[i].SubGraphID; }))
                continue;

            const size_t rootOffset = i * sizeof(SubGraphIdleRootData);
            const auto& idleRoot = GetIdleRoot(idleRoots, rootOffset);
            BSFixedString idleRootName;
            BSFixedString_ctor_2(&idleRootName, &idleRoot.IdleRootName);
            BehaviorNameRemappingSingleton::GetRemappedBehaviorName(idleRootName);

            const auto& rootData = GetIdleRoot(apProcess->pMiddleHigh->SubGraphIdleManagerRootA.data, rootOffset);
            const bool bFirstPerson = rootData.bForFirstPerson;
            BGSBehaviorRootData* pBehaviorRootData = static_cast<BGSBehaviorRootData*>(BSTObjectArena_BGSBehaviorRootData_BSTObjectArenaScrapAlloc_32_Reserve(&arBehaviorRootA));
            if (pBehaviorRootData != nullptr)
                BGSBehaviorRootData_ctor_BSFixedString(pBehaviorRootData, &idleRootName, &rootData.IdleRootName, &rootData.SubGraphID,
                              bFirstPerson);

            bLoadedButToBeReplaced = true;
            BSFixedString_dtor(&idleRootName);
        }

        BSTObjectArena_SubgraphIdentifier_BSTObjectArenaScrapAlloc_32_dtor(&identifiersToSaveDataFor);
    }

    return bLoadedButToBeReplaced;
}
