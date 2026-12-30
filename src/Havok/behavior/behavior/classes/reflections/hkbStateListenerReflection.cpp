// Functions of Havok/behavior/behavior/classes/reflections/hkbStateListenerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <windows.h>
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419b6f70  Havok/behavior/behavior/classes/reflections/hkbStateListenerReflection.cpp:62
namespace ns_finishLoadedObjecthkbStateListener {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbStateListener_vftable;

void finishLoadedObjecthkbStateListener(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbStateListener_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbStateListener

// @f4 0x1419b6f90  Havok/behavior/behavior/classes/reflections/hkbStateListenerReflection.cpp:68
namespace ns_cleanupLoadedObjecthkbStateListener {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbStateListener;

struct hkbStateListener
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateListener(hkbStateListener* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbStateListener

// @f4 0x1419b6fa0  Havok/behavior/behavior/classes/reflections/hkbStateListenerReflection.cpp:72
extern unsigned char hkbStateListener_vftable[];

void* getVtablehkbStateListener()
{
    return hkbStateListener_vftable;
}

// @f4 0x1419b6fb0  Havok/behavior/behavior/statemachine/hkbStateListener.h:29
// src: PC_PDB_2019 0x1419b6fb0  static void* hkbStateListener::operator new(unsigned __int64, void* p)
void* hkbStateListener_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae5910  Havok/behavior/behavior/classes/reflections/hkbStateListenerReflection.cpp:52
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbStateListenerClass;
extern const hkClass hkReferencedObjectClass_2;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbStateListener"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbStateListener()
{
    hkClass_ctor(&hkbStateListenerClass, "hkbStateListener", &hkReferencedObjectClass_2, 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142ae5970  Havok/behavior/behavior/classes/reflections/hkbStateListenerReflection.cpp:94
namespace ns_init_hkbStateListenerTypeInfo {
extern const void* hkbStateListenerTypeInfo;
extern const void* hkbStateListenerTypeInfo_m_scopedName;
extern void (*hkbStateListenerTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbStateListenerTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbStateListenerTypeInfo_m_vtable;
extern unsigned __int64 hkbStateListenerTypeInfo_m_size;
extern char str_hkbStateListener[];
extern char str_hkbStateListener_2[];
void* getVtablehkbStateListener();
void finishLoadedObjecthkbStateListener();
void cleanupLoadedObjecthkbStateListener();

void init_hkbStateListenerTypeInfo()
{
	void* pResult = getVtablehkbStateListener();
	hkbStateListenerTypeInfo = str_hkbStateListener;
	hkbStateListenerTypeInfo_m_scopedName = str_hkbStateListener_2;
	hkbStateListenerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStateListener;
	hkbStateListenerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStateListener;
	hkbStateListenerTypeInfo_m_vtable = pResult;
	hkbStateListenerTypeInfo_m_size = 0x10;
}
}   // namespace ns_init_hkbStateListenerTypeInfo
