// Functions of Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include <intrin.h>
#include <stddef.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpDeactivationState.h"
#include "types/hknpIdxRange.h"
#include "types/hknpConstraint.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x141a7b0d0  Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl.cpp:29
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStepConstraintJacobianProcess {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
  public:
    struct Command {
        const char *m_command;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() { return *hkMonitorStream_m_instance.getData(); }
    __forceinline void writeTimer(const char *label, char *cursor) {
        TimerCommand *command = reinterpret_cast<TimerCommand *>(cursor);
        command->m_command = label;
        command->m_time0 = static_cast<unsigned>(__rdtsc());
        m_end = reinterpret_cast<char *>(command + 1);
    }
    __forceinline void timer(const char *label, char *limit) {
        if (m_end < limit)
            writeTimer(label, m_end.val());
    }
    __forceinline char *timer(const char *label) {
        char *cursor = m_end;
        char *limit = m_capacityMinus16;
        if (cursor < limit)
            writeTimer(label, cursor);
        return limit;
    }
};

class hkBlockStreamBase {
  public:
    struct Block {
        char m_header[32];
        char m_data[4064];
    };
    struct Stream {
        class hkBlockStreamAllocator *m_allocator;
        int m_numTotalElements;
    };
    class Writer {
      public:
        Stream *m_blockStream;
        Block *m_currentBlock;
        int m_currentByteLocation, m_currentBlockNumElems;
        __forceinline void *reserve(int size) {
            if (m_currentByteLocation + size <= int(sizeof(m_currentBlock->m_data)))
                return m_currentBlock->m_data + m_currentByteLocation;
            return allocateAndAccessNewBlock();
        }
        __forceinline void advance(int size) {
            m_currentByteLocation += size;
            ++m_currentBlockNumElems;
        }

      protected:
        void *allocateAndAccessNewBlock();
    };
    class __declspec(align(16)) Range {
      public:
        Block *m_startBlock;
        unsigned short m_startByteLocation, m_startBlockNumElements;
        int m_numElements;
        Range() : m_numElements(0) {}
        __forceinline void setStartPoint(const Writer *__restrict it) {
            Block *block = it->m_currentBlock;
            unsigned short byteOffset = static_cast<unsigned short>(it->m_currentByteLocation);
            unsigned short blockCount = static_cast<unsigned short>(it->m_currentBlockNumElems);
            int numElements = -(it->m_blockStream->m_numTotalElements + it->m_currentBlockNumElems);
            m_startBlock = block;
            m_startByteLocation = byteOffset;
            m_startBlockNumElements = blockCount;
            m_numElements = numElements;
        }
        void setEndPoint(const Writer *__restrict it);
    };
    class LinkedRange : public Range {
      public:
        LinkedRange *m_next;
        LinkedRange() : m_next(0) {}

        __forceinline void appendPersistentRange(LinkedRange *range) {
            if (!m_numElements)
                *this = *range;
            else {
                range->m_next = m_next;
                m_next = range;
            }
        }
    };
};
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange {
  public:
    hkUint8 m_solverId;
};
struct hknpSolverStep {
  public:
    int m_currentStep;
    hkSimdFloat32 m_integratePositionFactor;
    int m_flags;
    void init(const hknpSolverInfo &solverInfo, int iStep, int iMicroStep);
};
class hknpSolverVelocity {
  public:
    hkVector4f m_linearVelocity, m_angularVelocity;
};
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
class hknpConstraintSolver : public hkReferencedObject {
  public:
    virtual void allocateTemps();
    virtual const hknpCsJacRange *
    solveJacobians(const hknpSimulationThreadContext &tl, const hknpSolverStepInfo &stepInfo,
                   const hknpSolverStep &solverStep, const hknpCsJacRange *jacRange,
                   hknpSolverVelocity *__restrict solverVelA, hknpSolverVelocity *__restrict solverVelB,
                   const hknpIdxRange &motionEntryA, const hknpIdxRange &motionEntryB);
};
struct hknpModifierManager {
    char m_modifiersPerFunction[0x550];
    void *m_neighborWeldingModifier, *m_motionWeldingModifier, *m_triangleWeldingModifier;
    hknpConstraintSolver *m_constraintSolvers[8];
};
class hknpCsAbstractJacGrid {
  public:
    int m_stride, m_size;
    char *m_ranges;
    __forceinline const hknpCsJacRange *at(int index) const {
        return reinterpret_cast<const hknpCsJacRange *>(m_ranges + index * m_stride);
    }
};
class hknpSolverStepInfo {
  public:
    char m_simulationState[0x28];
    hkPadSpu<const hknpSolverInfo *> m_solverInfo;
    char m_solverData[16];
    hkPadSpu<hknpIdxRange *> m_motionGridEntriesStart;
    char m_motionData[24];
    hkPadSpu<hknpSolverVelocity *> m_solverVelocities;
    const hknpConstraint* m_constraints;
    hkPadSpu<hknpCsAbstractJacGrid *> m_jacGrids[3];
};
class hkBlockStreamCommandWriter {
  public:
    virtual ~hkBlockStreamCommandWriter();
    hkUint32 m_commandType;
    hkBlockStreamBase::Writer m_writer;
};
class hknpCommandGrid : public hkArray<hkBlockStreamBase::LinkedRange> {
  public:
    __forceinline void addRange(int index, const hkBlockStreamBase::LinkedRange &range,
                                hkBlockStreamBase::Writer &writer) {
        typedef hkBlockStreamBase::LinkedRange Entry;
        if (range.m_numElements) {
            Entry &head = (*this)[index];
            if (!head.m_numElements)
                head = range;
            else {
                Entry *copy = static_cast<Entry *>(writer.reserve(sizeof(Entry)));
                *copy = range;
                head.appendPersistentRange(copy);
                writer.advance(sizeof(Entry));
            }
        }
    }
};

class hknpSimulationThreadContext {
  public:
    char m_threadData[0x30];
    hkPadSpu<hknpModifierManager *> m_modifierManager;
    char m_simulationData[0x368];
    hkPadSpu<hkBlockStreamCommandWriter *> m_commandWriter;
    hkPadSpu<hknpCommandGrid *> m_commandGrid;
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    __forceinline void beginCommands() const {
        m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
    }
    __forceinline void endCommands(int index) const {
        m_currentGridEntryRange.setEndPoint(&m_commandWriter->m_writer);
        m_commandGrid->addRange(index, m_currentGridEntryRange, m_commandWriter->m_writer);
        beginCommands();
    }
};
extern const hkUint8 hknpSpaceSplitter_s_cellPairToLinkIdlookup[17][17];

// src: PC_PDB_2019 0x141a7b0d0
void hknpStepConstraintJacobianProcess(const hknpSimulationThreadContext &tl, int iStep, int iMicroStep,
                                       int threadIdx, unsigned char gridIndex, unsigned char gridEntryIndex,
                                       unsigned char cellA, unsigned char cellB,
                                       hknpSolverStepInfo *solverStepInfo) {
    hkMonitorStream &monitorStream = hkMonitorStream::getInstance();
    char *limit = monitorStream.timer("TtSolveConstraints");
    switch (iStep) {
    case 0:
        monitorStream.timer("TtSolveJacobians0", limit);
        break;
    case 1:
        monitorStream.timer("TtSolveJacobians1", limit);
        break;
    case 2:
        monitorStream.timer("TtSolveJacobians2", limit);
        break;
    default:
        monitorStream.timer("TtSolveJacobians3+", limit);
        break;
    }
    int linkIndex = hknpSpaceSplitter_s_cellPairToLinkIdlookup[hkUint8(cellB + 1)][hkUint8(cellA + 1)];
    tl.beginCommands();
    const hknpCsJacRange *jacRange = solverStepInfo->m_jacGrids[gridIndex]->at(gridEntryIndex);
    const hknpIdxRange &motionEntryA = solverStepInfo->m_motionGridEntriesStart[cellA];
    const hknpIdxRange &motionEntryB = solverStepInfo->m_motionGridEntriesStart[cellB];
    hknpConstraintSolver *const *constraintSolvers = tl.m_modifierManager->m_constraintSolvers;
    hknpSolverStep solverStep;
    solverStep.init(*solverStepInfo->m_solverInfo, iStep, iMicroStep);
    const bool constrainToFixed = motionEntryA.m_numElements == 0;
    if (jacRange->m_numElements) {
        do {
            hknpConstraintSolver *solver = constraintSolvers[jacRange->m_solverId];
            if (constrainToFixed) {
                jacRange = solver->solveJacobians(tl, *solverStepInfo, solverStep, jacRange,
                                               solverStepInfo->m_solverVelocities + motionEntryB.m_start,
                                               solverStepInfo->m_solverVelocities + motionEntryB.m_start,
                                               motionEntryB, motionEntryB);
            } else {
                jacRange = solver->solveJacobians(tl, *solverStepInfo, solverStep, jacRange,
                                               solverStepInfo->m_solverVelocities + motionEntryA.m_start,
                                               solverStepInfo->m_solverVelocities + motionEntryB.m_start,
                                               motionEntryA, motionEntryB);
            }
        } while (jacRange);
    }
    tl.endCommands(linkIndex);
    limit = monitorStream.timer(str_Et);
    monitorStream.timer(str_Et, limit);
}
}   // namespace ns_hknpStepConstraintJacobianProcess
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a7b7f0  Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl.cpp:169
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpUpdateBodiesProcess {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpSolverIdDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpWorld;
struct hknpShapeTagCodec;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;
class hknpDeactivationStepInfo;
class hknpSpaceSplitterData;
class hknpCsContactJacInjector;
class hknpCommandGrid;
class hknpIdxRange;
template <typename T> class hknpGrid;



extern const hkVector4f hkIntVector_setConvertF32toS32_two31; // 2^31 in each lane for signed saturation.
extern const hkVector4f hkIntSpaceUtil_s_aabb16Max; // Maximum quantized coordinate

// src: PC_PDB_2019 0x141751e70
class hkIntSpaceUtil
{
public:
    void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f mi; mi.setAdd(m_bitOffsetLow, aabbF.m_min);
        hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max);
        mi.mul(m_bitScale);
        ma.mul(m_bitScale);

        hkVector4f zero; zero.setZero();
        const hkVector4f maxVal = hkIntSpaceUtil_s_aabb16Max;
        mi.setMax(zero, mi);
        ma.setMax(zero, ma);
        mi.setMin(maxVal, mi);
        ma.setMin(maxVal, ma);

        hkIntVector imi, ima;
        // Convert out-of-range positive values to INT_MAX before packing.
        const __m128 signedLimit = hkIntVector_setConvertF32toS32_two31.m_quad;
        imi.m_quad = _mm_xor_si128(_mm_cvttps_epi32(mi.m_quad),
                                       _mm_castps_si128(_mm_cmpge_ps(mi.m_quad, signedLimit)));
        ima.m_quad = _mm_xor_si128(_mm_cvttps_epi32(ma.m_quad),
                                       _mm_castps_si128(_mm_cmpge_ps(ma.m_quad, signedLimit)));
        hkIntVector& result = reinterpret_cast<hkIntVector&>(aabbOut);
        result.setConvertU32ToU16(imi, ima);
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};


