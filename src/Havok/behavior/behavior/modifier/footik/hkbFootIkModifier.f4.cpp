// Functions of Havok/behavior/behavior/modifier/footik/hkbFootIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include "hkbGeneratorOutput.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbAnimationBindingSet.h"

// @f4 0x141ed8a80  Havok/behavior/behavior/modifier/footik/hkbFootIkModifier.cpp:56
class hkbNode : public hkReferencedObject {
protected:
  hkbNode(const hkbNode &);
  char nodeState[64];
};
class hkbModifier : public hkbNode {
public:
  hkBool m_enable;
  char m_padModifier[7];
  virtual ~hkbModifier();
  hkbModifier(const hkbModifier &mod) : hkbNode(mod), m_enable(mod.m_enable) {}
};
struct hkbFootIkGains {
  float m_onOffGain;
  float m_groundAscendingGain;
  float m_groundDescendingGain;
  float m_footPlantedGain;
  float m_footRaisedGain;
  float m_footLockingGain;
  float m_worldFromModelFeedbackGain;
  float m_errorUpDownBias;
  float m_alignWorldFromModelGain;
  float m_hipOrientationGain;
  float m_maxKneeAngleDifference;
  float m_ankleOrientationGain;
  hkbFootIkGains()
      : m_onOffGain(0.2f), m_groundAscendingGain(1.0f),
        m_groundDescendingGain(1.0f), m_footPlantedGain(1.0f),
        m_footRaisedGain(1.0f), m_footLockingGain(1.0f),
        m_worldFromModelFeedbackGain(0.0f), m_errorUpDownBias(1.0f),
        m_alignWorldFromModelGain(0.0f), m_hipOrientationGain(0.0f),
        m_maxKneeAngleDifference(0.0f), m_ankleOrientationGain(0.5f) {}
};
class hkbFootIkModifier : public hkbModifier {
public:
  struct Leg {
    hkQsTransformf m_originalAnkleTransformMS;
    hkVector4f m_kneeAxisLS, m_footEndLS;
    struct Event {
      int m_id;
      hkRefPtr<hkReferencedObject> m_payload;
    } m_ungroundedEvent;
    float m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS,
        m_maxAnkleHeightMS, m_minAnkleHeightMS, m_maxKneeAngleDegrees,
        m_minKneeAngleDegrees, m_verticalError;
    short m_hipIndex, m_kneeIndex, m_ankleIndex;
    hkBool m_hitSomething, m_isPlantedMS, m_isOriginalAnkleTransformMSSet;
    Leg(const Leg &);
    Leg &operator=(const Leg &);
  };
  struct InternalLegData {};
  hkbFootIkGains m_gains;
  hkArray<Leg> m_legs;
  float m_raycastDistanceUp;
  float m_raycastDistanceDown;
  float m_originalGroundHeightMS;
  float m_errorOut;
  float m_verticalOffset;
  unsigned int m_collisionFilterInfo;
  float m_forwardAlignFraction;
  float m_sidewaysAlignFraction;
  float m_sidewaysSampleWidth;
  hkBool m_useTrackData;
  hkBool m_lockFeetWhenPlanted;
  hkBool m_useCharacterUpVector;
  hkBool m_keepSourceFootEndAboveGround;
  hkInt8 m_alignMode;
  hkArray<InternalLegData> m_internalLegData;
  float m_prevIsFootIkEnabled;
  hkBool m_isSetUp, m_isGroundPositionValid;
  virtual ~hkbFootIkModifier();

protected:
  hkbFootIkModifier(const hkbFootIkModifier &mod);
};
extern void hkString_memCpy(void *, const void *, int);

// src: PC_PDB_2019 0x141ed8a80
hkbFootIkModifier::hkbFootIkModifier(const hkbFootIkModifier &mod)
    : hkbModifier(mod), m_prevIsFootIkEnabled(0), m_isSetUp(false) {
  m_gains = mod.m_gains;
  m_legs = mod.m_legs;
  hkString_memCpy(&m_raycastDistanceUp, &mod.m_raycastDistanceUp, 41);
}

