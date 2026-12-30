// Functions of Havok/physics/physics/classes/reflections/hknpCircularSurfaceVelocityReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/DispatchObject.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e04400  Havok/physics/physics/classes/reflections/hknpCircularSurfaceVelocityReflection.cpp:69
namespace ns_finishLoadedObjecthknpCircularSurfaceVelocity {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpCircularSurfaceVelocity_vftable;

void finishLoadedObjecthknpCircularSurfaceVelocity(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpCircularSurfaceVelocity_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpCircularSurfaceVelocity

// @f4 0x141e04420  Havok/physics/physics/classes/reflections/hknpCircularSurfaceVelocityReflection.cpp:75
namespace ns_cleanupLoadedObjecthknpCircularSurfaceVelocity {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpCircularSurfaceVelocity;

struct hknpCircularSurfaceVelocity
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCircularSurfaceVelocity(hknpCircularSurfaceVelocity* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpCircularSurfaceVelocity

// @f4 0x141e04430  Havok/physics/physics/classes/reflections/hknpCircularSurfaceVelocityReflection.cpp:79
namespace ns_getVtablehknpCircularSurfaceVelocity {
// src: reasoned name

extern unsigned char hknpCircularSurfaceVelocity_vftable[];

void* getVtablehknpCircularSurfaceVelocity()
{
    return hknpCircularSurfaceVelocity_vftable;
}
}   // namespace ns_getVtablehknpCircularSurfaceVelocity

// @f4 0x141e04440  Havok/physics/physics/dynamics/modifier/surfacevelocity/circularsurfacevelocity/hknpCircularSurfaceVelocity.h:29
namespace ns_hknpCircularSurfaceVelocity_ctor {
extern const char hknpCircularSurfaceVelocity_vftable[];

DispatchObject* hknpCircularSurfaceVelocity_ctor(DispatchObject* self)
{
    self->dispatch = hknpCircularSurfaceVelocity_vftable;
    return self;
}
}   // namespace ns_hknpCircularSurfaceVelocity_ctor

// @f4 0x141e04450  Havok/physics/physics/dynamics/modifier/surfacevelocity/hknpSurfaceVelocity.h:44
extern const char hknpSurfaceVelocity_vftable[];

DispatchObject* hknpSurfaceVelocity_ctor(DispatchObject* self)
{
    self->dispatch = hknpSurfaceVelocity_vftable;
    return self;
}

// @f4 0x141e04460
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hknpCircularSurfaceVelocity_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}

// @f4 0x141e04470  Havok/physics/physics/dynamics/modifier/surfacevelocity/circularsurfacevelocity/hknpCircularSurfaceVelocity.h:20
// Returns its second argument unchanged.
void* hknpCircularSurfaceVelocity_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141e04480  Havok/physics/physics/dynamics/modifier/surfacevelocity/circularsurfacevelocity/hknpCircularSurfaceVelocity.h:20
namespace ns_hknpCircularSurfaceVelocity_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpCircularSurfaceVelocity_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpCircularSurfaceVelocity_operator_delete

// @f4 0x141e044d0
namespace ns_hknpCircularSurfaceVelocity_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCircularSurfaceVelocity_scalar_deleting_dtor

// @f4 0x142b0fcb0  Havok/physics/physics/classes/reflections/hknpCircularSurfaceVelocityReflection.cpp:59
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpCircularSurfaceVelocityClass_Members[];
extern unsigned char hknpSurfaceVelocityClass[];
extern unsigned char hknpCircularSurfaceVelocityClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpCircularSurfaceVelocityClass()
{
    hkClass_ctor(hknpCircularSurfaceVelocityClass, "hknpCircularSurfaceVelocity", hknpSurfaceVelocityClass, 0x40,
                  0, 0, 0, 0, hknpCircularSurfaceVelocityClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b0fd20  Havok/physics/physics/classes/reflections/hknpCircularSurfaceVelocityReflection.cpp:101
namespace ns_init_hknpCircularSurfaceVelocityTypeInfo {
extern const char* hknpCircularSurfaceVelocityTypeInfo;
extern const char* hknpCircularSurfaceVelocityTypeInfo_m_scopedName;
extern void* hknpCircularSurfaceVelocityTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpCircularSurfaceVelocityTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpCircularSurfaceVelocityTypeInfo_m_vtable;
extern unsigned __int64 hknpCircularSurfaceVelocityTypeInfo_m_size;
void* getVtablehknpCircularSurfaceVelocity();
void finishLoadedObjecthknpCircularSurfaceVelocity(void* apObject);
void cleanupLoadedObjecthknpCircularSurfaceVelocity(void* apObject);

void init_hknpCircularSurfaceVelocityTypeInfo()
{
	void* pType = getVtablehknpCircularSurfaceVelocity();
	hknpCircularSurfaceVelocityTypeInfo = "hknpCircularSurfaceVelocity";
	hknpCircularSurfaceVelocityTypeInfo_m_scopedName = "!hknpCircularSurfaceVelocity";
	hknpCircularSurfaceVelocityTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpCircularSurfaceVelocity;
	hknpCircularSurfaceVelocityTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpCircularSurfaceVelocity;
	hknpCircularSurfaceVelocityTypeInfo_m_vtable = pType;
	hknpCircularSurfaceVelocityTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hknpCircularSurfaceVelocityTypeInfo