// src: PC_PDB_2019 0x141751e70
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    // Keep each old W lane, including the center of mass stored in the rotation.
    // Q14: The unpack and shuffle order follows the SIMD transform update.
    __forceinline void setTransform(const hkTransformf& transform, hkUint16 distance)
    {
        struct HighPairs { hkQuadFloat32 x, y, z, t; } zw;
        struct TransformColumns { hkQuadFloat32 x, y, z, t; } cols;
        zw.y = _mm_unpackhi_ps(transform.getColumn<1>().m_quad, m_transform.getColumn<1>().m_quad);
        zw.z = _mm_unpackhi_ps(transform.getColumn<2>().m_quad, m_transform.getColumn<2>().m_quad);
        zw.t = _mm_unpackhi_ps(transform.getTranslation().m_quad, m_transform.getColumn<3>().m_quad);
        m_maxTimDistance = distance;
        zw.x = _mm_unpackhi_ps(transform.getColumn<0>().m_quad, m_transform.getColumn<0>().m_quad);
        cols.x = _mm_shuffle_ps(transform.getColumn<0>().m_quad, zw.x, _MM_SHUFFLE(3, 0, 1, 0));
        cols.y = _mm_shuffle_ps(transform.getColumn<1>().m_quad, zw.y, _MM_SHUFFLE(3, 0, 1, 0));
        cols.z = _mm_shuffle_ps(transform.getColumn<2>().m_quad, zw.z, _MM_SHUFFLE(3, 0, 1, 0));
        cols.t = _mm_shuffle_ps(transform.getTranslation().m_quad, zw.t, _MM_SHUFFLE(3, 0, 1, 0));
        m_transform.getColumn(1) = cols.y;
        m_transform.getColumn(0) = cols.x;
        m_transform.getRotation().getColumn<2>() = cols.z;
        m_transform.getColumn(3) = cols.t;
    }
};


