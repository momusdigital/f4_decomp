// Functions of Havok/physics/physics/classes/reflections/hknpBallGunReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e02ab0  Havok/physics/physics/classes/reflections/hknpBallGunReflection.cpp:166
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpBallGun_ctor(void* apThis);

void finishLoadedObjecthknpBallGun(void* apThis)
{
	if (apThis)
		hknpBallGun_ctor(apThis);
}

// @f4 0x141e02ad0  Havok/physics/physics/classes/reflections/hknpBallGunReflection.cpp:172
namespace ns_cleanupLoadedObjecthknpBallGun {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpBallGun;

struct hknpBallGun
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpBallGun(hknpBallGun* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBallGun

// @f4 0x141e02ae0  Havok/physics/physics/classes/reflections/hknpBallGunReflection.cpp:176
namespace ns_getVtablehknpBallGun {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x88];
};

void hknpBallGun_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpBallGun()
{
    Result u;
    hknpBallGun_ctor(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehknpBallGun

// @f4 0x142b0efa0  Havok/physics/physics/classes/reflections/hknpBallGunReflection.cpp:156
extern unsigned char hknpBallGun_Members[];
extern const char hknpBallGun_Default[];
extern unsigned char hknpBallGunClass[];
extern unsigned char hknpFirstPersonGunClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hknpBallGunClass()
{
    hkClass_ctor(hknpBallGunClass, "hknpBallGun", hknpFirstPersonGunClass, 144, 0, 0, 0, 0, hknpBallGun_Members, 11, hknpBallGun_Default, 0, 0, 0);
}

// @f4 0x142b0f010  Havok/physics/physics/classes/reflections/hknpBallGunReflection.cpp:198
namespace ns_init_hknpBallGunTypeInfo {
void finishLoadedObjecthknpBallGun(void* object);
void cleanupLoadedObjecthknpBallGun(void* object);
void* getVtablehknpBallGun();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hknpBallGunTypeInfo;

// Registers the Havok type info for hknpBallGun (src: STRING "hknpBallGun").
void init_hknpBallGunTypeInfo()
{
    void* classInfo = getVtablehknpBallGun();
    hknpBallGunTypeInfo.name = "hknpBallGun";
    hknpBallGunTypeInfo.scopedName = "!hknpBallGun";
    hknpBallGunTypeInfo.finishLoaded = finishLoadedObjecthknpBallGun;
    hknpBallGunTypeInfo.cleanupLoaded = cleanupLoadedObjecthknpBallGun;
    hknpBallGunTypeInfo.classInfo = classInfo;
    hknpBallGunTypeInfo.size = 0x90;
}
}   // namespace ns_init_hknpBallGunTypeInfo
