// Functions of Havok/geometry/internal/classes/reflections/hkcdDynamicAabbTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea0d0  Havok/geometry/internal/classes/reflections/hkcdDynamicAabbTreeReflection.cpp:68
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdDynamicAabbTree_ctor(void* apThis);

void finishLoadedObjecthkcdDynamicAabbTree(void* apThis)
{
	if (apThis)
		hkcdDynamicAabbTree_ctor(apThis);
}

// @f4 0x141dea0f0  Havok/geometry/internal/classes/reflections/hkcdDynamicAabbTreeReflection.cpp:74
namespace ns_cleanupLoadedObjecthkcdDynamicAabbTree {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkcdDynamicAabbTree;

struct hkcdDynamicAabbTree
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdDynamicAabbTree(hkcdDynamicAabbTree* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdDynamicAabbTree

// @f4 0x141dea100  Havok/geometry/internal/classes/reflections/hkcdDynamicAabbTreeReflection.cpp:78
namespace ns_getVtablehkcdDynamicAabbTree {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkcdDynamicAabbTree {
public:
    hkcdDynamicAabbTree(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // +0x00
    unsigned char m_treeState[0x18]; // +0x08
};

// src: PC_PDB_2019 0x141dea100
void* getVtablehkcdDynamicAabbTree()
{
    hkcdDynamicAabbTree u(hkFinishLoadedObjectFlag(0));
    return u.m_vtable;
}
}   // namespace ns_getVtablehkcdDynamicAabbTree

// @f4 0x142b01fd0  Havok/geometry/internal/classes/reflections/hkcdDynamicAabbTreeReflection.cpp:58
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hkcdDynamicAabbTreeClass;
extern hkClass hkReferencedObjectClass_2;
extern hkClassMember hkcdDynamicAabbTree_Members;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkcdDynamicAabbTree (2 members, 0x20 bytes).
void init_hkcdDynamicAabbTreeClass()
{
    hkClass_ctor(&hkcdDynamicAabbTreeClass, "hkcdDynamicAabbTree", &hkReferencedObjectClass_2, 0x20, 0, 0, 0, 0, &hkcdDynamicAabbTree_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b02040  Havok/geometry/internal/classes/reflections/hkcdDynamicAabbTreeReflection.cpp:100
extern const char* hkcdDynamicAabbTreeTypeInfo;
extern const char* hkcdDynamicAabbTreeTypeInfo_m_scopedName;
extern void* hkcdDynamicAabbTreeTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdDynamicAabbTreeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdDynamicAabbTreeTypeInfo_m_vtable;
extern unsigned __int64 hkcdDynamicAabbTreeTypeInfo_m_size;
void* getVtablehkcdDynamicAabbTree();
void finishLoadedObjecthkcdDynamicAabbTree(void* apObject);
void cleanupLoadedObjecthkcdDynamicAabbTree(void* apObject);

void init_hkcdDynamicAabbTreeTypeInfo()
{
	void* pType = getVtablehkcdDynamicAabbTree();
	hkcdDynamicAabbTreeTypeInfo = "hkcdDynamicAabbTree";
	hkcdDynamicAabbTreeTypeInfo_m_scopedName = "!hkcdDynamicAabbTree";
	hkcdDynamicAabbTreeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdDynamicAabbTree;
	hkcdDynamicAabbTreeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdDynamicAabbTree;
	hkcdDynamicAabbTreeTypeInfo_m_vtable = pType;
	hkcdDynamicAabbTreeTypeInfo_m_size = 0x20;
}