// src: PC_PDB_2019 0x141751e70
class hknpBodyQuality
{
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};

// src: reasoned from the command stores (size, primary type, secondary type, body id)
struct hknpBodyCommand
{
    hknpBodyCommand(hknpBodyId bodyId, hkUint16 secondaryType)
    {
        m_sizePaddedTo16 = (sizeof(hknpBodyCommand) + 15) & ~15;
        m_filterBits = 0;
        m_primaryType = 3;
        m_secondaryType = secondaryType;
        m_bodyId = bodyId;
    }

    hkUint16 m_sizePaddedTo16;
    hkUint8 m_filterBits;
    hkUint8 m_primaryType;
    hkUint16 m_secondaryType;
    hknpBodyId m_bodyId;
};

// src: PC_PDB_2019 0x141a7b7f0 and the range- and block-writer accesses here.
namespace hkBlockStreamBase
{
    struct BlockStream
    {
        void* m_allocator;
        int m_numTotalElements;
    };

    struct Block
    {
        hkUint8 m_header[32];
        hkUint8 m_data[4064];
    };

    class Writer
    {
    public:
        BlockStream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;

    protected:
        void* allocateAndAccessNewBlock();
    public:
        __forceinline void* reserve(int size)
        {
            if (m_currentByteLocation + size <= int(sizeof(m_currentBlock->m_data)))
                return &m_currentBlock->m_data[m_currentByteLocation];
            return allocateAndAccessNewBlock();
        }
        __forceinline void advance(int size)
        {
            m_currentByteLocation += size;
            ++m_currentBlockNumElems;
        }
    };

