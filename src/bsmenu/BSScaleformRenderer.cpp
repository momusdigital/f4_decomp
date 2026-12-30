// Functions of bsmenu/BSScaleformRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "enums/Scaleform_Render_RBGenericImpl.h"

// @f4 0x1422e71b0  bsmenu/BSScaleformRenderer.cpp:32
namespace ns_SFRenderBufferManager_ctor {
struct SFRenderBufferManager;

struct SFRenderBufferManager
{
	void** pVtable;
};

extern void* SFRenderBufferManager_vftable[];
void Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor(SFRenderBufferManager*, unsigned int, unsigned int, unsigned int);

SFRenderBufferManager* SFRenderBufferManager_ctor(SFRenderBufferManager* apThis)
{
	Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor(apThis, Scaleform::Render::RBGenericImpl::DSSM_None, 0, 0);
	apThis->pVtable = SFRenderBufferManager_vftable;
	return apThis;
}
}   // namespace ns_SFRenderBufferManager_ctor

// @f4 0x1422e7200  bsmenu/BSScaleformRenderer.cpp:44
namespace ns_SFRenderBufferManager_EndFrame {
// SFRenderBufferManager owns the Scaleform render buffer manager at offset 0;
// the render-mode flags live at offset 0x20.
struct SFRenderBufferManager {
    uint8_t reserved[0x20];
    uint64_t flags;
};

// Scaleform::Render::RBGenericImpl::RenderBufferManager::EndFrame
void Scaleform_Render_RBGenericImpl_RenderBufferManager_EndFrame(SFRenderBufferManager* self);
// UI::QUseLargeCacheRenderMode
bool UI_QUseLargeCacheRenderMode(const uint32_t* data);

extern uint8_t bScaleformLargeCacheModeAllowed_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void SFRenderBufferManager_EndFrame(SFRenderBufferManager* self)
{
    Scaleform_Render_RBGenericImpl_RenderBufferManager_EndFrame(self);

    // Only query the UI instance once it is initialized and present.
    int useLargeCache = bScaleformLargeCacheModeAllowed_uValue_str != 0 && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer != nullptr
                     && UI_QUseLargeCacheRenderMode(static_cast<const uint32_t*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer));
    self->flags = static_cast<uint8_t>(useLargeCache) ? 0xFD8000u : 0u;
}
}   // namespace ns_SFRenderBufferManager_EndFrame

// @f4 0x1422e7250  bsmenu/BSScaleformRenderer.cpp:54
struct Manager;

extern bool bScaleformLargeCacheModeAllowed_uValue_str;
extern Manager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

bool UI_QUseLargeCacheRenderMode(Manager* manager);

// True when the feature is enabled, the manager exists, and the manager's check passes.
bool SFRenderBufferManager_UseLargeCacheReusePolicy()
{
    return bScaleformLargeCacheModeAllowed_uValue_str && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer && UI_QUseLargeCacheRenderMode(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
}

// @f4 0x1422e7290  bsmenu/BSScaleformRenderer.cpp:24
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void a7();
    virtual void a8();
    virtual void a9();
    virtual void a10();
    virtual void a11();
    virtual void a12();
    virtual void a13();
    virtual void a14();
    virtual void a15();
    virtual void a16();
    virtual void a17();
    virtual void a18();
    virtual void a19();
    virtual void a20();
    virtual void a21();
    virtual void a22();
    virtual void a23();
    virtual void a24();
    virtual void a25();
    virtual void a26();
    virtual void a27();
    virtual void a28();
    virtual void a29();
    virtual void a30();
    virtual void a31();
    virtual void a32();
    virtual void a33();
    virtual void a34();
    virtual void a35();
    virtual void a36();
    virtual void a37();
    virtual void a38();
    virtual void a39();
    virtual void a40();
    virtual void a41();
    virtual void a42();
    virtual void a43();
    virtual void a44();
    virtual void a45();
    virtual void a46();
    virtual void a47();
    virtual void a48();
    virtual void a49();
    virtual void a50();
    virtual void a51();
    virtual void a52();
    virtual void a53();
    virtual void a54();
    virtual void a55();
    virtual void a56();
    virtual void a57();
    virtual void a58();
    virtual void a59();
    virtual void a60();
    virtual void target();
};
struct Obj {
    char m_pad[0x60];
    Base* m_obj;
};

void BSScaleformRenderer_GetTextureManager(Obj* self) { self->m_obj->target(); }

// @f4 0x1422e72a0
namespace ns_SFRenderBufferManager_scalar_deleting_dtor {
extern const void* const SFRenderBufferManager_vftable[];
void Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor(void* object);
typedef void (*FreeObjectStorage)(void*, void*);
extern void* Scaleform_Memory_pGlobalHeap;

// src: RTTI SFRenderBufferManager; REASONED; destroys the object and conditionally releases its storage.
void* DeleteSFRenderBufferManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = SFRenderBufferManager_vftable;
    Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor(object);
    if (flags & 1) {
        void* allocator = Scaleform_Memory_pGlobalHeap;
        auto methods = *static_cast<FreeObjectStorage**>(allocator);
        methods[12](allocator, object);
    }
    return object;
}
}   // namespace ns_SFRenderBufferManager_scalar_deleting_dtor
