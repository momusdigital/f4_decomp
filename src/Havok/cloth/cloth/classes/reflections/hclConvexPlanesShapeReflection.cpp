// Functions of Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141dfb220  Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection.cpp:68
namespace ns_hclConvexPlanesShape_staticClass {
extern char hclConvexPlanesShapeClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclConvexPlanesShape_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclConvexPlanesShape_staticClass() const
{
    return &hclConvexPlanesShapeClass;
}
}   // namespace ns_hclConvexPlanesShape_staticClass

// @f4 0x141dfb230  Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection.cpp:75
namespace ns_finishLoadedObjecthclConvexPlanesShape {
extern void* hclConvexPlanesShape_vftable[]; // ??_7hclConvexPlanesShape@@6B@

// src: RTTI (hclConvexPlanesShape, finished in place after loading: the type and the vtable)
struct LocalHclConvexPlanesShape
{
    void**   vtable; // 0x00
    uint64_t unk08;
    uint32_t type;   // 0x10
};

void finishLoadedObjecthclConvexPlanesShape(LocalHclConvexPlanesShape* p)
{
    if (p)
    {
        p->type = 0xb;
        p->vtable = hclConvexPlanesShape_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthclConvexPlanesShape

// @f4 0x141dfb250  Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection.cpp:81
namespace ns_cleanupLoadedObjecthclConvexPlanesShape {
struct hclConvexPlanesShape
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclConvexPlanesShape();
};

// Calls virtual function 0 with 0.
void hclConvexPlanesShape::cleanupLoadedObjecthclConvexPlanesShape()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthclConvexPlanesShape

// @f4 0x141dfb260  Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection.cpp:85
namespace ns_getVtablehclConvexPlanesShape {
// src: reasoned name

extern unsigned char hclConvexPlanesShape_vftable[];

void* getVtablehclConvexPlanesShape()
{
    return hclConvexPlanesShape_vftable;
}
}   // namespace ns_getVtablehclConvexPlanesShape

// @f4 0x141dfb270  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.h:82
namespace ns_hclConvexPlanesShape_ctor_hkFinishLoadedObjectFlag {
// The hclConvexPlanesShape vtable.  src: RTTI (??_7hclConvexPlanesShape@@6B@)
extern "C" uint8_t hclConvexPlanesShape_vftable[];

// The convex planes shape object being initialised.  src: reasoned name
struct hclConvexPlanesShape
{
    void* m_pVtable;      // 0x00
    uint8_t m_auGap08[8];
    int32_t m_type;   // 0x10
};

// src: reasoned name — sets the shape up as type 0xb.
hclConvexPlanesShape* hclConvexPlanesShape_ctor_hkFinishLoadedObjectFlag(hclConvexPlanesShape* self)
{
    self->m_pVtable = hclConvexPlanesShape_vftable;
    self->m_type = 0xb;
    return self;
}
}   // namespace ns_hclConvexPlanesShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x141dfb290  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.h:20
void* hclConvexPlanesShape_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141dfb2a0  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.h:20
namespace ns_hclConvexPlanesShape_operator_delete {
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
void hclConvexPlanesShape_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclConvexPlanesShape_operator_delete

// @f4 0x141dfb2f0
namespace ns_hclConvexPlanesShape_scalar_deleting_dtor {
void hclConvexPlanesShape_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclConvexPlanesShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclConvexPlanesShape(void* object, uint32_t flags) {
    hclConvexPlanesShape_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 224 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclConvexPlanesShape_scalar_deleting_dtor

// @f4 0x141dfb350  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.h:55
void hclConvexPlanesShape_createTransformedShape();

void hclConvexPlanesShape_createTransformedShapeVirtual(void)
{
    hclConvexPlanesShape_createTransformedShape();
    return;
}

// @f4 0x141dfb360  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.inl:12
namespace ns_hclConvexPlanesShape_getClosestPoint4 {
// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint4Virtual(
    void* hclConvexPlanesShape,
    const hkVector4f* worldPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 sd0[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, worldPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &sd0[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &worldPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &sd0[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &worldPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &sd0[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &worldPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &sd0[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(sd0[0].m_real, sd0[1].m_real),
        _mm_unpacklo_ps(sd0[2].m_real, sd0[3].m_real));
}
}   // namespace ns_hclConvexPlanesShape_getClosestPoint4

// @f4 0x141dfb4d0  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.h:55
namespace ns_hclConvexPlanesShape_getClosestPoint4Virtual {


// hclConvexPlanesShape::getClosestPoint  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkSimdFloat32* particleRadius,
    unsigned short particleIndex,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkSimdFloat32* signedDistance);

// hclConvexPlanesShape::getClosestPoint4Virtual  // src: PDB 1.10.155
void hclConvexPlanesShape_getClosestPoint4Virtual(
    void* hclConvexPlanesShape,
    const hkVector4f* localPos,
    const hkVector4f* particleRadii,
    const unsigned short* particleIndices,
    hkVector4f* pointOnSurface,
    hkVector4f* normal,
    hkVector4f* signedDistance)
{
    hkSimdFloat32 particleRadius;
    hkSimdFloat32 dists[4];

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, localPos, &particleRadius, particleIndices[0],
                  pointOnSurface, normal, &dists[0]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0x55);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[1], &particleRadius, particleIndices[1],
                  &pointOnSurface[1], &normal[1], &dists[1]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xAA);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[2], &particleRadius, particleIndices[2],
                  &pointOnSurface[2], &normal[2], &dists[2]);

    particleRadius.m_real = _mm_shuffle_ps(particleRadii->m_quad, particleRadii->m_quad, 0xFF);
    hclConvexPlanesShape_getClosestPoint(hclConvexPlanesShape, &localPos[3], &particleRadius, particleIndices[3],
                  &pointOnSurface[3], &normal[3], &dists[3]);

    // Pack the 4 signed distances into one hkVector4f
    signedDistance->m_quad = _mm_movelh_ps(
        _mm_unpacklo_ps(dists[0].m_real, dists[1].m_real),
        _mm_unpacklo_ps(dists[2].m_real, dists[3].m_real));
}
}   // namespace ns_hclConvexPlanesShape_getClosestPoint4Virtual

// @f4 0x141dfb640  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.h:55
namespace ns_hclConvexPlanesShape_getClosestPointVirtual {
void hclConvexPlanesShape_getClosestPoint();

void hclConvexPlanesShape_getClosestPointVirtual(void)
{
    hclConvexPlanesShape_getClosestPoint();
    return;
}
}   // namespace ns_hclConvexPlanesShape_getClosestPointVirtual

// @f4 0x142b0c490  Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection.cpp:65
namespace ns_init_hclConvexPlanesShapeClass {
extern unsigned char hclConvexPlanesShape_Members[];
extern unsigned char hclShapeClass[];
extern unsigned char hclConvexPlanesShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclConvexPlanesShapeClass()
{
    hkClass_ctor(hclConvexPlanesShapeClass, "hclConvexPlanesShape", hclShapeClass, 224, 0, 0, 0, 0, hclConvexPlanesShape_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hclConvexPlanesShapeClass

// @f4 0x142b0c500  Havok/cloth/cloth/classes/reflections/hclConvexPlanesShapeReflection.cpp:107
extern const void* hclConvexPlanesShapeTypeInfo;
extern const void* hclConvexPlanesShapeTypeInfo_m_scopedName;
extern void (*hclConvexPlanesShapeTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclConvexPlanesShapeTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclConvexPlanesShapeTypeInfo_m_vtable;
extern unsigned __int64 hclConvexPlanesShapeTypeInfo_m_size;
extern char str_hclConvexPlanesShape[];
extern char str_hclConvexPlanesShape_2[];
void* getVtablehclConvexPlanesShape();
void finishLoadedObjecthclConvexPlanesShape();
void cleanupLoadedObjecthclConvexPlanesShape();

void init_hclConvexPlanesShapeTypeInfo()
{
	void* pResult = getVtablehclConvexPlanesShape();
	hclConvexPlanesShapeTypeInfo = str_hclConvexPlanesShape;
	hclConvexPlanesShapeTypeInfo_m_scopedName = str_hclConvexPlanesShape_2;
	hclConvexPlanesShapeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclConvexPlanesShape;
	hclConvexPlanesShapeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclConvexPlanesShape;
	hclConvexPlanesShapeTypeInfo_m_vtable = pResult;
	hclConvexPlanesShapeTypeInfo_m_size = 0xe0;
}
