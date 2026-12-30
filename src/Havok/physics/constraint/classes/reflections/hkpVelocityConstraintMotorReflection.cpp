// Functions of Havok/physics/constraint/classes/reflections/hkpVelocityConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de8de0  Havok/physics/constraint/classes/reflections/hkpVelocityConstraintMotorReflection.cpp:62
namespace ns_hkpVelocityConstraintMotor_staticClass {
extern unsigned char hkpVelocityConstraintMotorClass[];

void* hkpVelocityConstraintMotor_staticClass()
{
    return hkpVelocityConstraintMotorClass;
}
}   // namespace ns_hkpVelocityConstraintMotor_staticClass

// @f4 0x141de8df0  Havok/physics/constraint/classes/reflections/hkpVelocityConstraintMotorReflection.cpp:69
extern uint8_t hkpVelocityConstraintMotor_vftable;

void finishLoadedObjecthkpVelocityConstraintMotor(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkpVelocityConstraintMotor_vftable;
    }
}

// @f4 0x141de8e10  Havok/physics/constraint/classes/reflections/hkpVelocityConstraintMotorReflection.cpp:75
namespace ns_cleanupLoadedObjecthkpVelocityConstraintMotor {
struct hkpVelocityConstraintMotor;

struct hkpVelocityConstraintMotor
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkpVelocityConstraintMotor(hkpVelocityConstraintMotor* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpVelocityConstraintMotor

// @f4 0x141de8e20  Havok/physics/constraint/classes/reflections/hkpVelocityConstraintMotorReflection.cpp:79
namespace ns_getVtablehkpVelocityConstraintMotor {
extern unsigned char hkpVelocityConstraintMotor_vftable[];

void* getVtablehkpVelocityConstraintMotor()
{
    return hkpVelocityConstraintMotor_vftable;
}
}   // namespace ns_getVtablehkpVelocityConstraintMotor

// @f4 0x141de8e30  Havok/physics/constraint/motor/velocity/hkpVelocityConstraintMotor.h:32
namespace ns_hkpVelocityConstraintMotor_ctor {
struct hkpVelocityConstraintMotor;

struct hkpVelocityConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkpVelocityConstraintMotor_vftable[];

hkpVelocityConstraintMotor* hkpVelocityConstraintMotor_ctor(hkpVelocityConstraintMotor* apArg1)
{
    apArg1->m0 = hkpVelocityConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpVelocityConstraintMotor_ctor

// @f4 0x141de8e40
namespace ns_hkpVelocityConstraintMotor_dtor {
struct hkpVelocityConstraintMotor;

struct hkpVelocityConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpVelocityConstraintMotor_dtor(hkpVelocityConstraintMotor* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpVelocityConstraintMotor_dtor

// @f4 0x141de8e50  Havok/physics/constraint/motor/velocity/hkpVelocityConstraintMotor.h:22
class hkpVelocityConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkpVelocityConstraintMotor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de8e60  Havok/physics/constraint/motor/velocity/hkpVelocityConstraintMotor.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpVelocityConstraintMotor_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de8eb0
namespace ns_hkpVelocityConstraintMotor_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpVelocityConstraintMotor_scalar_deleting_dtor

// @f4 0x142b00d80  Havok/physics/constraint/classes/reflections/hkpVelocityConstraintMotorReflection.cpp:59
namespace ns_init_hkpVelocityConstraintMotorClass {
extern unsigned char hkpVelocityConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpVelocityConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpVelocityConstraintMotorClass()
{
    hkClass_ctor(hkpVelocityConstraintMotorClass, "hkpVelocityConstraintMotor", hkpLimitedForceConstraintMotorClass, 48, 0, 0, 0, 0, hkpVelocityConstraintMotorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpVelocityConstraintMotorClass

// @f4 0x142b00df0  Havok/physics/constraint/classes/reflections/hkpVelocityConstraintMotorReflection.cpp:101
extern const char* hkpVelocityConstraintMotorTypeInfo;
extern const char* hkpVelocityConstraintMotorTypeInfo_m_scopedName;
extern void* hkpVelocityConstraintMotorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpVelocityConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpVelocityConstraintMotorTypeInfo_m_vtable;
extern unsigned __int64 hkpVelocityConstraintMotorTypeInfo_m_size;
void* getVtablehkpVelocityConstraintMotor();
void finishLoadedObjecthkpVelocityConstraintMotor(void* apObject);
void cleanupLoadedObjecthkpVelocityConstraintMotor(void* apObject);

void init_hkpVelocityConstraintMotorTypeInfo()
{
	void* pType = getVtablehkpVelocityConstraintMotor();
	hkpVelocityConstraintMotorTypeInfo = "hkpVelocityConstraintMotor";
	hkpVelocityConstraintMotorTypeInfo_m_scopedName = "!hkpVelocityConstraintMotor";
	hkpVelocityConstraintMotorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpVelocityConstraintMotor;
	hkpVelocityConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpVelocityConstraintMotor;
	hkpVelocityConstraintMotorTypeInfo_m_vtable = pType;
	hkpVelocityConstraintMotorTypeInfo_m_size = 0x30;
}
