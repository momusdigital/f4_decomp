// Functions of Havok/common/visualize/shape/hkDisplayCapsule in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkGeometry.h"

// @f4 0x141928e60  Havok/common/visualize/shape/hkDisplayCapsule.cpp:16
namespace ns_hkDisplayCapsule_ctor {
struct hkDisplayCapsule;
struct hkVector4f;
struct Object3;

struct hkDisplayCapsule
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    hkGeometry* m_geometry; // +0x10
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    int m_type; // +0x60
    uint8_t pad64[0xc];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    float m_radius; // +0x90
    int m_numSides; // +0x94
    int m_numHeightSegments; // +0x98
};

struct hkVector4f
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};


extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern unsigned char hkDisplayGeometry_vftable[];
extern unsigned char hkDisplayCapsule_vftable[];

hkDisplayCapsule* hkDisplayCapsule_ctor(hkDisplayCapsule* apThis, const hkVector4f& top, Object3* bottom, float radius, int numSides, int numHeightSegments)
{
    apThis->m_memSizeAndRefCount = 0xffff0001;
    apThis->m_geometry = 0;
    apThis->m_type = 8;
    (&apThis->m0)[0] = hkDisplayGeometry_vftable;
    apThis->m20 = g_vectorfConstants_29_m128_f32_0;
    apThis->m30 = g_vectorfConstants_30_m128_f32_0;
    apThis->m40 = g_vectorfConstants_31_m128_f32_0;
    apThis->m50 = _mm_setzero_ps();
    (&apThis->m0)[0] = hkDisplayCapsule_vftable;
    apThis->m_numSides = numSides;
    apThis->m_numHeightSegments = numHeightSegments;
    apThis->m70 = (&top.m0)[0];
    __m128 value2 = (&bottom->m0)[0];
    apThis->m_radius = radius;
    apThis->m80 = value2;
    return apThis;
}
}   // namespace ns_hkDisplayCapsule_ctor

// @f4 0x141928ef0  Havok/common/visualize/shape/hkDisplayCapsule.cpp:23
namespace ns_hkDisplayCapsule_buildGeometry {
struct Object;
struct hkMemoryAllocator;
struct Object3;
struct hkDisplayCapsule;

struct Object
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* __restrict m58;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual Object3* blockAlloc(int);
};

struct Object3
{
    void* __restrict m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    int m18;
    unsigned int m1c;
    void* __restrict m20;
    int m28;
    int m2c;
};

