// Functions of Scaleform/gfx/GFx_ImageCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <math.h>

// @f4 0x1422fcdb4
namespace Scaleform {
namespace GFx {

struct ImageFileHandlerRegistryPrimaryBase {
    virtual ~ImageFileHandlerRegistryPrimaryBase();
    char pad[0x10];
};

struct ImageFileHandlerRegistrySecondaryBase {
    virtual ~ImageFileHandlerRegistrySecondaryBase();
};

class ImageFileHandlerRegistry : public ImageFileHandlerRegistryPrimaryBase, public ImageFileHandlerRegistrySecondaryBase {
public:
    // src: RTTI 0x1422fcdb4
    virtual ~ImageFileHandlerRegistry();
};

} // namespace GFx
} // namespace Scaleform

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<Scaleform::GFx::ImageFileHandlerRegistry>();

// @f4 0x1422fcdc0
namespace ns_Scaleform_GFx_ImageCreator_scalar_deleting_dtor {
struct ImageCreator;
struct MemoryHeap;

struct ImageCreator
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* pTextureManager; // +0x18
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
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_ImageCreator_scalar_deleting_dtor(ImageCreator* apArg1, int apArg2)
{
    if (apArg1->pTextureManager != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pTextureManager, apArg2);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageCreator_scalar_deleting_dtor

// @f4 0x1422fce20
namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_scalar_deleting_dtor {
struct ImageFileHandlerRegistry;
struct MemoryHeap;

struct ImageFileHandlerRegistry
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* Handlers_Data_Data; // +0x20
    void* Scaleform_GFx_ImageFileHandlerRegistry_scalar_deleting_dtor(int apArg2);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit() throw();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void* Free(void*);
};

extern MemoryHeap* __restrict Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char Scaleform_Render_ImageFileHandlerRegistry_vftable[];
void* Scaleform_RefCountImplCore_dtor(void*);

void* ImageFileHandlerRegistry::Scaleform_GFx_ImageFileHandlerRegistry_scalar_deleting_dtor(int apArg2)
{
    this->m18 = Scaleform_Render_ImageFileHandlerRegistry_vftable;
    if ((&this->Handlers_Data_Data)[0] != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free((this->Handlers_Data_Data));
    }
    this->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(this);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_scalar_deleting_dtor

// @f4 0x1422fcea0  Scaleform/gfx/GFx_ImageCreator.cpp:154
struct SourceData
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Param
{
    uint32_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct Target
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
    virtual void unk60(Param* param);
};

void Scaleform_GFx_ImageCreator_CreateImage(Holder* holder, SourceData* source, Target* target)
{
    Param param;
    param.unk08 = source->unk08;
    param.unk00 = source->unk10;
    param.unk18 = 0;
    param.unk10 = holder->unk18;
    param.unk20 = (source->unk14 == 3) ? 9 : 0;
    target->unk60(&param);
}

// @f4 0x1422fd360  Scaleform/gfx/GFx_ImageCreator.cpp:53
// Name unknown; returns zero.
int Scaleform_GFx_ImageCreator_LoadProtocolImage()
{
    return 0;
}
