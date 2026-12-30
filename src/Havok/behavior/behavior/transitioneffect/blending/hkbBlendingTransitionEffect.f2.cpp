// Functions of Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x141ecca80  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:452
namespace ns_hkbBlendingTransitionEffect_isDone {

// src: PC_PDB_2019 0x141ecca80 (Havok/Behavior/Behavior/TransitionEffect/Blending/hkbBlendingTransitionEffect.cpp)
class hkbBlendingTransitionEffect
{
public:
    virtual bool isDone();

    uint64_t unk08;                                  // 0x08
    uint64_t m_variableBindingSet_m_pntr;                                  // 0x10
    uint64_t m_cachedBindables_m_data;                                  // 0x18
    uint64_t unk20;                                  // 0x20
    uint64_t unk28;                                  // 0x28
    uint64_t m_userData;                                  // 0x30
    uint64_t m_name_m_stringAndFlag;                                  // 0x38
    uint64_t unk40;                                  // 0x40
    uint64_t m_nodeInfo;                                  // 0x48
    uint64_t unk50;                                  // 0x50
    uint64_t unk58;                                  // 0x58
    uint64_t unk60;                                  // 0x60
    uint64_t unk68;                                  // 0x68
    uint64_t unk70;                                  // 0x70
    uint64_t m_syncInfo;                                  // 0x78
    uint64_t unk80;                                  // 0x80
    uint64_t unk88;                                  // 0x88
    uint64_t m_patchedBindingInfo_m_pntr;                                  // 0x90
    uint64_t m_fromGenerator;                        // 0x98
    uint64_t m_toGenerator;                          // 0xa0
    float m_duration;                                // 0xa8
    float m_toGeneratorStartTimeFraction;            // 0xac
    uint16_t m_flags;                                // 0xb0
    int8_t m_endMode;                                // 0xb2
    int8_t m_blendCurve;                             // 0xb3
    int16_t m_alignmentBone;                         // 0xb4
    int16_t unkB6;                                   // 0xb6
    uint64_t unkB8;                                  // 0xb8
    hkVector4f m_fromPos;                            // 0xc0
    hkVector4f m_fromRot;                            // 0xd0
    hkVector4f m_toPos;                              // 0xe0
    hkVector4f m_toRot;                              // 0xf0
    hkVector4f m_lastPos;                            // 0x100
    hkVector4f m_lastRot;                            // 0x110
    uint64_t m_poseItems;                            // 0x120
    uint64_t m_poseSize;                             // 0x128
    float m_timeRemaining;                           // 0x130
    float m_timeInTransition;                        // 0x134
    int8_t m_toGeneratorSelfTransitionMode;          // 0x138
    bool m_initializeCharacterPose;                  // 0x139
    bool m_alignThisFrame;                           // 0x13a
    bool m_alignmentFinished;                        // 0x13b
    int32_t unk13C;                                  // 0x13c
};

// src: PC_PDB_2019 0x141ecca80
bool hkbBlendingTransitionEffect::isDone()
{
    return 0.0f < m_timeInTransition
        && (m_fromGenerator == m_toGenerator || 0.0f >= m_timeRemaining)
        && (m_alignmentFinished || m_alignmentBone == -1);
}
}   // namespace ns_hkbBlendingTransitionEffect_isDone

// @f4 0x141ecd550  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:344
namespace ns_hkbBlendingTransitionEffect_update_hkbGenerator {
class hkbGeneratorSyncInfo {
public:
  hkbGeneratorSyncInfo() throw();
  static void *operator new(size_t n) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  char m_syncPoints[0x80];
  float m_duration;
  float m_localTime;
  float m_playbackSpeed;
  char m_rest[0x1c];
};
class hkbGenerator {
public:
  virtual ~hkbGenerator();
  char m_nodeData[0x70];
  mutable hkbGeneratorSyncInfo *m_syncInfo;
};
struct hkaSkeleton {
  char m_head[0x28];
  hkArray<char> m_bones;
};
struct hkbCharacterSetupData {
  char pad0[0x34];
  short m_poseOffset;
};
struct hkbCharacterAnimInfo {
  char pad[0x20];
  hkaSkeleton *m_skeleton;
};
struct hkbCharacterData {
  char pad0[0x30];
  hkbCharacterSetupData **m_setup;
  char pad1[0x40];
  hkbCharacterAnimInfo *m_anim;
};
class hkbContext {
public:
  hkbCharacterData *m_character;
};
class hkbBlendingTransitionEffect {
public:
  void update(const hkbContext &context, float timestep,
              const hkbGenerator *generator);
  char m_pad[0x120];
  hkArray<hkQsTransformf> m_characterPoseAtBeginningOfTransition;
  float m_timeRemaining;
  float m_timeInTransition;
  hkBool m_applySelfTransition;
  hkBool m_initializeCharacterPose;
};

// src: PC_PDB_2019 0x141ecd550
void hkbBlendingTransitionEffect::update(const hkbContext &context,
                                         float timestep,
                                         const hkbGenerator *apSyncGenerator) {
  if (!apSyncGenerator->m_syncInfo) {
    apSyncGenerator->m_syncInfo = new hkbGeneratorSyncInfo();
  }
  hkbGeneratorSyncInfo &sync = *apSyncGenerator->m_syncInfo;
  sync.m_localTime += timestep;
  if (sync.m_duration != 0.0f && sync.m_localTime > sync.m_duration) {
    sync.m_localTime -=
        static_cast<float>(static_cast<int>(sync.m_localTime / sync.m_duration)) *
        sync.m_duration;
  }
  m_timeInTransition += timestep;
  m_timeRemaining -= timestep;
  if (m_initializeCharacterPose && m_characterPoseAtBeginningOfTransition.getSize() == 0) {
    int numBones = context.m_character->m_anim->m_skeleton->m_bones.getSize();
    m_characterPoseAtBeginningOfTransition.reserveExactly(numBones);
    m_characterPoseAtBeginningOfTransition.append(
        reinterpret_cast<const hkQsTransformf *>(
            reinterpret_cast<const char *>(*context.m_character->m_setup) +
            (*context.m_character->m_setup)->m_poseOffset),
        numBones);
  }
}
}   // namespace ns_hkbBlendingTransitionEffect_update_hkbGenerator

