// Functions of Scaleform/render/d3d1x/D3D1x_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>
#include <stddef.h>
#include <intrin.h>
#include <emmintrin.h>
#include <cstring>
#include <math.h>
#include "hkPlanarPrelude.h"
#include "shared/MovieDefRootNode.h"
#include "shared/ObjectSlot.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/Interface.h"
#include "shared/RefCounted.h"
#include "enums/Scaleform_Render.h"
#include "enums/Scaleform_Render_D3D1x_ShaderDesc.h"
#include "enums/Scaleform_Render_RBGenericImpl.h"

// @f4 0x142145990  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL {
struct RenderBuffer {
    virtual void unk00();
    virtual void AddRef();
};

struct Source {
    RenderBuffer* ref;
};

struct Holder {
    RenderBuffer* ref;
};

Holder* Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL(Holder* holder, Source* src)
{
    RenderBuffer* previous = src->ref;
    if (previous != 0)
        previous->AddRef();
    holder->ref = src->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL

// @f4 0x142145a60  Scaleform/kernel/sf_alg.h:31
namespace ns_Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_Render_RenderTarget {
struct RenderBuffer {
    virtual void unk00() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

void Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_Render_RenderTarget(RenderBuffer** a, RenderBuffer** b)
{
    if (*a)
        (*a)->AddRef();

    RenderBuffer* oldFirst = *a;

    if (*b)
        (*b)->AddRef();

    if (*a)
        (*a)->Release();

    *a = *b;

    if (oldFirst)
        oldFirst->AddRef();

    if (*b)
        (*b)->Release();

    *b = oldFirst;

    if (oldFirst)
        oldFirst->Release();
}
}   // namespace ns_Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_Render_RenderTarget

// @f4 0x142145bf0  Scaleform/render/Render_Matrix2x4.h:111
void Scaleform_Render_Matrix2x4_float_SetToAppend(void*);

void* Scaleform_Render_Matrix2x4_float_ctor_D3D1x_HAL(void* apArg1)
{
    Scaleform_Render_Matrix2x4_float_SetToAppend(apArg1);
    return apArg1;
}

// @f4 0x142145c10  Scaleform/render/Render_Matrix2x4.h:110
void Scaleform_Render_Matrix2x4_float_SetToAppend_2(void*);

void* Scaleform_Render_Matrix2x4_float_ctor_D3D1x_HAL_2(void* apArg1)
{
    Scaleform_Render_Matrix2x4_float_SetToAppend_2(apArg1);
    return apArg1;
}

// @f4 0x142145c70  Scaleform/render/Render_Matrix3x4.h:123
void Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Matrix2x4(void*);

void* Scaleform_Render_Matrix3x4_float_ctor_Matrix2x4(void* apArg1)
{
    Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Matrix2x4(apArg1);
    return apArg1;
}

// @f4 0x142145d00  Scaleform/render/Render_Matrix4x4.h:133
void Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4(void*);

void* Scaleform_Render_Matrix4x4_float_ctor_D3D1x_HAL(void* apArg1)
{
    Scaleform_Render_Matrix4x4_float_MultiplyMatrix_Matrix3x4(apArg1);
    return apArg1;
}

// @f4 0x142145d20  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_ctor {
struct ID3D11DepthStencilView
{
    virtual void QueryInterface();
    virtual void AddRef();
};


ObjectSlot* Scaleform_Ptr_ID3D11DepthStencilView_ctor(ObjectSlot* slot, ID3D11DepthStencilView* pobj)
{
    if (pobj)
        pobj->AddRef();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_ctor

// @f4 0x142145da0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_ctor {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};


ObjectSlot* Scaleform_Ptr_ID3D11RenderTargetView_ctor(ObjectSlot* slot, Object* pobj)
{
    if (pobj)
        pobj->unknown008();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_ctor

// @f4 0x142145e00  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_BlendPrimitive_ctor_D3D1x_HAL(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x142145e40  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_BlendPrimitive_ctor_D3D1x_HAL_2(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x142145e90  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x142145ee0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL_2 {
struct RenderBuffer {
    virtual void unk00();
    virtual void unk08();
};

struct Source {
    RenderBuffer* ref;
};

struct Holder {
    RenderBuffer* ref;
};

Holder* Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL_2(Holder* holder, Source* src)
{
    RenderBuffer* previous = src->ref;
    if (previous != 0)
        previous->unk08();
    holder->ref = src->ref;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL_2

// @f4 0x142145f20  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL_3 {
namespace Scaleform {
namespace Render {
class RenderTarget {
public:
    virtual ~RenderTarget();
    virtual void AddRef();
    virtual void Release();
};
}
template <class C>
class Ptr {
public:
    Ptr(C* pobj);
    C* pObject;
};
}

// src: PC_PDB_2019 0x142145f20
template <>
Scaleform::Ptr<Scaleform::Render::RenderTarget>::Ptr(Scaleform::Render::RenderTarget* pobj) {
    if (pobj)
        pobj->AddRef();
    pObject = pobj;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_ctor_D3D1x_HAL_3

// @f4 0x142145f70  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_StereoImplBase_ctor(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x1421460c0  Scaleform/render/render_shaderhal.h:109
namespace ns_Scaleform_Render_ShaderHAL_ctor {
// src: PC_PDB_2019 0x1421460c0
// Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,
// Scaleform::Render::D3D1x::ShaderInterface>::ShaderHAL(ThreadCommandQueue*)

extern "C" {
extern char Scaleform_Render_ShaderHAL_vftable[];
void Scaleform_Render_HAL_ctor(void* self, void* queue);
void Scaleform_Render_D3D1x_ShaderManager_ctor(void* self, void* owner);
}

namespace Scaleform {
namespace Render {
class ThreadCommandQueue {};
namespace D3D1x {
struct PoolOwner {};
struct VertexFormat {};
struct ShaderPair { uint64_t words[5]; };
}
}
}

typedef uint64_t U64;

// src: PC_PDB_2019 0x1421460c0
void* Scaleform_Render_ShaderHAL_ctor(void* self, Scaleform::Render::ThreadCommandQueue* commandQueue)
{
    char* const base = (char*)self;
    Scaleform_Render_HAL_ctor(self, commandQueue);
    *(void**)base = Scaleform_Render_ShaderHAL_vftable;

    Scaleform::Render::D3D1x::ShaderPair* const shader =
        (Scaleform::Render::D3D1x::ShaderPair*)(base + 0x330);
    shader->words[0] = 0;
    shader->words[1] = 0;
    shader->words[2] = 0;
    shader->words[3] = 0;
    shader->words[4] = 0;

    Scaleform_Render_D3D1x_ShaderManager_ctor(base + 0x358, base + 0x30);

    unsigned char* const pb = (unsigned char*)(base + 0x38608);
    *pb = 0;
    memset(base + 0x385e8, *pb, 32);
    memset(base + 0x385c8, 0, 24);
    *(unsigned char*)(base + 0x385e0) = 0;

    *(void**)(base + 0x38610) = self;
    *(U64*)(base + 0x38618) = 0;
    *(U64*)(base + 0x38620) = 0;
    *(U64*)(base + 0x38628) = 0;
    *(U64*)(base + 0x38630) = 0;
    *(U64*)(base + 0x38638) = 0;
    *(U64*)(base + 0x38640) = 0;
    *(U64*)(base + 0x38648) = 0;
    *(U64*)(base + 0x38650) = 0;

    memset(base + 0x38658, 0, 48);
    return self;
}
}   // namespace ns_Scaleform_Render_ShaderHAL_ctor

// @f4 0x142146240
namespace ns_Scaleform_Render_HAL_BlendStackEntry_ctor {
struct Object;
struct BlendStackEntry;
struct RenderBuffer;
struct Object4;

struct Object
{
    void* m0; // +0x0
    RenderBuffer* m8; // +0x8
    Object4* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
};

struct BlendStackEntry
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
};

struct RenderBuffer
{
    virtual void vf0();
    virtual void vf1();
};

struct Object4
{
    virtual void vf0();
    virtual void AddRef();
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);

void* Scaleform_Render_HAL_BlendStackEntry_ctor(BlendStackEntry* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1();
    }
    apArg1->m8 = apArg2->m8;
    if (apArg2->m10 != 0)
    {
        apArg2->m10->AddRef();
    }
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m19 = apArg2->m19;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_HAL_BlendStackEntry_ctor

// @f4 0x142146310  Scaleform/render/render_filtersle.h:38
namespace ns_Scaleform_Render_BlurFilterState_ctor {
extern "C" void* Scaleform_Render_Color_ctor(void*);
extern "C" void vector_constructor_iterator(void*, size_t, int, void* (*)(void*));

namespace Scaleform { namespace Render {
template<class T> struct Point { T x, y; Point() : x(0), y(0) {} };
struct Color {
    unsigned char Blue, Green, Red, Alpha;
    void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a) {
        Red = r; Green = g; Blue = b; Alpha = a;
    }
};
struct BlurFilterParams {
    unsigned int Mode, Passes;
    float BlurX, BlurY;
    Point<float> Offset;
    float Strength;
    Color Colors[2];
    BlurFilterParams() : Mode(0), Passes(1), BlurX(100.0f), BlurY(100.0f), Offset(), Strength(1.0f) {
        vector_constructor_iterator(Colors, sizeof(Color), 2, Scaleform_Render_Color_ctor);
        Colors[0].SetRGBA(0,0,0,255);
        Colors[1].SetRGBA(0,0,0,0);
    }
};
struct BlurFilterState {
    int MaxTexOps, Passes;
    bool Prims, UsesOriginal;
    BlurFilterParams PassParams[3];
    float SizeX, SizeY;
    int Samples, Quads, SamplesPerQuad;
    const BlurFilterParams* CurPass;
    int BoxTCs, BaseTCs, TotalTCs, VertexAttrs;
    BlurFilterState(int maxTex);
};

// src: PC_PDB_2019 0x142146310
BlurFilterState::BlurFilterState(int maxTex)
    : MaxTexOps(maxTex), Passes(0), Prims(false), UsesOriginal(false) {}
}}
}   // namespace ns_Scaleform_Render_BlurFilterState_ctor

// @f4 0x142146590  Scaleform/render/d3d1x/D3D1x_HAL.cpp:55
namespace ns_Scaleform_Render_D3D1x_HAL_ctor {
struct HAL;

struct HAL
{
    void* m0; // +0x0
    uint8_t pad8[0x38680];
    void* m38688; // +0x38688
    void* m38690; // +0x38690
    void* m38698; // +0x38698
    void* m386a0; // +0x386a0
    unsigned char m386a8; // +0x386a8
    uint8_t pad386a9[0x21f];
    unsigned char m388c8; // +0x388c8
    uint8_t pad388c9[0xef];
    void* m389b8; // +0x389b8
    int m389c0; // +0x389c0
    uint8_t pad389c4[0x1e4];
    int m38ba8; // +0x38ba8
};

extern unsigned char Scaleform_Render_D3D1x_HAL_vftable[];
extern void* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ShaderHAL_ctor(void*, void*, void*);
void Scaleform_Render_D3D1x_RenderSync_ctor(void*);
void Scaleform_Render_D3D1x_MeshCache_ctor(void*, void*, void*);

void* Scaleform_Render_D3D1x_HAL_ctor(HAL* apArg1, void* commandQueue, void* arMeshCacheParams)
{
    Scaleform_Render_ShaderHAL_ctor(apArg1, commandQueue, arMeshCacheParams);
    apArg1->m0 = Scaleform_Render_D3D1x_HAL_vftable;
    apArg1->m38688 = 0;
    apArg1->m38690 = 0;
    apArg1->m38698 = 0;
    apArg1->m386a0 = 0;
    Scaleform_Render_D3D1x_MeshCache_ctor(&apArg1->m386a8, Scaleform_Memory_pGlobalHeap, arMeshCacheParams);
    Scaleform_Render_D3D1x_RenderSync_ctor(&apArg1->m388c8);
    apArg1->m389b8 = 0;
    apArg1->m38ba8 = 0;
    apArg1->m389c0 = 5;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_ctor

// @f4 0x142146630
namespace ns_Scaleform_Render_MatrixState_ctor_D3D1x_HAL {
extern uint8_t Scaleform_RefCountImplCore_vftable;
extern uint8_t Scaleform_Render_MatrixState_vftable;
void Scaleform_RefCountImpl_AddRef(uint8_t *);

// Scaleform RefCountImplCore head: vtable and an atomic count.
struct RefCountHead {
    const void *vtable;
    volatile int32_t refCount;
};

// Four-component rectangle; assignment goes through a by-value setter.
struct Rect4 {
    uint32_t x1, y1, x2, y2;
    void Set(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { x1 = a; y1 = b; x2 = c; y2 = d; }
    Rect4 &operator=(const Rect4 &r) { Set(r.x1, r.y1, r.x2, r.y2); return *this; }
};

uint8_t * Scaleform_Render_MatrixState_ctor_D3D1x_HAL(uint8_t *self,uint8_t *a1)
{
    RefCountHead *head = (RefCountHead *)self;
    head->vtable = &Scaleform_RefCountImplCore_vftable;
    head->refCount = 1;
    head->vtable = &Scaleform_Render_MatrixState_vftable;
    *(uint32_t *)(self + 0x10) = *(uint32_t *)(a1 + 0x10);
    *(uint32_t *)(self + 0x14) = *(uint32_t *)(a1 + 0x14);
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(a1 + 0x18);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(a1 + 0x1c);
    *(uint32_t *)(self + 0x20) = *(uint32_t *)(a1 + 0x20);
    *(uint32_t *)(self + 0x24) = *(uint32_t *)(a1 + 0x24);
    *(uint32_t *)(self + 0x28) = *(uint32_t *)(a1 + 0x28);
    *(uint32_t *)(self + 0x2c) = *(uint32_t *)(a1 + 0x2c);
    *(uint32_t *)(self + 0x30) = *(uint32_t *)(a1 + 0x30);
    *(uint32_t *)(self + 0x34) = *(uint32_t *)(a1 + 0x34);
    *(uint32_t *)(self + 0x38) = *(uint32_t *)(a1 + 0x38);
    *(uint32_t *)(self + 0x3c) = *(uint32_t *)(a1 + 0x3c);
    *(uint32_t *)(self + 0x40) = *(uint32_t *)(a1 + 0x40);
    *(uint32_t *)(self + 0x44) = *(uint32_t *)(a1 + 0x44);
    *(uint32_t *)(self + 0x48) = *(uint32_t *)(a1 + 0x48);
    *(uint32_t *)(self + 0x4c) = *(uint32_t *)(a1 + 0x4c);
    *(uint32_t *)(self + 0x50) = *(uint32_t *)(a1 + 0x50);
    *(uint32_t *)(self + 0x54) = *(uint32_t *)(a1 + 0x54);
    *(uint32_t *)(self + 0x58) = *(uint32_t *)(a1 + 0x58);
    *(uint32_t *)(self + 0x5c) = *(uint32_t *)(a1 + 0x5c);
    *(uint32_t *)(self + 0x60) = *(uint32_t *)(a1 + 0x60);
    *(uint32_t *)(self + 100) = *(uint32_t *)(a1 + 100);
    *(uint32_t *)(self + 0x68) = *(uint32_t *)(a1 + 0x68);
    *(uint32_t *)(self + 0x6c) = *(uint32_t *)(a1 + 0x6c);
    *(uint32_t *)(self + 0x70) = *(uint32_t *)(a1 + 0x70);
    *(uint32_t *)(self + 0x74) = *(uint32_t *)(a1 + 0x74);
    *(uint32_t *)(self + 0x78) = *(uint32_t *)(a1 + 0x78);
    *(uint32_t *)(self + 0x7c) = *(uint32_t *)(a1 + 0x7c);
    *(uint32_t *)(self + 0x80) = *(uint32_t *)(a1 + 0x80);
    *(uint32_t *)(self + 0x84) = *(uint32_t *)(a1 + 0x84);
    *(uint32_t *)(self + 0x88) = *(uint32_t *)(a1 + 0x88);
    *(uint32_t *)(self + 0x8c) = *(uint32_t *)(a1 + 0x8c);
    *(uint32_t *)(self + 0x90) = *(uint32_t *)(a1 + 0x90);
    *(uint32_t *)(self + 0x94) = *(uint32_t *)(a1 + 0x94);
    *(uint32_t *)(self + 0x98) = *(uint32_t *)(a1 + 0x98);
    *(uint32_t *)(self + 0x9c) = *(uint32_t *)(a1 + 0x9c);
    *(uint32_t *)(self + 0xa0) = *(uint32_t *)(a1 + 0xa0);
    *(uint32_t *)(self + 0xa4) = *(uint32_t *)(a1 + 0xa4);
    *(uint32_t *)(self + 0xa8) = *(uint32_t *)(a1 + 0xa8);
    *(uint32_t *)(self + 0xac) = *(uint32_t *)(a1 + 0xac);
    *(uint32_t *)(self + 0xb0) = *(uint32_t *)(a1 + 0xb0);
    *(uint32_t *)(self + 0xb4) = *(uint32_t *)(a1 + 0xb4);
    *(uint32_t *)(self + 0xb8) = *(uint32_t *)(a1 + 0xb8);
    *(uint32_t *)(self + 0xbc) = *(uint32_t *)(a1 + 0xbc);
    *(uint32_t *)(self + 0xc0) = *(uint32_t *)(a1 + 0xc0);
    *(uint32_t *)(self + 0xc4) = *(uint32_t *)(a1 + 0xc4);
    *(uint32_t *)(self + 200) = *(uint32_t *)(a1 + 200);
    *(uint32_t *)(self + 0xcc) = *(uint32_t *)(a1 + 0xcc);
    *(uint32_t *)(self + 0xd0) = *(uint32_t *)(a1 + 0xd0);
    *(uint32_t *)(self + 0xd4) = *(uint32_t *)(a1 + 0xd4);
    *(uint32_t *)(self + 0xd8) = *(uint32_t *)(a1 + 0xd8);
    *(uint32_t *)(self + 0xdc) = *(uint32_t *)(a1 + 0xdc);
    *(uint32_t *)(self + 0xe0) = *(uint32_t *)(a1 + 0xe0);
    *(uint32_t *)(self + 0xe4) = *(uint32_t *)(a1 + 0xe4);
    *(uint32_t *)(self + 0xe8) = *(uint32_t *)(a1 + 0xe8);
    *(uint32_t *)(self + 0xec) = *(uint32_t *)(a1 + 0xec);
    *(uint32_t *)(self + 0xf0) = *(uint32_t *)(a1 + 0xf0);
    *(uint32_t *)(self + 0xf4) = *(uint32_t *)(a1 + 0xf4);
    *(uint32_t *)(self + 0xf8) = *(uint32_t *)(a1 + 0xf8);
    *(uint32_t *)(self + 0xfc) = *(uint32_t *)(a1 + 0xfc);
    *(uint32_t *)(self + 0x100) = *(uint32_t *)(a1 + 0x100);
    *(uint32_t *)(self + 0x104) = *(uint32_t *)(a1 + 0x104);
    *(uint32_t *)(self + 0x108) = *(uint32_t *)(a1 + 0x108);
    *(uint32_t *)(self + 0x10c) = *(uint32_t *)(a1 + 0x10c);
    *(uint32_t *)(self + 0x110) = *(uint32_t *)(a1 + 0x110);
    *(uint32_t *)(self + 0x114) = *(uint32_t *)(a1 + 0x114);
    *(uint32_t *)(self + 0x118) = *(uint32_t *)(a1 + 0x118);
    *(uint32_t *)(self + 0x11c) = *(uint32_t *)(a1 + 0x11c);
    *(uint32_t *)(self + 0x120) = *(uint32_t *)(a1 + 0x120);
    *(uint32_t *)(self + 0x124) = *(uint32_t *)(a1 + 0x124);
    *(uint32_t *)(self + 0x128) = *(uint32_t *)(a1 + 0x128);
    *(uint32_t *)(self + 300) = *(uint32_t *)(a1 + 300);
    *(uint32_t *)(self + 0x130) = *(uint32_t *)(a1 + 0x130);
    *(uint32_t *)(self + 0x134) = *(uint32_t *)(a1 + 0x134);
    *(uint32_t *)(self + 0x138) = *(uint32_t *)(a1 + 0x138);
    *(uint32_t *)(self + 0x13c) = *(uint32_t *)(a1 + 0x13c);
    *(uint32_t *)(self + 0x140) = *(uint32_t *)(a1 + 0x140);
    *(uint32_t *)(self + 0x144) = *(uint32_t *)(a1 + 0x144);
    *(uint32_t *)(self + 0x148) = *(uint32_t *)(a1 + 0x148);
    *(uint32_t *)(self + 0x14c) = *(uint32_t *)(a1 + 0x14c);
    *(uint32_t *)(self + 0x150) = *(uint32_t *)(a1 + 0x150);
    *(uint32_t *)(self + 0x154) = *(uint32_t *)(a1 + 0x154);
    *(uint32_t *)(self + 0x158) = *(uint32_t *)(a1 + 0x158);
    *(uint32_t *)(self + 0x15c) = *(uint32_t *)(a1 + 0x15c);
    *(uint32_t *)(self + 0x160) = *(uint32_t *)(a1 + 0x160);
    *(uint32_t *)(self + 0x164) = *(uint32_t *)(a1 + 0x164);
    *(uint32_t *)(self + 0x168) = *(uint32_t *)(a1 + 0x168);
    *(uint32_t *)(self + 0x16c) = *(uint32_t *)(a1 + 0x16c);
    *(uint32_t *)(self + 0x170) = *(uint32_t *)(a1 + 0x170);
    *(uint32_t *)(self + 0x174) = *(uint32_t *)(a1 + 0x174);
    *(uint32_t *)(self + 0x178) = *(uint32_t *)(a1 + 0x178);
    *(uint32_t *)(self + 0x17c) = *(uint32_t *)(a1 + 0x17c);
    *(uint32_t *)(self + 0x180) = *(uint32_t *)(a1 + 0x180);
    *(uint32_t *)(self + 0x184) = *(uint32_t *)(a1 + 0x184);
    *(uint32_t *)(self + 0x188) = *(uint32_t *)(a1 + 0x188);
    *(uint32_t *)(self + 0x18c) = *(uint32_t *)(a1 + 0x18c);
    *(uint32_t *)(self + 400) = *(uint32_t *)(a1 + 400);
    *(uint32_t *)(self + 0x194) = *(uint32_t *)(a1 + 0x194);
    *(uint32_t *)(self + 0x198) = *(uint32_t *)(a1 + 0x198);
    *(uint32_t *)(self + 0x19c) = *(uint32_t *)(a1 + 0x19c);
    *(uint32_t *)(self + 0x1a0) = *(uint32_t *)(a1 + 0x1a0);
    *(uint32_t *)(self + 0x1a4) = *(uint32_t *)(a1 + 0x1a4);
    *(uint32_t *)(self + 0x1a8) = *(uint32_t *)(a1 + 0x1a8);
    *(uint32_t *)(self + 0x1ac) = *(uint32_t *)(a1 + 0x1ac);
    *(uint32_t *)(self + 0x1b0) = *(uint32_t *)(a1 + 0x1b0);
    *(uint32_t *)(self + 0x1b4) = *(uint32_t *)(a1 + 0x1b4);
    *(uint32_t *)(self + 0x1b8) = *(uint32_t *)(a1 + 0x1b8);
    *(uint32_t *)(self + 0x1bc) = *(uint32_t *)(a1 + 0x1bc);
    *(Rect4 *)(self + 0x1c0) = *(Rect4 *)(a1 + 0x1c0);
    *(Rect4 *)(self + 0x1d0) = *(Rect4 *)(a1 + 0x1d0);
    *(uint32_t *)(self + 0x1e0) = *(uint32_t *)(a1 + 0x1e0);
    *(uint32_t *)(self + 0x1e4) = *(uint32_t *)(a1 + 0x1e4);
    *(uint32_t *)(self + 0x1e8) = *(uint32_t *)(a1 + 0x1e8);
    *(uint32_t *)(self + 0x1ec) = *(uint32_t *)(a1 + 0x1ec);
    *(uint32_t *)(self + 0x1f0) = *(uint32_t *)(a1 + 0x1f0);
    *(uint32_t *)(self + 500) = *(uint32_t *)(a1 + 500);
    *(uint32_t *)(self + 0x1f8) = *(uint32_t *)(a1 + 0x1f8);
    *(uint32_t *)(self + 0x1fc) = *(uint32_t *)(a1 + 0x1fc);
    *(uint32_t *)(self + 0x200) = *(uint32_t *)(a1 + 0x200);
    *(uint32_t *)(self + 0x204) = *(uint32_t *)(a1 + 0x204);
    *(uint32_t *)(self + 0x208) = *(uint32_t *)(a1 + 0x208);
    *(uint32_t *)(self + 0x20c) = *(uint32_t *)(a1 + 0x20c);
    *(uint32_t *)(self + 0x210) = *(uint32_t *)(a1 + 0x210);
    *(uint32_t *)(self + 0x214) = *(uint32_t *)(a1 + 0x214);
    *(uint32_t *)(self + 0x218) = *(uint32_t *)(a1 + 0x218);
    *(uint32_t *)(self + 0x21c) = *(uint32_t *)(a1 + 0x21c);
    *(uint32_t *)(self + 0x220) = *(uint32_t *)(a1 + 0x220);
    *(uint32_t *)(self + 0x224) = *(uint32_t *)(a1 + 0x224);
    *(uint32_t *)(self + 0x228) = *(uint32_t *)(a1 + 0x228);
    *(uint32_t *)(self + 0x22c) = *(uint32_t *)(a1 + 0x22c);
    *(uint32_t *)(self + 0x230) = *(uint32_t *)(a1 + 0x230);
    *(uint32_t *)(self + 0x234) = *(uint32_t *)(a1 + 0x234);
    *(uint32_t *)(self + 0x238) = *(uint32_t *)(a1 + 0x238);
    *(uint32_t *)(self + 0x23c) = *(uint32_t *)(a1 + 0x23c);
    *(uint32_t *)(self + 0x240) = *(uint32_t *)(a1 + 0x240);
    *(uint32_t *)(self + 0x244) = *(uint32_t *)(a1 + 0x244);
    *(uint32_t *)(self + 0x248) = *(uint32_t *)(a1 + 0x248);
    *(uint32_t *)(self + 0x24c) = *(uint32_t *)(a1 + 0x24c);
    *(uint32_t *)(self + 0x250) = *(uint32_t *)(a1 + 0x250);
    *(uint32_t *)(self + 0x254) = *(uint32_t *)(a1 + 0x254);
    *(uint32_t *)(self + 600) = *(uint32_t *)(a1 + 600);
    *(uint32_t *)(self + 0x25c) = *(uint32_t *)(a1 + 0x25c);
    *(uint32_t *)(self + 0x260) = *(uint32_t *)(a1 + 0x260);
    *(uint32_t *)(self + 0x264) = *(uint32_t *)(a1 + 0x264);
    *(uint32_t *)(self + 0x268) = *(uint32_t *)(a1 + 0x268);
    *(uint32_t *)(self + 0x26c) = *(uint32_t *)(a1 + 0x26c);
    *(uint32_t *)(self + 0x270) = *(uint32_t *)(a1 + 0x270);
    *(uint32_t *)(self + 0x274) = *(uint32_t *)(a1 + 0x274);
    *(uint32_t *)(self + 0x278) = *(uint32_t *)(a1 + 0x278);
    *(uint32_t *)(self + 0x27c) = *(uint32_t *)(a1 + 0x27c);
    self[0x280] = a1[0x280];
    self[0x281] = a1[0x281];
    *(uint32_t *)(self + 0x284) = *(uint32_t *)(a1 + 0x284);
    if (*(uint8_t **)(a1 + 0x288) != 0) {
        Scaleform_RefCountImpl_AddRef(*(uint8_t **)(a1 + 0x288));
    }
    *(uint64_t *)(self + 0x288) = *(uint64_t *)(a1 + 0x288);
    *(uint64_t *)(self + 0x290) = *(uint64_t *)(a1 + 0x290);
    *(uint32_t *)(self + 0x2a0) = *(uint32_t *)(a1 + 0x2a0);
    *(uint32_t *)(self + 0x2a4) = *(uint32_t *)(a1 + 0x2a4);
    *(uint32_t *)(self + 0x2a8) = *(uint32_t *)(a1 + 0x2a8);
    *(uint32_t *)(self + 0x2ac) = *(uint32_t *)(a1 + 0x2ac);
    *(uint32_t *)(self + 0x2b0) = *(uint32_t *)(a1 + 0x2b0);
    *(uint32_t *)(self + 0x2b4) = *(uint32_t *)(a1 + 0x2b4);
    *(uint32_t *)(self + 0x2b8) = *(uint32_t *)(a1 + 0x2b8);
    *(uint32_t *)(self + 700) = *(uint32_t *)(a1 + 700);
    return self;
}
}   // namespace ns_Scaleform_Render_MatrixState_ctor_D3D1x_HAL

// @f4 0x142146f10  Scaleform/render/Render_Sync.h:184
namespace ns_Scaleform_Render_RenderSync_ctor {
// Scaleform::Render::RenderSync vftable
extern const void* const Scaleform_Render_RenderSync_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH
    {
    public:
        struct Page;

        ListAllocLH() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    template <class T, int PageSize, int SID>
    class ListAllocLH_POD
    {
    public:
        struct Page;

        ListAllocLH_POD() : pFirstPage(0), pLastPage(0), NumElementsInPage(PageSize), pFirstEmptySlot(0), pHeapAddr(this) {}

        Page* pFirstPage;
        Page* pLastPage;
        unsigned NumElementsInPage;
        T* pFirstEmptySlot;
        const void* pHeapAddr;
    };

    namespace Render
    {
        class FenceFrame;
        class FenceImpl;
        class Fence;

        // The game's Render::RenderSync vftable (Scaleform_Render_RenderSync_vftable) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7RenderSync.
        class __declspec(novtable) RenderSync : public RefCountBase<RenderSync, 2>
        {
        public:
            RenderSync();

            List<FenceFrame, FenceFrame> FenceFrames;
            ListAllocLH<FenceFrame, 127, 2> FenceFrameAlloc;
            ListAllocLH_POD<FenceImpl, 127, 2> FenceImplAlloc;
            ListAllocLH<Fence, 127, 2> FenceAlloc;
            unsigned __int64 NextFenceID;
            unsigned int OutstandingFrames;
            bool WithinFrame;
        };

    }

    // The RenderSync vftable is stored by hand right after the base subobject is built,
    // where the compiler would store the real one (before the members are initialized).
    template <>
    inline RefCountBase<Render::RenderSync, 2>::RefCountBase()
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_Render_RenderSync_vftable;
    }

    namespace Render
    {
        // src: PC_PDB_2019 0x142146f10
        RenderSync::RenderSync() : NextFenceID(0), OutstandingFrames(0), WithinFrame(false)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_RenderSync_ctor

// @f4 0x142146fa0  Scaleform/render/render_buffer.h:161
namespace ns_Scaleform_Render_RenderTarget_ctor {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x142146fa0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_Render_RenderBuffer_vftable[];
extern uint8_t Scaleform_Render_RenderTarget_vftable[];

struct Vol_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

uint64_t Scaleform_Render_RenderTarget_ctor(uint8_t* self, uint64_t manager, uint32_t type, uint8_t* bufferSize)
{
    uint32_t t0;
    uint32_t t1;
    *(uint32_t*)(self + 0x10) = type;
    *(uint64_t*)(self + 0x18) = manager;
    *(uint64_t*)(self) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_8_uint32_t*)(self))->f = 1;
    *(uint64_t*)(self + 0x20) = (uint64_t)0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_Render_RenderBuffer_vftable;
    t0 = *(uint32_t*)(bufferSize + 0x4);
    *(uint32_t*)(self + 0x28) = *(uint32_t*)(bufferSize);
    ((uint32_t*)(self + 0x2c))[0] = t0;
    *(uint64_t*)(self) = (uint64_t)Scaleform_Render_RenderTarget_vftable;
    t1 = *(uint32_t*)(bufferSize + 0x4);
    ((uint32_t*)(self + 0x38))[0] = *(uint32_t*)(bufferSize);
    *(uint64_t*)(self + 0x30) = (uint64_t)0;
    *(uint32_t*)(self + 0x3c) = t1;
    return (uint64_t)self;
}
}   // namespace ns_Scaleform_Render_RenderTarget_ctor

// @f4 0x142147000
namespace ns_Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
namespace Scaleform
{
namespace Render
{
namespace HAL
{

struct Object;
struct Object2;
struct RenderTargetEntry;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2bf];
    int m2d0; // +0x2d0
    int m2d4; // +0x2d4
    int m2d8; // +0x2d8
    int m2dc; // +0x2dc
    int m2e0; // +0x2e0
    int m2e4; // +0x2e4
    int m2e8; // +0x2e8
    int m2ec; // +0x2ec
    int m2f0; // +0x2f0
    int m2f4; // +0x2f4
    int m2f8; // +0x2f8
    int m2fc; // +0x2fc
    int m300; // +0x300
    int m304; // +0x304
    int m308; // +0x308
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*);
};

struct RenderTargetEntry
{
    RenderTargetEntry(Object* __that);
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2bf];
    int m2d0; // +0x2d0
    int m2d4; // +0x2d4
    int m2d8; // +0x2d8
    int m2dc; // +0x2dc
    int m2e0; // +0x2e0
    int m2e4; // +0x2e4
    int m2e8; // +0x2e8
    int m2ec; // +0x2ec
    int m2f0; // +0x2f0
    int m2f4; // +0x2f4
    int m2f8; // +0x2f8
    int m2fc; // +0x2fc
    int m300; // +0x300
    int m304; // +0x304
    int m308; // +0x308
};

void Scaleform_Render_MatrixState_ctor_D3D1x_HAL(void*, void*);

// src: PC_PDB_2019 0x142147000
RenderTargetEntry::RenderTargetEntry(Object* __that)
{
    if (__that->m0 != 0)
    {
        __that->m0->vf1(__that);
    }
    this->m0 = __that->m0;
    Scaleform_Render_MatrixState_ctor_D3D1x_HAL(&this->m10, &__that->m10);
    int value = __that->m2dc;
    int value2 = __that->m2d8;
    int value3 = __that->m2d4;
    this->m2d0 = __that->m2d0;
    this->m2d4 = value3;
    this->m2d8 = value2;
    this->m2dc = value;
    this->m2e0 = __that->m2e0;
    this->m2e4 = __that->m2e4;
    this->m2e8 = __that->m2e8;
    this->m2ec = __that->m2ec;
    this->m2f0 = __that->m2f0;
    this->m2f4 = __that->m2f4;
    this->m308 = __that->m308;
    this->m2f8 = __that->m2f8;
    this->m2fc = __that->m2fc;
    this->m300 = __that->m300;
    this->m304 = __that->m304;
}
}
}
}
}   // namespace ns_Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL

// @f4 0x142147100
namespace ns_Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL_2 {
struct RenderTargetEntry;

struct RenderTargetEntry
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2bf];
    void* m2d0; // +0x2d0
    void* m2d8; // +0x2d8
    void* m2e0; // +0x2e0
    void* m2e8; // +0x2e8
    int m2f0; // +0x2f0
    int m2f4; // +0x2f4
    void* m2f8; // +0x2f8
    void* m300; // +0x300
    int m308; // +0x308
};

void Scaleform_Render_MatrixState_ctor_Render_HAL(void*);

void* Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL_2(RenderTargetEntry* apArg1)
{
    apArg1->m0 = 0;
    Scaleform_Render_MatrixState_ctor_Render_HAL(&apArg1->m10);
    apArg1->m2d0 = 0;
    (&apArg1->m2d8)[0] = 0;
    apArg1->m2e0 = 0;
    apArg1->m2e8 = 0;
    apArg1->m2f4 = 1;
    apArg1->m2f0 = 1;
    apArg1->m300 = 0;
    apArg1->m2f8 = 0;
    apArg1->m308 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL_2

// @f4 0x142147170  Scaleform/render/render_events.h:82
namespace ns_Scaleform_Render_ScopedRenderEvent_ctor {
namespace Scaleform {
class String
{
public:
    class DataDesc
    {
    public:
        char pad[8];
        volatile long RefCount;
    };
    DataDesc* pData;

    String(const String& other);
};
}

class MemoryHeap
{
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void Release(Scaleform::String::DataDesc* data) = 0;
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

class RenderEventVtbl
{
public:
    void* slot0;
    void* slot1;
    void (*BeginEvent)(void* self, String name);
};

class RenderEvent
{
public:
    RenderEventVtbl* vptr;
};

class ScopedRenderEvent
{
public:
    RenderEvent& EventObj;

    ScopedRenderEvent(RenderEvent& evt, String eventName, bool trigger);
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142147170
Scaleform::Render::ScopedRenderEvent::ScopedRenderEvent(
    Scaleform::Render::RenderEvent& evt, Scaleform::String eventName, bool trigger)
    : EventObj(evt)
{
    if (trigger)
        EventObj.vptr->BeginEvent(&EventObj, eventName);

    Scaleform::String::DataDesc* data = (Scaleform::String::DataDesc*)
        ((uintptr_t)eventName.pData & ~(uintptr_t)3);
    if (_InterlockedDecrement(&data->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Release(data);
}
}   // namespace ns_Scaleform_Render_ScopedRenderEvent_ctor

// @f4 0x1421472e0
namespace ns_Scaleform_ArrayBase_dtor_HAL {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_HAL(void*, void*);

void Scaleform_ArrayBase_dtor_HAL(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_HAL(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_HAL

// @f4 0x1421473a0
namespace ns_Scaleform_ArrayData_dtor_HAL {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_HAL(void*, void*);

void Scaleform_ArrayData_dtor_HAL(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_HAL(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayData_dtor_HAL

// @f4 0x1421474c0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_FilterStackEntry {
struct Object1478a0;

struct RenderBuffer
{
    virtual void unk00();
    virtual void AddRef();
    virtual void unk10();
};

struct FilterStackEntry
{
    void* pPrimitive;
    RenderBuffer* pRenderTarget;
};

struct Container
{
    FilterStackEntry* data;
    uint64_t size;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Deallocate(void* ptr);
};

extern Object1478a0* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(Interface*);

void Scaleform_ArrayDataBase_dtor_FilterStackEntry(Container* container)
{
    FilterStackEntry* element = container->data - 1;
    uint64_t count = container->size;
    element += count;

    while (count != 0)
    {
        RenderBuffer* ref = element->pRenderTarget;
        if (ref != 0)
            ref->unk10();

        void* ptr = element->pPrimitive;
        if (ptr != 0)
            Scaleform_RefCountImpl_Release(reinterpret_cast<Interface*>(ptr));

        --element;
        --count;
    }

    MemoryHeap* allocator = (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap));
    void* data = container->data;
    allocator->Deallocate(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_FilterStackEntry

// @f4 0x142147540  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_MaskStackEntry {
struct Interface;
struct Object1478a0;

struct MaskStackEntry
{
    void* unk00;
    uint8_t CreateArena[0x18];
};

struct ItemListOwner
{
    MaskStackEntry* data;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* owner);
};
void Scaleform_RefCountImpl_Release(Interface*);

extern Object1478a0* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_MaskStackEntry(ItemListOwner* owner)
{
    uint64_t remaining = owner->count;
    MaskStackEntry* cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        void* item = cursor->unk00;
        if (item != 0)
            Scaleform_RefCountImpl_Release(reinterpret_cast<Interface*>(item));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(owner->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_MaskStackEntry

// @f4 0x1421475b0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_RenderTargetEntry {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_HAL(void*, void*);

void Scaleform_ArrayDataBase_dtor_RenderTargetEntry(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_HAL(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_RenderTargetEntry

// @f4 0x142147670
namespace ns_Scaleform_ArrayLH_dtor_HAL {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_HAL(void*, void*);

void Scaleform_ArrayLH_dtor_HAL(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_HAL(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_HAL

// @f4 0x1421476e0  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_SourceFormatHash {
struct Object1478a0;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

struct Slot {
    int64_t key;
    uint8_t CreateArena[0x30];
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

extern Object1478a0* Scaleform_Memory_pGlobalHeap;

void Scaleform_Hash_dtor_SourceFormatHash(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2)
                slot.key = -2;
        }
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_Hash_dtor_SourceFormatHash

// @f4 0x142147740  Scaleform/kernel/sf_hash.h:1414
namespace ns_Scaleform_HashLH_dtor_SourceFormatHash {
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
inline MemoryHeap& GetAllocator() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform {

namespace Render {
struct SourceFormatHash { unsigned int v[2]; };
struct ResultFormat { char data[0x28]; };
}

template <class C> struct FixedSizeHash {};

template <class C, class T, class HashF>
struct HashNode
{
    struct NodeHashF {};
    C First;
    T Second;
};

template <class C, class HashF>
struct HashsetCachedNodeEntry
{
    intptr_t NextInChain;
    C Value;
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { NextInChain = -2; }
};

template <class C, class T, class HashF, int Stat, class Node, class Entry>
class HashLH
{
public:
    ~HashLH();

    struct TableType
    {
        uintptr_t EntryCount;
        uintptr_t SizeMask;
        Entry* GetEntries() { return (Entry*)(this + 1); }
    };
    TableType* pTable;
};

typedef HashNode<Render::SourceFormatHash, Render::ResultFormat, FixedSizeHash<Render::SourceFormatHash> > LocalNode;
typedef HashLH<Render::SourceFormatHash, Render::ResultFormat, FixedSizeHash<Render::SourceFormatHash>, 2, LocalNode,
    HashsetCachedNodeEntry<LocalNode, LocalNode::NodeHashF> > Hash;

// src: PC_PDB_2019 0x142147740
template <>
Hash::~HashLH()
{
    if (pTable)
    {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            HashsetCachedNodeEntry<LocalNode, LocalNode::NodeHashF>* e = &pTable->GetEntries()[i];
            if (!e->IsEmpty())
                e->Clear();
        }
        GetAllocator().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashLH_dtor_SourceFormatHash

// @f4 0x1421477a0  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_SourceFormatHash {
struct Object1478a0;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

struct Slot {
    int64_t key;
    uint8_t CreateArena[0x30];
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

extern Object1478a0* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor_SourceFormatHash(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2)
                slot.key = -2;
        }
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_SourceFormatHash

// @f4 0x142147800  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_SourceFormatHash {
struct Object1478a0;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

struct Slot {
    int64_t key;
    uint8_t CreateArena[0x30];
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

extern Object1478a0* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_SourceFormatHash(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2)
                slot.key = -2;
        }
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_SourceFormatHash

// @f4 0x142147860  Scaleform/kernel/sf_listalloc.h:96
namespace ns_Scaleform_ListAllocBase_dtor_BeginDisplayData {
class MemoryHeap {
public:
    virtual void v0(); virtual void CreateArena(); virtual void DestroyArena(); virtual void ArenaIsEmpty();
    virtual void CreateHeap(); virtual void SetLimitHandler(); virtual void SetLimit(); virtual void AddRef();
    virtual void Release(); virtual void v9(); virtual void v10(); virtual void Realloc();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace Render { class Fence; }

template <class T, int N> class AllocatorLH {};

// src: PDB
template <class T, int Count, class Allocator>
class ListAllocBase {
public:
    struct Page {
        char items[Count * 0x40];
        Page* next;
    };

    ~ListAllocBase();

    Page* pages;   // src: reasoned
};

template <class T, int Count, class Allocator>
ListAllocBase<T, Count, Allocator>::~ListAllocBase()
{
    Page* page = pages;
    while (page) {
        Page* next = page->next;
        Scaleform_Memory_pGlobalHeap->Free(page);
        page = next;
    }
}

template class ListAllocBase<Render::Fence, 127, AllocatorLH<Render::Fence, 2> >;

}
}   // namespace ns_Scaleform_ListAllocBase_dtor_BeginDisplayData

// @f4 0x1421478a0  Scaleform/kernel/sf_listalloc.h:96
namespace ns_Scaleform_ListAllocBase_dtor_Fence {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

struct Node1478a0 {
    uint8_t unk000[0x7f0];
    Node1478a0* next;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_dtor_Fence(Node1478a0** handle)
{
    Node1478a0* node = *handle;
    if (node == 0)
        return;

    do {
        Node1478a0* next = node->next;
        Scaleform_Memory_pGlobalHeap->unk60(node);
        node = next;
    } while (node != 0);
}
}   // namespace ns_Scaleform_ListAllocBase_dtor_Fence

// @f4 0x1421478e0  Scaleform/kernel/sf_listalloc.h:96
namespace ns_Scaleform_ListAllocBase_dtor_FenceFrame {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace Render { class FenceImpl; }

template <class T, int N> class AllocatorLH_POD {};

// src: PDB
template <class T, int Count, class Allocator>
class ListAllocBase {
public:
    struct Page {
        char items[Count * 0x40];
        Page* next;
    };

    ~ListAllocBase();

    Page* pages;   // src: reasoned
};

template <class T, int Count, class Allocator>
ListAllocBase<T, Count, Allocator>::~ListAllocBase()
{
    Page* page = pages;
    while (page) {
        Page* next = page->next;
        Scaleform_Memory_pGlobalHeap->Free(page);
        page = next;
    }
}

template class ListAllocBase<Render::FenceImpl, 127, AllocatorLH_POD<Render::FenceImpl, 2> >;

}
}   // namespace ns_Scaleform_ListAllocBase_dtor_FenceFrame

// @f4 0x142147920  Scaleform/kernel/sf_listalloc.h:96
namespace ns_Scaleform_ListAllocBase_dtor_FenceImpl {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_dtor_FenceImpl(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace ns_Scaleform_ListAllocBase_dtor_FenceImpl

// @f4 0x142147960
namespace ns_Scaleform_ListAllocLH_Scaleform_Render_Fence_127_2_dtor {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

struct Node1478a0 {
    uint8_t unk000[0x7f0];
    Node1478a0* next;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocLH_Scaleform_Render_Fence_127_2_dtor(Node1478a0** handle)
{
    Node1478a0* node = *handle;
    if (node == 0)
        return;

    do {
        Node1478a0* next = node->next;
        Scaleform_Memory_pGlobalHeap->unk60(node);
        node = next;
    } while (node != 0);
}
}   // namespace ns_Scaleform_ListAllocLH_Scaleform_Render_Fence_127_2_dtor

// @f4 0x1421479a0
namespace ns_Scaleform_ListAllocLH_Scaleform_Render_FenceFrame_127_2_dtor {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace Render { class FenceFrame; }

template <class T, int N> class AllocatorLH {};

// src: PDB
template <class T, int Count, int Align>
class ListAllocLH {
public:
    struct Page {
        char items[Count * 0x40];
        Page* next;
    };

    ~ListAllocLH();

    Page* pages;   // src: reasoned
};

template <class T, int Count, int Align>
ListAllocLH<T, Count, Align>::~ListAllocLH()
{
    Page* page = pages;
    while (page) {
        Page* next = page->next;
        Scaleform_Memory_pGlobalHeap->Free(page);
        page = next;
    }
}

template class ListAllocLH<Render::FenceFrame, 127, 2>;

}
}   // namespace ns_Scaleform_ListAllocLH_Scaleform_Render_FenceFrame_127_2_dtor

// @f4 0x1421479e0
namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_BeginDisplayData_127_2_dtor {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

namespace Render { class FenceImpl; }

template <class T, int N> class AllocatorLH_POD {};

// src: PDB
template <class T, int Count, int Align>
class ListAllocLH_POD {
public:
    struct Page {
        char items[Count * 0x40];
        Page* next;
    };

    ~ListAllocLH_POD();

    Page* pages;   // src: reasoned
};

template <class T, int Count, int Align>
ListAllocLH_POD<T, Count, Align>::~ListAllocLH_POD()
{
    Page* page = pages;
    while (page) {
        Page* next = page->next;
        Scaleform_Memory_pGlobalHeap->Free(page);
        page = next;
    }
}

template class ListAllocLH_POD<Render::FenceImpl, 127, 2>;

}
}   // namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_BeginDisplayData_127_2_dtor

// @f4 0x142147a20
namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_FenceImpl_127_2_dtor {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocLH_POD_Scaleform_Render_FenceImpl_127_2_dtor(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace ns_Scaleform_ListAllocLH_POD_Scaleform_Render_FenceImpl_127_2_dtor

// @f4 0x142147a60  Scaleform/render/render_containers.h:1531
namespace ns_Scaleform_Render_MultiKeyCollection_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_dtor(void*);
void Scaleform_Render_PagedItemBuffer_freePages(void*, int);

void Scaleform_Render_MultiKeyCollection_dtor(Object* apArg1)
{
    Scaleform_Render_PagedItemBuffer_freePages(&apArg1->m10, 0);
    Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_MultiKeyCollection_dtor

// @f4 0x142147aa0  Scaleform/render/render_containers.h:664
namespace ns_Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_dtor {
// src: PC_PDB_2019 0x142147aa0 (function name)
// src: PDB 1.10.155 (class, struct, member, method and template names, layouts of the stand-in types below)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    namespace Render
    {
        // src: PDB 1.10.155 (struct, its Offset member and layout)
        struct VertexElement
        {
            unsigned int Offset;
            unsigned char unknown004[4];   // a union of the attribute word and its enumeration view, not read here
        };

        // src: PDB 1.10.155 (class template, struct Page with its members, pPages, pLast, freePages, the destructor):
        // items are allocated page by page and every page is freed when the buffer goes
        template <class T, int PerPage>
        class PagedItemBuffer
        {
        public:
            struct Page
            {
                Page* pNext;
                unsigned int Count;
                T Items[PerPage];
            };

            ~PagedItemBuffer();

        private:
            void freePages(bool keepLast)
            {
                Page* page = pPages;
                Page* previous = 0;

                while (page)
                {
                    for (unsigned int i = 0; i < page->Count; i++)
                        page->Items[i].~T();
                    if (previous)
                        Memory::Free(previous);
                    previous = page;
                    page = page->pNext;
                }

                if (previous)
                {
                    if (keepLast)
                    {
                        previous->Count = 0;
                    }
                    else
                    {
                        Memory::Free(previous);
                        previous = 0;
                    }
                }

                pLast = pPages = previous;
            }

            Page* pPages;
            Page* pLast;
        };

        template <>
        PagedItemBuffer<VertexElement, 32>::~PagedItemBuffer()
        {
            freePages(false);
        }
    }
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_dtor

// @f4 0x142147cd0
namespace ns_Scaleform_Render_ShaderHAL_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
};

void Scaleform_Render_HAL_dtor(void*);
void Scaleform_Render_D3D1x_ShaderManager_dtor(void*);

void Scaleform_Render_ShaderHAL_dtor(Object* apArg1)
{
    Scaleform_Render_D3D1x_ShaderManager_dtor(&apArg1->m358);
    Scaleform_Render_HAL_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ShaderHAL_dtor

// @f4 0x142147d00  Scaleform/render/render_shader.h:363
namespace ns_Scaleform_Render_StaticShaderManager_dtor {
struct FormatHashNode
{
    int64_t state;
    int64_t nextHash;
    int64_t prevHash;
    int64_t value[4];
};

struct FormatHashTable
{
    void* buckets;
    size_t count;
    FormatHashNode entries[1];
};

struct HashPoolVtable
{
    void* reserved[12];
    void (*release)(void* pool, void* table);
};

struct HashPool
{
    HashPoolVtable* vtable;
};

struct VertexPageBuffer
{
    unsigned char data[16];
};

struct ValuePageBuffer
{
    unsigned char data[16];
};

struct VertexFormatCollection
{
    VertexPageBuffer vertices;
    ValuePageBuffer values;
};

struct StaticShaderManager
{
    void** vftable;
    VertexFormatCollection VFormats;
    void* Profiler;
    FormatHashTable* VertexFormatComputedHash;
};

extern "C" {
extern void* Scaleform_Render_StaticShaderManager_vftable[];
extern HashPool* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_PagedItemBuffer_freePages(void* buffer, bool releaseAll);
void Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_dtor(void* buffer);
}

// src: PC_PDB_2019 0x142147d00
extern "C" void Scaleform_Render_StaticShaderManager_dtor(StaticShaderManager* self)
{
    self->vftable = Scaleform_Render_StaticShaderManager_vftable;
    FormatHashTable* table = self->VertexFormatComputedHash;
    if (table != nullptr)
    {
        size_t count = table->count;
        for (size_t i = 0; i <= count; ++i)
        {
            if (self->VertexFormatComputedHash->entries[i].state != -2)
                self->VertexFormatComputedHash->entries[i].state = -2;
        }

        HashPool* pool = Scaleform_Memory_pGlobalHeap;
        pool->vtable->release(pool, self->VertexFormatComputedHash);
        self->VertexFormatComputedHash = nullptr;
    }
    Scaleform_Render_PagedItemBuffer_freePages(&self->VFormats.values, false);
    Scaleform_Render_PagedItemBuffer_Scaleform_Render_VertexElement_32_dtor(&self->VFormats);
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_dtor

// @f4 0x142147d80
namespace ns_Scaleform_Render_HAL_BlendStackEntry_dtor {
struct RenderBuffer
{
    virtual void unk00();
    virtual void AddRef();
    virtual void unk10();
};

struct BlendStackEntry
{
    RenderBuffer* unk00;
    RenderBuffer* unk08;
    RenderBuffer* unk10;
};

void Scaleform_RefCountImpl_Release(RenderBuffer* object);

void Scaleform_Render_HAL_BlendStackEntry_dtor(BlendStackEntry* holder)
{
    RenderBuffer* first = holder->unk10;
    if (first)
        first->unk10();

    RenderBuffer* second = holder->unk08;
    if (second)
        second->unk10();

    RenderBuffer* third = holder->unk00;
    if (third)
        Scaleform_RefCountImpl_Release(third);
}
}   // namespace ns_Scaleform_Render_HAL_BlendStackEntry_dtor

// @f4 0x142147dc0  Scaleform/render/render_buffer.h:240
namespace ns_Scaleform_Render_DepthStencilBuffer_dtor {
struct DepthStencilBuffer;
struct RenderTargetData;

struct DepthStencilBuffer
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    RenderTargetData* pRenderTargetData; // +0x20
};

struct RenderTargetData
{
    virtual void vf0(int);
};

extern unsigned char Scaleform_Render_RenderBuffer_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_DepthStencilBuffer_dtor(DepthStencilBuffer* apArg1)
{
    apArg1->m0 = Scaleform_Render_RenderBuffer_vftable;
    if (apArg1->pRenderTargetData != 0)
    {
        apArg1->pRenderTargetData->vf0(1);
        apArg1->pRenderTargetData = 0;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_DepthStencilBuffer_dtor

// @f4 0x142147e00
namespace ns_Scaleform_Render_D3D1x_FenceWrapper_dtor {
struct FenceWrapper;
struct ID3D11Query;
struct ID3D11DeviceContext;

struct FenceWrapper
{
    uint8_t pad0[0x20];
    ID3D11DeviceContext* m20; // +0x20
    ID3D11Query* m28; // +0x28
};

struct ID3D11Query
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_D3D1x_FenceWrapper_dtor(FenceWrapper* apArg1)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->Release();
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->Release();
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapper_dtor

// @f4 0x142147e50
namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_dtor {
struct IUnknown {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct FenceWrapperList {
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    IUnknown* second;
    IUnknown* first;
};

extern void* Scaleform_Render_FenceWrapperList_vftable;

void Scaleform_Render_D3D1x_FenceWrapperList_dtor(FenceWrapperList* self)
{
    if (self->first != 0)
        self->first->Release();
    if (self->second != 0)
        self->second->Release();
    self->vtable = &Scaleform_Render_FenceWrapperList_vftable;
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_dtor

// @f4 0x142147ea0
namespace ns_Scaleform_Render_HAL_FilterStackEntry_dtor {
// src: PC_PDB_2019 0x142147ea0
// FilterStackEntry::~FilterStackEntry: release two reference-counted pointers.
void Scaleform_RefCountImpl_Release(void *p);

struct RenderBuffer {
	virtual void Slot0();
	virtual void Slot1();
	virtual void Release();
};

struct FilterStackEntry {
	void *pPrimitive;
	RenderBuffer *pRenderTarget;
};

void Scaleform_Render_HAL_FilterStackEntry_dtor(FilterStackEntry *self)
{
	if (self->pRenderTarget) {
		self->pRenderTarget->Release();
	}
	if (self->pPrimitive) {
		Scaleform_RefCountImpl_Release(self->pPrimitive);
	}
}
}   // namespace ns_Scaleform_Render_HAL_FilterStackEntry_dtor

// @f4 0x142147ed0  Scaleform/render/d3d1x/D3D1x_Shader.h:56
namespace ns_Scaleform_Render_D3D1x_FragShader_dtor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void Scaleform_Render_D3D1x_FragShader_Shutdown();

struct ID3D11PixelShader
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct FragShaderDesc;

struct FragShader
{
    const FragShaderDesc* pDesc;
    ID3D11PixelShader* pProg;
};

void Scaleform_Render_D3D1x_FragShader_dtor(FragShader* const object)
{
    Scaleform_Render_D3D1x_FragShader_Shutdown();
    ID3D11PixelShader* shader = object->pProg;
    if (shader != NULL)
        shader->Release();
}
}   // namespace ns_Scaleform_Render_D3D1x_FragShader_dtor

// @f4 0x142147f00  Scaleform/render/d3d1x/D3D1x_HAL.cpp:59
namespace ns_Scaleform_Render_D3D1x_HAL_dtor {

extern uint8_t Scaleform_Render_D3D1x_HAL_vftable;

void Scaleform_Render_D3D1x_HAL_ShutdownHAL(void* self);
void Scaleform_RefCountImpl_Release(Interface*);
void Scaleform_Render_D3D1x_RenderSync_dtor(unsigned char*);
void Scaleform_Render_D3D1x_MeshCache_dtor(void* p);
void Scaleform_Render_D3D1x_ShaderManager_dtor(void* p);
void Scaleform_Render_HAL_dtor(void* self);

struct IUnknown {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

void Scaleform_Render_D3D1x_HAL_dtor(uint8_t* self)
{
    *(void**)self = &Scaleform_Render_D3D1x_HAL_vftable;
    Scaleform_Render_D3D1x_HAL_ShutdownHAL(self);

    void* p1 = *(void**)(self + 0x389b8);
    if (p1)
        Scaleform_RefCountImpl_Release(reinterpret_cast<Interface*>(p1));

    Scaleform_Render_D3D1x_RenderSync_dtor((self + 0x388c8));
    Scaleform_Render_D3D1x_MeshCache_dtor(self + 0x386a8);

    IUnknown* p2 = *(IUnknown**)(self + 0x386a0);
    if (p2)
        p2->Release();

    IUnknown* p3 = *(IUnknown**)(self + 0x38698);
    if (p3)
        p3->Release();

    Scaleform_Render_D3D1x_ShaderManager_dtor(self + 0x358);
    Scaleform_Render_HAL_dtor(self);
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_dtor

// @f4 0x142147f80
namespace ns_Scaleform_Render_HAL_dtor {
struct MemoryHeap;
struct HAL;
struct Object3;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void* Free(void*);
};

struct HAL
{
    uint8_t pad0[0x28];
    void* m28;
    void* m30;
    void* m38;
    uint8_t pad40[0x40];
    unsigned char m80;
    uint8_t pad81[0x1f];
    void* ma0;
    unsigned char ma8;
    uint8_t pada9[0x147];
    void* m1f0;
    uint8_t pad1f8[0x10];
    void* m208;
    uint8_t pad210[0x30];
    unsigned char m240;
    uint8_t pad241[0x17];
    unsigned char m258;
    uint8_t pad259[0x1f];
    void* m278;
    void* m280;
    uint8_t pad288[0x8];
    unsigned char m290;
    uint8_t pad291[0x1f];
    void* m2b0;
    uint8_t pad2b8[0x20];
    void* m2d8;
};

struct Object3
{
    uint8_t pad0[0x1fc0];
    void* m1fc0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_Render_ProfileModifier_vftable;
extern void* Scaleform_Render_ProfileViews_vftable;
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_ArrayDataBase_dtor_BlendStackEntry(void*);
void* Scaleform_ArrayDataBase_dtor_FilterStackEntry(void*);
void* Scaleform_ArrayDataBase_dtor_MaskStackEntry(void*);
void* Scaleform_ConstructorMov_DestructArray_HAL(void*, void*);
void* Scaleform_Render_RenderQueue_dtor(void*);
void* Scaleform_Render_RenderQueueProcessor_dtor(void*);

void Scaleform_Render_HAL_dtor(HAL* apArg1)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m2d8);
    if (apArg1->m2b0 != 0)
    {
        void* value2 = apArg1->m2b0;
        Object3* cur = (Object3*)value2;
        void* value4;
        do
        {
            value4 = cur->m1fc0;
            Scaleform_Memory_pGlobalHeap->Free(cur);
            cur = (Object3*)value4;
        } while (cur != 0);
    }
    Scaleform_ArrayDataBase_dtor_FilterStackEntry(&apArg1->m290);
    Scaleform_ConstructorMov_DestructArray_HAL(apArg1->m278, apArg1->m280);
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m278);
    Scaleform_ArrayDataBase_dtor_MaskStackEntry(&apArg1->m258);
    Scaleform_ArrayDataBase_dtor_BlendStackEntry(&apArg1->m240);
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m208);
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m1f0);
    Scaleform_Render_RenderQueueProcessor_dtor(&apArg1->ma8);
    if (apArg1->ma0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->ma0);
    }
    Scaleform_Render_RenderQueue_dtor(&apArg1->m80);
    (&apArg1->m30)[0] = &Scaleform_Render_ProfileViews_vftable;
    (&apArg1->m38)[0] = &Scaleform_Render_ProfileModifier_vftable;
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_HAL_dtor

// @f4 0x1421480b0
namespace ns_Scaleform_Render_MatrixState_dtor {
struct MatrixState;

struct MatrixState
{
    uint8_t pad0[0x288];
    void* m288; // +0x288
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_MatrixState_dtor(MatrixState* apArg1)
{
    if (apArg1->m288 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m288);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_MatrixState_dtor

// @f4 0x142148110  Scaleform/render/render_buffer.h:76
namespace ns_Scaleform_Render_RenderBuffer_dtor {
struct RenderBuffer;
struct RenderTargetData;

struct RenderBuffer
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    RenderTargetData* m20; // +0x20
};

struct RenderTargetData
{
    virtual void vf0(int);
};

extern unsigned char Scaleform_Render_RenderBuffer_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_RenderBuffer_dtor(RenderBuffer* apArg1)
{
    apArg1->m0 = Scaleform_Render_RenderBuffer_vftable;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_RenderBuffer_dtor

// @f4 0x142148150
namespace ns_Scaleform_Render_D3D1x_RenderSync_dtor {

class IUnknown
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

extern void* Scaleform_Render_FenceWrapperList_vftable;
void Scaleform_RefCountImpl_Release(Interface*);
void Scaleform_Render_RenderSync_dtor(void* object);

void Scaleform_Render_D3D1x_RenderSync_dtor(unsigned char* self)
{
    IUnknown* a = *(IUnknown**)(self + 0xe8);
    if (a)
        a->Release();

    IUnknown* b = *(IUnknown**)(self + 0xe0);
    if (b)
        b->Release();

    void** vtableSlot = (void**)(self + 0xc0);
    *vtableSlot = &Scaleform_Render_FenceWrapperList_vftable;

    IUnknown* c = *(IUnknown**)(self + 0xb8);
    if (c)
        c->Release();

    IUnknown* d = *(IUnknown**)(self + 0xb0);
    if (d)
        d->Release();

    void* e = *(void**)(self + 0xa8);
    if (e)
        Scaleform_RefCountImpl_Release((Interface*)e);

    Scaleform_Render_RenderSync_dtor(self);
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_dtor

// @f4 0x1421481d0
namespace ns_Scaleform_Render_RenderTarget_dtor {
struct RenderTarget;
struct RenderTargetData;

struct RenderTarget
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    RenderTargetData* m20; // +0x20
};

struct RenderTargetData
{
    virtual void vf0(int);
};

extern unsigned char Scaleform_Render_RenderBuffer_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_RenderTarget_dtor(RenderTarget* apArg1)
{
    apArg1->m0 = Scaleform_Render_RenderBuffer_vftable;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_RenderTarget_dtor

// @f4 0x142148260
namespace ns_Scaleform_Render_D3D1x_ShaderManager_dtor {
struct IUnknown {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};
struct VObject2 {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual __int64 Release();
};
struct VObject3 {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

void Scaleform_Render_StaticShaderManager_dtor(__int64);
void Scaleform_Render_D3D1x_FragShader_Shutdown(__int64);
__int64 Scaleform_Render_D3D1x_VertexShader_Shutdown(__int64);

void Scaleform_Render_D3D1x_ShaderManager_dtor(__int64 obj)
{
    __int64 ptr3;
    __int64 ptr5;
    __int64 ptr = *(__int64*)(obj + 0x37160);
    if (ptr != 0) {
        ((IUnknown*)ptr)->Release();
    }
    unsigned int count = 506;
    __int64 ptr2 = obj + 225640;
    do {
        ptr2 += -120;
        Scaleform_Render_D3D1x_VertexShader_Shutdown(ptr2 + -8);
        ptr3 = *(__int64*)ptr2;
        if (ptr3 != 0) {
            ((VObject2*)ptr3)->Release();
        }
        --count;
    } while ((int)count >= 0);
    unsigned int count2 = 1286;
    __int64 ptr4 = obj + 164800;
    do {
        ptr4 += -128;
        Scaleform_Render_D3D1x_FragShader_Shutdown(ptr4 + -8);
        ptr5 = *(__int64*)ptr4;
        if (ptr5 != 0) {
            ((VObject3*)ptr5)->Release();
        }
        --count2;
    } while ((int)count2 >= 0);
    Scaleform_Render_StaticShaderManager_dtor(obj);
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_dtor

// @f4 0x142148320  Scaleform/render/d3d1x/D3D1x_Shader.h:42
namespace ns_Scaleform_Render_D3D1x_VertexShader_dtor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

void Scaleform_Render_D3D1x_VertexShader_Shutdown();

struct ID3D11PixelShader
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct FragShaderDesc;

struct VertexShader
{
    const FragShaderDesc* pDesc;
    ID3D11PixelShader* pProg;
};

void Scaleform_Render_D3D1x_VertexShader_dtor(VertexShader* const object)
{
    Scaleform_Render_D3D1x_VertexShader_Shutdown();
    ID3D11PixelShader* shader = object->pProg;
    if (shader != NULL)
        shader->Release();
}
}   // namespace ns_Scaleform_Render_D3D1x_VertexShader_dtor

// @f4 0x142148370  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_operator_assign {
struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ObjectSlot
{
    IUnknown* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11DepthStencilView_operator_assign(ObjectSlot* slot, IUnknown* psrc)
{
    if (psrc)
        psrc->AddRef();
    IUnknown* previous = slot->object;
    if (previous)
        previous->Release();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_operator_assign

// @f4 0x1421483b0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_ID3D11Device_operator_assign {
struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ObjectSlot
{
    IUnknown* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11Device_operator_assign(ObjectSlot* slot, IUnknown* psrc)
{
    if (psrc)
        psrc->AddRef();
    IUnknown* previous = slot->object;
    if (previous)
        previous->Release();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11Device_operator_assign

// @f4 0x1421483f0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_ID3D11DeviceContext_operator_assign {
struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ObjectSlot
{
    IUnknown* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11DeviceContext_operator_assign(ObjectSlot* slot, IUnknown* psrc)
{
    if (psrc)
        psrc->AddRef();
    IUnknown* previous = slot->object;
    if (previous)
        previous->Release();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11DeviceContext_operator_assign

// @f4 0x142148430  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_ID3D11Query_operator_assign {
struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ObjectSlot
{
    IUnknown* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11Query_operator_assign(ObjectSlot* slot, IUnknown* psrc)
{
    if (psrc)
        psrc->AddRef();
    IUnknown* previous = slot->object;
    if (previous)
        previous->Release();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11Query_operator_assign

// @f4 0x142148470  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_operator_assign {
struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ObjectSlot
{
    IUnknown* object;
};

ObjectSlot* Scaleform_Ptr_ID3D11RenderTargetView_operator_assign(ObjectSlot* slot, IUnknown* psrc)
{
    if (psrc)
        psrc->AddRef();
    IUnknown* previous = slot->object;
    if (previous)
        previous->Release();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_operator_assign

// @f4 0x1421484b0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_operator_assign_D3D1x_HAL {
struct RenderBuffer {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder {
    RenderBuffer* target;
};

RefHolder* Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_operator_assign_D3D1x_HAL(RefHolder* holder, RenderBuffer* src)
{
    RenderBuffer* current = holder->target;
    if (current)
        current->Release();
    holder->target = src;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_operator_assign_D3D1x_HAL

// @f4 0x1421484f0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Fence_operator_assign_D3D1x_HAL {
struct Fence
{
    uint64_t unk00;
    uint16_t refCount;
};

struct Holder
{
    Fence* ptr;
};

void Scaleform_Render_Fence_Release(Fence* ptr);

Holder* Scaleform_Ptr_Scaleform_Render_Fence_operator_assign_D3D1x_HAL(Holder* holder, Fence* psrc)
{
    if (psrc != 0)
        ++psrc->refCount;

    Fence* current = holder->ptr;
    if (current != 0)
        Scaleform_Render_Fence_Release(current);

    holder->ptr = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Fence_operator_assign_D3D1x_HAL

// @f4 0x142148540  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_operator_assign_D3D1x_HAL {
// src: PC_PDB_2019 0x142148540
namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class FenceWrapper;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::D3D1x::FenceWrapper>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_operator_assign_D3D1x_HAL

// @f4 0x142148580  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_operator_assign_D3D1x_HAL_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_operator_assign_D3D1x_HAL_2

// @f4 0x1421485c0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderBufferManager_operator_assign_D3D1x_HAL {
// src: PC_PDB_2019 0x1421485c0
namespace Scaleform
{
	namespace Render
	{
		class RenderBufferManager;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::RenderBufferManager>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderBufferManager_operator_assign_D3D1x_HAL

// @f4 0x142148600  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderBufferManager_operator_assign_D3D1x_HAL_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_RenderBufferManager_operator_assign(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderBufferManager_operator_assign_D3D1x_HAL_2

// @f4 0x142148640  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL {
struct RenderBuffer {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder {
    RenderBuffer* target;
};

RefHolder* Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL(RefHolder* holder, RenderBuffer* src)
{
    RenderBuffer* current = holder->target;
    if (current)
        current->Release();
    holder->target = src;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL

// @f4 0x142148680  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL_2 {
struct Object;
struct RenderBuffer;
struct Object3;
struct Object4;

struct Object
{
    RenderBuffer* m0; // +0x0
};

struct RenderBuffer
{
    virtual void vf0();
    virtual void AddRef(Object*);
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release();
};


void* Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL_2(Object3* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        src->m0->AddRef(src);
    }
    if (apArg1->m0 != 0)
    {
        apArg1->m0->Release();
    }
    apArg1->m0 = (Object4*)src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL_2

// @f4 0x1421486c0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL_3 {
struct RenderBuffer
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    RenderBuffer* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL_3(ObjectSlot* slot, RenderBuffer* psrc)
{
    if (psrc)
        psrc->unknown008();
    RenderBuffer* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderTarget_operator_assign_D3D1x_HAL_3

// @f4 0x142148700  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_D3D1x_HAL {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_D3D1x_HAL(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_D3D1x_HAL

// @f4 0x142148740  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_D3D1x_HAL_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_D3D1x_HAL_2(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_StereoImplBase_operator_assign_D3D1x_HAL_2

// @f4 0x142148780  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_SystemVertexFormat_operator_assign_D3D1x_HAL {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_SystemVertexFormat_operator_assign_D3D1x_HAL(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_SystemVertexFormat_operator_assign_D3D1x_HAL

// @f4 0x1421487c0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_operator_assign_D3D1x_HAL {
// src: PC_PDB_2019 0x1421487c0
namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class TextureManager;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::D3D1x::TextureManager>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_operator_assign_D3D1x_HAL

// @f4 0x142148800  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_operator_assign_D3D1x_HAL_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_operator_assign_D3D1x_HAL_2

// @f4 0x142148860
// src: PC_PDB_2019 0x142148860
struct Pair { volatile unsigned __int64 a, b; };
Pair* Scaleform_RefCountBase_Scaleform_Render_MatrixState_65_operator_assign(Pair* self, const Pair* other) {
    Pair tmp;
    tmp.a = self->a; tmp.b = self->b;
    tmp.a = self->a; tmp.b = self->b;
    return self;
}

// @f4 0x142148890
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_65_operator_assign {
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,65>::operator=
// The ref-count base is not copied: RefCountImplCore declares an empty
// operator=, so the compiler-generated assignment of the derived class keeps
// the base's volatile RefCount and returns the destination.
// src: PC_PDB_2019 0x142148890

namespace Scaleform
{
    // RefCountImplCore holds the RefCount value shared by all ref-count
    // implementations. Its virtual destructor gives every ref-counted object
    // the vtable pointer that leads the copied block.
    class RefCountImplCore
    {
    protected:
        volatile int RefCount;

    public:
        // Reference counted objects start out with RefCount value of 1.
        RefCountImplCore() : RefCount(1) {}
        RefCountImplCore(RefCountImplCore const&) : RefCount(1) {}
        virtual ~RefCountImplCore();

        int GetRefCount() const { return RefCount; }

        // Direct delete calls on reference counted objects are not allowed
        // unless they come in internally from Release.
        static void checkInvalidDelete(RefCountImplCore*) {}

        // Base class ref-count content should not be copied.
        void operator=(RefCountImplCore const&) {}
    };

    // Thread-safe reference counting, the implementation used by default.
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // Adds the new/delete overrides with stat tracking to a ref-count
    // implementation; the base must be one of the RefCountImpl classes.
    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // The game links this instantiation, and with it the assignment operator
    // the compiler generates for it.
    typedef RefCountBaseStatImpl<RefCountImpl, 65>& (RefCountBaseStatImpl<RefCountImpl, 65>::*AssignRef)(
        RefCountBaseStatImpl<RefCountImpl, 65> const&);
    AssignRef s_assignRefCountBaseStat = &RefCountBaseStatImpl<RefCountImpl, 65>::operator=;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_65_operator_assign

// @f4 0x1421488c0
namespace ns_Scaleform_Render_MatrixState_operator_assign {
namespace Scaleform {

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

class RefCountImpl : public RefCountImplCore {
public:
    RefCountImpl& operator=(const RefCountImpl&) { return *this; }
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Scaleform_RefCountImpl_AddRef();
    void Scaleform_RefCountImpl_Release();
};

template <class Base, int StatType>
class RefCountBaseStatImpl : public Base {};

template <class Derived, int StatType>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType> {};

template <class C>
class Ptr {
public:
    C* pObject;

    Ptr& operator=(const Ptr& src) {
        if (src.pObject) {
            src.pObject->Scaleform_RefCountImpl_AddRef();
        }
        if (pObject) {
            pObject->Scaleform_RefCountImpl_Release();
        }
        pObject = src.pObject;
        return *this;
    }
};

namespace Render {

class StereoImplBase : public RefCountVImpl {};

class HAL;

enum StereoDisplay {
    StereoCenter = 0
};

template <typename T>
struct __declspec(align(16)) Matrix2x4Data {
    T M[2][4];
};

template <typename T>
class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4& operator=(const Matrix2x4& o) {
        for (int r = 0; r < 2; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct __declspec(align(16)) Matrix3x4Data {
    T M[3][4];
};

template <typename T>
class Matrix3x4 : public Matrix3x4Data<T> {
public:
    Matrix3x4& operator=(const Matrix3x4& o) {
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct __declspec(align(16)) Matrix4x4Data {
    T M[4][4];
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    Matrix4x4& operator=(const Matrix4x4& o) {
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                this->M[r][c] = o.M[r][c];
            }
        }
        return *this;
    }
};

template <typename T>
struct RectData {
    T x1;
    T y1;
    T x2;
    T y2;
};

template <typename T>
class Rect : public RectData<T> {
public:
    void SetRect(T l, T t, T r, T b) {
        this->x1 = l;
        this->y1 = t;
        this->x2 = r;
        this->y2 = b;
    }

    Rect& operator=(const Rect& r) {
        SetRect(r.x1, r.y1, r.x2, r.y2);
        return *this;
    }
};

class MatrixState : public RefCountBase<MatrixState, 65> {
public:
    Matrix2x4<float> View2D;
    Matrix3x4<float> View3D;
    Matrix4x4<float> Proj3D;
    Matrix4x4<float> Proj3DLeft;
    Matrix4x4<float> Proj3DRight;
    Matrix2x4<float> User;
    Matrix2x4<float> User3D;
    Matrix2x4<float> Orient2D;
    Matrix4x4<float> Orient3D;
    Rect<int> ViewRectOriginal;
    Rect<int> ViewRect;
    Matrix2x4<float> UserView;
    Matrix4x4<float> UVPO;
    Matrix4x4<float> ViewRectCompensated3D;
    bool UVPOChanged;
    bool OrientationSet;
    StereoDisplay S3DDisplay;
    Ptr<StereoImplBase> S3DImpl;
    HAL* pHAL;
    Matrix2x4<float> FullViewportMVP;

    MatrixState& operator=(const MatrixState& __that);
};

// src: PC_PDB_2019 0x1421488c0
MatrixState& MatrixState::operator=(const MatrixState& __that) {
    RefCountBase<MatrixState, 65>::operator=(__that);
    View2D = __that.View2D;
    View3D = __that.View3D;
    Proj3D = __that.Proj3D;
    Proj3DLeft = __that.Proj3DLeft;
    Proj3DRight = __that.Proj3DRight;
    User = __that.User;
    User3D = __that.User3D;
    Orient2D = __that.Orient2D;
    Orient3D = __that.Orient3D;
    ViewRectOriginal = __that.ViewRectOriginal;
    ViewRect = __that.ViewRect;
    UserView = __that.UserView;
    UVPO = __that.UVPO;
    ViewRectCompensated3D = __that.ViewRectCompensated3D;
    UVPOChanged = __that.UVPOChanged;
    OrientationSet = __that.OrientationSet;
    S3DDisplay = __that.S3DDisplay;
    S3DImpl = __that.S3DImpl;
    pHAL = __that.pHAL;
    FullViewportMVP = __that.FullViewportMVP;
    return *this;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MatrixState_operator_assign

// @f4 0x1421490a0
namespace ns_Scaleform_Render_HAL_RenderTargetEntry_operator_assign {
namespace Scaleform
{
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    volatile int RefCount;
};

template <class C>
class Ptr
{
public:
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render
{
class HAL;

class RenderBuffer : public RefCountImplCore
{
public:
    // vtable slots 1 and 2, called through the pointer by Ptr
    virtual void AddRef();
    virtual void Release();
};

class RenderTarget : public RenderBuffer
{
};

template <class T>
struct RectData
{
    T left, top, right, bottom;   // names are a guess
};

template <class T>
class Rect : public RectData<T>
{
public:
    void SetRect(T l, T t, T r, T b)
    {
        this->left = l;
        this->top = t;
        this->right = r;
        this->bottom = b;
    }
    const Rect<T>& operator=(const Rect<T>& r)
    {
        SetRect(r.left, r.top, r.right, r.bottom);
        return *this;
    }
};

// Matrices are plain float grids; the array is the real storage, not filler.
template <class T>
struct __declspec(align(16)) Matrix2x4Data
{
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

template <class T>
class Matrix3x4
{
public:
    T M[3][4];
};

template <class T>
class Matrix4x4
{
public:
    T M[4][4];
};

// Field meanings are not known; only the size (0x2C) and the int copies are seen.
class Viewport
{
public:
    int iUnknown00;
    int iUnknown04;
    int iUnknown08;
    int iUnknown0C;
    int iUnknown10;
    int iUnknown14;
    int iUnknown18;
    int iUnknown1C;
    int iUnknown20;
    int iUnknown24;
    unsigned int uiUnknown28;
};

// Layout from the MatrixState(HAL*) constructor and its operator=; only UVP and pHAL are named
// from the evidence (GetUVP returns +0x200, the constructor stores its HAL* at +0x290).
class MatrixState : public RefCountImplCore
{
public:
    virtual ~MatrixState();
    MatrixState& operator=(const MatrixState& src);

    Matrix2x4<float> Unknown10;          // meaning unknown
    Matrix3x4<float> Unknown30;          // meaning unknown
    Matrix4x4<float> Unknown60;          // meaning unknown
    Matrix4x4<float> UnknownA0;          // meaning unknown
    Matrix4x4<float> UnknownE0;          // meaning unknown
    Matrix2x4<float> Unknown120;         // meaning unknown
    Matrix2x4<float> Unknown140;         // meaning unknown
    Matrix2x4<float> Unknown160;         // meaning unknown
    Matrix4x4<float> Unknown180;         // meaning unknown
    Rect<int> Unknown1C0;                // meaning unknown
    Rect<int> Unknown1D0;                // meaning unknown
    Matrix2x4<float> Unknown1E0;         // meaning unknown
    Matrix4x4<float> UVP;
    Matrix4x4<float> Unknown240;         // meaning unknown
    bool bUnknown280;                    // meaning unknown
    bool bUnknown281;                    // meaning unknown
    uint32_t uiUnknown284;               // meaning unknown
    Ptr<RenderBuffer> pUnknown288;       // meaning unknown; a ref-counted pointer
    HAL* pHAL;
    Matrix2x4<float> Unknown2A0;         // meaning unknown
};

class HAL
{
public:
    // The assignment operator is the compiler-generated one; it is spelled out member by member here.
    struct RenderTargetEntry
    {
        RenderTargetEntry& operator=(const RenderTargetEntry& __that);

        Ptr<RenderTarget> pRenderTarget;
        MatrixState OldMatrixState;
        Rect<int> OldViewRect;
        Viewport OldViewport;
    };
};

// src: PC_PDB_2019 0x1421490a0
HAL::RenderTargetEntry& HAL::RenderTargetEntry::operator=(const RenderTargetEntry& __that)
{
    pRenderTarget = __that.pRenderTarget;
    OldMatrixState = __that.OldMatrixState;
    OldViewRect = __that.OldViewRect;
    OldViewport = __that.OldViewport;
    return *this;
}
}
}
}   // namespace ns_Scaleform_Render_HAL_RenderTargetEntry_operator_assign

// @f4 0x142149690
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_FenceWrapper {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_FenceWrapper(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_FenceWrapper

// @f4 0x1421496d0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MatrixState {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MatrixState(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MatrixState

// @f4 0x142149710
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_RenderSync {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_RenderSync(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_RenderSync

// @f4 0x1421497a0
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_Render_StaticShaderManager_dtor(void*, int);

void* Scaleform_Render_StaticShaderManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_StaticShaderManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1421497d0
namespace ns_Scaleform_Render_HAL_BlendStackEntry_scalar_deleting_dtor {
struct BlendStackEntry;
struct RenderTarget;
struct RenderBuffer;

struct BlendStackEntry
{
    void* m0; // +0x0
    RenderBuffer* m8; // +0x8
    RenderTarget* m10; // +0x10
};

struct RenderTarget
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

struct RenderBuffer
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Render_HAL_BlendStackEntry_scalar_deleting_dtor(BlendStackEntry* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        apArg1->m10->Release(apArg2);
    }
    if (apArg1->m8 != 0)
    {
        apArg1->m8->vf2();
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_HAL_BlendStackEntry_scalar_deleting_dtor

// @f4 0x142149830
namespace ns_Scaleform_Render_DepthStencilBuffer_scalar_deleting_dtor {
struct DepthStencilBuffer;
struct RenderTargetData;
struct MemoryHeap;

struct DepthStencilBuffer
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    RenderTargetData* pRenderTargetData; // +0x20
};

struct RenderTargetData
{
    virtual void vf0(int);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderBuffer_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_DepthStencilBuffer_scalar_deleting_dtor(DepthStencilBuffer* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_RenderBuffer_vftable;
    if (apArg1->pRenderTargetData != 0)
    {
        apArg1->pRenderTargetData->vf0(1);
        apArg1->pRenderTargetData = 0;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DepthStencilBuffer_scalar_deleting_dtor

// @f4 0x142149890
namespace ns_Scaleform_Render_D3D1x_FenceWrapper_scalar_deleting_dtor {
struct FenceWrapper;
struct ID3D11Query;
struct ID3D11DeviceContext;
struct MemoryHeap;

struct FenceWrapper
{
    uint8_t pad0[0x20];
    ID3D11DeviceContext* m20; // +0x20
    ID3D11Query* m28; // +0x28
};

struct ID3D11Query
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release(int);
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_D3D1x_FenceWrapper_scalar_deleting_dtor(FenceWrapper* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->Release(apArg2);
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->Release();
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapper_scalar_deleting_dtor

// @f4 0x1421498f0
namespace ns_Scaleform_Render_FenceWrapper_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_Render_FenceWrapper_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_FenceWrapper_scalar_deleting_dtor

// @f4 0x142149930
namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_scalar_deleting_dtor {
struct FenceWrapperList;
struct ID3D11DeviceContext;
struct ID3D11Device;

struct FenceWrapperList
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    ID3D11Device* m20; // +0x20
    ID3D11DeviceContext* m28; // +0x28
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release(int);
};

struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

extern unsigned char Scaleform_Render_FenceWrapperList_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_Render_D3D1x_FenceWrapperList_scalar_deleting_dtor(FenceWrapperList* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        apArg1->m28->Release(apArg2);
    }
    if (apArg1->m20 != 0)
    {
        apArg1->m20->Release();
    }
    apArg1->m0 = Scaleform_Render_FenceWrapperList_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_scalar_deleting_dtor

// @f4 0x142149990
namespace ns_Scaleform_Render_FenceWrapperList_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_FenceWrapperList_vftable;

struct FenceWrapperList {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
FenceWrapperList *Scaleform_Render_FenceWrapperList_scalar_deleting_dtor(FenceWrapperList *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_FenceWrapperList_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_Render_FenceWrapperList_scalar_deleting_dtor

// @f4 0x1421499c0
namespace ns_Scaleform_Render_HAL_FilterStackEntry_scalar_deleting_dtor {
struct FilterStackEntry;
struct RenderBuffer;

struct FilterStackEntry
{
    void* pPrimitive; // +0x0
    RenderBuffer* pRenderTarget; // +0x8
};

struct RenderBuffer
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(int);
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Render_HAL_FilterStackEntry_scalar_deleting_dtor(FilterStackEntry* apArg1, int apArg2)
{
    if (apArg1->pRenderTarget != 0)
    {
        apArg1->pRenderTarget->vf2(apArg2);
    }
    if (apArg1->pPrimitive != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pPrimitive);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_HAL_FilterStackEntry_scalar_deleting_dtor

// @f4 0x142149a10
namespace ns_Scaleform_Render_D3D1x_HAL_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_D3D1x_HAL_dtor(void*, int);

void* Scaleform_Render_D3D1x_HAL_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_D3D1x_HAL_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_scalar_deleting_dtor

// @f4 0x142149a50
namespace ns_Scaleform_Render_HAL_MaskStackEntry_scalar_deleting_dtor {
struct MaskStackEntry;

struct MaskStackEntry
{
    void* m0; // +0x0
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_Render_HAL_MaskStackEntry_scalar_deleting_dtor(MaskStackEntry* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_HAL_MaskStackEntry_scalar_deleting_dtor

// @f4 0x142149a90
namespace ns_Scaleform_Render_MatrixState_scalar_deleting_dtor {
struct MatrixState;
struct MemoryHeap;

struct MatrixState
{
    uint8_t pad0[0x288];
    void* S3DImpl; // +0x288
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_Render_MatrixState_scalar_deleting_dtor(MatrixState* apArg1, int apArg2)
{
    if (apArg1->S3DImpl != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->S3DImpl, apArg2);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_MatrixState_scalar_deleting_dtor

// @f4 0x142149ae0
namespace ns_Scaleform_Render_ProfileModifier_scalar_deleting_dtor {
struct ProfileModifier;
struct MemoryHeap;

struct ProfileModifier
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_ProfileModifier_vftable[];

void* Scaleform_Render_ProfileModifier_scalar_deleting_dtor(ProfileModifier* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_ProfileModifier_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ProfileModifier_scalar_deleting_dtor

// @f4 0x142149b20
namespace ns_Scaleform_Render_ProfileViews_scalar_deleting_dtor {
struct ProfileViews;
struct MemoryHeap;

struct ProfileViews
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_ProfileModifier_vftable[];
extern unsigned char Scaleform_Render_ProfileViews_vftable[];

void* Scaleform_Render_ProfileViews_scalar_deleting_dtor(ProfileViews* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_ProfileViews_vftable;
    apArg1->m8 = Scaleform_Render_ProfileModifier_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ProfileViews_scalar_deleting_dtor

// @f4 0x142149b60
namespace ns_Scaleform_Render_RenderBuffer_scalar_deleting_dtor {
struct RenderBuffer;
struct RenderTargetData;
struct MemoryHeap;

struct RenderBuffer
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    RenderTargetData* m20; // +0x20
};

struct RenderTargetData
{
    virtual void vf0(int);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderBuffer_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_RenderBuffer_scalar_deleting_dtor(RenderBuffer* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_RenderBuffer_vftable;
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_RenderBuffer_scalar_deleting_dtor

// @f4 0x142149bc0
namespace ns_Scaleform_Render_D3D1x_RenderSync_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_D3D1x_RenderSync_dtor(void*, int);

void* Scaleform_Render_D3D1x_RenderSync_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_D3D1x_RenderSync_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_scalar_deleting_dtor

// @f4 0x142149c00
namespace ns_Scaleform_Render_RenderSync_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_RenderSync_dtor(void*, int);

void* Scaleform_Render_RenderSync_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_RenderSync_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_RenderSync_scalar_deleting_dtor

// @f4 0x142149c40
namespace ns_Scaleform_Render_RenderTarget_scalar_deleting_dtor {
struct RenderTarget;
struct RenderTargetData;
struct MemoryHeap;

struct RenderTarget
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    RenderTargetData* pRenderTargetData; // +0x20
};

struct RenderTargetData
{
    virtual void vf0(int);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderBuffer_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_RenderTarget_scalar_deleting_dtor(RenderTarget* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_RenderBuffer_vftable;
    if (apArg1->pRenderTargetData != 0)
    {
        apArg1->pRenderTargetData->vf0(1);
        apArg1->pRenderTargetData = 0;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_RenderTarget_scalar_deleting_dtor

// @f4 0x142149d10  Scaleform/render/render_buffer.h:79

int Scaleform_Render_RenderBuffer_AddRef(RefCounted* object)
{
    return _InterlockedIncrement(&object->refCount) - 1;
}

// @f4 0x142149d20  Scaleform/render/Render_Sync.h:263
namespace ns_Scaleform_Render_FenceWrapperList_Alloc {
// src: PC_PDB_2019 0x142149d20
// Scaleform::Render::FenceWrapperList::Alloc: reuse a pooled fence wrapper if there is one, otherwise make a new one;
// the caller gets a reference either way.

namespace Scaleform {
class RefCountImpl;
}

// Scaleform::RefCountImpl::AddRef (interlocked increment); its address has no symbol yet.
void Scaleform_RefCountImpl_AddRef(Scaleform::RefCountImpl* apThis);

namespace Scaleform {

class RefCountImpl
{
public:
    virtual ~RefCountImpl();

    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }

    int RefCount;
};

template <class C, int Stat>
class RefCountBase : public RefCountImpl
{
};

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~size_t(0));
        pNext = reinterpret_cast<T*>(~size_t(0));
    }
};

template <class T, class B = T>
class List
{
public:
    T* GetFirst() const { return Root.pNext; }
    bool IsEmpty() const { return Root.pNext == (static_cast<const B*>(&Root)); }

protected:
    ListNode<B> Root;
};

namespace Render {

class FenceWrapper : public ListNode<FenceWrapper>, public RefCountBase<FenceWrapper, 65>
{
};

class FenceWrapperList
{
public:
    // Virtual slots 1-3: names reasoned from their use (slot 3 makes a fresh wrapper when the pool is empty).
    virtual ~FenceWrapperList();
    virtual void Reserve(unsigned int count);
    virtual void Clear();
    virtual FenceWrapper* CreateWrapper();

    FenceWrapper* Alloc();

    List<FenceWrapper, FenceWrapper> WrapperList;
    unsigned int ReservePoolSize;
};

FenceWrapper* FenceWrapperList::Alloc()
{
    if (WrapperList.IsEmpty())
    {
        FenceWrapper* pwrapper = CreateWrapper();
        pwrapper->AddRef();
        return pwrapper;
    }

    FenceWrapper* pwrapper = WrapperList.GetFirst();
    pwrapper->RemoveNode();
    pwrapper->AddRef();
    return pwrapper;
}

}
}
}   // namespace ns_Scaleform_Render_FenceWrapperList_Alloc

// @f4 0x142149e70  Scaleform/render/d3d1x/d3d1x_sync.h:177
namespace ns_Scaleform_Render_D3D1x_RenderSync_BeginFrame {
struct RenderSync;

struct RenderSync
{
    uint8_t pad0[0xa8];
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    uint8_t padb8[0x8];
    unsigned char mc0; // +0xc0
};

void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Render_FenceWrapperList_Alloc(void*);
void Scaleform_Render_RenderSync_BeginFrame(RenderSync*);

void Scaleform_Render_D3D1x_RenderSync_BeginFrame(RenderSync* apArg1)
{
    if (apArg1->mb0 != 0)
    {
        void* result = Scaleform_Render_FenceWrapperList_Alloc(&apArg1->mc0);
        if (apArg1->ma8 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg1->ma8);
        }
        apArg1->ma8 = result;
        Scaleform_Render_RenderSync_BeginFrame(apArg1);
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_BeginFrame

// @f4 0x142149f20  Scaleform/render/render_shaderhal.h:116
extern uint64_t Scaleform_Render_HAL_BeginScene(void);
extern void Scaleform_Render_D3D1x_ShaderInterface_BeginScene(uint64_t);
extern void Scaleform_Render_D3D1x_ShaderManager_BeginScene(uint64_t);

uint8_t Scaleform_Render_ShaderHAL_BeginScene(int64_t self)
{
  char beginScene;

  beginScene = (char)Scaleform_Render_HAL_BeginScene();
  if (beginScene == '\0') {
    return 0;
  }
  Scaleform_Render_D3D1x_ShaderManager_BeginScene((uint64_t)(self + 0x358));
  Scaleform_Render_D3D1x_ShaderInterface_BeginScene((uint64_t)(self + 0x374c8));
  return 1;
}

// @f4 0x142149f60  Scaleform/render/d3d1x/D3D1x_HAL.cpp:261
namespace ns_Scaleform_Render_D3D1x_HAL_BeginScene {
struct HAL;
struct ID3D11DeviceContext;

struct HAL
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
    uint8_t pad359[0x3716f];
    unsigned char m374c8; // +0x374c8
    uint8_t pad374c9[0x11c7];
    ID3D11DeviceContext* m38690; // +0x38690
    unsigned char m38698; // +0x38698
    uint8_t pad38699[0x7];
    unsigned char m386a0; // +0x386a0
    uint8_t pad386a1[0x477];
    void* m38b18; // +0x38b18
    uint8_t pad38b20[0x88];
    int m38ba8; // +0x38ba8
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual void Map();
    virtual void Unmap();
    virtual void PSSetConstantBuffers();
    virtual void IASetInputLayout();
    virtual void IASetVertexBuffers();
    virtual void IASetIndexBuffer();
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology(int);
    virtual void VSSetShaderResources();
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState(void*, int);
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState();
    virtual void RSSetViewports();
    virtual void RSSetScissorRects();
    virtual void CopySubresourceRegion();
    virtual void CopyResource();
    virtual void UpdateSubresource();
    virtual void CopyStructureCount();
    virtual void ClearRenderTargetView();
    virtual void ClearUnorderedAccessViewUint();
    virtual void ClearUnorderedAccessViewFloat();
    virtual void ClearDepthStencilView();
    virtual void GenerateMips();
    virtual void SetResourceMinLOD();
    virtual void GetResourceMinLOD();
    virtual void ResolveSubresource();
    virtual void ExecuteCommandList();
    virtual void HSSetShaderResources();
    virtual void HSSetShader();
    virtual void HSSetSamplers();
    virtual void HSSetConstantBuffers();
    virtual void DSSetShaderResources();
    virtual void DSSetShader();
    virtual void DSSetSamplers();
    virtual void DSSetConstantBuffers();
    virtual void CSSetShaderResources();
    virtual void CSSetUnorderedAccessViews();
    virtual void CSSetShader();
    virtual void CSSetSamplers();
    virtual void CSSetConstantBuffers();
    virtual void VSGetConstantBuffers();
    virtual void PSGetShaderResources();
    virtual void PSGetShader();
    virtual void PSGetSamplers();
    virtual void VSGetShader();
    virtual void PSGetConstantBuffers();
    virtual void IAGetInputLayout();
    virtual void IAGetVertexBuffers();
    virtual void IAGetIndexBuffer();
    virtual void GSGetConstantBuffers();
    virtual void GSGetShader();
    virtual void IAGetPrimitiveTopology();
    virtual void VSGetShaderResources();
    virtual void VSGetSamplers();
    virtual void GetPredication();
    virtual void GSGetShaderResources();
    virtual void GSGetSamplers();
    virtual void OMGetRenderTargets(int, void*, void*);
};

unsigned char Scaleform_Render_HAL_BeginScene(void*);
void Scaleform_Render_D3D1x_ShaderInterface_BeginScene(void*);
void Scaleform_Render_D3D1x_ShaderManager_BeginScene(void*);

bool Scaleform_Render_D3D1x_HAL_BeginScene(HAL* apArg1)
{
    if (Scaleform_Render_HAL_BeginScene(apArg1) != 0)
    {
        Scaleform_Render_D3D1x_ShaderManager_BeginScene(&apArg1->m358);
        Scaleform_Render_D3D1x_ShaderInterface_BeginScene(&apArg1->m374c8);
        apArg1->m38690->OMGetRenderTargets(1, &apArg1->m38698, &apArg1->m386a0);
        apArg1->m38690->IASetPrimitiveTopology(4);
        apArg1->m38690->OMSetDepthStencilState(apArg1->m38b18, 0);
        apArg1->m38ba8 = 0;
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_BeginScene

// @f4 0x14214a000  Scaleform/render/render_profiler.h:92
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileModifier_BeginScene() {
}

// @f4 0x14214a010  Scaleform/render/Render_Sync.h:208
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_RenderSync_CheckWraparound()
{
    return false;
}

// @f4 0x14214a020  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_SourceFormatHash {
struct Object;

struct Object
{
    __int64 m0; // +0x0
};


void Scaleform_HashsetCachedNodeEntry_Clear_SourceFormatHash(Object* apArg1)
{
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_SourceFormatHash

// @f4 0x14214a030  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderBufferManager_Clear {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Scaleform_Render_RenderBufferManager_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderBufferManager_Clear

// @f4 0x14214a060  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_Clear {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_Clear(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_Clear

// @f4 0x14214a110  Scaleform/kernel/sf_allocator.h:338
namespace ns_Scaleform_ConstructorMov_ConstructArray_HAL {
void Scaleform_Render_MatrixState_ctor_Render_HAL(void* object);

struct Tail
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
};

struct Element
{
    void* unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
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
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    Tail tail;
};

void Scaleform_ConstructorMov_ConstructArray_HAL(Element* p, uint64_t count)
{
    if (count == 0)
        return;

    do {
        if (p)
        {
            p->unk00 = 0;
            Scaleform_Render_MatrixState_ctor_Render_HAL(&p->unk10);

            Tail* tail = &p->tail;
            tail->unk08 = 0;
            tail->unk10 = 0;
            tail->unk18 = 0;
            tail->unk20 = 0;
            tail->unk2c = 1;
            tail->unk28 = 1;
            tail->unk38 = 0;
            tail->unk30 = 0;
            tail->unk40 = 0;
        }
        ++p;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ConstructorMov_ConstructArray_HAL

// @f4 0x14214a380  Scaleform/render/d3d1x/D3D1x_HAL.cpp:723
namespace ns_Scaleform_Render_D3D1x_HAL_CreateRenderTarget_Texture {
struct ID3D11View;
struct RenderBuffer;
struct RenderBuffer;
struct Texture;
struct Resource;
struct ID3D11Device;
struct ViewHolder;
struct RenderBufferManager;

struct Object {
    uint32_t width;
    uint32_t height;
};

struct ID3D11View {
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalRelease();
};

struct Resource {
    uint64_t unk00;
    void* unk08;
};

struct ViewHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ID3D11View* view;
};

typedef ViewHolder* (*GetDepthViewFn)(RenderBuffer*);

struct DepthVtable {
    void* unk00;
    void* unk08;
    void* release;
    GetDepthViewFn getView;
};

struct RenderBuffer {
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalRelease();
    virtual ViewHolder* LocalGetView();
};

struct Texture {
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual uint32_t getFormat();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t width;
    uint32_t height;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t valid;
    uint16_t unk3e;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Resource* resource;
};

typedef int (*GetViewFn)(ID3D11Device*, void*, uint32_t, ID3D11View**);

struct ManagerVtable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    GetViewFn getView;
};

struct ID3D11Device {
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void LocalUnk20();
    virtual void LocalUnk28();
    virtual void LocalUnk30();
    virtual void LocalUnk38();
    virtual void LocalUnk40();
    virtual int LocalGetView(void* resource, uint32_t index, ID3D11View** view);
};

typedef RenderBuffer* (*CreateRenderTargetFn)(RenderBufferManager*, Object*, uint32_t, uint32_t, Texture*);
typedef RenderBuffer* (*CreateDepthBufferFn)(RenderBufferManager*, Object*, bool);

struct DeviceVtable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    CreateRenderTargetFn createRenderTarget;
    void* unk38;
    CreateDepthBufferFn createDepthBuffer;
};

struct RenderBufferManager {
    virtual void LocalUnk00();
    virtual void LocalUnk08();
    virtual void LocalUnk10();
    virtual void LocalUnk18();
    virtual void LocalUnk20();
    virtual void LocalUnk28();
    virtual RenderBuffer* LocalCreateRenderTarget(Object* size, uint32_t arg4, uint32_t format, Texture* texture);
    virtual void LocalUnk38();
    virtual RenderBuffer* LocalCreateDepthBuffer(Object* size, bool flag);
};

struct HAL {
    uint8_t unk00[0xa0];
    RenderBufferManager* device;
    uint8_t unka8[0x385e0];
    ID3D11Device* manager;
};

void Scaleform_Render_D3D1x_RenderTargetData_UpdateData(RenderBuffer* renderBuffer, ID3D11View* renderTargetView, RenderBuffer* depthBuffer, ID3D11View* depthStencilView);

RenderBuffer* Scaleform_Render_D3D1x_HAL_CreateRenderTarget(HAL* hal, Texture* texture, bool needsStencil)
{
    if (texture == 0 || texture->valid != 1)
        return 0;

    Object size;
    size.width = texture->width;
    size.height = texture->height;

    DeviceVtable* vtable = *(DeviceVtable**)hal->device;
    RenderBufferManager* device = hal->device;
    uint32_t format = texture->getFormat();
    RenderBuffer* buffer = vtable->createRenderTarget(device, &size, 4, format, texture);
    if (buffer == 0)
        return 0;

    ID3D11Device* manager = hal->manager;
    Resource* resource = texture->resource;
    ID3D11View* depthView = 0;
    ID3D11View* prtView = 0;
    ManagerVtable* managerVtable = *(ManagerVtable**)manager;
    int status = managerVtable->getView(manager, resource->unk08, 0, &prtView);

    RenderBuffer* result = buffer;
    if (status >= 0)
    {
        RenderBuffer* depth = 0;
        if (needsStencil)
        {
            Object depthSize;
            depthSize.width = texture->width;
            depthSize.height = texture->height;
            RenderBuffer* created = hal->device->LocalCreateDepthBuffer(&depthSize, true);
            depth = created;
            if (created != 0)
            {
                DepthVtable* depthVtable = *(DepthVtable**)created;
                ViewHolder* holder = depthVtable->getView(depth);
                if (holder != 0)
                    depthView = holder->view;
            }
        }
        Scaleform_Render_D3D1x_RenderTargetData_UpdateData(buffer, prtView, depth, depthView);
        if (depth != 0)
            depth->LocalRelease();
    }
    else
    {
        result = 0;
    }

    if (prtView != 0)
        prtView->LocalRelease();

    return result;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_CreateRenderTarget_Texture

// @f4 0x14214a620  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_BlendStackEntry_Destruct {
struct Interface;

struct RenderBuffer
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct BlendStackEntry
{
    RenderBuffer* pPrimitive;
    RenderBuffer* pRenderTarget;
    RenderBuffer* pLayerAlpha_pObject;
};
void Scaleform_RefCountImpl_Release(Interface*);

void Scaleform_ConstructorMov_Scaleform_Render_HAL_BlendStackEntry_Destruct(BlendStackEntry* p)
{
    RenderBuffer* first = p->pLayerAlpha_pObject;
    if (first)
        first->unk10();

    RenderBuffer* second = p->pRenderTarget;
    if (second)
        second->unk10();

    RenderBuffer* third = p->pPrimitive;
    if (third)
        Scaleform_RefCountImpl_Release((Interface*)third);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_HAL_BlendStackEntry_Destruct

// @f4 0x14214a770  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_MaskStackEntry {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x14214a770
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };


    void Scaleform_RefCountImpl_Release(void* object);

    namespace Render
    {
        class MaskPrimitive
        {
        public:
            // RefCountImpl::Release, not yet named in the shared symbol map.
            void Release() { Scaleform_RefCountImpl_Release(this); }
        };

        template<class T>
        struct Rect
        {
            T x1, y1, x2, y2;
        };

        namespace HAL
        {
            struct MaskStackEntry
            {
                Ptr<MaskPrimitive> pPrimitive;
                bool               OldViewportValid;
                Rect<int>          OldViewRect;
            };
        }
    }

    template void ConstructorMov<Render::HAL::MaskStackEntry >::DestructArray(Render::HAL::MaskStackEntry* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_MaskStackEntry

// @f4 0x14214b810  Scaleform/render/render_shaderhal.h:61
namespace ns_Scaleform_Render_ShaderHAL_DrawableCopyChannel {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void vf13();
    virtual void vf14();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Draw();
    virtual void DrawProcessedPrimitive();
    virtual void DrawProcessedComplexMeshes();
    virtual void PushMask_BeginSubmit();
    virtual void EndMaskSubmit();
    virtual void PopMask();
    virtual void PushBlendMode();
    virtual void PopBlendMode();
    virtual void applyBlendModeEnable();
    virtual void applyBlendModeImpl();
    virtual void applyBlendModeEnableImpl();
    virtual void shouldRenderTargetBlend();
    virtual void IsRasterModeSupported();
    virtual void PrepareCacheable();
    virtual void PushFilters();
    virtual void PopFilters();
    virtual void drawUncachedFilter();
    virtual void drawCachedFilter();
    virtual void DrawableCommandGetFlags();
    virtual void DrawableCxform();
    virtual void DrawableCompare();
    virtual void DrawableCopyChannel();
    virtual void DrawableMerge();
};


void Scaleform_Render_ShaderHAL_DrawableCopyChannel(Object* apArg1)
{
    apArg1->DrawableMerge();
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawableCopyChannel

// @f4 0x14214c440  Scaleform/render/d3d1x/d3d1x_sync.h:189
namespace ns_Scaleform_Render_D3D1x_RenderSync_EndFrame {
namespace Scaleform {

struct ID3D11DeviceContextLike
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28(void* query);
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
    long RefCount;
};

namespace Render {

class RenderSync
{
public:
    virtual ~RenderSync();
    virtual bool EndFrame();

    char pad08[0xa8 - 0x8];
};

namespace D3D1x {

struct FenceWrapper : RefCountVImpl
{
    char pad10[0x20 - 0x10];
    ID3D11DeviceContextLike* pContext;      // 0x20
    void* pQuery;                           // 0x28
};

void Scaleform_RefCountImpl_Release(RefCountVImpl* object) throw();

class RenderSync : public Render::RenderSync
{
public:
    virtual bool EndFrame();

    FenceWrapper* pNextEndFrameFence;       // 0xa8
    void* pDevice;                          // 0xb0
    void* pDeviceContext;                   // 0xb8
};

// src: PC_PDB_2019 0x14214c440
bool RenderSync::EndFrame()
{
    if (pDevice && pDeviceContext)
    {
        if (!Render::RenderSync::EndFrame())
            return false;
        if (pNextEndFrameFence)
            pNextEndFrameFence->pContext->vf28(pNextEndFrameFence->pQuery);
        if (pNextEndFrameFence)
            Scaleform_RefCountImpl_Release(pNextEndFrameFence);
        pNextEndFrameFence = 0;
    }
    return true;
}

} } }
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_EndFrame

// @f4 0x14214c4b0  Scaleform/render/render_shaderhal.h:127
extern uint64_t Scaleform_Render_HAL_EndScene(void);
extern void Scaleform_Render_D3D1x_ShaderManager_EndScene(uint64_t);

uint8_t Scaleform_Render_ShaderHAL_EndScene(int64_t self)
{
  char endScene;

  endScene = (char)Scaleform_Render_HAL_EndScene();
  if (endScene == '\0') {
    return 0;
  }
  Scaleform_Render_D3D1x_ShaderManager_EndScene((uint64_t)(self + 0x358));
  return 1;
}

// @f4 0x14214c4e0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:280
namespace ns_Scaleform_Render_D3D1x_HAL_EndScene {
struct ID3D11View {
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct ID3D11RenderTargetView : ID3D11View {};
struct ID3D11DepthStencilView : ID3D11View {};

namespace Scaleform {

template <class C>
class Ptr {
public:
    Ptr& operator=(C* p)
    {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace Render {

class HAL {
public:
    virtual ~HAL();
    virtual bool EndScene();
    char pad_8[0x350];
};

namespace D3D1x {

class ShaderManager {
public:
    void EndScene();
    char pad_0[0x38698 - 0x358];
};

class HAL : public Render::HAL {
public:
    virtual bool EndScene();
    ShaderManager SManager;
    Ptr<ID3D11RenderTargetView> pRenderTargetView;
    Ptr<ID3D11DepthStencilView> pDepthStencilView;
};

// src: PC_PDB_2019 0x14214c4e0
bool HAL::EndScene()
{
    if (Render::HAL::EndScene()) {
        SManager.EndScene();
        pRenderTargetView = 0;
        pDepthStencilView = 0;
        return true;
    }
    return false;
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_HAL_EndScene

// @f4 0x14214c5a0  Scaleform/render/Render_Sync.h:279
namespace ns_Scaleform_Render_FenceWrapperList_Free {
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        void* vptr;
        volatile int RefCount;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class Accessor>
    class List
    {
    public:
        void PushFront(T* node)
        {
            node->pPrev = Root.pPrev;
            node->pNext = reinterpret_cast<T*>(reinterpret_cast<char*>(&Root) - sizeof(RefCountVImpl));
            Root.pPrev->pNext = node;
            Root.pPrev = node;
        }

        ListNode<T> Root;
    };

    namespace Render
    {
        class FenceWrapper : public RefCountVImpl, public ListNode<FenceWrapper>
        {
        };

        class FenceWrapperList
        {
        public:
            void Free(FenceWrapper* query);

            uint64_t m_pad;
            List<FenceWrapper, FenceWrapper> WrapperList;
            unsigned int ReservePoolSize;
        };
    }
}

extern void Scaleform_RefCountImpl_Release(Scaleform::RefCountVImpl* obj);

// src: PC_PDB_2019 0x14214c5a0
void Scaleform::Render::FenceWrapperList::Free(Scaleform::Render::FenceWrapper* query)
{
    if (query)
    {
        Scaleform_RefCountImpl_Release(query);
        if (query->RefCount == 1)
        {
            WrapperList.PushFront(query);
        }
    }
}
}   // namespace ns_Scaleform_Render_FenceWrapperList_Free

// @f4 0x14214c640  Scaleform/render/render_profiler.h:82
// Scaleform_Render_ProfileModifier_GetBlendMode: returns its third 32-bit argument.
int Scaleform_Render_ProfileModifier_GetBlendMode(int a, int b, int c)
{
    return c;
}

// @f4 0x14214c650  Scaleform/render/render_profiler.h:254
namespace ns_Scaleform_Render_ProfileViews_GetBlendMode {
// src: RTTI — MonitorAPO lives in an anonymous namespace in the game's type info.
namespace {

class MonitorAPO {
public:
    virtual int Scaleform_Render_ProfileViews_GetBlendMode(int value);
};

}

// Hands back the value it was given.
int MonitorAPO::Scaleform_Render_ProfileViews_GetBlendMode(int mode)
{
    return mode;
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetBlendMode

// @f4 0x14214c660  Scaleform/render/d3d1x/D3D1x_HAL.h:141
namespace ns_Scaleform_Render_D3D1x_HAL_GetBlendType {
namespace Scaleform {
namespace Render {
enum BlendMode {
    Blend_None,
    Blend_Normal,
    Blend_Layer,
    Blend_Multiply,
    Blend_Screen,
    Blend_Lighten,
    Blend_Darken,
    Blend_Difference,
    Blend_Add,
    Blend_Subtract,
    Blend_Invert,
    Blend_Alpha,
    Blend_Erase,
    Blend_Overlay,
    Blend_HardLight,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid
};

namespace D3D1x {
class HAL {
public:
    enum ColorWriteMode { Write_All, Write_None, Write_Count };
    static unsigned GetBlendType(BlendMode blendMode, ColorWriteMode writeMode, bool sourceAc);
};

// src: PC_PDB_2019 0x14214c660
unsigned HAL::GetBlendType(BlendMode blendMode, ColorWriteMode writeMode, bool sourceAc) {
    unsigned base = 0;
    if (writeMode == Write_None) {
        base = Blend_Count * 2;
        blendMode = Blend_None;
    } else if (sourceAc) {
        base += Blend_Count;
    }
    return base + static_cast<unsigned>(blendMode);
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_GetBlendType

// @f4 0x14214c680  Scaleform/render/Render_Color.h:246
// Scaleform_Render_Color_GetBlue: returns the byte value stored at the given address.
unsigned char Scaleform_Render_Color_GetBlue(const unsigned char* value)
{
    return *value;
}

// @f4 0x14214c690  Scaleform/render/render_buffer.h:114
namespace ns_Scaleform_Render_RenderBuffer_GetBufferSize {
struct RenderBuffer
{
    char pad[40];
    char f;
    void* Scaleform_Render_RenderBuffer_GetBufferSize();
};

void* RenderBuffer::Scaleform_Render_RenderBuffer_GetBufferSize()
{
    return &f;
}
}   // namespace ns_Scaleform_Render_RenderBuffer_GetBufferSize

// @f4 0x14214c6a0  Scaleform/render/Render_Primitive.h:1200
namespace ns_Scaleform_Render_ComplexMesh_GetCacheItem {
struct ComplexMesh;

struct ComplexMesh
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
    void* GetCacheItem();
};


void* ComplexMesh::GetCacheItem()
{
    return mb8;
}
}   // namespace ns_Scaleform_Render_ComplexMesh_GetCacheItem

// @f4 0x14214c6b0  Scaleform/render/Render_Primitive.h:1094
namespace ns_Scaleform_Render_PrimitiveBatch_GetCacheItem {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class PrimitiveBatch
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Scaleform_Render_PrimitiveBatch_GetCacheItem();
};

// Scaleform_Render_PrimitiveBatch_GetCacheItem: returns the pointer stored at offset 0x20 of the object.
void * PrimitiveBatch::Scaleform_Render_PrimitiveBatch_GetCacheItem()
{
    return this->unk20;
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_GetCacheItem

// @f4 0x14214c6c0  Scaleform/render/Render_Primitive.h:1280
namespace ns_Scaleform_Render_CacheablePrimitive_GetCacheState {
namespace Scaleform {
namespace Render {

class CacheablePrimitive {
public:
    enum CacheState {
        CacheState_NotCached,
        CacheState_Cached,
        CacheState_CacheInvalid
    };

    CacheState GetCacheState() const;

private:
    __int64 RefCountBaseData;   // Scaleform::RefCountBase<CacheablePrimitive,67> at offset 0
    __int64 RefCountBasePad;    // remainder of the reference-counted base
    __int64 QueueItemInterface; // Scaleform::Render::RenderQueueItem::Interface at offset 16
    CacheState Caching;         // offset 24
};

// src: PC_PDB_2019 0x14214c6c0
CacheablePrimitive::CacheState CacheablePrimitive::GetCacheState() const {
    return Caching;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_CacheablePrimitive_GetCacheState

// @f4 0x14214c6d0  Scaleform/kernel/sf_array.h:68
namespace ns_Scaleform_ArrayConstPolicy_0_8_1_GetCapacity {
// src: PC_PDB_2019 0x14214c6d0
struct ArrayConstPolicy
{
    unsigned __int64 Capacity; // offset 0
};

unsigned __int64 Scaleform_ArrayConstPolicy_0_8_1_GetCapacity(const ArrayConstPolicy *thisPtr)
{
    return thisPtr->Capacity;
}
}   // namespace ns_Scaleform_ArrayConstPolicy_0_8_1_GetCapacity

// @f4 0x14214c6e0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_BlendStackEntry(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x14214c6f0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_RenderTargetEntry(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x14214c700  Scaleform/render/render_profiler.h:81
namespace ns_Scaleform_Render_ProfileModifier_GetClearColor {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* Scaleform_Render_ProfileModifier_GetClearColor(void* apArg1, Object2* apArg2, void* apArg3, Object* c)
{
    apArg2->m0 = c->m0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ProfileModifier_GetClearColor

// @f4 0x14214c710  Scaleform/render/render_profiler.h:253
namespace ns_Scaleform_Render_ProfileViews_GetClearColor {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* Scaleform_Render_ProfileViews_GetClearColor(void* apArg1, Object2* apArg2, Object* c)
{
    apArg2->m0 = c->m0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetClearColor

// @f4 0x14214c720  Scaleform/render/render_profiler.h:84
namespace ns_Scaleform_Render_ProfileModifier_GetColor {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* Scaleform_Render_ProfileModifier_GetColor(void* apArg1, Object2* apArg2, void* apArg3, Object* color)
{
    apArg2->m0 = color->m0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ProfileModifier_GetColor

// @f4 0x14214c730  Scaleform/render/render_profiler.h:256
namespace ns_Scaleform_Render_ProfileViews_GetColor {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};


Object2* Scaleform_Render_ProfileViews_GetColor(void* apArg1, Object2* apArg2, Object* color)
{
    apArg2->m0 = color->m0;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetColor

// @f4 0x14214c740  Scaleform/render/render_profiler.h:252
namespace ns_Scaleform_Render_ProfileViews_GetCurrentProfileModifier_D3D1x_HAL {
// An object whose second word is handed out by address.
struct ProfileViews
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* Scaleform_Render_ProfileViews_GetCurrentProfileModifier_D3D1x_HAL(ProfileViews* object)
{
    return &object->unk08;
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetCurrentProfileModifier_D3D1x_HAL

// @f4 0x14214c750  Scaleform/render/render_profiler.h:251
namespace ns_Scaleform_Render_ProfileViews_GetCurrentProfileModifier_D3D1x_HAL_2 {
// An object whose second word is handed out by address.
struct ProfileViews
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* Scaleform_Render_ProfileViews_GetCurrentProfileModifier_D3D1x_HAL_2(ProfileViews* object)
{
    return &object->unk08;
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetCurrentProfileModifier_D3D1x_HAL_2

// @f4 0x14214c760  Scaleform/render/d3d1x/D3D1x_Shader.h:106
namespace ns_Scaleform_Render_D3D1x_ShaderInterface_GetCurrentShaders {
struct ShaderInterface;

struct ShaderInterface
{
    uint8_t pad0[0x1150];
    unsigned char m1150; // +0x1150
    void* GetCurrentShaders();
};


void* ShaderInterface::GetCurrentShaders()
{
    return &m1150;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderInterface_GetCurrentShaders

// @f4 0x14214c770  Scaleform/render/Render_MatrixPool.h:361
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetCxform {
namespace Scaleform {

typedef unsigned char UByte;

namespace Render {

class Cxform {
public:
	float M[2][4];
	float Unused[4][4];
};

} // namespace Render
} // namespace Scaleform

// The identity color transform, and the per-format table of element offsets in 16-byte units.
extern const Scaleform::Render::Cxform Scaleform_Render_Cxform_Identity;
extern const Scaleform::UByte Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16][5];

namespace Scaleform {
namespace Render {

// Bit view of the packed format byte: bit 0 says the matrix carries a color transform.
struct FormatFlags
{
	unsigned bHasCxform : 1;
	unsigned bRest : 31;
};

class MatrixPoolImpl {
public:
	enum { Has_Cxform = 0x1, Has_Mask = 0xF };
	enum ElementId { Element_Cxform };

	struct EntryHandle;

	struct DataHeader {
		EntryHandle* pHandle;
		unsigned int RefCount;
		unsigned short DataPageOffset;
		UByte Unit;
		UByte Format;
	};

	struct EntryHandle { DataHeader* pHeader; };

	class HMatrix {
	public:
		const Cxform& GetCxform() const;
		EntryHandle* pHandle;
	};
};

// src: PC_PDB_2019 0x14214c770
const Cxform& MatrixPoolImpl::HMatrix::GetCxform() const {
	DataHeader* pheader = pHandle->pHeader;
	const FormatFlags* flags = (const FormatFlags*)((const char*)pheader + 0xf);
	if (!flags->bHasCxform)
		return Scaleform_Render_Cxform_Identity;
	return *reinterpret_cast<const Cxform*>(reinterpret_cast<const UByte*>(pheader + 1) +
									(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[(pheader->Format & Has_Mask)][Element_Cxform] << 4));
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetCxform

// @f4 0x14214c7b0  Scaleform/render/render_profiler.h:86
namespace ns_Scaleform_Render_ProfileModifier_GetCxform {
// src: PC_PDB_2019 0x14214c7b0
// Scaleform::Render::ProfileViews::GetCxform
// Returns a color transform unchanged. The compiled form consumes two argument
// slots and hands the second transform back to the caller.

namespace Scaleform
{
namespace Render
{
    struct __declspec(align(16)) Cxform
    {
        float m_quad[8];   // 0x00, sixteen floats
    };

    class ProfileViews
    {
    public:
        virtual Cxform GetCxform(Cxform const& cx, Cxform const& cxValue) const;
    };
}
}

Scaleform::Render::Cxform Scaleform::Render::ProfileViews::GetCxform(Scaleform::Render::Cxform const& cx, Scaleform::Render::Cxform const& cxValue) const
{
    return cxValue;
}
}   // namespace ns_Scaleform_Render_ProfileModifier_GetCxform

// @f4 0x14214c7d0  Scaleform/render/render_profiler.h:258
namespace ns_Scaleform_Render_ProfileViews_GetCxform {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct Cxform {
    __m128 data[2];
};

class ProfileViews {
public:
    Cxform GetCxform(const Cxform& cx) const;
};

Cxform ProfileViews::GetCxform(const Cxform& cx) const
{
    return cx;
}

}
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetCxform

// @f4 0x14214c7f0  Scaleform/render/Render_MatrixPool.h:242
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

int64_t Scaleform_Render_MatrixPoolImpl_DataHeader_GetCxformPtr(int64_t self)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable)[(uint64_t)(*(uint8_t *)(self + 0xf) & 0xf) * 5] << 4) +
         0x10 + self;
}

// @f4 0x14214c820  Scaleform/render/Render_MatrixPool.h:271
namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandle_GetCxformPtr {
extern const uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16][5];  // per-format element offsets, in 16-byte units

namespace Scaleform
{
	namespace Render
	{
		class Cxform;

		namespace MatrixPoolImpl
		{
			struct DataHeader
			{
				uint8_t unk00[0xF];
				uint8_t Format;  // 0F
			};

			class EntryHandle
			{
			public:
				Cxform* GetCxformPtr();
				DataHeader* pHeader;
			};

			// src: PC_PDB_2019 0x14214c820
			Cxform* EntryHandle::GetCxformPtr()
			{
				DataHeader* header = pHeader;
				const int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[header->Format & 0xF][0] * 16;
				return reinterpret_cast<Cxform*>(reinterpret_cast<uint8_t*>(header) + (offset + sizeof(DataHeader)));
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_EntryHandle_GetCxformPtr

// @f4 0x14214c850  Scaleform/render/Render_MatrixPool.h:237
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

int64_t Scaleform_Render_MatrixPoolImpl_DataHeader_GetData(int64_t self,int index)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable)
                           [(uint64_t)(*(uint8_t *)(self + 0xf) & 0xf) * 5 + (int64_t)index] <<
              4) + 0x10 + self;
}

// @f4 0x14214c880  Scaleform/render/Render_MatrixPool.h:235
struct Obj
{
    char pad[16];
    char f;
    void* Scaleform_Render_MatrixPoolImpl_DataHeader_GetDataStart();
};

void* Obj::Scaleform_Render_MatrixPoolImpl_DataHeader_GetDataStart()
{
    return &f;
}

// @f4 0x14214c890  Scaleform/render/Render_HAL.h:401
namespace ns_Scaleform_Render_HAL_GetDisplayPass {
namespace Scaleform { namespace Render {

enum DisplayPass {
    DisplayPass_None = 0
};

class HAL {
public:
    virtual DisplayPass GetDisplayPass() const;
private:
    unsigned char unk00[8];
    unsigned int HALState;
    DisplayPass CurrentPass;
};

// src: PC_PDB_2019 0x14214c890
DisplayPass HAL::GetDisplayPass() const { return CurrentPass; }

} }
}   // namespace ns_Scaleform_Render_HAL_GetDisplayPass

// @f4 0x14214c8a0  Scaleform/render/render_profiler.h:246
// Fixed result: always reports four.
int Scaleform_Render_ProfileViews_GetDrawMode()
{
    return 4;
}

// @f4 0x14214c8b0  Scaleform/render/d3d1x/D3D1x_Shader.h:137
namespace ns_Scaleform_Render_D3D1x_ShaderManager_GetDrawableImageFlags {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_D3D1x_ShaderManager_GetDrawableImageFlags();
};

int BGSActionData::Scaleform_Render_D3D1x_ShaderManager_GetDrawableImageFlags() {
    return 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_ShaderManager_GetDrawableImageFlags

// @f4 0x14214c8c0  Scaleform/render/Render_MatrixPool.h:247
namespace ns_Scaleform_Render_MatrixPoolImpl_DataHeader_GetElementInfo {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {
namespace MatrixPoolImpl {

struct HMatrixConstants
{
    struct ElementsInfo
    {
        uint8_t unknown000[5];
    };
};

struct DataHeader
{
    uint8_t unknown000[0xf];
    uint8_t elementCount;
};

}
}
}

extern const Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

const Scaleform::Render::MatrixPoolImpl::HMatrixConstants::ElementsInfo& Scaleform_Render_MatrixPoolImpl_DataHeader_GetElementInfo(const Scaleform::Render::MatrixPoolImpl::DataHeader* object)
{
    return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[object->elementCount & 0xf];
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_DataHeader_GetElementInfo

// @f4 0x14214c8e0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:1039
namespace ns_Scaleform_Render_D3D1x_HAL_GetEvent {
namespace Scaleform {
namespace Render {
    // src: PC_PDB_2019 0x14214c8e0
    // The destination identifies the event interface. The wrapper's name is uncertain.
    class RenderEvent;
    enum EventType : int;

    class HAL
    {
    public:
        virtual RenderEvent& GetEvent(EventType type);
    };
}
}

Scaleform::Render::RenderEvent& Scaleform_Render_D3D1x_HAL_GetEvent(Scaleform::Render::HAL* hal,
                                            Scaleform::Render::EventType eventType)
{
    return hal->HAL::GetEvent(eventType);
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_GetEvent

// @f4 0x14214c8f0  Scaleform/render/Render_Primitive.h:940
namespace ns_Scaleform_Render_Primitive_GetFill {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Primitive
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Scaleform_Render_Primitive_GetFill();
};

// Scaleform_Render_Primitive_GetFill: returns the pointer stored at offset 0x20 of the object.
void * Primitive::Scaleform_Render_Primitive_GetFill()
{
    return this->unk20;
}
}   // namespace ns_Scaleform_Render_Primitive_GetFill

// @f4 0x14214c900  Scaleform/render/Render_Primitive.h:1199
namespace ns_Scaleform_Render_ComplexMesh_GetFillMatrixCache {
struct ComplexMesh;

struct ComplexMesh
{
    uint8_t pad0[0x108];
    void* m108; // +0x108
    void* GetFillMatrixCache();
};


void* ComplexMesh::GetFillMatrixCache()
{
    return m108;
}
}   // namespace ns_Scaleform_Render_ComplexMesh_GetFillMatrixCache

// @f4 0x14214c910  Scaleform/render/Render_Primitive.h:680
namespace ns_Scaleform_Render_PrimitiveFill_GetFillMode {
// src: PC_PDB_2019 0x14214c910

// The Scaleform primitive fill classes are not part of the shared headers, so the part of them
// this accessor needs is declared here.

namespace Scaleform
{
namespace Render
{

// How a primitive fill samples its texture, one byte per stage.
struct ImageFillMode
{
    ImageFillMode(unsigned char fill) : Fill(fill)
    {
    }

    ImageFillMode(const ImageFillMode& other) : Fill(other.Fill)
    {
    }

    unsigned char Fill;
};

// The description a primitive fill was created from: its flags, the number of stages and the
// per-stage fill modes.
struct PrimitiveFillData
{
    unsigned int m_flags;              // 0x00
    unsigned int m_stageCount;         // 0x04
    ImageFillMode m_fillModes[1];      // 0x08
};

class PrimitiveFillManager;

// The reference-counted part every render object carries.
class RefCountBase
{
public:
    virtual void Unk_00();

    unsigned __int64 m_refCount;       // 0x08
};

// A fill description: the data it was built from and the manager that owns it.
class PrimitiveFill : public RefCountBase
{
public:
    ImageFillMode GetFillMode(unsigned int index) const;

    const PrimitiveFillData Data;      // 0x10
    PrimitiveFillManager* pManager;    // 0x38
};

// The fill mode of one stage of the fill.
ImageFillMode PrimitiveFill::GetFillMode(unsigned int index) const
{
    return Data.m_fillModes[index];
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetFillMode

// @f4 0x14214c920  Scaleform/render/Render_Primitive.h:1197
namespace ns_Scaleform_Render_ComplexMesh_GetFillRecordCount {
// src: PC_PDB_2019 0x14214c920

namespace Scaleform
{
    namespace Render
    {
        // The mesh's fill record table: the block, the element count and the capacity.
        struct FillRecordArray
        {
            void* Data;
            size_t Size;
            size_t Capacity;
        };

        // The complex mesh; only the fill record count is read here.
        class ComplexMesh
        {
        public:
            unsigned int GetFillRecordCount() const;

        private:
            uint8_t m_reserved[0xf0];
            FillRecordArray FillRecords;
        };

        // src: PC_PDB_2019 0x14214c920
        unsigned int ComplexMesh::GetFillRecordCount() const
        {
            return static_cast<unsigned int>(FillRecords.Size);
        }
    }
}
}   // namespace ns_Scaleform_Render_ComplexMesh_GetFillRecordCount

// @f4 0x14214c930  Scaleform/render/Render_Primitive.h:1196
namespace ns_Scaleform_Render_ComplexMesh_GetFillRecords {
struct ComplexMesh;

struct ComplexMesh
{
    uint8_t pad0[0xf0];
    void* mf0; // +0xf0
    void* GetFillRecords();
};


void* ComplexMesh::GetFillRecords()
{
    return mf0;
}
}   // namespace ns_Scaleform_Render_ComplexMesh_GetFillRecords

// @f4 0x14214c940  Scaleform/render/render_profiler.h:83
namespace ns_Scaleform_Render_ProfileModifier_GetFillType {
// src: PC_PDB_2019 0x14214c940
namespace Scaleform {
namespace Render {

enum DrawModeType {
    DrawMode_Normal
};

enum PrimitiveFillType {
    PrimitiveFill_None
};

// src: PC_PDB_2019 0x14214c940
// Render modifier base: vptr at +0x00, fill flags at +0x08.
class ProfileModifier {
public:
    unsigned int FillFlags; // +0x08

    virtual PrimitiveFillType GetFillType(DrawModeType mode, PrimitiveFillType fill) const;
};

PrimitiveFillType ProfileModifier::GetFillType(DrawModeType, PrimitiveFillType fill) const
{
    return fill;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ProfileModifier_GetFillType

// @f4 0x14214c950  Scaleform/render/render_profiler.h:255
namespace ns_Scaleform_Render_ProfileViews_GetFillType {
// src: RTTI — MonitorAPO lives in an anonymous namespace in the game's type info.
namespace {

class MonitorAPO {
public:
    virtual int Scaleform_Render_ProfileViews_GetFillType(int value);
};

}

// Hands back the value it was given.
int MonitorAPO::Scaleform_Render_ProfileViews_GetFillType(int fill)
{
    return fill;
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetFillType

// @f4 0x14214c960  Scaleform/render/render_shader.h:1002
namespace ns_Scaleform_Render_StaticShaderManager_GetFilterPasses {
namespace Scaleform
{
// src: RTTI and the layout of the Filter base.
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    int RefCount;
};

class RefCountImpl : public RefCountImplCore
{};

template <class Impl, int Stat>
class RefCountBaseStatImpl : public Impl
{};

template <class Object, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{};

namespace Render
{

// src: reasoned names for the filter dispatch cases.
enum FilterType
{
    Filter_Blur = 0,
    Filter_Shadow = 1,
    Filter_Glow = 2,
    Filter_Bevel = 3,
    Filter_GradientGlow = 4,
    Filter_GradientBevel = 5,
    Filter_Blur_End = Filter_GradientBevel,
    Filter_ColorMatrix = 8,
    Filter_CacheAsBitmap = 9,
    Filter_DisplacementMap = 10
};

// src: PC_PDB_2019 0x14214c960
class Filter : public RefCountBase<Filter, 2>
{
public:
    FilterType GetFilterType() const { return Type; }
    FilterType Type;
    bool Frozen;
};

// src: PC_PDB_2019 0x14214cf50 for the type, reasoned names for the fields.
struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_FilterMask = 0x07,
        Mode_Knockout   = 0x10,
        Mode_Inner      = 0x20,
        Mode_HideObject = 0x40,
        Mode_Highlight  = 0x80
    };

    unsigned int Mode;
    unsigned int Passes;
    float BlurX;
    float BlurY;
};

// src: PC_PDB_2019 0x14214cf50
class BlurFilterImpl : public Filter
{
public:
    const BlurFilterParams& GetParams() const { return Params; }
    BlurFilterParams Params;
};

// src: PC_PDB_2019 0x142327ac0 for the type, reasoned names for the fields.
class DisplacementMapFilter : public Filter
{
public:
    enum DisplacementMode
    {
        DisplacementMode_Wrap   = 0,
        DisplacementMode_Clamp  = 1,
        DisplacementMode_Ignore = 2,
        DisplacementMode_Color  = 3
    };

    void* DisplacementMap;
    float MapPointX;
    float MapPointY;
    unsigned int ComponentX;
    unsigned int ComponentY;
    DisplacementMode Mode;
};

// src: PC_PDB_2019 0x14214c960
namespace D3D1x
{
struct ShaderDesc;
struct VertexShaderDesc;
struct Uniform;
class ShaderInterface;
class Texture;
}

template <class FragmentDesc, class VertexDesc, class Uniform, class ShaderInterface, class Texture>
class StaticShaderManager
{
public:
    unsigned int GetFilterPasses(const Filter* filter, unsigned int fillFlags, unsigned int* passes) const;
};

// src: reasoned names for the shader IDs and their option bits.
enum FilterShader
{
    FilterShader_Multiply = 1,
    FilterShader_Knockout = 0x200,
    FilterShader_Box2D = 0x4000,
    FilterShader_ColorMatrix = 0x60000,
    FilterShader_Box = 0x80000,
    FilterShader_BoxFull = FilterShader_Box + FilterShader_Box2D,
    FilterShader_Shadow = 0xa0000,
    FilterShader_ShadowOverlay = 0xa4000,
    FilterShader_BevelKnockout = 0xa8400,
    FilterShader_BevelHighlight = 0xa8800,
    FilterShader_BevelInner = 0xa9000,
    FilterShader_Bevel = 0xaa000,
    FilterShader_ShadowInner = 0xb0000,
    FilterShader_Displacement = 0xc0000,
    FilterShader_DisplacementColor = 0xc0100,
    FilterShader_DisplacementIgnore = 0xc8000
};

// src: reasoned name for the blur area at which separate axis passes are used.
static const float SeparableBlurArea = 12800.0f;

// src: PC_PDB_2019 0x14214c960
template <>
unsigned int StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform,
                                 D3D1x::ShaderInterface, D3D1x::Texture>::GetFilterPasses(
    const Filter* filter, unsigned int fillFlags, unsigned int* passes) const
{
    unsigned int passCount;
    FilterType type = filter->GetFilterType();
    if (type <= Filter_Blur_End)
    {
        const BlurFilterImpl* blurFilter = static_cast<const BlurFilterImpl*>(filter);
        const BlurFilterParams& params = blurFilter->GetParams();
        bool twoPass = false;
        if (params.BlurY * params.BlurX >= SeparableBlurArea)
        {
            passCount = params.Passes * 2;
            twoPass = true;
        }
        else
        {
            passCount = params.Passes;
        }
        unsigned int pass = 0;
        for (; pass < passCount - 1; ++pass)
            passes[pass] = twoPass ? FilterShader_Box : FilterShader_BoxFull;
        switch (static_cast<FilterType>(params.Mode & BlurFilterParams::Mode_FilterMask))
        {
        case Filter_Shadow:
        case Filter_Glow:
        {
            if (params.Mode & BlurFilterParams::Mode_Inner)
            {
                if (params.Mode & (BlurFilterParams::Mode_HideObject | BlurFilterParams::Mode_Knockout))
                    passes[pass] = FilterShader_ShadowInner + FilterShader_Knockout;
                else
                    passes[pass] = FilterShader_ShadowInner;
            }
            else if ((params.Mode & (BlurFilterParams::Mode_HideObject | BlurFilterParams::Mode_Knockout)) == BlurFilterParams::Mode_HideObject)
            {
                passes[pass] = FilterShader_ShadowOverlay;
            }
            else
            {
                passes[pass] = FilterShader_Shadow;
                if (params.Mode & BlurFilterParams::Mode_Knockout)
                    passes[pass] += FilterShader_Knockout;
            }
            if (fillFlags & FilterShader_Multiply)
                passes[pass]++;
            break;
        }
        case Filter_Bevel:
        {
            bool applyKnockout = true;
            if (params.Mode & BlurFilterParams::Mode_Inner)
                passes[pass] = FilterShader_BevelInner;
            else if (params.Mode & BlurFilterParams::Mode_Highlight)
            {
                if (params.Mode & BlurFilterParams::Mode_Knockout)
                {
                    passes[pass] = FilterShader_BevelKnockout;
                    applyKnockout = false;
                }
                else
                    passes[pass] = FilterShader_BevelHighlight;
            }
            else
                passes[pass] = FilterShader_Bevel;
            if (applyKnockout && (params.Mode & BlurFilterParams::Mode_Knockout))
                passes[pass] += FilterShader_Knockout;
            if (fillFlags & FilterShader_Multiply)
                passes[pass]++;
            break;
        }
        default:
        {
            passes[pass] = (twoPass ? 0u : FilterShader_Box2D) + FilterShader_Box;
            if (fillFlags & FilterShader_Multiply)
                passes[pass]++;
            break;
        }
        }
    }
    else if (type == Filter_ColorMatrix)
    {
        passCount = 1;
        passes[0] = FilterShader_ColorMatrix;
        if (fillFlags & FilterShader_Multiply)
            passes[0]++;
    }
    else if (type == Filter_DisplacementMap)
    {
        const DisplacementMapFilter* dmFilter = static_cast<const DisplacementMapFilter*>(filter);
        passes[0] = FilterShader_Displacement;
        passCount = 1;
        switch (dmFilter->Mode)
        {
        case DisplacementMapFilter::DisplacementMode_Ignore:
            passes[0] = FilterShader_DisplacementIgnore;
            break;
        case DisplacementMapFilter::DisplacementMode_Color:
            passes[0] = FilterShader_DisplacementColor;
            break;
        default:
            break;
        }
    }
    else
    {
        passCount = 0;
    }
    return passCount;
}

}
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_GetFilterPasses

// @f4 0x14214cd60  Scaleform/render/render_shaderhal.h:137
namespace ns_Scaleform_Render_ShaderHAL_GetMaximumBatchCount {
extern bool Scaleform_Render_ShaderHAL_warned;

namespace Scaleform
{
namespace Render
{
class HAL
{
public:
	virtual ~HAL();
	char pad08[0x328];
};

class PrimitiveFill
{
public:
	char pad00[0x10];
	unsigned int Type;
};

class VertexFormat
{
public:
	char pad00[0x0f];
	unsigned char Flags;
};

class Mesh
{
public:
	VertexFormat* pFormat;
};

class Primitive
{
public:
	struct MeshEntry
	{
		Mesh* pMesh;
	};

	char pad00[0x20];
	PrimitiveFill* pFill;
	char pad28[0x18];
	MeshEntry* MeshesData;
};

namespace D3D1x
{
class ShaderPair
{
public:
	char pad00[0x28];
};

class ShaderManager
{
public:
	virtual ~ShaderManager();
	virtual void Dummy1();
	virtual unsigned int GetMaxUniforms();
	char pad08[0x371c0];
};

class ShaderInterface
{
public:
	char pad00[0x1198];
};
}

template <typename ShaderManager, typename ShaderInterface>
class ShaderHAL : public HAL
{
public:
	const D3D1x::ShaderPair Shader;
	ShaderManager SManager;
	ShaderInterface ShaderData;

	virtual unsigned int GetMaximumBatchCount(Primitive* prim);
};
}
}

// src: PC_PDB_2019 0x14214cd60
template <>
unsigned int Scaleform::Render::ShaderHAL<Scaleform::Render::D3D1x::ShaderManager,
                                          Scaleform::Render::D3D1x::ShaderInterface>::GetMaximumBatchCount(
    Scaleform::Render::Primitive* prim)
{
	if (!prim)
	{
		if (!Scaleform_Render_ShaderHAL_warned)
		{
			Scaleform_Render_ShaderHAL_warned = true;
		}
		return 1;
	}

	PrimitiveFill* fill = prim->pFill;
	unsigned int perBatch = 4;
	if (prim->MeshesData[0].pMesh->pFormat->Flags & 0x10)
	{
		perBatch = 6;
	}

	if (fill)
	{
		unsigned int fillType = fill->Type;
		unsigned char extra;
		if (fillType >= 5 && fillType <= 10)
		{
			extra = (fillType >= 9 && fillType <= 10) ? 2 : 1;
		}
		else
		{
			extra = 0;
		}
		perBatch += extra * 2;
	}

	unsigned int count = SManager.GetMaxUniforms() / perBatch;
	return count > 24 ? 24 : count;
}
}   // namespace ns_Scaleform_Render_ShaderHAL_GetMaximumBatchCount

// @f4 0x14214ce00  Scaleform/render/d3d1x/D3D1x_HAL.h:189
namespace ns_Scaleform_Render_D3D1x_HAL_GetMeshCache {
struct HAL;

struct HAL
{
    uint8_t pad0[0x386a8];
    unsigned char m386a8; // +0x386a8
};


void* Scaleform_Render_D3D1x_HAL_GetMeshCache(HAL* apArg1)
{
    return &apArg1->m386a8;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_GetMeshCache

// @f4 0x14214ce10  Scaleform/render/Render_Primitive.h:947
// Object whose 32-bit value lives at offset 0x48.
struct Scaleform_Render_Primitive_GetMeshCount_Object {
    uint8_t reserved[0x48];
    uint32_t value;   // +0x48
};

// Returns the 32-bit value stored at offset 0x48 of the object.
uint32_t Scaleform_Render_Primitive_GetMeshCount(Scaleform_Render_Primitive_GetMeshCount_Object* object) {
    return object->value;
}

// @f4 0x14214ce20  Scaleform/render/Render_Primitive.h:1090
namespace ns_Scaleform_Render_PrimitiveBatch_GetMeshCount {
// src: PC_PDB_2019 0x14214ce20
namespace Scaleform {
namespace Render {
class PrimitiveBatch {
public:
    unsigned int GetMeshCount() const;
};
}
}

unsigned int Scaleform::Render::PrimitiveBatch::GetMeshCount() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x48);
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_GetMeshCount

// @f4 0x14214ce30  Scaleform/render/Render_Primitive.h:1086
namespace ns_Scaleform_Render_PrimitiveBatch_GetMeshIndex {
// src: PC_PDB_2019 0x14214ce30
namespace Scaleform {
namespace Render {
class PrimitiveBatch {
public:
    unsigned int GetMeshIndex() const;
};
}
}

unsigned int Scaleform::Render::PrimitiveBatch::GetMeshIndex() const
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x4c);
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_GetMeshIndex

// @f4 0x14214ce40  Scaleform/kernel/sf_array.h:64
namespace ns_Scaleform_ArrayConstPolicy_0_8_1_GetMinCapacity {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_ArrayConstPolicy_0_8_1_GetMinCapacity();
};

int BGSActionData::Scaleform_ArrayConstPolicy_0_8_1_GetMinCapacity() {
    return 0;
}
}   // namespace ns_Scaleform_ArrayConstPolicy_0_8_1_GetMinCapacity

// @f4 0x14214ce50  Scaleform/render/Render_Primitive.h:1113
namespace ns_Scaleform_Render_PrimitiveBatch_GetNext {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_PrimitiveBatch_GetNext();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_PrimitiveBatch_GetNext()
{
    return form;
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_GetNext

// @f4 0x14214ce60  Scaleform/render/render_shader.h:371
namespace ns_Scaleform_Render_StaticShaderManager_GetNumberOfUniforms {
namespace Scaleform { namespace Render {
namespace D3D1x { class ShaderDesc; class VertexShaderDesc; class Uniform; class ShaderInterface; class Texture; }
template<class Desc,class Vertex,class Uniform,class Interface,class Texture> class StaticShaderManager { public: virtual unsigned int GetNumberOfUniforms() const; };
// src: PC_PDB_2019 0x14214ce60
template<> unsigned int StaticShaderManager<D3D1x::ShaderDesc,D3D1x::VertexShaderDesc,D3D1x::Uniform,D3D1x::ShaderInterface,D3D1x::Texture>::GetNumberOfUniforms() const { return 256; }
} }
}   // namespace ns_Scaleform_Render_StaticShaderManager_GetNumberOfUniforms

// @f4 0x14214ce70  Scaleform/render/Render_HAL.h:335
namespace ns_Scaleform_Render_HAL_GetOrientationMatrix {
struct Matrix4
{
    float m[4][4];
};

struct Source
{
    uint8_t unk00[0x28];
    uint8_t* base;
};

Matrix4* Scaleform_Render_HAL_GetOrientationMatrix(Source* source, Matrix4* out)
{
    Matrix4* matrix = (Matrix4*)(source->base + 0x160);
    for (int i = 0; i < 8; ++i)
        ((uint32_t*)out)[i] = ((uint32_t*)matrix)[i];
    return out;
}
}   // namespace ns_Scaleform_Render_HAL_GetOrientationMatrix

// @f4 0x14214cec0  Scaleform/render/render_shader.h:136
namespace ns_Scaleform_Render_ShaderInterfaceBase_GetParameterStage {
// Scaleform_Render_ShaderInterfaceBase_GetParameterStage: 141 bytes.
// Real name (PC_PDB_2019): Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderPair>::GetParameterStage
// Declaration: unsigned int Scaleform::Render::ShaderInterfaceBase<Scaleform::Render::D3D1x::Uniform,Scaleform::Render::D3D1x::ShaderPair>::GetParameterStage(Scaleform::Render::D3D1x::ShaderPair const& sd, unsigned int var, int index) const
// Decorated: ?GetParameterStage@?$ShaderInterfaceBase@UUniform@D3D1x@Render@Scaleform@@UShaderPair@234@@Render@Scaleform@@QEBAIAEBUShaderPair@D3D1x@23@IH@Z
// Original source file: Scaleform/Render/D3D1x/D3D1x_HAL.cpp
// Tag it: // src: PC_PDB_2019 0x14214cec0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14214cec0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


namespace Scaleform { namespace Render {

namespace D3D1x
{
    struct Uniform {};

    struct VertexShader;
    struct FragShader;

    struct BatchDesc
    {
        char pad0;
        signed char Location;       // +1
        unsigned char Size;         // +2
    };

    struct UniformDesc
    {
        short Location;             // +0
        short pad2;
        unsigned char ElementSize;  // +4
        char pad5;
        short Size;                 // +6
        char pad8[2];
    };

    struct ShaderDesc
    {
        char pad00[0x20];
        UniformDesc* pUniforms;     // 0x20
        BatchDesc* pBatch;          // 0x28
    };

    struct ShaderPair
    {
        const VertexShader* pVS;
        const ShaderDesc* pVDesc;
        const FragShader* pFS;
        const ShaderDesc* pFDesc;
        const void* pVFormat;
    };
}

template <class U, class S>
class ShaderInterfaceBase
{
public:
    unsigned int GetParameterStage(const S& sd, unsigned int var, int index) const;
};

// src: PC_PDB_2019 0x14214cec0
template <>
unsigned int ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::GetParameterStage(const D3D1x::ShaderPair& sd, unsigned int var, int index) const
{
    if (sd.pVDesc->pBatch[var].Location >= 0 && index < sd.pVDesc->pBatch[var].Size)
        return sd.pVDesc->pBatch[var].Size | 0x10000;
    if (sd.pVDesc->pUniforms[var].Location >= 0 && index < sd.pVDesc->pUniforms[var].Size)
        return (sd.pVDesc->pUniforms[var].Size / sd.pVDesc->pUniforms[var].ElementSize) | 0x10000;
    if (sd.pFDesc->pBatch[var].Location >= 0 && index < sd.pFDesc->pBatch[var].Size)
        return sd.pFDesc->pBatch[var].Size | 0x20000;
    if (sd.pFDesc->pUniforms[var].Location >= 0 && index < sd.pFDesc->pUniforms[var].Size)
        return (sd.pFDesc->pUniforms[var].Size / sd.pVDesc->pUniforms[var].ElementSize) | 0x20000;
    return 0;
}
} }
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_GetParameterStage

// @f4 0x14214cf50  Scaleform/render/Render_Filters.h:100
namespace ns_Scaleform_Render_BlurFilterImpl_GetParams {
struct BlurFilterImpl
{
    char pad[24];
    char f;
    void* Scaleform_Render_BlurFilterImpl_GetParams();
};

void* BlurFilterImpl::Scaleform_Render_BlurFilterImpl_GetParams()
{
    return &f;
}
}   // namespace ns_Scaleform_Render_BlurFilterImpl_GetParams

// @f4 0x14214cf60  Scaleform/render/render_profiler.h:244
namespace ns_Scaleform_Render_ProfileViews_GetProfileFlag {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_ProfileViews_GetProfileFlag();
};

int BGSActionData::Scaleform_Render_ProfileViews_GetProfileFlag() {
    return 0;
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetProfileFlag

// @f4 0x14214cf70  Scaleform/render/render_profiler.h:241
namespace ns_Scaleform_Render_ProfileViews_GetProfileMode {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_ProfileViews_GetProfileMode();
};

int BGSActionData::Scaleform_Render_ProfileViews_GetProfileMode() {
    return Scaleform::Render::Profile_None;
}
}   // namespace ns_Scaleform_Render_ProfileViews_GetProfileMode

// @f4 0x14214cf80  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_ID3D11Buffer_GetPtr {
namespace Scaleform {
namespace Render {
namespace D3D1x {
class FenceWrapper;
}
}

// Owning pointer with a plain, non-atomic object field.
template <class T>
class Ptr {
public:
    T* pObject;

    T* GetPtr() const;
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214cf80
Scaleform::Render::D3D1x::FenceWrapper*
Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>::GetPtr() const
{
    return pObject;
}

// Force the member above to be emitted for the instantiated specialization.
template class Scaleform::Ptr<Scaleform::Render::D3D1x::FenceWrapper>;
}   // namespace ns_Scaleform_Ptr_ID3D11Buffer_GetPtr

// @f4 0x14214cf90  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_BlendPrimitive_GetPtr {
// src: PC_PDB_2019 0x14214cf90

namespace Scaleform {
namespace Render {

class BlendPrimitive {
public:
    // The accessor below only needs the complete pointer type, not the layout.
};

} // namespace Render

template <class T>
class Ptr {
public:
    T* pObject;

    T* GetPtr() const;
};

} // namespace Scaleform

// The stored object pointer is the sole member, so reading it is a single load.
template <class T>
T* Scaleform::Ptr<T>::GetPtr() const
{
    return pObject;
}

// Instantiate the specialization whose accessor this unit contained.
template class Scaleform::Ptr<Scaleform::Render::BlendPrimitive>;
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_BlendPrimitive_GetPtr

// @f4 0x14214cfa0  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_GetPtr {
// src: PC_PDB_2019 0x14214cfa0
// Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::GetPtr() const
struct TextureManager;

struct PtrTextureManager
{
    TextureManager* pObject; // +0x00
};

TextureManager* Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_GetPtr(const PtrTextureManager* pThis)
{
    return pThis->pObject;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_FenceWrapper_GetPtr

// @f4 0x14214cfb0  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterPrimitive_GetPtr {
namespace Scaleform {
namespace Render {
class FilterPrimitive;
}

template<class T>
class Ptr {
    T* pObject;
public:
    T* GetPtr() const;
};

// src: PC_PDB_2019 0x14214cfb0
template<class T>
T* Ptr<T>::GetPtr() const {
    return pObject;
}
}

template class Scaleform::Ptr<Scaleform::Render::FilterPrimitive>;
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterPrimitive_GetPtr

// @f4 0x14214cfc0  Scaleform/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_GetPtr {
// src: PC_PDB_2019 0x14214cfc0
// Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::GetPtr() const
// The Ptr class is 8 bytes with a single field at offset 0:
//   Scaleform::Render::D3D1x::TextureManager* pObject;

namespace Scaleform {
namespace Render {
namespace D3D1x {
class TextureManager;
}
}

template <class T>
class Ptr {
public:
    T* pObject;
    T* GetPtr() const;
};

} // namespace Scaleform

Scaleform::Render::D3D1x::TextureManager*
Scaleform::Ptr<Scaleform::Render::D3D1x::TextureManager>::GetPtr() const
{
    return pObject;
}

// Required target symbol for this claim.
void* Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_GetPtr(const void* pThis)
{
    return *reinterpret_cast<void* const*>(pThis);
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_D3D1x_TextureManager_GetPtr

// @f4 0x14214cfd0  Scaleform/render/Render_Queue.h:221
// An object whose second word is handed out by address.
struct RenderQueueProcessor
{
    uint64_t pHAL; // 000
    uint64_t unk08; // 008
    uint64_t* GetQueueCachesRef();
};

// Returns the address of the object's field at 0x08.
uint64_t* RenderQueueProcessor::GetQueueCachesRef()
{
    return &unk08;
}

// @f4 0x14214cfe0  Scaleform/render/Render_Color.h:511
namespace ns_Scaleform_Render_Color_GetRGBAFloat_D3D1x_HAL {
namespace Scaleform
{

typedef unsigned char UByte;
typedef unsigned int  UInt32;

namespace Alg
{
    template<typename T>
    inline T Min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template<typename T>
    inline T Max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template<typename T>
    inline T Clamp(T v, T minVal, T maxVal)
    {
        return Max(minVal, Min(v, maxVal));
    }
}

namespace Render
{

// 32-bit color, stored as blue, green, red, alpha bytes.
class Color
{
public:
    Color(const Color& c) { Raw = c.Raw; }

    Color(UByte r, UByte g, UByte b, UByte a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    UByte GetRed() const { return Channels.Red; }
    UByte GetGreen() const { return Channels.Green; }
    UByte GetBlue() const { return Channels.Blue; }
    UByte GetAlpha() const { return Channels.Alpha; }

    void GetRGBAFloat(float* r, float* g, float* b, float* a) const;

    struct ChannelBytes
    {
        UByte Blue;
        UByte Green;
        UByte Red;
        UByte Alpha;
    };

    union
    {
        UInt32       Raw;
        ChannelBytes Channels;
    };
};

// Writes the four channels as floats in 0..1.
// src: PC_PDB_2019 0x14214cfe0
void Color::GetRGBAFloat(float* pr, float* pg, float* pb, float* pa) const
{
    *pr = (GetRed() == 0) ? 0.0f : (GetRed() / 255.0f);
    *pg = (GetGreen() == 0) ? 0.0f : (GetGreen() / 255.0f);
    *pb = (GetBlue() == 0) ? 0.0f : (GetBlue() / 255.0f);
    *pa = (GetAlpha() == 0) ? 0.0f : (GetAlpha() / 255.0f);
}

}
}
}   // namespace ns_Scaleform_Render_Color_GetRGBAFloat_D3D1x_HAL

// @f4 0x14214d080  Scaleform/render/Render_Color.h:517
extern void Scaleform_Render_Color_GetRGBAFloat_D3D1x_HAL(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Render_Color_GetRGBAFloat_D3D1x_HAL_2(uint64_t self,int64_t prgba)
{
  Scaleform_Render_Color_GetRGBAFloat_D3D1x_HAL((uint64_t)(self), (uint64_t)(prgba), (uint64_t)(prgba + 4), (uint64_t)(prgba + 8), (uint64_t)(prgba + 0xc));
  return;
}

// @f4 0x14214d110  Scaleform/render/Render_HAL.h:617
namespace ns_Scaleform_Render_HAL_GetRQCacheInterface {
struct HAL;

struct HAL
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};


void* Scaleform_Render_HAL_GetRQCacheInterface(HAL* apArg1)
{
    return &apArg1->mb0;
}
}   // namespace ns_Scaleform_Render_HAL_GetRQCacheInterface

// @f4 0x14214d120  Scaleform/render/Render_HAL.h:618
namespace ns_Scaleform_Render_HAL_GetRQProcessor {
struct HAL;

struct HAL
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};


void* Scaleform_Render_HAL_GetRQProcessor(HAL* apArg1)
{
    return &apArg1->ma8;
}
}   // namespace ns_Scaleform_Render_HAL_GetRQProcessor

// @f4 0x14214d130  Scaleform/kernel/SF_RefCount.h:527
namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_GetRawRef {
struct ID3D11View
{
    void* pVTable;
};

struct ID3D11RenderTargetView : ID3D11View
{
};

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pObject;
    T*& GetRawRef();
};

template <class T>
T*& Ptr<T>::GetRawRef()
{
    return pObject;
}

template class Ptr<ID3D11RenderTargetView>;
}

// src: PC_PDB_2019 0x14214d130
}   // namespace ns_Scaleform_Ptr_ID3D11DepthStencilView_GetRawRef

// @f4 0x14214d140  Scaleform/kernel/SF_RefCount.h:527
namespace ns_Scaleform_Ptr_ID3D11Query_GetRawRef {
struct ID3D11Query;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    T*& GetRawRef();
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214d140
ID3D11Query*& Scaleform::Ptr<ID3D11Query>::GetRawRef()
{
    return pObject;
}
}   // namespace ns_Scaleform_Ptr_ID3D11Query_GetRawRef

// @f4 0x14214d150  Scaleform/kernel/SF_RefCount.h:527
namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_GetRawRef {
struct ID3D11Resource;
struct ID3D11Texture2D;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;

    // src: PC_PDB_2019 0x14214d150
    T*& GetRawRef()
    {
        return pObject;
    }
};

} // namespace Scaleform

template class Scaleform::Ptr<ID3D11Texture2D>;
}   // namespace ns_Scaleform_Ptr_ID3D11RenderTargetView_GetRawRef

// @f4 0x14214d160  Scaleform/kernel/SF_RefCount.h:527
namespace ns_Scaleform_Ptr_ID3D11Texture2D_GetRawRef {
// Minimal stand-ins for the Direct3D types; only the pointer's shape matters here.
struct ID3D11Resource {};
struct ID3D11Texture2D : ID3D11Resource {};

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;  // offset 0

    T*& GetRawRef()  // src: PC_PDB_2019 0x14214d160
    {
        return pObject;
    }
};

}  // namespace Scaleform

template class Scaleform::Ptr<ID3D11Texture2D>;
}   // namespace ns_Scaleform_Ptr_ID3D11Texture2D_GetRawRef

// @f4 0x14214d170  Scaleform/render/render_buffer.h:174
namespace ns_Scaleform_Render_RenderTarget_GetRect {
struct RenderTarget
{
    char pad[48];
    char f;
    void* GetRect();
};

void* RenderTarget::GetRect()
{
    return &f;
}
}   // namespace ns_Scaleform_Render_RenderTarget_GetRect

// @f4 0x14214d180  Scaleform/render/Render_Color.h:244
namespace ns_Scaleform_Render_Color_GetRed {
struct Color
{
    char pad[2];
    unsigned char f;
    unsigned char Scaleform_Render_Color_GetRed();
};

unsigned char Color::Scaleform_Render_Color_GetRed()
{
    return f;
}
}   // namespace ns_Scaleform_Render_Color_GetRed

// @f4 0x14214d190  Scaleform/kernel/SF_RefCount.h:87
namespace ns_Scaleform_RefCountImplCore_GetRefCount {
// src: PC_PDB_2019 0x14214d190
namespace Scaleform {
class RefCountImplCore {
public:
    int GetRefCount() const;
};
}

int Scaleform::RefCountImplCore::GetRefCount() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x8);
}
}   // namespace ns_Scaleform_RefCountImplCore_GetRefCount

// @f4 0x14214d1a0  Scaleform/render/Render_HAL.h:348
namespace ns_Scaleform_Render_HAL_GetRenderBufferManager {
struct HAL;

struct HAL
{
    uint8_t pad0[0xa0];
    void* ma0; // +0xa0
};


void* Scaleform_Render_HAL_GetRenderBufferManager(HAL* apArg1)
{
    return apArg1->ma0;
}
}   // namespace ns_Scaleform_Render_HAL_GetRenderBufferManager

// @f4 0x14214d1b0  Scaleform/render/d3d1x/D3D1x_HAL.h:190
namespace ns_Scaleform_Render_D3D1x_HAL_GetRenderSync {
struct HAL;

struct HAL
{
    uint8_t pad0[0x388c8];
    unsigned char m388c8; // +0x388c8
};


void* Scaleform_Render_D3D1x_HAL_GetRenderSync(HAL* apArg1)
{
    return &apArg1->m388c8;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_GetRenderSync

// @f4 0x14214d1c0  Scaleform/render/Render_HAL.h:622
namespace ns_Scaleform_Render_HAL_GetRenderSync {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_HAL_GetRenderSync();
};

int BGSActionData::Scaleform_Render_HAL_GetRenderSync() {
    return 0;
}
}   // namespace ns_Scaleform_Render_HAL_GetRenderSync

// @f4 0x14214d1d0  Scaleform/render/render_shader.h:366
namespace ns_Scaleform_Render_StaticShaderManager_GetShaderVersion {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_StaticShaderManager_GetShaderVersion();
};

int BGSActionData::Scaleform_Render_StaticShaderManager_GetShaderVersion() {
    return Scaleform::Render::D3D1x::ShaderDesc::ShaderVersion_D3D1xFL91;
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_GetShaderVersion

// @f4 0x14214d1e0  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_BlendStackEntry {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_BlendStackEntry();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_BlendStackEntry()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_BlendStackEntry

// @f4 0x14214d1f0  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_ComplexMesh {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_ComplexMesh();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_ComplexMesh()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_ComplexMesh

// @f4 0x14214d200  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_Primitive {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_Primitive();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_Primitive()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_Primitive

// @f4 0x14214d210  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_RenderTargetEntry {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_ArrayBase_GetSize_RenderTargetEntry();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_ArrayBase_GetSize_RenderTargetEntry()
{
    return form;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_RenderTargetEntry

// @f4 0x14214d220  Scaleform/render/render_containers.h:1490
namespace ns_Scaleform_Render_StrideArray_GetSize {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_StrideArray_GetSize();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_StrideArray_GetSize()
{
    return form;
}
}   // namespace ns_Scaleform_Render_StrideArray_GetSize

// @f4 0x14214d230  Scaleform/render/render_buffer.h:188
int * Scaleform_Render_RenderTarget_GetSize(int64_t argument1,int *argument2)
{
  *argument2 = *(int *)(argument1 + 0x38) - *(int *)(argument1 + 0x30);
  argument2[1] = *(int *)(argument1 + 0x3c) - *(int *)(argument1 + 0x34);
  return argument2;
}

// @f4 0x14214d250  Scaleform/render/Render_Primitive.h:678
namespace ns_Scaleform_Render_PrimitiveFill_GetSolidColor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object2
{
    int m0; // +0x0
};


Object2* Scaleform_Render_PrimitiveFill_GetSolidColor(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m14;
    return apArg2;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetSolidColor

// @f4 0x14214d260  Scaleform/render/render_buffer.h:196
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int Scaleform_Render_RenderTarget_GetStatus()
{
    return 3;
}

// @f4 0x14214d270  Scaleform/render/render_buffer.h:241
namespace ns_Scaleform_Render_DepthStencilBuffer_GetSurface {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_DepthStencilBuffer_GetSurface();
};

int BGSActionData::Scaleform_Render_DepthStencilBuffer_GetSurface() {
    return 0;
}
}   // namespace ns_Scaleform_Render_DepthStencilBuffer_GetSurface

// @f4 0x14214d280  Scaleform/render/Render_Primitive.h:679
namespace ns_Scaleform_Render_PrimitiveFill_GetTexture {
namespace Scaleform { namespace Render {

class Texture;
class VertexFormat;
class PrimitiveFillManager;

struct PrimitiveFillData
{
    unsigned int        Type;
    const VertexFormat* pFormat;
    Texture*            Textures[2];
    unsigned int        FillModes[2];
};

class PrimitiveFill
{
public:
    Texture* GetTexture(unsigned int index) const;

    void*                 RefCountBaseVtable;  // RefCountBaseNTS base: vtable + count
    int                   RefCount;
    const PrimitiveFillData Data;
    PrimitiveFillManager* pManager;
};

// src: PC_PDB_2019 0x14214d280
// Returns texture slot index of the fill.
Texture* PrimitiveFill::GetTexture(unsigned int index) const
{
    return Data.Textures[index];
}

} }
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetTexture

// @f4 0x14214d290  Scaleform/render/render_buffer.h:192
namespace ns_Scaleform_Render_RenderTarget_GetTexture {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_RenderTarget_GetTexture();
};

int BGSActionData::Scaleform_Render_RenderTarget_GetTexture() {
    return 0;
}
}   // namespace ns_Scaleform_Render_RenderTarget_GetTexture

// @f4 0x14214d2a0  Scaleform/render/Render_Primitive.h:682
namespace ns_Scaleform_Render_PrimitiveFill_GetTextureCount {
// src: PC_PDB_2019 0x14214d2a0
namespace Scaleform { namespace Render {

struct PrimitiveFillData
{
    int Type;
};

class PrimitiveFill
{
public:
    unsigned int unk00, unk04, unk08, unk0c;
    const PrimitiveFillData Data;
    unsigned char GetTextureCount() const;
};

}}

unsigned char Scaleform::Render::PrimitiveFill::GetTextureCount() const
{
    unsigned char count = 0;
    if (Data.Type >= 5)
        count = (Data.Type - 9 <= 1u) + 1;
    return count;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetTextureCount

// @f4 0x14214d2c0  Scaleform/render/Render_Primitive.h:558
namespace ns_Scaleform_Render_PrimitiveFillData_GetTextureCount {
// src: PC_PDB_2019 0x14214d2c0

namespace Scaleform
{
namespace Render
{
class PrimitiveFillData
{
public:
    unsigned char GetTextureCount() const;

private:
    // The primitive fill kinds are not described by the shared headers; 9 and 10
    // are the two-texture fills, 5 and up the single-texture ones.
    int m_type;
};
}
}

unsigned char Scaleform::Render::PrimitiveFillData::GetTextureCount() const
{
    if (m_type >= 5)
    {
        return (unsigned char)((m_type == 9 || m_type == 10) ? 2 : 1);
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_GetTextureCount

// @f4 0x14214d2e0  Scaleform/render/d3d1x/D3D1x_HAL.h:176
namespace ns_Scaleform_Render_D3D1x_HAL_GetTextureManager {
struct HAL;

struct HAL
{
    uint8_t pad0[0x389b8];
    void* m389b8; // +0x389b8
};


void* Scaleform_Render_D3D1x_HAL_GetTextureManager(HAL* apArg1)
{
    return apArg1->m389b8;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_GetTextureManager

// @f4 0x14214d2f0  Scaleform/render/d3d1x/D3D1x_HAL.h:58
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* Scaleform_Render_D3D1x_HALInitParams_GetTextureManager();
};

void* Unk::Scaleform_Render_D3D1x_HALInitParams_GetTextureManager() {
    return unk18;
}

// @f4 0x14214d300  Scaleform/render/Render_MatrixPool.h:367
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetTextureMatrix {
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];
extern const unsigned char Scaleform_Render_Matrix2x4_float_Identity[];

struct EntryHandle { char unk00[0xf]; unsigned char flags; unsigned char Get() const { return flags; } };
struct HMatrix { EntryHandle** pHandle; const char* Scaleform_Render_MatrixPoolImpl_HMatrix_GetTextureMatrix(unsigned int index) const; };

// src: PC_PDB_2019 0x14214d300
const char* HMatrix::Scaleform_Render_MatrixPoolImpl_HMatrix_GetTextureMatrix(unsigned int index) const
{
    int bit = (int)index + 1;
    if (!((*pHandle)->flags & (1 << bit)))
        return (const char*)Scaleform_Render_Matrix2x4_float_Identity;
    EntryHandle* h = *pHandle;
    return (const char*)h + 0x10 + (Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[(h->flags & 0xf) * 5 + bit] << 4);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetTextureMatrix

// @f4 0x14214d350  Scaleform/render/Render_Primitive.h:683
namespace ns_Scaleform_Render_PrimitiveFill_GetTextureMatrixCount {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render {

struct PrimitiveFillData
{
    uint32_t unknown000;
    uint8_t unknown004[0x24];
};

struct PrimitiveFill
{
    uint8_t unknown000[0x10];
    PrimitiveFillData Data;
    uint8_t unknown038[0x8];
};

}}

unsigned char Scaleform_Render_PrimitiveFill_GetTextureMatrixCount(const Scaleform::Render::PrimitiveFill* object)
{
    uint32_t kind = object->Data.unknown000;
    if (kind - 5 <= 5)
    {
        if (kind - 9 <= 1)
            return 2;
        return 1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetTextureMatrixCount

// @f4 0x14214d370  Scaleform/render/Render_Primitive.h:565
namespace ns_Scaleform_Render_PrimitiveFillData_GetTextureMatrixCount {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace Render
{
struct PrimitiveFillData
{
    uint32_t Type;
    uint8_t unknown004[0x1c];
};
}
}

unsigned char Scaleform_Render_PrimitiveFillData_GetTextureMatrixCount(const Scaleform::Render::PrimitiveFillData* object)
{
    uint32_t type = object->Type;
    if (type - 5 <= 5)
    {
        uint32_t value = type + 0xfffffff7;
        return (value <= 1 ? 1 : 0) + 1;
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_GetTextureMatrixCount

// @f4 0x14214d390  Scaleform/render/Render_MatrixPool.h:243
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

int64_t Scaleform_Render_MatrixPoolImpl_DataHeader_GetTextureMatrixPtr(int64_t self,int e)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable)
                           [(uint64_t)(*(uint8_t *)(self + 0xf) & 0xf) * 5 + (int64_t)e] <<
              4) + 0x10 + self;
}

// @f4 0x14214d3c0  Scaleform/render/Render_MatrixPool.h:273
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[];

int64_t Scaleform_Render_MatrixPoolImpl_EntryHandle_GetTextureMatrixPtr(int64_t *self,int e)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable)
                           [(uint64_t)(*(uint8_t *)(*self + 0xf) & 0xf) * 5 + (int64_t)e] <<
              4) + 0x10 + *self;
}

// @f4 0x14214d3f0  Scaleform/render/Render_Image.h:880
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned int unk38;
    unsigned char unk3c;
    unsigned char value;
};
unsigned char Scaleform_Render_Texture_GetTextureStageCount(const Record* record)
{
    return record->value;
}

// @f4 0x14214d400  Scaleform/render/Render_Primitive.h:677
namespace ns_Scaleform_Render_PrimitiveFill_GetType {
namespace Scaleform {
namespace Render {

enum RenderBufferType {
    RenderBufferType_Invalid = 0,
    RenderBufferType_Normal = 1
};

class RenderBufferManager;
struct RenderTargetData;

class RenderBuffer {
public:
    unsigned long unk00;
    unsigned long unk04;
    unsigned long unk08;
    unsigned long unk0C;
    const RenderBufferType Type;
    unsigned long unk14;
    RenderBufferManager* pManager;
    RenderTargetData* pRenderTargetData;
    unsigned long BufferWidth;
    unsigned long BufferHeight;

    RenderBufferType Scaleform_Render_PrimitiveFill_GetType() const;
};

} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x14214d400
Scaleform::Render::RenderBufferType Scaleform::Render::RenderBuffer::Scaleform_Render_PrimitiveFill_GetType() const
{
    return Type;
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_GetType

// @f4 0x14214d410  Scaleform/render/render_buffer.h:110
namespace ns_Scaleform_Render_RenderBuffer_GetType {
// src: PC_PDB_2019 0x14214d410
namespace Scaleform {
namespace Render {

enum RenderBufferType
{
    RBT_Unknown = 0,
    RBT_Vertex,
    RBT_Index,
    RBT_Texture
};

class RenderBuffer
{
public:
    // Scaleform::NewOverrideBase<72> base, 16 bytes at offset 0
    int unk00;
    int unk04;
    int unk08;
    int unk0C;

    const RenderBufferType Type;            // 0x10
    void* pManager;                         // 0x18
    void* pRenderTargetData;                // 0x20
    unsigned long BufferSizeWidth;          // 0x28
    unsigned long BufferSizeHeight;         // 0x2C

    RenderBufferType GetType() const;
};

RenderBufferType RenderBuffer::GetType() const
{
    return Type;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_RenderBuffer_GetType

// @f4 0x14214d420  Scaleform/render/render_shader.h:261
namespace ns_Scaleform_Render_ShaderInterfaceBase_GetUniformSize {
namespace Scaleform { namespace Render {
class Texture;
class VertexFormat;
namespace D3D1x {
class VertexShader;
class FragShader;
struct Uniform { enum { SU_Last = 24, SU_Count }; };
struct UniformVar {
    short Location, ShadowOffset;
    unsigned char ElementSize;
    short Size;
    unsigned char ElementCount, BatchSize;
};
struct BatchVar {
    signed char Array, Offset;
    unsigned char Size;
};
struct ShaderDesc {
    unsigned char shaderInfo[32];
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
};
struct VertexShaderDesc : ShaderDesc {};
struct FragShaderDesc : ShaderDesc {};
struct ShaderPair {
    const VertexShader* pVS;
    const VertexShaderDesc* pVDesc;
    const FragShader* pFS;
    const FragShaderDesc* pFDesc;
    const VertexFormat* pVFormat;
};
}
template<class Uniform, class ShaderPair> class ShaderInterfaceBase {
    float UniformData[1088];
    bool UniformSet[Uniform::SU_Count];
    Texture* Textures[4];
    bool PrimitiveOpen;
public:
    unsigned GetUniformSize(const ShaderPair& sd, unsigned i);
};

// src: PC_PDB_2019 0x14214d420
template<> unsigned ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::GetUniformSize(
    const D3D1x::ShaderPair& sd, unsigned i) {
    // Q14: Accumulate the selected size and return it after both stage checks.
    unsigned size = 0;
    const D3D1x::VertexShaderDesc* vertex = sd.pVDesc;
    if (vertex->BatchUniforms[i].Array <= D3D1x::Uniform::SU_Last) {
        size = vertex->Uniforms[vertex->BatchUniforms[i].Array].ElementSize * vertex->BatchUniforms[i].Size;
    } else if (vertex->Uniforms[i].Location >= 0) {
        size = vertex->Uniforms[i].Size;
    } else {
        const D3D1x::FragShaderDesc* frag = sd.pFDesc;
        if (frag->BatchUniforms[i].Array <= D3D1x::Uniform::SU_Last)
            size = frag->Uniforms[frag->BatchUniforms[i].Array].ElementSize * frag->BatchUniforms[i].Size;
        else if (frag->Uniforms[i].Location >= 0)
            size = frag->Uniforms[i].Size;
    }
    return size;
}
} }
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_GetUniformSize

// @f4 0x14214d4b0  Scaleform/render/Render_MatrixPool.h:376
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserData {
// addr: 0x14214d4b0
// src: reasoned

struct DataA
{
    uint8_t pad[0xf];
    uint8_t flags;
};

struct DataB
{
    uint8_t pad[0xf];
    volatile uint8_t flags;
};

struct Holder
{
    DataA* data;
};

extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

void* Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserData(Holder** holder)
{
    DataA* data = (*holder)->data;
    if ((data->flags & 8) == 0)
        return nullptr;
    DataB* other = (DataB*)data;
    uint32_t entry = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[(other->flags & 0xf) * 5];
    return (uint8_t*)data + ((int64_t)(int32_t)(entry << 4) + 0x10);
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_GetUserData

// @f4 0x14214d4f0  Scaleform/render/Render_MatrixPool.h:239
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

int64_t Scaleform_Render_MatrixPoolImpl_DataHeader_GetUserDataPtr(int64_t self)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3)[(uint64_t)(*(uint8_t *)(self + 0xf) & 0xf) * 5] << 4) +
         0x10 + self;
}

// @f4 0x14214d520  Scaleform/render/Render_MatrixPool.h:268
extern uint8_t Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

int64_t Scaleform_Render_MatrixPoolImpl_EntryHandle_GetUserDataPtr(int64_t *self)
{
  return (int64_t)
         (int)((uint32_t)(uint8_t)(Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3)[(uint64_t)(*(uint8_t *)(*self + 0xf) & 0xf) * 5] << 4)
         + 0x10 + *self;
}

// @f4 0x14214d550  Scaleform/render/Render_Primitive.h:1202
namespace ns_Scaleform_Render_ComplexMesh_GetVertexMatrix {
struct ComplexMesh;

struct ComplexMesh
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
    void* GetVertexMatrix();
};


void* ComplexMesh::GetVertexMatrix()
{
    return &md0;
}
}   // namespace ns_Scaleform_Render_ComplexMesh_GetVertexMatrix

// @f4 0x14214d560  Scaleform/render/Render_HAL.h:690
float Scaleform_Render_HAL_GetViewportScaling()
{
    return -1.0f;
}

// @f4 0x14214d570  Scaleform/render/Render_MatrixPool.h:403
namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_Has3D {
// Scaleform's pooled matrix handles: an HMatrix is a thin handle that reaches the
// pooled matrix block through an EntryHandle, and the block records its own format.

namespace Scaleform {
namespace Render {

class MatrixPoolImpl
{
public:
    // A pooled matrix block. The coefficients fill the block up to the format
    // byte; bit 4 of that byte marks a transform that carries a 3D row.
    struct Entry
    {
        uint8_t Payload[15];    // +0x00: matrix coefficients
        uint8_t Flags;          // +0x0F: block format bits
    };

    // Handle kept by an HMatrix while it owns a pooled block.
    struct EntryHandle
    {
        Entry* pEntry;          // +0x00
    };

    // Common base of the matrix handle variants; contributes no storage.
    class HMatrixConstants
    {
    };

    class HMatrix : public HMatrixConstants
    {
    public:
        EntryHandle* pHandle;   // +0x00

        bool Has3D() const;
    };
};

}
}

// src: PC_PDB_2019 0x14214d570
bool Scaleform::Render::MatrixPoolImpl::HMatrix::Has3D() const
{
    return (pHandle->pEntry->Flags >> 4) & 1;
}
}   // namespace ns_Scaleform_Render_MatrixPoolImpl_HMatrix_Has3D

// @f4 0x14214d590  Scaleform/render/render_types2d.h:447
namespace ns_Scaleform_Render_Rect_int_Height {
// src: PC_PDB_2019 0x14214d590

namespace Scaleform
{
namespace Render
{

template<class T>
class RectData
{
public:
    T x1;   // 0x00
    T y1;   // 0x04
    T x2;   // 0x08
    T y2;   // 0x0c
};

template<class T>
class Rect : public RectData<T>
{
public:
    T Height() const;
};

template<>
int Rect<int>::Height() const
{
    return this->y2 - this->y1;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_Rect_int_Height

// @f4 0x14214d5a0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:66
namespace ns_Scaleform_Render_D3D1x_HAL_InitHAL {
struct Object1478a0;

struct HAL;
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ShaderManager;
struct MeshCache;
struct RenderSync;
struct TextureManager;
struct Factory;

extern ID3D11DeviceContext* Scaleform_Render_D3D1x_RenderEvent_pContext;
extern Object1478a0* Scaleform_Memory_pGlobalHeap;

struct HalVTable {
    uint8_t unk00[8];
    bool (*unk08)(HAL*);
    uint8_t unk10[0xc0];
    bool (*unkD0)(HAL*);
    uint8_t unkD8[0x230];
    void (*unk308)(HAL*);
};

struct DeviceVTable {
    uint8_t unk00[8];
    void (*unk08)(ID3D11Device*);
    void (*unk10)(ID3D11Device*);
    uint8_t unk18[0x128];
    void (*unk140)(ID3D11Device*, ID3D11DeviceContext**);
};

struct ContextVTable {
    uint8_t unk00[8];
    void (*unk08)(ID3D11DeviceContext*);
    void (*unk10)(ID3D11DeviceContext*);
};

struct FactoryVTable {
    uint8_t unk00[0x70];
    void* (*unk70)(Factory*, HAL*, uint32_t, uint32_t*);
};

struct ID3D11Device {
    DeviceVTable* vtable;
};

struct ID3D11DeviceContext {
    ContextVTable* vtable;
};

struct Factory {
    FactoryVTable* vtable;
};

struct ShaderManager {
    uint8_t unk00[0x38330];
};

struct MeshCache {
    uint8_t unk00[0x220];
};

struct RenderSync {
    uint8_t unk00[0xf0];
};

struct HAL {
    HalVTable* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint8_t unk14[0x64];
    void* unk78;
    uint8_t unk80[0x20];
    void* unkA0;
    uint8_t unkA8[0x2b0];
    ShaderManager shaderManager;
    ID3D11Device* device;
    ID3D11DeviceContext* context;
    uint8_t unk38698[0x10];
    MeshCache meshCache;
    RenderSync renderSync;
    TextureManager* textureManager;
};

struct HALInitParams {
    uint8_t unk00[0x10];
    void* unk10;
    TextureManager* textureManager;
    void* unk20;
    uint8_t unk28[8];
    ID3D11Device* device;
    ID3D11DeviceContext* context;
};

bool Scaleform_Render_D3D1x_RenderSync_SetDevice(RenderSync* sync, ID3D11Device* device, ID3D11DeviceContext* context);
bool Scaleform_Render_D3D1x_HAL_createBlendStates(HAL* hal);
bool Scaleform_Render_D3D1x_HAL_createDepthStencilStates(HAL* hal);
bool Scaleform_Render_D3D1x_HAL_createRasterStates(HAL* hal);
bool Scaleform_Render_D3D1x_HAL_createConstantBuffers(HAL* hal);
bool Scaleform_Render_D3D1x_ShaderManager_Initialize(ShaderManager* manager, HAL* hal);
bool Scaleform_Render_D3D1x_MeshCache_Initialize(MeshCache* cache, ID3D11Device* device, ID3D11DeviceContext* context, ShaderManager* manager);
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(Interface*);
TextureManager* Scaleform_Render_D3D1x_TextureManager_ctor(TextureManager* self, ID3D11Device* device, ID3D11DeviceContext* context, void* unk, void* queue, void* cache);
void Scaleform_Render_D3D1x_MeshCache_Reset(MeshCache* cache);
void Scaleform_Render_D3D1x_ShaderManager_Reset(ShaderManager* manager);
void* Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor(void* object, uint32_t count, uint64_t flags, uint32_t mode);
void Scaleform_Render_HAL_notifyHandlers(HAL* hal, uint32_t mode);

bool Scaleform_Render_D3D1x_HAL_InitHAL(HAL* hal, const HALInitParams* params)
{
    ID3D11Device* device;
    ID3D11DeviceContext* pd3dDeviceContext;
    TextureManager* textureManager;
    void* cache;
    uint32_t allocFlags;

    if (!hal->vtable->unk08(hal))
        return false;

    device = params->device;
    if (!device)
        return false;
    hal->device = device;

    pd3dDeviceContext = params->context;
    if (!pd3dDeviceContext)
        device->vtable->unk140(device, &pd3dDeviceContext);
    hal->context = pd3dDeviceContext;
    Scaleform_Render_D3D1x_RenderEvent_pContext = pd3dDeviceContext;

    pd3dDeviceContext->vtable->unk08(pd3dDeviceContext);
    hal->device->vtable->unk08(hal->device);
    hal->context->vtable->unk08(hal->context);

    if (!Scaleform_Render_D3D1x_RenderSync_SetDevice(&hal->renderSync, hal->device, hal->context)) {
        hal->vtable->unk308(hal);
        return false;
    }

    if (!Scaleform_Render_D3D1x_HAL_createBlendStates(hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_HAL_createDepthStencilStates(hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_HAL_createRasterStates(hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_HAL_createConstantBuffers(hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_ShaderManager_Initialize(&hal->shaderManager, hal))
        goto cleanup;
    if (!Scaleform_Render_D3D1x_MeshCache_Initialize(&hal->meshCache, hal->device, hal->context, &hal->shaderManager))
        goto cleanup;

    textureManager = params->textureManager;
    if (textureManager) {
        Scaleform_RefCountImpl_AddRef(textureManager);
        if (hal->textureManager)
            Scaleform_RefCountImpl_Release((Interface*)hal->textureManager);
        hal->textureManager = textureManager;
    } else {
        allocFlags = 0x48;
        void* memory = (*reinterpret_cast<Factory**>(&Scaleform_Memory_pGlobalHeap))->vtable->unk70((*reinterpret_cast<Factory**>(&Scaleform_Memory_pGlobalHeap)), hal, 0x228, &allocFlags);
        textureManager = memory ? Scaleform_Render_D3D1x_TextureManager_ctor((TextureManager*)memory, hal->device, hal->context,
                                                params->unk10, hal->unk78, 0) : 0;
        if (hal->textureManager)
            Scaleform_RefCountImpl_Release((Interface*)hal->textureManager);
        hal->textureManager = textureManager;
        if (!textureManager) {
            Scaleform_Render_D3D1x_MeshCache_Reset(&hal->meshCache);
            Scaleform_Render_D3D1x_ShaderManager_Reset(&hal->shaderManager);
        }
    }

    cache = params->unk20;
    if (cache) {
        Scaleform_RefCountImpl_AddRef(cache);
        if (hal->unkA0)
            Scaleform_RefCountImpl_Release((Interface*)hal->unkA0);
        hal->unkA0 = params->unk20;
    } else {
        allocFlags = 0x48;
        void* memory = (*reinterpret_cast<Factory**>(&Scaleform_Memory_pGlobalHeap))->vtable->unk70((*reinterpret_cast<Factory**>(&Scaleform_Memory_pGlobalHeap)), hal, 0xb8, &allocFlags);
        cache = memory ? Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor(memory, Scaleform::Render::RBGenericImpl::DSSM_Exact, (uint64_t)-1, 0) : 0;
        if (hal->unkA0)
            Scaleform_RefCountImpl_Release((Interface*)hal->unkA0);
        hal->unkA0 = cache;
        if (!cache || !hal->vtable->unkD0(hal)) {
            hal->vtable->unk308(hal);
            return false;
        }
    }

    if (!hal->textureManager)
        goto cleanup;
    if (!hal->unkA0)
        goto cleanup;
    hal->flags |= 1;
    Scaleform_Render_HAL_notifyHandlers(hal, Scaleform::Render::HAL_Initialize);
    return true;

cleanup:
    hal->device->vtable->unk10(hal->device);
    hal->context->vtable->unk10(hal->context);
    hal->device = 0;
    hal->context = 0;
    return false;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_InitHAL

// @f4 0x14214d8d0  Scaleform/render/Render_Sync.h:242
namespace ns_Scaleform_Render_FenceWrapperList_Initialize {
// src: PC_PDB_2019 0x14214d8d0
// Pre-allocates ReservePoolSize FenceWrapper nodes and appends them to WrapperList.

namespace Scaleform
{
    namespace Render
    {
        struct FenceWrapper
        {
            uint64_t pad00;
            uint64_t pad08;
            FenceWrapper* pPrev;
            FenceWrapper* pNext;
        };

        struct FenceWrapperNodeList
        {
            FenceWrapper* pPrev;
            FenceWrapper* pNext;

            void PushBack(FenceWrapper* p)
            {
                p->pPrev = pPrev;
                p->pNext = reinterpret_cast<FenceWrapper*>(reinterpret_cast<uint8_t*>(this) - 0x10);
                pPrev->pNext = p;
                pPrev = p;
            }
        };

        class FenceWrapperList
        {
        public:
            virtual ~FenceWrapperList();
            virtual void Initialize();
            virtual void Shutdown();
            virtual FenceWrapper* allocWrapper();

            FenceWrapperNodeList WrapperList;
            unsigned int ReservePoolSize;
        };

        void FenceWrapperList::Initialize()
        {
            for (unsigned int i = 0; i < ReservePoolSize; ++i)
            {
                WrapperList.PushBack(allocWrapper());
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_FenceWrapperList_Initialize

// @f4 0x14214d960  Scaleform/render/render_profiler.h:249
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_ProfileViews_IsBlendCachingEnabled()
{
    return true;
}

// @f4 0x14214d970  Scaleform/render/render_shader.h:275
extern uint8_t Scaleform_Render_D3D1x_Uniform_UniformFlags[];

uint32_t Scaleform_Render_ShaderInterfaceBase_IsBuiltinUniform(uint32_t index)
{
    return Scaleform_Render_D3D1x_Uniform_UniformFlags[index] & 1;
}

// @f4 0x14214d990  Scaleform/render/render_profiler.h:85
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_ProfileModifier_IsCxformChanged()
{
    return true;
}

// @f4 0x14214d9a0  Scaleform/render/render_profiler.h:257
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileViews_IsCxformChanged()
{
    return false;
}

// @f4 0x14214d9b0  Scaleform/kernel/sf_hash.h:1238
namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_Render {
struct Object;

struct Object
{
    void* m0; // +0x0
};


bool Scaleform_HashsetCachedNodeEntry_IsEmpty_Render(Object* apArg1)
{
    return ((unsigned __int64)apArg1->m0 == -2);
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_IsEmpty_Render

// @f4 0x14214d9c0  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_IsEmpty_FenceFrame {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty_FenceFrame(Object* apArg1)
{
    return (apArg1->m8 == apArg1);
}
}   // namespace ns_Scaleform_List_IsEmpty_FenceFrame

// @f4 0x14214d9d0  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_IsEmpty_FenceWrapper {
namespace Scaleform {
namespace Render {
class FenceWrapper;
}

template <class T, class S = T>
class ListNode {
public:
    ListNode* pPrev;   // +0x00
    ListNode* pNext;   // +0x08
};

// A circular list: the root node is embedded in the list object.
template <class T, class S = T>
class List {
public:
    bool IsEmpty() const;

private:
    ListNode<T, S> Root;   // +0x00
};

} // namespace Scaleform

// src: PC_PDB_2019 0x14214d9d0
template <class T, class S>
bool Scaleform::List<T, S>::IsEmpty() const
{
    return Root.pNext == (this ? (Scaleform::ListNode<T, S>*)this - 1 : 0);
}

template bool Scaleform::List<Scaleform::Render::FenceWrapper, Scaleform::Render::FenceWrapper>::IsEmpty() const;
}   // namespace ns_Scaleform_List_IsEmpty_FenceWrapper

// @f4 0x14214d9f0  Scaleform/render/d3d1x/d3d1x_sync.h:76
namespace ns_Scaleform_Render_D3D1x_FenceWrapper_IsFencePending {
namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    namespace Render
    {
        class FenceWrapper
        {
        public:
            virtual ~FenceWrapper();

            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
        };

        namespace D3D1x
        {
            class FenceWrapper : public Render::FenceWrapper
            {
            public:
                bool IsFencePending();

                Ptr<ID3D11DeviceContext> pDeviceContext;
                Ptr<ID3D11Query>         pQuery;
            };

            // The query's data is not ready (S_FALSE) while the GPU has not reached the fence.
            // src: PC_PDB_2019 0x14214d9f0
            bool FenceWrapper::IsFencePending()
            {
                return pDeviceContext->GetData(pQuery.GetPtr(), 0, 0, D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapper_IsFencePending

// @f4 0x14214da20  Scaleform/render/render_profiler.h:248
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_ProfileViews_IsFilterCachingEnabled()
{
    return true;
}

// @f4 0x14214da30  Scaleform/render/Render_HAL.h:289
namespace ns_Scaleform_Render_HAL_IsInitialized {
// src: PC_PDB_2019 0x14214da30

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    virtual bool IsInitialized() const;

private:
    __int64 unk08;          // 0x08
    unsigned int HALState;  // 0x10
};

bool HAL::IsInitialized() const
{
    return (HALState & 1) != 0;
}

}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_HAL_IsInitialized

// @f4 0x14214da40  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_Scaleform_Render_HAL_BlendStackEntry_IsMovable()
{
    return true;
}

// @f4 0x14214da50  Scaleform/kernel/sf_allocator.h:381
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ConstructorMov_IsMovable_HAL()
{
    return true;
}

// @f4 0x14214da60  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_HALNotify {
// src: PC_PDB_2019 0x14214da60

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool IsNull(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::IsNull(MovieDefRootNode const* p) const
{
    return p == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace ns_Scaleform_List_IsNull_HALNotify

// @f4 0x14214da80  Scaleform/render/d3d1x/d3d1x_sync.h:229
namespace ns_Scaleform_Render_D3D1x_RenderSync_IsPending {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

enum FenceType
{
};

class FenceFrame
{
public:
    uint8_t unknown000[0x20];
    void* unknown020;
    void* unknown028;
};

namespace D3D1x {

class FenceManager
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual uint32_t unknown0e8(void* argument, uint8_t second, uint8_t third, uint32_t fourth);
};

struct Fence
{
    uint8_t unknown000[0x20];
    FenceManager* unknown020;
    void* unknown028;
};

struct List
{
    List* unknown000;
    List* unknown008;
};

class RenderSync
{
public:
    uint8_t unknown000[0x10];
    List unknown010;
    uint8_t unknown020[0x88];
    uint64_t unknown0a8;
};

bool Scaleform_Render_D3D1x_RenderSync_IsPending(RenderSync* object, FenceType waitType, uint64_t handle, const FenceFrame& parent)
{
    if (handle == 0)
        return false;
    List* list = &object->unknown010;
    if (list->unknown008 == list)
        return false;
    if (handle == object->unknown0a8)
        return true;
    Fence* fence = (Fence*)handle;
    FenceManager* manager = fence->unknown020;
    void* argument = fence->unknown028;
    uint32_t flag = 1;
    return manager->unknown0e8(argument, 0, 0, flag) != 0;
}

}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_IsPending

// @f4 0x14214dae0  Scaleform/render/Render_HAL.h:399
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_HAL_IsPrepassRequired()
{
    return false;
}

// @f4 0x14214daf0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:444
namespace ns_Scaleform_Render_D3D1x_HAL_IsRasterModeSupported {
// src: PC_PDB_2019 0x14214daf0

namespace Scaleform
{
namespace Render
{

class HAL
{
public:
    // Raster modes the renderer distinguishes; the D3D1x backend rejects the third one.
    enum RasterModeType
    {
        RasterMode_None     = 0,
        RasterMode_Line     = 1,
        RasterMode_LineAA   = 2,
        RasterMode_Triangle = 3
    };
};

namespace D3D1x
{

class HAL : public Scaleform::Render::HAL
{
public:
    virtual bool IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType mode) const;
};

bool HAL::IsRasterModeSupported(Scaleform::Render::HAL::RasterModeType mode) const
{
    return mode != RasterMode_LineAA;
}

}   // namespace D3D1x
}   // namespace Render
}   // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_HAL_IsRasterModeSupported

// @f4 0x14214db00  Scaleform/render/Render_HAL.h:563
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_HAL_IsRasterModeSupported()
{
    return true;
}

// @f4 0x14214db10  Scaleform/render/d3d1x/d3d1x_sync.h:206
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_D3D1x_RenderSync_KickOffFences() {
}

// @f4 0x14214db20  Scaleform/render/d3d1x/D3D1x_HAL.h:195
namespace ns_Scaleform_Render_D3D1x_HAL_MapVertexFormat {
struct HAL;

struct HAL
{
    uint8_t pad0[0x358];
    unsigned char m358; // +0x358
};

void Scaleform_Render_D3D1x_ShaderManager_MapVertexFormat(void*);

void Scaleform_Render_D3D1x_HAL_MapVertexFormat(HAL* apArg1)
{
    Scaleform_Render_D3D1x_ShaderManager_MapVertexFormat(&apArg1->m358);
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_MapVertexFormat

// @f4 0x14214db30  Scaleform/render/Render_MeshCache.h:316
namespace ns_Scaleform_Render_MeshCacheItem_MoveToCacheListFront {
// src: Scaleform GFx 4.3.28, Src/Render/Render_MeshCache.h, MeshCacheItem::MoveToCacheListFront
// src: PC_PDB_2019 0x14214db30

typedef size_t UPInt;

namespace Scaleform {
namespace Render {

enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCacheListSet;

class MeshCacheItem {
public:
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    MeshCacheListSet* pCacheList;
    MeshCacheListType ListType;
    unsigned int Type;
    uint64_t unk20, unk28, unk30, unk38;
    UPInt AllocSize;
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<MeshCacheItem*>(~UPInt(0));
        pNext = reinterpret_cast<MeshCacheItem*>(~UPInt(0));
    }
    void MoveToCacheListFront(MeshCacheListType list);
};

class MeshCacheListRoot {
public:
    MeshCacheItem* RootPrev;
    MeshCacheItem* RootNext;
    UPInt Size;
    void PushFront(MeshCacheItem* p)
    {
        p->pNext = RootNext;
        p->pPrev = (MeshCacheItem*)this;
        RootNext->pPrev = p;
        RootNext = p;
    }
};

class MeshCacheListSet {
public:
    void* pCache;
    MeshCacheListRoot Slots[MCL_ItemCount];
    void PushFront(MeshCacheListType type, MeshCacheItem* p)
    {
        p->ListType = type;
        Slots[type].PushFront(p);
        Slots[type].Size += p->AllocSize;
    }
    void RemoveNode(MeshCacheItem* p)
    {
        p->RemoveNode();
        Slots[p->ListType].Size -= p->AllocSize;
    }
};

void MeshCacheItem::MoveToCacheListFront(MeshCacheListType list)
{
    pCacheList->RemoveNode(this);
    pCacheList->PushFront(list, this);
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_MeshCacheItem_MoveToCacheListFront

// @f4 0x14214dbb0  Scaleform/kernel/sf_array.h:66
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_ArrayConstPolicy_0_8_1_NeverShrinking()
{
    return true;
}

// @f4 0x14214dbc0  Scaleform/render/render_types2d.h:471
namespace ns_Scaleform_Render_Rect_int_Offset {
namespace Scaleform { namespace Render {
template <class T>
struct RectData {
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T> {
public:
    Rect& Offset(T x, T y);
};
}}

// src: PC_PDB_2019 0x14214dbc0
template <>
Scaleform::Render::Rect<int>& Scaleform::Render::Rect<int>::Offset(int x, int y) {
    this->x1 += x;
    this->x2 += x;
    this->y1 += y;
    this->y2 += y;
    return *this;
}
}   // namespace ns_Scaleform_Render_Rect_int_Offset

// @f4 0x14214dbe0  Scaleform/kernel/sf_array.h:519
namespace ns_Scaleform_ArrayBase_PopBack_BlendStackEntry {
void Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry(void* self, void* arg, uint64_t count);

struct BlendStackEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ArrayOwner {
    BlendStackEntry* data;
    uint64_t size;
};

void Scaleform_ArrayBase_PopBack_BlendStackEntry(ArrayOwner* owner, uint64_t newSize)
{
    uint64_t oldSize = owner->size;
    uint64_t removed = oldSize - newSize;

    Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry(owner, owner, removed);

    if (removed > oldSize) {
        BlendStackEntry* element = &owner->data[oldSize];
        uint64_t count = removed - oldSize;
        if (count != 0) {
            do {
                if (element != 0) {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--count != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_BlendStackEntry

// @f4 0x14214dc50  Scaleform/kernel/sf_array.h:519
namespace ns_Scaleform_ArrayBase_PopBack_RenderTargetEntry {
struct LocalContainer;

struct Container {
    void* data;
    uint64_t count;
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(LocalContainer*,LocalContainer*,uint64_t);
void Scaleform_ConstructorMov_ConstructArray_HAL(void* element, uint64_t count);

void Scaleform_ArrayBase_PopBack_RenderTargetEntry(Container* container, uint64_t newCount)
{
    uint64_t oldCount = container->count;
    uint64_t removed = oldCount - newCount;

    Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry((LocalContainer*)container, (LocalContainer*)container, removed);

    if (removed > oldCount)
    {
        uint64_t extra = removed - oldCount;
        void* element = reinterpret_cast<char*>(container->data) + oldCount * 0x310;
        Scaleform_ConstructorMov_ConstructArray_HAL(element, extra);
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_RenderTargetEntry

// @f4 0x14214e690  Scaleform/render/d3d1x/D3D1x_HAL.cpp:192
namespace ns_Scaleform_Render_D3D1x_HAL_PrepareForReset {
struct HALNotify {
    virtual void unk00();
    virtual void OnHALEvent(int mode);
    virtual void unk10() = 0;
};

struct Child {
    uint8_t unk00[0x20];
    HALNotify* first;
    HALNotify* second;
};

struct Holder {
    uint8_t unk00[0x20];
    Child* child;
};

struct HAL {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x04];
    HALNotify* listHead;
    uint8_t unk20[0x258];
    Holder** holders;
    uint64_t holderCount;
    void PrepareForReset();
};

void HAL::PrepareForReset()
{
    if (flags & 0x2000)
        return;

    if (holderCount > 0) {
        Holder* holder = holders[0];
        if (holder != 0) {
            Child* child = holder->child;
            if (child != 0) {
                if (child->first != 0) {
                    child->first->unk10();
                    child->first = 0;
                }
                if (child->second != 0) {
                    child->second->unk10();
                    child->second = 0;
                }
            }
        }
    }

    HALNotify* node = *(HALNotify**)((uint8_t*)this + 0x20);
    HALNotify** self = &listHead;
    while (node != (self ? (HALNotify*)((uint8_t*)self - 8) : 0)) {
        HALNotify* next = *(HALNotify**)((uint8_t*)node + 0x10);
        node->OnHALEvent(2);
        node = next;
    }

    flags |= 0x2000;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_PrepareForReset

// @f4 0x14214e750  Scaleform/kernel/sf_array.h:503
extern void Scaleform_Render_HAL_BlendStackEntry_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_BlendStackEntry(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + -0x20 + self[1] * 0x20;
  if (value1 != 0) {
    Scaleform_Render_HAL_BlendStackEntry_ctor((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}

// @f4 0x14214e7a0  Scaleform/kernel/sf_array.h:503
extern void Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_RenderTargetEntry(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + -0x310 + self[1] * 0x310;
  if (value1 != 0) {
    Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}

// @f4 0x14214e7f0  Scaleform/kernel/sf_array.h:242
extern void Scaleform_Render_HAL_BlendStackEntry_ctor(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_BlendStackEntry(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + -0x20 + self[1] * 0x20;
  if (value1 != 0) {
    Scaleform_Render_HAL_BlendStackEntry_ctor((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}

// @f4 0x14214e840  Scaleform/kernel/sf_array.h:242
extern void Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_RenderTargetEntry(int64_t *self,uint64_t val)
{
  int64_t value1;

  Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  value1 = *self + -0x310 + self[1] * 0x310;
  if (value1 != 0) {
    Scaleform_Render_HAL_RenderTargetEntry_ctor_D3D1x_HAL((uint64_t)(value1), (uint64_t)(val));
  }
  return;
}

// @f4 0x14214f0c0  Scaleform/render/render_buffer.h:83
namespace ns_Scaleform_Render_RenderBuffer_Release {
// src: PC_PDB_2019 0x14214f0c0

namespace Scaleform
{
namespace Render
{

class RenderBuffer
{
public:
    virtual ~RenderBuffer();
    virtual void Release();

    volatile long m_refCount;   // +0x08
};

void RenderBuffer::Release()
{
    if (_InterlockedDecrement(&m_refCount) == 0)
        delete this;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_RenderBuffer_Release

// @f4 0x14214f0e0  Scaleform/render/d3d1x/d3d1x_sync.h:267
namespace ns_Scaleform_Render_D3D1x_RenderSync_ReleaseFence {
extern "C" void Scaleform_RefCountImpl_Release(void* pFence);

struct FenceWrapper
{
    uint8_t pad0[0x8];
    volatile int refCount;
    uint8_t padc[0x4];
    void* pNext;
    void* pPrev;
};

struct RenderSync
{
    uint8_t pad0[0xb8];
    void* pDeviceContext;
    uint8_t padc0[0x8];
    FenceWrapper* pNextEndFrameFence;

    void ReleaseFence(uint64_t handle);
};

void RenderSync::ReleaseFence(uint64_t handle)
{
    if (handle != 0)
    {
        Scaleform_RefCountImpl_Release((FenceWrapper*)handle);
        if (((FenceWrapper*)handle)->refCount == 1)
        {
            ((FenceWrapper*)handle)->pNext = pNextEndFrameFence;
            ((FenceWrapper*)handle)->pPrev = &pDeviceContext;
            pNextEndFrameFence->pPrev = (FenceWrapper*)handle;
            pNextEndFrameFence = (FenceWrapper*)handle;
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_ReleaseFence

// @f4 0x14214f140  Scaleform/render/Render_Sync.h:211
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_RenderSync_ReleaseFence() {
}

// @f4 0x14214f150  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_Scaleform_Render_FenceWrapper_RemoveNode(int64_t *self)
{
  *(int64_t *)(*self + 0x18) = self[1];
  *(int64_t *)(self[1] + 0x10) = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x14214f180  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_Scaleform_Render_MeshCacheItem_RemoveNode(int64_t *self)
{
  *(int64_t *)(*self + 8) = self[1];
  *(int64_t *)self[1] = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x14214f1b0  Scaleform/render/Render_MeshCache.h:259
namespace ns_Scaleform_Render_MeshCacheListSet_RemoveNode {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct MeshCacheItem
{
    MeshCacheItem* previous;
    MeshCacheItem* next;
    uint8_t unknown010[0x08];
    int32_t slotIndex;
    uint8_t unknown01c[0x04];
    uint8_t unknown020[0x20];
    int64_t size;
};

struct MeshCacheListSet
{
    uint8_t unknown000[0x08];
    struct ListSlot
    {
        uint8_t unknown000[0x10];
        int64_t unknown010;
    } Slots[6];
};

}

}

void Scaleform_Render_MeshCacheListSet_RemoveNode(Scaleform::Render::MeshCacheListSet* object, Scaleform::Render::MeshCacheItem* p)
{
    p->previous->next = p->next;
    p->next->previous = p->previous;
    int32_t slot = p->slotIndex;
    p->previous = (Scaleform::Render::MeshCacheItem*)(intptr_t)-1;
    p->next = (Scaleform::Render::MeshCacheItem*)(intptr_t)-1;
    object->Slots[slot].unknown010 -= p->size;
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_RemoveNode

// @f4 0x14214f1f0  Scaleform/render/Render_CxForm.h:76
namespace ns_Scaleform_Render_Cxform_RequiresBlend {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

class Cxform
{
public:
    float M[2][4];
    bool RequiresBlend() const;
};

}

}

extern float real_3f800000;

bool Scaleform_Render_Cxform_RequiresBlend(const Scaleform::Render::Cxform* object)
{
    return real_3f800000 > object->M[0][3];
}
}   // namespace ns_Scaleform_Render_Cxform_RequiresBlend

// @f4 0x14214f200  Scaleform/render/Render_Primitive.h:685
namespace ns_Scaleform_Render_PrimitiveFill_RequiresBlend {
struct PrimitiveFill;

struct PrimitiveFill
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void RequiresBlend();
};

void Scaleform_Render_PrimitiveFillData_RequiresBlend(void*);

void PrimitiveFill::RequiresBlend()
{
    Scaleform_Render_PrimitiveFillData_RequiresBlend(&m10);
}
}   // namespace ns_Scaleform_Render_PrimitiveFill_RequiresBlend

// @f4 0x14214f210  Scaleform/render/Render_Primitive.h:579
namespace ns_Scaleform_Render_PrimitiveFillData_RequiresBlend {
struct Texture {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual int GetFormat();
};

struct PrimitiveFillData {
    int type;
    unsigned char unk04[3];
    unsigned char SolidColor_Channels_Alpha;
    char unk08[8];
    Texture* textures[2];

    bool RequiresBlend() const;
};

// src: PC_PDB_2019 0x14214f210
bool PrimitiveFillData::RequiresBlend() const {
    switch (type) {
    case 0:
    case 1:
        return false;
    case 2:
        return SolidColor_Channels_Alpha != 0xff;
    case 5:
    case 9:
    case 11:
        for (int i = 0; i < 2; ++i) {
            if (textures[i]) {
                switch (textures[i]->GetFormat()) {
                case 3:
                case 4:
                case 54:
                case 56:
                case 63:
                case 200:
                    break;
                default:
                    return true;
                }
            }
        }
        return false;
    default:
        return true;
    }
}
}   // namespace ns_Scaleform_Render_PrimitiveFillData_RequiresBlend

// @f4 0x14214f3d0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_BlendStackEntry {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
class BlendPrimitive;

class RenderTarget;

class HAL
{
public:
    struct BlendStackEntry
    {
        Scaleform::Ptr<Scaleform::Render::BlendPrimitive> pPrimitive;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pLayerAlpha;
        bool LayerAlphaCleared;
        bool NoLayerParent;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14214f3d0
template <>
void ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::HAL::BlendStackEntry*)Allocator::Realloc(Data, sizeof(Scaleform::Render::HAL::BlendStackEntry) * newCapacity);
        } else {
            Data = (Scaleform::Render::HAL::BlendStackEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::HAL::BlendStackEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_BlendStackEntry

// @f4 0x14214f480  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_RenderTargetEntry {
// src: PC_PDB_2019 0x14214f480 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Realloc are named by their position only)
    class MemoryHeap
    {
    public:
        virtual void slot0() = 0;
        virtual void slot1() = 0;
        virtual void slot2() = 0;
        virtual void slot3() = 0;
        virtual void slot4() = 0;
        virtual void slot5() = 0;
        virtual void slot6() = 0;
        virtual void slot7() = 0;
        virtual void slot8() = 0;
        virtual void slot9() = 0;
        virtual void slot10() = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the static allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(oldPtr, newSize); }
        static void Free(void* ptr) { Scaleform_Memory_pGlobalHeap->Free(ptr); }
    };

    // src: PDB 1.10.155 (struct template, allocation through the local heap)
    template <class T, int StatTag>
    struct AllocatorLH
    {
        static void* Alloc(const void* heapAddr, size_t size) { return Memory::AllocAutoHeap(heapAddr, size, AllocInfo(StatTag)); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Memory::Realloc(oldPtr, newSize); }
        static void Free(void* ptr) { Memory::Free(ptr); }
        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template, member Capacity)
    template <int MinCap, int Gran, bool NoShrink>
    struct ArrayConstPolicy
    {
        size_t GetMinCapacity() const { return MinCap; }
        size_t GetGranularity() const { return Gran; }
        bool NeverShrinking() const { return NoShrink; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    namespace Render
    {
        class HAL
        {
        public:
            // src: PDB 1.10.155 (struct, size 0x310; the members are not used here)
            struct RenderTargetEntry
            {
                unsigned char unknown000[0x310];
            };
        };
    }

    template <>
    void ArrayDataBase<Render::HAL::RenderTargetEntry, AllocatorLH<Render::HAL::RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, true> >::Reserve(const void* pheapAddr, size_t newCapacity)
    {
        typedef AllocatorLH<Render::HAL::RenderTargetEntry, 2> Allocator;

        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
                Data = (Render::HAL::RenderTargetEntry*)Allocator::Realloc(Data, sizeof(Render::HAL::RenderTargetEntry) * newCapacity);
            else
                Data = (Render::HAL::RenderTargetEntry*)Allocator::Alloc(pheapAddr, sizeof(Render::HAL::RenderTargetEntry) * newCapacity);
            Policy.SetCapacity(newCapacity);
        }
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_RenderTargetEntry

// @f4 0x14214f530  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_BlendStackEntry {
void Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry(void* array, void* self, uint64_t newSize);

struct BlendStackEntry {
    uint64_t pPrimitive;
    uint64_t pRenderTarget;
    uint64_t pLayerAlpha;
    uint64_t unk18;
};

struct ArrayOwner {
    BlendStackEntry* data;
    uint64_t size;
};

void Scaleform_ArrayData_Resize_BlendStackEntry(ArrayOwner* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_BlendStackEntry(array, array, newSize);

    if (newSize > oldSize) {
        BlendStackEntry* element = &array->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        if (remaining != 0) {
            do {
                if (element != 0) {
                    element->pPrimitive = 0;
                    element->pRenderTarget = 0;
                    element->pLayerAlpha = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_BlendStackEntry

// @f4 0x14214f5a0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_RenderTargetEntry {
struct Container {
    uint8_t* data;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(Container* container, Container* unused, uint64_t newCount);
void Scaleform_ConstructorMov_ConstructArray_HAL(void* element, uint64_t count);

void Scaleform_ArrayData_Resize_RenderTargetEntry(Container* container, uint64_t newSize)
{
    uint64_t oldCount = container->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry(container, container, newSize);
    if (newSize > oldCount)
        Scaleform_ConstructorMov_ConstructArray_HAL(container->data + oldCount * 0x310, newSize - oldCount);
}
}   // namespace ns_Scaleform_ArrayData_Resize_RenderTargetEntry

// @f4 0x14214f6e0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry {
namespace Scaleform {
    typedef unsigned __int64 UPInt;

    namespace Render { namespace HAL { struct RenderTargetEntry { char data[0x310]; }; } }

    template <class T, int Stat>
    struct AllocatorLH {};

    template <int MinCap, int Gran, int NoShrink>
    struct ArrayConstPolicy {
        UPInt Capacity;
        UPInt GetCapacity() const { return Capacity; }
    };

    template <class T>
    struct ConstructorMov {
        static void DestructArray(T* p, UPInt count);
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase {
        T* Data;
        UPInt Size;
        SizePolicy Policy;

        void Reserve(const void* pheapAddr, UPInt newCapacity);
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
    };

    // src: PC_PDB_2019 0x14214f6e0
    template <>
    void ArrayDataBase<Render::HAL::RenderTargetEntry, AllocatorLH<Render::HAL::RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, 1> >::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            ConstructorMov<Render::HAL::RenderTargetEntry>::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_RenderTargetEntry

// @f4 0x14214f790  Scaleform/render/d3d1x/D3D1x_HAL.cpp:223
namespace ns_Scaleform_Render_D3D1x_HAL_RestoreAfterReset {
struct HALNotify
{
    virtual void unk00();
    virtual void OnHALEvent(int code);
    uint64_t pPrev;
    HALNotify* pNext;
};

struct Result
{
    uint8_t unk00[0x20];
    void* firstValue;
    void* secondValue;
};

struct Intermediate
{
    uint8_t unk00[0x20];
    Result* result;
};

struct Holder
{
    Intermediate* unk00;
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface() = 0; virtual void AddRef() = 0; virtual void Release() = 0; virtual void GetDevice() = 0;
    virtual void GetPrivateData() = 0; virtual void SetPrivateData() = 0; virtual void SetPrivateDataInterface() = 0; virtual void VSSetConstantBuffers() = 0;
    virtual void PSSetShaderResources() = 0; virtual void PSSetShader() = 0; virtual void PSSetSamplers() = 0; virtual void VSSetShader() = 0;
    virtual void DrawIndexed() = 0; virtual void Draw() = 0; virtual void Map() = 0; virtual void Unmap() = 0;
    virtual void PSSetConstantBuffers() = 0; virtual void IASetInputLayout() = 0; virtual void IASetVertexBuffers() = 0; virtual void IASetIndexBuffer() = 0;
    virtual void DrawIndexedInstanced() = 0; virtual void DrawInstanced() = 0; virtual void GSSetConstantBuffers() = 0; virtual void GSSetShader() = 0;
    virtual void IASetPrimitiveTopology() = 0; virtual void VSSetShaderResources() = 0; virtual void VSSetSamplers() = 0; virtual void Begin() = 0;
    virtual void End() = 0; virtual void GetData() = 0; virtual void SetPredication() = 0; virtual void GSSetShaderResources() = 0;
    virtual void GSSetSamplers() = 0; virtual void OMSetRenderTargets() = 0; virtual void OMSetRenderTargetsAndUnorderedAccessViews() = 0; virtual void OMSetBlendState() = 0;
    virtual void OMSetDepthStencilState() = 0; virtual void SOSetTargets() = 0; virtual void DrawAuto() = 0; virtual void DrawIndexedInstancedIndirect() = 0;
    virtual void DrawInstancedIndirect() = 0; virtual void Dispatch() = 0; virtual void DispatchIndirect() = 0; virtual void RSSetState() = 0;
    virtual void RSSetViewports() = 0; virtual void RSSetScissorRects() = 0; virtual void CopySubresourceRegion() = 0; virtual void CopyResource() = 0;
    virtual void UpdateSubresource() = 0; virtual void CopyStructureCount() = 0; virtual void ClearRenderTargetView() = 0; virtual void ClearUnorderedAccessViewUint() = 0;
    virtual void ClearUnorderedAccessViewFloat() = 0; virtual void ClearDepthStencilView() = 0; virtual void GenerateMips() = 0; virtual void SetResourceMinLOD() = 0;
    virtual void GetResourceMinLOD() = 0; virtual void ResolveSubresource() = 0; virtual void ExecuteCommandList() = 0; virtual void HSSetShaderResources() = 0;
    virtual void HSSetShader() = 0; virtual void HSSetSamplers() = 0; virtual void HSSetConstantBuffers() = 0; virtual void DSSetShaderResources() = 0;
    virtual void DSSetShader() = 0; virtual void DSSetSamplers() = 0; virtual void DSSetConstantBuffers() = 0; virtual void CSSetShaderResources() = 0;
    virtual void CSSetUnorderedAccessViews() = 0; virtual void CSSetShader() = 0; virtual void CSSetSamplers() = 0; virtual void CSSetConstantBuffers() = 0;
    virtual void VSGetConstantBuffers() = 0; virtual void PSGetShaderResources() = 0; virtual void PSGetShader() = 0; virtual void PSGetSamplers() = 0;
    virtual void VSGetShader() = 0; virtual void PSGetConstantBuffers() = 0; virtual void IAGetInputLayout() = 0; virtual void IAGetVertexBuffers() = 0;
    virtual void IAGetIndexBuffer() = 0; virtual void GSGetConstantBuffers() = 0; virtual void GSGetShader() = 0; virtual void IAGetPrimitiveTopology() = 0;
    virtual void VSGetShaderResources() = 0; virtual void VSGetSamplers() = 0; virtual void GetPredication() = 0; virtual void GSGetShaderResources() = 0;
    virtual void GSGetSamplers() = 0;
    virtual void OMGetRenderTargets(int code, void** first, void** second) = 0;
};

struct HAL
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool unk20() = 0;
    uint64_t unk08Data;
    uint32_t flags;
    uint32_t unk14;
    uint64_t marker;
    HALNotify* head;
    uint8_t SetPrivateData[0x250];
    Holder* holder;
    uint64_t count;
    uint8_t GSGetConstantBuffers[0x38408];
    ID3D11DeviceContext* manager;
    bool RestoreAfterReset();
};

static inline HALNotify* End(uint64_t* marker)
{
    return marker ? reinterpret_cast<HALNotify*>(marker - 1) : 0;
}

bool HAL::RestoreAfterReset()
{
    if (!unk20())
        return false;

    if (flags & 0x2000)
    {
        if (count > 0)
        {
            ID3D11DeviceContext* manager = this->manager;
            Holder* holder = this->holder;
            void* rtView;
            void* dsView;
            manager->OMGetRenderTargets(1, &rtView, &dsView);

            Intermediate* intermediate = holder->unk00;
            if (intermediate && rtView)
            {
                Result* result = intermediate->result;
                result->firstValue = rtView;
                if (dsView)
                    result->secondValue = dsView;
            }
        }

        HALNotify* node = head;
        while (node != End(&marker))
        {
            HALNotify* next = node->pNext;
            node->OnHALEvent(3);
            node = next;
        }

        flags &= ~0x2000u;
    }

    return true;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_RestoreAfterReset

// @f4 0x14214f860  Scaleform/render/render_profiler.h:89
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileModifier_SetBatch_ComplexMesh() {
}

// @f4 0x14214f870  Scaleform/render/render_profiler.h:88
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileModifier_SetBatch_Primitive() {
}

// @f4 0x14214f880  Scaleform/render/render_profiler.h:261
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileViews_SetBatch_ComplexMesh() {
}

// @f4 0x14214f890  Scaleform/render/render_profiler.h:260
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileViews_SetBatch_Primitive() {
}

// @f4 0x14214f8a0  Scaleform/render/render_shader.h:1265
namespace ns_Scaleform_Render_StaticShaderManager_SetBlendFill {
extern unsigned char Scaleform_Render_StaticShaderManager_warned;
namespace Scaleform {
namespace Render {
enum BlendMode { BlendLayer=2, BlendLighten=5, BlendDarken, BlendDifference, BlendOverlay=13, BlendHardLight };
template<class T> class Matrix2x4 { public: T M[2][4]; };
class Texture;
struct VertexFormat;
struct ImageFillMode {
  unsigned char Fill;
  explicit ImageFillMode(unsigned char mode) : Fill(mode) {}
  ImageFillMode(const ImageFillMode &other) : Fill(other.Fill) {}
};
namespace D3D1x {
struct ShaderDesc { enum ShaderType { DefaultShader=0x20000 }; };
struct VertexShaderDesc;
struct Uniform;
struct ShaderPair {
  const void *pVS, *pVDesc, *pFS, *pFDesc;
  const VertexFormat *pVFormat;
};
class Texture;
}
template<class U, class S> class ShaderInterfaceBase {
public:
  float UniformData[1088];
  bool UniformSet[25];
  Texture *Textures[4];
  bool PrimitiveOpen;
  void BeginPrimitive() {
    if (!PrimitiveOpen) {
      PrimitiveOpen=true;
      memset(UniformSet,0,sizeof(UniformSet));
      memset(Textures,0,sizeof(Textures));
    }
  }
  void SetUniform(const S&, unsigned, const float *, unsigned, unsigned, unsigned);
};
namespace D3D1x {
class ShaderInterface : public ShaderInterfaceBase<Uniform,ShaderPair> {
public:
  void *pHal;
  ShaderPair CurShaders;
  bool SetStaticShader(ShaderDesc::ShaderType, const VertexFormat *);
  void SetTexture(ShaderPair, unsigned, Render::Texture *, ImageFillMode, unsigned);
  void Finish(unsigned);
};
}
template<class S, class V, class U, class I, class T> class StaticShaderManager {
public:
  void SetBlendFill(BlendMode mode, const Matrix2x4<float>& mvp, Texture **ptextures, const Matrix2x4<float>* texgen, const VertexFormat *pvf, I *psi);
};
template<class S, class V, class U, class I, class T>
// src: PC_PDB_2019 0x14214f8a0
void StaticShaderManager<S,V,U,I,T>::SetBlendFill(BlendMode mode, const Matrix2x4<float>& mvp, Texture **ptextures, const Matrix2x4<float>* texgen, const VertexFormat *pvf, I *psi) {
  int shader=S::DefaultShader;
  switch(mode) {
  case BlendLayer: shader=0x160001; break;
  case BlendLighten: shader=0x160000; break;
  case BlendDarken: shader=0x160010; break;
  case BlendDifference: shader=0x160002; break;
  case BlendOverlay: shader=0x160008; break;
  case BlendHardLight: shader=0x160004; break;
  default: if (!Scaleform_Render_StaticShaderManager_warned) Scaleform_Render_StaticShaderManager_warned=1; break;
  }
  psi->SetStaticShader(static_cast<typename S::ShaderType>(shader),pvf);
  psi->BeginPrimitive();
  const D3D1x::ShaderPair &shaders=psi->CurShaders;
  psi->SetUniform(shaders,12,mvp.M[0],8,0,0);
  psi->SetUniform(shaders,20,texgen[0].M[0],8,0,0);
  psi->SetTexture(shaders,17,ptextures[0],ImageFillMode(1),0);
  if (ptextures[1]) {
    psi->SetUniform(shaders,20,texgen[1].M[0],8,2,0);
    psi->SetTexture(shaders,7,ptextures[1],ImageFillMode(1),0);
  }
  if (ptextures[2]) {
    psi->SetUniform(shaders,20,texgen[2].M[0],8,2,0);
    psi->SetTexture(shaders,0,ptextures[2],ImageFillMode(1),0);
  }
  psi->Finish(1);
}
template class StaticShaderManager<D3D1x::ShaderDesc,D3D1x::VertexShaderDesc,D3D1x::Uniform,D3D1x::ShaderInterface,D3D1x::Texture>;
}
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetBlendFill

// @f4 0x14214fb90  Scaleform/render/render_shader.h:218
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetColor {
// Scaleform::Render::ShaderInterfaceBase<D3D1x::Uniform,D3D1x::ShaderPair>::SetColor
// src: PC_PDB_2019 0x14214fb90
namespace Scaleform {
namespace Render {

class Color
{
public:
    unsigned char Blue, Green, Red, Alpha;
    Color(const Color& c) : Blue(c.Blue), Green(c.Green), Red(c.Red), Alpha(c.Alpha) {}
    unsigned char GetRed() const { return Red; }
    unsigned char GetGreen() const { return Green; }
    unsigned char GetBlue() const { return Blue; }
    unsigned char GetAlpha() const { return Alpha; }
    void GetRGBAFloat(float* r, float* g, float* b, float* a) const
    {
        const float scale = 1.0f / 255.0f;
        *r = GetRed() * scale;
        *g = GetGreen() * scale;
        *b = GetBlue() * scale;
        *a = GetAlpha() * scale;
    }
};

namespace D3D1x { struct Uniform; struct ShaderPair; }

struct ShaderInterface
{
    void Scaleform_Render_ShaderInterfaceBase_SetUniform(const D3D1x::ShaderPair& sd, unsigned int var, const float* v, unsigned int n, unsigned int index, unsigned int batch); // SetUniform
    void Scaleform_Render_ShaderInterfaceBase_SetColor(const D3D1x::ShaderPair& sd, unsigned int var, Color c, unsigned int index, unsigned int batch);
};

void ShaderInterface::Scaleform_Render_ShaderInterfaceBase_SetColor(const D3D1x::ShaderPair& sd, unsigned int var, Color c, unsigned int index, unsigned int batch)
{
    float rgba[4];
    c.GetRGBAFloat(&rgba[0], &rgba[1], &rgba[2], &rgba[3]);
    Scaleform_Render_ShaderInterfaceBase_SetUniform(sd, var, rgba, 4, index, batch);
}

}
}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetColor

// @f4 0x14214fc20  Scaleform/render/render_shader.h:252
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetCxform {
struct Cxform;

struct Cxform
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_Render_ShaderInterfaceBase_SetUniform(void*, void*, int, void*, int, int, int);

void Scaleform_Render_ShaderInterfaceBase_SetCxform(void* apArg1, void* sd, Cxform* cx, int index, int batch)
{
    Scaleform_Render_ShaderInterfaceBase_SetUniform(apArg1, sd, 5, cx, 4, index, batch);
    Scaleform_Render_ShaderInterfaceBase_SetUniform(apArg1, sd, 4, &cx->m10, 4, index, batch);
}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetCxform

// @f4 0x14214fcb0  Scaleform/render/d3d1x/d3d1x_sync.h:118
namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_SetDevice {
struct ID3D11Device;
struct FenceWrapperList;
struct IUnknown;
struct ID3D11DeviceContext;
struct Object5;

struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef(ID3D11Device*, void*);
};

struct FenceWrapperList
{
    virtual void unk0();
    virtual void unk8();
    virtual void unk10();
    uint8_t pad8[0x18];
    union {
        struct {
            IUnknown* m20;
            Object5* m28;
        };
        void* slots[2];
    };
    void SetDevice(ID3D11Device* apArg2, ID3D11DeviceContext* apArg3);
};

struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface();
    virtual void AddRef();
};

struct Object5
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};


void FenceWrapperList::SetDevice(ID3D11Device* pdevice, ID3D11DeviceContext* pdeviceCtx)
{
    if (pdevice != 0)
    {
        pdevice->AddRef(pdevice, pdeviceCtx);
    }
    if (m20 != 0)
    {
        m20->Release();
    }
    m20 = (IUnknown*)pdevice;
    if (pdeviceCtx != 0)
    {
        pdeviceCtx->AddRef();
    }
    if (m28 != 0)
    {
        m28->Release();
    }
    slots[1] = pdeviceCtx;
    if (m20 != 0 && pdeviceCtx != 0)
    {
        unk8();
        return;
    }
    unk10();
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_SetDevice

// @f4 0x14214fd50  Scaleform/render/d3d1x/d3d1x_sync.h:144
namespace ns_Scaleform_Render_D3D1x_RenderSync_SetDevice {
namespace Scaleform {
namespace Render {
class RenderSync {
protected:
    void ReleaseOutstandingFrames();

private:
    unsigned char FrameState[0xb0];
};

namespace D3D1x {
class FenceWrapperList {
public:
    void SetDevice(ID3D11Device* device, ID3D11DeviceContext* context);
};

template <class T> class DevicePtr {
public:
    DevicePtr& operator=(T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }

private:
    T* pObject;
};

class RenderSync : public Render::RenderSync {
public:
    bool SetDevice(ID3D11Device* device, ID3D11DeviceContext* context);

private:
    DevicePtr<ID3D11Device> pDevice;
    DevicePtr<ID3D11DeviceContext> pDeviceContext;
    FenceWrapperList Fences;
};

// src: PC_PDB_2019 0x14214fd50
bool RenderSync::SetDevice(ID3D11Device* pdevice, ID3D11DeviceContext* pdeviceCtx)
{
    if (pdevice && pdeviceCtx) {
        D3D11_QUERY_DESC desc = {};
        desc.Query = D3D11_QUERY_EVENT;
        ID3D11Query* pquery = nullptr;
        const HRESULT result = pdevice->CreateQuery(&desc, &pquery);
        if (pquery) {
            pquery->Release();
            pDevice = pdevice;
            pDeviceContext = pdeviceCtx;
        }
        if (FAILED(result))
            return false;
    } else {
        pDevice = nullptr;
        pDeviceContext = nullptr;
        ReleaseOutstandingFrames();
    }
    Fences.SetDevice(pdevice, pdeviceCtx);
    return true;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_SetDevice

// @f4 0x14214fe70  Scaleform/render/Render_HAL.h:400
namespace ns_Scaleform_Render_HAL_SetDisplayPass {
struct HAL
{
    char pad[20];
    int f;
    void Scaleform_Render_HAL_SetDisplayPass(int v);
};

void HAL::Scaleform_Render_HAL_SetDisplayPass(int pass)
{
    f = pass;
}
}   // namespace ns_Scaleform_Render_HAL_SetDisplayPass

// @f4 0x14214fe80  Scaleform/render/render_profiler.h:247
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileViews_SetDrawMode() {
}

// @f4 0x14214fe90  Scaleform/render/render_shader.h:1204
namespace ns_Scaleform_Render_StaticShaderManager_SetDrawableCompare {
// ---------------------------------------------------------------------------
// Scaleform render types the target touches. These stand in for the Scaleform
// headers that are not part of the shared set.
// ---------------------------------------------------------------------------

namespace Scaleform
{
namespace Render
{

class Texture;
struct VertexFormat;

template <class T>
class Size
{
public:
    Size() { }
    Size(T width, T height) : Width(width), Height(height) { }
    Size(const Size& src) : Width(src.Width), Height(src.Height) { }

    T Width;
    T Height;
};

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

// The SIMD build gives the matrix rows 16-byte alignment.
template <>
class __declspec(align(16)) Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    enum NoInitType { NoInit };

    Matrix2x4() { SetIdentity(); }
    Matrix2x4(NoInitType) { }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        SetMatrix(v0, v1, v2, v3, v4, v5, v6, v7);
    }

    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
    {
        M[0][0] = v0;
        M[0][1] = v1;
        M[0][2] = v2;
        M[0][3] = v3;
        M[1][0] = v4;
        M[1][1] = v5;
        M[1][2] = v6;
        M[1][3] = v7;
    }

    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }

    // Concatenate m and the current matrix: m happens first, then the original.
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4<T> t = *this;
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    friend const Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
    {
        return Matrix2x4<T>(m1).Prepend(m2);
    }

    static Matrix2x4 Translation(T dx, T dy)
    {
        return Matrix2x4<T>(1.0, 0.0, 0.0, dx,
                            0.0, 1.0, 0.0, dy);
    }

    static Matrix2x4 Scaling(T sx, T sy)
    {
        return Matrix2x4<T>(sx,  0.0, 0.0, 0.0,
                            0.0, sy,  0.0, 0.0);
    }
};

typedef Matrix2x4<float> Matrix2F;

namespace D3D1x
{

struct ShaderDesc
{
    enum ShaderType
    {
        ST_DrawableCompare = 1179648,
    };
};

struct VertexShaderDesc
{
};

struct Uniform
{
};

class ShaderPair;
class Texture;
class ShaderInterface;

} // namespace D3D1x

// Common base of the platform shader interfaces: the uniform shadow block, the
// "uniform was set" flags, the bound textures and the open-primitive flag.
template <class UniformT, class ShaderPairT>
class ShaderInterfaceBase
{
protected:
    // Stand-in for the uniform shadow block that precedes the tracked state.
    char      pad_UniformData[0x1100];
    bool      UniformSet[25];
    Texture*  Textures[4];
    bool      PrimitiveOpen;

public:
    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;
        PrimitiveOpen = true;
        memset(UniformSet, 0, sizeof(UniformSet));
        memset(Textures, 0, sizeof(Textures));
    }
};

template <class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
class StaticShaderManager
{
public:
    bool SetDrawableCompare(Texture** tex, const Matrix2F* texgen, const Size<int> texsize,
                            const VertexFormat* pvf, ShaderInterfaceT* psi, unsigned flags = 0);

    bool DrawableFinish(unsigned srcCount, Texture** tex, const Matrix2F* texgen, const Size<int> texsize,
                        const Matrix2F& mvpOriginal, ShaderInterfaceT* psi, unsigned flags = 0);
};

namespace D3D1x
{

class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
{
public:
    bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
};

} // namespace D3D1x

// src: PC_PDB_2019 0x14214fe90
// Selects the drawable-compare shader, opens the primitive, builds the matrix
// that maps the unit quad over the whole viewport and finishes the drawable.
template <class ShaderDescT, class VertexShaderDescT, class UniformT, class ShaderInterfaceT, class TextureT>
bool StaticShaderManager<ShaderDescT, VertexShaderDescT, UniformT, ShaderInterfaceT, TextureT>::SetDrawableCompare(
    Texture** tex, const Matrix2F* texgen, const Size<int> texsize, const VertexFormat* pvf,
    ShaderInterfaceT* psi, unsigned flags)
{
    if (!psi->SetStaticShader(ShaderDescT::ST_DrawableCompare, pvf))
        return false;
    psi->BeginPrimitive();

    // Make the mvp cover the entire viewport.
    Matrix2F mvp = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
    return DrawableFinish(2, tex, texgen, texsize, mvp, psi, flags);
}

template bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform,
                                   D3D1x::ShaderInterface, D3D1x::Texture>::SetDrawableCompare(
    Texture** tex, const Matrix2F* texgen, const Size<int> texsize, const VertexFormat* pvf,
    D3D1x::ShaderInterface* psi, unsigned flags);

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetDrawableCompare

// @f4 0x142150040  Scaleform/render/render_shader.h:1148
struct F4Size
{
    int Width;
    int Height;
};

struct F4ShaderInterface
{
    char reserved[0x1100];
    bool uniformSet[25];
    void* textures[4];
    bool primitiveOpen;
};

extern "C"
{
    bool Scaleform_Render_D3D1x_ShaderInterface_SetStaticShader(void* psi, int shaderType, const void* pvf);
    bool Scaleform_Render_StaticShaderManager_DrawableFinish(void* self, int numTextures, void** tex, const void* texgen,
                       const F4Size* size, const void* mvp, F4ShaderInterface* psi,
                       unsigned int flags);

    bool Scaleform_Render_StaticShaderManager_SetDrawableCopyPixelsFill(void* self, void** tex, const void* texgen, const F4Size* texsize,
                       const void* mvp, bool mergeAlpha, bool destAlpha,
                       const void* pvf, F4ShaderInterface* psi, unsigned int flags)
    {
        int shaderType = 0xe0000;
        if (tex[2] != nullptr)
            shaderType = 0xe0080;

        if (!destAlpha)
            shaderType += 0x20;
        else if (mergeAlpha)
            shaderType += 0x40;

        if (!Scaleform_Render_D3D1x_ShaderInterface_SetStaticShader(psi, shaderType, pvf))
            return false;

        if (!psi->primitiveOpen)
        {
            psi->primitiveOpen = true;
            memset(psi->uniformSet, 0, sizeof(psi->uniformSet));
            memset(psi->textures, 0, sizeof(psi->textures));
        }

        F4Size size;
        size.Width = texsize->Width;
        size.Height = texsize->Height;
        return Scaleform_Render_StaticShaderManager_DrawableFinish(self, 2 + (tex[2] != nullptr), tex, texgen, &size, mvp, psi, flags);
    }
}

// @f4 0x142150160  Scaleform/render/render_shader.h:1189
namespace ns_Scaleform_Render_StaticShaderManager_SetDrawableCxform {
// src: PC_PDB_2019 0x142150160 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size<T>& sz) { Width = sz.Width; Height = sz.Height; }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class Matrix2x4Data
        {
        public:
            static const unsigned Rows = 2;
            T M[Rows][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            static const unsigned Rows = 2;
            __declspec(align(16)) float M[Rows][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;
            Matrix2x4() {}
            Matrix2x4(T m00, T m01, T m02, T m03, T m10, T m11, T m12, T m13)
            {
                M[0][0] = m00; M[0][1] = m01; M[0][2] = m02; M[0][3] = m03;
                M[1][0] = m10; M[1][1] = m11; M[1][2] = m12; M[1][3] = m13;
            }
            Matrix2x4(const Matrix2x4& src) { *this = src; }

            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            T& Tx() { return M[0][3]; }
            T& Ty() { return M[1][3]; }

            static Matrix2x4 Translation(T dx, T dy) { return Matrix2x4(1, 0, 0, dx, 0, 1, 0, dy); }
            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, 0, sy, 0, 0); }

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m1).Prepend(m2);
            }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t = *this;
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            Matrix2x4& PrependScaling(T sx, T sy) { return Prepend(Scaling(sx, sy)); }
            Matrix2x4& PrependTranslation(T dx, T dy)
            {
                M[0][3] += M[0][0] * dx + M[0][1] * dy;
                M[1][3] += M[1][0] * dx + M[1][1] * dy;
                return *this;
            }
        };

        // src: PDB 1.10.155 (class and struct stand-ins: only named)
        class Cxform;
        class Texture;
        struct VertexFormat;

        // src: PDB 1.10.155 (enums of the image fill mode, written after the Scaleform GFx 4.3 source)
        enum WrapMode
        {
            Wrap_Repeat = 0x00,
            Wrap_Clamp = 0x01
        };
        enum SampleMode
        {
            Sample_Point = 0x00,
            Sample_Linear = 0x02
        };

        // src: PDB 1.10.155 (struct ImageFillMode)
        struct ImageFillMode
        {
            unsigned char Fill;
            ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((unsigned char)(wrap | sample)) {}
            ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) {}
        };

        namespace D3D1x
        {
            struct Uniform;
            class Texture;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (struct, the shader type values used here)
            struct ShaderDesc
            {
                enum ShaderType
                {
                    ST_TexTGCxform = 0x11
                };
            };

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct BatchVar)
            struct BatchVar
            {
                signed char Array;
                signed char Offset;
                unsigned char Size;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform tables are used here)
            struct VertexShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
                unsigned char unknown030[0x88];
            };
            struct FragShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (uniform slot numbers, the ones used here)
        namespace Uniforms
        {
            enum
            {
                SU_mvp = 0xc,
                SU_tex = 0x13,
                SU_texgen = 0x14
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform and texture bookkeeping)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            void SetCxform(const ShaderPairT& pso, const Cxform& cx, unsigned bind = 0, unsigned flags = 0);

            void BeginPrimitive()
            {
                if (PrimitiveOpen)
                    return;
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }

            // src: PC_PDB_2019 0x142151fa0 (function name, parameter names)
            // @f4-second-body 0x142151fa0
            void SetUniform0(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pVDesc->Uniforms[var].ShadowOffset + sd.pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                if (sd.pFDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pFDesc->Uniforms[var].ShadowOffset + sd.pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                UniformSet[var] = 1;
            }

            // src: PC_PDB_2019 0x142152070 (function name, parameter names)
            // @f4-second-body 0x142152070
            void SetUniform(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pVDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pVDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pVDesc->Uniforms[arrayVar].BatchSize + sd.pVDesc->BatchUniforms[var].Offset + index);
                }
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pFDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pFDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pFDesc->Uniforms[arrayVar].BatchSize + sd.pFDesc->BatchUniforms[var].Offset + index);
                }
                else
                    SetUniform0(sd, var, v, n, index, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m, unsigned index = 0, unsigned batch = 0)
            {
                const float* rows = &m.M[0][0];
                SetUniform(sd, var, rows, 8, index * 2, batch);
            }

            const ShaderPairT& GetCurrentShaders() const { return CurShaders; }

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
            unsigned char unknown141[0xf];
            ShaderPairT CurShaders;             // +0x1150
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                void SetTexture(ShaderPair pso, unsigned stage, Render::Texture* ptexture, Render::ImageFillMode fm, unsigned index = 0);
                void Finish(unsigned meshCount);
                bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
            };
        }

        // src: PDB 1.10.155 (class template; only the drawable finish entry is written here)
        template <class SDesc, class VSDesc, class UDesc, class SI, class Tex>
        class StaticShaderManager
        {
        public:
            enum DrawableImageFlags
            {
                CPF_HalfPixelOffset = 0x1,
                CPF_InvertedViewport = 0x2
            };

            bool SetDrawableCxform(Render::Texture** tex, const Matrix2x4<float>* texgen, const Size<int>& texsize,
                                   const Cxform* cx, const VertexFormat* pvf, SI* psi, unsigned flags);

            bool DrawableFinish(unsigned srcCount, Render::Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                const Matrix2x4<float>& mvpOriginal, SI* psi, unsigned flags);
        };

        // src: PC_PDB_2019 0x14214bce0 (function name, parameter names)
        // @f4-second-body 0x14214bce0
        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::DrawableFinish(unsigned srcCount, Render::Texture** tex,
                                                                 const Matrix2x4<float>* texgen, Size<int> texsize,
                                                                 const Matrix2x4<float>& mvpOriginal,
                                                                 D3D1x::ShaderInterface* psi, unsigned flags)
        {
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            Matrix2x4<float> mvp = mvpOriginal;

            if (flags & CPF_InvertedViewport)
            {
                mvp.PrependTranslation(0.0f, 1.0f);
                mvp.PrependScaling(1.0f, -1.0f);
            }
            if (flags & CPF_HalfPixelOffset)
            {
                mvp.Tx() -= 1.0f / texsize.Width;
                mvp.Ty() += 1.0f / texsize.Height;
            }

            psi->SetMatrix(pso, Uniforms::SU_mvp, mvp);

            for (unsigned i = 0; i < srcCount; ++i)
            {
                psi->SetTexture(pso, Uniforms::SU_tex, tex[i], ImageFillMode(Wrap_Clamp, Sample_Point), i);
                psi->SetMatrix(pso, Uniforms::SU_texgen, texgen[i], i);
            }
            psi->Finish(1);
            return true;
        }

        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::SetDrawableCxform(Render::Texture** tex, const Matrix2x4<float>* texgen,
                                                                    const Size<int>& texsize, const Cxform* cx,
                                                                    const VertexFormat* pvf, D3D1x::ShaderInterface* psi,
                                                                    unsigned flags)
        {
            if (!psi->SetStaticShader(D3D1x::ShaderDesc::ST_TexTGCxform, pvf))
                return false;
            psi->BeginPrimitive();
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            psi->SetCxform(pso, *cx);

            Matrix2x4<float> mvp = Matrix2x4<float>::Scaling(2, -2) * Matrix2x4<float>::Translation(-0.5f, -0.5f);
            return DrawableFinish(1, tex, texgen, texsize, mvp, psi, flags);
        }
    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetDrawableCxform

// @f4 0x142150330  Scaleform/render/render_shader.h:1171
namespace ns_Scaleform_Render_StaticShaderManager_SetDrawableMergeFill {
// src: PC_PDB_2019 0x142150330 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size<T>& sz) { Width = sz.Width; Height = sz.Height; }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class Matrix2x4Data
        {
        public:
            static const unsigned Rows = 2;
            T M[Rows][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            static const unsigned Rows = 2;
            __declspec(align(16)) float M[Rows][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;
            Matrix2x4() {}
            Matrix2x4(T m00, T m01, T m02, T m03, T m10, T m11, T m12, T m13)
            {
                M[0][0] = m00; M[0][1] = m01; M[0][2] = m02; M[0][3] = m03;
                M[1][0] = m10; M[1][1] = m11; M[1][2] = m12; M[1][3] = m13;
            }
            Matrix2x4(const Matrix2x4& src) { *this = src; }

            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            T& Tx() { return M[0][3]; }
            T& Ty() { return M[1][3]; }

            static Matrix2x4 Translation(T dx, T dy) { return Matrix2x4(1, 0, 0, dx, 0, 1, 0, dy); }
            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, 0, sy, 0, 0); }

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m1).Prepend(m2);
            }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t = *this;
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            Matrix2x4& PrependScaling(T sx, T sy) { return Prepend(Scaling(sx, sy)); }
            Matrix2x4& PrependTranslation(T dx, T dy)
            {
                M[0][3] += M[0][0] * dx + M[0][1] * dy;
                M[1][3] += M[1][0] * dx + M[1][1] * dy;
                return *this;
            }
        };

        // src: PDB 1.10.155 (class template Matrix4x4; written after the Scaleform GFx 4.3 source: four rows of four, 16-byte aligned for floats)
        template <class T>
        class Matrix4x4
        {
        public:
            __declspec(align(16)) T M[4][4];
        };

        // src: PDB 1.10.155 (class and struct stand-ins: only named)
        class Texture;
        struct VertexFormat;

        // src: PDB 1.10.155 (enums of the image fill mode, written after the Scaleform GFx 4.3 source)
        enum WrapMode
        {
            Wrap_Repeat = 0x00,
            Wrap_Clamp = 0x01
        };
        enum SampleMode
        {
            Sample_Point = 0x00,
            Sample_Linear = 0x02
        };

        // src: PDB 1.10.155 (struct ImageFillMode)
        struct ImageFillMode
        {
            unsigned char Fill;
            ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((unsigned char)(wrap | sample)) {}
            ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) {}
        };

        namespace D3D1x
        {
            struct Uniform;
            class Texture;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (struct, the shader type values used here)
            struct ShaderDesc
            {
                enum ShaderType
                {
                    ST_DrawableMerge = 0x100000
                };
            };

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct BatchVar)
            struct BatchVar
            {
                signed char Array;
                signed char Offset;
                unsigned char Size;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform tables are used here)
            struct VertexShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
                unsigned char unknown030[0x88];
            };
            struct FragShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (uniform slot numbers, the ones used here)
        namespace Uniforms
        {
            enum
            {
                SU_mvp = 0xc,
                SU_tex = 0x13,
                SU_texgen = 0x14
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform and texture bookkeeping)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            void BeginPrimitive()
            {
                if (PrimitiveOpen)
                    return;
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }

            // src: PC_PDB_2019 0x142151fa0 (function name, parameter names)
            // @f4-second-body 0x142151fa0
            void SetUniform0(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pVDesc->Uniforms[var].ShadowOffset + sd.pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                if (sd.pFDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pFDesc->Uniforms[var].ShadowOffset + sd.pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                UniformSet[var] = 1;
            }

            // src: PC_PDB_2019 0x142152070 (function name, parameter names)
            // @f4-second-body 0x142152070
            void SetUniform(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pVDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pVDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pVDesc->Uniforms[arrayVar].BatchSize + sd.pVDesc->BatchUniforms[var].Offset + index);
                }
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pFDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pFDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pFDesc->Uniforms[arrayVar].BatchSize + sd.pFDesc->BatchUniforms[var].Offset + index);
                }
                else
                    SetUniform0(sd, var, v, n, index, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m, unsigned index = 0, unsigned batch = 0)
            {
                const float* rows = &m.M[0][0];
                SetUniform(sd, var, rows, 8, index * 2, batch);
            }

            const ShaderPairT& GetCurrentShaders() const { return CurShaders; }

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
            unsigned char unknown141[0xf];
            ShaderPairT CurShaders;             // +0x1150
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                void SetTexture(ShaderPair pso, unsigned stage, Render::Texture* ptexture, Render::ImageFillMode fm, unsigned index = 0);
                void Finish(unsigned meshCount);
                bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
            };
        }

        // src: PDB 1.10.155 (class template; only the drawable finish entry is written here)
        template <class SDesc, class VSDesc, class UDesc, class SI, class Tex>
        class StaticShaderManager
        {
        public:
            enum DrawableImageFlags
            {
                CPF_HalfPixelOffset = 0x1,
                CPF_InvertedViewport = 0x2
            };

            bool SetDrawableMergeFill(Render::Texture** tex, const Matrix2x4<float>* texgen, const Size<int>& texsize,
                                      const Matrix4x4<float>* cxmul, const VertexFormat* pvf, SI* psi, unsigned flags);

            bool DrawableFinish(unsigned srcCount, Render::Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                const Matrix2x4<float>& mvpOriginal, SI* psi, unsigned flags);
        };

        // src: PC_PDB_2019 0x14214bce0 (function name, parameter names)
        // @f4-second-body 0x14214bce0
        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::DrawableFinish(unsigned srcCount, Render::Texture** tex,
                                                                 const Matrix2x4<float>* texgen, Size<int> texsize,
                                                                 const Matrix2x4<float>& mvpOriginal,
                                                                 D3D1x::ShaderInterface* psi, unsigned flags)
        {
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            Matrix2x4<float> mvp = mvpOriginal;

            if (flags & CPF_InvertedViewport)
            {
                mvp.PrependTranslation(0.0f, 1.0f);
                mvp.PrependScaling(1.0f, -1.0f);
            }
            if (flags & CPF_HalfPixelOffset)
            {
                mvp.Tx() -= 1.0f / texsize.Width;
                mvp.Ty() += 1.0f / texsize.Height;
            }

            psi->SetMatrix(pso, Uniforms::SU_mvp, mvp);

            for (unsigned i = 0; i < srcCount; ++i)
            {
                psi->SetTexture(pso, Uniforms::SU_tex, tex[i], ImageFillMode(Wrap_Clamp, Sample_Point), i);
                psi->SetMatrix(pso, Uniforms::SU_texgen, texgen[i], i);
            }
            psi->Finish(1);
            return true;
        }

        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::SetDrawableMergeFill(Render::Texture** tex, const Matrix2x4<float>* texgen,
                                                                       const Size<int>& texsize, const Matrix4x4<float>* cxmul,
                                                                       const VertexFormat* pvf, D3D1x::ShaderInterface* psi,
                                                                       unsigned flags)
        {
            if (!psi->SetStaticShader(D3D1x::ShaderDesc::ST_DrawableMerge, pvf))
                return false;
            psi->BeginPrimitive();
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            psi->SetUniform(pso, 5, &cxmul[0].M[0][0], 16);
            psi->SetUniform(pso, 6, &cxmul[1].M[0][0], 16);

            Matrix2x4<float> mvp = Matrix2x4<float>::Scaling(2, -2) * Matrix2x4<float>::Translation(-0.5f, -0.5f);
            return DrawableFinish(2, tex, texgen, texsize, mvp, psi, flags);
        }
    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetDrawableMergeFill

// @f4 0x142150550  Scaleform/render/render_shader.h:1217
namespace ns_Scaleform_Render_StaticShaderManager_SetDrawablePaletteMap {
namespace Scaleform
{
namespace Render
{
    class Texture;
    struct VertexFormat;

    template <class T>
    class Matrix2x4;

    template <class T>
    class Size
    {
    public:
        T Width;
        T Height;

        Size(const Size<T>& size) : Width(size.Width), Height(size.Height) {}
    };

    enum WrapMode
    {
        Wrap_Repeat = 0,
        Wrap_Clamp = 1
    };

    enum SampleMode
    {
        Sample_Point = 0,
        Sample_Linear = 2
    };

    struct ImageFillMode
    {
        unsigned char Fill;

        ImageFillMode(WrapMode wrap, SampleMode sample) : Fill(static_cast<unsigned char>(wrap | sample)) {}
        ImageFillMode(const ImageFillMode& mode) : Fill(mode.Fill) {}
    };

    // Uniform values and texture bindings collected for the primitive being drawn.
    template <class Uniforms, class Shader>
    class ShaderInterfaceBase
    {
    public:
        float UniformData[0x440];
        bool UniformSet[25];
        Texture* Textures[4];
        bool PrimitiveOpen;

        void BeginPrimitive()
        {
            if (!PrimitiveOpen)
            {
                PrimitiveOpen = true;
                memset(UniformSet, 0, sizeof(UniformSet));
                memset(Textures, 0, sizeof(Textures));
            }
        }
    };

    namespace D3D1x
    {
        class HAL;
        class Texture;
        struct VertexShaderDesc;
        struct FragShaderDesc;
        struct VertexShader;
        struct FragShader;

        struct ShaderDesc
        {
            enum ShaderType
            {
                ST_DrawablePaletteMap = 0x140000
            };
        };

        struct Uniform
        {
            enum UniformType
            {
                SU_srctex = 0x11
            };
        };

        struct ShaderPair
        {
            const VertexShader* pVS;
            const VertexShaderDesc* pVDesc;
            const FragShader* pFS;
            const FragShaderDesc* pFDesc;
            const VertexFormat* pVFormat;
        };

        class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
        {
        public:
            HAL* pHal;
            ShaderPair CurShaders;

            const ShaderPair& GetCurrentShaders() const { return CurShaders; }
            bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
            void SetTexture(ShaderPair sp, unsigned stage, Render::Texture* ptexture, ImageFillMode fm, unsigned index);
        };
    }

    template <class ShaderDesc, class VertexShaderDesc, class Uniform, class ShaderInterface, class NativeTexture>
    class StaticShaderManager
    {
    public:
        bool DrawableFinish(unsigned textureCount, Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                            const Matrix2x4<float>& mvp, ShaderInterface* psi, unsigned flags);
        bool SetDrawablePaletteMap(Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                   const Matrix2x4<float>& mvp, Texture* paletteMap, const VertexFormat* pvf,
                                   ShaderInterface* psi, unsigned flags);
    };
}
}

// src: PC_PDB_2019 0x142150550
template <>
bool Scaleform::Render::StaticShaderManager<Scaleform::Render::D3D1x::ShaderDesc, Scaleform::Render::D3D1x::VertexShaderDesc, Scaleform::Render::D3D1x::Uniform, Scaleform::Render::D3D1x::ShaderInterface, Scaleform::Render::D3D1x::Texture>::SetDrawablePaletteMap(
    Scaleform::Render::Texture** tex, const Scaleform::Render::Matrix2x4<float>* texgen, Scaleform::Render::Size<int> texsize,
    const Scaleform::Render::Matrix2x4<float>& mvp, Scaleform::Render::Texture* paletteMap,
    const Scaleform::Render::VertexFormat* pvf, Scaleform::Render::D3D1x::ShaderInterface* psi, unsigned flags)
{
    using namespace Scaleform::Render;

    if (!psi->SetStaticShader(D3D1x::ShaderDesc::ST_DrawablePaletteMap, pvf))
        return false;

    psi->BeginPrimitive();
    psi->SetTexture(psi->GetCurrentShaders(), D3D1x::Uniform::SU_srctex, paletteMap, ImageFillMode(Wrap_Clamp, Sample_Point), 0);
    return DrawableFinish(1, tex, texgen, texsize, mvp, psi, flags);
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetDrawablePaletteMap

// @f4 0x1421506b0  Scaleform/render/d3d1x/d3d1x_sync.h:222
namespace ns_Scaleform_Render_D3D1x_RenderSync_SetFence {
struct RenderSync;

struct RenderSync
{
    uint8_t pad0[0xa8];
    void* pNextEndFrameFence; // +0xa8
};

void Scaleform_RefCountImpl_AddRef(void*);

void* Scaleform_Render_D3D1x_RenderSync_SetFence(RenderSync* apArg1)
{
    if (apArg1->pNextEndFrameFence != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg1->pNextEndFrameFence);
    }
    return apArg1->pNextEndFrameFence;
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_SetFence

// @f4 0x1421506e0  Scaleform/render/render_shader.h:794
extern uint64_t Scaleform_Render_StaticShaderManager_StaticShaderForFill_PrimitiveFillType(void);
extern void Scaleform_Render_D3D1x_ShaderInterface_SetStaticShader(uint64_t, uint64_t, uint64_t);

int64_t Scaleform_Render_StaticShaderManager_SetFill(uint64_t self,uint64_t fillType,uint64_t fillFlags,uint64_t batchType,uint64_t pvf,int64_t psi)
{
  uint32_t primitiveFillType;

  primitiveFillType = (uint32_t)Scaleform_Render_StaticShaderManager_StaticShaderForFill_PrimitiveFillType();
  Scaleform_Render_D3D1x_ShaderInterface_SetStaticShader((uint64_t)(psi), (uint64_t)(primitiveFillType), (uint64_t)(pvf));
  if (*(char *)(psi + 0x1140) == '\0') {
    *(uint8_t *)(psi + 0x1140) = 1;
    *(uint64_t *)(psi + 0x1100) = 0;
    *(uint64_t *)(psi + 0x1108) = 0;
    *(uint64_t *)(psi + 0x1110) = 0;
    *(uint8_t *)(psi + 0x1118) = 0;
    *(uint64_t *)(psi + 0x1120) = 0;
    *(uint64_t *)(psi + 0x1128) = 0;
    *(uint64_t *)(psi + 0x1130) = 0;
    *(uint64_t *)(psi + 0x1138) = 0;
  }
  return psi + 0x1150;
}

// @f4 0x142150760  Scaleform/render/render_profiler.h:87
namespace ns_Scaleform_Render_ProfileModifier_SetFillFlags {
struct ProfileModifier { unsigned f; virtual void Scaleform_Render_ProfileModifier_SetFillFlags(int, unsigned flags); };
void ProfileModifier::Scaleform_Render_ProfileModifier_SetFillFlags(int, unsigned flags) { f = flags; }
}   // namespace ns_Scaleform_Render_ProfileModifier_SetFillFlags

// @f4 0x142150770  Scaleform/render/render_profiler.h:259
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ProfileViews_SetFillFlags() {
}

// @f4 0x142151240  Scaleform/render/render_buffer.h:201
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_RenderTarget_SetInUse() {
}

// @f4 0x142151250  Scaleform/render/Render_Matrix2x4.h:454
namespace ns_Scaleform_Render_Matrix2x4_float_SetMatrix {
namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    void SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
};

// src: PC_PDB_2019 0x142151250
template <class T>
void Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
{
    this->M[0][0] = v0_Sx;
    this->M[0][1] = v1_ShX;
    this->M[0][2] = 0;
    this->M[0][3] = v2_Tx;
    this->M[1][0] = v3_Shy;
    this->M[1][1] = v4_Sy;
    this->M[1][2] = 0;
    this->M[1][3] = v5_Ty;
}

template class Matrix2x4<float>;

}}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_SetMatrix

// @f4 0x1421513b0  Scaleform/render/render_shader.h:229
void Scaleform_Render_ShaderInterfaceBase_SetUniform(void* arg0, void* arg1, void* arg2, void* arg3, uint32_t a, uint32_t b, uint32_t c);

void Scaleform_Render_ShaderInterfaceBase_SetMatrix(void* self, void* sd, void* var, void* m, uint32_t count, uint32_t extra)
{
    uint32_t doubled = count + count;
    Scaleform_Render_ShaderInterfaceBase_SetUniform(self, sd, var, m, 8, doubled, extra);
}

// @f4 0x142151eb0  Scaleform/render/Render_HAL.h:672
void Scaleform_Render_HAL_SetStereoDisplay(int64_t self,uint32_t sDisplay)
{
  *(uint32_t *)(*(int64_t *)(self + 0x28) + 0x284) = sDisplay;
  *(uint8_t *)(*(int64_t *)(self + 0x28) + 0x280) = 1;
  return;
}

// @f4 0x142151ed0  Scaleform/render/Render_HAL.h:653
namespace ns_Scaleform_Render_HAL_SetStereoImpl {
struct HAL;
struct MatrixState;

struct HAL
{
    uint8_t pad0[0x28];
    MatrixState* m28; // +0x28
};

struct MatrixState
{
    uint8_t pad0[0x288];
    void* S3DImpl; // +0x288
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_Render_HAL_SetStereoImpl(HAL* apArg1, void* simpl)
{
    MatrixState* value2 = apArg1->m28;
    if (simpl != 0)
    {
        void* value = apArg1->m28;
        Scaleform_RefCountImpl_AddRef(simpl, simpl);
        value2 = (MatrixState*)value;
    }
    if (value2->S3DImpl != 0)
    {
        Scaleform_RefCountImpl_Release(value2->S3DImpl);
    }
    value2->S3DImpl = simpl;
}
}   // namespace ns_Scaleform_Render_HAL_SetStereoImpl

// @f4 0x142151f20  Scaleform/render/Render_HAL.h:659
namespace ns_Scaleform_Render_HAL_SetStereoParams {
extern float real_3f800000;
extern float real_40228f5c;

struct Param {
    float value;
    float unk04;
    float unk08;
    float unk0c;
};

struct StereoImplBase {
    virtual void unk00();
    virtual void SetParams(Param* param);
};

struct HAL {
    char unk00[0x28];
    void* unk28;
};

struct Inner {
    char unk00[0x288];
    StereoImplBase* handler;
};

void Scaleform_Render_HAL_SetStereoParams(HAL* owner, Param* sParams)
{
    if (sParams->value == 0.0f)
    {
        float one = real_3f800000;
        float d = sParams->unk0c;
        float root = sqrtf(one / d / d + one);
        sParams->value = sParams->unk08 / root * real_40228f5c;
    }

    Inner* inner = (Inner*)owner->unk28;
    StereoImplBase* handler = inner->handler;
    if (handler != 0)
        handler->SetParams(sParams);
}
}   // namespace ns_Scaleform_Render_HAL_SetStereoParams

// @f4 0x142151fa0  Scaleform/render/render_shader.h:176
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUniform0 {
// src: PC_PDB_2019 0x142151fa0
namespace Scaleform { namespace Render {

class Texture;
class VertexFormat;

namespace D3D1x {
struct Uniform
{
    short ShadowOffset;          // +0x00
    short Location;              // +0x02
    unsigned char ElementSize;   // +0x04
    unsigned char pad05;
    short Size;                  // +0x06
    short BatchSize;             // +0x08
};
struct ShaderDescBase { char pad[0x20]; const Uniform* Uniforms; };
struct VertexShaderDesc : ShaderDescBase {};
struct FragShaderDesc : ShaderDescBase {};
struct VertexShader;
struct FragShader;
struct ShaderPair
{
    const VertexShader* pVS;
    const VertexShaderDesc* pVDesc;
    const FragShader* pFS;
    const FragShaderDesc* pFDesc;
    const VertexFormat* pVFormat;
};
}

template <class Uniform, class Shader> class ShaderInterfaceBase
{
public:
    void SetUniform0(const Shader& sd, unsigned int var, const float* v, unsigned int n, unsigned int index, unsigned int batch)
    {
        if (sd.pVDesc->Uniforms[var].Size)
            memcpy(UniformData + sd.pVDesc->Uniforms[var].Location + index * sd.pVDesc->Uniforms[var].ElementSize, v, n * sizeof(float));
        if (sd.pFDesc->Uniforms[var].Size)
            memcpy(UniformData + sd.pFDesc->Uniforms[var].Location + index * sd.pFDesc->Uniforms[var].ElementSize, v, n * sizeof(float));
        UniformSet[var] = true;
    }
    float UniformData[1088];      // +0x0000
    bool UniformSet[25];          // +0x1100
    Texture* Textures[4];         // +0x1120
    bool PrimitiveOpen;           // +0x1140
};

template void ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::SetUniform0(const D3D1x::ShaderPair&, unsigned int, const float*, unsigned int, unsigned int, unsigned int);

} }
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUniform0

// @f4 0x142152070  Scaleform/render/render_shader.h:200
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUniform {
namespace Scaleform { namespace Render {

namespace D3D1x {
struct UniformVar { int8_t Location; int8_t ShadowOffset; int8_t ElementSize; int8_t Size; int8_t ElementCount; int8_t pad5; int8_t pad6; int8_t pad7; int8_t pad8; uint8_t BatchSize; };
struct BatchVar { int8_t Array; int8_t Offset; int8_t Size; };
struct ShaderDesc { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; const UniformVar* Uniforms; const BatchVar* BatchUniforms; };
struct Uniform;
struct ShaderPair { void* pShaders; const ShaderDesc* pVDesc; void* pFShader; const ShaderDesc* pFDesc; };
}

template <class U, class S>
class ShaderInterfaceBase {
public:
    void SetUniform0(const S& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
    void SetUniform(const S& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
};

// src: PC_PDB_2019 0x142152070
template <>
void ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::SetUniform(const D3D1x::ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch)
{
    const D3D1x::BatchVar& vb = sd.pVDesc->BatchUniforms[var];
    int8_t voff = vb.Offset;
    if (voff >= 0)
    {
        unsigned arr = vb.Array;
        SetUniform0(sd, arr, v, n, index + sd.pVDesc->Uniforms[arr].BatchSize * batch + voff, 0);
        return;
    }
    int8_t foff = sd.pFDesc->BatchUniforms[var].Offset;
    if (foff >= 0)
    {
        unsigned arr = sd.pFDesc->BatchUniforms[var].Array;
        SetUniform0(sd, arr, v, n, index + sd.pFDesc->Uniforms[arr].BatchSize * batch + foff, 0);
        return;
    }
    SetUniform0(sd, var, v, n, index, batch);
}

}}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUniform

// @f4 0x142152150  Scaleform/render/Render_HAL.h:328
namespace ns_Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL {
struct HAL;
struct MatrixState;

struct HAL
{
    uint8_t pad0[0x28];
    MatrixState* m28; // +0x28
};

struct MatrixState
{
    virtual void vf0();
    virtual void GetFullViewportMatrix();
    virtual void vf2();
};


void Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL(HAL* apArg1)
{
    apArg1->m28->vf2();
}
}   // namespace ns_Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL

// @f4 0x142152160  Scaleform/render/Render_HAL.h:327
namespace ns_Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL_2 {
struct HAL;
struct MatrixState;

struct HAL
{
    uint8_t pad0[0x28];
    MatrixState* m28; // +0x28
};

struct MatrixState
{
    virtual void vf0();
    virtual void GetFullViewportMatrix();
    virtual void vf2();
    virtual void vf3();
};


void Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL_2(HAL* apArg1)
{
    apArg1->m28->vf3();
}
}   // namespace ns_Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL_2

// @f4 0x142152170  Scaleform/render/render_shader.h:280
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUserUniforms {
namespace Scaleform
{
    typedef unsigned char UByte;
}

// Scaleform::Render::MatrixPoolImpl format element offsets (user data column)
extern const Scaleform::UByte Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

namespace Scaleform
{

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& sz) : Width(sz.Width), Height(sz.Height) {}

            T Width, Height;
        };

        typedef Size<unsigned> ImageSize;

        class Texture
        {
        public:
            ImageSize GetSize() const { return ImgSize; }

            char pad00[0x30];
            ImageSize ImgSize;
        };

        class MatrixPoolImpl
        {
        public:
            enum
            {
                Has_UserData = 0x08
            };

            class DataHeader
            {
            public:
                char pad00[0xf];
                UByte Format;
            };

            struct EntryHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                bool HasUserData() const { return (pHandle->pHeader->Format & Has_UserData) != 0; }
                const float* GetUserDataFloat() const
                {
                    DataHeader* pheader = pHandle->pHeader;
                    return (const float*)((UByte*)(pheader + 1) + (Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[(pheader->Format & 0xf) * 5] << 4));
                }

                EntryHandle* pHandle;
            };
        };
    }
}

// 1.0f
extern const float real_3f800000;
// Scaleform::Render::D3D1x::Uniform::UniformFlags
extern const Scaleform::UByte Scaleform_Render_D3D1x_Uniform_UniformFlags[];

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            struct Uniform
            {
                enum UniformType
                {
                    SU_Count = 25
                };

                enum UniformFlags
                {
                    Uniform_Builtin = 0x01,
                    Uniform_TexScale = 0x02
                };
            };

            struct ShaderPair
            {
                const void* pVS;
                const void* pVDesc;
                const void* pFS;
                const void* pFDesc;
                const void* pVFormat;
            };
        }

        template <class Uniform, class ShaderPair>
        class ShaderInterfaceBase
        {
        public:
            unsigned GetUniformSize(const ShaderPair& sd, unsigned var);
            void SetUniform(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
            void SetUserUniforms(const ShaderPair& sd, const MatrixPoolImpl::HMatrix& m, int batch);

            float UniformData[1088];
            bool UniformSet[Uniform::SU_Count];
            Texture* Textures[4];
            bool PrimitiveOpen;
        };

        // src: PC_PDB_2019 0x142152170
        template <class Uniform, class ShaderPair>
        void ShaderInterfaceBase<Uniform, ShaderPair>::SetUserUniforms(const ShaderPair& sd, const MatrixPoolImpl::HMatrix& m, int batch)
        {
            const float* userData = !m.HasUserData() ? 0 : m.GetUserDataFloat();
            const float one = real_3f800000;
            for (int i = 0; i < Uniform::SU_Count; i++)
            {
                UByte flags = Scaleform_Render_D3D1x_Uniform_UniformFlags[i];
                if (flags & Uniform::Uniform_Builtin)
                    continue;
                unsigned size = GetUniformSize(sd, i);
                if (size == 0)
                    continue;
                if ((flags & Uniform::Uniform_TexScale) && size <= 4 && Textures[0])
                {
                    float scaled[4];
                    unsigned dimension = Textures[0]->GetSize().Width;
                    const float invWidth = one / dimension;
                    dimension = Textures[0]->GetSize().Height;
                    scaled[0] = userData[0] * invWidth;
                    scaled[1] = userData[1] * (one / dimension);
                    scaled[2] = userData[2];
                    scaled[3] = userData[3];
                    SetUniform(sd, i, scaled, size, 0, batch);
                }
                else
                    SetUniform(sd, i, userData, size, 0, batch);
                userData += size;
            }
        }

        template void ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::SetUserUniforms(const D3D1x::ShaderPair&, const MatrixPoolImpl::HMatrix&, int);
    }
}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUserUniforms

// @f4 0x1421522e0  Scaleform/render/render_profiler.h:91
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileModifier_ShouldDrawCachedPrimArea()
{
    return false;
}

// @f4 0x1421522f0  Scaleform/render/render_profiler.h:263
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileViews_ShouldDrawCachedPrimArea()
{
    return false;
}

// @f4 0x142152300  Scaleform/render/render_profiler.h:90
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileModifier_ShouldDrawMaskVisible()
{
    return false;
}

// @f4 0x142152310  Scaleform/render/render_profiler.h:262
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileViews_ShouldDrawMaskVisible()
{
    return false;
}

// @f4 0x142152320  Scaleform/render/d3d1x/d3d1x_sync.h:112
namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_Shutdown {
struct FenceWrapperList;
struct ID3D11Device;

struct FenceWrapperList
{
    uint8_t pad0[0x20];
    ID3D11Device* pDevice; // +0x20
};

struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

void Scaleform_Render_FenceWrapperList_Shutdown(void*);

void Scaleform_Render_D3D1x_FenceWrapperList_Shutdown(FenceWrapperList* apArg1)
{
    if (apArg1->pDevice != 0)
    {
        apArg1->pDevice->Release();
    }
    apArg1->pDevice = 0;
    Scaleform_Render_FenceWrapperList_Shutdown(apArg1);
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_Shutdown

// @f4 0x142152350  Scaleform/render/Render_Sync.h:252
namespace ns_Scaleform_Render_FenceWrapperList_Shutdown {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct FenceWrapper;

struct FenceLink
{
    FenceWrapper* previous;
    FenceWrapper* next;
};

struct EntryHeader
{
    uint8_t unknown000[0x10];
};

struct FenceWrapper : EntryHeader, FenceLink
{
};

struct FenceWrapperList
{
    uint8_t unknown000[8];
    FenceLink link;
};

void Scaleform_RefCountImpl_Release(FenceWrapper* entry);

void Scaleform_Render_FenceWrapperList_Shutdown(FenceWrapperList* object)
{
    FenceLink* link = &object->link;
    while (link->next != static_cast<FenceWrapper*>(link))
    {
        FenceWrapper* node = object->link.next;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        node->previous = (FenceWrapper*)-1;
        node->next = (FenceWrapper*)-1;
        Scaleform_RefCountImpl_Release(node);
    }
}
}   // namespace ns_Scaleform_Render_FenceWrapperList_Shutdown

// @f4 0x1421523c0  Scaleform/render/d3d1x/d3d1x_events.h:67
namespace ns_Scaleform_Render_D3D1x_RenderEvent_ShutdownEvents {
struct IUnknown;

struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

extern IUnknown* Scaleform_Render_D3D1x_RenderEvent_pContext;

void Scaleform_Render_D3D1x_RenderEvent_ShutdownEvents()
{
    Scaleform_Render_D3D1x_RenderEvent_pContext->Release();
    Scaleform_Render_D3D1x_RenderEvent_pContext = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderEvent_ShutdownEvents

// @f4 0x1421523f0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:151
namespace ns_Scaleform_Render_D3D1x_HAL_ShutdownHAL {
struct HAL;
struct IUnknown;
struct ID3D11RenderTargetView;
struct ID3D11DepthStencilView;
struct Object5;
struct Object6;
struct Object7;
struct ID3D11DeviceContext;
struct ID3D11Device;

struct HAL
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void* vf27();
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x8f];
    void* ma0;
    uint8_t pada8[0x2b0];
    unsigned char m358;
    uint8_t pad359[0x3832f];
    ID3D11Device* m38688;
    ID3D11DeviceContext* m38690;
    ID3D11RenderTargetView* m38698;
    ID3D11DepthStencilView* m386a0;
    unsigned char m386a8;
    uint8_t pad386a9[0x21f];
    unsigned char m388c8;
    uint8_t pad388c9[0xef];
    void* m389b8;
};

struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct ID3D11RenderTargetView
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct ID3D11DepthStencilView
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object5
{
    uint8_t pad0[0xb0];
    Object6* mb0;
    Object7* mb8;
    unsigned char mc0;
};

struct Object6
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct Object7
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
};

extern IUnknown* Scaleform_Render_D3D1x_RenderEvent_pContext;
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Render_D3D1x_TextureManager_Reset(void*);
void* Scaleform_Render_D3D1x_FenceWrapperList_SetDevice(void*, int, int);
void* Scaleform_Render_D3D1x_HAL_destroyBlendStates(HAL*);
void* Scaleform_Render_D3D1x_HAL_destroyConstantBuffers(HAL*);
void* Scaleform_Render_D3D1x_HAL_destroyDepthStencilStates(HAL*);
void* Scaleform_Render_D3D1x_HAL_destroyRasterStates(HAL*);
void* Scaleform_Render_RenderSync_ReleaseOutstandingFrames(Object5*);
void* Scaleform_Render_D3D1x_MeshCache_Reset(void*);
void* Scaleform_Render_D3D1x_ShaderManager_Reset(void*);

bool Scaleform_Render_D3D1x_HAL_ShutdownHAL(HAL* apArg1)
{
    if ((apArg1->m10 & 1) != 0)
    {
        unsigned char result = apArg1->vf3();
        if (result == 0)
        {
            return 0;
        }
        Scaleform_Render_D3D1x_RenderEvent_pContext->Release();
        Scaleform_Render_D3D1x_RenderEvent_pContext = 0;
        Scaleform_Render_D3D1x_HAL_destroyBlendStates(apArg1);
        Scaleform_Render_D3D1x_HAL_destroyDepthStencilStates(apArg1);
        Scaleform_Render_D3D1x_HAL_destroyRasterStates(apArg1);
        Scaleform_Render_D3D1x_HAL_destroyConstantBuffers(apArg1);
        if (apArg1->m38698 != 0)
        {
            apArg1->m38698->Release();
        }
        (&apArg1->m38698)[0] = 0;
        if (apArg1->m386a0 != 0)
        {
            apArg1->m386a0->Release();
        }
        (&apArg1->m386a0)[0] = 0;
        apArg1->vf27();
        if (apArg1->ma0 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg1->ma0);
        }
        apArg1->ma0 = 0;
        Object5* sub = (Object5*)&apArg1->m388c8;
        if (sub->mb0 != 0)
        {
            sub->mb0->Release();
        }
        (&sub->mb0)[0] = 0;
        if (sub->mb8 != 0)
        {
            sub->mb8->Release();
        }
        (&sub->mb8)[0] = 0;
        Scaleform_Render_RenderSync_ReleaseOutstandingFrames(sub);
        Scaleform_Render_D3D1x_FenceWrapperList_SetDevice(&sub->mc0, 0, 0);
        Scaleform_Render_D3D1x_TextureManager_Reset(apArg1->m389b8);
        if (apArg1->m389b8 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg1->m389b8);
        }
        apArg1->m389b8 = 0;
        Scaleform_Render_D3D1x_ShaderManager_Reset(&apArg1->m358);
        Scaleform_Render_D3D1x_MeshCache_Reset(&apArg1->m386a8);
        apArg1->m38690->Release();
        ID3D11Device* value21 = apArg1->m38688;
        apArg1->m38690 = 0;
        value21->Release();
        apArg1->m38688 = 0;
    }
    return true;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_ShutdownHAL

// @f4 0x142152580  Scaleform/render/render_shader.h:379
namespace ns_Scaleform_Render_StaticShaderManager_StaticShaderForFill_PrimitiveFill {
class Texture
{
public:
    __declspec(nothrow) virtual void Slot0() = 0;
    __declspec(nothrow) virtual void Initialize() = 0;
    __declspec(nothrow) virtual void IsValid() = 0;
    __declspec(nothrow) virtual void GetImage() = 0;
    __declspec(nothrow) virtual uint32_t GetFormat() = 0;
};

struct PrimitiveFill
{
    uint8_t pad0[0x10];
    uint32_t m_type;
    uint8_t pad14[0xc];
    Texture* m_texture;
};

class ProfileViews
{
public:
    __declspec(nothrow) virtual void Slot0() = 0;
    __declspec(nothrow) virtual void GetDrawMode() = 0;
    __declspec(nothrow) virtual void SetDrawMode() = 0;
    __declspec(nothrow) virtual void IsFilterCachingEnabled() = 0;
    __declspec(nothrow) virtual void IsBlendCachingEnabled() = 0;
    __declspec(nothrow) virtual void Slot5() = 0;
    __declspec(nothrow) virtual void Slot6() = 0;
    __declspec(nothrow) virtual void GetClearColor() = 0;
    __declspec(nothrow) virtual void GetBlendMode() = 0;
    __declspec(nothrow) virtual uint32_t GetFillType(uint32_t type) = 0;
};

struct StaticShaderManager
{
    void* VTable;
    uint8_t pad8[0x20];
    ProfileViews* Profiler;

    __declspec(nothrow) uint32_t StaticShaderForFill(PrimitiveFill* pfill, uint32_t& fillflags, uint32_t batchType);
};

extern "C" __declspec(nothrow) uint32_t Scaleform_Render_ImageData_GetFormatPlaneCount(uint32_t format);
extern "C" __declspec(nothrow) uint32_t Scaleform_Render_StaticShaderManager_StaticShaderForFill_PrimitiveFillType(StaticShaderManager* manager, uint32_t fillType, uint32_t& fillflags, uint32_t batchType);

uint32_t StaticShaderManager::StaticShaderForFill(PrimitiveFill* pfill, uint32_t& fillflags, uint32_t batchType)
{
    uint32_t type = pfill->m_type;
    uint32_t fillType = Profiler->GetFillType(type);
    uint32_t primitiveType = 0;
    uint32_t shaderFlags = 0;

    if (fillType - 5u > 1u)
        goto fallback;

    primitiveType = pfill->m_type;
    if (primitiveType - 5u > 3u && static_cast<int32_t>(primitiveType) < 0xb)
        goto fallback;

    if (Scaleform_Render_ImageData_GetFormatPlaneCount(pfill->m_texture->GetFormat()) < 3u)
        goto fallback;

    shaderFlags = (pfill->m_type == 6u) ? 0x40020u : 0x40000u;
    if (Scaleform_Render_ImageData_GetFormatPlaneCount(pfill->m_texture->GetFormat()) == 4u)
        shaderFlags += 0x2000u;

    if (shaderFlags != 0x20800u)
    {
        uint32_t flags = fillflags;
        if ((flags & 0xcu) == 0xcu)
            shaderFlags += 0x100u;
        else if (flags & 8u)
            shaderFlags += 0x10u;
    }

    switch (batchType)
    {
    case 1u:
        shaderFlags += 2u;
        break;
    case 2u:
        shaderFlags += 4u;
        break;
    }

    if (fillflags & 1u)
        ++shaderFlags;
    if (fillflags & 0x10u)
        shaderFlags += 8u;

    return shaderFlags;

fallback:
    return Scaleform_Render_StaticShaderManager_StaticShaderForFill_PrimitiveFillType(this, fillType, fillflags, batchType);
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_StaticShaderForFill_PrimitiveFill

// @f4 0x142152690  Scaleform/render/render_shader.h:431
uint32_t Scaleform_Render_StaticShaderManager_StaticShaderForFill_PrimitiveFillType(void* context, int32_t format, uint32_t* flags, uint32_t count)
{
    uint32_t result;

    switch (format)
    {
    case 3:
        result = 0x8001u;
        break;
    case 4:
        result = 0x8021u;
        break;
    case 5:
        result = 1u;
        break;
    case 6:
        result = 0x21u;
        break;
    case 7:
        result = 0x401u;
        break;
    case 8:
        result = 0x421u;
        break;
    case 9:
        result = 0x201u;
        break;
    case 10:
        result = 0x221u;
        break;
    case 11:
        result = 0x21000u;
        break;
    case 12:
        *flags |= 8u;
        result = 0x20800u;
        goto countAdjust;
    default:
        *flags &= ~8u;
        result = 0x20000u;
        break;
    }

    {
        uint32_t bits = *flags;
        if ((bits & 0xCu) == 0xCu)
            result += 0x100u;
        else if (bits & 8u)
            result += 0x10u;
    }

countAdjust:
    switch (count)
    {
    case 1:
        result += 2u;
        break;
    case 2:
        result += 4u;
        break;
    }

    {
        uint32_t bits = *flags;
        if (bits & 1u)
            ++result;
        if (bits & 2u)
            result += 0x40u;
        if (bits & 0x10u)
            result += 8u;
    }

    return result;
}

// @f4 0x142152780  Scaleform/render/d3d1x/d3d1x_sync.h:86
namespace ns_Scaleform_Render_D3D1x_FenceWrapper_WaitFence {
class ID3D11DeviceContext
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual void Map();
    virtual void Unmap();
    virtual void PSSetConstantBuffers();
    virtual void IASetInputLayout();
    virtual void IASetVertexBuffers();
    virtual void IASetIndexBuffer();
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology();
    virtual void VSSetShaderResources();
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual int GetData(void* arg, int a, int b, int c);
};

struct FenceWrapper
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pPrev;
    uint64_t pNext;
    ID3D11DeviceContext* pDeviceContext;
    void* pQuery;
    void WaitFence();
};

void Scaleform_Thread_Sleep(int unused);

void FenceWrapper::WaitFence()
{
    ID3D11DeviceContext* worker = pDeviceContext;
    void* task = pQuery;

    while (worker->GetData(task, 0, 0, 0))
    {
        Scaleform_Thread_Sleep(0);
        worker = pDeviceContext;
        task = pQuery;
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapper_WaitFence

// @f4 0x1421527f0  Scaleform/render/d3d1x/d3d1x_sync.h:248
typedef void (*Callback0V)(void);
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_Render_D3D1x_FenceWrapper_WaitFence(uint64_t);

void Scaleform_Render_D3D1x_RenderSync_WaitFence(int64_t *self,uint64_t waitType,int64_t handle)
{
  if (handle != 0) {
    if (handle == self[0x15]) {
      ((Callback0V)(*(uint64_t *)(*self + 0x10)))();
      ((Callback1V)(*(uint64_t *)(*self + 8)))((uint64_t)(self));
    }
    Scaleform_Render_D3D1x_FenceWrapper_WaitFence((uint64_t)(handle));
  }
  return;
}

// @f4 0x142152850  Scaleform/render/d3d1x/d3d1x_sync.h:131
namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_allocateWrapper {
struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct FenceWrapperList
{
    uint64_t unk00;
    uint64_t WrapperList_Root_pPrev;
    uint64_t WrapperList_Root_pNext;
    uint64_t unk18;
    void* pDevice;
    void* pDeviceCtx;
};

void Scaleform_Render_D3D1x_FenceWrapper_ctor(void* dest, void* src1, void* src2);

void Scaleform_Render_D3D1x_FenceWrapperList_allocateWrapper(FenceWrapperList* source)
{
    MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
    void* block = allocator->Allocate(0x30, 0);
    if (block)
        Scaleform_Render_D3D1x_FenceWrapper_ctor(block, source->pDevice, source->pDeviceCtx);
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_allocateWrapper

// @f4 0x142152890  Scaleform/render/Render_HAL.h:483
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_HAL_applyBlendModeEnableImpl() {
}

// @f4 0x142152a20  Scaleform/render/d3d1x/D3D1x_HAL.cpp:450
typedef void (*Callback2V)(uint64_t, uint64_t);

void Scaleform_Render_D3D1x_HAL_applyRasterModeImpl(int64_t self,int mode)
{
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(self + 0x38690) + 0x158)))((uint64_t)(*(int64_t **)(self + 0x38690)), (uint64_t)(*(uint64_t *)(self + 0x38b50 + (int64_t)mode * 8)));
  return;
}

// @f4 0x142152b50  Scaleform/render/Render_HAL.h:753
struct FlagsHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
};

void Scaleform_Render_HAL_checkState_EmitWarnings(void* object);

bool Scaleform_Render_HAL_checkState(FlagsHolder* object, uint32_t mask)
{
    if ((object->flags & mask) != mask)
    {
        Scaleform_Render_HAL_checkState_EmitWarnings(object);
        return false;
    }
    return true;
}

// @f4 0x142153740  Scaleform/render/d3d1x/D3D1x_HAL.cpp:548
namespace ns_Scaleform_Render_D3D1x_HAL_destroyBlendStates {
struct ID3D11BlendState
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct HAL
{
    uint8_t unk00000[0x389c8];
    ID3D11BlendState* entries[0x29];
    void destroyBlendStates();
};

void HAL::destroyBlendStates()
{
    ID3D11BlendState** slot = entries;
    uint64_t remaining = 0x29;
    do
    {
        ID3D11BlendState* entry = *slot;
        if (entry != 0)
            entry->Release();
        ++slot;
        --remaining;
    } while (remaining != 0);

    memset(entries, 0, 0x148);
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_destroyBlendStates

// @f4 0x1421537a0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:669
namespace ns_Scaleform_Render_D3D1x_HAL_destroyConstantBuffers {
struct ID3D11Buffer {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct HAL {
    uint8_t unk000[0x38b68];
    ID3D11Buffer* objects[8];
    void destroyConstantBuffers();
};

void HAL::destroyConstantBuffers()
{
    ID3D11Buffer** slot = objects;
    uint64_t remaining = 8;
    do {
        ID3D11Buffer* object = *slot;
        if (object != 0) {
            object->Release();
        }
        ++slot;
        --remaining;
    } while (remaining != 0);

    ID3D11Buffer** base = objects;
    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    base[3] = 0;
    base[4] = 0;
    base[5] = 0;
    base[6] = 0;
    base[7] = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_destroyConstantBuffers

// @f4 0x142153810  Scaleform/render/d3d1x/D3D1x_HAL.cpp:612
namespace ns_Scaleform_Render_D3D1x_HAL_destroyDepthStencilStates {
struct ID3D11DepthStencilState
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct HAL
{
    uint8_t unk00000[0x38b10];
    ID3D11DepthStencilState* objects[8];
    void destroyDepthStencilStates();
};

void HAL::destroyDepthStencilStates()
{
    ID3D11DepthStencilState** base = objects;
    ID3D11DepthStencilState** slot = base;
    uint64_t remaining = 8;
    do
    {
        ID3D11DepthStencilState* object = *slot;
        if (object != 0)
            object->Release();
        ++slot;
        --remaining;
    } while (remaining != 0);

    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    base[3] = 0;
    base[4] = 0;
    base[5] = 0;
    base[6] = 0;
    base[7] = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_destroyDepthStencilStates

// @f4 0x142153880  Scaleform/render/d3d1x/D3D1x_HAL.cpp:642
namespace ns_Scaleform_Render_D3D1x_HAL_destroyRasterStates {
struct IUnknown
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

struct RasterStateArray
{
    IUnknown* states[3];
};

struct HAL
{
    uint8_t QueryInterface[0x38b50];
    RasterStateArray rasterStates;
    void destroyRasterStates();
};

void HAL::destroyRasterStates()
{
    RasterStateArray* rasterStates = &this->rasterStates;
    for (uint32_t i = 0; i < 3; ++i)
    {
        IUnknown* state = rasterStates->states[i];
        if (state)
            state->Release();
    }

    rasterStates->states[0] = 0;
    rasterStates->states[1] = 0;
    rasterStates->states[2] = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_destroyRasterStates

// @f4 0x1421538e0  Scaleform/render/render_buffer.h:294
namespace ns_Scaleform_Render_RenderBuffer_destroyRenderTargetData {
struct RenderBuffer;
struct RenderTargetData;

struct RenderBuffer
{
    uint8_t pad0[0x20];
    RenderTargetData* pRenderTargetData; // +0x20
    void destroyRenderTargetData();
};

struct RenderTargetData
{
    virtual void vf0(int);
};


void RenderBuffer::destroyRenderTargetData()
{
    if (pRenderTargetData != 0)
    {
        pRenderTargetData->vf0(1);
        pRenderTargetData = 0;
    }
}
}   // namespace ns_Scaleform_Render_RenderBuffer_destroyRenderTargetData

// @f4 0x1421543e0  Scaleform/render/render_shaderhal.h:458
namespace ns_Scaleform_Render_ShaderHAL_drawFilter {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void vf13();
    virtual void vf14();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Draw();
    virtual void DrawProcessedPrimitive();
    virtual void DrawProcessedComplexMeshes();
    virtual void PushMask_BeginSubmit();
    virtual void EndMaskSubmit();
    virtual void PopMask();
    virtual void PushBlendMode();
    virtual void PopBlendMode();
    virtual void applyBlendModeEnable();
    virtual void applyBlendModeImpl();
    virtual void applyBlendModeEnableImpl();
    virtual void shouldRenderTargetBlend();
    virtual void IsRasterModeSupported();
    virtual void PrepareCacheable();
    virtual void PushFilters();
    virtual void PopFilters();
    virtual void drawUncachedFilter();
    virtual void drawCachedFilter();
    virtual void DrawableCommandGetFlags();
    virtual void DrawableCxform();
    virtual void DrawableCompare();
    virtual void DrawableCopyChannel();
    virtual void DrawableMerge();
    virtual void DrawableCopyPixels();
    virtual void DrawablePaletteMap();
    virtual void DrawableCopyback();
    virtual void GetStats();
    virtual void GetEvent();
    virtual void GetTextureManager();
    virtual void GetMeshCache();
    virtual void GetRQCacheInterface();
    virtual void GetRQProcessor();
    virtual void GetRenderSync();
    virtual void MapVertexFormat();
    virtual void GetMaximumBatchCount();
    virtual void SetStereoImpl();
    virtual void SetStereoParams();
    virtual void SetStereoDisplay();
    virtual void GetViewportScaling();
    virtual void PushUserData();
    virtual void PopUserData();
    virtual void shouldRenderFilters();
    virtual void drawScreenQuad();
    virtual void profilerApplyUniform();
    virtual void profilerDrawCacheablePrimArea();
    virtual void applyDepthStencilMode();
    virtual void checkDepthStencilBufferCaps();
    virtual void vf80();
    virtual void vf81();
    virtual void beginMaskDisplay();
    virtual void endMaskDisplay();
    virtual void applyRasterModeImpl();
    virtual void drawFilter();
    virtual void drawBlendPrimitive();
    virtual void setBatchUnitSquareVertexStream();
    virtual void setBatchUnitSquareVertexStreamPerDraw();
    virtual void vf89();
    virtual void vf90();
    virtual void setLinearStreamSource();
    virtual void setInstancedStreamSource();
    virtual void drawPrimitive(int, int);
    uint8_t pad8[0x350];
    unsigned char m358; // +0x358
    uint8_t pad359[0x3716f];
    unsigned char m374c8; // +0x374c8
};

void Scaleform_Render_StaticShaderManager_SetFilterFill(void*, void*, void*, void*, void*, void*, int, int, void*, void*);

void Scaleform_Render_ShaderHAL_drawFilter(Object* apArg1, void* mvp, void* cx, void* filter, void* targets, void* shaders, int pass, int passCount, void* pvf)
{
    Scaleform_Render_StaticShaderManager_SetFilterFill(&apArg1->m358, mvp, cx, filter, targets, shaders, pass, passCount, pvf, &apArg1->m374c8);
    apArg1->setBatchUnitSquareVertexStreamPerDraw();
    apArg1->drawPrimitive(6, 6 - 5);
}
}   // namespace ns_Scaleform_Render_ShaderHAL_drawFilter

// @f4 0x142154470  Scaleform/render/d3d1x/D3D1x_HAL.cpp:1003
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class ScaleformRenderD3D1xDeviceContext
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0(unsigned int indexCount, unsigned int instanceCount, unsigned int startIndexLocation, int baseVertexLocation, unsigned int startInstanceLocation);
};

class ScaleformRenderD3D1xHAL
{
public:
    uint8_t unknown000[0x38690];
    ScaleformRenderD3D1xDeviceContext* pDeviceContext;

    void Scaleform_Render_D3D1x_HAL_drawIndexedInstanced(unsigned int indexCount, unsigned int vertexCount, unsigned int meshCount, unsigned __int64 indexPtr, unsigned __int64 vertexOffset);
};

void ScaleformRenderD3D1xHAL::Scaleform_Render_D3D1x_HAL_drawIndexedInstanced(unsigned int indexCount, unsigned int vertexCount, unsigned int meshCount, unsigned __int64 indexPtr, unsigned __int64 vertexOffset)
{
    pDeviceContext->unknown0a0(indexCount, meshCount, (unsigned int)indexPtr, (int)vertexOffset, 0);
}

// @f4 0x1421544a0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:991
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_Render_D3D1x_HAL_drawIndexedPrimitive(int64_t self,uint64_t indexCount,uint64_t vertexCount,uint64_t meshCount, uint32_t indexPtr,uint32_t vertexOffset)
{
                     ((Callback4V)(*(uint64_t *)(**(int64_t **)(self + 0x38690) + 0x60)))((uint64_t)(*(int64_t **)(self + 0x38690)), (uint64_t)(indexCount), (uint64_t)(indexPtr), (uint64_t)(vertexOffset));
  return;
}

// @f4 0x1421548e0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:979
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_Render_D3D1x_HAL_drawPrimitive(int64_t self,uint64_t indexCount)
{
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(self + 0x38690) + 0x68)))((uint64_t)(*(int64_t **)(self + 0x38690)), (uint64_t)(indexCount), (uint64_t)(0));
  return;
}

// @f4 0x142154900  Scaleform/render/d3d1x/D3D1x_HAL.cpp:1050
extern uint32_t stride_D3D1x_HAL_2;
extern uint32_t offset_D3D1x_HAL_2;

struct SubObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90(uint32_t arg0, uint32_t arg1, uint64_t* value,
                        uint32_t* first, uint32_t* second) = 0;
};

struct MainObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228() = 0;
    virtual void unk230() = 0;
    virtual void unk238() = 0;
    virtual void unk240() = 0;
    virtual void unk248() = 0;
    virtual void unk250() = 0;
    virtual void unk258() = 0;
    virtual void unk260() = 0;
    virtual void unk268() = 0;
    virtual void unk270() = 0;
    virtual void unk278() = 0;
    virtual void unk280() = 0;
    virtual void unk288() = 0;
    virtual void unk290() = 0;
    virtual void unk298() = 0;
    virtual void unk2a0() = 0;
    virtual void unk2a8() = 0;
    virtual void unk2b0() = 0;
    virtual void unk2b8() = 0;
    virtual void unk2c0() = 0;
    virtual void unk2c8() = 0;
    virtual void unk2d0() = 0;
    virtual void unk2d8() = 0;
    virtual void unk2e0() = 0;
    virtual void unk2e8(uint32_t arg0, uint32_t arg1) = 0;

    uint8_t pad08[0x38688];
    SubObject* subObject;
    uint8_t pad38698[0x228];
    uint64_t value;
};

void Scaleform_Render_D3D1x_HAL_drawScreenQuad(MainObject* object)
{
    uint64_t current = object->value;
    object->subObject->unk90(0, 1, &current, &stride_D3D1x_HAL_2, &offset_D3D1x_HAL_2);
    object->unk2e8(6, 1);
}

// @f4 0x142155070  Scaleform/kernel/sf_listalloc.h:180
namespace ns_Scaleform_ListAllocBase_freeMem_BeginDisplayData {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_BeginDisplayData(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m1fc0;
            Scaleform_Memory_pGlobalHeap->Free(cur);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
}
}   // namespace ns_Scaleform_ListAllocBase_freeMem_BeginDisplayData

// @f4 0x1421550b0  Scaleform/kernel/sf_listalloc.h:180
namespace ns_Scaleform_ListAllocBase_freeMem_Fence {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* arg);
};

struct Node1478a0 {
    uint8_t unk000[0x7f0];
    Node1478a0* next;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_Fence(Node1478a0** handle)
{
    Node1478a0* node = *handle;
    if (node == 0)
        return;

    do {
        Node1478a0* next = node->next;
        Scaleform_Memory_pGlobalHeap->unk60(node);
        node = next;
    } while (node != 0);
}
}   // namespace ns_Scaleform_ListAllocBase_freeMem_Fence

// @f4 0x1421550f0  Scaleform/kernel/sf_listalloc.h:180
namespace ns_Scaleform_ListAllocBase_freeMem_FenceFrame {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x1fc0];
    void* m1fc0; // +0x1fc0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_FenceFrame(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m1fc0;
            Scaleform_Memory_pGlobalHeap->vf12(cur);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
}
}   // namespace ns_Scaleform_ListAllocBase_freeMem_FenceFrame

// @f4 0x142155130  Scaleform/kernel/sf_listalloc.h:180
namespace ns_Scaleform_ListAllocBase_freeMem_FenceImpl {
struct Node
{
    uint8_t unknown000[0xfe0];
    Node* next;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Node* node) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ListAllocBase_freeMem_FenceImpl(Node** object)
{
    Node* current = *object;
    if (current == NULL)
        return;
    Node* next;
    do
    {
        MemoryHeap* iface = Scaleform_Memory_pGlobalHeap;
        next = current->next;
        iface->unknown060(current);
        current = next;
    } while (next != NULL);
}
}   // namespace ns_Scaleform_ListAllocBase_freeMem_FenceImpl

// @f4 0x142155170  Scaleform/render/render_containers.h:627
namespace ns_Scaleform_Render_PagedItemBuffer_freePages_MultiKeyCollection {
namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};


}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

class RefCountVImpl;
void Scaleform_RefCountImpl_Release(RefCountVImpl* obj);   // RefCountVImpl::Release

// src: PC_PDB_2019 (Scaleform::RefCountVImpl)
class RefCountVImpl
{
public:
    void Release() { Scaleform_RefCountImpl_Release(this); }
};

// src: Scaleform SDK (Ptr<C>: releases its object when destroyed)
template <class C> class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* pObject;
};

namespace Render {

struct VertexElement;

// src: PC_PDB_2019 (Scaleform::Render::VertexFormat)
class VertexFormat : public RefCountVImpl
{
};

// src: PC_PDB_2019 (Scaleform::Render::MultiKeyCollection)
template <class K, class V, int KeyCount, int PageSize> class MultiKeyCollection
{
public:
    struct ValueItem
    {
        const K* pKeys;      // 00
        uint64_t Hash;       // 08
        uint64_t Index;      // 10
        uint64_t Size;       // 18
        Ptr<V> pValue;       // 20
    };
};

// src: PC_PDB_2019 (Scaleform::Render::PagedItemBuffer)
template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;              // 00
        unsigned int Count;       // 08
        T Items[PageSize];        // 10
    };

    void freePages(bool keepLast);

    Page* pPages;   // 00
    Page* pLast;    // 08
};

// src: PC_PDB_2019 0x142155170
template <class T, int PageSize> void PagedItemBuffer<T, PageSize>::freePages(bool keepLast)
{
    Page* p = pPages;
    Page* last = 0;
    while (p)
    {
        for (unsigned int i = 0; i < p->Count; i++)
            p->Items[i].~T();
        if (last)
            Scaleform_Memory_pGlobalHeap->Free(last);
        last = p;
        p = p->pNext;
    }
    if (last)
    {
        if (keepLast)
            last->Count = 0;
        else
        {
            Scaleform_Memory_pGlobalHeap->Free(last);
            last = 0;
        }
    }
    pPages = last;
    pLast = last;
}

template class PagedItemBuffer<MultiKeyCollection<VertexElement, VertexFormat, 32, 8>::ValueItem, 8>;

}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_PagedItemBuffer_freePages_MultiKeyCollection

// @f4 0x142155250  Scaleform/render/render_containers.h:627
namespace ns_Scaleform_Render_PagedItemBuffer_freePages_VertexElement_32 {
// src: PC_PDB_2019 0x142155250
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12 (+0x60)
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

namespace Scaleform { namespace Render {

struct VertexElement { unsigned int Offset; unsigned int Attribute; };

template <class T, int PageSize> class PagedItemBuffer
{
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    Page* pPages;
    Page* pLastPage;
    void freePages(bool keepLast);
};

template <>
void PagedItemBuffer<VertexElement, 32>::freePages(bool keepLast)
{
    Page* page = pPages;
    Page* prev = 0;
    while (page)
    {
        if (prev)
            Scaleform_Memory_pGlobalHeap->Free(prev);
        prev = page;
        page = page->pNext;
    }
    if (prev)
    {
        if (keepLast)
            prev->Count = 0;
        else
        {
            Scaleform_Memory_pGlobalHeap->Free(prev);
            prev = 0;
        }
    }
    pPages = prev;
    pLastPage = prev;
}

}}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_freePages_VertexElement_32

// @f4 0x142155300  Scaleform/render/d3d1x/D3D1x_HAL.cpp:679
uint64_t Scaleform_Render_D3D1x_HAL_getNextConstantBuffer(int64_t self)
{
  uint32_t value1;

  value1 = *(int *)(self + 0x38ba8) + 1U & 7;
  *(uint32_t *)(self + 0x38ba8) = value1;
  return *(uint64_t *)(self + 0x38b68 + (uint64_t)value1 * 8);
}

// @f4 0x142155320  Scaleform/render/Render_HAL.h:763
namespace ns_Scaleform_Render_HAL_getThis {
// src: PC_PDB_2019 0x142155320
namespace Scaleform {
namespace Render {
class HAL {
protected:
    class Scaleform::Render::HAL * getThis();
};
}
}

class Scaleform::Render::HAL * Scaleform::Render::HAL::getThis()
{
    return this;
}
}   // namespace ns_Scaleform_Render_HAL_getThis

// @f4 0x142155330  Scaleform/render/render_shaderhal.h:1073
namespace ns_Scaleform_Render_ShaderHAL_initHAL {
namespace Scaleform { namespace Render {

struct HALInitParams
{
    void* pMemoryManager;
    unsigned int ConfigFlags;
    void* RenderThreadId;
    void* pTextureManager;
    void* pRenderBufferManager;
    unsigned int RenderQueueSize;
};

struct VertexFormat;

class HAL
{
public:
    virtual ~HAL();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void Dummy15();
    virtual void Dummy16();
    virtual void Dummy17();
    virtual void Dummy18();
    virtual void Dummy19();
    virtual void Dummy20();
    virtual void Dummy21();
    virtual void Dummy22();
    virtual void Dummy23();
    virtual void Dummy24();
    virtual void Dummy25();
    virtual void Dummy26();
    virtual void Dummy27();
    virtual void Dummy28();
    virtual void Dummy29();
    virtual void Dummy30();
    virtual void Dummy31();
    virtual void Dummy32();
    virtual void Dummy33();
    virtual void Dummy34();
    virtual void Dummy35();
    virtual void Dummy36();
    virtual void Dummy37();
    virtual void Dummy38();
    virtual void Dummy39();
    virtual void Dummy40();
    virtual void Dummy41();
    virtual void Dummy42();
    virtual void Dummy43();
    virtual void Dummy44();
    virtual void Dummy45();
    virtual void Dummy46();
    virtual void Dummy47();
    virtual void Dummy48();
    virtual void Dummy49();
    virtual void Dummy50();
    virtual void Dummy51();
    virtual void Dummy52();
    virtual void Dummy53();
    virtual void Dummy54();
    virtual void Dummy55();
    virtual void Dummy56();
    virtual void Dummy57();
    virtual void Dummy58();
    virtual void Dummy59();
    virtual void Dummy60();
    virtual void Dummy61();
    virtual void Dummy62();
    virtual void Dummy63();
    virtual void Dummy64();
    virtual void Dummy65();
    virtual void mapVertexFormat(int fill, const VertexFormat* sourceFormat, const VertexFormat** single,
                                 const VertexFormat** batch, const VertexFormat** instanced, unsigned meshType);
protected:
    virtual bool initHAL(const HALInitParams& params);

    char padHAL[0x38658 - 8];
};

namespace D3D1x {
class ShaderManager {};
class ShaderInterface {};
}

extern const VertexFormat Scaleform_Render_VertexXY16iAlpha_Format;

template <class SManager, class SInterface>
class ShaderHAL : public HAL
{
protected:
    virtual bool initHAL(const HALInitParams& params);

    const VertexFormat* MappedXY16iAlphaTexture[3];
    const VertexFormat* MappedXY16iAlphaSolid[3];
};

// src: PC_PDB_2019 0x142155330
template <class SManager, class SInterface>
bool ShaderHAL<SManager, SInterface>::initHAL(const HALInitParams& params)
{
    if (!HAL::initHAL(params))
        return false;
    mapVertexFormat(5, &Scaleform_Render_VertexXY16iAlpha_Format, &MappedXY16iAlphaTexture[0], &MappedXY16iAlphaTexture[1], &MappedXY16iAlphaTexture[2], 0);
    mapVertexFormat(2, &Scaleform_Render_VertexXY16iAlpha_Format, &MappedXY16iAlphaSolid[0], &MappedXY16iAlphaSolid[1], &MappedXY16iAlphaSolid[2], 0);
    return true;
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

}}
}   // namespace ns_Scaleform_Render_ShaderHAL_initHAL

// @f4 0x1421553d0  Scaleform/render/Render_HAL.h:736
namespace ns_Scaleform_Render_HAL_notifyHandlers {
struct HALNotify
{
    virtual void unk00();
    virtual void OnHALEvent(uint32_t arg);
    uint64_t pPrev;
    HALNotify* pNext;
};

struct HAL
{
    uint64_t unk00;
    uint64_t field08;
    HALNotify sentinel;
    void notifyHandlers(uint32_t arg);
};

void HAL::notifyHandlers(uint32_t type)
{
    HALNotify* current = sentinel.pNext;
    uint64_t* mark = &sentinel.pPrev;
    while (current != (mark ? reinterpret_cast<HALNotify*>(reinterpret_cast<char*>(mark) - 8) : 0))
    {
        HALNotify* next = current->pNext;
        current->OnHALEvent(type);
        current = next;
    }
}
}   // namespace ns_Scaleform_Render_HAL_notifyHandlers

// @f4 0x142155430  Scaleform/render/render_shaderhal.h:1223
namespace ns_Scaleform_Render_ShaderHAL_profilerApplyUniform {
struct Owner
{
    uint8_t unk00[0x374c8];
    uint64_t unk374c8;
    uint8_t unk374d0[0x1148];
    uint64_t unk38618;
};

void Scaleform_Render_ShaderInterfaceBase_SetUniform(void* target, void* data, int id, int other, int value, int zero1, int zero2);

void Scaleform_Render_ShaderHAL_profilerApplyUniform(Owner* owner, int uniform, int components, int values)
{
    void* data = &owner->unk38618;
    switch (uniform)
    {
    case Scaleform::Render::ProfileUniform_TextureSize:
        Scaleform_Render_ShaderInterfaceBase_SetUniform(&owner->unk374c8, data, 22, values, components, 0, 0);
        break;
    case Scaleform::Render::ProfileUniform_TextureMips:
        Scaleform_Render_ShaderInterfaceBase_SetUniform(&owner->unk374c8, data, 11, values, components, 0, 0);
        break;
    }
}
}   // namespace ns_Scaleform_Render_ShaderHAL_profilerApplyUniform

// @f4 0x142155780  Scaleform/render/d3d1x/D3D1x_HAL.cpp:971
namespace ns_Scaleform_Render_D3D1x_HAL_setBatchUnitSquareVertexStream {
struct ID3D11Buffer;

class ID3D11DeviceContext
{
public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual void Map();
	virtual void Unmap();
	virtual void PSSetConstantBuffers();
	virtual void IASetInputLayout();
	virtual void IASetVertexBuffers(unsigned StartSlot, unsigned NumBuffers, ID3D11Buffer* const* ppVertexBuffers, const unsigned* pStrides, const unsigned* pOffsets);  // 90
};

extern const unsigned stride_D3D1x_HAL[];  // unit-square vertex stride
extern const unsigned offset_D3D1x_HAL[];  // unit-square vertex offset

namespace Scaleform
{
	namespace Render
	{
		namespace D3D1x
		{
			class HAL
			{
			public:
				virtual void setBatchUnitSquareVertexStream();

				uint8_t unk00008[0x38688];
				ID3D11DeviceContext* pDeviceContext;  // 38690
				uint8_t unk38698[0x228];
				ID3D11Buffer* pBatchUnitSquareVB;     // 388C0
			};

			// src: PC_PDB_2019 0x142155780
			void HAL::setBatchUnitSquareVertexStream()
			{
				ID3D11Buffer* pb = pBatchUnitSquareVB;
				pDeviceContext->IASetVertexBuffers(0, 1, &pb, stride_D3D1x_HAL, offset_D3D1x_HAL);
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_setBatchUnitSquareVertexStream

// @f4 0x1421557d0  Scaleform/render/render_shaderhal.h:80
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ShaderHAL_setBatchUnitSquareVertexStreamPerDraw() {
}

// @f4 0x1421557e0  Scaleform/render/render_shaderhal.h:85
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ShaderHAL_setInstancedStreamSource() {
}

// @f4 0x1421557f0  Scaleform/render/render_shaderhal.h:84
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ShaderHAL_setLinearStreamSource() {
}

// @f4 0x142155800  Scaleform/render/d3d1x/D3D1x_HAL.cpp:364
namespace ns_Scaleform_Render_D3D1x_HAL_setVertexArray_ComplexMesh {
// src: PC_PDB_2019 0x142155800
struct ID3D11Buffer;
struct ID3D11DeviceContext
{
    virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); virtual void GetDevice(); virtual void GetPrivateData(); virtual void SetPrivateData();
    virtual void SetPrivateDataInterface(); virtual void VSSetConstantBuffers(); virtual void PSSetShaderResources(); virtual void PSSetShader(); virtual void PSSetSamplers(); virtual void VSSetShader();
    virtual void DrawIndexed(); virtual void Draw(); virtual void Map(); virtual void Unmap(); virtual void PSSetConstantBuffers(); virtual void IASetInputLayout();
    virtual void __stdcall IASetVertexBuffers(unsigned int StartSlot, unsigned int NumBuffers, ID3D11Buffer* const* ppVertexBuffers, const unsigned int* pStrides, const unsigned int* pOffsets); // slot 18 (+0x90)
    virtual void __stdcall IASetIndexBuffer(ID3D11Buffer* pIndexBuffer, int Format, unsigned int Offset); // slot 19 (+0x98)
};

namespace Scaleform { namespace Render {

struct VertexFormat { unsigned int Size; };

class ComplexMesh
{
public:
    struct FillRecord
    {
        void* pFill;
        const VertexFormat* pFormats[3];   // +0x08
        unsigned int VertexByteOffset;     // +0x20
    };
};

class MeshCacheItem { public: char pad[0x58]; };

namespace D3D1x {

struct MeshBuffer { char pad[0x40]; ID3D11Buffer* pBuffer; };

class MeshCacheItem : public Render::MeshCacheItem
{
public:
    MeshBuffer* pVertexBuffer;   // +0x58
    MeshBuffer* pIndexBuffer;    // +0x60
    unsigned int VBAllocOffset;            // +0x68
    char pad6c[0xc];
    unsigned __int64 IBAllocOffset;        // +0x78
};

class HAL
{
public:
    virtual unsigned __int64 setVertexArray(const ComplexMesh::FillRecord& fr, unsigned int formatIndex, Render::MeshCacheItem* pmeshBase);
    char pad08[0x38688];
    ID3D11DeviceContext* pDeviceContext;   // +0x38690
};

unsigned __int64 HAL::setVertexArray(const ComplexMesh::FillRecord& fr, unsigned int formatIndex, Render::MeshCacheItem* pmeshBase)
{
    MeshCacheItem* pmesh = (MeshCacheItem*)pmeshBase;
    ID3D11Buffer* pb = pmesh->pVertexBuffer->pBuffer;
    unsigned int byteOffset = fr.VertexByteOffset + pmesh->VBAllocOffset;
    unsigned int vertexSize = fr.pFormats[formatIndex]->Size;
    pDeviceContext->IASetVertexBuffers(0, 1, &pb, &vertexSize, &byteOffset);
    pDeviceContext->IASetIndexBuffer(pmesh->pIndexBuffer->pBuffer, 0x39, 0);
    return (unsigned int)(pmesh->IBAllocOffset / sizeof(unsigned short));
}

} } }
}   // namespace ns_Scaleform_Render_D3D1x_HAL_setVertexArray_ComplexMesh

// @f4 0x1421558a0  Scaleform/render/d3d1x/D3D1x_HAL.cpp:353
namespace ns_Scaleform_Render_D3D1x_HAL_setVertexArray_PrimitiveBatch {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct HAL;
struct ID3D11DeviceContext;
struct Object5;
struct PrimitiveBatch;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
    Object5* m60; // +0x60
    int m68; // +0x68
    uint8_t pad6c[0xc];
    unsigned __int64 m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct HAL
{
    unsigned __int64 setVertexArray(PrimitiveBatch* pbatch, Object* pmeshBase);
    uint8_t pad0[0x38690];
    ID3D11DeviceContext* m38690; // +0x38690
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual void Map();
    virtual void Unmap();
    virtual void PSSetConstantBuffers();
    virtual void IASetInputLayout();
    virtual void IASetVertexBuffers(int, int, void*, void*, void*);
    virtual void IASetIndexBuffer(void*, int, int);
};

struct Object5
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct PrimitiveBatch
{
    uint8_t pad0[0x30];
    void* pFormat; // +0x30
};


// src: PC_PDB_2019 0x1421558a0
unsigned __int64 HAL::setVertexArray(PrimitiveBatch* pbatch, Object* pmeshBase)
{
    void* pb;
    int offset;
    int value = pmeshBase->m68;
    Object5* value2 = pmeshBase->m60;
    ID3D11DeviceContext* value3 = this->m38690;
    pb = pmeshBase->m58->m40;
    offset = value;
    value3->IASetIndexBuffer(value2->m40, 0 + 0x39, 0);
    this->m38690->IASetVertexBuffers(0, 0 + 1, &pb, pbatch->pFormat, &offset);
    return pmeshBase->m78 >> 1;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_setVertexArray_PrimitiveBatch

// @f4 0x142155940  Scaleform/render/d3d1x/D3D1x_HAL.cpp:1015
namespace ns_Scaleform_Render_D3D1x_HAL_shouldRenderFilters {
struct ShaderManager {
    virtual void unk00();
    virtual int GetShaderVersion();
};

struct HAL {
    uint8_t pad[0x358];
    ShaderManager inner;
};

struct Filter {
    uint8_t pad[0x10];
    int Type;
};

struct List;

int Scaleform_Render_FilterSet_GetFilterCount(List* list);
Filter* Scaleform_Render_FilterSet_GetFilter(List* list, int index);

struct FilterPrimitive {
    uint8_t pad[0x50];
    List* pFilters;
};

bool Scaleform_Render_D3D1x_HAL_shouldRenderFilters(HAL* obj, FilterPrimitive* prim)
{
    if (obj->inner.GetShaderVersion() >= 2)
        return true;

    List* list = prim->pFilters;
    uint32_t count = (uint32_t)Scaleform_Render_FilterSet_GetFilterCount(list);
    for (uint32_t i = 0; i < count; i++)
    {
        if (Scaleform_Render_FilterSet_GetFilter(list, (int)i)->Type == 8)
            return true;
    }
    return false;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_shouldRenderFilters

// @f4 0x1421559c0  Scaleform/render/Render_HAL.h:769
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_HAL_shouldRenderFilters()
{
    return true;
}

// @f4 0x1421559d0  Scaleform/render/Render_HAL.h:484
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_HAL_shouldRenderTargetBlend()
{
    return true;
}

// @f4 0x1421559e0  Scaleform/render/render_shaderhal.h:1094
namespace ns_Scaleform_Render_ShaderHAL_shutdownHAL {
// src: PC_PDB_2019 0x1421559e0
namespace Scaleform {

class RefCountVImpl
{
public:
    void Scaleform_RefCountImpl_Release(); // RefCountVImpl::Release (non-virtual)
};

namespace Render {

struct ShaderObject
{
    char pad[0x10];
    RefCountVImpl* pProg; // +0x10
    void Shutdown()
    {
        if (pProg)
            pProg->Scaleform_RefCountImpl_Release();
        pProg = 0;
    }
};

class HAL
{
public:
    virtual ~HAL();
protected:
    virtual bool shutdownHAL();
};

namespace D3D1x { class ShaderManager; class ShaderInterface; }

template <class SManager, class SInterface> class ShaderHAL : public HAL
{
public:
    char pad08[0x38650];
    ShaderObject* VertexShaders[3];  // +0x38658
    ShaderObject* PixelShaders[3];   // +0x38670
protected:
    virtual bool shutdownHAL();
};

template <class SManager, class SInterface> bool ShaderHAL<SManager, SInterface>::shutdownHAL()
{
    if (!HAL::shutdownHAL())
        return false;
    for (unsigned int i = 0; i < 3; ++i)
    {
        if (VertexShaders[i])
            VertexShaders[i]->Shutdown();
        VertexShaders[i] = 0;
        if (PixelShaders[i])
            PixelShaders[i]->Shutdown();
        PixelShaders[i] = 0;
    }
    return true;
}

template class ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>;

} }
}   // namespace ns_Scaleform_Render_ShaderHAL_shutdownHAL

// @f4 0x142b160b0  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_HAL()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
