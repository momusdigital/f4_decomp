// Functions of Havok/physics/physics/dynamics/body/hknpBodyManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSFixedString.h"
#include <cstdint>
#include "shared/Alloc.h"
#include "hknpCollisionTypes.h"
#include "hkAabb16.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "shared/hkSignal.h"
#include "shared/hkSlot.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpDeactivationState.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpSimulation.h"
#include "hknpSolverInfo.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/Vector4.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"
#include "types/hkCriticalSection.h"

// @f4 0x1416e36f0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:650
namespace ns_hknpBodyManager_PropertyBuffer_construct {
extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int) throw();
void hkString_memCpy(void*, void*, int);
void hkString_memSet(void*, int, int);

void Help_1(int* rdx, int ebp, int a2)
{
    *(3 + rdx) = ebp | 0x80000000;
    rdx[4] = a2;
}

void* hknpBodyManager_PropertyBuffer_construct(int propertySize, int capacity, void* source)
{
    int ebp = (capacity + 0x1f) >> 5;
    int r13d = ebp * 4;
    int eax = r13d + 0x28;
    int edi = 0x10;
    {
        int t = eax & 0x8000000f;
        if (t < 0) { t = (t - 1) | 0xfffffff0; t++; }
        edi = (edi - t) & 0x8000000f;
        if (edi < 0) { edi = (edi - 0x1) | 0xfffffff0; edi++; }
    }
    int ebx = r13d + 0x28 + propertySize * capacity + edi;
    void* rax = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* rcx = *(void**)((uint8_t*)rax + 0x58);
    void* rsi = ((void*(*)(void*, int))(*(void***)rcx)[1])(rcx, ebx);
    hkString_memSet(rsi, 0, ebx);

    *(int*)rsi = ebx;

    *((int*)rsi + 1) = propertySize;
    int* rdx = (int*)((uint8_t*)rsi + 8);
    if (rdx != 0)
    {
        *(2 + rdx) = ebp;
        *(void**)rdx = (bool*)rsi + 0x28;
        Help_1(rdx, ebp, capacity);
    }
    *(void**)((uint8_t*)rsi + 0x20) = (uint8_t*)rsi + (int64_t)edi + (int64_t)r13d + 0x28;
    if (source != 0)
    {
        uint32_t* pu6 = *(unsigned int**)((uint8_t*)source + 8);
        int count = (int)*(uint32_t*)((uint8_t*)source + 0x10);
        if (rdx[2] < count) count = rdx[2];
        {
          int* srcPtr = (int*)pu6;
          int* destPtr = *(int**)rdx;
          for (int i = 0; i < count; i++)
          {
              *destPtr = *srcPtr;
              destPtr++;
              srcPtr++;
          }
        }
        int i10 = *(int*)((uint8_t*)source + 0x18);
        if (*((int*)rsi + 6) < i10) i10 = *((uint32_t*)rsi + 6);
        hkString_memCpy(*(void**)((uint8_t*)rsi + 0x20), *(void**)((uint8_t*)source + 0x20), i10 * propertySize);
    }
    return rsi;
}
}   // namespace ns_hknpBodyManager_PropertyBuffer_construct

// @f4 0x1416e3840  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:681
namespace ns_hknpBodyManager_PropertyBuffer_destruct {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree(void* block, unsigned int size);
};

struct ThreadContext {
    char unk00[0x58];
    hkMemoryAllocator* allocator;  // 58
};

// src: reasoned; a block that starts with its own size
struct PropertyBuffer {
    unsigned int size;  // 00
};

// src: Windows import (TlsGetValue); returns the block (with its recorded size) to this thread allocator (slot 2). Name unknown.
void hknpBodyManager_PropertyBuffer_destruct(PropertyBuffer* buffer)
{
    unsigned int size = buffer->size;
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->allocator->blockFree(buffer, size);
}
}   // namespace ns_hknpBodyManager_PropertyBuffer_destruct

// @f4 0x1416e4280  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:272
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBodyManager_allocateBody_hknpBodyId {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Trimmed layout header for hknpBodyManager::allocateBody (0x1416e4280); layouts per PDB facts. Unit built /fp:fast without /EHsc.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
class hknpWorld;
class hknpMotionManager;
struct hknpBodyIdBaseDiscriminant; struct hknpBodyIdBaseDiscriminant {}; class hknpBodyManager
{
public:
    hkResult allocateBody(hknpBodyId bodyId);
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    unsigned char m_pad28[0x30];
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    unsigned char m_pad64[4];
    unsigned char m_pad68[0x10];
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    unsigned char m_pad88[0x40];
};
hkResult hknpBodyManager::allocateBody(hknpBodyId bodyId)
{
    if (!bodyId.isValid() || bodyId.value() >= (unsigned)m_bodies.getSize() || (m_bodies[bodyId.value()].m_flags.get() & 3))
        return HK_FAILURE;
    hknpBodyId* prev = &m_firstFreeBodyId;
    hknpBodyId cur = *prev;
    while (cur.isValid() && cur != bodyId) {
        prev = (hknpBodyId*)&m_bodies[cur.value()];
        cur = *prev;
    }
    if (!cur.isValid())
        return HK_FAILURE;
    hknpBodyId next = *(hknpBodyId*)&m_bodies[bodyId.value()];
    *prev = next;
    m_peakBodyIndex = hkMath::max2(m_peakBodyIndex, bodyId.value());
    m_numAllocatedBodies++;
    m_bodyIdToCellIndexMap[bodyId.value()] = 0xff;
    return HK_SUCCESS;
}
}   // namespace ns_hknpBodyManager_allocateBody_hknpBodyId
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e4330  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:306
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBodyManager_initializeStaticBody {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?initializeStaticBody@hknpBodyManager@@QEAAXPEIAVhknpBody@@UhknpBodyId@@AEBUhknpBodyCinfo@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Body/hknpBodyManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpShapeCastQuery;
class hknpShapeManager;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	void initializeStaticBody(hknpBody * __restrict body, hknpBodyId bodyId, hknpBodyCinfo const & cInfo);
	void setBodyName(hknpBodyId bodyId, char const * name);
	void clearAllPropertiesFromBody(hknpBodyId bodyId);
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
struct hknpMotionIdBaseDiscriminant
{
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	void initialize(hknpBodyId id, hknpBodyCinfo const & cInfo);
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
void hknpBodyManager::initializeStaticBody(hknpBody * __restrict body, hknpBodyId bodyId, hknpBodyCinfo const & cInfo)
{
    body->initialize(bodyId, cInfo);
    body->m_qualityId = (cInfo.m_qualityId != hknpBodyQualityId(0xff)) ? cInfo.m_qualityId : hknpBodyQualityId(0);
    body->m_motionId = hknpMotionId(0);
    body->m_flags.orWith(1);
    setBodyName(bodyId, cInfo.m_name.cString());
    clearAllPropertiesFromBody(bodyId);
}
}   // namespace ns_hknpBodyManager_initializeStaticBody
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e43c0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:317
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBodyManager_initializeDynamicBody {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?initializeDynamicBody@hknpBodyManager@@QEAAXPEIAVhknpBody@@UhknpBodyId@@AEBUhknpBodyCinfo@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Body/hknpBodyManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> class hknpGrid;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class LinkedRange;
}
namespace hkBlockStreamBase {
	class Range;
}
namespace hkBlockStreamBase {
	class Stream;
}
namespace hkBlockStreamBase {
	class Writer;
}
class hkIntSpaceUtil;
class hkLocalFrame;
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkSignal0;
class hkTask;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpAction;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyIdPair;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
struct hknpClosestPointsQuery;
class hknpCollisionCacheManager;
class hknpCollisionCacheRange;
class hknpCollisionCacheStream;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInternalCommandProcessor;
struct hknpIslandIdDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
struct hknpShapeCastQuery;
class hknpShapeManager;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
class hknpSurfaceVelocity;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	enum ScheduledBodyFlagsEnum {};
	void initializeDynamicBody(hknpBody * __restrict body, hknpBodyId bodyId, hknpBodyCinfo const & cInfo);
	void setBodyName(hknpBodyId bodyId, char const * name);
	void clearAllPropertiesFromBody(hknpBodyId bodyId);
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
struct hknpMotionIdBaseDiscriminant
{
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	void initialize(hknpBodyId id, hknpBodyCinfo const & cInfo);
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
void hknpBodyManager::initializeDynamicBody(hknpBody * __restrict body, hknpBodyId bodyId, hknpBodyCinfo const & cInfo)
{
    body->initialize(bodyId, cInfo);
    body->m_qualityId = (cInfo.m_qualityId != hknpBodyQualityId(0xff)) ? cInfo.m_qualityId : hknpBodyQualityId(3);
    body->m_flags.orWith(2);
    setBodyName(bodyId, cInfo.m_name.cString());
    clearAllPropertiesFromBody(bodyId);
}
}   // namespace ns_hknpBodyManager_initializeDynamicBody
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e4450  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:346
namespace ns_hknpBodyManager_freeDestroyedBodyIds {
struct hknpBodyId
{
    int32_t m_serialAndIndex;
};


class hknpEventDispatcher
{
public:
    void unsubscribeAllSignals(hknpBodyId bodyId);
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& arCheck)
        : m_check(arCheck)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpWorld
{
public:
    char m_pad000[0x648];
    hknpEventDispatcher* m_eventDispatcher;
    char m_pad650[0x40];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpEventDispatcher* getEventDispatcher()
    {
        hknpReadAccessGuard guard(m_threadSafetyCheck);
        return m_eventDispatcher;
    }
};

struct hknpBody
{
    hknpBodyId m_nextFreeBodyId;
    char m_pad04[0x64];
    int32_t m_id;
    char m_pad6c[0x24];
};

struct hknpMotionManager;

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        hknpBodyId m_bodyId;
        uint16_t m_flags;
        uint16_t m_pad06;
        uint32_t m_pad08;
    };

    int freeDestroyedBodyIds();

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    bool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    char m_pad28[0x30];
    uint32_t m_numAllocatedBodies;
    uint32_t m_numMarkedBodies;
    uint32_t m_peakBodyIndex;
    char m_pad64[0x24];
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
};

