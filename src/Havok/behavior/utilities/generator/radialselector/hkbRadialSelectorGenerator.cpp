// Functions of Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <Windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkFixedArray.h"
#include "shared/hkObj.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbEvent.h"
#include "fields/hkbRadialSelectorGenerator.h"
#include "enums/hkbNodeType.h"

// @f4 0x141f53110  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:28
namespace ns_hkbRadialSelectorGenerator_ctor {
struct hkbRadialSelectorGenerator;

struct hkbRadialSelectorGenerator
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m_syncInfo; // +0x78
    uint8_t pad80[0x8];
    void* m_generatorPairs_m_data; // +0x88
    int m_generatorPairs_m_size; // +0x90
    unsigned int m_generatorPairs_m_capacityAndFlags; // +0x94
    void* m98; // +0x98
    __int64 ma0; // +0xa0
    int m_currentFraction; // +0xa8
    unsigned char m_hasSetLocalTime; // +0xac
};

extern unsigned char hkbGenerator_vftable[];
extern unsigned char hkbRadialSelectorGenerator_vftable[];
void hkbGeneratorPartitionInfo_ctor(void*);
void hkbNode_ctor_hkbNodeType(void*, int);

void* hkbRadialSelectorGenerator_ctor(hkbRadialSelectorGenerator* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, HKB_NODE_TYPE_OTHER_GENERATOR);
    apArg1->m0 = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&apArg1->m50);
    (&apArg1->m_syncInfo)[0] = 0;
    apArg1->m0 = hkbRadialSelectorGenerator_vftable;
    (&apArg1->m_generatorPairs_m_data)[0] = 0;
    apArg1->m_generatorPairs_m_size = 0;
    apArg1->m_generatorPairs_m_capacityAndFlags = 0x80000000;
    apArg1->m98 = 0;
    apArg1->ma0 = -1;
    apArg1->m_currentFraction = 0;
    (&apArg1->m_hasSetLocalTime)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbRadialSelectorGenerator_ctor

// @f4 0x141f534e0  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:188
namespace ns_hkbRadialSelectorGenerator_activate {
struct hkbRadialSelectorGenerator;

struct hkbRadialSelectorGenerator
{
    uint8_t pad0[0xac];
    unsigned char m_hasSetLocalTime_m_bool; // +0xac
};

void hkbRadialSelectorGenerator_chooseBestPair(hkbRadialSelectorGenerator*);

void hkbRadialSelectorGenerator_activate(hkbRadialSelectorGenerator* apArg1)
{
    apArg1->m_hasSetLocalTime_m_bool = 0;
    hkbRadialSelectorGenerator_chooseBestPair(apArg1);
}
}   // namespace ns_hkbRadialSelectorGenerator_activate

// @f4 0x141f53500  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:78
int hkbRadialSelectorGenerator_getMaxNumChildren(int64_t self,uint64_t flags)
{
  int index;
  int64_t *value2;
  int64_t value3;

  index = 0;
  if ((flags & 1) != 0) {
    return (((fields::hkbRadialSelectorGenerator *)self)->m_currentEndpointIndex == -1) + 1;
  }
  value3 = (int64_t)((fields::hkbRadialSelectorGenerator *)self)->m_generatorPairs_m_size;
  if (0 < value3) {
    value2 = *(int64_t * *)&((fields::hkbRadialSelectorGenerator *)self)->m_generatorPairs_m_data;
    do {
      if (*value2 != 0) {
        index = index + 1;
      }
      if (value2[2] != 0) {
        index = index + 1;
      }
      value2 = value2 + 5;
      value3 = value3 + -1;
    } while (value3 != 0);
  }
  return index;
}

// @f4 0x141f53550  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:110
namespace ns_hkbRadialSelectorGenerator_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node, *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false),
        m_syncToParent(false), m_stopped(false) {}
};

