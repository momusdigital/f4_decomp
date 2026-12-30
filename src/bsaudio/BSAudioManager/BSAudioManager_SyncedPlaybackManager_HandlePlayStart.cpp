#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>
#include "shared/BSISoundCategory.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSIntToType.h"
#include "NiPoint3.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141ac9120 (function name, parameters and the locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and layout of the stand-in types; untouched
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



// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: QSize, operator[], AddUninitialized, Add, begin, end and the
// member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QSize in the PDB, which the shared header does not declare
    unsigned int QSize() const { return size; }

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            TAllocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        unsigned int uiIndex;
        if (arItem & 1)
        {
            uiIndex = BSTArrayBase::AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
            if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        }
        else
        {
            uiIndex = BSTArrayBase::AddUninitialized(kFunctor, this->QAllocSize(), sizeof(T));
            if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        }
        return uiIndex;
    }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor);
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : public TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC: the four-byte form, the eight-byte form and the one that picks by size)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<4>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *&aData, aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TPreviousValueFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler);

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        const unsigned int uiHash = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        while (!this->SetAt(pTable, uiHash, aKey, aValue, functor))
            Rehash();
        return true;
    }

private:
    void Rehash();

    typename TTraits::EntryType* pTable;
};

// src: PC_PDB_2019 0x141ada0b0
// @f4-second-body 0x141ada0b0
template <class TTraits>
template <class TPreviousValueFunctor>
bool BSTScatterTableKernel<TTraits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, TPreviousValueFunctor& arPreviousValueHandler)
{
    if (!apTable)
        return false;
    EntryType* pBucket = &apTable[auiHashValue & (uiSize - 1)];
    if (!pBucket->pNext)
    {
        new (&pBucket->Key) KeyType(aKey);
        new (&pBucket->Value) ValueType(aValue);
        pBucket->pNext = pTerminator;
        --uiFree;
        return true;
    }
    EntryType* pCurr = pBucket;
    do
    {
        if (pCurr->Key == aKey)
        {
            pCurr->Value = aValue;
            return true;
        }
        pCurr = pCurr->pNext;
    } while (pCurr != pTerminator);
    if (!uiFree)
        return false;
    EntryType* pFree = 0;
    for (;;)
    {
        uiLastFree = (uiLastFree + 1) & (uiSize - 1);
        pFree = &apTable[uiLastFree];
        if (!pFree->pNext)
            break;
    }
    --uiFree;
    EntryType* pHome = &apTable[this->Hash(pBucket->Key) & (uiSize - 1)];
    if (pHome == pBucket)
    {
        new (&pFree->Key) KeyType(aKey);
        new (&pFree->Value) ValueType(aValue);
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        EntryType* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy(pFree, pBucket, sizeof(EntryType));
        pPrev->pNext = pFree;
        new (&pBucket->Key) KeyType(aKey);
        new (&pBucket->Value) ValueType(aValue);
        pBucket->pNext = pTerminator;
    }
    return true;
}

