// Functions of bsanimation/AnimationClipDataSingleton in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <utility>
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/NiQuaternion.h"
#include "shared/NiBinaryStream.h"
#include "BSTSingletonSDM.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "BSTEventSink.h"
#include "BSTArray_inst.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "types/SubgraphClipData.h"
#include "types/BoundAnimationData.h"

// @f4 0x14160e050  bsanimation/AnimationClipDataSingleton.cpp:187
namespace ns_AnimationClipDataSingleton_ctor {
struct _FILETIME
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

struct SubgraphIdentifier
{
    SubgraphIdentifier(unsigned __int64 aulIdentifier);
    unsigned __int64 ulIdentifier;
};

namespace BSResource
{
    // Layout: base FileID (uiFile, uiExt; names are guesses) plus uiDir (pdb).
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        ID(const char* apPath);
        unsigned int uiDir;
    };

    enum ErrorCode
    {
        kErrorNone = 0   // name is a guess
    };

    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual void UnknownVirtual08() = 0;   // slot not named by the map
        virtual void UnknownVirtual10() = 0;  // slot not named by the map

        // Game copy: 0x14002e780.
        void Close()
        {
            long lOld;
            do
            {
                lOld = flags;
            } while (_InterlockedCompareExchange(&flags, lOld & ~0xE, lOld) != lOld);
            UnknownVirtual10();
        }

        void DecRef()
        {
            long observed = flags;
            long previous, next;
            do {
                previous = observed;
                next = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, next, previous);
            } while (observed != previous);
            if ((next & 0xfffff000) == 0)
                delete this;
        }

        uint32_t uiTotalSize;   // name is a guess
        long flags;
    };

    class Stream : public StreamBase {};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    ErrorCode GetStream(const ID& arID, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arStream);
}


class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream,
                             bool abUnknown1, bool abUnknown2);
    virtual ~BSResourceNiBinaryStream();
    unsigned int GetLine(char* apBuffer, unsigned int auiMaxLength, int aiDelimiter);

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

class BSReadWriteLock
{
public:
    BSReadWriteLock();
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;          // name is a guess
    volatile unsigned int uiLockCount;    // name is a guess
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator
{
    uint64_t uiUnknown08;   // meaning unknown
};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_LoadedGraphData;   // deadbeef (table end marker)
extern const uint32_t BSTScatterTableKernel_deadbeef_BoundAnimationData;   // deadbeef (table end marker)
extern const uint32_t BSTScatterTableKernel_deadbeef_SubgraphClipData;   // deadbeef (table end marker)

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    friend class AnimationClipDataSingleton;
protected:
    void ReserveImpl(unsigned int auiCount);
public:
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef typename Table<K, V>::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    BSTHashMapBase(const uint32_t* apTerminator)
    {
        this->uiSize = 0;
        this->uiFree = 0;
        this->uiLastFree = 0;
        this->pTerminator = (typename Traits::table_type::entry_type*)apTerminator;
        this->pTable = 0;
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table> >
{
public:
    BSTHashMap(const uint32_t* apTerminator) : BSTHashMapBase<BSTHashMapTraits<K, V, Table> >(apTerminator) {}
};

// BSTEventSource / global event plumbing (as in the sibling helper constructor 0x1416e8830).
template <class T> class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,   // names are guesses
    BSEventNotifyControl_Stop = 1
};

template <class T>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apSource) = 0;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<T>* apSink);
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM();
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent>
{
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource killSDMEventSource;   // name is a guess

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T> >
    {
    public:
        explicit EventSource(KillSDMEventSource* apKillSource);
        virtual BSEventNotifyControl ProcessEvent(const KillSDMEvent& arEvent, BSTEventSource<KillSDMEvent>* apSource);
        BSTEventSource<T> source;
    };
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
struct LoadedGraphData;
class BoundAnimationData;
struct SubgraphClipData;

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;   // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;     // EventSource<AnimationDataSetupEvent>::pinstanceS
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;   // EventSource<AnimationDataCleanupEvent>::pinstanceS
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent[];   // EventSource<AnimationDataSetupEvent> cBuffer
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent[];   // EventSource<AnimationDataCleanupEvent> cBuffer
extern BSFixedString SingleAnimationFilenameSC;   // SingleAnimationFilenameSC

class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>,
                                   public BSTEventSink<AnimationDataCleanupEvent>,
                                   public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimationClipDataSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEvent, BSTEventSource<AnimationDataSetupEvent>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& arEvent, BSTEventSource<AnimationDataCleanupEvent>* apSource);

private:
    bool ReadClipGeneratorDataHelper(BSResourceNiBinaryStream& arStream, const _FILETIME& arFileTime, bool abUnknown);
    bool ReadSubgraphDataHelper(BSResourceNiBinaryStream& arStream, const SubgraphIdentifier& arIdentifier,
                                const _FILETIME& arFileTime, bool abUnknown1, bool abUnknown2, bool abUnknown3);

protected:
    BSTHashMap<BSFixedString, const LoadedGraphData*, BSTDefaultScatterTable> mClipGeneratorData;
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;
    BSReadWriteLock ClipDataSingletonLock;
};

extern AnimationClipDataSingleton* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;   // AnimationClipDataSingleton::pinstanceS

template <>
inline BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM()
{
    BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton = static_cast<AnimationClipDataSingleton*>(this);
}

