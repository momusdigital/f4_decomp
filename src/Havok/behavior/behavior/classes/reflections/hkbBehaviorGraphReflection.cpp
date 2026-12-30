// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba960  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphReflection.cpp:132
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbBehaviorGraph(void* apThis)
{
	if (apThis)
		hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x1418ba980  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphReflection.cpp:138
namespace ns_cleanupLoadedObjecthkbBehaviorGraph {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbBehaviorGraph;

struct hkbBehaviorGraph
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorGraph(hkbBehaviorGraph* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBehaviorGraph

// @f4 0x1418ba990  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphReflection.cpp:142
void hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbBehaviorGraph()
{
    char object[0x1b0];
    hkbBehaviorGraph_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}

// @f4 0x142ae24e0  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphReflection.cpp:73
extern uint64_t hkbBehaviorGraphVariableModeEnum;
extern uint64_t hkbBehaviorGraph_Members_0_m_enum;

void init_hkbBehaviorGraph_Members()
{
    hkbBehaviorGraph_Members_0_m_enum = hkbBehaviorGraphVariableModeEnum;
}

// @f4 0x142ae24f0  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphReflection.cpp:122
// init_hkbBehaviorGraphClass: static initialiser for the reflection class record of hkbBehaviorGraph
// (object size 0x1b0, one enum, 0x22 members, version 1).

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern hkClassRecord hkbBehaviorGraphClass;
extern hkClassRecord hkbGeneratorClass;
extern unsigned char hkbBehaviorGraphEnums[];
extern unsigned char hkbBehaviorGraph_Members[];

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hkbBehaviorGraphClass()
{
    hkClass_ctor(&hkbBehaviorGraphClass, "hkbBehaviorGraph", &hkbGeneratorClass, 0x1b0, 0, 0, hkbBehaviorGraphEnums, 1,
                  hkbBehaviorGraph_Members, 0x22, 0, 0, 0, 1);
}

// @f4 0x142ae2570  Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphReflection.cpp:164
namespace ns_init_hkbBehaviorGraphTypeInfo {
void finishLoadedObjecthkbBehaviorGraph(void* object);
void cleanupLoadedObjecthkbBehaviorGraph(void* object);
void* getVtablehkbBehaviorGraph();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbBehaviorGraphTypeInfo;

// Registers the Havok type info for hkbBehaviorGraph.
void init_hkbBehaviorGraphTypeInfo()
{
    void* classInfo = getVtablehkbBehaviorGraph();
    hkbBehaviorGraphTypeInfo.name = "hkbBehaviorGraph";
    hkbBehaviorGraphTypeInfo.scopedName = "!hkbBehaviorGraph";
    hkbBehaviorGraphTypeInfo.finishLoaded = finishLoadedObjecthkbBehaviorGraph;
    hkbBehaviorGraphTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbBehaviorGraph;
    hkbBehaviorGraphTypeInfo.classInfo = classInfo;
    hkbBehaviorGraphTypeInfo.size = 0x1b0;
}
}   // namespace ns_init_hkbBehaviorGraphTypeInfo