// src: PC_PDB_2019 0x141ae6cb0
// @f4-second-body 0x141ae6cb0
template <class TTraits>
void BSTScatterTableBase<TTraits>::Rehash()
{
    typedef typename TTraits::EntryType EntryType;
    const unsigned int uiOldSize = this->uiSize;
    const unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    EntryType* pOld = pTable;
    EntryType* pNew = static_cast<EntryType*>(MemoryManager::Instance().Allocate(uiNewSize * sizeof(EntryType), 0, false));
    if (!pNew)
        return;
    for (unsigned int i = 0; i < uiNewSize; ++i)
        pNew[i].pNext = 0;
    this->uiSize = uiNewSize;
    this->uiFree = uiNewSize;
    this->uiLastFree = 0;
    pTable = pNew;
    if (pOld)
    {
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor functor;
        for (unsigned int i = 0; i < uiOldSize; ++i)
        {
            if (pOld[i].pNext)
                this->SetAt(pTable, this->Hash(pOld[i].Key), pOld[i].Key, pOld[i].Value, functor);
        }
        MemoryManager::Instance().Deallocate(pOld, false);
    }
}

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue) { return this->SetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire, Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
    static unsigned int Release(T* apPtr) { return _InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
};

// src: PDB 1.10.155 (class template BSTSmartPointer)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr) RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && RefCountPolicy<T>::Release(pPtr) == 0) delete pPtr;
    }

    __forceinline BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            if (apPtr) RefCountPolicy<T>::Acquire(apPtr);
            T* pOld = pPtr;
            pPtr = apPtr;
            if (pOld && RefCountPolicy<T>::Release(pOld) == 0) delete pOld;
        }
        return *this;
    }

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& arOther) { if (arOther.pPtr != pPtr) { T* p = arOther.pPtr; if (p) RefCountPolicy<T>::Acquire(p); T* pOld = pPtr; pPtr = p; if (pOld && RefCountPolicy<T>::Release(pOld) == 0) delete pOld; } return *this; }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (class BSGameSound: the members at their offsets, the flag accessors the code uses and the size, 0xc8;
// untouched ranges are gaps named by their offset)
class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void OutputModelChangedImpl();
    virtual bool IsSeeking() const = 0;
    virtual unsigned int GetCurrentPlaybackPosition() const = 0;
    virtual bool PriorityTest(BSGameSound* apToCompare) const;
    virtual bool SyncOpen() = 0;
    virtual bool StartAsyncOpen() = 0;
    virtual bool TestAsyncOpenReady() = 0;
    virtual bool FinishAsyncOpen() = 0;
    virtual bool HandleExternalOpen() = 0;
    virtual bool Prepare() = 0;
    virtual void Copy(BSGameSound* apToCopy, bool);
    virtual void UpdateEmitterPosition() = 0;
    virtual bool Update();
    virtual void DoApplyFrequency();
    virtual void Seek(unsigned int) = 0;
    virtual void WaitForSyncedSeek() = 0;
    virtual void SeekForClone(const BSGameSound&) = 0;
    virtual void PlayImpl() = 0;
    virtual void PauseImpl() = 0;
    virtual void StopImpl(bool) = 0;
    virtual void StartSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void StopSyncedPlaybackImpl(BSGameSound&) = 0;
    virtual void SetVolumeImpl() = 0;
    virtual void RecalcAttenuationCurveImpl() = 0;
    virtual void DoApplyEffectChain() = 0;
    virtual void DoApplyReverbIndex() = 0;
    virtual void SetEmitterPositionImpl(const NiPoint3&) = 0;
    virtual void GetEmitterPositionImpl(NiPoint3&) const = 0;

    bool IsPlaying() const { return (uiStateFlags >> 7) & 1; }
    bool IsPaused() const { return (uiStateFlags >> 9) & 1; }
    bool QExplicitPause() const { return (uiStateFlags >> 19) & 1; }
    bool QPositionSet() const { return (uiStateFlags >> 5) & 1; }
    bool QOwnsStream() const { return (uiStateFlags >> 18) & 1; }
    void SetOwnsStream(bool abIn)
    {
        if (abIn)
            uiStateFlags |= (1u << 18);
        else
            uiStateFlags &= ~(1u << 18);
    }
    float GetLastDistanceToListener() const { return fDistanceToListener; }
    bool IsInCategory(const BSISoundCategory* apCategory, bool abExclusive) const;
    void SetVolume(float afNewVolume);

    // src: PC_PDB_2019 0x141aef450, 0x141aef480
    void Pause(bool abFromCategory);
    void UnPause(bool abFromCategory);

    // BSGameSound::StartSyncedPlayback (src: PDB 1.10.155): the shared map has no name at this address.
    void StartSyncedPlayback(BSGameSound& arSound);

    unsigned char unknown008[0x88];
    unsigned int uiSoundID;              // 90
    unsigned int uiSoundTypeFlags;       // 94
    unsigned int uiStateFlags;           // 98
    unsigned int uiSourceID;             // 9c
    unsigned int uiAlternateID;          // a0
    float fCurrentVolume;                // a4
    float fDistanceToListener;           // a8
    float fInitialFrequencyMult;         // ac
    float fCurrentFreqModifier;          // b0
    unsigned short usStaticAttenuation;  // b4
    unsigned short usSystemAttenuation;  // b6
    unsigned short usDistanceAttenuation;  // b8
    unsigned short usFaderAttenuation;   // ba
    unsigned char ucFreqBase;            // bc
    unsigned char ucFreqVariance;        // bd
    unsigned char ucPriority;            // be
    unsigned char ucMaxDistCoeff;        // bf
    unsigned char ucReverbIndex;         // c0
    unsigned char unknown0c1[0x7];
};

