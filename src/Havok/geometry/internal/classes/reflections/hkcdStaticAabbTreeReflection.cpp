// Functions of Havok/geometry/internal/classes/reflections/hkcdStaticAabbTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "shared/hkTypeInfo.h"

// @f4 0x141dea140  Havok/geometry/internal/classes/reflections/hkcdStaticAabbTreeReflection.cpp:68
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdStaticAabbTree_ctor(void* apThis);

void finishLoadedObjecthkcdStaticAabbTree(void* apThis)
{
	if (apThis)
		hkcdStaticAabbTree_ctor(apThis);
}

// @f4 0x141dea160  Havok/geometry/internal/classes/reflections/hkcdStaticAabbTreeReflection.cpp:74
namespace ns_cleanupLoadedObjecthkcdStaticAabbTree {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkcdStaticAabbTree;

struct hkcdStaticAabbTree
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdStaticAabbTree(hkcdStaticAabbTree* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticAabbTree

// @f4 0x141dea170  Havok/geometry/internal/classes/reflections/hkcdStaticAabbTreeReflection.cpp:78
namespace ns_getVtablehkcdStaticAabbTree {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkcdStaticAabbTree {
public:
    hkcdStaticAabbTree(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // +0x00
    unsigned char m_treeState[0x18]; // +0x08
};

// src: PC_PDB_2019 0x141dea170
void* getVtablehkcdStaticAabbTree()
{
    hkcdStaticAabbTree u(hkFinishLoadedObjectFlag(0));
    return u.m_vtable;
}
}   // namespace ns_getVtablehkcdStaticAabbTree

// @f4 0x142b020a0  Havok/geometry/internal/classes/reflections/hkcdStaticAabbTreeReflection.cpp:58
extern const char hkcdStaticAabbTree_Members[];
extern unsigned char hkcdStaticAabbTreeClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkcdStaticAabbTreeClass()
{
    hkClass_ctor(hkcdStaticAabbTreeClass, "hkcdStaticAabbTree", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkcdStaticAabbTree_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b02110  Havok/geometry/internal/classes/reflections/hkcdStaticAabbTreeReflection.cpp:100
namespace ns_init_hkcdStaticAabbTreeTypeInfo {
typedef void (*hkFinishLoadedObjectFunction)(void* object, int finishing);
typedef void (*hkCleanupLoadedObjectFunction)(void* object);


extern hkTypeInfo hkcdStaticAabbTreeTypeInfo;

const void* getVtablehkcdStaticAabbTree();
void finishLoadedObjecthkcdStaticAabbTree(void* object, int finishing);
void cleanupLoadedObjecthkcdStaticAabbTree(void* object);

// Dynamic initializer: fills in the type info for hkcdStaticAabbTree.
void init_hkcdStaticAabbTreeTypeInfo()
{
    const void* vtable = getVtablehkcdStaticAabbTree();
    hkcdStaticAabbTreeTypeInfo.typeName = "hkcdStaticAabbTree";
    hkcdStaticAabbTreeTypeInfo.scopedName = "!hkcdStaticAabbTree";
    hkcdStaticAabbTreeTypeInfo.finishLoadedObject = finishLoadedObjecthkcdStaticAabbTree;
    hkcdStaticAabbTreeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkcdStaticAabbTree;
    hkcdStaticAabbTreeTypeInfo.vtable = vtable;
    hkcdStaticAabbTreeTypeInfo.size = 0x20;
}
}   // namespace ns_init_hkcdStaticAabbTreeTypeInfo
