// Functions of Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141897210  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:49
namespace ns_hkBufferedStreamWriter_ctor_hkBool {
void hkString_memSet(void* dst, int value, int size) throw();

class hkBool
{
public:
    operator bool() const { return m_bool != 0; }
    char m_bool;
};



class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString);
    virtual ~hkBufferedStreamWriter();

    hkStreamWriter* m_stream;           // 0x10
    char* m_buf;                        // 0x18
    int m_bufSize;                      // 0x20
    int m_bufCapacity;                  // 0x24
    hkBool m_ownBuffer;                 // 0x28
};

// src: PC_PDB_2019 0x141897210
hkBufferedStreamWriter::hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString)
{
    m_stream = 0;
    m_buf = (char*)mem;
    m_bufSize = 0;
    m_bufCapacity = memoryIsString ? memSize - 1 : memSize;
    m_ownBuffer.m_bool = 0;
    if (memoryIsString)
        hkString_memSet(mem, 0, memSize);
}
}   // namespace ns_hkBufferedStreamWriter_ctor_hkBool

// @f4 0x141897270  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:57
namespace ns_hkBufferedStreamWriter_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }
    static void alignedFree(hkMemoryAllocator& allocator, void* p) throw();

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};


class hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};


class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual ~hkBufferedStreamWriter() throw();
    virtual void flush() throw();

    hkStreamWriter* m_stream;           // 0x10
    char* m_buf;                        // 0x18
    int m_bufSize;                      // 0x20
    int m_bufCapacity;                  // 0x24
    bool m_ownBuffer;                   // 0x28
};

// src: PC_PDB_2019 0x141897270
hkBufferedStreamWriter::~hkBufferedStreamWriter() throw()
{
    hkBufferedStreamWriter::flush();
    if (m_stream)
        m_stream->removeReference();
    if (m_ownBuffer)
    {
        char* buf = m_buf;
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), buf);
    }
}
}   // namespace ns_hkBufferedStreamWriter_dtor

// @f4 0x141897310  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:94
struct Object
{
    uint8_t unk00[0x18];
    uint8_t* data;
    int position;
    int capacity;
};

void hkString_memCpy(void* destination, const void* source, uint32_t size);
int hkBufferedStreamWriter_flushBuffer(Object* buffer);

int hkBufferedStreamWriter_write(Object* buffer, const uint8_t* source, int size)
{
    int remaining = size;
    int available = buffer->capacity - buffer->position;

    while (remaining > available)
    {
        hkString_memCpy(buffer->data + buffer->position, source, available);
        buffer->position += available;
        int oldPosition = buffer->position;
        source += available;
        remaining -= available;
        if (hkBufferedStreamWriter_flushBuffer(buffer) != oldPosition)
        {
            return size - remaining;
        }
        available = buffer->capacity - buffer->position;
    }

    hkString_memCpy(buffer->data + buffer->position, source, remaining);
    buffer->position += remaining;
    return size;
}

// @f4 0x1418973c0  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:122
namespace ns_hkBufferedStreamWriter_flush {
class hkClass;





class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual void flush();

protected:
    int flushBuffer();

    hkStreamWriter* m_stream;
    char*           m_buf;
    int             m_bufSize;
    int             m_bufCapacity;
    hkBool          m_ownBuffer;
};

// src: PC_PDB_2019 0x1418973c0
void hkBufferedStreamWriter::flush()
{
    flushBuffer();
    if (m_stream)
    {
        m_stream->flush();
    }
}
}   // namespace ns_hkBufferedStreamWriter_flush

// @f4 0x1418973f0  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:131
namespace ns_hkBufferedStreamWriter_isOk {
struct hkStreamWriter
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual uint8_t* isOk(uint8_t* out);
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    hkStreamWriter* provider;
    uint64_t unk18;
    uint32_t firstCount;
    uint32_t secondCount;
};

uint8_t* hkBufferedStreamWriter_isOk(Container* container, uint8_t* result)
{
    uint8_t local;
    uint8_t* found;
    hkStreamWriter* provider = container->provider;

    if (provider != 0)
    {
        found = provider->isOk(&local);
    }
    else
    {
        uint32_t count = container->firstCount;
        uint32_t other = container->secondCount;
        local = (count != other);
        found = &local;
    }

    *result = *found;
    return result;
}
}   // namespace ns_hkBufferedStreamWriter_isOk

// @f4 0x141897450  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:138
namespace ns_hkBufferedStreamWriter_seekTellSupported {
struct Provider
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* m_parentIndices_m_data;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    Provider* provider;
};


bool* hkBufferedStreamWriter_seekTellSupported(Holder* holder, bool* result)
{
    Provider* provider = holder->provider;
    bool localFlag;
    bool* found;

    if (provider != 0)
    {
        void** vtable = (void**)provider->unk00;
        found = ((bool* (*)(Provider*, bool*))vtable[7])(provider, &localFlag);
    }
    else
    {
        localFlag = true;
        found = &localFlag;
    }

    *result = *found;
    return result;
}
}   // namespace ns_hkBufferedStreamWriter_seekTellSupported

