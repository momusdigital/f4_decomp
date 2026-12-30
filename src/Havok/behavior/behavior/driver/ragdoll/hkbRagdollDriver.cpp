// Functions of Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <Windows.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/DispatchObject.h"
#include "shared/hkFixedArray.h"
#include "shared/hkObj.h"
#include "hkbContext.h"
#include "types/hkbRagdollInterface.h"
#include "types/hkbRagdollController.h"
#include "types/hkaSkeletonUtils.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkaMirroredSkeleton.h"
#include "shared/hkaRaycastInterface.h"
#include "types/hkbAnimationBindingSet.h"
#include "types/hkbAnimationBindingWithTriggers.h"
#include "types/hkbAssetLoader.h"
#include "types/hkbAttachmentManager.h"
#include "types/hkbBehaviorGraphData.h"
#include "types/hkbCharacterController.h"
#include "types/hkbDockingTarget.h"
#include "shared/hkbEvent.h"
#include "shared/hkbEventBase.h"
#include "types/hkbEventPayload.h"
#include "types/hkbEventQueue.h"
#include "types/hkbWorldFromModelModeData.h"

// @f4 0x1416fd900  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:168
namespace ns_hkbRagdollDriver_ctor {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hkbRagdollDriver@@QEAA@PEAVhkbCharacter@@_N@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Driver/Ragdoll/hkbRagdollDriver.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkQueue;
template<class T0, class T1> class hkStorageStringMap;
template<class T0, class T1> class hkStringMap;
class hkBitField;
class hkCriticalSection;
class hkaBoneAttachment;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAssetBundle;
class hkbBehaviorGraph;
class hkbBindable;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbDockingDriver;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollController;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSceneModifier;
class hkbScriptAssetLoader;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbTransitionEffect;
class hkbUnloadedAnimationListener;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkbWorld;
struct hkbWorldEnums;
struct hkbWorldFromModelModeData;
class hkbWorldListener;
enum hkbNodeType {};
struct hkbWorldFromModelModeData
{
	enum WorldFromModelMode {};
	short m_poseMatchingBone0;
	short m_poseMatchingBone1;
	short m_poseMatchingBone2;
	hkEnum<hkbWorldFromModelModeData::WorldFromModelMode,signed char> m_mode;
};
class hkbRagdollDriver : public hkReferencedObject
{
public:
	hkbRagdollDriver(hkbCharacter * owner, bool autoAddRemoveRagdoll);
	float m_ragdollBlendOutTime;
	hkbWorldFromModelModeData m_worldFromModelModeData;
	hkBool m_autoAddRemoveRagdollToWorld;
	hkBool m_useAsynchronousStepping;
	hkBool m_wroteTransformToCharacter;
	hkQsTransformf m_lastWorldFromModel;
	hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
	hkPointerMap<hkReferencedObject *,unsigned int,hkContainerHeapAllocator> m_attachedRigidBodyToIndexMap;
	hkbCharacter* m_character;
	hkbRagdollInterface* m_ragdollInterface;
	hkQsTransformf* m_ragdollPoseWS;
	hkbRagdollController* m_ragdollPoweredController;
	hkbRagdollController* m_ragdollRigidBodyController;
	hkQsTransformf* m_ragdollPoseHiResLocal;
	hkQsTransformf* m_lastPoseLocal;
	int m_lastNumPoseLocal;
	float m_lastFrameRigidBodyOnFraction;
	float m_lastFramePoweredOnFraction;
	float m_timeRigidBodyControllerActive;
	float m_ragdollBlendOutTimeElapsed;
	hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
	hkBool m_firstGenerateAfterRigidBodyControllerActive;
	hkBool m_firstGenerateAfterPoweredControllerActive;
	hkBool m_isEnabled;
	hkBool m_isPoweredControllerEnabled;
	hkBool m_isRigidBodyControllerEnabled;
	hkBool m_ragdollPoseWasUsed;
	hkBool m_allBonesKeyframed;
	hkBool m_lastDriveHadPoweredRagdoll;
};
class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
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
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;
};
class hkbRagdollInterface : public hkReferencedObject
{
public:
};
class hkbRagdollController : public hkReferencedObject
{
public:
};
hkbRagdollDriver::hkbRagdollDriver(hkbCharacter * owner, bool autoAddRemoveRagdoll) throw()
    : hkReferencedObject(),
      m_ragdollBlendOutTime(0.0f),
      m_autoAddRemoveRagdollToWorld(autoAddRemoveRagdoll),
      m_useAsynchronousStepping(false),
      m_wroteTransformToCharacter(false),
      m_lastWorldFromModel(hkQsTransformf::IDENTITY),
      m_attachedRigidBodyToIndexMap(),
      m_character(owner),
      m_ragdollInterface(0),
      m_ragdollPoseWS(0),
      m_ragdollPoweredController(0),
      m_ragdollRigidBodyController(0),
      m_ragdollPoseHiResLocal(0),
      m_lastPoseLocal(0),
      m_lastNumPoseLocal(0),
      m_lastFrameRigidBodyOnFraction(0.0f),
      m_lastFramePoweredOnFraction(0.0f),
      m_timeRigidBodyControllerActive(0.0f),
      m_firstGenerateAfterRagdollIsAddedToWorld(true),
      m_firstGenerateAfterRigidBodyControllerActive(false),
      m_firstGenerateAfterPoweredControllerActive(false),
      m_isEnabled(true),
      m_isPoweredControllerEnabled(false),
      m_isRigidBodyControllerEnabled(false),
      m_ragdollPoseWasUsed(false),
      m_allBonesKeyframed(false),
      m_lastDriveHadPoweredRagdoll(false)
{
    m_ragdollBlendOutTimeElapsed = m_ragdollBlendOutTime;
    m_worldFromModelModeData.m_poseMatchingBone0 = -1;
    m_worldFromModelModeData.m_poseMatchingBone1 = -1;
    m_worldFromModelModeData.m_poseMatchingBone2 = -1;
    m_worldFromModelModeData.m_mode = (hkbWorldFromModelModeData::WorldFromModelMode)0;
    m_worldFromModelModeDataInternal = m_worldFromModelModeData;
}
}   // namespace ns_hkbRagdollDriver_ctor

