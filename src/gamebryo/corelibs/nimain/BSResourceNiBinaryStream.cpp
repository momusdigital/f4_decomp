// Functions of gamebryo/corelibs/nimain/BSResourceNiBinaryStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>

// @f4 0x141b93740  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:62
namespace ns_BSResourceNiBinaryStream_ctor_char {
namespace BSResource
{
    class Location;

    class Stream
    {
    public:
        virtual ~Stream();
        virtual uint32_t DoOpen();

        // Sets flag bits atomically.
        void SetFlags(uint32_t mask)
        {
            uint32_t previous;
            do
            {
                previous = flags;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&flags), previous | mask, previous)) != previous);
        }

        // Drops one reference (counted in the upper 20 bits); returns the remaining count bits.
        uint32_t DecRef()
        {
            uint32_t current = flags;
            uint32_t expected;
            uint32_t desired;
            do
            {
                expected = current;
                desired = expected - 0x1000;
                current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&flags), desired, expected));
            } while (current != expected);
            return desired & 0xfffff000;
        }

        uint32_t totalSize;
        uint32_t flags;
    };
}

struct StreamPointer
{
    BSResource::Stream* object;

    void Reset()
    {
        if (object)
        {
            BSResource::Stream* old = object;
            object = 0;
            if (old->DecRef() == 0)
                delete old;
        }
    }
};

void NiBinaryStream_ctor(void* stream);
uint32_t BSResource_GetOrCreateStream(const char* fileName, StreamPointer& stream, bool writable, BSResource::Location* location);
extern const void* BSResourceNiBinaryStream_vftable[];

class BSResourceNiBinaryStream
{
public:
    const void* const* vtable;
    uint64_t absolutePosition;
    StreamPointer stream;
    void* buffer;
    uint64_t uiStreamPos;
    uint32_t lastError;

    BSResourceNiBinaryStream* BSResourceNiBinaryStream_ctor_char(const char* fileName, bool writable, BSResource::Location* location, bool fullReadHint);
};

// Opens the named resource stream; on failure the stream reference is dropped and the error kept.
BSResourceNiBinaryStream* BSResourceNiBinaryStream::BSResourceNiBinaryStream_ctor_char(const char* apName, bool abWriteable, BSResource::Location* apOptionalStart, bool abFullReadHint)
{
    NiBinaryStream_ctor(this);
    vtable = BSResourceNiBinaryStream_vftable;
    StreamPointer* slot = &stream;
    slot->object = 0;
    buffer = 0;
    uiStreamPos = 0;
    lastError = 0;
    lastError = BSResource_GetOrCreateStream(apName, stream, abWriteable, apOptionalStart);
    BSResource::Stream* opened = stream.object;
    if (lastError == 0)
    {
        uint32_t mode = abFullReadHint ? 0xe : 0xa;
        opened->SetFlags(mode);
        lastError = opened->DoOpen();
    }
    else
    {
        stream.Reset();
    }
    return this;
}
}   // namespace ns_BSResourceNiBinaryStream_ctor_char

// @f4 0x141b93b20  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:186
namespace ns_BSResourceNiBinaryStream_operator_cast_bool {
// A binary stream over a resource file: the open stream at 0x10.  src: modding community (F4SE BSResourceNiBinaryStream)
class BSResourceNiBinaryStream {
public:
    bool IsValid();

    void* vtable;
    void* m_uiAbsoluteCurrentPos;
    void* stream;
};

// True while the stream has an open file behind it.  src: modding community (F4SE 0.6.23)
bool BSResourceNiBinaryStream::IsValid()
{
    return stream != 0;
}
}   // namespace ns_BSResourceNiBinaryStream_operator_cast_bool

// @f4 0x141b93b30  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:192
namespace ns_BSResourceNiBinaryStream_Seek {
// The result of a stream operation.  src: modding community (CommonLibF4 BSResource::ErrorCode)
enum ErrorCode {
    kNone = 0
};

// Where a seek counts from.  src: modding community (CommonLibF4 BSResource::SeekMode)
enum SeekMode {
    kSet = 0,
    kCurrent = 1,
    kEnd = 2
};

// A resource stream: its size at 0x8, flags at 0xc (bit 0: size unknown), slot 9 seeks.  src: modding community (CommonLibF4 BSResource::Stream)
class Stream {
public:
    virtual ~Stream();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* info);
    virtual void DoClone(void* result) const;
    virtual ErrorCode DoRead(void* buffer, uint64_t bytes, uint64_t& read) const;
    virtual ErrorCode DoReadAt(void* buffer, uint64_t bytes, uint64_t offset, uint64_t& read) const;
    virtual ErrorCode DoWrite(const void* buffer, uint64_t bytes, uint64_t& written) const;
    virtual ErrorCode DoSeek(int64_t offset, SeekMode whence, uint64_t& position) const;

    uint32_t totalSize;
    uint32_t flags;
};

// A binary stream over a resource file: the stream at 0x10, its read buffer at 0x18, the position at 0x20, the last error at 0x28.  src: modding community (CommonLibF4 BSResourceNiBinaryStream)
class BSResourceNiBinaryStream {
public:
    void Seek(int64_t delta);

    void* vtable;
    uint64_t m_uiAbsoluteCurrentPos;
    Stream* stream;
    void* buffer;
    uint64_t streamPos;
    ErrorCode lastError;
};

// Moves the position: within the buffer (clamped to a known size), else through the stream.  src: modding community (F4SE 0.6.23)
void BSResourceNiBinaryStream::Seek(int64_t iNumBytes)
{
    if (buffer) {
        streamPos += iNumBytes;
        if (!(stream->flags & 1) && streamPos > stream->totalSize) {
            streamPos = stream->totalSize;
        }
    } else {
        lastError = stream->DoSeek(iNumBytes, kCurrent, streamPos);
    }
}
}   // namespace ns_BSResourceNiBinaryStream_Seek

// @f4 0x141b93b90  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:209
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BSResourceNiBinaryStream_GetPosition(UnkObject* self) {
    return self->unk20;
}

// @f4 0x141b93ba0  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:269
namespace ns_BSResourceNiBinaryStream_GetBufferInfo {
struct SBTraits;

class Stream
{
public:
    char pad[8];
    uint32_t size;      // 0x08
};

class BufferType
{
public:
    uint32_t BSResource_StreamBuffer_LockAtRead(void*& arpBuffer, uint64_t& auiReadSize, uint64_t auiPos) throw();

    char pad[0x30];
    uint32_t uiFlags;     // 0x30
};

struct BufferInfo
{
    void* pvBuffer;                 // 0x00
    uint64_t uiTotalSize;           // 0x08
    uint64_t uiBufferAllocSize;     // 0x10
    uint64_t uiBufferReadSize;      // 0x18
    uint64_t uiBufferPos;           // 0x20
    uint64_t uiStreamPos;           // 0x28
};

class BSResourceNiBinaryStream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void BSResourceNiBinaryStream_GetBufferInfo(BufferInfo& aInfo);

    char pad08[8];
    Stream* spStream;         // 0x10
    BufferType* pBuffer;    // 0x18
    uint64_t uiStreamPos;               // 0x20
    uint32_t eLastError;                // 0x28
};

void BSResourceNiBinaryStream::BSResourceNiBinaryStream_GetBufferInfo(BufferInfo& aInfo)
{
    aInfo.pvBuffer = 0;
    aInfo.uiTotalSize = spStream ? spStream->size : 0;
    if (pBuffer)
    {
        eLastError = pBuffer->BSResource_StreamBuffer_LockAtRead(aInfo.pvBuffer, aInfo.uiBufferReadSize, uiStreamPos);
        aInfo.uiBufferAllocSize = aInfo.uiBufferReadSize;
        pBuffer->uiFlags &= ~1u;
    }
    else
    {
        aInfo.uiBufferAllocSize = 0;
        aInfo.uiBufferReadSize = 0;
        aInfo.uiBufferPos = 0;
    }
    aInfo.uiStreamPos = (uint32_t)uiStreamPos;
}
}   // namespace ns_BSResourceNiBinaryStream_GetBufferInfo

// @f4 0x141b93c40  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:411
struct Cls {
    void** vtbl;
    uint8_t unk08[8];
};

extern "C" uint32_t BSResourceNiBinaryStream_GetLine(Cls* self, char* dest, uint32_t count, int terminator)
{
    uint32_t written = 0;
    if (count != 0 && dest != nullptr) {
        uint32_t remaining = count - 1;
        char ch = 0;
        if (remaining != 0) {
            do {
                void** vtbl = self->vtbl;
                --remaining;
                uint64_t n = reinterpret_cast<uint64_t(*)(Cls*, char*, uint32_t)>(vtbl[5])(self, &ch, 1);
                *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) += n;
                if (n == 0) {
                    break;
                }
                if (static_cast<int>(ch) == terminator) {
                    break;
                }
                *dest = ch;
                ++dest;
                ++written;
            } while (remaining != 0);
        }
        *dest = 0;
    }
    return written;
}

// @f4 0x141b93ce0  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:429
namespace ns_BSResourceNiBinaryStream_GetSize {
struct BSResourceNiBinaryStream {
    char m_pad_0x0[0x10];
    char* spStream;
    int GetSize();
};

int BSResourceNiBinaryStream::GetSize() { return spStream ? *(int*)(spStream + 0x8) : 0; }
}   // namespace ns_BSResourceNiBinaryStream_GetSize

// @f4 0x141b93d00  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:220
namespace ns_BSResourceNiBinaryStream_DoRead {
class Stream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint32_t Read(void* buffer, uint64_t size, uint64_t* bytesRead);   // 0x30

