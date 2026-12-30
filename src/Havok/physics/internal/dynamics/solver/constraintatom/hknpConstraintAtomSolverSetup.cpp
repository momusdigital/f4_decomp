// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <type_traits>
#include "hknpSolverInfo.h"
#include "hkAabb16.h"
#include <float.h>
#include "shared/HashSlot.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hkpSolverResults.h"
#include "hknpCollisionTypes.h"
#include "types/hknpIslandIdDiscriminant.h"
#include "types/hkBlockStreamAllocator.h"
#include "shared/hknpSimulation.h"
#include "types/hkpConstraintData.h"
#include "types/hkpConstraintAtom.h"
#include "types/hknpConstraint.h"
#include "types/hknpImmediateConstraintIdDiscriminant.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hkpSolverElemTemp.h"

// @f4 0x1418f6eb0  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:520
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    void* m10; // +0x10
};


Object* hknpConstraintAtomSolverSetup_ConstraintStates_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}

// @f4 0x1418f6ed0  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:523
namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintState
    {
        hkUint16 m_islandId;
        hkUint16 m_sortKey;
        hkUint32 m_constraintIndex;
    };

    struct ConstraintStates
    {
    public:
        void clearAndDeallocate();

    private:
        hkArray<ConstraintState, hkContainerHeapAllocator> m_states;
        int m_numActiveConstraints;
        int m_numInactiveConstraints;
    };
};

// src: PC_PDB_2019 0x1418f6ed0
void hknpConstraintAtomSolverSetup::ConstraintStates::clearAndDeallocate()
{
    m_states._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_numActiveConstraints = 0;
    m_numInactiveConstraints = 0;
}
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate

// @f4 0x1418f72c0  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:632
namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_sortReactivated {
// Timer stream (Havok hkMonitorStream), per-thread slot hkMonitorStream_m_instance.
struct hkMonitorStreamCommand
{
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;
};

struct hkMonitorStream
{
    char* m_start;
    hkMonitorStreamCommand* m_end;
    char* m_capacityMarker;
    char* m_capacity;
};

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
extern const unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[];
extern "C" unsigned __int64 __rdtsc(void);

typedef hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hknpIslandId;

struct hknpBodyManager
{
    char pad[0x78];
    unsigned char* m_bodyFlags;   // per-body class byte, indexed by body id
};

class hknpWorld
{
public:
    char pad[16];
    hknpBodyManager m_bodyManager;
};

struct hknpConstraint
{
    int m_bodyIdA;
    int m_bodyIdB;
    char rest[48];
};

struct hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_islandId;
        unsigned short m_sortKey;
        unsigned int m_constraintIndex;
    };
    struct SortReactivatedConstraintState {};
    struct ConstraintStates : public hkArray<ConstraintState, hkContainerHeapAllocator>
    {
        int m_numActive;
        int m_numReactivated;
        void sortReactivated(hknpWorld* world, const hknpConstraint* constraints,
                             const hkArray<hknpIslandId, hkContainerHeapAllocator>& activatedIslandIds);
    };
};

void hkAlgorithm_explicitStackQuickSort(hknpConstraintAtomSolverSetup::ConstraintState* data, int count, int cmp);

static inline void beginTimer(const char* name)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    hkMonitorStreamCommand* cmd = stream->m_end;
    if (cmd < (hkMonitorStreamCommand*)stream->m_capacity)
    {
        cmd->m_commandAndMonitor = name;
        cmd->m_time0 = (unsigned int)__rdtsc();
        stream->m_end = cmd + 1;
    }
}

static inline unsigned char sortKeyFor(size_t classB, size_t classA)
{
    return hknpSpaceSplitter_s_cellPairToLinkIdlookup[classB * 0x11 + classA];
}

// src: PC_PDB_2019 0x1418f72c0
void hknpConstraintAtomSolverSetup::ConstraintStates::sortReactivated(
    hknpWorld* world, const hknpConstraint* constraints,
    const hkArray<hknpIslandId, hkContainerHeapAllocator>& activatedIslandIds)
{
    int i = m_numActive;
    int end = m_size;
    int numIds = activatedIslandIds.getSize();
    int j = 0;
    while (i < end && j < numIds)
    {
        unsigned short h = activatedIslandIds[j].m_value;
        while (i < end && (*this)[i].m_islandId < h)
        {
            i++;
        }
        while (i < end && (*this)[i].m_islandId == activatedIslandIds[j].m_value)
        {
            ConstraintState& s = (*this)[i];
            const hknpConstraint& c = constraints[s.m_constraintIndex];
            unsigned char* flags = world->m_bodyManager.m_bodyFlags;
                                    i++;
            s.m_sortKey = sortKeyFor((flags[c.m_bodyIdB] + 1) & 0xff, (flags[c.m_bodyIdA] + 1) & 0xff);
            s.m_islandId = 0xffff;
            m_numReactivated++;
        }
        if (i < end)
        {
            unsigned short cur = (*this)[i].m_islandId;
            while (j < numIds && cur > activatedIslandIds[j].m_value)
            {
                j++;
            }
        }
    }

    beginTimer("TtSort");
    hkAlgorithm_explicitStackQuickSort(&(*this)[m_numActive], m_size - m_numActive, 0);
    beginTimer(str_Et);
}
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_sortReactivated

// @f4 0x1418f74b0  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:672
namespace ns_hknpConstraintAtomSolverSetup_ConstraintGroups_init {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);

extern const char str_Et[];  // "Et"
extern const char str_TtSort[];  // "TtSort"
extern unsigned hkMonitorStream_m_instance;


// The space splitter's link array holds the number of links at offset 0x20.
class hknpSpaceSplitter : public hkReferencedObject
{
public:
    int getNumLinks() const { return m_links.getSize(); }

private:
    enum SpaceSplitterType : int;
    struct Link;
    SpaceSplitterType m_type;
    int m_numCells;
    hkArray<Link> m_links;
};

// Only the world fields through m_spaceSplitter are needed here.
class hknpWorld : public hkReferencedObject
{
public:
    std::aligned_storage<200, 8>::type m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
};

struct hkpConstraintRuntime;

static_assert(sizeof(hknpConstraint) == 56, "constraint size");

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_flags;
        unsigned short m_linkIndex;
        unsigned int m_constraintId;
    };

    struct ConstraintStates : hkArray<ConstraintState>
    {
        int m_numActive;
        int m_numReactivated;
    };

    struct ConstraintGroup
    {
        int m_firstStateIndex;
        int m_lastStateIndex;
        int m_cost;
    };

    struct SortConstraintGroup
    {
        bool operator()(const ConstraintGroup& lhs, const ConstraintGroup& rhs) const;
    };

    struct ConstraintGroups : hkArray<ConstraintGroup, hkContainerHeapAllocator>
    {
        void init(hknpWorld* world, const ConstraintStates& states, int firstIndex, int lastIndex,
                  const hknpConstraint* constraints);  // src: PC_PDB_2019 0x1418f74b0
    };
}

namespace hkAlgorithm
{
    template <typename T, typename COMPARE>
    void explicitStackQuickSort(T* elems, int numElems, COMPARE compare);
}

using namespace hknpConstraintAtomSolverSetup;