// @f4 0x1416fd9c0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:183
namespace ns_hkbRagdollDriver_dtor {
struct hkbRagdollDriver;
struct Result1;
class hkMemoryAllocator;
struct Result3;

struct Member58_Object
{
	char data[0x38];
};

struct hkbRagdollDriver
{
	void** pVtable;
	char pad08[0x50];
	Member58_Object k58;
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned int ua0;
};

struct Result1
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(unsigned __int64, unsigned int);
};

struct Result3
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];
extern void* hkbRagdollDriver_vftable[];
extern void* hkBaseObject_vftable[];
void hkbRagdollDriver_setRagdollInterface(hkbRagdollDriver*, unsigned int);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkMemoryRouter_easyFree(unsigned __int64, unsigned __int64);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);
void hkMapBase_dtor_uint64(void*);

void hkbRagdollDriver_dtor(hkbRagdollDriver* apThis)
{
	apThis->pVtable = hkbRagdollDriver_vftable;
	hkbRagdollDriver_setRagdollInterface(apThis, 0);
	unsigned __int64 u982 = apThis->u98;
	if (u982)
	{
	unsigned int ua02 = apThis->ua0;
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->blockFree(u982, (ua02 * 3) << 4);
	apThis->u98 = 0;
	}
	unsigned __int64 u902 = apThis->u90;
	if (u902)
	{
	Result3* r3 = (Result3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_easyFree(r3->u58, u902);
	apThis->u90 = 0;
	}
	hkMapBase_clearAndDeallocate_uint64(&apThis->k58, hkContainerHeapAllocator_s_alloc);
	hkMapBase_dtor_uint64(&apThis->k58);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_hkbRagdollDriver_dtor

// @f4 0x1416fda90  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:202
namespace ns_hkbRagdollDriver_setRagdollInterface {
class hkbRagdollController : public hkReferencedObject
{
};

struct hkbRagdollSkeleton
{
    char m_pad[0x30];
    unsigned short m_numBones;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const;
    virtual void clone();
    virtual void scaleBy();
    virtual void getRigidBodyOfBone();
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkbRagdollSkeleton* getSkeleton() const;
    virtual void setSkeleton();
    virtual void getPoseWorldSpace();
    virtual void setPoseWorldSpace();
    virtual void addToWorld();
    virtual void removeFromWorld();
    virtual void setRigidBodyDisabled();
    virtual void isRigidBodyDisabled();
    virtual void isAnyRigidBodyDisabled();
    virtual void isBoneDisabled();
    virtual void addRagdollToWorld();
    virtual void setNumBones(int numBones);
};

class hkbCharacter;
class hkbRagdollDriver : public hkReferencedObject
{
public:
    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);

protected:
    void discardRagdollPoseWS();

    float m_ragdollBlendOutTime;
    char m_worldFromModelModeData[8];
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    char m_worldFromModelModeDataInternal[8];
    char m_attachedRigidBodyToIndexMap[16];
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
    hkBool m_firstGenerateAfterRigidBodyControllerActive;
    hkBool m_firstGenerateAfterPoweredControllerActive;
};

extern void hkMapBase_clear_uint64(void* self);

// src: PC_PDB_2019 0x1416fda90
void hkbRagdollDriver::setRagdollInterface(hkbRagdollInterface* ragdollInterface)
{
    if (ragdollInterface)
    {
        ragdollInterface->addReference();
    }
    if (m_ragdollPoweredController)
    {
        m_ragdollPoweredController->removeReference();
        m_ragdollPoweredController = 0;
    }
    if (m_ragdollRigidBodyController)
    {
        m_ragdollRigidBodyController->removeReference();
        m_ragdollRigidBodyController = 0;
    }
    m_firstGenerateAfterRigidBodyControllerActive = true;
    m_firstGenerateAfterPoweredControllerActive = true;

    if (m_ragdollInterface)
    {
        if (m_autoAddRemoveRagdollToWorld && m_ragdollInterface->isInWorld())
        {
            m_ragdollInterface->removeFromWorld();
        }
        discardRagdollPoseWS();
        m_ragdollInterface->removeReference();
        m_ragdollInterface = 0;
    }

    if (ragdollInterface)
    {
        const bool changed = ragdollInterface != m_ragdollInterface;
        m_ragdollInterface = ragdollInterface;
        m_firstGenerateAfterRagdollIsAddedToWorld = true;
        if (changed)
        {
            hkMapBase_clear_uint64(m_attachedRigidBodyToIndexMap);
            const hkbRagdollSkeleton* skeleton = m_ragdollInterface->getSkeleton();
            m_ragdollInterface->setNumBones(skeleton->m_numBones);
        }
    }
}
}   // namespace ns_hkbRagdollDriver_setRagdollInterface

// @f4 0x1416fdc30  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:268
namespace ns_hkbRagdollDriver_setRagdollPoseFromHighResLocal {


struct hkbCharacterScaleData
{
    char m_pad[0x20];
    float m_scale;
};

struct hkbCharacterScaleHeader
{
    char m_pad[0x14];
    short m_dataOffset;
};

class hkbCharacter
{
public:
    char m_pad[0x30];
    hkbCharacterScaleHeader** m_header;
};


class hkaSampleAndCombineUtils
{
public:
    static void scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms);
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    void setRagdollPoseFromHighResLocal(const hkQsTransformf* highResPoseLocal, int numTransforms);
    static void scalePose(bool abToPhysics, int aiNumTransf, const hkQsTransformf* apUnscaledTransfAC, hkQsTransformf* apScaleTransfA, float afCharacterScale);

protected:
    void mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf* highResPoseLocal, const hkQsTransformf& worldFromModel, hkQsTransformf* lowResPoseWorld) const;

    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    char m_attachedRigidBodyToIndexMap[16];
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
};

extern void hkString_memCpy(void* dst, const void* src, int numBytes);
extern const float real_3f800000;

