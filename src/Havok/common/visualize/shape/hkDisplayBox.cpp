// Functions of Havok/common/visualize/shape/hkDisplayBox in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkGeometry.h"

// @f4 0x141aab250  Havok/common/visualize/shape/hkDisplayBox.cpp:14
namespace ns_hkDisplayBox_ctor_hkVector4f {
extern void* hkDisplayGeometry_vftable;
extern void* hkDisplayBox_vftable;
extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

union VtableSlot
{
    void* base;
    void* derived;
};

struct hkDisplayBox
{
    VtableSlot vtbl;
    uint32_t flags;
    uint8_t unk0c[4];
    uint64_t unk10;
    uint64_t unk18;
    __m128 vec20;
    __m128 vec30;
    __m128 vec40;
    __m128 vec50;
    uint32_t kind;
    uint8_t unk64[0xc];
    float extents[4];
};

hkDisplayBox* hkDisplayBox_ctor(hkDisplayBox* self, const float* halfExtents)
{
    self->flags = 0xffff0001u;
    self->unk10 = 0;
    self->kind = 2;
    self->vtbl.base = &hkDisplayGeometry_vftable;
    void* derivedVtable = &hkDisplayBox_vftable;
    self->vec20 = g_vectorfConstants_29_m128_f32_0;
    self->vec30 = g_vectorfConstants_30_m128_f32_0;
    (&self->vec40)[0] = g_vectorfConstants_31_m128_f32_0;
    self->vec50 = _mm_setzero_ps();
    self->vtbl.derived = derivedVtable;
    hkDisplayBox* result = self;
    _mm_storeu_ps(self->extents, _mm_load_ps(halfExtents));
    _mm_store_ps(self->extents, _mm_load_ps(halfExtents));
    return result;
}
}   // namespace ns_hkDisplayBox_ctor_hkVector4f

// @f4 0x141aab2c0  Havok/common/visualize/shape/hkDisplayBox.cpp:20
// src: PC_PDB_2019 0x141aab2c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char hkDisplayGeometry_vftable[];
extern char hkDisplayBox_vftable[];

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

class hkDisplayBox
{
public:
    hkDisplayBox();

    void* vtable00;
    uint32_t m_memSizeAndRefCount;   // 08
    uint8_t pad0C[0x4];
    uint64_t m_geometry;   // 10
    uint8_t pad18[0x8];
    __m128 unk20;   // 20
    __m128 unk30;   // 30
    __m128 unk40;   // 40
    __m128 unk50;   // 50
    uint32_t m_type;   // 60
    uint8_t pad64[0xc];
    struct { __m128 unk00; } m_halfExtents;   // 70 hkVector4f
};

hkDisplayBox::hkDisplayBox()
{
    m_memSizeAndRefCount = (uint32_t)0xffff0001;
    m_geometry = 0;
    m_type = (uint32_t)0x2;
    ((void**)this)[0] = hkDisplayGeometry_vftable;
    unk20 = g_vectorfConstants_29_m128_f32_0;
    unk30 = g_vectorfConstants_30_m128_f32_0;
    unk40 = g_vectorfConstants_31_m128_f32_0;
    unk50 = _mm_setzero_ps();
    m_halfExtents.unk00 = _mm_setzero_ps();
    ((void**)this)[0] = hkDisplayBox_vftable;
}

// @f4 0x141aab320  Havok/common/visualize/shape/hkDisplayBox.cpp:25
struct Matrix4 {
    __m128 row0;
    __m128 row1;
    __m128 row2;
    __m128 row3;
};

struct Target {
    uint8_t unk00[0x20];
    __m128 field20;
    __m128 field30;
    __m128 field40;
    __m128 field50;
    uint8_t unk60[0x10];
    __m128 field70;
};

void hkDisplayBox_setParameters(Target* target, const __m128* value, const Matrix4* matrix)
{
    target->field70 = *value;
    target->field20 = matrix->row0;
    target->field30 = matrix->row1;
    target->field40 = matrix->row2;
    target->field50 = matrix->row3;
}