void ConstraintGroups::init(hknpWorld* world, const ConstraintStates& states, int firstIndex, int lastIndex,
                            const hknpConstraint* constraints)
{
    clear();
    reserve(world->m_spaceSplitter->getNumLinks());

    int currLinkIdx = -1;
    int currLinkCost = 0;
    int currLinkFirstIndex = firstIndex;

    for (int i = firstIndex; i <= lastIndex; ++i)
    {
        if (states[i].m_linkIndex != currLinkIdx && currLinkIdx != -1)
        {
            int oldSize = m_size;
            m_size = oldSize + 1;
            ConstraintGroup* __restrict group = m_data + oldSize;
            group->m_firstStateIndex = currLinkFirstIndex;
            group->m_cost = currLinkCost;
            currLinkCost = 0;
            currLinkFirstIndex = i;
            group->m_lastStateIndex = i - 1;
        }
        currLinkIdx = states[i].m_linkIndex;
        const hknpConstraint& constraint = constraints[states[i].m_constraintId];
        int cost = (constraint.m_sizeOfSchemas + constraint.m_numSolverResults + constraint.m_numSolverElemTemps) / 16;
        currLinkCost += hkMath::max2(1, cost);
    }

    if (currLinkCost != 0)
    {
        ConstraintGroup& group = expandByUnchecked(1)[0];
        group.m_firstStateIndex = currLinkFirstIndex;
        group.m_lastStateIndex = lastIndex;
        group.m_cost = currLinkCost;
    }

    unsigned long slotID = hkMonitorStream_m_instance;
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(slotID);
    unsigned __int64 cursor = pValue[1];
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)str_TtSort;
        *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursor + 16;
    }

    hkAlgorithm::explicitStackQuickSort<ConstraintGroup, SortConstraintGroup>(m_data, m_size, SortConstraintGroup());

    slotID = hkMonitorStream_m_instance;
    pValue = (unsigned __int64*)TlsGetValue(slotID);
    cursor = pValue[1];
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)str_Et;
        *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursor + 16;
    }
}
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintGroups_init

// @f4 0x1418f76b0  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:128
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConstraintAtomSolverSetup_setupConstraintStepInfo {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setupConstraintStepInfo@hknpConstraintAtomSolverSetup@@YAXAEBUhknpSolverInfo@@PEIAVhkpConstraintQueryStepInfo@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/ConstraintAtom/hknpConstraintAtomSolverSetup.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkpConstraintQueryStepInfo;
class hkpConstraintQueryStepInfo
{
public:
	hkPadSpu<float> m_subStepDeltaTime;
	hkPadSpu<float> m_microStepDeltaTime;
	hkPadSpu<float> m_subStepInvDeltaTime;
	hkPadSpu<float> m_frameDeltaTime;
	hkPadSpu<float> m_frameInvDeltaTime;
	hkPadSpu<float> m_invNumSteps;
	hkPadSpu<float> m_invNumStepsTimesMicroSteps;
	hkPadSpu<float> m_maxConstraintViolationSqrd;
	hkPadSpu<float> m_rhsFactor;
	hkPadSpu<float> m_virtMassFactor;
	hkPadSpu<float> m_frictionRhsFactor;
	unsigned char pad_002c[0x4];
};
namespace hknpConstraintAtomSolverSetup {
	void setupConstraintStepInfo(hknpSolverInfo const & solverInfo, hkpConstraintQueryStepInfo * __restrict inOut);
}
namespace hknpConstraintAtomSolverSetup {
void setupConstraintStepInfo(hknpSolverInfo const & solverInfo, hkpConstraintQueryStepInfo * __restrict inOut)
{
	inOut->m_subStepDeltaTime = solverInfo.m_subStepDeltaTime.getReal();
	inOut->m_microStepDeltaTime = solverInfo.m_subStepDeltaTime.getReal() * solverInfo.m_invNumMicroSteps;
	inOut->m_subStepInvDeltaTime = solverInfo.m_subStepInvDeltaTime.getReal();
	inOut->m_frameDeltaTime = solverInfo.m_deltaTime.getReal();
	inOut->m_frameInvDeltaTime = solverInfo.m_invDeltaTime.getReal();
	inOut->m_invNumSteps = solverInfo.m_invNumSteps;
	inOut->m_invNumStepsTimesMicroSteps = solverInfo.m_invNumSteps * (float)solverInfo.m_numMicroSteps;
	inOut->m_maxConstraintViolationSqrd = 3.40282e+38f;
	inOut->m_rhsFactor = solverInfo.m_rhsFactor.getReal();
	inOut->m_virtMassFactor = solverInfo.m_damping.getReal();
	inOut->m_frictionRhsFactor = solverInfo.m_frictionRhsFactor.getReal();
}
}
}   // namespace ns_hknpConstraintAtomSolverSetup_setupConstraintStepInfo
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418f7730  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:186
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConstraintAtomSolverSetup_buildJacobiansSt {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<unsigned, 0x7fffffff, hknpSolverIdDiscriminant> hknpSolverId;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant> ConstraintId;
typedef hkHandle<unsigned, 0x7fffffff, hknpBodyIdDiscriminant> BodyId;
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const class hknpShape *m_shape;
  hkAabb16 m_aabb;
  unsigned m_id, m_nextAttachedBodyId, m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  char m_collisionData[20];
};

struct hkpConstraintAtom;
struct hkpConstraintRuntime;
typedef hkHandle<unsigned short, 0xffff, hknpImmediateConstraintIdDiscriminant> ImmediateConstraintId;
struct hkpConstraintData;
class hknpConstraint {
public:
  BodyId m_bodyIdA, m_bodyIdB;
  const hkpConstraintData *m_data;
  ConstraintId m_id;
  enum FlagsEnum { IMMEDIATE = 2, DISABLED = 4 };
  typedef hkFlags<FlagsEnum, unsigned char> Flags;
  ImmediateConstraintId m_immediateId;
  Flags m_flags;
  unsigned char m_type;
  hkBool32 isEnabled() const { return (~(unsigned(m_flags.get()) >> 2)) & 1; }
  const hkpConstraintAtom *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  hkpConstraintRuntime *m_runtime;
  hkUlong m_userData;
};
class hknpWorld {
public:
  char m_bodyManagerHeader[32];
  hkArray<hknpBody> m_bodies;
  char m_bodyListsAndMotionManager[176];
  hkArray<hknpMotion> m_motions;
};
namespace hkBlockStreamBase {
struct Block {
  char m_header[32];
  unsigned char m_data[4064];
};
class Writer {
public:
  void *m_blockStream;
  Block *m_currentBlock;
  int m_currentByteLocation, m_currentBlockNumElems;
  void *m_tlAllocator;
  hkBool m_finalized;
  int m_accessSize;

protected:
  void *allocateAndAccessNewBlock();

public:
  __forceinline unsigned char *reserve(int size) {
    if (m_currentByteLocation + size <= int(sizeof(m_currentBlock->m_data)))
      return m_currentBlock->m_data + m_currentByteLocation;
    return static_cast<unsigned char *>(allocateAndAccessNewBlock());
  }
  __forceinline void advance(int size) {
    m_currentByteLocation += size;
    ++m_currentBlockNumElems;
  }
};
} // namespace hkBlockStreamBase
class hknpCsUint8Writer : public hkBlockStreamBase::Writer {};
class hknpCsAtomJacWriter : public hknpCsUint8Writer {};
class hknpCdPairWriter : public hkBlockStreamBase::Writer {};
struct hknpCollisionPair {
  hknpSolverId m_id[2];
  unsigned char m_cell[2];
};
struct hkpVelocityAccumulator {
  unsigned char m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
};
struct hkpVelocityAccumulator2 : hkpVelocityAccumulator {
  hkQuaternionf m_coreQworld;
  hkVector4f m_prevIntegrationLinearVelocity, m_prevIntegrationAngularVelocity;
  __forceinline void _initVelocityAccumulator(const hknpMotion &motion) {
    m_linearVel = motion.m_linearVelocity;
    m_angularVel = motion.m_angularVelocity;
    m_invMasses.load<4>(motion.m_inverseInertia);
    hkQuaternionf inverse;
    inverse.setInverse(motion.m_orientation);
    hkRotationf rotation;
    rotation.set(inverse);
    m_scratch0 = rotation.getColumn<0>();
    m_scratch1 = rotation.getColumn<1>();
    m_scratch2 = rotation.getColumn<2>();
    m_scratch3 = motion.m_centerOfMassAndMassFactor;
    m_coreQworld = inverse;
    m_prevIntegrationLinearVelocity = motion.m_previousStepLinearVelocity;
    m_prevIntegrationAngularVelocity = motion.m_previousStepAngularVelocity;
  }
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};