// src: PC_PDB_2019 0x1416fdc30
void hkbRagdollDriver::setRagdollPoseFromHighResLocal(const hkQsTransformf* highResPoseLocal, int numTransforms)
{
    if (m_ragdollInterface)
    {
        hkQsTransformf* scaledPose = hkAllocateStack<hkQsTransformf>(numTransforms);
        const hkbCharacterScaleHeader* header = *m_character->m_header;
        const hkbCharacterScaleData* data = reinterpret_cast<const hkbCharacterScaleData*>(reinterpret_cast<const char*>(header) + header->m_dataOffset);
        hkString_memCpy(scaledPose, highResPoseLocal, numTransforms * sizeof(hkQsTransformf));
        hkaSampleAndCombineUtils::scaleTranslations(data->m_scale, scaledPose, numTransforms);

        hkQsTransformf* lowResPoseWorld = hkAllocateStack<hkQsTransformf>(numTransforms);
        mapHighResPoseLocalToLowResPoseWorld(highResPoseLocal, m_lastWorldFromModel, lowResPoseWorld);

        hkQsTransformf* ragdollPose = hkAllocateStack<hkQsTransformf>(numTransforms);
        scalePose(true, numTransforms, lowResPoseWorld, ragdollPose, real_3f800000);

        m_ragdollInterface->setPoseWorldSpace(ragdollPose);

        hkDeallocateStack(ragdollPose, numTransforms);
        hkDeallocateStack(lowResPoseWorld, numTransforms);
        hkDeallocateStack(scaledPose, numTransforms);
    }
}
}   // namespace ns_hkbRagdollDriver_setRagdollPoseFromHighResLocal

// @f4 0x1416fde60  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:561
struct Obj {
    char m_pad_0x0[0x70];
    void* m_guard;
    char m_pad_0x78[0x40];
    int m_value;
};

void hkbRagdollDriver_preGenerate(Obj* self) { if (self->m_guard) self->m_value = 0; }

// @f4 0x1416ff3a0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1355
namespace ns_hkbRagdollDriver_postPhysics {
// src: PC_PDB_2019 0x1416ff3a0
// hkbRagdollDriver::postPhysics

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkbCharacter;


inline hkMemoryRouter& getMemoryRouter()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkaSkeletonUtils
{
public:
    static void blendPoses(unsigned int numBones, const hkQsTransformf* __restrict poseA, const hkQsTransformf* poseB, float weight, hkQsTransformf* poseOut);
};

class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_POSE = 2,
        TRACK_RIGID_BODY_RAGDOLL_CONTROLS = 13,
        TRACK_POWERED_RAGDOLL_CONTROLS = 15
    };

    struct TrackHeader
    {
        int16_t m_capacity;
        int16_t m_numData;
        int16_t m_dataOffset;
        int16_t m_elementSizeBytes;
        float m_onFraction;
        int8_t m_flags;
        int8_t m_type;
    };

    struct TrackMasterHeader
    {
        int32_t m_numBytes;
        int32_t m_numTracks;
        int8_t m_unused[8];
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    bool isValid(int track) const
    {
        return m_tracks->m_masterHeader.m_numTracks > track && !(m_tracks->m_trackHeaders[track].m_flags & 0x10);
    }

    int getNumPoseLocal() const
    {
        return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    }

    hkQsTransformf* accessPoseLocal() const
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }

    bool isActive(int track, float& onFraction) const
    {
        bool active = false;
        if (isValid(track))
        {
            onFraction = m_tracks->m_trackHeaders[track].m_onFraction;
            active = onFraction > 0.0f;
        }
        return active;
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

struct hkbWorldFromModelModeData
{
    int16_t m_poseMatchingBone0;
    int16_t m_poseMatchingBone1;
    int16_t m_poseMatchingBone2;
    int8_t m_mode;
};

class hkbRagdollDriver
{
public:
    virtual ~hkbRagdollDriver();

    void postPhysics(const hkbContext& context, float timeRemainder, hkbGeneratorOutput& inOut);

protected:
    void saveRagdollPoseHiResLocal(const hkbContext& context, hkbGeneratorOutput& inOut);
    void discardRagdollPoseWS();
    void updateRagdollPoseWS(const hkbContext& context, float timestep);

private:
    void extractRagdollPoseInternal(const hkbContext& context, hkbGeneratorOutput& inOut, float rigidBodyOnFraction, float poweredOnFraction, bool computeWorldFromModel, bool useCharacterWorldFromModel, int poseMatchingBone0, int poseMatchingBone1, int poseMatchingBone2);

public:
    uint32_t m_memSizeAndFlags;
    uint32_t m_referenceCount;
    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    bool m_autoAddRemoveRagdollToWorld;
    bool m_useAsynchronousStepping;
    bool m_wroteTransformToCharacter;
    float m_lastWorldFromModel[12];
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    void* m_attachedRigidBodyMapElements;
    uint64_t m_attachedRigidBodyMapState;
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    bool m_firstGenerateAfterRagdollIsAddedToWorld;
    bool m_firstGenerateAfterRigidBodyControllerActive;
    bool m_firstGenerateAfterPoweredControllerActive;
    bool m_isEnabled;
    bool m_isPoweredControllerEnabled;
    bool m_isRigidBodyControllerEnabled;
    bool m_ragdollPoseWasUsed;
    bool m_allBonesKeyframed;
    bool m_lastDriveHadPoweredRagdoll;
};

void hkbRagdollDriver::postPhysics(const hkbContext& context, float timeRemainder, hkbGeneratorOutput& inOut)
{
    if (inOut.isValid(hkbGeneratorOutput::TRACK_POSE) && m_ragdollInterface && m_isEnabled)
    {
        if (!m_isRigidBodyControllerEnabled && !m_isPoweredControllerEnabled)
        {
            saveRagdollPoseHiResLocal(context, inOut);
            if (m_ragdollBlendOutTime > m_ragdollBlendOutTimeElapsed)
            {
                discardRagdollPoseWS();
                if (m_ragdollPoseHiResLocal)
                {
                    const float weight = m_ragdollBlendOutTimeElapsed / m_ragdollBlendOutTime;
                    const int numPoseLocal = inOut.isValid(hkbGeneratorOutput::TRACK_POSE) ? inOut.getNumPoseLocal() : 0;
                    hkaSkeletonUtils::blendPoses(numPoseLocal, m_ragdollPoseHiResLocal, inOut.accessPoseLocal(), weight, inOut.accessPoseLocal());
                }
            }
            m_lastFrameRigidBodyOnFraction = 0.0f;
            m_lastFramePoweredOnFraction = 0.0f;
        }
        else
        {
            hkQsTransformf* hiResPose = m_ragdollPoseHiResLocal;
            if (hiResPose)
            {
                hkMemoryRouter::easyFree(getMemoryRouter().heap(), hiResPose);
                m_ragdollPoseHiResLocal = 0;
            }
            updateRagdollPoseWS(context, timeRemainder);

            float rigidBodyOnFraction = 0.0f;
            float poweredOnFraction = 0.0f;
            float onFraction;
            if (inOut.isActive(hkbGeneratorOutput::TRACK_RIGID_BODY_RAGDOLL_CONTROLS, onFraction))
                rigidBodyOnFraction = onFraction;
            if (inOut.isActive(hkbGeneratorOutput::TRACK_POWERED_RAGDOLL_CONTROLS, onFraction))
                poweredOnFraction = onFraction;

            if (!m_ragdollPoseWasUsed && !m_allBonesKeyframed)
            {
                extractRagdollPoseInternal(context, inOut, rigidBodyOnFraction, poweredOnFraction, true,
                    m_worldFromModelModeDataInternal.m_mode == 2, -1, -1, -1);
            }
            m_lastFrameRigidBodyOnFraction = rigidBodyOnFraction;
            m_lastFramePoweredOnFraction = poweredOnFraction;
        }
    }
}
}   // namespace ns_hkbRagdollDriver_postPhysics

