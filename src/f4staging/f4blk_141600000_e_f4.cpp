// src/f4staging/f4blk_141600000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"

// @f4 0x14160e050
namespace f4m_14160e050 {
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

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    unsigned __int64 m_uiAbsoluteCurrentPos;
};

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

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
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

extern const uint32_t DAT_14382b06c;   // deadbeef (table end marker)
extern const uint32_t DAT_14382b070;   // deadbeef (table end marker)
extern const uint32_t DAT_14382b074;   // deadbeef (table end marker)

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

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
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

extern BSTGlobalEvent* DAT_1458cec18;   // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* DAT_1458cec78;     // EventSource<AnimationDataSetupEvent>::pinstanceS
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* DAT_1458cec80;   // EventSource<AnimationDataCleanupEvent>::pinstanceS
extern char DAT_1458cec90[];   // EventSource<AnimationDataSetupEvent> cBuffer
extern char DAT_1458ced00[];   // EventSource<AnimationDataCleanupEvent> cBuffer
extern BSFixedString DAT_145b02cd8;   // SingleAnimationFilenameSC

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

extern AnimationClipDataSingleton* DAT_1458d0770;   // AnimationClipDataSingleton::pinstanceS

template <>
inline BSTSingletonSDM<AnimationClipDataSingleton, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM()
{
    DAT_1458d0770 = static_cast<AnimationClipDataSingleton*>(this);
}

// src: PC_PDB_2019 0x14160e050
AnimationClipDataSingleton::AnimationClipDataSingleton()
    : mClipGeneratorData(&DAT_14382b06c), mAnimationOffsetData(&DAT_14382b070), mSubgraphData(&DAT_14382b074)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ClipDataSingletonLock);

    {
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spsingleFileStream;
        BSResource::ID id(DAT_145b02cd8.QString());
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

    BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* pSetupSource = DAT_1458cec78;
    if (!pSetupSource)
    {
        pSetupSource = new (DAT_1458cec90) BSTGlobalEvent::EventSource<AnimationDataSetupEvent>(&DAT_1458cec18->killSDMEventSource);
        DAT_1458cec78 = pSetupSource;
    }
    pSetupSource->source.RegisterSink(static_cast<BSTEventSink<AnimationDataSetupEvent>*>(this));

    BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* pCleanupSource = DAT_1458cec80;
    if (!pCleanupSource)
    {
        pCleanupSource = new (DAT_1458ced00) BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>(&DAT_1458cec18->killSDMEventSource);
        DAT_1458cec80 = pCleanupSource;
    }
    pCleanupSource->source.RegisterSink(static_cast<BSTEventSink<AnimationDataCleanupEvent>*>(this));
}
}   // namespace f4m_14160e050

// @f4 0x14160e690
namespace f4m_14160e690 {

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

struct SubgraphClipData;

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

extern uint8_t* DAT_1438ccfd0;

extern "C"
{
    void* FUN_1414aeba0();
    void FUN_141613830(void* apEntryDB, uint32_t auiDirHash, const ClipDataDirectoryFunctor& arFunctor);
    void FUN_1414aeb40(SubgraphArena* apArena);
    void FUN_1414af0b0(SubgraphArena* apArena);
    bool FUN_141614460(SubgraphMap* apMap, void* apTable, uint32_t auiHash,
                       const SubgraphIdentifier& arKey, SubgraphClipData* const& apValue,
                       uint8_t* apFunctor);
    void FUN_141619a90(SubgraphMap* apMap);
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
        FUN_1414af0b0(this);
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
        while (!FUN_141614460(this, Entries(), uiHash, arKey, apValue, &noOpFunctor))
        {
            FUN_141619a90(this);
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
        FUN_141613830(DAT_1438ccfd0 + 0x100,
                      BSResource::ID("Meshes\\AnimTextData\\ClipGeneratorData\\").uiDir,
                      ClipDataDirectoryFunctor(FUN_1414aeba0(), this));
    }

    SubgraphArena animationOffsetSubgraphsWithFileA;
    FUN_1414aeb40(&animationOffsetSubgraphsWithFileA);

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
}   // namespace f4m_14160e690

// @f4 0x14160ed40
namespace f4m_14160ed40 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    long iLock;
};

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

class SubgraphClipData;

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
bool AnimationClipDataSingleton::ContainsSubgraphAndOffsetData(const SubgraphIdentifier& arIdentifier)
{
    BSAutoReadLock kAutoLock(&kLock);
    SubgraphClipData* pClipData;
    return kSubgraphClipData.GetAt(arIdentifier, pClipData) && pClipData;
}
}   // namespace f4m_14160ed40
