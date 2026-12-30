// Functions of Scaleform/gfx/text/Text_EditorKit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include "shared/Matrix3x4.h"
#include "shared/Member18_Object.h"
#include "shared/Member28_Object.h"
#include "shared/RefCounted.h"
#include "shared/ScaleformHeap.h"
#include "shared/MemoryHeap.h"

// @f4 0x1423ec010  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_ctor_Text_EditorKit {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_ctor_Text_EditorKit(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_ctor_Text_EditorKit(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_ctor_Text_EditorKit

// @f4 0x1423ec180  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_ctor_Text_EditorKit {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Text_DocView_ctor_Text_EditorKit(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Text_DocView_ctor_Text_EditorKit(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_ctor_Text_EditorKit

// @f4 0x1423ec7f0
namespace ns_Scaleform_GFx_Text_EditorKit_RestrictParams_ctor {
struct RestrictParams;

struct RestrictParams
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void Scaleform_StringLH_ctor_SF_String(void*);

RestrictParams* Scaleform_GFx_Text_EditorKit_RestrictParams_ctor(RestrictParams* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	Scaleform_StringLH_ctor_SF_String(&apThis->k18);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_RestrictParams_ctor

// @f4 0x1423ec8a0  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_Text_EditorKit_RestrictParams_dtor {
class DispatchInterface_47 {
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
    virtual uint64_t Free(uint64_t) = 0;
};
class DispatchInterface_57 {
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
    virtual uint64_t Free(uint64_t) = 0;
};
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

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_Scaleform_GFx_Text_EditorKit_RestrictParams_dtor(uint64_t self)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value101 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(self + 0x8);
        if (!(value211 == 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x8) = 0;
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value101 + 0x18);
            const uint32_t atomicValue391 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value311 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue391 != 0)) {
                const uint64_t value451 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value451);
                reinterpret_cast<MemoryHeap*>(value451)->Invoke((value311 & 0xfffffffffffffffcULL));
            }
            const uint64_t value581 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value101);
            const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value581);
            reinterpret_cast<DispatchInterface_47*>(value581)->Free(value651);
            const uint64_t value741 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(value741);
            reinterpret_cast<DispatchInterface_57*>(value741)->Free(value101);
        }
        *reinterpret_cast<uint64_t*>(self) = 0;
    }
    *reinterpret_cast<uint8_t*>(self + 0x8) = 0;
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_Text_EditorKit_RestrictParams_dtor

// @f4 0x1423ec960  Scaleform/gfx/text/Text_EditorKit.cpp:1543
namespace ns_Scaleform_GFx_Text_CompositionString_dtor {
struct CompositionString;
struct MemoryHeap;
struct Object3;
struct EditorKit;
struct Object5;
struct FormatEntry;

struct CompositionString
{
    uint8_t pad0[0x10];
    void* m10;
    EditorKit* m18;
    void* m20;
    uint8_t pad28[0x18];
    void* m40;
    void* m48;
    unsigned __int64 m50;
    uint8_t pad58[0x78];
    uint8_t md0;
    void Scaleform_GFx_Text_CompositionString_dtor();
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

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct EditorKit
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object5
{
    int m0;
};

struct FormatEntry
{
    uint8_t pad0[0x10];
    void* m10;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_Text_CompositionString_vftable[];
void* Scaleform_Render_Text_DocView_CreateHighlighterManager(void*);
bool Scaleform_Render_Text_Highlighter_FreeHighlighter(void*, int);
void Scaleform_Render_Text_Paragraph_TextBuffer_Free(void*, void*);
void Scaleform_Render_Text_TextFormat_dtor(void*);
void Scaleform_Render_Text_ParagraphFormat_dtor(void*);
void Scaleform_Render_Text_Paragraph_TextBuffer_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void CompositionString::Scaleform_GFx_Text_CompositionString_dtor()
{
    ((void**)this)[0] = Scaleform_GFx_Text_CompositionString_vftable;
    void* highlighter;
    auto t2 = this->m18->m10;
    highlighter = Scaleform_Render_Text_DocView_CreateHighlighterManager(t2);
    Object5* __restrict entry = (Object5*)((uint8_t*)this + 0xd0);
    for (unsigned __int64 i = 10; 0 != i; i--)
    {
        Scaleform_Render_Text_Highlighter_FreeHighlighter(highlighter, entry->m0);
        entry = (Object5*)((uint8_t*)entry + 4);
    }
    Scaleform_Render_Text_Paragraph_TextBuffer_Free((uint8_t*)this + 0x28, this->m20);
    FormatEntry* pFormats = (FormatEntry*)this->m48;
    unsigned __int64 count = this->m50;
    FormatEntry* pEntry = &pFormats[count - 1];
    if (0 != count)
    {
        do
        {
            Object3* node = (Object3*)pEntry->m10;
            if (0 != node)
            {
                if (--node->m8 == 0)
                {
                    Scaleform_Render_Text_TextFormat_dtor(node);
                    Scaleform_Memory_pGlobalHeap->vf12(node);
                }
            }
            pEntry--;
            count--;
        } while (count);
    }
    Scaleform_Memory_pGlobalHeap->vf12(this->m48);
    Object3* para = (Object3*)this->m40;
    if (para != 0)
    {
        if (--para->m8 == 0)
        {
            Scaleform_Render_Text_ParagraphFormat_dtor(para);
            Scaleform_Memory_pGlobalHeap->vf12(para);
        }
    }
    auto t1 = (uint8_t*)this;
    Scaleform_Render_Text_Paragraph_TextBuffer_dtor(t1 + 0x28);
    if (this->m20 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(this->m20);
    }
    Object3* fmt = (Object3*)this->m10;
    if (fmt != 0)
    {
        if (--fmt->m8 == 0)
        {
            Scaleform_Render_Text_TextFormat_dtor(fmt);
            Scaleform_Memory_pGlobalHeap->vf12(fmt);
        }
    }
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_dtor

// @f4 0x1423ecac0  Scaleform/gfx/text/Text_EditorKit.cpp:44
namespace ns_Scaleform_GFx_Text_EditorKit_dtor {
struct EditorKit;

struct Member30_Object
{
	char data[0x8];
};

struct EditorKit
{
	char* p0;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Member30_Object k30;
};

extern char Scaleform_GFx_Text_EditorKit_vftable[];
extern char Scaleform_Render_Text_EditorKitBase_vftable[];
void Scaleform_AutoPtr_Scaleform_GFx_Text_EditorKit_RestrictParams_dtor(void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_RefCountImplCore_dtor(EditorKit*);

void Scaleform_GFx_Text_EditorKit_dtor(EditorKit* apThis)
{
	apThis->p0 = Scaleform_GFx_Text_EditorKit_vftable;
	Scaleform_AutoPtr_Scaleform_GFx_Text_EditorKit_RestrictParams_dtor(&apThis->k30);
	unsigned __int64 u282 = apThis->u28;
	if (u282)
	{
	Scaleform_RefCountImpl_Release(u282);
	}
	unsigned __int64 u202 = apThis->u20;
	if (u202)
	{
	Scaleform_RefCountImpl_Release(u202);
	}
	unsigned __int64 u182 = apThis->u18;
	if (u182)
	{
	Scaleform_RefCountImpl_Release(u182);
	}
	unsigned __int64 u102 = apThis->u10;
	if (u102)
	{
	Scaleform_RefCountImpl_Release(u102);
	}
	apThis->p0 = Scaleform_Render_Text_EditorKitBase_vftable;
	Scaleform_RefCountImplCore_dtor(apThis);
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_dtor

// @f4 0x1423ecb40
namespace ns_Scaleform_GFx_Text_EditorKit_RestrictParams_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct RestrictParams {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t refAndFlags;
};

struct RefBlock {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

extern "C" void Scaleform_GFx_Text_EditorKit_RestrictParams_dtor(RestrictParams* self)
{
    RefBlock* ref = reinterpret_cast<RefBlock*>(self->refAndFlags & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&ref->refCount) == 0) {
        void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        typedef void (*ReleaseFunc)(void*);
        ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0x60 / 8]);
        release(Scaleform_Memory_pGlobalHeap);
    }
    void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    typedef void (*ReleaseFunc)(void*, void*);
    ReleaseFunc release = reinterpret_cast<ReleaseFunc>(vtable[0x60 / 8]);
    release(Scaleform_Memory_pGlobalHeap, self->unk00);
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_RestrictParams_dtor

// @f4 0x1423ecb80  Scaleform/kernel/sf_memory.h:238
namespace ns_Scaleform_NewOverrideBase_325_operator_new {
struct MemoryHeap
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void Report(void *owner, void *argument, unsigned int *code);
};

extern "C" MemoryHeap *Scaleform_Memory_pGlobalHeap;

// src: reasoned name - reports one object to the global allocator with a fixed diagnostic code.
void ReportWithCode(void *sz, void *adr)
{
    unsigned int code = 0x145;
    Scaleform_Memory_pGlobalHeap->Report(adr, sz, &code);
}
}   // namespace ns_Scaleform_NewOverrideBase_325_operator_new

// @f4 0x1423ecbb0  Scaleform/kernel/sf_autoptr.h:57
namespace ns_Scaleform_AutoPtr_operator_assign_Text {
class DispatchInterface_54 {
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
    virtual uint64_t Free(uint64_t) = 0;
};
class DispatchInterface_64 {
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
    virtual uint64_t Free(uint64_t) = 0;
};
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

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_AutoPtr_operator_assign_Text(uint64_t self, uint64_t p)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value151 == p)) {
        if (!(value151 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(self + 0x8);
            if (!(value341 == 0)) {
                *reinterpret_cast<uint8_t*>(self + 0x8) = 0;
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151 + 0x18);
                const uint32_t atomicValue521 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value441 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
                if (!(atomicValue521 != 0)) {
                    const uint64_t value581 = Scaleform_Memory_pGlobalHeap;
                    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value581);
                    reinterpret_cast<MemoryHeap*>(value581)->Invoke((value441 & 0xfffffffffffffffcULL));
                }
                const uint64_t value711 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value151);
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value711);
                reinterpret_cast<DispatchInterface_54*>(value711)->Free(value781);
                const uint64_t value871 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
                reinterpret_cast<DispatchInterface_64*>(value871)->Free(value151);
            }
        }
        *reinterpret_cast<uint64_t*>(self) = p;
    }
    *reinterpret_cast<uint8_t*>(self + 0x8) = static_cast<uint8_t>(p != 0);
    return self;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_Text

// @f4 0x1423ecc40  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_operator_assign_Text_EditorKit {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_operator_assign_Text_EditorKit(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_operator_assign_Text_EditorKit(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_operator_assign_Text_EditorKit

// @f4 0x1423ecc80  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_operator_assign_Text_EditorKit_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_operator_assign_Text_EditorKit_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_operator_assign_Text_EditorKit_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Text_CompositionString_operator_assign_Text_EditorKit_2

// @f4 0x1423ecea0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_CompositionStringBase {

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
struct RefCountImplCore {
    RefCountImplCore* Scaleform_RefCountBase_scalar_deleting_dtor_CompositionStringBase(unsigned deleteFlags);
};
}

void Scaleform_RefCountImplCore_dtor(Scaleform::RefCountImplCore* object);