// @f4 0x1416ff5a0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1466
namespace ns_hkbRagdollDriver_reset {
class hkbCharacter;


class hkbRagdollDriver : public hkReferencedObject
{
public:
    void reset();
    void setRagdollInterface(hkbRagdollInterface* ragdollInterface);

protected:
    void discardRagdollPoseWS();

    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    char m_attachedRigidBodyToIndexMap[16];
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
    hkBool m_firstGenerateAfterRigidBodyControllerActive;
    hkBool m_firstGenerateAfterPoweredControllerActive;
    hkBool m_isEnabled;
    hkBool m_isPoweredControllerEnabled;
    hkBool m_isRigidBodyControllerEnabled;
    hkBool m_ragdollPoseWasUsed;
    hkBool m_allBonesKeyframed;
    hkBool m_lastDriveHadPoweredRagdoll;
};

extern hkFloat32 hkQsTransformf_identityStorage_2[];

// src: PC_PDB_2019 0x1416ff5a0
void hkbRagdollDriver::reset()
{
    setRagdollInterface(m_ragdollInterface);

    if (m_lastPoseLocal != 0)
    {
        hkDeallocateChunk(m_lastPoseLocal, m_lastNumPoseLocal, HK_MEMORY_CLASS_BEHAVIOR);
        m_lastPoseLocal = 0;
        m_lastNumPoseLocal = 0;
    }

    discardRagdollPoseWS();

    if (m_ragdollPoseHiResLocal != 0)
    {
        hkDeallocate(m_ragdollPoseHiResLocal);
        m_ragdollPoseHiResLocal = 0;
    }

    m_timeRigidBodyControllerActive = 0.0f;
    m_ragdollBlendOutTimeElapsed = m_ragdollBlendOutTime;
    union { const hkFloat32* r; const hkQsTransformf* q; } identity;
    identity.r = hkQsTransformf_identityStorage_2;
    m_lastWorldFromModel = *identity.q;
    m_lastFrameRigidBodyOnFraction = 0.0f;
    m_lastFramePoweredOnFraction = 0.0f;
    m_firstGenerateAfterRagdollIsAddedToWorld = true;
    m_isPoweredControllerEnabled = false;
    m_ragdollPoseWasUsed = false;
}
}   // namespace ns_hkbRagdollDriver_reset

// @f4 0x1416ff6a0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1500
namespace ns_hkbRagdollDriver_addAttachedRigidBody {
// hkbRagdollDriver::addAttachedRigidBody
// src: PC_PDB_2019 0x1416ff6a0

class hkaSkeleton {
public:
    char pad00[0x28];          // 00
    hkArray<void*> m_bones;    // 28
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isInWorld();
    virtual void clone();
    virtual void scaleBy();
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
    void addAttachedRigidBody(hkReferencedObject* rb);

    char pad10[0x48];                                              // 10
    hkPointerMap<hkReferencedObject*, int> m_attachedRigidBodies;  // 58
    char pad68[0x08];                                              // 68
    hkbRagdollInterface* m_ragdollInterface;                       // 70
};

void hkbRagdollDriver::addAttachedRigidBody(hkReferencedObject* rb)
{
    hkbRagdollInterface* ragdoll = m_ragdollInterface;
    if (ragdoll != 0) {
        int boneIndex = -1;
        if (rb != 0) {
            for (int i = 0; i < hkInt16(ragdoll->getSkeleton()->m_bones.getSize()); ++i) {
                if (rb == ragdoll->getRigidBodyOfBone(i)) {
                    boneIndex = i;
                    break;
                }
            }
        }
        if (boneIndex != -1) {
            m_attachedRigidBodies.insert(rb, 1);
        }
    }
}
}   // namespace ns_hkbRagdollDriver_addAttachedRigidBody

// @f4 0x1416ff740  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1516
namespace ns_hkbRagdollDriver_removeAttachedRigidBody {
struct hkbRagdollDriver;
struct Local8;

struct Member58_Object
{
	char data[0x18];
};

struct hkbRagdollDriver
{
	char pad00[0x58];
	Member58_Object k58;
	unsigned __int64 u70;
    void removeAttachedRigidBody(unsigned __int64 auiArg1);
};

struct Local8
{
	char pad00[0x8];
};

void hkMapBase_remove_uint64_hkMapOperations(void*, void*, unsigned __int64);

void hkbRagdollDriver::removeAttachedRigidBody(unsigned __int64 rb)
{
	Local8 kLocal8;
	if (u70)
	{
	hkMapBase_remove_uint64_hkMapOperations(&k58, &kLocal8, rb);
	}
}
}   // namespace ns_hkbRagdollDriver_removeAttachedRigidBody

