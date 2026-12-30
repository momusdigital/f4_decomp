#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTSingletonSDM.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "TESForm.h"
#include <new>
#include "shared/BSIntToType.h"
#include "shared/NiTObjectArray.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed, BSIntToType<8>)
    {
        unsigned int uiHash;
        GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arData), auiSeed);
        return uiHash;
    }
    template <class T>
    inline unsigned int CRC(const T& arData, unsigned int auiSeed = 0)
    {
        return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
    }
}
inline void* operator new(unsigned __int64 auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xFFFFFFFF), bAssumeSuccess(false), eState(0) {}
    bool SetPosition(const NiPoint3& arPos);
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};
class BSISoundDescriptor
{
public:
    virtual ~BSISoundDescriptor();
    struct ExtraResolutionData;
};
class BSAudioManager
{
public:
    bool GetSoundHandle(BSSoundHandle& arHandle, const BSISoundDescriptor& arDescriptor, float afDistance,
                        unsigned int auiFlags, BSISoundDescriptor::ExtraResolutionData* apExtra);
};
BSAudioManager* BSAudioManager_QInstance();
const NiPoint3& BSAudioManager_GetListenerPosition(const BSAudioManager* apManager);
class BGSSoundDescriptor;
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
    BGSSoundDescriptor* pImpl;
};
class NiAVObject;
class NiTimeController;
class NiExtraDataContainer;
class NiAVObject
{
public:
    void* m_vftable;
    void* unk08;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    void* m_pkParent;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    NiTransform m_kWorld;
};
class NiCollisionObject;
class NiNode : public NiAVObject
{
public:
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    NiTObjectArray<NiAVObject*> m_kChildren;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int auiCapacity, unsigned int auiSize);
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = static_cast<T*>(this->data) + uiIndex;
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }
};
typedef BSTArray<BSSoundHandle, BSTArrayHeapAllocator> SoundHandleArray;
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        return BSCRC32::CRC(arKey);
    }
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& arKey, const Value& arValue)
        : key(arKey), value(arValue), pNext(apNext)
    {
    }
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    size_t uiAllocatorHeader;
    Entry* pEntries;
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::hash_policy hash_policy;
    struct NoOpPreviousValueFunctor
    {
        void operator()(const mapped_type&) {}
    };
    unsigned int uiPad00;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastFree;
    entry_type* pSentinel;
    entry_type* GetNewEntry(entry_type* apEntries);
    static void ConstructEntry(entry_type* apEntry, entry_type* apNext, const key_type& arKey, const mapped_type& arValue)
    {
        new (apEntry) entry_type(apNext, arKey, arValue);
    }
    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, Functor& arFunctor);
    const entry_type* GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& arKey) const
    {
        const entry_type* pFound = nullptr;
        if (apEntries)
        {
            const entry_type* pEntry = &apEntries[(uiSize - 1) & auiHash];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }
    template <class OutputValue>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& arKey, OutputValue& arValue) const
    {
        const entry_type* pEntry = GetAt(apEntries, auiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }
};
// @f4-second-body 0x1407d4d40
template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey,
                                           const mapped_type& arValue, Functor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (uiSize - 1)];
    if (!pBucket->pNext)
    {
        ConstructEntry(pBucket, pSentinel, arKey, arValue);
        --uiFreeCount;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->key == arKey)
        {
            arFunctor(pEntry->value);
            pEntry->value = arValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != pSentinel);
    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    const unsigned int uiHomeHash = hash_policy()(pBucket->key);
    entry_type* pHome = &apEntries[uiHomeHash & (uiSize - 1)];
    if (pBucket == pHome)
    {
        ConstructEntry(pFree, pBucket->pNext, arKey, arValue);
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy(pFree, pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        ConstructEntry(pBucket, pSentinel, arKey, arValue);
    }
    return true;
}
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;
    typedef typename Traits::allocator_type allocator_type;
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;
    allocator_type kAllocator;
    bool GetAtImpl(const key_type& arKey, mapped_type& arValue) const
    {
        const unsigned int uiHash = hash_policy()(arKey);
        return this->GetAt(kAllocator.pEntries, uiHash, arKey, arValue);
    }
    // Q14: Inline the retry loop while keeping the kernel insertion calls separate.
    __forceinline void SetAtImpl(const key_type& arKey, const mapped_type& arValue)
    {
        const unsigned int uiHash = hash_policy()(arKey);
        NoOpPreviousValueFunctor kNoOp;
        while (!BSTScatterTableKernel<Traits>::SetAt(kAllocator.pEntries, uiHash, arKey, arValue, kNoOp))
            Rehash();
    }
