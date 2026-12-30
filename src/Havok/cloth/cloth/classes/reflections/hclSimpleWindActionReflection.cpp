// Functions of Havok/cloth/cloth/classes/reflections/hclSimpleWindActionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "shared/DispatchObject.h"
#include "havok_base.h"

// @f4 0x141e01110  Havok/cloth/cloth/classes/reflections/hclSimpleWindActionReflection.cpp:73
namespace ns_finishLoadedObjecthclSimpleWindAction {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hclSimpleWindAction_vftable;

void finishLoadedObjecthclSimpleWindAction(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hclSimpleWindAction_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthclSimpleWindAction

// @f4 0x141e01130  Havok/cloth/cloth/classes/reflections/hclSimpleWindActionReflection.cpp:79
namespace ns_cleanupLoadedObjecthclSimpleWindAction {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclSimpleWindAction;

struct hclSimpleWindAction
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclSimpleWindAction(hclSimpleWindAction* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclSimpleWindAction

// @f4 0x141e01140  Havok/cloth/cloth/classes/reflections/hclSimpleWindActionReflection.cpp:83
namespace ns_getVtablehclSimpleWindAction {
// src: reasoned name

extern unsigned char hclSimpleWindAction_vftable[];

void* getVtablehclSimpleWindAction()
{
    return hclSimpleWindAction_vftable;
}
}   // namespace ns_getVtablehclSimpleWindAction

// @f4 0x141e01150  Havok/cloth/cloth/action/hclAction.h:61
extern const char hclAction_vftable[];

DispatchObject* hclAction_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = hclAction_vftable;
    return self;
}

// @f4 0x141e01160  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.h:85
extern const char hclSimpleWindAction_vftable[];

DispatchObject* hclSimpleWindAction_ctor_hkFinishLoadedObjectFlag(DispatchObject* self)
{
    self->dispatch = hclSimpleWindAction_vftable;
    return self;
}

// @f4 0x141e01170  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.h:24
void* hclSimpleWindAction_operator_new_hclSimpleWindActionReflection(const void* context, void* value)
{
    return value;
}

// @f4 0x141e01180  Havok/cloth/cloth/action/hclAction.h:39
namespace ns_hclAction_operator_delete {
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
void hclAction_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclAction_operator_delete

// @f4 0x141e011d0
namespace ns_hclAction_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 16 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclAction_scalar_deleting_dtor

// @f4 0x141e01230
namespace ns_hclSimpleWindAction_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimpleWindAction; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimpleWindAction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 80 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclSimpleWindAction_scalar_deleting_dtor

// @f4 0x142b0e4f0  Havok/cloth/cloth/classes/reflections/hclSimpleWindActionReflection.cpp:63
extern unsigned char hclSimpleWindAction_Members[];
extern unsigned char hclActionClass[];
extern unsigned char hclSimpleWindActionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimpleWindActionClass()
{
    hkClass_ctor(hclSimpleWindActionClass, "hclSimpleWindAction", hclActionClass, 80, 0, 0, 0, 0, hclSimpleWindAction_Members, 7, 0, 0, 0, 0);
}

// @f4 0x142b0e560  Havok/cloth/cloth/classes/reflections/hclSimpleWindActionReflection.cpp:105
namespace ns_init_hclSimpleWindActionTypeInfo {
extern const void* hclSimpleWindActionTypeInfo;
extern const void* hclSimpleWindActionTypeInfo_m_scopedName;
extern void (*hclSimpleWindActionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclSimpleWindActionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclSimpleWindActionTypeInfo_m_vtable;
extern unsigned __int64 hclSimpleWindActionTypeInfo_m_size;
extern char str_hclSimpleWindAction[];
extern char str_hclSimpleWindAction_2[];
void* getVtablehclSimpleWindAction();
void finishLoadedObjecthclSimpleWindAction();
void cleanupLoadedObjecthclSimpleWindAction();

void init_hclSimpleWindActionTypeInfo()
{
	void* pResult = getVtablehclSimpleWindAction();
	hclSimpleWindActionTypeInfo = str_hclSimpleWindAction;
	hclSimpleWindActionTypeInfo_m_scopedName = str_hclSimpleWindAction_2;
	hclSimpleWindActionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclSimpleWindAction;
	hclSimpleWindActionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclSimpleWindAction;
	hclSimpleWindActionTypeInfo_m_vtable = pResult;
	hclSimpleWindActionTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hclSimpleWindActionTypeInfo
