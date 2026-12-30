// Functions of bshavok/bhkCollisionFilter in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include <stdint.h>
#include "hknpCollisionTypes.h"
#include "shared/CFilter.h"
#include "shared/hknpSimulation.h"
#include "shared/hknpBroadPhase.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkPrimaryCommandDispatcher.h"
#include "types/hkSecondaryCommandDispatcher.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpBodyIdPair.h"
#include "types/hknpActionManager.h"

// @f4 0x141d88e60  bshavok/bhkCollisionFilter.cpp:876
namespace ns_bhkCollisionFilter_IsCollisionEnabled {
class CFilter
{
public:
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline bool GetLinked() const { return (uiFilter >> 15) & 1; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }
    __forceinline unsigned int GetSystemPart() const { return (uiFilter >> 8) & 0x1f; }

    unsigned int uiFilter;
};

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    char m_pad8[0x18 - 0x8];
};

class bhkCollisionFilter : public hknpCollisionFilter
{
public:
    bool IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const;

    char m_pad18[0x1c - 0x18];
    unsigned int uiNextGroup;
    unsigned int uiPartFlagA[32];
    unsigned int uiLayerGroupA[64];
    unsigned __int64 iLayerFlagA[64];
    unsigned __int64 ulTriggerVolume;
    unsigned __int64 ulSensor;
};

// src: PC_PDB_2019 0x141d88e60
bool bhkCollisionFilter::IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const
{
    unsigned int uiLayerA = aInfoA.GetLayer();
    if (aInfoA.GetNoCollision() || aInfoB.GetNoCollision())
        return false;
    if (!aInfoA.GetGroup() || !aInfoB.GetGroup())
        return true;
    unsigned int uiLayerB = aInfoB.GetLayer();
    if ((aInfoA.uiFilter ^ aInfoB.uiFilter) & 0xffff0000)
    {
        if ((uiLayerA == 30 ? aInfoA.GetLinked() : false) || (uiLayerB == 30 ? aInfoB.GetLinked() : false))
        {
            if (!(ulTriggerVolume & (1ui64 << uiLayerA)) && !(ulTriggerVolume & (1ui64 << uiLayerB)))
                return false;
            return (iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)) != 0;
        }
        return (iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)) != 0;
    }
    if (!(iLayerFlagA[uiLayerA] & (1ui64 << uiLayerB)))
        return false;
    if (uiLayerA == 30 ? aInfoA.GetLinked() : false)
        return false;
    if (uiLayerB == 30 ? aInfoB.GetLinked() : false)
        return false;
    if ((aInfoA.uiFilter & aInfoB.uiFilter) & 0x8000)
        return abs(int(aInfoA.GetSystemPart() - aInfoB.GetSystemPart())) != 1;
    if (uiLayerA != 8 && (uiLayerA - 32) > 1)
        return false;
    if (uiLayerB != 8 && (uiLayerB - 32) > 1)
        return false;
    uiLayerA = aInfoA.GetSystemPart();
    uiLayerB = aInfoB.GetSystemPart();
    return (uiPartFlagA[uiLayerA] & (1 << uiLayerB)) != 0;
}
}   // namespace ns_bhkCollisionFilter_IsCollisionEnabled

// @f4 0x141d88fd0  bshavok/bhkCollisionFilter.cpp:947
extern const float real_3b808081;

struct Palette
{
    char pad[0x5b0];
    uint32_t colors[128];   // 0x5b0

    void bhkCollisionFilter_GetDebugColor(uint32_t index, float* out);
};

void Palette::bhkCollisionFilter_GetDebugColor(uint32_t index, float* out)
{
    uint32_t c = colors[index & 0x7f];
    float scale = real_3b808081;
    out[0] = (float)(c & 0xff) * scale;
    out[1] = (float)((c >> 8) & 0xff) * scale;
    out[2] = (float)((c >> 16) & 0xff) * scale;
}

// @f4 0x141d89040  bshavok/bhkCollisionFilter.cpp:986
namespace ns_bhkCollisionFilter_FindLayerByName {
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const char* data;
};

enum COL_LAYER : int;

class bhkCollisionFilter {
public:
    bool FindLayerByName(const BSFixedString& name, COL_LAYER& layer) const;

private:
    char filterData[0x3B0];
    BSFixedString layerNames[64];
};

// src: PC_PDB_2019 0x141d89040
bool bhkCollisionFilter::FindLayerByName(const BSFixedString& arName, COL_LAYER& areLayerValue) const
{
    bool found = false;
    for (unsigned int i = 0; i < 64 && !found; ++i) {
        if (arName == layerNames[i]) {
            found = true;
            areLayerValue = static_cast<COL_LAYER>(i);
        }
    }
    return found;
}
}   // namespace ns_bhkCollisionFilter_FindLayerByName

// @f4 0x141d890b0  bshavok/bhkCollisionFilter.cpp:997
namespace ns_bhkCollisionFilter_filterBodyPairs {

// src: PC_PDB_2019 0x141d890b0
struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};


// src: Reasoned layout of the transform and collision filter within a physics body.
class hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    CFilter m_collisionFilterInfo;
    std::aligned_storage<72, 8>::type m_broadPhaseAndMotionState;
};

static_assert(sizeof(hknpBody) == 144, "Unexpected body size");

class hknpWorld;

