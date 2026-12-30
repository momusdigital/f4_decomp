#include "f4_common.h"
#include <string.h>
#include "NiPointer.h"

class BSFixedString;

extern "C"
{
    void BSFixedString_ctor(BSFixedString *);
    void BSTLocklessQueue_ObjQueueBase_ctor_NiTexture(void *);
    extern unsigned char BSResource_Streamer_deadbeef_NiTexture[];
}

class BSFixedString
{
    void *m_data;

public:
    BSFixedString() throw()
    {
        BSFixedString_ctor(this);
    }
};

class NiTexture;


namespace BSTextureDB
{
struct DBTraits
{
    struct __declspec(align(4)) ArgsType
    {
        unsigned int uiLoadLevel;
        bool bIsCubeMap;
        bool bReplicateCubeMap;
        bool bIsDDX;
        bool bIsSRGB;
        bool AllowDegrade;

        ArgsType(unsigned int uiLoadLevel, bool bIsCubeMap, bool bReplicateCubeMap,
            bool bIsDDX, bool bIsSRGB, bool AllowDegrade)
            : uiLoadLevel(uiLoadLevel), bIsCubeMap(bIsCubeMap), bReplicateCubeMap(bReplicateCubeMap),
              bIsDDX(bIsDDX), bIsSRGB(bIsSRGB), AllowDegrade(AllowDegrade)
        {
        }
    };
};
}

namespace BSResource
{
template <class T>
class EntryDB;

template <class DBTraits, class DB>
class EntryDBTraits
{
public:
    struct CArgs
    {
        typename DBTraits::ArgsType UserArgs;
        BSFixedString NameText;

        CArgs() : UserArgs(0, false, false, false, false, true), NameText()
        {
        }
    };
};

template <class T, class Args>
class Entry;

template <class T, class DB>
class RHandleType
{
public:
    typedef T EntryType;
};

template <class T, unsigned int N>
struct StreamerTraits
{
    struct StreamRequest
    {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest *pLeft;
        StreamRequest *pRight;
        StreamRequest **ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest **ppTableSlot;
        typename T::EntryType *pEntry;

        StreamRequest()
            : KeyHigh(static_cast<uint64_t>(-1)), KeyLow(static_cast<uint64_t>(-1)),
              pLeft(nullptr), pRight(nullptr), ppRoot(nullptr), ParentAndBlack(0),
              ppTableSlot(nullptr), pEntry(nullptr)
        {
        }
    };
};
}

namespace BSTLocklessQueue
{
template <class T, unsigned int N, unsigned int M>
struct __declspec(align(128)) PtrMultiProdCons
{
    T *QueueA[N];
    unsigned int uiQueueStart;
    __declspec(align(128)) unsigned int uiQueueFetched;
    __declspec(align(128)) unsigned int uiQueueEnd;
    __declspec(align(128)) unsigned int uiQueueAlloced;
};

template <class Queue, class T, unsigned int N, unsigned int M>
struct ObjQueueBase
{
    unsigned char ObjectA[sizeof(T) * N];
    Queue Queued;
    Queue Free;

    ObjQueueBase()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_NiTexture(this);
    }
};

template <class T, unsigned int N, unsigned int M>
struct ObjMultiProdCons : ObjQueueBase<PtrMultiProdCons<T, N * 2, 0>, T, N, M>
{
};
}

template <class T>
struct BSTAtomicValue
{
    T Value;

    BSTAtomicValue() : Value(0)
    {
    }
};

struct BSNonReentrantSpinLock
{
    unsigned int uiLock;

    BSNonReentrantSpinLock() : uiLock(0)
    {
    }
};

namespace BSResource
{
template <class T, unsigned int N>
class __declspec(align(128)) Streamer
{
public:
    typedef typename StreamerTraits<T, N>::StreamRequest StreamRequest;
    typedef typename EntryDBTraits<BSTextureDB::DBTraits,
        EntryDB<BSTextureDB::DBTraits>>::CArgs CArgs;

    StreamRequest *pTableA[2048];
    BSTLocklessQueue::ObjMultiProdCons<StreamRequest, N, 0> Queue;
    CArgs CArgsA[N];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    BSTAtomicValue<unsigned int> IDGen;
    StreamRequest *pRoot;
    StreamRequest *pLowest;
    StreamRequest *pTombstone;
    unsigned int TableActive;

    Streamer();
};

}

typedef BSResource::Entry<NiPointer<NiTexture>,
    BSResource::EntryDBTraits<BSTextureDB::DBTraits,
        BSResource::EntryDB<BSTextureDB::DBTraits>>::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry,
    BSResource::EntryDB<BSTextureDB::DBTraits>> TextureHandle;

namespace BSResource
{
// The texture streamer: an empty request table and queue, default arguments for every slot, no scheduled requests.
// src: PC_PDB_2019 0x141c99860
template <>
Streamer<::TextureHandle, 1024>::Streamer()
{
    pRoot = nullptr;
    pTombstone = reinterpret_cast<StreamRequest *>(BSResource_Streamer_deadbeef_NiTexture);
    pLowest = nullptr;
    TableActive = 0;
    RescheduleSearchRequest.KeyHigh = 0;
    RescheduleSearchRequest.KeyLow = 0;
    memset(pTableA, 0, sizeof(pTableA));
}
}