static inline void PushFreeBodyId(hknpBody* apBodies, hknpBodyId& arFirstFree, hknpBodyId aBodyId, uint32_t& aruiNumAllocated)
{
    apBodies[aBodyId.m_serialAndIndex].m_nextFreeBodyId = arFirstFree;
    arFirstFree = aBodyId;
    --aruiNumAllocated;
}

// src: PC_PDB_2019 0x1416e4450
int hknpBodyManager::freeDestroyedBodyIds()
{
    int iNumChanges = m_scheduledBodyChanges.getSize();
    int iNumFreed = static_cast<int>(m_numMarkedBodies);
    for (int i = 0; i < iNumChanges; ++i)
    {
        if (m_scheduledBodyChanges[i].m_flags & 0x10)
        {
            hknpBodyId bodyId = m_scheduledBodyChanges[i].m_bodyId;
            m_bodies[bodyId.m_serialAndIndex].m_id = 0x7fffffff;
            PushFreeBodyId(m_bodies.begin(), m_firstFreeBodyId, bodyId, m_numAllocatedBodies);
            m_scheduledBodyChanges[i].m_flags = 0;
            if (m_world)
            {
                hknpEventDispatcher* pDispatcher = m_world->getEventDispatcher();
                pDispatcher->unsubscribeAllSignals(bodyId);
            }
        }
    }
    m_numMarkedBodies = 0;
    return iNumFreed;
}
}   // namespace ns_hknpBodyManager_freeDestroyedBodyIds

// @f4 0x1416e4550  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:403
namespace ns_hknpBodyManager_rebuildFreeList {
struct hknpBody {
    uint32_t next;
    uint8_t unk04[0x3c];
    uint8_t flags;
    uint8_t unk41[0x4f];
};

struct hknpBodyManager {
    uint8_t unk00[0x10];
    hknpBody* m_bodies_m_data;
    uint8_t unk18[4];
    uint32_t m_bodies_m_capacityAndFlags;
    uint32_t unk20;
    uint32_t m_firstFreeBodyId;
    uint8_t unk28[0x38];
    uint32_t m_peakBodyIndex;
    void rebuildFreeList();
};

void hknpBodyManager::rebuildFreeList()
{
    uint32_t* maxSlot = &m_firstFreeBodyId;
    *maxSlot = 0x7fffffff;
    uint32_t limit = m_bodies_m_capacityAndFlags & 0x3fffffff;
    int index = 0;
    m_peakBodyIndex = 0;

    for (uint32_t i = 1; i < limit; ++i) {
        if ((m_bodies_m_data[i].flags & 3) != 0) {
            m_peakBodyIndex = i;
            continue;
        }

        if (m_firstFreeBodyId != 0x7fffffff)
            m_bodies_m_data[index].next = i;
        else
            m_firstFreeBodyId = i;

        index = (int)i;
    }

    if (index != 0)
        m_bodies_m_data[index].next = 0x7fffffff;
}
}   // namespace ns_hknpBodyManager_rebuildFreeList

// @f4 0x1416e45e0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:327
namespace ns_hknpBodyManager_getBodyCinfo {
class hknpWorld;
class hknpMotionManager;

struct hknpBodyId
{
    unsigned int value;
};

class hkLocalFrame : public hkReferencedObject
{
};

struct hknpBody
{
    hkRotationf rotation;
    hkVector4f position;
    unsigned int flags;
    unsigned int collisionFilterInfo;
    const hknpShape* shape;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    unsigned int motionId;
    unsigned int broadPhaseId;
    unsigned short materialId;
    unsigned char qualityId;
    unsigned char m_timAngle;
    unsigned int unk74;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    unsigned short m_radiusOfComCenteredBoundingSphere_m_value;
    unsigned char spuFlags;
    unsigned char m_shapeSizeDiv16;
    uint64_t m_motionToBodyRotation_m_vec;
    uint64_t m_userData;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    unsigned int m_motionId;
    unsigned char m_qualityId;
    unsigned short m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned int m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    uint64_t m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;

    void getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const;
};

// src: PC_PDB_2019 0x1416e45e0
void hknpBodyManager::getBodyCinfo(hknpBodyId bodyId, hknpBodyCinfo& cinfoOut) const
{
    const hknpBody& body = m_bodies[static_cast<int>(bodyId.value)];
    cinfoOut.m_shape = body.shape;
    cinfoOut.m_qualityId = body.qualityId;
    cinfoOut.m_materialId = body.materialId;
    cinfoOut.m_motionId = body.motionId;
    cinfoOut.m_collisionFilterInfo = body.collisionFilterInfo;
    cinfoOut.m_flags = body.flags & ~15u;
    cinfoOut.m_spuFlags = body.spuFlags;
    cinfoOut.m_collisionLookAheadDistance = body.position.m_quad.m128_f32[3];
    cinfoOut.m_position = body.position;
    cinfoOut.m_orientation.set(body.rotation);

    cinfoOut.m_name = bodyId.value < static_cast<unsigned int>(m_bodyNames.getSize())
        ? m_bodyNames[static_cast<int>(bodyId.value)].cString()
        : 0;

    cinfoOut.m_localFrame = 0;
}
}   // namespace ns_hknpBodyManager_getBodyCinfo

// @f4 0x1416e4820  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:948
namespace ns_hknpBodyManager_findBodyByName {
int32_t hkString_strCmp(const char* a, const char* b);

__forceinline int32_t CompareNames(const char* a, const char* b) {
    if (a) {
        if (!b) {
            return 1;
        }
        return hkString_strCmp(a, b);
    }
    return b ? -1 : 0;
}

struct hknpBody {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x4f];
};

struct SlotIndex {
    int32_t value;
};

struct hknpBodyManager {
    SlotIndex hknpBodyManager_findBodyByName(const char* name) const;

    uint8_t unk00[0x10];
    hknpBody* slots;
    int32_t m_bodies_m_size;
    uint8_t unk1c[0x1c];
    uintptr_t* m_bodyNames_m_data;
    int32_t m_bodyNames_m_size;
};

// Finds the active slot with the given name.
SlotIndex hknpBodyManager::hknpBodyManager_findBodyByName(const char* name) const {
    int32_t count = m_bodyNames_m_size;
    if (m_bodies_m_size < count) {
        count = m_bodies_m_size;
    }
    for (int32_t i = 0; i < count; ++i) {
        if (slots[i].flags & 3) {
            const char* slotName = reinterpret_cast<const char*>(m_bodyNames_m_data[i] & ~static_cast<uintptr_t>(1));
            if (CompareNames(slotName, name) == 0) {
                SlotIndex result = { i };
                return result;
            }
        }
    }
    SlotIndex result = { 0x7fffffff };
    return result;
}
}   // namespace ns_hknpBodyManager_findBodyByName

// @f4 0x1416e48e0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:686
namespace ns_hknpBodyManager_clearProperty {
// src: PC_PDB_2019 0x1416e48e0
// hknpBodyManager::clearProperty: drops the body's property of the given key (clears its occupancy bit), when the
// key has a property buffer that covers the body.


class hkBitField
{
public:
    int getSize() const { return m_numBits; }
    void clear(int index) { m_words.begin()[index >> 5] &= ~(1 << (index & 31)); }

    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    void clearProperty(hknpBodyId bodyId, hkUint16 key);

    char pad00[0x48];
    hkMap<hkUint16, PropertyBuffer*, hkMapOperations<hkUint16>, hkContainerHeapAllocator> m_propertyMap;
};

void hknpBodyManager::clearProperty(hknpBodyId bodyId, hkUint16 key)
{
    const int index = bodyId.value();
    PropertyBuffer* buf;
    if (m_propertyMap.get(key, &buf) == HK_SUCCESS)
    {
        if ((hkUint32)index < (hkUint32)buf->m_occupancy.getSize())
            buf->m_occupancy.clear(index);
    }
}
}   // namespace ns_hknpBodyManager_clearProperty

// @f4 0x1416e4940  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:714
namespace ns_hknpBodyManager_clearPropertyFromAllBodies {
struct Key {
    uint32_t unk00;
};

struct hknpBodyManager {
    uint8_t unk00[0x48];
    uint8_t lookup[1];
    void clearPropertyFromAllBodies(uint16_t key);
};

struct PropertyBuffer {
    uint64_t unk00;
};

Key* hkMapBase_get(void* table, uint32_t* keyOut, uint16_t key, PropertyBuffer** entryOut);
void hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_hkMapOperations(void* table, uint32_t* keyOut, uint16_t key);
void hknpBodyManager_PropertyBuffer_destruct(PropertyBuffer* entry);

void hknpBodyManager::clearPropertyFromAllBodies(uint16_t key)
{
    uint32_t keyValue;
    PropertyBuffer* buf;

    Key* found = hkMapBase_get(&lookup, &keyValue, key, &buf);
    if (found->unk00 == 0) {
        hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_hkMapOperations(&lookup, &keyValue, key);
        hknpBodyManager_PropertyBuffer_destruct(buf);
    }
}
}   // namespace ns_hknpBodyManager_clearPropertyFromAllBodies

