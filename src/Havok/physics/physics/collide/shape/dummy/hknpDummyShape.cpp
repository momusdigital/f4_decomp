// Functions of Havok/physics/physics/collide/shape/dummy/hknpDummyShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <limits.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "types/hknpShapeSignals.h"

// @f4 0x141e25090  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.cpp:16
namespace ns_hknpDummyShape_ctor {
extern __m128 g_vectorfConstants_2_m128_f32_0;

struct RefCount
{
    RefCount() : value(0xffff0001) {}
    uint32_t value;
};

class ReferencedBase
{
public:
    virtual void unk00() {}

    RefCount m_memSizeAndRefCount;
};

union ShapeHeader
{
    uint64_t all;
    float values[2];
};

// src: RTTI
class hknpShape : public ReferencedBase
{
public:
    hknpShape()
    {
        header.all = 0;
        properties = 0;
        userData = 0;
    }

    ShapeHeader header;
    uint64_t userData;
    uint64_t properties;
};

struct hkAabb
{
    __m128 m_min;
    __m128 m_max;
};

struct hknpShapeSignals
{
    hknpShapeSignals() : first(0), second(0) {}

    void* first;
    void* second;
};

// src: RTTI
class hknpDummyShape : public hknpShape
{
public:
    hknpDummyShape();

    hkAabb m_aabb;
    hknpShapeSignals m_signals;
};

// src: PC_PDB_2019 0x141e25090
hknpDummyShape::hknpDummyShape()
{
    m_aabb.m_min = g_vectorfConstants_2_m128_f32_0;
    m_aabb.m_max = g_vectorfConstants_2_m128_f32_0;
    header.values[1] = 1.0f;
}
}   // namespace ns_hknpDummyShape_ctor

// @f4 0x141e250e0  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.cpp:23
namespace ns_hknpDummyShape_ctor_hkFinishLoadedObjectFlag {
struct hknpDummyShape
{
	void** pVtable;
	char pad08[0x48];
	unsigned __int64 m_signals_m_shapeMutated;
	unsigned __int64 m_signals_m_shapeDestroyed;
};
extern void* hknpDummyShape_vftable[];
void hknpShape_ctor(hknpDummyShape* apThis);

hknpDummyShape* hknpDummyShape_ctor(hknpDummyShape* apThis)
{
	hknpShape_ctor(apThis);
	apThis->pVtable = hknpDummyShape_vftable;
	apThis->m_signals_m_shapeMutated = 0;
	apThis->m_signals_m_shapeDestroyed = 0;
	return apThis;
}
}   // namespace ns_hknpDummyShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e25120  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.cpp:28
namespace ns_hknpDummyShape_dtor {
extern uint8_t hknpDummyShape_vftable[];

void hkSignal0_fire_hknpCompoundShape_2(void* member);
void hkSignal_destroy(void* member);
void hknpShape_dtor(void* self);


struct hknpDummyShape {
    uint8_t unknown00[0x50];
    hknpShapeSignals tail;   // 0x50
};

// Destroys the shape's tail and then its base.  src: reasoned name (RTTI: hknpDummyShape)
void hknpDummyShape_dtor(hknpDummyShape* self)
{
    *(void**)self = hknpDummyShape_vftable;
    hkSignal0_fire_hknpCompoundShape_2(&self->tail.m_shapeDestroyed);
    hkSignal_destroy(&self->tail.m_shapeDestroyed);
    hkSignal_destroy(&self->tail.m_shapeMutated);
    hknpShape_dtor(self);
}
}   // namespace ns_hknpDummyShape_dtor

// @f4 0x141e251c0  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.cpp:33
namespace ns_hknpDummyShape_setHalfExtents {

extern "C" void hknpDummyShape_setAabb(void* shape, const hkAabb& aabb);

class hknpDummyShape {
public:
    void setHalfExtents(const hkVector4f& halfExtents);
};

// src: PC_PDB_2019 0x141e251c0
void hknpDummyShape::setHalfExtents(const hkVector4f& halfExtents)
{
    hkAabb aabb;
    __m128 v = halfExtents.m_quad;
    aabb.m_max.m_quad = v;
    __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    aabb.m_min.m_quad = _mm_xor_ps(v, signs);
    hknpDummyShape_setAabb(this, aabb);
}
}   // namespace ns_hknpDummyShape_setHalfExtents

// @f4 0x141e25250  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.cpp:63
void hkAabbUtil_calcAabb_hkTransformf(__int64, __int64);

float hknpDummyShape_calcAabb(__int64 obj, __int64 value, __int64 obj2)
{
    hkAabbUtil_calcAabb_hkTransformf(value, obj + 48);
    __m128 value2 = _mm_load_ss((float*)(obj + 0x14));
    __m128 value3 = *(__m128*)obj2;
    __m128 value4 = _mm_shuffle_ps(value2, value2, 0);
    __m128 value5 = value4;
    __m128 value6 = _mm_sub_ps(value3, value4);
    __m128 value7 = _mm_add_ps(value5, *(__m128*)(obj2 + 0x10));
    *(__m128*)obj2 = value6;
    *(__m128*)(obj2 + 0x10) = value7;
    return (float)_mm_cvtss_f32(value7);
}

// @f4 0x141e252a0  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpDummyShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e252f0
namespace ns_hknpDummyShape_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141e252f0
// hknpDummyShape's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

struct hknpDummyShape;

// The destructor, bound in the shared symbol map as a free function.
void hknpDummyShape_dtor(hknpDummyShape* apShape);

struct __declspec(novtable) hknpDummyShape : public hkReferencedObject
{
public:
    virtual ~hknpDummyShape();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hknpDummyShape) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hknpDummyShape_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x60 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hknpDummyShape::hknpDummyShape_scalar_deleting_dtor(unsigned int auiFlags)
{
    hknpDummyShape_dtor(this);
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hknpDummyShape_scalar_deleting_dtor

// @f4 0x141e25350  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.h:54
// src: PC_PDB_2019 0x141e25350
// hknpDummyShape::getType - virtual slot 5; returns the hknpShapeType enum value 0x60.
int hknpDummyShape_calcSize()
{
    return 0x60;
}

// @f4 0x141e25360  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.h:62
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_castRayImpl() {
}

// @f4 0x141e25370  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.h:51
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t unk40; // 040
    uint64_t unk48; // 048
    uint64_t unk50; // 050
};

uint64_t* hknpDummyShape_getMutationSignals(Word50Holder* object)
{
    return &object->unk50;
}

// @f4 0x141e25380  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.h:48
// hknpDummyShape::getType returns the shape type of a dummy shape.
// The type enumeration value for a dummy shape is 15.
extern "C" int hknpDummyShape_getType(void* self)
{
    return 15;
}

// @f4 0x141e25390  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.h:74
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryAabbImpl_hkArray() {
}

// @f4 0x141e253a0  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.h:80
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryAabbImpl_hknpCollisionQueryCollector() {
}

// @f4 0x141e253b0  Havok/physics/physics/collide/shape/dummy/hknpDummyShape.h:68
// Empty stub: returns immediately without touching any state.
void hknpDummyShape_queryPointImpl() {
}

// @f4 0x141e253c0  Havok/common/base/types/geometry/aabb/hkAabb.h:38
namespace ns_hkAabb_setFromPoint {

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    // src: PC_PDB_2019 0x141e253c0
    void setFromPoint(const hkVector4f& x);
};

void hkAabb::setFromPoint(const hkVector4f& x) {
    m_min.m_quad = x.m_quad;
    m_max.m_quad = x.m_quad;
}
}   // namespace ns_hkAabb_setFromPoint
