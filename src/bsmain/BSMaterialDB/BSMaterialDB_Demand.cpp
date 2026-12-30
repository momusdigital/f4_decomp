#include "f4_common.h"
#include <intrin.h>
#include "BSNonReentrantSpinLock.h"
#include "BSFixedString.h"
#include "shared/BSTAtomicValue.h"
#include "types/BSShaderData.h"

// Layouts: PC_PDB_2019 class facts (credit mathisto), names and offsets as the PDB gives them.

namespace BSStringPool { class Entry; }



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
        void DecRef()   // src: reasoned (intrusive count in the upper bits of uiFlags, delete at zero)
        {
            unsigned int uiOld = uiFlags;
            unsigned int uiNew;
            for (;;) {
                uiNew = uiOld - 0x1000;
                unsigned int uiSeen = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiOld);   // Q14: atomic count step
                if (uiSeen == uiOld)
                    break;
                uiOld = uiSeen;
            }
            if (!(uiNew & 0xfffff000))
                delete this;
        }
        unsigned int uiTotalSize;   // 0x08
        unsigned int uiFlags;       // 0x0c
    };

    // src: PC_PDB_2019 BSResource::Stream (base StreamBase, size 0x10); slots from the exe vftable
    class Stream : public StreamBase {
    public:
        virtual ErrorCode DoCreateAsync() = 0;   // src: reasoned (pure slot 5, pure in the exe vftable; name a guess)
        virtual ErrorCode DoRead() = 0;          // src: reasoned (pure slot 6, pure in the exe vftable; name a guess)
        virtual ErrorCode DoSetEndOfStream();    // src: map (exe vftable slot 7, folded body)
        virtual ErrorCode DoWrite() = 0;         // src: reasoned (pure slot 8, pure in the exe vftable; name a guess)
        virtual ErrorCode DoSeek() = 0;          // src: reasoned (pure slot 9, pure in the exe vftable; name a guess)
        virtual ErrorCode DoSlot10();            // src: reasoned (slot 10, folded body)
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& arRead) const;   // src: map (exe vftable slot 11)
        virtual ErrorCode DoTruncate(unsigned __int64 auiSize) const;   // src: map (exe vftable slot 12, folded body shares this name)
        virtual ErrorCode DoWaitTags(volatile unsigned int* apTags, unsigned int auiCount, class BSEventFlag* apFlag) const;   // src: map (exe vftable slot 13)
        virtual ErrorCode DoPrefetchAt(unsigned __int64 auiPos, unsigned __int64 auiBytes, unsigned int auiPriority) const;   // src: map (exe vftable slot 14)
        virtual bool DoGetName(BSFixedString& arResult) const;   // src: PC_PDB_2019 0x141b78560 (exe vftable slot 15)
    };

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
    BSTSmartPointer() : pObject(0) {}   // src: reasoned
    ~BSTSmartPointer() { if (pObject) pObject->DecRef(); }   // src: reasoned
    BSResource::Stream* pObject;   // 0x0  src: reasoned (smart pointer holds the object pointer)
};

namespace BSResource {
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
        ErrorCode DemandEntryAction(const char* apNameText, EntryBase* apEntry, BSTSmartPointer<Stream, ::BSTSmartPointerIntrusiveRefCount>& arStream, RequestAction& areAction, bool abSearchIfNoStream) const;   // src: map (exe symbol name); parameter names src: reasoned
        static void PostDemandEntryAction(EntryBase* apEntry);   // src: map (exe symbol name)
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
        Entry<S, C>* AcquireIfAvailOrBusy(const ID& arID);   // src: PC_PDB_2019 0x141c9f6f0
        void Remove(const Entry<S, C>* apEntry);   // src: map (exe symbol name)
        Entry<S, C>* Acquire(const ID& arID, void (*apInit)(const Entry<S, C>&));   // src: map (exe symbol name); parameter names src: reasoned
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
        static void Create(BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>& arStream, const char* apNameText, const ArgsType& arArgs, BSShaderData*& arData);   // src: map (exe symbol name); parameter names src: reasoned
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
        ErrorCode DemandEntry(const char* apNameText, EntryType* apEntry, RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >& arResult, const BSMaterialDB::DBTraits::ArgsType& arUserArgs, bool abSearchIfNoStream);   // src: PC_PDB_2019 0x141ca0430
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
}