// @f4 0x1416ff7a0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:108
extern "C" {
  extern float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;
  extern float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
  void hkString_memCpy(void* dst, const void* src, uint32_t n);
  void hkaSampleAndCombineUtils_scaleTranslations(float scale, void* arr, uint32_t n);
}

// hkbRagdollDriver_scalePose: copy an array of stride-48 records, then scale them by a factor.
void hkbRagdollDriver_scalePose(bool cond, uint32_t count, void* src, void* dst, float factor)
{
    if (!dst) return;
    if (!src) return;
    float scale = cond ? hkbRagdollDriver_m_fAnimationToPhysicsScaleS : hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
    hkString_memCpy(dst, src, count * 48);
    scale *= factor;
    hkaSampleAndCombineUtils_scaleTranslations(scale, dst, count);
}

// @f4 0x1416ff820  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:126
namespace ns_hkbRagdollDriver_scaleTransf {
extern const float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;
extern const float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;

void hkbRagdollDriver_scaleTransf(bool abToPhysics, __m128* arUnscaledTransfC, __m128* arScaledTransf)
{
    float scale = abToPhysics != 0 ? hkbRagdollDriver_m_fAnimationToPhysicsScaleS : hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
    arScaledTransf[0] = arUnscaledTransfC[0];
    arScaledTransf[1] = arUnscaledTransfC[1];
    __m128 third = arUnscaledTransfC[2];
    __m128 scaled = _mm_mul_ps(_mm_set1_ps(scale), arScaledTransf[0]);
    arScaledTransf[2] = third;
    arScaledTransf[0] = scaled;
}
}   // namespace ns_hkbRagdollDriver_scaleTransf

// @f4 0x1416ff870  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1560
namespace ns_hkbRagdollDriver_mapHighResPoseLocalToLowResPoseLocal {
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<char *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
  enum ConstraintSource { NO_CONSTRAINTS, REFERENCE_POSE, CURRENT_POSE };
  void mapPose(const hkQsTransformf *poseAModelSpace, const hkQsTransformf *originalPoseBLocalSpace,
               hkQsTransformf *poseBModelSpace, ConstraintSource source) const;
  hkaSkeleton *m_skeletonA;
  hkaSkeleton *m_skeletonB;
};

class hkaSkeletonUtils {
public:
  static void transformLocalPoseToModelPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseLocal,
                                            hkQsTransformf *__restrict poseModelOut);
  static void transformModelPoseToLocalPose(int numTransforms, const short *parentIndices,
                                            const hkQsTransformf *__restrict poseModel,
                                            hkQsTransformf *__restrict poseLocalOut);
};

class hkbCharacterSetup {
public:
  char m_pad[0x30];
  hkaSkeletonMapper *m_animationToRagdollSkeletonMapper;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
  void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal, int numBonesHighResPose,
                                            hkQsTransformf *lowResPoseLocal, int numBonesLowResPose) const;

protected:
  char m_pad[0x58];
  hkbCharacter *m_character;
};

// src: PC_PDB_2019 0x1416ff870
void hkbRagdollDriver::mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal,
                                                            int numBonesHighResPose,
                                                            hkQsTransformf *lowResPoseLocal,
                                                            int numBonesLowResPose) const {
  const hkaSkeletonMapper *mapper = m_character->m_setup->m_animationToRagdollSkeletonMapper;
  const hkaSkeleton *highSkeleton = mapper->m_skeletonA;
  const hkaSkeleton *lowSkeleton = mapper->m_skeletonB;
  const int numLow = lowSkeleton->m_bones.getSize();
  const int numHigh = highSkeleton->m_bones.getSize();

  hkQsTransformf *highResPoseModel = hkAllocateStack<hkQsTransformf>(numHigh);
  hkQsTransformf *lowResPoseModel = hkAllocateStack<hkQsTransformf>(numLow);

  hkaSkeletonUtils::transformLocalPoseToModelPose(numHigh, highSkeleton->m_parentIndices.begin(), highResPoseLocal,
                                                  highResPoseModel);
  hkaSkeletonUtils::transformLocalPoseToModelPose(numLow, lowSkeleton->m_parentIndices.begin(),
                                                  lowSkeleton->m_referencePose.begin(), lowResPoseModel);
  mapper->mapPose(highResPoseModel, lowSkeleton->m_referencePose.begin(), lowResPoseModel,
                  hkaSkeletonMapper::CURRENT_POSE);
  hkaSkeletonUtils::transformModelPoseToLocalPose(numLow, lowSkeleton->m_parentIndices.begin(), lowResPoseModel,
                                                  lowResPoseLocal);

  hkDeallocateStack(lowResPoseModel, numLow);
  hkDeallocateStack(highResPoseModel, numHigh);
}
}   // namespace ns_hkbRagdollDriver_mapHighResPoseLocalToLowResPoseLocal

// @f4 0x1416ffa30  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1608
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<char *> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
  enum ConstraintSource { NO_CONSTRAINTS, REFERENCE_POSE, CURRENT_POSE };
  void mapPose(const hkQsTransformf *poseAModelSpace, const hkQsTransformf *originalPoseBLocalSpace,
               hkQsTransformf *poseBModelSpace, ConstraintSource source) const;
  hkaSkeleton *m_skeletonA;
  hkaSkeleton *m_skeletonB;
};


class hkbCharacterSetup {
public:
  char m_pad[0x30];
  hkaSkeletonMapper *m_animationToRagdollSkeletonMapper;
};

class hkbCharacter {
public:
  char m_pad[0x78];
  hkbCharacterSetup *m_setup;
};

class hkbRagdollDriver : public hkReferencedObject {
public:
  void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *highResPoseLocal, int numBonesHighResPose,
                                            hkQsTransformf *lowResPoseLocal, int numBonesLowResPose) const;
  void mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf *highResPoseLocal,
                                            const hkQsTransformf &worldFromModel,
                                            hkQsTransformf *lowResPoseWorld) const;

