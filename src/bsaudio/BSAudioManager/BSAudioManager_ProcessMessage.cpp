#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableBase.h"
#include "shared/IOTask.h"
#include "shared/BSIAudioEffectChain.h"

// The audio manager's message pump: handles one queued sound message (51 kinds) on the audio thread and reports whether it
// was processed, has to be queued again, or stops the thread.

class BSAudioManager;
class BSGameSound;
class BSISoundCategory;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

inline void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

inline long BSAtomicIncrement(volatile long& arValue) { return _InterlockedIncrement(&arValue); }
inline long BSAtomicDecrement(volatile long& arValue) { return _InterlockedDecrement(&arValue); }

inline int BSmemcpy(void* apDest, size_t auiDestSize, const void* apSource, size_t auiCount)
{
    return memcpy_s(apDest, auiDestSize, apSource, auiCount);
}

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { BSAtomicIncrement(uiRefCount); }
    uint32_t DecRef() { return static_cast<uint32_t>(BSAtomicDecrement(uiRefCount)); }

    long uiRefCount;   // 0x0
};

enum MEM_CONTEXT { MC_AUDIO = 0x2e };

extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT aeMemContext) : iOldMemContext(etMemContextS) { etMemContextS = aeMemContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    uint32_t iOldMemContext;
};


namespace BSCRC32
{
void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
void GenerateCRC(uint32_t& arCRC, uint64_t auiData, uint32_t auiSeed);

template <class T> inline uint32_t CRC(const T& arData, uint32_t auiSeed, BSIntToType<4>)
{
    uint32_t uicrc;
    GenerateCRC(uicrc, (uint32_t)arData, auiSeed);
    return uicrc;
}

template <class T> inline uint32_t CRC(const T& arData, uint32_t auiSeed, BSIntToType<8>)
{
    uint32_t uicrc;
    GenerateCRC(uicrc, (uint64_t)arData, auiSeed);
    return uicrc;
}

template <class T> inline uint32_t CRC(const T& arData, uint32_t auiSeed = 0)
{
    return CRC(arData, auiSeed, BSIntToType<sizeof(T)>());
}
}

template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { if (apObject) apObject->IncRef(); }
    static void Release(T* apObject) { if (apObject && apObject->DecRef() == 0) delete apObject; }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject) { RefManager<T>::Acquire(apObject); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefManager<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apObject)
    {
        if (apObject != pPtr) {
            T* pold = pPtr;
            RefManager<T>::Acquire(apObject);
            pPtr = apObject;
            RefManager<T>::Release(pold);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr) {
            T* pold = pPtr;
            T* pnew = arOther.pPtr;
            RefManager<T>::Acquire(pnew);
            pPtr = pnew;
            RefManager<T>::Release(pold);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;   // 0x0
};

namespace BSContainer
{
enum ForEachResult { STOP = 0, CONTINUE = 1 };
}

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        T* pItem;
    };

    BSTArray() {}
    ~BSTArray() { Clear(); }

    T* QItems() { return static_cast<T*>(this->QBuffer()); }
    iterator begin() { return iterator(this->size == 0 ? 0 : QItems()); }
    iterator end() { return iterator(this->size == 0 ? 0 : QItems() + this->size); }

    void Clear()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    ~BSScrapArray() {}
};

extern unsigned int BSTScatterTableKernel_deadbeef_BSISoundCategoryUtils;   // the scatter tables' end-of-chain marker


template <class K> struct BSTScatterTableDefaultHashPolicy
{
    static uint32_t Hash(const K& arKey) { return BSCRC32::CRC(arKey, 0); }
};

template <class K, class V> struct BSTScatterTableKVStorageImpl
{
    BSTScatterTableKVStorageImpl(const K& arKey, const V& arValue) : Key(arKey), Value(arValue) {}
    const K& QKey() const { return Key; }
    const V& QValue() const { return Value; }
    void SetValue(const V& arValue) { Value = arValue; }

    K Key;
    V Value;
};

template <class K, class V, class Storage> struct BSTScatterTableEntry : public BSTScatterTableKVStorageImpl<K, V>
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& arKey, const V& arValue)
        : BSTScatterTableKVStorageImpl<K, V>(arKey, arValue), pNext(apNext) {}
    BSTScatterTableEntry* QNext() const { return pNext; }
    void SetNext(BSTScatterTableEntry* apNext) { pNext = apNext; }
    bool QEmpty() const { return pNext == 0; }
    void SetEmpty() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits {};

template <class Traits> class BSTScatterTableKernel;

template <class K, class V> class BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableDefaultHashPolicy<K> HashPolicy;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const V&) const {}
    };
    struct AlwaysMatchFunctor
    {
        bool operator()(const V&) const { return true; }
    };
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(V& arValue) : rValue(arValue) {}
        bool operator()(const V& arValue) const { rValue = arValue; return true; }
        V& rValue;
    };

    class const_iterator
    {
    public:
        const_iterator() : pCurrent(0), pLast(0) {}
        const Entry* operator->() const { return pCurrent; }
        bool operator==(const const_iterator& arOther) const { return pCurrent == arOther.pCurrent; }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            do ++pCurrent; while (QAtEmpty());
            return *this;
        }
        // Q14: a second way to step, like operator++ with the loop written differently, used by the non-const ForEach
        void Next() { ++pCurrent; while (QAtEmpty()) ++pCurrent; }
        bool QAtEmpty() const { return pCurrent < pLast && pCurrent->QEmpty(); }
        void SkipEmpty() { while (QAtEmpty()) ++pCurrent; }

        const Entry* pCurrent;
        const Entry* pLast;
    };

    BSTScatterTableKernel() : uiSize(0), uiFreeCount(0), uiLastFree(0), pSentinel(reinterpret_cast<Entry*>(&BSTScatterTableKernel_deadbeef_BSISoundCategoryUtils)), pEntries(0) {}

    const_iterator begin() const
    {
        const_iterator it;
        if (pEntries) {
            it.pCurrent = pEntries;
            it.pLast = pEntries + uiSize;
            it.SkipEmpty();
        }
        return it;
    }
    const_iterator end() const
    {
        const_iterator it;
        it.pCurrent = pEntries ? pEntries + uiSize : 0;
        it.pLast = it.pCurrent;
        return it;
    }

    template <class F> bool SetAt(Entry* apEntries, uint32_t auiHash, const K& arKey, const V& arValue, F& arFunctor);
    template <class F> bool ConditionalRemoveAt(Entry* apEntries, uint32_t auiHash, const K& arKey, F& arFunctor);
    Entry* GetNewEntry(Entry* apEntries);

    Entry* HashToEntry(Entry* apEntries, uint32_t auiHash) const { return &apEntries[auiHash & (uiSize - 1)]; }
    const Entry* HashToEntry(const Entry* apEntries, uint32_t auiHash) const { return &apEntries[auiHash & (uiSize - 1)]; }

    __forceinline const Entry* GetAt(const Entry* apEntries, uint32_t auiHash, const K& arKey) const
    {
        const Entry* pfound = 0;
        if (apEntries) {
            const Entry* pentry = HashToEntry(apEntries, auiHash);
            if (pentry && !pentry->QEmpty()) {
                do {
                    if (pentry->QKey() == arKey) {
                        pfound = pentry;
                        break;
                    }
                    pentry = pentry->QNext();
                } while (pentry && pentry != pSentinel);
            }
        }
        return pfound;
    }

    template <class U> __forceinline bool GetAt(const Entry* apEntries, uint32_t auiHash, const K& arKey, U& arValue) const
    {
        const Entry* pentry = GetAt(apEntries, auiHash, arKey);
        bool bfound = pentry != 0;
        if (bfound) arValue = pentry->QValue();
        return bfound;
    }

protected:
    uint32_t uiPad00;      // 0x0
    uint32_t uiSize;       // 0x4
    uint32_t uiFreeCount;  // 0x8
    uint32_t uiLastFree;   // 0xc
    Entry* pSentinel;      // 0x10
    uint64_t uiPad18;      // 0x18
    Entry* pEntries;       // 0x20
};