    char pad08[4];
    uint32_t flags;     // 0x0c
};

uint32_t BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_ReadAt(void* stream, void* buffer, uint64_t position, uint64_t size, uint64_t* bytesRead) throw();

// src: RTTI (BSResourceNiBinaryStream), virtual slot 5
class BSResourceNiBinaryStream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
#ifdef __clang__
    // The virtual caller consumes the byte count in RAX. Keep the unit's
    // original decorated name, which encodes the reconstructed void return.
    virtual uint64_t BSResourceNiBinaryStream_DoRead(void* buffer, uint64_t size)
        __asm__("?BSResourceNiBinaryStream_DoRead@BSResourceNiBinaryStream@ns_BSResourceNiBinaryStream_DoRead@@UEAAXPEAX_K@Z");
#else
    virtual void BSResourceNiBinaryStream_DoRead(void* buffer, uint64_t size);
#endif

    char pad08[8];
    Stream* source;   // 0x10
    void* pBuffer;               // 0x18
    uint64_t uiStreamPos;          // 0x20
    uint32_t eLastError;            // 0x28
};

#ifdef __clang__
uint64_t
#else
void
#endif
BSResourceNiBinaryStream::BSResourceNiBinaryStream_DoRead(void* apBuffer, uint64_t auiBytes)
{
    uint64_t uiread = 0;
    if (pBuffer)
    {
        eLastError = BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_ReadAt(pBuffer, apBuffer, uiStreamPos, auiBytes, &uiread);
        uiStreamPos += uiread;
    }
    else
    {
        uint32_t result;
        if (source->flags & 1)
            result = 8;
        else
            result = source->Read(apBuffer, auiBytes, &uiread);
        uiStreamPos += uiread;
        eLastError = result;
    }
#ifdef __clang__
    return uiread;
#endif
}
}   // namespace ns_BSResourceNiBinaryStream_DoRead

// @f4 0x141b93d90  gamebryo/corelibs/nimain/BSResourceNiBinaryStream.cpp:246
namespace ns_BSResourceNiBinaryStream_DoWrite {
enum ErrorCode : int {
    EC_UNSUPPORTED = 8
};

struct Stream;

struct StreamVTable {
    void* reserved[8];
    ErrorCode (*doWrite)(Stream* self, const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64* uiwrite);
};

struct Stream {
    StreamVTable* vtable;
    unsigned char reserved[4];
    unsigned char uiFlags;
};

struct BufferType {
    ErrorCode writeAt(const void* apBuffer, unsigned __int64 uiStreamPos, unsigned __int64 auiBytes, unsigned __int64& uiwrite);
};

struct BSResourceNiBinaryStream {
    unsigned char base[0x10];
    Stream* spStream;
    BufferType* pBuffer;
    unsigned __int64 uiStreamPos;
    ErrorCode eLastError;
    unsigned __int64 DoWrite(const void* apBuffer, unsigned __int64 auiBytes);
};

extern "C" int BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_WriteAt(BufferType* buffer, const void* apBuffer, unsigned __int64 uiStreamPos, unsigned __int64 auiBytes, unsigned __int64* uiwrite);

unsigned __int64 BSResourceNiBinaryStream::DoWrite(const void* apBuffer, unsigned __int64 auiBytes) // src: PC_PDB_2019 0x141b93d90
{
    unsigned __int64 uiwrite = 0;
    ErrorCode status;
    BufferType* pBuffer = this->pBuffer;
    if (pBuffer != nullptr)
    {
        status = (ErrorCode)BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_WriteAt(pBuffer, apBuffer, this->uiStreamPos, auiBytes, &uiwrite);
    }
    else
    {
        Stream* pPtr = this->spStream;
        if ((pPtr->uiFlags & 1) != 0)
        {
            StreamVTable* vtable = pPtr->vtable;
            status = vtable->doWrite(pPtr, apBuffer, auiBytes, &uiwrite);
        }
        else
        {
            status = EC_UNSUPPORTED;
        }
    }

    this->uiStreamPos += uiwrite;
    this->eLastError = status;
    return uiwrite;
}
}   // namespace ns_BSResourceNiBinaryStream_DoWrite

// @f4 0x141b93e70  bsresource/bsresourcestream.h:270
namespace ns_BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_dtor {
struct Stream
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void Write(void* context, uint64_t count, uint64_t* written);

    char pad08[4];
    uint32_t pad0c;
};

struct Buffer
{
    Stream* sink;       // 0x00
    uint64_t begin;             // 0x08
    uint64_t limit;             // 0x10
    uint64_t end;               // 0x18
    char pad20[8];
    void* context;              // 0x28
    uint32_t flags;             // 0x30

    void BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_dtor();
};

