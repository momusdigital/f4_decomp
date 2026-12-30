#define g_vectorfConstants g_vectorfConstants_2
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"
#include "shared/hkbVariableBindingSet.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkCriticalSection.h"

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
public:
  struct TimerCommand {
    const char *m_commandAndMonitor;
    unsigned m_time0, m_time1;
    __forceinline void setTime() throw() { m_time0 = static_cast<unsigned>(__rdtsc()); }
  };
  struct TimerBeginListCommand : public TimerCommand {
    const char *m_nameOfFirstSplit;
  };
  static __forceinline hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  __forceinline char *getEnd() throw() { return m_end.val(); }
  __forceinline char *getCapacityMinus16() throw() { return m_capacityMinus16.val(); }
  __forceinline hkBool memoryAvailable() throw() { return getEnd() < getCapacityMinus16(); }
  __forceinline void setEnd(char *ptr) throw() { m_end = ptr; }

private:
  hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char *)(h + 1)); } }

class hkbBindableCollector;
class hkbBehaviorGraph;
class hkbClipTriggerArray;
class hkaAnimationBinding;
class hkaBoneAttachment;
class hkaAnimationControlListener;
class hkaDefaultAnimationControlMapperData;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaMirroredSkeleton;
class hkbAnimationBindingSet;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbCharacterStringData;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbFootIkDriverInfo;
class hkbHandIkDriver;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;
class hkbNodeInfo;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableValueSet;
class hkbGeneratorSyncInfo;
class hkbWorld;
struct hkbVariableInfo;
enum hkbNodeType { };

struct hkbBindable : hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;

    virtual void collectBindables(hkbBindableCollector* collector) = 0;
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup* syncVariableSetup,
        hkbBehaviorGraph* behaviorGraph, bool copyStateVariables) = 0;
    virtual void copyVariableToEnable(hkbSyncVariableSetup* syncVariableSetup,
        hkbBehaviorGraph* behaviorGraph) = 0;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState { };

    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    hkbNodeInfo* m_nodeInfo;

    virtual void activate(const hkbContext& context) = 0;
    virtual void update(const hkbContext& context, float timestep) = 0;
    virtual void handleEvent() = 0;
};


struct hkbGenerator : hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
};

struct __declspec(align(8)) hkbShapeSetup
{
    enum Type { };

    float m_capsuleHeight;
    float m_capsuleRadius;
    hkStringPtr m_fileName;
    hkEnum<Type, signed char> m_type;
};

struct hkbRigidBodySetup
{
    enum Type { };

    unsigned int m_collisionFilterInfo;
    hkEnum<Type, signed char> m_type;
    hkbShapeSetup m_shapeSetup;
};

struct hkbCharacterControllerSetup
{
    hkbRigidBodySetup m_rigidBodySetup;
    hkRefPtr<hkReferencedObject> m_controllerCinfo;
};

class __declspec(align(16)) hkbCharacterData : public hkReferencedObject
{
public:
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkReferencedObject> m_aiControlDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<short> m_boneAttachmentBoneIndices;
    hkArray<hkMatrix4f> m_boneAttachmentTransforms;
    float m_scale;
    short m_numHands;
    short m_numFloatSlots;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
    const hkaMirroredSkeleton* getMirroredSkeleton() const throw();
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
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
    hkArray<hkaBoneAttachment*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

struct hkaAnimationControl : hkReferencedObject
{
    float m_localTime;
    float m_weight;
    hkArray<unsigned char> m_transformTrackWeights;
    hkArray<unsigned char> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<hkaAnimationControlListener*> m_listeners;
    float m_motionTrackWeight;
};

struct hkaDefaultAnimationControl : hkaAnimationControl
{
    float m_masterWeight;
    float m_playbackSpeed;
};

struct ActivationResult {
  bool m_allowed;
  ActivationResult(const ActivationResult &other) throw() : m_allowed(other.m_allowed) {}
};
class IAnimationClipLoaderSingleton {
public:
  virtual ~IAnimationClipLoaderSingleton();
  virtual void GetBindingForClipGeneratorImpl();
  virtual void GetBindingForDynamicClipImpl();
  virtual void DeactivateDynamicClipImpl();
  virtual ActivationResult isActivationAllowed(const hkbContext &context, class hkbClipGenerator *clip) throw();
};
extern IAnimationClipLoaderSingleton *IAnimationClipLoaderSingleton_pInstance;

class hkbClipGenerator : public hkbGenerator
{
public:
    enum PlaybackMode { };

    struct __declspec(align(16)) Echo
    {
        float m_offsetLocalTime;
        float m_weight;
        float m_dwdt;
    };

    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    unsigned int m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    short m_animationBindingIndex;
    hkEnum<PlaybackMode, signed char> m_mode;
    char m_flags;
    hkArray<void*> m_animDatas;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;
    hkaDefaultAnimationControlMapperData* m_mapperData;
    hkaAnimationBinding* m_binding;
    int m_numAnimationTracks;
    hkQsTransformf m_extractedMotion;
    hkArray<Echo> m_echos;
    float m_localTime;
    float m_time;
    float m_previousUserControlledTimeFraction;
    int m_bufferSize;
    hkBool m_atEnd;
    hkBool m_ignoreStartTime;
    hkBool m_pingPongBackward;