// src: PC_PDB_2019 0x14160e050
AnimationClipDataSingleton::AnimationClipDataSingleton()
    : mClipGeneratorData(&BSTScatterTableKernel_deadbeef_LoadedGraphData), mAnimationOffsetData(&BSTScatterTableKernel_deadbeef_BoundAnimationData), mSubgraphData(&BSTScatterTableKernel_deadbeef_SubgraphClipData)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ClipDataSingletonLock);

    {
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spsingleFileStream;
        BSResource::ID id(SingleAnimationFilenameSC.QString());
        if (BSResource::GetStream(id, spsingleFileStream) == BSResource::kErrorNone)
        {
            BSResourceNiBinaryStream dataFile(spsingleFileStream, false, true);
            char readData[1024];   // line buffer; GetLine is passed this size
            _FILETIME emptyFileTime;

            dataFile.GetLine(readData, 1024, '\n');
            BSStringUtilities::Rstrip(readData);
            unsigned int uiClipCount = atoi(readData);
            mClipGeneratorData.ReserveImpl(uiClipCount);
            for (unsigned int i = 0; i < uiClipCount; ++i)
            {
                dataFile.GetLine(readData, 1024, '\n');
                ReadClipGeneratorDataHelper(dataFile, emptyFileTime, true);
            }

            dataFile.GetLine(readData, 1024, '\n');
            BSStringUtilities::Rstrip(readData);
            unsigned int uiSubgraphCount = atoi(readData);
            mSubgraphData.ReserveImpl(uiSubgraphCount);
            for (unsigned int i = 0; i < uiSubgraphCount; ++i)
            {
                dataFile.GetLine(readData, 1024, '\n');
                SubgraphIdentifier subgraphID(_strtoui64(readData, 0, 10));
                ReadSubgraphDataHelper(dataFile, subgraphID, emptyFileTime, true, true, true);
            }

            spsingleFileStream->Close();
        }
    }

    BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* pSetupSource = BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
    if (!pSetupSource)
    {
        pSetupSource = new (BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent) BSTGlobalEvent::EventSource<AnimationDataSetupEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSDMEventSource);
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = pSetupSource;
    }
    pSetupSource->source.RegisterSink(static_cast<BSTEventSink<AnimationDataSetupEvent>*>(this));

    BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* pCleanupSource = BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
    if (!pCleanupSource)
    {
        pCleanupSource = new (BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent) BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSDMEventSource);
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = pCleanupSource;
    }
    pCleanupSource->source.RegisterSink(static_cast<BSTEventSink<AnimationDataCleanupEvent>*>(this));
}
}   // namespace ns_AnimationClipDataSingleton_ctor

// @f4 0x14160e690  bsanimation/AnimationClipDataSingleton.cpp:240
namespace ns_AnimationClipDataSingleton_ProcessEvent_AnimationDataSetupEvent {

enum BSEventNotifyControl
{
    kEventContinue = 0,
    kEventStop = 1
};

struct AnimationDataSetupEvent;
namespace BSCRC32 { void GenerateCRC(unsigned int&, uint64_t, unsigned int); }

struct SubgraphIdentifier
{
    uint64_t uiIdentifier;
};


namespace BSResource {
struct ID
{
    ID(const char* path);
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};
}

struct SubgraphArenaPage
{
    SubgraphIdentifier Items[32];
    SubgraphArenaPage* pNext;
};

struct SubgraphArenaIterator
{
    SubgraphIdentifier* pCur;
    SubgraphArenaPage* pPage;

    SubgraphArenaIterator() {}
    SubgraphArenaIterator(SubgraphIdentifier* apCur, SubgraphArenaPage* apPage)
        : pCur(apCur), pPage(apPage)
    {
    }

};

struct SubgraphArena;
struct SubgraphMap;
struct ClipDataDirectoryFunctor;

extern uint8_t* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

extern "C"
{
    void* AnimationSystemUtils_GetDirectoryFileID();
    void BSResource_EntryDBBase_DirectoryForEachStream_lambda_725dab73(void* apEntryDB, uint32_t auiDirHash, const ClipDataDirectoryFunctor& arFunctor);
    void AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles(SubgraphArena* apArena);
    void BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(SubgraphArena* apArena);
    bool BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor(SubgraphMap* apMap, void* apTable, uint32_t auiHash,
                       const SubgraphIdentifier& arKey, SubgraphClipData* const& apValue,
                       uint8_t* apFunctor);
    void BSTScatterTableBase_Rehash_SubgraphClipData(SubgraphMap* apMap);
}

struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;

    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock)
    {
        pLock->LockForWrite();
    }

    ~BSAutoWriteLock()
    {
        if (pLock != nullptr)
            pLock->UnlockWrite();
    }
};

struct SubgraphArena
{
    SubgraphArenaPage* pHead;
    SubgraphArena* pSelf;
    SubgraphArenaPage* pTail;
    uint64_t uiPageCount;
    SubgraphIdentifier* pEnd;
    SubgraphIdentifier* pBegin;
    uint32_t uiSize;

    SubgraphArena()
        : pHead(nullptr)
        , pSelf(this)
        , pTail(nullptr)
        , uiPageCount(0)
        , pEnd(nullptr)
        , pBegin(nullptr)
        , uiSize(0)
    {
    }

    ~SubgraphArena()
    {
        BSTObjectArena_SubgraphIdentifier_BSTObjectArenaHeapAlloc_32_dtor(this);
    }

    SubgraphArenaIterator end() const
    {
        SubgraphIdentifier* pResult = pEnd;
        if (pTail != nullptr && pEnd >= reinterpret_cast<SubgraphIdentifier*>(&pTail->pNext))
        {
            if (pTail->pNext != nullptr)
                pResult = pTail->pNext->Items;
        }
        return SubgraphArenaIterator(pResult, nullptr);
    }

    SubgraphArenaIterator begin() const
    {
        return (pBegin == pEnd) ? end() : SubgraphArenaIterator(pHead != nullptr ? pBegin : nullptr, pHead);
    }
};

struct SubgraphHashPolicy
{
    uint32_t operator()(const SubgraphIdentifier& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiIdentifier, 0);
        return uiHash;
    }
};

