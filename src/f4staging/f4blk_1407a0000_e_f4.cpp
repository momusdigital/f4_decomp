// src/f4staging/f4blk_1407a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>

// @f4 0x1407ae7c0
namespace f4m_1407ae7c0 {
namespace BSStringPool { class Entry; }

class BGSDistantObjectBlock;

namespace BGSBtoDB {
    struct DBTraits {
        // Layout unknown; only the 40-byte size is used here (the copy is out of line).
        struct ArgsType {
            unsigned long long auiUnknown[5];   // meaning unknown
        };
    };
}

class FileStream {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs(const CArgs& arOther);

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> > BtoTraits;

    template<class Value>
    class Entry<Value, BtoTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        FileStream* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BGSDistantObjectBlock*, BtoTraits::CArgs>, EntryDB<BGSBtoDB::DBTraits> > ObjectHandle;

    template<>
    class __declspec(align(128)) Streamer<ObjectHandle, 512> {
    public:
        typedef StreamerTraits<ObjectHandle, 512>::StreamRequest StreamRequest;
        typedef BtoTraits::CArgs CArgs;

        bool Request(Entry<BGSDistantObjectBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[1024];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 512, 0> Queue;
        CArgs CArgsA[512];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1407ae7c0
bool BSResource::Streamer<BSResource::ObjectHandle, 512>::Request(Entry<BGSDistantObjectBlock*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_1407ae7c0