namespace BSResource {
    // @f4-second-body 0x141ca0430
    inline ErrorCode EntryDBBase<EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> > >::DemandEntry(const char* apNameText, EntryType* apEntry, RHandleType<EntryType, EntryDB<BSMaterialDB::DBTraits> >& arResult, const BSMaterialDB::DBTraits::ArgsType& arUserArgs, bool abSearchIfNoStream)   // Q14: inline as a template member's body is
    {
        BSTSmartPointer<Stream, ::BSTSmartPointerIntrusiveRefCount> pcurr;
        RequestAction eaction = RequestAction(0);
        ErrorCode result = DemandEntryAction(apNameText, apEntry, pcurr, eaction, abSearchIfNoStream);   // src: reasoned (result)
        arResult = apEntry;
        if (eaction == 1) {
            BSFixedString streamName;
            if (!apNameText || !*apNameText) {
                if (pcurr.pObject->DoGetName(streamName))
                    apNameText = streamName.QString();
            }
            BSMaterialDB::DBTraits::Create(pcurr, apNameText, arUserArgs, apEntry->Data);
            PostDemandEntryAction(apEntry);
        }
        return result;
    }

    const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apNameText, const char* apPrefix);   // src: map (exe symbol name); parameter names src: reasoned
}

extern unsigned int BSMaterialDB_MaterialIDBGEM_uiExt;   // the effect material file extension id
void BSResource_REntryCache_NoOpFunctor_BSShaderData(const BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EntryType& arEntry);   // the cache entry init callback


namespace BSMaterialDB {
    typedef BSResource::EntryDBBase<BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> > >::EntryType EntryType;   // src: reasoned
    typedef BSResource::RHandleType<EntryType, BSResource::EntryDB<DBTraits> > HandleType;   // src: reasoned
    // @f4-second-body 0x141c9cfd0
    inline BSResource::ErrorCode Demand(const char* apNameText, HandleType& arResult, bool abForceReload)   // src: PC_PDB_2019 0x141c9cfd0; Q14: a plain function of the same unit in the game, marked inline so the file defines only the target
    {
        if (!apNameText || !*apNameText)
            return BSResource::ErrorCode(7);
        char ctx[260];   // src: reasoned (name buffer, 0x104 bytes)
        BSResource::ID srcID(BSResource::PrepareName(ctx, sizeof(ctx), apNameText, "materials\\"));
        if (abForceReload) {
            HandleType old;   // src: reasoned
            EntryType* pFound = BSTSingletonSDMBase_pinstanceS_BSMaterialDB->ECache.AcquireIfAvailOrBusy(srcID);   // src: reasoned
            if (pFound) {
                old.pEntry = pFound;
                BSTSingletonSDMBase_pinstanceS_BSMaterialDB->ECache.Remove(pFound);
            }
        }
        BSResource::EntryDB<DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;   // src: reasoned
        DBTraits::ArgsType args;
        args.IsEffectMaterial = srcID.uiExt == BSMaterialDB_MaterialIDBGEM_uiExt;
        BSResource::ErrorCode result = BSResource::ErrorCode(1);   // src: reasoned
        EntryType* pEntry = pDB->ECache.Acquire(srcID, BSResource_REntryCache_NoOpFunctor_BSShaderData);   // src: reasoned
        if (pEntry) {
            if (arResult.pEntry == pEntry)
                arResult = 0;
            result = pDB->DemandEntry(0, pEntry, arResult, args, true);
        }
        return result;
    }
    BSResource::ErrorCode Demand(const char* apNameText, BSShaderData& arData, bool abForceReload);

    // src: PC_PDB_2019 0x141c9d170
    BSResource::ErrorCode Demand(const char* apNameText, BSShaderData& arData, bool abForceReload)
    {
        HandleType result;
        BSResource::ErrorCode eError = Demand(apNameText, result, abForceReload);   // src: reasoned (error code name)
        if (eError == 0 && result.pEntry->Data)
            arData.CopyTemplateData(*result.pEntry->Data);
        return eError;
    }
}