struct SubgraphMap
{
    void* Entries() const { return *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(this) + 0x20); }

    void SetAt(const SubgraphIdentifier& arKey, SubgraphClipData* const& apValue)
    {
        const uint32_t uiHash = SubgraphHashPolicy()(arKey);
        uint8_t noOpFunctor;
        while (!BSTScatterTableKernel_SetAt_SubgraphIdentifier_SubgraphClipData_NoOpPreviousValueFunctor(this, Entries(), uiHash, arKey, apValue, &noOpFunctor))
        {
            BSTScatterTableBase_Rehash_SubgraphClipData(this);
        }
    }
};

struct AnimationClipDataSingleton
{
    // src: PC_PDB_2019 mSubgraphData at 0x78, scatter table at +8.
    SubgraphMap& SubgraphTable() { return *reinterpret_cast<SubgraphMap*>(reinterpret_cast<char*>(this) + 0x80); }
    BSReadWriteLock& ClipDataSingletonLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0xa8); }

    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent& arEvent,
                                       BSTEventSource<AnimationDataSetupEvent>* apSource);
};

struct ClipDataDirectoryFunctor
{
    void* pContext;
    AnimationClipDataSingleton* pSingleton;

    ClipDataDirectoryFunctor(void* apContext, AnimationClipDataSingleton* apSingleton)
        : pContext(apContext), pSingleton(apSingleton)
    {
    }
};

// AnimationClipDataSingleton::ProcessEvent
// src: PC_PDB_2019 0x14160e690
BSEventNotifyControl AnimationClipDataSingleton::ProcessEvent(
    const AnimationDataSetupEvent&,
    BSTEventSource<AnimationDataSetupEvent>*)
{
    BSAutoWriteLock lock(ClipDataSingletonLock());

    {
        BSResource_EntryDBBase_DirectoryForEachStream_lambda_725dab73(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x100,
                      BSResource::ID("Meshes\\AnimTextData\\ClipGeneratorData\\").uiDir,
                      ClipDataDirectoryFunctor(AnimationSystemUtils_GetDirectoryFileID(), this));
    }

    SubgraphArena animationOffsetSubgraphsWithFileA;
    AnimationSystemUtils_RetrieveAnimationOffsetSubgraphsWithFiles(&animationOffsetSubgraphsWithFileA);

    // Q14: split the start iterator into its two components for page traversal.
    SubgraphArenaIterator start = animationOffsetSubgraphsWithFileA.begin();
    SubgraphIdentifier* cursor = start.pCur;
    SubgraphArenaPage* page = start.pPage;
    SubgraphIdentifier* end = animationOffsetSubgraphsWithFileA.end().pCur;
    if (cursor != end)
    {
        SubgraphClipData* pNullData = nullptr;
        SubgraphMap& map = SubgraphTable();
        do
        {
            map.SetAt(*cursor, pNullData);
            ++cursor;
            if (cursor >= page->Items + 32) {
                page = page->pNext;
                if (page) cursor = page->Items;
            }
        } while (cursor != end);
    }

    return kEventContinue;
}
}   // namespace ns_AnimationClipDataSingleton_ProcessEvent_AnimationDataSetupEvent

// @f4 0x14160ea00  bsanimation/AnimationClipDataSingleton.cpp:305
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AnimationClipDataSingleton_GetClipInformation_2 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;
};

struct SubgraphIdentifier
{
    bool operator==(const SubgraphIdentifier& arIdentifier) const { return ulIdentifier == arIdentifier.ulIdentifier; }

    unsigned __int64 ulIdentifier;
};

namespace BSCRC32 { void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aulKey, unsigned int auiStart); }