// @f4 0x141ed8d40  Havok/behavior/behavior/modifier/footik/hkbFootIkModifier.cpp:1084
namespace ns_hkbFootIkModifier_dtor {
// src: PC_PDB_2019 0x141ed8d40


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

class hkbNode : public hkReferencedObject {
public:
    virtual ~hkbNode();
    uint8_t unk10[0x78];
};

struct FootIkElem90 {
    uint8_t unk00[0x58];
    hkRefPtr<hkReferencedObject> m_unk58;
    uint8_t unk60[0x30];
};

struct FootIkElem20 {
    uint8_t unk00[0x10];
    hkBaseObject* m_unk10;
    uint8_t unk18[0x08];
};

class hkbFootIkModifier : public hkbNode {
public:
    virtual ~hkbFootIkModifier();
    hkObjArray<FootIkElem90> m_unk88;    // +0x88
    uint8_t unk98[0x30];                 // +0x98
    hkPodArray<FootIkElem20> m_unkC8;    // +0xc8
};

hkbFootIkModifier::~hkbFootIkModifier() {
    for (int32_t i = 0; i < m_unkC8.m_size; ++i) {
        delete m_unkC8.m_data[i].m_unk10;
    }
}
}   // namespace ns_hkbFootIkModifier_dtor

// @f4 0x141eda1d0  Havok/behavior/behavior/modifier/footik/hkbFootIkModifier.cpp:122
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
#pragma push_macro("s_memoryRouter")
namespace ns_hkbFootIkModifier_setup {
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne
#define s_memoryRouter hkMemoryRouter_s_memoryRouter
#undef hkSse_sinCoeff0
#undef hkSse_sinCoeff1
#undef hkSse_sinCoeff2
#undef hkSse_cosCoeff0
#undef hkSse_cosCoeff1
#undef hkSse_cosCoeff2
#undef hkSse_signMask
#undef hkSse_fourOverPi
#undef hkSse_DP1
#undef hkSse_DP2
#undef hkSse_DP3
#undef hkSse_floatOne
#undef hkSse_floatHalf
#undef hkSse_intOne
#undef s_memoryRouter

class hkbCharacter;
class hkbBehaviorGraph;
class hkbWorld;
class hkbCharacterStringData;
class hkbHandIkDriverInfo;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbNode;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbNodeInternalStateInfo;
class hkbEventPayload;
enum hkbNodeType : int;
// src: PC_PDB_2019 hkbBindable
class hkbBindable : public hkReferencedObject
{
  public:
    virtual ~hkbBindable();
    hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};
// src: PC_PDB_2019 hkbNode
class hkbNode : public hkbBindable
{
  public:
    enum CloneState : int;
    virtual ~hkbNode();
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    class hkbNodeInfo *m_nodeInfo;
};
// src: PC_PDB_2019 hkbModifier
class hkbModifier : public hkbNode
{
  public:
    virtual ~hkbModifier();
    hkBool m_enable;
    hkBool m_padModifier[3];
};
// src: PC_PDB_2019 hkaSkeleton
class hkaSkeleton : public hkReferencedObject
{
  public:
    struct LocalFrameOnBone;
    struct Partition;
    virtual ~hkaSkeleton();
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<struct hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
// src: PC_PDB_2019 hkbShapeSetup
struct hkbShapeSetup
{
  public:
    enum Type : int;
    float m_capsuleHeight;
    float m_capsuleRadius;
    hkStringPtr m_fileName;
    hkEnum<Type, hkInt8> m_type;
};
// src: PC_PDB_2019 hkbRigidBodySetup
struct hkbRigidBodySetup
{
  public:
    enum Type : int;
    unsigned int m_collisionFilterInfo;
    hkEnum<Type, hkInt8> m_type;
    hkbShapeSetup m_shapeSetup;
};
// src: PC_PDB_2019 hkbCharacterControllerSetup
struct hkbCharacterControllerSetup
{
  public:
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};
// src: PC_PDB_2019 hkbCharacterData
class hkbCharacterData : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterData();
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<struct hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<class hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<class hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<class hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<class hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<short> m_boneAttachmentBoneIndices;
    hkArray<hkMatrix4f> m_boneAttachmentTransforms;
    float m_scale;
    short m_numHands;
    short m_numFloatSlots;
};
// src: PC_PDB_2019 hkbCharacterSetup
class hkbCharacterSetup : public hkReferencedObject
{
  public:
    virtual ~hkbCharacterSetup();
    hkArray<hkRefPtr<const class hkaSkeletonMapper>> m_retargetingSkeletonMappers;
    hkRefPtr<const class hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<class hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<class hkbSymbolIdMap> m_characterPropertyIdMap;
    class hkCriticalSection *m_criticalSection;
};
// src: PC_PDB_2019 hkbCharacter
class hkbCharacter : public hkReferencedObject
{
  public:
    virtual ~hkbCharacter();
    hkArray<hkbCharacter *, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput *m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface *m_spatialQueryInterface;
    hkbWorld *m_world;
    hkArray<hkaBoneAttachment *, hkContainerHeapAllocator> m_boneAttachments;
    hkbEventQueue *m_eventQueue;
    void *m_characterLuaState;
    hkbProjectAssetManager *m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};
// src: PC_PDB_2019 hkbContext
class hkbContext
{
  public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    hkbBehaviorGraph *m_behavior;
    const hkPointerMap<const hkbNode *, int> *m_nodeToIndexMap;
    hkbEventQueue *m_eventQueue;
    hkbSharedEventQueue *m_sharedEventQueue;
    hkbGeneratorOutputListener *m_generatorOutputListener;
    hkbSyncVariableSetup *m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<short, const hkbNodeInternalStateInfo *> *m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager *m_attachmentManager;
    ~hkbContext();
    const hkVector4f &getWorldUpWS() const;
};
// src: PC_PDB_2019 hkaFootPlacementIkSolver
class hkaFootPlacementIkSolver : public hkReferencedObject
{
  public:
    // src: PC_PDB_2019 hkaFootPlacementIkSolver::Setup
    struct Setup
    {
        const hkaSkeleton *m_skeleton;
        short m_hipIndex, m_kneeIndex, m_ankleIndex;
        hkVector4f m_kneeAxisLS, m_footEndLS, m_worldUpDirectionWS, m_modelUpDirectionMS;
        float m_originalGroundHeightMS, m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS, m_minAnkleHeightMS, m_cosineMaxKneeAngle, m_cosineMinKneeAngle;
        float m_raycastDistanceUp, m_raycastDistanceDown;
        bool m_useFootLocking;
        Setup();
    };
    virtual ~hkaFootPlacementIkSolver();
    hkaFootPlacementIkSolver(const Setup &);
    Setup m_setup;
    float m_currentWeight, m_previousGroundHeightWS;
    hkVector4f m_previousGroundNormalWS;
    float m_previousVerticalDisplacement;
    hkBool m_isFootLocked;
    hkVector4f m_lockedFootPositionInWS;
    float m_footLockUnlockFactor;
    hkBool m_firstTime;
    hkVector4f m_footUnlockingOffset;
};
// src: PC_PDB_2019 hkbFootIkGains
struct hkbFootIkGains
{
    float m_onOffGain, m_groundAscendingGain, m_groundDescendingGain, m_footPlantedGain;
    float m_footRaisedGain, m_footLockingGain, m_worldFromModelFeedbackGain, m_errorUpDownBias;
    float m_alignWorldFromModelGain, m_hipOrientationGain, m_maxKneeAngleDifference, m_ankleOrientationGain;
};
// src: PC_PDB_2019 hkbFootIkModifier
class hkbFootIkModifier : public hkbModifier
{
  public:
    enum AlignMode : int;
    // src: PC_PDB_2019 hkbFootIkModifier::Leg
    struct Leg
    {
        hkQsTransformf m_originalAnkleTransformMS;
        hkVector4f m_kneeAxisLS, m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS, m_maxAnkleHeightMS, m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees, m_minKneeAngleDegrees, m_verticalError;
        short m_hipIndex, m_kneeIndex, m_ankleIndex;
        hkBool m_hitSomething, m_isPlantedMS, m_isOriginalAnkleTransformMSSet;
    };
    // src: PC_PDB_2019 hkbFootIkModifier::InternalLegData
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        hkaFootPlacementIkSolver *m_footIkSolver;
    };
    virtual ~hkbFootIkModifier();
    hkbFootIkGains m_gains;
    hkArray<Leg> m_legs;
    float m_raycastDistanceUp, m_raycastDistanceDown, m_originalGroundHeightMS, m_errorOut, m_verticalOffset;
    unsigned int m_collisionFilterInfo;
    float m_forwardAlignFraction, m_sidewaysAlignFraction, m_sidewaysSampleWidth;
    hkBool m_useTrackData, m_lockFeetWhenPlanted, m_useCharacterUpVector, m_keepSourceFootEndAboveGround;
    hkEnum<AlignMode, hkInt8> m_alignMode;
    hkArray<InternalLegData> m_internalLegData;
    float m_prevIsFootIkEnabled;
    hkBool m_isSetUp, m_isGroundPositionValid;

