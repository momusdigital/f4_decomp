// Functions of Havok/common/visualize/shape/hkDisplayAABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/Vector4.h"
#include "types/hkGeometry.h"

// @f4 0x141929670  Havok/common/visualize/shape/hkDisplayAABB.cpp:15
namespace ns_hkDisplayAABB_ctor {
// addr: 0x141929670
// src: reasoned constructor sequence (display geometry base, then AABB extents)

extern void* hkDisplayGeometry_vftable[];
extern void* hkDisplayAABB_vftable[];
extern "C" const __m128 g_vectorfConstants_29_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_30_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_31_m128_f32_0;


struct DisplayGeometry
{
    DisplayGeometry(int32_t type) : f08(0xffff0001), f10(0), f60(type)
    {
        vtbl = hkDisplayGeometry_vftable;
        __m128* p = &f20;
        p[0] = g_vectorfConstants_29_m128_f32_0;
        p[1] = g_vectorfConstants_30_m128_f32_0;
        p[2] = g_vectorfConstants_31_m128_f32_0;
        p[3] = _mm_setzero_ps();
    }

    void* vtbl;
    int32_t f08;
    void* f10;
    char pad18[8];
    __m128 f20;
    __m128 f30;
    __m128 f40;
    __m128 f50;
    int32_t f60;
};

struct DisplayAABBBase : public DisplayGeometry
{
    DisplayAABBBase() : DisplayGeometry(3)
    {
        vtbl = hkDisplayAABB_vftable;
    }
};

struct DisplayAABB : public DisplayAABBBase
{
    DisplayAABB(const Vector4& min, const Vector4& max);

    Vector4 m_minExtent;
    Vector4 m_maxExtent;
};

DisplayAABB::DisplayAABB(const Vector4& min, const Vector4& max)
    : m_minExtent(min), m_maxExtent(max)
{
}
}   // namespace ns_hkDisplayAABB_ctor

// @f4 0x1419296e0  Havok/common/visualize/shape/hkDisplayAABB.cpp:35
#pragma push_macro("_reserve")
namespace ns_hkDisplayAABB_buildGeometry {
#define _reserve hkArrayUtil_reserve
#undef _reserve
extern unsigned char hkGeometry_vftable[], hkContainerHeapAllocator_s_alloc[];
extern int hkMemoryRouter_s_memoryRouter;
struct Triangle { int a,b,c,material; };
struct hkGeometry {
    hkGeometry() : reference(0xffff0001), vtable(hkGeometry_vftable) {}
    void* vtable; // +0x00
    unsigned reference; // +0x08
    hkArray<hkVector4f> vertices; // +0x10
    hkArray<Triangle> triangles; // +0x20
};
struct Router {
    void* m_stack[11]; // +0x00
    hkMemoryAllocator* heap; // +0x58
};
struct hkDisplayAABB {
    void* vtable; // +0x00
    uint64_t reference; // +0x08
    hkGeometry* m_geometry; // +0x10
    void* m_parent; // +0x18
    hkTransformf m_transform; // +0x20
    void* m_displayType; // +0x60
    void* m_userData; // +0x68
    hkVector4f m_minExtent; // +0x70
    hkVector4f m_maxExtent; // +0x80
    void buildGeometry();
};
struct Object;
void hkArrayUtil_reserve(void*,void*,Object*,int,int);
template<class T> static __forceinline T& append(hkArray<T>& a) { return *a._expandBy(*reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc),1); }
void hkDisplayAABB::buildGeometry() {
    Router* router=static_cast<Router*>(TlsGetValue(static_cast<unsigned long>(hkMemoryRouter_s_memoryRouter)));
    hkGeometry* geometry=new (router->heap->blockAlloc(sizeof(hkGeometry))) hkGeometry;
    m_geometry=geometry;
    append(geometry->vertices).set(m_minExtent(0),m_minExtent(1),m_minExtent(2),0.0f);
    append(m_geometry->vertices).set(m_minExtent(0),m_minExtent(1),m_maxExtent(2),0.0f);
    append(m_geometry->vertices).set(m_maxExtent(0),m_minExtent(1),m_maxExtent(2),0.0f);
    append(m_geometry->vertices).set(m_maxExtent(0),m_minExtent(1),m_minExtent(2),0.0f);
    append(m_geometry->vertices).set(m_minExtent(0),m_maxExtent(1),m_minExtent(2),0.0f);
    append(m_geometry->vertices).set(m_minExtent(0),m_maxExtent(1),m_maxExtent(2),0.0f);
    append(m_geometry->vertices).set(m_maxExtent(0),m_maxExtent(1),m_maxExtent(2),0.0f);
    append(m_geometry->vertices).set(m_maxExtent(0),m_maxExtent(1),m_minExtent(2),0.0f);
    Triangle& face0=append(m_geometry->triangles);
    face0.a=0;
    face0.b=3;
    face0.c=1;
    face0.material=-1;
    Triangle& face1=append(m_geometry->triangles);
    face1.a=1;
    face1.b=3;
    face1.c=2;
    face1.material=-1;
    Triangle& face2=append(m_geometry->triangles);
    face2.a=2;
    face2.b=6;
    face2.c=5;
    face2.material=-1;
    Triangle& face3=append(m_geometry->triangles);
    face3.a=5;
    face3.b=1;
    face3.c=2;
    face3.material=-1;
    Triangle& face4=append(m_geometry->triangles);
    face4.a=5;
    face4.b=6;
    face4.c=4;
    face4.material=-1;
    Triangle& face5=append(m_geometry->triangles);
    face5.a=4;
    face5.b=6;
    face5.c=7;
    face5.material=-1;
    Triangle& face6=append(m_geometry->triangles);
    face6.a=7;
    face6.b=3;
    face6.c=0;
    face6.material=-1;
    Triangle& face7=append(m_geometry->triangles);
    face7.a=0;
    face7.b=4;
    face7.c=7;
    face7.material=-1;
    Triangle& face8=append(m_geometry->triangles);
    face8.a=0;
    face8.b=1;
    face8.c=4;
    face8.material=-1;
    Triangle& face9=append(m_geometry->triangles);
    face9.a=4;
    face9.b=1;
    face9.c=5;
    face9.material=-1;
    Triangle& face10=append(m_geometry->triangles);
    face10.a=2;
    face10.b=3;
    face10.c=6;
    face10.material=-1;
    Triangle& face11=append(m_geometry->triangles);
    face11.a=6;
    face11.b=3;
    face11.c=7;
    face11.material=-1;
}
}   // namespace ns_hkDisplayAABB_buildGeometry
#pragma pop_macro("_reserve")

