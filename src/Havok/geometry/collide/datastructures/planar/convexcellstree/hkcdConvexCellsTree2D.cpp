// Functions of Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree2D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/HkReferencedObject.h"
#include "fields/hkcdPlanarGeometry.h"

// @f4 0x1420372d0  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:349
// src: PC_PDB_2019 0x1420372d0

extern "C" __m128i hkInt64Vector4Impl_vec2x64_max_hkcdConvexCellsTree2D(__m128i a, __m128i b)
{
    __m128i sa = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), 0xf5);
    __m128i sb = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), 0xf5);
    __m128i diff = _mm_sub_epi64(a, b);
    __m128i diffsign = _mm_xor_si128(sb, sa);
    __m128i sd = _mm_shuffle_epi32(_mm_srai_epi32(diff, 31), 0xf5);
    __m128i t0 = _mm_and_si128(b, sd);
    __m128i t1 = _mm_and_si128(b, sa);
    __m128i t2 = _mm_andnot_si128(sa, a);
    __m128i t3 = _mm_andnot_si128(sd, a);
    __m128i r0 = _mm_or_si128(t3, t0);
    __m128i r1 = _mm_or_si128(t2, t1);
    return _mm_or_si128(_mm_andnot_si128(diffsign, r0), _mm_and_si128(r1, diffsign));
}

// @f4 0x142037ad0  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.inl:16
namespace ns_hkcdConvexCellsTree_ctor_hkcdPlanarGeometryPolygonCollection {
typedef uint64_t code_t(...);
typedef void *LPVOID;

extern int hkMemoryRouter_s_memoryRouter;
extern uint64_t PTR_hkcdPlanarEntity_vftable;
extern uint64_t PTR_hkcdConvexCellsTree_vftable_hkcdPlanarGeometryPolygonCollection;
extern "C" __declspec(dllimport) uint64_t TlsGetValue(...);
uint64_t * hkcdPlanarGeometry_ctor_int(uint64_t *a1,int64_t a2,int32_t a3,int64_t a4);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = ((1 + oldVal) & 0xffff) | (oldVal & 0xffff0000);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}
static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if ((((&o->m8)[0] >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

uint64_t * hkcdConvexCellsTree_ctor_hkcdPlanarGeometryPolygonCollection(uint64_t *self,int64_t geom)
{

  int64_t *pl2;
  LPVOID pv3;
  int64_t l4;
  int64_t *pl5;

  l4 = *(int64_t *)&((fields::hkcdPlanarGeometry *)geom)->m_debugger_m_pntr;
  *(uint32_t *)(1 + self) = 0xffff0001;
  *self = (uint64_t)(&PTR_hkcdPlanarEntity_vftable);
  if ((l4 != 0)) {
    HkAddReference(((void *)l4));
  }
  self[2] = l4;
  pl5 = (int64_t *)0x0;
  *self = (uint64_t)(&PTR_hkcdConvexCellsTree_vftable_hkcdPlanarGeometryPolygonCollection);
  *(3 + self) = 0;
  HkAddReference((void *)geom);
  self[4] = geom;
  pv3 = (LPVOID)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
  l4 = (**(code_t **)(**(int64_t **)(0x58 + (int64_t)pv3) + 8)) (*(int64_t **)((int64_t)pv3 + 0x58),0x30);
  if (l4 != 0) {
    pl5 = (int64_t *)hkcdPlanarGeometry_ctor_int((uint64_t *)(l4),0,0,0);
  }
  pl2 = (int64_t *)self[3];
  if (((pl2 != (int64_t *)0x0) && (pl2 != pl5))) {
    HkRemoveReference(pl2);
  }
  self[3] = (uint64_t)(pl5);
  return self;
}
}   // namespace ns_hkcdConvexCellsTree_ctor_hkcdPlanarGeometryPolygonCollection

// @f4 0x142037c00  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdConvexCellsTree_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x142037c50  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree2D.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdConvexCellsTree2D_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x142037ca0
namespace ns_hkcdConvexCellsTree_scalar_deleting_dtor_hkcdPlanarGeometryPolygonCollection {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection(void* self);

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
    hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdConvexCellsTree_scalar_deleting_dtor_hkcdPlanarGeometryPolygonCollection

// @f4 0x142037d00
namespace ns_hkcdConvexCellsTree2D_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection(void* self);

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
    hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdConvexCellsTree2D_scalar_deleting_dtor