    virtual void activate(const hkbContext& context) throw() {}
    virtual void update(const hkbContext& context, float timestep);
    virtual void handleEvent() {}
private:
  void activateInternal() throw();
  void checkAtEnd() throw();
  void computeBeginAndEndLocalTime(float timestep, float &beginLocalTime, float &beginAnimLocalTime,
                                   float &endLocalAndAnimTime, int &loops, bool &endOfClip) const throw();
  void computeMotion(const hkaMirroredSkeleton *mirroredSkeleton, float characterScale, float beginAnimLocalTime,
                     float endAnimLocalTime, int loops, hkQsTransformf &motion) const throw();
  void processCyclicTriggers(float beginLocalTime, float endLocalTime, int loops, hkbEventQueue &eventQueue,
                             const hkbContext &context) throw();
  void processAcyclicTriggers(float beginTime, float endTime, hkbEventQueue &eventQueue,
                              const hkbContext &context) throw();
};

extern const float real_3a83126f; // 1e-6f
extern const float real_ba83126f; // -1e-6f
// src: PC_PDB_2019 0x1418aae20
void hkbClipGenerator::update(const hkbContext &context, float timestep) {
  // Q14: L0632
  if (str_Et && (!m_animationControl.val() || !m_animationControl.val()->m_binding.val()))
    return;
  if (m_userData & 0x10) {
    if (IAnimationClipLoaderSingleton_pInstance && !IAnimationClipLoaderSingleton_pInstance->isActivationAllowed(context, this).m_allowed)
      return;
    m_userData ^= 0x10;
    activate(context);
  }
  TIMER_INTERN("TthkbClipGenerator::update")
  if (!(hkMath::fabs(m_playbackSpeed) >= real_3a83126f))
    m_playbackSpeed = m_playbackSpeed > 0.0f ? real_3a83126f : real_ba83126f;
  m_animationControl.val()->m_localTime = m_localTime;
  if (m_atEnd && m_mode.val() != 0)
    activateInternal();
  if (m_mode.val() == 2) {
    if (!(m_userControlledTimeFraction >= 0.0f))
      m_userControlledTimeFraction = 0.0f;
    else if (m_userControlledTimeFraction > 1.0f)
      m_userControlledTimeFraction = 1.0f;
  }
  checkAtEnd();
  float beginLocalTime, beginAnimLocalTime, endLocalAndAnimTime;
  int loops;
  hkQsTransformf motion;
  {
    bool endOfClip;
    computeBeginAndEndLocalTime(timestep, beginLocalTime, beginAnimLocalTime, endLocalAndAnimTime, loops, endOfClip);
    if (!m_atEnd) {
      m_localTime = endLocalAndAnimTime;
      m_animationControl.val()->m_localTime = endLocalAndAnimTime;
    }
    const hkaMirroredSkeleton *mirroredSkeleton = (m_flags & 4) ? context.m_character->m_setup.val()->getMirroredSkeleton() : 0;
    computeMotion(mirroredSkeleton, context.m_character->m_setup.val()->m_data.val()->m_scale, beginAnimLocalTime,
                  endLocalAndAnimTime, loops, motion);
    m_extractedMotion = motion;
    if (!m_atEnd) {
      m_atEnd = endOfClip;
      if (timestep != 0.0f) {
        hkbEventQueue *eventQueue = context.m_eventQueue ? context.m_eventQueue : context.m_character->m_eventQueue;
        processCyclicTriggers(beginLocalTime, endLocalAndAnimTime, loops, *eventQueue, context);
      }
      if (loops & 1) {
        if (m_mode.val() != 2)
          m_pingPongBackward = !m_pingPongBackward;
      }
    }
  }
  if (m_mode.val() != 2) {
    float scaledTimestep = timestep * m_animationControl.val()->m_playbackSpeed;
    if (timestep != 0.0f) {
      hkbEventQueue *eventQueue = context.m_eventQueue ? context.m_eventQueue : context.m_character->m_eventQueue;
      processAcyclicTriggers(m_time, m_time + scaledTimestep, *eventQueue, context);
    }
    m_time += scaledTimestep;
    for (int i = 0; i < m_echos.getSize(); i++) {
      Echo &echo = m_echos[i];
      echo.m_weight += timestep * echo.m_dwdt;
      if (!(echo.m_weight > 0.0f)) {
        m_echos.removeAtAndCopy(i);
        i--;
      }
    }
  }
  m_previousUserControlledTimeFraction = m_userControlledTimeFraction;
  TIMER_INTERN(str_Et)
  // Q14: a block that never runs; it emits no code, but it moves the compiler's choice of base and index
  // registers in the trigger copy loop to the original's order (lab rule AM2)
  if (false) {
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
    m_animationControl.val()->m_localTime = m_localTime;
  }
}