    struct Range
    {
        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;

        __forceinline void setStartPoint(const Writer* __restrict writer)
        {
            const hkUint16 byteOffset = hkUint16(writer->m_currentByteLocation);
            const hkUint16 elementIndex = hkUint16(writer->m_currentBlockNumElems);
            // setEndPoint adds the writer count to recover the range length.
            const int negativeStartCount = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = writer->m_currentBlock;
            m_startByteLocation = byteOffset;
            m_startBlockNumElements = elementIndex;
            m_numElements = negativeStartCount;
        }
        void setEndPoint(const Writer* __restrict writer);
    };

    struct __declspec(align(16)) LinkedRange : public Range
    {
        LinkedRange* m_next;
        __forceinline void appendPersistentRange(LinkedRange* range)
        {
            if (!m_numElements)
            {
                *this = *range;
            }
            else
            {
                range->m_next = m_next;
                m_next = range;
            }
        }
    };
}

class hkBlockStreamCommandWriter : public hkReferencedObject
{
public:
    virtual void exec(const hknpBodyCommand& command);
    hkBlockStreamBase::Writer m_writer;
};

class hknpCommandGrid
{
public:
    hkArray<hkBlockStreamBase::LinkedRange> m_entries;

    __forceinline void addRange(hkUint32 index, const hkBlockStreamBase::LinkedRange& range,
                                hkBlockStreamBase::Writer& writer)
    {
        hkBlockStreamBase::LinkedRange& entry = m_entries[index];
        if (!entry.m_numElements)
        {
            entry = range;
        }
        else
        {
            typedef hkBlockStreamBase::LinkedRange LinkedRange;
            LinkedRange* link = static_cast<LinkedRange*>(writer.reserve(sizeof(LinkedRange)));
            *link = range;
            entry.appendPersistentRange(link);
            writer.advance(sizeof(LinkedRange));
        }
    }
};


// src: PC_PDB_2019 0x141751e70
class hknpSimulationThreadContext
{
public:
    __forceinline void beginCommands() const
    {
        m_currentGridEntryRange.setStartPoint(&m_commandWriter->m_writer);
    }

    __forceinline void endCommands(hkUint32 passIndex) const
    {
        hkBlockStreamBase::LinkedRange& range = m_currentGridEntryRange;
        range.setEndPoint(&m_commandWriter->m_writer);
        hkBlockStreamBase::Writer& writer = m_commandWriter->m_writer;
        if (range.m_numElements)
            m_commandGrid->addRange(passIndex, range, writer);
        beginCommands();
    }

    void execCommand(const hknpBodyCommand& command) const { m_commandWriter->exec(command); }

    hkPadSpu<hknpWorld*> m_world;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<hkUint32> m_numQualities;
    hkPadSpu<const hknpMaterial*> m_materials;
    hkPadSpu<hkUint32> m_numMaterials;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;
    int m_contactSolverType;
    hknpInplaceTriangleShape m_triangleShapePrototype0;
    hknpInplaceTriangleShape m_triangleShapePrototype1;
    hkPadSpu<hknpTriangleShape*> m_triangleShapePrototypes[2];
    hkPadSpu<hknpDeactivationThreadData*> m_deactivationData;
    hkPadSpu<hknpSolverStepInfo*> m_solverStepInfo;
    hkPadSpu<hknpDeactivationStepInfo*> m_deactivationStepInfo;
    hkPadSpu<hknpGrid<hknpIdxRange>*> m_cellIdxToGlobalSolverId;
    hkPadSpu<hknpSpaceSplitterData*> m_spaceSplitterData;
    hkPadSpu<bool> m_useHeapMemoryForJacobians;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator;
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_jacobianAllocator;
    hknpCsContactJacInjector* m_jacInjectors[3];
    hkUint8 m_commandBlockStream[256]; // hkBlockStream<hkCommand>
    hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;
    hkPadSpu<hknpCommandGrid*> m_commandGrid;
    mutable hkBlockStreamBase::LinkedRange m_currentGridEntryRange;
    int m_currentGridEntryDebug;
};