template <class K, class V>
template <class F>
bool BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >::SetAt(Entry* apEntries, uint32_t auiHash, const K& arKey, const V& arValue, F& arFunctor)
{
    bool bset = false;
    if (apEntries) {
        Entry* pbucket = HashToEntry(apEntries, auiHash);
        if (pbucket->QEmpty()) {
            new (pbucket) Entry(pSentinel, arKey, arValue);
            --uiFreeCount;
            bset = true;
        } else {
            Entry* pentry = pbucket;
            do {
                if (pentry->QKey() == arKey) {
                    arFunctor(pentry->QValue());
                    pentry->SetValue(arValue);
                    bset = true;
                } else {
                    pentry = pentry->QNext();
                }
            } while (!bset && pentry != pSentinel);
            if (!bset) {
                Entry* pnew = GetNewEntry(apEntries);
                if (pnew) {
                    Entry* phome = HashToEntry(apEntries, HashPolicy::Hash(pbucket->QKey()));
                    if (pbucket == phome) {
                        new (pnew) Entry(pbucket->QNext(), arKey, arValue);
                        pbucket->SetNext(pnew);
                    } else {
                        Entry* pprevious = phome;
                        while (pprevious->QNext() != pbucket)
                            pprevious = pprevious->QNext();
                        BSmemcpy(pnew, sizeof(Entry), pbucket, sizeof(Entry));
                        pprevious->SetNext(pnew);
                        new (pbucket) Entry(pSentinel, arKey, arValue);
                    }
                    bset = true;
                }
            }
        }
    }
    return bset;
}


template <class K, class V> class BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    typedef BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Kernel;
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableDefaultHashPolicy<K> HashPolicy;

    using Kernel::GetAt;
    BSTScatterTableBase() {}
    ~BSTScatterTableBase();

    // Q14: the lookup goes through three levels that only forward their arguments. These levels and their names are not known from the game; they are needed for the inlining of the original
    __forceinline bool GetAtHashed(uint32_t auiHash, const K& arKey, V& arValue) const { return GetAtEntries(this->pEntries, auiHash, arKey, arValue); }
    __forceinline bool GetAtEntries(const Entry* apEntries, uint32_t auiHash, const K& arKey, V& arValue) const { return GetAtBucket(apEntries, auiHash, arKey, arValue); }
    __forceinline bool GetAtBucket(const Entry* apEntries, uint32_t auiHash, const K& arKey, V& arValue) const { return this->Kernel::GetAt(apEntries, auiHash, arKey, arValue); }
    bool ContainsImpl(const K& arKey) const { return ContainsHashed(HashPolicy::Hash(arKey), arKey); }
    bool ContainsHashed(uint32_t auiHash, const K& arKey) const { return this->Kernel::GetAt(this->pEntries, auiHash, arKey) != 0; }

protected:
    bool GetAtImpl(const K& arKey, V& arValue) const
    {
        return GetAtHashed(HashPolicy::Hash(arKey), arKey, arValue);
    }
    template <class F> __forceinline bool SetAtImpl(const K& arKey, const V& arValue, F& arFunctor)
    {
        const uint32_t uihash = HashPolicy::Hash(arKey);
        while (!this->Kernel::SetAt(this->pEntries, uihash, arKey, arValue, arFunctor))
            Rehash();
        return true;
    }

    __forceinline bool RemoveImpl(const K& arKey)
    {
        const uint32_t uihash = HashPolicy::Hash(arKey);
        typename Kernel::AlwaysMatchFunctor match;
        return this->ConditionalRemoveAt(this->pEntries, uihash, arKey, match);
    }
    __forceinline bool RemoveImpl(const K& arKey, V& arValue)
    {
        const uint32_t uihash = HashPolicy::Hash(arKey);
        typename Kernel::AlwaysMatchExtractValueFunctor extract(arValue);
        return this->ConditionalRemoveAt(this->pEntries, uihash, arKey, extract);
    }

    template <class F> __forceinline void ForEachImpl(const F& arFunctor) const
    {
        typename Kernel::const_iterator it = this->begin();
        const typename Kernel::const_iterator last = this->end();
        BSContainer::ForEachResult eresult = BSContainer::CONTINUE;
        for (; it != last && eresult == BSContainer::CONTINUE; ++it)
            eresult = arFunctor(it->QKey(), it->QValue());
    }
    template <class F> __forceinline void ForEachImpl(F& arFunctor) const
    {
        typename Kernel::const_iterator it = this->begin();
        const typename Kernel::const_iterator last = this->end();
        BSContainer::ForEachResult eresult = BSContainer::CONTINUE;
        for (; it != last && eresult == BSContainer::CONTINUE; it.Next())
            eresult = arFunctor(it->QKey(), it->QValue());
    }

private:
    void Rehash();
};

template <class K, class V>
template <class F>
bool BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >::ConditionalRemoveAt(Entry* apEntries, uint32_t auiHash, const K& arKey, F& arFunctor)
{
    bool bremoved = false;
    if (apEntries) {
        Entry* pentry = HashToEntry(apEntries, auiHash);
        if (!pentry->QEmpty()) {
            Entry* pprevious = 0;
            bool bfound = false;
            do {
                if (pentry->QKey() == arKey) {
                    bfound = true;
                    break;
                }
                pprevious = pentry;
                pentry = pentry->QNext();
            } while (pentry != pSentinel);
            if (bfound && arFunctor(pentry->QValue())) {
                Entry* pnext = pentry->QNext();
                if (pnext == pSentinel) {
                    if (pprevious) pprevious->SetNext(pSentinel);
                    pentry->SetEmpty();
                } else {
                    pentry->SetEmpty();
                    BSmemcpy(pentry, sizeof(Entry), pnext, sizeof(Entry));
                    pnext->SetEmpty();
                }
                ++uiFreeCount;
                bremoved = true;
            }
        }
    }
    return bremoved;
}

template <class K, class V> struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Base;
    typedef typename Base::Kernel Kernel;

    __forceinline bool GetAt(const K& arKey, V& arValue) const { return this->GetAtImpl(arKey, arValue); }
    __forceinline bool SetAt(const K& arKey, const V& arValue)
    {
        typename Kernel::NoOpPreviousValueFunctor noOp;
        return this->SetAtImpl(arKey, arValue, noOp);
    }
    __forceinline bool Contains(const K& arKey) const { return this->ContainsImpl(arKey); }
    __forceinline bool Remove(const K& arKey) { return this->RemoveImpl(arKey); }
    __forceinline bool Remove(const K& arKey, V& arValue) { return this->RemoveImpl(arKey, arValue); }
    template <class F> __forceinline void ForEach(F& arFunctor) const { this->ForEachImpl(arFunctor); }
    template <class F> __forceinline void ForEach(const F& arFunctor) const { this->ForEachImpl(arFunctor); }
};

template <class K, class V, class Table> struct BSTHashMapTraits
{
    typedef K KeyType;
    typedef V ValueType;
    typedef Table TableType;
};

template <class Traits> class BSTHashMapBase
{
public:
    typedef typename Traits::KeyType K;
    typedef typename Traits::ValueType V;
    typedef typename Traits::TableType TableType;

    __forceinline bool GetAt(const K& arKey, V& arValue) const { return Table.GetAt(arKey, arValue); }
    __forceinline bool Contains(const K& arKey) const { return Table.Contains(arKey); }
    __forceinline bool SetAt(const K& arKey, const V& arValue) { return Table.SetAt(arKey, arValue); }
    bool Remove(const K& arKey);
    __forceinline bool Remove(const K& arKey, V& arValue) { return Table.Remove(arKey, arValue); }
    template <class F> __forceinline void ForEach(F& arFunctor) const { Table.ForEach(arFunctor); }
    template <class F> __forceinline void ForEach(const F& arFunctor) const { Table.ForEach(arFunctor); }
    typename TableType::Kernel::const_iterator begin() const { return Table.begin(); }
    typename TableType::Kernel::const_iterator end() const { return Table.end(); }

    uint64_t uiPad00;   // 0x0
    TableType Table;    // 0x8
};

template <class Traits> __forceinline bool BSTHashMapBase<Traits>::Remove(const K& arKey) { return Table.Remove(arKey); }

template <class K, class V> class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTDefaultScatterTable<K, V> > >
{
};

class BSISoundOutputModel
{
public:
    virtual ~BSISoundOutputModel();
    virtual void DoGetUsesHRTF();
    virtual void DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual void DoGetAttenuatesWithDistance();
    virtual void DoGetUseDoppler();
    virtual bool DoGetUseSoSDelay() const;   // +0x30
};

namespace BSISoundCategoryUtils
{
enum FadeType { FADE_DEFAULT = 0 };
}

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual void Matches();
    virtual void GetCategoryVolume();
    virtual void SetCategoryVolume();
    virtual void GetCategoryFrequency();
    virtual void SetCategoryFrequency();
    virtual uint16_t GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;   // +0x30
    virtual void SetCategoryAttenuation();
    virtual void CategoryPaused();
    virtual void SetCategoryPaused();
    virtual void CategoryMute();
    virtual void SetCategoryMute();
    virtual void GetMinFrequencyMult();
    virtual void GetBlockSpeedChange();
    virtual bool QKeepsOutputModel() const;   // +0x70
};

class NiAVObject : public NiRefObject
{
public:
    const NiPoint3& GetWorldTranslate() const { return WorldTranslate; }

