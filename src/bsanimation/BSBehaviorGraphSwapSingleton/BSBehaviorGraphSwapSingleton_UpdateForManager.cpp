#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/SubgraphHandle.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BSSubBehaviorGraphSingleton.h"
#include "types/SharedBehaviorGraphData.h"
#include "types/BSTObjectArenaScrapAlloc.h"

extern "C" {
extern __declspec(thread) int etMemContextS;
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

class BShkbAnimationGraph;
class hkbStateMachine;
class hkbGenerator;

extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton; // src: PC_PDB_2019 pinstanceS

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// The game's reentrant lock body (out-of-line copy: 0x1400244d0).
inline void BSSpinLock::Lock(const char* apId)
{
    const uint32_t uiThread = GetCurrentThreadId();
    if (owningThread == uiThread) {
        _InterlockedIncrement((long*)&lockCount);
    } else {
        uint32_t uiSpins = 0;
        while (_InterlockedCompareExchange((long*)&lockCount, 1, 0) != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        owningThread = uiThread;
        _mm_mfence();
    }
}


class hkbBehaviorGraph {
public:
    char cGeneratorData[0x38];
    hkStringPtr m_name;
};


struct BehaviorGraphSwapData {
    SubgraphHandle SubgraphHandle;
    const SharedBehaviorGraphData* pSharedData;
    char cSymbolMap[0x30];
    unsigned char ucUseCount;
    bool bWaitingForRemove;
    bool IsInUse() const { return ucUseCount > 0 || bWaitingForRemove; } // src: reasoned (inline test the code repeats)
};


template <class T, class Allocator, unsigned int Count>
class BSTObjectArena : public Allocator {
public:
    struct Page {
        T Buffer[Count];
        Page* pNext;
    };
    struct iterator {
        iterator(T* apPos, Page* apPage) : pCurrPos(apPos), pCurrPage(apPage) {}
        bool operator!=(const iterator& arRHS) const { return pCurrPos != arRHS.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        iterator& operator++() {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->Buffer + Count) {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->Buffer;
            }
            return *this;
        }
        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena()
        : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr),
          pCurrAddPos(nullptr), pCurrHeadPos(nullptr), uiSize(0) {}
    ~BSTObjectArena();

    T* Fixup(T* apPos) const {
        T* pPos = apPos;
        if (pCurr && apPos >= pCurr->Buffer + Count) {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = pNext->Buffer;
        }
        return pPos;
    }
    iterator begin() {
        return pCurrHeadPos == pCurrAddPos ? iterator(Fixup(pCurrAddPos), nullptr)
                                           : iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }
    iterator end() { return iterator(Fixup(pCurrAddPos), pCurr); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int uiSize;
};

struct lambda_9f609f42a18d705985ccca5b40baa3d7 {
    BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>* pGraphToUpdateForA;
};

struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    hkRefPtr<hkbStateMachine> spSwapStateMachineClone;
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;
    BSSpinLock* pInstanceDataLock;
};

class BShkbAnimationGraph {
public:
    char cGraphData[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
};

void BSAnimationGraphManager_ForEachAnimationGraph_lambda_9f609f42(const BSAnimationGraphManager& arManager, lambda_9f609f42a18d705985ccca5b40baa3d7& arFunctor);
unsigned int TryRemoveBehaviorGraphSwap(const BShkbAnimationGraph& arGraph, BShkbAnimationGraphSwapData& arSwapData, unsigned int auiIndex);
void SetupNewSharedData(const BShkbAnimationGraph& arGraph, BehaviorGraphSwapData& arSwapData);
void SetAnimationSkeletons(const BShkbAnimationGraph& arGraph, const SharedBehaviorGraphData* apSharedData);
void RelinkGlobalTransitions(const BShkbAnimationGraph& arGraph, const BShkbAnimationGraphSwapData& arSwapData, hkRefPtr<hkbStateMachine>& arStateMachine);
void hkbStateMachine_addState(hkbStateMachine* apStateMachine, int aiStateId, hkbGenerator* apGenerator, const char* apName);

// Priorities of the game's IO tasks; their names are not known here.
enum IO_TASK_PRIORITY
{
};

const SharedBehaviorGraphData* BSSubBehaviorGraphSingleton_GetDataIfLoaded(BSSubBehaviorGraphSingleton* apSingleton, const SubgraphHandle& arHandle, const IO_TASK_PRIORITY& arPriority);

namespace
{
    // @f4-second-body 0x1416f59b0
    // src: PC_PDB_2019 0x1416f59b0
    bool RetrieveAndSetupSharedData(const BShkbAnimationGraph& arGraph, int aiStateIndex, BehaviorGraphSwapData& arData,
                                    hkbStateMachine* apSwapStateMachine, hkbBehaviorGraph* apLocalBehavior,
                                    const IO_TASK_PRIORITY& arPriority)
    {
        arData.pSharedData = BSSubBehaviorGraphSingleton_GetDataIfLoaded(BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton, arData.SubgraphHandle, arPriority);
        if (!arData.pSharedData)
            return false;
        SetupNewSharedData(arGraph, arData);
        SetAnimationSkeletons(arGraph, arData.pSharedData);
        hkbBehaviorGraph* pRoot = arData.pSharedData->pRootSubGraph;
        if (pRoot && apSwapStateMachine && apLocalBehavior)
            hkbStateMachine_addState(apSwapStateMachine, aiStateIndex, reinterpret_cast<hkbGenerator*>(pRoot), pRoot->m_name.cString());
        return true;
    }
}

class BSBehaviorGraphSwapSingleton {
public:
    void UpdateForManager(const BSAnimationGraphManager& arManagerC);
};

// src: PC_PDB_2019 0x1416f3350
void BSBehaviorGraphSwapSingleton::UpdateForManager(const BSAnimationGraphManager& arManagerC)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(115), false, 0, 0);
    BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32> graphToUpdateForA;
    lambda_9f609f42a18d705985ccca5b40baa3d7 kCollect = { &graphToUpdateForA };
    BSAnimationGraphManager_ForEachAnimationGraph_lambda_9f609f42(arManagerC, kCollect);

    for (BShkbAnimationGraph* pGraph : graphToUpdateForA) {
        BSSpinLock* pRelinkLock = nullptr;
        if (pGraph && pGraph->pSwapData) {
            BShkbAnimationGraphSwapData* pSwapData = pGraph->pSwapData;
            {
                BSAutoLock<BSSpinLock> kLock(*pSwapData->pInstanceDataLock);
                bool bChanged = false;
                for (unsigned int i = 0; i < pSwapData->SubBehaviorA.size; ++i) {
                    if (static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data)[i].IsInUse() && static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data)[i].bWaitingForRemove) {
                        bChanged = TryRemoveBehaviorGraphSwap(*pGraph, *pSwapData, i) != 0 || bChanged;
                    } else if (static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data)[i].IsInUse() && !static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data)[i].pSharedData) {
                        bChanged = RetrieveAndSetupSharedData(*pGraph, i + 1, static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data)[i], pSwapData->spSwapStateMachineClone.val(),
                                                              pSwapData->spLocalBehavior.val(), static_cast<IO_TASK_PRIORITY>(7)) ||
                                   bChanged;
                    }
                }
                if (bChanged && pSwapData->spLocalBehavior.val())
                    pRelinkLock = pSwapData->pInstanceDataLock;
            }
            if (pRelinkLock) {
                BSAutoLock<BSSpinLock> kRelinkLock(pRelinkLock);
                RelinkGlobalTransitions(*pGraph, *pSwapData, pSwapData->spSwapStateMachineClone);
            }
        }
    }
}