void Buffer::BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_dtor()
{
    if (flags & 2)
    {
        if (begin < end && end <= limit)
        {
            Stream* s = sink;
            uint64_t written = 0;
            if (s->pad0c & 1)
                s->Write(context, end - begin, &written);
        }
    }
}
}   // namespace ns_BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_dtor

// @f4 0x141b93ec0
namespace ns_BSResourceNiBinaryStream_BufferType_dtor {
struct BufferType {
    uint64_t rStream;
    uint64_t uiStartPosInStream;
    uint64_t uiEndPosInStream;
    uint64_t uiPosInStream;
    uint64_t unk20;
    uint64_t pBuffer;
    uint8_t unk30;
};

struct Obj {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
};

extern "C" void BSResourceNiBinaryStream_BufferType_dtor(BufferType* self)
{
    if ((self->unk30 & 2) == 0)
        return;
    uint64_t rdx = self->uiStartPosInStream;
    uint64_t r8 = self->uiPosInStream;
    if (rdx >= r8)
        return;
    if (r8 > self->uiEndPosInStream)
        return;
    Obj* r10 = reinterpret_cast<Obj*>(self->rStream);
    uint64_t local = 0;
    if ((r10->unk0c & 1) == 0)
        return;
    void** vtbl = *reinterpret_cast<void***>(r10);
    r8 -= rdx;
    uint64_t rdx2 = self->pBuffer;
    typedef void (*Fn)(Obj*, uint64_t, uint64_t, uint64_t*);
    Fn fn = reinterpret_cast<Fn>(vtbl[8]);
    fn(r10, rdx2, r8, &local);
}
}   // namespace ns_BSResourceNiBinaryStream_BufferType_dtor

// @f4 0x141b93f20
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSResourceNiBinaryStream;

void BSResourceNiBinaryStream_dtor(BSResourceNiBinaryStream* object);  // BSResourceNiBinaryStream's destructor

// src: RTTI (slot 0 of BSResourceNiBinaryStream's vtable, .?AVBSResourceNiBinaryStream@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResourceNiBinaryStream* object, unsigned int flags)
{
    BSResourceNiBinaryStream_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x141b93f80
namespace ns_BSResourceNiBinaryStream_BufferType_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class Stream
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Write(void* handle, uint64_t size, void* result);   // slot 8

    uint8_t pad08[4];
    uint32_t uiFlags;             // 0x0c
};

class Buffer
{
public:
    ~Buffer() throw()
    {
        if (flags & 2)
        {
            uint64_t begin = cursor;
            uint64_t end = limit;
            if (begin < end && end <= capacity)
            {
                void* result = 0;
                if (device->uiFlags & 1)
                    device->Write(handle, end - begin, &result);
            }
        }
    }

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* BSResourceNiBinaryStream_BufferType_scalar_deleting_dtor(uint32_t deleteFlags);

    Stream* device;   // 0x00
    uint64_t cursor;            // 0x08
    uint64_t capacity;          // 0x10
    uint64_t limit;             // 0x18
    uint64_t pad20;
    void* handle;               // 0x28
    uint32_t flags;             // 0x30
};

void* Buffer::BSResourceNiBinaryStream_BufferType_scalar_deleting_dtor(uint32_t deleteFlags)
{
    this->Buffer::~Buffer();
    if (deleteFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSResourceNiBinaryStream_BufferType_scalar_deleting_dtor

// @f4 0x141b94010  bsresource/bsresourcestream.h:430
namespace ns_BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_Fill {
namespace BSResource {

enum ErrorCode {
    kNone = 0,
    kWrongMode = 8                // a read on a stream opened for writing  (reasoned name)
};

// src: RTTI (class key); only what this function needs
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned __int64 DoGetKey() const;
    virtual ErrorCode DoGetInfo(void* arInfo);

    bool QWriteable() const { return (iFlags & 1) != 0; }

    unsigned int uiTotalSize;     // 0x08
    unsigned int iFlags;          // 0x0c
};

class Stream : public StreamBase {
public:
    virtual void DoClone(void* arStream) const = 0;
    virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const = 0;   // slot 6
    virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos,
                               unsigned __int64& auiRead) const;                                                // slot 7

    ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const
    {
        if (QWriteable())
            return kWrongMode;
        return DoRead(apBuffer, auiBytes, auiRead);
    }

    ErrorCode ReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& auiRead) const
    {
        if (QWriteable())
            return kWrongMode;
        return DoReadAt(apBuffer, auiBytes, auiPos, auiRead);
    }
};

} // namespace BSResource

namespace BSResourceNiBinaryStreamPrivate {
    struct SBTraits {
    };
}

namespace BSResource {

// src: PC_PDB_2019 (layout)
template <class Traits>
struct StreamBuffer : public Traits {
    ErrorCode Fill(void*& apBuffer, unsigned __int64& auiAvailBytes);