// @f4 0x1416e49a0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:701
namespace ns_hknpBodyManager_clearAllPropertiesFromBody {
class hknpWorld;
class hknpMotionManager;
struct hknpBodyIdBaseDiscriminant;


class hknpBodyManager
{
    struct PropertyBuffer
    {
        // Names inferred from buffer allocation and initialization.
        int m_allocationSize;
        int m_propertySize;
        hkArray<hkUint32> m_words;
        int m_numBits;
    };

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*> m_propertyMap;

public:
    void clearAllPropertiesFromBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x1416e49a0
void hknpBodyManager::clearAllPropertiesFromBody(hknpBodyId bodyId)
{
    for (auto it = m_propertyMap.getIterator(); m_propertyMap.isValid(it);
         it = m_propertyMap.getNext(it))
    {
        PropertyBuffer* buffer = m_propertyMap.getValue(it);
        if (bodyId.value() < static_cast<unsigned>(buffer->m_numBits))
        {
            int index = static_cast<int>(bodyId.value());
            buffer->m_words[index >> 5] &= ~(1u << (index & 31));
        }
    }
}
}   // namespace ns_hknpBodyManager_clearAllPropertiesFromBody

// @f4 0x1416e4a60  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:724
namespace ns_hknpBodyManager_clearAllPropertiesFromAllBodies {
struct hknpBodyManager {
  struct PropertyBuffer {
    static void destruct(PropertyBuffer* buffer);
  };

  char pad[72];
  hkMap<unsigned short, PropertyBuffer*> m_propertyMap;

  void clearAllPropertiesFromAllBodies();
};

// src: PC_PDB_2019 0x1416e4a60
void hknpBodyManager::clearAllPropertiesFromAllBodies() {
  for (hkMap<unsigned short, PropertyBuffer*>::Iterator it =
           m_propertyMap.getIterator();
       m_propertyMap.isValid(it); it = m_propertyMap.getNext(it)) {
    PropertyBuffer::destruct(m_propertyMap.getValue(it));
  }
  m_propertyMap.clear();
}
}   // namespace ns_hknpBodyManager_clearAllPropertiesFromAllBodies

// @f4 0x1416e4b20  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:392
// The active-body array held at +0x68 in hknpBodyManager.  // src: PDB 1.10.155
struct ActiveBodyArray
{
    int32_t* m_data; // 0x00
    int32_t m_size;  // 0x08
};

struct BodyManager
{
    uint8_t pad00[0x68];             // 0x00
    ActiveBodyArray m_activeBodyIds; // 0x68
};

// hknpBodyManager::getActiveBodies  // src: PDB 1.10.155
// Temporarily grows the active-body array, zeroes four slots, then shrinks it back.
ActiveBodyArray* hknpBodyManager_getActiveBodies(BodyManager* self)
{
    int32_t size = self->m_activeBodyIds.m_size;
    ActiveBodyArray* array = &self->m_activeBodyIds;
    array->m_size = size + 4;
    memset(&array->m_data[size], 0, 4 * sizeof(int32_t));
    array->m_size -= 4;
    return array;
}

// @f4 0x1416e4b50  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:383
namespace ns_hknpBodyManager_prefetchActiveBodies {

struct hknpBodyManager
{
    uint8_t unknown000[0x10];
    hknpBody* m_bodies_m_data;
    uint8_t unknown018[0x50];
    uint32_t* m_activeBodyIds_m_data;
    int32_t m_activeBodyIds_m_size;
    void prefetchActiveBodies();
};

void hknpBodyManager::prefetchActiveBodies()
{
    int64_t remaining = m_activeBodyIds_m_size;
    hknpBody* array = m_bodies_m_data;
    if (remaining <= 0)
        return;
    uint32_t* indices = m_activeBodyIds_m_data;
    do
    {
        uint32_t index = *indices;
        _mm_prefetch((const char*)&array[index], _MM_HINT_NTA);
        ++indices;
    } while (--remaining != 0);
}
}   // namespace ns_hknpBodyManager_prefetchActiveBodies

// @f4 0x1416e4b80  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:433
namespace ns_hknpBodyManager_rebuildActiveBodyArray {
struct hknpBody {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x2b];
    int32_t m_broadPhaseId;
    uint8_t unk70[0x08];
    int32_t m_indexIntoActiveListOrDeactivatedIslandId;
    uint8_t unk7c[0x14];
};

struct hknpBodyManager {
    uint8_t unk00[0x10];
    hknpBody* m_bodies_m_data;
    int32_t m_bodies_m_size;
    uint8_t unk1c[0x4c];
    int32_t* m_activeBodyIds_m_data;
    int32_t m_activeBodyIds_m_size;
    void rebuildActiveBodyArray();
};

void hknpBodyManager::rebuildActiveBodyArray()
{
    m_activeBodyIds_m_size = 0;
    for (int32_t i = 0; i < m_bodies_m_size; ++i)
    {
        hknpBody* entry = &m_bodies_m_data[i];
        if (entry->m_broadPhaseId + 1 != 0 && (entry->flags & 8))
        {
            entry->m_indexIntoActiveListOrDeactivatedIslandId = m_activeBodyIds_m_size;
            int32_t* slot = &m_activeBodyIds_m_data[m_activeBodyIds_m_size];
            if (slot)
                *slot = i;
            ++m_activeBodyIds_m_size;
        }
    }
}
}   // namespace ns_hknpBodyManager_rebuildActiveBodyArray

// @f4 0x1416e4be0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:448
namespace ns_hknpBodyManager_rebuildBodyIdToCellIndexMap {
struct hknpBody
{
    char pad00[0x40];
    uint32_t m_flags;         // 0x40
    char pad44[0x24];
    int index;              // 0x68
    uint32_t m_broadPhaseId;             // 0x6c
    char pad70[0x20];
};

struct hknpMotion
{
    char pad00[0x3e];
    uint8_t value;          // 0x3e
    char pad3f[0x41];
};

struct hknpMotionManager
{
    char pad00[8];
    hknpMotion* entries;   // 0x08
};

struct hknpBodyManager
{
    char pad00[8];
    hknpMotionManager* m_motionManager;     // 0x08
    hknpBody* m_bodies_m_data;      // 0x10
    int m_bodies_m_size;                  // 0x18
    char pad1c[0x5c];
    uint8_t* m_bodyIdToCellIndexMap_m_data;            // 0x78

    void hknpBodyManager_rebuildBodyIdToCellIndexMap();
};

void hknpBodyManager::hknpBodyManager_rebuildBodyIdToCellIndexMap()
{
    for (int i = 0; i < m_bodies_m_size; ++i)
    {
        hknpBody& slot = m_bodies_m_data[i];
        if (slot.m_broadPhaseId + 1 && (slot.m_flags & 8))
            m_bodyIdToCellIndexMap_m_data[i] = m_motionManager->entries[slot.index].value;
    }
}
}   // namespace ns_hknpBodyManager_rebuildBodyIdToCellIndexMap

// @f4 0x1416e4c60  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:468

// A 144-byte source record; its vector at +0x50 is gathered.
struct SourceRecord
{
	Vector4 m_vec00;
	Vector4 m_vec10;
	Vector4 m_vec20;
	Vector4 m_vec30;
	Vector4 m_vec40;
	Vector4 m_vec50;
	Vector4 m_vec60;
	Vector4 m_vec70;
	Vector4 m_vec80;
};

struct Gatherer
{
	void* m_vtable;
	unsigned long long m_unk08;
	SourceRecord* m_sources;
	unsigned long long m_unk18;
	unsigned long long m_unk20;
	Vector4* m_targets;
	unsigned long long m_unk30;
	unsigned long long m_unk38;
	unsigned long long m_unk40;
	unsigned long long m_unk48;
	unsigned long long m_unk50;
	unsigned long long m_unk58;
	unsigned long long m_unk60;
	int* m_indices;
	int m_count;

	void hknpBodyManager_updatePreviousAabbsOfActiveBodies();
};

void Gatherer::hknpBodyManager_updatePreviousAabbsOfActiveBodies()
{
	int count = m_count;
	const SourceRecord* __restrict sources = m_sources;
	Vector4* __restrict targets = m_targets;
	int i = 0;
	for (; i < count - 8; i++)
	{
		targets[m_indices[i]] = sources[m_indices[i]].m_vec50;
		_mm_prefetch((const char*)&sources[m_indices[i + 8]], _MM_HINT_NTA);
		_mm_prefetch((const char*)&targets[m_indices[i + 8]], _MM_HINT_NTA);
	}
	for (; i < count; i++)
	{
		targets[m_indices[i]] = sources[m_indices[i]].m_vec50;
	}
}

// @f4 0x1416e4d20  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:493
struct Body
{
	char pad00[0x40];
	uint32_t flags;             // 0x40
	char pad44[0x50 - 0x44];
	__m128 value;               // 0x50
	char pad60[0x73 - 0x60];
	uint8_t state;              // 0x73
	uint16_t extra;             // 0x74
	char pad76[0x90 - 0x76];
};

struct Link
{
	int index;                  // 0x00
	uint8_t flags;              // 0x04
	char pad05[0xc - 0x5];
};

struct World
{
	void hknpBodyManager_resetPreviousAabbsAndFlagsOfStaticBodies();

	char pad00[0x10];
	Body* bodies;     // 0x10
	char pad18[0x28 - 0x18];
	__m128i* output;            // 0x28
	char pad30[0x88 - 0x30];
	Link* links;      // 0x88
	int linkCount;              // 0x90
};

void World::hknpBodyManager_resetPreviousAabbsAndFlagsOfStaticBodies()
{
	Body* body = bodies;
	__m128i* out = output;
	int count = linkCount;
	for (int i = 0; i < count; ++i)
	{
		if (links[i].flags & 0x20)
		{
			int index = links[i].index;
			uint32_t f = body[index].flags;
			if (f & 1)
			{
				__m128 value = body[index].value;
				f &= 0xffffc3ff;
				body[index].extra = 0;
				body[index].state = 0;
				out[index] = *(__m128i*)&value;
				body[index].flags = f;
			}
		}
	}
}

// @f4 0x1416e4db0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:795
// Does nothing (an empty override or callback).
void hknpBodyManager_checkConsistency()
{
}

