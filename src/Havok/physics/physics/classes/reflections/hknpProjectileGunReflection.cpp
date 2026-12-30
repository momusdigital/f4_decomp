// Functions of Havok/physics/physics/classes/reflections/hknpProjectileGunReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03240  Havok/physics/physics/classes/reflections/hknpProjectileGunReflection.cpp:117
namespace ns_finishLoadedObjecthknpProjectileGun {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpProjectileGun_ctor(void* apThis);

void finishLoadedObjecthknpProjectileGun(void* p)
{
	if (p)
		hknpProjectileGun_ctor(p);
}
}   // namespace ns_finishLoadedObjecthknpProjectileGun

// @f4 0x141e03260  Havok/physics/physics/classes/reflections/hknpProjectileGunReflection.cpp:123
namespace ns_cleanupLoadedObjecthknpProjectileGun {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpProjectileGun;

struct hknpProjectileGun
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpProjectileGun(hknpProjectileGun* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpProjectileGun

// @f4 0x141e03270  Havok/physics/physics/classes/reflections/hknpProjectileGunReflection.cpp:127
namespace ns_getVtablehknpProjectileGun {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void hknpProjectileGun_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpProjectileGun()
{
    Result u;
    hknpProjectileGun_ctor(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehknpProjectileGun

// @f4 0x142b0f360  Havok/physics/physics/classes/reflections/hknpProjectileGunReflection.cpp:107
extern unsigned char hknpProjectileGunClass_Members[];
extern unsigned char hknpProjectileGun_Default[];
extern unsigned char hknpFirstPersonGunClass[];
extern unsigned char hknpProjectileGunClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hknpProjectileGunClass()
{
    hkClass_ctor(hknpProjectileGunClass, "hknpProjectileGun", hknpFirstPersonGunClass, 104, 0, 0, 0, 0, hknpProjectileGunClass_Members, 5, hknpProjectileGun_Default, 0, 0, 0);
}

// @f4 0x142b0f3d0  Havok/physics/physics/classes/reflections/hknpProjectileGunReflection.cpp:149
namespace ns_init_hknpProjectileGunTypeInfo {
extern "C" void* getVtablehknpProjectileGun();
extern "C" unsigned char finishLoadedObjecthknpProjectileGun[];
extern "C" unsigned char cleanupLoadedObjecthknpProjectileGun[];
extern "C" void* hknpProjectileGunTypeInfo;
extern "C" void* hknpProjectileGunTypeInfo_m_scopedName;
extern "C" void* hknpProjectileGunTypeInfo_m_finishLoadedObjectFunction;
extern "C" void* hknpProjectileGunTypeInfo_m_cleanupLoadedObjectFunction;
extern "C" void* hknpProjectileGunTypeInfo_m_vtable;
extern "C" size_t hknpProjectileGunTypeInfo_m_size;

// Registers the hknpProjectileGun Havok class.  src: string "hknpProjectileGun"
void* RegisterProjectileGun()
{
    void* pClass = getVtablehknpProjectileGun();
    hknpProjectileGunTypeInfo_m_size = 0x68;
    hknpProjectileGunTypeInfo = (void*)"hknpProjectileGun";
    hknpProjectileGunTypeInfo_m_vtable = pClass;
    hknpProjectileGunTypeInfo_m_scopedName = (void*)"!hknpProjectileGun";
    hknpProjectileGunTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpProjectileGun;
    hknpProjectileGunTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpProjectileGun;
    return pClass;
}
}   // namespace ns_init_hknpProjectileGunTypeInfo