// @f4 0x1418974a0  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:145
namespace ns_hkBufferedStreamWriter_seek {
// hkBufferedStreamWriter_seek: 155 bytes, hkBufferedStreamWriter, virtual function slot 8.
// Real name (PC_PDB_2019): hkBufferedStreamWriter::seek
// Declaration: virtual hkResult hkBufferedStreamWriter::seek(int relOffset, hkStreamWriter::SeekWhence whence)
// Decorated: ?seek@hkBufferedStreamWriter@@UEAA?AUhkResult@@HW4SeekWhence@hkStreamWriter@@@Z
// Original source file: Havok/Common/Base/System/Io/Writer/Buffered/hkBufferedStreamWriter.cpp
// Tag it: // src: PC_PDB_2019 0x1418974a0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1418974a0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`





class hkClass;
class hkStatisticsCollector;


// src: PC_PDB_2019 0x1418974a0
class hkBufferedStreamWriter : public hkStreamWriter
{
public:
    virtual hkResult seek(int relOffset, SeekWhence whence);

protected:
    int flushBuffer();

    hkStreamWriter* m_stream;           // 10
    char* m_buf;                        // 18
    int m_bufSize;                      // 20
    int m_bufCapacity;                  // 24
    hkBool m_ownBuffer;                 // 28
};

hkResult hkBufferedStreamWriter::seek(int relOffset, SeekWhence whence)
{
    if (m_stream)
    {
        flushBuffer();
        return m_stream->seek(relOffset, whence);
    }
    else
    {
        int absOffset = -1;
        switch (whence)
        {
        case STREAM_SET:
            absOffset = relOffset;
            break;
        case STREAM_CUR:
            absOffset = m_bufSize + relOffset;
            break;
        case STREAM_END:
            absOffset = m_bufSize - relOffset;
            break;
        default:
            break;
        }
        hkResult result = HK_SUCCESS;
        if (absOffset < 0)
        {
            absOffset = 0;
            result = HK_FAILURE;
        }
        else if (absOffset > m_bufCapacity)
        {
            result = HK_FAILURE;
            absOffset = m_bufCapacity;
        }
        m_bufSize = absOffset;
        return result;
    }
}
}   // namespace ns_hkBufferedStreamWriter_seek

// @f4 0x141897550  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:185
struct VirtualSource
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual int32_t unk48() = 0;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    VirtualSource* source;
    uint64_t unk18;
    int32_t value;
};

int32_t hkBufferedStreamWriter_tell(Owner* owner)
{
    int32_t delta;
    if (owner->source != 0) {
        delta = owner->source->unk48();
        if (delta < 0)
            return -1;
    } else {
        delta = 0;
    }
    return owner->value + delta;
}

// @f4 0x141897590  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:195
unsigned char* hkBufferedStreamWriter_isBuffered(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x1418975a0  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:70
// Push the accumulated write buffer out through the wrapped stream. The buffer is handed to the
// stream in chunks, each chunk starting where the previous write stopped, until the whole buffer
// has been accepted. A write that accepts nothing stops the flush and reports the partial count
// without clearing the buffer, so the unwritten tail is still there for the caller. A fully
// flushed buffer is reset to an empty length.
// src: PC_PDB_2019 0x1418975a0




class hkBufferedStreamWriter : public hkStreamWriter {
public:
    hkStreamWriter* m_stream;
    char* m_buf;
    int m_bufSize;
    int m_bufCapacity;
    hkBool m_ownBuffer;

protected:
    int flushBuffer();
};

int hkBufferedStreamWriter::flushBuffer() {
    if (m_stream != NULL) {
        const int iSize = m_bufSize;
        int iTotal = 0;

        while (iTotal < iSize) {
            const int iWritten = m_stream->write(m_buf + iTotal, iSize - iTotal);
            iTotal += iWritten;
            if (iWritten == 0) {
                return iTotal;
            }
        }

        m_bufSize = 0;
        return iTotal;
    }

    return 0;
}

// @f4 0x141897610  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkBufferedStreamWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141897660
namespace ns_hkBufferedStreamWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkBufferedStreamWriter_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkBufferedStreamWriter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBufferedStreamWriter_scalar_deleting_dtor

// @f4 0x1418976c0  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.h:55
extern unsigned char hkBufferedStreamWriterClass[];

void* hkBufferedStreamWriter_getClassType()
{
    return hkBufferedStreamWriterClass;
}

// @f4 0x142ae21d0  Havok/common/base/system/io/writer/buffered/hkBufferedStreamWriter.cpp:25
extern unsigned char hkBufferedStreamWriterClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkBufferedStreamWriterClass()
{
    hkClass_ctor(hkBufferedStreamWriterClass, "hkBufferedStreamWriter", 0, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