    Stream& rStream;                      // 0x00
    unsigned __int64 uiStartPosInStream;  // 0x08
    unsigned __int64 uiEndPosInStream;    // 0x10
    unsigned __int64 uiPosInStream;       // 0x18
    unsigned int uiBufferSize;            // 0x20
    void* pBuffer;                        // 0x28
    unsigned int uiFlags;                 // 0x30
};

// src: PC_PDB_2019 0x141b94010
template <>
ErrorCode StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::Fill(void*& apBuffer, unsigned __int64& auiAvailBytes)
{
    unsigned __int64 uimoved = 0;
    ErrorCode eResult = rStream.ReadAt(pBuffer, uiBufferSize, uiPosInStream, uimoved);
    if (eResult != kNone)
        eResult = rStream.Read(pBuffer, uiBufferSize, uimoved);
    auiAvailBytes = static_cast<unsigned int>(uimoved);
    apBuffer = pBuffer;
    if (uimoved) {
        uiStartPosInStream = uiPosInStream;
        uiPosInStream += uimoved;
        uiEndPosInStream = uiPosInStream;
    }
    return eResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_Fill

// @f4 0x141b940d0  bsresource/bsresourcestream.h:206
struct Stream_141b940d0
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual int Write(void* buffer, uint64_t size, uint64_t* written);
    uint32_t pad;
    uint32_t caps;
};

struct Obj_141b940d0
{
    Stream_141b940d0* stream;   // 0x00
    uint64_t lo;                // 0x08
    uint64_t hi;                // 0x10
    uint64_t cur;               // 0x18
    uint64_t pad20;
    void* buffer;               // 0x28
    uint32_t flags;             // 0x30

    int BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_Flush();
};

int Obj_141b940d0::BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_Flush()
{
    if (flags & 2)
    {
        if (lo >= cur || cur > hi)
            return 0;
        void* buf = buffer;
        Stream_141b940d0* s = stream;
        uint64_t written = 0;
        uint64_t size = cur - lo;
        if (s->caps & 1)
            return s->Write(buf, size, &written);
    }
    return 8;
}

// @f4 0x141b94170  bsresource/bsresourcestream.h:287
namespace ns_BSResource_StreamBuffer_LockAtRead {
namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_UNSUPPORTED = 8
    };

    enum SeekMode
    {
        SEEK_BEGIN = 0,
        SEEK_CURRENT = 1,
        SEEK_END = 2
    };

    class Stream
    {
    public:
        virtual ~Stream();
        virtual void DoClone(void* apOut) const;
        virtual ErrorCode DoOpen();
        virtual void DoClose();
        virtual uint64_t DoGetKey() const;
        virtual ErrorCode DoGetInfo(void* aInfo);
        virtual ErrorCode DoRead(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const;
        virtual ErrorCode DoReadAt(void* apBuffer, uint64_t auiBytes, uint64_t auiPos, uint64_t& auiRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, uint64_t auiBytes, uint64_t& auiWritten) const;
        virtual ErrorCode DoSeek(int64_t aiOffset, SeekMode aeWhence, uint64_t& auiPos) const;

        uint32_t uiTotalSize;  // +0x8
        uint32_t iFlags;       // +0xc

        ErrorCode Read(void* apBuffer, uint64_t auiBytes, uint64_t& auiRead) const
        {
            if (iFlags & 1)
                return EC_UNSUPPORTED;
            return DoRead(apBuffer, auiBytes, auiRead);
        }
    };

    template <class Traits>
    class StreamBuffer : public Traits
    {
    public:
        ErrorCode LockAtRead(void*& apBuffer, unsigned __int64& auiAvailBytes, unsigned __int64 auiPosition);

        bool InBuffer(uint64_t auiPos) const
        {
            return auiPos >= uiStartPosInStream && auiPos < uiEndPosInStream;
        }