// src: Reasoned partial layout of the body manager and its body storage.
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    int m_numAllocatedBodies;
    int m_peakBodyIndex;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    std::aligned_storage<168, 8>::type m_bodyManagementState;
};

// src: PC_PDB_2019 0x1414b2500 and 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: Reasoned scope for the world read-access protocol.
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ScopedReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

class hknpSpaceSplitter;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;

// src: PC_PDB_2019 0x141d890b0
class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.m_value];
    }

private:
    hknpBodyManager m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    std::aligned_storage<96, 16>::type m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    std::aligned_storage<256, 16>::type m_lastFrameContactData;
    int m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintSolver;
    std::aligned_storage<320, 16>::type m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    std::aligned_storage<232, 8>::type m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    hkUint64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    std::aligned_storage<24, 8>::type m_dirtyMaterials;
    std::aligned_storage<24, 8>::type m_dirtyQualities;
    std::aligned_storage<40, 8>::type m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    __declspec(align(8)) mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d890b0
class bhkCollisionFilter
{
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;
    bool IsCollisionEnabled(CFilter bodyA, CFilter bodyB) const;  // src: PC_PDB_2019 0x141d88e60
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;  // src: PC_PDB_2019 pinstanceS

// src: PC_PDB_2019 0x141d890b0
int bhkCollisionFilter::filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    hknpBodyIdPair* output = pairs;
    const hknpBodyIdPair* input = pairs;
    for (int index = 0; index < numPairs; ++index, ++input)
    {
        const CFilter& filterA = world.getBody(input->m_bodyA).m_collisionFilterInfo;
        const CFilter& filterB = world.getBody(input->m_bodyB).m_collisionFilterInfo;

        if (BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->IsCollisionEnabled(filterA, filterB))
        {
            output->m_bodyA = input->m_bodyA;
            output->m_bodyB = input->m_bodyB;
            ++output;
        }
    }
    return static_cast<int>(output - pairs);
}
}   // namespace ns_bhkCollisionFilter_filterBodyPairs

// @f4 0x141d891a0  bshavok/bhkCollisionFilter.cpp:1021
namespace ns_bhkCollisionFilter_isCollisionEnabled_uchar {
class bhkCollisionFilter;

bool bhkCollisionFilter_isCollisionEnabled_uchar(const bhkCollisionFilter*)
{
    return true;
}
}   // namespace ns_bhkCollisionFilter_isCollisionEnabled_uchar

// @f4 0x141d891b0  bshavok/bhkCollisionFilter.cpp:1027
namespace ns_bhkCollisionFilter_isCollisionEnabled_hknpBodyId {
class bhkCollisionFilter;

// src: RTTI (slot 6 of bhkCollisionFilter's vtable); the function's name is not known. It returns true.
bool bhkCollisionFilter_isCollisionEnabled_hknpBodyId(bhkCollisionFilter* object)
{
    return true;
}
}   // namespace ns_bhkCollisionFilter_isCollisionEnabled_hknpBodyId

// @f4 0x141d891c0  bshavok/bhkCollisionFilter.cpp:1033
namespace ns_bhkCollisionFilter_isCollisionEnabled_hknpQueryFilterData {
struct Arg2;
struct Arg3;

struct Arg2
{
	char pad00[0x4];
	unsigned int u4;
};

struct Arg3
{
	char pad00[0x44];
	unsigned int u44;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void bhkCollisionFilter_IsCollisionEnabled(unsigned __int64, unsigned int, unsigned int);

void bhkCollisionFilter_isCollisionEnabled_hknpQueryFilterData(void*, void*, Arg2* queryFilterData, Arg3* body)
{
	bhkCollisionFilter_IsCollisionEnabled(BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter, queryFilterData->u4, body->u44);
}
}   // namespace ns_bhkCollisionFilter_isCollisionEnabled_hknpQueryFilterData

// @f4 0x141d891e0  bshavok/bhkCollisionFilter.cpp:1041
namespace ns_bhkCollisionFilter_isCollisionEnabled_bool {
struct Arg3;
struct Arg4;

struct Arg3
{
	char pad00[0x4];
	unsigned int u4;
};

struct Arg4
{
	char pad00[0x4];
	unsigned int u4;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void bhkCollisionFilter_IsCollisionEnabled(unsigned __int64, unsigned int, unsigned int);

void bhkCollisionFilter_isCollisionEnabled_bool(void*, void*, void*, Arg3* shapeInputA, Arg4* shapeInputB)
{
	bhkCollisionFilter_IsCollisionEnabled(BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter, shapeInputA->u4, shapeInputB->u4);
}
}   // namespace ns_bhkCollisionFilter_isCollisionEnabled_bool

// @f4 0x141d89200  bshavok/bhkCollisionFilter.cpp:132
namespace ns_bhkCollisionFilter_InitFlags {
enum BodyPart {
    Other = 0,
    Head = 1,
    Body = 2,
    Spine1 = 3,
    Spine2 = 4,
    LeftUpperArm = 5,
    LeftForearm = 6,
    LeftHand = 7,
    LeftThigh = 8,
    LeftCalf = 9,
    LeftFoot = 10,
    RightUpperArm = 11,
    RightForearm = 12,
    RightHand = 13,
    RightThigh = 14,
    RightCalf = 15,
    RightFoot = 16,
    Tail = 17,
    Shield = 18,
    Quiver = 19,
    Weapon = 20,
    Ponytail = 21,
    Wing = 22,
    Pack = 23,
    Chain = 24,
    AddonHead = 25,
    AddonChest = 26,
    AddonArm = 27,
    AddonLeg = 28
};

enum CollisionLayer {
    Unidentified = 0,
    Static = 1,
    AnimStatic = 2,
    Transparent = 3,
    Clutter = 4,
    WeaponLayer = 5,
    Projectile = 6,
    Spell = 7,
    Biped = 8,
    Trees = 9,
    Props = 10,
    Water = 11,
    Trigger = 12,
    Terrain = 13,
    Trap = 14,
    NonCollidable = 15,
    CloudTrap = 16,
    Ground = 17,
    Portal = 18,
    DebrisSmall = 19,
    DebrisLarge = 20,
    AcousticSpace = 21,
    ActorZone = 22,
    ProjectileZone = 23,
    GasTrap = 24,
    ShellCasing = 25,
    TransparentSmall = 26,
    InvisibleWall = 27,
    TransparentSmallAnim = 28,
    ClutterLarge = 29,
    CharacterController = 30,
    StairHelper = 31,
    DeadBiped = 32,
    BipedWithoutController = 33,
    AvoidBox = 34,
    CollisionBox = 35,
    CameraSphere = 36,
    DoorDetection = 37,
    ConeProjectile = 38,
    CameraPick = 39,
    ItemPick = 40,
    LineOfSight = 41,
    PathPick = 42,
    UnusedLayer0 = 43,
    UnusedLayer1 = 44,
    SpellExplosion = 45,
    DroppingPick = 46
};

inline uint32_t PartBit(BodyPart part) { return uint32_t(1) << part; }
inline uint64_t LayerBit(CollisionLayer layer) { return uint64_t(1) << layer; }

struct bhkCollisionFilter {
    std::aligned_storage<0x18, 8>::type baseFilter;
    uint32_t systemGroup;
    uint32_t uiNextGroup;
    uint32_t partContacts[32];
    uint32_t layerResponse[64];
    uint64_t layerContacts[64];