class hkbNode {
public:
  struct ChildrenInfo {
    hkArray<hkbNodeChildInfo> &m_childInfos;
  };
  virtual void getChildren(int, ChildrenInfo &);
};
class hkbGenerator : public hkbNode {
  char generatorState[128];
};
class hkbRadialSelectorGenerator : public hkbGenerator {
  struct GeneratorInfo {
    hkbGenerator *m_generator;
    float m_angle, m_radialSpeed;
  };
  struct GeneratorPair {
    GeneratorInfo m_generators[2];
    float m_minAngle, m_maxAngle;
  };
  hkArray<GeneratorPair> m_generatorPairs;
  float m_angle, m_radius;
  int m_currentGeneratorPairIndex, m_currentEndpointIndex;

public:
  virtual void getChildren(int flags, hkbNode::ChildrenInfo &childrenInfo);
};

// src: PC_PDB_2019 0x141f53550
void hkbRadialSelectorGenerator::getChildren(
    int flags, hkbNode::ChildrenInfo &childrenInfo) {
  if (flags & 1) {
    if (m_currentGeneratorPairIndex < 0 ||
        m_currentGeneratorPairIndex >= m_generatorPairs.getSize() ||
        m_generatorPairs.getSize() <= 0)
      return;
    if (m_currentEndpointIndex == -1) {
      int count = 0;
      for (int i = 0; i < 2; ++i) {
        if (m_generatorPairs[m_currentGeneratorPairIndex]
                .m_generators[i]
                .m_generator) {
          childrenInfo.m_childInfos.setSize(count + 1);
          childrenInfo.m_childInfos[count++].m_node =
              m_generatorPairs[m_currentGeneratorPairIndex]
                  .m_generators[i]
                  .m_generator;
        }
      }
    } else if (m_generatorPairs[m_currentGeneratorPairIndex]
                   .m_generators[m_currentEndpointIndex]
                   .m_generator) {
      childrenInfo.m_childInfos.setSize(1);
      childrenInfo.m_childInfos[0].m_node =
          m_generatorPairs[m_currentGeneratorPairIndex]
              .m_generators[m_currentEndpointIndex]
              .m_generator;
    }
  } else {
    int count = 0;
    for (int i = 0; i < m_generatorPairs.getSize(); ++i) {
      for (int j = 0; j < 2; ++j) {
        if (m_generatorPairs[i].m_generators[j].m_generator) {
          childrenInfo.m_childInfos.setSize(count + 1);
          childrenInfo.m_childInfos[count++].m_node =
              m_generatorPairs[i].m_generators[j].m_generator;
        }
      }
    }
  }
}
}   // namespace ns_hkbRadialSelectorGenerator_getChildren

// @f4 0x141f53900  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:159
extern const char str_One_of_the_generator_pairs_does_not_have[];   // error string for a null generator
class hkbCharacter;
class hkbGenerator {
public:
    virtual ~hkbGenerator();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
};
class hkbRadialSelectorGenerator : public hkbGenerator {
public:
    struct GeneratorPair {
        hkbGenerator* m_generators[2];
        float m_minAngle, m_maxAngle;
        uint64_t m_cachedBindables_m_data, unk20;
    };
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    hkArrayBase<GeneratorPair> m_generatorPairs;   // 88
};

// src: PC_PDB_2019 0x141f53900
bool hkbRadialSelectorGenerator::isValid(const hkbCharacter*, hkStringPtr& errorString) const {
    if (m_generatorPairs.getSize() == 0) {
        errorString = "You must have at least one generator pair.";
        return false;
    }
    for (int i = 0; i < m_generatorPairs.getSize(); i++) {
        if (m_generatorPairs[i].m_generators[0] == 0) {
            errorString = str_One_of_the_generator_pairs_does_not_have;
            return false;
        }
    }
    return true;
}

// @f4 0x141f53970  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:183
namespace ns_hkbRadialSelectorGenerator_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbRadialSelectorGenerator_ctor_2(uint64_t, uint64_t);

