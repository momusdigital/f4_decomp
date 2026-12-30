// Functions of Havok/behavior/behavior/attachment/hkbAttachmentManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "shared/HkReferencedObject.h"
#include "shared/StackAlloc.h"
#include "shared/ValueBuffer.h"
#include "shared/hkaRaycastInterface.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkStringMapOperations.h"
#include "hkbContext.h"
#include "shared/hkbEvent.h"
#include "shared/hkbEventBase.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbVariableBindingSet.h"
#include "types/hkbAttachmentInstance.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbSceneCharacters.h"
#include "types/hkLocalFrame.h"
#include "types/hkRootLevelContainer.h"
#include "types/hkSimplePropertyValue.h"

// @f4 0x1418c6890  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:24
namespace ns_hkbAttachmentManager_ctor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index



class hkCriticalSection
{
public:
    hkCriticalSection(int spinCount) throw();
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes); }
    static void operator delete(void*) {}
    char data[0x28];
};



class hkbAttachmentManager
{
public:
    hkbAttachmentManager(hkbPhysicsInterface* physicsInterface);

    void* m_data;                       // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
    hkbPhysicsInterface* m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;      // 0x18
};

// src: PC_PDB_2019 0x1418c6890
hkbAttachmentManager::hkbAttachmentManager(hkbPhysicsInterface* physicsInterface)
{
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = 0x80000000;
    if (physicsInterface)
        physicsInterface->addReference();
    m_physicsInterface = physicsInterface;
    m_criticalSection = new hkCriticalSection(0);
}
}   // namespace ns_hkbAttachmentManager_ctor

// @f4 0x1418c6930  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:30
namespace ns_hkbAttachmentManager_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkbAttachmentManager_detach(void* owner, int mode, bool present);

class TlsAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void Free(void* block, uint32_t size);
};

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

struct TlsData {
    uint8_t pad0[0x58];
    TlsAllocator* allocator;
};

union TokenState {
    long value;
    struct Parts {
        uint16_t count;
        uint16_t flag;
    } parts;
};

struct hkReferencedObject {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void release();
    TokenState state;
};

struct hkbAttachmentManager {
    void** data;
    uint32_t size;
    uint32_t capacity;
    hkReferencedObject* token;
    CRITICAL_SECTION* criticalSection;

    ~hkbAttachmentManager();
};

// src: PC_PDB_2019 0x1418c6930
hkbAttachmentManager::~hkbAttachmentManager()
{
    for (int index = (int)size - 1; index >= 0; --index) {
        hkbAttachmentManager_detach(this, 0, data[index] != 0);
    }

    CRITICAL_SECTION* critical = criticalSection;
    if (critical != 0) {
        DeleteCriticalSection(critical);
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->allocator->Free(critical, 0x28);
    }

    hkReferencedObject* tok = token;
    if (tok != 0) {
        if (tok->state.parts.flag != 0) {
            long current;
            long next;
            do {
                current = tok->state.value;
                next = current ^ (((current - 1) ^ current) & 0xFFFF);
            } while (_InterlockedCompareExchange(&tok->state.value, next, current) != current);
            if ((uint16_t)next == 0)
                tok->release();
        }
    }
    (&token)[0] = 0;

    int cap = (int)capacity;
    (&size)[0] = 0;
    if (cap >= 0)
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 8);
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkbAttachmentManager_dtor

