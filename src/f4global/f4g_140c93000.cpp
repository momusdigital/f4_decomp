#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (class, struct, enumeration, member, method and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTArrayIterator: member, constructors, destructor, operator!=, operator* and operator++)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }

    T* pItem;
};

class lambda_26f296d4447897fe0edbd042418c4ea5;
class TESObjectREFR;
class BGSScene;
class TESTopic;
class BGSSoundOutput;

// src: PDB 1.10.155 (struct, member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template BSTSmartPointer: member, the constructors, the destructor and the
// assignment of a pointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

namespace TESAudio
{
    class VoiceCategoryMgmt
    {
    public:
        // src: PDB 1.10.155 (base, members and constructor; the size, 0x20)
        class SpeechEntry : public BSIntrusiveRefCounted
        {
        public:
            SpeechEntry(TESObjectREFR& arSpeaker, BSSoundHandle aVoiceSound, BGSScene* apScene, TESTopic* apTopic,
                        const BGSSoundOutput* apOutput);

            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SpeakerRef;  // 04
            BSSoundHandle VoiceSound;     // 08
            unsigned __int64 GraceEndTime;  // 10
            bool TreatAsDialogue;         // 18
            bool SceneInteresting;        // 19
            bool DoNotHighlight;          // 1a
            bool AvoidsDucking;           // 1b
            bool AtListener;              // 1c
        };
    };
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, operator[],
// RemoveAt, RemoveFast, Remove and the member template ConditionalRemove, private GetIndex and DestructItems)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        Remove(uiIndex, 1);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->data) + uiIndex);
    }

    void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiMove = size - auiIndex - auiCount;
        uiMove = uiMove < auiCount ? uiMove : auiCount;
        DestructItems(auiIndex, auiCount);
        MoveItems(auiIndex, size - uiMove, uiMove);
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aIter)
    {
        const unsigned int uiIndex = GetIndex(aIter);
        RemoveFast(uiIndex, 1);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->data) + uiIndex);
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount);

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast);

private:
    void MoveItems(unsigned int auiDestIndex, unsigned int auiSrcIndex, unsigned int auiCount)
    {
        BSTArrayBase::MoveItems(this->QBuffer(), auiDestIndex, auiSrcIndex, auiCount, sizeof(T));
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* pItem = &static_cast<T*>(this->QBuffer())[aiStartIndex];
        for (unsigned int uiIndex = 0; uiIndex < aiCount; ++uiIndex)
        {
            pItem->~T();
            ++pItem;
        }
    }

    unsigned int GetIndex(BSTArrayIterator<T> aIter) { return static_cast<unsigned int>(&(*aIter) - static_cast<T*>(this->QBuffer())); }
};

// src: PC_PDB_2019 (the shared map's name for the array element type the lambda takes)
struct SpeechPtr : BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>
{
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The function is TESAudio::UpdateVoiceCategories.
class lambda_26f296d4447897fe0edbd042418c4ea5
{
public:
    unsigned int& playerCount;
    unsigned int& semiDialogueCount;
    const NiPoint3& rlistnrPos;
    const float& voiceHighlightRadSq;
    unsigned int& highlightCount;
    class lambda_b8ce10882cabfc6ba6079006b52f6bde& interestingSceneCloseEnough;
    unsigned int& interestingCount;
    class lambda_804b1305ec1d678d7ab0e2f96e613f61& getSceneDistSq;
    const bool& isDialogueCamActive;

    int operator()(SpeechPtr& arEntry, bool* arbShouldRemove) const;
};


// src: PDB 1.10.155 0x140c93000 (BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ConditionalRemove over the lambda)
void FUN_140c93000(BSTArray<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>* apArray,
                   const lambda_26f296d4447897fe0edbd042418c4ea5& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> > curr = apArray->begin();
    int eResult = BSContainer::Continue;  // the functor's result, carried across calls to the loop head
    while (curr != apArray->end() && eResult == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(static_cast<SpeechPtr&>(*curr), &bshouldDelete);
        if (bshouldDelete)
        {
            BSTArrayIterator<BSTSmartPointer<TESAudio::VoiceCategoryMgmt::SpeechEntry, BSTSmartPointerIntrusiveRefCount> >& rCurr = curr;  // Q14: reference to the loop iterator, kept for the bytes (the PDB lists no such local); 507 B with it (exact), 505 B with the iterator assigned directly
            if (abRemoveFast)
                rCurr = apArray->RemoveFast(curr);
            else
                rCurr = apArray->RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}
