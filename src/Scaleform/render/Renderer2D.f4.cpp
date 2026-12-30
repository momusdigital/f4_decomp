// Functions of Scaleform/render/Renderer2D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142141f90  Scaleform/render/Renderer2D.cpp:28
// src: PC_PDB_2019 0x142141f90 Scaleform::Render::Renderer2D::Renderer2D(HAL*) (symbols file); stand-in class keeps the FUN_ name

extern const void* const Scaleform_RefCountImplCore_vftable[];   // Scaleform::RefCountImplCore vftable
extern const void* const Scaleform_Render_Renderer2D_vftable[];   // Renderer2D vftable

// Scaleform::AllocInfo (release build: stat id only)
struct LocalAllocInfo
{
    unsigned StatId;
    LocalAllocInfo(unsigned statId) : StatId(statId) {}
};

// Scaleform::MemoryHeap; AllocAutoHeap is vftable slot 14
class MemoryHeap
{
public:
    virtual void Slot00() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Realloc() = 0;
    virtual void Free(void* ptr) = 0;
    virtual void Slot0D() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const LocalAllocInfo* info) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render {

class HAL;

class Renderer2DImpl
{
public:
    Renderer2DImpl(HAL* hal);
    // auto-heap new: allocates from the heap that owns addr (StatRender_Mem)
    void* operator new(size_t sz, const void* addr)
    {
        LocalAllocInfo info(0x41);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, sz, &info);
    }
    void operator delete(void* p, const void*) { Scaleform_Memory_pGlobalHeap->Free(p); }
    void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
private:
    uint8_t Data[0xe68];
};

}}

// Scaleform::RefCountImplCore with its vftable pointer spelled out
struct LocalRefCountImplCore
{
    const void* vt;
    volatile int RefCount;
    LocalRefCountImplCore() : vt(Scaleform_RefCountImplCore_vftable), RefCount(1) {}
    ~LocalRefCountImplCore();
};

// Scaleform::Render::Renderer2D
class Scaleform_Render_Renderer2D_ctor : public LocalRefCountImplCore
{
public:
    Scaleform_Render_Renderer2D_ctor(Scaleform::Render::HAL* hal);
private:
    Scaleform::Render::Renderer2DImpl* pImpl;
};

Scaleform_Render_Renderer2D_ctor::Scaleform_Render_Renderer2D_ctor(Scaleform::Render::HAL* hal)
{
    vt = Scaleform_Render_Renderer2D_vftable;
    pImpl = new (this) Scaleform::Render::Renderer2DImpl(hal);
}