Scaleform::RefCountImplCore* Scaleform::RefCountImplCore::Scaleform_RefCountBase_scalar_deleting_dtor_CompositionStringBase(unsigned deleteFlags)
{
    Scaleform_RefCountImplCore_dtor(this);
    if (deleteFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_CompositionStringBase

// @f4 0x1423ecee0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_EditorKitBase {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Size();
	virtual void GetMemoryStats();
	virtual void ContainsBlockImpl();
	virtual void AllocateAlignImpl();
	virtual void DeallocateAlignImpl();
	virtual void TryAllocateImpl();
	virtual void GetName();
	virtual void Allocate();
	virtual void Unknown09();
	virtual void PointerInHeap();
	virtual void TotalSize();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_EditorKitBase(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_EditorKitBase

// @f4 0x1423ecf20
namespace ns_Scaleform_GFx_Text_CompositionString_scalar_deleting_dtor {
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
void Scaleform_GFx_Text_CompositionString_dtor(void* apThis);

void* Scaleform_GFx_Text_CompositionString_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_Text_CompositionString_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_scalar_deleting_dtor

// @f4 0x1423ecf60

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImplCore_dtor(void* object);

// Deleting destructor: destroys the object, then returns its memory to the global heap when bit 0 of flags is set.
void* Scaleform_Render_Text_CompositionStringBase_scalar_deleting_dtor(void* object, uint32_t flags) {
    Scaleform_RefCountImplCore_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}

// @f4 0x1423ecfa0
namespace ns_Scaleform_GFx_Text_EditorKit_scalar_deleting_dtor {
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
void Scaleform_GFx_Text_EditorKit_dtor(void* apThis);

void* Scaleform_GFx_Text_EditorKit_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_Text_EditorKit_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_scalar_deleting_dtor

// @f4 0x1423ecfe0
namespace ns_Scaleform_Render_Text_EditorKitBase_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImplCore_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_Text_EditorKitBase_vftable;

struct EditorKitBase {
    void* vtable;
};

extern "C" EditorKitBase* Scaleform_Render_Text_EditorKitBase_scalar_deleting_dtor(EditorKitBase* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_Text_EditorKitBase_vftable;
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
}   // namespace ns_Scaleform_Render_Text_EditorKitBase_scalar_deleting_dtor

// @f4 0x1423ed030
namespace ns_Scaleform_GFx_Text_EditorKit_RestrictParams_scalar_deleting_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct RestrictParams {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct RefCount {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" RestrictParams* Scaleform_GFx_Text_EditorKit_RestrictParams_scalar_deleting_dtor(RestrictParams* self, uint32_t flags)
{
    RefCount* ref = reinterpret_cast<RefCount*>(self->unk18 & 0xFFFFFFFFFFFFFFFCULL);
    if (_InterlockedDecrement(&ref->refCount) == 0) {
        void** vt = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        reinterpret_cast<void(*)(void*, void*)>(vt[0xC])(Scaleform_Memory_pGlobalHeap, ref);
    }
    void** vt2 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
    reinterpret_cast<void(*)(void*, void*)>(vt2[0xC])(Scaleform_Memory_pGlobalHeap, self->vtable);
    if (flags & 1) {
        void** vt3 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        reinterpret_cast<void(*)(void*, void*)>(vt3[0xC])(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_RestrictParams_scalar_deleting_dtor

// @f4 0x1423ed3c0  Scaleform/gfx/text/Text_EditorKit.cpp:120
namespace ns_Scaleform_GFx_Text_EditorKit_Advance {
// src: PC_PDB_2019 0x1423ed3c0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class Rect;
        template <class T> class Point;

        // src: PDB 1.10.155 (members)
        template <>
        class Rect<float>
        {
        public:
            float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (members)
        template <>
        class Point<float>
        {
        public:
            float x;
            float y;
        };

        namespace TextLayout
        {
            class Builder;
        }

        namespace Text
        {
            class EditorKitBase;

            // src: PDB 1.10.155 (member)
            class LineBufferGeometry
            {
            public:
                unsigned int FirstVisibleLinePos;
            };

            // src: PDB 1.10.155 (members, GetFirstVisibleLineIndex)
            class LineBuffer
            {
            public:
                unsigned int GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }

                uint8_t unknown000[0x20];
                LineBufferGeometry Geom;
            };

            // src: PDB 1.10.155 (members, accessors, listener slots)
            class DocView
            {
            public:
                struct LineFormatDesc;

                class DocumentListener
                {
                public:
                    virtual ~DocumentListener();
                    virtual bool View_OnLineFormat(DocView& view, LineFormatDesc& desc);
                    virtual bool View_PrepareBidiText(DocView& view, const wchar_t* text, unsigned __int64 length,
                                                      wchar_t* result, unsigned int* indices, bool* flags);
                    virtual void View_OnHScroll(DocView& view, unsigned int value);
                    virtual void View_OnVScroll(DocView& view, unsigned int value);
                    virtual void View_OnMaxScrollChanged(DocView& view);
                    virtual void View_OnChanged(DocView& view);
                    virtual unsigned int Editor_OnKey(EditorKitBase& editor, unsigned int keyCode);
                    virtual wchar_t Editor_OnCharacter(EditorKitBase& editor, wchar_t ch);
                    virtual void Editor_OnChanged(EditorKitBase& editor);
                    virtual void Editor_OnCursorMoved(EditorKitBase& editor);
                    virtual void Editor_OnCursorBlink(EditorKitBase& editor, bool cursorState);
                };

                DocumentListener* GetDocumentListener() const { return pDocumentListener; }
                unsigned int GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
                const Rect<float>& GetViewRect();
                unsigned __int64 GetCursorPosInLine(unsigned int lineIndex, float x);
                unsigned int GetBottomVScroll();
                unsigned int GetLinesCount();

                uint8_t unknown000[0x20];
                Ptr<DocumentListener> pDocumentListener;
                uint8_t unknown028[0x28];
                LineBuffer mLineBuffer;
            };

            // src: PDB 1.10.155 (slots)
            class EditorKitBase
            {
            public:
                virtual ~EditorKitBase();
                virtual void AddDrawCursorInfo(TextLayout::Builder& builder) = 0;
                virtual bool IsReadOnly() const = 0;

                uint8_t unknown008[0x8];
            };
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (base, members, flag helpers, SetCursorPos)
            class EditorKit : public Render::Text::EditorKitBase
            {
            public:
                virtual void AddDrawCursorInfo(Render::TextLayout::Builder& builder);
                virtual bool IsReadOnly() const;

                void Advance(double timer);

                bool HasCursor() const { return !IsReadOnly(); }
                bool IsSelectable() const { return (Flags & 0x2) != 0; }
                void SetCursorBlink() { Flags |= 0x8; }
                void ClearCursorBlink() { Flags &= ~0x8; }
                bool IsCursorBlink() const { return (Flags & 0x8) != 0; }
                void ClearCursorTimerBlocked() { Flags &= ~0x10; }
                bool IsCursorTimerBlocked() const { return (Flags & 0x10) != 0; }
                bool IsMouseCaptured() const { return (Flags & 0x20) != 0; }

                void SetCursorPos(unsigned __int64 pos, bool selectionAllowed);
                void SetCursorPos(unsigned __int64 pos) { SetCursorPos(pos, IsSelectable()); }

                Ptr<Render::Text::DocView> pDocView;
                uint8_t unknown018[0x28];
                unsigned __int64 CursorPos;
                uint8_t unknown048[0x28];
                double CursorTimer;
                double LastAdvanceTime;
                float LastHorizCursorPos;
                Render::Point<float> LastMousePos;
                uint8_t unknown08c[0x14];
                unsigned short Flags;
            };

            void EditorKit::Advance(double timer)
            {
                double delta = timer - LastAdvanceTime;
                LastAdvanceTime = timer;

                if (HasCursor())
                {
                    if (CursorTimer + delta > 0.5)
                    {
                        if (!IsCursorTimerBlocked())
                        {
                            if (IsCursorBlink())
                            {
                                ClearCursorBlink();
                            }
                            else
                            {
                                SetCursorBlink();
                            }
                            if (pDocView->GetDocumentListener())
                            {
                                pDocView->GetDocumentListener()->Editor_OnCursorBlink(*this, IsCursorBlink());
                            }
                        }
                        CursorTimer = 0.0;
                        ClearCursorTimerBlocked();
                    }
                    else
                    {
                        CursorTimer += delta;
                    }
                }

                if (IsMouseCaptured())
                {
                    if (LastMousePos.y <= pDocView->GetViewRect().y1)
                    {
                        unsigned int line = pDocView->GetVScrollOffsetValue();
                        if (line > 0)
                        {
                            unsigned __int64 pos = pDocView->GetCursorPosInLine(line - 1, LastMousePos.y);
                            if (pos != CursorPos)
                            {
                                SetCursorPos(pos);
                            }
                        }
                    }
                    else if (LastMousePos.y >= pDocView->GetViewRect().y2)
                    {
                        unsigned int line = pDocView->GetBottomVScroll() + 1;
                        if (line < pDocView->GetLinesCount())
                        {
                            unsigned __int64 pos = pDocView->GetCursorPosInLine(line, LastMousePos.y);
                            if (pos != CursorPos)
                            {
                                SetCursorPos(pos);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_Advance

// @f4 0x1423ed570  Scaleform/gfx/text/Text_EditorKit.h:295
void Scaleform_GFx_Text_EditorKit_CalcCursorRectInLineBuffer(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void Scaleform_GFx_Text_EditorKit_CalcAbsCursorRectInLineBuffer(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Scaleform_GFx_Text_EditorKit_CalcCursorRectInLineBuffer(auiArg0, auiArg1, auiArg2, auiArg3, auiArg4, 0, 0);
}

// @f4 0x1423ed890  Scaleform/gfx/text/Text_EditorKit.cpp:242
namespace ns_Scaleform_GFx_Text_EditorKit_CalcCursorRectOnScreen {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp, EditorKit::CalcCursorRectOnScreen;
//      Src/Render/Text/Text_LineBuffer.h (BufferToView), Src/Render/Render_Types2D.h (Rect, Point)
// src: PC_PDB_2019 0x1423ed890
typedef unsigned __int64 UPInt;

namespace Scaleform {

template<class C> class Ptr
{
protected:
    C* pObject;
public:
    inline C* operator -> () const { return pObject; }
};

namespace Render {

template<class T>
class Point
{
public:
    T x, y;
    inline Point() {}
    inline Point(T x1, T y1) { x = x1; y = y1; }
    inline Point(const Point<T> &pt) { x = pt.x; y = pt.y; }
    inline Point<T>& Offset(const Point<T> &pt)  { return Offset(pt.x, pt.y); }
    inline Point<T>& Offset(T x2, T y2)          { x+=x2; y+=y2; return *this; }
};
typedef Point<float> PointF;

template<class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};

template<>
class __declspec(align(16)) RectData<float>
{
public:
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;

    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Point<T> BottomRight() const   { return Point<T>(x2, y2); }
    inline void SetTopLeft(const Point<T> &pt)        { x1 = pt.x; y1 = pt.y; }
    inline void SetBottomRight(const Point<T> &pt)    { x2 = pt.x; y2 = pt.y; }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
};
typedef Rect<float> RectF;

namespace Text {

struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
};

class LineBuffer
{
public:
    struct Line
    {
        enum Alignment { Align_Left };
    };
    char                pad0[24];
    LineBufferGeometry  Geom;

    unsigned GetVScrollOffsetInFixp() const;
    unsigned GetHScrollOffset() const { return Geom.HScrollOffset; }

    template <class Pnt, class Rect>
    Pnt BufferToView(const Rect& viewRect, const Pnt& p) const
    {
        Pnt dp(p);
        dp.x += Geom.VisibleRect.x1 - viewRect.x1;
        dp.y += Geom.VisibleRect.y1 - viewRect.y1;
        return dp;
    }
};

class DocView
{
public:
    const RectF& GetViewRect();
    LineBuffer& GetLineBuffer() { return mLineBuffer; }
private:
    char        pad0[80];
    LineBuffer  mLineBuffer;
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
private:
    char pad[8];
};

}}

namespace GFx { namespace Text {

class EditorKit : public Render::Text::EditorKitBase
{
public:
    bool CalcCursorRectInLineBuffer(UPInt charIndex, Render::RectF* pcursorRect, unsigned* plineIndex,
                                    unsigned* pglyphIndex, bool avoidComposStr,
                                    Render::Text::LineBuffer::Line::Alignment* plineAlignment);
    bool CalcCursorRectOnScreen(UPInt charIndex, Render::RectF* pcursorRect, unsigned* plineIndex,
                                unsigned* pglyphIndex, bool avoidComposStr,
                                Render::Text::LineBuffer::Line::Alignment* plineAlignment);
private:
    Ptr<Render::Text::DocView> pDocView;
};

bool EditorKit::CalcCursorRectOnScreen
(UPInt charIndex, Render::RectF* pcursorRect, unsigned* plineIndex, unsigned* pglyphIndex, bool avoidComposStr,
 Render::Text::LineBuffer::Line::Alignment* plineAlignment)
{
    bool rv = CalcCursorRectInLineBuffer(charIndex, pcursorRect, plineIndex, pglyphIndex, avoidComposStr, plineAlignment);
    if (rv)
    {
        pcursorRect->Offset(Render::PointF(-float(pDocView->GetLineBuffer().GetHScrollOffset()),
            -float(pDocView->GetLineBuffer().GetVScrollOffsetInFixp())));
        const Render::RectF& rect = pDocView->GetViewRect();
        pcursorRect->SetTopLeft(pDocView->GetLineBuffer().BufferToView(rect, pcursorRect->TopLeft()));
        pcursorRect->SetBottomRight(pDocView->GetLineBuffer().BufferToView(rect, pcursorRect->BottomRight()));
        pcursorRect->Offset(Render::PointF(rect.x1, rect.y1));
    }
    return rv;
}

}}}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_CalcCursorRectOnScreen

// @f4 0x1423eda20  Scaleform/gfx/text/Text_EditorKit.cpp:1497
namespace ns_Scaleform_GFx_Text_EditorKit_CheckRestrict {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
private:
    int RefCount;
};

template<class T> class Ptr {
    T* pObject;
};
template<class T> class AutoPtr {
public:
    T* pObject;
    bool Owner;
};
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
};
template<class T> class RangeData {
    ptrdiff_t Index;
    size_t Length;
    T Data;
};

template<class T, class Array> class RangeDataArray {
    Array Ranges;
    size_t FindRangeIndex(ptrdiff_t index) const;
public:
    class Iterator {
        RangeDataArray* pArray;
        ptrdiff_t Index;
    public:
        Iterator() : pArray(0), Index(-1) {}
        Iterator(RangeDataArray* array, ptrdiff_t index) : pArray(array), Index(0) {
            if (index < 0)
                Index = 0;
            else if (size_t(index) >= array->Ranges.Size)
                Index = array->Ranges.Size - 1;
            else
                Index = index;
        }
        bool IsFinished() const { return Index < 0 || size_t(Index) >= pArray->Ranges.Size; }
    };
    Iterator GetIteratorAt(ptrdiff_t index) {
        size_t range = FindRangeIndex(index);
        if (range == size_t(-1))
            return Iterator();
        return Iterator(this, range);
    }
};

class String;
namespace Render { namespace Text { class DocView; }}
namespace GFx {
class Clipboard;
class TextKeyMap;
namespace Text {
class CompositionString;
class EditorKit : public RefCountImplCore {
    struct RestrictParams {
        RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> > Ranges;
    };
    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
    Ptr<TextKeyMap> pKeyMap;
    Ptr<CompositionString> pCompositionString;
    AutoPtr<RestrictParams> pRestrict;
public:
    bool CheckRestrict(wchar_t character) const;
};

// src: PC_PDB_2019 0x1423eda20
bool EditorKit::CheckRestrict(wchar_t wcharCode) const
{
    if (pRestrict.pObject)
        return !pRestrict.pObject->Ranges.GetIteratorAt(wcharCode).IsFinished();
    return true;
}
}}}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_CheckRestrict

// @f4 0x1423edac0  Scaleform/gfx/text/Text_EditorKit.cpp:1653
namespace ns_Scaleform_GFx_Text_CompositionString_ClearHighlighting {
namespace Scaleform { namespace Render { namespace Text {

struct HighlightDesc
{
    uint64_t StartPos;
    uint64_t Length;
};

class Highlighter
{
public:
    HighlightDesc* GetHighlighterPtr(unsigned int id);
};

class DocView
{
public:
    Highlighter* CreateHighlighterManager();
    void UpdateHighlight(const HighlightDesc& desc);
};

}}}

namespace Scaleform { namespace GFx { namespace Text {

class EditorKit
{
public:
    Render::Text::DocView* GetDocument() const { return pDocView; }

    char pad00[0x10];
    Render::Text::DocView* pDocView;    // 0x10
};

class CompositionString
{
public:
    void ClearHighlighting();
    EditorKit* GetEditorKit() const { return pEditorKit; }

    char pad00[0x18];
    EditorKit* pEditorKit;              // 0x18
    char pad20[0x78 - 0x20];
    bool HasHighlightingFlag;           // 0x78
    char pad79[0xd0 - 0x79];
    unsigned int HighlightIds[10];      // 0xd0
    unsigned char HighlightIdsUsed;     // 0xf8
};

// src: PC_PDB_2019 0x1423edac0
void CompositionString::ClearHighlighting()
{
    HasHighlightingFlag = false;
    Render::Text::Highlighter* phighlighter = GetEditorKit()->GetDocument()->CreateHighlighterManager();
    for (size_t i = 0; i < HighlightIdsUsed; ++i)
    {
        Render::Text::HighlightDesc* pdesc = phighlighter->GetHighlighterPtr(HighlightIds[i]);
        pdesc->StartPos = 0;
        pdesc->Length = 0;
        GetEditorKit()->GetDocument()->UpdateHighlight(*pdesc);
    }
    HighlightIdsUsed = 0;
}

}}}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_ClearHighlighting

// @f4 0x1423edf10  Scaleform/gfx/text/Text_EditorKit.cpp:1491
namespace ns_Scaleform_GFx_Text_EditorKit_ClearRestrict {
class DispatchInterface_48 {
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
    virtual uint64_t Free(uint64_t) = 0;
};
class DispatchInterface_58 {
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
    virtual uint64_t Free(uint64_t) = 0;
};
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

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Text_EditorKit_ClearRestrict(uint64_t self)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (!(value101 == 0)) {
        const uint8_t value221 = *reinterpret_cast<const uint8_t*>(self + 0x38);
        if (!(value221 == 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x38) = 0;
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value101 + 0x18);
            const uint32_t atomicValue401 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value321 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue401 != 0)) {
                const uint64_t value461 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value461);
                reinterpret_cast<MemoryHeap*>(value461)->Invoke((value321 & 0xfffffffffffffffcULL));
            }
            const uint64_t value591 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value101);
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface_48*>(value591)->Free(value661);
            const uint64_t value751 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value751);
            reinterpret_cast<DispatchInterface_58*>(value751)->Free(value101);
        }
        *reinterpret_cast<uint64_t*>(self + 0x30) = 0;
    }
    *reinterpret_cast<uint8_t*>(self + 0x38) = 0;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_ClearRestrict

// @f4 0x1423edfb0  Scaleform/gfx/text/Text_EditorKit.cpp:331
namespace ns_Scaleform_GFx_Text_EditorKit_ClearWideCursor {
extern "C" void* Scaleform_Render_Text_Highlighter_GetHighlighterPtr(void* self, uint32_t id);
extern "C" void Scaleform_Render_Text_DocView_UpdateHighlight(void* self, void* ptr);

struct EditorKit {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x88];
    uint16_t flagsA0;
};

extern "C" void Scaleform_GFx_Text_EditorKit_ClearWideCursor(EditorKit* self)
{
    self->flagsA0 &= 0xFEFF;
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->ptr10) + 0x28);
    if (p == nullptr) {
        return;
    }
    void* r = Scaleform_Render_Text_Highlighter_GetHighlighterPtr(p, 0x7FFFFFFE);
    if (r == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 8) == nullptr) {
        return;
    }
    *reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 8) = nullptr;
    Scaleform_Render_Text_DocView_UpdateHighlight(self->ptr10, r);
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_ClearWideCursor

// @f4 0x1423ee080  Scaleform/gfx/text/Text_EditorKit.cpp:1167
namespace ns_Scaleform_GFx_Text_EditorKit_CopyToClipboard {
extern "C" const char str_empty_69[];

struct WStringBuffer
{
    const char* pText;
    void* Length;
    void* reserved[2];
    const char* c_str() const { return pText ? pText : str_empty_69; }
};

struct StyledText
{
    void* Scaleform_Render_Text_StyledText_CopyStyledText(uint64_t start, uint64_t end);
};

void Scaleform_Render_Text_StyledText_GetText_WStringBuffer(StyledText* owner, WStringBuffer* text, uint64_t start, uint64_t end);
void Scaleform_GFx_Clipboard_SetTextAndStyledText(void* target, const char* text, void* length, void* extra);
void Scaleform_GFx_Clipboard_SetText_wchar_t(void* target, const char* text, void* length);
void Scaleform_RefCountNTSImpl_Release(void* extra);
void Scaleform_WStringBuffer_dtor(WStringBuffer* text);

struct ExtraRef_Scaleform_RefCountNTSImpl_Release
{
    void* p;
    ExtraRef_Scaleform_RefCountNTSImpl_Release(void* v) : p(v) {}
};

struct DocView
{
    void* pad[2];
    StyledText* document;
    uint8_t pad2[0x130];
    uint8_t flags;
};

struct EditorKit
{
    void* pad[2];
    DocView* source;
    void* target;
    void CopyToClipboard(uint64_t start, uint64_t end, bool withExtra);
};

// Copies the text between two positions of the source to the target, optionally with extra data.
void EditorKit::CopyToClipboard(uint64_t startPos, uint64_t endPos, bool useRichClipboard)
{
    if (target == 0)
        return;
    DocView* source = this->source;
    if (source->flags & 0x10)
        return;
    if (endPos < startPos)
    {
        uint64_t t = startPos;
        startPos = endPos;
        endPos = t;
    }
    WStringBuffer wbuf = { 0, 0, { 0, 0 } };
    Scaleform_Render_Text_StyledText_GetText_WStringBuffer(source->document, &wbuf, startPos, endPos);
    if (useRichClipboard)
    {
        StyledText* document = this->source->document;
        ExtraRef_Scaleform_RefCountNTSImpl_Release extra(document->Scaleform_Render_Text_StyledText_CopyStyledText(startPos, endPos));
        Scaleform_GFx_Clipboard_SetTextAndStyledText(target, wbuf.c_str(), wbuf.Length, extra.p);
        if (extra.p)
            Scaleform_RefCountNTSImpl_Release(extra.p);
    }
    else
    {
        Scaleform_GFx_Clipboard_SetText_wchar_t(target, wbuf.c_str(), wbuf.Length);
    }
    Scaleform_WStringBuffer_dtor(&wbuf);
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_CopyToClipboard

// @f4 0x1423ee190  Scaleform/gfx/text/Text_EditorKit.cpp:1354
namespace ns_Scaleform_GFx_Text_EditorKit_CreateCompositionString {
struct EditorKit;
class MemoryHeap;
struct Local8;

struct EditorKit
{
	char pad00[0x28];
	unsigned __int64 u28;
    unsigned __int64 CreateCompositionString();
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(EditorKit*, unsigned int, void*);
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
unsigned __int64 Scaleform_GFx_Text_CompositionString_ctor(unsigned __int64, EditorKit*);
void Scaleform_RefCountImpl_Release(unsigned __int64);

unsigned __int64 EditorKit::CreateCompositionString()
{
	Local8 kLocal8;
	MemoryHeap* v0 = Scaleform_Memory_pGlobalHeap;
	kLocal8.u0 = 0x4a;
	unsigned __int64 r0 = v0->V14(this, 0x100, &kLocal8);
	unsigned __int64 v1;
	if (r0)
	{
	unsigned __int64 r1 = Scaleform_GFx_Text_CompositionString_ctor(r0, this);
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 u282 = u28;
	if (u282)
	{
	Scaleform_RefCountImpl_Release(u282);
	}
	u28 = v1;
	return v1;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_CreateCompositionString

// @f4 0x1423ee200  Scaleform/gfx/text/Text_EditorKit.cpp:1192
namespace ns_Scaleform_GFx_Text_EditorKit_CutToClipboard {
// src: PC_PDB_2019 0x1423ee200
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp line 1191 (EditorKit::CutToClipboard)
// Layouts: Text_EditorKit.h (EditorKit), Render/Text/Text_DocView.h (DocView, DocumentListener), SF_RefCount.h (Ptr)

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

namespace Render { namespace Text {

class EditorKitBase
{
public:
    virtual ~EditorKitBase() { }
    UPInt BaseStub;
};

class DocView;

class DocumentListener
{
public:
    virtual ~DocumentListener() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void View_OnHScroll(DocView&, unsigned newScroll) { }
    virtual void View_OnVScroll(DocView&, unsigned newScroll) { }
    virtual void View_OnMaxScrollChanged(DocView&) { }
    virtual void View_OnChanged(DocView&) { }
    virtual unsigned Editor_OnKey(EditorKitBase&, unsigned keyCode) { return keyCode; }
    virtual wchar_t Editor_OnCharacter(EditorKitBase&, wchar_t srcChar) { return srcChar; }
    virtual void Editor_OnChanged(EditorKitBase&) { }
    virtual void Editor_OnCursorMoved(EditorKitBase&) { }
    virtual void Editor_OnCursorBlink(EditorKitBase&, bool cursorState) { }
    virtual bool Editor_OnInsertingText(EditorKitBase&, UPInt pos, UPInt len, const wchar_t*) { return true; }
    virtual bool Editor_OnRemovingText(EditorKitBase&, UPInt pos, UPInt len) { return true; }
};

class Document
{
public:
    void Scaleform_Render_Text_StyledText_Remove(UPInt startPos, UPInt len);
};

class DocView
{
public:
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    void RemoveText(UPInt startPos, UPInt endPos)
    {
        UPInt len = (endPos >= startPos) ? endPos - startPos : 0;
        pDocument->Scaleform_Render_Text_StyledText_Remove(startPos, len);
    }

    UPInt             Stub0[2];
    Document*         pDocument;
    UPInt             Stub1;
    DocumentListener* pDocumentListener;
};

} } // namespace Render::Text

namespace GFx { namespace Text {

class Clipboard
{
public:
    virtual ~Clipboard() { }
};

class EditorKit : public Render::Text::EditorKitBase
{
public:
    virtual void Reserved1() { }
    virtual bool IsReadOnly() const;
    virtual bool HasCompositionString() const { return false; }

    void CutToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);
    void Scaleform_GFx_Text_EditorKit_CopyToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);

    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
};

void EditorKit::CutToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard)
{
    if (pClipboard.GetPtr())
    {
        if (endPos < startPos)
        {
            UPInt t = endPos;
            endPos = startPos;
            startPos = t;
        }
        Scaleform_GFx_Text_EditorKit_CopyToClipboard(startPos, endPos, useRichClipboard);
        if (!IsReadOnly())
        {
            if (pDocView->GetDocumentListener())
            {
                if (!pDocView->GetDocumentListener()->Editor_OnRemovingText(*this, startPos, endPos - startPos))
                    return;
            }
            pDocView->RemoveText(startPos, endPos);
        }
    }
}

} } // namespace GFx::Text

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Text_EditorKit_CutToClipboard

// @f4 0x1423ee2d0  Scaleform/kernel/sf_range.h:501
namespace ns_Scaleform_RangeDataArray_FindNearestRangeIndex_ArrayLH {
namespace Scaleform {
struct ArrayDefaultPolicy {
};

template <class T>
struct RangeData {
    intptr_t NextIndex() const { return Index + Length - 1; }
    bool Contains(intptr_t index) const { return index >= Index && index <= NextIndex(); }
    int CompareTo(intptr_t index) const {
        if (Contains(index))
            return 0;
        if (index < Index)
            return int(Index - index);
        return int(NextIndex() - index);
    }
    intptr_t Index;    // 00
    intptr_t Length;   // 08
    T Data;            // 10
};

template <class T, int SID, class SizePolicy>
class ArrayLH {
public:
    size_t GetSize() const { return Size; }
    const T& operator[](size_t i) const { return Data[i]; }
    T* Data;       // 00
    size_t Size;   // 08
    size_t Policy; // 10
};

template <class T, class Array>
class RangeDataArray {
public:
    size_t FindNearestRangeIndex(intptr_t index) const;
    Array Ranges;
};
}

typedef Scaleform::ArrayLH<Scaleform::RangeData<void*>, 2, Scaleform::ArrayDefaultPolicy> VoidRangeArray;

// src: PC_PDB_2019 0x1423ee2d0
template <>
size_t Scaleform::RangeDataArray<void*, VoidRangeArray>::FindNearestRangeIndex(intptr_t index) const {
    if (Ranges.GetSize() == 0)
        return 0;
    size_t lower = 0;
    size_t upper = Ranges.GetSize() - 1;
    size_t lowerBound = 0;
    while (lower < upper && upper != size_t(-1)) {
        size_t middle = (lower + upper) / 2;
        int c = Ranges[middle].CompareTo(index);
        if (c == 0)
            return middle;
        if (c < 0) {
            lowerBound = lower;
            lower = middle + 1;
        } else {
            upper = middle - 1;
        }
    }
    if (lower == upper && Ranges[lower].CompareTo(index) == 0)
        return lower;
    while (lowerBound < upper && Ranges[lowerBound + 1].CompareTo(index) < 0)
        ++lowerBound;
    return lowerBound;
}
}   // namespace ns_Scaleform_RangeDataArray_FindNearestRangeIndex_ArrayLH

// @f4 0x1423ee420  Scaleform/kernel/sf_range.h:455
namespace ns_Scaleform_RangeDataArray_FindRangeIndex {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    // src: Scaleform (ArrayDefaultPolicy)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    // src: Scaleform (ArrayLH<T, SID, SizePolicy>)
    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt index) const { return Data[index]; }

        T* Data;                // 00
        UPInt Size;             // 08
        SizePolicy Policy;      // 10
    };

    // src: Scaleform (Range)
    class Range
    {
    public:
        SPInt FirstIndex() const { return Index; }
        SPInt LastIndex() const { return Index + Length - 1; }
        bool Contains(SPInt index) const { return index >= FirstIndex() && index <= LastIndex(); }

        int CompareTo(SPInt index) const
        {
            if (Contains(index))
                return 0;
            if (index < Index)
                return int(Index - index);
            return int(LastIndex() - index);
        }

        SPInt Index;    // 00
        UPInt Length;   // 08
    };

    // src: Scaleform (RangeData<T>)
    template <class T>
    class RangeData : public Range
    {
    public:
        T Data;         // 10
    };

    // src: PC_PDB_2019 (RangeDataArray<T, Array>)
    template <class T, class Array = ArrayLH<RangeData<T> > >
    class RangeDataArray
    {
    public:
        UPInt FindRangeIndex(SPInt index) const;

        Array Ranges;   // 00
    };

    // src: PC_PDB_2019 0x1423ee420
    template <class T, class Array>
    UPInt RangeDataArray<T, Array>::FindRangeIndex(SPInt index) const
    {
        UPInt lower = 0;
        UPInt upper = Ranges.GetSize() - 1;
        UPInt mid = 0;
        while (lower < upper && upper != ~UPInt(0))
        {
            mid = (lower + upper) >> 1;
            int cmpRes = Ranges[mid].CompareTo(index);
            if (cmpRes == 0)
                return mid;
            if (cmpRes < 0)
                lower = mid + 1;
            else
                upper = mid - 1;
        }
        if (lower == upper && Ranges[lower].CompareTo(index) == 0)
            return lower;
        return ~UPInt(0);
    }

    template class RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> >;
}
}   // namespace ns_Scaleform_RangeDataArray_FindRangeIndex

// @f4 0x1423ee510  Scaleform/gfx/text/Text_EditorKit.h:110
namespace ns_Scaleform_GFx_Text_CompositionString_GetAllocator {
struct CompositionString {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pDefaultFormat;
    uint64_t pEditorKit;
    void* pAllocator;
};

void* Scaleform_GFx_Text_CompositionString_GetAllocator(CompositionString* self) {
    return self->pAllocator;
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_GetAllocator

// @f4 0x1423ee520  Scaleform/kernel/sf_array.h:100
namespace ns_Scaleform_ArrayDataBase_GetCapacity_RangeData_AllocatorLH {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* Scaleform_ArrayDataBase_GetCapacity_RangeData_AllocatorLH(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_Scaleform_ArrayDataBase_GetCapacity_RangeData_AllocatorLH

// @f4 0x1423ee530  Scaleform/gfx/text/Text_EditorKit.h:340
namespace ns_Scaleform_GFx_Text_EditorKit_GetCompositionString {
struct EditorKit {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pClipboard;
    uint64_t unk20;
    void* unk28;
};

void* Scaleform_GFx_Text_EditorKit_GetCompositionString(EditorKit* self) {
    return self->unk28;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetCompositionString

// @f4 0x1423ee540  Scaleform/gfx/text/Text_EditorKit.cpp:115
namespace ns_Scaleform_GFx_Text_EditorKit_GetCursorPos {
struct EditorKit {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
    void* GetCursorPos();
};

void* EditorKit::GetCursorPos() {
    return unk40;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetCursorPos

// @f4 0x1423ee550  Scaleform/gfx/text/Text_EditorKit.h:125
namespace ns_Scaleform_GFx_Text_CompositionString_GetCursorPosition {
struct CompositionString {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    void* unk70;
    void* GetCursorPosition();
};

void* CompositionString::GetCursorPosition() {
    return unk70;
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_GetCursorPosition

// @f4 0x1423ee560  Scaleform/gfx/text/Text_EditorKit.h:268
namespace ns_Scaleform_GFx_Text_EditorKit_GetCursorRect {
namespace Scaleform { namespace Render {
template <class T> struct Rect
{
    T x1, y1, x2, y2;
    Rect(T ax1, T ay1, T ax2, T ay2) : x1(ax1), y1(ay1), x2(ax2), y2(ay2) {}
};
namespace Text {
template <class T> struct CachedValue
{
    T Value;
    unsigned short FormatCounter;
    CachedValue(const CachedValue& v) : Value(v.Value.x1, v.Value.y1, v.Value.x2, v.Value.y2), FormatCounter(v.FormatCounter) {}
};
}}

namespace GFx { namespace Text {
class EditorKit
{
public:
    Render::Text::CachedValue<Render::Rect<float> > GetCursorRect() const;

    char pad00[0x50];
    Render::Text::CachedValue<Render::Rect<float> > CursorRect;   // 0x50
};

// src: PC_PDB_2019 0x1423ee560
Render::Text::CachedValue<Render::Rect<float> > EditorKit::GetCursorRect() const
{
    return CursorRect;
}
}}}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetCursorRect

// @f4 0x1423ee590  Scaleform/kernel/sf_range.h:156
namespace ns_Scaleform_RangeData_void_GetData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* Scaleform_RangeData_void_GetData(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_Scaleform_RangeData_void_GetData

// @f4 0x1423ee5a0  Scaleform/gfx/text/Text_EditorKit.cpp:1554
namespace ns_Scaleform_GFx_Text_CompositionString_GetDefaultStyles {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp, CompositionString::GetDefaultStyles
// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Highlight.h (HighlightInfo), Src/GFx/Text/Text_EditorKit.h (IMEStyle)
// src: PC_PDB_2019 0x1423ee5a0

namespace Scaleform {

typedef uint8_t UByte;
typedef uint32_t UInt32;
typedef uint64_t UPInt;

namespace Render {

class Color
{
public:
    struct Rgb32 { UByte B; UByte G; UByte R; UByte A; };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                          { }
    inline Color(UByte red, UByte green, UByte blue, UByte a8 = 0) { Channels.G = green; Channels.R = red; Channels.B = blue; Channels.A = a8; }
    inline Color(UInt32 raw32)                              { Raw = raw32; }
    inline Color(const Color& c)                            { Raw = c.Raw; }
    inline Color& operator=(const Color& c)                 { Raw = c.Raw; return *this; }
};

namespace Text {

struct HighlightInfo
{
    enum UnderlineStyle
    {
        Underline_None   = 0,
        Underline_Single = 1,
        Underline_Thick  = 2,
        Underline_Dotted = 3,
        Underline_DottedThick    = 4,
        Underline_DitheredSingle = 5,
        Underline_DitheredThick  = 6
    };
    enum
    {
        Flag_UnderlineStyle     = 0x7,
        Flag_Background         = 0x8,
        Flag_TextColor          = 0x10,
        Flag_UnderlineColor     = 0x20
    };
    Color       BackgroundColor;
    Color       TextColor;
    Color       UnderlineColor;
    UByte       Flags;

    HighlightInfo()                  { Reset(); }
    HighlightInfo(UnderlineStyle st) { Reset(); SetUnderlineStyle(st); }
    HighlightInfo(const HighlightInfo& o) { BackgroundColor = o.BackgroundColor; TextColor = o.TextColor; UnderlineColor = o.UnderlineColor; Flags = o.Flags; }
    HighlightInfo& operator=(const HighlightInfo& o) { BackgroundColor = o.BackgroundColor; TextColor = o.TextColor; UnderlineColor = o.UnderlineColor; Flags = o.Flags; return *this; }

    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }

    void ClearUnderlineStyle() { Flags &= ~Flag_UnderlineStyle; }
    void SetUnderlineStyle(UnderlineStyle us) { ClearUnderlineStyle(); Flags |= (us & Flag_UnderlineStyle); }

    void SetBackgroundColor(const Color& backgr) { Flags |= Flag_Background; BackgroundColor = backgr; }
    void SetTextColor(const Color& color) { Flags |= Flag_TextColor; TextColor = color; }
    void SetUnderlineColor(const Color& color) { Flags |= Flag_UnderlineColor; UnderlineColor = color; }
};

} // Text
} // Render

namespace GFx {
namespace Text {

using Render::Color;
using Render::Text::HighlightInfo;

struct IMEStyle
{
    enum Category
    {
        SC_CompositionSegment   = 0,
        SC_ClauseSegment        = 1,
        SC_ConvertedSegment     = 2,
        SC_PhraseLengthAdj      = 3,
        SC_LowConfSegment       = 4,

        SC_MaxNum
    };
    HighlightInfo   HighlightStyles[SC_MaxNum];
    UByte           PresenceMask;

    IMEStyle() : PresenceMask(0) {}

    void SetElement(UPInt n, const HighlightInfo& hinfo)
    {
        PresenceMask |= (1 << n);
        HighlightStyles[n] = hinfo;
    }
};

class CompositionString
{
public:
    static IMEStyle GetDefaultStyles();
};

IMEStyle CompositionString::GetDefaultStyles()
{
    IMEStyle styles;
    styles.SetElement(IMEStyle::SC_CompositionSegment,
        HighlightInfo(HighlightInfo::Underline_Dotted));
    styles.SetElement(IMEStyle::SC_ClauseSegment,
        HighlightInfo(HighlightInfo::Underline_Thick));
    styles.SetElement(IMEStyle::SC_ConvertedSegment,
        HighlightInfo(HighlightInfo::Underline_Single));
    HighlightInfo plainfo;
    plainfo.SetBackgroundColor(Color(0xFF000000u));
    plainfo.SetTextColor(Color(0xFFFFFFFFu));
    styles.SetElement(IMEStyle::SC_PhraseLengthAdj, plainfo);
    HighlightInfo lcsinfo(HighlightInfo::Underline_Single);
    lcsinfo.SetUnderlineColor(Color(0, 255, 0));
    styles.SetElement(IMEStyle::SC_LowConfSegment, lcsinfo);
    return styles;
}

} // Text
} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_Text_CompositionString_GetDefaultStyles

// @f4 0x1423ee640  Scaleform/gfx/text/Text_EditorKit.h:287
namespace ns_Scaleform_GFx_Text_EditorKit_GetDocument {
struct EditorKit {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* GetDocument();
};

void* EditorKit::GetDocument() {
    return unk10;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetDocument

// @f4 0x1423ee650  Scaleform/gfx/text/Text_EditorKit.h:60
// Pointer to the index-th 16-byte element of an array.
void* Scaleform_GFx_Text_IMEStyle_GetElement(void* base, unsigned __int64 index)
{
    return (char*)base + index * 16;
}

// @f4 0x1423ee660  Scaleform/render/text/Text_DocView.h:756
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAt140(const uint16_t* fields) {
    return fields[160];
}

// @f4 0x1423ee860  Scaleform/kernel/sf_range.h:483
// src: PC_PDB_2019 0x1423ee860 (declaration types; members are read and written at byte offsets)

uint64_t Scaleform_RangeDataArray_FindRangeIndex(uint8_t*, int64_t);

uint8_t* Scaleform_RangeDataArray_GetIteratorAt(uint8_t* self, uint8_t* a1, int64_t a2)
{
    uint64_t v0;
    uint64_t rangeIndex;
    rangeIndex = Scaleform_RangeDataArray_FindRangeIndex(self, a2);
    if ((rangeIndex != 0xffffffffffffffffull)) {
        *(uint64_t*)(a1) = (uint64_t)self;
        *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
        if (((int64_t)rangeIndex < (int64_t)0)) {
            *(uint64_t*)(a1 + 0x8) = (uint64_t)0;
            return a1;
        } else {
            if ((rangeIndex >= *(uint64_t*)(self + 0x8))) {
                v0 = (*(uint64_t*)(self + 0x8) + 0xffffffffffffffffull);
            } else {
                v0 = rangeIndex;
            }
            *(uint64_t*)(a1 + 0x8) = v0;
            return a1;
        }
    } else {
        *(uint64_t*)(a1) = (uint64_t)0;
        *(uint64_t*)(a1 + 0x8) = 0xffffffffffffffffull;
        return a1;
    }
}

// @f4 0x1423ee8e0  Scaleform/kernel/sf_range.h:537
struct RangeDataArrayP;
uint64_t Scaleform_RangeDataArray_FindNearestRangeIndex_Text_EditorKit(const RangeDataArrayP* self, int64_t index);

struct RangeDataArrayP
{
    struct Iterator
    {
        RangeDataArrayP* pArray;
        int64_t Index;
    };

    void* Data;
    uint64_t Size;

    Iterator Scaleform_RangeDataArray_GetIteratorByNearestIndex_Text_EditorKit(int64_t index);
};

RangeDataArrayP::Iterator RangeDataArrayP::Scaleform_RangeDataArray_GetIteratorByNearestIndex_Text_EditorKit(int64_t index)
{
    int64_t i = (int64_t)Scaleform_RangeDataArray_FindNearestRangeIndex_Text_EditorKit(this, index);
    Iterator it;
    it.pArray = this;
    it.Index = 0;
    uint64_t idx;
    if (i < 0)
        idx = 0;
    else if ((uint64_t)i >= Size)
        idx = Size - 1;
    else
        idx = i;
    it.Index = idx;
    return it;
}

// @f4 0x1423ee940  Scaleform/gfx/text/Text_EditorKit.h:118
namespace ns_Scaleform_GFx_Text_CompositionString_GetLength {
struct CompositionString;

struct CompositionString
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

unsigned __int64 Scaleform_Render_Text_Paragraph_GetLength(void*);

void Scaleform_GFx_Text_CompositionString_GetLength(CompositionString* apArg1)
{
    Scaleform_Render_Text_Paragraph_GetLength(&apArg1->m28);
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_GetLength

// @f4 0x1423ee950  Scaleform/render/text/Text_DocView.h:744
namespace ns_Scaleform_Render_Text_DocView_GetLineBuffer {
struct DocView {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
    void* GetLineBuffer();
};

void* DocView::GetLineBuffer() {
    return &unk50;
}
}   // namespace ns_Scaleform_Render_Text_DocView_GetLineBuffer

// @f4 0x1423ee960  Scaleform/gfx/text/Text_EditorKit.h:116
namespace ns_Scaleform_GFx_Text_CompositionString_GetPosition {
struct CompositionString {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

void* Scaleform_GFx_Text_CompositionString_GetPosition(CompositionString* self) {
    return self->unk60;
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_GetPosition

// @f4 0x1423ee970  Scaleform/gfx/text/Text_EditorKit.cpp:1484
namespace ns_Scaleform_GFx_Text_EditorKit_GetRestrict {
// src: reasoned name
struct String {
    char unknown000[1];
};

// The part's member at +0x18.  src: reasoned name
struct RestrictParams {
    char unknown000[0x18];
    String member;
};

// An object with an optional part at +0x30.  src: reasoned name
struct EditorKit {
    char unknown000[0x30];
    RestrictParams* part;

    String* Scaleform_GFx_Text_EditorKit_GetRestrict() const;
};

// The part's member, or the default when there is no part.
String* EditorKit::Scaleform_GFx_Text_EditorKit_GetRestrict() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GetRestrict

// @f4 0x1423ee980  Scaleform/kernel/sf_array.h:451
namespace ns_Scaleform_ArrayBase_GetSize_RangeData_AllocatorLH {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* Scaleform_ArrayBase_GetSize_RangeData_AllocatorLH(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_Scaleform_ArrayBase_GetSize_RangeData_AllocatorLH

// @f4 0x1423ee990  Scaleform/gfx/text/Text_EditorKit.cpp:1573
namespace ns_Scaleform_GFx_Text_CompositionString_GetSourceParagraph {
struct IndexedArray
{
    void** items;
    int32_t count;
};

struct DocView
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct EditorKit
{
    uint8_t unk00[0x10];
    DocView* lookup;
};

struct CompositionString
{
    virtual void unk00() = 0;
    virtual uint64_t unk08() = 0;

    uint8_t unk10[0x10];
    EditorKit* holder;
    void* GetSourceParagraph();
};

struct Result
{
    IndexedArray* array;
    int64_t index;
};

void Scaleform_Render_Text_StyledText_GetParagraphByIndex(void* lookup, Result* result, uint64_t key, int flags);

void* CompositionString::GetSourceParagraph()
{
    uint64_t key = unk08();
    Result it;
    Scaleform_Render_Text_StyledText_GetParagraphByIndex(holder->lookup->unk10, &it, key, 0);

    IndexedArray* array = it.array;
    if (array == 0 || it.index < 0 || it.index >= array->count)
    {
        return 0;
    }
    return array->items[it.index];
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_GetSourceParagraph

// @f4 0x1423ee9f0  Scaleform/gfx/text/Text_EditorKit.h:113
namespace ns_Scaleform_GFx_Text_CompositionString_GetText {
struct CompositionString {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* Scaleform_GFx_Text_CompositionString_GetText(CompositionString* self) {
    return self->unk28;
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_GetText

// @f4 0x1423eea00  Scaleform/gfx/text/Text_EditorKit.h:121
namespace ns_Scaleform_GFx_Text_CompositionString_GetTextFormat {
struct CompositionString;

struct CompositionString
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void Scaleform_Render_Text_Paragraph_GetTextFormatPtr(void*);

void Scaleform_GFx_Text_CompositionString_GetTextFormat(CompositionString* apArg1)
{
    Scaleform_Render_Text_Paragraph_GetTextFormatPtr(&apArg1->m28);
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_GetTextFormat

// @f4 0x1423eea10  Scaleform/gfx/text/Text_EditorKit.cpp:1400
namespace ns_Scaleform_GFx_Text_EditorKit_GlyphPos2TextPos {
// src: PC_PDB_2019 0x1423eea10
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp line 1399 (EditorKit::GlyphPos2TextPos)
// Layouts: Text_EditorKit.h (EditorKit, CompositionString), SF_RefCount.h (Ptr)

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

namespace Render { namespace Text {

class Paragraph
{
public:
    UPInt StartIndex;
    UPInt Length;

    UPInt GetStartIndex() const { return StartIndex; }
    UPInt GetLength() const { return Length; }
};

class EditorKitBase
{
public:
    virtual ~EditorKitBase() { }
    UPInt BaseStub;
};

} } // namespace Render::Text

namespace GFx { namespace Text {

class CompositionString
{
public:
    virtual void Reserved0() { }
    virtual UPInt GetPosition() const { return String.GetStartIndex(); }
    virtual UPInt GetLength() const { return String.GetLength(); }

    Render::Text::Paragraph String;
};

class EditorKit : public Render::Text::EditorKitBase
{
public:
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual bool HasCompositionString() const { return (pComposStr.GetPtr() && pComposStr->GetLength() > 0); }

    virtual UPInt GlyphPos2TextPos(UPInt glyphPos);

    Ptr<void> pDocView;
    Ptr<void> pClipboard;
    Ptr<void> pKeyMap;
    Ptr<CompositionString> pComposStr;
};

UPInt EditorKit::GlyphPos2TextPos(UPInt glyphPos)
{
    if (HasCompositionString())
    {
        if (glyphPos <= pComposStr->GetPosition())
            return glyphPos;
        if (glyphPos >= pComposStr->GetPosition() + pComposStr->GetLength())
        {
            return glyphPos - pComposStr->GetLength();
        }
        else
            return pComposStr->GetPosition();
    }
    return glyphPos;
}

} } // namespace GFx::Text

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Text_EditorKit_GlyphPos2TextPos

// @f4 0x1423eeaa0  Scaleform/gfx/text/Text_EditorKit.h:339
namespace ns_Scaleform_GFx_Text_EditorKit_HasCompositionString {
struct EditorKit;
class CompositionString;

struct EditorKit
{
	char pad00[0x28];
	CompositionString* p28;
};

class CompositionString
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned __int64 V2();
};

unsigned char Scaleform_GFx_Text_EditorKit_HasCompositionString(EditorKit* apThis)
{
	CompositionString* p282 = apThis->p28;
	if (p282)
	{
	unsigned __int64 r0 = p282->V2();
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_HasCompositionString

// @f4 0x1423eeaf0  Scaleform/gfx/text/Text_EditorKit.cpp:1620
namespace ns_Scaleform_GFx_Text_CompositionString_HighlightText {
// src: PC_PDB_2019 0x1423eeaf0

namespace Scaleform {

template <typename T>
struct Ptr {
    T* pObject;
};

namespace Render {
namespace Text {

class TextFormat;
class Allocator;

struct HighlightInfo {
    uint32_t TextColor;
    uint32_t BackgroundColor;
    uint32_t UnderlineColor;
    uint8_t Flags;

    HighlightInfo& operator=(const HighlightInfo& o) {
        TextColor = o.TextColor;
        BackgroundColor = o.BackgroundColor;
        UnderlineColor = o.UnderlineColor;
        Flags = o.Flags;
        return *this;
    }
};

struct HighlightDesc {
    uint64_t StartPos;
    uint64_t Length;
    uint64_t Offset;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t Id;
    HighlightInfo Info;
};

class Highlighter {
public:
    HighlightDesc* GetHighlighterPtr(unsigned int id);
};

class DocView {
public:
    Highlighter* CreateHighlighterManager();
    void UpdateHighlight(const HighlightDesc& desc);
};

class Paragraph {
    uint8_t pad[72];
};

class CompositionStringBase {
public:
    virtual ~CompositionStringBase() {}
    virtual uint64_t GetPosition() const = 0;
    uint64_t unk08;
};

} // namespace Text
} // namespace Render

namespace GFx {
namespace Text {

class EditorKit {
public:
    uint8_t pad00[0x10];
    Render::Text::DocView* pDocView;
    uint8_t pad18[0x89];
    uint8_t Flags;

    bool ScrollToPosition(uint64_t pos, bool b1, bool b2);
};

struct IMEStyle {
    enum Category {
        SC_CompositionSegment = 0
    };
    Render::Text::HighlightInfo Styles[5];
    uint32_t Flags;
};

class CompositionString : public Render::Text::CompositionStringBase {
public:
    Ptr<Render::Text::TextFormat> pDefaultFormat;
    EditorKit* pEditorKit;
    Ptr<Render::Text::Allocator> pAllocator;
    Render::Text::Paragraph String;
    uint64_t CursorPos;
    bool HasHighlightingFlag;
    IMEStyle Styles;
    unsigned int HighlightIds[10];
    unsigned char HighlightIdsUsed;

    void HighlightText(unsigned __int64 pos, unsigned __int64 len, IMEStyle::Category styleCategory);
};

void CompositionString::HighlightText(unsigned __int64 pos, unsigned __int64 len, IMEStyle::Category styleCategory) {
    HasHighlightingFlag = true;
    if (HighlightIdsUsed >= 10) {
        return;
    }
    Render::Text::DocView* docView = pEditorKit->pDocView;
    Render::Text::Highlighter* highlighter = docView->CreateHighlighterManager();
    unsigned int id = HighlightIds[HighlightIdsUsed++];
    Render::Text::HighlightDesc* desc = highlighter->GetHighlighterPtr(id);
    desc->StartPos = GetPosition();
    desc->Offset = pos;
    desc->Length = len;
    desc->Info = Styles.Styles[styleCategory];
    pEditorKit->pDocView->UpdateHighlight(*desc);
    if (len) {
        pEditorKit->ScrollToPosition(pos + GetPosition() + len, false, (pEditorKit->Flags & 1) != 0);
        pEditorKit->ScrollToPosition(pos + GetPosition(), false, (pEditorKit->Flags & 1) != 0);
    }
}

} // namespace Text
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Text_CompositionString_HighlightText

// @f4 0x1423eec50  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_RangeData_AllocatorLH {
extern "C" void* memmove_2(void* dst, const void* src, size_t n);

namespace sf_ia {

struct SpanHeader {
    uint64_t a;
    uint64_t b;
    SpanHeader(const SpanHeader& o) {
        uint64_t t0 = o.a;
        uint64_t t1 = o.b;
        a = t0;
        b = t1;
    }
};

struct RangeItem {
    SpanHeader p;
    uint64_t c;
    RangeItem(const RangeItem& o) : p(o.p), c(o.c) {}
};

struct ArrayData {
    RangeItem* Data;
    size_t Size;
    size_t Policy;
};

struct ArrayBase {
    ArrayData Data;
    __forceinline void InsertAt(size_t index, const RangeItem& val);
};

} // namespace sf_ia

extern "C" void Scaleform_ArrayData_Resize_RangeData_2(sf_ia::ArrayData* self, size_t newSize);

namespace sf_ia {

__forceinline void ArrayBase::InsertAt(size_t index, const RangeItem& val) {
    Scaleform_ArrayData_Resize_RangeData_2(&Data, Data.Size + 1);
    if (index < Data.Size - 1) {
        memmove_2(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(RangeItem));
    }
    RangeItem* dst = Data.Data + index;
    if (dst) {
        ::new (dst) RangeItem(val);
    }
}

} // namespace sf_ia

extern "C" void Scaleform_ArrayBase_InsertAt_RangeData_AllocatorLH(sf_ia::ArrayBase* self, size_t index, const sf_ia::RangeItem& val) {
    self->InsertAt(index, val);
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_RangeData_AllocatorLH

// @f4 0x1423eed00  Scaleform/gfx/text/Text_EditorKit.cpp:1338
namespace ns_Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors {
extern "C" void Scaleform_Render_Text_DocView_SetSelectionTextColor(void* self, uint32_t value);
extern "C" void Scaleform_Render_Text_DocView_SetSelectionBackgroundColor(void* self, uint32_t value);

struct EditorKit {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x78];
    uint32_t u90;
    uint32_t u94;
    uint32_t u98;
    uint32_t u9c;
    uint16_t flagsA0;
};

extern "C" void Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors(EditorKit* self)
{
    if (self->flagsA0 & 0x400) {
        Scaleform_Render_Text_DocView_SetSelectionTextColor(self->ptr10, self->u94);
        Scaleform_Render_Text_DocView_SetSelectionBackgroundColor(self->ptr10, self->u90);
    } else {
        Scaleform_Render_Text_DocView_SetSelectionTextColor(self->ptr10, self->u9c);
        Scaleform_Render_Text_DocView_SetSelectionBackgroundColor(self->ptr10, self->u98);
    }
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_InvalidateSelectionColors

// @f4 0x1423eeda0  Scaleform/kernel/sf_range.h:261
struct Scaleform_RangeDataArray_Iterator_IsFinished_ArrayLH_Container
{
    uint64_t unk00;
    uint64_t size; // 0x08
};

// Reasoned: whether an iterator (container at 0x00, index at 0x08) is out of range.
struct Scaleform_RangeDataArray_Iterator_IsFinished_ArrayLH_Iterator
{
    bool Scaleform_RangeDataArray_Iterator_IsFinished_ArrayLH() const;

    Scaleform_RangeDataArray_Iterator_IsFinished_ArrayLH_Container* container; // 0x00
    int64_t                  index;     // 0x08
};

bool Scaleform_RangeDataArray_Iterator_IsFinished_ArrayLH_Iterator::Scaleform_RangeDataArray_Iterator_IsFinished_ArrayLH() const
{
    if (index < 0 || (uint64_t)index >= container->size)
        return true;
    return false;
}

// @f4 0x1423eedc0  Scaleform/gfx/text/Text_EditorKit.h:253
namespace ns_Scaleform_GFx_Text_EditorKit_IsFocused {
// An object with packed flags at +0xa0.  src: reasoned name
struct EditorKit {
    char unknown000[0xa0];
    uint16_t bits;

    uint32_t Scaleform_GFx_Text_EditorKit_IsFocused() const;
};

// The 1-bit field at bit 10.
uint32_t EditorKit::Scaleform_GFx_Text_EditorKit_IsFocused() const
{
    return (bits >> 10) & 1;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_IsFocused

// @f4 0x1423eedd0  Scaleform/gfx/text/Text_EditorKit.h:208
namespace ns_Scaleform_GFx_Text_EditorKit_IsLastDoubleClickFlagSet {
// An object with packed flags at +0xa0.  src: reasoned name
struct EditorKit {
    char unknown000[0xa0];
    uint16_t bits;

    uint32_t Scaleform_GFx_Text_EditorKit_IsLastDoubleClickFlagSet() const;
};

// The 1-bit field at bit 9.
uint32_t EditorKit::Scaleform_GFx_Text_EditorKit_IsLastDoubleClickFlagSet() const
{
    return (bits >> 9) & 1;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_IsLastDoubleClickFlagSet

// @f4 0x1423eede0  Scaleform/render/text/Text_LineBuffer.h:1092

uint32_t Scaleform_Render_Text_LineBuffer_GetVScrollOffsetInFixp(void* object);
void Scaleform_Render_Text_LineBuffer_IsLineVisible_float(void* object, uint32_t value, float delta);

void Scaleform_Render_Text_LineBuffer_IsLineVisible_Text_EditorKit(void* object, uint32_t value)
{
    uint32_t current = Scaleform_Render_Text_LineBuffer_GetVScrollOffsetInFixp(object);
    float delta = -(float)(int64_t)(uint64_t)current;
    Scaleform_Render_Text_LineBuffer_IsLineVisible_float(object, value, delta);
}

// @f4 0x1423eee30  Scaleform/gfx/text/Text_EditorKit.h:224
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAtA0By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[80]) & 0x1;
}

// @f4 0x1423eee40  Scaleform/gfx/text/Text_EditorKit.h:204
namespace ns_Scaleform_GFx_Text_EditorKit_IsShiftPressed {
// An object with packed flags at +0xa0.  src: reasoned name
struct EditorKit {
    char unknown000[0xa0];
    uint16_t bits;

    uint32_t Scaleform_GFx_Text_EditorKit_IsShiftPressed() const;
};

// The 1-bit field at bit 6.
uint32_t EditorKit::Scaleform_GFx_Text_EditorKit_IsShiftPressed() const
{
    return (bits >> 6) & 1;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_IsShiftPressed

// @f4 0x1423eee50  Scaleform/render/text/Text_Core.h:666
// src: REASONED compares an unsigned field with the requested or fixed value.
bool WordAt10Equals(const uint16_t* fields, uint16_t expected) {
    return fields[8] == expected;
}

// @f4 0x1423eee60  Scaleform/gfx/text/Text_EditorKit.h:249
namespace ns_Scaleform_GFx_Text_EditorKit_IsWideCursor {
// An object with packed flags at +0xa0.  src: reasoned name
struct EditorKit {
    char unknown000[0xa0];
    uint16_t bits;

    uint32_t Scaleform_GFx_Text_EditorKit_IsWideCursor() const;
};

// The 1-bit field at bit 8.
uint32_t EditorKit::Scaleform_GFx_Text_EditorKit_IsWideCursor() const
{
    return (bits >> 8) & 1;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_IsWideCursor

// @f4 0x1423eee70  Scaleform/render/text/Text_StyledText.h:145
// Object whose running count at 0x44 this bumps.
struct CounterObject {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    uint32_t unk40;  // 0x40
    uint16_t count;  // 0x44
};

void Scaleform_Render_Text_Paragraph_MarkToReformat(CounterObject* object)
{
    object->count++;
}

// @f4 0x1423eee80  Scaleform/gfx/text/Text_EditorKit.cpp:1029
#pragma push_macro("SF_MAX_UPINT")
namespace ns_Scaleform_GFx_Text_EditorKit_OnChar {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp, EditorKit::OnChar
// src: PC_PDB_2019 0x1423eee80

namespace Scaleform {

typedef size_t   UPInt;
typedef ptrdiff_t SPInt;
typedef unsigned int UInt32;

#define SF_MAX_UPINT ((UPInt)-1)

struct ArrayDefaultPolicy {};

template<class T, int SID, class Policy>
class ArrayLH
{
public:
    UPInt GetSize() const { return Size; }
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};

namespace Alg {
template <typename T> inline const T PMin(const T a, const T b) { return (a < b) ? a : b; }
template <typename T> inline const T PMax(const T a, const T b) { return (b < a) ? a : b; }

}
using Alg::PMin;
using Alg::PMax;

int SFtowupper(wchar_t charCode);
int SFtowlower(wchar_t charCode);

template<class T>
class RangeData
{
public:
    SPInt Index;
    UPInt Length;
    T     Data;
};

template <class T, class Array>
class RangeDataArray
{
    UPInt FindRangeIndex(SPInt index) const;
public:
    typedef RangeData<T> TypedRangeData;
    typedef Array        RangeArrayType;

    RangeArrayType Ranges;

    UPInt Count() const { return Ranges.GetSize(); }

    class Iterator
    {
        friend class RangeDataArray<T, Array>;
        RangeDataArray<T, Array>*   pArray;
        SPInt                       Index;

        explicit Iterator(RangeDataArray<T, Array>& arr) : pArray(&arr), Index(0) {}
    public:
        Iterator(const Iterator& it) : pArray(it.pArray), Index(it.Index) {}
        Iterator() : pArray(0), Index(-1) {}

        Iterator operator+(SPInt delta) const
        {
            Iterator it(*this);
            if (Index + delta < 0)
                it.Index = 0;
            else if (UPInt(Index + delta) >= pArray->Count())
                it.Index = pArray->Count() - 1;
            else
                it.Index += delta;
            return it;
        }
        bool IsFinished() const { return Index < 0 || UPInt(Index) >= pArray->Count(); }
    };
    Iterator Begin() { return Iterator(*this); }
    Iterator GetIteratorAt(SPInt index)
    {
        UPInt rangeIndex = FindRangeIndex(index);
        if (rangeIndex != SF_MAX_UPINT)
            return Begin() + rangeIndex;
        return Iterator();
    }
};

namespace Render { namespace Text {

class EditorKitBase
{
public:
    virtual ~EditorKitBase() {}
    virtual void AddDrawCursorInfo(void* bld) = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool HasCompositionString() const = 0;
    virtual UPInt TextPos2GlyphOffset(UPInt textPos) = 0;
    virtual UPInt TextPos2GlyphPos(UPInt textPos) = 0;
    virtual UPInt GlyphPos2TextPos(UPInt glyphPos) = 0;
    virtual void* GetCompositionString() = 0;
    int RefCount;
};

class StyledText
{
public:
    char pad[0x40];
    unsigned char RTFlags;
    bool IsNewLine0D() const { return (RTFlags & 2) != 0; }
    unsigned char NewLineChar() const { return IsNewLine0D() ? '\r' : '\n'; }
};

class DocView
{
public:
    enum CommandType
    {
        Cmd_InsertChar,
        Cmd_InsertPlainText,
        Cmd_InsertStyledText,
        Cmd_DeleteChar,
        Cmd_DeleteText,
        Cmd_ReplaceTextByChar,
        Cmd_ReplaceTextByPlainText,
        Cmd_ReplaceTextByStyledText,
        Cmd_BackspaceChar
    };
    struct InsertCharCommand
    {
        UPInt   PosAt;
        wchar_t CharCode;
        InsertCharCommand(UPInt pos, wchar_t c):PosAt(pos), CharCode(c) {}
    };
    struct ReplaceTextByCharCommand
    {
        UPInt   BeginPos;
        UPInt   EndPos;
        wchar_t CharCode;
        ReplaceTextByCharCommand(UPInt startPos, UPInt endPos, wchar_t c):
            BeginPos(startPos), EndPos(endPos), CharCode(c) {}
    };
    class DocumentListener
    {
    public:
        virtual ~DocumentListener() {}
        virtual void s1() {}
        virtual void s2() {}
        virtual void s3() {}
        virtual void s4() {}
        virtual void s5() {}
        virtual void s6() {}
        virtual void s7() {}
        virtual void s8() {}
        virtual void Editor_OnChanged(EditorKitBase& ) {}
    };

    UPInt EditCommand(CommandType cmdId, const void* command);

    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    bool IsMultiline() const { return (Flags & 4) != 0; }
    unsigned char NewLineChar() const { return pDocument->NewLineChar(); }
    UPInt GetBeginSelection() const { return PMin(BeginSelection, EndSelection); }
    UPInt GetEndSelection()   const { return PMax(BeginSelection, EndSelection); }

    char              pad0[0x10];
    StyledText*       pDocument;
    char              pad1[0x8];
    DocumentListener* pDocumentListener;
    char              pad2[0x10];
    UPInt             BeginSelection;
    UPInt             EndSelection;
    char              pad3[0x148 - 0x48];
    unsigned char     Flags;
};

}} // Render::Text

namespace GFx { namespace Text {

using Render::Text::DocView;

template<class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

template<class T>
class AutoPtr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

class EditorKit : public Render::Text::EditorKitBase
{
public:
    enum
    {
        Flags_ReadOnly              = 1,
        Flags_MouseCaptured         = 0x20,
        Flags_ShiftPressed          = 0x40,
        Flags_OverwriteMode         = 0x80
    };

    struct RestrictParams
    {
        typedef RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> > RestrictRangesArrayType;
        RestrictRangesArrayType RestrictRanges;
    };

    Ptr<DocView>        pDocView;
    void*               pClipboard;
    void*               pKeyMap;
    void*               pComposStr;
    AutoPtr<RestrictParams> pRestrict;
    UPInt               pad56;
    UPInt               CursorPos;
    char                pad72[0xa0 - 72];
    unsigned short      Flags;

    virtual bool IsReadOnly() const { return (Flags & Flags_ReadOnly) != 0; }
    void ClearShiftPressed()   { Flags &= (~Flags_ShiftPressed); }
    bool IsOverwriteMode() const { return (Flags & Flags_OverwriteMode) != 0; }
    bool IsMouseCaptured() const { return (Flags & Flags_MouseCaptured) != 0; }
    DocView* GetDocument() const { return pDocView; }
    void SetCursorPos(UPInt pos, bool selectionAllowed);

    bool CheckRestrict(wchar_t wcharCode) const
    {
        if (pRestrict)
        {
            return !(pRestrict->RestrictRanges.GetIteratorAt(int(wcharCode)).IsFinished());
        }
        return true;
    }

    bool OnChar(unsigned long wcharCode);
};

bool EditorKit::OnChar(unsigned long wcharCode)
{
    if (!wcharCode || IsMouseCaptured())
        return false;

    if (pRestrict)
    {
        if (!CheckRestrict(wchar_t(wcharCode)))
        {
            int up  = SFtowupper((wchar_t)wcharCode);
            int low = SFtowlower((wchar_t)wcharCode);
            if ((int)wcharCode != up)
                wcharCode = (UInt32)up;
            else
                wcharCode = (UInt32)low;
            if (!CheckRestrict(wchar_t(wcharCode)))
                return false;
        }
    }

    DocView* pdocument = GetDocument();
    bool rv = false;
    UPInt newPos = CursorPos;

    UPInt beginSel = pDocView->GetBeginSelection(),
          endSel   = pDocView->GetEndSelection();

    bool needChangeNotify = false;
    if (!IsReadOnly())
    {
        wchar_t wc;
        wc = (wchar_t)wcharCode;
        if (wc == 13 || wc >= 32)
        {
            if (wc >= 32)
            {
                if (beginSel == endSel && IsOverwriteMode())
                {
                    ++endSel;
                }
                if (beginSel == endSel)
                {
                    DocView::InsertCharCommand cmd(CursorPos, wc);
                    newPos += pDocView->EditCommand(DocView::Cmd_InsertChar, &cmd);
                    needChangeNotify = true;
                }
                else
                {
                    DocView::ReplaceTextByCharCommand cmd(beginSel, endSel, wc);
                    UPInt res = pDocView->EditCommand(DocView::Cmd_ReplaceTextByChar, &cmd);
                    newPos = PMin(beginSel, endSel) + res;
                    needChangeNotify = true;
                }
            }
            else
            {
                if (pDocView->IsMultiline())
                {
                    ClearShiftPressed();
                    if (beginSel == endSel)
                    {
                        DocView::InsertCharCommand cmd(CursorPos, pDocView->NewLineChar());
                        pDocView->EditCommand(DocView::Cmd_InsertChar, &cmd);
                        ++newPos;
                        needChangeNotify = true;
                    }
                    else
                    {
                        DocView::ReplaceTextByCharCommand cmd(beginSel, endSel, pDocView->NewLineChar());
                        pDocView->EditCommand(DocView::Cmd_ReplaceTextByChar, &cmd);
                        newPos = PMin(beginSel, endSel) + 1;
                        needChangeNotify = true;
                    }
                }
            }
            if (CursorPos != newPos || beginSel != newPos || endSel != newPos)
            {
                SetCursorPos(newPos, false);
                rv = true;
            }
            if (needChangeNotify)
            {
                if (pdocument->GetDocumentListener())
                {
                    pdocument->GetDocumentListener()->Editor_OnChanged(*this);
                }
            }
        }
    }

    return rv;
}

}}}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_OnChar
#pragma pop_macro("SF_MAX_UPINT")

// @f4 0x1423ef150  Scaleform/gfx/text/Text_EditorKit.cpp:1126
namespace ns_Scaleform_GFx_Text_EditorKit_OnDocumentChanged {
// src: Scaleform GFx 4.3.28, Src/GFx/Text/Text_EditorKit.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423ef150
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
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
};
}
namespace Scaleform {
class SysAllocBase
{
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
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template <class T>
class RangeData : public Range
{
};
template <class T, class Array = Scaleform::Array<RangeData<T> > >
class RangeDataArray
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
class Color
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform {
namespace Render {
namespace Text {
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
};
template <typename T>
struct CachedValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
public:
    UPInt GetLength() const;
};
}}}
namespace Scaleform { namespace Render {
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
public:
    class Builder
    {
    };
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class CompositionStringBase : public RefCountBase<CompositionStringBase, StatRender_Text_Mem>
{
};
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
public:
    virtual void AddDrawCursorInfo(TextLayout::Builder& bld) =0;
    virtual bool IsReadOnly() const = 0;
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    enum ViewNotificationMasks
    {
        ViewNotify_SignificantMask          = 0x100,
        ViewNotify_FormatChange             = 0x1,
        ViewNotify_TextChange               = 0x2,
        ViewNotify_ScrollingParamsChange    = 0x4,
        ViewNotify_SignificantFormatChange  = ViewNotify_SignificantMask | ViewNotify_FormatChange,
        ViewNotify_SignificantTextChange    = ViewNotify_SignificantMask | ViewNotify_TextChange,
    };
    UPInt   GetLength() const { return pDocument->GetLength(); }
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
};
}}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class Clipboard : public State
{
};
class TextKeyMap : public State
{
};
}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
class CompositionString : public CompositionStringBase
{
};
class EditorKit : public Render::Text::EditorKitBase
{
protected:
    enum
    {
        Flags_ReadOnly              = 1,
        Flags_Selectable            = 2,
        Flags_UseRichClipboard      = 4,
        Flags_CursorBlink           = 8,
        Flags_CursorTimerBlocked    = 0x10,
        Flags_MouseCaptured         = 0x20,
        Flags_ShiftPressed          = 0x40,
        Flags_OverwriteMode         = 0x80,
        Flags_WideCursor            = 0x100,
        Flags_LastDoubleClick       = 0x200,
        Flags_Focused               = 0x400
    };
    Ptr<DocView>        pDocView;
    Ptr<Clipboard>  pClipboard;
    Ptr<TextKeyMap>     pKeyMap;
    Ptr<CompositionString> pComposStr;
    struct RestrictParams : public NewOverrideBase<StatMV_Text_Mem>
    {
    };
    AutoPtr<RestrictParams> pRestrict;
    UPInt               CursorPos;
    CachedValue<RectF>  CursorRect;
    Double              CursorTimer;
    Double              LastAdvanceTime;
    float               LastHorizCursorPos;
    Render::PointF      LastMousePos;
    UInt32              LastClickTime;
    UInt32              ActiveSelectionBkColor;
    UInt32              ActiveSelectionTextColor;
    UInt32              InactiveSelectionBkColor;
    UInt32              InactiveSelectionTextColor;
    UInt16              Flags;
    virtual void OnDocumentChanged(unsigned notifyMask);
public:
    bool IsSelectable() const{ return (Flags & Flags_Selectable) != 0; }
    void SetCursorPos(UPInt pos, bool selectionAllowed);
    void SetCursorPos(UPInt pos) { SetCursorPos(pos, IsSelectable()); }
};
}}}
namespace Scaleform { namespace GFx { namespace Text {
void EditorKit::OnDocumentChanged(unsigned notifyMask)
{
    if (notifyMask & DocView::ViewNotify_SignificantTextChange)
    {
        if (!IsReadOnly() || IsSelectable())
        {
            SetCursorPos(0);
        }
    }
    else
    {
        if (CursorPos > pDocView->GetLength())
            SetCursorPos(pDocView->GetLength());
    }
}
}}}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_OnDocumentChanged

// @f4 0x1423ef1d0  Scaleform/gfx/text/Text_EditorKit.cpp:665
namespace ns_Scaleform_GFx_Text_EditorKit_OnKeyDown {
// src: Scaleform GFx 4.3.28, GFx/Text/Text_EditorKit.cpp, EditorKit::OnKeyDown
// src: PC_PDB_2019 0x1423ef1d0
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;
typedef unsigned char UByte;

namespace Alg {
template <typename T> inline const T PMin(const T a, const T b) { return (a < b) ? a : b; }
template <typename T> inline const T PMax(const T a, const T b) { return (b < a) ? a : b; }
}

class KeyModifiers
{
public:
    UByte States;
};

namespace Render {

template<typename T>
class __declspec(align(16)) Rect
{
public:
    T x1, y1, x2, y2;
    Rect() : x1(0), y1(0), x2(0), y2(0) {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    Rect& operator = (const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
};
typedef Rect<float> RectF;

namespace Text {

class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void ReservedE1();
    virtual bool IsReadOnly() const;
    void* pEditorKitBaseData;
};

class StyledText
{
public:
    UPInt GetLength() const;
};

class DocView
{
public:
    enum CommandType
    {
        Cmd_InsertChar,
        Cmd_InsertPlainText,
        Cmd_InsertStyledText,
        Cmd_DeleteChar,
        Cmd_DeleteText,
        Cmd_ReplaceTextByChar,
        Cmd_ReplaceTextByPlainText,
        Cmd_ReplaceTextByStyledText,
        Cmd_BackspaceChar
    };
    struct DeleteCharCommand
    {
        UPInt   PosAt;
        DeleteCharCommand(UPInt pos):PosAt(pos) {}
    };
    struct DeleteTextCommand
    {
        UPInt   BeginPos;
        UPInt   EndPos;
        DeleteTextCommand(UPInt startPos, UPInt endPos):
        BeginPos(startPos), EndPos(endPos) {}
    };

    class DocumentListener
    {
    public:
        virtual void ReservedD0();
        virtual void ReservedD1();
        virtual void ReservedD2();
        virtual void ReservedD3();
        virtual void ReservedD4();
        virtual void ReservedD5();
        virtual void ReservedD6();
        virtual unsigned Editor_OnKey(EditorKitBase& , unsigned keyCode);
        virtual wchar_t  Editor_OnCharacter(EditorKitBase& , wchar_t srcChar);
        virtual void     Editor_OnChanged(EditorKitBase& );
    };

    char padV0[0x10];
    StyledText* pDocument;
    char padV1[0x20 - 0x18];
    DocumentListener* pDocumentListener;
    char padV2[0x38 - 0x28];
    UPInt BeginSelection;
    UPInt EndSelection;
    char padV3[0x70 - 0x48];
    unsigned FirstVisibleLine;

    StyledText* GetStyledText() const { return pDocument; }
    DocumentListener* GetDocumentListener() const { return pDocumentListener; }
    UPInt GetBeginSelection() const      { return Alg::PMin(BeginSelection, EndSelection); }
    UPInt GetEndSelection()   const      { return Alg::PMax(BeginSelection, EndSelection); }
    unsigned GetVScrollOffsetValue() const { return FirstVisibleLine; }

    unsigned GetLineIndexOfChar(UPInt charIndex);
    UPInt GetLineOffset(unsigned lineIndex);
    UPInt GetLineLength(unsigned lineIndex, bool* phasNewLine = 0);
    unsigned GetBottomVScroll();
    UPInt GetCursorPosInLine(unsigned lineIndex, float horizPos);
    unsigned GetLinesCount();
    UPInt EditCommand(CommandType cmdId, const void* cmd);
    void SetSelection(UPInt startPos, UPInt endPos, bool noNotification = true);
    void SetDefaultTextAndParaFormat(UPInt pos);
};

class LineBuffer
{
public:
    class Line
    {
    public:
        enum Alignment { Align_Left };
    };
};

} // Text
} // Render

namespace GFx {

class TextKeyMap
{
public:
    enum KeyAction
    {
        KeyAct_None,
        KeyAct_ToggleSelectionMode,
        KeyAct_EnterSelectionMode,
        KeyAct_LeaveSelectionMode,
        KeyAct_Left,
        KeyAct_Right,
        KeyAct_Up,
        KeyAct_Down,
        KeyAct_PageUp,
        KeyAct_PageDown,
        KeyAct_LineHome,
        KeyAct_LineEnd,
        KeyAct_PageHome,
        KeyAct_PageEnd,
        KeyAct_DocHome,
        KeyAct_DocEnd,
        KeyAct_Backspace,
        KeyAct_Delete,
        KeyAct_Return,
        KeyAct_Copy,
        KeyAct_Paste,
        KeyAct_Cut,
        KeyAct_SelectAll
    };
    enum KeyState
    {
        State_Down,
        State_Up
    };
    struct KeyMapEntry
    {
        KeyAction           Action;
        unsigned            KeyCode;
        unsigned            SpecKeysPressed;
        KeyState            mState;
    };
    const KeyMapEntry* Find(unsigned keyCode, const KeyModifiers& specKeys, KeyState state) const;
};

class Clipboard
{
public:
    void ReservedC();
};

namespace Text {

using Render::RectF;
using Render::Text::DocView;
using Render::Text::EditorKitBase;
using Render::Text::LineBuffer;

class EditorKit : public EditorKitBase
{
public:
    enum
    {
        Flags_ReadOnly              = 1,
        Flags_Selectable            = 2,
        Flags_UseRichClipboard      = 4,
        Flags_ShiftPressed          = 0x40
    };

    DocView* pDocView;
    Clipboard* pClipboard;
    TextKeyMap* pKeyMap;
    char padE0[0x40 - 0x28];
    UPInt CursorPos;
    char padE1[0x80 - 0x48];
    float LastHorizCursorPos;
    char padE2[0xa0 - 0x84];
    unsigned short Flags;

    DocView* GetDocument() const { return pDocView; }
    void ClearShiftPressed()   { Flags &= (~Flags_ShiftPressed); }
    void SetShiftPressed()     { Flags |= Flags_ShiftPressed; }
    bool IsShiftPressed() const{ return (Flags & Flags_ShiftPressed) != 0; }
    bool IsSelectable() const{ return (Flags & Flags_Selectable) != 0; }
    bool DoesUseRichClipboard() const{ return (Flags & Flags_UseRichClipboard) != 0; }

    void SetCursorPos(UPInt pos, bool selectionAllowed);
    void SetCursorPos(UPInt pos) { SetCursorPos(pos, IsSelectable()); }
    bool CalcCursorRectOnScreen
        (UPInt charIndex, RectF* pcursorRect, unsigned* plineIndex = 0, unsigned* pglyphIndex = 0, bool avoidComposStr = true,
         LineBuffer::Line::Alignment* plineAlignment = 0);
    void CopyToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);
    void CutToClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);
    UPInt PasteFromClipboard(UPInt startPos, UPInt endPos, bool useRichClipboard);

    bool OnKeyDown(int keyCode, const KeyModifiers& specKeysState);
};

bool EditorKit::OnKeyDown(int keyCode, const KeyModifiers& specKeysState)
{
    DocView* pdocument = GetDocument();
    UPInt len = pdocument->GetStyledText()->GetLength();
    bool rv = false;
    UPInt newPos = CursorPos;

    if (pdocument->GetDocumentListener())
    {
        keyCode = pdocument->GetDocumentListener()->Editor_OnKey(*this, keyCode);
    }
    bool  needChangeNotify = false, noActions = false, isShiftPressed = IsShiftPressed();
    float lastHorizCursorPos = -1;
    UPInt beginSel = pDocView->GetBeginSelection(),
          endSel   = pDocView->GetEndSelection();

    if (pKeyMap)
    {
        const TextKeyMap::KeyMapEntry* pke = pKeyMap->Find(keyCode, specKeysState, TextKeyMap::State_Down);
        if (!pke)
            noActions = true;
        else
        {
            switch(pke->Action)
            {
            case TextKeyMap::KeyAct_EnterSelectionMode:
                if (IsSelectable())
                {
                    isShiftPressed = true;
                }
                noActions = true;
                break;
            case TextKeyMap::KeyAct_Left:
                {
                    if (newPos == (UPInt)-1)
                        newPos = len;
                    if (newPos > 0)
                        newPos -= 1;
                    if (!IsShiftPressed())
                    {
                        if (beginSel != endSel)
                            newPos = Alg::PMin(beginSel, endSel);
                    }
                    break;
                }
            case TextKeyMap::KeyAct_Right:
                {
                    if (newPos == (UPInt)-1)
                        newPos = len;
                    else if (newPos < len)
                        newPos += 1;
                    if (!IsShiftPressed())
                    {
                        if (beginSel != endSel)
                            newPos = Alg::PMax(beginSel, endSel);
                    }
                    break;
                }
            case TextKeyMap::KeyAct_LineHome:
                {
                    unsigned lineIndex = pDocView->GetLineIndexOfChar(CursorPos);
                    if (lineIndex != ~0u)
                    {
                        newPos = pDocView->GetLineOffset(lineIndex);
                    }
                    break;
                }
            case TextKeyMap::KeyAct_LineEnd:
                {
                    unsigned lineIndex = pDocView->GetLineIndexOfChar(CursorPos);
                    if (lineIndex != ~0u)
                    {
                        bool hasNewLine = false;
                        UPInt len = pDocView->GetLineLength(lineIndex, &hasNewLine);
                        if (hasNewLine)
                            --len;
                        newPos = pDocView->GetLineOffset(lineIndex) + len;
                    }
                }
                break;

            case TextKeyMap::KeyAct_DocHome:
                newPos = 0;
                break;

            case TextKeyMap::KeyAct_DocEnd:
                newPos = len;
                break;

            case TextKeyMap::KeyAct_PageHome:
                {
                    unsigned lineIndex = pDocView->GetVScrollOffsetValue();
                    newPos = pDocView->GetLineOffset(lineIndex);
                    break;
                }
            case TextKeyMap::KeyAct_PageEnd:
                {
                    unsigned lineIndex = pDocView->GetBottomVScroll();
                    bool     hasNewLine = false;
                    UPInt    len = pDocView->GetLineLength(lineIndex, &hasNewLine);
                    if (hasNewLine)
                        --len;
                    newPos = pDocView->GetLineOffset(lineIndex) + len;
                    break;
                }
            case TextKeyMap::KeyAct_PageUp:
                {
                    RectF    cursorRect;
                    unsigned lineIndex;

                    if (CalcCursorRectOnScreen(CursorPos, &cursorRect, &lineIndex))
                    {
                        if (LastHorizCursorPos < 0)
                            lastHorizCursorPos = cursorRect.x1;
                        else
                            lastHorizCursorPos = LastHorizCursorPos;

                        unsigned bottomV = pDocView->GetBottomVScroll();
                        unsigned numLinesOnScreen = bottomV - pDocView->GetVScrollOffsetValue() + 1;
                        unsigned li = lineIndex;
                        if (li < numLinesOnScreen)
                            newPos = 0;
                        else
                        {
                            li -= numLinesOnScreen;
                            newPos = pDocView->GetCursorPosInLine(li, lastHorizCursorPos);
                        }
                    }
                    break;
                }
            case TextKeyMap::KeyAct_PageDown:
                {
                    RectF    cursorRect;
                    unsigned lineIndex;

                    if (CalcCursorRectOnScreen(CursorPos, &cursorRect, &lineIndex))
                    {
                        if (LastHorizCursorPos < 0)
                            lastHorizCursorPos = cursorRect.x1;
                        else
                            lastHorizCursorPos = LastHorizCursorPos;

                        unsigned bottomV = pDocView->GetBottomVScroll();
                        unsigned numLinesOnScreen = bottomV - pDocView->GetVScrollOffsetValue() + 1;
                        unsigned li = lineIndex + numLinesOnScreen;
                        if (li >= pDocView->GetLinesCount())
                            newPos = len;
                        else
                            newPos = pDocView->GetCursorPosInLine(li, lastHorizCursorPos);
                    }
                    break;
                }

            case TextKeyMap::KeyAct_Up:
                {
                    RectF    cursorRect;
                    unsigned lineIndex;

                    if (!IsShiftPressed() && beginSel != endSel)
                    {
                        newPos = Alg::PMin(beginSel, endSel);
                    }
                    else if (CalcCursorRectOnScreen(CursorPos, &cursorRect, &lineIndex))
                    {
                        if (lineIndex > 0)
                        {
                            if (LastHorizCursorPos < 0)
                                lastHorizCursorPos = cursorRect.x1;
                            else
                                lastHorizCursorPos = LastHorizCursorPos;

                            unsigned li = lineIndex - 1;
                            newPos = pDocView->GetCursorPosInLine(li, lastHorizCursorPos);
                        }
                        else
                            newPos = 0;
                    }
                    break;
                }
            case TextKeyMap::KeyAct_Down:
                {
                    RectF    cursorRect;
                    unsigned lineIndex;

                    if (!IsShiftPressed() && beginSel != endSel)
                    {
                        newPos = Alg::PMax(beginSel, endSel);
                    }
                    else if (CalcCursorRectOnScreen(CursorPos, &cursorRect, &lineIndex))
                    {
                        if (lineIndex + 1 < pDocView->GetLinesCount())
                        {
                            if (LastHorizCursorPos < 0)
                                lastHorizCursorPos = cursorRect.x1;
                            else
                                lastHorizCursorPos = LastHorizCursorPos;

                            unsigned li = lineIndex + 1;
                            newPos = pDocView->GetCursorPosInLine(li, lastHorizCursorPos);
                        }
                        else
                            newPos = len;
                    }
                    break;
                }

            case TextKeyMap::KeyAct_Backspace:
                {
                    if (!IsReadOnly())
                    {
                        ClearShiftPressed();
                        if (beginSel == endSel)
                        {
                            DocView::DeleteCharCommand cmd(newPos);
                            newPos -= pDocView->EditCommand(DocView::Cmd_BackspaceChar, &cmd);
                            needChangeNotify = true;
                        }
                        else
                        {
                            DocView::DeleteTextCommand cmd(beginSel, endSel);
                            pDocView->EditCommand(DocView::Cmd_DeleteText, &cmd);
                            newPos = Alg::PMin(beginSel, endSel);
                            needChangeNotify = true;
                        }
                    }
                    break;
                }
            case TextKeyMap::KeyAct_Delete:
                {
                    if (!IsReadOnly())
                    {
                        ClearShiftPressed();
                        if (beginSel == endSel)
                        {
                            if (CursorPos < len)
                            {
                                DocView::DeleteCharCommand cmd(newPos);
                                pDocView->EditCommand(DocView::Cmd_DeleteChar, &cmd);
                                needChangeNotify = true;
                            }
                        }
                        else
                        {
                            DocView::DeleteTextCommand cmd(beginSel, endSel);
                            pDocView->EditCommand(DocView::Cmd_DeleteText, &cmd);
                            newPos = Alg::PMin(beginSel, endSel);
                            needChangeNotify = true;
                        }
                    }
                    break;
                }

            case TextKeyMap::KeyAct_SelectAll:
                {
                    beginSel = 0;
                    endSel   = newPos = len;
                    SetCursorPos(newPos);
                    pDocView->SetSelection(beginSel, endSel);
                    noActions = true;
                }
                break;
            case TextKeyMap::KeyAct_Copy:
            case TextKeyMap::KeyAct_Cut:
                if (pClipboard)
                {
                    if (IsReadOnly() || pke->Action == TextKeyMap::KeyAct_Copy)
                    {
                        ClearShiftPressed();
                        CopyToClipboard(beginSel, endSel, DoesUseRichClipboard());
                        noActions = true;
                    }
                    else
                    {
                        ClearShiftPressed();
                        CutToClipboard(beginSel, endSel, DoesUseRichClipboard());
                        newPos = Alg::PMin(beginSel, endSel);
                        needChangeNotify = true;
                    }
                }
                break;
            case TextKeyMap::KeyAct_Paste:
                {
                    UPInt _newPos = PasteFromClipboard(beginSel, endSel, DoesUseRichClipboard());
                    if (_newPos != (UPInt)-1)
                    {
                        newPos = _newPos;
                        needChangeNotify = true;
                    }
                }
                break;

            default: noActions = true; break;
            }
        }
    }
    else
        noActions = true;

    if (!noActions)
    {
        if (CursorPos != newPos)
        {
            SetCursorPos(newPos);
            LastHorizCursorPos = lastHorizCursorPos;
            rv = true;
        }
        else if ((!IsShiftPressed() && beginSel != endSel))
        {
            SetCursorPos(newPos);
            rv = true;
        }

        if (needChangeNotify)
        {
            if (!rv)
                pDocView->SetDefaultTextAndParaFormat(CursorPos);

            if (pdocument->GetDocumentListener())
            {
                pdocument->GetDocumentListener()->Editor_OnChanged(*this);
            }
        }
    }
    if (isShiftPressed)
        SetShiftPressed();
    return rv;
}

}}}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_OnKeyDown

// @f4 0x1423ef8b0  Scaleform/gfx/text/Text_EditorKit.cpp:641
namespace ns_Scaleform_GFx_Text_EditorKit_OnKeyUp {
// What a lookup finds; its kind comes first.
struct LookupResult {
    uint32_t kind;
};

struct Scope;
LookupResult* Scaleform_GFx_TextKeyMap_Find(Scope* scope, void* name, void* context, uint32_t searchParents) throw();

struct EditorKit {
    bool IsChecked() const throw() { return (flags >> 1) & 1; }
    bool IsPending() const throw() { return (flags >> 6) & 1; }

    bool Scaleform_GFx_Text_EditorKit_OnKeyUp(void* name, void* context) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Scope* scope;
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
    uint16_t flags;
};

// When the name resolves to something of kind 3 in the scope, a checked member stops being pending.
bool EditorKit::Scaleform_GFx_Text_EditorKit_OnKeyUp(void* keyCode, void* specKeysState) throw()
{
    if (scope) {
        LookupResult* result = Scaleform_GFx_TextKeyMap_Find(scope, keyCode, specKeysState, 1);
        if (result && result->kind == 3) {
            if (IsChecked() && IsPending()) {
                flags &= ~0x40;
            }
        }
    }
    return true;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_OnKeyUp

// @f4 0x1423ef910  Scaleform/gfx/text/Text_EditorKit.cpp:1149
namespace ns_Scaleform_GFx_Text_EditorKit_OnKillFocus {
struct EditorKit;

struct EditorKit
{
	char pad00[0x10];
	unsigned __int64 pDocView;
	char pad18[0x80];
	unsigned int u98;
	unsigned int u9c;
	unsigned short Flags;
    void OnKillFocus();
};

void Scaleform_Render_Text_DocView_SetSelectionTextColor(unsigned __int64, unsigned int);
void Scaleform_Render_Text_DocView_SetSelectionBackgroundColor(unsigned __int64, unsigned int);

void EditorKit::OnKillFocus()
{
	Scaleform_Render_Text_DocView_SetSelectionTextColor(pDocView, u9c);
	Scaleform_Render_Text_DocView_SetSelectionBackgroundColor(pDocView, u98);
	Flags = Flags & 0xfb9f;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_OnKillFocus

// @f4 0x1423ef950  Scaleform/gfx/text/Text_EditorKit.cpp:528
namespace ns_Scaleform_GFx_Text_EditorKit_OnMouseDown {
struct Rect { float x1, y1, x2, y2; };
struct Point { float x, y; };

extern const Rect &Scaleform_Render_Text_DocView_GetViewRect(void *self);
extern unsigned __int64 Scaleform_Timer_GetTicks();
extern unsigned __int64 Scaleform_Render_Text_DocView_GetCursorPosAtPoint(void *self, float x, float y);
extern void Scaleform_GFx_Text_EditorKit_SetCursorPos(void *self, unsigned __int64 pos, bool selectionAllowed);
extern void Scaleform_Render_Text_DocView_SetSelection(void *self, unsigned __int64 startPos, unsigned __int64 endPos, bool highlightSelection);
extern unsigned __int64 Scaleform_Render_Text_Paragraph_GetLength(void *self);
extern int Scaleform_SFiswspace(wchar_t charCode);
extern int Scaleform_SFiswalnum(wchar_t charCode);

extern const unsigned short Scaleform_UnicodeSpaceBits[];
extern const unsigned short Scaleform_UnicodeAlnumBits[];

struct ParagraphPtrWrapper;
struct ParagraphArray {
  ParagraphPtrWrapper **Data;
  __int64 Size;
};
struct ParagraphIterator {
  ParagraphArray *pArray;
  __int64 CurIndex;
};
struct Paragraph {
  wchar_t *pText;
  char pad[0x30];
  unsigned __int64 StartIndex;
};
struct StyledText;
struct DocView {
  char pad[0x10];
  StyledText *pText;
};

extern void *Scaleform_Render_Text_StyledText_GetParagraphByIndex(void *self, ParagraphIterator *ret, unsigned __int64 index, unsigned __int64 *pindexInParagraph);

static __forceinline int TableTest(const unsigned short *t, wchar_t c)
{
  unsigned v = t[c >> 8];
  if (v == 0)
    return false;
  if (v == 1)
    return true;
  return (t[v + ((c >> 4) & 0xF)] & (1 << (c & 0xF))) != 0;
}

namespace Scaleform { namespace GFx { namespace Text {
struct EditorKit {
  void *vtbl;
  char pad[8];
  DocView *pDocView;
  char pad2[0x4C - 0x18];
  int SelectPos;
  char pad3[0x84 - 0x50];
  Point LastMousePos;
  unsigned LastClickTime;
  char pad4[0xA0 - 0x8C - 4 + 0];
  unsigned short Flags;

  void OnMouseDown(float x, float y, int buttons);
};


}}}
// src: PC_PDB_2019 0x1423ef950
void Scaleform::GFx::Text::EditorKit::OnMouseDown(float x, float y, int buttons)
{
  if (!(buttons & 1))
    return;
  const Rect &viewRect = Scaleform_Render_Text_DocView_GetViewRect(pDocView);
  x = floorf(x - viewRect.x1);
  y = floorf(y - viewRect.y1);
  unsigned curTime = (unsigned)(Scaleform_Timer_GetTicks() / 1000);
  bool doubleClick = false, tripleClick = false;
  if (LastMousePos.x == x && LastMousePos.y == y && curTime <= LastClickTime + 300) {
    bool was = (bool)((Flags >> 9) & 1);
    if (was)
      tripleClick = true;
    else
      doubleClick = true;
    Flags |= 0x200;
  } else {
    Flags &= 0xFDFF;
  }
  LastMousePos.x = x;
  LastMousePos.y = y;
  LastClickTime = curTime;
  unsigned __int64 pos = Scaleform_Render_Text_DocView_GetCursorPosAtPoint(pDocView, x, y);
  if (pos == (unsigned __int64)-1)
    return;
  Scaleform_GFx_Text_EditorKit_SetCursorPos(this, pos, ((Flags >> 1) & 1));
  if (!(bool)((Flags >> 1) & 1) || (bool)((Flags >> 5) & 1))
    return;
  Flags |= 0x20;
  if (!doubleClick && !tripleClick) {
    if (!(bool)((Flags >> 6) & 1))
      Scaleform_Render_Text_DocView_SetSelection(pDocView, pos, pos, true);
    return;
  }
  unsigned __int64 indexInPara;
  ParagraphIterator it;
  Scaleform_Render_Text_StyledText_GetParagraphByIndex(pDocView->pText, &it, pos, &indexInPara);
  if (!it.pArray || it.CurIndex < 0 || it.CurIndex >= (int)it.pArray->Size)
    return;
  Paragraph *para = (Paragraph *)it.pArray->Data[it.CurIndex];
  unsigned __int64 len = Scaleform_Render_Text_Paragraph_GetLength(para);
  unsigned __int64 end = indexInPara, start = indexInPara;
  if (doubleClick) {
    const wchar_t *text = para->pText;
    while (start > 0) {
      wchar_t c = text[start - 1];
      if (Scaleform_SFiswspace(c) || !Scaleform_SFiswalnum(c))
        break;
      --start;
    }
    while (end < len) {
      wchar_t c = text[end];
      if (TableTest(Scaleform_UnicodeSpaceBits, c) || !TableTest(Scaleform_UnicodeAlnumBits, c))
        break;
      ++end;
    }
  } else {
    start = 0;
    end = len;
  }
  unsigned __int64 base = para->StartIndex;
  Scaleform_GFx_Text_EditorKit_SetCursorPos(this, end + base, ((Flags >> 1) & 1));
  Scaleform_Render_Text_DocView_SetSelection(pDocView, base + start, end + base, true);
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_OnMouseDown

// @f4 0x1423efcd0  Scaleform/gfx/text/Text_EditorKit.cpp:618
namespace ns_Scaleform_GFx_Text_EditorKit_OnMouseMove {
struct DocView {
    char pad[0x38];
    void* handle;
};

struct EditorKit {
    char pad0[0x10];
    DocView* map;
    char pad1[0x84 - 0x18];
    float cellX;
    float cellY;
    char pad2[0xa0 - 0x8c];
    volatile unsigned char bits;
    bool Test(int n) const { unsigned char t = (unsigned char)(bits >> n); return (t & 1) != 0; }
    void OnMouseMove(float x, float y);
};

float* Scaleform_Render_Text_DocView_GetViewRect(DocView* m);
long long Scaleform_Render_Text_DocView_GetCursorPosAtPoint(DocView* m, float x, float y);
void Scaleform_GFx_Text_EditorKit_SetCursorPos(EditorKit* v, long long id, bool b);
void Scaleform_Render_Text_DocView_SetSelection(DocView* m, void* h, long long id, bool b);

void EditorKit::OnMouseMove(float x, float y)
{
    if (Test(5)) {
        float* origin = Scaleform_Render_Text_DocView_GetViewRect(map);
        float cx = floorf(x - origin[0]);
        float cy = floorf(y - origin[1]);
        cellY = cy;
        cellX = cx;
        long long id = Scaleform_Render_Text_DocView_GetCursorPosAtPoint(map, cellX, cellY);
        if (id != -1) {
            Scaleform_GFx_Text_EditorKit_SetCursorPos(this, id, Test(1));
            if (Test(1))
                Scaleform_Render_Text_DocView_SetSelection(map, map->handle, id, true);
        }
    }
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_OnMouseMove

// @f4 0x1423efda0  Scaleform/gfx/text/Text_EditorKit.cpp:609
struct TargetStruct
{
    uint8_t unk00[0xa0];
    uint16_t field_a0;
};

extern "C" void Scaleform_GFx_Text_EditorKit_OnMouseUp(TargetStruct* self, void* x, void* y, uint8_t buttons)
{
    if (buttons & 0x01)
    {
        return;
    }

    self->field_a0 &= 0xffdf;
}

// @f4 0x1423efdc0  Scaleform/gfx/text/Text_EditorKit.cpp:1142
namespace ns_Scaleform_GFx_Text_EditorKit_OnSetFocus {
struct EditorKit;

struct EditorKit
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x78];
	unsigned int u90;
	unsigned int u94;
	char pad98[0x8];
	unsigned short ua0;
    void OnSetFocus();
};

void Scaleform_Render_Text_DocView_SetSelectionTextColor(unsigned __int64, unsigned int);
void Scaleform_Render_Text_DocView_SetSelectionBackgroundColor(unsigned __int64, unsigned int);

void EditorKit::OnSetFocus()
{
	Scaleform_Render_Text_DocView_SetSelectionTextColor(u10, u94);
	Scaleform_Render_Text_DocView_SetSelectionBackgroundColor(u10, u90);
	ua0 = ua0 | 0x400;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_OnSetFocus

// @f4 0x1423f04c0  Scaleform/gfx/text/Text_EditorKit.cpp:1583
namespace ns_Scaleform_GFx_Text_CompositionString_Reformat {
struct Item
{
    char pad00[0x44];
    uint16_t refCount;                // 0x44
};

struct ItemArray
{
    Item** data;            // 0x00
    int size;                         // 0x08
};

struct Result
{
    ItemArray* array;       // 0x00
    int64_t index;                    // 0x08
};

struct DocView
{
    char pad00[0x10];
    void* context;                    // 0x10
    char pad18[0x14b - 0x18];
    uint8_t flags;                    // 0x14b
};

struct EditorKit
{
    char pad00[0x10];
    DocView* inner;           // 0x10
};

struct Owner
{
    char pad00[0x18];
    EditorKit* middle;         // 0x18
};

class CompositionString
{
public:
    virtual void Dummy0();
    virtual void* GetKey();
    char pad08[0x18 - 0x8];
    EditorKit* middle;         // 0x18

    void Scaleform_GFx_Text_CompositionString_Reformat();
};

void Scaleform_Render_Text_StyledText_GetParagraphByIndex(void* context, Result* out, void* key, int flag);

void CompositionString::Scaleform_GFx_Text_CompositionString_Reformat()
{
    Result result;
    void* key = GetKey();
    DocView* inner = middle->inner;
    Scaleform_Render_Text_StyledText_GetParagraphByIndex(inner->context, &result, key, 0);
    if (result.array && result.index >= 0 && result.index < result.array->size)
    {
        Item* item = result.array->data[result.index];
        if (item)
        {
            ++item->refCount;
            middle->inner->flags |= 1;
        }
    }
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_Reformat

// @f4 0x1423f0540  Scaleform/gfx/text/Text_EditorKit.cpp:1360
namespace ns_Scaleform_GFx_Text_EditorKit_ReleaseCompositionString {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_GFx_Text_CompositionString_Reformat(void* self);

struct EditorKit {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void Scaleform_GFx_Text_EditorKit_ReleaseCompositionString(EditorKit* self)
{
    void* p = self->ptr28;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
        void* q = self->ptr28;
        if (q != nullptr) {
            Scaleform_RefCountImpl_Release(q);
        }
        self->ptr28 = nullptr;
        Scaleform_GFx_Text_CompositionString_Reformat(q);
        if (q != nullptr) {
            Scaleform_RefCountImpl_Release(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_ReleaseCompositionString

// @f4 0x1423f05a0  Scaleform/kernel/sf_range.h:448
namespace ns_Scaleform_RangeDataArray_Iterator_Remove {
// src: Scaleform GFx 4.3.28, Kernel/SF_Range.h, RangeDataArray<T,Array>::Iterator::Remove (ArrayLH::RemoveAt inline)
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

extern "C" void* memmove(void* dst, const void* src, UPInt n);

struct RangeDataStub
{
    void* pData;
    UPInt Length;
    SPInt Index;
};

class ArrayLHStub;
void Scaleform_ArrayData_Resize_RangeData_2(ArrayLHStub* array, int mode);

class ArrayLHStub
{
public:
    RangeDataStub* pData;
    UPInt Size;
    UPInt GetSize() const { return Size; }

    void RemoveAt(UPInt index)
    {
        UPInt count = Size;
        if (count == 1)
        {
            Scaleform_ArrayData_Resize_RangeData_2(this, 0);
            return;
        }
        memmove(pData + index, pData + index + 1, (count - index - 1) * sizeof(RangeDataStub));
        --Size;
    }
};

class RangeDataArrayStub
{
public:
    class Iterator
    {
    public:
        RangeDataArrayStub* pArray;
        SPInt Index;
        void Remove();
    };

    UPInt Count() const { return Ranges.GetSize(); }

    ArrayLHStub Ranges;
};

void RangeDataArrayStub::Iterator::Remove()
{
    if (Index >= 0 && UPInt(Index) < pArray->Count())
        pArray->Ranges.RemoveAt(Index);
}
} // Scaleform
}   // namespace ns_Scaleform_RangeDataArray_Iterator_Remove

// @f4 0x1423f0610  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_RangeData_AllocatorLH {
extern "C" void* memmove_2(void* dest, const void* src, size_t count);
extern "C" void Scaleform_ArrayData_Resize_RangeData_2(void* self, uint64_t index);

struct Cls {
    void* data;
    uint64_t size;
};

extern "C" void Scaleform_ArrayBase_RemoveAt_RangeData(Cls* self, uint64_t index)
{
    uint64_t count = self->size;
    if (count == 1) {
        Scaleform_ArrayData_Resize_RangeData_2(self, 0);
        return;
    }
    uint8_t* base = static_cast<uint8_t*>(self->data);
    uint64_t remaining = count - index - 1;
    uint8_t* dest = base + (index + index * 2) * 8;
    memmove_2(dest, dest + 0x18, remaining * 0x18);
    --self->size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_RangeData_AllocatorLH

// @f4 0x1423f0660  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_RangeData_AllocatorLH {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T> struct RangeData { char data[24]; };

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1423f0660
	template <>
	void ArrayDataBase<RangeData<void*>, AllocatorLH<RangeData<void*>, 2>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<RangeData<void*>, 2> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (RangeData<void*>*)Alloc::Realloc(Data, sizeof(RangeData<void*>) * capacity);
			else
				Data = (RangeData<void*>*)Alloc::Alloc(pheapAddr, sizeof(RangeData<void*>) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_RangeData_AllocatorLH

// @f4 0x1423f0700  Scaleform/kernel/sf_autoptr.h:74
namespace ns_Scaleform_AutoPtr_Scaleform_GFx_Text_EditorKit_RestrictParams_Reset {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls {
    void* ptr;
    uint8_t flag;
};

extern "C" void Scaleform_AutoPtr_Scaleform_GFx_Text_EditorKit_RestrictParams_Reset(Cls* self, void* p, bool owner)
{
    void* old = self->ptr;
    if (old != p) {
        if (old != nullptr && self->flag != 0) {
            self->flag = 0;
            RefCounted* rc = reinterpret_cast<RefCounted*>(
                reinterpret_cast<uintptr_t>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(old) + 0x18)) & 0xfffffffffffffffcULL);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, rc);
            }
            void** vtbl2 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(Scaleform_Memory_pGlobalHeap, *reinterpret_cast<void**>(old));
            void** vtbl3 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            reinterpret_cast<void(*)(void*, void*)>(vtbl3[0xc])(Scaleform_Memory_pGlobalHeap, old);
        }
        self->ptr = p;
    }
    if (p != nullptr && owner) {
        self->flag = 1;
    } else {
        self->flag = 0;
    }
}
}   // namespace ns_Scaleform_AutoPtr_Scaleform_GFx_Text_EditorKit_RestrictParams_Reset

// @f4 0x1423f07a0  Scaleform/gfx/text/Text_EditorKit.cpp:438
struct StateObject
{
    virtual void unk00();
    virtual void unk08();
    virtual bool unk10();

    uint8_t unk08_pad[0x68];
    uint64_t unk70;
    uint8_t unk78_pad[0x28];
    uint16_t flags;
};

void Scaleform_GFx_Text_EditorKit_ResetBlink(StateObject* self, uint8_t allowFlag, uint8_t enableFlag)
{
    bool ready = self->unk10();
    if (!ready && allowFlag != 0)
    {
        self->flags |= 0x8;
    }
    else
    {
        self->flags &= 0xFFF7;
    }
    self->unk70 = 0;
    if (enableFlag != 0)
    {
        self->flags |= 0x10;
    }
}

// @f4 0x1423f0810  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_RangeData_2 {
// Scaleform RangeData<void*> // src: PDB 1.10.155
struct RangeData
{
    __int64 Index;    // offset 0
    __int64 Length;   // offset 8
    void* Ptr;        // offset 0x10
};

// Scaleform ArrayData // src: PDB 1.10.155
struct ArrayData
{
    RangeData* Data;        // offset 0
    unsigned __int64 Size;  // offset 8
    unsigned __int64 Capacity; // offset 0x10
};

// Reserve callee // src: PDB 1.10.155
void Scaleform_ArrayDataBase_Reserve_RangeData_AllocatorLH(ArrayData* pArrayData, ArrayData* pThis, unsigned __int64 newCapacity);

// Scaleform::ArrayData::Resize // src: PDB 1.10.155
void Scaleform_ArrayData_Resize_RangeData_2(ArrayData* pThis, unsigned __int64 newSize)
{
    unsigned __int64 Size = pThis->Size;
    if (newSize < Size)
    {
        if (newSize >= pThis->Capacity >> 1)
        {
            goto skip_reserve;
        }
        Scaleform_ArrayDataBase_Reserve_RangeData_AllocatorLH(pThis, pThis, newSize);
        goto skip_reserve;
    }
    if (newSize > pThis->Capacity)
    {
        unsigned __int64 v5 = newSize + (newSize >> 2);
        Scaleform_ArrayDataBase_Reserve_RangeData_AllocatorLH(pThis, pThis, v5);
    }
skip_reserve:
    pThis->Size = newSize;
    if (newSize > Size)
    {
        RangeData* v6 = &pThis->Data[Size];
        for (__int64 i = newSize - Size; i != 0; --i)
        {
            if (v6 != nullptr)
            {
                v6->Index = 0;
                v6->Length = 0;
            }
            ++v6;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_RangeData_2

// @f4 0x1423f08a0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_RangeData_AllocatorLH {
extern "C" void Scaleform_ArrayDataBase_Reserve_RangeData_AllocatorLH(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_RangeData_AllocatorLH(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_RangeData_AllocatorLH(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_RangeData_AllocatorLH(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_RangeData_AllocatorLH(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_RangeData_AllocatorLH

// @f4 0x1423f0b30  Scaleform/gfx/text/Text_EditorKit.cpp:48
namespace ns_Scaleform_GFx_Text_EditorKit_SetCursorPos {
namespace Scaleform {
namespace Render {
namespace Text {

class StyledText;

// src: PDB 1.10.155
struct GlyphEntry {
    unsigned int glyphIndex;
    unsigned short LenAndFontSize;
};

// src: PDB 1.10.155
class EditorKitBase {
public:
    virtual void ReleaseRef() = 0;
    virtual void AddDrawCursorInfo() = 0;
    virtual bool IsReadOnly() = 0;
    unsigned __int64 refCount;
};

class DocView;

// src: PDB 1.10.155
class DocumentListener {
public:
    virtual void ReleaseRef() = 0;
    virtual bool View_OnLineFormat() = 0;
    virtual bool View_PrepareBidiText() = 0;
    virtual void View_OnHScroll() = 0;
    virtual void View_OnVScroll() = 0;
    virtual void View_OnMaxScrollChanged() = 0;
    virtual void View_OnChanged() = 0;
    virtual unsigned int Editor_OnKey() = 0;
    virtual wchar_t Editor_OnCharacter() = 0;
    virtual void Editor_OnChanged() = 0;
    virtual void Editor_OnCursorMoved(void* editor) = 0;
};

// src: PDB 1.10.155
struct __declspec(align(16)) CachedCursorRect {
    float bounds[4];
    unsigned short FormatCounter;
    unsigned short reserved12;
    unsigned int reserved14;
    unsigned __int64 reserved18;
};

// src: PDB 1.10.155
class DocView {
public:
    void* vtable;
    unsigned __int64 refCount;
    StyledText* pDocument;
    void* reserved18;
    DocumentListener* pDocumentListener;
    void* reserved28;
    void* pImageSubstitutor;
    unsigned __int64 BeginSelection;
};

} // namespace Text
} // namespace Render
} // namespace Scaleform

namespace Scaleform {
namespace GFx {
namespace Text {

// src: PDB 1.10.155
class EditorKit : public Scaleform::Render::Text::EditorKitBase {
public:
    void SetCursorPos(unsigned __int64 pos, bool selectionAllowed); // src: PC_PDB_2019 0x1423f0b30

    Scaleform::Render::Text::DocView* pDocView;
    void* pClipboard;
    void* pKeyMap;
    void* pComposStr;
    void* pRestrict;
    unsigned __int64 reserved38;
    unsigned __int64 CursorPos;
    unsigned int CursorColor;
    int SelectPos;
    Scaleform::Render::Text::CachedCursorRect CursorRect;
    double CursorTimer;
    double LastAdvanceTime;
    float LastHorizCursorPos;
    unsigned char reserved84[0x1c];
    unsigned short Flags;
    unsigned char reservedA2[0x0e];
};

} // namespace Text
} // namespace GFx
} // namespace Scaleform

extern "C" {
unsigned __int64 Scaleform_Render_Text_StyledText_GetLength(void* text);
const Scaleform::Render::Text::GlyphEntry* Scaleform_GFx_Text_EditorKit_GetGlyphEntryAtIndex(
    Scaleform::GFx::Text::EditorKit* kit, unsigned __int64 pos, unsigned __int64* textPos);
void Scaleform_Render_Text_DocView_SetDefaultTextAndParaFormat(Scaleform::Render::Text::DocView* view, unsigned __int64 pos);
void Scaleform_Render_Text_DocView_SetSelection(Scaleform::Render::Text::DocView* view, unsigned __int64 begin, unsigned __int64 end, bool extend);
bool Scaleform_GFx_Text_EditorKit_ScrollToPosition(Scaleform::GFx::Text::EditorKit* kit, unsigned __int64 pos, bool toCursor, bool force);
}

void Scaleform::GFx::Text::EditorKit::SetCursorPos(unsigned __int64 pos, bool selectionAllowed)
{
    unsigned __int64 newPos = pos;
    unsigned __int64 textPos;

    if (pos != (unsigned __int64)-1)
    {
        Scaleform::Render::Text::StyledText* text = this->pDocView->pDocument;
        unsigned __int64 length = Scaleform_Render_Text_StyledText_GetLength(text);
        if (newPos > length)
            newPos = length;
        if (!this->IsReadOnly())
            this->Flags |= 8u;
        else
            this->Flags &= ~8u;
        Scaleform::Render::Text::DocView* docView = this->pDocView;
        this->CursorTimer = 0.0;
        if (docView->pImageSubstitutor != nullptr)
        {
            const Scaleform::Render::Text::GlyphEntry* glyph =
                Scaleform_GFx_Text_EditorKit_GetGlyphEntryAtIndex(this, newPos, &textPos);
            if (glyph != nullptr)
            {
                unsigned short lenAndFontSize = glyph->LenAndFontSize;
                if ((lenAndFontSize & 0xF000) != 0x1000 && textPos != newPos)
                {
                    if (newPos >= this->CursorPos)
                        newPos = textPos + ((unsigned __int64)lenAndFontSize >> 12);
                    else
                        newPos = textPos;
                }
            }
        }
    }

    unsigned __int64& cursor = this->CursorPos;
    this->CursorPos = newPos;
    unsigned short& formatCounter = this->CursorRect.FormatCounter;
    --formatCounter;
    this->LastHorizCursorPos = -1.f;
    if (cursor != (unsigned __int64)-1)
    {
        Scaleform_GFx_Text_EditorKit_ScrollToPosition(this, cursor, true, (this->Flags & 0x100) != 0);
        Scaleform_Render_Text_DocView_SetDefaultTextAndParaFormat(this->pDocView, this->CursorPos);
    }

    unsigned short flags = this->Flags;
    if ((unsigned char)((unsigned int)flags >> 1) & 1)
    {
        if (selectionAllowed && ((unsigned char)((unsigned int)flags >> 6) & 1 || (unsigned char)((unsigned int)flags >> 5) & 1))
            Scaleform_Render_Text_DocView_SetSelection(this->pDocView, this->pDocView->BeginSelection, this->CursorPos, true);
        else
            Scaleform_Render_Text_DocView_SetSelection(this->pDocView, this->CursorPos, this->CursorPos, true);
    }

    Scaleform::Render::Text::DocumentListener* listener = this->pDocView->pDocumentListener;
    if (listener != nullptr)
        listener->Editor_OnCursorMoved(this);
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_SetCursorPos

// @f4 0x1423f0ca0  Scaleform/gfx/text/Text_EditorKit.cpp:1612
namespace ns_Scaleform_GFx_Text_CompositionString_SetCursorPosition {
struct EditorKit
{
    virtual void v0();
    virtual void v1();
    virtual bool Query();
    char pad[0x70 - 8];
    int64_t field70;
    char pad2[0xa0 - 0x78];
    union { uint16_t flags; uint8_t flagBytes[2]; };
};

void Scaleform_GFx_Text_EditorKit_ScrollToPosition(EditorKit* t, int64_t pos, int64_t zero, uint8_t flag);

struct CompositionString
{
    virtual void v0();
    virtual int64_t GetBase();
    char pad[0x18 - 8];
    EditorKit* target;
    char pad2[0x70 - 0x20];
    int64_t offset;

    void Scaleform_GFx_Text_CompositionString_SetCursorPosition(unsigned __int64 newOffset);
};

void CompositionString::Scaleform_GFx_Text_CompositionString_SetCursorPosition(unsigned __int64 pos)
{
    EditorKit* t = target;
    offset = pos;
    if (!t->Query())
        t->flags |= 8;
    else
        t->flags &= 0xfff7;
    t->field70 = 0;
    uint8_t f = target->flagBytes[1] & 1;
    Scaleform_GFx_Text_EditorKit_ScrollToPosition(target, offset + GetBase(), 0, f);
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_SetCursorPosition

// @f4 0x1423f0d30  Scaleform/render/text/Text_DocView.h:710
namespace ns_Scaleform_Render_Text_DocView_SetEditorKit {
struct RefObject;

void Scaleform_RefCountImpl_AddRef(RefObject* object);
void Scaleform_RefCountImpl_Release(RefObject* object);

struct DocView {
    uint8_t unk00[0xd8];
    RefObject* pEditorKit;
    void SetEditorKit(RefObject* object);
};

// Replaces the held object, taking a reference to the new one and dropping the old one.
void DocView::SetEditorKit(RefObject* ek)
{
    if (ek)
        Scaleform_RefCountImpl_AddRef(ek);
    if (pEditorKit)
        Scaleform_RefCountImpl_Release(pEditorKit);
    pEditorKit = ek;
}
}   // namespace ns_Scaleform_Render_Text_DocView_SetEditorKit

// @f4 0x1423f0df0  Scaleform/gfx/text/Text_EditorKit.cpp:1605
namespace ns_Scaleform_GFx_Text_CompositionString_SetPosition {
struct Owner {
    char pad00[0x60];
    void* target;
};

void Scaleform_GFx_Text_CompositionString_Reformat(Owner* owner, void* target);

// src: reasoned name (stores the new target, then refreshes the owner with it)
void SetTarget(Owner* owner, void* pos)
{
    owner->target = pos;
    Scaleform_GFx_Text_CompositionString_Reformat(owner, pos);
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_SetPosition

// @f4 0x1423f1330  Scaleform/kernel/sf_range.h:183
uint64_t Scaleform_RangeDataArray_SetRange_ArrayLH(uint64_t, uint64_t);

uint64_t Scaleform_RangeDataArray_SetRange_int64_uint64(uint64_t self, uint64_t index, uint64_t length, uint64_t data)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(data);
    localState1.value1 = index;
    localState1.value3 = value1;
    localState1.value2 = length;
    const uint64_t callResult1 = Scaleform_RangeDataArray_SetRange_ArrayLH(self, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}

// @f4 0x1423f1360  Scaleform/gfx/text/Text_EditorKit.cpp:1476
namespace ns_Scaleform_GFx_Text_EditorKit_SetRestrict {
// Reference-counted string: the pointer's low two bits hold the heap type.
struct StringData
{
    size_t size;
    int refCount;
    char data[1];
};

struct String
{
    size_t heapTypeBits;

    StringData* GetData() const { return reinterpret_cast<StringData*>(heapTypeBits & ~static_cast<size_t>(3)); }
    size_t GetSize() const { return GetData()->size & ~(static_cast<size_t>(1) << 63); }
    const char* ToCStr() const { return GetData()->data; }

    void Scaleform_String_operator_assign_SF_String(const String& source);
};

struct RestrictParams
{
    void* RestrictRanges_Ranges_Data_Data;
    void* RestrictRanges_Ranges_Data_Size;
    void* RestrictRanges_Ranges_Data_Policy;
    String RestrictString;
};

struct EditorKit
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    RestrictParams* entry;

    bool Scaleform_GFx_Text_EditorKit_ParseRestrict(const char* text, size_t length);
    bool Scaleform_GFx_Text_EditorKit_SetRestrict(const String& text);
};

// Parses the text, then keeps a copy of it in the current entry.
bool EditorKit::Scaleform_GFx_Text_EditorKit_SetRestrict(const String& restrStr)
{
    bool result = Scaleform_GFx_Text_EditorKit_ParseRestrict(restrStr.ToCStr(), restrStr.GetSize());
    entry->RestrictString.Scaleform_String_operator_assign_SF_String(restrStr);
    return result;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_SetRestrict

// @f4 0x1423f13c0  Scaleform/gfx/text/Text_EditorKit.cpp:1158
namespace ns_Scaleform_GFx_Text_EditorKit_SetSelection {
struct Target;

class EditorKit
{
public:
    virtual void v00();
    virtual void v01();
    virtual bool Query();               // 0x10

    void Scaleform_GFx_Text_EditorKit_SetSelection(void* a, void* b);
    bool Flag() const { return (flags >> 1) & 1; }

    char pad08[8];
    Target* target;           // 0x10
    char pad18[0x88];
    uint16_t flags;                      // 0xa0
};

void Scaleform_GFx_Text_EditorKit_SetCursorPos(EditorKit* self, void* b, bool flag);
void Scaleform_Render_Text_DocView_SetSelection(Target* target, void* a, void* b, bool flag);

void EditorKit::Scaleform_GFx_Text_EditorKit_SetSelection(void* startPos, void* endPos)
{
    if (!Query() || Flag())
        Scaleform_GFx_Text_EditorKit_SetCursorPos(this, endPos, Flag());
    Scaleform_Render_Text_DocView_SetSelection(target, startPos, endPos, Flag());
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_SetSelection

// @f4 0x1423f1450  Scaleform/gfx/text/Text_EditorKit.cpp:1593
namespace ns_Scaleform_GFx_Text_CompositionString_SetText {
class CompositionString;

class CompositionString
{

public:
	virtual void V0();
	virtual void GetPosition();
	virtual void GetLength();
	virtual void GetText();
	virtual void GetTextFormat();
	virtual unsigned __int64 GetAllocator();
	char pad08[0x8];
	unsigned __int64 pDefaultFormat;
	char pad18[0x10];
	Member28_Object k28;
	unsigned __int64 String_Text_Size;
public:
    void SetText(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

void Scaleform_GFx_Text_CompositionString_ClearHighlighting();
void Scaleform_Render_Text_Paragraph_Clear(void*);
void Scaleform_Render_Text_Paragraph_SetText(void*, unsigned __int64, unsigned __int64, unsigned __int64);
void Scaleform_Render_Text_Paragraph_SetTextFormat(void*, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void Scaleform_Render_Text_Paragraph_AppendTermNull(void*, unsigned __int64, unsigned __int64);
void Scaleform_GFx_Text_CompositionString_Reformat(CompositionString*);

void CompositionString::SetText(unsigned __int64 pwstr, unsigned __int64 nchars)
{
	Scaleform_GFx_Text_CompositionString_ClearHighlighting();
	Scaleform_Render_Text_Paragraph_Clear(&k28);
	unsigned __int64 r2 = GetAllocator();
	Scaleform_Render_Text_Paragraph_SetText(&k28, r2, pwstr, nchars);
	unsigned __int64 u302 = String_Text_Size;
	unsigned __int64 u102 = pDefaultFormat;
	unsigned __int64 r4 = GetAllocator();
	Scaleform_Render_Text_Paragraph_SetTextFormat(&k28, r4, u102, 0, u302);
	unsigned __int64 u103 = pDefaultFormat;
	unsigned __int64 r6 = GetAllocator();
	Scaleform_Render_Text_Paragraph_AppendTermNull(&k28, r6, u103);
	Scaleform_GFx_Text_CompositionString_Reformat(this);
}
}   // namespace ns_Scaleform_GFx_Text_CompositionString_SetText

// @f4 0x1423f1530  Scaleform/gfx/text/Text_EditorKit.cpp:1371
namespace ns_Scaleform_GFx_Text_EditorKit_TextPos2GlyphOffset {
struct EditorKit;

struct Vtbl {
    void* pad00;
    void* pad08;
    void* pad10;
    bool (*fn18)(EditorKit* self);
};

struct InnerVtbl {
    void* pad00;
    uint64_t (*fn08)(void* self);
    uint64_t (*fn10)(void* self);
};

struct EditorKit {
    Vtbl* vtable;
    uint8_t unk08[0x20];
    void* inner;
};

extern "C" uint64_t Scaleform_GFx_Text_EditorKit_TextPos2GlyphOffset(EditorKit* self, uint64_t textPos)
{
    if (self->vtable->fn18(self)) {
        void* inner = self->inner;
        InnerVtbl* ivt = *reinterpret_cast<InnerVtbl**>(inner);
        if (textPos > ivt->fn08(inner)) {
            void* inner2 = self->inner;
            InnerVtbl* ivt2 = *reinterpret_cast<InnerVtbl**>(inner2);
            return ivt2->fn10(inner2) + textPos;
        }
    }
    return textPos;
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_TextPos2GlyphOffset

// @f4 0x1423f1580  Scaleform/gfx/text/Text_EditorKit.cpp:1385
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t Scaleform_GFx_Text_EditorKit_TextPos2GlyphPos(uint64_t self, uint64_t textPos)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_13*>(self)->Invoke();
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x28);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t callResult2 = reinterpret_cast<DispatchInterface_21*>(value3)->Invoke();
        if (!(textPos < callResult2)) {
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x28);
            const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
            const uint64_t callResult3 = reinterpret_cast<DispatchInterface_30*>(value6)->Invoke();
            return (callResult3 + textPos);
        }
        return textPos;
    }
    return textPos;
}

// @f4 0x1423f15d0  Scaleform/gfx/text/Text_EditorKit.h:76
namespace ns_Scaleform_GFx_Text_IMEStyle_Unite {
namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned int  UInt32;
typedef size_t        UPInt;

template <int Stat>
class NewOverrideBase
{
};

namespace Render {

class Color
{
public:
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
    UInt32 Raw;
};

namespace Text {

struct HighlightInfo
{
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    UByte Flags;
};

} // namespace Text
} // namespace Render

namespace GFx {
namespace Text {

struct IMEStyle : public NewOverrideBase<325>
{
    enum Category
    {
        SC_CompositionSegment = 0,
        SC_ClauseSegment      = 1,
        SC_ConvertedSegment   = 2,
        SC_PhraseLengthAdj    = 3,
        SC_LowConfSegment     = 4,
        SC_MaxNum
    };

    Render::Text::HighlightInfo HighlightStyles[SC_MaxNum];
    UByte                       PresenceMask;

    bool HasElement(UPInt idx) const { return (PresenceMask & (1 << idx)) != 0; }
    void SetElement(UPInt idx, const Render::Text::HighlightInfo& style)
    {
        PresenceMask |= (UByte)(1 << idx);
        HighlightStyles[idx] = style;
    }
    const Render::Text::HighlightInfo& GetElement(UPInt idx) const { return HighlightStyles[idx]; }

    void Unite(const IMEStyle& st);
};

// src: PC_PDB_2019 0x1423f15d0
void IMEStyle::Unite(const IMEStyle& st)
{
    for (unsigned i = 0; i < SC_MaxNum; ++i)
    {
        if (st.HasElement(i))
            SetElement(i, st.GetElement(i));
    }
}

} // namespace Text
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_Text_IMEStyle_Unite

// @f4 0x1423f1660  Scaleform/gfx/text/Text_EditorKit.cpp:297
namespace ns_Scaleform_GFx_Text_EditorKit_UpdateWideCursor {
struct HighlightDesc
{
    uint64_t pos;
    uint64_t wide;
};

struct HighlightDescStorage
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38;

    HighlightDescStorage()
        : unk18(0), unk20(0), unk34(0)
    {
        unk00 = 0;
        unk08 = 0;
        unk10 = 0;
        unk28 = 0x7ffffffe;
        unk2c = 0xff000000;
        unk30 = 0xffffffff;
        unk38 = 0x18;
    }
};

struct LocalEditorKit
{
    virtual void vf00();
    virtual void AddDrawCursorInfo();
    virtual bool IsReadOnly();
    uint8_t pad08[8];
    void* docView;
    uint8_t pad18[0x28];
    uint64_t cursorPos;
    uint8_t pad48[0x58];
    union
    {
        uint16_t flags;
        struct
        {
            uint8_t flagsA0;
            uint8_t flagsA1;
        };
    };
};

void* Scaleform_Render_Text_DocView_CreateHighlighterManager(void* docView);
HighlightDesc* Scaleform_Render_Text_Highlighter_GetHighlighterPtr(void* manager, uint32_t pos);
HighlightDesc* Scaleform_Render_Text_Highlighter_CreateHighlighter(void* manager, const HighlightDescStorage* desc);
void Scaleform_Render_Text_DocView_UpdateHighlight(void* docView, const HighlightDesc* desc);

namespace Scaleform
{
namespace GFx
{
namespace Text
{
class EditorKit
{
public:
    void UpdateWideCursor();
};
}
}
}

// src: PC_PDB_2019 0x1423f1660
void Scaleform::GFx::Text::EditorKit::UpdateWideCursor()
{
    LocalEditorKit* kit = (LocalEditorKit*)this;
    if (kit->IsReadOnly())
        return;
    if ((kit->flagsA1 & 1) == 0)
        return;

    void* manager = Scaleform_Render_Text_DocView_CreateHighlighterManager(kit->docView);
    HighlightDesc* desc = Scaleform_Render_Text_Highlighter_GetHighlighterPtr(manager, 0x7ffffffe);
    bool wide;
    if (!desc)
    {
        HighlightDescStorage storage;
        desc = Scaleform_Render_Text_Highlighter_CreateHighlighter(manager, &storage);
        wide = false;
    }
    else
    {
        wide = desc->wide != 0;
    }

    if (desc->pos == kit->cursorPos && wide == ((kit->flagsA0 >> 3) & 1))
        return;

    desc->pos = kit->cursorPos;
    bool isWide = (kit->flags & 8) != 0;
    desc->wide = isWide ? 1 : 0;
    Scaleform_Render_Text_DocView_UpdateHighlight(kit->docView, desc);
}
}   // namespace ns_Scaleform_GFx_Text_EditorKit_UpdateWideCursor

// @f4 0x142b364b0  Scaleform/kernel/sf_hash.h:518
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
