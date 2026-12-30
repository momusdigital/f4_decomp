// Functions of bspathfinding/BSPathingSearchAreaRestrictions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

// @f4 0x14256bc60  bspathfinding/BSPathingSearchAreaRestrictions.cpp:24
struct BSPathingSearchAreaRestrictions {
    float Center_x;
    float Center_y;
    float Center_z;
    float fRadius;
};

struct Vtbl {
    void* unk00;
    void (__fastcall* fn08)(void* self, float value);
};

extern "C" void BSPathingSearchAreaRestrictions_Write(const BSPathingSearchAreaRestrictions* self, void* arStream)
{
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(arStream);
    vtbl->fn08(arStream, self->Center_x);
    vtbl = *reinterpret_cast<Vtbl**>(arStream);
    vtbl->fn08(arStream, self->Center_y);
    vtbl = *reinterpret_cast<Vtbl**>(arStream);
    vtbl->fn08(arStream, self->Center_z);
    vtbl = *reinterpret_cast<Vtbl**>(arStream);
    vtbl->fn08(arStream, self->fRadius);
}

// @f4 0x14256bcc0  bspathfinding/BSPathingSearchAreaRestrictions.cpp:33
class BSPathingStreamRead {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_26 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t BSPathingSearchAreaRestrictions_Read(uint64_t self, uint64_t arStream)
{
    reinterpret_cast<BSPathingStreamRead*>(arStream)->Invoke(self);
    reinterpret_cast<DispatchInterface_26*>(arStream)->Invoke(self + 0x4);
    reinterpret_cast<DispatchInterface_33*>(arStream)->Invoke(self + 0x8);
    return reinterpret_cast<DispatchInterface_4a*>(arStream)->Invoke(self + 0xc);
}