template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiUnknown08;   // meaning unknown
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue,
                            const typename Traits::key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    bool GetAtImpl(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<const unsigned __int64&>(aKey), 0);   // both key types are one 8-byte value
        const typename Traits::entry_type* pEntry = this->GetAt(pTable, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
struct BSTHashMapTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef typename Table<K, V>::type table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
public:
    bool GetAt(const typename Traits::key_type& aKey, typename Traits::value_type& arValue) const
    {
        return this->GetAtImpl(aKey, arValue);
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table> >
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BoundAnimationData;

// Layout from the offsets this function reads; field names are guesses.
class ClipGeneratorData
{
public:
    BSFixedString animationName;   // 0x00
    unsigned char ucUnknown08[10];   // meaning unknown
    bool bUseClipName;             // 0x12
};

struct LoadedGraphData
{
    BSTHashMap<BSFixedString, const ClipGeneratorData*, BSTDefaultScatterTable> clipGenerators;   // 0x00
};

struct SubgraphClipData
{
    BSFixedString graphName;                                                       // 0x00
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> animationNames;   // 0x08
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> > boundAnimations;   // 0x38
    bool bUnknown50;   // meaning unknown
    bool bBound;       // 0x51
};

struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

class AnimationClipDataSingleton : public BSTEventSink<AnimationDataSetupEvent>,
                                   public BSTEventSink<AnimationDataCleanupEvent>,
                                   public BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    class AnimationClipData
    {
    public:
        const ClipGeneratorData* pClipData;
        const BoundAnimationData* pAnimData;
    };

    bool GetClipInformation(const SubgraphIdentifier& arIdentifierC, const BSFixedString& arClipNameC,
                            const BSFixedString& arAnimationNameC, AnimationClipData& arAnimClipData) const;

private:
    bool AddBoundAnimationDataHelper(BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& arData) const;

    BSTHashMap<BSFixedString, const LoadedGraphData*, BSTDefaultScatterTable> mClipGeneratorData;
    BSTHashMap<BSFixedString, BoundAnimationData*, BSTDefaultScatterTable> mAnimationOffsetData;
    BSTHashMap<SubgraphIdentifier, SubgraphClipData*, BSTDefaultScatterTable> mSubgraphData;
    mutable BSReadWriteLock ClipDataSingletonLock;
};

// src: PC_PDB_2019 0x14160ea00
bool AnimationClipDataSingleton::GetClipInformation(const SubgraphIdentifier& arIdentifierC,
    const BSFixedString& arClipNameC, const BSFixedString& arAnimationNameC, AnimationClipData& arAnimClipData) const
{
    SubgraphClipData* pSubgraph = 0;
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ClipDataSingletonLock);
        mSubgraphData.GetAt(arIdentifierC, pSubgraph);
    }

    bool bResult = false;
    if (pSubgraph)
    {
        if (!pSubgraph->bBound)
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ClipDataSingletonLock);
            if (!pSubgraph->bBound)
            {
                for (unsigned int i = 0; i < pSubgraph->boundAnimations.size; ++i)
                    AddBoundAnimationDataHelper(pSubgraph->boundAnimations[i]);
                pSubgraph->bBound = true;
            }
        }

        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ClipDataSingletonLock);
        const LoadedGraphData* pGraphData;
        if (mClipGeneratorData.GetAt(pSubgraph->graphName, pGraphData) && pGraphData)
        {
            const ClipGeneratorData* pClipData;
            if (pGraphData->clipGenerators.GetAt(arClipNameC, pClipData) && pClipData)
            {
                BSFixedString nameToQuery;
                if (!pClipData->bUseClipName)
                    pSubgraph->animationNames.GetAt(pClipData->animationName, nameToQuery);
                else
                    nameToQuery = arAnimationNameC;

                if (nameToQuery.QLength())
                {
                    BoundAnimationData* pAnimData;
                    if (mAnimationOffsetData.GetAt(nameToQuery, pAnimData) && pAnimData)
                    {
                        bResult = true;
                        arAnimClipData.pClipData = pClipData;
                        arAnimClipData.pAnimData = pAnimData;
                    }
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_AnimationClipDataSingleton_GetClipInformation_2
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14160ed40  bsanimation/AnimationClipDataSingleton.cpp:371
namespace ns_AnimationClipDataSingleton_ContainsSubgraphAndOffsetData {

// Holds a read lock for its scope.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (SubgraphIdentifier: the 8-byte identity of a behavior subgraph)
struct SubgraphIdentifier
{
    bool operator==(const SubgraphIdentifier& arOther) const { return uiID == arOther.uiID; }

    unsigned __int64 uiID;   // 0x00
};


// src: PC_PDB_2019 (BSTHashMap<SubgraphIdentifier, SubgraphClipData*>: its capacity at 0x0c, the end marker at 0x18, the entries at 0x28)
class SubgraphClipDataMap
{
public:
    struct Entry
    {
        SubgraphIdentifier kKey;    // 0x00
        SubgraphClipData* pValue;   // 0x08
        Entry* pNext;               // 0x10
    };

    // Copies the key's value out; false when the key has none.
    bool GetAt(const SubgraphIdentifier& arKey, SubgraphClipData*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiID, 0);
        const Entry* pEntry = Find(arKey, uiHash);
        const bool bFound = pEntry != 0;
        if (bFound)
            arpValue = pEntry->pValue;
        return bFound;
    }

private:
    const Entry* Find(const SubgraphIdentifier& arKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
            }
        }
        return pFound;
    }

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    char cData10[0x18 - 0x10];
    Entry* pEndMarker;         // 0x18
    char cData20[0x28 - 0x20];
    Entry* pEntries;           // 0x28
};

// src: PC_PDB_2019 (AnimationClipDataSingleton: the clip data by subgraph at 0x78, the lock at 0xa8)
class AnimationClipDataSingleton
{
public:
    bool ContainsSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifier);

    char cData00[0x78];
    SubgraphClipDataMap kSubgraphClipData;   // 0x78
    BSReadWriteLock kLock;                   // 0xa8
};

// Whether clip data was recorded for the subgraph.
// src: PC_PDB_2019 0x14160ed40
bool AnimationClipDataSingleton::ContainsSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifierC)
{
    BSAutoReadLock kAutoLock(&kLock);
    SubgraphClipData* pClipData;
    return kSubgraphClipData.GetAt(arIdentifierC, pClipData) && pClipData;
}
}   // namespace ns_AnimationClipDataSingleton_ContainsSubgraphAndOffsetData

// @f4 0x14160fa50  bsanimation/AnimationClipDataSingleton.cpp:672
namespace ns_AnimationClipDataSingleton_AddBoundAnimationDataHelper_BSFixedString {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& auiCRC, uint64_t auiData, uint32_t auiSeed);
}