protected:
  char m_pad[0x58];
  hkbCharacter *m_character;
};

// src: PC_PDB_2019 0x1416ffa30
void hkbRagdollDriver::mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf *highResPoseLocal,
                                                            const hkQsTransformf &worldFromModel,
                                                            hkQsTransformf *lowResPoseWorld) const {
  const hkaSkeletonMapper *mapper = m_character->m_setup->m_animationToRagdollSkeletonMapper;
  const hkaSkeleton *highSkeleton = mapper->m_skeletonA;
  const hkaSkeleton *lowSkeleton = mapper->m_skeletonB;
  const int numLow = lowSkeleton->m_bones.getSize();
  const int numHigh = highSkeleton->m_bones.getSize();

  hkQsTransformf *highResPoseModel = hkAllocateStack<hkQsTransformf>(numHigh);
  hkQsTransformf *lowResPoseModel = hkAllocateStack<hkQsTransformf>(numLow);

  hkaSkeletonUtils::transformLocalPoseToModelPose(numHigh, highSkeleton->m_parentIndices.begin(), highResPoseLocal,
                                                  highResPoseModel);
  hkaSkeletonUtils::transformLocalPoseToModelPose(numLow, lowSkeleton->m_parentIndices.begin(),
                                                  lowSkeleton->m_referencePose.begin(), lowResPoseModel);
  mapper->mapPose(highResPoseModel, lowSkeleton->m_referencePose.begin(), lowResPoseModel,
                  hkaSkeletonMapper::CURRENT_POSE);
  hkaSkeletonUtils::transformModelPoseToWorldPose(numLow, worldFromModel, lowResPoseModel, lowResPoseWorld);

  hkDeallocateStack(lowResPoseModel, numLow);
  hkDeallocateStack(highResPoseModel, numHigh);
}

// @f4 0x141700da0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1933
namespace ns_hkbRagdollDriver_discardRagdollPoseWS {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void hkMemoryRouter_easyFree(void* self, void* ptr);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkQsTransformf;
struct hkbRagdollDriver {
    uint64_t unk00[15];
    hkQsTransformf* m_ragdollPoseWS;
};

extern "C" void hkbRagdollDriver_discardRagdollPoseWS(hkbRagdollDriver* self)
{
    void* ptr = self->m_ragdollPoseWS;
    if (ptr != nullptr) {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58), ptr);
        self->m_ragdollPoseWS = nullptr;
    }
}
}   // namespace ns_hkbRagdollDriver_discardRagdollPoseWS

// @f4 0x141700df0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1531
extern "C" void hkbContext_markPhysicsForWrite(void* self);
extern "C" void* hkbContext_getPhysicsInterface(void* self);
extern "C" void hkbContext_unmarkPhysicsForWrite(void* self);

struct Cls {
    uint8_t unk00[0x1c];
    uint8_t unk1c;
    uint8_t unk1d[0x53];
    void* unk70;
    uint8_t unk78[0x3c];
    uint8_t unk_b4;
};

extern "C" void hkbRagdollDriver_addRagdollToWorld(Cls* self, void* arg)
{
    if (self->unk_b4 != 0) {
        if (self->unk1c != 0) {
            void** vtbl = *reinterpret_cast<void***>(self->unk70);
            if (!reinterpret_cast<bool(*)(void*)>(vtbl[4])(self->unk70)) {
                hkbContext_markPhysicsForWrite(arg);
                void* r = hkbContext_getPhysicsInterface(arg);
                void** vtbl2 = *reinterpret_cast<void***>(self->unk70);
                void* out;
                reinterpret_cast<void(*)(void*, void**, void*)>(vtbl2[0x14])(self->unk70, &out, r);
                hkbContext_unmarkPhysicsForWrite(arg);
            }
        }
        self->unk_b4 = 0;
    }
}

// @f4 0x141701a40  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:46
extern const char BSIRagdollDriverSingleton_vftable[];

DispatchObject* BSIRagdollDriverSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIRagdollDriverSingleton_vftable;
    return self;
}

// @f4 0x141701a60  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:47
namespace ns_BSIRagdollDriverSingleton_dtor {
// src: RTTI
class BSIRagdollDriverSingleton
{
public:
    BSIRagdollDriverSingleton() {}
    virtual ~BSIRagdollDriverSingleton();

    void BSIRagdollDriverSingleton_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSIRagdollDriverSingleton::BSIRagdollDriverSingleton_dtor()
{
    this->BSIRagdollDriverSingleton::BSIRagdollDriverSingleton();
}
}   // namespace ns_BSIRagdollDriverSingleton_dtor

// @f4 0x141701a80  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
// Returns the smaller of two signed integers.
int hkMath_min2_int_int_hkbRagdollDriver(int a_left, int a_right)
{
	return a_left < a_right ? a_left : a_right;
}

// @f4 0x141701a90  Havok/common/base/container/pointermap/hkpointermap.h:97
// src: reasoned; passes its argument back unchanged.
int hkPointerMap_LoadCast_hkReferencedObject(int value)
{
    return value;
}

// @f4 0x141701aa0  Havok/common/base/container/pointermap/hkpointermap.h:91
int hkPointerMap_StoreCast_hkReferencedObject_uint_hkbRagdollDriver(int value)
{
    return value;
}

// @f4 0x141701ab0  Havok/common/base/container/pointermap/hkpointermap.h:91
// Returns its argument unchanged.
void* hkPointerMap_StoreCast_hkReferencedObject_uint_hkbRagdollDriver_2(void* object)
{
    return object;
}

// @f4 0x141701ac0  Havok/common/base/container/array/hkArrayUtil.inl:66
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hkaPoseMatchingUtility_CandidatePoseInfo()
{
}

// @f4 0x141701ad0  Havok/common/base/memory/router/hkMemoryRouter.h:288
namespace ns_hkAllocate_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext {
    char unk00[0x58];
    void* allocator;  // 58
};

void* hkMemoryRouter_easyAlloc(void* allocator, unsigned int size);

// src: Windows import (TlsGetValue); hkMemoryRouter_easyAlloc for count 48-byte items on this thread allocator. Name unknown.
void* hkAllocate_hkQsTransformf(unsigned int numberOfObjects)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return hkMemoryRouter_easyAlloc(context->allocator, numberOfObjects * 48);
}
}   // namespace ns_hkAllocate_hkQsTransformf

