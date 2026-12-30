// Functions of Havok/cloth/cloth/buffer/shadow/hclShadowBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "fields/hclShadowBuffer.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141fadfa0  Havok/cloth/cloth/buffer/shadow/hclShadowBuffer.cpp:21
namespace ns_hclShadowBuffer_ctor {

class hclShadowBufferDefinition {
public:
    void* vftable;
    mutable union RefAndFlags {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    } m_ref;
    uint32_t pad0c;
    char pad10[0x10];
    uint32_t m_numVertices;
    uint32_t m_numTriangles;
    char pad28[0x20];
    uint16_t* m_triangleIndices;
    uint32_t m_triangleIndicesSize;
    uint32_t m_triangleIndicesCap;
    bool m_shadowPositions;
    bool m_shadowNormals;
    bool m_shadowTangents;
    bool m_shadowBiTangents;
    char pad5c[4];
};


struct hclTriangleBuffer {
    uint16_t* m_bufferStart;
    uint32_t m_numElements;
    volatile uint8_t m_stride;
    volatile uint8_t m_format;
    uint8_t pad0e[2];
};

class hclBuffer {
public:
    hclBuffer();
    virtual ~hclBuffer();

    uint64_t pad08;
    void* m_positionsData;
    uint32_t m_positionsCount;
    uint8_t m_positionsStride;
    uint8_t pad1d[3];
    uint32_t m_positionsSlot;
    uint32_t pad24;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    char pad80[0x90];
};

class hclShadowBuffer : public hclBuffer {
public:
    const hclShadowBufferDefinition* m_definition;
    uint64_t pad118;

    hclShadowBuffer(const hclShadowBufferDefinition* bufferDefinition);
};

// src: PC_PDB_2019 0x141fadfa0
hclShadowBuffer::hclShadowBuffer(const hclShadowBufferDefinition* bufferDefinition)
    : hclBuffer(), m_definition(bufferDefinition) {
    if (bufferDefinition->m_ref.m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = bufferDefinition->m_ref.m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&bufferDefinition->m_ref.m_memSizeAndRefCount, newVal, oldVal) != oldVal);
    }

    uint32_t numVertices = bufferDefinition->m_numVertices;

    if (bufferDefinition->m_shadowPositions) {
        m_positionsData = 0;
        m_positionsCount = numVertices;
        m_positionsStride = 16;
        m_positionsSlot = 1;
    } else {
        m_positionsData = 0;
        m_positionsCount = 0;
    }

    if (bufferDefinition->m_shadowNormals) {
        m_normals.m_bufferStart = 0;
        m_normals.m_numElements = numVertices;
        m_normals.m_stride = 16;
        m_normals.m_flags = 1;
    } else {
        m_normals.m_bufferStart = 0;
        m_normals.m_numElements = 0;
    }

    if (bufferDefinition->m_shadowTangents) {
        m_tangents.m_bufferStart = 0;
        m_tangents.m_numElements = numVertices;
        m_tangents.m_stride = 16;
        m_tangents.m_flags = 1;
    } else {
        m_tangents.m_bufferStart = 0;
        m_tangents.m_numElements = 0;
    }

    if (bufferDefinition->m_shadowBiTangents) {
        m_biTangents.m_bufferStart = 0;
        m_biTangents.m_numElements = numVertices;
        m_biTangents.m_stride = 16;
        m_biTangents.m_flags = 1;
    } else {
        m_biTangents.m_bufferStart = 0;
        m_biTangents.m_numElements = 0;
    }

    if (bufferDefinition->m_numTriangles > 0) {
        uint16_t* triangleIndices = bufferDefinition->m_triangleIndices;
        m_triangles.m_stride = 6;
        m_triangles.m_bufferStart = triangleIndices;
        m_triangles.m_numElements = bufferDefinition->m_numTriangles;
        m_triangles.m_format = 1;
    } else {
        m_triangles.m_numElements = 0;
        m_triangles.m_bufferStart = 0;
    }
}
}   // namespace ns_hclShadowBuffer_ctor

// @f4 0x141fae0b0  Havok/cloth/cloth/buffer/shadow/hclShadowBuffer.cpp:15
namespace ns_hclShadowBuffer_dtor {

// Base-class destructor.
void hclBuffer_dtor(void* object);

class hclShadowBuffer
{
public:
    virtual ~hclShadowBuffer();

    char data[0x108];
    hkReferencedObject* m_buffer; // 110
};

// src: RTTI hclShadowBuffer
hclShadowBuffer::~hclShadowBuffer()
{
    m_buffer->removeReference();
    hclBuffer_dtor(this);
}
}   // namespace ns_hclShadowBuffer_dtor

// @f4 0x141fae120  Havok/cloth/cloth/buffer/shadow/hclShadowBuffer.cpp:101
struct Layout {
    char pad00[0x20];
    int32_t count;
    char pad24[0x34];
    uint8_t c58; uint8_t c59; uint8_t c5a; uint8_t c5b;
};
struct Owner { char pad00[0x110]; Layout* layout; };
int32_t hclShadowBuffer_getRuntimeBufferSize(Owner* self)
{
    Layout* layout = self->layout;
    uint8_t selected = (layout->c5b != 0) + (layout->c5a != 0) + (layout->c59 != 0) + (layout->c58 != 0);
    uint32_t block = ((layout->count << 4) + 0x7f) & 0xffffff80;
    return (int32_t)(selected * block);
}

// @f4 0x141fae170  Havok/cloth/cloth/buffer/shadow/hclShadowBuffer.cpp:113
int64_t hclShadowBuffer_prepareRuntimeBuffers(int64_t self,int64_t buffer)

{

  int64_t definition;

  uint32_t value2;

  definition = *(int64_t *)&((fields::hclShadowBuffer *)self)->m_definition;

  value2 = *(int *)(definition + 0x20) * 0x10 + 0x7fU & 0xffffff80;

  if (*(char *)(definition + 0x58) != '\0') {

    *(int64_t *)&((fields::hclShadowBuffer *)self)->m_positions_m_bufferStart = buffer;

    buffer = buffer + (int)value2;

  }

  if (*(char *)(definition + 0x59) != '\0') {

    *(int64_t *)&((fields::hclShadowBuffer *)self)->m_normals_m_bufferStart = buffer;

    buffer = buffer + (int)value2;

  }

  if (*(char *)(definition + 0x5a) != '\0') {

    *(int64_t *)&((fields::hclShadowBuffer *)self)->m_tangents_m_bufferStart = buffer;

    buffer = buffer + (int)value2;

  }

  if (*(char *)(definition + 0x5b) != '\0') {

    *(int64_t *)&((fields::hclShadowBuffer *)self)->m_biTangents_m_bufferStart = buffer;

    return (int)value2 + buffer;

  }

  return buffer;

}

// @f4 0x141fae1d0  Havok/cloth/cloth/buffer/shadow/hclShadowBuffer.h:22
namespace ns_hclShadowBuffer_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hclShadowBuffer_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclShadowBuffer_operator_delete

// @f4 0x141fae220
namespace ns_hclShadowBuffer_scalar_deleting_dtor {
void hclShadowBuffer_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclShadowBuffer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclShadowBuffer(void* object, uint32_t flags) {
    hclShadowBuffer_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 288 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclShadowBuffer_scalar_deleting_dtor
