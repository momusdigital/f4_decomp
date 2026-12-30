#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "types/BGSKeyword.h"
#include "types/BSActorPathingMessage.h"

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aOther) : iBits(aOther.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};


struct BSHandleEntry
{
    unsigned int uiFlags;
    unsigned int uiPad;
    BSHandleRefObject* pObject;
};

extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        unsigned int handle = ahHandle.iBits;
        if (handle != 0)
        {
            unsigned int index = handle & 0x1fffff;
            unsigned int age = handle & 0x3e00000;
            BSHandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            aspObject = static_cast<T*>(entry->pObject);
            unsigned int flags = entry->uiFlags;
            if ((flags & 0x04000000) == 0 || (flags & 0x3e00000) != age ||
                (aspObject.m_pObject->m_uiRefCount >> 11) != index)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace Private {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(BSTArray* apArray, uint32_t auiIndex) : pCur(apArray->size == 0 ? 0 : static_cast<T*>(apArray->data) + auiIndex) {}
        ~iterator() {}
        iterator& operator=(const iterator& aRhs)
        {
            if (this != &aRhs)
                pCur = aRhs.pCur;
            return *this;
        }
        bool operator!=(const iterator& aOther) const { return pCur != aOther.pCur; }
        T* pCur;
    };

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMove = auiCount;
        if (size - auiIndex - auiCount < auiCount)
            uiMove = size - auiIndex - auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    void RemoveAt(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    void DestructItems(uint32_t auiIndex, uint32_t auiCount);

    template <class F>
    __forceinline void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it(this, 0);
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (it != iterator(this, size) && eResult == BSContainer::Continue) {
            bool bshouldDelete = false;
            eResult = aFunctor(*it.pCur, bshouldDelete);
            if (bshouldDelete) {
                uint32_t uiIndex;
                if (abRemoveFast) {
                    uiIndex = (uint32_t)(it.pCur - static_cast<T*>(this->data));
                    RemoveFast(uiIndex, 1);
                    it = iterator(this, uiIndex);
                } else {
                    uiIndex = (uint32_t)(it.pCur - static_cast<T*>(this->data));
                    RemoveAt(uiIndex, 1);
                    it = iterator(this, uiIndex);
                }
            } else {
                it.pCur++;
            }
        }
    }
};
}

// The small-array block: bit 31 set = the items are stored in place of the heap pointer.
namespace Private {
template <uint32_t BYTES>
class BSTSmallArrayHeapAllocator
{
public:
    void Deallocate();

    void* GetData() { return bLocal ? cLocalBuffer : pHeapBuffer; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeapBuffer;
        char cLocalBuffer[BYTES];
    };
};
}

// The BSTArrayBase destructor is not declared in BSTArray.h yet: called by placeholder.
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T, uint32_t N>
class BSTSmallArray : public Private::BSTArray<T, Private::BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T* begin() { return this->size == 0 ? 0 : static_cast<T*>(this->GetData()); }
    T* end() { return this->size == 0 ? 0 : static_cast<T*>(this->GetData()) + this->size; }
};

class TESQuestTarget;

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;   // 0x00
};

class TESConditionItem;
class TESCondition
{
public:
    bool IsTrue(ConditionCheckParams& arParams) const;

    TESConditionItem* pHead;   // 0x00
};

class TeleportPath
{
public:
    ~TeleportPath();

    unsigned char pad[0x50];
};

class BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;   // 0x00
};


class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSTSmallArray<BSActorPathingMessage, 1> MessageA;   // 0x08, name is a guess
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* pPtr;
};

class TESQuest
{
public:
    bool IsAliasedRef(unsigned int auiAlias, BSPointerHandle<TESObjectREFR> ahRef) const;

    // src: reasoned (the walk calls the private GetAliasIndex, so it is a TESQuest member)
    template <class F>
    __forceinline void ForEachAliasedRef(unsigned int auiAlias, F& aFunctor) const
    {
        unsigned int uiIndex = GetAliasIndex(auiAlias);
        if (uiIndex != 0xFFFFFFFF) {
            BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>& rHandles = static_cast<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>*>(hAliasedHandlesA.data)[uiIndex];
            for (BSPointerHandle<TESObjectREFR>* pIter = rHandles.begin(), *pEnd = rHandles.end(); pIter != pEnd; ++pIter) {
                if (TESQuestTarget_lambda_23e71211_operator_call(aFunctor, *pIter) != BSContainer::Continue)
                    break;
            }
        }
    }

private:
    unsigned int GetAliasIndex(unsigned int auiID) const;
public:
    unsigned char pad[0xb8];
    Private::BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // 0xb8
};

class TESQuestTarget
{
public:
    struct REF_DATA
    {
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        TeleportPath kTeleportPath;                 // 0x00
        BSPointerHandle<TESObjectREFR> hRef;        // 0x50
        BSTSmartPointer<BSActorPathingMessageQueue> spPath;      // 0x58
    };

    void UpdateTargetArray(const TESQuest& arQuest, ConditionCheckParams* apCheckParams, bool abForceRepath);

    unsigned char cFlags;                                       // 0x00
    TESCondition objConditions;                                 // 0x08
    unsigned int uiTargetAlias;                                 // 0x10
    BGSKeyword* pKeyword;                                       // 0x18
    Private::BSTArray<REF_DATA*, BSTArrayHeapAllocator> TargetA;         // 0x20
};

struct RefUpdater
{
    TESQuestTarget* pThis;
    ConditionCheckParams* apCheckParams;
    bool abForceRepath;
};

BSContainer::ForEachResult TESQuestTarget_lambda_23e71211_operator_call(RefUpdater& arUpdater, BSPointerHandle<TESObjectREFR> ahRef);

struct lambda_RemoveTargets
{
    __forceinline BSContainer::ForEachResult operator()(TESQuestTarget::REF_DATA* apData, bool& abRemove) const
    {
        if (apData && apData->spPath.pPtr)
            return BSContainer::Continue;
        if (!apData || !arQuest.IsAliasedRef(pThis->uiTargetAlias, apData->hRef)) {
            abRemove = true;
        } else {
            NiPointer<TESObjectREFR> spRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apData->hRef, spRef);
            if (apCheckParams) {
                apCheckParams->pActionRef = spRef;
                abRemove = pThis->objConditions.pHead && !pThis->objConditions.IsTrue(*apCheckParams);
                apCheckParams->pActionRef = 0;
            }
        }
        if (abRemove)
            delete apData;
        return BSContainer::Continue;
    }

    TESQuestTarget* pThis;
    const TESQuest& arQuest;
    ConditionCheckParams* apCheckParams;
};

// src: PC_PDB_2019 0x1405fb0b0
void TESQuestTarget::UpdateTargetArray(const TESQuest& arQuest, ConditionCheckParams* apCheckParams, bool abForceRepath)
{
    lambda_RemoveTargets kRemove = { this, arQuest, apCheckParams };
    TargetA.ConditionalRemove(kRemove, true);

    RefUpdater refupdater = { this, apCheckParams, abForceRepath };
    arQuest.ForEachAliasedRef(uiTargetAlias, refupdater);
}
