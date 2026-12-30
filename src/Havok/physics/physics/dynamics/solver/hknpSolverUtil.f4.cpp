// Functions of Havok/physics/physics/dynamics/solver/hknpSolverUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpDeactivationState.h"
#include "types/hknpIdxRange.h"
#include "types/hknpCsJacGridSchedulerInfo.h"
#include "types/hknpCsAbstractJacGrid.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hknpConstraint.h"
#include "shared/hknpBroadPhase.h"

// @f4 0x141894c10  Havok/physics/physics/dynamics/solver/hknpSolverUtil.cpp:116
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpSolverUtil_solveSt {
#define HK_DISABLE_MATH_CONSTRUCTORS

// hknpSolverUtil::solveSt: the single-threaded solver driver. Sorts the jacobian grids by priority, then for every
// solver step and micro step solves all jacobian ranges of each grid and integrates the velocities in between; the
// last step integrates the motions (with the deactivation bits when deactivation is enabled).

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
extern const char str_lt[];   // end-of-list timer command

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance() { return *hkMonitorStream__m_instance.getData(); }
    __forceinline hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    __forceinline void beginList(const char* name, const char* firstSplit)
    {
        if (memoryAvailable())
        {
            TimerBeginListCommand* __restrict h = reinterpret_cast<TimerBeginListCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->m_nameOfFirstSplit = firstSplit;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    __forceinline void addTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* __restrict h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusReserve;
    hkBool m_isBufferAllocatedOnTheHeap;
};

template <typename T>
class hkBlockStream;

class hknpSimulationContext;
class hknpSpaceSplitter;
class hknpSolverData;
class hknpSolverSumVelocity;
struct hknpSpaceSplitterData;

class hknpSolverVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hkHalf m_invInertiaTensor[3];
    hkHalf m_invMassIntertia;
};


class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct hknpReadAccess
{
    __forceinline hknpReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    __forceinline ~hknpReadAccess() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

struct hknpWriteAccess
{
    __forceinline hknpWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~hknpWriteAccess() { m_check.releaseWriteAccess(); }

    hknpThreadSafetyCheck& m_check;
};



class __declspec(align(16)) hknpCsJacRange
{
public:
    __forceinline bool isEmpty() const { return m_numElements == 0; }

    void* m_startBlock;
    hkUint16 m_startByteLocation;
    hkUint16 m_startBlockNumElements;
    int m_numElements;
    hknpCsJacRange* m_next;
    hkUint64 m_unk018;
    hkUint8 m_solverType;
};

struct hknpSolverStep
{
    void init(const hknpSolverInfo& solverInfo, int stepIndex, int microStepIndex);

    hkSimdFloat32 m_stepTime;
    hkSimdFloat32 m_microStepTime;
    hkSimdFloat32 m_stepFlags;
};

class hknpSolverStepInfo
{
public:
    hkBlockStreamAllocator* m_tempAllocator;
    hkBlockStreamAllocator* m_heapAllocator;
    hknpSimulationContext* m_simulationContext;
    hknpSolverData* m_solverData;
    hkBool m_ready;
    const hknpSolverInfo* m_solverInfo;
    const hknpSpaceSplitter* m_spaceSplitter;
    const void* m_intSpaceUtil;
    hknpIdxRange* m_cellIdxToGlobalSolverId;
    hknpBody* m_bodies;
    hknpMotion* m_motions;
    hknpBodyQuality* m_eventDispatcher;
    hknpSolverVelocity* m_solverVelocities;
    hknpConstraint* m_constraints;
    void* m_movingJacGrid;
    void* m_fixedJacGrid;
    void* m_constraintJacGrid;
    hknpSolverSumVelocity* m_solverSumVelocities;
    hkUint64 m_unk090;
    hkUint64 m_unk098;
    hkUint64 m_unk0a0;
    hkUint64 m_unk0a8;
    hkUint64 m_unk0b0;
    hkUint64 m_unk0b8;
    hkUint64 m_unk0c0;
    hkUint64 m_unk0c8;
};

class hknpSimulationThreadContext;

class hknpConstraintSolver
{
public:
    virtual ~hknpConstraintSolver();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual const hknpCsJacRange* solveJacobians(const hknpSimulationThreadContext& tl, const hknpSolverStepInfo& stepInfo,
        const hknpSolverStep& solverStep, const hknpCsJacRange* jacobians, hknpSolverVelocity* velA, hknpSolverVelocity* velB,
        const hknpIdxRange& motionEntryA, const hknpIdxRange& motionEntryB);
};

struct hknpModifierManager
{
    hkUint64 m_unk000;
    hkUint64 m_unk008;
    hkUint64 m_unk010;
    hkUint64 m_unk018;
    hkUint64 m_unk020;
    hkUint64 m_unk028;
    hkUint64 m_unk030;
    hkUint64 m_unk038;
    hkUint64 m_unk040;
    hkUint64 m_unk048;
    hkUint64 m_unk050;
    hkUint64 m_unk058;
    hkUint64 m_unk060;
    hkUint64 m_unk068;
    hkUint64 m_unk070;
    hkUint64 m_unk078;
    hkUint64 m_unk080;
    hkUint64 m_unk088;
    hkUint64 m_unk090;
    hkUint64 m_unk098;
    hkUint64 m_unk0a0;
    hkUint64 m_unk0a8;
    hkUint64 m_unk0b0;
    hkUint64 m_unk0b8;
    hkUint64 m_unk0c0;
    hkUint64 m_unk0c8;
    hkUint64 m_unk0d0;
    hkUint64 m_unk0d8;
    hkUint64 m_unk0e0;
    hkUint64 m_unk0e8;
    hkUint64 m_unk0f0;
    hkUint64 m_unk0f8;
    hkUint64 m_unk100;
    hkUint64 m_unk108;
    hkUint64 m_unk110;
    hkUint64 m_unk118;
    hkUint64 m_unk120;
    hkUint64 m_unk128;
    hkUint64 m_unk130;
    hkUint64 m_unk138;
    hkUint64 m_unk140;
    hkUint64 m_unk148;
    hkUint64 m_unk150;
    hkUint64 m_unk158;
    hkUint64 m_unk160;
    hkUint64 m_unk168;
    hkUint64 m_unk170;
    hkUint64 m_unk178;
    hkUint64 m_unk180;
    hkUint64 m_unk188;
    hkUint64 m_unk190;
    hkUint64 m_unk198;
    hkUint64 m_unk1a0;
    hkUint64 m_unk1a8;
    hkUint64 m_unk1b0;
    hkUint64 m_unk1b8;
    hkUint64 m_unk1c0;
    hkUint64 m_unk1c8;
    hkUint64 m_unk1d0;
    hkUint64 m_unk1d8;
    hkUint64 m_unk1e0;
    hkUint64 m_unk1e8;
    hkUint64 m_unk1f0;
    hkUint64 m_unk1f8;
    hkUint64 m_unk200;
    hkUint64 m_unk208;
    hkUint64 m_unk210;
    hkUint64 m_unk218;
    hkUint64 m_unk220;
    hkUint64 m_unk228;
    hkUint64 m_unk230;
    hkUint64 m_unk238;
    hkUint64 m_unk240;
    hkUint64 m_unk248;
    hkUint64 m_unk250;
    hkUint64 m_unk258;
    hkUint64 m_unk260;
    hkUint64 m_unk268;
    hkUint64 m_unk270;
    hkUint64 m_unk278;
    hkUint64 m_unk280;
    hkUint64 m_unk288;
    hkUint64 m_unk290;
    hkUint64 m_unk298;
    hkUint64 m_unk2a0;
    hkUint64 m_unk2a8;
    hkUint64 m_unk2b0;
    hkUint64 m_unk2b8;
    hkUint64 m_unk2c0;
    hkUint64 m_unk2c8;
    hkUint64 m_unk2d0;
    hkUint64 m_unk2d8;
    hkUint64 m_unk2e0;
    hkUint64 m_unk2e8;
    hkUint64 m_unk2f0;
    hkUint64 m_unk2f8;
    hkUint64 m_unk300;
    hkUint64 m_unk308;
    hkUint64 m_unk310;
    hkUint64 m_unk318;
    hkUint64 m_unk320;
    hkUint64 m_unk328;
    hkUint64 m_unk330;
    hkUint64 m_unk338;
    hkUint64 m_unk340;
    hkUint64 m_unk348;
    hkUint64 m_unk350;
    hkUint64 m_unk358;
    hkUint64 m_unk360;
    hkUint64 m_unk368;
    hkUint64 m_unk370;
    hkUint64 m_unk378;
    hkUint64 m_unk380;
    hkUint64 m_unk388;
    hkUint64 m_unk390;
    hkUint64 m_unk398;
    hkUint64 m_unk3a0;
    hkUint64 m_unk3a8;
    hkUint64 m_unk3b0;
    hkUint64 m_unk3b8;
    hkUint64 m_unk3c0;
    hkUint64 m_unk3c8;
    hkUint64 m_unk3d0;
    hkUint64 m_unk3d8;
    hkUint64 m_unk3e0;
    hkUint64 m_unk3e8;
    hkUint64 m_unk3f0;
    hkUint64 m_unk3f8;
    hkUint64 m_unk400;
    hkUint64 m_unk408;
    hkUint64 m_unk410;
    hkUint64 m_unk418;
    hkUint64 m_unk420;
    hkUint64 m_unk428;
    hkUint64 m_unk430;
    hkUint64 m_unk438;
    hkUint64 m_unk440;
    hkUint64 m_unk448;
    hkUint64 m_unk450;
    hkUint64 m_unk458;
    hkUint64 m_unk460;
    hkUint64 m_unk468;
    hkUint64 m_unk470;
    hkUint64 m_unk478;
    hkUint64 m_unk480;
    hkUint64 m_unk488;
    hkUint64 m_unk490;
    hkUint64 m_unk498;
    hkUint64 m_unk4a0;
    hkUint64 m_unk4a8;
    hkUint64 m_unk4b0;
    hkUint64 m_unk4b8;
    hkUint64 m_unk4c0;
    hkUint64 m_unk4c8;
    hkUint64 m_unk4d0;
    hkUint64 m_unk4d8;
    hkUint64 m_unk4e0;
    hkUint64 m_unk4e8;
    hkUint64 m_unk4f0;
    hkUint64 m_unk4f8;
    hkUint64 m_unk500;
    hkUint64 m_unk508;
    hkUint64 m_unk510;
    hkUint64 m_unk518;
    hkUint64 m_unk520;
    hkUint64 m_unk528;
    hkUint64 m_unk530;
    hkUint64 m_unk538;
    hkUint64 m_unk540;
    hkUint64 m_unk548;
    hkUint64 m_unk550;
    hkUint64 m_unk558;
    hkUint64 m_unk560;
    hknpConstraintSolver* m_solvers[8];
};

class hknpMotionPropertiesLibrary
{
public:
    hkUint64 m_unk000;
    hkUint64 m_unk008;
    hkUint64 m_unk010;
    hkUint64 m_unk018;
    hkUint64 m_unk020;
    const hknpMotionProperties* m_entries;
};

class hknpDeactivationManager
{
public:
    hknpWorld* m_world;
    hknpDeactivationState* m_deactivationStates;
};

struct hkIntSpaceUtil
{
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkVector4f m_aabbMin;
    hkVector4f m_aabbMax;
};

class hknpWorld
{
public:
    __forceinline hknpModifierManager* getSolverManager()
    {
        hknpWriteAccess access(m_threadSafetyCheck);
        return m_solverManager;
    }

    __forceinline const hknpMotionPropertiesLibrary* getMotionPropertiesLibrary()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_motionPropertiesLibrary;
    }

    __forceinline int isDeactivationEnabled()
    {
        hknpReadAccess access(m_threadSafetyCheck);
        return m_deactivationEnabled ? 1 : 0;
    }

    hkUint64 m_unk000;
    hkUint64 m_unk008;
    hkUint64 m_unk010;
    hkUint64 m_unk018;
    hkUint64 m_unk020;
    hkUint64 m_unk028;
    hkUint64 m_unk030;
    hkUint64 m_unk038;
    hkUint64 m_unk040;
    hkUint64 m_unk048;
    hkUint64 m_unk050;
    hkUint64 m_unk058;
    hkUint64 m_unk060;
    hkUint64 m_unk068;
    hkUint64 m_unk070;
    hkUint64 m_unk078;
    hkUint64 m_unk080;
    hkUint64 m_unk088;
    hkUint64 m_unk090;
    hkUint64 m_unk098;
    hkUint64 m_unk0a0;
    hkUint64 m_unk0a8;
    hkUint64 m_unk0b0;
    hkUint64 m_unk0b8;
    hkUint64 m_unk0c0;
    hkUint64 m_unk0c8;
    hkUint64 m_unk0d0;
    hkUint64 m_unk0d8;
    hknpMotion* m_motions;
    hkUint64 m_unk0e8;
    hkUint64 m_unk0f0;
    hkUint64 m_unk0f8;
    hkUint64 m_unk100;
    hkUint64 m_unk108;
    hkUint64 m_unk110;
    hkUint64 m_unk118;
    hkUint64 m_unk120;
    hkUint64 m_unk128;
    hkUint64 m_unk130;
    hkUint64 m_unk138;
    hkUint64 m_unk140;
    hkUint64 m_unk148;
    hknpModifierManager* m_solverManager;
    hkUint64 m_unk158;
    hkUint64 m_unk160;
    hkUint64 m_unk168;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkUint64 m_unk1e0;
    hkUint64 m_unk1e8;
    hkUint64 m_unk1f0;
    hkUint64 m_unk1f8;
    hkUint64 m_unk200;
    hkUint64 m_unk208;
    hkUint64 m_unk210;
    hkUint64 m_unk218;
    hkUint64 m_unk220;
    hkUint64 m_unk228;
    hkUint64 m_unk230;
    hkUint64 m_unk238;
    hkUint64 m_unk240;
    hkUint64 m_unk248;
    hkUint64 m_unk250;
    hkUint64 m_unk258;
    hkUint64 m_unk260;
    hkUint64 m_unk268;
    hkUint64 m_unk270;
    hkUint64 m_unk278;
    hkUint64 m_unk280;
    hkUint64 m_unk288;
    hkUint64 m_unk290;
    hkUint64 m_unk298;
    hkUint64 m_unk2a0;
    hkUint64 m_unk2a8;
    hkUint64 m_unk2b0;
    hkUint64 m_unk2b8;
    hkUint64 m_unk2c0;
    hkUint64 m_unk2c8;
    hkUint64 m_unk2d0;
    hkUint64 m_unk2d8;
    hkUint64 m_unk2e0;
    hkUint64 m_unk2e8;
    hkUint64 m_unk2f0;
    hkUint64 m_unk2f8;
    hkUint64 m_unk300;
    hkUint64 m_unk308;
    hkUint64 m_unk310;
    hkUint64 m_unk318;
    hkUint64 m_unk320;
    hkUint64 m_unk328;
    hknpSolverInfo m_solverInfo;
    hkUint64 m_unk470;
    hkUint64 m_unk478;
    hkUint64 m_unk480;
    hkUint64 m_unk488;
    hkUint64 m_unk490;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkUint64 m_unk4a8;
    hkUint64 m_unk4b0;
    hkUint64 m_unk4b8;
    hkUint64 m_unk4c0;
    hkUint64 m_unk4c8;
    hkUint64 m_unk4d0;
    hkUint64 m_unk4d8;
    hkUint64 m_unk4e0;
    hkUint64 m_unk4e8;
    hkUint64 m_unk4f0;
    hkUint64 m_unk4f8;
    hkUint64 m_unk500;
    hkUint64 m_unk508;
    hkUint64 m_unk510;
    hkUint64 m_unk518;
    hkUint64 m_unk520;
    hkUint64 m_unk528;
    hkUint64 m_unk530;
    hkUint64 m_unk538;
    hkUint64 m_unk540;
    hkUint64 m_unk548;
    hkUint64 m_unk550;
    hkUint64 m_unk558;
    hkUint64 m_unk560;
    hkUint64 m_unk568;
    hkUint64 m_unk570;
    hkUint64 m_unk578;
    hkUint64 m_unk580;
    hkUint64 m_unk588;
    hkUint64 m_unk590;
    hkUint64 m_unk598;
    hkUint64 m_unk5a0;
    hkUint64 m_unk5a8;
    hkUint64 m_unk5b0;
    hkUint64 m_unk5b8;
    hkUint64 m_unk5c0;
    hkUint64 m_unk5c8;
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    hkUint64 m_unk5d8;
    hkUint64 m_unk5e0;
    hkUint64 m_unk5e8;
    hkUint64 m_unk5f0;
    hkUint64 m_unk5f8;
    hkUint64 m_unk600;
    hkUint64 m_unk608;
    hkUint64 m_unk610;
    hkUint64 m_unk618;
    hkUint64 m_unk620;
    hkUint64 m_unk628;
    hkUint64 m_unk630;
    hkUint64 m_unk638;
    hkUint64 m_unk640;
    hkUint64 m_unk648;
    hkUint64 m_unk650;
    hkUint64 m_unk658;
    hkUint64 m_unk660;
    hkUint64 m_unk668;
    hkUint64 m_unk670;
    hkUint64 m_unk678;
    hkUint64 m_unk680;
    hkUint64 m_unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpDeactivationThreadData
{
    hkArray<hkUint32> m_solverVelOkToDeactivateWords;
    int m_solverVelOkToDeactivateNumBits;
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;
    hkUint64 m_unk008;
    hkUint64 m_unk010;
    hkUint64 m_unk018;
    hkUint64 m_unk020;
    hkUint64 m_unk028;
    hkUint64 m_unk030;
    hkUint64 m_unk038;
    hkUint64 m_unk040;
    hkUint64 m_unk048;
    hkUint64 m_unk050;
    hkUint64 m_unk058;
    hkUint64 m_unk060;
    hkUint64 m_unk068;
    hkUint64 m_unk070;
    hkUint64 m_unk078;
    hkUint64 m_unk080;
    hkUint64 m_unk088;
    hkUint64 m_unk090;
    hkUint64 m_unk098;
    hkUint64 m_unk0a0;
    hkUint64 m_unk0a8;
    hkUint64 m_unk0b0;
    hkUint64 m_unk0b8;
    hkUint64 m_unk0c0;
    hkUint64 m_unk0c8;
    hkUint64 m_unk0d0;
    hkUint64 m_unk0d8;
    hkUint64 m_unk0e0;
    hkUint64 m_unk0e8;
    hkUint64 m_unk0f0;
    hkUint64 m_unk0f8;
    hkUint64 m_unk100;
    hkUint64 m_unk108;
    hkUint64 m_unk110;
    hkUint64 m_unk118;
    hkUint64 m_unk120;
    hkUint64 m_unk128;
    hkUint64 m_unk130;
    hkUint64 m_unk138;
    hkUint64 m_unk140;
    hkUint64 m_unk148;
    hkUint64 m_unk150;
    hkUint64 m_unk158;
    hkUint64 m_unk160;
    hkUint64 m_unk168;
    hkUint64 m_unk170;
    hkUint64 m_unk178;
    hkUint64 m_unk180;
    hkUint64 m_unk188;
    hkUint64 m_unk190;
    hkUint64 m_unk198;
    hkUint64 m_unk1a0;
    hkUint64 m_unk1a8;
    hkUint64 m_unk1b0;
    hkUint64 m_unk1b8;
    hkUint64 m_unk1c0;
    hkUint64 m_unk1c8;
    hkUint64 m_unk1d0;
    hkUint64 m_unk1d8;
    hkUint64 m_unk1e0;
    hkUint64 m_unk1e8;
    hkUint64 m_unk1f0;
    hkUint64 m_unk1f8;
    hkUint64 m_unk200;
    hkUint64 m_unk208;
    hkUint64 m_unk210;
    hkUint64 m_unk218;
    hkUint64 m_unk220;
    hkUint64 m_unk228;
    hkUint64 m_unk230;
    hkUint64 m_unk238;
    hkPadSpu<hknpDeactivationThreadData*> m_deactivationData;
    hkUint64 m_unk248;
    hkUint64 m_unk250;
    hkUint64 m_unk258;
    hkPadSpu<hknpSpaceSplitterData*> m_spaceSplitterData;
};

class hknpSolverIntegrator
{
public:
    static void subIntegrate(const hknpSimulationThreadContext& tl, const hknpSolverStep& solverStep, hknpSolverVelocity* __restrict solverVel,
        hknpSolverSumVelocity* __restrict solverSumVel, int numSolverVel, const hknpSolverInfo& solverInfo,
        const hknpMotionProperties* __restrict motionProperties);
    static void subIntegrateLastStep(const hknpSolverStep& solverStep, hknpSolverVelocity* solverVel, hknpSolverSumVelocity* solverSumVel,
        int numSolverVel, hknpMotion* motions, hknpDeactivationState* deactivationStates,
        const hknpMotionProperties* __restrict motionProperties, hknpSolverStepInfo* stepInfo, const hknpSimulationThreadContext& tl,
        hknpSpaceSplitterData* spaceSplitterData, hkUint32* deactivationBits, int firstBit, int numBits);
};

namespace
{
    struct JacGridPrioritySorter
    {
        __forceinline JacGridPrioritySorter(const hknpCsJacGridSchedulerInfo* infos) : m_infos(infos) {}

        const hknpCsJacGridSchedulerInfo* m_infos;
    };
}

// hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter>
void hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverUtil(hkUint8* pArr, int d, int h, JacGridPrioritySorter cmpLess);

class hknpSolverUtil
{
public:
    static void allocateSolverTemps(const hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
        hknpCsAbstractJacGrid* jacGrids, int numJacGrids, hkBlockStream<hkUint8>* __restrict solverTempsStream,
        hkBlockStream<hkUint8>* __restrict contactSolverTempsStream);
    static void solveSt(hknpSimulationContext& simulationContext, hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
        hknpCsAbstractJacGrid* jacGrids, hknpSolverVelocity* __restrict solverVel, hknpSolverSumVelocity* __restrict solverSumVel,
        int numSolverVel, hkBlockStream<hkUint8>* __restrict solverTempsStream, hkBlockStream<hkUint8>* __restrict contactSolverTempsStream);
};

// src: PC_PDB_2019 0x141894c10
void hknpSolverUtil::solveSt(hknpSimulationContext& simulationContext, hknpSimulationThreadContext& tl, const hknpCsJacGridSchedulerInfo* jacGridInfos,
    hknpCsAbstractJacGrid* jacGrids, hknpSolverVelocity* __restrict solverVel, hknpSolverSumVelocity* __restrict solverSumVel,
    int numSolverVel, hkBlockStream<hkUint8>* __restrict solverTempsStream, hkBlockStream<hkUint8>* __restrict contactSolverTempsStream)
{
    hknpWorld* world = tl.m_world;
    const hknpSolverInfo& solverInfo = world->m_solverInfo;
    hknpModifierManager* solverManager = world->getSolverManager();
    // Q14: the solver table address as its own local (the original computes it once, before the timer)
    hknpConstraintSolver** solvers = solverManager->m_solvers;
    hkMonitorStream& timerStream = hkMonitorStream::getInstance();
    timerStream.beginList("LtSolverUtil", "Stinit");

    allocateSolverTemps(tl, jacGridInfos, jacGrids, 3, solverTempsStream, contactSolverTempsStream);

    hkInplaceArray<hkUint8, 3> sortedGridIndices(3);
    // Q14: identity fill with its own byte offset (element address is buffer + offset); the value counter is set first
    hkUint8 i = 0;
    hkLong offset = 0;
    for (; i < 3; i++)
    {
        sortedGridIndices.begin()[offset] = i;
        offset++;
    }
    hkAlgorithm_quickSortRecursive_unsigned_char_JacGridPrioritySorter_hknpSolverUtil(sortedGridIndices.begin(), 0, 2, JacGridPrioritySorter(jacGridInfos));

    hknpSolverStepInfo solverStepInfo;
    solverStepInfo.m_solverInfo = &solverInfo;
    solverStepInfo.m_solverVelocities = solverVel;
    solverStepInfo.m_solverSumVelocities = solverSumVel;

    hknpIdxRange dummyMotionEntry;
    dummyMotionEntry.m_start = 0;
    dummyMotionEntry.m_numElements = numSolverVel;

    hknpSolverStep solverStep;
    for (int iStep = 0; iStep < solverInfo.m_numSteps; iStep++)
    {
        for (int iMicroStep = 0; iMicroStep < solverInfo.m_numMicroSteps; iMicroStep++)
        {
            solverStep.init(solverInfo, iStep, iMicroStep);
            // Q14: unsigned grid counter (the loop keeps an index and a down-counter)
            for (hkUint32 i = 0; i < 3; i++)
            {
                const hknpCsJacRange* jacRange = reinterpret_cast<const hknpCsJacRange*>(jacGrids[sortedGridIndices[i]].m_ranges);
                if (!jacRange->isEmpty())
                {
                    do
                    {
                        switch (iStep)
                        {
                        case 0: timerStream.addTimer("StSolveJacobians0"); break;
                        case 1: timerStream.addTimer("StSolveJacobians1"); break;
                        case 3: timerStream.addTimer("StSolveJacobians3"); break;
                        default: timerStream.addTimer("StSolveJacobians2"); break;
                        }
                        jacRange = solvers[jacRange->m_solverType]->solveJacobians(tl, solverStepInfo, solverStep, jacRange,
                            solverVel, solverVel, dummyMotionEntry, dummyMotionEntry);
                    } while (jacRange);
                }
            }
        }
        if (iStep < solverInfo.m_numSteps - 1)
        {
            timerStream.addTimer("StSubIntegrate");
            hknpSolverIntegrator::subIntegrate(tl, solverStep, solverVel, solverSumVel, numSolverVel, solverInfo,
                world->getMotionPropertiesLibrary()->m_entries);
        }
    }

    timerStream.addTimer("StSubIntegrateLast");

    // Q14: field order of the last-step info as the original stores it
    hknpSolverStepInfo lastStepInfo;
    lastStepInfo.m_solverInfo = &solverInfo;
    lastStepInfo.m_spaceSplitter = world->m_spaceSplitter;
    lastStepInfo.m_cellIdxToGlobalSolverId = 0;
    lastStepInfo.m_solverData = 0;
    lastStepInfo.m_ready = false;
    lastStepInfo.m_intSpaceUtil = &world->m_intSpaceUtil;
    lastStepInfo.m_simulationContext = &simulationContext;

    hknpMotion* motions = world->m_motions;
    hknpDeactivationManager* deactivationManager = world->m_deactivationManager;
    // Q14: one call per branch (the compiler merges their common tail)
    if (world->isDeactivationEnabled())
    {
        hknpDeactivationThreadData* deactivationData = tl.m_deactivationData;
        const int numBits = deactivationData->m_solverVelOkToDeactivateNumBits;
        hkUint32* words = deactivationData->m_solverVelOkToDeactivateWords.begin();
        hknpSolverIntegrator::subIntegrateLastStep(solverStep, solverVel, solverSumVel, numSolverVel, motions,
            deactivationManager->m_deactivationStates, world->getMotionPropertiesLibrary()->m_entries, &lastStepInfo, tl,
            tl.m_spaceSplitterData, words, 0, numBits); // Q14: splitter data read in the argument list (sets the r13/r15 seats)
    }
    else
    {
        hknpSpaceSplitterData* spaceSplitterData = tl.m_spaceSplitterData;
        hknpSolverIntegrator::subIntegrateLastStep(solverStep, solverVel, solverSumVel, numSolverVel, motions,
            deactivationManager->m_deactivationStates, world->getMotionPropertiesLibrary()->m_entries, &lastStepInfo, tl,
            spaceSplitterData, 0, 0, 0);
    }

    timerStream.addTimer(str_lt);
}
}   // namespace ns_hknpSolverUtil_solveSt
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