static_assert(sizeof(hknpBody) == 144, "Body layout");
static_assert(sizeof(hknpMotion) == 128, "Motion layout");
static_assert(sizeof(hknpShape) == 48, "Shape layout");
static_assert(sizeof(hknpBodyQuality) == 16, "Quality layout");
static_assert(sizeof(hknpSimulationThreadContext) == 992, "Thread context layout");

class hknpSimulationContext;
class hknpSolverData;
class hknpSolverVelocity;
class hknpConstraint;
class hknpCsAbstractJacGrid;
class hknpSolverSumVelocity;

class hknpSpaceSplitter
{
public:
    hkUint8 m_header[28];
    hkUint32 m_numGridCells;
};

// src: PC_PDB_2019 0x141a7b7f0
class __declspec(align(16)) hknpSolverStepInfo
{
public:
    hkPadSpu<hkBlockStreamAllocator*> m_tempAllocator;
    hkPadSpu<hkBlockStreamAllocator*> m_heapAllocator;
    hknpSimulationContext* m_simulationContext;
    hknpSolverData* m_solverData;
    hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
    hkPadSpu<const hknpSolverInfo*> m_solverInfo;
    hkPadSpu<const hknpSpaceSplitter*> m_spaceSplitter;
    hkPadSpu<const hkIntSpaceUtil*> m_intSpaceUtil;
    hkPadSpu<hknpIdxRange*> m_motionGridEntriesStart;
    hkPadSpu<hknpBody*> m_bodies;
    hkPadSpu<hknpMotion*> m_motions;
    hkPadSpu<const hknpBodyQuality*> m_qualities;
    hkPadSpu<hknpSolverVelocity*> m_solverVelocities;
    hkPadSpu<const hknpConstraint*> m_constraints;
    hkPadSpu<hknpCsAbstractJacGrid*> m_jacGrids[3];
    hkPadSpu<hknpSolverSumVelocity*> m_solverSumVelocities;
    hkPadSpu<hknpDeactivationState*> m_deactivationStates;
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;
    hkPadSpu<hkUint32> m_numMotionProperties;
    hkPadSpu<const hknpBodyId*> m_dynamicBodyIds;
    hkPadSpu<hkUint32> m_numDynamicBodyIds;
    hkPadSpu<hkUint32*> m_numBodyChunksUpdated;
    hkUint32 m_numBodyChunksUpdatedVar;
};

static_assert(sizeof(hknpSolverStepInfo) == 208, "Solver step layout");
static_assert(sizeof(hkBlockStreamBase::LinkedRange) == 32, "Grid range");
static_assert(offsetof(hknpSimulationThreadContext, m_commandWriter) == 928, "Command writer");
static_assert(offsetof(hknpSimulationThreadContext, m_currentGridEntryRange) == 944, "Current range");
static_assert(offsetof(hknpSolverStepInfo, m_dynamicBodyIds) == 168, "Body id table");

class hknpMotionUtil
{
public:
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
                                   const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
                                   hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
                                   hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);

    static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
                               const hkSimdFloat32& deltaTime, hkAabb* futureAabbOut);
};

extern const hkVector4f hknpMotionUtil_piTo512_hknpCpuSolverImpl; // hknpMotionUtil_piTo512
extern const hkVector4f hknpMotionUtil_nearlyOne_hknpCpuSolverImpl; // hknpMotionUtil_nearlyOne
extern const hkVector4f hknpMotionUtil_max255_hknpCpuSolverImpl; // hknpMotionUtil_max255

