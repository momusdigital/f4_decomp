// Functions of Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141f92890  Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter.cpp:18
namespace ns_hknpDisableCollisionFilter_ctor {
struct hknpDisableCollisionFilter;

struct hknpDisableCollisionFilter
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m_type; // +0x10
};

extern unsigned char hknpDisableCollisionFilter_vftable[];

hknpDisableCollisionFilter* hknpDisableCollisionFilter_ctor(hknpDisableCollisionFilter* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_type = 0;
    apArg1->m0 = hknpDisableCollisionFilter_vftable;
    return apArg1;
}
}   // namespace ns_hknpDisableCollisionFilter_ctor

// @f4 0x141f928b0  Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter.cpp:30
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpDisableCollisionFilter_filterBodyPairs();
};

int BGSActionData::hknpDisableCollisionFilter_filterBodyPairs() {
    return 0;
}

// @f4 0x141f928c0  Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter.cpp:39
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_uchar()
{
    return false;
}

// @f4 0x141f928d0  Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter.cpp:49
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_hknpBodyId()
{
    return false;
}

// @f4 0x141f928e0  Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter.cpp:59
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_hknpQueryFilterData()
{
    return false;
}

// @f4 0x141f928f0  Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter.cpp:70
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_bool()
{
    return false;
}

// @f4 0x141f92900  Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter.cpp:23
namespace ns_hknpDisableCollisionFilter_getInstancePtr {
class hknpDisableCollisionFilter;
extern unsigned char hknpDisableCollisionFilter_g_instance[];

void* hknpDisableCollisionFilter_getInstancePtr()
{
    return hknpDisableCollisionFilter_g_instance;
}
}   // namespace ns_hknpDisableCollisionFilter_getInstancePtr

// @f4 0x142b14e50  Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter.cpp:13
struct GlobalObject;
extern GlobalObject hknpDisableCollisionFilter_g_instance;
void hknpDisableCollisionFilter_ctor(GlobalObject* object);
void atexit_hknpDisableCollisionFilter_g_instance();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_hknpDisableCollisionFilter_g_instance()
{
    hknpDisableCollisionFilter_ctor(&hknpDisableCollisionFilter_g_instance);
    return atexit_atonexit(atexit_hknpDisableCollisionFilter_g_instance);
}

// @f4 0x142c00ab0
namespace ns_atexit_hknpDisableCollisionFilter_g_instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* hknpDisableCollisionFilter_g_instance;

void atexit_hknpDisableCollisionFilter_g_instance()
{
    hknpDisableCollisionFilter_g_instance = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_hknpDisableCollisionFilter_g_instance
