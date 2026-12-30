// Functions of Havok/physics/constraint/classes/reflections/hkpCallbackConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/DispatchObject.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df1a70  Havok/physics/constraint/classes/reflections/hkpCallbackConstraintMotorReflection.cpp:110
namespace ns_finishLoadedObjecthkpCallbackConstraintMotor {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkpCallbackConstraintMotor_vftable;

void finishLoadedObjecthkpCallbackConstraintMotor(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkpCallbackConstraintMotor_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkpCallbackConstraintMotor

// @f4 0x141df1a90  Havok/physics/constraint/classes/reflections/hkpCallbackConstraintMotorReflection.cpp:116
namespace ns_cleanupLoadedObjecthkpCallbackConstraintMotor {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpCallbackConstraintMotor;

struct hkpCallbackConstraintMotor
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpCallbackConstraintMotor(hkpCallbackConstraintMotor* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpCallbackConstraintMotor

// @f4 0x141df1aa0  Havok/physics/constraint/classes/reflections/hkpCallbackConstraintMotorReflection.cpp:120
namespace ns_getVtablehkpCallbackConstraintMotor {
// src: reasoned name

extern unsigned char hkpCallbackConstraintMotor_vftable[];

void* getVtablehkpCallbackConstraintMotor()
{
    return hkpCallbackConstraintMotor_vftable;
}
}   // namespace ns_getVtablehkpCallbackConstraintMotor

// @f4 0x141df1ab0  Havok/common/base/types/hkBaseTypes.h:749
namespace ns_hkEnum_hkpCallbackConstraintMotor_CallbackType_unsigned_int_ctor {
void* hkEnum_hkpCallbackConstraintMotor_CallbackType_unsigned_int_ctor(void* value)
{
    return value;
}
}   // namespace ns_hkEnum_hkpCallbackConstraintMotor_CallbackType_unsigned_int_ctor

// @f4 0x141df1ac0  Havok/physics/constraint/motor/callback/hkpCallbackConstraintMotor.h:43
extern const char hkpCallbackConstraintMotor_vftable[];

DispatchObject* hkpCallbackConstraintMotor_ctor(DispatchObject* self)
{
    self->dispatch = hkpCallbackConstraintMotor_vftable;
    return self;
}

// @f4 0x141df1ad0
namespace ns_hkpCallbackConstraintMotor_dtor {
// The destructor of hkBaseObject: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

hkBaseObject::~hkBaseObject()
{
}
}   // namespace ns_hkpCallbackConstraintMotor_dtor

// @f4 0x141df1ae0  Havok/physics/constraint/motor/callback/hkpCallbackConstraintMotor.h:36
namespace ns_hkpCallbackConstraintMotor_operator_new_hkpCallbackConstraintMotorReflection {
// Returns its second argument unchanged.
void* hkpCallbackConstraintMotor_operator_new_hkpCallbackConstraintMotorReflection(void* object, void* p)
{
    return p;
}
}   // namespace ns_hkpCallbackConstraintMotor_operator_new_hkpCallbackConstraintMotorReflection

// @f4 0x141df1af0  Havok/physics/constraint/motor/callback/hkpCallbackConstraintMotor.h:36
namespace ns_hkpCallbackConstraintMotor_operator_delete {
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
void hkpCallbackConstraintMotor_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkpCallbackConstraintMotor_operator_delete

// @f4 0x141df1b40
namespace ns_hkpCallbackConstraintMotor_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpCallbackConstraintMotor_scalar_deleting_dtor

// @f4 0x142b07d10  Havok/physics/constraint/classes/reflections/hkpCallbackConstraintMotorReflection.cpp:100
extern unsigned char hkpCallbackConstraintMotorEnums[];
extern unsigned char hkpCallbackConstraintMotor_Default[];
extern unsigned char hkpCallbackConstraintMotorClass_Members[];
extern unsigned char hkpCallbackConstraintMotorClass[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkpCallbackConstraintMotorClass()
{
    hkClass_ctor(hkpCallbackConstraintMotorClass, "hkpCallbackConstraintMotor", hkpLimitedForceConstraintMotorClass, 72, 0, 0, hkpCallbackConstraintMotorEnums, 1, hkpCallbackConstraintMotorClass_Members, 5, hkpCallbackConstraintMotor_Default, 0, 0, 0);
}

// @f4 0x142b07d90  Havok/physics/constraint/classes/reflections/hkpCallbackConstraintMotorReflection.cpp:60
extern uint64_t hkpCallbackConstraintMotorCallbackTypeEnum;
extern uint64_t hkpCallbackConstraintMotorClass_Members_1_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hkpCallbackConstraintMotorClass_Members() {
    hkpCallbackConstraintMotorClass_Members_1_m_enum = hkpCallbackConstraintMotorCallbackTypeEnum;
}

// @f4 0x142b07da0  Havok/physics/constraint/classes/reflections/hkpCallbackConstraintMotorReflection.cpp:142
extern const void* hkpCallbackConstraintMotorTypeInfo;
extern const void* hkpCallbackConstraintMotorTypeInfo_m_scopedName;
extern void (*hkpCallbackConstraintMotorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpCallbackConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpCallbackConstraintMotorTypeInfo_m_vtable;
extern unsigned __int64 hkpCallbackConstraintMotorTypeInfo_m_size;
extern char str_hkpCallbackConstraintMotor[];
extern char str_hkpCallbackConstraintMotor_2[];
void* getVtablehkpCallbackConstraintMotor();
void finishLoadedObjecthkpCallbackConstraintMotor();
void cleanupLoadedObjecthkpCallbackConstraintMotor();

void init_hkpCallbackConstraintMotorTypeInfo()
{
	void* pResult = getVtablehkpCallbackConstraintMotor();
	hkpCallbackConstraintMotorTypeInfo = str_hkpCallbackConstraintMotor;
	hkpCallbackConstraintMotorTypeInfo_m_scopedName = str_hkpCallbackConstraintMotor_2;
	hkpCallbackConstraintMotorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpCallbackConstraintMotor;
	hkpCallbackConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpCallbackConstraintMotor;
	hkpCallbackConstraintMotorTypeInfo_m_vtable = pResult;
	hkpCallbackConstraintMotorTypeInfo_m_size = 0x48;
}
