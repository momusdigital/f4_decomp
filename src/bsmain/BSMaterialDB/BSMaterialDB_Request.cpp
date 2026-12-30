#include "f4_common.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include <string.h>
#include "BSFixedString.h"
#include "types/BSShaderData.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // Windows API
extern char BSResource_REntryCache_deadbeef_BSShaderData[];   // the cache's empty-slot marker object

// Layouts: PC_PDB_2019 class facts (credit mathisto), names and offsets as the PDB gives them.

namespace BSStringPool { class Entry; }


template <class T>
class BSTAtomicValue {
public:
    T Value;   // 0x0
};

namespace BSResource {
    class Location;
    // src: map (exe symbol names)
    struct DAP {
        static void* Allocate(unsigned int auiSize);   // parameter name src: reasoned
        static void Deallocate(void* apMemory);   // parameter name src: reasoned
    };
    enum ErrorCode {};
    struct Info;

    // src: PC_PDB_2019 BSResource::StreamBase (size 0x10, vtable pointer at 0x0)
    class StreamBase {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;   // src: reasoned (pure slot 1, pure in the exe vftable; name a guess)
        virtual void DoClose() = 0;       // src: reasoned (pure slot 2, pure in the exe vftable; name a guess)
        virtual unsigned __int64 DoGetKey() const;   // src: map (exe vftable slot 3)
        virtual ErrorCode DoGetInfo(Info& arInfo);   // src: map (exe vftable slot 4)
        unsigned int uiTotalSize;   // 0x08
        unsigned int uiFlags;       // 0x0c
    };

    class Stream;

    struct FileID {
        unsigned int uiFile;   // 0x0
        unsigned int uiExt;    // 0x4
    };
    struct ID : public FileID {
        unsigned int uiDir;    // 0x8
        ID(const char* apNameText);   // src: map (exe symbol name)
    };
}

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<> class BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount> {
public:
    BSResource::Stream* pObject;   // 0x0  src: reasoned (smart pointer holds the object pointer)
};

namespace BSResource {
    namespace SDirectory2 {
        class Cursor;
        template <class T> struct ReaderHandlePolicy;   // src: reasoned (template policy, as the shared smart pointer form takes)
    }
}

struct TableOwner;
void ClearTables(TableOwner* apOwner);   // src: map (exe symbol name, folded body the reader handle release calls)

template<> class BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> {
public:
    ~BSTSmartPointer() { ClearTables(reinterpret_cast<TableOwner*>(pObject)); }   // src: reasoned (reader release, no null test in the exe); Q14: folded release body takes the cursor as its owner type
    BSResource::SDirectory2::Cursor* pObject;   // 0x0  src: reasoned
};