// The query stores this callback address. This function never invokes it.
extern void hknpBeginConstraints();
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau, m_damping;
  hkSimdFloat32 m_maxConstraintViolationSqrd;
  hkPadSpu<class hkpConstraintInstance *> m_constraintInstance;
  hkPadSpu<class hkpViolatedConstraintArray *> m_violatedConstraints;
  hkPadSpu<unsigned> m_accumulatorAIndex, m_accumulatorBIndex;
  void (*m_beginConstraints)();
  hkpConstraintQueryIn() : m_beginConstraints(hknpBeginConstraints) {}
};
class hkpJacobianSchema {};
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;
  hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};
struct hknpJacobianHeaderSchema {
  unsigned char m_typeLittleEndian, m_solverResultStriding;
  hknpConstraint::Flags m_flags;
  unsigned char m_typeBigEndian;
  hknpSolverId m_bodyASolverIndex, m_bodyBSolverIndex;
  unsigned char m_cellIndexA, m_cellIndexB, m_isLinkFlipped, m_schemaSizeDiv16;
  hkpSolverResults *m_solverResultInMainMemory;
  ConstraintId m_constraintId;
  ImmediateConstraintId m_immediateConstraintId;
  void setType() {
    // The first word also serves as the schema's floating-point tag.
    *reinterpret_cast<float *>(this) += 1.1920928955078125e-7f;
    m_typeLittleEndian = 1;
  }
};
extern void hknpConstraintAtomSolverSetup_setupConstraintStepInfo(const hknpSolverInfo &, hkpConstraintQueryStepInfo *__restrict);
extern void hknpSolverBuildJacobianFromAtomsNotContact_hkpConstraintAtom_int(const hkpConstraintAtom *, int, const hkpConstraintQueryIn &,
                          hkpConstraintQueryOut &);

namespace hknpConstraintAtomSolverSetup {
static __forceinline hknpJacobianHeaderSchema *_buildHeaderSchema(
    hkpConstraintQueryOut &out, const hknpConstraint *constraint,
    hknpSolverId solverIdA, hknpSolverId solverIdB) {
  hknpJacobianHeaderSchema *header =
      reinterpret_cast<hknpJacobianHeaderSchema *>(out.m_jacobianSchemas.val());
  const hknpConstraint::Flags &flags = constraint->m_flags;
  hkpConstraintRuntime *runtime = out.m_constraintRuntime;
  header->setType();
  header->m_constraintId =
      flags.anyIsSet(hknpConstraint::IMMEDIATE) ? ConstraintId::invalid() : constraint->m_id;
  header->m_solverResultInMainMemory = reinterpret_cast<hkpSolverResults *>(runtime);
  header->m_bodyASolverIndex = solverIdA;
  header->m_immediateConstraintId = constraint->m_immediateId;
  header->m_solverResultStriding = 8;
  header->m_bodyBSolverIndex = solverIdB;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(header + 1);
  return header;
}

// src: PC_PDB_2019 0x1418f7730
void buildJacobiansSt(hknpWorld *world, hknpSolverInfo &solverInfo, hknpConstraint *constraints,
                      int numConstraints, hknpCsAtomJacWriter &schemaWriter,
                      hknpCsUint8Writer &solverTempsWriter, hknpCdPairWriter *activePairWriter) {
  hkpConstraintQueryIn in;
  hknpConstraintAtomSolverSetup_setupConstraintStepInfo(solverInfo, &in);
  in.m_tau = solverInfo.m_tau;
  in.m_damping = solverInfo.m_damping.getReal();
  in.m_maxConstraintViolationSqrd = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  in.m_constraintInstance = 0;
  in.m_violatedConstraints = 0;
  in.m_accumulatorAIndex = 0x7fff;
  in.m_accumulatorBIndex = 0x7fff;
  hkpVelocityAccumulator2 velAccumA, velAccumB;
  in.m_bodyA = &velAccumA;
  in.m_bodyB = &velAccumB;
  for (int i = 0; i < numConstraints; ++i) {
    const hknpConstraint *__restrict constraint = &constraints[i];
    if (!constraint->m_bodyIdA.isValid() || !constraint->isEnabled())
      continue;
    const hknpBody &a = world->m_bodies[int(constraint->m_bodyIdA.m_value)];
    const hknpBody &b = world->m_bodies[int(constraint->m_bodyIdB.m_value)];
    if (!(a.m_broadPhaseId + 1) || !(b.m_broadPhaseId + 1) || ((a.m_flags & 5) && (b.m_flags & 5)) ||
        (!(a.m_flags & 8) && !(b.m_flags & 8)))
      continue;
    const hknpMotion *__restrict motionA = &world->m_motions[int(a.m_motionId)];
    const hknpMotion *__restrict motionB = &world->m_motions[int(b.m_motionId)];
    const hknpSolverId solverIdA = motionA->m_solverId, solverIdB = motionB->m_solverId;

    hkpConstraintQueryOut out;
    out.m_constraintRuntime = constraint->m_runtime;
    out.m_constraintRuntimeInMainMemory = constraint->m_runtime;
    in.m_transformA = &a.m_transform;
    in.m_transformB = &b.m_transform;
    hkpJacobianSchema *start =
        reinterpret_cast<hkpJacobianSchema *>(schemaWriter.reserve(constraint->m_sizeOfSchemas));
    out.m_jacobianSchemas = start;
    const unsigned char cellIndexA = motionA->m_cellIndex;
    const unsigned char cellIndexB = motionB->m_cellIndex;
    if (activePairWriter && !(a.m_flags & 1) && !(b.m_flags & 1)) {
      hknpCollisionPair *__restrict activePair =
          reinterpret_cast<hknpCollisionPair *>(activePairWriter->reserve(sizeof(hknpCollisionPair)));
      activePairWriter->advance(sizeof(hknpCollisionPair));
      activePair->m_cell[1] = cellIndexB;
      activePair->m_cell[0] = cellIndexA;
      activePair->m_id[0] = solverIdA;
      activePair->m_id[1] = solverIdB;
    }

    hknpJacobianHeaderSchema *__restrict header =
        _buildHeaderSchema(out, constraint, solverIdA, solverIdB);
    header->m_cellIndexB = cellIndexB;
    header->m_isLinkFlipped = hkUint32(int(cellIndexB) - int(cellIndexA)) >> 31;
    header->m_flags = constraint->m_flags;
    header->m_cellIndexA = cellIndexA;
    velAccumA._initVelocityAccumulator(*motionA);
    velAccumB._initVelocityAccumulator(*motionB);
    hknpSolverBuildJacobianFromAtomsNotContact_hkpConstraintAtom_int(constraint->m_atoms, constraint->m_sizeOfAtoms, in, out);

    int *tempCount = reinterpret_cast<int *>(solverTempsWriter.reserve(sizeof(int)));
    const int count = constraint->m_numSolverElemTemps;
    *tempCount = count;
    solverTempsWriter.advance(sizeof(int));
    const int tempsSizeBytes = count * sizeof(float);
    solverTempsWriter.reserve(tempsSizeBytes);
    solverTempsWriter.advance(tempsSizeBytes);

    const int schemaSize = int(hkGetByteOffset(start, out.m_jacobianSchemas.val()));
    header->m_schemaSizeDiv16 = schemaSize >> 4;
    schemaWriter.advance(schemaSize);
  }
}
} // namespace hknpConstraintAtomSolverSetup
}   // namespace ns_hknpConstraintAtomSolverSetup_buildJacobiansSt
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418f7c40  Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup.cpp:303
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_NULL")
namespace ns_hknpConstraintAtomSolverSetup_buildJacobiansMt {
#define HK_DISABLE_MATH_CONSTRUCTORS

#ifndef HK_NULL
#define HK_NULL 0
#endif

// Forward declarations (// src: PC_PDB_2019, Havok 2014.1.0)
struct hkpConstraintRuntime;
class hkpConstraintInstance;
class hkpViolatedConstraintArray;
class hkpConstraintQueryOut;
class hknpWorld;
class hknpMotionManager;


typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;
typedef hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> hknpImmediateConstraintId;
typedef hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> hknpSolverId;





// src: Havok 2013.2 (hkpJacobianSchema.h:178-185)
class hkpJacobianSchema
{
public:
    enum SchemaType
    {
        SCHEMA_TYPE_END = 0,
        SCHEMA_TYPE_HEADER = 1,
    };

    typedef hkEnum<SchemaType, hkInt8> JointSchemaType;

    static __forceinline void setType(hkpJacobianSchema* schema, SchemaType type)
    {
        *reinterpret_cast<hkReal*>(schema) += FLT_EPSILON;
        *reinterpret_cast<JointSchemaType*>(schema) = type;
    }
};

// src: Havok 2014.1.0 (hkBlockStreamBaseBlock.h, hkBlockStreamBaseStream.h, hkBlockStreamBaseIterators.h, hkBlockStreamBaseRange.h)
namespace hkBlockStreamBase
{
    class Stream;
    class Writer;

    struct Block
    {
        enum
        {
            BLOCK_TOTAL_SIZE = 1024 * 4,
            BLOCK_HEADER_SIZE = 32,
            BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
            BLOCK_ALIGNMENT = 128,
        };

        typedef hkUint16 CountType;

        __forceinline void* begin() { return m_data; }
        __forceinline const void* begin() const { return m_data; }

        __declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;
        int m_blockIndexInStream;
        Block* m_next;
        hkBlockStreamAllocator* m_allocator;
        Stream* m_blockStream;
        __declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
    };

    class Stream
    {
    public:
        typedef hkThreadLocalBlockStreamAllocator Allocator;

        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };

    class Writer
    {
    public:
        __forceinline Writer() { m_blockStream = HK_NULL; }
        __forceinline ~Writer() {}

        void setToStartOfStream(Stream::Allocator* allocator, Stream* blockStreamPpu);
        void setToEndOfStream(Stream::Allocator* allocator, Stream* blockStreamPpu);

        __forceinline void advance(int numBytes)
        {
            int nextLocation = m_currentByteLocation + numBytes;
            int numElements = m_currentBlockNumElems + 1;
            m_currentByteLocation = nextLocation;
            m_currentBlockNumElems = numElements;
        }

        void finalize();

        __forceinline void* reserveBytes(int numBytes)
        {
            int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= Block::BLOCK_DATA_SIZE)
            {
                return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
            }
            else
            {
                return allocateAndAccessNewBlock();
            }
        }

        __forceinline void* advanceAndReserveNext(int currentNumBytes, int reservedNumBytes)
        {
            advance(currentNumBytes);
            return reserveBytes(reservedNumBytes);
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        hkPadSpu<Stream*> m_blockStream;
        hkPadSpu<Block*> m_currentBlock;
        hkPadSpu<int> m_currentByteLocation;
        hkPadSpu<int> m_currentBlockNumElems;
        hkPadSpu<Stream::Allocator*> m_tlAllocator;
        hkBool m_finalized;
        int m_accessSize;
    };

    class Range
    {
    public:
        __forceinline Range() : m_numElements(0) {}

        __forceinline bool isEmpty() const { return m_numElements == 0; }

        __forceinline void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            Block::CountType startByteLocation = Block::CountType(writer->m_currentByteLocation);
            Block::CountType startBlockNumElements = Block::CountType(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);

            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict it);

    public:
        __declspec(align(16)) Block* m_startBlock;
        Block::CountType m_startByteLocation;
        Block::CountType m_startBlockNumElements;
        int m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        __forceinline LinkedRange() : Range(), m_next(HK_NULL) {}

        template <typename T>
        __forceinline void appendPersistentRange(T* __restrict range)
        {
            if (m_numElements == 0)
            {
                *((T*)this) = *range;
                return;
            }
            range->m_next = m_next;
            m_next = range;
        }

    public:
        LinkedRange* m_next;
    };
}

// src: Havok 2014.1.0 (hkBlockStream.h)
template <typename T>
class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
        template <typename T2>
        __forceinline T2* reserve()
        {
            return (T2*)hkBlockStreamBase::Writer::reserveBytes(sizeof(T2));
        }

        template <typename T2>
        __forceinline T2* reserve(int numBytes)
        {
            return (T2*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
        }

        __forceinline T* reserve(int numBytes)
        {
            return (T*)hkBlockStreamBase::Writer::reserveBytes(numBytes);
        }
    };
};

// src: Havok 2014.1.0 (hkpVelocityAccumulator.h)
class hkpVelocityAccumulator
{
public:
    enum hkpAccumulatorType
    {
        HK_RIGID_BODY,
        HK_KEYFRAMED_RIGID_BODY,
        HK_NO_GRAVITY_RIGID_BODY,
        HK_END
    };

    enum hkpAccumulatorContext
    {
        ACCUMULATOR_CONTEXT_BUILD_JACOBIANS,
        ACCUMULATOR_CONTEXT_SOLVER,
    };

    hkEnum<hkpAccumulatorType, hkUint8> m_type;
    hkEnum<hkpAccumulatorContext, hkUint8> m_context;
    hkUint32 m_deactivationClass;
    hkReal m_gravityFactor;

    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;

    __forceinline void setCenterOfMassInWorld(const hkVector4f& worldCenterOfMass)
    {
        m_scratch3 = worldCenterOfMass;
    }