// @f4 0x1418c6b40  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:66
namespace ns_hkbAttachmentManager_detach {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

struct hkbRefCounted {
  void **methods;
  union {
    volatile long count;
    struct {
      unsigned short refs, allocationFlags;
    };
  };
  __forceinline void Release() {
    if (!allocationFlags)
      return;
    long expected;
    long updated;
    do {
      expected = count;
      updated = expected ^ (((expected - 1) ^ expected) & 0xffff);
    } while (_InterlockedCompareExchange(&count, updated, expected) != expected);
    if ((updated & 0xffff) == 0) {
      typedef void (*Destroy)(hkbRefCounted *);
      reinterpret_cast<Destroy>(methods[3])(this);
    }
  }
};
class hkbAttachmentSetup;
extern void *hkbAttachmentInstance_scalar_deleting_dtor(hkbAttachmentInstance *self, unsigned int flags);
class hkbPhysicsInterface;
class hkCriticalSection;
class hkbAttachmentManager {
public:
  unsigned int detach(hkbAttachmentInstance *attachment, bool deleteAttachment);
  hkArray<hkbAttachmentInstance *> m_attachments;
  hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
  hkCriticalSection* m_criticalSection;

private:
  void removeConstraint(hkbAttachmentInstance *attachment);
};

// src: PC_PDB_2019 0x1418c6b40
unsigned int hkbAttachmentManager::detach(hkbAttachmentInstance *attachment, bool deleteAttachment) {
  EnterCriticalSection(m_criticalSection);
  int index = m_attachments.indexOf(attachment);
  if (index >= 0) {
    removeConstraint(attachment);
    m_attachments.removeAtAndCopy(index);
    reinterpret_cast<hkbRefCounted *>(attachment->m_setup)->Release();
  }
  if (deleteAttachment && attachment) {
    hkbAttachmentInstance_scalar_deleting_dtor(attachment, 1);
  }
  LeaveCriticalSection(m_criticalSection);
  return index >= 0;
}
}   // namespace ns_hkbAttachmentManager_detach

// @f4 0x1418c6e70  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:119
namespace ns_hkbAttachmentManager_update {
// src: PC_PDB_2019 0x1418c6e70
// hkbAttachmentManager::update: advance every attachment and drive the physics side of it.



struct hkbAttachmentSetup
{
    enum AttachmentType
    {
        ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY = 0,
        ATTACHMENT_TYPE_BALL_SOCKET_CONSTRAINT = 1,
        ATTACHMENT_TYPE_RAGDOLL_CONSTRAINT = 2,
        ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL = 3,
        ATTACHMENT_TYPE_NONE = 4
    };

    char m_header[0x2c];
    hkEnum<AttachmentType, signed char> m_attachmentType;
};

struct hkbAttachmentInstance
{
    hkbAttachmentSetup* m_setup;
    char m_handles[0x60];
    float m_timeElapsed;
};

struct hkCriticalSection;

class hkbAttachmentManager
{
public:
    void update(float timestep, hkbSceneCharacters& sceneCharacters, bool fixup);

private:
    void updateKeyframeRigidBody(float timestep, hkbAttachmentInstance* attachment, hkbSceneCharacters& sceneCharacters);
    void updateSetWorldFromModel(float timestep, hkbAttachmentInstance* attachment, hkbSceneCharacters& sceneCharacters, bool fixup);

    hkArray<hkbAttachmentInstance*> m_attachments;
    hkbPhysicsInterface* m_physicsInterface;
    hkCriticalSection* m_criticalSection;
};

void hkbAttachmentManager::update(float timestep, hkbSceneCharacters& sceneCharacters, bool fixup)
{
    const int numAttachments = m_attachments.getSize();
    for (int i = 0; i < numAttachments; i++)
    {
        hkbAttachmentInstance* attachment = m_attachments[i];

        if (!fixup)
        {
            attachment->m_timeElapsed += timestep;
        }

        switch (attachment->m_setup->m_attachmentType)
        {
        case hkbAttachmentSetup::ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY:
            if (timestep > 0.0f && !fixup)
            {
                updateKeyframeRigidBody(timestep, attachment, sceneCharacters);
            }
            break;
        case hkbAttachmentSetup::ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL:
            if (timestep > 0.0f || fixup)
            {
                updateSetWorldFromModel(timestep, attachment, sceneCharacters, fixup);
            }
            break;
        }
    }
}
}   // namespace ns_hkbAttachmentManager_update

// @f4 0x1418c6f50  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:39
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkbAttachmentManager : public hkReferencedObject
{
public:
    void setPhysicsInterface(hkbPhysicsInterface* physicsInterface);


    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
};

// src: PC_PDB_2019 0x1418c6f50
void hkbAttachmentManager::setPhysicsInterface(hkbPhysicsInterface* physicsInterface)
{
    m_physicsInterface = physicsInterface;
}

