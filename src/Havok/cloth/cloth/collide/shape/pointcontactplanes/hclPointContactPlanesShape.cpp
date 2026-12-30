// Functions of Havok/cloth/cloth/collide/shape/pointcontactplanes/hclPointContactPlanesShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec3850  Havok/cloth/cloth/collide/shape/pointcontactplanes/hclPointContactPlanesShape.cpp:20
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};
extern void* hclPointContactPlanesShape_vftable[];

Object* hclPointContactPlanesShape_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 0xa;
	apThis->pVtable = hclPointContactPlanesShape_vftable;
	return apThis;
}

// @f4 0x141ec3870  Havok/common/base/types/hkBaseTypes.h:753
struct Self {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self* hkEnum_hclShapeType_int_ctor_hclPointContactPlanesShape(Self* self, int value)
{
    self->value = value;
    return self;
}

// @f4 0x141ec3880  Havok/cloth/cloth/collide/shape/hclShape.h:49
extern "C" void* hclShape_vftable;

struct hclShape {
    void* vftable;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint32_t m_type_m_storage;
};

extern "C" hclShape* hclShape_ctor_hclShapeType(hclShape* self, uint32_t arg)
{
    void* vt = &hclShape_vftable;
    self->m_memSizeAndRefCount = 0xffff0001U;
    self->vftable = vt;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->m_type_m_storage = arg;
    return self;
}

// @f4 0x141ec38a0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hclPointContactPlanesShape_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}

// @f4 0x141ec38b0  Havok/cloth/cloth/collide/shape/pointcontactplanes/hclPointContactPlanesShape.h:20
namespace ns_hclPointContactPlanesShape_operator_delete {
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
void hclPointContactPlanesShape_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclPointContactPlanesShape_operator_delete

// @f4 0x141ec3900
namespace ns_hclPointContactPlanesShape_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclPointContactPlanesShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclPointContactPlanesShape(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclPointContactPlanesShape_scalar_deleting_dtor

// @f4 0x141ec3970  Havok/cloth/cloth/collide/shape/pointcontactplanes/hclPointContactPlanesShape.h:37
class hclPointContactPlanesShape;

hclPointContactPlanesShape* hclPointContactPlanesShape_createTransformedShapeVirtual(hclPointContactPlanesShape* self)
{
    return self;
}

// @f4 0x141ec3980  Havok/cloth/cloth/collide/shape/pointcontactplanes/hclPointContactPlanesShape.inl:19
namespace ns_hclPointContactPlanesShape_getClosestPoint4 {
struct hclPointContactPlanesShape {
    uint8_t unk00[0x18];
    const __m128* m_contactPlanes;
    void getClosestPoint4(const __m128* inMat, const __m128* offset, const uint16_t* idx, __m128* outMat, __m128* tmpMat, __m128* outVec);
};

void hclPointContactPlanesShape::getClosestPoint4(

    const __m128* localPos,
    const __m128* particleRadii,
    const uint16_t* particleIndices,
    __m128* pointOnSurface,
    __m128* normal,
    __m128* signedDistance)
{
    normal[0] = m_contactPlanes[particleIndices[0]];
    normal[1] = m_contactPlanes[particleIndices[1]];
    normal[2] = m_contactPlanes[particleIndices[2]];
    normal[3] = m_contactPlanes[particleIndices[3]];

    __m128 m0 = _mm_mul_ps(localPos[0], normal[0]);
    __m128 m1 = _mm_mul_ps(localPos[1], normal[1]);
    __m128 m2 = _mm_mul_ps(localPos[2], normal[2]);
    __m128 m3 = _mm_mul_ps(localPos[3], normal[3]);

    __m128 t0 = _mm_shuffle_ps(m0, m1, 0x44);
    __m128 t1 = _mm_shuffle_ps(m0, m1, 0xEE);
    __m128 t2 = _mm_shuffle_ps(m2, m3, 0x44);
    __m128 t3 = _mm_shuffle_ps(m2, m3, 0xEE);

    __m128 sum = _mm_add_ps(_mm_shuffle_ps(t0, t2, 0xDD), _mm_shuffle_ps(t0, t2, 0x88));
    sum = _mm_add_ps(_mm_shuffle_ps(t1, t3, 0x88), sum);
    *signedDistance = sum;

    __m128 w23 = _mm_unpacklo_ps(_mm_shuffle_ps(normal[2], normal[2], 0xFF), _mm_shuffle_ps(normal[3], normal[3], 0xFF));
    __m128 w01 = _mm_unpacklo_ps(_mm_shuffle_ps(normal[0], normal[0], 0xFF), _mm_shuffle_ps(normal[1], normal[1], 0xFF));
    __m128 w = _mm_movelh_ps(w01, w23);
    __m128 r = _mm_add_ps(w, sum);
    *signedDistance = r;
    r = _mm_add_ps(*particleRadii, r);
    *signedDistance = r;

    pointOnSurface[0] = _mm_sub_ps(localPos[0], _mm_mul_ps(_mm_shuffle_ps(signedDistance[0], signedDistance[0], 0x00), normal[0]));
    pointOnSurface[1] = _mm_sub_ps(localPos[1], _mm_mul_ps(_mm_shuffle_ps(signedDistance[0], signedDistance[0], 0x55), normal[1]));
    pointOnSurface[2] = _mm_sub_ps(localPos[2], _mm_mul_ps(_mm_shuffle_ps(signedDistance[0], signedDistance[0], 0xAA), normal[2]));
    pointOnSurface[3] = _mm_sub_ps(localPos[3], _mm_mul_ps(_mm_shuffle_ps(signedDistance[0], signedDistance[0], 0xFF), normal[3]));
}
}   // namespace ns_hclPointContactPlanesShape_getClosestPoint4

// @f4 0x141ec3ad0  Havok/cloth/cloth/collide/shape/pointcontactplanes/hclPointContactPlanesShape.h:37
namespace ns_hclPointContactPlanesShape_getClosestPoint4Virtual {
struct hclPointContactPlanesShape {
    uint8_t unk00[0x18];
    const __m128* m_contactPlanes;
};

void hclPointContactPlanesShape_getClosestPoint4Virtual(
    const hclPointContactPlanesShape* obj,
    const __m128* localPos,
    const __m128* particleRadii,
    const uint16_t* particleIndices,
    __m128* pointOnSurface,
    __m128* normal,
    __m128* signedDistance)
{
    normal[0] = obj->m_contactPlanes[particleIndices[0]];
    normal[1] = obj->m_contactPlanes[particleIndices[1]];
    normal[2] = obj->m_contactPlanes[particleIndices[2]];
    normal[3] = obj->m_contactPlanes[particleIndices[3]];

    __m128 m0 = _mm_mul_ps(localPos[0], normal[0]);
    __m128 m1 = _mm_mul_ps(localPos[1], normal[1]);
    __m128 m2 = _mm_mul_ps(localPos[2], normal[2]);
    __m128 m3 = _mm_mul_ps(localPos[3], normal[3]);

    __m128 t0 = _mm_shuffle_ps(m0, m1, 0x44);
    __m128 t1 = _mm_shuffle_ps(m0, m1, 0xEE);
    __m128 t2 = _mm_shuffle_ps(m2, m3, 0x44);
    __m128 t3 = _mm_shuffle_ps(m2, m3, 0xEE);

    __m128 sum = _mm_add_ps(_mm_shuffle_ps(t0, t2, 0xDD), _mm_shuffle_ps(t0, t2, 0x88));
    sum = _mm_add_ps(_mm_shuffle_ps(t1, t3, 0x88), sum);
    *signedDistance = sum;

    __m128 w23 = _mm_unpacklo_ps(_mm_shuffle_ps(normal[2], normal[2], 0xFF), _mm_shuffle_ps(normal[3], normal[3], 0xFF));
    __m128 w01 = _mm_unpacklo_ps(_mm_shuffle_ps(normal[0], normal[0], 0xFF), _mm_shuffle_ps(normal[1], normal[1], 0xFF));
    __m128 w = _mm_movelh_ps(w01, w23);
    __m128 r = _mm_add_ps(w, sum);
    *signedDistance = r;
    r = _mm_add_ps(*particleRadii, r);
    *signedDistance = r;

    pointOnSurface[0] = _mm_sub_ps(localPos[0], _mm_mul_ps(_mm_shuffle_ps(signedDistance[0], signedDistance[0], 0x00), normal[0]));
    pointOnSurface[1] = _mm_sub_ps(localPos[1], _mm_mul_ps(_mm_shuffle_ps(signedDistance[0], signedDistance[0], 0x55), normal[1]));
    pointOnSurface[2] = _mm_sub_ps(localPos[2], _mm_mul_ps(_mm_shuffle_ps(signedDistance[0], signedDistance[0], 0xAA), normal[2]));
    pointOnSurface[3] = _mm_sub_ps(localPos[3], _mm_mul_ps(_mm_shuffle_ps(signedDistance[0], signedDistance[0], 0xFF), normal[3]));
}
}   // namespace ns_hclPointContactPlanesShape_getClosestPoint4Virtual

// @f4 0x141ec3c80  Havok/cloth/cloth/collide/shape/pointcontactplanes/hclPointContactPlanesShape.h:37
struct Vector4Table
{
    uint8_t unk00[0x18];
    __m128* values;
};

void hclPointContactPlanesShape_getClosestPointVirtual(Vector4Table* table, const __m128* lhs, const __m128* addend, uint16_t index, __m128* outDelta, __m128* outTranslation, __m128* outBlend)
{
    __m128 selected = table->values[index];
    *outTranslation = selected;

    __m128 product = _mm_mul_ps(*lhs, selected);
    __m128 swapped = _mm_unpackhi_ps(product, selected);
    product = _mm_shuffle_ps(product, swapped, 0xc4);

    __m128 half = _mm_shuffle_ps(product, product, 0x4e);
    half = _mm_add_ps(half, product);
    __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
    quarter = _mm_add_ps(quarter, half);
    quarter = _mm_add_ps(quarter, *addend);

    *outBlend = quarter;

    __m128 delta = _mm_sub_ps(*lhs, _mm_mul_ps(*outTranslation, quarter));
    *outDelta = delta;
}