  private:
    void setup(const hkbContext &, const hkaSkeleton &);
};
static_assert(sizeof(hkbModifier) == 88, "modifier base layout");
static_assert(sizeof(hkbFootIkModifier) == 224, "foot modifier layout");
static_assert(sizeof(hkbFootIkModifier::Leg) == 144, "leg layout");
static_assert(sizeof(hkbFootIkModifier::InternalLegData) == 32, "internal leg layout");
static_assert(sizeof(hkaFootPlacementIkSolver::Setup) == 128, "solver setup layout");
static_assert(sizeof(hkaFootPlacementIkSolver) == 240, "solver layout");
static_assert(sizeof(hkbFootIkGains) == 48, "gains layout");
static_assert(sizeof(hkbEventProperty) == 16, "event property layout");
static_assert(sizeof(hkbContext) == 96, "context layout");
static_assert(sizeof(hkaSkeleton) == 136, "skeleton layout");
// src: PC_PDB_2019 0x141eda1d0
void hkbFootIkModifier::setup(const hkbContext &context, const hkaSkeleton &skeleton)
{
    hkaFootPlacementIkSolver::Setup setupData;
    for (int i = 0; i < m_legs.getSize(); ++i)
    {
        setupData.m_hipIndex = m_legs[i].m_hipIndex;
        setupData.m_kneeIndex = m_legs[i].m_kneeIndex;
        setupData.m_ankleIndex = m_legs[i].m_ankleIndex;
        if (setupData.m_hipIndex >= 0 && setupData.m_kneeIndex >= 0 && setupData.m_ankleIndex >= 0)
        {
            setupData.m_skeleton = &skeleton;
            setupData.m_kneeAxisLS = m_legs[i].m_kneeAxisLS;
            setupData.m_footEndLS = m_legs[i].m_footEndLS;
            setupData.m_worldUpDirectionWS = context.getWorldUpWS();
            setupData.m_modelUpDirectionMS = context.m_character->m_setup->m_data->m_modelUpMS;
            setupData.m_originalGroundHeightMS = m_originalGroundHeightMS;
            setupData.m_minAnkleHeightMS = m_legs[i].m_minAnkleHeightMS;
            setupData.m_maxAnkleHeightMS = m_legs[i].m_maxAnkleHeightMS;
            setupData.m_footPlantedAnkleHeightMS = m_legs[i].m_footPlantedAnkleHeightMS;
            setupData.m_footRaisedAnkleHeightMS = m_legs[i].m_footRaisedAnkleHeightMS;
            const float radiansPerDegree = 3.14159265358979323846f / 180.0f;
            setupData.m_cosineMaxKneeAngle = hkMath::cos(m_legs[i].m_maxKneeAngleDegrees * radiansPerDegree);
            setupData.m_cosineMinKneeAngle = hkMath::cos(m_legs[i].m_minKneeAngleDegrees * radiansPerDegree);
            setupData.m_raycastDistanceUp = m_raycastDistanceUp;
            setupData.m_raycastDistanceDown = m_raycastDistanceDown;
            setupData.m_useFootLocking = m_lockFeetWhenPlanted;
            m_internalLegData[i].m_footIkSolver = new hkaFootPlacementIkSolver(setupData);
            m_internalLegData[i].m_groundPosition.setZero();
        }
    }
    m_isSetUp = true;
}
}   // namespace ns_hkbFootIkModifier_setup
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")
#pragma pop_macro("s_memoryRouter")