// @f4 0x1418c7090  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:198
namespace ns_hkbAttachmentManager_updateKeyframeRigidBody {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?updateKeyframeRigidBody@hkbAttachmentManager@@AEAAXMPEAUhkbAttachmentInstance@@AEAUhkbSceneCharacters@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Attachment/hkbAttachmentManager.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkQueue;
template<class T0, class T1> class hkStorageStringMap;
template<class T0, class T1> class hkStringMap;
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkBitField;
class hkCriticalSection;
class hkLocalFrame;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle;
class hkbAssetLoader;
struct hkbAttachmentInstance;
class hkbAttachmentManager;
class hkbAttachmentSetup;
struct hkbAttachmentTargets;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbCharacter;
class hkbCharacterController;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbDockingDriver;
class hkbDockingTarget;
class hkbEventPayload;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbHandle;
class hkbNode;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbPhysicsUtils;
class hkbProjectAssetManager;
class hkbProjectStringData;
class hkbRagdollController;
class hkbRagdollDriver;
class hkbRagdollInterface;
struct hkbSceneCharacters;
class hkbSceneModifier;
class hkbScriptAssetLoader;
class hkbSharedEventQueue;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbTransitionEffect;
class hkbUnloadedAnimationListener;
class hkbVariableValueSet;
class hkbWorld;
struct hkbWorldEnums;
struct hkbWorldFromModelModeData;
class hkbWorldListener;
enum hkbNodeType {};
class hkbAttachmentManager
{
public:
private:
	void updateKeyframeRigidBody(float timestep, hkbAttachmentInstance * attachment, hkbSceneCharacters & sceneCharacters);
public:
	hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator> m_attachments;
	hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
	hkCriticalSection* m_criticalSection;
};
class hkbHandle : public hkReferencedObject
{
public:
	void getWorldFromHandleTransform(hkbPhysicsInterface * physicsInterface, hkTransformf & worldFromHandle, hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator> const * characterOutputs) const;
	const hkLocalFrame* m_frame;
	hkRefPtr<hkReferencedObject> m_rigidBody;
	hkbCharacter* m_character;
	short m_animationBoneIndex;
};
struct hkbAttachmentTargets
{
	hkbHandle m_attacherHandle;
	hkbHandle m_attacheeHandle;
};
struct hkbAttachmentInstance
{
	hkbAttachmentSetup* m_setup;
	hkbAttachmentTargets m_targets;
	float m_timeAttached;
	hkRefPtr<hkReferencedObject> m_constraint;
};
class hkbAttachmentSetup : public hkReferencedObject
{
public:
	enum AttachmentType {};
	float m_blendInTime;
	float m_moveAttacherFraction;
	float m_gain;
	float m_extrapolationTimeStep;
	float m_fixUpGain;
	float m_maxLinearDistance;
	float m_maxAngularDistance;
	hkEnum<hkbAttachmentSetup::AttachmentType,signed char> m_attachmentType;
};
class hkLocalFrame : public hkReferencedObject
{
public:
	void getTransformToRoot(hkTransformf & transform) const;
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
class hkRootLevelContainer;
class hkbCharacterController;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
class hkbRagdollController;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
    virtual hkbRagdollInterface* createRagdollInterface(const hkbCharacterSetup* setup, const hkRootLevelContainer& container) const = 0;
    virtual hkbCharacterController* createCharacterController(const hkbCharacterControllerSetup& setup, const hkbCharacterControllerInstanceSetup& instanceSetup) const = 0;
    virtual hkbRagdollController* createRagdollController(const hkbRagdollControllerSetup& setup, const hkbRagdollControllerInstanceSetup& instanceSetup) const = 0;
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* rigidBody) const = 0;
    virtual hkBool isCollisionEnabled(unsigned int filterInfoA, unsigned int filterInfoB) const = 0;
    virtual void getGravity(hkVector4f& gravity) const = 0;
    virtual void step(float timestep) = 0;
    virtual void endFrame() = 0;
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* rigidBody, hkVector4f& centerOfMass) const = 0;
    virtual void setRigidBodyTransformImpl(hkReferencedObject* rigidBody, const hkQsTransformf& transform) const = 0;
    virtual void getRigidBodyTransformImpl(hkReferencedObject* rigidBody, hkQsTransformf& transform) const = 0;
};
class hkbCharacterSetup : public hkReferencedObject
{
public:
	hkArray<hkRefPtr<hkaSkeletonMapper const >,hkContainerHeapAllocator> m_retargetingSkeletonMappers;
	hkRefPtr<hkaSkeleton const > m_animationSkeleton;
	hkRefPtr<hkaSkeletonMapper const > m_ragdollToAnimationSkeletonMapper;
	hkRefPtr<hkaSkeletonMapper const > m_animationToRagdollSkeletonMapper;
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkRefPtr<hkbCharacterData> m_data;
	hkRefPtr<hkaSkeleton const > m_unscaledAnimationSkeleton;
	hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
	hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
	hkCriticalSection* m_criticalSection;
};
struct hkbSceneCharacters
{
	struct SceneCharacterInfo;
	hkPointerMap<hkbCharacter *,hkbGeneratorOutput *,hkContainerHeapAllocator> m_characterOutputs;
	hkArray<hkbSceneCharacters::SceneCharacterInfo *,hkContainerHeapAllocator> m_characterInfos;
	bool m_isPhysicsUpdated;
};
class hkbPhysicsUtils
{
public:
	static void applyHardKeyFrame(hkbPhysicsInterface * physicsInterface, hkVector4f const & nextPosition, hkQuaternionf const & nextOrientation, float invDeltaTime, hkReferencedObject * rigidBody);
};
// Drives a keyframed attachee body toward the attacher's frame, blending in over the setup's blend-in time.
void hkbAttachmentManager::updateKeyframeRigidBody(float timestep, hkbAttachmentInstance * attachment, hkbSceneCharacters & sceneCharacters)
{
    hkbAttachmentSetup* setup = attachment->m_setup;
    hkbAttachmentTargets& targets = attachment->m_targets;
    if ((targets.m_attacherHandle.m_rigidBody.val() || targets.m_attacherHandle.m_character) &&
        targets.m_attacheeHandle.m_rigidBody.val() && m_physicsInterface.val())
    {
        hkTransformf worldFromAttacherFrame;
        targets.m_attacherHandle.getWorldFromHandleTransform(m_physicsInterface.val(), worldFromAttacherFrame, &sceneCharacters.m_characterOutputs);

        hkReferencedObject* attacheeBody = targets.m_attacheeHandle.m_rigidBody.val();
        const hkLocalFrame* attacheeFrame = targets.m_attacheeHandle.m_frame;
        hkVector4f pos;
        hkQuaternionf goalRot;
        if (attacheeFrame)
        {
            hkTransformf bodyFromAttacheeFrame;
            attacheeFrame->getTransformToRoot(bodyFromAttacheeFrame);
            hkTransformf worldFromBody;
            worldFromBody.setMulMulInverse(worldFromAttacherFrame, bodyFromAttacheeFrame);
            pos = worldFromBody.getTranslation();
            goalRot.set(worldFromBody.getRotation());
        }
        else
        {
            pos = worldFromAttacherFrame.getTranslation();
            goalRot.set(worldFromAttacherFrame.getRotation());
        }

        hkVector4f nextPos;
        hkQuaternionf rot;
        if (!(setup->m_blendInTime >= attachment->m_timeAttached))
        {
            nextPos = pos;
            rot = goalRot;
        }
        else
        {
            hkQsTransformf transform;
            m_physicsInterface.val()->getRigidBodyTransformImpl(attacheeBody, transform);
            const float t = hkMath::min2(1.0f, timestep / (setup->m_blendInTime - attachment->m_timeAttached));
            nextPos.setMul(hkSimdFloat32(1.0f - t), transform.m_translation);
            nextPos.addMul(hkSimdFloat32(t), pos);
            rot.setSlerp(transform.m_rotation, goalRot, hkSimdFloat32(t));
        }
        hkbPhysicsUtils::applyHardKeyFrame(m_physicsInterface.val(), nextPos, rot, 1.0f / timestep, attacheeBody);
    }
}
}   // namespace ns_hkbAttachmentManager_updateKeyframeRigidBody