class BSReadLocker {
public:
    explicit BSReadLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSReadLocker()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSWriteLocker {
public:
    explicit BSWriteLocker(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSWriteLocker()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};


template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BoundAnimationData {
public:
    ~BoundAnimationData();

    static BoundAnimationData* Create(const BSFixedString& arAnimationPath, float aDuration,
                                      const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationData,
                                      const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationData,
                                      const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventA, bool abCreatedAtRuntime);

    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static __forceinline void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            delete pPtr;
    }

    const BSTSmartPointer& operator=(T* apObject);
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (arRhs.pPtr != pOld) {
            if (arRhs.pPtr)
                RefManager::Acquire(arRhs.pPtr);
            pPtr = arRhs.pPtr;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    __forceinline Entry* Find(const Key& arKey) const
    {
        uint32_t uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (uint64_t)arKey.pData, 0);
        if (!pTable)
            return 0;
        Entry* pEntry = &pTable[uiCRC & (uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        do {
            if (pEntry->key.pData == arKey.pData)
                return pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return 0;

    }

    char pad00[0xc];
    uint32_t uiSize;
    char pad10[0x8];
    Entry* pSentinel;
    char pad20[0x8];
    Entry* pTable;
};

class AnimationClipDataSingleton {
private:
    bool AddBoundAnimationDataHelper(const BSFixedString& arAnimationPathC, float aDuration,
                                     const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataC,
                                     const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataC,
                                     const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC, bool aCreatedAtRuntimeC,
                                     bool aReplaceOldBindingsC, bool abShouldBoundAnimationsLinkC,
                                     BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& aspStoredBinding);

public:
    char pad00[0x48];
    BSTHashMap<BSFixedString, BoundAnimationData*> mAnimationOffsetData;
    char pad78[0x30];
    BSReadWriteLock ClipDataSingletonLock;
};

// src: PC_PDB_2019
bool AnimationClipDataSingleton::AddBoundAnimationDataHelper(const BSFixedString& arAnimationPathC, float aDuration,
                                                             const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataC,
                                                             const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataC,
                                                             const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC, bool aCreatedAtRuntimeC,
                                                             bool aReplaceOldBindingsC, bool abShouldBoundAnimationsLinkC,
                                                             BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount>& aspStoredBinding)
{
    bool bResult = false;
    if (arAnimationPathC.QLength() != 0) {
        BSTSmartPointer<BoundAnimationData> spExisting;
        {
            BSReadLocker kLocker(&ClipDataSingletonLock);
            BSTScatterTableEntry<BSFixedString, BoundAnimationData*>* pEntry = mAnimationOffsetData.Find(arAnimationPathC);
            BoundAnimationData* pData = 0;
            if (pEntry)
                pData = pEntry->value;
            if (pData) {
                pData->IncRef();
                spExisting.pPtr = pData;
            }

        }

        if (!spExisting.pPtr) {
            if (abShouldBoundAnimationsLinkC) {
                BSWriteLocker kLocker(&ClipDataSingletonLock);
                aspStoredBinding = BoundAnimationData::Create(arAnimationPathC, aDuration, arTranslationDataC, arRotationDataC, arEventAC, true);
            } else {
                aspStoredBinding = BoundAnimationData::Create(arAnimationPathC, aDuration, arTranslationDataC, arRotationDataC, arEventAC, false);
            }
        } else {
            aspStoredBinding = spExisting;
        }

    bResult = aspStoredBinding.pPtr != 0;
    }
    return bResult;

}
}   // namespace ns_AnimationClipDataSingleton_AddBoundAnimationDataHelper_BSFixedString

// @f4 0x1416100f0  bsanimation/AnimationClipDataSingleton.cpp:777
namespace ns_AnimationClipDataSingleton_RemoveAnimationOffsetData {
// src: PC_PDB_2019 (BoundAnimationData, 0x38 bytes; used here through pointers only)

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 aData, unsigned int auiSeed);
}


// Holds a write lock for the life of the object.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};


// The conditional remove of this map's table (PC_PDB_2019: BSTScatterTableKernel<...>::ConditionalRemoveAt with the
// AlwaysMatchExtractValueFunctor), under the name the symbol map binds; the functor's first member points at the
// place for the removed value.
bool ScatterTable_Remove(ScatterTable* apTable, ScatterTableEntry* apEntries, unsigned int auiHash, const BSFixedString* apKey, unsigned __int64** apFunctor);

// One slot of a scatter table; a free slot has no next entry.
template <class TKey, class TValue>
struct BSTScatterTableEntry
{
    TKey Key;                      // 0x00
    TValue Value;                  // 0x08
    BSTScatterTableEntry* pNext;   // 0x10
};

// Hash of a key: the CRC of the string pool entry's address.
template <class TKey>
struct BSTScatterKeyHash
{
    unsigned int operator()(const TKey& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiCRC;
    }
};

template <class TKey, class TValue>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<TKey, TValue> entry_type;

    // Hands the removed entry's value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(TValue* apValue) : pValue(apValue) {}

        TValue* pValue;          // 0x00
        void* pUnknown08;        // 0x08: the game keeps 16 bytes for the functor; this half is not written here
    };

    // The entry of a key, or null; chains end at the table's sentinel.
    __forceinline entry_type* find(const TKey& arKey) const
    {
        unsigned int uiHash = BSTScatterKeyHash<TKey>()(arKey);
        entry_type* pTable = pEntries;
        entry_type* pFound = 0;
        if (pTable)
        {
            entry_type* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key.pData == arKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEnd);
            }
        }
        return pFound;
    }

    // Copies the value of a key into arValue; false when the key is absent.
    __forceinline bool GetAt(const TKey& arKey, TValue& arValue) const
    {
        entry_type* pEntry = find(arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    // Removes the key and hands back its value; false when it is not there.
    bool GetAndRemove(const TKey& arKey, TValue& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        return ScatterTable_Remove(reinterpret_cast<ScatterTable*>(&uiPad08), reinterpret_cast<ScatterTableEntry*>(pEntries), uiHash, &arKey, reinterpret_cast<unsigned __int64**>(&kFunctor));
    }

    unsigned __int64 pad00;        // 0x00
    unsigned int uiPad08;          // 0x08
    unsigned int uiSize;           // 0x0c
    unsigned int uiFree;           // 0x10
    unsigned int uiGood;           // 0x14
    const entry_type* pEnd;        // 0x18
    unsigned __int64 pad20;        // 0x20
    entry_type* pEntries;          // 0x28
};

// src: PC_PDB_2019 (AnimationClipDataSingleton, 0xb0 bytes)
class AnimationClipDataSingleton
{
private:
    void RemoveAnimationOffsetData(const BSFixedString& arAnimationFilepathC, const BoundAnimationData* apBoundDataC);

public:
    char unknown_0000[0x18];                                              // the two event sinks and the singleton base
    char mClipGeneratorData[0x30];                                        // 0x18: BSTHashMap<BSFixedString, const LoadedGraphData*>
    BSTHashMap<BSFixedString, BoundAnimationData*> mAnimationOffsetData;  // 0x48
    char mSubgraphData[0x30];                                             // 0x78: BSTHashMap<SubgraphIdentifier, SubgraphClipData*>
    BSReadWriteLock ClipDataSingletonLock;                                // 0xa8
};

// Forgets the offset data registered for an animation file, but only when the registered data is this very object.
// src: PC_PDB_2019 0x1416100f0
void AnimationClipDataSingleton::RemoveAnimationOffsetData(const BSFixedString& arAnimationFilepathC, const BoundAnimationData* apBoundDataC)
{
    BSAutoWriteLock kLocker(ClipDataSingletonLock);
    // Q14: a single pass. The game's frame (the matched data in the last home slot, both parameter home slots left
    // to the saved registers) only comes out when the lookup sits inside a loop; the loop itself leaves no code.
    for (unsigned int uiPass = 0; uiPass < 1; ++uiPass)
    {
        BoundAnimationData* pmatchedBoundData = 0;
        if (mAnimationOffsetData.GetAt(arAnimationFilepathC, pmatchedBoundData) && pmatchedBoundData == apBoundDataC)
            mAnimationOffsetData.GetAndRemove(arAnimationFilepathC, pmatchedBoundData);
    }
}
}   // namespace ns_AnimationClipDataSingleton_RemoveAnimationOffsetData