// @f4 0x1416e4dc0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:961
namespace ns_hknpBodyManager_ScheduledBodyChange_clear {
struct ScheduledBodyChange
{
	volatile unsigned int u0;
	volatile unsigned short u4;
	char pad06[0x2];
	volatile unsigned int u8;
    void clear();
};


void ScheduledBodyChange::clear()
{
	u0 = 0x7fffffff;
	u8 = 0x7fffffff;
	u4 = 0;
}
}   // namespace ns_hknpBodyManager_ScheduledBodyChange_clear

// @f4 0x1416e4de0  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:565
namespace ns_hknpBodyManager_addActiveBodyGroup {


class hknpBody
{
public:
    char m_transformAndBounds[0x40];
    unsigned int m_flags;
    char m_properties[0x20];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    char m_collisionData[8];
    unsigned int m_activeListIndex;
    char m_remainingData[0x14];
};


class hknpMotionManager
{
public:
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    void* m_world;
    hkArray<hknpMotion> m_motions;
};

class hknpWorld;
class hknpBodyManager
{
protected:
    void addActiveBodyGroup(hknpBodyId firstId);

    void* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_bodyStorage[0x48];
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
};

// src: PC_PDB_2019 0x1416e4de0
void hknpBodyManager::addActiveBodyGroup(hknpBodyId firstId)
{
    hknpBodyId bodyId = firstId;
    hknpMotionId motionId = m_bodies[firstId.m_value].m_motionId;
    hknpMotion& motion = m_motionManager->m_motions[motionId.m_value];

    do
    {
        hknpBody& body = m_bodies[bodyId.m_value];
        if (body.m_broadPhaseId + 1u != 0)
        {
            body.m_flags |= 8;
            body.m_activeListIndex = m_activeBodyIds.getSize();
            m_activeBodyIds.pushBackUnchecked(bodyId);
            m_bodyIdToCellIndexMap[bodyId.m_value] = motion.m_cellIndex;
        }
        else
        {
            body.m_activeListIndex = 0x7fffffffu;
        }
        bodyId = body.m_nextAttachedBodyId;
    } while (bodyId.m_value != firstId.m_value);

    m_motionManager->addActiveMotion(motion, motionId);
}
}   // namespace ns_hknpBodyManager_addActiveBodyGroup

// @f4 0x1416e4e80  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:626
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBodyManager_removeActiveBodyGroup {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpBodyManager::removeActiveBodyGroup (0x1416e4e80, 127 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?removeActiveBodyGroup@hknpBodyManager@@IEAAXUhknpBodyId@@@Z
// signature:  protected: void __cdecl hknpBodyManager::removeActiveBodyGroup(struct hknpBodyId)
// params:     hknpBodyId firstId
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// object:     hknpBodyManager.obj  (module hknpBodyManager.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Physics/Physics/Dynamics/Body/hknpBodyManager.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  havok/source/physics/physics/dynamics/body/hknpbodymanager.h:23
// types:      9 defined here, 8 forward-declared, 2 enums
// enums:      hknpBody::SpuFlagsEnum, hknpBodyManager::ScheduledBodyFlagsEnum (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpWorld;
// havok/source/physics/physics/dynamics/body/hknpbodymanager.h:23  (size 0xc8)
class hknpBodyManager
{
public:
protected:
    void removeSingleBodyFromActiveList(hknpBodyId id);
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
    enum ScheduledBodyFlagsEnum {};   // enumerators are not in the PDB facts
    // havok/source/physics/physics/dynamics/body/hknpbodymanager.h:232  (size 0xc)
    struct ScheduledBodyChange
    {
        hknpBodyId m_bodyId;   // 0x0
        hkFlags<hknpBodyManager::ScheduledBodyFlagsEnum,unsigned short> m_scheduledBodyFlags;   // 0x4
        unsigned int m_pendingAddIndex;   // 0x8
    };
protected:
    void removeActiveBodyGroup(hknpBodyId firstId);   // the target
public:
    hknpWorld* m_world;   // 0x0
    hknpMotionManager* m_motionManager;   // 0x8
    hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;   // 0x10
    hkBool m_bodyBufferIsUserOwned;   // 0x20
    hknpBodyId m_firstFreeBodyId;   // 0x24
    hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;   // 0x28
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;   // 0x38
    hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;   // 0x48
    unsigned int m_numAllocatedBodies;   // 0x58
    unsigned int m_numMarkedBodies;   // 0x5c
    unsigned int m_peakBodyIndex;   // 0x60
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;   // 0x68
    hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;   // 0x78
    hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;   // 0x88
    hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;   // 0xa8
    hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;   // 0xb8
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpBodyManager hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 200 ? 1 : -1];
typedef char hkl_off0_m_world[offsetof(hkl_t0, m_world) == 0 ? 1 : -1];
typedef char hkl_off0_m_motionManager[offsetof(hkl_t0, m_motionManager) == 8 ? 1 : -1];
typedef char hkl_off0_m_bodies[offsetof(hkl_t0, m_bodies) == 16 ? 1 : -1];
typedef char hkl_off0_m_bodyBufferIsUserOwned[offsetof(hkl_t0, m_bodyBufferIsUserOwned) == 32 ? 1 : -1];
typedef char hkl_off0_m_firstFreeBodyId[offsetof(hkl_t0, m_firstFreeBodyId) == 36 ? 1 : -1];
typedef char hkl_off0_m_previousAabbs[offsetof(hkl_t0, m_previousAabbs) == 40 ? 1 : -1];
typedef char hkl_off0_m_bodyNames[offsetof(hkl_t0, m_bodyNames) == 56 ? 1 : -1];
typedef char hkl_off0_m_propertyMap[offsetof(hkl_t0, m_propertyMap) == 72 ? 1 : -1];
typedef char hkl_off0_m_numAllocatedBodies[offsetof(hkl_t0, m_numAllocatedBodies) == 88 ? 1 : -1];
typedef char hkl_off0_m_numMarkedBodies[offsetof(hkl_t0, m_numMarkedBodies) == 92 ? 1 : -1];
typedef char hkl_off0_m_peakBodyIndex[offsetof(hkl_t0, m_peakBodyIndex) == 96 ? 1 : -1];
typedef char hkl_off0_m_activeBodyIds[offsetof(hkl_t0, m_activeBodyIds) == 104 ? 1 : -1];
typedef char hkl_off0_m_bodyIdToCellIndexMap[offsetof(hkl_t0, m_bodyIdToCellIndexMap) == 120 ? 1 : -1];
typedef char hkl_off0_m_scheduledBodyChanges[offsetof(hkl_t0, m_scheduledBodyChanges) == 136 ? 1 : -1];
typedef char hkl_off0_m_scheduledBodyChangeIndices[offsetof(hkl_t0, m_scheduledBodyChangeIndices) == 152 ? 1 : -1];
typedef char hkl_off0_m_bodiesToAddAsActive[offsetof(hkl_t0, m_bodiesToAddAsActive) == 168 ? 1 : -1];
typedef char hkl_off0_m_bodiesToAddAsInactive[offsetof(hkl_t0, m_bodiesToAddAsInactive) == 184 ? 1 : -1];
typedef hknpBodyId hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 4 ? 1 : -1];
typedef hknpBody hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 144 ? 1 : -1];
typedef char hkl_off2_m_transform[offsetof(hkl_t2, m_transform) == 0 ? 1 : -1];
typedef char hkl_off2_m_flags[offsetof(hkl_t2, m_flags) == 64 ? 1 : -1];
typedef char hkl_off2_m_collisionFilterInfo[offsetof(hkl_t2, m_collisionFilterInfo) == 68 ? 1 : -1];
typedef char hkl_off2_m_shape[offsetof(hkl_t2, m_shape) == 72 ? 1 : -1];
typedef char hkl_off2_m_aabb[offsetof(hkl_t2, m_aabb) == 80 ? 1 : -1];
typedef char hkl_off2_m_id[offsetof(hkl_t2, m_id) == 96 ? 1 : -1];
typedef char hkl_off2_m_nextAttachedBodyId[offsetof(hkl_t2, m_nextAttachedBodyId) == 100 ? 1 : -1];
typedef char hkl_off2_m_motionId[offsetof(hkl_t2, m_motionId) == 104 ? 1 : -1];
typedef char hkl_off2_m_broadPhaseId[offsetof(hkl_t2, m_broadPhaseId) == 108 ? 1 : -1];
typedef char hkl_off2_m_materialId[offsetof(hkl_t2, m_materialId) == 112 ? 1 : -1];
typedef char hkl_off2_m_qualityId[offsetof(hkl_t2, m_qualityId) == 114 ? 1 : -1];
typedef char hkl_off2_m_timAngle[offsetof(hkl_t2, m_timAngle) == 115 ? 1 : -1];
typedef char hkl_off2_m_maxTimDistance[offsetof(hkl_t2, m_maxTimDistance) == 116 ? 1 : -1];
typedef char hkl_off2_m_maxContactDistance[offsetof(hkl_t2, m_maxContactDistance) == 118 ? 1 : -1];
typedef char hkl_off2_m_indexIntoActiveListOrDeactivatedIslandId[offsetof(hkl_t2, m_indexIntoActiveListOrDeactivatedIslandId) == 120 ? 1 : -1];
typedef char hkl_off2_m_radiusOfComCenteredBoundingSphere[offsetof(hkl_t2, m_radiusOfComCenteredBoundingSphere) == 124 ? 1 : -1];
typedef char hkl_off2_m_spuFlags[offsetof(hkl_t2, m_spuFlags) == 126 ? 1 : -1];
typedef char hkl_off2_m_shapeSizeDiv16[offsetof(hkl_t2, m_shapeSizeDiv16) == 127 ? 1 : -1];
typedef char hkl_off2_m_motionToBodyRotation[offsetof(hkl_t2, m_motionToBodyRotation) == 128 ? 1 : -1];
typedef char hkl_off2_m_userData[offsetof(hkl_t2, m_userData) == 136 ? 1 : -1];
typedef hknpCollisionFlags hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 4 ? 1 : -1];
typedef hkAabb16 hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_min[offsetof(hkl_t4, m_min) == 0 ? 1 : -1];
typedef char hkl_off4_m_key[offsetof(hkl_t4, m_key) == 6 ? 1 : -1];
typedef char hkl_off4_m_max[offsetof(hkl_t4, m_max) == 8 ? 1 : -1];
typedef char hkl_off4_m_key1[offsetof(hkl_t4, m_key1) == 14 ? 1 : -1];
typedef hknpMotionId hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 4 ? 1 : -1];
typedef hknpMaterialId hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 2 ? 1 : -1];
typedef hknpBodyQualityId hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 1 ? 1 : -1];
typedef hknpBodyManager::ScheduledBodyChange hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 12 ? 1 : -1];
typedef char hkl_off8_m_bodyId[offsetof(hkl_t8, m_bodyId) == 0 ? 1 : -1];
typedef char hkl_off8_m_scheduledBodyFlags[offsetof(hkl_t8, m_scheduledBodyFlags) == 4 ? 1 : -1];
typedef char hkl_off8_m_pendingAddIndex[offsetof(hkl_t8, m_pendingAddIndex) == 8 ? 1 : -1];


