// Functions of Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/DispatchObject.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dfebf0  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:77
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionDescriptionAxisDescription()
{
}

// @f4 0x141dfec00  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:127
namespace ns_finishLoadedObjecthkpVehicleFrictionDescription {
extern void* hkpVehicleFrictionDescription_vftable[]; // ??_7hkpVehicleFrictionDescription@@6B@

// src: RTTI (hkpVehicleFrictionDescription, finished in place after loading: only the vtable is set)
struct LocalHkpVehicleFrictionDescription
{
    void** vtable;
};

void finishLoadedObjecthkpVehicleFrictionDescription(LocalHkpVehicleFrictionDescription* p)
{
    if (p)
        p->vtable = hkpVehicleFrictionDescription_vftable;
}
}   // namespace ns_finishLoadedObjecthkpVehicleFrictionDescription

// @f4 0x141dfec20  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:133
namespace ns_cleanupLoadedObjecthkpVehicleFrictionDescription {
struct hkpVehicleFrictionDescription
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkpVehicleFrictionDescription();
};

// Calls virtual function 0 with 0.
void hkpVehicleFrictionDescription::cleanupLoadedObjecthkpVehicleFrictionDescription()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthkpVehicleFrictionDescription

// @f4 0x141dfec30  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:137
// src: reasoned name

extern unsigned char hkpVehicleFrictionDescription_vftable[];

void* getVtablehkpVehicleFrictionDescription()
{
    return hkpVehicleFrictionDescription_vftable;
}

// @f4 0x141dfec40  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:201
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpVehicleFrictionStatusAxisStatus()
{
}

// @f4 0x141dfec50  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:207
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionStatusAxisStatus()
{
}

// @f4 0x141dfec60  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:253
// Does nothing (an empty override or callback).
void finishLoadedObjecthkpVehicleFrictionStatus()
{
}

// @f4 0x141dfec70  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:259
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpVehicleFrictionStatus()
{
}

// @f4 0x141dfec80  Havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h:137
// Returns its argument unchanged.
void* hkpVehicleFrictionStatus_AxisStatus_ctor_hkFinishLoadedObjectFlag(void* object)
{
    return object;
}

// @f4 0x141dfec90  Havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h:136
void* hkpVehicleFrictionStatus_AxisStatus_ctor_hkpVehicleFrictionReflection(void* value)
{
    return value;
}

// @f4 0x141dfeca0  Havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h:121
namespace ns_hkpVehicleFrictionDescription_ctor {
extern const char hkpVehicleFrictionDescription_vftable[];

DispatchObject* hkpVehicleFrictionDescription_ctor(DispatchObject* self)
{
    self->dispatch = hkpVehicleFrictionDescription_vftable;
    return self;
}
}   // namespace ns_hkpVehicleFrictionDescription_ctor

// @f4 0x141dfecb0  Havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h:189
void* hkpVehicleFrictionStatus_ctor(void* value)
{
    return value;
}

// @f4 0x141dfecc0
namespace ns_hkpVehicleFrictionDescription_dtor {
extern void* hkBaseObject_vftable[];

void hkpVehicleFrictionDescription_dtor(void** apObject)
{
	*apObject = hkBaseObject_vftable;
}
}   // namespace ns_hkpVehicleFrictionDescription_dtor

// @f4 0x141dfecd0  Havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h:134
void* hkpVehicleFrictionStatus_AxisStatus_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141dfece0  Havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h:46
// Returns its second argument unchanged.
void* hkpVehicleFrictionDescription_operator_new(void* object, void* value)
{
    return value;
}

// @f4 0x141dfecf0  Havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h:129
void* hkpVehicleFrictionStatus_operator_new(const void* context, void* value)
{
    return value;
}

