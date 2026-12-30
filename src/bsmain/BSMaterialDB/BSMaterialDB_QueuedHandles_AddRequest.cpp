#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/BSTAtomicValue.h"
#include "NiPointer.h"
#include "shared/IOTask.h"
#include "shared/QueuedFile.h"
#include "types/QueuedChildren.h"

// Layouts: PC_PDB_2019 class facts (credit mathisto), names and offsets as the PDB gives them.

namespace BSStringPool { class Entry; }

// BSFixedString.h is layout only (members not declared yet, Q5 flag-only): private copy with ctor/dtor.
class BSFixedString {
public:
    BSFixedString(const char* apString);
    BSFixedString(BSFixedString&& aRhs);
    ~BSFixedString();
    BSStringPool::Entry* pData;   // 0x0
};

// src: PC_PDB_2019 class layout BSTArray<T,Allocator> (allocator at 0x0, BSTArrayBase after it)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(T&& aItem);   // src: map (exe symbol name)
    // Q14: the small allocator's size word (bit 31 = local buffer in use) and its buffer, read through the shared header's ExtendedBuffer bytes
    T* QBuffer()   // src: reasoned (allocator accessor)
    {
        if (*reinterpret_cast<const uint32_t*>(&this->ExtendedBuffer[0]) & 0x80000000)   // Q14: as above
            return reinterpret_cast<T*>(&this->ExtendedBuffer[8]);
        return *reinterpret_cast<T**>(&this->ExtendedBuffer[8]);
    }
    T& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }   // src: reasoned (element access)
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};


enum MEM_CONTEXT {};
enum IO_TASK_PRIORITY {};
enum BS_TASK_STATE {};





namespace BSResource {
    class Location;
    struct DAP;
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
        template <class F>
        Entry<S, C>* Acquire(const ID& arID, const F& arInit);   // src: map (exe symbol names); parameter names src: reasoned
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

class BSShaderData;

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
    };

    template <>
    class EntryDB<BSMaterialDB::DBTraits>
        : public IEntryDB, public EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > > {};
}

extern BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;   // the material database instance

namespace BSResource {
    template <class E, class DB>
    class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(RHandleType&& amRhs) : pEntry(amRhs.pEntry) { amRhs.pEntry = 0; }   // src: reasoned (move)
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
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    unsigned int uiBusyCount;            // 0x78
    IO_TASK_PRIORITY ePreviousPriority;  // 0x7c
    bool bWarnOnError;                   // 0x80
};

template <class DB, unsigned int N>
class BSQueuedResourceCollection;

template <>
class BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2> : public BSQueuedResourceCollectionBase {
public:
    typedef BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EntryType EntryType;
    typedef BSResource::RHandleType<EntryType, BSResource::EntryDB<BSMaterialDB::DBTraits> > HandleType;
    struct HandleEntry {
        HandleEntry(HandleType&& amHandle, BSFixedString&& amName) : Handle(std::move(amHandle)), Name(std::move(amName)), NextBusy(0xffffffff) {}   // src: reasoned
        HandleType Handle;       // 0x00
        BSFixedString Name;      // 0x08
        unsigned int NextBusy;   // 0x10
    };
    void Add(HandleType&& amHandle, bool abBusy, BSFixedString&& amName)
    {
        if (amHandle.pEntry) {
            unsigned int uiIndex = HandlesA.Add(HandleEntry(std::move(amHandle), std::move(amName)));   // src: reasoned
            if (abBusy) {
                ++uiBusyCount;
                HandlesA[uiIndex].NextBusy = BusyList;
                BusyList = uiIndex;
            }
        }
    }
    BSTSmallArray<HandleEntry, 2> HandlesA;   // 0x88
    unsigned int BusyList;                    // 0xc8
};

extern unsigned int BSMaterialDB_MaterialIDBGEM_uiExt;   // the effect material file extension id
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();   // an imported function, called when the request is pending
void BSResource_REntryCache_NoOpFunctor_BSShaderData(const BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EntryType& arEntry);   // the cache entry init callback

namespace BSMaterialDB {
    typedef BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>::EntryType EntryType;   // src: reasoned
    typedef BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>::HandleType HandleType;   // src: reasoned

    // @f4-second-body 0x141c9ce20
    inline BSResource::ErrorCode Request(const char* apNameText, HandleType& arResult, bool aAllowSearch, unsigned int aPriority)   // src: PC_PDB_2019 0x141c9ce20; Q14: a plain function of the same unit in the game, marked inline so the file defines only the target
    {
        if (!apNameText || !*apNameText)
            return BSResource::ErrorCode(7);
        char ctx[260];
        BSResource::ID srcID(BSResource::PrepareName(ctx, sizeof(ctx), apNameText, "materials\\"));
        DBTraits::ArgsType args;
        args.IsEffectMaterial = srcID.uiExt == BSMaterialDB_MaterialIDBGEM_uiExt;
        BSResource::EntryDB<DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;   // src: reasoned
        BSResource::ErrorCode result = BSResource::ErrorCode(1);   // src: reasoned
        EntryType* pEntry;   // src: reasoned
        if (aAllowSearch) {
            pEntry = pDB->ECache.Acquire(srcID, BSResource_REntryCache_NoOpFunctor_BSShaderData);
        } else {
            pEntry = pDB->ECache.AcquireIfExist(srcID);
            if (!pEntry) {
                BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader(BSResource::SDirectory2::GetReader());   // src: reasoned
                if (BSResource::SDirectory2::Exists(*reader.pObject, srcID))
                    pEntry = pDB->ECache.Acquire(srcID, [&reader](EntryType& arEntry) { BSResource::SDirectory2::Retrieve(*reader.pObject, arEntry.pStream); });
            }
        }
        if (pEntry) {
            if (arResult.pEntry == pEntry)
                arResult = 0;
            BSResource::EntryDBBaseUtil::RequestAction eaction = BSResource::EntryDBBaseUtil::RequestAction(0);   // src: reasoned
            result = pDB->RequestEntryAction(pEntry, eaction, aPriority);
            arResult = pEntry;
            if (eaction == 1)
                result = pDB->QueueToStreamer(0, pEntry, aPriority, args);
            if (result == 6)
                BSResource_IEntryDB_QRequestQueuedCB_instance();
        }
        return result;
    }

    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> {
    public:
        void AddRequest(const char* apNameText, bool aAllowSearch);
    };

    // src: PC_PDB_2019 0x141c9d590
    void QueuedHandles::AddRequest(const char* apNameText, bool aAllowSearch)
    {
        HandleType handle;
        switch (Request(apNameText, handle, aAllowSearch, 1)) {
        case 0:
            Add(std::move(handle), false, BSFixedString(apNameText));
            break;
        case 6:
            Add(std::move(handle), true, BSFixedString(apNameText));
            break;
        case 7:   // src: reasoned (the bad-name code Request returns)
            return;   // Q14: an explicit return for this code keeps the game's compare ladder (default reached after sub/je)
        }
    }
}
