#include "f4_common.h"
#include "Actor.h"
#include "ActorValue.h"
#include "BSSpinLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"

// BSReadWriteLock.h declares the layout without its out-of-line lock methods.
void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock); // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock); // BSReadWriteLock::UnlockRead

// src: PC_PDB_2019
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PC_PDB_2019 (class ActorValueInfo, size 0x190; eAVType at 0x170)
class ActorValueInfo : public TESForm
{
public:
    uint8_t unk020[0x150];
    ActorValue::AVType eAVType; // 0x170
    uint32_t uiNumDependentActorValues; // 0x174
    uint32_t uiEnumCount; // 0x178
    int32_t iFullCacheIndex; // 0x17c
    int32_t iPermanentCacheIndex; // 0x180
    float fDefaultValue; // 0x184
    uint32_t uiSortIndex; // 0x188
    uint32_t unk18c; // 0x18c
};


// src: PC_PDB_2019
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    const T* operator->() const { return &operator*(); }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

private:
    const T* pCurrent;
};

template <class T>
inline BSTArrayConstIterator<T> ArrayBegin(const BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data));
}

template <class T>
inline BSTArrayConstIterator<T> ArrayEnd(const BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}

template <class T, class TFunctor>
inline BSContainer::ForEachResult ArrayForEach(const BSTArray<T, BSTArrayHeapAllocator>& arArray, TFunctor& arFunctor)
{
    for (BSTArrayConstIterator<T> iter = ArrayBegin(arArray), iterEnd = ArrayEnd(arArray); iter != iterEnd; ++iter)
    {
        if (arFunctor(*iter) != BSContainer::Continue)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 (TESBoundObject base of TESObjectARMO)
class TESBoundObject : public TESForm
{
public:
};

// src: PC_PDB_2019 (BGSTypedFormValuePair entry layout used by TESObjectARMO::InstanceData)
struct ArmorDamageTypeEntry
{
    TESForm* pForm;
    int32_t iValue;
    uint32_t unk0C;
};

// src: PC_PDB_2019 (TESObjectARMO and its InstanceData)
class TESObjectARMO : public TESBoundObject
{
public:
    class InstanceData
    {
    public:
        uint8_t unk000[0x30];
        BSTArray<ArmorDamageTypeEntry, BSTArrayHeapAllocator>* pDamageTypes; // 0x30
        uint8_t unk038[0x1c];
        uint16_t usRating; // 0x54

        template <class TFunctor>
        void ForEachDamageType(TFunctor& arFunctor) const
        {
            if (pDamageTypes)
            {
                for (BSTArrayConstIterator<ArmorDamageTypeEntry> iter = ArrayBegin(*pDamageTypes), iterEnd = ArrayEnd(*pDamageTypes);
                     iter != iterEnd; ++iter)
                {
                    if (iter->pForm && iter->iValue && iter->pForm->cFormType == 0xc)
                    {
                        arFunctor.Add(static_cast<float>(iter->iValue));
                    }
                }
            }
        }
    };

    bool Protects(const ActorValueInfo& arInfo, bool abCheck) const; // 0x140332ea0

    uint8_t unk020[0x284];
    uint16_t usRating; // 0x2a4
};

// src: PC_PDB_2019 (class BGSInventoryItem, size 0x10)
class BGSInventoryItem
{
public:
    bool IsEquipped(unsigned int auiIndex) const; // 0x1401a6c20
    TBO_InstanceData* GetInstanceData(unsigned int auiIndex) const; // 0x1401a61f0

    TESBoundObject* pObject; // 0x00
    void* pStackData; // 0x08
};

// src: PC_PDB_2019 (class BGSInventoryList, size 0x80)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    template <class TFunctor>
    void ForEach(TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        ArrayForEach(DataA, arFunctor);
    }

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA; // 0x58
    float fCachedWeight; // 0x70
    uint32_t hOwner_iBits; // 0x74
    mutable BSReadWriteLock RWLock; // 0x78
};

namespace
{
    template <class TFunctor>
    inline void ForEachEquippedItem(const TESObjectREFR& arRef, TFunctor& arFunctor)
    {
        if (arRef.pInventoryList)
        {
            auto filter = [&arFunctor](const BGSInventoryItem& arItem) -> BSContainer::ForEachResult
            {
                if (arItem.IsEquipped(0))
                    return arFunctor(arItem);
                return BSContainer::Continue;
            };
            arRef.pInventoryList->ForEach(filter);
        }
    }

    // src: PC_PDB_2019 (anonymous-namespace functor in Game/Misc/ActorUtils.cpp)
    struct DamageResistanceCollector
    {
        DamageResistanceCollector(const Actor& arActor, const ActorValueInfo& arCondition)
            : pCondition(&arCondition), fTotalResistance(0.0f)
        {
            if (arActor.pCurrentProcess)
            {
                ForEachEquippedItem(arActor, *this);
            }
        }

        void Add(float afValue) { fTotalResistance += afValue; }
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        const ActorValueInfo* pCondition; // 0x00
        float fTotalResistance; // 0x08
    };

    // Same-TU body from Game/Misc/ActorUtils.cpp: lets the compiler see that
    // collector never escapes to BSReadWriteLock::UnlockRead.
    // src: PC_PDB_2019 0x140ca9a60
    // @f4-second-body 0x140ca9a60
    BSContainer::ForEachResult DamageResistanceCollector::operator()(const BGSInventoryItem& arItem)
    {
        TESBoundObject* pObj = arItem.pObject;
        if (pObj && pObj->cFormType == 0x1d)
        {
            TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pObj);
            if (pArmor->Protects(*pCondition, false))
            {
                const TESObjectARMO::InstanceData* pData = reinterpret_cast<const TESObjectARMO::InstanceData*>(arItem.GetInstanceData(0));
                uint16_t rating = pData ? pData->usRating : pArmor->usRating;
                fTotalResistance += static_cast<float>(rating);
                if (pData)
                {
                    pData->ForEachDamageType(*this);
                }
            }
        }
        return BSContainer::Continue;
    }
}

namespace ActorUtils
{
    // src: PC_PDB_2019 0x140ca6300
    float GetEquippedArmorDamageResistance(Actor& arActor, const ActorValueInfo* apInfo)
    {
        float fTotalResistance = 0.0f;
        if (apInfo && apInfo->eAVType == static_cast<ActorValue::AVType>(5))
        {
            DamageResistanceCollector collector(arActor, *apInfo);
            fTotalResistance = collector.fTotalResistance;
        }
        return fTotalResistance;
    }
}
