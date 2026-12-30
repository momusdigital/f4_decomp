// Functions of Havok/physics/physics/dynamics/solver/hknpSolverData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSlot.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "shared/hkFixedArray.h"
#include "hkAabb16.h"
#include "shared/hkSignal.h"
#include "shared/hknpBroadPhase.h"
#include "havok_base.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkCommand.h"
#include "types/hkCriticalSection.h"

// @f4 0x1418f3df0  Havok/physics/physics/dynamics/solver/hknpSolverData.cpp:35
namespace ns_hknpSolverData_ctor {
extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;

// src: PC_PDB_2019 hkBlockStreamBase::Range, LinkedRange, Stream
class hkBlockStreamBase
{
  public:
    struct Block;
    class __declspec(align(16)) Range
    {
      public:
        Block *m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
        __forceinline Range() : m_numElements(0)
        {
        }
        __forceinline void clear()
        {
            m_startBlock = 0;
            m_numElements = 0;
        }
    };
    class LinkedRange : public Range
    {
      public:
        LinkedRange *m_next;
        __forceinline LinkedRange() : m_next(0)
        {
        }
        __forceinline void clear()
        {
            Range::clear();
            m_next = 0;
        }
    };
    class Stream
    {
      public:
        hkBlockStreamAllocator *m_allocator;
        int m_numTotalElements;
        Stream *m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block *, 24> m_blocks;
        void initBlockStream(hkThreadLocalBlockStreamAllocator *, bool);
    };
};
template <class T> class hkBlockStream : public hkBlockStreamBase::Stream
{
};
struct hknpCdPair;
class hknpCdPairStream : public hkBlockStream<hknpCdPair>
{
};

// src: PC_PDB_2019 hknpCsJacRange, hknpCsJacAndTempsRange, hknpCsAtomJacRange
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
  public:
    hkUint8 m_solverId;
    __forceinline hknpCsJacRange(hkUint8 solverId = 0) : m_solverId(solverId)
    {
    }
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
  public:
    hkBlockStreamBase::Range m_tempsRange;
    __forceinline hknpCsJacAndTempsRange(hkUint8 solverId = 0) : hknpCsJacRange(solverId)
    {
    }
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
  public:
    __forceinline hknpCsAtomJacRange() : hknpCsJacAndTempsRange(1)
    {
    }
};
// src: PC_PDB_2019 hknpCsContactJacWriter::SolveStateInfo
class hknpCsContactJacWriter
{
  public:
    struct SolveStateInfo
    {
        int totalBytes;
        int maxNumPoints;
        __forceinline SolveStateInfo() : totalBytes(0), maxNumPoints(0)
        {
        }
    };
};
// src: PC_PDB_2019 hknpCsContactJacRange
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
  public:
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;
};

// src: PC_PDB_2019 hknpGrid<hknpCsContactJacRange>, hknpCsContactJacGrid
// The grids contain aligned solver ranges.
template <class T> class __declspec(align(16)) hknpGrid
{
  public:
    hkArray<T> m_entries;
    __forceinline void setSize(int count)
    {
        m_entries._setSize(hkContainerHeapAllocator_s_alloc, count);
        for (int i = 0; i < m_entries.getSize(); ++i)
            m_entries[i].clear();
    }
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
};

class hknpCsUint8Writer;
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSolverStep;
class hknpSolverVelocity;
struct hknpIdxRange;
// src: PC_PDB_2019 hknpConstraintSolver; the Jacobian-format query is inferred.
class hknpConstraintSolver : public hkReferencedObject
{
  public:
    virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &,
                                                 const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *,
                                                 hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
    virtual int getJacobianType() const = 0;
};
// src: PC_PDB_2019 hknpModifierManager and its nested entry types
// Only the prefix through the constraint solver table is needed here.
class hknpModifierManager
{
  public:
    struct ModifierEntry
    {
        hkUint32 m_enablingFlags;
        hknpModifier *m_modifier;
    };
    struct ModifierEntries
    {
        int m_allEnablingFlags;
        int m_numModifiers;
        ModifierEntry m_entries[8];
    };
    ModifierEntries m_modifiersPerFunction[10];
    hknpWeldingModifier *m_neighborWeldingModifier;
    hknpWeldingModifier *m_motionWeldingModifier;
    hknpWeldingModifier *m_triangleWeldingModifier;
    hknpConstraintSolver *m_constraintSolvers[8];
};
class hknpWorld;
// src: PC_PDB_2019 hknpSimulationThreadContext (prefix)
class hknpSimulationThreadContext
{
  public:
    hknpWorld *m_world;
    const hknpBodyQuality *m_qualities;
    unsigned int m_numQualities;
    const hknpMaterial *m_materials;
    unsigned int m_numMaterials;
    const hknpMotionProperties *m_motionProperties;
    hknpModifierManager *m_modifierManager;
};
class hknpSimulationContext;
// src: PC_PDB_2019 hknpSolverData, hknpSolverData::ThreadData
class hknpSolverData : public hkBaseObject
{
  public:
    struct ThreadData
    {
        hknpCdPairStream m_activePairStream;
        hkBlockStream<unsigned char> m_jacMovingStream;
        hkBlockStream<unsigned char> m_jacFixedStream;
        hkBlockStream<unsigned char> m_jacConstraintsStream;
        hkBlockStream<unsigned char> m_solverTempsStream;
        ~ThreadData();
    };
    hknpCsContactJacGrid m_jacMovingGrid;
    hknpCsContactJacGrid m_jacFixedGrid;
    hknpCsAtomJacGrid m_jacConstraintsGrid;
    hkBlockStream<unsigned char> m_contactSolverTempsStream;
    hkArray<ThreadData> m_threadData;
    hknpSimulationContext *m_simulationContext;
    virtual ~hknpSolverData();
    hknpSolverData(const hknpSimulationThreadContext &, hkThreadLocalBlockStreamAllocator *,
                   hkThreadLocalBlockStreamAllocator *, int, int, int);
};
static_assert(sizeof(hkBlockStreamBase::Stream) == 256, "stream size");
static_assert(sizeof(hknpCsContactJacRange) == 80, "contact range size");
static_assert(sizeof(hknpCsAtomJacRange) == 64, "atom range size");
static_assert(sizeof(hknpSolverData::ThreadData) == 1280, "thread data size");
static_assert(sizeof(hknpSolverData) == 352, "solver data size");
static_assert(offsetof(hknpSolverData, m_threadData) == 320, "thread data offset");
static_assert(offsetof(hknpModifierManager, m_constraintSolvers) == 1384, "solver table offset");

