// Functions of Scaleform/gfx/as3/ime/AS3_IMEManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/Matrix3x4.h"
#include "shared/ObjectSlot.h"

// @f4 0x1424196f0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_AS3_IMEManager_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x142419850  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:39
namespace ns_Scaleform_GFx_AS3_IMEManager_ctor {
struct IMEManager;
struct Object2;

struct IMEManager
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x58];
    void* m80; // +0x80
    bool pad88[0x18];
    uint32_t ma0; // +0xa0
    uint8_t pada4[0xc];
    int mb0; // +0xb0
    uint8_t padb4[0x4];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x1f];
    void* __restrict md8; // +0xd8
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char Scaleform_GFx_AS3_IMEManager_vftable[];
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, Object2*, void*) throw();
void Scaleform_GFx_ASIMEManager_ctor(void*);

void* Scaleform_GFx_AS3_IMEManager_ctor(IMEManager* apArg1)
{
    Scaleform_GFx_ASIMEManager_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_IMEManager_vftable;
    Object2* sub;
    sub = (Object2*)&apArg1->mb8;
    sub->m0 = 0;
    (&sub->m8)[0] = 0;
    (&apArg1->md8)[0] = 0;
    apArg1->ma0 = 3;
    apArg1->m80 = 0;
    apArg1->m20 = 0;
    apArg1->mb0 = 0;
    if (0 != (((uint8_t)(sub->m8 >> 6) & 1)))
    {
        auto t1 = sub->m10;
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sub->m0, sub, t1);
        sub->m0 = 0;
    }
    sub->m8 = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_ctor

// @f4 0x142419900  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:189
namespace ns_Scaleform_GFx_AS3_NotifyLoadInitCandidateList_ctor {
struct NotifyLoadInitCandidateList;
struct Loader;

struct NotifyLoadInitCandidateList
{
    void* m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    void* pMovieRoot; // +0x10
    void* volatile m18; // +0x18
    void* pASIMEManager; // +0x20
};

struct Loader
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern bool Scaleform_GFx_AS3_NotifyLoadInitCandidateList_vftable[];
void Scaleform_RefCountImpl_AddRef(void*, void*, Loader*, void*);

NotifyLoadInitCandidateList* Scaleform_GFx_AS3_NotifyLoadInitCandidateList_ctor(NotifyLoadInitCandidateList* apArg1, void* pmovieRoot, Loader* loader, void* apArg4)
{
    (&apArg1->m0)[0] = Scaleform_RefCountImplCore_vftable;
    (&apArg1->m8)[0] = 1;
    (&apArg1->pMovieRoot)[0] = pmovieRoot;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_NotifyLoadInitCandidateList_vftable;
    (&apArg1->m18)[0] = loader;

    if (loader != 0)
    {
        (&loader->m20)[0] = ((loader->m20) + 1) & 0x8fbfffff;
    }
    if (apArg4 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg4, pmovieRoot, loader, apArg4);
    }
    (&apArg1->pASIMEManager)[0] = apArg4;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_NotifyLoadInitCandidateList_ctor

// @f4 0x142419a30  Scaleform/gfx/gfx_asimemanager.h:60
namespace ns_Scaleform_GFx_ASIMEManager_dtor {
struct ASIMEManager;
struct Object2;
struct MemoryHeap;
struct Object4;

struct ASIMEManager
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* CandidateSwfPath; // +0x10
    void* CandidateSwfErrorMsg; // +0x18
    uint8_t pad20[0x8];
    void* pLangContext_pObjectInterface; // +0x28
    unsigned int pLangContext_Type; // +0x30
    uint8_t pad34[0x4];
    void* pLangContext_mValue; // +0x38
    uint8_t pad40[0x18];
    void* pStatusContext_pObjectInterface; // +0x58
    unsigned int pStatusContext_Type; // +0x60
    uint8_t pad64[0x4];
    void* pStatusContext_mValue; // +0x68
    uint8_t pad70[0x18];
    void* CustomFuncCandList; // +0x88
    void* CustomFuncLanguageBar; // +0x90
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned int m8; // +0x8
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
    virtual void* vf12(void*);
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned int m8; // +0x8
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_ASIMEManager_vftable[];
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_ASIMEManager_dtor(ASIMEManager* apArg1)
{
    apArg1->m0 = Scaleform_GFx_ASIMEManager_vftable;
    if (apArg1->CustomFuncLanguageBar != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->CustomFuncLanguageBar);
    }
    if (apArg1->CustomFuncCandList != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->CustomFuncCandList);
    }
    if ((((uint8_t)(apArg1->pStatusContext_Type >> 6) & 1)) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(apArg1->pStatusContext_pObjectInterface, &apArg1->pStatusContext_pObjectInterface, apArg1->pStatusContext_mValue);
        apArg1->pStatusContext_pObjectInterface = 0;
    }
    apArg1->pStatusContext_Type = 0;
    if ((((uint8_t)((&apArg1->pLangContext_Type)[0] >> 6) & 1)) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(apArg1->pLangContext_pObjectInterface, &apArg1->pLangContext_pObjectInterface, apArg1->pLangContext_mValue);
        apArg1->pLangContext_pObjectInterface = 0;
    }
    (&apArg1->pLangContext_Type)[0] = 0;
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->CandidateSwfErrorMsg) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    Object4* sub2 = (Object4*)(((unsigned __int64)apArg1->CandidateSwfPath) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub2->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub2);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_ASIMEManager_dtor

