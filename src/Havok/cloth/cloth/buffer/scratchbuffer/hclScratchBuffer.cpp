// Functions of Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141fadd10  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBuffer.cpp:15
namespace ns_hclScratchBuffer_ctor {
class hclScratchBufferDefinition;
// Havok object model types, layouts from the PDB. // src: PDB 1.10.155

struct hkBaseObject {
    const void* __vftable; // 0x00
};

// Reference-counted Havok base object. m_memSizeAndRefCount packs the allocation
// size in its high word and the reference count in its low word; a zero size
// disables reference counting. // src: PDB 1.10.155, CommonLibF4
struct hkReferencedObject : hkBaseObject {
    union {
        volatile long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };
};



struct hkBool { // src: PDB 1.10.155
    char m_bool;
    hkBool& operator=(bool b)
    {
        m_bool = (char)b;
        return *this;
    }
};

template <class T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclVectorBuffer { // src: PDB 1.10.155
    void* m_bufferStart;        // 0x00
    unsigned int m_numElements; // 0x08
    unsigned char m_stride;     // 0x0c
    unsigned int m_flags;       // 0x10
};

struct hclTriangleBuffer { // src: PDB 1.10.155
    const void* m_bufferStart;   // 0x00
    unsigned int m_numElements;  // 0x08
    unsigned char m_stride;      // 0x0c
    hkBool m_use16BitsIndices;   // 0x0d
};

struct __declspec(align(16)) hclBuffer : hkReferencedObject { // src: PDB 1.10.155
    hclVectorBuffer m_positions;      // 0x10
    hclTriangleBuffer m_triangles;    // 0x28
    hclVectorBuffer m_normals;        // 0x38
    hclVectorBuffer m_tangents;       // 0x50
    hclVectorBuffer m_biTangents;     // 0x68
    hkMatrix4f m_worldFromMesh;       // 0x80
    hkMatrix4f m_meshFromWorld;       // 0xc0
    unsigned int m_currentShadowIndex; // 0x100
};

struct hclBufferLayout { // src: PDB 1.10.155
    struct BufferElement {
        unsigned char m_vectorConversion;
        unsigned char m_vectorSize;
        unsigned char m_slotId;
        unsigned char m_slotStart;
    };
    struct Slot {
        unsigned char m_flags;
        unsigned char m_stride;
    };
    BufferElement m_elementsLayout[4];
    Slot m_slots[4];
    unsigned char m_numSlots;
    unsigned char m_triangleFormat;
};

struct __declspec(align(8)) hclBufferDefinition : hkReferencedObject { // src: PDB 1.10.155
    const char* m_name;             // 0x10 (hkStringPtr)
    int m_type;                     // 0x18
    int m_subType;                  // 0x1c
    unsigned int m_numVertices;     // 0x20
    unsigned int m_numTriangles;    // 0x24
    hclBufferLayout m_bufferLayout; // 0x28
};

struct __declspec(align(8)) hclScratchBufferDefinition : hclBufferDefinition { // src: PDB 1.10.155
    hkArray<unsigned short> m_triangleIndices; // 0x48
    hkBool m_storeNormals;                    // 0x58
    hkBool m_storeTangentsAndBiTangents;      // 0x59
};

struct __declspec(align(16)) hclScratchBuffer : hclBuffer { // src: PDB 1.10.155
    const hclScratchBufferDefinition* m_definition; // 0x110
};

extern const unsigned char hclScratchBuffer_vftable[]; // hclScratchBuffer vtable // src: PDB 1.10.155

void hclBuffer_ctor(hclBuffer* self); // hclBuffer::hclBuffer // src: PDB 1.10.155

// hclScratchBuffer::hclScratchBuffer // src: PDB 1.10.155
hclScratchBuffer* hclScratchBuffer_ctor(hclScratchBuffer* self, hclScratchBufferDefinition* bufferDefinition)
{
    hclBuffer_ctor(self);

    self->m_definition = bufferDefinition;
    self->__vftable = hclScratchBuffer_vftable;

    if (bufferDefinition->m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = bufferDefinition->m_memSizeAndRefCount;
            updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
        } while (_InterlockedCompareExchange(&bufferDefinition->m_memSizeAndRefCount, updated, previous) !=
                 previous);
    }

    unsigned int numVertices = bufferDefinition->m_numVertices;

    self->m_positions.m_stride = 16;
    self->m_positions.m_bufferStart = nullptr;
    self->m_positions.m_flags = 1;
    self->m_positions.m_numElements = numVertices;

    if (bufferDefinition->m_storeNormals.m_bool != 0)
    {
        self->m_normals.m_numElements = numVertices;
        self->m_normals.m_bufferStart = nullptr;
        self->m_normals.m_stride = 16;
        self->m_normals.m_flags = 1;
    }

    if (bufferDefinition->m_storeTangentsAndBiTangents.m_bool != 0)
    {
        self->m_tangents.m_numElements = numVertices;
        self->m_tangents.m_bufferStart = nullptr;
        self->m_tangents.m_stride = 16;
        self->m_tangents.m_flags = 1;
        self->m_biTangents.m_numElements = numVertices;
        self->m_biTangents.m_bufferStart = nullptr;
        self->m_biTangents.m_stride = 16;
        self->m_biTangents.m_flags = 1;
    }