namespace BSResource {
    namespace SDirectory2 {
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();   // src: map (exe symbol name)
        bool Exists(Cursor& arCursor, const ID& arID);   // src: map (exe symbol name); parameter names src: reasoned
        bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream, ::BSTSmartPointerIntrusiveRefCount>& arStream);   // src: map (exe symbol name); parameter names src: reasoned
    }

    struct EntryBase {
        ID NameID;                                  // 0x00
        BSTAtomicValue<unsigned int> Ctrl;          // 0x0c  PDB: BSTAtomicValue<unsigned int volatile>
        BSTSmartPointer<Stream, ::BSTSmartPointerIntrusiveRefCount> pStream;   // 0x10
    };

    template <class S, class C>
    class Entry : public EntryBase {
    public:
        Entry* pNext;              // 0x18
        S Data;                    // 0x20
        unsigned int UserFlags;    // 0x28
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
        enum RequestAction {};
        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& areAction, unsigned int auiPriority) const;   // src: map (exe symbol name); parameter names src: reasoned
        Location* pRootLocation;           // 0x0
        unsigned int ResourcePriorityBase; // 0x8
        bool bAllowDeadLoadSkipping;       // 0xc
    };

    template <class Traits, class DB>
    struct EntryDBTraits {
        struct CArgs {
            typename Traits::ArgsType UserArgs;   // 0x00
            BSFixedString NameText;               // 0x08
        };
    };

    template <class Traits> class EntryDB;

    template <class E>
    class EntryQueue {
    public:
        void Push(E* apEntry);
        BSNonReentrantSpinLock Lock;   // 0x00
        E* pHead;                      // 0x08
        E** ppTail;                    // 0x10
    };

    template <class E, unsigned int N>
    class EntryBucketQueue {
    public:
        void Push(E* apEntry, unsigned int auiStepDelay) { auiStepDelay += uiStep; Buckets[auiStepDelay % N].Push(apEntry); }
        EntryQueue<E> Buckets[N];      // 0x00
        volatile unsigned int uiStep;  // src: PC_PDB_2019 EntryBucketQueue::uiStep volatile
    };

    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
            unsigned int State;           // 0x08
            PostFlushNotify* pNext;       // 0x10
        };
        virtual ~IEntryDB();
        EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;   // 0x08
    };

    template <class S, class C, class P, unsigned int N>
    struct EntryCacheTraits;

    template <class T>
    class REntryCache;

    template <class S, class C, class P, unsigned int N>
    class __declspec(align(128)) REntryCache<EntryCacheTraits<S, C, P, N> > {
    public:
        BSTAtomicValue<unsigned int> Ctrl;   // PDB: BSTAtomicValue<unsigned int volatile>   // 0x00
        Entry<S, C>** ppTable;                        // 0x08
        unsigned int TableSize;                       // 0x10
        unsigned int TombstoneCount;                  // 0x14
        unsigned int Active;                          // 0x18
        unsigned int MaxActive;                       // 0x1c
        unsigned int Misses;                          // 0x20
        Entry<S, C>* AcquireIfExist(const ID& arID);   // src: PC_PDB_2019 0x141c9f820
        Entry<S, C>** Search(const ID& arID, Entry<S, C>* const apTombstone) const;   // src: map (exe symbol name); parameter names src: reasoned
        Entry<S, C>* Create(const ID& arID);   // src: map (exe symbol name); parameter name src: reasoned
        void RemoveTombstones();   // src: map (exe symbol name)
        static Entry<S, C>* QTombstone() { return reinterpret_cast<Entry<S, C>*>(&BSResource_REntryCache_deadbeef_BSShaderData); }   // src: reasoned (the empty-slot marker); Q14: marker object read by its address
        static void InsertEntry(Entry<S, C>** appTable, unsigned int auiMask, Entry<S, C>* apEntry)   // src: reasoned (open-address insert, step i*5+1)
        {
            unsigned int uiIndex = apEntry->NameID.uiFile & auiMask;
            unsigned int uiTries = auiMask;
            do {
                if (!appTable[uiIndex]) {
                    appTable[uiIndex] = apEntry;
                    uiTries = 1;
                } else {
                    uiIndex = (uiIndex * 5 + 1) & auiMask;
                }
            } while (--uiTries);
        }
        static void SpinWait(unsigned int& aruiSpin)   // src: reasoned (back-off while the table is locked)
        {
            if (aruiSpin < 10000) {
                ++aruiSpin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        // @f4-second-body 0x141c9dde0
        template <class F>
        Entry<S, C>* Acquire(const ID& arID, const F& arInit)   // src: map (exe symbol names, 0x141c9da50 and 0x141c9dde0); parameter names src: reasoned
        {
            Entry<S, C>* pResult = 0;   // src: reasoned
            unsigned int uiSpin = 0;    // src: reasoned
            do {
                unsigned int uiOld = Ctrl.Value & 0x7fffffff;   // src: reasoned (shared lock: count in the low bits, writer in bit 31)
                for (;;) {
                    unsigned int uiSeen = _InterlockedCompareExchange(reinterpret_cast<long*>(&Ctrl.Value), uiOld + 1, uiOld);   // Q14: atomic count step
                    if (uiSeen == uiOld)
                        break;
                    if (static_cast<int>(uiSeen) < 0) {
                        SpinWait(uiSpin);
                        uiSeen = Ctrl.Value;
                    }
                    uiOld = uiSeen & 0x7fffffff;
                }
                Entry<S, C>** ppSlot = Search(arID, QTombstone());   // src: reasoned
                bool bTombstone = false;   // src: reasoned
                if (ppSlot) {
                    Entry<S, C>* pFound = *ppSlot;   // src: reasoned
                    bTombstone = pFound == QTombstone();
                    if (!bTombstone && pFound) {
                        _InterlockedIncrement(reinterpret_cast<long*>(&pFound->Ctrl.Value));   // Q14: atomic count step
                        pResult = pFound;
                        _mm_mfence();
                        _InterlockedDecrement(reinterpret_cast<long*>(&Ctrl.Value));   // Q14: atomic count step
                        continue;
                    }
                    if (Active + 1 < MaxActive) {
                        if (_InterlockedCompareExchange(reinterpret_cast<long*>(&Ctrl.Value), 0x80000000, 1) != 1) {   // Q14: atomic lock upgrade
                            _InterlockedDecrement(reinterpret_cast<long*>(&Ctrl.Value));   // Q14: atomic count step
                            SpinWait(uiSpin);
                            continue;
                        }
                        _mm_mfence();
                        pResult = Create(arID);
                        arInit(*pResult);
                        if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                            RemoveTombstones();
                            InsertEntry(ppTable, TableSize - 1, pResult);
                        } else {
                            *ppSlot = pResult;
                            TombstoneCount -= bTombstone;
                        }
                        ++Active;
                        ++Misses;
                        _InterlockedExchange(reinterpret_cast<long*>(&Ctrl.Value), 0);   // Q14: atomic unlock
                        continue;
                    }
                }
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&Ctrl.Value), 0x80000000, 1) != 1) {   // Q14: atomic lock upgrade
                    _InterlockedDecrement(reinterpret_cast<long*>(&Ctrl.Value));   // Q14: atomic count step
                    SpinWait(uiSpin);
                    continue;
                }
                _mm_mfence();
                unsigned int uiNewSize = TableSize * 2;   // src: reasoned (grow the table)
                Entry<S, C>** ppNewTable = static_cast<Entry<S, C>**>(P::Allocate(uiNewSize * sizeof(Entry<S, C>*)));   // src: reasoned
                memset(ppNewTable, 0, uiNewSize * sizeof(Entry<S, C>*));
                for (unsigned int i = 0; i < TableSize; ++i) {
                    Entry<S, C>* pOld = ppTable[i];   // src: reasoned
                    if (pOld && pOld != QTombstone())
                        InsertEntry(ppNewTable, uiNewSize - 1, pOld);
                }
                pResult = Create(arID);
                arInit(*pResult);
                InsertEntry(ppNewTable, uiNewSize - 1, pResult);
                P::Deallocate(ppTable);
                TableSize = uiNewSize;
                ppTable = ppNewTable;
                TombstoneCount = 0;
                ++Active;
                ++Misses;
                unsigned int uiMax = uiNewSize * 2 / 3;   // src: reasoned (two thirds full)
                MaxActive = uiMax < 16 ? 16 : uiMax;
                _InterlockedExchange(reinterpret_cast<long*>(&Ctrl.Value), 0);   // Q14: atomic unlock
            } while (!pResult);
            return pResult;
        }
    };

    template <class E, class DB>
    class RHandleType;

    template <class H, unsigned int N>
    struct StreamerTraits;

    template <class E, class DB, unsigned int N>
    struct StreamerTraits<RHandleType<E, DB>, N> {
        struct __declspec(align(64)) StreamRequest {
            unsigned __int64 KeyHigh;        // 0x00
            unsigned __int64 KeyLow;         // 0x08
            StreamRequest* pLeft;            // 0x10
            StreamRequest* pRight;           // 0x18
            StreamRequest** ppRoot;          // 0x20
            unsigned __int64 ParentAndBlack; // 0x28
            StreamRequest** ppTableSlot;     // 0x30
            E* pEntry;                       // 0x38
        };
    };
}