// src: PC_PDB_2019 0x1418f3df0
hknpSolverData::hknpSolverData(const hknpSimulationThreadContext &tl,
                               hkThreadLocalBlockStreamAllocator *jacobianAllocator,
                               hkThreadLocalBlockStreamAllocator *tempAllocator, int numThreads, int numCells,
                               int numLinks)
{
    bool zeroJacobians = tl.m_modifierManager->m_constraintSolvers[0]->getJacobianType() == 1;
    m_threadData._setSize(hkContainerHeapAllocator_s_alloc, numThreads);
    for (int i = 0; i < numThreads; ++i)
    {
        ThreadData &data = m_threadData[i];
        data.m_jacMovingStream.initBlockStream(jacobianAllocator, zeroJacobians);
        data.m_jacFixedStream.initBlockStream(jacobianAllocator, zeroJacobians);
        data.m_activePairStream.initBlockStream(tempAllocator, false);
        data.m_jacConstraintsStream.initBlockStream(tempAllocator, zeroJacobians);
        data.m_solverTempsStream.initBlockStream(tempAllocator, false);
    }
    m_jacMovingGrid.setSize(numLinks);
    m_jacFixedGrid.setSize(numCells);
    m_jacConstraintsGrid.setSize(numLinks);
    m_contactSolverTempsStream.initBlockStream(tempAllocator, false);
}
}   // namespace ns_hknpSolverData_ctor