    void SetPartPair(BodyPart first, BodyPart second, bool enabled)
    {
        uint32_t& firstMask = partContacts[first];
        uint32_t& secondMask = partContacts[second];
        if (enabled) {
            firstMask |= PartBit(second);
            secondMask |= PartBit(first);
        } else {
            firstMask &= ~PartBit(second);
            secondMask &= ~PartBit(first);
        }
    }

    void SetLayerPair(CollisionLayer first, CollisionLayer second, bool enabled)
    {
        uint64_t& firstMask = layerContacts[first];
        uint64_t& secondMask = layerContacts[second];
        if (enabled) {
            firstMask |= LayerBit(second);
            secondMask |= LayerBit(first);
        } else {
            firstMask &= ~LayerBit(second);
            secondMask &= ~LayerBit(first);
        }
    }
    void InitFlags();
};

void bhkCollisionFilter_SetLayerCollision(bhkCollisionFilter* filter, CollisionLayer first, CollisionLayer second, bool enabled);
void bhkCollisionFilter_SetMultiLayerCollision(bhkCollisionFilter* filter, CollisionLayer layer, uint64_t mask);

void bhkCollisionFilter::InitFlags()
{
    memset(partContacts, 0, sizeof(partContacts));
    memset(layerContacts, 0xff, sizeof(layerContacts));
    memset(layerResponse, 0, sizeof(layerResponse));
    SetPartPair(BodyPart::Head, BodyPart::LeftForearm, true);
    SetPartPair(BodyPart::Head, BodyPart::RightForearm, true);
    SetPartPair(BodyPart::Head, BodyPart::LeftHand, true);
    SetPartPair(BodyPart::Head, BodyPart::RightHand, true);
    SetPartPair(BodyPart::Head, BodyPart::Tail, true);
    SetPartPair(BodyPart::Body, BodyPart::LeftForearm, true);
    SetPartPair(BodyPart::Body, BodyPart::RightForearm, true);
    SetPartPair(BodyPart::Body, BodyPart::LeftHand, true);
    SetPartPair(BodyPart::Body, BodyPart::RightHand, true);
    SetPartPair(BodyPart::Spine1, BodyPart::LeftForearm, true);
    SetPartPair(BodyPart::Spine1, BodyPart::RightForearm, true);
    SetPartPair(BodyPart::Spine1, BodyPart::LeftHand, true);
    SetPartPair(BodyPart::Spine1, BodyPart::RightHand, true);
    SetPartPair(BodyPart::Spine2, BodyPart::LeftForearm, true);
    SetPartPair(BodyPart::Spine2, BodyPart::RightForearm, true);
    SetPartPair(BodyPart::Spine2, BodyPart::LeftHand, true);
    SetPartPair(BodyPart::Spine2, BodyPart::RightHand, true);
    SetPartPair(BodyPart::Spine2, BodyPart::Tail, true);
    SetPartPair(BodyPart::LeftUpperArm, BodyPart::RightForearm, true);
    SetPartPair(BodyPart::LeftUpperArm, BodyPart::RightHand, true);
    SetPartPair(BodyPart::LeftForearm, BodyPart::RightForearm, true);
    SetPartPair(BodyPart::LeftForearm, BodyPart::RightHand, true);
    SetPartPair(BodyPart::LeftForearm, BodyPart::Tail, true);
    SetPartPair(BodyPart::LeftForearm, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::LeftForearm, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::LeftHand, BodyPart::RightHand, true);
    SetPartPair(BodyPart::LeftHand, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::LeftHand, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::LeftHand, BodyPart::LeftCalf, true);
    SetPartPair(BodyPart::LeftHand, BodyPart::RightCalf, true);
    SetPartPair(BodyPart::LeftHand, BodyPart::LeftFoot, true);
    SetPartPair(BodyPart::LeftHand, BodyPart::RightFoot, true);
    SetPartPair(BodyPart::Shield, BodyPart::RightHand, true);
    SetPartPair(BodyPart::Shield, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::Shield, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::Shield, BodyPart::LeftCalf, true);
    SetPartPair(BodyPart::Shield, BodyPart::RightCalf, true);
    SetPartPair(BodyPart::Shield, BodyPart::LeftFoot, true);
    SetPartPair(BodyPart::Shield, BodyPart::RightFoot, true);
    SetPartPair(BodyPart::LeftThigh, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::LeftCalf, BodyPart::RightCalf, true);
    SetPartPair(BodyPart::LeftCalf, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::LeftCalf, BodyPart::Body, true);
    SetPartPair(BodyPart::LeftFoot, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::LeftFoot, BodyPart::RightCalf, true);
    SetPartPair(BodyPart::RightUpperArm, BodyPart::LeftForearm, true);
    SetPartPair(BodyPart::RightUpperArm, BodyPart::LeftHand, true);
    SetPartPair(BodyPart::RightForearm, BodyPart::LeftForearm, true);
    SetPartPair(BodyPart::RightForearm, BodyPart::LeftHand, true);
    SetPartPair(BodyPart::RightForearm, BodyPart::Tail, true);
    SetPartPair(BodyPart::RightForearm, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::RightForearm, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::RightHand, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::RightHand, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::RightHand, BodyPart::LeftCalf, true);
    SetPartPair(BodyPart::RightHand, BodyPart::RightCalf, true);
    SetPartPair(BodyPart::RightHand, BodyPart::LeftFoot, true);
    SetPartPair(BodyPart::RightHand, BodyPart::RightFoot, true);
    SetPartPair(BodyPart::RightCalf, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::RightCalf, BodyPart::Body, true);
    SetPartPair(BodyPart::RightFoot, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::RightFoot, BodyPart::LeftCalf, true);
    SetPartPair(BodyPart::RightFoot, BodyPart::LeftFoot, true);
    SetPartPair(BodyPart::Wing, BodyPart::LeftHand, true);
    SetPartPair(BodyPart::Wing, BodyPart::LeftUpperArm, true);
    SetPartPair(BodyPart::Wing, BodyPart::LeftForearm, true);
    SetPartPair(BodyPart::Wing, BodyPart::RightHand, true);
    SetPartPair(BodyPart::Wing, BodyPart::RightUpperArm, true);
    SetPartPair(BodyPart::Wing, BodyPart::RightForearm, true);
    SetPartPair(BodyPart::Wing, BodyPart::Head, true);
    SetPartPair(BodyPart::Wing, BodyPart::Spine2, true);
    SetPartPair(BodyPart::Wing, BodyPart::Spine1, true);
    SetPartPair(BodyPart::Wing, BodyPart::Body, true);
    SetPartPair(BodyPart::Wing, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::Wing, BodyPart::LeftCalf, true);
    SetPartPair(BodyPart::Wing, BodyPart::LeftFoot, true);
    SetPartPair(BodyPart::Wing, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::Wing, BodyPart::RightCalf, true);
    SetPartPair(BodyPart::Wing, BodyPart::RightFoot, true);
    SetPartPair(BodyPart::Wing, BodyPart::Shield, true);
    SetPartPair(BodyPart::Wing, BodyPart::Weapon, true);
    SetPartPair(BodyPart::Wing, BodyPart::Ponytail, true);
    SetPartPair(BodyPart::Wing, BodyPart::Tail, true);
    SetPartPair(BodyPart::Chain, BodyPart::Spine2, true);
    SetPartPair(BodyPart::Chain, BodyPart::Spine1, true);
    SetPartPair(BodyPart::Chain, BodyPart::LeftThigh, true);
    SetPartPair(BodyPart::Chain, BodyPart::LeftCalf, true);
    SetPartPair(BodyPart::Chain, BodyPart::LeftFoot, true);
    SetPartPair(BodyPart::Chain, BodyPart::RightThigh, true);
    SetPartPair(BodyPart::Chain, BodyPart::RightCalf, true);
    SetPartPair(BodyPart::Chain, BodyPart::RightFoot, true);
    SetPartPair(BodyPart::Chain, BodyPart::Body, true);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Trigger, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::NonCollidable, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CloudTrap, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Portal, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CharacterController, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::AvoidBox, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::CameraSphere, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::ItemPick, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::PathPick, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::DroppingPick, false);
    SetLayerPair(CollisionLayer::DebrisSmall, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::NonCollidable, false);
    SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::CloudTrap, false);
    SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Portal, false);
    SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::DebrisLarge, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Static, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::AnimStatic, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Clutter, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trees, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trigger, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Terrain, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Trap, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::NonCollidable, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::Ground, false);
    layerContacts[CollisionLayer::AcousticSpace] &= 0xffffffffffdeffffull;
    layerContacts[CollisionLayer::CloudTrap] &= ~LayerBit(CollisionLayer::AcousticSpace);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CharacterController, true);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::AvoidBox, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraSphere, true);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::PathPick, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::AcousticSpace, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Water, true);
    SetLayerPair(CollisionLayer::CharacterController, CollisionLayer::Unidentified, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Static, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::AnimStatic, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Clutter, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trees, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trigger, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Terrain, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Trap, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::NonCollidable, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::Ground, false);
    layerContacts[CollisionLayer::Portal] &= 0xfffffffffffaffffull;
    layerContacts[CollisionLayer::CloudTrap] &= ~LayerBit(CollisionLayer::Portal);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::CharacterController, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::AvoidBox, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::PathPick, false);
    SetLayerPair(CollisionLayer::Portal, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::Biped, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::Biped, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::Biped, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::Biped, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::Biped, CollisionLayer::Clutter, false);
    SetLayerPair(CollisionLayer::Biped, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Static, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::AnimStatic, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Clutter, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trees, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trigger, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Terrain, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::Trap, false);
    layerContacts[CollisionLayer::NonCollidable] &= 0xfffffffffffd7fffull;
    layerContacts[CollisionLayer::Ground] &= ~LayerBit(CollisionLayer::NonCollidable);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CloudTrap, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CharacterController, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::AvoidBox, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::PathPick, false);
    SetLayerPair(CollisionLayer::NonCollidable, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Static, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::AnimStatic, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Clutter, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trees, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Water, true);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trigger, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Terrain, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::Trap, false);
    layerContacts[CollisionLayer::CameraSphere] &= 0xffffffeffffdffffull;
    layerContacts[CollisionLayer::Ground] &= ~LayerBit(CollisionLayer::CameraSphere);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::NonCollidable, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CloudTrap, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CharacterController, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::AvoidBox, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::PathPick, false);
    SetLayerPair(CollisionLayer::CameraSphere, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Trigger, false);
    layerContacts[CollisionLayer::CameraPick] &= 0xffffff7ffffff7ffull;
    layerContacts[CollisionLayer::Water] &= ~LayerBit(CollisionLayer::CameraPick);
    SetLayerPair(CollisionLayer::CameraPick, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Trigger, false);
    SetLayerPair(CollisionLayer::ItemPick, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::Trigger, false);
    SetLayerPair(CollisionLayer::LineOfSight, CollisionLayer::CharacterController, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::AvoidBox, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Clutter, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CharacterController, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Trigger, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::Trap, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::CloudTrap, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::ItemPick, false);
    SetLayerPair(CollisionLayer::PathPick, CollisionLayer::LineOfSight, false);
    layerContacts[CollisionLayer::AvoidBox] &= 0xfffffffbfffffffdull;
    layerContacts[CollisionLayer::Static] &= ~LayerBit(CollisionLayer::AvoidBox);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Clutter, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Trees, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Terrain, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::NonCollidable, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Ground, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::ItemPick, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::LineOfSight, false);
    layerContacts[CollisionLayer::CollisionBox] &= 0xfffffff7ffffffefull;
    layerContacts[CollisionLayer::Clutter] &= ~LayerBit(CollisionLayer::CollisionBox);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::WeaponLayer, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Projectile, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Biped, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::DeadBiped, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Terrain, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::NonCollidable, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Ground, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::CameraSphere, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::ItemPick, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::CameraPick, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::ItemPick, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::SpellExplosion, CollisionLayer::PathPick, false);
    layerContacts[CollisionLayer::SpellExplosion] &= ~LayerBit(CollisionLayer::SpellExplosion);
    SetLayerPair(CollisionLayer::Projectile, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::Projectile, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::Projectile, CollisionLayer::CloudTrap, false);
    SetLayerPair(CollisionLayer::Projectile, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Spell, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::CloudTrap, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Static, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::AnimStatic, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::Ground, false);
    SetLayerPair(CollisionLayer::ConeProjectile, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetMultiLayerCollision(this, CollisionLayer::BipedWithoutController, 0x40400004f0ull);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Static, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::AnimStatic, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Transparent, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::TransparentSmall, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::TransparentSmallAnim, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Trees, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Props, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Water, false);
    layerContacts[CollisionLayer::Trigger] &= 0xffffffffffffcfffull;
    layerContacts[CollisionLayer::Terrain] &= ~LayerBit(CollisionLayer::Trigger);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::NonCollidable, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::CloudTrap, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::Ground, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::ActorZone, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::CollisionBox, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::PathPick, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::DroppingPick, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::LineOfSight, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::ItemPick, false);
    SetLayerPair(CollisionLayer::Trigger, CollisionLayer::SpellExplosion, false);
    SetLayerPair(CollisionLayer::Unidentified, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::Static, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::Trees, CollisionLayer::Water, false);
    layerContacts[CollisionLayer::Props] &= ~LayerBit(CollisionLayer::Water);
    layerContacts[CollisionLayer::Water] &= 0xfffffffffffff3ffull;
    SetLayerPair(CollisionLayer::Terrain, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::CloudTrap, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::Ground, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::InvisibleWall, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::StairHelper, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::AvoidBox, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::CollisionBox, CollisionLayer::Water, false);
    SetLayerPair(CollisionLayer::DoorDetection, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Static, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::AnimStatic, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Clutter, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Projectile, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Biped, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Trees, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Props, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Trigger, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Terrain, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Trap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::NonCollidable, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Ground, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::Portal, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::DebrisSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::DebrisLarge, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::ActorZone, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::ProjectileZone, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::ShellCasing, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::CollisionBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::ItemPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::SpellExplosion, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ActorZone, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Static, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::AnimStatic, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::TransparentSmallAnim, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Clutter, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Biped, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::DeadBiped, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Trees, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Props, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Trigger, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Terrain, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Trap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::NonCollidable, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Ground, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::Portal, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::DebrisSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::DebrisLarge, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::ActorZone, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::ProjectileZone, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::ShellCasing, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::CharacterController, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::CollisionBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::ItemPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::SpellExplosion, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ProjectileZone, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Static, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::AnimStatic, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::TransparentSmallAnim, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Clutter, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Biped, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::DeadBiped, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Trees, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Props, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Trigger, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Terrain, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Trap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::NonCollidable, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Ground, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::Portal, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::DebrisSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::DebrisLarge, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::AcousticSpace, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::ActorZone, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::ProjectileZone, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::GasTrap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::ShellCasing, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::CollisionBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::ItemPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::GasTrap, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::TransparentSmallAnim, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::Projectile, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::Biped, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::Trigger, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::NonCollidable, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::Portal, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::CharacterController, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::ItemPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::ShellCasing, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::Spell, CollisionLayer::Spell, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::Spell, CollisionLayer::CloudTrap, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::Spell, CollisionLayer::Transparent, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::Spell, CollisionLayer::TransparentSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::Spell, CollisionLayer::TransparentSmallAnim, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::Clutter, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::Projectile, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::Water, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::DeadBiped, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::PathPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::SpellExplosion, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::DroppingPick, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::DebrisSmall, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::ShellCasing, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::AvoidBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::CollisionBox, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::CameraSphere, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::CameraPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::LineOfSight, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::DroppingPick, false);
    bhkCollisionFilter_SetLayerCollision(this, CollisionLayer::InvisibleWall, CollisionLayer::WeaponLayer, false);
    bhkCollisionFilter_SetMultiLayerCollision(this, CollisionLayer::DoorDetection, 0x10000004ull);
    bhkCollisionFilter_SetMultiLayerCollision(this, CollisionLayer::StairHelper, 0x40000000ull);
    layerResponse[CollisionLayer::Terrain] = 3;
    layerResponse[CollisionLayer::Trees] = 4;
    layerResponse[CollisionLayer::Water] = 2;
}
}   // namespace ns_bhkCollisionFilter_InitFlags