        Stream& rStream;              // +0x0
        uint64_t uiStartPosInStream;  // +0x8
        uint64_t uiEndPosInStream;    // +0x10
        uint64_t uiPosInStream;       // +0x18
        uint32_t uiBufferSize;        // +0x20
        void* pBuffer;                // +0x28
        uint32_t uiFlags;             // +0x30
    };
}

namespace BSResourceNiBinaryStreamPrivate
{
    struct SBTraits
    {
    };
}

// src: PC_PDB_2019 0x141b94170
template <>
BSResource::ErrorCode BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::LockAtRead(void*& apBuffer, unsigned __int64& auiAvailBytes, unsigned __int64 auiPosition)
{
    uiFlags |= 1;
    ErrorCode eResult = EC_NONE;
    if (uiEndPosInStream == uiStartPosInStream || !InBuffer(auiPosition))
    {
        uint64_t uiAligned = auiPosition - auiPosition % uiBufferSize;
        if (!InBuffer(uiAligned))
        {
            uint64_t uimoved = 0;
            if (!(rStream.iFlags & 1) && (eResult = rStream.DoReadAt(pBuffer, uiBufferSize, uiAligned, uimoved)) == EC_NONE)
            {
                if (uimoved)
                {
                    uiStartPosInStream = uiAligned;
                    uiEndPosInStream = uiPosInStream = uiAligned + uimoved;
                }
            }
            else
            {
                int64_t iOffset = uiAligned - uiPosInStream;
                if (iOffset)
                {
                    ErrorCode eSeek = rStream.DoSeek(iOffset, SEEK_CURRENT, uiPosInStream);
                    if (eSeek != EC_NONE)
                        return eSeek;
                }
                eResult = rStream.Read(pBuffer, uiBufferSize, uimoved);
                if (uimoved)
                {
                    uiStartPosInStream = uiPosInStream;
                    uiEndPosInStream = uiPosInStream = uiPosInStream + uimoved;
                }
                if (eResult != EC_NONE)
                    return eResult;
            }
        }
    }
    if (uiStartPosInStream < uiEndPosInStream && uiStartPosInStream <= auiPosition && auiPosition < uiEndPosInStream)
    {
        apBuffer = (char*)pBuffer + (auiPosition - uiStartPosInStream);
        auiAvailBytes = uiEndPosInStream - auiPosition;
    }
    else
    {
        auiAvailBytes = 0;
    }
    return eResult;
}
}   // namespace ns_BSResource_StreamBuffer_LockAtRead

// @f4 0x141b942e0  bsresource/bsresourcestream.h:355
namespace ns_BSResource_StreamBuffer_LockAtWrite {
typedef unsigned __int64 FilePosition;
template<class T> class BSTSmartPointer;

namespace BSResourceNiBinaryStreamPrivate {
struct SBTraits {};
}

namespace BSResource {
enum ErrorCode { kNone, kUnsupported = 8 };
enum SeekMode { kSet, kCurrent };
struct Info;
class StreamBase {
protected:
    unsigned totalSize;
    unsigned flags;
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen();
    virtual void DoClose();
    virtual FilePosition DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info&);
};

class Stream : public StreamBase {
public:
    virtual void DoClone(BSTSmartPointer<Stream>&) const;
    virtual ErrorCode DoRead(void*, FilePosition, FilePosition&) const;
    virtual ErrorCode DoReadAt(void*, FilePosition, FilePosition, FilePosition&) const;
    virtual ErrorCode DoWrite(const void*, FilePosition, FilePosition&) const;
    virtual ErrorCode DoSeek(__int64, SeekMode, FilePosition&) const;

    ErrorCode Write(const void* buffer, FilePosition length, FilePosition& written) const {
        return (flags & 1) ? DoWrite(buffer, length, written) : kUnsupported;
    }
    ErrorCode ReadAt(void* buffer, FilePosition length, FilePosition offset, FilePosition& moved) const {
        return (flags & 1) ? kUnsupported : DoReadAt(buffer, length, offset, moved);
    }
    ErrorCode Read(void* buffer, FilePosition length, FilePosition& moved) const {
        return (flags & 1) ? kUnsupported : DoRead(buffer, length, moved);
    }
};

template<class Traits> class StreamBuffer : public Traits {
    Stream& rStream;
    FilePosition uiStartPosInStream, uiEndPosInStream, uiPosInStream;
    unsigned uiBufferSize;
    void* pBuffer;
    unsigned uiFlags;
public:
    ErrorCode LockAtWrite(void*& apBuffer, FilePosition& auiAvailBytes, FilePosition auiPosition);
};

// src: PC_PDB_2019 0x141b942e0
template<> ErrorCode StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::LockAtWrite(
    void*& apBuffer, FilePosition& auiAvailBytes, FilePosition auiPosition)
{
    ErrorCode result = kNone;
    uiFlags |= 1;
    if (auiPosition < uiStartPosInStream || uiEndPosInStream <= auiPosition) {
        if (uiStartPosInStream < uiPosInStream && uiPosInStream <= uiEndPosInStream) {
            FilePosition uiwrite = 0;
            result = rStream.Write(pBuffer, uiPosInStream - uiStartPosInStream, uiwrite);
        }
        if (result == kNone) {
            if (auiPosition != uiEndPosInStream) {
                FilePosition within = auiPosition % uiBufferSize;
                FilePosition uinewpos = auiPosition - within;
                __int64 distance = uinewpos - uiPosInStream;
                if (distance) {
                    result = rStream.DoSeek(distance, kCurrent, uiPosInStream);
                    if (result == kNone && within) {
                        FilePosition uimoved = 0;
                        result = rStream.ReadAt(pBuffer, uiBufferSize, uiPosInStream, uimoved);
                        if (result != kNone) {
                            result = rStream.Read(pBuffer, uiBufferSize, uimoved);
                            if (result == kNone && uimoved)
                                result = rStream.DoSeek(-static_cast<__int64>(uimoved), kCurrent, uinewpos);
                        }
                    }
                    uiStartPosInStream = uinewpos;
                    uiEndPosInStream = uinewpos + uiBufferSize;
                    uiPosInStream = auiPosition;
                }
            } else {
                uiStartPosInStream = uiPosInStream;
                uiEndPosInStream = uiStartPosInStream + uiBufferSize;
            }
        }
    }
    if (result == kNone) {
        if (uiStartPosInStream < uiEndPosInStream && uiStartPosInStream <= auiPosition &&
            auiPosition < uiEndPosInStream) {
            apBuffer = static_cast<char*>(pBuffer) + (auiPosition - uiStartPosInStream);
            auiAvailBytes = uiEndPosInStream - auiPosition;
        } else {
            auiAvailBytes = 0;
        }
    }
    return result;
}
}
}   // namespace ns_BSResource_StreamBuffer_LockAtWrite