// @f4 0x1416101f0  bsanimation/AnimationClipDataSingleton.cpp:794
namespace ns_ClipGeneratorData_Create {
class MemoryManager {
protected:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

public:
  static __forceinline MemoryManager *GetSingleton();
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
__forceinline MemoryManager *MemoryManager::GetSingleton() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return (MemoryManager *)MemoryManager_Instance_cbuffer;
}

class BSFixedString {
public:
  BSFixedString();
  BSFixedString(const BSFixedString &aRhs);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &aRhs);
  const char *pData;
};

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
  BSTTuple() {}
  BSTTuple(const T1 &a1, const T2 &a2) : first(a1), second(a2) {}
  BSTTuple &operator=(const BSTTuple &aRhs) {
    if (&aRhs != this) {
      first = aRhs.first;
      second = aRhs.second;
    }
    return *this;
  }
};

template <class K, class V> class BSTScrapHashMap {
public:
  struct Entry {
    BSTTuple<K, V> value;
    Entry *pNext;
  };
  class const_iterator {
  public:
    const_iterator(Entry *apEntry, Entry *apEnd) : pEntry(apEntry), pEnd(apEnd) {}
    const BSTTuple<K, V> *operator->() const { return &pEntry->value; }
    const BSTTuple<K, V> &operator*() const { return pEntry->value; }
    bool operator!=(const const_iterator &aRhs) const { return pEntry != aRhs.pEntry; }
    const_iterator &operator++() {
      do
        ++pEntry;
      while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    Entry *pEntry;
    Entry *pEnd;
  };
  static bool IsEmpty(const Entry *apCur, const Entry *apEnd) { return apCur < apEnd && apCur->pNext == 0; }
  unsigned int size() const { return uiCapacity - uiFree; }
  const_iterator begin() const {
    Entry *pBegin = 0;
    Entry *pLast = 0;
    if (pEntries) {
      pBegin = pEntries;
      pLast = pEntries + uiCapacity;
      while (IsEmpty(pBegin, pLast))
        ++pBegin;
    }
    return const_iterator(pBegin, pLast);
  }
  const_iterator end() const {
    Entry *pLast = pEntries ? pEntries + uiCapacity : 0;
    return const_iterator(pLast, pLast);
  }
  char pad00[0xc];
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  void *pSentinel;
  void *pScrapHeap;
  Entry *pEntries;
};

struct ClipEvent {
  BSFixedString Name;
  float Time;
  bool Flag;
  ClipEvent(const BSFixedString &arName, const BSTTuple<float, bool> &arInfo)
      : Name(arName), Time(arInfo.first), Flag(arInfo.second) {}
};

class ClipGeneratorData {
public:
  BSFixedString BoundAnimationName;
  float Speed;
  float CropStartTime;
  unsigned char EventCount;
  bool Mirrored;
  bool Dynamic;
  ClipEvent *GetEvents() { return reinterpret_cast<ClipEvent *>(this + 1); }
  static ClipGeneratorData *
  Create(const BSFixedString &arBoundAnimationName,
         const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > &arEvents, float aSpeed,
         float aCropStart, bool aMirrored, bool aDynamic);
};

// src: PC_PDB_2019 0x1416101f0
ClipGeneratorData *ClipGeneratorData::Create(
    const BSFixedString &arBoundAnimationName,
    const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > &arEvents, float aSpeed,
    float aCropStart, bool aMirrored, bool aDynamic) {
  unsigned int uiCount = arEvents.size();
  unsigned int uiSize = sizeof(ClipGeneratorData) + uiCount * sizeof(ClipEvent);
  void *pMem = MemoryManager::GetSingleton()->Allocate(uiSize, 0, false);
  ClipGeneratorData *pResult = 0;
  if (pMem) {
    ClipGeneratorData *pData = static_cast<ClipGeneratorData *>(pMem);
    new (&pData->BoundAnimationName) BSFixedString();
    pData->Speed = aSpeed;
    pData->CropStartTime = aCropStart;
    pData->BoundAnimationName = arBoundAnimationName;
    pData->EventCount = static_cast<unsigned char>(uiCount);
    pData->Mirrored = aMirrored;
    pData->Dynamic = aDynamic;
    ClipEvent *pEvent = pData->GetEvents();
    BSFixedString eventName;
    BSTTuple<float, bool> eventInfo(3.402823466e+38f, false);
    for (BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >::const_iterator iter =
             arEvents.begin(), iterEnd = arEvents.end();
         iter != iterEnd; ++iter, ++pEvent) {
      if (&*iter) {
        eventName = iter->first;
        eventInfo = iter->second;
      }
      new (pEvent) ClipEvent(eventName, eventInfo);
    }
    pResult = pData;
  }
  return pResult;
}
}   // namespace ns_ClipGeneratorData_Create