// @f4 0x1418c8180  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:475
namespace ns_hkbAttachmentManager_addConstraint {
struct hkbHandle {
  char handleHeader[16];
  const hkLocalFrame *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  char characterAndBone[16];
};
struct hkbAttachmentTargets {
  hkbHandle m_attacherHandle, m_attacheeHandle;
};
struct hkbAttachmentSetup {
  char blendAndLimits[44];
  signed char m_attachmentType;
};
struct hkbAttachmentInstance {
  hkbAttachmentSetup *m_setup;
  hkbAttachmentTargets m_targets;
  float m_timeAttached;
  hkRefPtr<hkReferencedObject> m_constraint;
};
struct hkbConstraintSetup {
  signed char m_type;
};
struct hkbConstraintInstanceSetup {
  hkReferencedObject *m_rigidBodyA, *m_rigidBodyB;
  const hkLocalFrame *m_frame;
};
class hkbRagdollInterface;
class hkbCharacterSetup;
class hkbCharacterController;
struct hkbCharacterControllerSetup;
struct hkbCharacterControllerInstanceSetup;
class hkbRagdollController;
struct hkbRagdollControllerSetup;
struct hkbRagdollControllerInstanceSetup;
struct hkbRigidBodySetup {
  enum Type : int;
};
struct hkbSpatialQueryInterface {
  virtual ~hkbSpatialQueryInterface();
  virtual hkBool castRay(hkVector4f const &, hkVector4f const &, float &,
                         hkVector4f &) = 0;
  virtual hkBool castRay(hkVector4f const &, hkVector4f const &, unsigned int,
                         float &, hkVector4f &) = 0;
  virtual void getNearbyRigidBodies(
      hkVector4f const &, float, unsigned int,
      hkArray<hkReferencedObject *, hkContainerHeapAllocator> &) const = 0;
  virtual void lock() = 0;
  virtual void unlock() = 0;
};
class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {
public:
  virtual hkbRagdollInterface *
  createRagdollInterface(hkbCharacterSetup const *,
                         hkRootLevelContainer const &) const = 0;
  virtual hkbCharacterController *createCharacterController(
      hkbCharacterControllerSetup const &,
      hkbCharacterControllerInstanceSetup const &) const = 0;
  virtual hkbRagdollController *
  createRagdollController(hkbRagdollControllerSetup const &,
                          hkbRagdollControllerInstanceSetup const &) const = 0;
  virtual hkBool isRigidBodyInWorld(hkReferencedObject *) const = 0;
  virtual hkBool isCollisionEnabled(unsigned int, unsigned int) const = 0;
  virtual void getGravity(hkVector4f &) const = 0;
  virtual void step(float) = 0;
  virtual void endFrame() = 0;
  virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject *,
                                            hkVector4f &) const = 0;
  virtual void setRigidBodyTransformImpl(hkReferencedObject *,
                                         hkQsTransformf const &) const = 0;
  virtual void getRigidBodyTransformImpl(hkReferencedObject *,
                                         hkQsTransformf &) const = 0;
  virtual void getRigidBodyFutureTransformImpl(hkReferencedObject *, float,
                                               hkQsTransformf &) const = 0;
  virtual hkLocalFrame const *
  getRigidBodyLocalFrameImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject *,
                                              hkVector4f const &) const = 0;
  virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject *,
                                              hkVector4f &) const = 0;
  virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject *,
                                               hkVector4f const &) const = 0;
  virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject *,
                                               hkVector4f &) const = 0;
  virtual hkbRigidBodySetup::Type
  getRigidBodyTypeImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyTypeImpl(hkReferencedObject *,
                                    hkbRigidBodySetup::Type,
                                    hkbRagdollInterface *) const = 0;
  virtual unsigned int
  getRigidBodyCollisionFilterInfoImpl(hkReferencedObject *) const = 0;
  virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject *,
                                                   unsigned int) const = 0;
  virtual void disableRigidBodyCollisionImpl(hkReferencedObject *,
                                             hkReferencedObject *,
                                             int) const = 0;
  virtual hkSimplePropertyValue
  getRigidBodyPropertyImpl(hkReferencedObject *, unsigned short) const = 0;
  virtual void setRigidBodyPropertyImpl(hkReferencedObject *, unsigned short,
                                        hkSimplePropertyValue) const = 0;
  virtual hkReferencedObject *
  createConstraintImpl(hkbConstraintSetup const &,
                       hkbConstraintInstanceSetup const &) = 0;
};
class hkbAttachmentManager {
  hkArray<hkbAttachmentInstance *> m_attachments;
  hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
  void addConstraint(hkbAttachmentInstance *);
};