// @f4 0x141edcde0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkbFootIkModifier_Leg_hkContainerHeapAllocator_operator_assign {
class hkMemoryAllocator;


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void GetClassType();
    virtual void GetContentStatistics();
    virtual void DeleteThis();
    union { volatile long referenceWord; struct { unsigned short count, allocationSize; }; };
    void RemoveReference() {
        if (!allocationSize) return;
        long before, after;
        do {
            before = referenceWord;
            after = (before & ~0xffff) | ((before - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&referenceWord, after, before) != before);
        if (!(unsigned short)after) DeleteThis();
    }
};
class hkbFootIkModifier {
public:
    struct Leg {
        float kneeAxis[4], footEnd[4], ankleRotation[4];
        float heightsAndAngles[8];
        unsigned short boneIndices[4];
        hkReferencedObject* eventPayload;
        float runtimeData[12];
        Leg(const Leg&);
        Leg& operator=(const Leg&);
        ~Leg() { if (eventPayload) eventPayload->RemoveReference(); eventPayload = 0; }
    };
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

namespace hkArrayUtilHelpers
{
template <typename T>
inline void copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
}

template <typename T>
inline void constructWithArray(T* t, int n, const T* tcopy)
{
    for (int i = 0; i < n; ++i)
    {
        new (t + i) T(tcopy[i]);
    }
}
}

