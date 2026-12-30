#include "f4_common.h"
#include <string.h>

namespace BSResource { template <class H, uint32_t K> class Streamer; }

class BSFixedString {
public:
    const char* data;
    BSFixedString();
};

namespace ScaleformFile { struct FileData; struct DBTraits { struct ArgsType { BSFixedString s0; }; }; }
namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z> class PtrMultiProdCons {};
template <class Q, class T, uint32_t N, uint32_t Z> class ObjQueueBase {
    uint8_t unk00[0x580];
    ObjQueueBase();
    template <class H, uint32_t K> friend class ::BSResource::Streamer;
};
}

extern "C" uint8_t BSResource_Streamer_deadbeef_ScaleformFile[];

struct BSNonReentrantSpinLock {
    uint32_t uiLock;
    __forceinline BSNonReentrantSpinLock() : uiLock(0) {}
};

namespace BSResource {
template <class T, class ArgsT> class Entry {};
template <class TraitsT> class EntryDB {};
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {
        typename TraitsT::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
template <class EntryT, class DBT> class RHandleType {};
typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<ScaleformFile::DBTraits> > TargetHandle;
typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs TargetArgs;

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
        __forceinline StreamRequest()
            : KeyHigh(0xffffffffffffffffULL), KeyLow(0xffffffffffffffffULL)
            , pLeft(0), pRight(0), ppRoot(0), ParentAndBlack(0), ppTableSlot(0), pEntry(0)
        {}
    };
};

template <class HandleT, uint32_t N>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, N>::StreamRequest ReqT;
    ReqT* pTableA[N * 2];
    uint8_t unkTablePad[0x60];
    BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<ReqT, N * 2, 0>, ReqT, N, 0> Queue;
    TargetArgs CArgsA[N];
    uint8_t unkCArgsPad[0x60];
    BSNonReentrantSpinLock SchedProtect;
    uint8_t unkLockPad[0x3c];
    ReqT RescheduleSearchRequest;
    volatile uint32_t IDGen;
    uint32_t unkIDPad;
    ReqT* pRoot;
    ReqT* pLowest;
    ReqT* pTombstone;
    uint32_t TableActive;

    Streamer();
};
}

// src: PC_PDB_2019 0x142116230
template <>
BSResource::Streamer<BSResource::TargetHandle, 2>::Streamer()
    : IDGen(0)
{
    pRoot = 0;
    pTombstone = reinterpret_cast<ReqT*>(BSResource_Streamer_deadbeef_ScaleformFile);
    pLowest = 0;
    TableActive = 0;
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
