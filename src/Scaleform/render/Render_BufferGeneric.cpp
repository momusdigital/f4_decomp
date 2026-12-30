// Functions of Scaleform/render/Render_BufferGeneric in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>
#include "enums/Scaleform_Render_RBGenericImpl.h"

// @f4 0x14233cc70  Scaleform/render/Render_BufferGeneric.cpp:89
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor {
struct RenderBufferManager;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct RenderBufferManager
{
    void* volatile m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    void* volatile m10; // +0x10
    void* volatile m18; // +0x18
    void* volatile m20; // +0x20
    void* volatile m28; // +0x28
    void* volatile m30; // +0x30
    volatile int m38; // +0x38
    volatile unsigned char m3c; // +0x3c
    uint8_t pad3d[0x3];
    volatile int m40; // +0x40
    uint8_t pad44[0x4];
    volatile unsigned char m48; // +0x48
};

struct Object2
{
    void* volatile m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x7];
    void* m68; // +0x68
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

struct Object8
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_RBGenericImpl_RenderBufferManager_vftable[];

void* Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor(RenderBufferManager* apArg1, int depthStencilSizeMode, void* memReuseLimit, void* memAbsoluteLimit)
{
    apArg1->m0 = Scaleform_RefCountImplCore_vftable;
    apArg1->m8 = 1;
    apArg1->m0 = Scaleform_Render_RBGenericImpl_RenderBufferManager_vftable;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    apArg1->m3c = 0;
    (&apArg1->m18)[0] = memReuseLimit;
    apArg1->m28 = memAbsoluteLimit;
    apArg1->m40 = depthStencilSizeMode;
    Object2* sub = (Object2*)&apArg1->m48;
    Object3* sub2 = (Object3*)&sub->m10;
    sub2->m0 = &sub->m10;
    sub->m18 = sub2;
    Object4* sub3 = (Object4*)&sub->m20;
    sub3->m0 = &sub->m20;
    sub->m28 = sub3;
    Object5* sub4 = (Object5*)&sub->m30;
    sub4->m0 = &sub->m30;
    sub->m38 = sub4;
    Object6* sub5 = (Object6*)&sub->m40;
    sub5->m0 = &sub->m40;
    sub->m48 = sub5;
    Object7* sub6 = (Object7*)&sub->m50;
    sub6->m0 = &sub->m50;
    sub->m58 = sub6;
    Object8* sub7 = (Object8*)&sub->m60;
    sub7->m0 = &sub->m60;
    sub->m68 = sub7;
    sub->m0 = sub;
    sub->m8 = sub;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_ctor

// @f4 0x14233cd00
namespace ns_Scaleform_Render_RenderBufferManager_ctor {
struct RenderBufferManager
{
	void** pVtable;
	volatile unsigned int u8;
};
extern void* Scaleform_RefCountImplCore_vftable[];
extern void* Scaleform_Render_RenderBufferManager_vftable[];

RenderBufferManager* Scaleform_Render_RenderBufferManager_ctor(RenderBufferManager* apThis)
{
	apThis->pVtable = Scaleform_RefCountImplCore_vftable;
	apThis->u8 = 1;
	apThis->pVtable = Scaleform_Render_RenderBufferManager_vftable;
	return apThis;
}
}   // namespace ns_Scaleform_Render_RenderBufferManager_ctor

// @f4 0x14233cdb0  Scaleform/kernel/SF_RefCount.h:422
namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor {
struct Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor_Object;
void Scaleform_RefCountImpl_Release(Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor_Ptr
{
    Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor_Object* object;
    void Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor();
};

void Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor_Ptr::Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor()
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_dtor

// @f4 0x14233cdc0
void Scaleform_RefCountImplCore_dtor();

void Scaleform_RefCountBase_Scaleform_Render_RenderBufferManager_72_dtor(void)
{
    Scaleform_RefCountImplCore_dtor();
    return;
}

// @f4 0x14233cdd0
namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Render_RenderBuffer_vftable;

struct DepthStencilBuffer {
    void* vtable;
    uint8_t unk08[0x18];
    void* ptr20;
    uint8_t unk28[0x30];
    void* ptr58;
};

extern "C" void Scaleform_Render_RBGenericImpl_DepthStencilBuffer_dtor(DepthStencilBuffer* self)
{
    if (self->ptr58 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr58);
    }
    void* p = self->ptr20;
    self->vtable = &Scaleform_Render_RenderBuffer_vftable;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
        self->ptr20 = nullptr;
    }
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_dtor

// @f4 0x14233ce20  Scaleform/render/Render_BufferGeneric.cpp:93
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor {
// src: PC_PDB_2019 0x14233ce20

extern void* Scaleform_Render_RBGenericImpl_RenderBufferManager_vftable[];
extern void* Scaleform_Render_RenderBufferManager_vftable[];
extern void Scaleform_RefCountImpl_Release(void* pObject);
extern void Scaleform_RefCountImplCore_dtor(void* pSelf);

class RenderBufferManager;
extern void (*Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor_data)(RenderBufferManager*);

struct TextureManagerPtr {
    void* pObject;

    void Clear() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
        pObject = nullptr;
    }
};

class RenderBufferManager {
public:
    void** vftable;
    uint32_t refCount;
    uint32_t pad0c;
    TextureManagerPtr pTextureManager;
    uint64_t CtorReuseLimit;
    uint64_t ReuseLimit;
    uint64_t AbsoluteLimit;
    uint64_t AllocSize;
    uint32_t DefImageFormat;

    void Destroy() {
        Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor_data(this);
        DefImageFormat = 0;
        pTextureManager.Clear();
    }

    void Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor();
};

void RenderBufferManager::Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor() {
    vftable = Scaleform_Render_RBGenericImpl_RenderBufferManager_vftable;
    Destroy();
    vftable = Scaleform_Render_RenderBufferManager_vftable;
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor

// @f4 0x14233ce80
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_dtor {
// The vtable installed on this object during destruction (src: RTTI/vtable reference).
extern "C" char Scaleform_Render_RenderBuffer_vftable;

// Scaleform RefCount release (bound by address in the shared symbol map).
extern "C" void Scaleform_RefCountImpl_Release(void* object);
// Scaleform RefCountImplCore destructor (bound by address).
extern "C" void Scaleform_RefCountImplCore_dtor(void* object);

// A reference-counted Scaleform object: the first virtual slot is its destructor.
// src: Scaleform vtable layout.
struct RenderTargetData {
    virtual void destroy(int flag) = 0;  // slot 0: virtual destructor, flag 1 = delete
};

// The target object. Named fields are placed at their real offsets.
// src: RTTI / vtable references in the executable.
struct RenderTarget {
    void* vptr;                 // 0x00
    uint64_t field08;           // 0x08
    uint64_t field10;           // 0x10
    uint64_t field18;           // 0x18
    RenderTargetData* child;          // 0x20
    uint64_t field28;           // 0x28
    uint64_t field30;           // 0x30
    uint64_t field38;           // 0x38
    uint64_t field40;           // 0x40
    uint64_t field48;           // 0x48
    uint64_t field50;           // 0x50
    uint64_t field58;           // 0x58
    uint64_t field60;           // 0x60
    RenderTargetData* member;         // 0x68
};

// Release the owned references and install this object's vtable before the
// base RefCountImplCore destructor runs.
void Scaleform_Render_RBGenericImpl_RenderTarget_dtor(RenderTarget* self)
{
    RenderTargetData* member = self->member;
    if (member)
        Scaleform_RefCountImpl_Release(member);

    RenderTargetData* child = self->child;
    self->vptr = &Scaleform_Render_RenderBuffer_vftable;
    if (child) {
        child->destroy(1);
        self->child = 0;
    }
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_dtor

// @f4 0x14233ced0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_operator_assign {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_operator_assign(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_operator_assign(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilSurface_operator_assign

// @f4 0x14233cf20
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_RenderBufferManager {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_RenderBufferManager(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_RenderBufferManager

// @f4 0x14233cf60
namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Render_RenderBuffer_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct DepthStencilBuffer {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

extern "C" DepthStencilBuffer* Scaleform_Render_RBGenericImpl_DepthStencilBuffer_scalar_deleting_dtor(DepthStencilBuffer* self, uint32_t flags)
{
    void* p58 = self->unk58;
    if (p58 != nullptr) {
        Scaleform_RefCountImpl_Release(p58);
    }
    void* p20 = self->unk20;
    self->vtable = &Scaleform_Render_RenderBuffer_vftable;
    if (p20 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p20);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p20, 1);
        self->unk20 = nullptr;
    }
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_scalar_deleting_dtor

// @f4 0x14233cfd0
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_scalar_deleting_dtor {
// Scaleform::Render::RBGenericImpl::RenderBufferManager::`scalar deleting destructor'  // src: PC_PDB_2019 0x14233cfd0

extern "C" {
extern const unsigned char Scaleform_Render_RenderBufferManager_vftable[];  // RenderBufferManager vftable  // src: PDB 1.10.155
extern const unsigned char Scaleform_Render_RBGenericImpl_RenderBufferManager_vftable[];  // RBGenericImpl::RenderBufferManager vftable  // src: PDB 1.10.155
extern void (*Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor_data)(void* manager); // Reset  // src: PDB 1.10.155
extern void Scaleform_RefCountImpl_Release(void* object);     // Scaleform::RefCountVImpl::Release  // src: PDB 1.10.155
extern void Scaleform_RefCountImplCore_dtor(void* manager);    // ~RefCountImplCore  // src: PDB 1.10.155
}

struct GlobalHeapVtbl {
    void* reserved[12];
    void (*Free)(void* heap, void* object);  // src: reasoned
};

struct GlobalHeap {
    GlobalHeapVtbl* vtbl;
};

extern "C" GlobalHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap  // src: PDB 1.10.155

struct RenderBufferManager {
    void** volatile vftable;          // 0x00
    void* unk08;                      // 0x08
    void* volatile textureManager;    // 0x10
    unsigned __int64 ctorReuseLimit;  // 0x18
    unsigned __int64 reuseLimit;      // 0x20
    unsigned __int64 absoluteLimit;   // 0x28
    unsigned __int64 allocSize;       // 0x30
    volatile int defImageFormat;      // 0x38
};

RenderBufferManager* Scaleform_Render_RBGenericImpl_RenderBufferManager_scalar_deleting_dtor(RenderBufferManager* manager, unsigned int flags)
{
    manager->vftable = (void**)Scaleform_Render_RBGenericImpl_RenderBufferManager_vftable;
    Scaleform_Render_RBGenericImpl_RenderBufferManager_dtor_data(manager);
    manager->defImageFormat = 0;
    void* texture = manager->textureManager;
    if (texture)
        Scaleform_RefCountImpl_Release(texture);
    manager->textureManager = nullptr;
    manager->vftable = (void**)Scaleform_Render_RenderBufferManager_vftable;
    Scaleform_RefCountImplCore_dtor(manager);
    if ((unsigned char)flags & 1)
        Scaleform_Memory_pGlobalHeap->vtbl->Free(Scaleform_Memory_pGlobalHeap, manager);
    return manager;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_scalar_deleting_dtor

// @f4 0x14233d050
namespace ns_Scaleform_Render_RenderBufferManager_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_RenderBufferManager_vftable;

struct RenderBufferManager {
    void* vtable;
};

extern "C" RenderBufferManager* Scaleform_Render_RenderBufferManager_scalar_deleting_dtor(RenderBufferManager* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_RenderBufferManager_vftable;
    Scaleform_RefCountImplCore_dtor(self);
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vt = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFn)(void*, void*);
        FreeFn fn = reinterpret_cast<FreeFn>(vt[0x60 / 8]);
        fn(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_RenderBufferManager_scalar_deleting_dtor

// @f4 0x14233d0a0
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_scalar_deleting_dtor {
uint64_t Scaleform_RefCountImplCore_dtor(uint64_t);
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class RenderTargetData {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern unsigned char Scaleform_Render_RenderBuffer_vftable[];
extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_Render_RBGenericImpl_RenderTarget_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_Render_RenderBuffer_vftable);
    if (!(value291 == 0)) {
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value291);
        reinterpret_cast<RenderTargetData*>(value291)->Invoke(1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    }
    Scaleform_RefCountImplCore_dtor(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value801 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value901 = *reinterpret_cast<const uint64_t*>(value801);
        reinterpret_cast<MemoryHeap*>(value801)->Invoke(arg1);
    }
    return arg1;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_scalar_deleting_dtor

// @f4 0x14233d110  Scaleform/render/Render_BufferGeneric.cpp:587
namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_AddRef {
struct DepthStencilBuffer
{
    int unk00;
    int unk04;
    int unk08;
};
void Scaleform_Render_RBGenericImpl_DepthStencilBuffer_AddRef(DepthStencilBuffer* record)
{
    ++record->unk08;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_AddRef

// @f4 0x14233d120  Scaleform/render/Render_BufferGeneric.cpp:544
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_AddRef {
struct RenderTarget
{
    int unk00;
    int unk04;
    int unk08;
};
void Scaleform_Render_RBGenericImpl_RenderTarget_AddRef(RenderTarget* record)
{
    ++record->unk08;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_AddRef

// @f4 0x14233d130  Scaleform/render/render_types2d.h:90
// src: REASONED returns the low 32 bits of the product of the two components.
uint32_t MultiplyTwoComponents(const uint32_t* components) {
    return components[1] * components[0];
}

// @f4 0x14233d140  Scaleform/render/Render_BufferGeneric.cpp:124
void Scaleform_Render_RBGenericImpl_RenderBufferManager_evictOverReuseLimit(void*, int);

void Scaleform_Render_RBGenericImpl_RenderBufferManager_BeginFrame(void* apArg1)
{
    Scaleform_Render_RBGenericImpl_RenderBufferManager_evictOverReuseLimit(apArg1, Scaleform::Render::RBGenericImpl::RBCL_Reuse_LRU);
    Scaleform_Render_RBGenericImpl_RenderBufferManager_evictOverReuseLimit(apArg1, Scaleform::Render::RBGenericImpl::RBCL_LRU);
}

// @f4 0x14233d180  Scaleform/kernel/SF_RefCount.h:521
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Ptr_Scaleform_Render_TextureManager_Clear(void** param) {
    void* sub_ptr = *param;
    if (sub_ptr != nullptr) {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    *param = nullptr;
}

// @f4 0x14233d470  Scaleform/render/Render_BufferGeneric.cpp:183
// An object whose work needs the pointer at +0x10.
struct Guarded
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	void* m_data;   // 10

	int Scaleform_Render_RBGenericImpl_RenderBufferManager_CreateRenderTarget();
	int Scaleform_Render_RBGenericImpl_RenderBufferManager_createRenderTarget();
};

// Zero when there is no data, otherwise what Scaleform_Render_RBGenericImpl_RenderBufferManager_createRenderTarget returns.
int Guarded::Scaleform_Render_RBGenericImpl_RenderBufferManager_CreateRenderTarget()
{
	if (!m_data)
		return 0;
	return Scaleform_Render_RBGenericImpl_RenderBufferManager_createRenderTarget();
}

// @f4 0x14233d680  Scaleform/render/Render_BufferGeneric.cpp:115
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_Destroy {
void Scaleform_RefCountImpl_Release(void* object);

// An owned child released through Scaleform_RefCountImpl_Release.
struct Child
{
    void Release()
    {
        if (object)
        {
            Scaleform_RefCountImpl_Release(object);
        }
        object = NULL;
    }

    void* object;
};

struct RenderBufferManager
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Reset(); // slot 5

    void Scaleform_Render_RBGenericImpl_RenderBufferManager_Destroy();

    void*    unk08;
    Child child; // 0x10
    uint8_t  unk18[0x20];
    uint32_t count; // 0x38
};

// Resets, clears the count and releases the child.
void RenderBufferManager::Scaleform_Render_RBGenericImpl_RenderBufferManager_Destroy()
{
    Reset();
    count = 0;
    child.Release();
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_Destroy

// @f4 0x14233d6c0  Scaleform/render/Render_BufferGeneric.cpp:131
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_EndFrame {
struct RenderBufferManager;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;
struct Object14;
struct Object15;
struct Object16;
struct Object17;

struct RenderBufferManager
{
    uint8_t pad0[0x58];
    unsigned char m58;
    uint8_t pad59[0xf];
    unsigned char m68;
    uint8_t pad69[0xf];
    unsigned char m78;
    uint8_t pad79[0xf];
    unsigned char m88;
    uint8_t pad89[0xf];
    unsigned char m98;
    uint8_t pad99[0xf];
    unsigned char ma8;
};

struct Object2
{
    Object4* m0;
    Object5* m8;
};

struct Object3
{
    Object12* m0;
    Object6* m8;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    void* m0;
};

struct Object7
{
    Object9* m0;
    Object10* m8;
};

struct Object8
{
    uint8_t pad0[0x8];
    Object11* m8;
};

struct Object9
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object10
{
    void* m0;
};

struct Object11
{
    void* m0;
};

struct Object12
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object13
{
    Object15* m0;
    Object16* m8;
};

struct Object14
{
    uint8_t pad0[0x8];
    Object17* m8;
};

struct Object15
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object16
{
    void* m0;
};

struct Object17
{
    void* m0;
};

void Scaleform_Render_RBGenericImpl_RenderBufferManager_EndFrame(RenderBufferManager* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m58;
    Object3* value11 = (Object3*)&apArg1->m68;
    if (sub->m8 != (void*)sub)
    {
        Object5* value2 = sub->m8;
        Object4* value3 = sub->m0;
        sub->m8 = (Object5*)sub;
        sub->m0 = (Object4*)sub;
        value3->m8 = value11->m8;
        value2->m0 = value11;
        value11->m8->m0 = value3;
        value11->m8 = (Object6*)value2;
    }
    Object7* sub3 = (Object7*)&apArg1->m78;
    Object8* sub4 = (Object8*)&apArg1->m88;
    if (sub3->m8 != (void*)sub3)
    {
        Object10* value8 = sub3->m8;
        Object9* value7 = sub3->m0;
        sub3->m8 = (Object10*)sub3;
        sub3->m0 = (Object9*)sub3;
        value7->m8 = sub4->m8;
        value8->m0 = sub4;
        sub4->m8->m0 = value7;
        sub4->m8 = (Object11*)value8;
    }
    if ((void*)value11->m8 != value11)
    {
        Object6* value12 = value11->m8;
        Object12* value13 = value11->m0;
        value11->m8 = (Object6*)value11;
        value11->m0 = (Object12*)value11;
        value13->m8 = sub3->m8;
        value12->m0 = sub3;
        sub3->m8->m0 = value13;
        sub3->m8 = (Object10*)value12;
    }
    Object13* sub5 = (Object13*)&apArg1->m98;
    Object14* sub6 = (Object14*)((uint8_t*)apArg1 + 0xa8);
    if (sub5->m8 != (void*)sub5)
    {
        Object16* value16 = sub5->m8;
        Object15* value17 = sub5->m0;
        sub5->m8 = (Object16*)sub5;
        sub5->m0 = (Object15*)sub5;
        value17->m8 = sub6->m8;
        value16->m0 = sub6;
        sub6->m8->m0 = value17;
        sub6->m8 = (Object17*)value16;
    }
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_EndFrame

// @f4 0x14233d790  Scaleform/render/Render_BufferGeneric.h:276
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeE
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
};

void* Scaleform_Render_RBGenericImpl_CacheData_GetDepthStencilBuffer(LinkedNodeE* node)
{
    return node->unk10;
}

// @f4 0x14233d7a0  Scaleform/kernel/sf_list.h:145
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_List_GetFirst_RBGenericImpl(Getter* self) {
    return self->value08;
}

// @f4 0x14233d7b0  Scaleform/kernel/sf_list.h:146
namespace ns_Scaleform_List_GetLast_RBGenericImpl {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_List_GetLast_RBGenericImpl(const Object* object)
{
    return object->value;
}
}   // namespace ns_Scaleform_List_GetLast_RBGenericImpl

// @f4 0x14233d7c0  Scaleform/render/Render_BufferGeneric.h:270
namespace ns_Scaleform_Render_RBGenericImpl_CacheData_GetRenderTarget {
struct CacheData {
    void* f00;
    void* f08;
    void* value10;
    void* GetRenderTarget();
};

void* CacheData::GetRenderTarget() {
    return value10;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_CacheData_GetRenderTarget

// @f4 0x14233d7d0  Scaleform/render/Render_BufferGeneric.h:214
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_GetStatus {
struct RenderTarget
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
};
int Scaleform_Render_RBGenericImpl_RenderTarget_GetStatus(const RenderTarget* record)
{
    return record->unk70;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_GetStatus

// @f4 0x14233d7e0  Scaleform/render/Render_BufferGeneric.h:253
namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_GetSurface {
struct DepthStencilBuffer {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* value58;
};

void* Scaleform_Render_RBGenericImpl_DepthStencilBuffer_GetSurface(DepthStencilBuffer* self) {
    return self->value58;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_GetSurface

// @f4 0x14233d7f0  Scaleform/render/Render_BufferGeneric.h:213
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_GetTexture {
struct RenderTarget {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* value68;
};

void* Scaleform_Render_RBGenericImpl_RenderTarget_GetTexture(RenderTarget* self) {
    return self->value68;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_GetTexture

// @f4 0x14233d800  Scaleform/render/Render_BufferGeneric.cpp:99
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_Initialize {
namespace Scaleform {

typedef size_t UPInt;

// The reference count shared by Scaleform objects with virtual destructors.
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef() { Scaleform_RefCountImpl_AddRef(); }
    void Release() { Scaleform_RefCountImpl_Release(); }

    void Scaleform_RefCountImpl_AddRef();    // AddRef
    void Scaleform_RefCountImpl_Release();    // Release

    int RefCount;
};

// A strong reference.
template <class C>
class Ptr {
public:
    Ptr& operator=(C* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    C* pObject;
};

namespace Render {

enum ImageFormat {};

enum ImageUse { ImageUse_RenderTarget = 0x400 };

template <class T>
class Size {
public:
    bool IsEmpty() const { return Width == 0 && Height == 0; }

    T Width;
    T Height;
};

typedef Size<unsigned long> ImageSize;

class TextureManager : public RefCountVImpl {
public:
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool IsNonPow2Supported(ImageFormat format, unsigned int use);
};

// The base of the render target buffer managers.
class RenderBufferManager : public RefCountVImpl {
public:
    virtual bool Initialize(TextureManager* manager, ImageFormat format, const ImageSize& screenSize) = 0;
};

namespace RBGenericImpl {

enum DSSizeMode {};

enum { RBCacheLimit_ScreenSize = -1 };

// The generic render buffer manager: caches render targets up to a memory limit.
class RenderBufferManager : public Render::RenderBufferManager {
public:
    virtual bool Initialize(TextureManager* manager, ImageFormat format, const ImageSize& screenSize);

    Ptr<TextureManager> pTextureManager;
    UPInt CtorReuseLimit;
    UPInt ReuseLimit;
    UPInt AbsoluteLimit;
    UPInt AllocSize;
    ImageFormat DefImageFormat;
    bool RequirePow2;
    DSSizeMode DepthStencilSizeMode;
};

// Takes the texture manager and the default format, and sets the reuse limit from the screen size when asked to.
// src: PC_PDB_2019 0x14233d800
bool RenderBufferManager::Initialize(TextureManager* manager, ImageFormat format, const ImageSize& screenSize)
{
    pTextureManager = manager;
    DefImageFormat = format;
    RequirePow2 = !manager->IsNonPow2Supported(format, ImageUse_RenderTarget);
    ReuseLimit = (CtorReuseLimit == (UPInt)RBCacheLimit_ScreenSize) ? (screenSize.IsEmpty() ? 0 : screenSize.Height * screenSize.Width * 16) : CtorReuseLimit;
    return true;
}

}
}
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_Initialize

// @f4 0x14233d910  Scaleform/render/Render_BufferGeneric.cpp:42
namespace ns_Scaleform_Render_RBGenericImpl_MatchSize {
struct ImageSize {
    uint32_t width;
    uint32_t height;
};

inline bool FitsMostly(const ImageSize* target, const ImageSize* candidate) {
    uint32_t width = candidate->width;
    uint32_t targetWidth = target->width;
    if (width <= targetWidth) {
        uint32_t height = candidate->height;
        uint32_t targetHeight = target->height;
        if (height <= targetHeight) {
            return (targetHeight * targetWidth * 27) >> 5 <= height * width;
        }
    }
    return false;
}

// Compares candidate with target: mode 1 needs an exact match, mode 2 at least the target size, otherwise
// the candidate must fit inside target and cover at least 27/32 of its area.
bool Scaleform_Render_RBGenericImpl_MatchSize(void* type, int32_t sizeMode, const ImageSize* cachedSize, const ImageSize* size) {
    switch (sizeMode) {
    case Scaleform::Render::RBGenericImpl::DSSM_Exact:
        return size->width == cachedSize->width && size->height == cachedSize->height;
    case Scaleform::Render::RBGenericImpl::DSSM_EqualOrBigger:
        return cachedSize->width >= size->width && cachedSize->height >= size->height;
    default:
        return FitsMostly(cachedSize, size);
    }
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_MatchSize

// @f4 0x14233d980  Scaleform/kernel/sf_list.h:162
// Reasoned: a circular list node (next at 0x00, previous at 0x08); links a node in before this head.
struct Scaleform_List_PushFront_RBGenericImpl_Node
{
    void Scaleform_List_PushFront_RBGenericImpl(Scaleform_List_PushFront_RBGenericImpl_Node* node);

    Scaleform_List_PushFront_RBGenericImpl_Node* next; // 0x00
    Scaleform_List_PushFront_RBGenericImpl_Node* prev; // 0x08
};

void Scaleform_List_PushFront_RBGenericImpl_Node::Scaleform_List_PushFront_RBGenericImpl(Scaleform_List_PushFront_RBGenericImpl_Node* node)
{
    Scaleform_List_PushFront_RBGenericImpl_Node* last = prev;
    node->next = this;
    node->prev = last;
    prev->next = node;
    prev = node;
}

// @f4 0x14233d9a0  Scaleform/kernel/sf_list.h:198
void Scaleform_List_PushListToFront(uint64_t self, uint64_t src)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(src + 0x8);
    if (!(value1 == src)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(src);
        *reinterpret_cast<uint64_t*>(src + 0x8) = src;
        *reinterpret_cast<uint64_t*>(src) = src;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        *reinterpret_cast<uint64_t*>(value2 + 0x8) = value5;
        *reinterpret_cast<uint64_t*>(value1) = self;
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        *reinterpret_cast<uint64_t*>(value8) = value2;
        *reinterpret_cast<uint64_t*>(self + 0x8) = value1;
    }
}

// @f4 0x14233d9d0  Scaleform/render/Render_BufferGeneric.cpp:592
namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_Release {
// src: Scaleform GFx 4.3.28, Src/Render/Render_BufferGeneric.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x14233d9d0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushFront(ValueType* p)
    {
        p->pNext          =  Root.pNext;
        p->pPrev          = (ValueType*)&Root;
        Root.pNext->pPrev =  p;
        Root.pNext        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class TextureManager;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
}}
namespace Scaleform { namespace Render {
enum RenderBufferType
{
    RBuffer_None,
    RBuffer_Default,
    RBuffer_User,
    RBuffer_Temporary,
    RBuffer_Texture,
    RBuffer_DepthStencil,
    RBuffer_UserDepthStencil
};
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
    friend class RenderBufferManager;
public:
    class RenderTargetData : public NewOverrideBase<StatRender_TextureManager_Mem>
    {
    };
protected:
    const RenderBufferType Type;
    RenderBufferManager*   pManager;
    RenderTargetData*               pRenderTargetData;
    ImageSize              BufferSize;
};
class DepthStencilBuffer : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
namespace RBGenericImpl {
enum RBCacheListType
{
    RBCL_Uncached,
    RBCL_InUse,
    RBCL_ThisFrame,
    RBCL_PrevFrame,
    RBCL_LRU,
    RBCL_Reuse_ThisFrame,
    RBCL_Reuse_LRU,
    RBCL_ItemCount
};
enum DSSizeMode
{
    DSSM_None,
    DSSM_Exact,
    DSSM_EqualOrBigger
};
class DepthStencilBuffer;
class CacheData : public ListNode<CacheData>
{
public:
    RenderBuffer*   pBuffer;
    RBCacheListType ListType;
};
class RenderBufferManager : public Render::RenderBufferManager
{
    friend class DepthStencilBuffer;
protected:
    void pushFront(RBCacheListType ltype, CacheData* p)
    {
        p->ListType = ltype;
        BufferCache[ltype].PushFront(p);
    }
    void moveToFront(RBCacheListType ltype, CacheData* p)
    {
        p->RemoveNode();
        pushFront(ltype, p);
    }
    Ptr<TextureManager> pTextureManager;
    UPInt               CtorReuseLimit;
    UPInt               ReuseLimit, AbsoluteLimit;
    UPInt               AllocSize;
    ImageFormat         DefImageFormat;
    bool                RequirePow2;
    DSSizeMode          DepthStencilSizeMode;
    List<CacheData> BufferCache[RBCL_ItemCount];
};
class DepthStencilBuffer : public Render::DepthStencilBuffer, public CacheData
{
public:
    virtual void Release();
protected:
    RenderBufferManager* getManager() const { return (RenderBufferManager*)pManager; }
};
}}}
namespace Scaleform { namespace Render { namespace RBGenericImpl {
void DepthStencilBuffer::Release()
{
    RefCount--;
    if (RefCount > 0)
        return;
    if (Type == RBuffer_DepthStencil)
    {
        RBCacheListType newList = (ListType <= RBCL_ThisFrame) ?
                                  RBCL_Reuse_ThisFrame : RBCL_Reuse_LRU;
        getManager()->moveToFront(newList, this);
    }
    else
    {
        delete this;
    }
}
}}}
}   // namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_Release

// @f4 0x14233da60  Scaleform/render/Render_BufferGeneric.cpp:549
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_Release {
namespace Scaleform {
namespace Render {

class RenderBufferManagerBase;

class RenderTarget
{
public:
    virtual ~RenderTarget();
    virtual void Release();
    volatile int RefCount;              // 0x08
    int pad0c;
    int Type;                           // 0x10
    char pad14[0x18 - 0x14];
    RenderBufferManagerBase* pManager;  // 0x18
    char pad20[0x40 - 0x20];
};

namespace RBGenericImpl {

struct CacheData
{
    CacheData* pPrev;                   // 0x00
    CacheData* pNext;                   // 0x08
    RenderTarget* pBuffer;              // 0x10
    int Flags;                          // 0x18
    unsigned long long Size;            // 0x20
};

}

class RenderBufferManagerBase
{
public:
    char pad00[0x48];
    struct { RBGenericImpl::CacheData* pPrev; RBGenericImpl::CacheData* pNext; } BufferCache[8];   // 0x48
};

namespace RBGenericImpl {

enum RenderTargetStatus { RTS_Unknown, RTS_Locked, RTS_InUse, RTS_Dead };

class Texture;

class RenderTarget : public Render::RenderTarget, public CacheData
{
public:
    virtual void Release();

    Texture* pTexture;                  // 0x68
    int RTStatus;                       // 0x70
};

// src: PC_PDB_2019 0x14233da60
void RenderTarget::Release()
{
    if (--RefCount > 0)
        return;
    if (pBuffer->Type == 3 && RTStatus != RTS_Dead)
    {
        CacheData* data = this;
        const int ltype = (Flags > 2) + 5;
        RenderBufferManagerBase* mgr = pManager;
        data->pPrev->pNext = data->pNext;
        data->pNext->pPrev = data->pPrev;
        data->pPrev = (CacheData*)-1;
        data->pNext = (CacheData*)-1;
        data->Flags = ltype;
        CacheData* root = (CacheData*)&mgr->BufferCache[ltype];
        CacheData* next = root->pNext;
        data->pPrev = root;
        data->pNext = next;
        root->pNext->pPrev = data;
        root->pNext = data;
        RTStatus = RTS_Locked;
        return;
    }
    delete this;
}

}
}
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_Release

// @f4 0x14233db00  Scaleform/kernel/sf_list.h:49
namespace ns_Scaleform_ListNode_Scaleform_Render_RBGenericImpl_CacheData_RemoveNode {
struct ListNode {
    ListNode* prev;
    ListNode* next;
};

void Scaleform_ListNode_Scaleform_Render_RBGenericImpl_CacheData_RemoveNode(ListNode* node)
{
    node->prev->next = node->next;
    node->next->prev = node->prev;
    node->prev = (ListNode*)-1;
    node->next = (ListNode*)-1;
}
}   // namespace ns_Scaleform_ListNode_Scaleform_Render_RBGenericImpl_CacheData_RemoveNode

// @f4 0x14233db30  Scaleform/render/Render_BufferGeneric.cpp:155
void Scaleform_Render_RBGenericImpl_RenderBufferManager_evictAll(void*, int);

void Scaleform_Render_RBGenericImpl_RenderBufferManager_Reset(void* apArg1)
{
    Scaleform_Render_RBGenericImpl_RenderBufferManager_evictAll(apArg1, Scaleform::Render::RBGenericImpl::RBCL_ThisFrame);
    Scaleform_Render_RBGenericImpl_RenderBufferManager_evictAll(apArg1, Scaleform::Render::RBGenericImpl::RBCL_PrevFrame);
    Scaleform_Render_RBGenericImpl_RenderBufferManager_evictAll(apArg1, Scaleform::Render::RBGenericImpl::RBCL_LRU);
    Scaleform_Render_RBGenericImpl_RenderBufferManager_evictAll(apArg1, Scaleform::Render::RBGenericImpl::RBCL_Reuse_ThisFrame);
    Scaleform_Render_RBGenericImpl_RenderBufferManager_evictAll(apArg1, Scaleform::Render::RBGenericImpl::RBCL_Reuse_LRU);
}

// @f4 0x14233dbf0  Scaleform/render/Render_BufferGeneric.cpp:512
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_SetInUse {
// src: symbol map (?SetInUse@RenderTarget@RBGenericImpl@Render@Scaleform@@UEAAXW4RenderTargetUse@34@@Z)

namespace Scaleform {

template <class T>
struct ListNode
{
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
    }

    T* pPrev;
    T* pNext;
};

template <class T>
class List
{
public:
    void PushFront(T* p)
    {
        p->pNext = Root.pNext;
        p->pPrev = (T*)&Root;
        Root.pNext->pPrev = p;
        Root.pNext = p;
    }
    static void Remove(T* p)
    {
        p->RemoveNode();
        p->pPrev = (T*)(unsigned __int64)-1;
        p->pNext = (T*)(unsigned __int64)-1;
    }

    ListNode<T> Root;
};

namespace Render {

enum RenderTargetUse
{
    RTUse_Unused,
    RTUse_InUse,
    RTUse_Unused_Cacheable
};

enum RenderBufferType
{
    RBuffer_Default,
    RBuffer_User,
    RBuffer_Texture,
    RBuffer_Temporary
};

namespace RBGenericImpl {

enum RBCacheListType
{
    RBCL_Uncached,
    RBCL_InUse,
    RBCL_LRU,
    RBCL_Count
};

class RenderBufferManager;

struct CacheData : public ListNode<CacheData>
{
    void* pBuffer;              // 10
    RBCacheListType ListType;   // 18
};

class RenderBufferManager
{
public:
    void MoveToCacheList(CacheData* data, RBCacheListType type)
    {
        List<CacheData>::Remove(data);
        data->ListType = type;
        CacheLists[type].PushFront(data);
    }

    char unk00[0x48];
    List<CacheData> CacheLists[RBCL_Count];   // 48
};

class RenderTarget
{
public:
    virtual void SetInUse(RenderTargetUse use);

    char unk08[0x8];
    RenderBufferType Type;           // 10
    RenderBufferManager* pManager;   // 18
    char unk20[0x20];
    CacheData Cache;                 // 40
    char unk60[0x10];
    unsigned Unused;                 // 70
};

void RenderTarget::SetInUse(RenderTargetUse inUse)
{
    switch (inUse)
    {
    case RTUse_Unused:
    case RTUse_Unused_Cacheable:
        if (Type == RBuffer_Temporary && Cache.ListType < RBCL_LRU)
            pManager->MoveToCacheList(&Cache, RBCL_LRU);
        Unused = 1;
        break;
    case RTUse_InUse:
        if (Type == RBuffer_Temporary)
            pManager->MoveToCacheList(&Cache, RBCL_InUse);
        Unused = 0;
        break;
    }
}

}
}
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_SetInUse

// @f4 0x14233de60  Scaleform/render/Render_BufferGeneric.cpp:477
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_evictAll {
namespace Scaleform {

class Texture {
public:
    void Scaleform_RefCountImpl_Release();
};

namespace Render {

class RenderBufferManager {
public:
    virtual ~RenderBufferManager();
    uint64_t RefCount;
};

namespace RBGenericImpl {

enum RBCacheListType {
    RBCL_Uncached = 0,
    RBCL_InUse = 1,
    RBCL_Reuse_LRU = 2,
    RBCL_Reuse_LRU_2 = 3,
    RBCL_DepthStencil = 4,
    RBCL_Count = 7
};

struct TexturePtr {
    Texture* pObject;
    inline void Clear() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); pObject = 0; }
};

struct RenderTargetData {
    virtual ~RenderTargetData();
};

struct RenderBuffer {
    virtual ~RenderBuffer();
    volatile int32_t RefCount;
    int32_t Pad0C;
    int32_t Type;
    int32_t Pad14;
    void* pManager;
    RenderTargetData* pRenderTargetData;
    uint64_t Pad28[8];
    TexturePtr pTexture;
    int32_t Status;

    inline void Evict()
    {
        pTexture.Clear();
        if (pRenderTargetData) {
            delete pRenderTargetData;
            pRenderTargetData = 0;
        }
        Status = 3;
        if (RefCount == 0)
            delete this;
    }
};

struct CacheData {
    CacheData* pPrev;
    CacheData* pNext;
    RenderBuffer* pBuffer;
    int32_t ListType;
    int32_t Pad1C;
    size_t DataSize;

    inline void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<CacheData*>(-1);
        pNext = reinterpret_cast<CacheData*>(-1);
    }
};

struct CacheList {
    CacheData* pPrev;
    CacheData* pNext;

    inline bool IsEmpty() const
    {
        return pNext == reinterpret_cast<const CacheData*>(this);
    }

    inline CacheData* GetFirst() const
    {
        return pNext;
    }
};

class RenderBufferManager : public Scaleform::Render::RenderBufferManager {
public:
    void* pTextureManager;
    size_t CtorReuseLimit;
    size_t ReuseLimit;
    size_t AbsoluteLimit;
    size_t AllocSize;
    int32_t DefImageFormat;
    bool RequirePow2;
    int32_t DepthStencilSizeMode;
    CacheList BufferCache[7];

protected:
    inline void evict(CacheData* pdata)
    {
        pdata->RemoveNode();
        pdata->ListType = RBCL_Uncached;
        AllocSize -= pdata->DataSize;
        pdata->DataSize = 0;

        RenderBuffer* pbuffer = pdata->pBuffer;
        if (pbuffer->Type == 3) {
            pbuffer->pTexture.Clear();
            if (pbuffer->pRenderTargetData) {
                delete pbuffer->pRenderTargetData;
                pbuffer->pRenderTargetData = 0;
            }
            pbuffer->Status = 3;
            if (pbuffer->RefCount == 0)
                delete pbuffer;
        }
        else if (pbuffer->Type == 5)
        {
            RenderBuffer* p = pdata->pBuffer;
            delete p;
        }
    }

    void evictAll(RBCacheListType ltype);
};

// src: PC_PDB_2019 0x14233de60
void RenderBufferManager::evictAll(RBCacheListType ltype)
{
    while (!BufferCache[ltype].IsEmpty()) {
        evict(BufferCache[ltype].GetFirst());
    }
}

}
}
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_evictAll

// @f4 0x14233df60  Scaleform/render/Render_BufferGeneric.cpp:483
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_evictOverReuseLimit {
// src: PC_PDB_2019 0x14233df60 (declaration types; members are read and written at byte offsets)
// Scaleform::Render::RBGenericImpl::RenderBufferManager::evictOverReuseLimit(RBCacheListType) (symbols file)

// Scaleform::RefCountVImpl::Release
void Scaleform_RefCountImpl_Release(void*);

enum RenderBufferType
{
    RBuffer_None,
    RBuffer_Default,
    RBuffer_Temporary,
    RBuffer_Texture,
    RBuffer_User,
    RBuffer_DepthStencil
};

enum LocalRBCacheListType
{
    RBCL_Uncached = 0
};

// Scaleform::Render::RenderBuffer
class DepthStencilBuffer
{
public:
    virtual ~DepthStencilBuffer();

    RenderBufferType GetType() const { return Type; }

    volatile int RefCount;              // 0x08
    uint32_t unk0c;
    RenderBufferType Type;     // 0x10
};

// Scaleform::Render::RenderTargetData
class RenderTargetData
{
public:
    virtual ~RenderTargetData();
};

// Scaleform::Ptr<Texture>
struct TexturePtr
{
    void* pObject;
    void operator=(void* p)
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
        pObject = p;
    }
};

// Scaleform::Render::RBGenericImpl::RenderTarget
class LocalRenderTarget : public DepthStencilBuffer
{
public:
    void onEvict()
    {
        pTexture = 0;
        if (pRenderTargetData)
        {
            delete pRenderTargetData;
            pRenderTargetData = 0;
        }
        Status = 3;
        if (RefCount == 0)
            delete this;
    }

    uint8_t pad18[0x08];
    RenderTargetData* pRenderTargetData;   // 0x20
    uint8_t pad28[0x40];
    TexturePtr pTexture;                   // 0x68
    uint32_t Status;                                // 0x70
};

// Scaleform::Render::RBGenericImpl::CacheData
struct LocalCacheData
{
    LocalCacheData* pPrev;
    LocalCacheData* pNext;
    DepthStencilBuffer* pBuffer;     // 0x10
    LocalRBCacheListType ListType;  // 0x18
    size_t BufferSize;                  // 0x20

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (LocalCacheData*)(size_t)-1;
        pNext = (LocalCacheData*)(size_t)-1;
    }
};

// Scaleform::List<CacheData>
struct CacheList
{
    LocalCacheData* pPrev;
    LocalCacheData* pNext;

    LocalCacheData* GetLast() const { return pPrev; }
    bool IsNull(const LocalCacheData* p) const { return p == (const LocalCacheData*)this; }
};

// Scaleform::Render::RBGenericImpl::RenderBufferManager
class RenderBufferManager
{
public:
    void Scaleform_Render_RBGenericImpl_RenderBufferManager_evictOverReuseLimit(LocalRBCacheListType listType);

    void evict(LocalCacheData* p)
    {
        p->RemoveNode();
        p->ListType = RBCL_Uncached;
        TotalSize -= p->BufferSize;
        p->BufferSize = 0;
        if (p->pBuffer->GetType() == RBuffer_Texture)
            ((LocalRenderTarget*)p->pBuffer)->onEvict();
        else if (p->pBuffer->GetType() == RBuffer_DepthStencil)
            delete p->pBuffer;
    }

    uint8_t pad00[0x20];
    size_t ReuseLimit;                  // 0x20
    uint8_t pad28[0x08];
    size_t TotalSize;                   // 0x30
    uint8_t pad38[0x10];
    CacheList CacheLists[3];   // 0x48
};

void RenderBufferManager::Scaleform_Render_RBGenericImpl_RenderBufferManager_evictOverReuseLimit(LocalRBCacheListType ltype)
{
    while (TotalSize > ReuseLimit)
    {
        LocalCacheData* p = CacheLists[ltype].GetLast();
        if (CacheLists[ltype].IsNull(p))
            break;
        evict(p);
    }
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_evictOverReuseLimit

// @f4 0x14233e060  Scaleform/render/Render_BufferGeneric.cpp:495
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_evictUntilAvailable {
// src: Scaleform GFx 4.3.28, Render_BufferGeneric.cpp RenderBufferManager::evictUntilAvailable / evict / RenderTarget::onEvict (inlined); volatile RefCount as RefCountImplCore
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).

// src: PC_PDB_2019 0x14233e060
namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};

namespace Render {

class DepthStencilSurface
{
public:
    virtual ~DepthStencilSurface();
};

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
};
class RenderBuffer
{
public:
    virtual ~RenderBuffer();
    volatile int RefCount;              // +0x08
    char pad0c[4];
    int Type;                           // +0x10
    char pad14[0xc];
    DepthStencilSurface* pDepthStencil; // +0x20
    char pad28[0x40];
    Ptr<RefCountVImpl> pRenderTarget;       // +0x68
    int Status;                         // +0x70
    void ReleaseTemporary()
    {
        pRenderTarget = 0;
        if (pDepthStencil)
        {
            delete pDepthStencil;
            pDepthStencil = 0;
        }
        Status = 3;
        if (RefCount == 0)
            delete this;
    }
};

namespace RBGenericImpl {

enum RBCacheListType { RBCL_A, RBCL_B };

struct CacheData
{
    CacheData* pPrev;          // +0x00
    CacheData* pNext;          // +0x08
    RenderBuffer* pBuffer;     // +0x10
    unsigned int Flags;        // +0x18
    unsigned int pad1c;
    unsigned __int64 Size;     // +0x20
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (CacheData*)~(unsigned __int64)0;
        pNext = (CacheData*)~(unsigned __int64)0;
    }
};

struct CacheList
{
    CacheData* pFirst;
    CacheData* pLast;
    CacheData* GetFirst() const { return pFirst; }
    bool IsNull(const CacheData* p) const { return p == (const CacheData*)this; }
};

class RenderBufferManager
{
public:
    bool evictUntilAvailable(RBCacheListType ltype, unsigned __int64 size);
    char pad00[0x20];
    unsigned __int64 MemLimit;     // +0x20
    char pad28[8];
    unsigned __int64 TotalSize;    // +0x30
    char pad38[0x10];
    CacheList CacheLists[4];       // +0x48
};

bool RenderBufferManager::evictUntilAvailable(RBCacheListType ltype, unsigned __int64 requestSize)
{
    while (TotalSize + requestSize > MemLimit)
    {
        CacheData* p = CacheLists[ltype].GetFirst();
        if (CacheLists[ltype].IsNull(p))
            break;
        p->RemoveNode();
        p->Flags = 0;
        TotalSize -= p->Size;
        p->Size = 0;
        RenderBuffer* pBuffer = p->pBuffer;
        if (pBuffer->Type == 3)
            pBuffer->ReleaseTemporary();
        else if (pBuffer->Type == 5)
            delete p->pBuffer;
    }
    return TotalSize + requestSize <= MemLimit;
}

} } }
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_evictUntilAvailable

// @f4 0x14233e180  Scaleform/render/Render_BufferGeneric.cpp:426
namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_findMatch {
// src: PC_PDB_2019 0x14233e180
// Finds a cached render buffer that fits the requested size and format in
// one of the manager's cache lists.

namespace Scaleform
{
namespace Render
{
    enum RenderBufferType
    {
        RenderBufferType_Texture = 0,
        RenderBufferType_RenderTarget = 1,
        RenderBufferType_DepthStencil = 5
    };

    enum ImageFormat
    {
        ImageFormat_None = 0
    };

    template <typename T>
    class Size
    {
    public:
        T Width;
        T Height;
    };

    class RenderBuffer
    {
    public:
        char m_pad0[0x10];
        int BufferType;
    private:
        char m_pad1[0x14];
    public:
        unsigned int Width;
        unsigned int Height;
    };

namespace RBGenericImpl
{
    enum RBCacheListType
    {
        RBCacheListType_Texture = 0
    };

    template <typename T>
    class ListNode
    {
    public:
        T* pNext;
        T* pPrev;
    };

    class CacheData;

    class CacheData : public ListNode<CacheData>
    {
    public:
        RenderBuffer* pBuffer;
        int ListType;
        int Format;
    private:
        char m_pad[8];
    };

    template <typename T>
    class List
    {
    public:
        ListNode<T>* GetFirst(void) const { return m_pRoot.pNext; }
        ListNode<T>* GetRoot(void) const { return (ListNode<T>*)&m_pRoot; }
    private:
        ListNode<T> m_pRoot;
    };

    class RenderBufferManager
    {
    protected:
        CacheData* findMatch(RBCacheListType ltype, const Size<unsigned long>& size,
                             RenderBufferType bufferType, ImageFormat format);
    private:
        char m_pad0[0x10];
        void* pTextureManager;
        unsigned __int64 CtorReuseLimit;
        unsigned __int64 ReuseLimit;
        unsigned __int64 AbsoluteLimit;
        unsigned __int64 AllocSize;
        int DefImageFormat;
        bool RequirePow2;
        char m_pad1[3];
        int DepthStencilSizeMode;
        char m_pad2[4];
        List<CacheData> BufferCache[7];
    };

    CacheData* RenderBufferManager::findMatch(RBCacheListType ltype, const Size<unsigned long>& size,
                                              RenderBufferType bufferType, ImageFormat format)
    {
        List<CacheData>& list = BufferCache[ltype];
        for (ListNode<CacheData>* pnode = list.GetFirst(); pnode != list.GetRoot(); pnode = pnode->pNext)
        {
            CacheData* pcache = (CacheData*)pnode;
            int mode = (bufferType == RenderBufferType_DepthStencil) ? DepthStencilSizeMode : 0;

            RenderBuffer* pbuffer = pcache->pBuffer;
            if (pbuffer->BufferType != (int)bufferType)
                continue;
            if (pcache->Format != (int)format)
                continue;

            switch (mode)
            {
            case 1:
                if (size.Width == pbuffer->Width && size.Height == pbuffer->Height)
                    return pcache;
                break;
            case 2:
                if (pbuffer->Width >= size.Width && pbuffer->Height >= size.Height)
                    return pcache;
                break;
            default:
                {
                    if (size.Width > pbuffer->Width || size.Height > pbuffer->Height)
                        break;
                    unsigned int bufferArea = pbuffer->Width * pbuffer->Height;
                    unsigned int wantedArea = size.Width * size.Height;
                    if (bufferArea * 27 / 32 <= wantedArea)
                        return pcache;
                }
                break;
            }
        }
        return 0;
    }
}
}
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderBufferManager_findMatch

// @f4 0x14233e290  Scaleform/render/Render_BufferGeneric.h:261
namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_initSurface {
struct DepthStencilBuffer;

struct DepthStencilBuffer
{
	char pad00[0x58];
	unsigned __int64 pSurface;
    void initSurface(unsigned __int64 auiArg1);
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);

void DepthStencilBuffer::initSurface(unsigned __int64 surface)
{
	if (surface)
	{
	Scaleform_RefCountImpl_AddRef(surface);
	}
	unsigned __int64 u582 = pSurface;
	if (u582)
	{
	Scaleform_RefCountImpl_Release(u582);
	}
	pSurface = surface;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_DepthStencilBuffer_initSurface

// @f4 0x14233e2d0  Scaleform/render/Render_BufferGeneric.h:228
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_initTexture {
struct RenderTarget;

struct RenderTarget
{
	char pad00[0x68];
	unsigned __int64 pTexture;
    void initTexture(unsigned __int64 auiArg1);
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);

void RenderTarget::initTexture(unsigned __int64 texture)
{
	if (texture)
	{
	Scaleform_RefCountImpl_AddRef(texture);
	}
	unsigned __int64 u682 = pTexture;
	if (u682)
	{
	Scaleform_RefCountImpl_Release(u682);
	}
	pTexture = texture;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_initTexture

// @f4 0x14233e3a0  Scaleform/render/Render_BufferGeneric.cpp:568
namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_onEvict {
struct RefObject;

struct RenderTarget;
struct RenderTargetData;

struct RenderTarget
{
    virtual int unk0(int);
    int RefCount;
    uint8_t padc[0x14];
    RenderTargetData* pRenderTargetData;
    uint8_t pad28[0x40];
    void* pTexture;
    int RTStatus;
    int onEvict();
};

struct RenderTargetData
{
    virtual void unk0(int);
};
void Scaleform_RefCountImpl_Release(RefObject*);

int RenderTarget::onEvict()
{
    if (pTexture != 0)
    {
        Scaleform_RefCountImpl_Release((RefObject*)pTexture);
    }
    void** m68Slot = &pTexture;
    *m68Slot = 0;
    if (pRenderTargetData != 0)
    {
        pRenderTargetData->unk0(1);
        pRenderTargetData = 0;
    }
    int value = RefCount;
    RTStatus = 3;
    if (value == 0)
    {
        return unk0(1);
    }
    return value;
}
}   // namespace ns_Scaleform_Render_RBGenericImpl_RenderTarget_onEvict

// @f4 0x14233e440  Scaleform/render/Render_BufferGeneric.cpp:373
bool Scaleform_Render_RBGenericImpl_RenderBufferManager_evictUntilAvailable(uint8_t *, uint32_t, uint64_t);
uint8_t * Scaleform_Render_RBGenericImpl_RenderBufferManager_findMatch(uint8_t *, uint32_t, uint8_t *, uint32_t, uint32_t);

uint32_t Scaleform_Render_RBGenericImpl_RenderBufferManager_reserveSpace(uint8_t *self,uint8_t **pdata,uint8_t *size, uint32_t type,uint32_t format,uint64_t requestSize)
{
    bool v1;
    uint8_t *findMatch;

    if ((*(uint64_t *)(self + 0x28) != 0) && (requestSize > *(uint64_t *)(self + 0x28))) {
        return 2;
    }
    findMatch = Scaleform_Render_RBGenericImpl_RenderBufferManager_findMatch(self,Scaleform::Render::RBGenericImpl::RBCL_Reuse_LRU,size,type,format);
    *pdata = findMatch;
    if (findMatch == (uint8_t *)0x0) {
        findMatch = Scaleform_Render_RBGenericImpl_RenderBufferManager_findMatch(self,Scaleform::Render::RBGenericImpl::RBCL_Reuse_ThisFrame,size,type,format);
        *pdata = findMatch;
        if (findMatch == (uint8_t *)0x0) {
            v1 = Scaleform_Render_RBGenericImpl_RenderBufferManager_evictUntilAvailable(self,Scaleform::Render::RBGenericImpl::RBCL_Reuse_LRU,requestSize);
            if (!v1) {
                findMatch = Scaleform_Render_RBGenericImpl_RenderBufferManager_findMatch(self,Scaleform::Render::RBGenericImpl::RBCL_LRU,size,type,format);
                *pdata = findMatch;
                if (findMatch != (uint8_t *)0x0) {
                    return 0;
                }
                v1 = Scaleform_Render_RBGenericImpl_RenderBufferManager_evictUntilAvailable(self,Scaleform::Render::RBGenericImpl::RBCL_LRU,requestSize);
                if ((!v1) && (v1 = Scaleform_Render_RBGenericImpl_RenderBufferManager_evictUntilAvailable(self,Scaleform::Render::RBGenericImpl::RBCL_Reuse_ThisFrame,requestSize), !v1)) {
                    findMatch = Scaleform_Render_RBGenericImpl_RenderBufferManager_findMatch(self,Scaleform::Render::RBGenericImpl::RBCL_PrevFrame,size,type,format);
                    *pdata = findMatch;
                    if (findMatch != (uint8_t *)0x0) {
                        return 0;
                    }
                    v1 = Scaleform_Render_RBGenericImpl_RenderBufferManager_evictUntilAvailable(self,Scaleform::Render::RBGenericImpl::RBCL_PrevFrame,requestSize);
                    if (!v1) {
                        findMatch = Scaleform_Render_RBGenericImpl_RenderBufferManager_findMatch(self,Scaleform::Render::RBGenericImpl::RBCL_ThisFrame,size,type,format);
                        *pdata = findMatch;
                        if (findMatch != (uint8_t *)0x0) {
                            return 0;
                        }
                        v1 = Scaleform_Render_RBGenericImpl_RenderBufferManager_evictUntilAvailable(self,Scaleform::Render::RBGenericImpl::RBCL_ThisFrame,requestSize);
                        if (((!v1) && (*(uint64_t *)(self + 0x28) != 0)) && (*(int64_t *)(self + 0x30) + requestSize > *(uint64_t *)(self + 0x28))) {
                            return 2;
                        }
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}
