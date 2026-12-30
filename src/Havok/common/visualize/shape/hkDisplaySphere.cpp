// Functions of Havok/common/visualize/shape/hkDisplaySphere in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x1419280f0  Havok/common/visualize/shape/hkDisplaySphere.cpp:14
struct Pair16
{
    uint64_t low;
    uint64_t high;
};

struct Shape
{
    __m128 field00;
    __m128 field10;
    __m128 field20;
    __m128 field30;
    uint32_t field40;
    uint32_t unk44;
    uint64_t unk48;
    Pair16 field50;
    uint32_t field60;
    uint32_t unk64;
};

struct Object
{
    void** vtable;
    uint32_t field08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Shape shape;
};

extern "C" {
extern void* hkDisplayGeometry_vftable[];
extern void* hkDisplaySphere_vftable[];
extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern uint8_t g_vectorfConstants_32_m128_f32_0;
void hkRotationf_set(Shape* shape, uint8_t* data);
}

Object* hkDisplaySphere_ctor(Object* object, const __m128* vec, uint32_t value)
{
    object->field08 = 0xffff0001;
    object->unk10 = 0;
    object->shape.field40 = 1;
    object->vtable = hkDisplayGeometry_vftable;

    void** sphereVtable = hkDisplaySphere_vftable;
    Shape* shape = &object->shape;

    shape->field00 = g_vectorfConstants_29_m128_f32_0;
    shape->field10 = g_vectorfConstants_30_m128_f32_0;
    shape->field20 = g_vectorfConstants_31_m128_f32_0;
    shape->field30 = _mm_setzero_ps();

    object->vtable = sphereVtable;

    __m128 incoming = *vec;
    shape->field60 = value;
    memcpy(&shape->field50, &incoming, 16);

    hkRotationf_set(shape, &g_vectorfConstants_32_m128_f32_0);

    shape->field30 = *vec;
    return object;
}

// @f4 0x1419281a0  Havok/common/visualize/shape/hkDisplaySphere.cpp:70
namespace ns_hkDisplaySphere_buildGeometry {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



template <class T> struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// src: RTTI.
struct hkGeometry : public hkReferencedObject
{
    hkGeometry() throw() {}
    virtual ~hkGeometry();

    void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(0x30);
    }

    hkArray<int> m_vertices;                // 0x10
    hkArray<int> m_triangles;               // 0x20
};

class hkSimdFloat32
{
public:
    float toFloat() const { return _mm_cvtss_f32(m_real); }
    __m128 m_real;
};

class hkSphere
{
public:
    __m128 m_pos;
    hkSimdFloat32 getRadiusSimd() const
    {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(m_pos, m_pos, 0xff);
        return r;
    }
};

class hkDisplayGeometry
{
public:
    virtual ~hkDisplayGeometry();
    virtual void Slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void buildGeometry() = 0;

    char pad08[8];
    hkGeometry* m_geometry;                 // 0x10
    char pad18[0x58];
};

void subdivideRecursive(hkGeometry* geometry, int triangleIndex, float radius, int subdivisions);   // _subdivideRecursive

class hkDisplaySphere : public hkDisplayGeometry
{
public:
    static void buildIcosahedron(hkGeometry& geometry, const hkSimdFloat32& radius);
    virtual void buildGeometry();

    hkSphere m_sphere;                      // 0x70
    int m_subdivisions;                     // 0x80
};

// src: PC_PDB_2019 0x1419281a0
void hkDisplaySphere::buildGeometry()
{
    m_geometry = new hkGeometry();
    hkSimdFloat32 r = m_sphere.getRadiusSimd();
    float radius = r.toFloat();
    buildIcosahedron(*m_geometry, r);
    int numTriangles = m_geometry->m_triangles.m_size;
    for (int i = 0; i < numTriangles; i++)
        subdivideRecursive(m_geometry, i, radius, m_subdivisions);
}
}   // namespace ns_hkDisplaySphere_buildGeometry

// @f4 0x1419284e0  Havok/common/visualize/shape/hkDisplaySphere.cpp:111
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplaySphere_buildIcosahedron {
// src: rebuilt from the listing and PDB layouts; hkDisplaySphere::buildIcosahedron; Triangle::set per Havok 2014 SDK hkGeometry.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayGeometry;
class hkDisplaySphere;
struct hkGeometry;
class hkSphere;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
// Havok/common/visualize/shape/hkdisplaygeometry.h:19  (size 0x70)
class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
// havok/source/common/base/types/geometry/sphere/hksphere.h:16  (size 0x10)
class hkSphere
{
public:
    hkVector4f m_pos;   // 0x0
};
// havok/source/common/visualize/shape/hkdisplaysphere.h:14  (size 0x90)
class hkDisplaySphere : public hkDisplayGeometry
{
public:
    static void buildIcosahedron(hkGeometry & geomOut, hkSimdFloat32 const & r);   // the target
    hkSphere m_sphere;   // 0x70
    int m_subdivisions;   // 0x80
};
// Havok/common/base/types/geometry/hkgeometry.h:19  (size 0x30)
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    // Havok/common/base/types/geometry/hkgeometry.h:35  (size 0x10)
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
        void set(int a, int b, int c, int material = -1) { m_a = a; m_b = b; m_c = c; m_material = material; }
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};

