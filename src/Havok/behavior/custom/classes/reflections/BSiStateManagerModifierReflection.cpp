// Functions of Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df1430  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:124
// Does nothing (an empty override or callback).
void cleanupLoadedObjectBSIStateManagerModifierBSiStateData()
{
}

// @f4 0x141df1440  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:171
namespace ns_finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener {
extern unsigned char BSIStateManagerModifier_BSIStateManagerStateListener_vftable[];

void finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>(p + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(p) = reinterpret_cast<uintptr_t>(BSIStateManagerModifier_BSIStateManagerStateListener_vftable);
    }
}
}   // namespace ns_finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener

// @f4 0x141df1460  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:177
namespace ns_cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener {
struct BSIStateManagerStateListener
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener();
};

// Calls virtual function 0 with 0.
void BSIStateManagerStateListener::cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener

// @f4 0x141df1470  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:181
namespace ns_getVtableBSIStateManagerModifierBSIStateManagerStateListener {
// src: reasoned name

extern unsigned char BSIStateManagerModifier_BSIStateManagerStateListener_vftable[];

void* getVtableBSIStateManagerModifierBSIStateManagerStateListener()
{
    return BSIStateManagerModifier_BSIStateManagerStateListener_vftable;
}
}   // namespace ns_getVtableBSIStateManagerModifierBSIStateManagerStateListener

// @f4 0x141df1480  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:285
void BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSIStateManagerModifier(void* apThis)
{
	if (apThis)
		BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141df14a0  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:291
namespace ns_cleanupLoadedObjectBSIStateManagerModifier {
struct BSIStateManagerModifier
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSIStateManagerModifier();
};

// Calls virtual function 0 with 0.
void BSIStateManagerModifier::cleanupLoadedObjectBSIStateManagerModifier()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjectBSIStateManagerModifier

// @f4 0x141df14b0  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:295
namespace ns_getVtableBSIStateManagerModifier {
// Stack workspace BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag initialises in place; 0x98 bytes, first slot holds the
// object's vtable pointer after construction.  src: layout from the constructor's stores.
struct StateManagerModifier {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
};

extern void BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag(StateManagerModifier* object, int flag);

// Builds a zero-flagged modifier on the stack and yields its first slot.
void* getVtableBSIStateManagerModifier()
{
    StateManagerModifier u;
    BSIStateManagerModifier_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.field00;
}
}   // namespace ns_getVtableBSIStateManagerModifier

// @f4 0x141df1520  Havok/behavior/custom/modifier/bsistatemanager/BSIStateManagerModifier.h:77
namespace ns_BSIStateManagerModifier_BSIStateManagerStateListener_operator_delete {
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
void BSIStateManagerModifier_BSIStateManagerStateListener_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSIStateManagerModifier_BSIStateManagerStateListener_operator_delete

// @f4 0x141df1570
namespace ns_BSIStateManagerModifier_BSIStateManagerStateListener_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSIStateManagerModifierBSIStateManagerStateListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSIStateManagerModifierBSIStateManagerStateListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 24 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSIStateManagerModifier_BSIStateManagerStateListener_scalar_deleting_dtor

// @f4 0x142b072a0  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:161
namespace ns_init_BSIStateManagerModifierBSIStateManagerStateListenerClass {
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass BSIStateManagerModifierBSIStateManagerStateListenerClass;
extern hkClass hkbStateListenerClass;
extern const char str_BSIStateManagerModifierBSIStateManagerSt[];
extern const hkClassMember BSIStateManagerModifier_BSIStateManagerStateListener_Members[];

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of BSIStateManagerModifier at startup.
void init_BSIStateManagerModifierBSIStateManagerStateListenerClass()
{
    hkClass_ctor(&BSIStateManagerModifierBSIStateManagerStateListenerClass, str_BSIStateManagerModifierBSIStateManagerSt, &hkbStateListenerClass, 0x18, 0, 0, 0, 0, BSIStateManagerModifier_BSIStateManagerStateListener_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_BSIStateManagerModifierBSIStateManagerStateListenerClass

// @f4 0x142b07310  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:203
namespace ns_init_BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo {
extern const char* BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo;
extern const char* BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_scopedName;
extern void* BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_finishLoadedObjectFunction;
extern void* BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_vtable;
extern unsigned __int64 BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_size;
void* getVtableBSIStateManagerModifierBSIStateManagerStateListener();
void finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener(void* apObject);
void cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener(void* apObject);

void init_BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo()
{
	void* pType = getVtableBSIStateManagerModifierBSIStateManagerStateListener();
	BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo = "BSIStateManagerModifierBSIStateManagerStateListener";
	BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_scopedName = "!BSIStateManagerModifier::BSIStateManagerStateListener";
	BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener;
	BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSIStateManagerModifierBSIStateManagerStateListener;
	BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_vtable = pType;
	BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_BSIStateManagerModifierBSIStateManagerStateListenerTypeInfo

// @f4 0x142b07370  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:114
namespace ns_init_BSIStateManagerModifierBSiStateDataClass {
extern unsigned char BSIStateManagerModifier_BSiStateDataClass_Members[];
extern unsigned char BSIStateManagerModifierBSiStateData_Default[];
extern unsigned char BSIStateManagerModifierBSiStateDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_BSIStateManagerModifierBSiStateDataClass()
{
    hkClass_ctor(BSIStateManagerModifierBSiStateDataClass, "BSIStateManagerModifierBSiStateData", 0, 16, 0, 0, 0, 0, BSIStateManagerModifier_BSiStateDataClass_Members, 3, BSIStateManagerModifierBSiStateData_Default, 0, 0, 0);
}
}   // namespace ns_init_BSIStateManagerModifierBSiStateDataClass

// @f4 0x142b073e0  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:275
extern unsigned char BSIStateManagerModifier_Default[];
extern unsigned char BSIStateManagerModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char BSIStateManagerModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSIStateManagerModifierClass()
{
    hkClass_ctor(BSIStateManagerModifierClass, "BSIStateManagerModifier", hkbModifierClass, 136, 0, 0, 0, 0, BSIStateManagerModifier_Members, 3, BSIStateManagerModifier_Default, 0, 0, 1);
}

// @f4 0x142b07450  Havok/behavior/custom/classes/reflections/BSiStateManagerModifierReflection.cpp:317
namespace ns_init_BSIStateManagerModifierTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo BSIStateManagerModifierTypeInfo;
void finishLoadedObjectBSIStateManagerModifier(void* object, int finishing);
void cleanupLoadedObjectBSIStateManagerModifier(void* object);
const void* getVtableBSIStateManagerModifier();

void init_BSIStateManagerModifierTypeInfo()
{
    const void* modifierVtable = getVtableBSIStateManagerModifier();
    BSIStateManagerModifierTypeInfo.name = "BSIStateManagerModifier";
    BSIStateManagerModifierTypeInfo.scopedName = "!BSIStateManagerModifier";
    BSIStateManagerModifierTypeInfo.finish = finishLoadedObjectBSIStateManagerModifier;
    BSIStateManagerModifierTypeInfo.cleanup = cleanupLoadedObjectBSIStateManagerModifier;
    BSIStateManagerModifierTypeInfo.vtable = modifierVtable;
    BSIStateManagerModifierTypeInfo.objectSize = 0x88;
}
}   // namespace ns_init_BSIStateManagerModifierTypeInfo
