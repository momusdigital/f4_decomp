// Functions of Havok/common/visualize/shape/hkDisplayConvex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x1419292c0  Havok/common/visualize/shape/hkDisplayConvex.cpp:13
// addr: 0x1419292c0
// src: reasoned constructor sequence

extern void* hkDisplayGeometry_vftable[];
extern void* hkDisplayConvex_vftable[];
extern "C" const __m128 g_vectorfConstants_29_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_30_m128_f32_0;
extern "C" const __m128 g_vectorfConstants_31_m128_f32_0;

struct DisplayConvex
{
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

DisplayConvex* hkDisplayConvex_ctor(DisplayConvex* self, void* geom)
{
    self->f10 = 0;
    self->f08 = 0xffff0001;
    self->f60 = 6;
    self->vtbl = hkDisplayGeometry_vftable;
    __m128* p = &self->f20;
    p[0] = g_vectorfConstants_29_m128_f32_0;
    p[1] = g_vectorfConstants_30_m128_f32_0;
    p[2] = g_vectorfConstants_31_m128_f32_0;
    p[3] = _mm_setzero_ps();
    self->vtbl = hkDisplayConvex_vftable;
    self->f10 = geom;
    return self;
}

// @f4 0x141929320  Havok/common/visualize/shape/hkDisplayConvex.cpp:19
namespace ns_hkDisplayConvex_buildGeometry {
// src: PC_PDB_2019 (hkDisplayConvex), 112 bytes
class hkDisplayConvex {
public:
    virtual void buildGeometry();
};

// The base display object draws no geometry.
// src: PC_PDB_2019 0x141929320
void hkDisplayConvex::buildGeometry()
{
}
}   // namespace ns_hkDisplayConvex_buildGeometry

// @f4 0x141929330  Havok/common/visualize/shape/hkDisplayConvex.cpp:25
class hkGeometry : public hkReferencedObject {
public:
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
class hkDisplayGeometry : public hkReferencedObject {
protected:
  hkGeometry *m_geometry;
  hkTransformf m_transform;
  int m_type;
};
class hkDisplayConvex : public hkDisplayGeometry {
public:
  virtual void getWireframeGeometry(hkArrayBase<hkVector4f> &lines,
                                    hkMemoryAllocator &a);
};
// src: PC_PDB_2019 0x141929330
void hkDisplayConvex::getWireframeGeometry(hkArrayBase<hkVector4f> &lines,
                                           hkMemoryAllocator &a) {
  if (!m_geometry)
    return;
  for (int i = m_geometry->m_triangles.getSize() - 1; i >= 0; --i) {

    int va = m_geometry->m_triangles[i].m_a;
    int vb = m_geometry->m_triangles[i].m_b;
    int vc = m_geometry->m_triangles[i].m_c;
    lines._pushBack(a, m_geometry->m_vertices[va]);
    lines._pushBack(a, m_geometry->m_vertices[vb]);
    lines._pushBack(a, m_geometry->m_vertices[va]);
    lines._pushBack(a, m_geometry->m_vertices[vc]);
    lines._pushBack(a, m_geometry->m_vertices[vb]);
    lines._pushBack(a, m_geometry->m_vertices[vc]);
  }
}

// @f4 0x141929550  Havok/common/visualize/shape/hkDisplayConvex.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplayConvex_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419295a0
namespace ns_hkDisplayConvex_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayConvex_scalar_deleting_dtor