namespace
{
    // src: PDB 1.10.155 (base, member, the constructor with its parameter; the size, 0x20)
    class SyncedSeekInfo : public BSIntrusiveRefCounted
    {
    public:
        SyncedSeekInfo(unsigned int auiAllocSize);

        BSTArray<unsigned int, BSTArrayHeapAllocator> WaitingSoundsA;
    };
}

// the seek-info map of this file (src: PDB 1.10.155): the shared map does not name it.
extern BSTHashMap<unsigned int, BSTSmartPointer<SyncedSeekInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> SyncedSeeksM;

// src: PDB 1.10.155 (class BSAudioManager; the nested class SyncedPlaybackManager)
class BSAudioManager
{
public:
    class SyncedPlaybackManager;

    static BSAudioManager& QInstance();

    unsigned char unknown000[0x28];
    BSTHashMap<unsigned int, BSGameSound*, BSTDefaultScatterTable> SoundMap;  // 28
    unsigned char unknown058[0x1e0];
};

// a .data global with no name in the shared map: the manager instance (src: PDB 1.10.155)
extern BSAudioManager* tManagerInstanceS;

// src: PC_PDB_2019 0x141ac9a70
inline BSAudioManager& BSAudioManager::QInstance()
{
    return *tManagerInstanceS;
}

// The lambda of GetSyncFamily, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is BSAudioManager::SyncedPlaybackManager::GetSyncFamily.
// src: PDB 1.10.155 (the lambda type lambda_5c0da07845efcd8ae3b243489e475e74: its captures pfamily and auiSoundID in order)
class lambda_5c0da07845efcd8ae3b243489e475e74
{
public:
    BSContainer::ForEachResult operator()(BSTSmallArray<unsigned int, 2>* apFamily) const;

    BSTSmallArray<unsigned int, 2>*& pfamily;
    unsigned int auiSoundID;

    lambda_5c0da07845efcd8ae3b243489e475e74(BSTSmallArray<unsigned int, 2>*& _Pfamily, unsigned int _AuiSoundID)
        : pfamily(_Pfamily), auiSoundID(_AuiSoundID)
    {
    }
};

// src: PDB 1.10.155 (class BSAudioManager::SyncedPlaybackManager: its member and the methods GetSyncFamily, GetSoundForID and
// HandlePauseUnpause; the size, 0x18)
class BSAudioManager::SyncedPlaybackManager
{
    BSTSmallArray<unsigned int, 2>* GetSyncFamily(unsigned int auiSoundID);
    BSGameSound* GetSoundForID(unsigned int auiSoundID);

public:
    bool HandlePlayStart(BSGameSound& arSound);
    bool HandlePauseUnpause(BSGameSound& arSound, bool abPausing, bool abFromCategory);

    BSTArray<BSTSmallArray<unsigned int, 2>*, BSTArrayHeapAllocator> SyncFamilies;  // 00
};

