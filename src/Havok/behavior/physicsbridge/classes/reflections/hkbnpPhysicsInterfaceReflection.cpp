// Functions of Havok/behavior/physicsbridge/classes/reflections/hkbnpPhysicsInterfaceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df35e0  Havok/behavior/physicsbridge/classes/reflections/hkbnpPhysicsInterfaceReflection.cpp:87
namespace ns_finishLoadedObjecthkbnpPhysicsInterface {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbnpPhysicsInterface_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbnpPhysicsInterface(void* p)
{
	if (p)
		hkbnpPhysicsInterface_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkbnpPhysicsInterface

// @f4 0x141df3600  Havok/behavior/physicsbridge/classes/reflections/hkbnpPhysicsInterfaceReflection.cpp:93
namespace ns_cleanupLoadedObjecthkbnpPhysicsInterface {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbnpPhysicsInterface;

struct hkbnpPhysicsInterface
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbnpPhysicsInterface(hkbnpPhysicsInterface* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbnpPhysicsInterface

// @f4 0x141df3610  Havok/behavior/physicsbridge/classes/reflections/hkbnpPhysicsInterfaceReflection.cpp:97
namespace ns_getVtablehkbnpPhysicsInterface {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void hkbnpPhysicsInterface_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkbnpPhysicsInterface()
{
    Result u;
    hkbnpPhysicsInterface_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return u.value;
}
}   // namespace ns_getVtablehkbnpPhysicsInterface

// @f4 0x142b097d0  Havok/behavior/physicsbridge/classes/reflections/hkbnpPhysicsInterfaceReflection.cpp:77
extern unsigned char hkbnpPhysicsInterface_Members[];
extern unsigned char hkbPhysicsInterfaceClass[];
extern unsigned char hkbnpPhysicsInterfaceClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbnpPhysicsInterfaceClass()
{
    hkClass_ctor(hkbnpPhysicsInterfaceClass, "hkbnpPhysicsInterface", hkbPhysicsInterfaceClass, 160, 0, 0, 0, 0, hkbnpPhysicsInterface_Members, 11, 0, 0, 0, 0);
}

// @f4 0x142b09840  Havok/behavior/physicsbridge/classes/reflections/hkbnpPhysicsInterfaceReflection.cpp:119
namespace ns_init_hkbnpPhysicsInterfaceTypeInfo {
extern const char str_hkbnpPhysicsInterface[];  // "hkbnpPhysicsInterface"
extern const char str_hkbnpPhysicsInterface_2[];  // "!hkbnpPhysicsInterface"
extern unsigned __int64 hkbnpPhysicsInterfaceTypeInfo;
extern unsigned __int64 hkbnpPhysicsInterfaceTypeInfo_m_scopedName;
extern unsigned __int64 hkbnpPhysicsInterfaceTypeInfo_m_finishLoadedObjectFunction;
extern unsigned __int64 hkbnpPhysicsInterfaceTypeInfo_m_cleanupLoadedObjectFunction;
extern unsigned __int64 hkbnpPhysicsInterfaceTypeInfo_m_vtable;
extern unsigned __int64 hkbnpPhysicsInterfaceTypeInfo_m_size;

void* getVtablehkbnpPhysicsInterface(void);
void finishLoadedObjecthkbnpPhysicsInterface(void);
void cleanupLoadedObjecthkbnpPhysicsInterface(void);

// dynamic initializer for 'hkbnpPhysicsInterfaceTypeInfo'  // src: PDB 1.10.155
void* init_hkbnpPhysicsInterfaceTypeInfo()
{
    void* vtable = getVtablehkbnpPhysicsInterface();
    hkbnpPhysicsInterfaceTypeInfo_m_size = 0xa0;
    hkbnpPhysicsInterfaceTypeInfo = (unsigned __int64)str_hkbnpPhysicsInterface;
    hkbnpPhysicsInterfaceTypeInfo_m_vtable = (unsigned __int64)vtable;
    hkbnpPhysicsInterfaceTypeInfo_m_scopedName = (unsigned __int64)str_hkbnpPhysicsInterface_2;
    hkbnpPhysicsInterfaceTypeInfo_m_finishLoadedObjectFunction = (unsigned __int64)finishLoadedObjecthkbnpPhysicsInterface;
    hkbnpPhysicsInterfaceTypeInfo_m_cleanupLoadedObjectFunction = (unsigned __int64)cleanupLoadedObjecthkbnpPhysicsInterface;
    return vtable;
}
}   // namespace ns_init_hkbnpPhysicsInterfaceTypeInfo
