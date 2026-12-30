// Functions of Havok/physics/physics/classes/reflections/hknpWorldSnapshotReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpConstraint.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpConstraintCinfo.h"

// @f4 0x141e0a0e0  Havok/physics/physics/classes/reflections/hknpWorldSnapshotReflection.cpp:78
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpWorldSnapshot_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpWorldSnapshot(void* apThis)
{
	if (apThis)
		hknpWorldSnapshot_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141e0a100  Havok/physics/physics/classes/reflections/hknpWorldSnapshotReflection.cpp:84
namespace ns_cleanupLoadedObjecthknpWorldSnapshot {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpWorldSnapshot;

struct hknpWorldSnapshot
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpWorldSnapshot(hknpWorldSnapshot* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpWorldSnapshot

// @f4 0x141e0a110  Havok/physics/physics/classes/reflections/hknpWorldSnapshotReflection.cpp:88
namespace ns_getVtablehknpWorldSnapshot {
// src: PC_PDB_2019 0x141e0a110


class hknpBodyQualityLibrary;
class hknpCollisionFilter;
class hkStringPtr;
class hknpWorldSnapshot
{
public:
    hknpWorldSnapshot(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    hknpBody* m_unknown18;
    void* m_unknown20;
    hknpMotion* m_unknown28;
    void* m_unknown30;
    hknpConstraint* m_unknown38;
    hkBlockStreamAllocator* m_unknown40;
    hknpMaterialLibrary* m_unknown48;
    hknpMotionPropertiesLibrary* m_unknown50;
    hknpBodyQualityLibrary* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    hknpBroadPhaseConfig* m_unknownb0;
    hknpCollisionFilter* m_unknownb8;
    hknpShapeTagCodec* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    hknpBody* m_unknown110;
    void* m_unknown118;
    hkStringPtr* m_unknown120;
    void* m_unknown128;
    hknpMotion* m_unknown130;
    void* m_unknown138;
    hknpConstraintCinfo* m_unknown140;
    void* m_unknown148;
};

void* getVtablehknpWorldSnapshot()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hknpWorldSnapshot u(flag);
    return u.m_unknown00;
}
}   // namespace ns_getVtablehknpWorldSnapshot

// @f4 0x142b12eb0  Havok/physics/physics/classes/reflections/hknpWorldSnapshotReflection.cpp:68
extern unsigned char hknpWorldSnapshot_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpWorldSnapshotClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpWorldSnapshotClass()
{
    hkClass_ctor(hknpWorldSnapshotClass, "hknpWorldSnapshot", hkReferencedObjectClass_2, 336, 0, 0, 0, 0, hknpWorldSnapshot_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b12f20  Havok/physics/physics/classes/reflections/hknpWorldSnapshotReflection.cpp:110
namespace ns_init_hknpWorldSnapshotTypeInfo {
// Run-time type record of a serialisable class: names, load hooks, vtable and size.
struct TypeRecord {
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int flag);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    size_t size;
};

extern TypeRecord hknpWorldSnapshotTypeInfo;
const void* getVtablehknpWorldSnapshot();
void finishLoadedObjecthknpWorldSnapshot(void* object, int flag);
void cleanupLoadedObjecthknpWorldSnapshot(void* object);

// Registers the type record of hknpWorldSnapshot.
void init_hknpWorldSnapshotTypeInfo()
{
    const void* vtable = getVtablehknpWorldSnapshot();
    hknpWorldSnapshotTypeInfo.name = "hknpWorldSnapshot";
    hknpWorldSnapshotTypeInfo.scopedName = "!hknpWorldSnapshot";
    hknpWorldSnapshotTypeInfo.finishLoadedObject = finishLoadedObjecthknpWorldSnapshot;
    hknpWorldSnapshotTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpWorldSnapshot;
    hknpWorldSnapshotTypeInfo.vtable = vtable;
    hknpWorldSnapshotTypeInfo.size = 0x150;
}
}   // namespace ns_init_hknpWorldSnapshotTypeInfo