namespace BSTLocklessQueue {
    template <class T, unsigned int N, unsigned int F>
    struct PtrMultiProdCons {
        T* QueueA[N];
        __declspec(align(128)) volatile unsigned int uiQueueStart;
        __declspec(align(128)) volatile unsigned int uiQueueFetched;
        __declspec(align(128)) volatile unsigned int uiQueueEnd;
        __declspec(align(128)) volatile unsigned int uiQueueAlloced;
    };

    template <class Q, class T, unsigned int N, unsigned int F>
    struct ObjQueueBase {
        T ObjectA[N];
        Q Queued;
        Q Free;
    };

    template <class T, unsigned int N, unsigned int F>
    struct ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, N * 2, F>, T, N, F> {};
}

namespace BSResource {
    template <class H, unsigned int N>
    class Streamer;

    template <class S, class C, class DB, unsigned int N>
    class Streamer<RHandleType<Entry<S, C>, DB>, N> {
    public:
        typedef typename StreamerTraits<RHandleType<Entry<S, C>, DB>, N>::StreamRequest StreamRequest;
        StreamRequest* pTableA[N * 2];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, N, 0> Queue;
        C CArgsA[N];
        BSNonReentrantSpinLock SchedProtect;
        StreamRequest RescheduleSearchRequest;
        BSTAtomicValue<unsigned int> IDGen;
        StreamRequest* pRoot;
        StreamRequest* pLowest;
        StreamRequest* pTombstone;
        unsigned int TableActive;
    };