// @f4 0x141d8b5b0  bshavok/bhkCollisionFilter.cpp:799
namespace ns_bhkCollisionFilter_SetPartCollision {
// Field subset of bhkCollisionFilter used here. // src: PDB 1.10.155
struct bhkCollisionFilter
{
	unsigned char reserved[0x20];
	unsigned int uiPartFlagA[32]; // src: PDB 1.10.155
    void SetPartCollision(int partA, int partB, bool abSet);
};

// bhkCollisionFilter::SetPartCollision // src: PDB 1.10.155
void bhkCollisionFilter::SetPartCollision(int aeA, int aeB, bool abSet)
{
	if ( abSet )
	{
		uiPartFlagA[aeA] |= 1u << aeB;
		uiPartFlagA[aeB] |= 1u << aeA;
	}
	else
	{
		uiPartFlagA[aeA] &= ~(1u << aeB);
		uiPartFlagA[aeB] &= ~(1u << aeA);
	}
}
}   // namespace ns_bhkCollisionFilter_SetPartCollision

// @f4 0x141d8b620  bshavok/bhkCollisionFilter.cpp:820
namespace ns_bhkCollisionFilter_SetLayerCollision {
struct bhkCollisionFilter {
    char pad[0x1a0]; unsigned __int64 rows[64];
    void bhkCollisionFilter_SetLayerCollision(int a, int b, bool set);
};
void bhkCollisionFilter::bhkCollisionFilter_SetLayerCollision(int aeA, int aeB, bool abSet) {
    if (abSet) {
        rows[aeA] |= 1ULL << aeB;
        rows[aeB] |= 1ULL << aeA;
    } else {
        rows[aeA] &= ~(1ULL << aeB);
        rows[aeB] &= ~(1ULL << aeA);
    }
}
}   // namespace ns_bhkCollisionFilter_SetLayerCollision