// @f4 0x141610410  bsanimation/AnimationClipDataSingleton.cpp:851
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BoundAnimationData_Create {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};


template <class T, class U>
struct BSTTuple {
    T first;
    U second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Range { const T* first; const T* last; };
    Range GetRange() const {
        Range r; r.last = 0; r.first = 0;
        if (size) { r.first = static_cast<const T*>(data); r.last = r.first + size; }
        return r;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BoundAnimationData {
public:
    struct Event {
        Event(const BSFixedString& arName, float afTime)
            : Name(arName), Time(afTime), Flag(0)
        {
        }

        BSFixedString Name;
        float Time;
        bool Flag;
    };

    static BoundAnimationData* Create(
        const BSFixedString& arAnimationFilepathC,
        float aDurationC,
        const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataAC,
        const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataAC,
        const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC,
        bool abShouldBoundAnimationsAddToSingletonC);

private:
    BoundAnimationData(
        const BSFixedString& arAnimationFilepathC,
        float aDurationC,
        const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataAC,
        const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataAC,
        unsigned char aucEventCount,
        bool abShouldBoundAnimationsAddToSingletonC);

    uint8_t pad00[0x38];
};

// src: PC_PDB_2019 0x141610410
BoundAnimationData* BoundAnimationData::Create(
    const BSFixedString& arAnimationFilepathC,
    float aDurationC,
    const BSScrapArray<BSTTuple<float, NiPoint3> >& arTranslationDataAC,
    const BSScrapArray<BSTTuple<float, NiQuaternion> >& arRotationDataAC,
    const BSScrapArray<BSTTuple<float, BSFixedString> >& arEventAC,
    bool abShouldBoundAnimationsAddToSingletonC)
{
    uint32_t uiEventCount = arEventAC.size;
    uint32_t uiAllocSize = uiEventCount * sizeof(Event) + sizeof(BoundAnimationData);
    void* pMem = MemoryManager::Instance().Allocate(uiAllocSize, 0, false);
    BoundAnimationData* pResult = 0;
    if (pMem) {
        pResult = new (pMem) BoundAnimationData(
            arAnimationFilepathC,
            aDurationC,
            arTranslationDataAC,
            arRotationDataAC,
            static_cast<unsigned char>(uiEventCount),
            abShouldBoundAnimationsAddToSingletonC);

        Event* pDest = reinterpret_cast<Event*>(pResult + 1);
        BSScrapArray<BSTTuple<float, BSFixedString> >::Range r = arEventAC.GetRange();
        for (const BSTTuple<float, BSFixedString>* pIt = r.first; pIt != r.last; ++pIt, ++pDest) {
            new (pDest) Event(pIt->second, pIt->first);
        }
    }
    return pResult;
}
}   // namespace ns_BoundAnimationData_Create
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141613830  bsresource/BSResourceEntryDB.h:1029
namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_lambda_725dab73 {
struct Stream
{
    virtual void DeleteThis(uint32_t flags);

    uint32_t uiTotalSize;
    long uiFlags;  // upper 20 bits count references

    void DecRef()
    {
        long oldValue = uiFlags;
        long expected;
        long newValue;
        do {
            expected = oldValue;
            newValue = expected - 0x1000;
            oldValue = _InterlockedCompareExchange(&uiFlags, newValue, expected);
        } while (oldValue != expected);
        if ((newValue & 0xFFFFF000) == 0) {
            DeleteThis(1);
        }
    }
};

struct EntryPtr
{
    Stream* ptr;

    EntryPtr() : ptr(0) {}
    ~EntryPtr()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct FileID
{
    uint32_t uiFile;
    uint32_t uiExt;
};

FileID* BSResource_FileID_ctor_uint(FileID* range, uint32_t begin, uint32_t end);

struct ID
{
    FileID range;
    uint32_t uiDir;

    ID()
    {
        range.uiFile = 0;
        range.uiExt = 0;
        uiDir = 0;
    }

    explicit ID(uint32_t a_type)
    {
        BSResource_FileID_ctor_uint(&range, 0, 0);
        uiDir = a_type;
    }
};

struct QueryData;

struct Query;
Query* BSResource_SDirectory2_GetReader(Query* query);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(QueryData* data);

struct Query
{
    QueryData* data;

    Query() { BSResource_SDirectory2_GetReader(this); }
    ~Query() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(data); }
};


void BSResource_SDirectory2_Goto(QueryData* data, ID* filter);
bool BSResource_SDirectory2_Next_BSTSmartPointer(QueryData* data, ID* key, EntryPtr* entry);
void AnimationClipDataSingleton_lambda_725dab73_operator_call(void* target, ID* key, EntryPtr* entry);

uint32_t BSResource_EntryDBBase_DirectoryForEachStream_lambda_725dab73(void* self, uint32_t auiDirectoryID, void* arFunctor)
{
    ID id;
    EntryPtr spstream;
    Query hr;
    uint32_t none = 1;
    ID filter(auiDirectoryID);
    BSResource_SDirectory2_Goto(hr.data, &filter);

    while (BSResource_SDirectory2_Next_BSTSmartPointer(hr.data, &id, &spstream) && id.uiDir == auiDirectoryID) {
        AnimationClipDataSingleton_lambda_725dab73_operator_call(arFunctor, &id, &spstream);
        none = 0;
    }
    return none;
}
}   // namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_lambda_725dab73

// @f4 0x1416161c0  bsanimation/AnimationClipDataSingleton.cpp:165
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_SubgraphClipData_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// Exchanges two values.
template <class T>
inline void BSSwap(T& arA, T& arB)
{
    T kTemp = arA;
    arA = arB;
    arB = kTemp;
}

extern char BSTScatterTableKernel_deadbeef_BSFixedString_BSTScatterTableHeapAllocator[];   // deadbeef: the shared empty-table sentinel

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;    // 0x00
};