// @f4 0x141b94510  bsresource/bsresourcestream.h:462
namespace ns_BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_ReadAt {
namespace BSResourceNiBinaryStreamPrivate
{
    struct SBTraits // src: PC_PDB_2019 0x141b94510
    {
    };
}

template <class T, class RefCountPolicy> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    // src: PC_PDB_2019 0x141b94510. The enumerators describe the returned status.
    enum ErrorCode
    {
        kNone = 0,
        kUnsupported = 8
    };

    class Info;

    // src: RTTI. Member names describe stream metadata and operations.
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual uint64_t DoGetKey() const = 0;
        virtual ErrorCode DoGetInfo(Info&) const = 0;

    protected:
        enum { kWritable = 1 };
        unsigned int totalSize;
        unsigned int flags;
    };

    // src: RTTI. Virtual operation names come from the stream implementations.
    class Stream : public StreamBase
    {
    public:
        ErrorCode Read(void* buffer, uint64_t bytes, uint64_t& read) const
        {
            if (flags & kWritable)
                return kUnsupported;
            return DoRead(buffer, bytes, read);
        }

        ErrorCode ReadAt(void* buffer, uint64_t bytes, uint64_t position, uint64_t& read) const
        {
            if (flags & kWritable)
                return kUnsupported;
            return DoReadAt(buffer, bytes, position, read);
        }

    protected:
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual ErrorCode DoRead(void*, uint64_t, uint64_t&) const = 0;
        virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const = 0;
    };

    // src: PC_PDB_2019 0x141b94510
    template <class Traits>
    struct StreamBuffer : Traits
    {
        ErrorCode ReadAt(void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiRead);

        // src: PC_PDB_2019 0x141b94170
        ErrorCode LockAtRead(void*& apBuffer, uint64_t& auiAvailable, uint64_t auiPosition);

        enum Flags : unsigned int { kLocked = 1 }; // src: reasoned from the lock release.
        Stream& rStream;
        uint64_t uiStartPosInStream;
        uint64_t uiEndPosInStream;
        uint64_t uiPosInStream;
        unsigned int uiBufferSize;
        void* pBuffer;
        unsigned int uiFlags;
    };
}

// src: PC_PDB_2019 0x141b94510
template <>
BSResource::ErrorCode BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::ReadAt(
    void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiRead)
{
    ErrorCode result = kNone;
    uint64_t bytesRead;
    if (uiBufferSize == 0)
        bytesRead = 0;
    else
    {
        uint64_t totalRead = 0;
        uint64_t uiread = 0;
        // Q14: Keep the buffer address and size together as the lock outputs.
        struct BufferView
        {
            uint64_t size;
            void* data;
        };
        BufferView buffered;
        buffered.size = 0;
        buffered.data = 0;
        result = LockAtRead(buffered.data, buffered.size, auiPosition);
        uint64_t uiavail = buffered.size;
        uiread = uiavail < auiBytes ? uiavail : auiBytes;

        if (result == kNone)
        {
            const void* psrc = buffered.data;
            do
            {
                if (!uiread || !auiBytes)
                    break;

                if (uiavail)
                {
                    memcpy_s(apBuffer, static_cast<unsigned int>(auiBytes), psrc, uiread);
                    apBuffer = static_cast<unsigned char*>(apBuffer) + uiread;
                    totalRead += uiread;
                    auiBytes -= uiread;
                    uiavail = 0;
                }
                else if (auiBytes >= uiBufferSize)
                {
                    uint64_t alignedBytes = auiBytes - auiBytes % uiBufferSize;
                    result = rStream.ReadAt(apBuffer, alignedBytes, uiPosInStream, uiread);
                    if (result != kNone)
                        result = rStream.Read(apBuffer, alignedBytes, uiread);
                    uiPosInStream += uiread;
                    apBuffer = static_cast<unsigned char*>(apBuffer) + uiread;
                    totalRead += uiread;
                    auiBytes -= uiread;
                }
                else
                {
                    buffered.size = 0;
                    result = rStream.ReadAt(pBuffer, uiBufferSize, uiPosInStream, buffered.size);
                    if (result != kNone)
                        result = rStream.Read(pBuffer, uiBufferSize, buffered.size);
                    psrc = pBuffer;
                    uiavail = static_cast<unsigned int>(buffered.size);
                    if (buffered.size)
                    {
                        uiStartPosInStream = uiPosInStream;
                        uiPosInStream += buffered.size;
                        uiEndPosInStream = uiPosInStream;
                    }
                    uiread = uiavail < auiBytes ? uiavail : auiBytes;
                }
            } while (result == kNone);
        }

        uiFlags &= ~kLocked;
        bytesRead = totalRead;
    }
    auiRead = bytesRead;
    return result;
}
}   // namespace ns_BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_ReadAt

