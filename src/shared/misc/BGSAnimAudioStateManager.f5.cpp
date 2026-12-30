// Functions of shared/misc/BGSAnimAudioStateManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <intrin.h>
#include <math.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSAudioManager.h"
#include "shared/BSISoundDescriptor.h"
#include "BSSoundHandle.h"

// @f4 0x14016cc90  shared/misc/BGSAnimAudioStateManager.cpp:89
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class TESObjectREFR;
class BGSSoundDescriptorForm;

namespace BSCRC32 {
void GenerateCRC(unsigned int& ruiHash, unsigned int uiKey, unsigned int uiSeed);
void GenerateCRC(unsigned int& ruiHash, unsigned __int64 uiKey, unsigned int uiSeed);
}

BSAudioManager& BSAudioManager_QInstance();
bool BGSSoundDescriptorForm_GetIsLoop(const BGSSoundDescriptorForm* pDescriptor);

extern float real_3f8ccccd;
extern unsigned char BSTScatterTableKernel_deadbeef_AnimSoundEntry;



class BGSSoundDescriptor;
class BGSSoundDescriptorForm
{
public:
    float GetMaxAudibleDistance() const;

    unsigned char unknown000[0x20];
    BSISoundDescriptor soundDescriptor;
    BGSSoundDescriptor* pImpl;
};


class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

template<class TSmartPtrTarget>
struct BSTSmartPointerIntrusiveRefCount
{
    static TSmartPtrTarget* Acquire(TSmartPtrTarget* pPtr) { if (pPtr) pPtr->AddRef(); return pPtr; }
};

template<class TSmartPtrTarget, template<class> class TPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(TSmartPtrTarget* pNewPtr) : pPtr(TPolicy<TSmartPtrTarget>::Acquire(pNewPtr)) {}
    BSTSmartPointer(const BSTSmartPointer& rOther) : pPtr(rOther.pPtr) { TPolicy<TSmartPtrTarget>::Acquire(rOther.pPtr); }
    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->ReleaseRef() == 0)
        {
            TSmartPtrTarget* pObj = pPtr;
            pObj->~TSmartPtrTarget();
            TSmartPtrTarget::operator delete(pObj);
        }
    }

    BSTSmartPointer& operator=(TSmartPtrTarget* pNewPtr)
    {
        if (pPtr != pNewPtr)
            pPtr = TPolicy<TSmartPtrTarget>::Acquire(pNewPtr);
        return *this;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& rOther)
    {
        if (pPtr != rOther.pPtr)
            pPtr = TPolicy<TSmartPtrTarget>::Acquire(rOther.pPtr);
        return *this;
    }

    TSmartPtrTarget* operator->() const { return pPtr; }

    TSmartPtrTarget* pPtr;
};

template<class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};


template<class TLookup, class TStored, class TStorage>
struct BSTScatterTableEntry
{
    TLookup key;
    TStored value;
    BSTScatterTableEntry* next;
};

template<class TLookup, class TStored, class TStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template<class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const KeyType&, const ValueType&) {}
    };

    template<class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue, TFunctor& arFunctor)
    {
        if (!apTable)
            return false;
        EntryType* sentinel = pTerminator;
        EntryType* slot = &apTable[auiHash & (uiSize - 1)];
        if (slot->next == 0)
        {
            slot->key = arKey;
            slot->value = arValue;
            slot->next = sentinel;
            --uiFree;
            return true;
        }
        EntryType* prev = 0;
        EntryType* cur = slot;
        while (cur && cur != sentinel)
        {
            if (cur->key == arKey)
            {
                arFunctor(cur->key, cur->value);
                cur->value = arValue;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        while (uiLastFree > 0)
        {
            --uiLastFree;
            if (apTable[uiLastFree].next == 0)
            {
                EntryType* freeEntry = &apTable[uiLastFree];
                freeEntry->key = arKey;
                freeEntry->value = arValue;
                freeEntry->next = prev ? prev->next : sentinel;
                if (prev) prev->next = freeEntry;
                else slot->next = freeEntry;
                --uiFree;
                return true;
            }
        }
        if (!uiFree)
            return false;
        for (unsigned int idx = uiSize; idx > 0; --idx)
        {
            if (apTable[idx - 1].next == 0)
            {
                EntryType* freeEntry = &apTable[idx - 1];
                freeEntry->key = arKey;
                freeEntry->value = arValue;
                freeEntry->next = prev ? prev->next : sentinel;
                if (prev) prev->next = freeEntry;
                else slot->next = freeEntry;
                --uiFree;
                return true;
            }
        }
        return false;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

template<class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

    BSTScatterTableBase()
    {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
        this->pTerminator = reinterpret_cast<EntryType*>(&BSTScatterTableKernel_deadbeef_AnimSoundEntry);
        this->pTable = 0;
    }

    template<class TFunctor>
    bool CallSetAt(EntryType* apTable, unsigned int auiHash, const KeyType& arKey, const ValueType& arValue, TFunctor& arFunctor)
    {
        return this->SetAt(apTable, auiHash, arKey, arValue, arFunctor);
    }
    void DoRehash() { Rehash(); }

    EntryType* pTable;

private:
    void Rehash();
};

namespace {

class AnimSoundEntry
{
public:
    AnimSoundEntry(const BGSSoundDescriptorForm* pDescriptor, float fMaxDistanceSqr, const BSFixedString& rNodeName, bool bAudible, bool bLoop);

    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int ReleaseRef() { return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))); }

    unsigned int uiRefCount;
    BSSoundHandle handle;
    BSFixedString nodeName;
    const BGSSoundDescriptorForm* pDescriptor;
    float fMaxDistanceSqr;
    bool bAudible;
    bool bLoop;
    unsigned char unknown026[2];
};

void BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry(const BSFixedString& rKey, const BSTSmartPointer<AnimSoundEntry>& rValue);

typedef BSTScatterTableTraits<BSFixedString, BSTSmartPointer<AnimSoundEntry>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<AnimSoundEntry>, BSTScatterTableDefaultKVStorage> >, 8> AnimSoundsTraits;

class AnimSoundsTable : public BSTScatterTableBase<AnimSoundsTraits>
{
public:
    void BSTScatterTableBase_KillTable_AnimSoundEntry(void (*pfnCallback)(const BSFixedString&, const BSTSmartPointer<AnimSoundEntry>&), bool bShouldFree);
    ~AnimSoundsTable() { BSTScatterTableBase_KillTable_AnimSoundEntry(&BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry, true); }

    bool GetAt(const BSFixedString& rKey, BSTSmartPointer<AnimSoundEntry>& rValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, static_cast<unsigned __int64>(reinterpret_cast<size_t>(rKey.pData)), 0);
        EntryType* found = 0;
        if (pTable)
        {
            EntryType* entry = &pTable[uiHash & (uiSize - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.pData == rKey.pData)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        bool result = found != 0;
        if (result)
            rValue = found->value;
        return result;
    }
};

class RefAnimSounds
{
public:
    RefAnimSounds() : table(), uiRefCount(0) {}

    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int ReleaseRef() { return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))); }

    unsigned char unknown000[8];
    AnimSoundsTable table;
    unsigned int uiRefCount;
    unsigned char unknown034[4];
};

typedef BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTSmartPointer<RefAnimSounds>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTSmartPointer<RefAnimSounds>, BSTScatterTableDefaultKVStorage> >, 8> RefSoundsTraits;

class RefSoundsTable : public BSTScatterTableBase<RefSoundsTraits>
{
public:
    bool GetAt(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rKey, BSTSmartPointer<RefAnimSounds>& rValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, rKey.iBits, 0);
        EntryType* found = 0;
        if (pTable)
        {
            EntryType* entry = &pTable[uiHash & (uiSize - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.iBits == rKey.iBits)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        bool result = found != 0;
        if (result)
            rValue = found->value;
        return result;
    }
};

} // namespace

extern RefSoundsTable AnimSoundMap_at_8;

namespace {

// src: PC_PDB_2019 0x14016cc90
void PlayAnimSound(TESObjectREFR& arRef, const BSFixedString& arSoundKey, const BSFixedString& arNodeName, NiAVObject& arToFollow, BGSSoundDescriptorForm& arDescriptor, bool aIsPlayer)
{
    float fMaxDistanceSqr = arDescriptor.GetMaxAudibleDistance();
    fMaxDistanceSqr *= real_3f8ccccd;
    fMaxDistanceSqr *= fMaxDistanceSqr;

    float fListenerDistanceSqr = aIsPlayer ? 0.0f : BSAudioManager_QInstance().GetListenerDistanceSq(arToFollow.m_kWorld.m_Translate);
    bool isAudible = fMaxDistanceSqr >= fListenerDistanceSqr;
    bool isLoop = BGSSoundDescriptorForm_GetIsLoop(&arDescriptor);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > refHndl = arRef.GetHandle();

    BSTSmartPointer<RefAnimSounds> sprefSounds;
    if (!AnimSoundMap_at_8.GetAt(refHndl, sprefSounds))
    {
        sprefSounds = new RefAnimSounds;

        unsigned int uiHashRaw;
        BSCRC32::GenerateCRC(uiHashRaw, refHndl.iBits, 0);
        const unsigned int uiHash = uiHashRaw;
        RefSoundsTable::KernelType::NoOpPreviousValueFunctor functor;
        while (!AnimSoundMap_at_8.CallSetAt(AnimSoundMap_at_8.pTable, uiHash, refHndl, sprefSounds, functor))
            AnimSoundMap_at_8.DoRehash();
    }

    BSTSmartPointer<AnimSoundEntry> spentry;
    if (!isLoop)
    {
        if (!isAudible)
            return;
    }
    else if (sprefSounds->table.GetAt(arSoundKey, spentry))
    {
        return;
    }

    spentry = new AnimSoundEntry(&arDescriptor, fMaxDistanceSqr, arNodeName, isAudible, isLoop);

    unsigned int uiHashRaw;
    BSCRC32::GenerateCRC(uiHashRaw, static_cast<unsigned __int64>(reinterpret_cast<size_t>(arSoundKey.pData)), 0);
    const unsigned int uiHash = uiHashRaw;
    AnimSoundsTable::KernelType::NoOpPreviousValueFunctor functor;
    while (!sprefSounds->table.CallSetAt(sprefSounds->table.pTable, uiHash, arSoundKey, spentry, functor))
        sprefSounds->table.DoRehash();

    if (isAudible)
    {
        BGSSoundDescriptorForm* pDescriptor = &arDescriptor;

        BSAudioManager_QInstance().GetSoundHandle(spentry->handle, *(pDescriptor ? &pDescriptor->soundDescriptor : 0), sqrtf(fListenerDistanceSqr), 0x10, 0);
        spentry->handle.SetObjectToFollow(&arToFollow);
        spentry->handle.Play();
    }
}

} // namespace
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