    __forceinline void setCoreFromWorldMatrix(const hkMatrix3f& rot)
    {
        *(hkRotationf*)&m_scratch0 = *(const hkRotationf*)&rot;
    }

    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
};

// src: Havok 2014.1.0 (hkpVelocityAccumulator.h)
class hkpVelocityAccumulator2 : public hkpVelocityAccumulator
{
public:
    hkQuaternionf m_coreQworld;
    hkVector4f m_prevIntegrationLinearVelocity;
    hkVector4f m_prevIntegrationAngularVelocity;
};

// src: Havok 2014.1.0 (hkpConstraintQueryIn.h)
class hkpConstraintQueryStepInfo
{
public:
    __declspec(align(16)) hkPadSpu<hkReal> m_subStepDeltaTime;
    hkPadSpu<hkReal> m_microStepDeltaTime;
    hkPadSpu<hkReal> m_subStepInvDeltaTime;
    hkPadSpu<hkReal> m_frameDeltaTime;
    hkPadSpu<hkReal> m_frameInvDeltaTime;
    hkPadSpu<hkReal> m_invNumSteps;
    hkPadSpu<hkReal> m_invNumStepsTimesMicroSteps;
    hkPadSpu<hkReal> m_maxConstraintViolationSqrd;
    hkPadSpu<hkReal> m_rhsFactor;
    hkPadSpu<hkReal> m_virtMassFactor;
    hkPadSpu<hkReal> m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    typedef void(__cdecl* FnBeginConstraints)(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out, hkpSolverResults* sr, int solverResultStriding);

    hkpConstraintQueryIn(FnBeginConstraints beginConstraintsFunc) : m_beginConstraints(beginConstraintsFunc) {}

    __declspec(align(16)) hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;
    hkPadSpu<const hkTransformf*> m_transformA;
    hkPadSpu<const hkTransformf*> m_transformB;
    hkPadSpu<hkReal> m_tau;
    hkPadSpu<hkReal> m_damping;
    hkSimdFloat32 m_maxConstraintViolationSqrd;
    hkPadSpu<hkpConstraintInstance*> m_constraintInstance;
    hkPadSpu<hkpViolatedConstraintArray*> m_violatedConstraints;
    hkPadSpu<hkUint32> m_accumulatorAIndex;
    hkPadSpu<hkUint32> m_accumulatorBIndex;
    FnBeginConstraints m_beginConstraints;
};

// src: Havok 2014.1.0 (hkpConstraintQueryOut.h)
class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
    hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
    hkPadSpu<void*> m_constraintRuntimeInMainMemory;
};

// src: PC_PDB_2019
struct hknpCollisionFlags : public hkFlags<void, int>
{
    enum Enum
    {
        IS_STATIC = 0x0001,
    };
};

// src: PC_PDB_2019
class hknpBody
{
public:
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline unsigned int isStatic() const { return m_flags.anyIsSet(hknpCollisionFlags::IS_STATIC); }

    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint8 _pad44[0x24];
    hknpMotionId m_motionId;
    hkUint8 _pad6c[0x24];
};


// src: PC_PDB_2019
class hknpConstraint
{
public:
    enum FlagsEnum
    {
        IS_IMMEDIATE = 0x0002,
    };

    __forceinline unsigned int isImmediate() const { return m_flags.anyIsSet(IS_IMMEDIATE); }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
    hkpConstraintData* m_data;
    hknpConstraintId m_id;
    hknpImmediateConstraintId m_immediateId;
    hkFlags<FlagsEnum, unsigned char> m_flags;
    unsigned char m_type;
    const hkpConstraintAtom* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    unsigned long long m_userData;
};

// src: PC_PDB_2019
class hknpBodyManager
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkUint8 _pad20[0xa8];
};

// src: PC_PDB_2019
class hknpMotionManager
{
public:
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[id.value()]; }

    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkUint8 _pad18[0x30];
};

// src: PC_PDB_2019
class hknpWorld : public hkReferencedObject
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodyManager.getBody(id); }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motionManager.getMotion(id); }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hkUint8 _pad120[0x210];
    hknpSolverInfo m_solverInfo;
    hkUint8 _pad470[0x220];
};


// src: PC_PDB_2019
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    __forceinline hknpCsJacRange(unsigned char solverId) : hkBlockStreamBase::LinkedRange(), m_solverId(solverId) {}

    unsigned char m_solverId;
};

class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
    __forceinline hknpCsJacAndTempsRange(unsigned char solverId) : hknpCsJacRange(solverId) {}

    hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
    __forceinline hknpCsAtomJacRange(unsigned char solverId) : hknpCsJacAndTempsRange(solverId) {}
};

template <typename T>
class hknpGrid
{
public:
    __forceinline T& operator[](int idx) { return m_entries[idx]; }

    hkArray<T, hkContainerHeapAllocator> m_entries;
};

class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
};

class hknpCsUint8Writer : public hkBlockStream<unsigned char>::Writer
{
};

class hknpCsAtomJacWriter : public hknpCsUint8Writer
{
};

struct hknpCollisionPair
{
    hknpSolverId m_id[2];
    unsigned char m_cell[2];
};

class hknpCdPairStream : public hkBlockStream<hknpCollisionPair>
{
};

class hknpCdPairWriter : public hkBlockStream<hknpCollisionPair>::Writer
{
};

// src: PC_PDB_2019 (hknpJacobianHeaderSchema, size 0x20)
class hknpJacobianHeaderSchema
{
public:
    __forceinline void initHeader(hkpSolverResults* sr, int solverResultStriding, const hknpConstraint* constraint)
    {
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema*>(this), hkpJacobianSchema::SCHEMA_TYPE_HEADER);
        m_constraintId = constraint->isImmediate() ? hknpConstraintId::invalid() : constraint->m_id;
        m_solverResultInMainMemory = sr;
        m_immediateConstraintId = constraint->m_immediateId;
        m_solverResultStriding = static_cast<hkUint8>(solverResultStriding);
    }

    unsigned char m_typeLittleEndian;
    unsigned char m_solverResultStriding;
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;
    unsigned char m_typeBigEndian;
    hknpSolverId m_bodyASolverIndex;
    hknpSolverId m_bodyBSolverIndex;
    unsigned char m_cellIndexA;
    unsigned char m_cellIndexB;
    unsigned char m_isLinkFlipped;
    unsigned char m_schemaSizeDiv16;
    hkpSolverResults* m_solverResultInMainMemory;
    hknpConstraintId m_constraintId;
    hknpImmediateConstraintId m_immediateConstraintId;
};

// src: PC_PDB_2019 (hknpSpaceSplitter::isLinkFlipped)
class hknpSpaceSplitter
{
public:
    static __forceinline int isLinkFlipped(int cellA, int cellB)
    {
        return static_cast<int>(static_cast<unsigned int>(cellB - cellA) >> 31);
    }
};

void __cdecl hknpBeginConstraints(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out, hkpSolverResults* sr, int solverResultStriding);
void __cdecl hknpSolverBuildJacobianFromAtomsNotContact(const hkpConstraintAtom* atoms, int sizeOfAllAtoms, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_islandIndex;
        unsigned short m_linkIndex;
        hknpConstraintId m_constraintId;
    };

    void __cdecl setupConstraintStepInfo(const hknpSolverInfo& solverInfo, hkpConstraintQueryStepInfo* __restrict stepInfo);

    static __forceinline hknpJacobianHeaderSchema* _buildHeaderSchema(
        const hkpConstraintQueryIn&,
        hkpConstraintQueryOut& out,
        const hknpConstraint* constraint)
    {
        hknpJacobianHeaderSchema* __restrict sc = reinterpret_cast<hknpJacobianHeaderSchema*>(out.m_jacobianSchemas.val());
        hkpSolverResults* sr = reinterpret_cast<hkpSolverResults*>(out.m_constraintRuntime.val());
        sc->initHeader(sr, sizeof(hkpSolverResults), constraint);
        out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(hkAddByteOffset(sc, sizeof(hknpJacobianHeaderSchema)));
        return sc;
    }

    static __forceinline void _initVelocityAccumulator(const hknpMotion& motion, hkpVelocityAccumulator2& velAccum)
    {
        velAccum.m_linearVel = motion.m_linearVelocity;
        velAccum.m_angularVel = motion.m_angularVelocity;
        velAccum.m_invMasses.load<4>(motion.m_inverseInertia);

        hkQuaternionf coreQworld;
        coreQworld.setInverse(motion.m_orientation);
        hkRotationf coreFromWorld;
        coreFromWorld.set(coreQworld);

        velAccum.setCoreFromWorldMatrix(coreFromWorld);
        velAccum.setCenterOfMassInWorld(motion.m_centerOfMassAndMassFactor);
        velAccum.m_coreQworld = coreQworld;
        velAccum.m_prevIntegrationLinearVelocity = motion.m_previousStepLinearVelocity;
        velAccum.m_prevIntegrationAngularVelocity = motion.m_previousStepAngularVelocity;
    }

    void __cdecl buildJacobiansMt(
        const hknpSimulationThreadContext& tl,
        hknpWorld* world,
        hknpConstraint* constraints,
        const hkArray<ConstraintState, hkContainerHeapAllocator>& states,
        int firstIndex,
        int lastIndex,
        hknpCsAtomJacGrid& grid,
        hkBlockStream<unsigned char>* stream,
        hkBlockStream<unsigned char>* solverTempsStream,
        hknpCdPairStream* activePairStream)
    {
        if (states.isEmpty())
        {
            return;
        }

        hkpConstraintQueryIn in(hknpBeginConstraints);
        setupConstraintStepInfo(world->m_solverInfo, &in);

        in.m_tau = world->m_solverInfo.m_tau;
        in.m_damping = world->m_solverInfo.m_damping.getReal();
        in.m_maxConstraintViolationSqrd = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        in.m_constraintInstance = HK_NULL;
        in.m_violatedConstraints = HK_NULL;

        hkpVelocityAccumulator2 velAccumA;
        hkpVelocityAccumulator2 velAccumB;
        in.m_bodyA = &velAccumA;
        in.m_bodyB = &velAccumB;

        hknpCsAtomJacWriter jacConstraintWriter;
        jacConstraintWriter.setToEndOfStream(tl.m_tempAllocator, stream);

        hknpCsUint8Writer solverTempsWriter;
        solverTempsWriter.setToEndOfStream(tl.m_tempAllocator, solverTempsStream);

        hknpCdPairWriter activePairWriter;
        if (activePairStream)
        {
            activePairWriter.setToEndOfStream(tl.m_tempAllocator, activePairStream);
        }

        hknpCsAtomJacRange jacobianRange(1);
        int currentLinkIndex = -1;

        for (int i = firstIndex; i <= lastIndex; i++)
        {
            const int linkIndex = states[i].m_linkIndex;
            if (linkIndex != currentLinkIndex)
            {
                if (currentLinkIndex != -1)
                {
                    jacobianRange.setEndPoint(&jacConstraintWriter);
                    jacobianRange.m_tempsRange.setEndPoint(&solverTempsWriter);
                    if (!jacobianRange.isEmpty())
                    {
                        hknpCsAtomJacRange* presistentRange = jacConstraintWriter.reserve<hknpCsAtomJacRange>();
                        *presistentRange = jacobianRange;
                        grid[currentLinkIndex].appendPersistentRange(presistentRange);
                        jacConstraintWriter.advance(sizeof(hknpCsAtomJacRange));
                    }
                }
                currentLinkIndex = linkIndex;
                jacobianRange.setStartPoint(&jacConstraintWriter);
                jacobianRange.m_tempsRange.setStartPoint(&solverTempsWriter);
            }

            const hknpConstraint& constraint = constraints[states[i].m_constraintId.value()];
            const hknpBody& bodyA = world->getBody(constraint.m_bodyIdA);
            const hknpBody& bodyB = world->getBody(constraint.m_bodyIdB);
            const hknpMotion* __restrict motionA = &world->getMotion(bodyA.m_motionId);
            const hknpMotion* __restrict motionB = &world->getMotion(bodyB.m_motionId);
            hknpSolverId solverIdA = motionA->m_solverId;
            hknpSolverId solverIdB = motionB->m_solverId;

            if (solverIdA.isValid() && solverIdB.isValid())
            {
                unsigned char cellIndexA = motionA->m_cellIndex;
                unsigned char cellIndexB = motionB->m_cellIndex;

                if (activePairStream && !bodyA.isStatic() && !bodyB.isStatic())
                {
                    hknpCollisionPair* __restrict activePair = activePairWriter.reserve(sizeof(hknpCollisionPair));
                    activePair->m_cell[0] = cellIndexA;
                    activePair->m_cell[1] = cellIndexB;
                    activePair->m_id[0] = solverIdA;
                    activePair->m_id[1] = solverIdB;
                    activePairWriter.advance(sizeof(hknpCollisionPair));
                }

                in.m_accumulatorAIndex = 0x7fff;
                in.m_accumulatorBIndex = 0x7fff;
                in.m_transformA = &bodyA.getTransform();
                in.m_transformB = &bodyB.getTransform();

                hkpConstraintQueryOut out;
                out.m_constraintRuntime = constraint.m_runtime;
                out.m_constraintRuntimeInMainMemory = out.m_constraintRuntime;

                out.m_jacobianSchemas = jacConstraintWriter.reserve<hkpJacobianSchema>(constraint.m_sizeOfSchemas);

                hknpJacobianHeaderSchema* __restrict header = _buildHeaderSchema(in, out, &constraint);
                header->m_bodyASolverIndex = solverIdA;
                header->m_bodyBSolverIndex = solverIdB;
                header->m_cellIndexA = cellIndexA;
                header->m_cellIndexB = cellIndexB;
                header->m_isLinkFlipped = static_cast<hkUint8>(hknpSpaceSplitter::isLinkFlipped(cellIndexA, cellIndexB));
                header->m_flags = constraint.m_flags;
                _initVelocityAccumulator(*motionA, velAccumA);
                _initVelocityAccumulator(*motionB, velAccumB);

                hknpSolverBuildJacobianFromAtomsNotContact(constraint.m_atoms, constraint.m_sizeOfAtoms, in, out);

                int* numTempsPtr = solverTempsWriter.reserve<int>();
                *numTempsPtr = constraint.m_numSolverElemTemps;
                solverTempsWriter.advance(sizeof(int));

                int solverTempsSize = constraint.m_numSolverElemTemps * sizeof(hkpSolverElemTemp);
                solverTempsWriter.reserve(solverTempsSize);
                solverTempsWriter.advance(solverTempsSize);

                int schemaSize = hkGetByteOffsetInt(header, out.m_jacobianSchemas.val());
                header->m_schemaSizeDiv16 = static_cast<hkUint8>(schemaSize >> 4);
                jacConstraintWriter.advance(schemaSize);
            }
        }

        if (currentLinkIndex != -1)
        {
            jacobianRange.setEndPoint(&jacConstraintWriter);
            jacobianRange.m_tempsRange.setEndPoint(&solverTempsWriter);
            if (!jacobianRange.isEmpty())
            {
                hknpCsAtomJacRange* presistentRange = jacConstraintWriter.reserve<hknpCsAtomJacRange>();
                *presistentRange = jacobianRange;
                grid[currentLinkIndex].appendPersistentRange(presistentRange);
                jacConstraintWriter.advance(sizeof(hknpCsAtomJacRange));
            }
        }

        if (activePairStream)
        {
            activePairWriter.finalize();
        }
        solverTempsWriter.finalize();
        jacConstraintWriter.finalize();
    }
}
}   // namespace ns_hknpConstraintAtomSolverSetup_buildJacobiansMt
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_NULL")

// @f4 0x1418f85f0  Havok/common/base/algorithm/sort/hkSort.inl:155
namespace ns_hkAlgorithm_explicitStackQuickSort_hknpConstraintAtomSolverSetup {
// src: PC_PDB_2019 0x1418f85f0

struct Elem {
    unsigned int a;
    unsigned int b;
    unsigned int key;
};

void LocalFn(Elem* base, int numMem) {
    if (numMem <= 1) {
        return;
    }
    Elem* lbStack[64];
    Elem* ubStack[64];
    int stackPos = 0;
    lbStack[0] = base;
    ubStack[0] = &base[numMem - 1];
    do {
        Elem* lb = lbStack[stackPos];
        Elem* ub = ubStack[stackPos];
        while (true) {
            Elem* j = lb;
            Elem* i = ub;
            Elem pivot = lb[(ub - lb) >> 1];
            do {
                while (j->key > pivot.key) {
                    j++;
                }
                while (pivot.key > i->key) {
                    i--;
                }
                if (i < j) {
                    break;
                }
                if (i != j) {
                    Elem tmp = *i;
                    *i = *j;
                    *j = tmp;
                }
                i--;
                j++;
            } while (j <= i);
            if (lb < i) {
                if (j < ub) {
                    if ((ub - j) > (i - lb)) {
                        lbStack[stackPos] = j;
                        ubStack[stackPos] = ub;
                        stackPos++;
                        ub = i;
                    } else {
                        lbStack[stackPos] = lb;
                        ubStack[stackPos] = i;
                        stackPos++;
                        lb = j;
                    }
                    continue;
                }
                ub = i;
                continue;
            }
            if (j < ub) {
                lb = j;
                continue;
            }
            break;
        }
        stackPos--;
    } while (stackPos >= 0);
}
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_hknpConstraintAtomSolverSetup

// @f4 0x1418f87b0  Havok/common/base/algorithm/sort/hkSort.inl:155
namespace ns_hkAlgorithm_explicitStackQuickSort_hknpConstraintAtomSolverSetup_2 {
namespace hknpConstraintAtomSolverSetup
{
	// src: PC_PDB_2019 0x1418f87b0
	struct hknpConstraintIdDiscriminant {};

	// src: PC_PDB_2019 0x1418f87b0
	typedef hkHandle<hkUint32, 2147483647, hknpConstraintIdDiscriminant> ConstraintId;

	// src: PC_PDB_2019 0x1418f87b0
	struct ConstraintState
	{
		unsigned short m_islandIndex;
		unsigned short m_linkIndex;
		ConstraintId m_constraintId;

		ConstraintState& operator=( const ConstraintState& other )
		{
			m_islandIndex = other.m_islandIndex;
			m_linkIndex = other.m_linkIndex;
			m_constraintId = other.m_constraintId;
			return *this;
		}
	};

	// src: PC_PDB_2019 0x1418f87b0
	struct SortReactivatedConstraintState
	{
		hkBool operator()( const ConstraintState& a, const ConstraintState& b ) const
		{
			return a.m_linkIndex == b.m_linkIndex ? a.m_constraintId < b.m_constraintId : a.m_linkIndex < b.m_linkIndex;
		}
	};
}

namespace hkAlgorithm
{
	template<typename T, typename L>
	void _explicitStackQuickSort( T* base, int numMem, L cmpLess );
}

// src: PC_PDB_2019 0x1418f87b0
template<>
void hkAlgorithm::_explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintState, hknpConstraintAtomSolverSetup::SortReactivatedConstraintState>(
	hknpConstraintAtomSolverSetup::ConstraintState* base,
	int numMem,
	hknpConstraintAtomSolverSetup::SortReactivatedConstraintState cmpLess )
{
	typedef hknpConstraintAtomSolverSetup::ConstraintState State;

	State swap;
	State pivot;
	const int maxDepth = sizeof( base ) * 8;

	if( numMem <= 1 )
		return;

	State* lbStack[maxDepth];
	State* ubStack[maxDepth];

	lbStack[0] = base;
	ubStack[0] = base + ( numMem - 1 );

	for( int stackPos = 0; stackPos >= 0; stackPos-- )
	{
		State* lb = lbStack[stackPos];
		State* ub = ubStack[stackPos];
		while( true )
		{
			State* j = lb;
			State* i = ub;

			pivot = lb[( ub - lb ) >> 1];
			do
			{
				while( cmpLess( *j, pivot ) ) { j++; }
				while( cmpLess( pivot, *i ) ) { i--; }

				if( i >= j )
				{
					if( i != j )
					{
						swap = *i;
						*i = *j;
						*j = swap;
					}
					i--;
					j++;
				}
			} while( j <= i );

			if( lb < i )
			{
				if( j < ub )
				{
					// Stack the smaller of the two sub-parts
					if( ub - j > i - lb )
					{
						lbStack[stackPos] = j;
						ubStack[stackPos++] = ub;
						ub = i;
					}
					else
					{
						lbStack[stackPos] = lb;
						ubStack[stackPos++] = i;
						lb = j;
					}
					continue;
				}
				else
				{
					ub = i;
					continue;
				}
			}
			else
			{
				if( j < ub )
				{
					lb = j;
					continue;
				}
			}
			break;
		}
	}
}
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_hknpConstraintAtomSolverSetup_2

// @f4 0x1418f89a0  Havok/common/base/algorithm/sort/hkSort.inl:244
namespace ns_hkAlgorithm_explicitStackQuickSort_hknpConstraintAtomSolverSetup_3 {
// src: PC_PDB_2019 0x1418f89a0

struct Elem {
    unsigned int a;
    unsigned int b;
    unsigned int key;
};

void LocalFn(Elem* base, int numMem) {
    if (numMem <= 1) {
        return;
    }
    Elem* loStack[64];
    Elem* hiStack[64];
    int sp = 0;
    loStack[0] = base;
    hiStack[0] = &base[numMem - 1];
    do {
        Elem* lo = loStack[sp];
        Elem* hi = hiStack[sp];
        while (true) {
            Elem* l = lo;
            Elem* r = hi;
            Elem pivot = lo[(hi - lo) >> 1];
            do {
                while (l->key > pivot.key) {
                    l++;
                }
                while (pivot.key > r->key) {
                    r--;
                }
                if (r < l) {
                    break;
                }
                if (r != l) {
                    Elem tmp = *r;
                    *r = *l;
                    *l = tmp;
                }
                r--;
                l++;
            } while (l <= r);
            if (lo < r) {
                if (l < hi) {
                    if ((hi - l) > (r - lo)) {
                        loStack[sp] = l;
                        hiStack[sp] = hi;
                        sp++;
                        hi = r;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = r;
                        sp++;
                        lo = l;
                    }
                    continue;
                }
                hi = r;
                continue;
            }
            if (l < hi) {
                lo = l;
                continue;
            }
            break;
        }
        sp--;
    } while (sp >= 0);
}
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_hknpConstraintAtomSolverSetup_3

// @f4 0x1418f8b60  Havok/common/base/algorithm/sort/hkSort.inl:244
namespace ns_hkAlgorithm_explicitStackQuickSort_hknpConstraintAtomSolverSetup_4 {
namespace hknpConstraintAtomSolverSetup
{
	// src: PC_PDB_2019 0x1418f8b60
	struct hknpConstraintIdDiscriminant {};

	// src: PC_PDB_2019 0x1418f8b60
	typedef hkHandle<hkUint32, 2147483647, hknpConstraintIdDiscriminant> ConstraintId;

	// src: PC_PDB_2019 0x1418f8b60
	struct ConstraintState
	{
		unsigned short m_islandIndex;
		unsigned short m_linkIndex;
		ConstraintId m_constraintId;

		ConstraintState& operator=( const ConstraintState& other )
		{
			m_islandIndex = other.m_islandIndex;
			m_linkIndex = other.m_linkIndex;
			m_constraintId = other.m_constraintId;
			return *this;
		}
	};

	// src: PC_PDB_2019 0x1418f8b60
	struct SortReactivatedConstraintState
	{
		hkBool operator()( const ConstraintState& a, const ConstraintState& b ) const
		{
			return a.m_linkIndex == b.m_linkIndex ? a.m_constraintId < b.m_constraintId : a.m_linkIndex < b.m_linkIndex;
		}
	};
}

namespace hkAlgorithm
{
	template<typename T, typename L>
	void explicitStackQuickSort( T* base, int numMem, L cmpLess );
}

// src: PC_PDB_2019 0x1418f8b60
template<>
void hkAlgorithm::explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintState, hknpConstraintAtomSolverSetup::SortReactivatedConstraintState>(
	hknpConstraintAtomSolverSetup::ConstraintState* base,
	int numMem,
	hknpConstraintAtomSolverSetup::SortReactivatedConstraintState cmpLess )
{
	typedef hknpConstraintAtomSolverSetup::ConstraintState State;

	State swap;
	State pivot;
	const int maxDepth = sizeof( base ) * 8;

	if( numMem <= 1 )
		return;

	State* lbStack[maxDepth];
	State* ubStack[maxDepth];

	lbStack[0] = base;
	ubStack[0] = base + ( numMem - 1 );

	for( int stackPos = 0; stackPos >= 0; stackPos-- )
	{
		State* lb = lbStack[stackPos];
		State* ub = ubStack[stackPos];
		while( true )
		{
			State* j = lb;
			State* i = ub;

			pivot = lb[( ub - lb ) >> 1];
			do
			{
				while( cmpLess( *j, pivot ) ) { j++; }
				while( cmpLess( pivot, *i ) ) { i--; }

				if( i >= j )
				{
					if( i != j )
					{
						swap = *i;
						*i = *j;
						*j = swap;
					}
					i--;
					j++;
				}
			} while( j <= i );

			if( lb < i )
			{
				if( j < ub )
				{
					// Stack the smaller of the two sub-parts
					if( ub - j > i - lb )
					{
						lbStack[stackPos] = j;
						ubStack[stackPos++] = ub;
						ub = i;
					}
					else
					{
						lbStack[stackPos] = lb;
						ubStack[stackPos++] = i;
						lb = j;
					}
					continue;
				}
				else
				{
					ub = i;
					continue;
				}
			}
			else
			{
				if( j < ub )
				{
					lb = j;
					continue;
				}
			}
			break;
		}
	}
}
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_hknpConstraintAtomSolverSetup_4

// @f4 0x1418f8e90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerTempAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f8e90)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerTempAllocator

// @f4 0x1418f8ff0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintGroup_reserve {
struct HashSlot;
struct HashTable;
struct LocalHashSlot;
struct LocalHashTable;

struct HashSlotCopy
{
    uint32_t value;
};

struct HashTableCopy
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

HashSlotCopy* hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintGroup_reserve(HashTableCopy* table, HashSlotCopy* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve((HashSlot*)(slot), alloc, (HashTable*)(table), n, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintGroup_reserve

// @f4 0x1418f9040  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int capacity = table->count & 0x3FFFFFFF;
    if (capacity < n)
    {
        const int cap2 = capacity * 2;
        if (n < cap2)
            n = cap2;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_reserve

// @f4 0x1418f9090  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_setSize {
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418f9090
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_setSize

// @f4 0x1418f90f0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_setSize_2 {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1418f90f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintState
    {
        unsigned short   m_islandIndex;
        unsigned short   m_linkIndex;
        hknpConstraintId m_constraintId;
    };
};

template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize(hkMemoryAllocator& alloc, int n, hknpConstraintAtomSolverSetup::ConstraintState const& fill);
}   // namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_setSize_2

// @f4 0x1418f91d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerTempAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f91d0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerTempAllocator

// @f4 0x1418f9380  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_ConstraintGroup {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_reserve_ConstraintGroup(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, (void*)&hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_ConstraintGroup

// @f4 0x1418f93e0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_ConstraintState {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_reserve_ConstraintState(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerTempAllocator_s_alloc, (LocalHashTable*)table, size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_ConstraintState

// @f4 0x1418f9490  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerHeapAllocator {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418f9490
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerHeapAllocator

// @f4 0x1418f94f0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerTempAllocator {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerTempAllocator { hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    static void constructWithCopy(T* t, int n, const T& tcopy) { for (int i = 0; i < n; ++i) { t[i] = tcopy; } }
    __forceinline hkResult _reserve(hkMemoryAllocator& a, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(a, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    __forceinline void _setSize(hkMemoryAllocator& a, int n, const T& fill) {
        _reserve(a, n);
        const int numToAdd = n - m_size;
        constructWithCopy(m_data + m_size, numToAdd, fill);
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size, const T& fill);
};
class hknpConstraintAtomSolverSetup { public: struct ConstraintState { unsigned short m_islandIndex; unsigned short m_linkIndex; hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId; }; };
typedef hknpConstraintAtomSolverSetup::ConstraintState CState;

// src: PC_PDB_2019 0x1418f94f0
template <>
void hkArray<CState, hkContainerTempAllocator>::setSize(int size, const CState& fill)
{
    hkArrayBase<CState>::_setSize(hkContainerTempAllocator().get(this), size, fill);
}
}   // namespace ns_hkArray_setSize_hknpConstraintAtomSolverSetup_ConstraintState_hkContainerTempAllocator