// @f4 0x141b947b0  bsresource/bsresourcestream.h:531
namespace ns_BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_WriteAt {
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;
namespace BSResourceNiBinaryStreamPrivate {
struct SBTraits {};
}
namespace BSResource {
enum ErrorCode { kNone, kUnsupported = 8 };
class Info;
class StreamBase {
public:
    virtual ~StreamBase();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual uint64_t DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info&);
    uint32_t totalSize;
    uint32_t flags;
};
class Stream : public StreamBase {
public:
    virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
    virtual ErrorCode DoRead(void*, uint64_t, uint64_t&) const = 0;
    virtual ErrorCode DoReadAt(void*, uint64_t, uint64_t, uint64_t&) const;
    virtual ErrorCode DoWrite(const void*, uint64_t, uint64_t&) const = 0;
};
template<class Traits>
struct StreamBuffer : Traits {
    ErrorCode LockAtWrite(void*&, uint64_t&, uint64_t);
    ErrorCode WriteAt(const void*, uint64_t, uint64_t, uint64_t&);
    Stream& rStream;
    uint64_t uiStartPosInStream;
    uint64_t uiEndPosInStream;
    uint64_t uiPosInStream;
    uint32_t uiBufferSize;
    void* pBuffer;
    uint32_t uiFlags;
};

template<>
// src: PC_PDB_2019 0x141b947b0
ErrorCode StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::WriteAt(
    const void* apBuffer, uint64_t auiPosition, uint64_t auiBytes, uint64_t& auiWrite)
{
    void*& buffer = pBuffer;
    // Q14: use one current-position reference across the lock and writes.
    uint64_t& position = uiPosInStream;
    uint64_t uiwritten = 0;
    uint64_t uiwrite = 0;
    void* pdest;
    const char* src = static_cast<const char*>(apBuffer);
    uint64_t remaining = auiBytes;
    uint64_t available;
    ErrorCode result;
    // Q14: the lock output ends before the separate flush output exists.
    {
        uint64_t uiavail = 0;
        pdest = 0;
        result = LockAtWrite(pdest, uiavail, auiPosition);
        if (result == kNone)
            available = uiavail;
    }
    if (result == kNone) {
        void* dest = pdest;
        do {
            if (!remaining)
                break;
            if (available) {
                uiwrite = available < remaining ? available : remaining;
                memcpy_s(dest, static_cast<uint32_t>(available), src, uiwrite);
                position += uiwrite;
                src += uiwrite;
                uiwritten += uiwrite;
                remaining -= uiwrite;
                available -= static_cast<uint32_t>(uiwrite);
            } else {
                uint64_t flushed = 0;
                result = (rStream.flags & 1) ? rStream.DoWrite(buffer, uiBufferSize, flushed) : kUnsupported;
                uiStartPosInStream = position;
                available = uiBufferSize;
                uiEndPosInStream = uiStartPosInStream + available;
                if (result == kNone && remaining >= available) {
                    uint64_t aligned = remaining - remaining % available;
                    if (aligned) {
                        result = (rStream.flags & 1) ? rStream.DoWrite(src, aligned, uiwrite) : kUnsupported;
                        if (result == kNone) {
                            position += uiwrite;
                            src += uiwrite;
                            uiwritten += uiwrite;
                            remaining -= uiwrite;
                            if (uiwrite == aligned) {
                                uiStartPosInStream = position;
                                uiEndPosInStream = uiStartPosInStream + uiBufferSize;
                                available = uiBufferSize;
                            } else {
                                uiStartPosInStream = position - position % uiBufferSize;
                                uiEndPosInStream = uiStartPosInStream + uiBufferSize;
                                available = static_cast<uint32_t>(uiEndPosInStream - position);
                            }
                        }
                    }
                }
                const uint64_t offset = position - uiStartPosInStream;
                dest = offset + static_cast<char*>(buffer);
            }
        } while (result == kNone);
    }
    uiFlags &= ~1u;
    auiWrite = uiwritten;
    return result;
}
}
}   // namespace ns_BSResource_StreamBuffer_BSResourceNiBinaryStreamPrivate_SBTraits_WriteAt