// @f4 0x1418f4f70  Havok/physics/physics/dynamics/solver/hknpSolverData.cpp:301
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpSolverData_addImmediateConstraint {
// src: PC_PDB_2019 0x1418f4f70

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> class hkBlockStream;
template<class T0> class hknpGrid;
template<class T0> struct hkSignal1;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<int V0> struct hknpMxContactJacobianBase;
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
class hkPrimaryCommandDispatcher;
class hkRefCountedProperties;
class hkSecondaryCommandDispatcher;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hkUnionFind;
class hknpActionManager;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
class hknpCdPairStream;
class hknpCollisionCacheManager;
class hknpCollisionDetector;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
struct hknpCollisionPair;
class hknpCollisionQueryDispatcherBase;
class hknpCommandGrid;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
class hknpConstraintManager;
class hknpConstraintSolver;
class hknpContactConstraintSolver;
struct hknpContactJacobian;
class hknpCsAbstractJacGrid;
class hknpCsAtomJacGrid;
class hknpCsAtomJacRange;
class hknpCsContactJacGrid;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsContactJacWriter;
class hknpCsJacAndTempsRange;
class hknpCsJacRange;
class hknpDeactivationManager;
struct hknpDeactivationState;
class hknpDeactivationStepInfo;
struct hknpDeactivationThreadData;
class hknpEventDispatcher;
struct hknpIdxRange;
struct hknpImmediateConstraintIdDiscriminant;
class hknpInplaceTriangleShape;
class hknpInternalCommandProcessor;
struct hknpManifold;
class hknpMaterial;
class hknpMaterialLibrary;
class hknpModifier;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
struct hknpSolverIdDiscriminant;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpSpaceSplitterData;
struct hknpStepInput;
class hknpSurfaceVelocity;
class hknpThreadSafetyCheck;
class hknpTriangleShape;
class hknpWeldingModifier;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
namespace hkBlockStreamBase {
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
namespace hkBlockStreamBase {
    class Writer
    {
    public:
        hkBlockStreamBase::Stream* m_blockStream;   // 0x0
        hkBlockStreamBase::Block* m_currentBlock;   // 0x8
        int m_currentByteLocation;   // 0x10
        int m_currentBlockNumElems;   // 0x14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;   // 0x18
        hkBool m_finalized;   // 0x20
        int m_accessSize;   // 0x24
    };
}
template<> class hkBlockStream<unsigned char> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
template<> class hkBlockStream<hknpCollisionPair> : public hkBlockStreamBase::Stream
{
public:
};
struct hknpCollisionPair
{
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_id[2];   // 0x0
    unsigned char m_cell[2];   // 0x8
};
class hknpCdPairStream : public hkBlockStream<hknpCollisionPair>
{
public:
};
namespace hkBlockStreamBase {
    class Range
    {
    public:
        hkBlockStreamBase::Block* m_startBlock;   // 0x0
        unsigned short m_startByteLocation;   // 0x8
        unsigned short m_startBlockNumElements;   // 0xa
        int m_numElements;   // 0xc
    };
}
namespace hkBlockStreamBase {
    class LinkedRange : public hkBlockStreamBase::Range
    {
    public:
        hkBlockStreamBase::LinkedRange* m_next;   // 0x10
        unsigned char pad_0018[0x8];
    };
}
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;   // 0x20
    unsigned char pad_0021[0xf];
};
class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
    hkBlockStreamBase::Range m_tempsRange;   // 0x30
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange
{
public:
};
template<class T0> class hknpGrid
{
public:
    hkArray<T0,hkContainerHeapAllocator> m_entries;   // 0x0
};
class hknpCsAtomJacGrid : public hknpGrid<hknpCsAtomJacRange>
{
public:
};
class hknpCsContactJacWriter : public hkBlockStream<unsigned char>::Writer
{
public:
    struct SolveStateInfo;
    struct SolveStateInfo
    {
        int totalBytes;   // 0x0
        int maxNumPoints;   // 0x4
    };
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;   // 0x28
};
class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
    hknpCsContactJacWriter::SolveStateInfo m_solveStateInfo;   // 0x40
    unsigned char pad_0048[0x8];
};
class hknpCsContactJacGrid : public hknpGrid<hknpCsContactJacRange>
{
public:
};
class hknpSolverData : public hkBaseObject
{
public:
    struct SimpleMaterial;
    struct ThreadData;
    struct ThreadData
    {
        hknpCdPairStream m_activePairStream;   // 0x0
        hkBlockStream<unsigned char> m_jacMovingStream;   // 0x100
        hkBlockStream<unsigned char> m_jacFixedStream;   // 0x200
        hkBlockStream<unsigned char> m_jacConstraintsStream;   // 0x300
        hkBlockStream<unsigned char> m_solverTempsStream;   // 0x400
    };
    virtual ~hknpSolverData();   // slot 0 (+0x0)
    virtual void clear(hkThreadLocalBlockStreamAllocator * jacobianAllocator, hkThreadLocalBlockStreamAllocator * tempAllocator);   // slot 2 (+0x10)
    virtual void addImmediateContactConstraint(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hknpManifold const & manifold, hknpMaterial const * childMaterialA, hknpMaterial const * childMaterialB, hknpSolverData::SimpleMaterial const & material, hknpMxContactJacobianBase<1> * * mxJacOut, int * mxIdOut);   // slot 3 (+0x18)
    virtual void addImmediateContactConstraintUsingJacobian(hknpContactJacobian const * jac);   // slot 4 (+0x20)
    virtual void addImmediateConstraint(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData * data, hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> immId, unsigned char additionalFlags);   // slot 5 (+0x28), the target
    unsigned char pad_0008[0x8];
    hknpCsContactJacGrid m_jacMovingGrid;   // 0x10
    hknpCsContactJacGrid m_jacFixedGrid;   // 0x20
    hknpCsAtomJacGrid m_jacConstraintsGrid;   // 0x30
    hkBlockStream<unsigned char> m_contactSolverTempsStream;   // 0x40
    hkArray<hknpSolverData::ThreadData,hkContainerHeapAllocator> m_threadData;   // 0x140
    hknpSimulationContext* m_simulationContext;   // 0x150
    unsigned char pad_0158[0x8];
};
namespace hkBlockStreamBase {
    struct Block
    {
        unsigned int m_numElementsAndBytesUsed;   // 0x0
        int m_blockIndexInStream;   // 0x4
        hkBlockStreamBase::Block* m_next;   // 0x8
        hkBlockStreamAllocator* m_allocator;   // 0x10
        hkBlockStreamBase::Stream* m_blockStream;   // 0x18
        unsigned char m_data[4064];   // 0x20
    };
}
class hkThreadLocalBlockStreamAllocator
{
public:
    int m_threadId;   // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_blockStreamAllocator;   // 0x8
    hkPadSpu<int> m_numFreeBlocks;   // 0x10
    hkBlockStreamBase::Block* m_freeBlocks[8];   // 0x18
};
struct hknpSolverIdDiscriminant
{
};
template<> class hkBlockStream<hkCommand> : public hkBlockStreamBase::Stream
{
public:
    class Writer;
    class Writer : public hkBlockStreamBase::Writer
    {
    public:
    };
};
class hknpCommandGrid : public hknpGrid<hkBlockStreamBase::LinkedRange>
{
public:
};
class hknpInplaceTriangleShape
{
public:
    unsigned char m_buffer[240];   // 0x0
};
class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld *> m_world;   // 0x0
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x8
    hkPadSpu<unsigned int> m_numQualities;   // 0x10
    hkPadSpu<hknpMaterial const *> m_materials;   // 0x18
    hkPadSpu<unsigned int> m_numMaterials;   // 0x20
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x28
    hkPadSpu<hknpModifierManager *> m_modifierManager;   // 0x30
    hkPadSpu<hknpShapeTagCodec const *> m_shapeTagCodec;   // 0x38
    hknpContactSolverType::Enum m_contactSolverType;   // 0x40
    unsigned char pad_0044[0xc];
    hknpInplaceTriangleShape m_triangleShapePrototype0;   // 0x50
    hknpInplaceTriangleShape m_triangleShapePrototype1;   // 0x140
    hkPadSpu<hknpTriangleShape *> m_triangleShapePrototypes[2];   // 0x230
    hkPadSpu<hknpDeactivationThreadData *> m_deactivationData;   // 0x240
    hkPadSpu<hknpSolverStepInfo *> m_solverStepInfo;   // 0x248
    hkPadSpu<hknpDeactivationStepInfo *> m_deactivationStepInfo;   // 0x250
    hkPadSpu<hknpGrid<hknpIdxRange> *> m_cellIdxToGlobalSolverId;   // 0x258
    hkPadSpu<hknpSpaceSplitterData *> m_spaceSplitterData;   // 0x260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;   // 0x268
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_tempAllocator;   // 0x270
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_heapAllocator;   // 0x278
    hkPadSpu<hkThreadLocalBlockStreamAllocator *> m_jacobianAllocator;   // 0x280
    hknpCsContactJacInjector* m_jacInjectors[3];   // 0x288
    hkBlockStream<hkCommand> m_commandBlockStream;   // 0x2a0
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;   // 0x3a0
    hkPadSpu<hknpCommandGrid *> m_commandGrid;   // 0x3a8
    hkBlockStreamBase::LinkedRange m_currentGridEntryRange;   // 0x3b0
    int m_currentGridEntryDebug;   // 0x3d0
    unsigned char pad_03d4[0xc];
};
class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();   // callee 0x141774f30
    hkTaskGraph* m_taskGraph;   // 0x0
    int m_numCpuThreads;   // 0x8
    int m_numSpuThreads;   // 0xc
    hknpSimulationThreadContext m_threadContexts[12];   // 0x10
    hknpCommandGrid m_commandGrid;   // 0x2e90
    hkBlockStream<hkCommand> m_deferredCommandStream;   // 0x2ea0
    hkThreadLocalBlockStreamAllocator* m_deferredCommandStreamAllocator;   // 0x2fa0
    unsigned char pad_2fa8[0x8];
};
struct hkTaskGraph
{
    struct Dependency;
    struct TaskInfo;
    hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator> m_tasks;   // 0x0
    hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator> m_dependencies;   // 0x10
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;   // 0x0
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
};
class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;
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
class hknpConstraintManager
{
public:
    hknpWorld* m_world;   // 0x0
    hknpConstraint* m_constraintBuffer;   // 0x8
    unsigned int m_capacity;   // 0x10
    hkBool m_constraintBufferIsUserOwned;   // 0x14
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;   // 0x18
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;   // 0x1c
    unsigned int m_numAllocatedConstraints;   // 0x20
    unsigned int m_numDestroyedConstraints;   // 0x24
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;   // 0x28
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;   // 0x0
    hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;   // 0x8
    hkBool m_motionBufferIsUserOwned;   // 0x18
    hknpMotionId m_firstFreeMotionId;   // 0x1c
    hknpMotionId m_firstMarkedMotionId;   // 0x20
    unsigned int m_numAllocatedMotions;   // 0x24
    unsigned int m_numMarkedMotions;   // 0x28
    unsigned int m_peakMotionIndex;   // 0x2c
    hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;   // 0x30
    hkBool m_isLocked;   // 0x40
};
class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;   // 0x0
    hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;   // 0x10
    hkBool m_isAnyShapeMutated;   // 0x20
};
class hknpThreadSafetyCheck
{
public:
    struct State;
    struct State
    {
        unsigned int m_numReaders : 5;   // 0x0
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    void acquireReadAccess();   // callee 0x1414b2500
    void releaseReadAccess();   // callee 0x1414b2640
    hknpThreadSafetyCheck::State m_state;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x8
    hkBool m_enabled;   // 0x30
};
struct hknpWorldCinfo
{
    enum LeavingBroadPhaseBehavior {};
    enum SimulationType {};
    int m_bodyBufferCapacity;   // 0x0
    hknpBody* m_userBodyBuffer;   // 0x8
    int m_motionBufferCapacity;   // 0x10
    hknpMotion* m_userMotionBuffer;   // 0x18
    int m_constraintBufferCapacity;   // 0x20
    hknpConstraint* m_userConstraintBuffer;   // 0x28
    hkBlockStreamAllocator* m_persistentStreamAllocator;   // 0x30
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x38
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x40
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x48
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x50
    int m_numSplitterCells;   // 0x54
    hkVector4f m_gravity;   // 0x60
    hkBool m_enableContactCaching;   // 0x70
    hkBool m_mergeEventsBeforeDispatch;   // 0x71
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x72
    hkAabb m_broadPhaseAabb;   // 0x80
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;   // 0xa0
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0xa8
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0xb0
    float m_collisionTolerance;   // 0xb8
    float m_relativeCollisionAccuracy;   // 0xbc
    hkBool m_enableWeldingForDefaultObjects;   // 0xc0
    hkBool m_enableWeldingForCriticalObjects;   // 0xc1
    float m_solverTau;   // 0xc4
    float m_solverDamp;   // 0xc8
    int m_solverIterations;   // 0xcc
    int m_solverMicrosteps;   // 0xd0
    float m_defaultSolverTimestep;   // 0xd4
    float m_maxApproachSpeedForHighQualitySolver;   // 0xd8
    hkBool m_enableDeactivation;   // 0xdc
    hkBool m_deleteCachesOnDeactivation;   // 0xdd
    int m_largeIslandSize;   // 0xe0
    hkBool m_enableSolverDynamicScheduling;   // 0xe4
    hknpContactSolverType::Enum m_contactSolverType;   // 0xe8
    float m_unitScale;   // 0xec
    hkBool m_applyUnitScaleToStaticConstants;   // 0xf0
};
template<class T0> struct hkSignal1 : public hkSignal
{
};
template<class T0, class T1> struct hkSignal2 : public hkSignal
{
    void fire(T0 a, T1 b);
};
template<class T0, class T1, class T2> struct hkSignal3 : public hkSignal
{
};
struct hknpWorldSignals
{
    struct BodyAddedSignal;
    struct BodyAttachToCompoundSignal;
    struct BodyBufferChangedSignal;
    struct BodyBufferFullSignal;
    struct BodyChangedSignal;
    struct BodyCreatedSignal;
    struct BodyDestroyedSignal;
    struct BodyDetachToCompoundSignal;
    struct BodyRemovedSignal;
    struct BodyShapeSetSignal;
    struct BodySwitchStaticDynamicSignal;
    struct ConstraintBufferChangedSignal;
    struct ConstraintBufferFullSignal;
    struct ConstraintCreatedSignal;
    struct ConstraintDestroyedSignal;
    struct ConstraintDisabledSignal;
    struct ConstraintEnabledSignal;
    struct ImmediateConstraintAddedSignal;
    struct MotionBufferChangedSignal;
    struct MotionBufferFullSignal;
    struct MotionCreatedSignal;
    struct MotionDestroyedSignal;
    struct PostCollideSignal;
    struct PostSolveSignal;
    struct PreCollideSignal;
    struct PreSolveSignal;
    struct StaticBodyMovedSignal;
    struct WorldDestroyedSignal;
    struct WorldShiftedSignal;
    struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
    {
    };
    struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
    {
    };
    struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
    {
    };
    struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
    {
    };
    struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
    {
    };
    struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
    {
    };
    struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
    {
    };
    struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
    {
    };
    struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
    {
    };
    struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
    {
    };
    struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
    {
    };
    struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
    {
    };
    struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
    {
    };
    struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
    {
    };
    struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
    {
    };
    struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
    {
    };
    struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
    {
    };
    struct PostSolveSignal : public hkSignal1<hknpWorld *>
    {
    };
    hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;   // 0x0
    hknpWorldSignals::WorldShiftedSignal m_worldShifted;   // 0x8
    hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;   // 0x10
    hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;   // 0x18
    hknpWorldSignals::BodyCreatedSignal m_bodyCreated;   // 0x20
    hknpWorldSignals::BodyAddedSignal m_bodyAdded;   // 0x28
    hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;   // 0x30
    hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;   // 0x38
    hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;   // 0x40
    hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;   // 0x48
    hknpWorldSignals::MotionCreatedSignal m_motionCreated;   // 0x50
    hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;   // 0x58
    hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;   // 0x60
    hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;   // 0x68
    hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;   // 0x70
    hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;   // 0x78
    hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;   // 0x80
    hknpWorldSignals::BodyChangedSignal m_bodyChanged;   // 0x88
    hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;   // 0x90
    hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;   // 0x98
    hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;   // 0xa0
    hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;   // 0xa8
    hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;   // 0xb0
    hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;   // 0xb8
    hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;   // 0xc0
    hknpWorldSignals::PreCollideSignal m_preCollide;   // 0xc8
    hknpWorldSignals::PostCollideSignal m_postCollide;   // 0xd0
    hknpWorldSignals::PreSolveSignal m_preSolve;   // 0xd8
    hknpWorldSignals::PostSolveSignal m_postSolve;   // 0xe0
};
class hknpWorld : public hkReferencedObject
{
public:
    enum SimulationStage {};
    hknpBodyManager m_bodyManager;   // 0x10
    hknpMotionManager m_motionManager;   // 0xd8
    hknpConstraintManager m_constraintManager;   // 0x120
    hknpModifierManager* m_modifierManager;   // 0x150
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;   // 0x158
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;   // 0x160
    hknpSimulation* m_simulation;   // 0x168
    hknpSpaceSplitter* m_spaceSplitter;   // 0x170
    hknpBroadPhase* m_broadPhase;   // 0x178
    hkIntSpaceUtil m_intSpaceUtil;   // 0x180
    hkSimdFloat32 m_collisionTolerance;   // 0x1e0
    hknpCollisionCacheManager* m_collisionCacheManager;   // 0x1f0
    hknpCollisionDispatcher* m_collisionDispatcher;   // 0x1f8
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;   // 0x200
    hkBool m_contactCachingEnabled;   // 0x208
    hkBlockStream<char> m_lastFrameContactData;   // 0x210
    hknpContactSolverType::Enum m_contactSolverType;   // 0x310
    hknpContactConstraintSolver* m_contactSolver;   // 0x318
    hknpConstraintAtomSolver* m_constraintAtomSolver;   // 0x320
    hknpSolverInfo m_solverInfo;   // 0x330
    hkBool m_enableSolverDynamicScheduling;   // 0x470
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;   // 0x478
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;   // 0x488
    hkBool m_deactivationEnabled;   // 0x498
    hknpDeactivationManager* m_deactivationManager;   // 0x4a0
    hkBool m_deleteCachesOnDeactivation;   // 0x4a8
    hknpWorldSignals m_signals;   // 0x4b0
    hkPrimaryCommandDispatcher* m_commandDispatcher;   // 0x598
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;   // 0x5a0
    unsigned __int64 m_userData;   // 0x5a8
    hkVector4f m_gravity;   // 0x5b0
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;   // 0x5c0
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;   // 0x5c8
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;   // 0x5d0
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;   // 0x5d8
    hkBitField m_dirtyMaterials;   // 0x5e0
    hkBitField m_dirtyQualities;   // 0x5f8
    hknpShapeManager m_shapeManager;   // 0x610
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;   // 0x638
    hknpNullShapeTagCodec* m_nullShapeTagCodec;   // 0x640
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;   // 0x648
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;   // 0x650
    hkBool m_consistencyChecksEnabled;   // 0x658
    hknpPostCollideTask* m_postCollideTask;   // 0x660
    hknpPostSolveTask* m_postSolveTask;   // 0x668
    hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;   // 0x670
    hknpSimulationContext* m_simulationContext;   // 0x678
    hknpActionManager* m_actionManager;   // 0x680
    hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;   // 0x688
    hkBool m_mergeEventsBeforeDispatch;   // 0x689
    hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;   // 0x68a
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};
class hknpMaterial
{
public:
    enum CombinePolicy {};
    enum MassChangerCategory {};
    enum TriggerType {};
    hkStringPtr m_name;   // 0x0
    unsigned int m_isExclusive;   // 0x8
    hknpCollisionFlags m_flags;   // 0xc
    hkEnum<hknpMaterial::TriggerType,unsigned char> m_triggerType;   // 0x10
    hkUFloat8 m_triggerManifoldTolerance;   // 0x11
    hkHalf m_dynamicFriction;   // 0x12
    hkHalf m_staticFriction;   // 0x14
    hkHalf m_restitution;   // 0x16
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_frictionCombinePolicy;   // 0x18
    hkEnum<hknpMaterial::CombinePolicy,unsigned char> m_restitutionCombinePolicy;   // 0x19
    hkHalf m_weldingTolerance;   // 0x1a
    float m_maxContactImpulse;   // 0x1c
    float m_fractionOfClippedImpulseToApply;   // 0x20
    hkEnum<hknpMaterial::MassChangerCategory,unsigned char> m_massChangerCategory;   // 0x24
    hkHalf m_massChangerHeavyObjectFactor;   // 0x26
    hkHalf m_softContactForceFactor;   // 0x28
    hkHalf m_softContactDampFactor;   // 0x2a
    hkUFloat8 m_softContactSeperationVelocity;   // 0x2c
    hknpSurfaceVelocity* m_surfaceVelocity;   // 0x30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;   // 0x38
    unsigned __int64 m_userData;   // 0x40
    hkBool m_isShared;   // 0x48
};
class hknpMotionProperties
{
public:
    enum FlagsEnum {};
    unsigned int m_isExclusive;   // 0x0
    hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;   // 0x4
    float m_gravityFactor;   // 0x8
    float m_timeFactor;   // 0xc
    float m_maxLinearSpeed;   // 0x10
    float m_maxAngularSpeed;   // 0x14
    float m_linearDamping;   // 0x18
    float m_angularDamping;   // 0x1c
    float m_solverStabilizationSpeedThreshold;   // 0x20
    float m_solverStabilizationSpeedReduction;   // 0x24
    float m_maxDistSqrd;   // 0x28
    float m_maxRotSqrd;   // 0x2c
    float m_invBlockSize;   // 0x30
    short m_pathingUpperThreshold;   // 0x34
    short m_pathingLowerThreshold;   // 0x36
    unsigned char m_numDeactivationFrequencyPasses;   // 0x38
    unsigned char m_deactivationVelocityScaleSquare;   // 0x39
    unsigned char m_minimumPathingVelocityScaleSquare;   // 0x3a
    unsigned char m_spikingVelocityScaleThresholdSquared;   // 0x3b
    unsigned char m_minimumSpikingVelocityScaleSquared;   // 0x3c
};
class hknpModifierManager
{
public:
    struct ModifierEntries;
    struct ModifierEntry;
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;   // 0x0
        hknpModifier* m_modifier;   // 0x8
    };
    struct ModifierEntries
    {
        int m_allEnablingFlags;   // 0x0
        int m_numModifiers;   // 0x4
        hknpModifierManager::ModifierEntry m_entries[8];   // 0x8
    };
    hknpModifierManager::ModifierEntries m_modifiersPerFunction[10];   // 0x0
    hknpWeldingModifier* m_neighborWeldingModifier;   // 0x550
    hknpWeldingModifier* m_motionWeldingModifier;   // 0x558
    hknpWeldingModifier* m_triangleWeldingModifier;   // 0x560
    hknpConstraintSolver* m_constraintSolvers[8];   // 0x568
    hknpCollisionDetector* m_collisionDetectors[8];   // 0x5a8
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0x5e8
    hknpCollisionFlags m_globalBodyFlags;   // 0x5f0
    unsigned char m_globalBodyFlagCounts[32];   // 0x5f4
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
struct hknpDeactivationThreadData
{
    hkBitField m_solverVelOkToDeactivate;   // 0x0
    unsigned char pad_0018[0x8];
};
class hknpSolverStepInfo
{
public:
    hkPadSpu<hkBlockStreamAllocator *> m_tempAllocator;   // 0x0
    hkPadSpu<hkBlockStreamAllocator *> m_heapAllocator;   // 0x8
    hknpSimulationContext* m_simulationContext;   // 0x10
    hknpSolverData* m_solverData;   // 0x18
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;   // 0x20
    hkPadSpu<hknpSolverInfo const *> m_solverInfo;   // 0x28
    hkPadSpu<hknpSpaceSplitter const *> m_spaceSplitter;   // 0x30
    hkPadSpu<hkIntSpaceUtil const *> m_intSpaceUtil;   // 0x38
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;   // 0x40
    hkPadSpu<hknpBody *> m_bodies;   // 0x48
    hkPadSpu<hknpMotion *> m_motions;   // 0x50
    hkPadSpu<hknpBodyQuality const *> m_qualities;   // 0x58
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;   // 0x60
    hkPadSpu<hknpConstraint const *> m_constraints;   // 0x68
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];   // 0x70
    hkPadSpu<hknpSolverSumVelocity *> m_solverSumVelocities;   // 0x88
    hkPadSpu<hknpDeactivationState *> m_deactivationStates;   // 0x90
    hkPadSpu<hknpMotionProperties const *> m_motionProperties;   // 0x98
    hkPadSpu<unsigned int> m_numMotionProperties;   // 0xa0
    hkPadSpu<hknpBodyId const *> m_dynamicBodyIds;   // 0xa8
    hkPadSpu<unsigned int> m_numDynamicBodyIds;   // 0xb0
    hkPadSpu<unsigned int *> m_numBodyChunksUpdated;   // 0xb8
    unsigned int m_numBodyChunksUpdatedVar;   // 0xc0
    unsigned char pad_00c4[0xc];
};
class hknpDeactivationStepInfo
{
public:
    hkUnionFind* m_unionFind;   // 0x0
    hkFixedArray<int>* m_buffer;   // 0x8
    hknpDeactivationThreadData m_data[12];   // 0x10
    int m_numBodies;   // 0x190
    int m_numThreads;   // 0x194
    bool m_canAddEdges;   // 0x198
};
struct hknpIdxRange
{
    int m_start;   // 0x0
    int m_numElements;   // 0x4
};
struct hknpSpaceSplitterData
{
    class Int64Vector4;
    class Int64Vector4
    {
    public:
        __int64 m_values[4];   // 0x0
    };
    hknpSpaceSplitterData::Int64Vector4 m_cellCenter[16];   // 0x0
};
class hkSecondaryCommandDispatcher : public hkReferencedObject
{
public:
};
struct hknpBodyIdBaseDiscriminant
{
};
class hkpConstraintData : public hkReferencedObject
{
public:
    enum ConstraintType {};
    unsigned __int64 m_userData;   // 0x10
};
struct hknpImmediateConstraintIdDiscriminant
{
};
class hknpConstraint
{
public:
    enum FlagsEnum {};
    hknpConstraint() { m_data = 0; m_userData = 0; }
    ~hknpConstraint() { if ((unsigned __int64)m_runtime > 1) hkDeallocateChunk<char>((char*)m_runtime, m_runtimeSize, 0); }
    void initImmediate(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData * data);   // callee 0x141760fd0
    void initImmediateExportable(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData * data, hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> immId);   // callee 0x141761120
    hknpBodyId m_bodyIdA;   // 0x0
    hknpBodyId m_bodyIdB;   // 0x4
    hkRefPtr<hkpConstraintData> m_data;   // 0x8
    hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;   // 0x10
    hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;   // 0x14
    hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;   // 0x16
    hkEnum<hkpConstraintData::ConstraintType,unsigned char> m_type;   // 0x17
    const hkpConstraintAtom* m_atoms;   // 0x18
    unsigned short m_sizeOfAtoms;   // 0x20
    unsigned short m_sizeOfSchemas;   // 0x22
    unsigned char m_numSolverResults;   // 0x24
    unsigned char m_numSolverElemTemps;   // 0x25
    unsigned short m_runtimeSize;   // 0x26
    hkpConstraintRuntime* m_runtime;   // 0x28
    unsigned __int64 m_userData;   // 0x30
};
struct hkpConstraintAtom
{
    enum AtomType {};
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
namespace hknpConstraintAtomSolverSetup {
    void buildJacobianMt(hknpSimulationThreadContext const & tl, hknpWorld * world, hknpConstraint * constraint, hknpCsAtomJacGrid & grid, hkBlockStream<unsigned char> * stream, hkBlockStream<unsigned char> * tempsStream, hknpCdPairStream * activeStream);   // callee 0x1418f83f0
}

void hknpSolverData::addImmediateConstraint(hknpBodyId bodyIdA, hknpBodyId bodyIdB, hkpConstraintData * data, hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> immId, unsigned char additionalFlags)
{
	int threadNum = hknpSimulationContext::getCurrentThreadNumber();
	hknpSimulationThreadContext& tl = m_simulationContext->m_threadContexts[threadNum];
	ThreadData& td = (m_threadData.getSize() == 1) ? m_threadData[0] : m_threadData[threadNum];
	hknpWorld* world = tl.m_world;
	hknpConstraint constraint;
	if (immId == hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant>::invalid())
	{
		constraint.initImmediate(bodyIdA, bodyIdB, data);
	}
	else
	{
		constraint.initImmediateExportable(bodyIdA, bodyIdB, data, immId);
	}
	constraint.m_flags.orWith(additionalFlags);
	world->m_threadSafetyCheck.acquireReadAccess();
	hkBool32 active = world->m_deactivationEnabled;
	world->m_threadSafetyCheck.releaseReadAccess();
	hknpConstraintAtomSolverSetup::buildJacobianMt(tl, world, &constraint, m_jacConstraintsGrid, &td.m_jacConstraintsStream, &td.m_solverTempsStream, active ? &td.m_activePairStream : 0);
	world->m_signals.m_immediateConstraintAdded.fire(world, &constraint);
}
}   // namespace ns_hknpSolverData_addImmediateConstraint
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418f59a0  Havok/common/base/container/blockstream/hkblockstream.inl:33
namespace ns_hkBlockStream_hknpCollisionPair_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    ~hkArray() { releaseMemory(); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    void clearAndDeallocate() {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCollisionPair;

namespace hkBlockStreamBase {
class Block;

class Stream {
public:
    ~Stream() { m_blocks.clearAndDeallocate(); }