    uint8_t unk10[0x90];
    NiPoint3 WorldTranslate;   // 0xa0
};

enum SOUND_MSG
{
    MSG_INIT = 1,
    MSG_SHUTDOWN = 2,
    MSG_RELEASE = 4,
    MSG_MUTE = 6,
    MSG_UNMUTE = 7,
    MSG_PLAY = 8,
    MSG_PAUSE = 9,
    MSG_UNPAUSE = 10,
    MSG_STOP = 11,
    MSG_PLAY_AT = 12,
    MSG_SET_VOLUME = 13,
    MSG_FADE_VOLUME = 14,
    MSG_SET_FREQUENCY = 15,
    MSG_SET_FREQUENCY_VARIANCE = 16,
    MSG_REFRESH_VOLUMES = 17,
    MSG_FADE = 18,
    MSG_SET_POSITION = 19,
    MSG_SET_BEAM_END = 20,
    MSG_SET_ATTENUATION = 21,
    MSG_CACHE = 22,
    MSG_PREPARED = 23,
    MSG_RELEASE_NOW = 24,
    MSG_RELEASE_FADED = 25,
    MSG_KILL_ALL = 26,
    MSG_DESTROY = 27,
    MSG_FOLLOW = 28,
    MSG_UNFOLLOW = 29,
    MSG_STOP_FOLLOWERS = 30,
    MSG_REPLACE_FOLLOWED = 31,
    MSG_QUIT = 32,
    MSG_LISTENER_POSITION = 33,
    MSG_LISTENER_FRONT = 34,
    MSG_LISTENER_TOP = 35,
    MSG_SET_CALLBACK = 36,
    MSG_SEEK = 37,
    MSG_SET_LOOPING = 38,
    MSG_SET_PRIORITY = 39,
    MSG_INVALIDATE_SOURCE = 40,
    MSG_SET_TIME = 41,
    MSG_SET_CATEGORY = 42,
    MSG_SET_OUTPUT_MODEL = 43,
    MSG_SET_EFFECT_CHAIN = 44,
    MSG_SET_REVERB = 45,
    MSG_CATEGORY_MESSAGE = 46,
    MSG_FADE_CATEGORY = 47,
    MSG_CLONE = 48,
    MSG_OUTPUT_MODEL_FREQUENCY = 49,
    MSG_OVERRIDE_LOCATION = 50,
    MSG_CLEAR_LOCATION = 51
};

enum PROCESS_AUDIO_MESSAGE_RESULT
{
    AUDIO_MESSAGE_PROCESSED = 0,
    AUDIO_MESSAGE_DEFERRED = 1,
    AUDIO_MESSAGE_STOP = 2
};

class BSSoundMessage
{
public:
    const BSSoundMessage& operator=(const BSSoundMessage& arOther);
    void SetSPData(const NiPointer<NiAVObject>& aspData);
    bool QForwarded() const { return bitForwarded; }
    SOUND_MSG QMessage() const { return static_cast<SOUND_MSG>(uiMessage); }
    uint32_t QSoundID() const { return uiID; }
    NiPoint3 GetVector3() const { return NiPoint3(vector3[0], vector3[1], vector3[2]); }

    union {
        float vector3[3];               // 0x0
        uint16_t curve[5];              // 0x0
    };
    int64_t iData;                      // 0x10
    void* pData;                        // 0x18
    NiPointer<NiAVObject> spData;       // 0x20
    BSSoundMessage* pNext;              // 0x28
    BSSoundMessage* pPrev;              // 0x30
    uint32_t uiID;                      // 0x38
    uint32_t uiMessage : 31;            // 0x3c
    uint32_t bitForwarded : 1;          // 0x3c

    BSSoundMessage(SOUND_MSG aeMessage, uint32_t auiID, const NiPoint3& arVector)
        : iData(0), pData(0), pNext(0), pPrev(0), uiID(auiID), uiMessage(aeMessage), bitForwarded(0)
    {
        vector3[0] = arVector.x;
        vector3[1] = arVector.y;
        vector3[2] = arVector.z;
    }

private:
    BSSoundMessage(const BSSoundMessage&);
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& aspObject);
};

// @f4-second-body 0x141aeabc0
void BSSoundMessage::SetSPData(const NiPointer<NiAVObject>& aspData)
{
    if (spData) NiObjectGarbage::Add(NiPointer<NiRefObject>(spData));
    spData = aspData;
}

// The state bits of a sound.
struct SoundStateFlags
{
    bool Test(uint32_t auiBit) const { return (bool)((uiBits >> auiBit) & 1); }
    void Set(uint32_t auiMask) { uiBits |= auiMask; }
    void Clear(uint32_t auiMask) { uiBits &= ~auiMask; }

    union {
        uint32_t uiBits;
        struct {
            uint32_t uiLow : 10;
            uint32_t bitReleased : 1;
            uint32_t bitFading : 1;
            uint32_t uiMiddle : 7;
            uint32_t bitWaiting : 1;
            uint32_t uiHigh : 12;
        };
    };
};

class BSGameSound
{
public:
    virtual ~BSGameSound();
    virtual void V01();
    virtual void IsSeeking();
    virtual void GetCurrentPlaybackPosition();
    virtual void PriorityTest();
    virtual void SyncOpen();
    virtual bool StartAsyncOpen();                                // +0x30
    virtual void TestAsyncOpenReady();
    virtual void FinishAsyncOpen();
    virtual bool HandleExternalOpen();                            // +0x48
    virtual void Prepare();
    virtual void Copy(BSGameSound* apOther, bool abKeepState);    // +0x58
    virtual void UpdateLooping();                                 // +0x60
    virtual void Update();
    virtual void DoApplyFrequency();
    virtual void Seek();
    virtual void WaitForSyncedSeek();
    virtual void SeekForClone(const BSGameSound& arOther);        // +0x88
    virtual void PlayImpl();
    virtual void PauseImpl();
    virtual void StopImpl();
    virtual void StartSyncedPlaybackImpl();
    virtual void StopSyncedPlaybackImpl();
    virtual void SetVolumeImpl();
    virtual void RecalcAttenuationCurveImpl();
    virtual void DoApplyEffectChain();                            // +0xc8
    virtual void DoApplyReverbIndex();                            // +0xd0

    void SetFrequency(float afFrequency);
    void QueueMessage(BSSoundMessage* apMsg);
    void Pause(bool abImmediate);
    void UnPause(bool abImmediate);
    void Stop(bool abImmediate);
    void SetVolume(float afVolume);
    void SetEmitterPosition(const NiPoint3& arPosition);
    void GetEmitterPosition(NiPoint3& arPosition) const;
    void SetOutputModel(const BSISoundOutputModel* apModel);

    uint32_t QSoundID() const { return uiSoundID; }
    uint64_t QSourceKey() const { return (static_cast<uint64_t>(SourceID.uiExt) << 32) | SourceID.uiFile; }
    bool QPrepared() const { return StateFlags.Test(4); }
    bool QHasPosition() const { return StateFlags.Test(5); }
    bool QHasBeamEnd() const { return StateFlags.Test(6); }
    bool QPlaying() const { return StateFlags.Test(7); }
    bool QPaused() const { return StateFlags.Test(9); }

    void SetReleased(bool abSet) { StateFlags.uiBits = abSet ? StateFlags.uiBits | 0x400 : StateFlags.uiBits & ~0x400; }
    void SetFading(bool abSet) { StateFlags.uiBits = abSet ? StateFlags.uiBits | 0x800 : StateFlags.uiBits & ~0x800; }
    void ClearWaiting() { StateFlags.uiBits &= ~0x80000; }
    void SetStaticAttenuation(uint16_t ausAttenuation) { usStaticAttenuation = ausAttenuation; SetVolume(fCurrentVolume); }
    bool QLooping() const { return (uiSoundTypeFlags & 0x400) || ((uiSoundTypeFlags & 2) && !(uiSoundTypeFlags & 4)); }
    void SetLooping(bool abLooping) { uiSoundTypeFlags = abLooping ? uiSoundTypeFlags | 0x400 : uiSoundTypeFlags & ~0x400; }

    void SetBeamEnd(const NiPoint3& arBeamEnd)
    {
        vBeamEnd = arBeamEnd;
        StateFlags.Set(0x40);
    }

    void SetEffectChain(void* apChain)
    {
        if (pEffectChain != apChain) {
            pEffectChain = apChain;
            DoApplyEffectChain();
        }
    }
    void SetReverbIndex(uint64_t auiIndex)
    {
        if (ucReverbIndex != static_cast<uint8_t>(auiIndex)) {
            ucReverbIndex = static_cast<uint8_t>(auiIndex);
            DoApplyReverbIndex();
        }
    }