    template <class Traits>
    struct EntryDBBase;
}


namespace BSMaterialDB {
    struct DBTraits {
        struct ArgsType {
            bool IsEffectMaterial;   // 0x0
        };
    };
}

namespace BSResource {
    template <>
    struct EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > >
        : public EntryDBBaseUtil, public BSMaterialDB::DBTraits {
        typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs CArgs;
        typedef Entry<BSShaderData*, CArgs> EntryType;
        REntryCache<EntryCacheTraits<BSShaderData*, CArgs, DAP, 64> > ECache;                       // 0x80
        Streamer<RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >, 8192> EStreamer;           // 0x100
        EntryBucketQueue<EntryType, 32> ReleaseQueue;                                                // 0x100600
        ErrorCode QueueToStreamer(const char* apNameText, EntryType* apEntry, unsigned int auiPriority, const BSMaterialDB::DBTraits::ArgsType& arUserArgs);   // src: map (exe symbol name); parameter names src: reasoned
        ErrorCode Request(const char* apNameText, const ID& arNameID, RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >& arResult, bool abCreateIfNotExist, unsigned int aPriority, const BSMaterialDB::DBTraits::ArgsType& arUserArgs);   // src: PDB function facts (e.g. 0x1401982f0)
        ErrorCode RequestEntry(const char* apNameText, EntryType* apEntry, RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >& arResult, unsigned int aPriority, const BSMaterialDB::DBTraits::ArgsType& arUserArgs);   // src: PC_PDB_2019 0x141ca18d0
    };

    template <>
    class EntryDB<BSMaterialDB::DBTraits>
        : public IEntryDB, public EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > > {
    public:
        ErrorCode Request(const ID& arNameID, RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >& arResult, bool abCreateIfNotExist, unsigned int aPriority, const BSMaterialDB::DBTraits::ArgsType& aArgs);   // src: PDB function facts (same member of the other entry databases, e.g. 0x141c9be40)
    };
}

extern BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;   // the material database instance

namespace BSResource {
    template <class E, class DB>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        // @f4-second-body 0x141c9f140
        RHandleType& operator=(E* apRhs)   // src: PC_PDB_2019 0x141c9f140
        {
            E* pOldEntry = pEntry;   // src: reasoned
            if (apRhs != pOldEntry) {
                pEntry = apRhs;
                if (pOldEntry) {
                    DB* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;   // src: reasoned (database instance)
                    if (EntryDBBaseUtil::ReleaseEntryAction(pOldEntry))
                        pDB->ReleaseQueue.Push(pOldEntry, 31);
                }
            }
            return *this;
        }
        ~RHandleType()
        {
            E* pOldEntry = pEntry;   // src: reasoned
            if (pOldEntry) {
                DB* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;   // src: reasoned (database instance)
                if (EntryDBBaseUtil::ReleaseEntryAction(pOldEntry))
                    pDB->ReleaseQueue.Push(pOldEntry, 31);
            }
        }
        E* pEntry;   // 0x0
    };

    const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apNameText, const char* apPrefix);   // src: map (exe symbol name); parameter names src: reasoned

    // src: PC_PDB_2019 class layout BSResource::NameContext (size 0x110)
    class NameContext {
    public:
        NameContext(const char* apNameText, const char* apPrefix) { pName = PrepareName(cBuff, sizeof(cBuff), apNameText, apPrefix); }   // src: PC_PDB_2019 0x140137a80 (body from its disassembly)
        char cBuff[260];      // 0x000
        const char* pName;    // 0x108
    };
}

extern unsigned int BSMaterialDB_MaterialIDBGEM_uiExt;   // the effect material file extension id
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();   // an imported function, called when the request is pending
void BSResource_REntryCache_NoOpFunctor_BSShaderData(const BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EntryType& arEntry);   // the cache entry init callback