// src: PC_PDB_2019 0x1418c8180
void hkbAttachmentManager::addConstraint(hkbAttachmentInstance *attachment) {
  hkbAttachmentSetup *setup = attachment->m_setup;
  attachment->m_constraint = 0;
  switch (setup->m_attachmentType) {
  case 1:
    if (m_physicsInterface) {
      hkReferencedObject *bodyA =
          attachment->m_targets.m_attacherHandle.m_rigidBody;
      hkReferencedObject *bodyB =
          attachment->m_targets.m_attacheeHandle.m_rigidBody;
      if (bodyA && bodyB) {
        hkbConstraintSetup constraintSetup = {0};
        hkbConstraintInstanceSetup instanceSetup = {
            bodyA, bodyB, attachment->m_targets.m_attacherHandle.m_frame};
        m_physicsInterface->lock();
        attachment->m_constraint = m_physicsInterface->createConstraintImpl(
            constraintSetup, instanceSetup);
        m_physicsInterface->unlock();
      }
    }
    break;
  case 2:
    if (m_physicsInterface) {
      hkReferencedObject *bodyA =
          attachment->m_targets.m_attacherHandle.m_rigidBody;
      hkReferencedObject *bodyB =
          attachment->m_targets.m_attacheeHandle.m_rigidBody;
      if (bodyA && bodyB) {
        hkbConstraintSetup constraintSetup = {1};
        hkbConstraintInstanceSetup instanceSetup = {
            bodyA, bodyB, attachment->m_targets.m_attacherHandle.m_frame};
        m_physicsInterface->lock();
        attachment->m_constraint = m_physicsInterface->createConstraintImpl(
            constraintSetup, instanceSetup);
        m_physicsInterface->unlock();
      }
    }
    break;
  }
}
}   // namespace ns_hkbAttachmentManager_addConstraint