static __forceinline void updateBodyTransforms(const hknpSolverInfo* __restrict solverInfo,
    hknpBody* __restrict* const bodies,
    const hknpShape* __restrict* const shapes,
    const hknpMotion* __restrict* const motions,
    const hkMxVectorf<1>& linVel,
    const hkMxVectorf<1>& angVel)
{
    hkMxRealf<1> timeStep;
    timeStep.setBroadcast(solverInfo->m_deltaTime);
    hkMxVectorf<1> angularDisplacement;
    angularDisplacement.setMul(timeStep, angVel);
    hknpBody* const b = bodies[0];
    // Expand the stored high half of the radius into the low float lane.
    hkVector4f packedRadius;
    packedRadius.m_quad = _mm_castsi128_ps(
        _mm_cvtsi32_si128(b->m_radiusOfComCenteredBoundingSphere.getStorage() * 65536));

    hkMxRealf<1> velSqrdMx;
    angularDisplacement.lengthSquared<3>(velSqrdMx);
    hkVector4f velSqrd;
    velSqrd.setZero();
    velSqrdMx.storePacked(velSqrd);
    velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    // Refine the reciprocal square root once and mask nonpositive lanes.
    const hkVector4f input = velSqrd;
    const __m128 estimate = _mm_rsqrt_ps(input.m_quad);
    const __m128 invalid = _mm_cmple_ps(input.m_quad, _mm_setzero_ps());
    const __m128 product = _mm_mul_ps(input.m_quad, estimate);
    const __m128 squaredProduct = _mm_mul_ps(product, estimate);
    const __m128 error = _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatThree), squaredProduct);
    const __m128 halfEstimate = _mm_mul_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatHalf), estimate);
    const __m128 correction = _mm_mul_ps(error, halfEstimate);
    const __m128 velInv = _mm_andnot_ps(invalid, correction);
    hkVector4f vel;
    vel.m_quad = _mm_mul_ps(velSqrd.m_quad, velInv);

    const hkVector4f& radius = packedRadius;
    hkVector4f deltaDist;
    deltaDist.setMul(vel, radius);
    hkVector4f angle;
    angle.setMul(vel, hknpMotionUtil_piTo512_hknpCpuSolverImpl);
    angle.add(hknpMotionUtil_nearlyOne_hknpCpuSolverImpl);
    angle.setMin(angle, hknpMotionUtil_max255_hknpCpuSolverImpl);
    hkIntVector angDeltaU8;
    angDeltaU8.setConvertF32toU32(angle);

    hkMxRealf<1> linVelSqrdMx;
    linVelSqrdMx.setDot<3>(linVel, linVel);
    velSqrd.setZero();
    linVelSqrdMx.storePacked(velSqrd);
    velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f inverseLength;
    inverseLength.setSqrtInverse(velSqrd);
    vel.setMul(velSqrd, inverseLength);

    deltaDist.addMul(vel, solverInfo->m_deltaTime);
    deltaDist.mul(solverInfo->m_distanceToLinearTim);
    deltaDist.add(hknpMotionUtil_nearlyOne_hknpCpuSolverImpl);
    // Clamp the distance to the unsigned 16-bit linear TIM range.
    hkIntVector rawDistance;
    const __m128 signedLimit = hkIntVector_setConvertF32toS32_two31.m_quad;
    rawDistance.m_quad = _mm_xor_si128(_mm_cvttps_epi32(deltaDist.m_quad),
                                           _mm_castps_si128(_mm_cmpge_ps(deltaDist.m_quad, signedLimit)));
    hkIntVector nonnegative;
    nonnegative.setZero();
    nonnegative.setMaxS32(nonnegative, rawDistance);
    hkIntVector deltaDistInt;
    deltaDistInt.load<4>(g_intVectorConstants[HK_QUADINT_FFFF]);
    const __m128i over = _mm_cmpgt_epi32(nonnegative.m_quad, deltaDistInt.m_quad);
    const __m128i limited = _mm_and_si128(over, deltaDistInt.m_quad);
    const __m128i inRange = _mm_andnot_si128(over, nonnegative.m_quad);
    deltaDistInt.m_quad = _mm_or_si128(limited, inRange);

    hkTransformf transforms[1];
    hkMxVectorf<1> massCenterInBodySpace;
    hkMxVectorf<1> centerShift;
    hkMxQuaternionf<1> motionToBody;
    hkMxQuaternionf<1> worldQmotion;

    hkMxVectorf<1> centerOfMass;
    worldQmotion.m_vec.v[0] = motions[0]->m_orientation.m_vec;
    hkVector4f rotation;
    b->m_motionToBodyRotation.unpack(&rotation);
    motionToBody.m_vec.v[0] = rotation;
    motionToBody.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkMxQuaternionf<1> worldQbody;
    worldQbody.setMulInverseQ(worldQmotion, motionToBody);
    // Recover the body-space center of mass from the old rotation W components.
    centerOfMass.m_vec.v[0] = motions[0]->m_centerOfMassAndMassFactor;
    const __m128 mcX = _mm_shuffle_ps(b->m_transform.getColumn<0>().m_quad, b->m_transform.getColumn<0>().m_quad, 0xff);
    const __m128 mcY = _mm_shuffle_ps(b->m_transform.getColumn<1>().m_quad, b->m_transform.getColumn<1>().m_quad, 0xff);
    const __m128 mcZ = _mm_shuffle_ps(b->m_transform.getColumn<2>().m_quad, b->m_transform.getColumn<2>().m_quad, 0xff);
    massCenterInBodySpace.m_vec.v[0].m_quad = _mm_movelh_ps(_mm_unpacklo_ps(mcX, mcY), _mm_unpacklo_ps(mcZ, mcZ));
    worldQbody.convertAndScatter<sizeof(hkTransformf)>(&transforms[0].getRotation());
    hkMxVectorUtil::rotateDirection(transforms, massCenterInBodySpace, centerShift);
    transforms[0].getTranslation().setSub(centerOfMass.getVector<0>(), centerShift.getVector<0>());

    for (int lane = 0; lane < 1; ++lane)
    {
        if (shapes[lane])
        {
            b->m_timAngle = angDeltaU8.getU8<0>();
            bodies[0]->setTransform(transforms[lane], deltaDistInt.m_quad.m128i_u16[lane]);
        }
    }
}

