// Functions of Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418de6d0  Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData.cpp:15
namespace ns_hknpBreakableConstraintData_ctor_hkpConstraintData {
struct hknpBreakableConstraintData;

struct hknpBreakableConstraintData
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    int m_threshold; // +0x20
};

extern unsigned char hknpBreakableConstraintData_vftable[];
void hkpWrappedConstraintData_ctor_hkpConstraintData(void*);

void* hknpBreakableConstraintData_ctor_hkpConstraintData(hknpBreakableConstraintData* apArg1)
{
    hkpWrappedConstraintData_ctor_hkpConstraintData(apArg1);
    apArg1->m0 = hknpBreakableConstraintData_vftable;
    apArg1->m_threshold = 0x41200000;
    return apArg1;
}
}   // namespace ns_hknpBreakableConstraintData_ctor_hkpConstraintData

// @f4 0x1418de700  Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData.cpp:20
namespace ns_hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag {
struct hknpBreakableConstraintData;

struct hknpBreakableConstraintData
{
    void* m0; // +0x0
};

extern unsigned char hknpBreakableConstraintData_vftable[];
void hkpWrappedConstraintData_ctor_hkFinishLoadedObjectFlag(void*);

void* hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(hknpBreakableConstraintData* apArg1)
{
    hkpWrappedConstraintData_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hknpBreakableConstraintData_vftable;
    return apArg1;
}
}   // namespace ns_hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418de730  Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData.cpp:24
// Unknown class; hknpBreakableConstraintData_getBreakingThreshold returns the float stored at offset 0x20.  src: placeholder
struct Unk
{
    int   unk00;
    int   unk04;
    int   unk08;
    int   unk0C;
    int   unk10;
    int   unk14;
    int   unk18;
    int   unk1C;
    float unk20;
};

float hknpBreakableConstraintData_getBreakingThreshold(Unk* object)
{
    return object->unk20;
}

// @f4 0x1418de740  Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData.cpp:30
// Object touched by this setter; only the field at offset 0x20 is known.
struct Unk563990 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
};

static_assert(offsetof(Unk563990, unk20) == 0x20, "field offset");

// Stores the float argument into the object's field at offset 0x20.
void hknpBreakableConstraintData_setBreakingThreshold(Unk563990* obj, float value)
{
    obj->unk20 = value;
}

// @f4 0x1418de750  Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData.cpp:35
struct Obj
{
    int hknpBreakableConstraintData_getType();
};

int Obj::hknpBreakableConstraintData_getType()
{
    return 0xc;
}

// @f4 0x1418de820
namespace ns_hknpBreakableConstraintData_dtor {
struct hknpBreakableConstraintData;

class hkpConstraintData;
struct hknpBreakableConstraintData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    hkpConstraintData* m_constraintData; // +0x18
};

extern unsigned char hkBaseObject_vftable[];

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hknpBreakableConstraintData_dtor(hknpBreakableConstraintData* apArg1)
{
    if (apArg1->m_constraintData != 0)
    {
        HkRemoveReference(apArg1->m_constraintData);
    }
    apArg1->m_constraintData = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpBreakableConstraintData_dtor

// @f4 0x1418de890


class __declspec(novtable) hkpConstraintData : public hkReferencedObject
{
public:
    virtual void getType();
    char pad10[8];                      // 0x10
};


// src: RTTI.
class __declspec(novtable) hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual ~hkpWrappedConstraintData() throw();

    hkRefPtr<hkpConstraintData> m_constraintData;   // 0x18
};

// src: PC_PDB_2019 0x1418de890
hkpWrappedConstraintData::~hkpWrappedConstraintData() throw()
{
}

// @f4 0x1418de8f0  Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData.h:25
namespace ns_hknpBreakableConstraintData_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpBreakableConstraintData_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpBreakableConstraintData_operator_new

// @f4 0x1418de920  Havok/physics/physics/dynamics/constraint/breakable/hknpBreakableConstraintData.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpBreakableConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418de970
namespace ns_hknpBreakableConstraintData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1418de970)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router {
    uint64_t f0[11];
    hkMemoryAllocator* m_heap;
};

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    uint64_t f_pre0;
    const hkRefObj* m_nameReg;

    void* hknpBreakableConstraintData_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 40 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hknpBreakableConstraintData_scalar_deleting_dtor(flags);
}
}   // namespace ns_hknpBreakableConstraintData_scalar_deleting_dtor

// @f4 0x1418dea20  Havok/physics/constraint/data/hkpConstraintData.h:206
namespace ns_hkpConstraintData_isBuildJacobianCallbackRequired {
struct hkBool
{
    char m_bool;
    hkBool() : m_bool(0) {}
};

class hkpConstraintData
{
public:
    virtual hkBool isBuildJacobianCallbackRequired() const;
};

// src: PC_PDB_2019 0x1418dea20
hkBool hkpConstraintData::isBuildJacobianCallbackRequired() const
{
    hkBool result;
    result.m_bool = 0;
    return result;
}
}   // namespace ns_hkpConstraintData_isBuildJacobianCallbackRequired