// @f4 0x141dfed00  Havok/physics/constraintsolver/vehiclefriction/hkpvehiclefriction.h:46
namespace ns_hkpVehicleFrictionDescription_operator_delete {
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
void hkpVehicleFrictionDescription_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkpVehicleFrictionDescription_operator_delete

// @f4 0x141dfed50
namespace ns_hkpVehicleFrictionDescription_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0xe0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpVehicleFrictionDescription_scalar_deleting_dtor

// @f4 0x142b0d210  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:67
namespace ns_init_hkpVehicleFrictionDescriptionAxisDescriptionClass {
extern unsigned char hkpVehicleFrictionDescription_AxisDescriptionClass_Members[];
extern unsigned char hkpVehicleFrictionDescriptionAxisDescriptionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionDescriptionAxisDescriptionClass()
{
    hkClass_ctor(hkpVehicleFrictionDescriptionAxisDescriptionClass, "hkpVehicleFrictionDescriptionAxisDescription", 0, 100, 0, 0, 0, 0, hkpVehicleFrictionDescription_AxisDescriptionClass_Members, 10, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpVehicleFrictionDescriptionAxisDescriptionClass

// @f4 0x142b0d270  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:117
class hkClass;
class hkClassMember;

extern hkClass hkpVehicleFrictionDescriptionClass;                 // hkpVehicleFrictionDescription's class
extern hkClass hkReferencedObjectClass_2;                 // its parent class
extern const hkClassMember hkpVehicleFrictionDescriptionClass_Members[];   // its declared members
// hkClass constructor
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, uint32_t describedVersion);

// src: STRING "hkpVehicleFrictionDescription" (dynamic initializer of the class's reflection data)
void InitHkpVehicleFrictionDescriptionClass()
{
    hkClass_ctor(&hkpVehicleFrictionDescriptionClass, "hkpVehicleFrictionDescription", &hkReferencedObjectClass_2, 0xe0, nullptr, 0, nullptr, 0,
                  hkpVehicleFrictionDescriptionClass_Members, 3, nullptr, nullptr, 0, 1);
}

// @f4 0x142b0d2e0  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:159
namespace ns_init_hkpVehicleFrictionDescriptionTypeInfo {
extern const void* hkpVehicleFrictionDescriptionTypeInfo;
extern const void* hkpVehicleFrictionDescriptionTypeInfo_m_scopedName;
extern void (*hkpVehicleFrictionDescriptionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpVehicleFrictionDescriptionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpVehicleFrictionDescriptionTypeInfo_m_vtable;
extern unsigned __int64 hkpVehicleFrictionDescriptionTypeInfo_m_size;
extern char str_hkpVehicleFrictionDescription[];
extern char str_hkpVehicleFrictionDescription_2[];
void* getVtablehkpVehicleFrictionDescription();
void finishLoadedObjecthkpVehicleFrictionDescription();
void cleanupLoadedObjecthkpVehicleFrictionDescription();

void init_hkpVehicleFrictionDescriptionTypeInfo()
{
	void* pResult = getVtablehkpVehicleFrictionDescription();
	hkpVehicleFrictionDescriptionTypeInfo = str_hkpVehicleFrictionDescription;
	hkpVehicleFrictionDescriptionTypeInfo_m_scopedName = str_hkpVehicleFrictionDescription_2;
	hkpVehicleFrictionDescriptionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpVehicleFrictionDescription;
	hkpVehicleFrictionDescriptionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpVehicleFrictionDescription;
	hkpVehicleFrictionDescriptionTypeInfo_m_vtable = pResult;
	hkpVehicleFrictionDescriptionTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkpVehicleFrictionDescriptionTypeInfo

// @f4 0x142b0d340  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:191
extern unsigned char hkpVehicleFrictionStatus_AxisStatusClass_Members[];
extern unsigned char hkpVehicleFrictionStatusAxisStatusClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionStatusAxisStatusClass()
{
    hkClass_ctor(hkpVehicleFrictionStatusAxisStatusClass, "hkpVehicleFrictionStatusAxisStatus", 0, 36, 0, 0, 0, 0, hkpVehicleFrictionStatus_AxisStatusClass_Members, 9, 0, 0, 0, 0);
}

// @f4 0x142b0d3a0  Havok/physics/constraintsolver/classes/reflections/hkpVehicleFrictionReflection.cpp:243
namespace ns_init_hkpVehicleFrictionStatusClass {
extern unsigned char hkpVehicleFrictionStatusClass_Members[];
extern unsigned char hkpVehicleFrictionStatusClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVehicleFrictionStatusClass()
{
    hkClass_ctor(hkpVehicleFrictionStatusClass, "hkpVehicleFrictionStatus", 0, 72, 0, 0, 0, 0, hkpVehicleFrictionStatusClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpVehicleFrictionStatusClass
