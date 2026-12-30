#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "types/internal_state.h"
#include "types/z_stream_s.h"
#include "shared/BSEventFlag.h"
#include "types/ScrapHeap.h"

// src: zlib 1.2.7

extern "C" int inflateInit_(z_stream_s* stream, const char* version, int streamSize);

// src: PDB 1.10.155

template <class T, template <class> class RefPolicy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    // src: PDB 1.10.155
    enum ErrorCode { EC_NONE = 0, EC_FILE_ERROR = 3 };
    enum SeekMode : int;
    struct Info;
    class AsyncStream;
    class ICacheDriveOp;
    class Stream;
}

template <>
class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSResource::Stream* operator->() const { return pPtr; }
    BSResource::Stream* pPtr;
};

void* simpleMalloc(void* opaque, unsigned int items, unsigned int size); // src: PC_PDB_2019 0x141b7ccf0
void simpleFree(void* opaque, void* address); // src: PC_PDB_2019 0x141b7ccb0

namespace BSResource
{
    // src: PDB 1.10.155
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual uint64_t DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info& info);

    protected:
        enum { UseReadBuffer = 4 }; // src: ReadBuffer allocation on this flag
        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    // src: PDB 1.10.155
    class Stream : public StreamBase
    {
    public:
        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& result) const = 0;
        virtual ErrorCode DoRead(void* buffer, uint64_t bytes, uint64_t& bytesRead) const = 0;
        virtual ErrorCode DoReadAt(void* buffer, uint64_t offset, uint64_t bytes, uint64_t& bytesRead) const;
        virtual ErrorCode DoWrite(const void* buffer, uint64_t bytes, uint64_t& bytesWritten) const = 0;
        virtual ErrorCode DoSeek(int64_t offset, SeekMode mode, uint64_t& position) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(uint64_t offset, uint64_t bytes, unsigned int priority) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void* buffer, uint64_t offset, uint64_t bytes,
                                                       unsigned int priority, const unsigned int* tags,
                                                       unsigned int& tag, BSEventFlag* event) const;
        virtual ErrorCode DoWaitTags(const unsigned int* tags, unsigned int count, BSEventFlag* event) const;
        virtual ErrorCode DoPrefetchAll(unsigned int priority) const;
        virtual bool DoGetName(BSFixedString& result) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>& result) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>& result,
                                     const char* name) const;
        virtual bool DoGetIsFromArchive() const;
    };

    namespace ReadBuffer
    {
        void* Allocate(uint64_t size); // src: PC_PDB_2019 0x141b8efe0
    }

    namespace Archive2
    {
        void* scrapAlloc(void* opaque, unsigned int items, unsigned int size); // src: PC_PDB_2019 0x141b72590
        void scrapFree(void* opaque, void* address); // src: PC_PDB_2019 0x141b725f0

        // src: PDB 1.10.155 and PC_PDB_2019
        class ReaderStream : public Stream
        {
            class PlatformContext;

            struct StandardContext
            {
                StandardContext(char* buffer, unsigned int inputSize, unsigned int inputCount,
                                unsigned int outputSize, unsigned int compressedSize) throw(); // Q14: Placement construction has no cleanup frame.
                ErrorCode BeginMultiplexed(const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& source,
                                           uint64_t startOffset, unsigned int& relativeOffset);

                z_stream_s ZStream;
                void* pInputBufferA[2];
                char* pOutputBuffer;
                char* pCurrentOut;
                BSEventFlag* pEventFlag;
                unsigned int Tags[2];
                unsigned int TagVals[2];
                const unsigned int InputSize;
                const unsigned int OutputSize;
                unsigned int OutputAvail;
                unsigned int RemainIn;
                unsigned int RemainFetch;
                unsigned int WhichFetch;
                unsigned int WhichWait;
                unsigned int OffsetInDecompressed;
            };

            enum ContextFlags
            {
                CtxInFullReadC = 1 << 10,
                CtxInScrapHeapC = 1 << 11,
                CtxMultiplexedC = 1 << 12
            };

            ErrorCode CreateStandardContext();

            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
            union
            {
                StandardContext* pStandardCtx;
                PlatformContext* pPlatformCtx;
            };
            const uint64_t StartOffset;
            BSFixedString Name;
            unsigned int CurrentRelativeOffset;
            unsigned int CompressedSize;
            unsigned int UncompressedSize;
            unsigned int Flags;
        };
    }
}

// src: PC_PDB_2019 0x141b70cc0
BSResource::ErrorCode BSResource::Archive2::ReaderStream::CreateStandardContext()
{
    ErrorCode result = EC_NONE;
    unsigned int inputCount = 1;
    unsigned int inputSize = CompressedSize > 0x200 ? CompressedSize : 0x200;
    inputSize = inputSize < 0x10000 ? inputSize : 0x10000;
    unsigned int outputSize = UncompressedSize > 0x400 ? UncompressedSize : 0x400;
    outputSize = outputSize < 0x20000 ? outputSize : 0x20000;

    unsigned int bufferSize = inputSize + static_cast<unsigned int>(sizeof(StandardContext)) + outputSize;
    if (spSource->DoQTaggedPrioritizedReadSupported())
    {
        Flags |= CtxMultiplexedC;
        if (CompressedSize > 0x10000)
        {
            inputCount = 2;
            bufferSize += inputSize;
        }
    }

    void* buffer;
    if (uiFlags & UseReadBuffer)
    {
        buffer = ReadBuffer::Allocate(bufferSize);
        if (buffer)
        {
            Flags |= CtxInFullReadC;
        }
        else
        {
            buffer = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(bufferSize, 8);
            Flags |= CtxInScrapHeapC;
        }
    }
    else
    {
        buffer = MemoryManager::Instance().Allocate(bufferSize, 0, false);
    }

    pStandardCtx = buffer ? new (buffer) StandardContext(static_cast<char*>(buffer) + sizeof(StandardContext),
                                                         inputSize, inputCount, outputSize, CompressedSize)
                          : 0;

    if (Flags & (CtxInFullReadC | CtxInScrapHeapC))
    {
        pStandardCtx->ZStream.zalloc = scrapAlloc;
        pStandardCtx->ZStream.zfree = scrapFree;
        pStandardCtx->ZStream.opaque = 0;
    }
    else
    {
        pStandardCtx->ZStream.zalloc = simpleMalloc;
        pStandardCtx->ZStream.zfree = simpleFree;
        pStandardCtx->ZStream.opaque = 0;
    }

    if (inflateInit_(&pStandardCtx->ZStream, "1.2.7", sizeof(z_stream_s)) != 0)
        result = EC_FILE_ERROR;
    else if (Flags & CtxMultiplexedC)
    {
        result = pStandardCtx->BeginMultiplexed(spSource, StartOffset, CurrentRelativeOffset);
        pStandardCtx->ZStream.avail_in = 0;
    }
    else
    {
        pStandardCtx->ZStream.avail_in = 0;
    }
    return result;
}