static __forceinline bool isValid(const hkAabb16& aabb)
{
    return aabb.m_max[0] > aabb.m_min[0] && aabb.m_max[1] > aabb.m_min[1] && aabb.m_max[2] > aabb.m_min[2];
}

static __forceinline bool isEqual(const hkAabb16& a, const hkAabb16& b)
{
    return hkUint16((a.m_max[0] - b.m_max[0]) |
                    (a.m_max[1] - b.m_max[1]) |
                    (a.m_max[2] - b.m_max[2]) |
                    (b.m_min[0] - a.m_min[0]) |
                    (b.m_min[1] - a.m_min[1]) |
                    (b.m_min[2] - a.m_min[2])) == 0;
}

template <unsigned int NUM_BODIES>
static __forceinline void _updateBodies(const hknpSimulationThreadContext* tl,
    const hknpBodyId* bodyIds,
    hknpBody* __restrict bodies[],
    const hknpShape* __restrict shapes[],
    const hknpMotion* __restrict motions[],
    const hknpBodyQuality* __restrict qualities[],
    const hknpSolverInfo& solverInfo,
    const hkIntSpaceUtil& intSpaceUtil)
{
    static_assert(NUM_BODIES == 1, "Single-body specialization");
    hknpBody& body = *bodies[0];
    const hknpMotion& motion = *motions[0];
    const hknpBodyQuality& quality = *qualities[0];
    hkMxVectorf<1> linVel, angVel;
    angVel.m_vec.v[0] = motions[0]->m_previousStepAngularVelocity;
    linVel.m_vec.v[0] = motions[0]->m_previousStepLinearVelocity;
    updateBodyTransforms(&solverInfo, bodies, shapes, motions, linVel, angVel);
    for (int lane = 0; lane < 1; ++lane)
    {
        const hknpShape* shape = shapes[0];
        if (shape)
        {
            hkAabb shapeAabb;
            shape->calcAabb(body.m_transform, shapeAabb);

            const hkSimdFloat32& tolerance = solverInfo.m_collisionTolerance;
            hkAabb sweptAabb;
            {
                hkVector4f linExpansion0;
                hkVector4f linExpansion1;
                hkSimdFloat32 anyDirectionExpansion;
                hkSimdFloat32 linearDirectionExpansion;
                hknpMotionUtil::calcSweepExpansion(&body, motion, tolerance, solverInfo,
                                                   &linExpansion0, &linExpansion1, &anyDirectionExpansion,
                                                   &linearDirectionExpansion);

                hkSimdFloat32 maxContactDistance = (anyDirectionExpansion + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim;
                maxContactDistance.storeSaturateUint16(&body.m_maxContactDistance);

                if (!(quality.m_requestedFlags & 0x80) && (quality.m_requestedFlags & 0x20000) && body.m_timAngle > 18)
                {
                    hkSimdFloat32 halfTolerance = tolerance;
                    halfTolerance.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
                    hkSimdFloat32 lookAhead = hkSimdFloat32::fromFloat(body.m_transform.getTranslation()(3));
                    lookAhead.setMax(lookAhead, halfTolerance);
                    anyDirectionExpansion = lookAhead;

                    hkAabb futureAabb;
                    hknpMotionUtil::calcFutureAabb(body, shape, motion, solverInfo.m_deltaTime, &futureAabb);
                    sweptAabb.m_min.setMin(shapeAabb.m_min, futureAabb.m_min);
                    sweptAabb.m_max.setMax(shapeAabb.m_max, futureAabb.m_max);
                    sweptAabb.m_max.setAdd(sweptAabb.m_max, anyDirectionExpansion);
                    sweptAabb.m_min.setSub(sweptAabb.m_min, anyDirectionExpansion);
                }
                else
                {
                    // Build a displacement box from zero and the two sweep endpoints.
                    hkVector4f upper;
                    upper.setZero();
                    sweptAabb.m_min = upper;
                    upper.setMax(upper, linExpansion0);
                    sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion0);
                    upper.setMax(upper, linExpansion1);
                    sweptAabb.m_min.setMin(sweptAabb.m_min, linExpansion1);
                    upper.setAdd(upper, anyDirectionExpansion);
                    sweptAabb.m_min.setSub(sweptAabb.m_min, anyDirectionExpansion);
                    sweptAabb.m_min.add(shapeAabb.m_min);
                    sweptAabb.m_max.setAdd(upper, shapeAabb.m_max);
                }
            }

            __declspec(align(16)) hkAabb16 newAabb16;
            intSpaceUtil.convertAabb(sweptAabb, newAabb16);
            if (!isValid(newAabb16))
            {
                tl->execCommand(hknpBodyCommand(body.m_id, 0xc));
            }

            const hkAabb16& previous = body.m_aabb;
            // Only flag a body if one of the six quantized extents has changed.
            if (!isEqual(previous, newAabb16))
            {
                __declspec(align(16)) hkAabb16 shapeAabb16;
                intSpaceUtil.convertAabb(shapeAabb, shapeAabb16);
                // Each high bit signals that the current shape crossed an old bound.
                hkUint32 diff = hkUint16(previous.m_max[0] - shapeAabb16.m_max[0]) |
                      hkUint16(previous.m_max[1] - shapeAabb16.m_max[1]) |
                      hkUint16(previous.m_max[2] - shapeAabb16.m_max[2]) |
                      hkUint16(shapeAabb16.m_min[0] - previous.m_min[0]) |
                      hkUint16(shapeAabb16.m_min[1] - previous.m_min[1]) |
                      hkUint16(shapeAabb16.m_min[2] - previous.m_min[2]);
                if (!(~diff & 0x8000))
                {
                    tl->execCommand(hknpBodyCommand(body.m_id, 0xe));
                }
                body.m_flags |= 0x1000;
                reinterpret_cast<hkIntVector&>(body.m_aabb) = reinterpret_cast<const hkIntVector&>(newAabb16);
            }
        }
    }
}