void hkbRadialSelectorGenerator_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xb8));
  if (value1 == 0) {
    return;
  }
  hkbRadialSelectorGenerator_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbRadialSelectorGenerator_cloneNode

// @f4 0x141f539c0  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:279
namespace ns_hkbRadialSelectorGenerator_generate {
class hkaSkeleton;

class hkbCharacterSetup { public: char pad[0x20]; hkaSkeleton* m_animationSkeleton; };
class hkbCharacter { public: char pad[0x78]; hkbCharacterSetup* m_setup; };
class hkbContext { public: hkbCharacter* m_character; };

struct hkbGeneratorOutputUtils
{
    static void copyGeneratorOutput(const hkbGeneratorOutput& source, hkbGeneratorOutput& destination);
    static void blendOutputs(const hkaSkeleton* skeleton, const hkbGeneratorOutput& a, const hkbGeneratorOutput& b, float weight, hkbGeneratorOutput& output);
};

class hkbGenerator
{
public:
    virtual ~hkbGenerator();
    virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void collectBindables(); virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable(); virtual void activate(); virtual void update(); virtual void handleEvent(); virtual void deactivate();
    virtual void getMaxNumChildren(); virtual void getChildren(); virtual void isValid(); virtual void precompute(); virtual void cloneNode();
    virtual void createInternalState(); virtual void getInternalState(); virtual void getInternalStateUser(); virtual void setInternalState(); virtual void setInternalStateUser();
    virtual void getActiveEvents(); virtual void getActiveVariablesSpecial();
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const = 0;
    char pad[0x88 - 8];
};

class hkbRadialSelectorGenerator : public hkbGenerator
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;

    char m_generatorPairs[0x98 - 0x88];
    float m_angle;                      // 0x98
    float m_radius;                     // 0x9c
    int m_currentGeneratorPairIndex;    // 0xa0
    int m_currentEndpointIndex;         // 0xa4
    float m_currentFraction;            // 0xa8
};

// src: PC_PDB_2019 0x141f539c0
void hkbRadialSelectorGenerator::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const
{
    if (m_currentEndpointIndex == -1)
    {
        hkbGeneratorOutputUtils::blendOutputs(context.m_character->m_setup->m_animationSkeleton, *activeChildrenOutput[0], *activeChildrenOutput[1], m_currentFraction, output);
    }
    else if (&output != activeChildrenOutput[0])
    {
        hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
    }
}
}   // namespace ns_hkbRadialSelectorGenerator_generate

// @f4 0x141f53a10  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:300
namespace ns_hkbRadialSelectorGenerator_canRecycleOutput {
struct hkbRadialSelectorGenerator;

struct hkbRadialSelectorGenerator
{
    uint8_t pad0[0xa4];
    int m_currentEndpointIndex; // +0xa4
};


bool hkbRadialSelectorGenerator_canRecycleOutput(const hkbRadialSelectorGenerator* apArg1)
{
    return (apArg1->m_currentEndpointIndex != -1);
}
}   // namespace ns_hkbRadialSelectorGenerator_canRecycleOutput

