// src: PC_PDB_2019 0x140c2df80
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/ScrapHeap.h"

extern "C" char MemoryManager_Instance_cbuffer[];            // the memory manager singleton
extern "C" unsigned int MemoryManager_Instance_uiinitFence;      // its initialisation state
extern "C" void MemoryManager_UpdateInitState(char* apManager, unsigned int* apState);   // MemoryManager::UpdateInitState



class BSTListScrapAllocator
{
public:
    static void Deallocate(void* apMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->GetThreadScrapHeap()->Deallocate(apMemory);
    }
};

template <class T, class A>
class BSTList
{
public:
    struct Node
    {
        Node* pNext;
        Node* pPrev;
        T Item;
    };

    void Clear();

    Node* pSentinel;
};

template <class T, class A>
void BSTList<T, A>::Clear()
{
    if (pSentinel) {
        Node* pNode = pSentinel->pNext;
        while (pNode != pSentinel) {
            Node* pNext = pNode->pNext;
            pNode->Item.~T();
            A::Deallocate(pNode);
            pNode = pNext;
        }
        pSentinel->pPrev = pSentinel;
        pSentinel->pNext = pSentinel;
    }
}

template void BSTList<NiPointer<TESObjectREFR>, BSTListScrapAllocator>::Clear();