// @f4 0x141aab360  Havok/common/visualize/shape/hkDisplayBox.cpp:55
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplayBox_buildGeometry {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141aab360, hkDisplayBox::buildGeometry); layout via Geiger-1 hklayout

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayBox;
class hkDisplayGeometry;
struct hkGeometry;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
// Havok/common/visualize/shape/hkdisplaygeometry.h:19  (size 0x70)
class hkDisplayGeometry : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkDisplayGeometry member (folded code or pure virtual)
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
// Havok/common/visualize/shape/hkdisplaybox.h:14  (size 0x80)
class hkDisplayBox : public hkDisplayGeometry
{
public:
    // virtual list not emitted: base hkDisplayGeometry: slot 4 (+0x20) holds _purecall, not a hkDisplayGeometry member (folded code or pure virtual)
    virtual void buildGeometry();   // the target
    hkVector4f m_halfExtents;   // 0x70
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
        void set(int a, int b, int c, int material = -1) { m_a = a; m_b = b; m_c = c; m_material = material; }   // src: Havok 2014 SDK hkGeometry.h Triangle::set (as in 1419284e0)
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkGeometry();   // slot 0 (+0x0)
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};


void hkDisplayBox::buildGeometry()
{
    m_geometry = new hkGeometry;
    hkVector4f* v = m_geometry->m_vertices.expandBy(8);

    v[0].set(-m_halfExtents(0), m_halfExtents(1), m_halfExtents(2));
    v[1].set(m_halfExtents(0), m_halfExtents(1), m_halfExtents(2));
    v[2].set(m_halfExtents(0), -m_halfExtents(1), m_halfExtents(2));
    v[3].set(-m_halfExtents(0), -m_halfExtents(1), m_halfExtents(2));
    v[4].set(-m_halfExtents(0), m_halfExtents(1), -m_halfExtents(2));
    v[5].set(m_halfExtents(0), m_halfExtents(1), -m_halfExtents(2));
    v[6].set(m_halfExtents(0), -m_halfExtents(1), -m_halfExtents(2));
    v[7].set(-m_halfExtents(0), -m_halfExtents(1), -m_halfExtents(2));

    m_geometry->m_triangles.expandBy(1)->set(3, 2, 1);
    m_geometry->m_triangles.expandBy(1)->set(3, 1, 0);
    m_geometry->m_triangles.expandBy(1)->set(6, 7, 4);
    m_geometry->m_triangles.expandBy(1)->set(6, 4, 5);
    m_geometry->m_triangles.expandBy(1)->set(4, 7, 3);
    m_geometry->m_triangles.expandBy(1)->set(4, 3, 0);
    m_geometry->m_triangles.expandBy(1)->set(2, 6, 5);
    m_geometry->m_triangles.expandBy(1)->set(2, 5, 1);
    m_geometry->m_triangles.expandBy(1)->set(7, 6, 2);
    m_geometry->m_triangles.expandBy(1)->set(7, 2, 3);
    m_geometry->m_triangles.expandBy(1)->set(1, 5, 4);
    m_geometry->m_triangles.expandBy(1)->set(1, 4, 0);
}
}   // namespace ns_hkDisplayBox_buildGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aaba40  Havok/common/visualize/shape/hkDisplayBox.cpp:85
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplayBox_getWireframeGeometry {
// src: rebuilt from the listing and PDB layouts; declarations per Havok 2014 SDK headers (no body in SDK)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayBox;
class hkDisplayGeometry;
enum hkDisplayGeometryType {};   // enumerators are not in the PDB facts
class hkDisplayGeometry : public hkReferencedObject
{
public:
    hkGeometry* m_geometry;   // 0x10
    hkTransformf m_transform;   // 0x20
    hkDisplayGeometryType m_type;   // 0x60
};
class hkDisplayBox : public hkDisplayGeometry
{
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> & lines, hkMemoryAllocator & a);   // the target
    hkVector4f m_halfExtents;   // 0x70
};

void hkDisplayBox::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a)
{
    lines._setSize(a, 24);

    hkVector4f points[8];

    {
        for (int i = 0; i < 8; i++)
        {
            hkVector4f v = m_halfExtents;
            if (i & 1) v(0) *= -1.0f;
            if (i & 2) v(1) *= -1.0f;
            if (i & 4) v(2) *= -1.0f;
            points[i] = v;
        }
    }

    {
        int k = 0;
        for (int i = 0; i < 8; i++)
        {
            for (int bit = 1; bit < 8; bit <<= 1)
            {
                int j = i ^ bit;

                if (i < j)
                {
                    lines[k++] = points[i];
                    lines[k++] = points[j];
                }
            }
        }
    }
}
}   // namespace ns_hkDisplayBox_getWireframeGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141aabc50  Havok/common/visualize/shape/hkDisplayBox.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplayBox_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141aabca0
namespace ns_hkDisplayBox_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x80 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayBox_scalar_deleting_dtor