    uint64_t uiDuration[5];
    NiPoint3 vBeamEnd;                       // 0x30
    uint32_t BackupPosition_x;
    uint64_t unk40;
    struct {
        uint32_t uiFile;
        uint32_t unk4;
        uint32_t uiExt;
        uint32_t unkc;
    } SourceID;                              // 0x48
    uint64_t unk58[3];
    BSISoundCategory* pCategory;             // 0x70
    const BSISoundOutputModel* pOutputModel; // 0x78
    void* pEffectChain;                      // 0x80
    uint64_t uiLastPositionSetTime;          // 0x88
    uint32_t uiSoundID;                      // 0x90
    uint32_t uiSoundTypeFlags;               // 0x94
    SoundStateFlags StateFlags;              // 0x98
    uint32_t uiSourceID;                     // 0x9c
    uint32_t uiAlternateID;                  // 0xa0
    float fCurrentVolume;                    // 0xa4
    float fDistanceToListener;               // 0xa8
    float fInitialFrequencyMult;             // 0xac
    float fCurrentFreqModifier;              // 0xb0
    uint16_t usStaticAttenuation;            // 0xb4
    uint16_t usSystemAttenuation;            // 0xb6
    uint16_t usDistanceAttenuation;          // 0xb8
    uint16_t usFaderAttenuation;             // 0xba
    uint8_t ucFreqBase;                      // 0xbc
    uint8_t ucFreqVariance;                  // 0xbd
    uint8_t ucPriority;                      // 0xbe
    uint8_t ucMaxDistCoeff;                  // 0xbf
    uint8_t ucReverbIndex;                   // 0xc0
};

class BSAudioListener
{
public:
    virtual ~BSAudioListener();
    virtual void SetPosition(const NiPoint3& arPosition);
    virtual void SetOrientation(const NiPoint3& arFront, const NiPoint3& arTop);

    uint32_t uiDuration[3];
    NiPoint3 Front;   // 0x14
    NiPoint3 Top;     // 0x20
};

namespace BSResource
{
class ID;
}

class BSAudio
{
public:
    virtual ~BSAudio();
    virtual bool Init();                                                  // +0x8
    virtual void Shutdown();                                              // +0x10
    virtual BSGameSound* CreateSound(const BSResource::ID& arFile);       // +0x18
    virtual void DestroySound(BSGameSound* apSound);                      // +0x20
    virtual void GetSystemName();
    virtual void ApplyReverbType();
    virtual void SetTime(float afTime);                                   // +0x38

    BSAudioListener* pListener;   // 0x8
};

class AudioLoadForPlaybackTask
{
public:
    explicit AudioLoadForPlaybackTask(BSGameSound* apSound);
    uint8_t uiTask[0x68];
};

class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};

namespace BSSystemFileStreamer
{
bool QEnabled();
}

class SoundMessageStack
{
public:
    void Push(BSSoundMessage*& arpMsg);
    BSSoundMessage* Pop();
};

class BSAudioManagerThread
{
public:
    void Suspend();

    uint8_t unk00[0x60];
    bool bShutdown;   // 0x60
};

struct BSSoundInfo
{
    BSSoundInfo* pNext;   // 0x0
    uint64_t uiDuration;
    uint64_t unk10;
    uint32_t uiFlags;     // 0x18
};

struct FreeSoundInfoList
{
    void Push(BSSoundInfo* apInfo)
    {
        apInfo->uiFlags = 0;
        apInfo->pNext = pHead;
        pHead = apInfo;
    }

    BSSoundInfo* pHead;
};

extern "C" {
extern BSAudio* tPlatformInstanceS;                  // the platform's audio device
extern BSAudio NullAudioPlatform;                   // the silent device used when the platform's one does not start
extern const BSResource::ID NullID;      // the file name of no file
extern FreeSoundInfoList* pFreeSoundInfos;
extern BSReadWriteLock StateMapRWLock;
extern BSSpinLock MessageSpinLock;                // guards the stack of free messages
extern BSSpinLock OutputOverrideLock;                // guards the output model overrides
extern const BSSoundMessage NullMessageC;      // an empty message
extern IOManager* pIOManager_2;
}
NiPoint3* BSAudio_GetListenerPosition(BSAudio* apDevice);

namespace
{
struct SndCallbackEntry
{
    void (*pCallback)(void* apContext, int aiReason);
    void* pContext;
};

class VolumeFadeDesc : public BSIntrusiveRefCounted
{
public:
    VolumeFadeDesc(float afCurrent, float afTarget, uint16_t ausTime, uint16_t ausFadeIn, uint16_t ausFadeOut, float afStart);
    void Reset(float afCurrent, float afTarget, uint16_t ausTime, uint16_t ausFadeIn, uint16_t ausFadeOut, float afStart);
    float QLastVolume() const { return uiElapsed > 0 ? fTo : fFrom; }

    uint32_t unk04[3];
    float fFrom;          // 0x10
    uint32_t unk14;
    float fTo;            // 0x18
    uint32_t unk1c;
    uint32_t uiElapsed;   // 0x20
    float fDuration;      // 0x24
};

class CategoryChangeCrossfade : public BSIntrusiveRefCounted
{
public:
    CategoryChangeCrossfade(BSISoundCategory* apFrom, BSISoundCategory* apTo, uint64_t auiTime)
        : pFrom(apFrom), pTo(apTo), uiElapsed(0), fTime(static_cast<float>(static_cast<uint32_t>(auiTime))) {}

    BSISoundCategory* pFrom;   // 0x8
    BSISoundCategory* pTo;     // 0x10
    uint32_t uiElapsed;        // 0x18
    float fTime;               // 0x1c
};

class CategoryFadeDesc : public BSIntrusiveRefCounted
{
public:
    CategoryFadeDesc(uint16_t ausCurrent, uint16_t ausTarget, uint16_t ausTime, BSISoundCategoryUtils::FadeType aeType)
        : fCurrent(ausCurrent), fTarget(ausTarget), uiElapsed(0), fTime(ausTime), eType(aeType) {}
    __forceinline void Reset(uint16_t ausTarget, uint16_t ausTime, BSISoundCategoryUtils::FadeType aeType)
    {
        fCurrent = CalcCurrentAtten();
        fTarget = ausTarget;
        uiElapsed = 0;
        fTime = ausTime;
        eType = aeType;
    }
    uint16_t CalcCurrentAtten() const;

    float fCurrent;                              // 0x4
    float fTarget;                               // 0x8
    uint32_t uiElapsed;                          // 0xc
    float fTime;                                 // 0x10
    BSISoundCategoryUtils::FadeType eType;       // 0x14
};

class CategoryFadeEntry : public BSIntrusiveRefCounted
{
public:
    BSTHashMap<BSISoundCategoryUtils::FadeType, BSTSmartPointer<CategoryFadeDesc> > Fades;   // 0x8
};

template <class T> inline T Max(T aLeft, T aRight) { return aLeft > aRight ? aLeft : aRight; }

struct FadeMessageInterface
{
    explicit FadeMessageInterface(BSSoundMessage* apMsg) : pMsg(apMsg) {}
    uint16_t GetAttenuationAt(uint64_t auiTime);
    // Packs the fade of a new message: from the sound's attenuation to the target, then the message to send at the end.
    void Start(const BSGameSound& arSound, uint64_t auiTime)
    {
        uint64_t uipacked = pMsg->iData;
        float fnextMsg = pMsg->vector3[0];
        pMsg->curve[0] = arSound.usSystemAttenuation;
        pMsg->curve[1] = static_cast<uint16_t>(static_cast<uint32_t>(uipacked) >> 16);
        pMsg->curve[2] = static_cast<uint16_t>(static_cast<int64_t>(fnextMsg));
        pMsg->iData = auiTime;
        uint16_t usduration = static_cast<uint16_t>(uipacked);
        usduration = Max<uint16_t>(100, usduration);
        pMsg->pData = reinterpret_cast<void*>(usduration + auiTime);
    }

    BSSoundMessage* pMsg;
};

struct SoundKiller
{
    SoundKiller() {}
    BSContainer::ForEachResult operator()(const uint32_t& aruiID, BSGameSound* apSound) const;
};

class SourceInvalidator
{
public:
    SourceInvalidator(const BSISoundOutputModel* apDescriptor, uint32_t auiID) : pDescriptor(apDescriptor), uiID(auiID) {}
    BSContainer::ForEachResult operator()(const uint32_t& aruiID, BSGameSound* apSound);