// src: PC_PDB_2019 0x141a7b7f0
void hknpUpdateBodiesProcess(const hknpSimulationThreadContext& tl, hknpSolverStepInfo* solverManager)
{
    if (!solverManager->m_numDynamicBodyIds)
        return;

    // Round the 16-body batches up to a multiple of the grid size.
    const hkUint32 batchCount = (solverManager->m_numDynamicBodyIds + 15) >> 4;
    const hkUint32 passCount = solverManager->m_spaceSplitter->m_numGridCells;
    const hkUint32 passMultipleBatchCount = (batchCount + passCount - 1) & ~(passCount - 1);
    const hkUint32 batchesPerPass = passMultipleBatchCount / passCount;
    const hkUint32 bodiesPerPass = batchesPerPass * 16;

    hkUint32 passIndex;
    while ((passIndex = _InterlockedExchangeAdd(
        reinterpret_cast<long*>(solverManager->m_numBodyChunksUpdated.val()), 1)) < passCount)
    {
        hkUint32 startIndex = passIndex * bodiesPerPass;
        const hkUint32 endIndex = hkMath::min2((passIndex + 1) * bodiesPerPass,
                                               solverManager->m_numDynamicBodyIds.val());
        for (; startIndex < endIndex; ++startIndex)
        {
            hknpBodyId bodyIds[1];
            hkUint32 motionIds[1];
            hknpBody* bodies[1];
            const hknpMotion* motions[1];
            const hknpBodyQuality* qualities[1];
            const hknpShape* shapes[1];

            bodyIds[0] = solverManager->m_dynamicBodyIds[startIndex];
            bodies[0] = &solverManager->m_bodies[int(bodyIds[0].value())];
            motionIds[0] = bodies[0]->m_motionId;
            for (int lane = 0; lane < 1; ++lane)
            {
                shapes[lane] = bodies[lane]->m_shape;
            }
            motions[0] = &solverManager->m_motions[int(motionIds[0])];
            qualities[0] = &solverManager->m_qualities[bodies[0]->m_qualityId];
            tl.beginCommands();
            for (int lane = 0; lane < 1; ++lane)
            {
                if (shapes[lane])
                    bodies[lane]->m_flags &= ~0x3c00;
            }
            _updateBodies<1>(&tl, bodyIds, bodies, shapes, motions, qualities, *solverManager->m_solverInfo, *solverManager->m_intSpaceUtil);
            tl.endCommands(passIndex);
        }
    }
}
}   // namespace ns_hknpUpdateBodiesProcess
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