// @f4 0x141701b00  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hkQsTransformf {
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

// src: Windows import (TlsGetValue); allocates count 48-byte items from this thread allocator (slot 1). Name unknown.
void* hkAllocateChunk_hkQsTransformf(unsigned int numberOfObjects)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->allocator->blockAlloc(numberOfObjects * 48);
}
}   // namespace ns_hkAllocateChunk_hkQsTransformf

// @f4 0x141701b30  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_float {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint32_t Elem;

Elem* hkAllocateStack_float(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_float

// @f4 0x141701b80  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbRagdollDriver_KeyframeInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct KeyframeInfo { uint64_t d[6]; };

KeyframeInfo* hkAllocateStack_hkbRagdollDriver_KeyframeInfo(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(KeyframeInfo)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (KeyframeInfo*)cur;
    }
    return (KeyframeInfo*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbRagdollDriver_KeyframeInfo

// @f4 0x141701bd0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct hkQsTransformf { uint64_t d[6]; };

hkQsTransformf* hkAllocateStack_hkQsTransformf(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(hkQsTransformf)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (hkQsTransformf*)cur;
    }
    return (hkQsTransformf*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkQsTransformf

// @f4 0x141701c20  Havok/common/base/memory/router/hkMemoryRouter.h:296
namespace ns_hkDeallocate_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_easyFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void hkDeallocate_hkQsTransformf(void* ptr) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_easyFree(r->m_heap, ptr);
}
}   // namespace ns_hkDeallocate_hkQsTransformf

// @f4 0x141701c50  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hkQsTransformf {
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

// src: Windows import (TlsGetValue); returns count 48-byte items to this thread allocator (slot 2). Name unknown.
void hkDeallocateChunk_hkQsTransformf(void* ptr, unsigned int numberOfObjects)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->allocator->blockFree(ptr, numberOfObjects * 48);
}
}   // namespace ns_hkDeallocateChunk_hkQsTransformf

// @f4 0x141701c90  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_float {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<float>(float* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(float)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_float

// @f4 0x141701d00  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbRagdollDriver_KeyframeInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class ScrapHeap
{
public:
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* bottom;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

void hkDeallocateStack_hkbRagdollDriver_KeyframeInfo(void* ptr, int n)
{
    int size = (n * 48 + 127) & ~127;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int alignedSize = (size + 15) & ~15;
    if (size <= heap->maxSize && (char*)ptr + alignedSize == heap->top && heap->bottom != ptr)
    {
        heap->top = (char*)ptr;
        return;
    }
    hkLifoAllocator_slowBlockFree(heap, ptr, alignedSize);
}
}   // namespace ns_hkDeallocateStack_hkbRagdollDriver_KeyframeInfo

// @f4 0x141701d70  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkQsTransformf {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkQsTransformf>(hkQsTransformf* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkQsTransformf)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkQsTransformf

// @f4 0x141701e50  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_int_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap
{
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap* heap, int size);

struct Allocation
{
    void* data;
    int count;
};

Allocation* hkLocalBuffer_int_ctor(Allocation* self, int capacity)
{
    ScratchHeap* heap = (ScratchHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (capacity * 4 + 0x7f) & ~0x7f;
    char* newCursor = heap->cursor + bytes;
    char* mem;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        mem = heap->cursor;
        heap->cursor = newCursor;
    }
    else
    {
        mem = (char*)hkLifoAllocator_allocateFromNewSlab(heap, bytes);
    }
    self->data = mem;
    self->count = capacity;
    return self;
}
}   // namespace ns_hkLocalBuffer_int_ctor

// @f4 0x141701eb0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_float_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* self, uint32_t size);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLocalBuffer_int_ctor_Result {
    void* ptr;
    uint32_t size;
    uint32_t pad0c;
};

struct hkLocalBuffer_int_ctor_Tls {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t pad14;
    void* unk18;
    void* unk20;
};

extern "C" hkLocalBuffer_int_ctor_Result* hkLocalBuffer_float_ctor(hkLocalBuffer_int_ctor_Result* result, uint32_t capacity)
{
    hkLocalBuffer_int_ctor_Tls* tls = static_cast<hkLocalBuffer_int_ctor_Tls*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    uint32_t aligned = (capacity * 4 + 0x7f) & 0xffffff80;
    void* base = tls->unk18;
    void* newPtr = static_cast<uint8_t*>(base) + static_cast<int64_t>(static_cast<int32_t>(aligned));
    if (static_cast<int32_t>(aligned) <= static_cast<int32_t>(tls->unk10) && newPtr <= tls->unk20) {
        tls->unk18 = newPtr;
    } else {
        base = hkLifoAllocator_allocateFromNewSlab(tls, aligned);
    }
    result->ptr = base;
    result->size = capacity;
    return result;
}
}   // namespace ns_hkLocalBuffer_float_ctor

// @f4 0x141701f10  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkbRagdollDriver_KeyframeInfo_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

namespace hkbRagdollDriver
{
    struct KeyframeInfo
    {
        char data[48];
    };
}

// src: PC_PDB_2019 0x141701f10
template <>
hkLocalBuffer<hkbRagdollDriver::KeyframeInfo>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbRagdollDriver::KeyframeInfo)) + 127) & ~127;
    m_data = reinterpret_cast<hkbRagdollDriver::KeyframeInfo*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkbRagdollDriver_KeyframeInfo_ctor

// @f4 0x141701f80  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkQsTransformf_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkQsTransformf>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkQsTransformf>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_hkQsTransformf_ctor

// @f4 0x141701ff0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkVector4f_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkVector4f>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkVector4f>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_hkVector4f_ctor

// @f4 0x1417020e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkaPoseMatchingUtility {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hkaPoseMatchingUtility(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hkaPoseMatchingUtility

// @f4 0x141702150  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_int_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<int>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_int_dtor

