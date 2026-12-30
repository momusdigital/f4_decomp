// Functions of Havok/physics/constraint/classes/reflections/hkpSpringDamperConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de2880  Havok/physics/constraint/classes/reflections/hkpSpringDamperConstraintMotorReflection.cpp:68
namespace ns_finishLoadedObjecthkpSpringDamperConstraintMotor {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkpSpringDamperConstraintMotor_vftable;

void finishLoadedObjecthkpSpringDamperConstraintMotor(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkpSpringDamperConstraintMotor_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkpSpringDamperConstraintMotor

// @f4 0x141de28a0  Havok/physics/constraint/classes/reflections/hkpSpringDamperConstraintMotorReflection.cpp:74
namespace ns_cleanupLoadedObjecthkpSpringDamperConstraintMotor {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkpSpringDamperConstraintMotor;

struct hkpSpringDamperConstraintMotor
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpSpringDamperConstraintMotor(hkpSpringDamperConstraintMotor* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpSpringDamperConstraintMotor

// @f4 0x141de28b0  Havok/physics/constraint/classes/reflections/hkpSpringDamperConstraintMotorReflection.cpp:78
extern unsigned char hkpSpringDamperConstraintMotor_vftable[];

void* getVtablehkpSpringDamperConstraintMotor()
{
    return hkpSpringDamperConstraintMotor_vftable;
}

// @f4 0x141de28c0  Havok/physics/constraint/motor/springdamper/hkpSpringDamperConstraintMotor.h:36
namespace ns_hkpSpringDamperConstraintMotor_ctor {
struct hkpSpringDamperConstraintMotor;

struct hkpSpringDamperConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkpSpringDamperConstraintMotor_vftable[];

hkpSpringDamperConstraintMotor* hkpSpringDamperConstraintMotor_ctor(hkpSpringDamperConstraintMotor* apArg1)
{
    apArg1->m0 = hkpSpringDamperConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpSpringDamperConstraintMotor_ctor

// @f4 0x141de28d0
namespace ns_hkpSpringDamperConstraintMotor_dtor {
struct hkpSpringDamperConstraintMotor;

struct hkpSpringDamperConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpSpringDamperConstraintMotor_dtor(hkpSpringDamperConstraintMotor* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpSpringDamperConstraintMotor_dtor

// @f4 0x141de28e0  Havok/physics/constraint/motor/springdamper/hkpSpringDamperConstraintMotor.h:26
class hkpSpringDamperConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkpSpringDamperConstraintMotor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de28f0  Havok/physics/constraint/motor/springdamper/hkpSpringDamperConstraintMotor.h:26
namespace ns_hkpSpringDamperConstraintMotor_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpSpringDamperConstraintMotor_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkpSpringDamperConstraintMotor_operator_delete

// @f4 0x141de2940
namespace ns_hkpSpringDamperConstraintMotor_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpSpringDamperConstraintMotor_scalar_deleting_dtor

// @f4 0x142afbc70  Havok/physics/constraint/classes/reflections/hkpSpringDamperConstraintMotorReflection.cpp:58
extern unsigned char hkpSpringDamperConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpSpringDamperConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpSpringDamperConstraintMotorClass()
{
    hkClass_ctor(hkpSpringDamperConstraintMotorClass, "hkpSpringDamperConstraintMotor", hkpLimitedForceConstraintMotorClass, 40, 0, 0, 0, 0, hkpSpringDamperConstraintMotorClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142afbce0  Havok/physics/constraint/classes/reflections/hkpSpringDamperConstraintMotorReflection.cpp:100
namespace ns_init_hkpSpringDamperConstraintMotorTypeInfo {
extern uint64_t hkpSpringDamperConstraintMotorTypeInfo_m_size;
extern const char* hkpSpringDamperConstraintMotorTypeInfo;
extern void* hkpSpringDamperConstraintMotorTypeInfo_m_vtable;
extern const char* hkpSpringDamperConstraintMotorTypeInfo_m_scopedName;
extern void (*hkpSpringDamperConstraintMotorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpSpringDamperConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkpSpringDamperConstraintMotor();
void finishLoadedObjecthkpSpringDamperConstraintMotor();
void cleanupLoadedObjecthkpSpringDamperConstraintMotor();

// Fills a global class descriptor record.
void init_hkpSpringDamperConstraintMotorTypeInfo()
{
    void* parent = getVtablehkpSpringDamperConstraintMotor();
    hkpSpringDamperConstraintMotorTypeInfo_m_size = 0x28;
    hkpSpringDamperConstraintMotorTypeInfo = "hkpSpringDamperConstraintMotor";
    hkpSpringDamperConstraintMotorTypeInfo_m_scopedName = "!hkpSpringDamperConstraintMotor";
    hkpSpringDamperConstraintMotorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpSpringDamperConstraintMotor;
    hkpSpringDamperConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpSpringDamperConstraintMotor;
    hkpSpringDamperConstraintMotorTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkpSpringDamperConstraintMotorTypeInfo
