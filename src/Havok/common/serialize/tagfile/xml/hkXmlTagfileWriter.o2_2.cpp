// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "shared/ByteBuffer.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417f1070  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
int hkMath_max2_int_int_hkXmlTagfileWriter(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x1417f1c40  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_hkDataObject_Handle_int_HandleOps_reserve(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter(State* self, uint32_t nelem)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (nelem != 0)
        hkMapBase_hkDataObject_Handle_int_HandleOps_reserve(self, &hkContainerHeapAllocator_s_alloc, nelem);

    return self;
}
}   // namespace ns_hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter

// @f4 0x1417f1c80  Havok/common/base/container/pointermap/hkMap.h:220
void hkMapBase_hkDataObject_Handle_int_HandleOps_ctor(void*);

void* hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_ctor_hkXmlTagfileWriter_2(void* apArg1)
{
    hkMapBase_hkDataObject_Handle_int_HandleOps_ctor(apArg1);
    return apArg1;
}

// @f4 0x1417f1cc0  Havok/common/base/container/pointermap/hkMap.cxx:33
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_ctor {
void hkMapBase_hkDataObject_Handle_int_HandleOps_init(void*);

void* hkMapBase_hkDataObject_Handle_int_HandleOps_ctor(void* apArg1)
{
    hkMapBase_hkDataObject_Handle_int_HandleOps_init(apArg1);
    return apArg1;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_ctor

// @f4 0x1417f1d90  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:137
namespace ns_Indenter_ctor_int {
struct Indenter;
struct Object2;

struct Indenter
{
    void* m_indent_m_data; // +0x0
    int m_indent_m_size; // +0x8
    int m_indent_m_capacityAndFlags; // +0xc
    int m_indentStep; // +0x10
    unsigned char m_value; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Indenter*, int);

Indenter* Indenter_ctor_int(Indenter* apArg1, int step, char what)
{
    apArg1->m_indent_m_capacityAndFlags = 0x80000000;
    apArg1->m_indent_m_data = 0;
    (&apArg1->m_indentStep)[0] = step;
    (&apArg1->m_indent_m_size)[0] = 0;
    apArg1->m_value = what;
    if (apArg1->m_indent_m_size == ((&apArg1->m_indent_m_capacityAndFlags)[0] & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 1);
    }
    auto t1 = apArg1->m_indent_m_size;
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg1->m_indent_m_data + (__int64)t1);
    sub->m0 = 0;
    return apArg1;
}
}   // namespace ns_Indenter_ctor_int

// @f4 0x1417f1ed0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataClass_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f1ed0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataClass_hkContainerHeapAllocator_dtor

// @f4 0x1417f1f60
namespace ns_Context_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void SeenObjects_dtor(uint64_t* object);

struct Context {
    void* m_indenter_m_indent_m_data;
    uint32_t m_indenter_m_indent_m_size;
    int32_t m_indenter_m_indent_m_capacityAndFlags;
    uint64_t unk10;
    uint64_t m_seenObjects_m_objectIndexFromHandle_m_elem;
};

void Context_dtor(Context* buffer)
{
    SeenObjects_dtor(&buffer->m_seenObjects_m_objectIndexFromHandle_m_elem);

    int32_t count = buffer->m_indenter_m_indent_m_capacityAndFlags;
    buffer->m_indenter_m_indent_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_indenter_m_indent_m_data, bytes);
    }
    buffer->m_indenter_m_indent_m_data = 0;
    buffer->m_indenter_m_indent_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_Context_dtor

// @f4 0x1417f1fc0
namespace ns_Indenter_dtor_hkXmlTagfileWriter {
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

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void Indenter_dtor_hkXmlTagfileWriter(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_Indenter_dtor_hkXmlTagfileWriter
