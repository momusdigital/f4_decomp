// Functions of Havok/cloth/cloth/buffer/hclBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "havok_base.h"

// @f4 0x141e18a80  Havok/cloth/cloth/buffer/hclBuffer.cpp:13
// hclBuffer::hclBuffer (src: RTTI vtable name stored). Clears the element descriptors and
// resets both transforms to identity.

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;



struct Matrix4 {
    __m128 col0;
    __m128 col1;
    __m128 col2;
    __m128 col3;
};

class hclBuffer : public hkReferencedObject {
public:
    hclBuffer();
    virtual ~hclBuffer();

    void* positions;        // +0x10
    int32_t positionStride; // +0x18
    uint8_t positionType;   // +0x1c
    int32_t positionFlag;   // +0x20
    void* triangles;        // +0x28
    int32_t triangleCount;  // +0x30
    uint8_t triangleType;   // +0x34
    uint8_t triangleFlags;  // +0x35
    void* normals;          // +0x38
    int32_t normalStride;   // +0x40
    uint8_t normalType;     // +0x44
    int32_t normalFlag;     // +0x48
    void* tangents;         // +0x50
    int32_t tangentStride;  // +0x58
    uint8_t tangentType;    // +0x5c
    int32_t tangentFlag;    // +0x60
    void* bitangents;       // +0x68
    int32_t bitangentStride;// +0x70
    uint8_t bitangentType;  // +0x74
    int32_t bitangentFlag;  // +0x78
    Matrix4 transform0;     // +0x80
    Matrix4 transform1;     // +0xc0
};

hclBuffer::hclBuffer()
{
    positions = 0;
    positionStride = 0;
    positionType = 0;
    positionFlag = 0;
    triangles = 0;
    triangleCount = 0;
    triangleType = 0;
    triangleFlags = 0;
    normals = 0;
    normalStride = 0;
    normalType = 0;
    normalFlag = 0;
    tangents = 0;
    tangentStride = 0;
    tangentType = 0;
    tangentFlag = 0;
    bitangents = 0;
    bitangentStride = 0;
    bitangentType = 0;
    bitangentFlag = 0;
    transform0.col0 = g_vectorfConstants_29_m128_f32_0;
    transform0.col1 = g_vectorfConstants_30_m128_f32_0;
    transform0.col2 = g_vectorfConstants_31_m128_f32_0;
    transform0.col3 = g_vectorfConstants_32_m128_f32_0;
    transform1.col0 = g_vectorfConstants_29_m128_f32_0;
    transform1.col1 = g_vectorfConstants_30_m128_f32_0;
    transform1.col2 = g_vectorfConstants_31_m128_f32_0;
    transform1.col3 = g_vectorfConstants_32_m128_f32_0;
}

// @f4 0x141e18b50  Havok/cloth/cloth/buffer/hclBuffer.cpp:19
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hclBuffer_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}

// @f4 0x141e18b60  Havok/cloth/cloth/buffer/hclTriangleBuffer.inl:11
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8AndC(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint16_t*>(fields + 12) = 0;
    return fields;
}

// @f4 0x141e18b70  Havok/cloth/cloth/buffer/hclVectorBuffer.inl:19
namespace ns_hclVectorBuffer_ctor {
// A small state block cleared by its constructor: an object pointer, a count,
// a flag byte and a second count.  src: reasoned name
struct StateBlock {
    void* object;      // 0x00
    uint32_t count;    // 0x08
    uint8_t flag;      // 0x0C
    uint32_t limit;    // 0x10

    StateBlock();
};

StateBlock::StateBlock()
    : object(0), count(0), flag(0), limit(0)
{
}
}   // namespace ns_hclVectorBuffer_ctor

// @f4 0x141e18b90
namespace ns_hclBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hclBuffer;
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t size);
    virtual void BlockFree(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    hkMemoryAllocator* temporary;
    hkMemoryAllocator* heap;
    hkMemoryAllocator* debug;
    hkMemoryAllocator* solver;
    void* userData;
    uint64_t stackAllocatorState[6];
    hkMemoryAllocator* objectAllocator;
};

struct hclBuffer
{
    const void* dispatch;
    uint16_t referenceCount;
    uint16_t allocationSize;

    hclBuffer* hclBuffer_scalar_deleting_dtor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void hclBuffer_dtor(hclBuffer* object);

hclBuffer* hclBuffer::hclBuffer_scalar_deleting_dtor(uint32_t flags)
{
    hclBuffer_dtor(this);
    if (flags & 1)
    {
        const uint16_t storedSize = allocationSize;
        int32_t size = 0x110;
        if (storedSize != 0xffff)
            size = storedSize;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->objectAllocator->BlockFree(this, size);
    }
    return this;
}
}   // namespace ns_hclBuffer_scalar_deleting_dtor

// @f4 0x141e18bf0  Havok/cloth/cloth/buffer/hclBuffer.h:40
namespace ns_hclBuffer_notifyBeginAccess {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct hclBuffer
{
    Result hclBuffer_notifyBeginAccess();
};

// Always returns 0.
Result hclBuffer::hclBuffer_notifyBeginAccess()
{
    return Result(0);
}
}   // namespace ns_hclBuffer_notifyBeginAccess

// @f4 0x141e18c00  Havok/cloth/cloth/buffer/hclBuffer.h:44
namespace ns_hclBuffer_notifyEndAccess {
// A four-byte result returned through memory.
struct Result
{
    Result(uint32_t value) : value(value) {}

    uint32_t value;
};

struct hclBuffer
{
    Result hclBuffer_notifyEndAccess();
};

// Always returns 0.
Result hclBuffer::hclBuffer_notifyEndAccess()
{
    return Result(0);
}
}   // namespace ns_hclBuffer_notifyEndAccess