// the search both the lambda and HandlePlayStart write out
inline int FindSoundIndex(BSTSmallArray<unsigned int, 2>& arFamily, unsigned int auiSoundID)
{
    int iIndex = -1;
    for (unsigned int uiIndex = 0; uiIndex < arFamily.QSize() && iIndex == -1; ++uiIndex)
    {
        if (arFamily[uiIndex] == auiSoundID) iIndex = uiIndex;
    }
    return iIndex;
}

inline BSContainer::ForEachResult lambda_5c0da07845efcd8ae3b243489e475e74::operator()(BSTSmallArray<unsigned int, 2>* apFamily) const
{
    if (FindSoundIndex(*apFamily, auiSoundID) != -1)
    {
        pfamily = apFamily;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x141ad7260
// @f4-second-body 0x141ad7260
template <class T, class TAllocator>
template <class TFunctor>
BSContainer::ForEachResult BSTArray<T, TAllocator>::ForEach(const TFunctor& arFunctor)
{
    for (BSTArrayConstIterator<T> it = begin(), e = end(); it != e; ++it)
    {
        if (arFunctor(*it) != BSContainer::Continue) return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

// src: PC_PDB_2019 0x141ac8b60
// @f4-second-body 0x141ac8b60
BSTSmallArray<unsigned int, 2>* BSAudioManager::SyncedPlaybackManager::GetSyncFamily(unsigned int auiSoundID)
{
    BSTSmallArray<unsigned int, 2>* pfamily = 0;
    lambda_5c0da07845efcd8ae3b243489e475e74 kLambda(pfamily, auiSoundID);
    if (SyncFamilies.size & 1) SyncFamilies.ForEach(kLambda); else SyncFamilies.ForEach(kLambda);
    return pfamily;
}

// src: PC_PDB_2019 0x141ac8ba0
// @f4-second-body 0x141ac8ba0
BSGameSound* BSAudioManager::SyncedPlaybackManager::GetSoundForID(unsigned int auiSoundID)
{
    BSGameSound* pSound = 0;
    BSAudioManager::QInstance().SoundMap.GetAt(auiSoundID, pSound);
    return pSound;
}

// src: PC_PDB_2019 0x141ac9120
bool BSAudioManager::SyncedPlaybackManager::HandlePlayStart(BSGameSound& arSound)
{
    const unsigned int uiSoundID = arSound.uiSoundID;
    BSTSmallArray<unsigned int, 2>* pfamily = GetSyncFamily(uiSoundID);
    if (pfamily)
    {
    int iBossIndex = FindSoundIndex(*pfamily, uiSoundID);
    if (iBossIndex == 0) return false;
    unsigned int uibossID = (*pfamily)[0];
    BSGameSound* pNewBoss = GetSoundForID(uibossID);
    if (pNewBoss->IsSeeking())
    {
            BSTSmartPointer<SyncedSeekInfo, BSTSmartPointerIntrusiveRefCount> info;
            if (!SyncedSeeksM.GetAt(uibossID, info))
            {
                info = new SyncedSeekInfo(pfamily->QSize() - 1);
                SyncedSeeksM.SetAt(uibossID, info);
            }
            arSound.WaitForSyncedSeek();
            info->WaitingSoundsA.Add(uiSoundID);
        return false;
    }
    if (!pNewBoss->IsPlaying() && !pNewBoss->IsPaused())
    {
        // make the new sound the family's boss: swap it with the first entry
        unsigned int& rA = (*pfamily)[0];
        unsigned int& rB = (*pfamily)[iBossIndex];
        unsigned int a = rA;
        unsigned int t = rB;
        if (iBossIndex & 1)
            rB = a;
        else
            rB = a;
        rA = t;
        return false;
    }
        arSound.StartSyncedPlayback(*pNewBoss);
        if (pNewBoss->IsPaused()) arSound.Pause(!pNewBoss->QExplicitPause());
    return true;
    }
    return false;
}