// @f4 0x141d8b6a0  bshavok/bhkCollisionFilter.cpp:840
namespace ns_bhkCollisionFilter_SetMultiLayerCollision {
struct bhkCollisionFilter
{
    uint8_t unknown000[0x1a0];
    uint64_t bits[0x2f];
    void SetMultiLayerCollision(int index, uint64_t value);
};

void bhkCollisionFilter::SetMultiLayerCollision(int aeA, uint64_t auiLayerBits)
{
    uint64_t mask = 1;
    uint64_t slot = mask << aeA;
    this->bits[aeA] = auiLayerBits;
    uint64_t* bits = &this->bits[0];
    uint64_t count = 0x2f;
    do
    {
        if ((auiLayerBits & mask) != 0)
            *bits |= slot;
        else
            *bits &= ~slot;
        mask += mask;
        ++bits;
        --count;
    } while (count != 0);
}
}   // namespace ns_bhkCollisionFilter_SetMultiLayerCollision

// @f4 0x141d8b6f0  bshavok/bhkCollisionFilter.cpp:1085
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBSCustomCollisionFilter_filterBodyPairs {
#define HK_DISABLE_MATH_CONSTRUCTORS


namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
}


class CFilter
{
public:
    __forceinline CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }

    unsigned int uiFilter;
};

