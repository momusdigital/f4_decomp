// Functions of Scaleform/render/Renderer2D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"

// @f4 0x142142040  Scaleform/render/Renderer2D.cpp:34
namespace ns_Scaleform_Render_Renderer2D_dtor {
struct Renderer2D;
struct Renderer2DImpl;

struct Renderer2D
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Renderer2DImpl* pImpl; // +0x10
};

struct Renderer2DImpl
{
    virtual void vf0(int);
};

extern unsigned char Scaleform_Render_Renderer2D_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_Renderer2D_dtor(Renderer2D* apArg1)
{
    apArg1->m0 = Scaleform_Render_Renderer2D_vftable;
    if (apArg1->pImpl != 0)
    {
        apArg1->pImpl->vf0(1);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_Renderer2D_dtor

// @f4 0x142142080  Scaleform/kernel/sf_memory.h:238
namespace ns_Scaleform_NewOverrideBase_65_operator_new {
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
    virtual void Free();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_65_operator_new(void* sz, void* adr)
{
    int tmp;
    tmp = 0x41;
    Scaleform_Memory_pGlobalHeap->vf14(adr, sz, &tmp);
}
}   // namespace ns_Scaleform_NewOverrideBase_65_operator_new

// @f4 0x142142100
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D

// @f4 0x142142140
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_65 {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_65(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_65

// @f4 0x142142180
namespace ns_Scaleform_Render_Renderer2D_scalar_deleting_dtor {
struct Renderer2D;
struct Renderer2DImpl;
struct MemoryHeap;

struct Renderer2D
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Renderer2DImpl* pImpl; // +0x10
};

struct Renderer2DImpl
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
extern unsigned char Scaleform_Render_Renderer2D_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_Renderer2D_scalar_deleting_dtor(Renderer2D* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_Renderer2D_vftable;
    if (apArg1->pImpl != 0)
    {
        apArg1->pImpl->vf0(1);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Renderer2D_scalar_deleting_dtor

// @f4 0x1421421e0  Scaleform/render/Renderer2D.cpp:88
namespace ns_Scaleform_Render_Renderer2D_BeginDisplay {
struct Object;
struct Renderer2D;

struct Object
{
    int m0; // +0x0
};

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void BeginDisplay(Object* apArg2);
};

void Scaleform_Render_Renderer2DImpl_BeginDisplay(void*, void*);

void Renderer2D::BeginDisplay(Object* backgroundColor)
{
    int tmp;
    void* value = pImpl;
    tmp = backgroundColor->m0;
    Scaleform_Render_Renderer2DImpl_BeginDisplay(value, &tmp);
}
}   // namespace ns_Scaleform_Render_Renderer2D_BeginDisplay

// @f4 0x142142230  Scaleform/render/Renderer2D.cpp:97
namespace ns_Scaleform_Render_Renderer2D_Display {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void Display();
};

void Scaleform_Render_Renderer2DImpl_Draw(void*);

void Renderer2D::Display()
{
    Scaleform_Render_Renderer2DImpl_Draw(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_Display

// @f4 0x142142240  Scaleform/render/Renderer2D.cpp:92
namespace ns_Scaleform_Render_Renderer2D_EndDisplay {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void EndDisplay();
};

void Scaleform_Render_Renderer2DImpl_EndDisplay(void*);

void Renderer2D::EndDisplay()
{
    Scaleform_Render_Renderer2DImpl_EndDisplay(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndDisplay

// @f4 0x142142250  Scaleform/render/Renderer2D.cpp:72
namespace ns_Scaleform_Render_Renderer2D_EndFrame {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void EndFrame();
};

void Scaleform_Render_Renderer2DImpl_EndFrame(void*);

void Renderer2D::EndFrame()
{
    Scaleform_Render_Renderer2DImpl_EndFrame(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndFrame

// @f4 0x142142260  Scaleform/render/Renderer2D.cpp:84
namespace ns_Scaleform_Render_Renderer2D_EndScene {
struct Renderer2D;
struct Renderer2DImpl;
struct HAL;

struct Renderer2D
{
    uint8_t pad0[0x10];
    Renderer2DImpl* pImpl; // +0x10
    void EndScene();
};

struct Renderer2DImpl
{
    uint8_t pad0[0x50];
    HAL* m50; // +0x50
};

struct HAL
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
};


void Renderer2D::EndScene()
{
    pImpl->m50->EndScene();
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndScene

// @f4 0x142142270  Scaleform/render/Renderer2DImpl.h:104
namespace ns_Scaleform_Render_Renderer2DImpl_EndScene {
struct Renderer2DImpl;
struct HAL;

struct Renderer2DImpl
{
    uint8_t pad0[0x50];
    HAL* m50; // +0x50
    void EndScene();
};

struct HAL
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
};


void Renderer2DImpl::EndScene()
{
    m50->EndScene();
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EndScene

// @f4 0x142142280  Scaleform/render/Renderer2D.cpp:76
namespace ns_Scaleform_Render_Renderer2D_FinishFrame {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void FinishFrame();
};

void Scaleform_Render_Renderer2DImpl_FinishFrame(void*);

void Renderer2D::FinishFrame()
{
    Scaleform_Render_Renderer2DImpl_FinishFrame(m10);
}
}   // namespace ns_Scaleform_Render_Renderer2D_FinishFrame

// @f4 0x142142290  Scaleform/render/Renderer2D.cpp:39
uint64_t Scaleform_Render_Renderer2D_GetContextNotify(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421422a0  Scaleform/render/Renderer2DImpl.h:88
namespace ns_Scaleform_Render_Renderer2DImpl_GetGlyphCache {
struct Renderer2DImpl;

struct Renderer2DImpl
{
    uint8_t pad0[0xdd8];
    void* mdd8; // +0xdd8
    void* GetGlyphCache();
};


void* Renderer2DImpl::GetGlyphCache()
{
    return mdd8;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetGlyphCache

// @f4 0x1421422b0  Scaleform/render/Renderer2D.cpp:53
namespace ns_Scaleform_Render_Renderer2D_GetGlyphCacheConfig {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render {

class GlyphCacheConfig
{
};

struct GlyphCacheHolder
{
    uint8_t unknown000[0x18];
    GlyphCacheConfig glyphCacheConfig;
};

struct Renderer2DImpl
{
    uint8_t unknown000[0xdd8];
    GlyphCacheHolder* glyphCacheHolder;
};

class Renderer2D
{
    uint8_t unknown000[0x10];

public:
    Renderer2DImpl* pImpl;

    GlyphCacheConfig* GetGlyphCacheConfig() const;
};

}}

Scaleform::Render::GlyphCacheConfig* Scaleform::Render::Renderer2D::GetGlyphCacheConfig() const
{
    GlyphCacheHolder* holder = pImpl->glyphCacheHolder;
    if (holder != nullptr)
        return &holder->glyphCacheConfig;
    return nullptr;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetGlyphCacheConfig

// @f4 0x1421422d0  Scaleform/render/Renderer2D.cpp:44
namespace ns_Scaleform_Render_Renderer2D_GetHAL {
struct Renderer2D;
struct Renderer2DImpl;

struct Renderer2D
{
    uint8_t pad0[0x10];
    Renderer2DImpl* pImpl; // +0x10
    void* GetHAL();
};

struct Renderer2DImpl
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};


void* Renderer2D::GetHAL()
{
    return pImpl->m50;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetHAL

// @f4 0x1421422e0  Scaleform/render/Renderer2DImpl.h:85
namespace ns_Scaleform_Render_Renderer2DImpl_GetHAL {
// src: PC_PDB_2019 0x1421422e0
namespace Scaleform {
namespace Render {

class HAL;

class Renderer2DImpl {
    unsigned char reserved[80];
public:
    HAL* pHal;
    HAL* GetHAL() const;
};

HAL* Renderer2DImpl::GetHAL() const { return pHal; }

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetHAL

// @f4 0x1421422f0  Scaleform/render/Renderer2D.cpp:49
namespace ns_Scaleform_Render_Renderer2D_GetMeshCacheConfig {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void GetMeshCacheConfig();
};

void Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig(void*);

void Renderer2D::GetMeshCacheConfig()
{
    Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetMeshCacheConfig

// @f4 0x142142300  Scaleform/render/Renderer2D.cpp:58
namespace ns_Scaleform_Render_Renderer2D_GetToleranceParams {
struct Renderer2D;
struct Renderer2DImpl;

struct Renderer2D
{
    uint8_t pad0[0x10];
    Renderer2DImpl* pImpl; // +0x10
    void* GetToleranceParams();
};

struct Renderer2DImpl
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
};


void* Renderer2D::GetToleranceParams()
{
    return &pImpl->mcd8;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetToleranceParams

// @f4 0x142142310  Scaleform/render/Renderer2DImpl.h:91
namespace ns_Scaleform_Render_Renderer2DImpl_GetToleranceParams {
struct Renderer2DImpl;

struct Renderer2DImpl
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
    void* GetToleranceParams();
};


void* Renderer2DImpl::GetToleranceParams()
{
    return &mcd8;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetToleranceParams

// @f4 0x142142320  Scaleform/render/Renderer2D.cpp:62
void Scaleform_Render_Renderer2D_SetToleranceParams(int64_t self,uint32_t *params)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 0x10);
  *(uint32_t *)(value1 + 0xcd8) = *params;
  *(uint32_t *)(value1 + 0xcdc) = params[1];
  *(uint32_t *)(value1 + 0xce0) = params[2];
  *(uint32_t *)(value1 + 0xce4) = params[3];
  *(uint32_t *)(value1 + 0xce8) = params[4];
  *(uint32_t *)(value1 + 0xcec) = params[5];
  *(uint32_t *)(value1 + 0xcf0) = params[6];
  *(uint32_t *)(value1 + 0xcf4) = params[7];
  *(uint32_t *)(value1 + 0xcf8) = params[8];
  *(uint32_t *)(value1 + 0xcfc) = params[9];
  *(uint32_t *)(value1 + 0xd00) = params[10];
  *(uint32_t *)(value1 + 0xd04) = params[0xb];
  *(uint32_t *)(value1 + 0xd08) = params[0xc];
  *(uint32_t *)(value1 + 0xd0c) = params[0xd];
  *(uint32_t *)(value1 + 0xd10) = params[0xe];
  *(uint32_t *)(value1 + 0xd14) = params[0xf];
  *(uint32_t *)(value1 + 0xd18) = params[0x10];
  *(uint32_t *)(value1 + 0xd1c) = params[0x11];
  return;
}

// @f4 0x1421423e0  Scaleform/render/Renderer2DImpl.h:92
void Scaleform_Render_Renderer2DImpl_SetToleranceParams(int64_t self,uint32_t *params)
{
  *(uint32_t *)(self + 0xcd8) = *params;
  *(uint32_t *)(self + 0xcdc) = params[1];
  *(uint32_t *)(self + 0xce0) = params[2];
  *(uint32_t *)(self + 0xce4) = params[3];
  *(uint32_t *)(self + 0xce8) = params[4];
  *(uint32_t *)(self + 0xcec) = params[5];
  *(uint32_t *)(self + 0xcf0) = params[6];
  *(uint32_t *)(self + 0xcf4) = params[7];
  *(uint32_t *)(self + 0xcf8) = params[8];
  *(uint32_t *)(self + 0xcfc) = params[9];
  *(uint32_t *)(self + 0xd00) = params[10];
  *(uint32_t *)(self + 0xd04) = params[0xb];
  *(uint32_t *)(self + 0xd08) = params[0xc];
  *(uint32_t *)(self + 0xd0c) = params[0xd];
  *(uint32_t *)(self + 0xd10) = params[0xe];
  *(uint32_t *)(self + 0xd14) = params[0xf];
  *(uint32_t *)(self + 0xd18) = params[0x10];
  *(uint32_t *)(self + 0xd1c) = params[0x11];
  return;
}

// @f4 0x142b16070  Scaleform/kernel/sf_array.h:61
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Renderer2D()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