private:
    void Rehash();
};
typedef BSTScatterTableBase<BSTScatterTableTraits<
    NiNode*, SoundHandleArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiNode*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiNode*, SoundHandleArray*, BSTScatterTableDefaultKVStorage> >,
    8> > EmitterTable;
extern EmitterTable PlacedWaterEmittersA_at_8;
extern BSSpinLock AudioRegistrationLock;
enum MEM_CONTEXT
{
    MEM_CONTEXT_WaterAudio = 0x2f
};
extern __declspec(thread) MEM_CONTEXT etMemContextS;
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT aeContext) : iOldMemContext(etMemContextS) { etMemContextS = aeContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }
    const MEM_CONTEXT iOldMemContext;
};
class BGSWaterAudio : public BSTSingletonSDM<BGSWaterAudio, BSTSingletonSDMOpStaticBuffer>
{
public:
    void RegisterWaterAudioEmitter(NiNode* apNode, BGSSoundDescriptorForm const* apSoundDesc);
};
#include <stddef.h>
static_assert(offsetof(NiNode, m_kChildren) == 0x120, "children");
static_assert(offsetof(NiTObjectArray<NiAVObject*>, m_pBase) == 8, "child array");
static_assert(offsetof(NiTObjectArray<NiAVObject*>, m_usSize) == 0x12, "child count");
static_assert(offsetof(NiAVObject, m_kWorld) + offsetof(NiTransform, m_Translate) == 0xa0, "position");
static_assert(offsetof(BGSSoundDescriptorForm, pImpl) == 0x28, "sound descriptor");
static_assert(sizeof(TESForm) == 0x20, "form");
static_assert(sizeof(BSISoundDescriptor) == 8, "sound interface");
static_assert(sizeof(BSSoundHandle) == 8, "sound handle");
static_assert(sizeof(EmitterTable::entry_type) == 24, "water emitter entry");
static_assert(offsetof(EmitterTable, kAllocator) == 0x18, "allocator");

// src: PC_PDB_2019 0x1407d3920
void BGSWaterAudio::RegisterWaterAudioEmitter(NiNode* apNode, BGSSoundDescriptorForm const* apSoundDesc)
{
    AutoMemContext kMemContext(MEM_CONTEXT_WaterAudio);
    if (apNode && apSoundDesc)
    {
        AudioRegistrationLock.Lock();
        BSSoundHandle htest;
        unsigned int uiCount = apNode->m_kChildren.m_usSize;
        SoundHandleArray* psndIDA;
        if (!PlacedWaterEmittersA_at_8.GetAtImpl(apNode, psndIDA))
        {
            psndIDA = new SoundHandleArray(4, 0);
            PlacedWaterEmittersA_at_8.SetAtImpl(apNode, psndIDA);
        }
        const NiPoint3& kListener = BSAudioManager_GetListenerPosition(BSAudioManager_QInstance());
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            NiAVObject* pChild = apNode->m_kChildren.m_pBase[i];
            if (pChild)
            {
                float fDistance = (pChild->m_kWorld.m_Translate - kListener).Length();
                BSAudioManager_QInstance()->GetSoundHandle(htest, *apSoundDesc, fDistance, 0, 0);
                htest.SetPosition(pChild->m_kWorld.m_Translate);
                psndIDA->Add(htest);
            }
        }
        AudioRegistrationLock.Unlock();
    }
}