// @f4 0x1418c83b0  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:558
namespace ns_hkbAttachmentManager_removeConstraint {



class hkbPhysicsInterface {
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void createRagdollInterface();
    virtual void createCharacterController();
    virtual void createRagdollController();
    virtual void isRigidBodyInWorld();
    virtual void isCollisionEnabled();
    virtual void getGravity();
    virtual void step();
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl();
    virtual void setRigidBodyTransformImpl();
    virtual void getRigidBodyTransformImpl();
    virtual void getRigidBodyFutureTransformImpl();
    virtual void getRigidBodyLocalFrameImpl();
    virtual void setRigidBodyLinearVelocityImpl();
    virtual void getRigidBodyLinearVelocityImpl();
    virtual void setRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyAngularVelocityImpl();
    virtual void getRigidBodyTypeImpl();
    virtual void setRigidBodyTypeImpl();
    virtual void getRigidBodyCollisionFilterInfoImpl();
    virtual void setRigidBodyCollisionFilterInfoImpl();
    virtual void disableRigidBodyCollisionImpl();
    virtual void getRigidBodyPropertyImpl();
    virtual void setRigidBodyPropertyImpl();
    virtual void createConstraintImpl();
    virtual void removeConstraint(hkReferencedObject* constraint);   // e8
};
class hkbAttachmentInstance {
public:
    uint64_t m_setup;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_targets_m_attacherHandle_m_frame;
    uint64_t m_targets_m_attacherHandle_m_rigidBody_m_pntr;
    uint64_t m_targets_m_attacherHandle_m_character;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t m_targets_m_attacheeHandle_m_frame;
    uint64_t m_targets_m_attacheeHandle_m_rigidBody_m_pntr;
    uint64_t m_targets_m_attacheeHandle_m_character;
    uint64_t unk60;
    uint64_t unk68;
    hkRefPtr<hkReferencedObject> m_constraint;   // 70
};
class hkbAttachmentManager {
public:
    void removeConstraint(hkbAttachmentInstance* attachment);
    uint64_t m_unk00, m_unk08;
    hkbPhysicsInterface* m_physicsInterface;   // 10
};

// src: PC_PDB_2019 0x1418c83b0
void hkbAttachmentManager::removeConstraint(hkbAttachmentInstance* attachment) {
    if (attachment->m_constraint) {
        if (m_physicsInterface)
            m_physicsInterface->removeConstraint(attachment->m_constraint);
        attachment->m_constraint = 0;
    }
}
}   // namespace ns_hkbAttachmentManager_removeConstraint