class hknpMotionManager
{
public:
    unsigned char m_reserved[8];
    hknpMotion* m_motions;   // 0x8
    void removeActiveMotion(hknpMotion& motion, hknpMotionId id);
};

void hknpBodyManager::removeActiveBodyGroup(hknpBodyId firstId)
{
    hknpBodyId current = firstId;
    do
    {
        hknpBody& body = m_bodies[current.value()];
        if ((int)body.m_broadPhaseId + 1 != 0)
        {
            removeSingleBodyFromActiveList(current);
        }
        current = body.m_nextAttachedBodyId;
    } while (current.value() != firstId.value());
    const int firstIndex = (int)firstId.value();
    const hknpMotionId motionId = m_bodies[firstIndex].m_motionId;
    m_motionManager->removeActiveMotion(m_motionManager->m_motions[(int)motionId.value()], motionId);
}
}   // namespace ns_hknpBodyManager_removeActiveBodyGroup
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e4f10  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:517
namespace ns_hknpBodyManager_addSingleBodyToActiveGroup {


struct hknpBody
{
    char pad00[0x40];
    unsigned int m_flags;                                 // +0x40
    char pad44[0x24];
    int m_motionId;                                       // +0x68
    char pad6c[0x0c];
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId; // +0x78
    char pad7c[0x14];
};


class hknpMotionManager
{
public:
    char pad00[0x8];
    hkArray<hknpMotion> m_motions; // +0x08
};

class hknpWorld;
class hknpBodyManager
{
public:
    void addSingleBodyToActiveGroup(hknpBodyId bodyId);
    hknpWorld* m_world;                                   // +0x00
    hknpMotionManager* m_motionManager;              // +0x08
    hkArray<hknpBody> m_bodies;                      // +0x10
    char pad20[0x48];
    hkArray<hknpBodyId> m_activeBodyIds;             // +0x68
    hkArray<unsigned char> m_bodyIdToCellIndexMap;   // +0x78
};

void hknpBodyManager::addSingleBodyToActiveGroup(hknpBodyId bodyId)
{
    hknpBody& body = m_bodies[(int)bodyId.value()];
    body.m_flags |= 0x1008;
    body.m_indexIntoActiveListOrDeactivatedIslandId = m_activeBodyIds.getSize();
    m_activeBodyIds.pushBackUnchecked(bodyId);
    const hknpMotion& motion = m_motionManager->m_motions[body.m_motionId];
    m_bodyIdToCellIndexMap[(int)bodyId.value()] = motion.m_cellIndex;
}
}   // namespace ns_hknpBodyManager_addSingleBodyToActiveGroup

// @f4 0x1416e4f80  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:538
namespace ns_hknpBodyManager_addBodyGroupToActiveGroup {
struct hknpBody
{
    char pad00[0x40];
    uint32_t m_flags;             // 0x40
    char pad44[0x60 - 0x44];
    int32_t m_id;                 // 0x60
    int32_t m_nextAttachedBodyId;               // 0x64
    int32_t item;               // 0x68
    char pad6c[0x78 - 0x6c];
    int32_t m_indexIntoActiveListOrDeactivatedIslandId;              // 0x78
    char pad7c[0x90 - 0x7c];
};


struct hknpMotionManager
{
    char pad00[8];
    hknpMotion* items;      // 0x08
};

struct hknpBodyId
{
    int32_t m_value;
};

struct hknpBodyManager
{
    char pad00[8];
    hknpMotionManager* m_motionManager;   // 0x08
    hknpBody* m_bodies_m_data;      // 0x10
    char pad18[0x68 - 0x18];
    int32_t* m_activeBodyIds_m_data;               // 0x68
    int32_t m_activeBodyIds_m_size;            // 0x70
    char pad74[4];
    uint8_t* m_bodyIdToCellIndexMap_m_data;             // 0x78

    void hknpBodyManager_addBodyGroupToActiveGroup(hknpBodyId start);
};

void hknpBodyManager::hknpBodyManager_addBodyGroupToActiveGroup(hknpBodyId firstBodyId)
{
    hknpMotion* item = &m_motionManager->items[m_bodies_m_data[firstBodyId.m_value].item];
    int32_t index = firstBodyId.m_value;
    do
    {
        hknpBody* node = &m_bodies_m_data[index];
        node->m_flags |= 0x1008;
        node->m_indexIntoActiveListOrDeactivatedIslandId = m_activeBodyIds_m_size;
        int32_t* slot = &m_activeBodyIds_m_data[m_activeBodyIds_m_size];
        if (slot)
            *slot = node->m_id;
        ++m_activeBodyIds_m_size;
        m_bodyIdToCellIndexMap_m_data[node->m_id] = item->m_cellIndex;
        index = node->m_nextAttachedBodyId;
    } while (index != firstBodyId.m_value);
}
}   // namespace ns_hknpBodyManager_addBodyGroupToActiveGroup

// @f4 0x1416e5010  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:596
namespace ns_hknpBodyManager_removeSingleBodyFromActiveList {
struct hknpBodyIdBaseDiscriminant {};


struct hknpBody
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    hkUint32 m_flags;
    hkUint32 m_unk44;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    int m_activeListIndex;
    hkUint32 m_unk7c;
    uint64_t m_unk80;
    uint64_t m_unk88;
};

// src: PC_PDB_2019 0x1416e5010
class hknpWorld;
class hknpMotionManager;
class hknpBodyManager
{
protected:
    void removeSingleBodyFromActiveList(hknpBodyId bodyId);

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkUint16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<const char*, hkContainerHeapAllocator> m_bodyNames;
    uint64_t m_propertyMap[2];
    hkUint32 m_numAllocatedBodies;
    hkUint32 m_numMarkedBodies;
    hkUint32 m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<hkUint8, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<hkUint64, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<hkUint32, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

void hknpBodyManager::removeSingleBodyFromActiveList(hknpBodyId bodyId)
{
    hknpBody& body = m_bodies[bodyId.value()];
    int lastIndex = m_activeBodyIds.getSize() - 1;
    int activeIndex = body.m_activeListIndex;
    if (activeIndex < lastIndex)
    {
        hknpBodyId lastBodyId = m_activeBodyIds[lastIndex];
        m_bodies[lastBodyId.value()].m_activeListIndex = activeIndex;
        m_activeBodyIds[activeIndex] = lastBodyId;
    }
    m_activeBodyIds.popBack();
    body.m_flags &= ~8u;
    body.m_flags |= 0x1000u;
    body.m_activeListIndex = 0x7fffffff;
    m_bodyIdToCellIndexMap[bodyId.value()] = 0xff;
}
}   // namespace ns_hknpBodyManager_removeSingleBodyFromActiveList

// @f4 0x1416e5090  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:743
namespace ns_hknpBodyManager_appendToPendingAddList {
// src: PC_PDB_2019 (hknpBodyId)

// src: PC_PDB_2019 (hknpBody, the fields used here)
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_SCHEDULED_FOR_ADD = 0x40000
    };

    char m_unused[0x40];
    hkFlags<FlagsEnum, unsigned int> m_flags;    // 40
    char m_unused2[0x4c];
};

// The container heap allocator instance (hkContainerHeapAllocator::s_alloc in the SDK; not in the symbol map).
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpWorld;
class hknpMotionManager;

// src: PC_PDB_2019 (hknpBodyManager)
class hknpBodyManager
{
public:
    enum ScheduledBodyFlagsEnum
    {
        ADD_ACTIVE = 1,
        ADD_INACTIVE = 4
    };

    enum { INVALID_INDEX = 0x7fffffff };

    struct ScheduledBodyChange
    {
        void clear();

        hknpBodyId m_bodyId;                                                // 0
        hkFlags<ScheduledBodyFlagsEnum, unsigned short> m_scheduledBodyFlags; // 4
        int m_pendingAddIndex;                                              // 8
    };

    void appendToPendingAddList(const hknpBodyId* ids, int numIds, hkFlags<ScheduledBodyFlagsEnum, unsigned short> addFlag);

    hknpWorld* m_world;                                         // 00
    hknpMotionManager* m_motionManager;                         // 08
    hkArray<hknpBody> m_bodies;                                 // 10
    char m_unused[0x68];
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;        // 88
    hkArray<unsigned int> m_scheduledBodyChangeIndices;         // 98
    hkArray<hknpBodyId> m_bodiesToAddAsActive;                  // a8
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;                // b8
};