// @f4 0x141f53a30  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:195
namespace ns_hkbRadialSelectorGenerator_updateSync {
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
class hkbGenerator;
class hkbEventPayload;


template <typename T>
class hkQueue {
public:
  hkQueue() throw();
  ~hkQueue() throw();
  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbGeneratorSyncInfo {
public:
  hkbGeneratorSyncInfo() throw();
  static void *operator new(size_t n) throw() {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  char m_syncPoints[0x80];
  float m_duration, m_localTime, m_playbackSpeed;
  hkInt8 m_numSyncPoints;
  hkBool m_isCyclic, m_isMirrored, m_isAdditive;
  char m_syncPointsOfInterval[0x10];
  float m_fraction;
  float m_nativePlaybackSpeed;
};

class hkbCharacter {
public:
  char state[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
  }
};

class hkbNode {
public:
  virtual void vslot();
  char m_pad0[0x78 - 8];
};
class hkbGenerator : public hkbNode {
public:
  hkbGeneratorSyncInfo *m_syncInfo;
  char m_pad1[8];
  __forceinline hkbGeneratorSyncInfo &accessSyncInfo() throw() {
    if (!m_syncInfo)
      m_syncInfo = new hkbGeneratorSyncInfo();
    return *m_syncInfo;
  }
};

class hkbBehaviorGraph {
public:
  hkbNode *getNodeClone(hkbNode *nodeTemplate) const throw();
  void setActiveGeneratorLocalTime(const hkbContext &context, hkbGenerator *generatorTemplate, float localTime) throw();
};

class hkbSyncUtils {
public:
  static void computePlaybackSpeeds(hkbGeneratorSyncInfo **activeSyncInfos, float *activeBlendWeights,
                                    int numActiveSyncInfos, hkbGeneratorSyncInfo **newSyncInfos,
                                    float *newBlendWeights, int numNewSyncInfos,
                                    hkbGeneratorSyncInfo *parentSyncInfo) throw();
};
extern void hkString_memCpy(void *dst, const void *src, int n) throw();
extern bool ENABLE_FAST_FORWARD;

class hkbRadialSelectorGenerator : public hkbGenerator {
public:
  virtual void updateSync(const hkbContext &context);

private:
  struct GeneratorInfo {
    hkbGenerator *m_generator;
    float m_angle, m_radialSpeed;
  };
  struct GeneratorPair {
    GeneratorInfo m_generators[2];
    float m_minAngle, m_maxAngle;
  };
  static float computeFractionOfInterval(float angle, float minAngle, float maxAngle) throw();
  hkArray<GeneratorPair> m_generatorPairs;
  float m_angle, m_radius;
  int m_currentGeneratorPairIndex, m_currentEndpointIndex;
  float m_currentFraction;
  hkBool m_hasSetLocalTime;
};

// src: PC_PDB_2019 0x141f53a30
void hkbRadialSelectorGenerator::updateSync(const hkbContext &context) {
  hkbBehaviorGraph *rootBehavior = context.getRootBehavior();
  const GeneratorPair &pair = m_generatorPairs[m_currentGeneratorPairIndex];
  if (!m_hasSetLocalTime) {
    if (m_currentEndpointIndex == -1) {
      m_currentFraction = computeFractionOfInterval(m_angle, pair.m_generators[0].m_angle, pair.m_generators[1].m_angle);
      const float radialSpeed = (1.0f - m_currentFraction) * pair.m_generators[0].m_radialSpeed +
                                m_currentFraction * pair.m_generators[1].m_radialSpeed;
      if (ENABLE_FAST_FORWARD && radialSpeed > 0.0f) {
        const float localTime = m_radius / radialSpeed;
        for (int i = 0; i < 2; i++) {
          hkQueue<hkbEvent> eventQueue;
          rootBehavior->setActiveGeneratorLocalTime(context, pair.m_generators[i].m_generator, localTime);
        }
      }
    } else {
      const GeneratorInfo &info = pair.m_generators[m_currentEndpointIndex];
      if (ENABLE_FAST_FORWARD) {
        const float radialSpeed = info.m_radialSpeed;
        if (radialSpeed > 0.0f) {
          hkQueue<hkbEvent> eventQueue;
          rootBehavior->setActiveGeneratorLocalTime(context, info.m_generator, m_radius / radialSpeed);
        }
      }
    }
    m_hasSetLocalTime = true;
  }
  hkbGeneratorSyncInfo &syncInfo = accessSyncInfo();
  if (m_currentEndpointIndex == -1) {
    hkbGeneratorSyncInfo **activeSyncInfos = hkAllocateStack<hkbGeneratorSyncInfo *>(2);
    float *activeBlendWeights = hkAllocateStack<float>(2);
    activeSyncInfos[0] = &static_cast<hkbGenerator *>(rootBehavior->getNodeClone(pair.m_generators[0].m_generator))->accessSyncInfo();
    activeSyncInfos[1] = &static_cast<hkbGenerator *>(rootBehavior->getNodeClone(pair.m_generators[1].m_generator))->accessSyncInfo();
    activeBlendWeights[0] = 1.0f - m_currentFraction;
    activeBlendWeights[1] = m_currentFraction;
    hkbSyncUtils::computePlaybackSpeeds(activeSyncInfos, activeBlendWeights, 2, 0, 0, 0, &syncInfo);
    hkDeallocateStack(activeBlendWeights, 2);
    hkDeallocateStack(activeSyncInfos, 2);
  } else {
    hkbGenerator *clone = static_cast<hkbGenerator *>(rootBehavior->getNodeClone(pair.m_generators[m_currentEndpointIndex].m_generator));
    hkString_memCpy(&syncInfo, clone->m_syncInfo, sizeof(hkbGeneratorSyncInfo));
    syncInfo.m_isMirrored = false;
  }
}
}   // namespace ns_hkbRadialSelectorGenerator_updateSync

// @f4 0x141f53e20  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:306
namespace ns_hkbRadialSelectorGenerator_chooseBestPair {
extern "C" float real_3f800000;
extern "C" float real_40800000;
extern "C" float real_40c90fdb;

float hkbRadialSelectorGenerator_computeFractionOfInterval(float value, float lower, float upper);

struct GeneratorInfo {
    void* m_generator;
    float angle;
    uint32_t unk0c;
};

struct GeneratorPair {
    GeneratorInfo children[2];
    float lower;
    float upper;
};

struct hkbRadialSelectorGenerator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    GeneratorPair* entries;
    int32_t count;
    uint32_t m_generatorPairs_m_capacityAndFlags;
    float value;
    uint32_t m_radius;
    int32_t bestA;
    int32_t bestB;
    void chooseBestPair();
};

static inline float Abs(float value)
{
    __m128 packed = _mm_castsi128_ps(_mm_slli_epi32(_mm_castps_si128(_mm_load_ss(&value)), 1));
    packed = _mm_castsi128_ps(_mm_srli_epi32(_mm_castps_si128(packed), 1));
    return _mm_cvtss_f32(packed);
}

static inline __m128 MinVec(float left, float right)
{
    return _mm_min_ss(_mm_load_ss(&left), _mm_load_ss(&right));
}

void hkbRadialSelectorGenerator::chooseBestPair()
{
    int64_t count = this->count;
    int32_t chosen = 0;
    int64_t i = 0;
    bestA = -1;
    bestB = -1;

    if (count > 0) {
        GeneratorPair* entry = entries;
        const float one = real_3f800000;
        const float zero = 0.0f;
        for (; i < count; ++i) {
            if (entry->children[1].m_generator != 0) {
                float fraction = hkbRadialSelectorGenerator_computeFractionOfInterval(value, entry->lower, entry->upper);
                if (fraction >= zero && !(fraction > one)) {
                    bestA = chosen;
                    return;
                }
            }
            ++chosen;
            ++entry;
        }
    }

    float best = real_40800000;
    uint32_t outer = 0;
    if (count > 0) {
        GeneratorPair* entry = entries;
        const float twoPi = real_40c90fdb;
        int64_t remaining = count;
        do {
            int32_t inner = 0;
            GeneratorInfo* child = &entry->children[0];
            for (; inner < 2; ++inner, ++child) {
                if (child->m_generator == 0)
                    continue;
                float diff = value - child->angle;
                float absDiff = Abs(diff);
                float wrapped = twoPi - absDiff;
                __m128 distanceVec = MinVec(absDiff, wrapped);
                float distance = _mm_cvtss_f32(distanceVec);
                if (distance >= best)
                    continue;
                best = distance;
                bestA = outer;
                bestB = inner;
            }
            ++outer;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_hkbRadialSelectorGenerator_chooseBestPair

// @f4 0x141f53fd0  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.cpp:57
namespace ns_hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f53fd0

extern char hkbGenerator_vftable[];
extern char hkbRadialSelectorGenerator_vftable[];


struct hkbNode
{
    void* vtable;
    unsigned char rest[0x3b];
    unsigned char flags;
    unsigned char tail[0x0c];
};

struct hkbGeneratorPartitionInfo
{
    unsigned char data[0x38];
};

extern void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag);
extern void hkbGeneratorPartitionInfo_ctor(void* partitionInfo);

struct hkbRadialSelectorGenerator
{
    hkbNode base;
    hkbGeneratorPartitionInfo partitionInfo;
    unsigned char tail[0x48];

    hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag);
};

hkbRadialSelectorGenerator::hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(&base, flag);
    base.vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&partitionInfo);
    base.vtable = hkbRadialSelectorGenerator_vftable;
    if (flag.m_finishing != 0)
        base.flags = 0xe;
}
}   // namespace ns_hkbRadialSelectorGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f540f0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkbGeneratorSyncInfo_ctor {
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