    const BSISoundOutputModel* pDescriptor;
    uint32_t uiID;
};

// @f4-second-body 0x141ad4f80
bool IsPossibleMultiMessage(SOUND_MSG aeMsg)
{
    bool bmulti = false;
    switch (aeMsg) {
    case MSG_MUTE:
    case MSG_PLAY:
    case MSG_PAUSE:
    case MSG_UNPAUSE:
    case MSG_STOP:
    case MSG_PLAY_AT:
    case MSG_SET_VOLUME:
    case MSG_FADE_VOLUME:
    case MSG_SET_FREQUENCY:
    case MSG_SET_FREQUENCY_VARIANCE:
    case MSG_FADE:
    case MSG_SET_POSITION:
    case MSG_SET_BEAM_END:
    case MSG_SET_ATTENUATION:
    case MSG_RELEASE_NOW:
    case MSG_FOLLOW:
    case MSG_UNFOLLOW:
    case MSG_SEEK:
    case MSG_SET_LOOPING:
    case MSG_SET_PRIORITY:
    case MSG_SET_CATEGORY:
    case MSG_SET_OUTPUT_MODEL:
    case MSG_SET_EFFECT_CHAIN:
    case MSG_SET_REVERB:
        bmulti = true;
        break;
    }
    return bmulti;
}
void OverrideCacheValues(const BSGameSound& arSource, BSGameSound& arTarget);
bool TrackPendingIO(BSGameSound* apSound);
void DeferMessage(BSSoundMessage& arMsg);
}

// Members the game keeps as functions of their own.
template <> bool BSTHashMapBase<BSTHashMapTraits<const NiAVObject*, NiPoint3, BSTDefaultScatterTable<const NiAVObject*, NiPoint3> > >::Remove(const NiAVObject* const& arKey);
template <> template <> void BSTDefaultScatterTable<uint32_t, BSGameSound*>::Base::ForEachImpl<SoundKiller>(const SoundKiller& arFunctor) const;
template <> template <> void BSTDefaultScatterTable<uint32_t, BSGameSound*>::Base::ForEachImpl<SourceInvalidator>(SourceInvalidator& arFunctor) const;

extern BSTHashMap<uint32_t, BSTSmartPointer<VolumeFadeDesc> > VolumeFadeMap;
extern BSTHashMap<BSISoundCategory*, BSTSmartPointer<CategoryFadeEntry> > CategoryFadeMap;
extern BSTHashMap<uint32_t, BSTSmartPointer<CategoryChangeCrossfade> > CategoryChangeCrossfadeM;
extern BSTHashMap<uint32_t, SndCallbackEntry> CallBackMap;

class BSAudioManager
{
public:
    class SyncedPlaybackManager
    {
    public:
        void AddToFamily(uint32_t auiFamilyID, uint32_t auiSoundID);
        bool HandlePauseUnpause(BSGameSound& arSound, bool abPause, bool abImmediate);
        bool HandleStop(BSGameSound& arSound);

        void* pFamilies[3];
    };

    void Release(uint32_t auiID, bool abImmediate);

protected:
    PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage* apMsg);
    bool DropOrDeferMessage(BSSoundMessage& arMsg, BSGameSound*& arpSound, PROCESS_AUDIO_MESSAGE_RESULT& areResult);
    void PostPrepareStuff(BSGameSound& arSound);
    void HandleRegisterMovingSound(uint32_t auiID, const NiPointer<NiAVObject>& aspTarget);
    void HandleUnRegisterMovingSound(uint32_t auiID);
    void HandleStopMovingSoundOnTarget(BSSoundMessage* apMsg);
    void DoStartPlayback(BSGameSound& arSound);
    void DoApplySeek(BSGameSound& arSound, uint32_t auiTime);
    BSSoundMessage* GetFreeMessage(BSSoundMessage* apSource);
    void FreeMessage(BSSoundMessage* apMsg);
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMessage, uint32_t auiID, int64_t aiData, void* apData, NiAVObject* apTarget, const NiPoint3& arVector);
    void ClearMaps();
    BSGameSound* GetFromCache(uint64_t auiSourceKey, uint32_t auiSourceID, uint32_t auiAlternateID, uint32_t auiTypeFlags);
    void ClearCache();
    bool Precache(BSGameSound* apSound);
    void GetForwardingList(uint32_t auiID, BSScrapArray<uint32_t>& arIDsA) const;

    int iMessageListIndex;                                                    // 0x0
    int iMessageProcessingListIndex;                                          // 0x4
    void* pMessages[2];                                                       // 0x8
    SoundMessageStack* pFreeMessages;                                         // 0x18
    SoundMessageStack* pGarbageMessages;                                      // 0x20
    BSTHashMap<uint32_t, BSGameSound*> SoundMap;                              // 0x28
    BSTHashMap<uint32_t, BSSoundInfo*> SoundStateMap;                         // 0x58
    BSTHashMap<uint32_t, NiPointer<NiAVObject> > MovingRefrMap;               // 0x88
    BSTHashMap<const NiAVObject*, const BSISoundOutputModel*> OutputOverrideMap;   // 0xb8
    BSTHashMap<const BSISoundOutputModel*, float> OPMFrequencyOverrideMap;    // 0xe8
    BSTHashMap<uint32_t, class BSMultisound*> MultisoundMap;                  // 0x118
    BSTHashMap<const NiAVObject*, NiPoint3> LocationOverrideMap;              // 0x148
    SyncedPlaybackManager SyncManager;                                        // 0x178
    void* CachedSoundList;                                                    // 0x190
    uint32_t uiCurrentCacheSize;                                              // 0x198
    uint32_t uiAudioThreadID;                                                 // 0x19c
    BSAudioManagerThread* pUpdateThread;                                      // 0x1a0
    uint32_t uiAudioThreadSleepTime;                                          // 0x1a8
    uint32_t uiAudioHWThread;                                                 // 0x1ac
    struct {
        uint8_t unk00[0x4a];
        bool bAsyncOpen;                                                      // 0x4a
        uint8_t unk4b[5];
    } InitSettings;                                                           // 0x1b0
    uint32_t uiAudioCacheSize;                                                // 0x200
    uint32_t uiMaxAudioCacheSize;                                             // 0x204
    uint32_t uiMaxSizeForCachedSound;                                         // 0x208
    uint32_t uiStateFlags;                                                    // 0x20c
    float fMasterVolume;                                                      // 0x210
    uint8_t ucAsyncPriorityThreshold;                                         // 0x214
    float fInvSpeedInUnitsPerMS;                                              // 0x218
    struct {
        bool (*pResolveDescriptor)(uint32_t auiID, const BSISoundOutputModel*& arpDescriptor);
        void* uiDuration[2];
    } AudioCallbacks;                                                         // 0x220
};

// The captures of the two closures ProcessMessage hands to SoundMap (their bodies are functions of their own).
struct CategoryMessageForwarder
{
    BSISoundCategory*& rpCategory;
    BSAudioManager* pManager;
    BSSoundMessage*& rpMsg;
};
struct OutputModelFrequencyApplier
{
    const BSISoundOutputModel*& rpModel;
};
void BSTScatterTableBase_ForEachImpl_lambda_12d2e65b(const BSTDefaultScatterTable<uint32_t, BSGameSound*>* apTable, const CategoryMessageForwarder& arFunctor);
void BSTScatterTableBase_ForEachImpl_lambda_a8668243(const BSTDefaultScatterTable<uint32_t, BSGameSound*>* apTable, const OutputModelFrequencyApplier& arFunctor);

inline bool FloatsAreEqual(float afLeft, float afRight, float afTolerance)
{
    bool bequal;
    if (afLeft > afRight)
        bequal = afLeft - afRight < afTolerance;
    else
        bequal = afRight - afLeft < afTolerance;
    return bequal;
}

template <class T> inline bool operator==(T* const& apLeft, const NiPointer<T>& aspRight) { return apLeft == static_cast<T*>(aspRight); }

namespace
{
// Finds a loaded sound that plays the same file.
class LoadedSoundFinder
{
public:
    LoadedSoundFinder(uint64_t auiSourceKey, BSGameSound*& arpFound) : uiSourceKey(auiSourceKey), rpFound(arpFound) {}
    BSContainer::ForEachResult operator()(const uint32_t&, BSGameSound* apSound)
    {
        if (apSound->QSourceKey() == uiSourceKey && !(apSound->StateFlags.uiBits & 1)) rpFound = apSound;
        return rpFound == 0 ? BSContainer::CONTINUE : BSContainer::STOP;
    }

    uint64_t uiSourceKey;
    BSGameSound*& rpFound;
};
}

// Keeps the message with a sound that is not ready for it yet.
inline void QueueForLater(BSGameSound& arSound, BSSoundMessage& arMsg, PROCESS_AUDIO_MESSAGE_RESULT& areResult)
{
    areResult = AUDIO_MESSAGE_DEFERRED;
    arSound.QueueMessage(&arMsg);
}