void hkDisplaySphere::buildIcosahedron(hkGeometry & geomOut, hkSimdFloat32 const & r)
{
    {
        const hkSimdFloat32 cx = hkSimdFloat32::fromFloat(0.525731112119133606f);
        const hkSimdFloat32 x = r * cx;
        const hkSimdFloat32 cz = hkSimdFloat32::fromFloat(0.850650808352039932f);
        const hkSimdFloat32 z = r * cz;
        const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        int i;

        hkArray<hkVector4f>& v = geomOut.m_vertices;
        v.setSize(12);
        i = 0;
        v[i++].set(-x, zero, z, zero);
        v[i++].set(x, zero, z, zero);
        v[i++].set(-x, zero, -z, zero);
        v[i++].set(x, zero, -z, zero);
        v[i++].set(zero, z, x, zero);
        v[i++].set(zero, z, -x, zero);
        v[i++].set(zero, -z, x, zero);
        v[i++].set(zero, -z, -x, zero);
        v[i++].set(z, x, zero, zero);
        v[i++].set(-z, x, zero, zero);
        v[i++].set(z, -x, zero, zero);
        v[i++].set(-z, -x, zero, zero);

        hkArray<hkGeometry::Triangle>& t = geomOut.m_triangles;
        t.setSize(20);
        i = 0;
        t[i++].set(1, 4, 0);
        t[i++].set(4, 9, 0);
        t[i++].set(4, 5, 9);
        t[i++].set(8, 5, 4);
        t[i++].set(1, 8, 4);
        t[i++].set(1, 10, 8);
        t[i++].set(10, 3, 8);
        t[i++].set(8, 3, 5);
        t[i++].set(3, 2, 5);
        t[i++].set(3, 7, 2);
        t[i++].set(3, 10, 7);
        t[i++].set(10, 6, 7);
        t[i++].set(6, 11, 7);
        t[i++].set(6, 0, 11);
        t[i++].set(6, 1, 0);
        t[i++].set(10, 1, 6);
        t[i++].set(11, 0, 9);
        t[i++].set(2, 11, 9);
        t[i++].set(5, 2, 9);
        t[i++].set(11, 2, 7);
    }
}
}   // namespace ns_hkDisplaySphere_buildIcosahedron
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419289b0  Havok/common/visualize/shape/hkDisplaySphere.cpp:20
namespace ns_subdivideRecursive {
struct hkGeometry : public hkReferencedObject {
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};

// src: PC_PDB_2019 0x1419289b0
void _subdivideRecursive(hkGeometry *geometry, int triIndex, float radius,
                         int recursionsLeft) {
  if (recursionsLeft == 0)
    return;
  for (int i = 0; i != recursionsLeft; ++i) {
    int firstVertex = geometry->m_vertices.getSize();
    int firstTriangle = geometry->m_triangles.getSize();
    geometry->m_vertices.expandBy(3);
    geometry->m_triangles.expandBy(3);

    hkGeometry::Triangle &t = geometry->m_triangles[triIndex];
    hkSimdFloat32 r = hkSimdFloat32::fromFloat(radius);
    const hkVector4f &a = geometry->m_vertices[t.m_a];
    const hkVector4f &b = geometry->m_vertices[t.m_b];
    const hkVector4f &c = geometry->m_vertices[t.m_c];

    hkVector4f &ab = geometry->m_vertices[firstVertex];
    hkVector4f &bc = geometry->m_vertices[firstVertex + 1];
    hkVector4f &ca = geometry->m_vertices[firstVertex + 2];

    ab.setAdd(b, a);
    ab.normalize<3>();
    ab.mul(r);
    bc.setAdd(c, b);
    bc.normalize<3>();
    bc.mul(r);
    ca.setAdd(c, a);
    ca.normalize<3>();
    ca.mul(r);

    hkGeometry::Triangle &t0 = geometry->m_triangles[firstTriangle];
    hkGeometry::Triangle &t1 = geometry->m_triangles[firstTriangle + 1];
    hkGeometry::Triangle &t2 = geometry->m_triangles[firstTriangle + 2];

    t0.m_a = t.m_a;
    t0.m_b = firstVertex;
    t0.m_c = firstVertex + 2;
    t1.m_a = firstVertex;
    t1.m_b = t.m_b;
    t1.m_c = firstVertex + 1;
    t2.m_a = firstVertex + 2;
    t2.m_b = firstVertex + 1;
    t2.m_c = t.m_c;

    t.m_a = firstVertex;
    t.m_b = firstVertex + 1;
    t.m_c = firstVertex + 2;

    int childDepth = recursionsLeft - 1 - i;
    _subdivideRecursive(geometry, firstTriangle, radius, childDepth);
    _subdivideRecursive(geometry, firstTriangle + 1, radius, childDepth);
    _subdivideRecursive(geometry, firstTriangle + 2, radius, childDepth);
  }
}
}   // namespace ns_subdivideRecursive

// @f4 0x141928db0  Havok/common/visualize/shape/hkDisplaySphere.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplaySphere_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141928e00
namespace ns_hkDisplaySphere_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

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
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x90 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplaySphere_scalar_deleting_dtor