static __forceinline CFilter SelectFilter(CFilter aFilterA, CFilter aFilterB)
{
    return (aFilterA.uiFilter == 0xffffffff) ? aFilterB : aFilterA;
}


struct ReadGuard
{
    __forceinline ReadGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        ReadGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[bodyId.value()];
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;

    char m_pad8[0x18 - 0x8];
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;

    __forceinline bool IsCollisionEnabled(unsigned int auiFilterA, unsigned int auiFilterB) const
    {
        CFilter filter = SelectFilter(auiFilterA, auiFilterB);
        if (IgnoreNoCollisionFlag || !filter.GetNoCollision())
        {
            unsigned int uiGroup = filter.GetGroup();
            if (!uiGroup)
                return true;
            if ((CustomFilter.GetGroup() ^ uiGroup) != 0)
                return (CollideAgainstLayers & (1ui64 << filter.GetLayer())) ? true : false;
        }
        return false;
    }

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 0x141d8b6f0
int hknpBSCustomCollisionFilter::filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const
{
    hknpBodyIdPair* pOut = pairs;
    hknpBodyIdPair* pIn = pairs;
    for (int i = 0; i < numPairs; ++i, ++pIn)
    {
        const hknpBody& bodyA = world.getBody(pIn->m_bodyA);
        const hknpBody& bodyB = world.getBody(pIn->m_bodyB);
        if (IsCollisionEnabled(bodyA.m_collisionFilterInfo, bodyB.m_collisionFilterInfo))
        {
            *pOut = *pIn;
            ++pOut;
        }
    }
    return (int)(pOut - pairs);
}
}   // namespace ns_hknpBSCustomCollisionFilter_filterBodyPairs
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d8b840  bshavok/bhkCollisionFilter.cpp:1111
// Constant affirmative answer for the interior-cell world location query.
bool hknpBSCustomCollisionFilter_isCollisionEnabled_uchar()
{
    return true;
}