// @f4 0x1417021c0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_float_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<float>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_float_dtor

// @f4 0x141702230  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkbRagdollDriver_KeyframeInfo_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// src: RTTI (class key)
class hkbRagdollDriver {
public:
    // class key unknown (no RTTI)
    struct KeyframeInfo {
        uint8_t data[0x30];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkbRagdollDriver::KeyframeInfo>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_hkbRagdollDriver_KeyframeInfo_dtor

// @f4 0x1417022a0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkQsTransformf_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkQsTransformf>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_hkQsTransformf_dtor

// @f4 0x141702310  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkVector4f_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkVector4f>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_hkVector4f_dtor

// @f4 0x141702380  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_uint {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_uint(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_uint

// @f4 0x1417023b0
namespace ns_hkaPoseMatchingUtility_dtor {
struct hkaPoseMatchingUtility {
    void* m_candidatePoses_m_data;
    int32_t m_candidatePoses_m_size;
    int32_t m_candidatePoses_m_capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkaPoseMatchingUtility_dtor(hkaPoseMatchingUtility* array) {
    const int32_t capacityAndFlags = array->m_candidatePoses_m_capacityAndFlags;
    array->m_candidatePoses_m_size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->m_candidatePoses_m_data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->m_candidatePoses_m_data = nullptr;
    array->m_candidatePoses_m_capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkaPoseMatchingUtility_dtor

// @f4 0x141702420  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.h:27
namespace ns_hkbRagdollDriver_operator_delete {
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




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbRagdollDriver_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbRagdollDriver_operator_delete

// @f4 0x141702590
namespace ns_BSIRagdollDriverSingleton_scalar_deleting_dtor {
void BSIRagdollDriverSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIRagdollDriverSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIRagdollDriverSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSIRagdollDriverSingleton_scalar_deleting_dtor

// @f4 0x1417025c0
namespace ns_hkbRagdollDriver_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbRagdollDriver_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbRagdollDriver_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRagdollDriver_scalar_deleting_dtor

// @f4 0x1417026e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaPoseMatchingUtility_CandidatePoseInfo_clearAndDeallocate {
struct CandidatePoseInfo { const char* name; int type; const char* valueClass; int flags; };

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
    CandidatePoseInfo* data;
    int count;
    int capacity;
    void hkArrayBase_hkaPoseMatchingUtility_CandidatePoseInfo_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkaPoseMatchingUtility_CandidatePoseInfo_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(CandidatePoseInfo));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkaPoseMatchingUtility_CandidatePoseInfo_clearAndDeallocate

// @f4 0x1417027b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaPoseMatchingUtility {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkaPoseMatchingUtility(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkaPoseMatchingUtility

// @f4 0x141702810  Havok/behavior/utilities/physics/interface/hkbRagdollInterface.inl:16
namespace ns_hkbRagdollInterface_getBoneIndexOfRigidBody {
// hkbRagdollInterface::getBoneIndexOfRigidBody
// src: PC_PDB_2019 0x141702810

class hkaSkeleton {
public:
    char pad00[0x28];          // 00
    hkArray<void*> m_bones;    // 28
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void isInWorld();
    virtual void clone();
    virtual void scaleBy();
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
    virtual void getConstraintOfBone();
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;

    int getBoneIndexOfRigidBody(hkReferencedObject* rb) const;
};

int hkbRagdollInterface::getBoneIndexOfRigidBody(hkReferencedObject* rb) const
{
    if (rb != 0) {
        for (int i = 0; i < hkInt16(getSkeleton()->m_bones.getSize()); ++i) {
            if (rb == getRigidBodyOfBone(i)) {
                return i;
            }
        }
    }
    return -1;
}
}   // namespace ns_hkbRagdollInterface_getBoneIndexOfRigidBody

// @f4 0x141702a60  Havok/common/base/container/pointermap/hkpointermap.h:209
namespace ns_hkPointerMap_remove_hkReferencedObject {
void hkMapBase_remove_uint64_hkMapOperations(void*, void*);

void* hkPointerMap_remove_hkReferencedObject(void* apArg1, void* apArg2)
{
    hkMapBase_remove_uint64_hkMapOperations(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkPointerMap_remove_hkReferencedObject

// @f4 0x141702ad0  Havok/behavior/utilities/physics/interface/hkbRagdollInterface.inl:52
namespace ns_hkbRagdollInterface_setPoseModelSpace {
struct hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(hkReal scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton* skeleton) = 0;
    virtual void getPoseWorldSpace(hkQsTransformf* poseWorldSpaceOut) const = 0;
    virtual void setPoseWorldSpace(const hkQsTransformf* poseWorldSpaceIn) = 0;

    void setPoseModelSpace(hkQsTransformf* poseModelSpaceIn, const hkQsTransformf& worldFromModel);
};

// src: PC_PDB_2019 0x141702ad0
void hkbRagdollInterface::setPoseModelSpace(hkQsTransformf* poseModelSpaceIn,
                                            const hkQsTransformf& worldFromModel)
{
    const int numBones = static_cast<hkInt16>(getSkeleton()->m_bones.getSize());
    hkQsTransformf* poseWorldSpace = hkAllocateStack<hkQsTransformf>(numBones);

    for (int boneIndex = 0; boneIndex < numBones; ++boneIndex)
    {
        poseWorldSpace[boneIndex].setMul(worldFromModel, poseModelSpaceIn[boneIndex]);
        poseWorldSpace[boneIndex].m_rotation.normalize();
    }

    setPoseWorldSpace(poseWorldSpace);
    hkDeallocateStack(poseWorldSpace, numBones);
}
}   // namespace ns_hkbRagdollInterface_setPoseModelSpace

// @f4 0x142ae1010  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:62
extern float hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
extern float hkbRagdollDriver_m_fAnimationToPhysicsScaleS;

// Derives one global setting from another at startup.
void init_hkbRagdollDriver_m_fAnimationToPhysicsScaleS()
{
    hkbRagdollDriver_m_fAnimationToPhysicsScaleS = 1.0f / hkbRagdollDriver_m_fPhysicsToAnimationScaleS;
}
