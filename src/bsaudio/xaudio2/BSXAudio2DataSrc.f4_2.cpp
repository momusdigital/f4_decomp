// Functions of bsaudio/xaudio2/BSXAudio2DataSrc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <string.h>

// @f4 0x141af5b10  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:91
namespace ns_BSXAudio2DataSrc_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace RiffFile {

struct XAudio2CompatibleFormat
{
    unsigned char formatData[0x38];
};

struct RiffMetaData
{
    RiffMetaData(XAudio2CompatibleFormat* apFormat)
        : pFormat(apFormat), uiDataOffset(0), uiDataSize(0), uiSeekOffset(0), uiSeekCount(0)
    {
    }

    XAudio2CompatibleFormat* pFormat;
    BSTArray<unsigned int> SeekTable;
    unsigned __int64 uiDataOffset;
    unsigned __int64 uiDataSize;
    unsigned __int64 uiSeekOffset;
    unsigned int uiSeekCount;
};

}

namespace BSResource {
namespace AsyncStream {

struct PacketAlignedBuffer
{
    PacketAlignedBuffer() : uiResultOffset(0), uiBufferSize(0), pAllocated(0), uiDataRequestSize(0), uiDataSize(0) {}

    unsigned __int64 uiResultOffset;
    unsigned int uiBufferSize;
    void* pAllocated;
    unsigned __int64 uiDataRequestSize;
    unsigned __int64 uiDataSize;
};

}
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    T* pObject;
};

class BSAudioStream;

template <class T>
class BSAudioDataSrc
{
public:
    BSAudioDataSrc() : uiStreamPos(0) {}
    virtual ~BSAudioDataSrc();

    BSTSmartPointer<BSAudioStream> spStream;
    BSTSmartPointer<BSAudioStream> spAsyncStream;
    unsigned __int64 uiStreamPos;
};

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc>
{
public:
    struct XAud2SoundBuffer
    {
        XAud2SoundBuffer() : uiSize(0), pData(0) {}

        unsigned int uiSize;
        void* pData;
    };

    enum AsyncOpenState
    {
        ASYNC_OPEN_NONE
    };

    BSXAudio2DataSrc();
    virtual ~BSXAudio2DataSrc();

    RiffFile::XAudio2CompatibleFormat XA2Format;
    RiffFile::RiffMetaData RiffData;
    BSResource::AsyncStream::PacketAlignedBuffer AsyncBuffer;
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    AsyncOpenState eAsyncState;
};

// src: PC_PDB_2019 0x141af5b10
BSXAudio2DataSrc::BSXAudio2DataSrc() : RiffData(&XA2Format), pDPDSArray(0), eAsyncState(ASYNC_OPEN_NONE)
{
}
}   // namespace ns_BSXAudio2DataSrc_ctor

// @f4 0x141af5bd0  bsaudio/xaudio2/BSXAudio2DataSrc.cpp:98
namespace ns_BSXAudio2DataSrc_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned int*);
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};

static __forceinline void MemFree(void* apMem) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), apMem, false);
}

namespace BSResource {
class Stream {
public:
    virtual ~Stream();
    virtual int DoOpen();
    virtual void DoClose();
    unsigned totalSize;
    long flags;

    void Close() {
        long expected;
        do {
            expected = flags;
        } while (_InterlockedCompareExchange(&flags, expected & ~0xe, expected) != expected);
        DoClose();
    }
    void DecRef() {
        long observed = flags;
        long previous;
        long updated;
        do {
            previous = observed;
            updated = previous - 0x1000;
            observed = _InterlockedCompareExchange(&flags, updated, previous);
        } while (observed != previous);
        if ((updated & 0xfffff000u) == 0)
            delete this;
    }
};
}

template <class T>
class BSTSmartPointer {
public:
    T* pPtr;
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    void Reset() {
        T* outgoing = pPtr;
        if (outgoing) {
            pPtr = 0;
            outgoing->DecRef();
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSAudioDataSrcBase {
public:
    virtual ~BSAudioDataSrcBase() {}
    unsigned uiRefCount;
};

template <class T>
class BSAudioDataSrc : public BSAudioDataSrcBase {
public:
    virtual ~BSAudioDataSrc() {
        if (spStream)
            spStream->DecRef();
    }
    BSTSmartPointer<BSResource::Stream> spStream;
    volatile long* pSharedCount;
};

struct RiffMetaData {
    void* pHeader;
    BSTArray<unsigned int> Chunks;
    char rest[0x40 - 0x20];
};

struct PacketAlignedBuffer {
    char head[0x10];
    void* pBuffer;
    char rest[0x28 - 0x18];
};

class BSXAudio2DataSrc : public BSAudioDataSrc<BSXAudio2DataSrc> {
public:
    struct XAud2SoundBuffer {
        unsigned uiSize;
        void* pData;
    };
    virtual ~BSXAudio2DataSrc();

    char XA2Format[0x38];
    RiffMetaData RiffData;
    PacketAlignedBuffer AsyncBuffer;
    unsigned int* pDPDSArray;
    XAud2SoundBuffer LeadBuff;
    int eAsyncState;
};

// src: PC_PDB_2019 0x141af5bd0
BSXAudio2DataSrc::~BSXAudio2DataSrc()
{
    MemoryContext context(48);
    if (spStream) {
        spStream->Close();
        spStream.Reset();
    }
    if (pSharedCount)
        _InterlockedDecrement(pSharedCount);
    else
        MemFree(AsyncBuffer.pBuffer ? AsyncBuffer.pBuffer : LeadBuff.pData);
    MemFree(pDPDSArray);
}
}   // namespace ns_BSXAudio2DataSrc_dtor
