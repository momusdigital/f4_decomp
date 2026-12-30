// Functions of Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkStreamReader.h"
#include "types/hkSeekableStreamReader.h"

// @f4 0x141749970  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:44
namespace ns_hkBufferedStreamReader_ctor {
struct hkBufferedStreamReader;
struct hkStreamReader;

struct hkBufferedStreamReader
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m_stream; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct hkStreamReader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void read();
    virtual void skip();
    virtual void peek();
    virtual void* isSeekTellSupported(hkStreamReader*, int);
};

extern unsigned char hkBufferedStreamReader_vftable[];
void hkBufferedStreamReader_Buffer_ctor(void*, int);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

hkBufferedStreamReader* hkBufferedStreamReader_ctor(hkBufferedStreamReader* apArg1, hkStreamReader* s, int bufSize)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m_stream = s;
    apArg1->m0 = hkBufferedStreamReader_vftable;
    apArg1->m18 = (s->isSeekTellSupported(s, bufSize));
    hkBufferedStreamReader_Buffer_ctor(&apArg1->m20, bufSize);
    HkAddReference(apArg1->m_stream);
    return apArg1;
}
}   // namespace ns_hkBufferedStreamReader_ctor

// @f4 0x1417499f0  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:51
namespace ns_hkBufferedStreamReader_dtor {
struct hkBufferedStreamReader;

struct hkBufferedStreamReader
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkBufferedStreamReader_vftable[];
void hkBufferedStreamReader_Buffer_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkBufferedStreamReader_dtor(hkBufferedStreamReader* apArg1)
{
    apArg1->m0 = hkBufferedStreamReader_vftable;
    HkRemoveReference(apArg1->m10);
    hkBufferedStreamReader_Buffer_dtor(&apArg1->m20);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkBufferedStreamReader_dtor

// @f4 0x141749a70  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:82
namespace ns_hkBufferedStreamReader_read {
struct hkBufferedStreamReader
{
    uint64_t unk00;
    uint64_t unk08;
    void* reader;
    uint64_t unk18;
    uint8_t* buffer;
    int32_t position;
    int32_t end;
    int32_t capacity;
};
void hkString_memCpy(void*,const void*,uint32_t);
int32_t refillBuffer(void* reader, uint8_t* buffer, int32_t capacity);

int32_t hkBufferedStreamReader_read(hkBufferedStreamReader* stream, uint8_t* buf, int32_t nbytes)
{
    int32_t available = stream->end - stream->position;
    int32_t remaining = nbytes;
    int32_t totalRead = 0;

    if (nbytes > available) {
        do {
            hkString_memCpy((void*)(buf + totalRead), (const void*)(stream->buffer + stream->position), available);
            remaining -= available;
            totalRead += available;
            stream->position = 0;
            stream->end = 0;
            available = refillBuffer(stream->reader, stream->buffer, stream->capacity);
            if (available == 0)
                return totalRead;
            stream->end = available;
        } while (remaining > available);
    }

    hkString_memCpy((void*)(buf + totalRead), (const void*)(stream->buffer + stream->position), remaining);
    stream->position += remaining;
    return totalRead + remaining;
}
}   // namespace ns_hkBufferedStreamReader_read

// @f4 0x141749b20  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:120
namespace ns_hkBufferedStreamReader_skip {
class hkStreamReader {
public:
    virtual ~hkStreamReader();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void read();
    virtual int skip(int nbytes);   // 30
};
int refillBuffer(hkStreamReader* sr, char* buf, int nbytes);   // refillBuffer (static)
class hkBufferedStreamReader : public hkStreamReader {
public:
    virtual int skip(int nbytes);
    uint64_t unk08;
    hkStreamReader* m_stream;   // 10
    uint64_t m_seekStream;
    struct Buffer {
        char* begin;     // 20
        int current;     // 28
        int size;        // 2c
        int capacity;    // 30
    } m_buf;
};

// src: PC_PDB_2019 0x141749b20
int hkBufferedStreamReader::skip(int nbytes) {
    int buffered = m_buf.size - m_buf.current;
    int skipped = 0;
    if (nbytes > buffered) {
        m_buf.current = 0;
        m_buf.size = 0;
        nbytes -= buffered;
        int toSkip = nbytes / 512;
        int n = m_stream->skip(toSkip);
        if (n < toSkip)
            return n + buffered;
        nbytes -= toSkip;
        skipped = toSkip + buffered;
        buffered = refillBuffer(m_stream, m_buf.begin, m_buf.capacity);
        m_buf.size = buffered;
    }
    int n = nbytes < buffered ? nbytes : buffered;
    m_buf.current += n;
    return n + skipped;
}
}   // namespace ns_hkBufferedStreamReader_skip

// @f4 0x141749bd0  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:165
namespace ns_hkBufferedStreamReader_peek {
int refillBuffer(hkStreamReader* stream, void* buf, int n);   // refillBuffer

namespace hkMemUtil
{
    void memCpy(void* dst, const void* src, int nbytes);
    void memMove(void* dst, const void* src, int nbytes);
}



class hkBufferedStreamReader : public hkSeekableStreamReader
{
public:
    virtual int peek(void* buf, int nbytes);

    enum { BUFFER_ALIGN = 512 };

    struct Buffer
    {
        char* m_data;
        int m_current;
        int m_valid;
        int m_capacity;
    };

    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    Buffer m_buf;
};

// src: PC_PDB_2019 0x141749bd0
int hkBufferedStreamReader::peek(void* buf, int nbytes)
{
    if (nbytes > m_buf.m_capacity - BUFFER_ALIGN)
        return -1;

    if (m_buf.m_current + nbytes > m_buf.m_valid)
    {
        int nleft = m_buf.m_valid - m_buf.m_current;
        int newStart = BUFFER_ALIGN - (nleft % BUFFER_ALIGN);
        if (newStart != m_buf.m_current && nleft != 0)
            hkMemUtil::memMove(m_buf.m_data + newStart, m_buf.m_data + m_buf.m_current, nleft);
        m_buf.m_current = newStart;
        m_buf.m_valid = newStart + nleft;
        m_buf.m_valid += refillBuffer(m_stream, m_buf.m_data + m_buf.m_valid, m_buf.m_capacity - m_buf.m_valid);
    }

    int n = m_buf.m_valid - m_buf.m_current;
    if (nbytes < n)
        n = nbytes;
    hkMemUtil::memCpy(buf, m_buf.m_data + m_buf.m_current, n);
    return n;
}
}   // namespace ns_hkBufferedStreamReader_peek

// @f4 0x141749cc0  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:159
namespace ns_hkBufferedStreamReader_isOk {
struct Object;
struct hkStreamReader;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    hkStreamReader* m10; // +0x10
    uint8_t pad18[0x10];
    int m28; // +0x28
    int m2c; // +0x2c
};

struct hkStreamReader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual Object3* isOk(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};


void* hkBufferedStreamReader_isOk(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m28 == apArg1->m2c)
    {
        if (apArg1->m10->isOk(&tmp)->m0 == 0)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkBufferedStreamReader_isOk

// @f4 0x141749d10  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:200
namespace ns_hkBufferedStreamReader_isSeekTellSupported {
struct hkBufferedStreamReader;

struct hkBufferedStreamReader
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


hkBufferedStreamReader* hkBufferedStreamReader_isSeekTellSupported(hkBufferedStreamReader* apArg1)
{
    return (apArg1->m18 != 0 ? apArg1 : 0);
}
}   // namespace ns_hkBufferedStreamReader_isSeekTellSupported

// @f4 0x141749d30  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:205
namespace ns_hkBufferedStreamReader_seek {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

enum hkSeekableStreamReader_SeekWhence
{
    SeekWhence_begin,
    SeekWhence_current,
    SeekWhence_end
};

struct hkResult
{
    uint64_t result;
};


struct hkSeekableStreamReader
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk();
    virtual void read();
    virtual void skip();
    virtual void peek();
    virtual void isSeekTellSupported();
    virtual void seek(int offset, hkSeekableStreamReader_SeekWhence whence);
};

struct hkBufferedStreamReaderBuffer
{
    uint8_t unknown000[0x8];
};

struct hkBufferedStreamReader
{
    hkSeekableStreamReader unknown000;
    uint8_t unknown008[0x8];
    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    uint8_t isOk[0x8];
    hkBufferedStreamReaderBuffer unknown028;
};

hkResult hkBufferedStreamReader_seek(hkBufferedStreamReader* object, uint64_t offset, hkSeekableStreamReader_SeekWhence whence)
{
    object->unknown028 = hkBufferedStreamReaderBuffer();
    object->m_seekStream->seek((int)offset, whence);
    hkResult result;
    result.result = offset;
    return result;
}
}   // namespace ns_hkBufferedStreamReader_seek

// @f4 0x141749d60  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:213






class hkBufferedStreamReader : public hkSeekableStreamReader {
public:
    // The read-ahead buffer: bytes, read position, bytes held, capacity.
    struct Buffer {
        char* m_data;
        int m_position;
        int m_count;
        int m_capacity;
    };

    virtual int tell() const;

    hkStreamReader* m_stream;
    hkSeekableStreamReader* m_seekStream;
    Buffer m_buf;
};

// src: PC_PDB_2019 0x141749d60
int hkBufferedStreamReader::tell() const
{
    int childPos = m_seekStream->tell();
    if (childPos >= 0)
        return childPos - m_buf.m_count + m_buf.m_position;
    return -1;
}

// @f4 0x141749da0  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:30
namespace ns_hkBufferedStreamReader_Buffer_ctor {
// addr: 0x141749da0
// src: reasoned from aligned heap allocation and buffer initialization

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkMemoryRouter_alignedAlloc(void* allocator, int size, int alignment);

struct MemoryRouter
{
    uint8_t pad00[0x58];
    void* heap;
};

struct Buffer
{
    char* begin;
    int current;
    int size;
    int capacity;
};

Buffer* hkBufferedStreamReader_Buffer_ctor(Buffer* self, int cap)
{
    MemoryRouter* router = (MemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    self->begin = (char*)hkMemoryRouter_alignedAlloc(router->heap, cap, 0x40);
    self->current = 0;
    self->size = 0;
    self->capacity = cap;
    return self;
}
}   // namespace ns_hkBufferedStreamReader_Buffer_ctor

// @f4 0x141749df0  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:35
namespace ns_hkBufferedStreamReader_Buffer_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkBufferedStreamReader_Buffer_dtor(uint64_t *self)
{
  uint64_t value1;
  int64_t value2;

  value1 = *self;
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkBufferedStreamReader_Buffer_dtor

// @f4 0x141749e20  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.cpp:56
namespace ns_refillBuffer {
struct hkStreamReader;
struct Object2;

struct hkStreamReader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual Object2* isOk(void*, int);
    virtual int read(void*, int);
};

struct Object2
{
    unsigned char m0; // +0x0
};


int refillBuffer(hkStreamReader* apArg1, void* buf, int nbytes)
{
    __int64 tmp;
    Object2* result = (Object2*)(apArg1->isOk(&tmp, nbytes));
    if (result->m0 == 0)
    {
        return 0;
    }
    int value5 = nbytes;
    int value6 = 0;
    if (nbytes != 0)
    {
        int cur = nbytes;
        int cur2 = 0;
        int result2;
        do
        {
            result2 = apArg1->read((uint8_t*)buf + (__int64)cur2, cur);
            if ((int)result2 <= 0)
            {
                return cur2;
            }
            cur = cur - result2;
            cur2 = cur2 + result2;
        } while ((cur) != 0);
        value5 = cur;
        value6 = cur2;
    }
    return value6;
}
}   // namespace ns_refillBuffer

// @f4 0x141749ed0  Havok/common/base/memory/router/hkMemoryRouter.h:304
namespace ns_hkAlignedAllocate_char {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

void hkMemoryRouter_alignedAlloc(void* threadData, uint32_t index, uint32_t value);

struct ThreadContext
{
    uint64_t m_data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* data;
};

void hkAlignedAllocate_char(uint32_t alignment, uint32_t numberOfObjects)
{
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    hkMemoryRouter_alignedAlloc(context->data, numberOfObjects, alignment);
}
}   // namespace ns_hkAlignedAllocate_char

// @f4 0x141749f10  Havok/common/base/memory/router/hkMemoryRouter.h:312
namespace ns_hkAlignedDeallocate_char {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_char(uint64_t ptr)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(ptr));
  return;
}
}   // namespace ns_hkAlignedDeallocate_char

// @f4 0x141749f70  Havok/common/base/system/io/reader/buffered/hkBufferedStreamReader.h:26
namespace ns_hkBufferedStreamReader_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkBufferedStreamReader_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkBufferedStreamReader_operator_delete

// @f4 0x141749fc0  Havok/common/base/system/io/reader/hkStreamReader.h:53
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkSeekableStreamReader_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14174a010
namespace ns_hkBufferedStreamReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkBufferedStreamReader_dtor(void* self);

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
    hkBufferedStreamReader_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBufferedStreamReader_scalar_deleting_dtor

// @f4 0x14174a070
namespace ns_hkSeekableStreamReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSeekableStreamReader_scalar_deleting_dtor

// @f4 0x14174a0d0  Havok/common/base/system/io/reader/hkStreamReader.h:55
// src: PC_PDB_2019 0x14174a0d0  virtual hkSeekableStreamReader* hkSeekableStreamReader::isSeekTellSupported()
struct hkSeekableStreamReader_isSeekTellSupported
{
    hkSeekableStreamReader_isSeekTellSupported();
};

hkSeekableStreamReader_isSeekTellSupported::hkSeekableStreamReader_isSeekTellSupported()
{
}