// src: PC_PDB_2019 (BSTScatterTable: the kernel's counts, sentinel and entry block)
class BSTScatterTableKernelData
{
public:
    BSTScatterTableKernelData() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableKernel_deadbeef_BSFixedString_BSTScatterTableHeapAllocator), pEntries(0) {}
    ~BSTScatterTableKernelData();

    // Exchanges the contents with another table.
    void Swap(BSTScatterTableKernelData* apOther)
    {
        BSSwap(apOther->uiCapacity, uiCapacity);
        BSSwap(apOther->uiFree, uiFree);
        BSSwap(apOther->uiGood, uiGood);
        BSSwap(apOther->pSentinel, pSentinel);
        BSSwap(apOther->pEntries, pEntries);
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    void* pSentinel;            // 0x10
    unsigned __int64 uiPad18;   // 0x18: the allocator
    void* pEntries;             // 0x20
};

// The 8 bytes before a hash map's scatter table (BSTHashMapBase<BSTHashMapTraits<K, V, Table> >).
// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>, 48 bytes)
class BSTHashMapBase
{
public:
    unsigned __int64 uiPad00;   // 0x00
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase, public BSTScatterTableKernelData
{
};

template <class K, class V> struct BSTDefaultScatterTable;

template <class T, class RefCount> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Exchanges the contents with another array.
    void Swap(BSTArray& arOther)
    {
        BSSwap(arOther.size, size);
        BSSwap(arOther.capacity, this->capacity);
        BSSwap(arOther.data, this->data);
    }
};

// src: PC_PDB_2019 (SubgraphClipData, 88 bytes)
class SubgraphClipData
{
public:
    SubgraphClipData(const BSFixedString& arRootBehaviorC, BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& rmAnimationToAnimationFilepath,
        BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> >& aspBoundAnimHolder, bool abShouldBePermanent,
        bool abBindingsAddedToSingletonC);

    BSFixedString RootBehaviorName;                                                                         // 0x00
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable> mAnimationToAnimationFilepath;         // 0x08
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> > spBoundAnimHolderA;    // 0x38
    bool bPermanent;                                                                                        // 0x50
    bool bBindingsAddedToSingleton;                                                                         // 0x51
};

// Names the root behavior and takes over the animation file map and the bound animations.
// src: PC_PDB_2019 0x1416161c0
SubgraphClipData::SubgraphClipData(const BSFixedString& arRootBehaviorC,
    BSTHashMap<BSFixedString, BSFixedString, BSTDefaultScatterTable>& rmAnimationToAnimationFilepath,
    BSTArray<BSTSmartPointer<BoundAnimationData, BSTSmartPointerIntrusiveRefCount> >& aspBoundAnimHolder, bool abShouldBePermanent,
    bool abBindingsAddedToSingletonC)
    : RootBehaviorName(arRootBehaviorC), bPermanent(abShouldBePermanent), bBindingsAddedToSingleton(abBindingsAddedToSingletonC)
{
    mAnimationToAnimationFilepath.Swap(&rmAnimationToAnimationFilepath);
    spBoundAnimHolderA.Swap(aspBoundAnimHolder);
}
}   // namespace ns_SubgraphClipData_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141616cf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AnimBoundDataTemp_dtor {
// src: PC_PDB_2019 0x141616cf0
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
	class Entry;
}

// The engine's interned string handle (the kit header does not declare its destructor yet).  src: PC_PDB_2019 (layout)
class BSFixedString
{
public:
	~BSFixedString();

	BSStringPool::Entry* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		T* pData = static_cast<T*>(Allocator::QBuffer());
		if (pData)
		{
			DestructItems(pData, size);
			Allocator::Deallocate();
			size = 0;
		}
	}

private:
	static void DestructItems(T* apData, unsigned int auiCount)
	{
		for (unsigned int i = 0; i < auiCount; ++i)
			apData[i].~T();
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace
{
	// Element types: only the size and the string at +8 of the third are known.
	struct AnimBoundEntryA
	{
		uint64_t uiUnknown00;   // meaning unknown
	};

	struct AnimBoundEntryB
	{
		uint64_t uiUnknown00;   // meaning unknown
	};

	struct AnimBoundEntryC
	{
		uint64_t uiUnknown00;   // meaning unknown
		BSFixedString strName;  // guess: name from type
	};

	struct AnimBoundDataTemp
	{
		~AnimBoundDataTemp();

		BSFixedString strName;                       // 00
		uint64_t uiUnknown08;                        // 08 meaning unknown
		BSScrapArray<AnimBoundEntryA> kArrayA;       // 10
		BSScrapArray<AnimBoundEntryB> kArrayB;       // 30
		BSScrapArray<AnimBoundEntryC> kArrayC;       // 50
	};

	// src: PC_PDB_2019 0x141616cf0
	AnimBoundDataTemp::~AnimBoundDataTemp()
	{
	}
}

void AnimBoundDataTemp_dtor_ref(AnimBoundDataTemp* p) { p->~AnimBoundDataTemp(); }
}   // namespace ns_AnimBoundDataTemp_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1416182e0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_LoadedGraphData {
// Placement-constructs a named entry: a BSFixedString name, a copied 8-byte value and an owner pointer.

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& a_rhs);

    const char* data;
};

struct NamedEntry
{
    NamedEntry(void* a_owner, const BSFixedString& a_name, const uint64_t& a_value) :
        name(a_name),
        value(a_value),
        owner(a_owner)
    {
    }

    BSFixedString name;
    uint64_t value;
    void* owner;
};

void BSTScatterTableKernel_ConstructEntry_LoadedGraphData(void* apEntry, void* apNext, const BSFixedString& aKey, const uint64_t& aValue)
{
    new (apEntry) NamedEntry(apNext, aKey, aValue);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_LoadedGraphData
