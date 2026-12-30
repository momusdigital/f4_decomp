// Functions of Havok/physics/constraint/motor/callback/hkpCallbackConstraintMotor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <windows.h>
#include "types/hkpConstraintMotor.h"
#include "types/hkpLimitedForceConstraintMotor.h"

// @f4 0x141f6fb90  Havok/physics/constraint/motor/callback/hkpCallbackConstraintMotor.cpp:23
namespace ns_hkpCallbackConstraintMotor_clone {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


class hkpCallbackConstraintMotor : public hkpLimitedForceConstraintMotor {
public:
    virtual ~hkpCallbackConstraintMotor() {}
    virtual hkpConstraintMotor* clone() const;
    void (*m_callbackFunc)();   // 20
    uint32_t m_callbackType;    // 28
    uint64_t m_userData0;       // 30
    uint64_t m_userData1;       // 38
    uint64_t m_userData2;       // 40
};

// src: PC_PDB_2019 0x141f6fb90
hkpConstraintMotor* hkpCallbackConstraintMotor::clone() const {
    hkpCallbackConstraintMotor* m = new hkpCallbackConstraintMotor(*this);
    return m;
}
}   // namespace ns_hkpCallbackConstraintMotor_clone

// @f4 0x141f6fcb0  Havok/physics/constraint/motor/callback/hkpCallbackConstraintMotor.h:36
namespace ns_hkpCallbackConstraintMotor_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkpCallbackConstraintMotor_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkpCallbackConstraintMotor_operator_new
