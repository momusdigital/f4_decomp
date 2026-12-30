#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "types/BGSImpactData.h"
#include "types/BSTempEffect.h"
#include "types/BGSParticleObjectCloneTask.h"
#include "types/NiNode.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void operator delete(void* p)
{
    MemoryManager::GetSingleton().Deallocate(p, false);
}


class TESObjectCELL;
class BGSDecalEmitter;




class BSTempEffectParticle : public BSTempEffect
{
public:
    NiPointer<NiAVObject> spObject;
    BGSParticleObjectCloneTask* uiUnknown38; // meaning unknown
    void* pModelEntry;
    NiPointer<NiNode> spParent;
    NiMatrix3 rotation;
    NiPoint3 position;
    float scale;
    unsigned int uiFlags;
    NiPointer<NiAVObject> spAttachObject;
    NiTransform transform;
    BGSImpactData* pImpactData;
    BGSDecalEmitter* pEmitter;
};

class BGSDecalEmitter
{
public:
    void Update();
    ~BGSDecalEmitter() { spParticle = 0; }
    int iRemaining;
    bool bFinished;
    BGSImpactData* pImpactData;
    NiPointer<BSTempEffectParticle> spParticle;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}
    // Guess: the assignment operator is assumed to test for self-assignment.
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs)
    {
        if (this != &aRhs)
            pEntry = aRhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex)
    {
        if (size == 0)
            return iterator(0);
        return iterator(GetData() + auiIndex);
    }

    // Fills the entry's place with the last one.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

struct lambda_71b4343a3c6e1fc0801a7f26dcc8666e
{
    BSContainer::ForEachResult operator()(BGSDecalEmitter*& pEmitter, bool& bRemove) const
    {
        bRemove = false;
        if (pEmitter)
        {
            pEmitter->Update();
            if (pEmitter->bFinished)
            {
                pEmitter->spParticle->pEmitter = 0;
                delete pEmitter;
                bRemove = true;
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140184800
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        bool bRemove;
        eResult = aFunctor(*curr, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>::ConditionalRemove<lambda_71b4343a3c6e1fc0801a7f26dcc8666e>(const lambda_71b4343a3c6e1fc0801a7f26dcc8666e&, bool);