// @f4-second-body 0x141ad17c0
void BSAudioManager::HandleRegisterMovingSound(uint32_t auiID, const NiPointer<NiAVObject>& aspTarget)
{
    HandleUnRegisterMovingSound(auiID);

    BSGameSound* psound;
    if (SoundMap.GetAt(auiID, psound)) {
        NiPoint3 pos;
        if (!LocationOverrideMap.GetAt(aspTarget, pos)) pos = aspTarget->GetWorldTranslate();
        if (psound->QPrepared()) {
            psound->SetEmitterPosition(pos);
        } else {
            BSSoundMessage* pmsg;
            {
                AutoMemContext context(MC_AUDIO);
                MessageSpinLock.Lock();
                pmsg = pFreeMessages->Pop();
                MessageSpinLock.Unlock();
            }
            if (pmsg) new (pmsg) BSSoundMessage(MSG_SET_POSITION, auiID, pos);
            psound->QueueMessage(pmsg);
        }

        const BSISoundOutputModel* pmodel = 0;
        if (!psound->pCategory || !psound->pCategory->QKeepsOutputModel()) {
            OutputOverrideLock.Lock();
            OutputOverrideMap.GetAt(aspTarget, pmodel);
            OutputOverrideLock.Unlock();
            if (pmodel) {
                if (psound->QPrepared())
                    psound->SetOutputModel(pmodel);
                else
                    psound->QueueMessage(AcquireMessage(MSG_SET_OUTPUT_MODEL, auiID, 0, const_cast<BSISoundOutputModel*>(pmodel), 0, NiPoint3::ZERO));
            }
        }
    }
    MovingRefrMap.SetAt(auiID, aspTarget);
}

// @f4-second-body 0x141ad0a40
bool BSAudioManager::DropOrDeferMessage(BSSoundMessage& arMsg, BSGameSound*& arpSound, PROCESS_AUDIO_MESSAGE_RESULT& areResult)
{
    areResult = AUDIO_MESSAGE_PROCESSED;
    if (SoundMap.GetAt(arMsg.QSoundID(), arpSound)) {
        if (arpSound->QPrepared()) return false;
        areResult = AUDIO_MESSAGE_DEFERRED;
        arpSound->QueueMessage(&arMsg);
    }
    return true;
}

namespace
{
// @f4-second-body 0x141ae41d0
uint16_t FadeMessageInterface::GetAttenuationAt(uint64_t auiTime)
{
    float fstart = static_cast<float>(static_cast<uint64_t>(pMsg->iData));
    float fend = static_cast<float>(reinterpret_cast<uint64_t>(pMsg->pData));
    uint16_t usresult;
    if (fend == fstart) {
        usresult = pMsg->curve[1];
    } else {
        float ffrom = pMsg->curve[0];
        usresult = static_cast<uint16_t>((static_cast<float>(auiTime) - fstart) / (fend - fstart) * (pMsg->curve[1] - ffrom) + ffrom);
    }
    return usresult;
}
}