    if (bufferDefinition->m_numTriangles > 0)
    {
        unsigned short* indices = bufferDefinition->m_triangleIndices.m_data;
        self->m_triangles.m_stride = 6;
        self->m_triangles.m_bufferStart = indices;
        unsigned int numTriangles = bufferDefinition->m_numTriangles;
        self->m_triangles.m_numElements = numTriangles;
        self->m_triangles.m_use16BitsIndices = true;
    }
    else
    {
        self->m_triangles.m_numElements = 0;
        self->m_triangles.m_bufferStart = nullptr;
    }

    return self;
}
}   // namespace ns_hclScratchBuffer_ctor

// @f4 0x141faddf0  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBuffer.cpp:109
namespace ns_hclScratchBuffer_dtor {

// Base-class destructor.
void hclBuffer_dtor(void* object);

class hclScratchBuffer
{
public: // members
    virtual ~hclScratchBuffer();

    char data[0x108];
    hkReferencedObject* m_buffer; // 110
};

// src: RTTI hclScratchBuffer
hclScratchBuffer::~hclScratchBuffer()
{
    m_buffer->removeReference();
    hclBuffer_dtor(this);
}
}   // namespace ns_hclScratchBuffer_dtor

// @f4 0x141fade60  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBuffer.cpp:68
class hclScratchBuffer;

// src: RTTI (slot 4 of hclScratchBuffer's vtable); the function's name is not known. Returns the buffer's size in bytes:
// one 0x80-aligned block of 16-byte vertices (count at +0x20 of the definition at +0x110) per stored channel.
int hclScratchBuffer_getRuntimeBufferSize(hclScratchBuffer* object)
{
    const char* definition = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(object) + 0x110);
    uint8_t channels = (definition[0x59] ? 2 : 0) + ((definition[0x58] != 0) + 1);
    return channels * ((*reinterpret_cast<const int*>(definition + 0x20) * 16 + 0x7F) & ~0x7F);
}

// @f4 0x141fadea0  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBuffer.cpp:80
namespace ns_hclScratchBuffer_prepareRuntimeBuffers {
class hclBufferDefinition : public hkReferencedObject
{
public:
    char m_bufferMetadata[0x10];
    hkUint32 m_numVertices;
    hkUint32 m_numTriangles;
    char m_bufferLayout[0x20];
};

class hclScratchBufferDefinition : public hclBufferDefinition
{
public:
    hkArray<hkUint16, hkContainerHeapAllocator> m_triangleIndices;
    bool m_storeNormals;
    bool m_storeTangentsAndBiTangents;
};

class hclBuffer : public hkReferencedObject
{
    struct Channel
    {
        hkVector4f* m_data;
        char m_channelMetadata[0x10];
    };

protected:
    Channel m_positions;
    char m_triangleData[0x10];
    Channel m_normals;
    Channel m_tangents;
    Channel m_biTangents;
    hkMatrix4f m_objectToWorld;
    hkMatrix4f m_worldToObject;

public:
    virtual void* _prepareRuntimeBuffers(void* buffer);
};

class hclScratchBuffer : public hclBuffer
{
    char m_runtimeBufferState[0x10];
    const hclScratchBufferDefinition* m_definition;

public:
    virtual void* _prepareRuntimeBuffers(void* buffer);
};

// src: PC_PDB_2019 0x141fadea0
void* hclScratchBuffer::_prepareRuntimeBuffers(void* buffer)
{
    const int channelBytes = (m_definition->m_numVertices * sizeof(hkVector4f) + 127) & ~127u;
    m_positions.m_data = static_cast<hkVector4f*>(buffer);
    buffer = static_cast<char*>(buffer) + channelBytes;

    if (m_definition->m_storeNormals)
    {
        m_normals.m_data = static_cast<hkVector4f*>(buffer);
        buffer = static_cast<char*>(buffer) + channelBytes;
    }
    if (m_definition->m_storeTangentsAndBiTangents)
    {
        m_tangents.m_data = static_cast<hkVector4f*>(buffer);
        buffer = static_cast<char*>(buffer) + channelBytes;
        m_biTangents.m_data = static_cast<hkVector4f*>(buffer);
        return static_cast<char*>(buffer) + channelBytes;
    }
    return buffer;
}
}   // namespace ns_hclScratchBuffer_prepareRuntimeBuffers

// @f4 0x141fadef0  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBuffer.h:22
namespace ns_hclScratchBuffer_operator_delete {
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
void hclScratchBuffer_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclScratchBuffer_operator_delete

// @f4 0x141fadf40
namespace ns_hclScratchBuffer_scalar_deleting_dtor {
void hclScratchBuffer_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclScratchBuffer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclScratchBuffer(void* object, uint32_t flags) {
    hclScratchBuffer_dtor(object);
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
}   // namespace ns_hclScratchBuffer_scalar_deleting_dtor