// src: PC_PDB_2019 0x1416e5090
void hknpBodyManager::appendToPendingAddList(const hknpBodyId* ids, int numIds, hkFlags<ScheduledBodyFlagsEnum, unsigned short> addFlag)
{
    hkArray<hknpBodyId>* pendingList = 0;
    if (addFlag.get() == ADD_ACTIVE)
    {
        pendingList = &m_bodiesToAddAsActive;
    }
    else if (addFlag.get() == ADD_INACTIVE)
    {
        pendingList = &m_bodiesToAddAsInactive;
    }

    for (int i = 0; i < numIds; i++)
    {
        hknpBodyId id = ids[i];
        int& changeIndex = (int&)m_scheduledBodyChangeIndices[id.value()];
        ScheduledBodyChange* change;
        if (changeIndex != INVALID_INDEX)
        {
            change = &m_scheduledBodyChanges[changeIndex];
        }
        else
        {
            changeIndex = m_scheduledBodyChanges.getSize();
            change = &m_scheduledBodyChanges._expandOne(hkContainerHeapAllocator_s_alloc);
            change->clear();
            change->m_bodyId = id;
        }
        change->m_pendingAddIndex = pendingList->getSize();
        change->m_scheduledBodyFlags.orWith(addFlag.get());
        pendingList->_pushBack(hkContainerHeapAllocator_s_alloc, id);
        m_bodies[ids[i].value()].m_flags.orWith(hknpBody::IS_SCHEDULED_FOR_ADD);
    }
}
}   // namespace ns_hknpBodyManager_appendToPendingAddList

// @f4 0x1416e5200  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:783
namespace ns_hknpBodyManager_clearPendingAddLists {
class hknpWorld;


class hknpBodyManager {
protected:
    void clearPendingAddLists();

private:
    enum ScheduledBodyFlagsEnum {
        ADD_BODY = 1,
        ADD_BODY_AND_ACTIVATE = 4
    };
    enum { INVALID_PENDING_ADD_INDEX = 0x7fffffff };

    struct ScheduledBodyChange {
        hknpBodyId m_bodyId;
        hkFlags<ScheduledBodyFlagsEnum, unsigned short> m_flags;
        int m_pendingAddIndex;
    };
    static_assert(sizeof(ScheduledBodyChange) == 12, "Scheduled body change stride");

    hknpWorld* m_world;
    unsigned char precedingScheduledChanges[0x88 - sizeof(hknpWorld*)];
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<int, hkContainerHeapAllocator> m_bodyIdToScheduledChangeIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_pendingAddBodies;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_pendingAddAndActivateBodies;
};

// src: PC_PDB_2019 0x1416e5200
void hknpBodyManager::clearPendingAddLists()
{
    m_pendingAddBodies.clear();
    m_pendingAddAndActivateBodies.clear();

    const int count = m_scheduledBodyChanges.getSize();
    for (int i = 0; i < count; ++i) {
        m_scheduledBodyChanges[i].m_flags.clear(ADD_BODY | ADD_BODY_AND_ACTIVATE);
        m_scheduledBodyChanges[i].m_pendingAddIndex = INVALID_PENDING_ADD_INDEX;
    }
}
}   // namespace ns_hknpBodyManager_clearPendingAddLists

// @f4 0x1416e5250  Havok/physics/physics/dynamics/body/hknpBodyManager.cpp:734
namespace ns_hknpBodyManager_clearAllScheduledBodyChanges {
struct hknpBodyManager
{
    uint8_t unk00[0x88];
    void* m_scheduledBodyChanges_m_data;
    int32_t m_scheduledBodyChanges_m_size;
    uint8_t unk94[4];
    int32_t* m_scheduledBodyChangeIndices_m_data;
    void clearAllScheduledBodyChanges();
};

void hknpBodyManager::clearAllScheduledBodyChanges()
{
    int64_t count = m_scheduledBodyChanges_m_size;
    if (count > 0)
    {
        int32_t i = 0;
        do
        {
            int32_t index = *(int32_t*)((uint8_t*)m_scheduledBodyChanges_m_data + i);
            m_scheduledBodyChangeIndices_m_data[index] = 0x7fffffff;
            i += 0xc;
            --count;
        } while (count != 0);
        m_scheduledBodyChanges_m_size = (int32_t)count;
    }
    else
    {
        m_scheduledBodyChanges_m_size = 0;
    }
}
}   // namespace ns_hknpBodyManager_clearAllScheduledBodyChanges

// @f4 0x1416e52b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
// src: REASONED returns the larger of two signed integers.
int MaximumSignedInt(int a, int b) {
    return a > b ? a : b;
}

// @f4 0x1416e52c0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
// src: REASONED returns the smaller of two signed integers.
int MinimumSignedInt(int a, int b) {
    return a < b ? a : b;
}

// @f4 0x1416e52d0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
// src: REASONED returns the smaller of two unsigned integers.
unsigned MinimumUnsignedInt(unsigned a, unsigned b) {
    return a < b ? a : b;
}

// @f4 0x1416e52e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
// src: REASONED returns the larger of two unsigned integers.
unsigned MaximumUnsignedInt(unsigned a, unsigned b) {
    return a > b ? a : b;
}

// @f4 0x1416e52f0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:217
namespace ns_hkMemoryAllocator_blockAlloc_unsigned_char {
struct hkMemoryAllocator {
    virtual void s0();
    virtual void s1();
};


void hkMemoryAllocator_blockAlloc_unsigned_char(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((hkMemoryAllocator*)((__int64)(self)))->s1();
    return;
}
}   // namespace ns_hkMemoryAllocator_blockAlloc_unsigned_char

// @f4 0x1416e5300  Havok/common/base/memory/allocator/hkMemoryAllocator.h:223
namespace ns_hkMemoryAllocator_blockFree_unsigned_char {
struct hkMemoryAllocator {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void hkMemoryAllocator_blockFree_unsigned_char(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((hkMemoryAllocator*)((__int64)(self)))->s2();
    return;
}
}   // namespace ns_hkMemoryAllocator_blockFree_unsigned_char

// @f4 0x1416e5310  Havok/common/base/container/array/hkArrayUtil.inl:15
// Does nothing (an empty override or callback).
void hkArrayUtil_construct_hkAabb16()
{
}

// @f4 0x1416e5320  Havok/common/base/container/bitfield/hkBitField.inl:578
// The source array.  src: reasoned name
struct Src
{
    uint32_t* data;    // +0x00
    int32_t   count;   // +0x08
};

// The destination array.  src: reasoned name
struct Dst
{
    uint32_t* data;      // +0x00
    int32_t   capacity;  // +0x08
};

// Copies up to the destination's capacity of dwords.  src: reasoned name
void hkBitFieldBase_copy(Dst* dst, Src* src)
{
    int32_t count = src->count;
    if (dst->capacity < count)
        count = dst->capacity;

    uint32_t* s = src->data;
    uint32_t* d = dst->data;
    if (count <= 0)
        return;

    uint64_t n = (uint32_t)count;
    do
    {
        *d++ = *s++;
    } while (--n);
}

// @f4 0x1416e5360  Havok/common/base/container/array/hkArrayUtil.inl:66
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hknpBodyManager_ScheduledBodyChange()
{
}

// @f4 0x1416e5370  Havok/common/base/container/array/hkArrayUtil.inl:66
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hkAabb16()
{
}

// @f4 0x1416e5380  Havok/common/base/container/array/hkArrayUtil.inl:61
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hknpBody()
{
}

// @f4 0x1416e5390  Havok/common/base/memory/router/hkMemoryRouter.h:304
namespace ns_hkAlignedAllocate_hknpBody {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext {
    char unk00[0x58];
    void* allocator;  // 58
};

void* hkMemoryRouter_alignedAlloc(void* allocator, unsigned int size, unsigned int alignment);

// src: Windows import (TlsGetValue); allocates count 144-byte items with the alignment from this thread allocator. Name unknown.
void* hkAlignedAllocate_hknpBody(unsigned int alignment, unsigned int numberOfObjects)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return hkMemoryRouter_alignedAlloc(context->allocator, numberOfObjects * 144, alignment);
}
}   // namespace ns_hkAlignedAllocate_hknpBody

// @f4 0x1416e53d0  Havok/common/base/memory/router/hkMemoryRouter.h:312
namespace ns_hkAlignedDeallocate_hknpBody {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void hkAlignedDeallocate_hknpBody(void* ptr) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(r->m_heap, ptr);
}
}   // namespace ns_hkAlignedDeallocate_hknpBody

// @f4 0x1416e5400  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBlockAlloc_unsigned_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void* blockAlloc(unsigned int size);
};

struct ThreadContext {
    char unk00[0x58];
    hkMemoryAllocator* allocator;  // 58
};

// src: Windows import (TlsGetValue); allocates the size from this thread allocator (slot 1). Name unknown.
void* hkMemHeapBlockAlloc_unsigned_char(unsigned int n)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->allocator->blockAlloc(n);
}
}   // namespace ns_hkMemHeapBlockAlloc_unsigned_char

// @f4 0x1416e5430  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBlockFree_unsigned_char {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsBlock {
    uint8_t unk00[0x58];
    void* unk58;
};

extern "C" void hkMemHeapBlockFree_unsigned_char(void* t, uint32_t n)
{
    TlsBlock* tls = static_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void** obj = static_cast<void**>(tls->unk58);
    void** vtable = static_cast<void**>(*obj);
    typedef void (*Func)(void*, void*, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[2]);
    func(obj, t, n);
}
}   // namespace ns_hkMemHeapBlockFree_unsigned_char

// @f4 0x1416e5570  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_ctor_ushort {
// The table this map is built from.  src: reasoned name
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// Builds the map storage for the given bucket count.  src: reasoned name
extern "C" void hkMapBase_reserve_ushort(void* pMap, void* pTable, uint32_t uiCount);

// The map object.  src: reasoned name
struct Map
{
    void* m_pData;       // 0x00
    uint32_t m_uiSize;   // 0x08
    uint32_t m_uiIndex;  // 0x0c