// @f4 0x141d8b850  bshavok/bhkCollisionFilter.cpp:1119
// Constant affirmative answer for the interior-cell world location query.
bool hknpBSCustomCollisionFilter_isCollisionEnabled_hknpBodyId()
{
    return true;
}

// @f4 0x141d8b860  bshavok/bhkCollisionFilter.cpp:1127
namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_hknpQueryFilterData {
namespace hknpCollisionQueryType {
enum Enum : int;
}


class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput : hknpQueryFilterData {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;

    hkUint8 m_type;
};

class CFilter {
public:
    CFilter(hkUint32 bits) : m_filterInfo(bits) {}

    bool isInvalid() const { return m_filterInfo == 0xffffffffu; }
    bool collisionDisabled() const { return ((m_filterInfo >> 14) & 1) != 0; }
    hkUint32 systemGroupBits() const { return m_filterInfo & 0xffff0000u; }
    hkUint32 layer() const { return m_filterInfo & 0x7f; }

private:
    hkUint32 m_filterInfo;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;

private:
    bool IsCollisionEnabled(CFilter a, CFilter b) const;
    hkUint64 m_layerMask;
    CFilter m_filter;
    bool m_includeDisabled;
};

inline bool hknpBSCustomCollisionFilter::IsCollisionEnabled(CFilter a, CFilter b) const {
    const CFilter target = a.isInvalid() ? b : a;
    if (!m_includeDisabled && target.collisionDisabled())
        return false;
    const hkUint32 group = target.systemGroupBits();
    if (!group)
        return true;
    return (m_filter.systemGroupBits() ^ group)
               ? (m_layerMask & (hkUint64(1) << target.layer())) != 0
               : false;
}

// src: PC_PDB_2019 0x141d8b860
bool hknpBSCustomCollisionFilter::isCollisionEnabled(
    hknpCollisionQueryType::Enum, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const {
    return IsCollisionEnabled(queryFilterData.m_collisionFilterInfo, body.m_collisionFilterInfo);
}
}   // namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_hknpQueryFilterData

// @f4 0x141d8b8d0  bshavok/bhkCollisionFilter.cpp:1135
namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_bool {

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
}


class CFilter
{
public:
    __forceinline CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    __forceinline bool GetNoCollision() const { return ((uiFilter >> 14) & 1) != 0; }
    __forceinline unsigned int GetGroup() const { return uiFilter & 0xffff0000; }
    __forceinline unsigned int GetLayer() const { return uiFilter & 0x7f; }

    unsigned int uiFilter;
};

static __forceinline CFilter SelectFilter(CFilter aFilterA, CFilter aFilterB)
{
    return (aFilterA.uiFilter == 0xffffffff) ? aFilterB : aFilterA;
}


class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
        const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const = 0;

    char m_pad8[0x18 - 0x8];
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
        const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const;

    unsigned __int64 CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
};

// src: PC_PDB_2019 0x141d8b8d0
bool hknpBSCustomCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum aType, bool abTargetShapeIsB,
    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const
{
    CFilter filter = SelectFilter(shapeInputA.m_filterData.m_collisionFilterInfo,
        shapeInputB.m_filterData.m_collisionFilterInfo);
    if (IgnoreNoCollisionFlag || !filter.GetNoCollision())
    {
        unsigned int uiGroup = filter.GetGroup();
        if (!uiGroup)
            return true;
        if ((CustomFilter.GetGroup() ^ uiGroup) != 0)
            return (CollideAgainstLayers & (1ui64 << filter.GetLayer())) ? true : false;
    }
    return false;
}
}   // namespace ns_hknpBSCustomCollisionFilter_isCollisionEnabled_bool

