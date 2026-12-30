// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea1c0  Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection.cpp:98
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdSimdTreeNode() {
}

// @f4 0x141dea1d0  Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection.cpp:104
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdSimdTreeNode() {
}

// @f4 0x141dea1e0  Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection.cpp:152
void hkcdSimdTree_ctor(void* object);

void finishLoadedObjecthkcdSimdTree(void* object)
{
    if (object != 0)
        hkcdSimdTree_ctor(object);
}

// @f4 0x141dea200  Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection.cpp:158
namespace ns_cleanupLoadedObjecthkcdSimdTree {
struct hkcdSimdTree;

struct hkcdSimdTree
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdSimdTree(hkcdSimdTree* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdSimdTree

// @f4 0x141dea210  Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection.cpp:162
namespace ns_getVtablehkcdSimdTree {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkcdSimdTree {
public:
    hkcdSimdTree(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // +0x00
    unsigned char m_treeState[0x18]; // +0x08
};

// src: PC_PDB_2019 0x141dea210
void* getVtablehkcdSimdTree()
{
    hkcdSimdTree u(hkFinishLoadedObjectFlag(0));
    return u.m_vtable;
}
}   // namespace ns_getVtablehkcdSimdTree

// @f4 0x142b02170  Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection.cpp:142
extern unsigned char hkcdSimdTreeClass_Members[];
extern unsigned char hkcdSimdTreeClass[];
extern unsigned char hkBaseObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkcdSimdTreeClass()
{
    hkClass_ctor(hkcdSimdTreeClass, "hkcdSimdTree", hkBaseObjectClass_2, 24, 0, 0, 0, 0, hkcdSimdTreeClass_Members, 1, 0, 0, 0, 1);
}

// @f4 0x142b021e0  Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection.cpp:88
extern unsigned char hkcdSimdTreeNodeEnums[];
extern unsigned char hkcdSimdTree_NodeClass_Members[];
extern unsigned char hkcdSimdTreeNodeClass[];
extern unsigned char hkcdFourAabbClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdSimdTreeNodeClass()
{
    hkClass_ctor(hkcdSimdTreeNodeClass, "hkcdSimdTreeNode", hkcdFourAabbClass, 112, 0, 0, hkcdSimdTreeNodeEnums, 1, hkcdSimdTree_NodeClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b02250  Havok/geometry/internal/classes/reflections/InternalhkcdSimdTreeReflection.cpp:184
extern const char* hkcdSimdTreeTypeInfo;
extern const char* hkcdSimdTreeTypeInfo_m_scopedName;
extern void* hkcdSimdTreeTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdSimdTreeTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdSimdTreeTypeInfo_m_vtable;
extern unsigned __int64 hkcdSimdTreeTypeInfo_m_size;
void* getVtablehkcdSimdTree();
void finishLoadedObjecthkcdSimdTree(void* apObject);
void cleanupLoadedObjecthkcdSimdTree(void* apObject);

void init_hkcdSimdTreeTypeInfo()
{
	void* pType = getVtablehkcdSimdTree();
	hkcdSimdTreeTypeInfo = "hkcdSimdTree";
	hkcdSimdTreeTypeInfo_m_scopedName = "!hkcdSimdTree";
	hkcdSimdTreeTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdSimdTree;
	hkcdSimdTreeTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdSimdTree;
	hkcdSimdTreeTypeInfo_m_vtable = pType;
	hkcdSimdTreeTypeInfo_m_size = 0x18;
}