class hkbGeneratorSyncInfo;

// src: PC_PDB_2019 0x141f540f0
template <>
hkLocalBuffer<hkbGeneratorSyncInfo*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkbGeneratorSyncInfo*)) + 127) & ~127;
    m_data = reinterpret_cast<hkbGeneratorSyncInfo**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkbGeneratorSyncInfo_ctor

// @f4 0x141f54160  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkbRadialSelectorGenerator {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f54160)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkbRadialSelectorGenerator

// @f4 0x141f541d0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkbGeneratorSyncInfo_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141f541d0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_hkbGeneratorSyncInfo_dtor

// @f4 0x141f54240  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.h:28
namespace ns_hkbRadialSelectorGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbRadialSelectorGenerator_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbRadialSelectorGenerator_operator_new

// @f4 0x141f54270  Havok/behavior/utilities/generator/radialselector/hkbRadialSelectorGenerator.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbRadialSelectorGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f542c0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("s_alloc")
namespace ns_hkArray_operator_assign_hkbRadialSelectorGenerator {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

namespace hkbRadialSelectorGenerator
{
struct GeneratorPair
{
	unsigned __int64 m_a;
	unsigned __int64 m_b;
	unsigned __int64 m_c;
	unsigned __int64 m_d;
	unsigned __int64 m_e;
};
}

// src: PC_PDB_2019 0x141f542c0
hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>& hkArray_operator_assign_hkbRadialSelectorGenerator(hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>* self, hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace ns_hkArray_operator_assign_hkbRadialSelectorGenerator
#pragma pop_macro("s_alloc")

// @f4 0x141f54440
namespace ns_hkbRadialSelectorGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbRadialSelectorGenerator_dtor(void* self);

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
    hkbRadialSelectorGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xb8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRadialSelectorGenerator_scalar_deleting_dtor

// @f4 0x141f544a0  Havok/common/base/container/array/hkarray.inl:169

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hkbRadialSelectorGenerator_GeneratorPair_clearAndDeallocate(Buffer* buffer, hkMemoryAllocator* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->bufFree(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}

// @f4 0x141f544f0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkbRadialSelectorGenerator_GeneratorPair_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[40];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f544f0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbRadialSelectorGenerator_GeneratorPair_reserve

// @f4 0x141f54560  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbRadialSelectorGenerator {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f54560)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkbRadialSelectorGenerator

// @f4 0x141f54610  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbRadialSelectorGenerator_GeneratorPair_copyFromArray {


struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};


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

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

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
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkbRadialSelectorGenerator {
public:
    class GeneratorPair {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

// src: PC_PDB_2019 0x141f54610
template <>
hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>&
hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkbRadialSelectorGenerator::GeneratorPair));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbRadialSelectorGenerator_GeneratorPair_copyFromArray