// @f4 0x141d8b950  bshavok/bhkCollisionFilter.cpp:1057
namespace ns_hknpBSCustomCollisionFilter_IsCollisionEnabled {
namespace hknpCollisionQueryType {
enum Enum : int;
}


class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput : hknpQueryFilterData {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;

    hkUint8 m_type;
};

class CFilter {
public:
    CFilter(hkUint32 bits) : m_filterInfo(bits) {}

    bool isInvalid() const { return m_filterInfo == 0xffffffffu; }
    bool collisionDisabled() const { return ((m_filterInfo >> 14) & 1) != 0; }
    hkUint32 systemGroupBits() const { return m_filterInfo & 0xffff0000u; }
    hkUint32 layer() const { return m_filterInfo & 0x7f; }

private:
    hkUint32 m_filterInfo;
};

class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
public:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;

private:
    bool IsCollisionEnabled(CFilter a, CFilter b) const;
    hkUint64 m_layerMask;
    CFilter m_filter;
    bool m_includeDisabled;
};

// src: PC_PDB_2019 0x141d8b950
bool hknpBSCustomCollisionFilter::IsCollisionEnabled(CFilter aInfoA, CFilter aInfoB) const {
    const CFilter target = aInfoA.isInvalid() ? aInfoB : aInfoA;
    if (!m_includeDisabled && target.collisionDisabled())
        return false;
    const hkUint32 group = target.systemGroupBits();
    if (!group)
        return true;
    return (m_filter.systemGroupBits() ^ group)
               ? (m_layerMask & (hkUint64(1) << target.layer())) != 0
               : false;
}
}   // namespace ns_hknpBSCustomCollisionFilter_IsCollisionEnabled

// @f4 0x141d8b9c0  bscore/bstsingleton.h:173
namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_ctor {
struct Head {
    char bytes[0x18];
};

struct Interface {
    void* vtable;
};

struct Instance : public Head, public Interface {
};

extern Instance* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface* BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_ctor(Interface* object)
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = static_cast<Instance*>(object);
    return object;
}
}   // namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_ctor

// @f4 0x141d8b9f0  bscore/bstsingleton.h:85
namespace ns_BSTSingletonSDMBase_ctor_bhkCollisionFilter {
// The live instance pointer this registrar updates.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

// Registers the instance behind the given subobject and returns it.
// src: reasoned name
void* BSTSingletonSDMBase_ctor_bhkCollisionFilter(void* object)
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = object != NULL ? (void*)((char*)object - 0x18) : NULL;
    return object;
}
}   // namespace ns_BSTSingletonSDMBase_ctor_bhkCollisionFilter

// @f4 0x141d8ba20  bscore/bstsingleton.h:209
// Returns its argument unchanged.
void* BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_ctor(void* object)
{
    return object;
}

// @f4 0x141d8ba30  bscore/bstsingleton.h:179
namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

void BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_dtor()
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = 0;
}
}   // namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_dtor

// @f4 0x141d8ba40  bscore/bstsingleton.h:92
extern void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

void BSTSingletonSDMBase_dtor_bhkCollisionFilter()
{
    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = 0;
}

// @f4 0x141d8ba50  bscore/bstsingleton.h:210
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_dtor()
{
}

// @f4 0x141d8ba60
namespace ns_bhkCollisionFilter_dtor {
uint64_t BSFixedString_dtor(uint64_t);

extern unsigned char hkBaseObject_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

uint64_t bhkCollisionFilter_dtor(uint64_t self)
{
    uint64_t loopValue9_1 = self + 0x7b0;
    uint32_t loopValue9_2 = 0x1f;
    for (;;) {
        loopValue9_1 = (loopValue9_1 - 8);
        BSFixedString_dtor(loopValue9_1);
        loopValue9_2 = (loopValue9_2 - 1);
        if (static_cast<int32_t>(loopValue9_2) >= 0) {
            continue;
        } else {
            loopValue9_1 = self + 0x5b0;
            loopValue9_2 = 0x3f;
            uint64_t loopValue17_1 = loopValue9_1;
            uint32_t loopValue17_2 = loopValue9_2;
            for (;;) {
                loopValue17_1 = (loopValue17_1 - 8);
                BSFixedString_dtor(loopValue17_1);
                loopValue17_2 = (loopValue17_2 - 1);
                if (static_cast<int32_t>(loopValue17_2) >= 0) {
                    continue;
                } else {
                    BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = 0;
                    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
                    return reinterpret_cast<uintptr_t>(hkBaseObject_vftable);
                }
            }
        }
    }
}
}   // namespace ns_bhkCollisionFilter_dtor

// @f4 0x141d8bae0
namespace ns_bhkCollisionFilter_scalar_deleting_dtor {
void bhkCollisionFilter_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI bhkCollisionFilter; REASONED destroys the object and conditionally releases its storage.
void* DeletebhkCollisionFilter(void* object, uint32_t flags) {
    bhkCollisionFilter_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 1968 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_bhkCollisionFilter_scalar_deleting_dtor
