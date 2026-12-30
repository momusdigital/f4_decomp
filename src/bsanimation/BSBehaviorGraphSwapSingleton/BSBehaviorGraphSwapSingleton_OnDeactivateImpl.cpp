#include "f4_common.h"
#include "hkbContext.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"

class BSBehaviorGraphSwapGenerator;
class hkbBehaviorGraph;
class hkbStateMachine;

class hkbCharacter
{
public:
    char pad_000[0x80];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbStateMachine : public hkReferencedObject
{
};

struct BehaviorGraphSwapData
{
    char pad_000[0x40];
    hkUint8 ucUseCount;
    bool bWaitingForRemove;
    char pad_042[6];

    bool IsInUse() const
    {
        return ucUseCount > 0 || bWaitingForRemove;
    }
};

struct BShkbAnimationGraphSwapData
{
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    hkRefPtr<hkbStateMachine> spSwapStateMachineClone;
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;
    BSSpinLock* rInstanceDataLock;
};

class BShkbAnimationGraph
{
public:
    char pad_000[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
    char pad_3a8[0x22];
    bool bQueuedRelinkGlobalTransitions;
};

class BSBehaviorGraphSwapSingleton
{
public:
    virtual ~BSBehaviorGraphSwapSingleton();
    virtual void OnActivateImpl(const hkbContext& arContext, BSBehaviorGraphSwapGenerator& arSwapGenerator);
    virtual void OnDeactivateImpl(const hkbContext& arContext, BSBehaviorGraphSwapGenerator& arSwapGenerator);
};

BShkbAnimationGraph* BShkbAnimationGraphHelpers_GetGraphFromContext(const hkbContext* arContext);
int TryRemoveBehaviorGraphSwap(BShkbAnimationGraph* pGraph, BShkbAnimationGraphSwapData* pSwapData, uint32_t uiIndex);
void BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast(BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>* pArray, uint32_t uiIndex, uint32_t uiCount);
void hkbStateMachine_removeState(hkbStateMachine* pStateMachine, int iStateID);

// Deactivates swap sub-behaviors on the graph, removing any that are unused or have finished removal,
// releases the cloned state machine, and queues a global transition relink.
// src: PC_PDB_2019 0x1416f4580
void BSBehaviorGraphSwapSingleton::OnDeactivateImpl(const hkbContext& arContext, BSBehaviorGraphSwapGenerator& arSwapGenerator)
{
    hkbBehaviorGraph* pRootBehavior = arContext.m_rootBehavior;
    if (pRootBehavior == nullptr)
        pRootBehavior = arContext.m_character->m_behaviorGraph.val();

    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers_GetGraphFromContext(&arContext);
    if (pRootBehavior != nullptr)
    {
        if (pGraph == nullptr)
            return;

        BShkbAnimationGraphSwapData* pSwapData = pGraph->pSwapData;
        if (pSwapData != nullptr)
        {
            BSAutoLock<BSSpinLock> kLock(*pSwapData->rInstanceDataLock);

            for (uint32_t uiIndex = 0; uiIndex < pSwapData->SubBehaviorA.size; )
            {
                if (pSwapData->spSwapStateMachineClone.val() != nullptr)
                    hkbStateMachine_removeState(pSwapData->spSwapStateMachineClone.val(), uiIndex + 1);

                if (static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data)[uiIndex].IsInUse())
                {
                    if (!static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data)[uiIndex].IsInUse() ||
                        !static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data)[uiIndex].bWaitingForRemove ||
                        !TryRemoveBehaviorGraphSwap(pGraph, pSwapData, uiIndex))
                    {
                        ++uiIndex;
                        continue;
                    }
                }

                BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_RemoveFast(&pSwapData->SubBehaviorA, uiIndex, 1);
            }

            pSwapData->spSwapStateMachineClone = nullptr;
        }
    }

    if (pGraph != nullptr)
        pGraph->bQueuedRelinkGlobalTransitions = true;
}
