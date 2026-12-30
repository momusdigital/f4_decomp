// Functions of gamebryo/corelibs/nimain/BSResourceNiBinaryStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "shared/NiBinaryStream.h"

// @f4 0x141b93840  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:96
namespace ns_BSResourceNiBinaryStream_ctor_BSTSmartPointer {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSResource {
    enum ErrorCode {
        RE_NONE = 0
    };

    // A stream keeps its reference count in the upper 20 bits of its flags word.
    class Stream {
    public:
        virtual ~Stream();
        virtual ErrorCode DoOpen();

        void IncRef()
        {
            uint32_t uiExpected = uiFlags;
            uint32_t uiOld;
            do {
                uiOld = uiExpected;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld + 0x1000, uiOld);
            } while (uiExpected != uiOld);
        }

        void SetFlags(uint32_t auiFlags)
        {
            uint32_t uiOld;
            do {
                uiOld = uiFlags;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld | auiFlags, uiOld)) != uiOld);
        }

        uint32_t uiTotalSize;   // 0x8
        uint32_t uiFlags;       // 0xc
    };

    namespace ReadBuffer {
        void* Allocate(unsigned __int64 auiSize);
    }
}

void* ourMalloc(unsigned __int64 auiSize);

template <class T> inline T Min(T a, T b) { return a < b ? a : b; }

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pPtr(arPointer.pPtr) { if (arPointer.pPtr) arPointer.pPtr->IncRef(); }
    ~BSTSmartPointer();

    T* pPtr;
};

// src: PC_PDB_2019 (NiBinaryStream, 16 bytes: the read position at +8)
class NiBinaryStream {
public:
    NiBinaryStream();
    virtual ~NiBinaryStream();

    unsigned __int64 m_uiAbsoluteCurrentPos;   // 0x8
};

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    struct BufferType {
        BufferType(BSResource::Stream* apStream, uint32_t auiSize, uint32_t auiFlags)
            : pStream(apStream), uiPos(0), uiStart(0), uiEnd(0), uiSize(auiSize), pData(reinterpret_cast<char*>(this + 1)), uiFlags((static_cast<unsigned char>(auiFlags) & 1) * 2) {}

        BSResource::Stream* pStream;   // 0x0
        uint64_t uiPos;                // 0x8
        uint64_t uiStart;              // 0x10
        uint64_t uiEnd;                // 0x18
        uint32_t uiSize;               // 0x20
        char* pData;                   // 0x28
        uint32_t uiFlags;              // 0x30
    };

    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream, bool abFullReadHint, bool abUseOwnBuffer);
    virtual ~BSResourceNiBinaryStream();

    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;   // 0x10
    BufferType* pBuffer;                // 0x18
    unsigned __int64 uiStreamPos;       // 0x20
    BSResource::ErrorCode eLastError;   // 0x28
};

// src: PC_PDB_2019 0x141b93840
BSResourceNiBinaryStream::BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arpStream, bool abFullReadHint, bool abUseOwnBuffer)
    : spStream(arpStream), pBuffer(0), uiStreamPos(0), eLastError(BSResource::RE_NONE)
{
    MemoryContextScope kContext(0xb);
    if (abUseOwnBuffer) {
        BSResource::Stream* pStream = arpStream.pPtr;
        pStream->SetFlags(8);
        eLastError = pStream->DoOpen();
        if (eLastError == BSResource::RE_NONE) {
            uint32_t uiSize;
            if (!(arpStream.pPtr->uiFlags & 1)) {
                if (abFullReadHint)
                    uiSize = arpStream.pPtr->uiTotalSize;
                else
                    uiSize = Min(arpStream.pPtr->uiTotalSize, 0x10000u);
            } else {
                uiSize = 0x10000;
            }
            if (uiSize) {
                unsigned __int64 uiAllocSize = uiSize + sizeof(BufferType);
                void* pMemory = 0;
                if (abFullReadHint)
                    pMemory = BSResource::ReadBuffer::Allocate(static_cast<unsigned int>(uiAllocSize));
                if (!pMemory)
                    pMemory = ourMalloc(uiAllocSize);
                if (pMemory) {
                    pBuffer = static_cast<BufferType*>(pMemory);
                    if (pBuffer)
                        new (pBuffer) BufferType(arpStream.pPtr, uiSize, arpStream.pPtr->uiFlags);
                }
            }
        }
    } else {
        BSResource::Stream* pStream = arpStream.pPtr;
        // Q14: the open flags in a local (passing the conditional directly swaps the or operands in the flag loop)
        uint32_t uiOpenFlags = abFullReadHint ? 0xe : 8;
        pStream->SetFlags(uiOpenFlags);
        eLastError = pStream->DoOpen();
    }
}
}   // namespace ns_BSResourceNiBinaryStream_ctor_BSTSmartPointer

// @f4 0x141b93a00  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:162
namespace ns_BSResourceNiBinaryStream_dtor {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

namespace BSResource {
enum ErrorCode { kSuccess };
struct Info;
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info&);

    void Close() {
        long before;
        do { before = flags; }
        while (_InterlockedCompareExchange(&flags, before & ~14L, before) != before);
        DoClose();
    }
    void DecRef() {
        long observed = flags;
        long before, remaining;
        do {
            before = observed;
            remaining = static_cast<long>(static_cast<unsigned long>(before) - 0x1000);
            observed = _InterlockedCompareExchange(&flags, remaining, before);
        } while (observed != before);
        if (!(remaining & ~0xfffL))
            delete this;
    }
    unsigned totalSize;
    long flags;
};
class Stream : public StreamBase {
public:
    virtual void DoClone() const = 0;
    virtual ErrorCode DoRead(void*, size_t, size_t&) = 0;
    virtual ErrorCode DoReadAt(void*, size_t, size_t, size_t&) = 0;
    virtual ErrorCode DoWrite(const void*, size_t, size_t&) = 0;

    void Write(const void* data, size_t size, size_t& written) {
        if (flags & 1)
            DoWrite(data, size, written);
    }
};
namespace ReadBuffer {
bool Contains(void*);
void Deallocate(void*);
}
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) { pointer->DecRef(); }
};
template <class T, class Policy> class BSTSmartPointer {
public:
    ~BSTSmartPointer() { if (pointer) Policy::Release(pointer); }
    T* get() const { return pointer; }
private:
    T* pointer;
};

class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
private:
    struct Buffer {
        BSResource::Stream* stream;
        size_t begin;
        size_t end;
        size_t position;
        size_t capacity;
        char* data;
        unsigned flags;

        void Flush() {
            if ((flags & 2) && begin < position && position <= end) {
                size_t written = 0;
                stream->Write(data, position - begin, written);
            }
        }
    };
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> stream;
    Buffer* buffer;
};

// src: PC_PDB_2019 0x141b93a00
BSResourceNiBinaryStream::~BSResourceNiBinaryStream()
{
    if (buffer) {
        buffer->Flush();
        if (BSResource::ReadBuffer::Contains(buffer))
            BSResource::ReadBuffer::Deallocate(buffer);
        else {
            Buffer* allocation = buffer;
            MemoryManager::GetSingleton().Deallocate(allocation, false);
        }
    }
    if (stream.get())
        stream.get()->Close();
}
}   // namespace ns_BSResourceNiBinaryStream_dtor