// @f4 0x1418c8480  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbAttachmentInstance {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418c8480)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkbAttachmentInstance(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkbAttachmentInstance

// @f4 0x1418c84d0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbAttachmentInstance {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418c84d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkbAttachmentInstance(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkbAttachmentInstance

// @f4 0x1418c8620
namespace ns_hkbAttachmentInstance_ctor {
struct hkbAttachmentInstance;

struct hkbAttachmentInstance
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x67];
    hkReferencedObject* m_constraint; // +0x70
};

void hkbAttachmentTargets_ctor(void*);

void* hkbAttachmentInstance_ctor(hkbAttachmentInstance* apArg1)
{
    hkbAttachmentTargets_ctor(&apArg1->m8);
    apArg1->m_constraint = 0;
    return apArg1;
}
}   // namespace ns_hkbAttachmentInstance_ctor

// @f4 0x1418c8750  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkbAttachmentInstance_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c8750)


extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbAttachmentInstance_hkContainerHeapAllocator_dtor

// @f4 0x1418c8880
namespace ns_hkbAttachmentInstance_dtor {
union RefCountWord
{
    long combined;
    struct
    {
        uint16_t count;
        uint16_t flags;
    } halves;
};

struct hkReferencedObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;

    RefCountWord refCount;
};

struct hkbAttachmentInstance
{
    uint64_t m_setup;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_targets_m_attacherHandle_m_frame;
    uint64_t m_targets_m_attacherHandle_m_rigidBody;
    uint64_t m_targets_m_attacherHandle_m_character;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t m_targets_m_attacheeHandle_m_frame;
    uint64_t m_targets_m_attacheeHandle_m_rigidBody;
    uint64_t m_targets_m_attacheeHandle_m_character;
    uint64_t unk60;
    uint64_t unk68;
    hkReferencedObject* m_constraint;
};

void hkbAttachmentTargets_dtor(void* target);

void hkbAttachmentInstance_dtor(hkbAttachmentInstance* holder)
{
    hkReferencedObject* object = holder->m_constraint;
    if (object != 0 && object->refCount.halves.flags != 0)
    {
        long oldValue;
        long newValue;
        do
        {
            oldValue = object->refCount.combined;
            uint32_t mixed = (uint32_t)((oldValue - 1) ^ oldValue);
            newValue = oldValue ^ (long)(mixed & 0xffffu);
        } while (_InterlockedCompareExchange(&object->refCount.combined, newValue, oldValue) != oldValue);

        if ((uint16_t)newValue == 0)
            object->deleteThisReferencedObject();
    }

    void* target = &holder->unk08;
    holder->m_constraint = 0;
    hkbAttachmentTargets_dtor(target);
}
}   // namespace ns_hkbAttachmentInstance_dtor

// @f4 0x1418c8990  Havok/behavior/behavior/attachment/hkbAttachmentInstance.h:21
namespace ns_hkbAttachmentInstance_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbAttachmentInstance_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x78));
  return;
}
}   // namespace ns_hkbAttachmentInstance_operator_new

// @f4 0x1418c89c0  Havok/behavior/behavior/attachment/hkbAttachmentInstance.h:21
namespace ns_hkbAttachmentInstance_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadLocalBlock
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree(void* object, uint32_t size) = 0;
};

void hkbAttachmentInstance_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadLocalBlock* block = (ThreadLocalBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* worker = (hkMemoryAllocator*)block->unk58;
        worker->blockFree(p, 0x78);
    }
}
}   // namespace ns_hkbAttachmentInstance_operator_delete