    void* m_allocator;
    void* m_numTotalElements;
    void* m_unknown10;
    void* m_unknown18;
    hkArray<Block*, hkContainerHeapAllocator> m_blocks;
};
} // namespace hkBlockStreamBase

template <class T>
class hkBlockStream : public hkBlockStreamBase::Stream {
public:
    ~hkBlockStream();
};

// src: PC_PDB_2019 0x1418f59a0
template <>
hkBlockStream<hknpCollisionPair>::~hkBlockStream() {}
}   // namespace ns_hkBlockStream_hknpCollisionPair_dtor

// @f4 0x1418f5ad0
namespace ns_hknpSolverData_ThreadData_dtor {
// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;




// src: Havok (class name)
class hknpSolverData {
public:
    // The per-thread scratch lists of the solver.  src: PC_PDB_2019 (class name)
    struct ThreadData {
        // src: PC_PDB_2019 0x1418f5ad0
        ~ThreadData();

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        hkInplaceArray<void*, 30> unk20;
        hkInplaceArray<void*, 30> unk120;
        hkInplaceArray<void*, 30> unk220;
        hkInplaceArray<void*, 30> unk320;
        hkInplaceArray<void*, 30> unk420;
    };
};

hknpSolverData::ThreadData::~ThreadData()
{
}
}   // namespace ns_hknpSolverData_ThreadData_dtor

// @f4 0x1418f5d90  Havok/physics/physics/dynamics/solver/hknpSolverData.h:64
namespace ns_hknpSolverData_dtor {
// src: PC_PDB_2019 0x1418f5d90


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};



template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem80 {
    uint8_t b[80];
};

struct Elem64 {
    uint8_t b[64];
};

class hknpSolverData : public hkReferencedObject {
public:
    struct ThreadData {
        uint8_t b[0x500];
        ~ThreadData();
    };

    virtual ~hknpSolverData();
    hkPodArray<Elem80> m_unk10;           // +0x10
    hkPodArray<Elem80> m_unk20;           // +0x20
    hkPodArray<Elem64> m_unk30;           // +0x30
    uint8_t unk40[0x20];                  // +0x40
    hkPodArray<uint64_t> m_unk60;         // +0x60
    uint8_t unk70[0xd0];                  // +0x70
    hkObjArray<ThreadData> m_unk140;      // +0x140
};

hknpSolverData::~hknpSolverData() {
}
}   // namespace ns_hknpSolverData_dtor