namespace BSResource {
    typedef EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > > MaterialDBBase;   // src: reasoned (short name for the material database base)

    // @f4-second-body 0x141ca18d0
}

// src: map (exe symbol name of the cache acquire instantiation: the reader lambda's closure class, spelled as the map spells it)
class lambda_c4e56dbcbaade9a534b420c52bf14714 {
public:
    explicit lambda_c4e56dbcbaade9a534b420c52bf14714(BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& arReader) : reader(arReader) {}   // src: reasoned (captures the reader by reference)
    void operator()(BSResource::MaterialDBBase::EntryType& arEntry) const { BSResource::SDirectory2::Retrieve(*reader.pObject, arEntry.pStream); }   // src: reasoned (fills the new entry's stream from the reader)
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>& reader;   // src: reasoned
};

namespace BSResource {
    inline ErrorCode MaterialDBBase::RequestEntry(const char* apNameText, EntryType* apEntry, RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >& arResult, unsigned int aPriority, const BSMaterialDB::DBTraits::ArgsType& arUserArgs)   // Q14: inline as a template member's body is
    {
        RequestAction eaction = RequestAction(0);
        ErrorCode result = RequestEntryAction(apEntry, eaction, aPriority);   // src: reasoned (result)
        arResult = apEntry;
        if (eaction == 1)
            result = QueueToStreamer(apNameText, apEntry, aPriority, arUserArgs);
        return result;
    }

    inline ErrorCode MaterialDBBase::Request(const char* apNameText, const ID& arNameID, RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >& arResult, bool abCreateIfNotExist, unsigned int aPriority, const BSMaterialDB::DBTraits::ArgsType& arUserArgs)   // Q14: inline as a template member's body is
    {
        ErrorCode result = ErrorCode(1);   // src: reasoned (result)
        EntryType* pEntry;   // src: reasoned
        if (abCreateIfNotExist) {
            pEntry = ECache.Acquire(arNameID, BSResource_REntryCache_NoOpFunctor_BSShaderData);
        } else {
            pEntry = ECache.AcquireIfExist(arNameID);
            if (!pEntry) {
                BSTSmartPointer<SDirectory2::Cursor, SDirectory2::ReaderHandlePolicy> reader(SDirectory2::GetReader());   // src: reasoned
                if (SDirectory2::Exists(*reader.pObject, arNameID))
                    pEntry = ECache.Acquire(arNameID, lambda_c4e56dbcbaade9a534b420c52bf14714(reader));
            }
        }
        if (pEntry) {
            if (arResult.pEntry == pEntry)
                arResult = 0;
            result = RequestEntry(apNameText, pEntry, arResult, aPriority, arUserArgs);
        }
        return result;
    }

}

namespace BSResource {
    inline ErrorCode EntryDB<BSMaterialDB::DBTraits>::Request(const ID& arNameID, RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >& arResult, bool abCreateIfNotExist, unsigned int aPriority, const BSMaterialDB::DBTraits::ArgsType& aArgs)   // Q14: inline as a template member's body is
    {
        ErrorCode result = EntryDBBase::Request(0, arNameID, arResult, abCreateIfNotExist, aPriority, aArgs);   // src: reasoned (result)
        if (result == 6)
            BSResource_IEntryDB_QRequestQueuedCB_instance();
        return result;
    }
}

namespace BSMaterialDB {
    typedef BSResource::EntryDBBase<BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > >::EntryType EntryType;   // src: reasoned
    typedef BSResource::RHandleType<EntryType, BSResource::EntryDB<DBTraits> > HandleType;   // src: reasoned

    // src: PC_PDB_2019 0x141c9ce20
    BSResource::ErrorCode Request(const char* apNameText, HandleType& arResult, bool aAllowSearch, unsigned int aPriority)
    {
        if (!apNameText || !*apNameText)
            return BSResource::ErrorCode(7);
        BSResource::NameContext ctx(apNameText, "materials\\");
        BSResource::ID srcID(ctx.pName);
        DBTraits::ArgsType args;
        args.IsEffectMaterial = srcID.uiExt == BSMaterialDB_MaterialIDBGEM_uiExt;
        return BSTSingletonSDMBase_pinstanceS_BSMaterialDB->Request(srcID, arResult, aAllowSearch, aPriority, args);
    }
}