// @f4 0x141929fc0  Havok/common/visualize/shape/hkDisplayAABB.cpp:77
namespace ns_hkDisplayAABB_getWireframeGeometry {
class hkDisplayGeometry : public hkReferencedObject {
protected:
    hkGeometry *m_geometry;
    hkTransformf m_transform;
    int m_type;
};
class hkDisplayAABB : public hkDisplayGeometry {
    hkVector4f m_minExtent, m_maxExtent;
public:
    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
};

// src: PC_PDB_2019 0x141929fc0
void hkDisplayAABB::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a)
{
    lines._setSize(a, 24);

    lines[0].set(m_minExtent(0), m_minExtent(1), m_minExtent(2));
    lines[1].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2));

    lines[2].set(m_minExtent(0), m_minExtent(1), m_minExtent(2));
    lines[3].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2));

    lines[4].set(m_minExtent(0), m_minExtent(1), m_minExtent(2));
    lines[5].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2));

    lines[6].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2));
    lines[7].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2));

    lines[8].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2));
    lines[9].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2));

    lines[10].set(m_maxExtent(0), m_maxExtent(1), m_maxExtent(2));
    lines[11].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2));

    lines[12].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2));
    lines[13].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2));

    lines[14].set(m_minExtent(0), m_maxExtent(1), m_minExtent(2));
    lines[15].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2));

    lines[16].set(m_maxExtent(0), m_maxExtent(1), m_minExtent(2));
    lines[17].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2));

    lines[18].set(m_minExtent(0), m_maxExtent(1), m_maxExtent(2));
    lines[19].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2));

    lines[20].set(m_minExtent(0), m_minExtent(1), m_maxExtent(2));
    lines[21].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2));

    lines[22].set(m_maxExtent(0), m_minExtent(1), m_maxExtent(2));
    lines[23].set(m_maxExtent(0), m_minExtent(1), m_minExtent(2));
}
}   // namespace ns_hkDisplayAABB_getWireframeGeometry

// @f4 0x14192a3d0  Havok/common/visualize/shape/hkDisplayAABB.cpp:66
// src: PC_PDB_2019 0x14192a3d0
class hkVector4f;
class hkDisplayAABB {
public:
    class hkVector4f const & getMinExtent();
};

class hkVector4f const & hkDisplayAABB::getMinExtent()
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x70);
}

// @f4 0x14192a3e0  Havok/common/visualize/shape/hkDisplayAABB.cpp:72
namespace ns_hkDisplayAABB_getMaxExtent {
struct hkDisplayAABB;

struct hkDisplayAABB
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    void* getMaxExtent();
};


void* hkDisplayAABB::getMaxExtent()
{
    return &m80;
}
}   // namespace ns_hkDisplayAABB_getMaxExtent

// @f4 0x14192a3f0  Havok/common/visualize/shape/hkDisplayAABB.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplayAABB_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14192a440
namespace ns_hkDisplayAABB_scalar_deleting_dtor {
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
}   // namespace ns_hkDisplayAABB_scalar_deleting_dtor