// @f4 0x1418c8a00
namespace ns_hkbAttachmentTargets_operator_assign {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkbAttachmentTargets;

class hkbCharacter;
struct hkbAttachmentTargets
{
    uint8_t pad0[0x10];
    hkLocalFrame* m_attacherHandle_m_frame; // +0x10
    hkReferencedObject* m_attacherHandle_m_rigidBody_m_pntr; // +0x18
    hkbCharacter* m_attacherHandle_m_character; // +0x20
    unsigned short m_attacherHandle_m_animationBoneIndex; // +0x28
    uint8_t pad2a[0x16];
    hkLocalFrame* m_attacheeHandle_m_frame; // +0x40
    hkReferencedObject* m_attacheeHandle_m_rigidBody_m_pntr; // +0x48
    hkbCharacter* m_attacheeHandle_m_character; // +0x50
    unsigned short m_attacheeHandle_m_animationBoneIndex; // +0x58
    hkbAttachmentTargets& operator=(const hkbAttachmentTargets& __that);
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// src: PC_PDB_2019 0x1418c8a00
hkbAttachmentTargets& hkbAttachmentTargets::operator=(const hkbAttachmentTargets& __that)
{
    this->m_attacherHandle_m_frame = __that.m_attacherHandle_m_frame;
    if (__that.m_attacherHandle_m_rigidBody_m_pntr != 0)
    {
        HkAddReference(__that.m_attacherHandle_m_rigidBody_m_pntr);
    }
    if (this->m_attacherHandle_m_rigidBody_m_pntr != 0)
    {
        HkRemoveReference(this->m_attacherHandle_m_rigidBody_m_pntr);
    }
    this->m_attacherHandle_m_rigidBody_m_pntr = __that.m_attacherHandle_m_rigidBody_m_pntr;
    this->m_attacherHandle_m_character = __that.m_attacherHandle_m_character;
    this->m_attacherHandle_m_animationBoneIndex = __that.m_attacherHandle_m_animationBoneIndex;
    this->m_attacheeHandle_m_frame = __that.m_attacheeHandle_m_frame;
    if (__that.m_attacheeHandle_m_rigidBody_m_pntr != 0)
    {
        HkAddReference(__that.m_attacheeHandle_m_rigidBody_m_pntr);
    }
    if (this->m_attacheeHandle_m_rigidBody_m_pntr != 0)
    {
        HkRemoveReference(this->m_attacheeHandle_m_rigidBody_m_pntr);
    }
    this->m_attacheeHandle_m_rigidBody_m_pntr = __that.m_attacheeHandle_m_rigidBody_m_pntr;
    this->m_attacheeHandle_m_character = __that.m_attacheeHandle_m_character;
    this->m_attacheeHandle_m_animationBoneIndex = __that.m_attacheeHandle_m_animationBoneIndex;
    return *this;
}
}   // namespace ns_hkbAttachmentTargets_operator_assign

// @f4 0x1418c8b60
namespace ns_hkbAttachmentInstance_scalar_deleting_dtor {
struct hkbAttachmentInstance;
struct Object2;
struct hkMemoryAllocator;

struct hkbAttachmentInstance
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x67];
    hkReferencedObject* m_constraint; // +0x70
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(hkbAttachmentInstance*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkbAttachmentTargets_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

hkbAttachmentInstance* hkbAttachmentInstance_scalar_deleting_dtor(hkbAttachmentInstance* apArg1, int apArg2)
{
    if (apArg1->m_constraint != 0)
    {
        HkRemoveReference(apArg1->m_constraint);
    }
    apArg1->m_constraint = 0;
    hkbAttachmentTargets_dtor(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, 0x78);
    }
    return apArg1;
}
}   // namespace ns_hkbAttachmentInstance_scalar_deleting_dtor

// @f4 0x1418c8c00  Havok/common/base/container/array/hkarray.inl:169
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkbAttachmentInstance_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}

// @f4 0x1418c8c60  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbAttachmentInstance_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkbAttachmentInstance;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418c8c60
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbAttachmentInstance*>::_pushBack(hkMemoryAllocator& alloc, hkbAttachmentInstance* const& t);
}   // namespace ns_hkArrayBase_hkbAttachmentInstance_pushBack

// @f4 0x1418c8ce0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbAttachmentInstance {
// src: PC_PDB_2019 0x140060630 (twin 0x1418c8ce0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbAttachmentInstance

// @f4 0x1418c8dc0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbAttachmentInstance_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbAttachmentInstance_hkContainerHeapAllocator_pushBack