    Map(int32_t iBucketCount);
};

Map::Map(int32_t nelem) : m_pData(NULL), m_uiSize(0), m_uiIndex(0xFFFFFFFF)
{
    if (nelem != 0)
        hkMapBase_reserve_ushort(this, hkContainerHeapAllocator_s_alloc, nelem);
}
}   // namespace ns_hkMap_ctor_ushort

// @f4 0x1416e55c0  Havok/common/base/container/pointermap/hkMap.cxx:33
namespace ns_hkMapBase_ctor_ushort {
void hkMapBase_init_ushort(void* apThis);

void* hkMapBase_ctor_ushort(void* apThis)
{
	hkMapBase_init_ushort(apThis);
	return apThis;
}
}   // namespace ns_hkMapBase_ctor_ushort

// @f4 0x1416e5620  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpBodyManager {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hknpBodyManager(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hknpBodyManager

// @f4 0x1416e5680  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator
{
    virtual void Reserved00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* memory, uint32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct SixteenByteArray
{
    void* data;
    uint32_t size;
    uint32_t capacityAndFlags; // low 30 bits: capacity in elements; top bit: storage not owned

    void hkArray_hkAabb16_hkContainerHeapAllocator_dtor();
};

// Empties the array and releases its storage when it owns it.
void SixteenByteArray::hkArray_hkAabb16_hkContainerHeapAllocator_dtor()
{
    size = 0;
    if (static_cast<int32_t>(capacityAndFlags) >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Free(data, (capacityAndFlags & 0x3fffffff) * 16);
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_dtor

// @f4 0x1416e56e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_dtor {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_dtor

// @f4 0x1416e5790  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_operator_new_ushort {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkMapBase_operator_new_ushort()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_operator_new_ushort

// @f4 0x1416e57f0  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_operator_delete_ushort {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkMapBase_operator_delete_ushort(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkMapBase_operator_delete_ushort

// @f4 0x1416e5850  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct hkMemoryAllocator {
 virtual void slot0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hknpBodyManager_ScheduledBodyChange_clearAndDeallocate(hkMemoryAllocator& memory);
};
void Buffer::hkArrayBase_hknpBodyManager_ScheduledBodyChange_clearAndDeallocate(hkMemoryAllocator& alloc) {
 used=0;
 if((capacityFlags&0x80000000)==0) alloc.returnStorage(storage,(capacityFlags&0x3fffffff)*12);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hknpBodyManager_ScheduledBodyChange_clearAndDeallocate

// @f4 0x1416e58a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkAabb16_clearAndDeallocate {

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    hkAabb16* data;
    int count;
    int capacity;
    void hkArrayBase_hkAabb16_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkAabb16_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(hkAabb16));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkAabb16_clearAndDeallocate

// @f4 0x1416e5900  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpBody_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct hkMemoryAllocator {
 virtual void slot0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hknpBody_clearAndDeallocate(hkMemoryAllocator& memory);
};
void Buffer::hkArrayBase_hknpBody_clearAndDeallocate(hkMemoryAllocator& alloc) {
 used=0;
 if((capacityFlags&0x80000000)==0) alloc.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hknpBody_clearAndDeallocate

// @f4 0x1416e5950  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkAabb16_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkAabb16_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkAabb16_reserve

// @f4 0x1416e59c0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkAabb16_setSize {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArrayBase_hkAabb16_setSize(hkArray16* self, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArrayBase_hkAabb16_setSize

// @f4 0x1416e5b50  Havok/common/base/container/pointermap/hkMap.cxx:56
void hkMapBase_clear_ushort(int64_t *self)

{

  int value1;

  int64_t index;

  int64_t value3;

  value1 = *(int *)((int64_t)self + 0xc) + 1;

  value3 = (int64_t)value1;

  if (0 < value1) {

    index = 0;

    do {

      *(uint16_t *)(index + *self) = 0xffff;

      value3 = value3 + -1;

      index = index + 0x10;

    } while (value3 != 0);

  }

  *(uint32_t *)(self + 1) = *(uint32_t *)(self + 1) & 0x80000000;

  return;

}

// @f4 0x1416e5b90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpBodyManager {
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

// Array of 12-byte elements; the top bit of the capacity marks storage it does not own.
struct LocalArray {
    void* data;
    uint32_t size;
    uint32_t capacity;

    void FreeBuffer() {
        if (!(capacity & 0x80000000)) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Deallocate(data, (capacity & 0x3fffffff) * 12);
        }
        data = 0;
        capacity = 0x80000000;
    }

    void hkArray_clearAndDeallocate_hknpBodyManager();
};

// Empties the array and releases its buffer when it owns one.
void LocalArray::hkArray_clearAndDeallocate_hknpBodyManager()
{
    size = 0;
    FreeBuffer();
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpBodyManager

// @f4 0x1416e5bf0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkAabb16_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1416e5c50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_clearAndDeallocate {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_hknpBody_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1416e5cb0  Havok/common/base/container/pointermap/hkMap.cxx:67
namespace ns_hkMapBase_clearAndDeallocate_ushort {
extern "C" void hkMapBase_clear_ushort(void* self);

struct Cls {
    void* data;
    uint32_t flags;
    uint32_t count;
};

extern "C" void hkMapBase_clearAndDeallocate_ushort(Cls* self, void* alloc)
{
    hkMapBase_clear_ushort(self);
    if ((self->flags & 0x80000000U) == 0) {
        uint32_t count = self->count + 1;
        void** vtbl = *reinterpret_cast<void***>(alloc);
        void* data = self->data;
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[2]);
        fn(alloc, data, count << 4);
    }
    self->count = 0xFFFFFFFFU;
    self->data = nullptr;
    self->flags = 0;
}
}   // namespace ns_hkMapBase_clearAndDeallocate_ushort

// @f4 0x1416e5da0  Havok/common/base/container/pointermap/hkMap.cxx:149
namespace ns_hkMapBase_findKey_ushort {
struct Cls {
    uint8_t* data;
    uint32_t unk08;
    int32_t count;
};

extern "C" int64_t hkMapBase_findKey_ushort(Cls* self, uint16_t key)
{
    int32_t count = self->count;
    uint16_t k = key;
    if (count <= 0) {
        return static_cast<int64_t>(count + 1);
    }
    uint8_t* data = self->data;
    uint32_t idx = (static_cast<uint32_t>(key) >> 4) * 0x9e3779b1U;
    idx &= static_cast<uint32_t>(count);
    for (;;) {
        uint16_t slot = *reinterpret_cast<uint16_t*>(data + static_cast<uint64_t>(idx) * 16);
        if (slot == 0xffff) {
            return static_cast<int64_t>(count + 1);
        }
        if (slot == k) {
            return static_cast<int64_t>(idx);
        }
        idx = (idx + 1) & static_cast<uint32_t>(count);
    }
}
}   // namespace ns_hkMapBase_findKey_ushort

// @f4 0x1416e5e00  Havok/common/base/container/pointermap/hkMap.cxx:167
namespace ns_hkMapBase_findOrInsertKey_ushort {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1416e5e00
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

template Dummy* hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::findOrInsertKey(hkMemoryAllocator& alloc, unsigned short key, hknpBodyManager::PropertyBuffer* def);
}   // namespace ns_hkMapBase_findOrInsertKey_ushort

// @f4 0x1416e5ec0  Havok/common/base/container/pointermap/hkMap.cxx:200
namespace ns_hkMapBase_get_ushort {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1416e5ec0
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

template hkResult hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::get(unsigned short key, hknpBodyManager::PropertyBuffer** out) const;
}   // namespace ns_hkMapBase_get_ushort

// @f4 0x1416e6080  Havok/common/base/container/pointermap/hkMap.cxx:212
struct HashEntry {
    uint16_t key;
    uint8_t pad02[6];
    void* value;
};

struct HashTable {
    void* hkMapBase_getWithDefault_ushort(uint16_t key, void* defaultValue) const;

    HashEntry* entries;
    uint32_t unk08;
    int32_t mask;
};

// Returns the value stored for key, or defaultValue.
void* HashTable::hkMapBase_getWithDefault_ushort(uint16_t key, void* defaultValue) const {
    if (mask > 0) {
        uint32_t index = ((key >> 4) * 0x9e3779b1) & mask;
        uint16_t current = entries[index].key;
        while (current != 0xffff) {
            if (current == key) {
                return entries[index].value;
            }
            index = (index + 1) & mask;
            current = entries[index].key;
        }
    }
    return defaultValue;
}

// @f4 0x1416e6110  Havok/common/base/container/pointermap/hkMap.h:125
namespace ns_hkMapBase_hasKey_ushort {
uint64_t hkMapBase_findKey_ushort(uint64_t, uint32_t);

uint64_t hkMapBase_hasKey_ushort(uint64_t arg1, uint64_t arg2, uint64_t key)
{
    const uint64_t callResult1 = hkMapBase_findKey_ushort(arg1, static_cast<uint32_t>(static_cast<uint16_t>(key)));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)) <= static_cast<int32_t>(value2));
    return arg2;
}
}   // namespace ns_hkMapBase_hasKey_ushort

// @f4 0x1416e6150  Havok/common/base/container/pointermap/hkMap.cxx:39
namespace ns_hkMapBase_init_ushort {
struct Entry
{
    uint16_t unknown000;
    uint8_t unknown002[0xe];
};

struct Result
{
    Entry* entries;
    uint32_t unknown008;
    uint32_t unknown00c;
};

void hkMapBase_init_ushort(Result* result, Entry* ptr, uint32_t sizeInBytes)
{
    int32_t count = sizeInBytes >> 4;
    result->entries = ptr;
    result->unknown008 = 0x80000000;
    uint64_t remaining = count;
    result->unknown00c = count - 1;
    if (count > 0)
    {
        uint64_t index = 0;
        do
        {
            result->entries[index].unknown000 = 0xffff;
            ++index;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_hkMapBase_init_ushort

// @f4 0x1416e61a0  Havok/common/base/container/pointermap/hkMap.cxx:87
namespace ns_hkMapBase_insert_ushort {
// Reference: FNV hkarrayutil.cpp open-addressed map insertion; target ushort keys and 64-bit values.
struct Allocator;
struct Entry {unsigned short key,field2;unsigned int field4;unsigned __int64 value;};
struct Map {Entry* entries;int countFlags,mask;void hkMapBase_resizeTable_ushort(int*,Allocator&,int);int hkMapBase_insert_ushort(Allocator&,unsigned short,unsigned __int64);};
int Map::hkMapBase_insert_ushort(Allocator& alloc,unsigned short key,unsigned __int64 val){int count=countFlags&0x7fffffff;if(count+count>mask){int result;hkMapBase_resizeTable_ushort(&result,alloc,mask+mask+2);}unsigned int i;int newKey=1;for(i=((unsigned int)(key>>4)*0x9e3779b1)&mask;entries[i].key!=0xffff;i=(i+1)&mask){if(entries[i].key==key){newKey=0;break;}}countFlags+=newKey;entries[i].key=key;entries[i].value=val;return newKey;}
}   // namespace ns_hkMapBase_insert_ushort

// @f4 0x1416e6270  Havok/common/base/container/pointermap/hkMap.cxx:371
namespace ns_hkMapBase_isOk_ushort {


// src: Havok (hkMapBase<KEY, VAL, OPS>, open-addressing hash map)
template <typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool isOk() const;

    Pair* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

template <typename KEY, typename VAL, typename OPS>
// Walks the table: counts the used slots and checks every key can be found again from its hash slot.
hkBool hkMapBase<KEY, VAL, OPS>::isOk() const
{
    int count = 0;
    int i;
    for (i = 0; i <= m_hashMod; ++i)
        count += OPS::isValid(m_elem[i].key);

    for (i = 0; i <= m_hashMod; ++i)
    {
        if (OPS::isValid(m_elem[i].key))
        {
            unsigned j = OPS::hash(m_elem[i].key, m_hashMod);
            while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                j = (j + 1) & m_hashMod;
        }
    }
    return true;
}

// src: PC_PDB_2019 (hknpBodyManager::PropertyBuffer)
class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

// src: PC_PDB_2019 0x1416e6270
template hkBool hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::isOk() const;
}   // namespace ns_hkMapBase_isOk_ushort

// @f4 0x1416e6360  Havok/common/base/container/pointermap/hkMap.cxx:304
namespace ns_hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_hkMapOperations {
// The container this function works on: an open-addressed table whose buckets are 16 bytes
// (a 16-bit key at +0, where 0xffff marks an empty bucket, and a payload at +8), with an
// entry count at +8 and the bucket mask at +0xC. Both helpers reach for those fields, and
// this function compares the lookup's result against the mask. Modelling: nothing in the
// executable names this type, the pack carries no class, and only the fields used here are
// declared.
struct KeyTable
{
    void* entries;
    int count;
    int mask;
};

// Finds the bucket holding a key. The helper widens its answer to 64 bits on the path where
// the key is absent, which is why the bucket is carried around at that width here, and it
// answers with one past the last bucket index when there is no such key.
unsigned long long hkMapBase_findKey_ushort(KeyTable* table, unsigned short key);

// Takes the entry in the given bucket out of the table, closing the gap behind it. The
// caller hands the bucket over at the full width of the lookup's answer; inside, only the
// low 32 bits are used as an index.
void hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_Dummy(KeyTable* table, unsigned long long bucket);

// Removes a key from the table and reports through the caller's word whether the key was
// missing: 0 once the entry has been taken out, 1 when there was nothing to remove. The
// caller's word is also what comes back.
//
// src: hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_hkMapOperations - nothing in the executable names it: no symbol at this address, no
// string or fourcc loaded here, no vtable pointing at it, and its only caller is unnamed too.
unsigned int* hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_hkMapOperations(KeyTable* table, unsigned int* report, unsigned short key)
{
    unsigned long long bucket = hkMapBase_findKey_ushort(table, key);
    if ((int)bucket <= table->mask)
    {
        hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_Dummy(table, bucket);
        *report = 0;
        return report;
    }

    *report = 1;
    return report;
}
}   // namespace ns_hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_hkMapOperations

// @f4 0x1416e63c0  Havok/common/base/container/pointermap/hkMap.cxx:236
namespace ns_hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_Dummy {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1416e63c0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer;
};

template void hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::remove(Dummy* it);
}   // namespace ns_hkMapBase_remove_ushort_hknpBodyManager_PropertyBuffer_Dummy

// @f4 0x1416e64b0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hknpBodyId_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 4);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_reserve

// @f4 0x1416e6520  Havok/common/base/container/pointermap/hkMap.cxx:316
void* hkMapBase_resizeTable_ushort(void* a1, int* out, void* a2, int cap);

void* hkMapBase_reserve_ushort(void* self, void* alloc, int numElements)
{
    int n = numElements * 2;
    int cap = 8;
    while (cap < n)
        cap *= 2;
    int out;
    return hkMapBase_resizeTable_ushort(self, &out, alloc, cap);
}

// @f4 0x1416e6550  Havok/common/base/container/pointermap/hkMap.cxx:328
namespace ns_hkMapBase_resizeTable_ushort {
// src: PC_PDB_2019 0x1416e6550 hkMapBase<u16,PropertyBuffer*,...>::resizeTable
struct hkResult { int res; };
struct hkMemoryAllocator;
struct hkAllocVT { void* v0; void* (*bufAlloc)(hkMemoryAllocator*, int); void (*bufFree)(hkMemoryAllocator*, void*, int); };
struct hkMemoryAllocator { hkAllocVT* vt; };
struct hkPair { uint16_t key; uint64_t value; };
struct hkMapU16 { hkPair* m_elem; int m_numElems; int m_hashMod; };
void hkMapBase_insert_ushort(hkMapU16* self, hkMemoryAllocator* alloc, uint16_t key, uint64_t value);
hkResult* hkMapBase_resizeTable_ushort(hkMapU16* self, hkResult* ret, hkMemoryAllocator* alloc, int newcap)
{
  int flags = self->m_numElems;
  int hashMod = self->m_hashMod;
  hkPair* oldElem = self->m_elem;
  int cap = newcap > 8 ? newcap : 8;
  int numElems = flags & 0x80000000;
  int oldcap = hashMod + 1;
  hkPair* e = (hkPair*)alloc->vt->bufAlloc(alloc, cap * 16);
  if (!e) { ret->res = 1; return ret; }
  self->m_elem = e;
  for (int i = 0; i < cap; i++) self->m_elem[i].key = 0xffff;
  self->m_numElems = 0;
  self->m_hashMod = cap - 1;
  for (int i = 0; i < oldcap; i++) {
    if (oldElem[i].key != 0xffff) hkMapBase_insert_ushort(self, alloc, oldElem[i].key, oldElem[i].value);
  }
  if (!numElems) alloc->vt->bufFree(alloc, oldElem, oldcap * 16);
  ret->res = 0;
  return ret;
}
}   // namespace ns_hkMapBase_resizeTable_ushort

// @f4 0x1416e66b0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkAabb16_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hkAabb16_hkContainerHeapAllocator_setSize

// @f4 0x1416e6710  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_setSize_hknpBodyManager {
struct hkStringPtr {
    void* m_stringAndFlag;
};

struct hkArray {
    hkStringPtr* data;        // 0x00
    int32_t size;                // 0x08
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, hkArray* self, int newCapacity, int elemSize);
void hkStringPtr_ctor_2(hkStringPtr* self, const hkStringPtr* other) throw();
void hkStringPtr_dtor(hkStringPtr* self) throw();

void hkArray_hkStringPtr_hkContainerHeapAllocator_setSize(hkArray* self, int newSize, const hkStringPtr* fill)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int grown = capacity * 2;
        int newCapacity = newSize < grown ? grown : newSize;
        uint32_t result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, self, newCapacity, 8);
    }
    int last = self->size - newSize - 1;
    hkStringPtr* tail = self->data + newSize;
    for (int i = last; i >= 0; --i)
        hkStringPtr_dtor(&tail[i]);
    int oldSize = self->size;
    int count = newSize - oldSize;
    hkStringPtr* e = self->data + oldSize;
    if (count > 0) {
        uint64_t n = (uint32_t)count;
        do {
            if (e)
                hkStringPtr_ctor_2(e, fill);
            ++e;
            --n;
        } while (n != 0);
    }
    self->size = newSize;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_setSize_hknpBodyManager

// @f4 0x1416e67e0  Havok/common/base/container/pointermap/hkMap.cxx:124
namespace ns_hkMapBase_tryInsert_ushort {
struct hknpBodyManager { struct PropertyBuffer; };

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    unsigned int tryInsert(hkMemoryAllocator& alloc, K key, V val, hkResult& res);
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    void* m_elem;
    unsigned int m_numElems;
    unsigned int m_hashMod;
};


// src: PC_PDB_2019 0x1416e67e0
template <>
unsigned int hkMapBase<unsigned short, hknpBodyManager::PropertyBuffer*, hkMapOperations<unsigned short> >::tryInsert(hkMemoryAllocator& alloc, unsigned short key, hknpBodyManager::PropertyBuffer* val, hkResult& res)
{
    if ((int)((m_numElems & 0x7fffffff) * 2) > (int)m_hashMod)
    {
        res = resizeTable(alloc, m_hashMod * 2 + 2);
        if (res.m_enum != 0)
            return 0;
    }
    else
        res.m_enum = 0;
    return insert(alloc, key, val);
}
}   // namespace ns_hkMapBase_tryInsert_ushort