// @f4 0x141ecd6b0  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:298
class hkbGeneratorSyncInfo {
public:
    unsigned char m_syncPoints[128];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    bool m_isCyclic;
    bool m_isMirrored;
    bool m_isAdditive;
    unsigned char m_activeInterval[20];
    float m_nativePlaybackSpeed;
};

class hkbBlendingTransitionEffect {
public:
    enum EndMode {
        END_MODE_NONE = 0,
        END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1,
        END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2,
    };

    unsigned char pad00[0xb2];
    signed char m_endMode;
    unsigned char padB3[0x130 - 0xb3];
    float m_timeRemaining;
    float m_timeInTransition;

protected:
    void updateTimeRemaining(float transitionDuration, const hkbGeneratorSyncInfo& syncInfo);
};

static inline float hkMathMin2(float a, float b) {
    return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&a), _mm_load_ss(&b)));
}

// src: PC_PDB_2019 0x141ecd6b0
void hkbBlendingTransitionEffect::updateTimeRemaining(float transitionDuration, const hkbGeneratorSyncInfo& syncInfo) {
    switch (m_endMode) {
    case END_MODE_NONE:
        m_timeRemaining = transitionDuration - m_timeInTransition;
        break;
    case END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR:
        if (syncInfo.m_duration != 0.0f) {
            m_timeRemaining = syncInfo.m_duration - syncInfo.m_localTime;
        } else {
            m_timeRemaining = 0.0f;
        }
        break;
    case END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR:
        if (syncInfo.m_duration != 0.0f) {
            m_timeRemaining = transitionDuration - m_timeInTransition;
            m_timeRemaining = hkMathMin2(m_timeRemaining, syncInfo.m_duration - syncInfo.m_localTime);
        } else {
            m_timeRemaining = 0.0f;
        }
        break;
    default:
        break;
    }
}

// @f4 0x141ecd770  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:269
namespace ns_hkbBlendingTransitionEffect_isSyncable {
// src: PC_PDB_2019 0x141ecd770
struct hkbGeneratorSyncInfo
{
    char pad[0x80];
    float m_duration; // +0x80
};

class hkbNode
{
public:
    char pad[0x43];
    unsigned char m_cloneState;        // +0x43
    char pad44[0x34];
    hkbGeneratorSyncInfo* m_syncInfo; // +0x78
    bool isClone() const { return m_cloneState >= 0x30 && m_cloneState <= 0x3f; }
};

class hkbBehaviorGraph
{
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
    hkbNode* getClone(hkbNode* node) const { return !node->isClone() ? getNodeClone(node) : node; }
};

class hkbTransitionEffect
{
public:
    virtual ~hkbTransitionEffect();
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    char pad08[0x90];
    hkbNode* m_fromGenerator; // +0x98
    hkbNode* m_toGenerator;   // +0xa0
protected:
    virtual bool isSyncable(hkbBehaviorGraph& behaviorGraph);
};

bool hkbBlendingTransitionEffect::isSyncable(hkbBehaviorGraph& behaviorGraph)
{
    hkbGeneratorSyncInfo* fromSync;
    if (m_fromGenerator->isClone())
        fromSync = m_fromGenerator->m_syncInfo;
    else
        fromSync = behaviorGraph.getNodeClone(m_fromGenerator)->m_syncInfo;
    hkbGeneratorSyncInfo* toSync;
    if (m_toGenerator->isClone())
        toSync = m_toGenerator->m_syncInfo;
    else
        toSync = behaviorGraph.getNodeClone(m_toGenerator)->m_syncInfo;
    return fromSync->m_duration != 0.0f && toSync->m_duration != 0.0f;
}
}   // namespace ns_hkbBlendingTransitionEffect_isSyncable

// @f4 0x141ecd810  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:277
namespace ns_hkbBlendingTransitionEffect_hasToGeneratorBeenActivatedInThisFrame {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbBlendingTransitionEffect
{
    uint8_t unknown000[0x134];
    float timeInTransition;
};

bool hkbBlendingTransitionEffect_hasToGeneratorBeenActivatedInThisFrame(const hkbBlendingTransitionEffect* object)
{
    return object->timeInTransition == 0.0f;
}
}   // namespace ns_hkbBlendingTransitionEffect_hasToGeneratorBeenActivatedInThisFrame
