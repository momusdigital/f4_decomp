// Functions of Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x1419347d0  Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter.cpp:14
// src: PC_PDB_2019 0x1419347d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    hkOffsetOnlyStreamWriter();

    int m_offset;   // 10
    int m_eofOffset;   // 14
};

hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter()
    : m_offset(0), m_eofOffset(0)
{
}

// @f4 0x141934800  Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter.cpp:18
unsigned char* hkOffsetOnlyStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141934810  Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter.cpp:23
namespace ns_hkOffsetOnlyStreamWriter_write {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    int m_offset;
    int m_eofOffset;

    virtual int write(const void* source, int count);
};

int hkOffsetOnlyStreamWriter_write(hkOffsetOnlyStreamWriter* object, const void* source, int n)
{
    int eofOffset = object->m_eofOffset;
    object->m_offset += n;
    if (object->m_offset > eofOffset)
        eofOffset = object->m_offset;
    object->m_eofOffset = eofOffset;
    return n;
}
}   // namespace ns_hkOffsetOnlyStreamWriter_write

// @f4 0x141934830  Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter.cpp:30
unsigned char* hkOffsetOnlyStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141934840  Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter.cpp:35
struct Gauge
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t current;
    int32_t maximum;
};

int32_t* hkOffsetOnlyStreamWriter_seek(Gauge* gauge, int32_t* out, int32_t value, uint32_t mode)
{
    switch (mode)
    {
    case 0:
        gauge->current = value;
        break;
    case 1:
        gauge->current += value;
        break;
    case 2:
        gauge->current = gauge->maximum - value;
        break;
    }
    int32_t max = gauge->maximum;
    *out = 0;
    if (gauge->current > max)
        max = gauge->current;
    gauge->maximum = max;
    return out;
}

// @f4 0x141934890  Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter.cpp:56
// src: PC_PDB_2019 0x141934890  virtual int hkOffsetOnlyStreamWriter::tell() const
struct hkOffsetOnlyStreamWriter_tell
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    int get() const;
};

int hkOffsetOnlyStreamWriter_tell::get() const
{
    return value;
}

// @f4 0x1419348a0  Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkOffsetOnlyStreamWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419348f0
namespace ns_hkOffsetOnlyStreamWriter_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkOffsetOnlyStreamWriter_scalar_deleting_dtor