typedef hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator> LegArray;

// src: PC_PDB_2019 0x141edcde0
template <>
LegArray& LegArray::operator=(const LegArray& a)
{
    const int newSize = a.getSize();
    const int copiedSize = (newSize > m_size) ? m_size : newSize;

    const int oldSize = m_size;
    _reserve(hkContainerHeapAllocator::get(), newSize);
    hkbFootIkModifier::Leg* removed = m_data + newSize;
    for (int i = oldSize - newSize - 1; i >= 0; --i)
        removed[i].~Leg();

    hkArrayUtilHelpers::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilHelpers::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArray_hkbFootIkModifier_Leg_hkContainerHeapAllocator_operator_assign

// @f4 0x141edd700  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbFootIkModifier_Leg_copyFromArray {






namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

class hkbFootIkModifier {
public:
    struct Leg {
        uint8_t unk00[0x58];
        hkRefPtr<hkReferencedObject> m_ungroundedEventPayload;
        uint8_t unk60[0x30];
        Leg(const Leg& other);
        Leg& operator=(const Leg& other);
    };
};

// src: PC_PDB_2019 0x141edd700
template <>
hkArrayBase<hkbFootIkModifier::Leg>&
hkArrayBase<hkbFootIkModifier::Leg>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbFootIkModifier::Leg>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbFootIkModifier::Leg));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbFootIkModifier_Leg_copyFromArray
