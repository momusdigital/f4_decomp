// Functions of Havok/physics/physics/classes/reflections/hknpLinearSurfaceVelocityReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e063b0  Havok/physics/physics/classes/reflections/hknpLinearSurfaceVelocityReflection.cpp:81
namespace ns_hknpLinearSurfaceVelocity_staticClass {
extern unsigned char hknpLinearSurfaceVelocityClass[];

void* hknpLinearSurfaceVelocity_staticClass()
{
    return hknpLinearSurfaceVelocityClass;
}
}   // namespace ns_hknpLinearSurfaceVelocity_staticClass

// @f4 0x141e063c0  Havok/physics/physics/classes/reflections/hknpLinearSurfaceVelocityReflection.cpp:88
extern uint8_t hknpLinearSurfaceVelocity_vftable;

void finishLoadedObjecthknpLinearSurfaceVelocity(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpLinearSurfaceVelocity_vftable;
    }
}

// @f4 0x141e063e0  Havok/physics/physics/classes/reflections/hknpLinearSurfaceVelocityReflection.cpp:94
namespace ns_cleanupLoadedObjecthknpLinearSurfaceVelocity {
struct hknpLinearSurfaceVelocity;

struct hknpLinearSurfaceVelocity
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpLinearSurfaceVelocity(hknpLinearSurfaceVelocity* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpLinearSurfaceVelocity

// @f4 0x141e063f0  Havok/physics/physics/classes/reflections/hknpLinearSurfaceVelocityReflection.cpp:98
namespace ns_getVtablehknpLinearSurfaceVelocity {
extern unsigned char hknpLinearSurfaceVelocity_vftable[];

void* getVtablehknpLinearSurfaceVelocity()
{
    return hknpLinearSurfaceVelocity_vftable;
}
}   // namespace ns_getVtablehknpLinearSurfaceVelocity

// @f4 0x141e06400  Havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknpLinearSurfaceVelocity.h:39
namespace ns_hknpLinearSurfaceVelocity_ctor_hkFinishLoadedObjectFlag {
struct hknpLinearSurfaceVelocity;

struct hknpLinearSurfaceVelocity
{
    void* m0; // +0x0
};

extern unsigned char hknpLinearSurfaceVelocity_vftable[];

hknpLinearSurfaceVelocity* hknpLinearSurfaceVelocity_ctor(hknpLinearSurfaceVelocity* apArg1)
{
    apArg1->m0 = hknpLinearSurfaceVelocity_vftable;
    return apArg1;
}
}   // namespace ns_hknpLinearSurfaceVelocity_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e06410  Havok/physics/physics/dynamics/modifier/surfacevelocity/linearsurfacevelocity/hknpLinearSurfaceVelocity.h:29
// src: PC_PDB_2019 0x141e06410
class hknpLinearSurfaceVelocity {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpLinearSurfaceVelocity::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b10ed0  Havok/physics/physics/classes/reflections/hknpLinearSurfaceVelocityReflection.cpp:78
extern unsigned char hknpLinearSurfaceVelocityEnums[];
extern unsigned char hknpLinearSurfaceVelocityClass_Members[];
extern unsigned char hknpSurfaceVelocityClass[];
extern unsigned char hknpLinearSurfaceVelocityClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpLinearSurfaceVelocityClass()
{
    hkClass_ctor(hknpLinearSurfaceVelocityClass, "hknpLinearSurfaceVelocity", hknpSurfaceVelocityClass, 64, 0, 0, hknpLinearSurfaceVelocityEnums, 1, hknpLinearSurfaceVelocityClass_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b10f40  Havok/physics/physics/classes/reflections/hknpLinearSurfaceVelocityReflection.cpp:57
extern uint64_t hknpSurfaceVelocitySpaceEnum;
extern uint64_t hknpLinearSurfaceVelocityClass_Members_0_m_enum;
extern uint64_t hknpLinearSurfaceVelocityProjectMethodEnum;
extern uint64_t hknpLinearSurfaceVelocityClass_Members_1_m_enum;

// src: REASONED; Copies two static values in order.
void init_hknpLinearSurfaceVelocityClass_Members() {
    hknpLinearSurfaceVelocityClass_Members_0_m_enum = hknpSurfaceVelocitySpaceEnum;
    hknpLinearSurfaceVelocityClass_Members_1_m_enum = hknpLinearSurfaceVelocityProjectMethodEnum;
}

// @f4 0x142b10f60  Havok/physics/physics/classes/reflections/hknpLinearSurfaceVelocityReflection.cpp:120
namespace ns_init_hknpLinearSurfaceVelocityTypeInfo {
void finishLoadedObjecthknpLinearSurfaceVelocity(void* object);
void cleanupLoadedObjecthknpLinearSurfaceVelocity(void* object);
void* getVtablehknpLinearSurfaceVelocity();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hknpLinearSurfaceVelocityTypeInfo;

// Registers the Havok type info for hknpLinearSurfaceVelocity (src: STRING "hknpLinearSurfaceVelocity").
void init_hknpLinearSurfaceVelocityTypeInfo()
{
    void* classInfo = getVtablehknpLinearSurfaceVelocity();
    hknpLinearSurfaceVelocityTypeInfo.name = "hknpLinearSurfaceVelocity";
    hknpLinearSurfaceVelocityTypeInfo.scopedName = "!hknpLinearSurfaceVelocity";
    hknpLinearSurfaceVelocityTypeInfo.finishLoaded = finishLoadedObjecthknpLinearSurfaceVelocity;
    hknpLinearSurfaceVelocityTypeInfo.cleanupLoaded = cleanupLoadedObjecthknpLinearSurfaceVelocity;
    hknpLinearSurfaceVelocityTypeInfo.classInfo = classInfo;
    hknpLinearSurfaceVelocityTypeInfo.size = 0x40;
}
}   // namespace ns_init_hknpLinearSurfaceVelocityTypeInfo
