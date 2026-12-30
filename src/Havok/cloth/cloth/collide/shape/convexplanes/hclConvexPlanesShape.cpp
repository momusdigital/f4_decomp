// Functions of Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141f84b50  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.cpp:39
namespace ns_hclConvexPlanesShape_ctor_hkAabb {
class LocalAllocator;

extern LocalAllocator hkContainerHeapAllocator_s_alloc;
extern uint8_t hclConvexPlanesShape_vftable[];

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int32_t& byteCount);
    virtual void bufFree(void* block, uint32_t byteCount);
};

struct Source {
    __m128* data;
    int32_t count;
};

struct Plane4 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct hclConvexPlanesShape {
    void* vptr;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint32_t m_type;
    uint32_t unk14;
    __m128* m_planeEquations_m_data;
    int32_t m_planeEquations_m_size;
    int32_t m_planeEquations_m_capacityAndFlags;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    Plane4 m_objAabb;
    Plane4 m_objAabb_m_max;
    Plane4 m_geomCentroid;
};

hclConvexPlanesShape* hclConvexPlanesShape_ctor_hkArray(hclConvexPlanesShape* object, Source* planeEquations, const __m128* aabb, const __m128* centroid)
{
    object->m_memSizeAndRefCount = 0xffff0001;
    object->m_type = 0xb;
    (&object->vptr)[0] = hclConvexPlanesShape_vftable;
    object->m_planeEquations_m_capacityAndFlags = 0x80000000;
    object->m_planeEquations_m_data = 0;
    object->m_planeEquations_m_size = 0;

    _mm_storeu_ps(&object->m_objAabb.unk00, aabb[0]);
    _mm_storeu_ps(&object->m_objAabb_m_max.unk00, aabb[1]);
    _mm_storeu_ps(&object->m_geomCentroid.unk00, centroid[0]);

    hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
    uint32_t cap = (uint32_t)object->m_planeEquations_m_capacityAndFlags & 0x3fffffff;
    if ((int32_t)cap < planeEquations->count)
    {
        if (object->m_planeEquations_m_capacityAndFlags >= 0)
            allocator->bufFree(object->m_planeEquations_m_data, cap * 16);
        int32_t byteCount = planeEquations->count * 16;
        object->m_planeEquations_m_data = static_cast<__m128*>(allocator->bufAlloc(byteCount));
        object->m_planeEquations_m_capacityAndFlags = byteCount / 16;
    }

    int32_t count = planeEquations->count;
    __m128* destination = object->m_planeEquations_m_data;
    object->m_planeEquations_m_size = count;
    __m128* origin = planeEquations->data;
    for (int i = 0; i < count; ++i)
        destination[i] = origin[i];

    return object;
}
}   // namespace ns_hclConvexPlanesShape_ctor_hkAabb

// @f4 0x141f84c60  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.cpp:87
namespace ns_hclConvexPlanesShape_dtor {

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkVector4f { float v[4]; };

struct PlaneArray
{
    ~PlaneArray() throw()
    {
        count = 0;
        const uint32_t capacity = capacityAndFlags;
        if ((int32_t)capacity >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(planes, (capacity & 0x3fffffff) * sizeof(hkVector4f));
        }
        planes = 0;
        capacityAndFlags = 0x80000000;
    }

    hkVector4f* planes;    // 0x18
    int count;                  // 0x20
    uint32_t capacityAndFlags;  // 0x24
};

// src: RTTI (class name)
class hclConvexPlanesShape : public hkBaseObject
{
public:
    virtual ~hclConvexPlanesShape() throw() {}

    char pad08[0x10];
    PlaneArray planes;
};

void hclConvexPlanesShape_dtor(hclConvexPlanesShape* shape)
{
    shape->hclConvexPlanesShape::~hclConvexPlanesShape();
}
}   // namespace ns_hclConvexPlanesShape_dtor

// @f4 0x141f84f10  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.cpp:164
struct Transform
{
    float values[4];
};

struct Node
{
    uint8_t unk00[0x30];
    uint8_t unk30[0x40];
    Transform unk70;
    Transform unk80;
    Transform unk90;
    Transform unkA0;
};

void hkString_memCpy(Node* self, void* arg, uint32_t size);
void hkTransformf_setInverse(void* target, const void* source);

Node* hclConvexPlanesShape_createTransformedShape(void* self, const Transform* source, Node* node)
{
    hkString_memCpy(node, self, 0xe0);
    __m128* dst = (__m128*)&node->unk70;
    const __m128* src = (const __m128*)source;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    hkTransformf_setInverse(&node->unk30, source);
    return node;
}
