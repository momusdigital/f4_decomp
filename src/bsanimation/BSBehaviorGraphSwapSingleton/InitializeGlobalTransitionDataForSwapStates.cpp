#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"

class hkbStateMachine;
class hkbBehaviorGraph;

class BShkbGlobalTransitionData : public hkReferencedObject
{
};

struct BSTSmartPointerHavokRefCount
{
    static void Acquire(hkReferencedObject* apObject) { apObject->addReference(); }
    static void Release(hkReferencedObject* apObject) { apObject->removeReference(); }
};

template<class T, class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(BSTSmartPointer const& arOther)
    {
        if (arOther.pPtr)
            RefCount::Acquire(arOther.pPtr);
        pPtr = arOther.pPtr;
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCount::Release(pPtr);
        pPtr = 0;
    }
    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

// The animation graph fields this function reads.  src: reasoned
class BShkbAnimationGraph
{
public:
    unsigned char m_pad0[0xc0];
    hkbBehaviorGraph* pBehaviorGraph;   // 0xc0
    unsigned char m_padC8[0x48];
    BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> spGlobalTransitionData;   // 0x110
};



template<class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T Data[N];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        T& operator*() const { return *pPos; }
        bool operator!=(iterator const& arOther) const { return pPos != arOther.pPos; }
        iterator& operator++()
        {
            ++pPos;
            if (pPos >= pPage->Data + N)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->Data;
            }
            return *this;
        }

        T* pPos;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pFree(0), pCurrAddPos(0), pCurrHeadPos(0), uiSize(0) {}
    ~BSTObjectArena();

    unsigned int size() const { return uiSize; }

    iterator end() const
    {
        T* pPos = pCurrAddPos;
        if (pCurr && pCurrAddPos >= pCurr->Data + N && pCurr->pNext)
            pPos = pCurr->pNext->Data;
        return iterator(pPos, 0);
    }

    iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pFree;          // 0x20
    T* pCurrAddPos;       // 0x28
    T* pCurrHeadPos;      // 0x30
    unsigned int uiSize;  // 0x38
};

class hkbBehaviorGraph
{
public:
    // Only the fields this function writes.  src: reasoned
    struct StateMachineInfo
    {
        unsigned char m_pad0[0x20];
        hkArray<int>* m_stateIndexToChildInfoIndex;   // 0x20
        int m_parentInfoIndex;                         // 0x28
        int m_parentStateIndex;                        // 0x2c
    };

    class GlobalTransitionData;
};

// Layout from the PDB.

class hkbBehaviorGraph::GlobalTransitionData : public hkReferencedObject
{
public:
    hkArray<StateMachineInfo> m_stateMachineInfos;                            // 0x10
    hkArray<int> m_eventlessGlobalTransitionStateMachineIndices;              // 0x20
    hkPointerMap<hkbStateMachine*, int> m_stateMachineTemplateToIndexMap;     // 0x30
    hkPointerMap<int, hkArray<int>*> m_eventToStateMachineInfoIndices;        // 0x40
    hkPointerMap<unsigned short, hkbStateMachine*> m_idToStateMachineTemplateMap;   // 0x50
};

namespace
{
class SubGraphEventSymbolMap : public hkReferencedObject
{
};

// src: reasoned
struct SubGraphEventEntry
{
    unsigned int uiEventID;   // 0x0
    BSTSmartPointer<SubGraphEventSymbolMap, BSTSmartPointerHavokRefCount> spSymbolMap;   // 0x8
};

}

// The local buffer is used while the capacity's high bit is set
template<> class BSTSmallArrayHeapAllocator<32>
{
public:
    const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return LocalBuffer;
        return pHeapBuffer;
    }

    uint32_t uiCapacity;   // 0x0
    union
    {
        void* pHeapBuffer;
        unsigned char LocalBuffer[32];
    };   // 0x8
};

namespace
{
// src: reasoned
struct BehaviorGraphSwapData
{
    void* pOwner;                         // 0x00 (not read here)
    BShkbAnimationGraph* pAnimationGraph; // 0x08
    BSTArray<SubGraphEventEntry, BSTSmallArrayHeapAllocator<32> > EntriesA;   // 0x10
    bool bFlag40;                         // 0x40 (not read here)
    bool bSwapClone;                      // 0x41
};

void CalculateStateIndexLookup(BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> const& arStateA, hkbStateMachine const* apStateMachineClone, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>& arIndexLookup);
int CopyCachedGlobalTransitionDataIntoCurrent(BSTSmartPointer<BShkbGlobalTransitionData, BSTSmartPointerHavokRefCount> const& arCached, hkbBehaviorGraph::GlobalTransitionData& arGlobalTransitionData, hkbBehaviorGraph* apBehaviorGraph, SubGraphEventSymbolMap const* apSymbolMap, bool abSwapClone);
}

namespace BSBehaviorGraphSwapUtils
{
hkbStateMachine& GetTemplateStateMachine();
}

namespace
{
// src: PC_PDB_2019 0x1416f6850
void InitializeGlobalTransitionDataForSwapStates(hkbBehaviorGraph::GlobalTransitionData& arGlobalTransitionData, BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> const& arStateA, hkbStateMachine* apStateMachineClone)
{
    BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32> indexLookupA;
    CalculateStateIndexLookup(arStateA, apStateMachineClone, indexLookupA);

    int templateIndex = arGlobalTransitionData.m_stateMachineTemplateToIndexMap.getWithDefault(&BSBehaviorGraphSwapUtils::GetTemplateStateMachine(), -1);
    if (templateIndex < arGlobalTransitionData.m_stateMachineInfos.getSize())
    {
        if (!arGlobalTransitionData.m_stateMachineInfos[templateIndex].m_stateIndexToChildInfoIndex)
            arGlobalTransitionData.m_stateMachineInfos[templateIndex].m_stateIndexToChildInfoIndex = new hkArray<int>(indexLookupA.size() + 1, -1);

        BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::iterator it = indexLookupA.begin();
        int stateIndex = 1;
        for (; it != indexLookupA.end(); ++it)
        {
            BehaviorGraphSwapData const& data = static_cast<BehaviorGraphSwapData const*>(arStateA.data)[*it];
            if (data.pAnimationGraph && data.pAnimationGraph->pBehaviorGraph)
            {
                int childIndex = CopyCachedGlobalTransitionDataIntoCurrent(data.pAnimationGraph->spGlobalTransitionData, arGlobalTransitionData, data.pAnimationGraph->pBehaviorGraph,
                    data.EntriesA.size ? BSTSmartPointer<SubGraphEventSymbolMap, BSTSmartPointerHavokRefCount>(static_cast<SubGraphEventEntry const*>(data.EntriesA.QBuffer())->spSymbolMap) : BSTSmartPointer<SubGraphEventSymbolMap, BSTSmartPointerHavokRefCount>(),
                    !data.bSwapClone);
                (*arGlobalTransitionData.m_stateMachineInfos[templateIndex].m_stateIndexToChildInfoIndex)[stateIndex] = childIndex;
                arGlobalTransitionData.m_stateMachineInfos[childIndex].m_parentInfoIndex = templateIndex;
                arGlobalTransitionData.m_stateMachineInfos[childIndex].m_parentStateIndex = stateIndex;
            }
            ++stateIndex;
        }
    }
}
}