// @f4 0x142419b10  Scaleform/gfx/as3/ime/AS3_IMEManager.h:83
namespace ns_Scaleform_GFx_AS3_IMEManager_dtor {
extern uint8_t Scaleform_GFx_AS3_IMEManager_vftable;

void Scaleform_RefCountImpl_Release(void* object);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* first, void* second, void* third);
void Scaleform_GFx_ASIMEManager_dtor(void* object);

struct Handle
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
};

struct Owner
{
    void* vtable;
    char pad08[0xB0];
    Handle handle;
    char padC8[0x8];
    void* unkD8;
    char padE0[0x8];
};

void Scaleform_GFx_AS3_IMEManager_dtor(Owner* self)
{
    self->vtable = &Scaleform_GFx_AS3_IMEManager_vftable;

    void* child = self->unkD8;
    if (child != 0)
        Scaleform_RefCountImpl_Release(child);

    Handle* handle = &self->handle;
    if ((uint8_t)(handle->flags >> 6) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(handle->unk00, handle, handle->unk10);
        handle->unk00 = 0;
    }

    handle->flags = 0;
    Scaleform_GFx_ASIMEManager_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_dtor

// @f4 0x142419b90
uint64_t Scaleform_RefCountImplCore_dtor(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_GFx_AS3_NotifyLoadInitCandidateList_dtor(uint64_t self)
{
    uint64_t result;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (!(value91 == 0)) {
        Scaleform_RefCountImpl_Release(value91);
    }
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (!(value231 == 0)) {
        if (!((static_cast<uint8_t>(value231) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(self + 0x18) = value231 - 0x1;
        } else {
            const uint32_t value581 = *reinterpret_cast<const uint32_t*>(value231 + 0x20);
            if (!((value581 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value231 + 0x20) = (value581 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value231);
            }
        }
    }
    result = Scaleform_RefCountImplCore_dtor(self);
    return result;
}

// @f4 0x142419c60
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ASIMEManager {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_ASIMEManager(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ASIMEManager

// @f4 0x142419ca0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_NotifyLoadInitC {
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

void* Scaleform_RefCountBase_scalar_deleting_dtor_NotifyLoadInitC(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_NotifyLoadInitC

// @f4 0x142419ce0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_513 {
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

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_513(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_513

// @f4 0x142419d20
namespace ns_Scaleform_GFx_ASIMEManager_scalar_deleting_dtor {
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
void Scaleform_GFx_ASIMEManager_dtor(void* apThis);

void* Scaleform_GFx_ASIMEManager_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_ASIMEManager_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ASIMEManager_scalar_deleting_dtor

// @f4 0x142419d60
namespace ns_Scaleform_GFx_AS3_IMEManager_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_IMEManager_dtor(void* apThis);

void* Scaleform_GFx_AS3_IMEManager_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_IMEManager_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_scalar_deleting_dtor

// @f4 0x142419da0
namespace ns_Scaleform_GFx_AS3_NotifyLoadInitC_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_NotifyLoadInitC_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_NotifyLoadInitC_scalar_deleting_dtor

// @f4 0x142419de0
namespace ns_Scaleform_GFx_AS3_NotifyLoadInitCandidateList_scalar_deleting_dtor {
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
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_GFx_AS3_NotifyLoadInitCandidateList_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value291 == 0)) {
        if (!((static_cast<uint8_t>(value291) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value291 - 0x1;
        } else {
            const uint32_t value531 = *reinterpret_cast<const uint32_t*>(value291 + 0x20);
            if (!((value531 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value291 + 0x20) = (value531 - 1);
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value291);
            }
        }
    }
    Scaleform_RefCountImplCore_dtor(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value871 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
        reinterpret_cast<MemoryHeap*>(value871)->Invoke(arg1);
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_NotifyLoadInitCandidateList_scalar_deleting_dtor

// @f4 0x142419e60
namespace ns_Scaleform_GFx_URLBuilder_scalar_deleting_dtor {
struct URLBuilder;
class MemoryHeap;

struct URLBuilder
{
	void** pVtable;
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
	virtual void V12(URLBuilder*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor();

URLBuilder* Scaleform_GFx_URLBuilder_scalar_deleting_dtor(URLBuilder* apThis, unsigned int auiArg1)
{
	apThis->pVtable = Scaleform_GFx_State_vftable;
	Scaleform_RefCountImplCore_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_URLBuilder_scalar_deleting_dtor

// @f4 0x142419eb0  Scaleform/gfx/gfx_asimemanager.h:77
extern void Scaleform_RefCountNTSImpl_Release(void* object);

// src: reasoned - releases the referenced object when the stored pointer is nonnull.
void ReleaseOptionalObject(const void*, void* const* object)
{
    if (*object)
        Scaleform_RefCountNTSImpl_Release(*object);
}

// @f4 0x142419ec0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:269
namespace ns_Scaleform_GFx_AS3_IMEManager_ASRootMovieCreated {
extern const char str_SendLangBarMessage[];

struct GFxValue
{
  void* pObjectInterface;
  unsigned int Type;
  unsigned int reserved;
  union
  {
    char* pString;
    unsigned __int64 storage[2];
  } mValue;
};

struct ASValue
{
  int Flags;
  unsigned int reserved;
  union
  {
    void* pWeakProxy;
    unsigned __int64 storage;
  } Bonus;
  unsigned __int64 data[2];
};

struct ASStringNode
{
  char reserved[0x18];
  unsigned int refCount;
};

struct ASString
{
  ASStringNode* node;
};

struct Namespace
{
  char reserved[0x20];
  unsigned int refCount;
};

struct Multiname
{
  void* reserved;
  Namespace* nameSpace;
  ASValue name;
};

struct SpriteLayout
{
  unsigned int table[0x1b];
  unsigned char reserved;
  unsigned char entryIndex;
  unsigned char reservedTail[2];
};

struct Entry
{
  void* reserved;
  unsigned __int64 fallback;
  unsigned __int64 primary;
};

struct LocalVM
{
  char reserved0[0xa8];
  unsigned char HandleException;
  char reserved1[0xff];
  Namespace* globalNamespace;
};

struct MovieRoot
{
  char reserved0[0x48];
  LocalVM* vm;
  char reserved1[0x318];
  void* strings;
};

struct Movie
{
  char reserved[0x18];
  MovieRoot* root;
};

struct FunctionHandler;

namespace Scaleform
{
template <class T>
struct Ptr
{
  T* pObject;
  Ptr(const Ptr& other);
};

namespace GFx
{
struct Sprite;

namespace AS3
{
struct IMEManager
{
  char reserved0[0x18];
  Ptr<Movie> pMovie;
  char reserved1[0x68];
  Ptr<FunctionHandler> CustomFuncLanguageBar;

  virtual void ASRootMovieCreated(Ptr<Sprite> spr);
};
}
}
}

struct Object
{
  virtual void unused0() = 0;
  virtual void unused1() = 0;
  virtual void unused2() = 0;
  virtual unsigned char* SetProperty(ASString* name, Multiname* multiname, ASValue* result) = 0;
};

extern "C"
{
void Scaleform_GFx_Movie_CreateFunction(Movie*, GFxValue*, FunctionHandler*, void*);
void Scaleform_GFx_AS3_MovieRoot_GFxValue2ASValue(MovieRoot*, GFxValue*, ASValue*);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, GFxValue*, char*);
void Scaleform_GFx_AS3_VM_OutputAndIgnoreException(LocalVM*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Namespace*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ASValue*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ASValue*);
void Scaleform_RefCountNTSImpl_Release(void*);
ASStringNode* Scaleform_GFx_ASStringManager_CreateStringNode_char(void*, const char*);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode*);
void Scaleform_GFx_AS3_Value_ctor_ASString(ASValue*, ASString*);
void Scaleform_GFx_AS3_Multiname_ctor_Instances(Multiname*, Namespace*, ASValue*);
}

// src: PC_PDB_2019 0x142419ec0
void Scaleform::GFx::AS3::IMEManager::ASRootMovieCreated(Scaleform::Ptr<Scaleform::GFx::Sprite> spr)
{
  FunctionHandler* functionHandler = CustomFuncLanguageBar.pObject;
  Movie* movie = pMovie.pObject;
  GFxValue func;
  ASValue asFunc;
  ASValue name;
  Multiname mn1;
  Scaleform::GFx::AS3::IMEManager* thisa;
  MovieRoot* movieRoot;
  LocalVM* vm;

  func.pObjectInterface = nullptr;
  func.Type = 0;
  asFunc.Flags = 0;
  asFunc.Bonus.pWeakProxy = nullptr;
  movieRoot = movie->root;
  vm = movieRoot->vm;
  Scaleform_GFx_Movie_CreateFunction(movie, &func, functionHandler, nullptr);
  Scaleform_GFx_AS3_MovieRoot_GFxValue2ASValue(movieRoot, &func, &asFunc);

  char* callbackData = reinterpret_cast<char*>(&reinterpret_cast<SpriteLayout*>(spr.pObject)->table[reinterpret_cast<SpriteLayout*>(spr.pObject)->entryIndex]);
  if (callbackData != nullptr)
  {
    thisa = reinterpret_cast<Scaleform::GFx::AS3::IMEManager*>(Scaleform_GFx_ASStringManager_CreateStringNode_char(movieRoot->strings, str_SendLangBarMessage));
    ++reinterpret_cast<ASStringNode*>(thisa)->refCount;
    Scaleform_GFx_AS3_Value_ctor_ASString(&name, reinterpret_cast<ASString*>(&thisa));
    Scaleform_GFx_AS3_Multiname_ctor_Instances(&mn1, movieRoot->vm->globalNamespace, &name);

    int nameFlags = name.Flags;
    if ((nameFlags & 0x1f) > 9)
    {
      unsigned char nameTag = static_cast<unsigned char>(static_cast<unsigned int>(nameFlags) >> 9);
      if ((nameTag & 1) != 0)
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(&name);
      else
        Scaleform_GFx_AS3_Value_ReleaseInternal(&name);
    }

    ASStringNode* stringNode = reinterpret_cast<ASStringNode*>(thisa);
    if (--stringNode->refCount == 0)
      Scaleform_GFx_ASStringNode_ReleaseNode(stringNode);

    Entry* entry = reinterpret_cast<Entry*>(callbackData);
    unsigned __int64 functionAddress = entry->primary;
    unsigned __int64 normalizedAddress = functionAddress;
    if (functionAddress == 0)
      normalizedAddress = entry->fallback;
    if ((normalizedAddress & 1) != 0)
      --normalizedAddress;
    if (normalizedAddress != 0)
    {
      if (functionAddress == 0)
        functionAddress = entry->fallback;
      if ((functionAddress & 1) != 0)
        --functionAddress;
      Object* invokeObject = reinterpret_cast<Object*>(functionAddress);
      if (*invokeObject->SetProperty(reinterpret_cast<ASString*>(&thisa), &mn1, &asFunc) == 0 && vm->HandleException != 0)
        Scaleform_GFx_AS3_VM_OutputAndIgnoreException(vm);
    }

    int multinameFlags = mn1.name.Flags;
    if ((multinameFlags & 0x1f) > 9)
    {
      unsigned char multinameTag = static_cast<unsigned char>(static_cast<unsigned int>(multinameFlags) >> 9);
      if ((multinameTag & 1) != 0)
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(&mn1.name);
      else
        Scaleform_GFx_AS3_Value_ReleaseInternal(&mn1.name);
    }

    Namespace* object = mn1.nameSpace;
    if (object != nullptr && (reinterpret_cast<unsigned __int64>(object) & 1) == 0)
    {
      unsigned int refCount = object->refCount;
      if ((refCount & 0x3fffff) != 0)
      {
        object->refCount = refCount - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
      }
    }
  }

  int functionFlags = asFunc.Flags;
  if ((functionFlags & 0x1f) > 9)
  {
    unsigned char functionTag = static_cast<unsigned char>(static_cast<unsigned int>(functionFlags) >> 9);
    if ((functionTag & 1) != 0)
      Scaleform_GFx_AS3_Value_ReleaseWeakRef(&asFunc);
    else
      Scaleform_GFx_AS3_Value_ReleaseInternal(&asFunc);
  }

  unsigned char functionType = static_cast<unsigned char>(func.Type >> 6);
  if ((functionType & 1) != 0)
  {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(func.pObjectInterface, &func, func.mValue.pString);
    func.pObjectInterface = nullptr;
  }
  func.Type = 0;

  if (spr.pObject != nullptr)
    Scaleform_RefCountNTSImpl_Release(spr.pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_ASRootMovieCreated

// @f4 0x14241a0c0  Scaleform/gfx/gfx_asimemanager.h:139
// Always false (a trivial override).
bool Scaleform_GFx_ASIMEManager_AcquireCandidateList()
{
    return false;
}

// @f4 0x14241a790  Scaleform/gfx/gfx_asimemanager.h:109
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastDisplayStatusWindow()
{
}

// @f4 0x14241a7a0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:477
void Scaleform_GFx_AS3_IMEManager_DispatchEvent(void*, void*, const char*, const char*);

void Scaleform_GFx_AS3_IMEManager_BroadcastDisplayStatusWindow(void* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_IMEManager_DispatchEvent(apArg1, apArg2, "DisplayStatusWindow", "StatusWindow");
}

// @f4 0x14241a7c0  Scaleform/gfx/gfx_asimemanager.h:85
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastIMEConversion()
{
}

// @f4 0x14241a7d0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:484
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_IMEManager_BroadcastIMEConversion()
{
}

// @f4 0x14241a7e0  Scaleform/gfx/gfx_asimemanager.h:106
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastRemoveStatusWindow()
{
}

// @f4 0x14241a7f0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:472
void Scaleform_GFx_AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls Scaleform_GFx_AS3_IMEManager_DispatchEvent with the method "RemoveStatusWindow" of the object "StatusWindow".  src: STRING "StatusWindow", "RemoveStatusWindow"
void StatusWindowRemoveStatusWindow(void* first, void* second)
{
    Scaleform_GFx_AS3_IMEManager_DispatchEvent(first, second, "RemoveStatusWindow", "StatusWindow");
}

// @f4 0x14241a810  Scaleform/gfx/gfx_asimemanager.h:103
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastSetConversionStatus()
{
}

// @f4 0x14241a820  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:467
void Scaleform_GFx_AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls Scaleform_GFx_AS3_IMEManager_DispatchEvent with the method "SetConversionStatus" of the object "StatusWindow".  src: STRING "StatusWindow", "SetConversionStatus"
void StatusWindowSetConversionStatus(void* first, void* second)
{
    Scaleform_GFx_AS3_IMEManager_DispatchEvent(first, second, "SetConversionStatus", "StatusWindow");
}

// @f4 0x14241a840  Scaleform/gfx/gfx_asimemanager.h:97
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastSetCurrentInputLanguage()
{
}

// @f4 0x14241a850  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:452
void Scaleform_GFx_AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls Scaleform_GFx_AS3_IMEManager_DispatchEvent with the method "SetCurrentInputLanguage" of the object "LangBar".  src: STRING "LangBar", "SetCurrentInputLanguage"
void LangBarSetCurrentInputLanguage(void* first, void* second)
{
    Scaleform_GFx_AS3_IMEManager_DispatchEvent(first, second, "SetCurrentInputLanguage", "LangBar");
}

// @f4 0x14241a870  Scaleform/gfx/gfx_asimemanager.h:100
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastSetIMEName()
{
}

// @f4 0x14241a880  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:457
void Scaleform_GFx_AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls Scaleform_GFx_AS3_IMEManager_DispatchEvent with the method "SetIMEName" of the object "LangBar".  src: STRING "LangBar", "SetIMEName"
void LangBarSetIMEName(void* first, void* second)
{
    Scaleform_GFx_AS3_IMEManager_DispatchEvent(first, second, "SetIMEName", "LangBar");
}

// @f4 0x14241a8a0  Scaleform/gfx/gfx_asimemanager.h:94
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastSetSupportedIMEs()
{
}

// @f4 0x14241a8b0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:447
void Scaleform_GFx_AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls Scaleform_GFx_AS3_IMEManager_DispatchEvent with the method "SetSupportedIMENames" of the object "LangBar".  src: STRING "LangBar", "SetSupportedIMENames"
void LangBarSetSupportedIMENames(void* first, void* second)
{
    Scaleform_GFx_AS3_IMEManager_DispatchEvent(first, second, "SetSupportedIMENames", "LangBar");
}

// @f4 0x14241a8d0  Scaleform/gfx/gfx_asimemanager.h:91
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastSetSupportedLanguages()
{
}

// @f4 0x14241a8e0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:442
void Scaleform_GFx_AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls Scaleform_GFx_AS3_IMEManager_DispatchEvent with the method "SetSupportedLanguages" of the object "LangBar".  src: STRING "LangBar", "SetSupportedLanguages"
void LangBarSetSupportedLanguages(void* first, void* second)
{
    Scaleform_GFx_AS3_IMEManager_DispatchEvent(first, second, "SetSupportedLanguages", "LangBar");
}

// @f4 0x14241a900  Scaleform/gfx/gfx_asimemanager.h:88
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_BroadcastSwitchLanguage()
{
}

// @f4 0x14241a910  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:462
void Scaleform_GFx_AS3_IMEManager_DispatchEvent(void* first, void* second, const char* method, const char* object);

// Calls Scaleform_GFx_AS3_IMEManager_DispatchEvent with the method "SetCurrentLanguage" of the object "StatusWindow".  src: STRING "StatusWindow", "SetCurrentLanguage"
void StatusWindowSetCurrentLanguage(void* first, void* second)
{
    Scaleform_GFx_AS3_IMEManager_DispatchEvent(first, second, "SetCurrentLanguage", "StatusWindow");
}

// @f4 0x14241a930  Scaleform/gfx/ime/GFx_IMEManager.h:460
struct IMEManagerBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pASIMEManager;
    uint64_t pMovie;
    uint64_t pLoader;
    uint64_t pTextField;
    uint64_t CursorPosition;
    uint64_t CandidateSwfPath;
    uint64_t unk48;
    uint64_t MovieASIMEManagerHash;
    uint8_t bCheckIMEExists;
    unsigned int CheckCandListExists();
};

unsigned int IMEManagerBase::CheckCandListExists() {
    return bCheckIMEExists;
}

// @f4 0x14241abb0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:259
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_NotifyLoadInitCandidateList_ErrorEventCallback()
{
}

// @f4 0x14241ac90  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:118
uint64_t Scaleform_String_operator_assign_char(uint64_t, uint64_t);

extern unsigned char str_empty[];

bool Scaleform_GFx_AS3_IMEManager_GetIMEMoviePath(uint64_t self, uint64_t candidateSwfPath)
{
    Scaleform_String_operator_assign_char(candidateSwfPath, reinterpret_cast<uintptr_t>(str_empty));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(candidateSwfPath);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value2 & 0xfffffffffffffffcULL));
    return (value3 & 0x7fffffffffffffffULL) != 0;
}

// @f4 0x14241ace0  Scaleform/gfx/GFx_Loader.h:1359
class DispatchInterface_11 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t Scaleform_GFx_StateBag_GetURLBuilder(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_11*>(arg1)->Invoke(13);
    *reinterpret_cast<uint64_t*>(arg2) = callResult1;
    return arg2;
}

// @f4 0x14241ad00  Scaleform/gfx/gfx_asimemanager.h:133
// Scaleform_GFx_ASIMEManager_HandleFocus: unknown purpose; returns 0.
int Scaleform_GFx_ASIMEManager_HandleFocus()
{
    return 0;
}

// @f4 0x14241b340  Scaleform/gfx/gfx_asimemanager.h:80
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_IMECommand()
{
}

// @f4 0x14241b350  Scaleform/gfx/as3/ime/AS3_IMEManager.h:253
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_IMEManager_IMECommand()
{
}

// @f4 0x14241b360  Scaleform/gfx/as3/ime/AS3_IMEManager.h:90
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_GFx_AS3_IMEManager_Init()
{
    return 0x1;
}

// @f4 0x14241b780  Scaleform/gfx/gfx_asimemanager.h:124
// Always false (a trivial override).
bool Scaleform_GFx_ASIMEManager_Invoke()
{
    return false;
}

// @f4 0x14241ba40  Scaleform/gfx/as3/ime/AS3_IMEManager.h:243
// Always false (a trivial override).
bool Scaleform_GFx_AS3_IMEManager_IsCandidateList()
{
    return false;
}

// @f4 0x14241ba50  Scaleform/gfx/gfx_asimemanager.h:111
// Always false (a trivial override).
bool Scaleform_GFx_ASIMEManager_IsCandidateListLoaded()
{
    return false;
}

// @f4 0x14241bb00  Scaleform/gfx/as3/ime/AS3_IMEManager.h:249
// Always false (a trivial override).
bool Scaleform_GFx_AS3_IMEManager_IsLangBar()
{
    return false;
}

// @f4 0x14241bb10  Scaleform/gfx/as3/ime/AS3_IMEManager.h:246
// Always false (a trivial override).
bool Scaleform_GFx_AS3_IMEManager_IsStatusWindow()
{
    return false;
}

// @f4 0x14241bb20  Scaleform/gfx/gfx_asimemanager.h:114
// Always false (a trivial override).
bool Scaleform_GFx_ASIMEManager_IsTextFieldFocused()
{
    return false;
}

// @f4 0x14241bcd0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:219
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_NotifyLoadInitCandidateList_LoadEventCallback()
{
}

// @f4 0x14241bce0  Scaleform/gfx/gfx_asimemanager.h:138
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_OnOpenCandidateList()
{
}

// @f4 0x14241bcf0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:63
namespace ns_Scaleform_GFx_AS3_IMEManager_OnOpenCandidateList {
namespace Scaleform {
struct MemoryHeap {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void Free(void* ptr); // +0x60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    mutable volatile int RefCount; // +0x08

    void Release() const;
};

namespace GFx {

class Sprite;

class TextField : public RefCountNTSImpl {
public:
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void vb0(); virtual void vb8();
    virtual void vc0(); virtual void vc8(); virtual void vd0(); virtual void vd8();
    virtual void ve0(); virtual void ve8(); virtual void vf0(); virtual void vf8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198();
    virtual void v1a0(); virtual void v1a8(); virtual void v1b0(); virtual void v1b8();
    virtual void v1c0(); virtual void v1c8(); virtual void v1d0(); virtual void v1d8();
    virtual void v1e0(); virtual void v1e8(); virtual void v1f0(); virtual void v1f8();
    virtual void v200(); virtual void v208(); virtual void v210(); virtual void v218();
    virtual void v220(); virtual void v228(); virtual void v230(); virtual void v238();
    virtual void v240(); virtual void v248(); virtual void v250(); virtual void v258();
    virtual void v260(); virtual void v268(); virtual void v270(); virtual void v278();
    virtual void v280();
    virtual int GetType() const; // +0x288

    void SetCandidateListFont(Sprite* psprite);
};

} // namespace GFx

struct WeakPtrProxy {
    unsigned int RefCount;   // +0x00
    unsigned int pad04;
    GFx::TextField* pObject; // +0x08

    void Release() {
        if (--RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
    GFx::TextField* GetObjectAddRef() {
        GFx::TextField* obj = pObject;
        if (obj) {
            int rc = obj->RefCount;
            if (rc == 0) {
                return 0;
            }
            obj->RefCount = rc + 1;
            ++obj->RefCount;
            obj->Release();
            return obj;
        }
        return 0;
    }
};

struct WeakPtr {
    WeakPtrProxy* pProxy;

    __forceinline GFx::TextField* GetPtr() {
        GFx::TextField* res = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                res = pProxy->GetObjectAddRef();
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }
};

struct FocusGroup {
    WeakPtr LastFocused; // +0x00
    char pad08[0x58];
}; // size 0x60

struct MovieImpl {
    char pad00[0x2978];
    FocusGroup FocusGroups[15]; // +0x2978
    char pad2F18[0x3C];
    unsigned char ControllerToGroup[16];  // +0x2F54
};

namespace GFx {
namespace AS3 {
class IMEManager {
public:
    char pad00[0x20];
    MovieImpl* pMovie; // +0x20
    char pad28[0x58];
    TextField* pTextField;       // +0x80

    Sprite* GetCandidateListSprite();
    void LocalSetCandidateListFont();
};

void IMEManager::LocalSetCandidateListFont() {
    if (!pMovie) {
        return;
    }
    TextField* ptf = pTextField;
    if (!ptf) {
        TextField* focused = pMovie->FocusGroups[pMovie->ControllerToGroup[0]].LastFocused.GetPtr();
        if (!focused) {
            return;
        }
        if (focused->GetType() == 4) {
            ptf = focused;
            focused->Release();
        } else {
            focused->Release();
            return;
        }
    }
    Sprite* spr = GetCandidateListSprite();
    if (spr) {
        ptf->SetCandidateListFont(spr);
    }
}
}
}

}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_OnOpenCandidateList

// @f4 0x14241bde0  Scaleform/gfx/as3/ime/AS3_IMEManager.h:256
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_IMEManager_OnShutdown()
{
}

// @f4 0x14241bdf0  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:191
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_NotifyLoadInitCandidateList_OpenEventCallback()
{
}

// @f4 0x14241be00  Scaleform/gfx/as3/abc/as3_abc_type.h:310
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t, uint64_t);

void Scaleform_GFx_AS3_SPtr_Release(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(self) = value1 - 0x1;
            return;
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value1, self);
            return;
        }
        return;
    }
    return;
}

// @f4 0x14241be30  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:481
namespace ns_Scaleform_GFx_AS3_IMEManager_Reset {
struct IMEManager
{
	char pad00[0x20];
	unsigned __int64 pMovie;
	char pad28[0x58];
	unsigned __int64 pTextField;
    void Reset();
};


void IMEManager::Reset()
{
	pTextField = 0;
	pMovie = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_Reset

// @f4 0x14241be40  Scaleform/gfx/gfx_asimemanager.h:144
namespace ns_Scaleform_GFx_ASIMEManager_SetActiveMovie {
struct ASIMEManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t CandidateSwfPath;
    uint64_t CandidateSwfErrorMsg;
    void* pMovie;
};

void Scaleform_GFx_ASIMEManager_SetActiveMovie(ASIMEManager* self, void* pmovie) {
    self->pMovie = pmovie;
}
}   // namespace ns_Scaleform_GFx_ASIMEManager_SetActiveMovie

// @f4 0x14241be50  Scaleform/gfx/as3/ime/AS3_IMEManager.h:158
namespace ns_Scaleform_GFx_AS3_IMEManager_SetActiveMovie {
struct IMEManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t CandidateSwfPath;
    uint64_t CandidateSwfErrorMsg;
    void* pMovie;
};

void Scaleform_GFx_AS3_IMEManager_SetActiveMovie(IMEManager* self, void* pmovie) {
    self->pMovie = pmovie;
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_SetActiveMovie

// @f4 0x14241be60  Scaleform/gfx/as3/ime/AS3_IMEManager.h:214
// Always false (a trivial override).
bool Scaleform_GFx_AS3_IMEManager_SetCompositionString()
{
    return false;
}

// @f4 0x14241be70  Scaleform/gfx/gfx_asimemanager.h:146
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void Scaleform_GFx_ASIMEManager_SetIMEManager(Obj* self, void* v) { self->m_value = v; }

// @f4 0x14241be80  Scaleform/gfx/gfx_asimemanager.h:141
// Does nothing (an empty override or callback).
void Scaleform_GFx_ASIMEManager_SetIMEMoviePath()
{
}

// @f4 0x14241be90  Scaleform/gfx/as3/ime/AS3_IMEManager.cpp:113
extern "C" void Scaleform_String_operator_assign_char(void* self, const char* text);
// src: PC_PDB_2019 0x14241be90
void Scaleform_GFx_AS3_IMEManager_SetIMEMoviePath(void* self, const char* text) { Scaleform_String_operator_assign_char((char*)self + 0x10, text); }

// @f4 0x14241bea0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeeventex.h:87
struct IMEEventEx;

struct IMEEventEx
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    void SetMessage();
};

void Scaleform_GFx_ASString_operator_assign_char(void*);

void IMEEventEx::SetMessage()
{
    Scaleform_GFx_ASString_operator_assign_char(&m60);
}

// @f4 0x14241beb0  Scaleform/gfx/as3/as3_movieroot.h:194
namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_SetNotifyLoadInitCInterface {
struct RefCountedResource;
void Scaleform_RefCountImpl_AddRef(RefCountedResource* resource);
void Scaleform_RefCountImpl_Release(RefCountedResource* resource);

struct ResourceReference
{
    RefCountedResource* resource;

    void Retain() const
    {
        if (resource)
            Scaleform_RefCountImpl_AddRef(resource);
    }

    void Release() const
    {
        if (resource)
            Scaleform_RefCountImpl_Release(resource);
    }
};

struct LoadQueueEntry
{
    ResourceReference& StoredResource()
    {
        return *reinterpret_cast<ResourceReference*>(reinterpret_cast<unsigned char*>(this) + 0x50);
    }


    void Scaleform_GFx_AS3_LoadQueueEntry_SetNotifyLoadInitCInterface(ResourceReference& incoming);
};

void LoadQueueEntry::Scaleform_GFx_AS3_LoadQueueEntry_SetNotifyLoadInitCInterface(ResourceReference& pinterface)
{
    pinterface.Retain();
    StoredResource().Release();
    StoredResource().resource = pinterface.resource;
    pinterface.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_LoadQueueEntry_SetNotifyLoadInitCInterface

// @f4 0x14241bf00  Scaleform/gfx/gfx_asimemanager.h:63
namespace ns_Scaleform_GFx_ASIMEManager_ShutDown {
// Scaleform_GFx_ASIMEManager_ShutDown: clears the pointer at +0x20.
// src: reasoned (name unknown)
struct ASIMEManager {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t CandidateSwfPath;  // 10
    uint64_t CandidateSwfErrorMsg;  // 18
    void*    pMovie;  // 20

    void Scaleform_GFx_ASIMEManager_ShutDown();
};

void ASIMEManager::Scaleform_GFx_ASIMEManager_ShutDown()
{
    pMovie = 0;
}
}   // namespace ns_Scaleform_GFx_ASIMEManager_ShutDown

// @f4 0x14241bf10  Scaleform/gfx/as3/ime/AS3_IMEManager.h:87
namespace ns_Scaleform_GFx_AS3_IMEManager_ShutDown {
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* first, void* second, void* third);

struct Handle
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
};

struct IMEManager
{
    char pad00[0x20];
    void* pMovie;
};

struct Holder
{
    char pad00[0xB8];
    Handle handle;
};

void Scaleform_GFx_AS3_IMEManager_ShutDown(IMEManager* self)
{
    Handle* handle = &((Holder*)self)->handle;
    if ((uint8_t)(handle->flags >> 6) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(handle->unk00, handle, handle->unk10);
        handle->unk00 = 0;
        handle->flags = 0;
        self->pMovie = 0;
    }
    else
    {
        handle->flags = 0;
        self->pMovie = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_IMEManager_ShutDown

// @f4 0x142b37dc0  Scaleform/kernel/sf_hash.h:1209
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
