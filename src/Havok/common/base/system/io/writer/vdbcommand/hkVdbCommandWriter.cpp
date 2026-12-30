// Functions of Havok/common/base/system/io/writer/vdbcommand/hkVdbCommandWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/ByteBuffer.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141a9e000  Havok/common/base/system/io/writer/vdbcommand/hkVdbCommandWriter.cpp:29
namespace ns_hkVdbCommandWriter_flush {
struct hkVdbCommandWriter
{
    char pad00[0x28];
    int unk28;
};

void hkVdbCommandWriter_writeCommand(hkVdbCommandWriter* self, uint8_t flag);

void hkVdbCommandWriter_flush(hkVdbCommandWriter* self)
{
    if (self->unk28 != 0)
        hkVdbCommandWriter_writeCommand(self, 1);
}
}   // namespace ns_hkVdbCommandWriter_flush

// @f4 0x141a9e020  Havok/common/base/system/io/writer/vdbcommand/hkVdbCommandWriter.cpp:24
namespace ns_hkVdbCommandWriter_dtor {
struct Object;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
extern const void* const hkVdbCommandWriter_vftable[];
extern const void* const hkBaseObject_vftable[];
void hkVdbCommandWriter_flush(Object*);

struct hkVdbCommandWriter {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkVdbCommandWriter_dtor(hkVdbCommandWriter* writer)
{
    writer->vtable = hkVdbCommandWriter_vftable;
    hkVdbCommandWriter_flush(reinterpret_cast<Object*>(writer));

    int32_t count = writer->count;
    writer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->bufFree(writer->data, bytes);
    }
    writer->data = 0;
    writer->count = static_cast<int32_t>(0x80000000u);
    writer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkVdbCommandWriter_dtor

// @f4 0x141a9e090  Havok/common/base/system/io/writer/vdbcommand/hkVdbCommandWriter.cpp:37
namespace ns_hkVdbCommandWriter_isOk {
struct Object;
struct hkStreamWriter;

struct Object
{
    uint8_t pad0[0x20];
    hkStreamWriter* m20; // +0x20
};

struct hkStreamWriter
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isOk(void*);
};


void* hkVdbCommandWriter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m20->isOk(apArg2);
    return apArg2;
}
}   // namespace ns_hkVdbCommandWriter_isOk

// @f4 0x141a9e0c0  Havok/common/base/system/io/writer/vdbcommand/hkVdbCommandWriter.cpp:45

template <class T> static inline T min2(T a, T b) { return a < b ? a : b; }


class hkVdbCommandWriter : public hkStreamWriter
{
public:
    virtual int write(const void* buf, int nbytes);
    char* m_buffer;        // +0x10
    int m_bufferSize;      // +0x18
    int m_bufferCapacity;  // +0x1c
    hkStreamWriter* m_owner;         // +0x20
    int m_writePos;        // +0x28
protected:
    void writeCommand(hkBool endOfCommand);
};

int hkVdbCommandWriter::write(const void* buf, int nbytes)
{
    int written = 0;
    while (written != nbytes)
    {
        int n = min2(m_bufferSize - m_writePos, nbytes - written);
        if (n)
        {
            for (int i = 0; i < n; i++)
                m_buffer[m_writePos + i] = ((const char*)buf + written)[i];
            written += n;
            m_writePos += n;
        }
        else
        {
            writeCommand(false);
        }
    }
    return written;
}

// @f4 0x141a9e270  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_char_hkContainerDebugAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;

void hkArray_char_hkContainerDebugAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_char_hkContainerDebugAllocator_dtor

// @f4 0x141a9e2d0  Havok/common/base/system/io/writer/vdbcommand/hkVdbCommandWriter.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkVdbCommandWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a9e320
namespace ns_hkVdbCommandWriter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVdbCommandWriter_dtor(void* self);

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
    hkVdbCommandWriter_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkVdbCommandWriter_scalar_deleting_dtor

// @f4 0x141a9e390  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_char_hkContainerDebugAllocator_clearAndDeallocate {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;

void hkArray_char_hkContainerDebugAllocator_clearAndDeallocate(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerDebugAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_char_hkContainerDebugAllocator_clearAndDeallocate