struct hkDisplayCapsule
{
    uint8_t pad0[0x10];
    void* m_geometry;
    uint8_t pad18[0x58];
    uint8_t m70;
    uint8_t pad71[0xf];
    uint8_t m80;
    uint8_t pad81[0xf];
    float m_radius;
    int m_numSides;
    int m_numHeightSegments;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkGeometry_vftable[];
extern unsigned char g_vectorfConstants_29_m128_f32_0[];
void hkGeometryUtils_createCapsuleGeometry(void*, void*, float, int, int, void*, Object3*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkDisplayCapsule_buildGeometry(hkDisplayCapsule* apArg1)
{
    Object3* __restrict value3;
    Object3* __restrict result2 = (Object3*)(TlsGetValue(hkMemoryRouter_s_memoryRouter))->m58->blockAlloc(0x30);
    if (0 != result2) {
        result2->m8 = 0xffff0001;
        result2->m0 = hkGeometry_vftable;
        (&result2->m1c)[0] = 0x80000000;
        (&result2->m10)[0] = 0;
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        (&result2->m2c)[0] = 0x80000000;
        value3 = result2;
    } else {
        value3 = 0;
    }
    int value4 = apArg1->m_numSides;
    float value5 = apArg1->m_radius;
    apArg1->m_geometry = value3;
    hkGeometryUtils_createCapsuleGeometry(&apArg1->m70, &apArg1->m80, value5, (apArg1->m_numHeightSegments), value4, (g_vectorfConstants_29_m128_f32_0), value3);
}
}   // namespace ns_hkDisplayCapsule_buildGeometry

// @f4 0x141928fa0  Havok/common/visualize/shape/hkDisplayCapsule.cpp:30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDisplayCapsule_getWireframeGeometry {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkDisplayCapsule::getWireframeGeometry (0x141928fa0, 605 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?getWireframeGeometry@hkDisplayCapsule@@UEAAXAEAV?$hkArrayBase@VhkVector4f@@@@AEAVhkMemoryAllocator@@@Z
// signature:  public: virtual void __cdecl hkDisplayCapsule::getWireframeGeometry(class hkArrayBase<class hkVector4f> &,class hkMemoryAllocator &)
// params:     hkArrayBase<hkVector4f> & lines, hkMemoryAllocator & a
// locals:     tempGeometry  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1418319c0 hkGeometryUtils::createCapsuleGeometry
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
// vcalls:     through vtable slots +0x20 (slot 4)
//   vtable:   hkDisplayCapsule: base hkDisplayGeometry: slot 4 (+0x20) holds _purecall, not a hkDisplayGeometry member (folded code or pure virtual)
//   vtable:   hkDisplayGeometry: slot 4 (+0x20) holds _purecall, not a hkDisplayGeometry member (folded code or pure virtual)
//   vtable:   hkGeometry: virtuals declared in vftable order (1 entries)
// lines:      27 statement groups from the dev PDB line table (1.10.155 rva 0x1928f90, relocations only)
//   +0x00..+0x0c hkdisplaycapsule.cpp:30  3 ins
//   +0x0d..+0x18 hkdisplaycapsule.cpp:31  2 ins
//   +0x19..+0x23 hkdisplaycapsule.cpp:32  2 ins
//   +0x24..+0x25 hkdisplaycapsule.cpp:31  1 ins
//   +0x26..+0x2e hkdisplaycapsule.cpp:32  1 ins
//   +0x2f..+0x39 hkdisplaycapsule.cpp:31  2 ins
//   +0x3a..+0x3c hkdisplaycapsule.cpp:30  1 ins
//   +0x3d..+0x40 hkdisplaycapsule.cpp:31  1 ins
//   +0x41..+0x56 hkdisplaycapsule.cpp:32  4 ins
//   +0x57..+0x5a hkdisplaycapsule.cpp:31  1 ins
//   +0x5b..+0x65 hkdisplaycapsule.cpp:32  2 ins
//   +0x66..+0x75 hkdisplaycapsule.cpp:31  3 ins
//   +0x76..+0x80 hkdisplaycapsule.cpp:32  3 ins
//   +0x81..+0x8c hkdisplaycapsule.cpp:31  2 ins
//   +0x8d..+0x91 hkdisplaycapsule.cpp:32  1 ins  calls ?createCapsuleGeometry@hkGeometryUtils@@SAXAEBVhkVector4f@@0
//   +0x92..+0xc7 hkdisplaycapsule.cpp:34  8 ins
//   +0xc8..+0xcf hkdisplaycapsule.cpp:31  2 ins
//   +0xd0..+0xd4 hkdisplaycapsule.cpp:36  1 ins
//   +0xd5..+0xd9 hkdisplaycapsule.cpp:37  2 ins
//   +0xda..+0xdf hkdisplaycapsule.cpp:36  2 ins
//   +0xe0..+0xf9 hkdisplaycapsule.cpp:39  10 ins
//   +0xfa..+0x102 hkdisplaycapsule.cpp:40  3 ins
//   +0x103..+0x140 hkdisplaycapsule.cpp:42  17 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x141..+0x17f hkdisplaycapsule.cpp:43  17 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x180..+0x18c hkdisplaycapsule.cpp:37  3 ins
//   +0x18d..+0x1d4 hkdisplaycapsule.cpp:34  12 ins
//   +0x1d5..+0x25c hkdisplaycapsule.cpp:47  27 ins  calls qword ptr [rax + 0x20], qword ptr [rax + 0x20]
//   statement order: 30 31 32 31 32 31 30 31 32 31 32 31 32 31 32 34 31 36 37 36 39 40 42 43 37 34 47
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkDisplayCapsule.obj  (module hkDisplayCapsule.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Visualize/Shape/hkDisplayCapsule.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Visualize/hkVisualize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/visualize/shape/hkdisplaycapsule.h:14
// types:      5 defined here, 0 forward-declared, 1 enums
// enums:      hkDisplayGeometryType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDisplayCapsule;
class hkDisplayGeometry;
struct hkGeometry;
class hkGeometryUtils;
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
// Havok/common/visualize/shape/hkdisplaycapsule.h:14  (size 0xa0)
class hkDisplayCapsule : public hkDisplayGeometry
{
public:
    // virtual list not emitted: base hkDisplayGeometry: slot 4 (+0x20) holds _purecall, not a hkDisplayGeometry member (folded code or pure virtual)
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f> & lines, hkMemoryAllocator & a) throw();   // the target
    hkVector4f m_top;   // 0x70
    hkVector4f m_bottom;   // 0x80
    float m_radius;   // 0x90
    int m_numSides;   // 0x94
    int m_numHeightSegments;   // 0x98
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
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};
// Havok/common/geometryutilities/misc/hkgeometryutils.h:18  (size 0x1)
class hkGeometryUtils
{
public:
    static void createCapsuleGeometry(hkVector4f const & start, hkVector4f const & end, float radius, int heightSamples, int thetaSamples, hkTransformf const & transform, hkGeometry & geometryOut) throw();   // callee 0x1418319c0
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkDisplayCapsule hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 160 ? 1 : -1];
typedef char hkl_off0_m_top[offsetof(hkl_t0, m_top) == 112 ? 1 : -1];
typedef char hkl_off0_m_bottom[offsetof(hkl_t0, m_bottom) == 128 ? 1 : -1];
typedef char hkl_off0_m_radius[offsetof(hkl_t0, m_radius) == 144 ? 1 : -1];
typedef char hkl_off0_m_numSides[offsetof(hkl_t0, m_numSides) == 148 ? 1 : -1];
typedef char hkl_off0_m_numHeightSegments[offsetof(hkl_t0, m_numHeightSegments) == 152 ? 1 : -1];
typedef hkDisplayGeometry hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 112 ? 1 : -1];
typedef char hkl_off1_m_geometry[offsetof(hkl_t1, m_geometry) == 16 ? 1 : -1];
typedef char hkl_off1_m_transform[offsetof(hkl_t1, m_transform) == 32 ? 1 : -1];
typedef char hkl_off1_m_type[offsetof(hkl_t1, m_type) == 96 ? 1 : -1];
typedef hkGeometry hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 48 ? 1 : -1];
typedef char hkl_off2_m_vertices[offsetof(hkl_t2, m_vertices) == 16 ? 1 : -1];
typedef char hkl_off2_m_triangles[offsetof(hkl_t2, m_triangles) == 32 ? 1 : -1];
typedef hkGeometry::Triangle hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_a[offsetof(hkl_t3, m_a) == 0 ? 1 : -1];
typedef char hkl_off3_m_b[offsetof(hkl_t3, m_b) == 4 ? 1 : -1];
typedef char hkl_off3_m_c[offsetof(hkl_t3, m_c) == 8 ? 1 : -1];
typedef char hkl_off3_m_material[offsetof(hkl_t3, m_material) == 12 ? 1 : -1];
typedef hkGeometryUtils hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 1 ? 1 : -1];

extern const hkTransformf g_vectorfConstants_29_m128_f32_0;

void hkDisplayCapsule::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a) throw()
{
    hkGeometry tempGeometry;
    hkGeometryUtils::createCapsuleGeometry(m_top, m_bottom, m_radius, m_numHeightSegments, m_numSides, g_vectorfConstants_29_m128_f32_0, tempGeometry);
    for (int i = 0; i < tempGeometry.m_triangles.getSize(); i++)
    {
        const hkGeometry::Triangle& t = tempGeometry.m_triangles[i];
        for (int j = 0; j < 3; j++)
        {
            int k = (j + 1) % 3;
            if ((&t.m_a)[j] < (&t.m_a)[k])
            {
                lines._pushBack(a, tempGeometry.m_vertices[(&t.m_a)[j]]);
                lines._pushBack(a, tempGeometry.m_vertices[(&t.m_a)[k]]);
            }
        }
    }
}
}   // namespace ns_hkDisplayCapsule_getWireframeGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141929210  Havok/common/visualize/shape/hkDisplayCapsule.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplayCapsule_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141929260
namespace ns_hkDisplayCapsule_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xa0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayCapsule_scalar_deleting_dtor
