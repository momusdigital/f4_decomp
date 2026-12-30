#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "types/ScrapHeap.h"
#include "types/BSTempEffect.h"


class BGSArtObject;

class ProcessLists {
public:
    char unk0[0x118];
    BSTArray<BSTempEffect*, BSTArrayHeapAllocator> MagicEffectA;   // 0x118 (BSTArray<NiPointer<BSTempEffect>> in the game)
    BSSpinLock MagicEffectsLock;   // 0x130
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void ProcessLists_RemoveTempEffect(ProcessLists* apThis, BSTempEffect* apTempEffect);   // ProcessLists::RemoveTempEffect

template <class T>
class BSScrapList {
public:
    struct Node {
        Node* pNext;
        Node* pPrev;
        T kItem;
    };

    struct Iterator {
        Node* pNode;
        Iterator(Node* apNode) : pNode(apNode) {}
        T& operator*() const { return pNode->kItem; }
        void operator++() { pNode = pNode->pNext; }
        bool operator!=(const Iterator& arOther) const { return pNode != arOther.pNode; }
    };

    BSScrapList() : pSentinel(0) {}
    ~BSScrapList() {
        Clear();
        if (pSentinel)
            Free(pSentinel);
    }

    Iterator begin() { return Iterator(pSentinel ? pSentinel->pNext : 0); }
    Iterator end() { return Iterator(pSentinel); }

    void Clear() {
        if (pSentinel) {
            Node* pNode = pSentinel->pNext;
            while (pNode != pSentinel) {
                Node* pNext = pNode->pNext;
                Free(pNode);
                pNode = pNext;
            }
            pSentinel->pPrev = pSentinel;
            pSentinel->pNext = pSentinel;
        }
    }

    static void Free(void* apMem) {
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(apMem);
    }

    Node* pSentinel;
};

class BGSBodyPart {
public:
    void RemoveOnCrippleArtObject(Actor* apActor);

    char unk0[0x108];
    BGSArtObject* pArtObject;   // 0x108 (Data.pArtObject)
};

struct RemoveOnCrippleClosure {
    Actor*& apActor;
    BGSBodyPart* pThis;
    BSScrapList<BSTempEffect*>& premoveTempEffectA;
    RemoveOnCrippleClosure(Actor*& arActor, BGSBodyPart* apThis, BSScrapList<BSTempEffect*>& arList)
        : apActor(arActor), pThis(apThis), premoveTempEffectA(arList) {}
};

// BSTArray<NiPointer<BSTempEffect>>::ForEach<lambda> for MagicEffectA
extern void BSTArray_ForEach_lambda_7b2d1e90(BSTArray<BSTempEffect*, BSTArrayHeapAllocator>* apArray, const RemoveOnCrippleClosure& arFunctor);

// src: PC_PDB_2019 0x14055d170
void BGSBodyPart::RemoveOnCrippleArtObject(Actor* apActor) {
    if (pArtObject) {
        BSScrapList<BSTempEffect*> premoveTempEffectA;
        RemoveOnCrippleClosure kCollect(apActor, this, premoveTempEffectA);
        {
            ProcessLists* pProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            BSAutoLock<BSSpinLock> kLock(pProcessLists->MagicEffectsLock);
            BSTArray_ForEach_lambda_7b2d1e90(&pProcessLists->MagicEffectA, kCollect);
        }
        for (BSScrapList<BSTempEffect*>::Iterator it = premoveTempEffectA.begin(); it != premoveTempEffectA.end(); ++it)
            ProcessLists_RemoveTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, *it);
    }
}