// src: PC_PDB_2019 0x141ace260
PROCESS_AUDIO_MESSAGE_RESULT BSAudioManager::ProcessMessage(BSSoundMessage* apMsg)
{
    AutoMemContext context(MC_AUDIO);

    if (!apMsg->QForwarded() && IsPossibleMultiMessage(apMsg->QMessage())) {
        apMsg->bitForwarded = 1;
        BSScrapArray<uint32_t> forwardingListA;
        GetForwardingList(apMsg->uiID, forwardingListA);
        auto&& it = forwardingListA.begin();
        for (auto&& last = forwardingListA.end(); it != last; ++it) {
            uint32_t uiID = *it;
            BSSoundMessage* pmsg = GetFreeMessage(apMsg);
            pmsg->uiID = uiID;
            if (ProcessMessage(pmsg) != AUDIO_MESSAGE_DEFERRED) FreeMessage(pmsg);
        }
    }

    BSGameSound* ptmpSound = 0;
    const uint64_t uinow = GetTickCount64();
    PROCESS_AUDIO_MESSAGE_RESULT eresult = AUDIO_MESSAGE_PROCESSED;

    switch (apMsg->QMessage()) {
    case MSG_INIT:
        if (tPlatformInstanceS->Init()) {
            uiStateFlags |= 2;
        } else {
            uiStateFlags |= 4;
            tPlatformInstanceS = &NullAudioPlatform;
            tPlatformInstanceS->Init();
        }
        if (void** psemaphore = static_cast<void**>(apMsg->pData)) ReleaseSemaphore(*psemaphore, 1, 0);
        break;

    case MSG_CACHE:
        ptmpSound = static_cast<BSGameSound*>(apMsg->pData);
        if (ptmpSound) {
            BSGameSound* pcached;
            if ((ptmpSound->uiSoundTypeFlags & 0x80) || (pcached = GetFromCache(ptmpSound->QSourceKey(), ptmpSound->uiSourceID, ptmpSound->uiAlternateID, ptmpSound->uiSoundTypeFlags)) == 0) {
                BSGameSound* ploaded = 0;
                LoadedSoundFinder finder(ptmpSound->QSourceKey(), ploaded);
                SoundMap.ForEach(finder);
                if (ploaded) {
                    pcached = tPlatformInstanceS->CreateSound(NullID);
                    pcached->Copy(ploaded, false);
                    pcached->StateFlags.Clear(0x10);
                } else {
                    ptmpSound->StateFlags.Set(1);
                    if (!TrackPendingIO(ptmpSound)) {
                        if ((bool)((ptmpSound->uiSoundTypeFlags >> 14) & 1)) {
                            ptmpSound->HandleExternalOpen();
                        } else if (InitSettings.bAsyncOpen && (BSSystemFileStreamer::QEnabled() || ptmpSound->ucPriority <= ucAsyncPriorityThreshold)) {
                            ptmpSound->StartAsyncOpen();
                        } else if (!pIOManager_2) {
                            eresult = AUDIO_MESSAGE_DEFERRED;
                            DeferMessage(*apMsg);
                        } else {
                            pIOManager_2->AddTask(reinterpret_cast<IOTask*>(new AudioLoadForPlaybackTask(ptmpSound)));
                        }
                    }
                    goto insert;
                }
            }
            OverrideCacheValues(*ptmpSound, *pcached);
            if (ptmpSound->QSourceKey() == pcached->QSourceKey() || !Precache(ptmpSound)) tPlatformInstanceS->DestroySound(ptmpSound);
            pcached->uiSoundID = apMsg->uiID;
            ptmpSound = pcached;
        insert:
            SoundMap.SetAt(ptmpSound->QSoundID(), ptmpSound);
        }
        break;

    case MSG_PREPARED:
        ptmpSound = static_cast<BSGameSound*>(apMsg->pData);
        if (ptmpSound) {
            BSGameSound* pold;
            if (SoundMap.GetAt(apMsg->QSoundID(), pold)) {
                if (!pold->QPrepared()) {
                    eresult = AUDIO_MESSAGE_DEFERRED;
                    DeferMessage(*apMsg);
                } else {
                    SyncManager.AddToFamily(pold->uiSoundID, ptmpSound->uiSoundID);
                    ptmpSound->Copy(pold, true);
                    PostPrepareStuff(*ptmpSound);
                }
                SoundMap.SetAt(ptmpSound->QSoundID(), ptmpSound);
            } else {
                SoundMap.Remove(ptmpSound->QSoundID());
                BSSoundInfo* pinfo = 0;
                StateMapRWLock.LockForWrite();
                SoundStateMap.Remove(ptmpSound->QSoundID(), pinfo);
                StateMapRWLock.UnlockWrite();
                if (pinfo) pFreeSoundInfos->Push(pinfo);
                tPlatformInstanceS->DestroySound(ptmpSound);
            }
        }
        break;

    case MSG_RELEASE_NOW:
    case MSG_RELEASE_FADED:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            if (apMsg->iData == 0 && ptmpSound->QPlaying() && !ptmpSound->QPaused()) {
                ptmpSound->uiSoundTypeFlags |= 0x10;
                if (!SyncManager.HandleStop(*ptmpSound)) ptmpSound->Stop(false);
            } else {
                if (ptmpSound->QPlaying() || ptmpSound->QPaused()) {
                    if (!SyncManager.HandleStop(*ptmpSound)) ptmpSound->Stop(true);
                }
                ptmpSound->SetReleased(true);
                ptmpSound->SetFading(false);
            }
        }
        break;

    case MSG_KILL_ALL:
        SoundMap.ForEach(SoundKiller());
        break;

    case MSG_DESTROY:
        if (BSGameSound* psound = static_cast<BSGameSound*>(apMsg->pData)) tPlatformInstanceS->DestroySound(psound);
        break;

    case MSG_SET_CALLBACK: {
        // Q14: the pointer is tested through a local, and the callback below reads the message again
        void* pdata = apMsg->pData;
        if (pdata) {
            SndCallbackEntry callback;
            callback.pCallback = reinterpret_cast<void (*)(void*, int)>(apMsg->pData);
            callback.pContext = reinterpret_cast<void*>(apMsg->iData);
            if (SoundMap.Contains(apMsg->QSoundID())) {
                CallBackMap.SetAt(apMsg->QSoundID(), callback);
            } else if (callback.pCallback) {
                callback.pCallback(callback.pContext, 0);
            }
        }
        break;
    }

    case MSG_FOLLOW: {
        HandleRegisterMovingSound(apMsg->uiID, apMsg->spData);
        apMsg->SetSPData(NiPointer<NiAVObject>());
        break;
    }

    case MSG_UNFOLLOW:
        HandleUnRegisterMovingSound(apMsg->uiID);
        break;

    case MSG_REPLACE_FOLLOWED:
        if (apMsg->pData) {
            NiPointer<NiAVObject> spnewTarget;
            spnewTarget = apMsg->spData;
            NiAVObject* poldTarget = static_cast<NiAVObject*>(apMsg->pData);
            MovingRefrMap.ForEach([this, &spnewTarget, &poldTarget](const uint32_t& aruiID, const NiPointer<NiAVObject>& aspTarget) -> BSContainer::ForEachResult {
                if (poldTarget == aspTarget) HandleRegisterMovingSound(aruiID, spnewTarget);
                return BSContainer::CONTINUE;
            });
        }
        break;

    case MSG_SET_LOOPING:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            ptmpSound->SetLooping(apMsg->iData != 0);
            ptmpSound->UpdateLooping();
        }
        break;

    case MSG_SEEK:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) DoApplySeek(*ptmpSound, static_cast<uint32_t>(apMsg->iData));
        break;

    case MSG_PLAY: {
        BSGameSound* psound;
        if (SoundMap.GetAt(apMsg->QSoundID(), psound)) {
            if (apMsg->iData == 0 && psound->pOutputModel && psound->pOutputModel->DoGetUseSoSDelay() && psound->QHasPosition()) {
                NiPoint3 pos;
                psound->GetEmitterPosition(pos);
                pos -= *BSAudio_GetListenerPosition(tPlatformInstanceS);
                apMsg->uiMessage = MSG_PLAY_AT;
                apMsg->iData = static_cast<int64_t>(pos.Length() * fInvSpeedInUnitsPerMS) + uinow;
                DeferMessage(*apMsg);
                eresult = AUDIO_MESSAGE_DEFERRED;
            } else if (psound->QPrepared()) {
                psound->ClearWaiting();
                DoStartPlayback(*psound);
            } else {
                QueueForLater(*psound, *apMsg, eresult);
            }
        }
        break;
    }

    case MSG_PAUSE:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            if (!SyncManager.HandlePauseUnpause(*ptmpSound, true, false)) ptmpSound->Pause(false);
        }
        break;

    case MSG_UNPAUSE:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            if (!SyncManager.HandlePauseUnpause(*ptmpSound, false, false)) ptmpSound->UnPause(false);
        }
        break;

    case MSG_STOP:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            if (!SyncManager.HandleStop(*ptmpSound)) ptmpSound->Stop(false);
        }
        break;

    case MSG_PLAY_AT:
        if (static_cast<uint64_t>(apMsg->iData) <= uinow) {
            if (SoundMap.Contains(apMsg->QSoundID())) {
                apMsg->uiMessage = MSG_PLAY;
                eresult = ProcessMessage(apMsg);
            }
        } else {
            DeferMessage(*apMsg);
            eresult = AUDIO_MESSAGE_DEFERRED;
        }
        break;

    case MSG_FADE: {
        BSGameSound* psound;
        if (SoundMap.GetAt(apMsg->QSoundID(), psound)) {
            if (psound->QPrepared()) {
                FadeMessageInterface fadeMsg(apMsg);
                if (fadeMsg.pMsg->pData == 0) {
                    fadeMsg.Start(*psound, uinow);
                    psound->SetFading(true);
                }
                if (uinow >= reinterpret_cast<uint64_t>(fadeMsg.pMsg->pData)) {
                    psound->usSystemAttenuation = fadeMsg.pMsg->curve[1];
                    psound->SetVolume(psound->fCurrentVolume);
                    psound->SetFading(false);
                    int inextMsg = fadeMsg.pMsg->curve[2];
                    if (inextMsg > 0) {
                        *apMsg = NullMessageC;
                        apMsg->uiID = psound->uiSoundID;
                        apMsg->uiMessage = inextMsg;
                        if (inextMsg == MSG_RELEASE_NOW) apMsg->iData = 1;
                        eresult = ProcessMessage(apMsg);
                    }
                } else {
                    uint16_t usatten = fadeMsg.GetAttenuationAt(uinow);
                    // Q14: the attenuation is read and written through a reference
                    uint16_t& ruscurrent = psound->usSystemAttenuation;
                    if (usatten != ruscurrent) {
                        ruscurrent = usatten;
                        psound->SetVolume(psound->fCurrentVolume);
                    }
                    eresult = AUDIO_MESSAGE_DEFERRED;
                }
                psound->SetVolume(psound->fCurrentVolume);
                if (eresult == AUDIO_MESSAGE_DEFERRED) DeferMessage(*apMsg);
            } else {
                eresult = AUDIO_MESSAGE_DEFERRED;
                DeferMessage(*apMsg);
            }
        }
        break;
    }

    case MSG_REFRESH_VOLUMES:
        SoundMap.ForEach([](const uint32_t&, BSGameSound* const& apSound) -> BSContainer::ForEachResult {
            apSound->SetVolume(apSound->fCurrentVolume);
            return BSContainer::CONTINUE;
        });
        break;

    case MSG_SET_VOLUME:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            BSTSmartPointer<VolumeFadeDesc> spdesc;
            VolumeFadeMap.Remove(apMsg->QSoundID(), spdesc);
            float fvolume = apMsg->iData * 0.001f;
            if (!FloatsAreEqual(ptmpSound->fCurrentVolume, fvolume, 0.001f)) ptmpSound->SetVolume(fvolume);
        }
        break;

    case MSG_FADE_VOLUME:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            BSTSmartPointer<VolumeFadeDesc> spdesc;
            float fcurrent = ptmpSound->fCurrentVolume;
            uint16_t ustime = static_cast<uint16_t>(apMsg->iData);
            float msgVector[3];
            msgVector[0] = apMsg->vector3[0];
            msgVector[1] = apMsg->vector3[1];
            msgVector[2] = apMsg->vector3[2];
            uint16_t usfadeIn = static_cast<uint16_t>(msgVector[1]);
            uint16_t usfadeOut = static_cast<uint16_t>(msgVector[2]);
            if (VolumeFadeMap.GetAt(apMsg->QSoundID(), spdesc)) {
                if (usfadeIn > 0) {
                    spdesc->Reset(fcurrent, msgVector[0], ustime, usfadeIn, usfadeOut, spdesc->QLastVolume());
                } else {
                    spdesc->Reset(fcurrent, msgVector[0], ustime, usfadeIn, usfadeOut, -1.0f);
                }
            } else {
                spdesc = new VolumeFadeDesc(fcurrent, msgVector[0], ustime, usfadeIn, usfadeOut, -1.0f);
                VolumeFadeMap.SetAt(apMsg->QSoundID(), spdesc);
            }
        }
        break;

    case MSG_SET_FREQUENCY:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) ptmpSound->SetFrequency(apMsg->iData * 0.001f);
        break;

    case MSG_SET_FREQUENCY_VARIANCE:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) ptmpSound->ucFreqVariance = static_cast<uint8_t>(apMsg->iData);
        break;

    case MSG_MUTE:
    case MSG_UNMUTE:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            ptmpSound->usSystemAttenuation = apMsg->uiMessage == MSG_MUTE ? 4000 : 0;
            ptmpSound->SetVolume(ptmpSound->fCurrentVolume);
        }
        break;

    case MSG_RELEASE:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) ptmpSound->StateFlags.Set(0x8000);
        break;

    case MSG_SET_POSITION: {
        BSGameSound* psound;
        if (SoundMap.GetAt(apMsg->QSoundID(), psound)) {
            NiPoint3 pos(apMsg->GetVector3());
            // Q14: a second name for the sound, with no meaning of its own
            BSGameSound*& rpsound = psound;
            if (rpsound->QPrepared()) {
                rpsound->SetEmitterPosition(pos);
            } else {
                QueueForLater(*rpsound, *apMsg, eresult);
            }
        }
        break;
    }

    case MSG_SET_BEAM_END:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) ptmpSound->SetBeamEnd(apMsg->GetVector3());
        break;

    case MSG_SET_ATTENUATION:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            ptmpSound->SetStaticAttenuation(static_cast<uint16_t>(apMsg->iData));
        }
        break;

    case MSG_STOP_FOLLOWERS:
        HandleStopMovingSoundOnTarget(apMsg);
        break;

    case MSG_SHUTDOWN:
        if (GetCurrentThreadId() == uiAudioThreadID && pUpdateThread) {
            if (tPlatformInstanceS) {
                uiStateFlags &= ~8;
                ClearCache();
                SoundMap.ForEach(SoundKiller());
                Sleep(100);
                ClearMaps();
                tPlatformInstanceS->Shutdown();
                uiStateFlags &= ~2;
            }
            pUpdateThread->bShutdown = true;
        }
        break;

    case MSG_QUIT:
        pGarbageMessages->Push(apMsg);
        pUpdateThread->Suspend();
        eresult = AUDIO_MESSAGE_STOP;
        break;

    case MSG_LISTENER_POSITION: {
        BSAudioListener* plistener = tPlatformInstanceS->pListener;
        if (plistener) {
            plistener->SetPosition(apMsg->GetVector3());
        }
        break;
    }

    case MSG_LISTENER_FRONT: {
        BSAudioListener* plistener = tPlatformInstanceS->pListener;
        if (plistener) {
            NiPoint3 unitFront(apMsg->GetVector3());
            unitFront.Unitize();
            plistener->SetOrientation(unitFront, plistener->Top);
        }
        break;
    }

    case MSG_LISTENER_TOP: {
        BSAudioListener* plistener = tPlatformInstanceS->pListener;
        if (plistener) {
            NiPoint3 unitTop(apMsg->GetVector3());
            unitTop.Unitize();
            plistener->SetOrientation(plistener->Front, unitTop);
        }
        break;
    }

    case MSG_SET_PRIORITY:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) ptmpSound->ucPriority = static_cast<uint8_t>(apMsg->iData);
        break;

    case MSG_INVALIDATE_SOURCE: {
        uint32_t uiID = apMsg->uiID;
        const BSISoundOutputModel* pdescriptor = 0;
        if (AudioCallbacks.pResolveDescriptor && AudioCallbacks.pResolveDescriptor(uiID, pdescriptor)) {
            SourceInvalidator si(pdescriptor, uiID);
            SoundMap.ForEach(si);
        }
        break;
    }

    case MSG_SET_TIME:
        if (uiStateFlags & 1) tPlatformInstanceS->SetTime(static_cast<float>(apMsg->iData));
        break;

    case MSG_SET_CATEGORY:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) {
            BSISoundCategory* pnewCategory = static_cast<BSISoundCategory*>(apMsg->pData);
            BSISoundCategory*& rpcategory = ptmpSound->pCategory;
            if (rpcategory != pnewCategory) {
                if (ptmpSound->QPlaying()) {
                    BSTSmartPointer<CategoryChangeCrossfade> spcrossfade(new CategoryChangeCrossfade(rpcategory, pnewCategory, apMsg->iData));
                    CategoryChangeCrossfadeM.SetAt(ptmpSound->QSoundID(), spcrossfade);
                }
                rpcategory = pnewCategory;
            }
        }
        break;

    case MSG_SET_OUTPUT_MODEL:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) ptmpSound->SetOutputModel(static_cast<const BSISoundOutputModel*>(apMsg->pData));
        break;

    case MSG_SET_EFFECT_CHAIN:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) ptmpSound->SetEffectChain(apMsg->pData);
        break;

    case MSG_CATEGORY_MESSAGE:
        // Q14: the forwarded message is MSG_RELEASE (4), written as a difference
        if (apMsg->uiID - 4 == 0) {
            apMsg->uiMessage = apMsg->uiID;
            BSISoundCategory* pcategory = static_cast<BSISoundCategory*>(apMsg->pData);
            if (pcategory) {
                CategoryMessageForwarder forwarder = { pcategory, this, apMsg };
                BSTScatterTableBase_ForEachImpl_lambda_12d2e65b(&SoundMap.Table, forwarder);
            }
        }
        break;

    case MSG_FADE_CATEGORY: {
        BSISoundCategory* pcategory = static_cast<BSISoundCategory*>(apMsg->pData);
        if (pcategory) {
            // Q14: the key is a copy of the category pointer, with no meaning of its own
            BSISoundCategory* pkey = pcategory;
            BSTSmartPointer<CategoryFadeEntry> spentry;
            BSISoundCategoryUtils::FadeType efadeType = static_cast<BSISoundCategoryUtils::FadeType>(static_cast<uint32_t>(apMsg->vector3[0]));
            uint16_t ustarget = static_cast<uint16_t>(apMsg->uiID);
            uint16_t ustime = static_cast<uint16_t>(apMsg->iData);
            if (!CategoryFadeMap.GetAt(pkey, spentry) || !spentry) {
                spentry = new CategoryFadeEntry();
                CategoryFadeMap.SetAt(pkey, spentry);
            }
            BSTSmartPointer<CategoryFadeDesc> spfadeDesc;
            if (spentry->Fades.GetAt(efadeType, spfadeDesc) && spfadeDesc.get()) {
                spfadeDesc->Reset(ustarget, ustime, efadeType);
            } else {
                uint16_t uscurrent = pcategory->GetCategoryAttenuation(efadeType);
                spfadeDesc = new CategoryFadeDesc(uscurrent, ustarget, ustime, efadeType);
                spentry->Fades.SetAt(efadeType, spfadeDesc);
            }
        }
        break;
    }

    case MSG_CLONE:
        if (SoundMap.GetAt(apMsg->QSoundID(), ptmpSound)) {
            uint32_t uisrcID = ptmpSound->uiSoundID;
            uint32_t uidestID = static_cast<uint32_t>(apMsg->iData);
            BSGameSound* pclone;
            if (SoundMap.GetAt(uidestID, pclone)) {
                if (!ptmpSound->QPrepared() || !pclone->QPrepared()) {
                    eresult = AUDIO_MESSAGE_DEFERRED;
                    DeferMessage(*apMsg);
                    break;
                }
                pclone->SetLooping(ptmpSound->QLooping());
                if (ptmpSound->QHasPosition()) {
                    NiPoint3 pos;
                    ptmpSound->GetEmitterPosition(pos);
                    pclone->SetEmitterPosition(pos);
                }
                if (ptmpSound->QHasBeamEnd()) pclone->SetBeamEnd(ptmpSound->vBeamEnd);
                NiPointer<NiAVObject> spfollowNode;
                // Q14: this one lookup hashes the key itself and enters the table one level lower than the other lookups
                if (MovingRefrMap.Table.GetAtHashed(BSCRC32::CRC(uisrcID), uisrcID, spfollowNode)) HandleRegisterMovingSound(uidestID, spfollowNode);
                if (!pclone->pCategory) pclone->pCategory = ptmpSound->pCategory;
                SndCallbackEntry callback = { 0, 0 };
                if (CallBackMap.GetAt(uisrcID, callback)) {
                    CallBackMap.Remove(uisrcID);
                    CallBackMap.SetAt(uidestID, callback);
                }
                if (ptmpSound->QPlaying()) {
                    DoStartPlayback(*pclone);
                    pclone->SeekForClone(*ptmpSound);
                }
            }
        } else if (SoundMap.GetAt(static_cast<uint32_t>(apMsg->iData), ptmpSound)) {
            Release(ptmpSound->uiSoundID, true);
        }
        break;

    case MSG_SET_REVERB:
        if (!DropOrDeferMessage(*apMsg, ptmpSound, eresult)) ptmpSound->SetReverbIndex(apMsg->iData);
        break;

    case MSG_OUTPUT_MODEL_FREQUENCY: {
        const BSISoundOutputModel* pmodel = static_cast<const BSISoundOutputModel*>(apMsg->pData);
        float fmult = apMsg->vector3[0];
        OPMFrequencyOverrideMap.SetAt(pmodel, fmult);
        OutputModelFrequencyApplier applier = { pmodel };
        BSTScatterTableBase_ForEachImpl_lambda_a8668243(&SoundMap.Table, applier);
        break;
    }

    case MSG_OVERRIDE_LOCATION: {
        const NiAVObject* pobj = static_cast<const NiAVObject*>(apMsg->pData);
        NiPoint3 overrideLoc(apMsg->GetVector3());
        LocationOverrideMap.SetAt(pobj, overrideLoc);
        break;
    }

    case MSG_CLEAR_LOCATION: {
        const NiAVObject* pobj = static_cast<const NiAVObject*>(apMsg->pData);
        LocationOverrideMap.Remove(pobj);
        break;
    }
    }
    return eresult;
}
