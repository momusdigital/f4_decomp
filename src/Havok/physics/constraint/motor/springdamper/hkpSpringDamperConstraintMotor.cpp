// Functions of Havok/physics/constraint/motor/springdamper/hkpSpringDamperConstraintMotor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ed3c80  Havok/physics/constraint/motor/springdamper/hkpSpringDamperConstraintMotor.cpp:33
extern "C" {
    extern unsigned long hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

struct Allocator {
    virtual void dummy() {}
    virtual void* allocate(unsigned long size) = 0;
};

struct ThreadMemory {
    unsigned char pad[0x58];
    Allocator* m_allocator;
};

class hkReferencedObject {
public:
    int m_refCount;
    virtual ~hkReferencedObject() {}
    hkReferencedObject() : m_refCount(0xffff0001) {}
    hkReferencedObject(const hkReferencedObject&) : m_refCount(0xffff0001) {}
};

class hkpConstraintMotor : public hkReferencedObject {
public:
    signed char m_type;
    virtual ~hkpConstraintMotor() {}
    hkpConstraintMotor() {}
    hkpConstraintMotor(const hkpConstraintMotor& o) : hkReferencedObject(o), m_type(o.m_type) {}
};

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    int m_minForce;
    int m_maxForce;
    virtual ~hkpLimitedForceConstraintMotor() {}
    hkpLimitedForceConstraintMotor() {}
    hkpLimitedForceConstraintMotor(const hkpLimitedForceConstraintMotor& o)
        : hkpConstraintMotor(o), m_minForce(o.m_minForce), m_maxForce(o.m_maxForce) {}
};

class hkpSpringDamperConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    int m_springConstant;
    int m_springDamping;
    virtual ~hkpSpringDamperConstraintMotor() {}
    hkpSpringDamperConstraintMotor() {}
    hkpSpringDamperConstraintMotor(const hkpSpringDamperConstraintMotor& o)
        : hkpLimitedForceConstraintMotor(o), m_springConstant(o.m_springConstant), m_springDamping(o.m_springDamping) {}

    static void* __cdecl operator new(size_t size)
    {
        ThreadMemory* tm = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        return tm->m_allocator->allocate((unsigned long)size);
    }
};

hkpConstraintMotor* hkpSpringDamperConstraintMotor_clone(const hkpSpringDamperConstraintMotor* self)
{
    return new hkpSpringDamperConstraintMotor(*self);
}

// @f4 0x141ed3d50  Havok/physics/constraint/motor/springdamper/hkpSpringDamperConstraintMotor.h:26
namespace ns_hkpSpringDamperConstraintMotor_operator_new {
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

void hkpSpringDamperConstraintMotor_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkpSpringDamperConstraintMotor_operator_new
