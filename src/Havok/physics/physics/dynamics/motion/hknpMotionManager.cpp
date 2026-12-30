// Functions of Havok/physics/physics/dynamics/motion/hknpMotionManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <new>
#include "shared/HashSlot.h"
#include "shared/StackAlloc.h"
#include "shared/ValueBuffer.h"
#include "hknpCollisionTypes.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSignal2.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hkSlot.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpSimulation.h"
#include "hknpSolverInfo.h"
#include "shared/hknpStepInput.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkArr.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hknpActionManager.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyQualityIdBaseDiscriminant.h"
#include "types/hknpBroadPhaseConfig.h"
#include "types/hknpCollisionCacheManager.h"
#include "types/hknpCollisionDispatcher.h"
#include "types/hknpCollisionQueryDispatcherBase.h"
#include "types/hknpConstraint.h"
#include "types/hknpConstraintAtomSolver.h"
#include "types/hknpConstraintCinfo.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpDeactivationManager.h"
#include "types/hknpEventDispatcher.h"
#include "types/hknpInternalCommandProcessor.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"
#include "types/hknpMaterialLibrary.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesIdBaseDiscriminant.h"
#include "types/hknpMotionPropertiesLibrary.h"
#include "types/hknpNullShapeTagCodec.h"
#include "types/hknpPostCollideTask.h"
#include "types/hknpPostSolveTask.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpSimulationContext.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpSpaceSplitter.h"
#include "types/hknpWorldSignals.h"

// @f4 0x14175eb10  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:29
namespace ns_hknpMotionManager_MotionIterator_ctor {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


struct hknpMotionManager
{
    uint8_t unknown000[8];
    hknpMotion* motions;
    uint8_t unknown010[0x1c];
    uint32_t count;
};

class MotionIterator
{
public:
    const hknpMotionManager* motionManager;
    uint32_t index;
};

MotionIterator* hknpMotionManager_MotionIterator_ctor(MotionIterator* object, const hknpMotionManager& manager)
{
    object->motionManager = &manager;
    object->index = 1;
    if (manager.count >= 1)
    {
        while (object->index <= manager.count)
        {
            int64_t slot = static_cast<int32_t>(object->index);
            if (manager.motions[slot].m_spaceSplitterWeight != 0)
                return object;
            uint32_t next = static_cast<uint32_t>(slot + 1);
            object->index = next;
        }
    }
    object->index = 0x7fffffff;
    return object;
}
}   // namespace ns_hknpMotionManager_MotionIterator_ctor

// @f4 0x14175eb70  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:41
struct Bounds
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

Bounds* hknpMotionManager_ctor(Bounds* bounds)
{
    uint32_t zero = 0;
    bounds->unk14 = 0x80000000;
    memset(&bounds->unk08, zero, 12);
    bounds->unk1c = 0x7fffffff;
    bounds->unk20 = 0x7fffffff;
    memset(&bounds->unk28, zero, 20);
    bounds->unk3c = 0x80000000;
    return bounds;
}

// @f4 0x14175ece0  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:48
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotionManager_initialize {
#define g_vectorfConstants g_vectorfConstants_2

class hknpBodyManager;
class hknpSpaceSplitter {
public:
  void *m_vtable;
  hkArray<unsigned> m_linksSortedForMultithreadedSolving;
  unsigned m_type;
  int m_numGridCells;
};
class hknpMotionManager {
public:
  struct CellData {
    hkArray<hknpMotionId> m_solverIdToMotionId;
  };
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  hkBool m_motionBufferIsUserOwned;
  unsigned m_firstFreeMotionId, m_firstMarkedMotionId, m_numAllocatedMotions,
      m_numMarkedMotions, m_peakMotionIndex;
  hkArray<CellData> m_activeMotionGrid;
  hkBool m_isLocked;
  hkBool relocateMotionBuffer(hknpMotion *, unsigned);
  void initialize(hknpMotion *, int, hknpBodyManager *, hknpSpaceSplitter &);
};
// src: PC_PDB_2019 0x14175ece0
void hknpMotionManager::initialize(hknpMotion *userMotionBuffer, int capacity,
                                   hknpBodyManager *bodyManager,
                                   hknpSpaceSplitter &splitter) {
  m_bodyManager = bodyManager;
  relocateMotionBuffer(userMotionBuffer, capacity);
  hknpMotion &motion = m_motions[0];
  hkString::memClear16(&motion, sizeof(motion) / 16);
  motion.m_orientation.setIdentity();
  motion.m_cellIndex = 255;
  motion.m_motionPropertiesId = hknpMotionPropertiesId(0);
  m_motions[0].m_spaceSplitterWeight = 1;
  int cells = splitter.m_numGridCells;
  m_activeMotionGrid.setSize(cells);
  for (int i = 0; i < cells; ++i) {
    hkArray<hknpMotionId> &ids = m_activeMotionGrid[i].m_solverIdToMotionId;
    ids.reserve(4 * capacity / cells);
    ids.pushBack(hknpMotionId(0));
  }
  m_firstFreeMotionId = 1;
  m_numAllocatedMotions = 1;
  m_numMarkedMotions = 0;
  m_peakMotionIndex = 0;
  m_isLocked = false;
}
}   // namespace ns_hknpMotionManager_initialize
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14175f280  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:374
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionManager_initializeMotion {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?initializeMotion@hknpMotionManager@@QEBAXPEIAVhknpMotion@@AEBUhknpMotionCinfo@@AEBVhknpSpaceSplitter@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Motion/hknpMotionManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkCriticalSection;
class hkIntSpaceUtil;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpCollisionFilter;
class hknpConstraintManager;
class hknpDynamicSpaceSplitter;
class hknpGridSpaceSplitter;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpStepInput;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
class hknpMotionManager
{
public:
	struct CellData;
	void initializeMotion(hknpMotion * __restrict motion, hknpMotionCinfo const & motionCinfo, hknpSpaceSplitter const & spaceSplitter) const;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};
struct hknpSolverIdDiscriminant
{
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};
class hknpSpaceSplitter : public hkBaseObject
{
public:
	struct Link;
	hkArray<hknpSpaceSplitter::Link,hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
	hkPadSpu<unsigned int> m_type;
	hkPadSpu<int> m_numGridCells;
	hkPadSpu<int> m_numLinks;
};
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(hkVector4f const & pos, int * cellOut) const;
	int m_totalPopulation;
	int m_populationCount[16];
	hkVector4f m_clusterCenters[16];
};
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(hkVector4f const & pos, int * cellOut) const;
	hkVector4f m_origin;
	hkSimdFloat32 m_shiftAxis0;
	hkSimdFloat32 m_shiftAxis1;
	hkVector4f m_axis0;
	hkVector4f m_axis1;
	hkPadSpu<int> m_numSplits;
	hkPadSpu<int> m_splitMask;
};
void hknpMotionManager::initializeMotion(hknpMotion * __restrict motion, hknpMotionCinfo const & motionCinfo, hknpSpaceSplitter const & spaceSplitter) const
{
    motion->m_centerOfMassAndMassFactor.setXYZ(motionCinfo.m_centerOfMassWorld);
    motion->m_orientation = motionCinfo.m_orientation;
    hkVector4f inertia;
    inertia = motionCinfo.m_inverseInertiaLocal;
    inertia.setW(motionCinfo.m_inverseMass);
    inertia.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(motion->m_inverseInertia);
    hkSimdFloat32 massFactor; massFactor.setFromFloat(motionCinfo.m_massFactor);
    motion->m_centerOfMassAndMassFactor.setW(massFactor);
    motion->m_maxLinearAccelerationDistancePerStep.set<true>(motionCinfo.m_maxLinearAccelerationDistancePerStep);
    hknpMotionPropertiesId propsId = motionCinfo.m_motionPropertiesId;
    if (propsId.value() == 0xffff)
        propsId = hknpMotionPropertiesId(1);
    motion->m_motionPropertiesId = propsId;
    hkVector4f angVel;
    angVel.setRotatedInverseDir(motion->m_orientation, motionCinfo.m_angularVelocity);
    unsigned int type = spaceSplitter.m_type;
    motion->m_linearVelocity.setXYZ_0(motionCinfo.m_linearVelocity);
    motion->m_angularVelocity.setXYZ_0(angVel);
    motion->m_maxRotationToPreventTunneling.set<true>(motionCinfo.m_maxRotationToPreventTunneling);
    motion->m_previousStepLinearVelocity.setZero();
    motion->m_previousStepAngularVelocity.setZero();
    motion->m_linearVelocityCage[0].setZero(); motion->m_linearVelocityCage[1].setZero(); motion->m_linearVelocityCage[2].setZero(); motion->m_integrationFactor.setZero();
    motion->m_firstAttachedBodyId = hknpBodyId(0x7fffffff);
    int cellIdx = 0;
    int cell = 0;
    if (type)
    {
        if (type == 1)
        {
            ((const hknpDynamicSpaceSplitter&)spaceSplitter).getCellIdxImpl(motion->m_centerOfMassAndMassFactor, &cellIdx);
            cell = cellIdx;
        }
        else if (type == 2)
        {
            ((const hknpGridSpaceSplitter&)spaceSplitter).getCellIdxImpl(motion->m_centerOfMassAndMassFactor, &cellIdx);
            cell = cellIdx;
        }
    }
    motion->m_cellIndex = (hkUint8)cell;
    motion->m_solverId = hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant>(0x7fffffff);
    motion->m_spaceSplitterWeight = 1;
}

}   // namespace ns_hknpMotionManager_initializeMotion
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175f400  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:289
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotionManager_markMotionForDeletion {
#define g_vectorfConstants g_vectorfConstants_2
struct hknpMotionIdBaseDiscriminant;
struct hknpSolverIdDiscriminant;
struct MotionPropertiesIdTag; struct hknpMotion {
 hknpMotionId m_nextFreeId;unsigned field04;unsigned __int64 field08;
 hkQuaternionf m_orientation;unsigned __int64 field20;unsigned field28;
 hkHandle<unsigned,0x7fffffff,hknpSolverIdDiscriminant> m_solverId;
 unsigned __int64 field30;hknpMotionPropertiesId m_motionPropertiesId;unsigned short field3a,field3c;
 unsigned char m_cellIndex,m_spaceSplitterWeight;
 hkVector4f m_linearVelocity,m_angularVelocity,m_previousStepLinearVelocity,m_previousStepAngularVelocity;
};
class hknpBodyManager;
class hknpMotionManager {public:
 hknpBodyManager* m_bodyManager;hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
 hkBool m_motionBufferIsUserOwned;hknpMotionId m_firstFreeMotionId,m_firstMarkedMotionId;
 unsigned m_numAllocatedMotions,m_numMarkedMotions,m_peakMotionIndex;
 void markMotionForDeletion(hknpMotionId);
};
// src: PC_PDB_2019 0x14175f400
void hknpMotionManager::markMotionForDeletion(hknpMotionId id){
 hknpMotion& motion=m_motions[int(id.value())];
 hkString::memSet16(&motion,&hkVector4f::getZero(),sizeof(hknpMotion)/16);
 const hkQuaternionf identity=hkQuaternionf::getIdentity();
 motion.m_cellIndex=0xff;motion.m_spaceSplitterWeight=0;
 motion.m_orientation=identity;
 motion.m_motionPropertiesId=hknpMotionPropertiesId(0);
 motion.m_solverId=hkHandle<unsigned,0x7fffffff,hknpSolverIdDiscriminant>::invalid();
 motion.m_nextFreeId=m_firstMarkedMotionId;
 m_firstMarkedMotionId=id;
 ++m_numMarkedMotions;
}
}   // namespace ns_hknpMotionManager_markMotionForDeletion
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14175f480  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:308
namespace ns_hknpMotionManager_deleteMarkedMotions {
struct MotionIdTag;typedef hkHandle<int,0x7fffffff,MotionIdTag> hknpMotionId; struct hknpMotion {hknpMotionId m_nextFreeId;unsigned field04;unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78;};
class hknpBodyManager;
class hknpMotionManager {public:hknpBodyManager* m_bodyManager;hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;hkBool m_motionBufferIsUserOwned;hknpMotionId m_firstFreeMotionId,m_firstMarkedMotionId;unsigned m_numAllocatedMotions,m_numMarkedMotions,m_peakMotionIndex;int deleteMarkedMotions();};
// src: PC_PDB_2019 0x14175f480
int hknpMotionManager::deleteMarkedMotions(){hknpMotionId index=m_firstMarkedMotionId;unsigned count=m_numMarkedMotions;if(index.isValid()){hknpMotionId next=m_motions[index.value()].m_nextFreeId;while(next.isValid()){index=next;next=m_motions[index.value()].m_nextFreeId;}m_motions[index.value()].m_nextFreeId=m_firstFreeMotionId;m_firstFreeMotionId=m_firstMarkedMotionId;m_firstMarkedMotionId=hknpMotionId::invalid();m_numAllocatedMotions-=m_numMarkedMotions;m_numMarkedMotions=0;}return count;}
}   // namespace ns_hknpMotionManager_deleteMarkedMotions

// @f4 0x14175f500  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:345
namespace ns_hknpMotionManager_rebuildFreeList {
// src: PC_PDB_2019 0x14175f500


struct hknpMotion
{
    hknpMotionId m_link;
    unsigned char m_motionState[124];
};

class hknpBodyManager;
class hknpMotionManager
{
public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;

    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    class CellData;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;

    void rebuildFreeList();
};

namespace hkAlgorithm
{
    template <typename T> class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a.m_value < b.m_value; }
    };
    template <typename T, typename LESS>
    void __cdecl quickSortRecursive(T* elems, int first, int last, LESS less);
    template <typename T, typename LESS>
    inline void quickSort(T* values, int count, LESS comparator) {
        if (count > 1) quickSortRecursive(values, 0, count - 1, comparator);
    }
}

void hknpMotionManager::rebuildFreeList()
{
    int numFreeSlots = m_motions.getCapacity() - m_numAllocatedMotions;
    hknpMotionId* freeIds = hkAllocateStack<hknpMotionId>(numFreeSlots);

    int numFree = 0;
    hknpMotionId id = m_firstFreeMotionId;
    if (id.m_value != 0x7fffffff) {
        hknpMotionId* out = freeIds;
        do {
            hknpMotionId* entry = out++;
            ++numFree;
            *entry = id;
            id = m_motions[id.m_value].m_link;
        } while (id.m_value != 0x7fffffff);
    }
    hkAlgorithm::quickSort(freeIds, numFree, hkAlgorithm::less<hknpMotionId>());

    m_firstFreeMotionId.m_value = 0x7fffffff;
    for (int i = numFree - 1; i >= 0; --i)
    {
        hknpMotionId current = freeIds[i];
        hknpMotion& motion = m_motions[current.m_value];
        motion.m_link = m_firstFreeMotionId;
        m_firstFreeMotionId = current;
    }

    hkDeallocateStack<hknpMotionId>(freeIds, numFreeSlots);
}
}   // namespace ns_hknpMotionManager_rebuildFreeList

// @f4 0x14175f640  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:242
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionManager_getMotionCinfo {
// src: PC_PDB_2019 0x14175f640, Havok 2014.1.0 (hkPlanarPrelude.h)
// target: ?getMotionCinfo@hknpMotionManager@@QEBAXUhknpMotionId@@AEAUhknpMotionCinfo@@@Z
// unit: -Ox -Ob1 -Oi -Ot -GF -MD -GS- -fp:fast -GR
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase { struct Block; }
namespace hkBlockStreamBase { class Stream; }
class hkCriticalSection;
class hkIntSpaceUtil;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpCollisionFilter;
class hknpConstraintManager;
struct hknpMotionCinfo;
class hknpMotionManager;
class hknpShapeManager;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpWorld;
struct hknpWorldCinfo;


class hknpMotionManager
{
public:
	struct CellData;
	void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo & cinfoOut) const;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};





struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};

void hknpMotionManager::getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& cinfoOut) const
{
	const hknpMotion& motion = m_motions[(int)motionId.value()];
	hknpMotionCinfo* __restrict out = &cinfoOut;
	out->m_angularVelocity._setRotatedDir(motion.m_orientation, motion.m_angularVelocity);
	out->m_centerOfMassWorld = motion.m_centerOfMassAndMassFactor;
	hkVector4f inertia;
	inertia.load<4>(motion.m_inverseInertia);
	out->m_inverseInertiaLocal = inertia;
	out->m_inverseMass = inertia.getComponent<3>();
	out->m_massFactor = motion.m_centerOfMassAndMassFactor.getComponent<3>();
	out->m_maxLinearAccelerationDistancePerStep = motion.m_maxLinearAccelerationDistancePerStep;
	out->m_maxRotationToPreventTunneling = motion.m_maxRotationToPreventTunneling;
	out->m_linearVelocity = motion.m_linearVelocity;
	out->m_motionPropertiesId = motion.m_motionPropertiesId;
	out->m_orientation = motion.m_orientation;
}
}   // namespace ns_hknpMotionManager_getMotionCinfo
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175f750  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:260
namespace ns_hknpMotionManager_calcNumActiveMotions {
struct hknpMotionIdDiscriminant;

class hknpMotionManager {
public:
    int calcNumActiveMotions() const;

private:
    struct CellData {
        hkArray<hknpMotionId> m_solverIdToMotionId;
    };

    unsigned char m_motionStorageState[0x30];
    hkArray<CellData> m_cellData;
};

// src: PC_PDB_2019 0x14175f750
int hknpMotionManager::calcNumActiveMotions() const
{
    int numActiveMotions = 0;
    for (int cellIndex = 0; cellIndex < m_cellData.getSize(); ++cellIndex) {
        numActiveMotions += m_cellData[cellIndex].m_solverIdToMotionId.getSize() - 1;
    }
    return numActiveMotions;
}
}   // namespace ns_hknpMotionManager_calcNumActiveMotions

// @f4 0x14175f840  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:469
namespace ns_hknpMotionManager_buildSolverIdToMotionIdMap {
// Building the solver id to motion id map: every grid cell with more than one active motion gets a range of solver
// ids padded to a multiple of four; slot 0 of each range and the padding hold the invalid motion id (0).

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hknpBodyManager;


struct hknpIdxRange
{
    hknpIdxRange(int start, int numElements) : m_start(start), m_numElements(numElements) {}

    int m_start;
    int m_numElements;
};

template <class T>
class hknpGrid
{
public:
    hkArray<T, ContainerHeap> m_entries;
};


class hknpMotionManager
{
public:
    struct CellData
    {
        hkArray<hknpMotionId, ContainerHeap> m_solverIdToMotionId;
    };

    int calcNumActiveMotions() const;
    void buildSolverIdToMotionIdMap(hknpGrid<hknpIdxRange>& cellIdxToGlobalSolverIdOut,
                                    hkArray<hknpMotionId, hkContainerHeapAllocator>& solverIdToMotionIdOut);

    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, ContainerHeap> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    hkUint32 m_numAllocatedMotions;
    hkUint32 m_numMarkedMotions;
    hkUint32 m_peakMotionIndex;
    hkArray<CellData, ContainerHeap> m_activeMotionGrid;
    hkBool m_isLocked;
};

// src: PC_PDB_2019 0x14175f840
void hknpMotionManager::buildSolverIdToMotionIdMap(hknpGrid<hknpIdxRange>& cellIdxToGlobalSolverIdOut,
                                                   hkArray<hknpMotionId, hkContainerHeapAllocator>& solverIdToMotionIdOut)
{
    const int numCells = m_activeMotionGrid.getSize();
    // reserve() through the array's own allocator type would name hkContainerHeapAllocator::s_alloc (not in the symbol
    // map); the base reserve with the allocator's placeholder is the same call.
    solverIdToMotionIdOut._reserve(hkContainerHeapAllocator_s_alloc, calcNumActiveMotions() + 4 * numCells);

    int solverId = 0;
    for (int cellIdx = 0; cellIdx < numCells; cellIdx++)
    {
        const CellData& cell = m_activeMotionGrid[cellIdx];
        const int numMotions = cell.m_solverIdToMotionId.getSize();
        if (numMotions > 1)
        {
            cellIdxToGlobalSolverIdOut.m_entries[cellIdx] = hknpIdxRange(solverId, numMotions);
            const int numPadded = (numMotions + 3) & ~3;
            hknpMotionId* dst = solverIdToMotionIdOut.expandByUnchecked(numPadded);
            dst[0].m_value = 0;
            int i = 1;
            for (; i < numMotions; i++)
                dst[i] = cell.m_solverIdToMotionId[i];
            for (; i < numPadded; i++)
                dst[i].m_value = 0;
            solverId += numPadded;
        }
        else
        {
            cellIdxToGlobalSolverIdOut.m_entries[cellIdx] = hknpIdxRange(solverId, 0);
        }
    }
}
}   // namespace ns_hknpMotionManager_buildSolverIdToMotionIdMap

// @f4 0x14175fd10  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:418
namespace ns_hknpMotionManager_addActiveMotion {
extern unsigned char hkContainerHeapAllocator_s_alloc[];



struct CellData {
    uint32_t* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
};

extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);

class hknpMotionManager {
public:
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    uint8_t pad00[0x30];
    CellData* m_activeMotionGrid;
    uint8_t pad38[0x28];
};

// src: PC_PDB_2019 0x14175fd10
void hknpMotionManager::addActiveMotion(hknpMotion& motion, hknpMotionId motionId)
{
    CellData* cell = &m_activeMotionGrid[motion.m_cellIndex];
    motion.m_solverId.m_value = cell->m_size;

    if (cell->m_size == (int)(cell->m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, cell, 4);
    }

    uint32_t* slot = &cell->m_data[cell->m_size];
    if (slot != 0)
    {
        *slot = motionId.m_value;
    }
    ++cell->m_size;
}
}   // namespace ns_hknpMotionManager_addActiveMotion

// @f4 0x14175fd80  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:436
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMotionManager_removeActiveMotion {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?removeActiveMotion@hknpMotionManager@@QEAAXAEAVhknpMotion@@UhknpMotionId@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Motion/hknpMotionManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, class T2> struct hkSignal3;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkCriticalSection;
class hkIntSpaceUtil;
struct hknpBodyCinfo;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpCollisionFilter;
class hknpConstraintManager;
struct hknpMotionCinfo;
class hknpMotionManager;
class hknpShapeManager;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
class hknpMotionManager
{
public:
	struct CellData;
	struct CellData
	{
		hkArray<hknpMotionId,hkContainerHeapAllocator> m_solverIdToMotionId;
	};
	void removeActiveMotion(hknpMotion & motion, hknpMotionId motionId);
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
void hknpMotionManager::removeActiveMotion(hknpMotion& motion, hknpMotionId motionId)
{
    hknpMotionManager::CellData& cell = m_activeMotionGrid[(int)motion.m_cellIndex];
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> solverId = motion.m_solverId;
    int last = cell.m_solverIdToMotionId.getSize() - 1;
    if (solverId.value() < (unsigned int)last)
    {
        hknpMotionId lastMotionId = cell.m_solverIdToMotionId[last];
        m_motions[(int)lastMotionId.value()].m_solverId = solverId;
        cell.m_solverIdToMotionId[(int)solverId.value()] = lastMotionId;
    }
    motion.m_solverId = hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant>(0x7fffffff);
    cell.m_solverIdToMotionId.popBack();
}
}   // namespace ns_hknpMotionManager_removeActiveMotion
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175fdf0  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:569
namespace ns_hknpMotionManager_checkConsistency {
class hknpMotionManager
{
public:
    void checkConsistency() const;
};

// src: PC_PDB_2019 0x14175fdf0
void hknpMotionManager::checkConsistency() const
{
}
}   // namespace ns_hknpMotionManager_checkConsistency

// @f4 0x14175fe00  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_unsigned_int_unsigned_int_hknpMotionManager(int apArg1, int apArg2)
{
    return ((unsigned int)apArg1 < (unsigned int)apArg2 ? apArg1 : apArg2);
}

// @f4 0x14175fe10  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
// Returns the larger of two unsigned values.
unsigned int hkMath_max2_unsigned_int_unsigned_int_hknpMotionManager(unsigned int a, unsigned int b)
{
    if (a > b) {
        b = a;
    }
    return b;
}

// @f4 0x14175fe20  Havok/common/base/container/array/hkArrayUtil.inl:15
void hkArrayUtil_construct_hknpMotionManager_CellData(uint64_t *t,int n)
{
  int64_t value1;

  value1 = (int64_t)n;
  if (0 < n) {
    do {
      if (t != (uint64_t *)0x0) {
        *t = 0;
        *(uint32_t *)(t + 1) = 0;
        *(uint32_t *)((int64_t)t + 0xc) = 0x80000000;
      }
      t = t + 2;
      value1 = value1 + -1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x14175fe50  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpMotionManager_CellData {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14175fe50
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<CellLike>(CellLike* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hknpMotionManager_CellData

// @f4 0x14175fee0  Havok/common/base/memory/router/hkMemoryRouter.h:304
namespace ns_hkAlignedAllocate_hknpMotion {
extern int hkMemoryRouter_s_memoryRouter;

void hkMemoryRouter_alignedAlloc(void* threadData, int shiftedIndex, int value);

void hkAlignedAllocate_hknpMotion(int alignment, int numberOfObjects)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int shiftedIndex = numberOfObjects << 7;
    return hkMemoryRouter_alignedAlloc(*(void**)((char*)tls + 0x58), shiftedIndex, alignment);
}
}   // namespace ns_hkAlignedAllocate_hknpMotion

// @f4 0x14175ff20  Havok/common/base/memory/router/hkMemoryRouter.h:312
namespace ns_hkAlignedDeallocate_hknpMotion {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_hknpMotion(uint64_t ptr)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(ptr));
  return;
}
}   // namespace ns_hkAlignedDeallocate_hknpMotion

// @f4 0x14175ff50  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpMotionId {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14175ff50)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hknpMotionId(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hknpMotionId

// @f4 0x14175ffa0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpMotionId {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14175ffa0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hknpMotionId(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hknpMotionId

// @f4 0x141760030  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hknpMotionId_hkAlgorithm_less_hknpMotionId {
// src: PC_PDB_2019 0x141760030
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// One motion id the sort orders.
struct hknpMotionId;

// The comparison functor the sort carries along.
struct MotionIdLess
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive_hknpMotionId(hknpMotionId* pArr, int lo, int hi, MotionIdLess cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort_hknpMotionId_hkAlgorithm_less_hknpMotionId(hknpMotionId* pArr, int iSize, MotionIdLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hknpMotionId(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpMotionId_hkAlgorithm_less_hknpMotionId

// @f4 0x141760050  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hknpMotionId {

struct hknpMotionIdBaseDiscriminant;


namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141760050
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hknpMotionId, less<hknpMotionId> >(hknpMotionId* pArr, int d, int h, less<hknpMotionId> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpMotionId

// @f4 0x1417601d0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hknpMotionId_ctor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1417601d0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void* allocate(int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		char* pResult = m_pCur;
		char* pNewCur = pResult + iSize;
		if (iSize > m_iBlockSize || pNewCur > m_pBlockEnd)
			return allocateFromNewSlab(iSize);
		m_pCur = pNewCur;
		return pResult;
	}

	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void* allocateFromNewSlab(int numBytes);
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[4];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	hkLocalBuffer(int iSize, const char* pName)
	{
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		m_pData = (T*)pAlloc->allocate(iSize * (int)sizeof(T));
		m_iSize = iSize;
	}

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_hknpMotionId_ctor

// @f4 0x141760270  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMotionManager_CellData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141572400 (twin 0x141760270)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hknpMotionManager_CellData_hkContainerHeapAllocator_dtor

// @f4 0x141760330  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hknpMotionId_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_dtor

// @f4 0x141760390  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMotion_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141760390)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpMotion_hkContainerHeapAllocator_dtor

// @f4 0x141760410  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hknpMotionId_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree



struct Buffer {
    hknpMotionId* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x141760410 (hkLocalBuffer<hknpMotionId>::~hkLocalBuffer<hknpMotionId>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void hkLocalBuffer_hknpMotionId_dtor(Buffer* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(hknpMotionId) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_hknpMotionId_dtor

// @f4 0x141760480
namespace ns_hknpMotionManager_CellData_dtor {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





class hknpMotionManager {
public:
    struct CellData {
        hkArray<hknpMotionId, hkContainerHeapAllocator> m_solverIdToMotionId;
        ~CellData();
    };
};

// src: PC_PDB_2019 0x141760480
hknpMotionManager::CellData::~CellData()
{
}
}   // namespace ns_hknpMotionManager_CellData_dtor

// @f4 0x1417604e0  Havok/physics/physics/dynamics/motion/hknpMotionManager.h:169
namespace ns_hknpMotionManager_CellData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hknpMotionManager_CellData_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hknpMotionManager_CellData_operator_delete

// @f4 0x141760590
namespace ns_hknpMotionManager_CellData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hknpMotionManager_CellData_scalar_deleting_dtor

// @f4 0x141760610  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMotionManager_CellData_clearAndDeallocate {
// src: PC_PDB_2019 0x141571400 (twin 0x141760610)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct Elem {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hknpMotionManager_CellData_clearAndDeallocate(hkMemoryAllocator& alloc) {
        Elem* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc) {
    a->hkArrayBase_hknpMotionManager_CellData_clearAndDeallocate(alloc);
}
}   // namespace ns_hkArrayBase_hknpMotionManager_CellData_clearAndDeallocate

// @f4 0x1417606e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMotion_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417606e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpMotion_clearAndDeallocate

// @f4 0x141760740  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpMotionManager_CellData_reserve {
struct hkResult {
    int m_enum;
};

struct MotionCellData;

struct CellDataArray {
    MotionCellData* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern "C" void hkArrayUtil_reserve(hkResult* result, void* alloc, void** data, int n, int alignment);

// hkArrayBase<hknpMotionManager::CellData>::_reserve  // src: PC_PDB_2019 0x141760740
hkResult* hkArrayBase_hknpMotionManager_CellData_reserve(CellDataArray* array, hkResult* result, void* alloc, int n)
{
    int capacity = array->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < n) {
        int doubled = capacity + capacity;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(result, alloc, (void**)&array->m_data, n, 16);
    } else {
        result->m_enum = 0;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hknpMotionManager_CellData_reserve

// @f4 0x1417607b0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpMotionManager_CellData_setSize {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1417607b0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};


extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hknpMotionManager_CellData_setSize(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new ((q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_hknpMotionManager_CellData_setSize(alloc, n);
}
}   // namespace ns_hkArrayBase_hknpMotionManager_CellData_setSize

// @f4 0x1417608c0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpMotionManager_CellData_clear {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x1417608c0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike>;
}   // namespace ns_hkArrayBase_hknpMotionManager_CellData_clear

// @f4 0x141760970  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpMotionManager {
// src: PC_PDB_2019 0x141572400 (twin 0x141760970)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpMotionManager

// @f4 0x141760a30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141760a30)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141760a90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpMotion_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141760a90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpMotion_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141760ba0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2750 (the real name: void hkArray<struct hknpMotionId,struct hkContainerTempAllocator>::pushBack(struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)


class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e2750); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionId, hkContainerTempAllocator>::pushBack(const hknpMotionId& e);
}   // namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_pushBack

// @f4 0x141760c00  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_hknpMotionId_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hknpMotionId_hkContainerHeapAllocator_reserve

// @f4 0x141760dc0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hknpMotionManager_CellData_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x141760df0  Havok/common/base/types/hkBaseTypes.h:868
namespace ns_hkPadSpu_hknpMotionId_val {
// src: PC_PDB_2019 0x141760df0  hkPadSpu<hknpMotionId*>::val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkPadSpu::val() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hknpMotionId_val
