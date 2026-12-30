// Functions of Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "fields/hkbGeneratorTransitionEffect.h"
#include "hkbContext.h"
#include "types/hkbBlendCurveUtils.h"

// @f4 0x1418d3000  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:83
namespace ns_hkbGeneratorTransitionEffect_ctor {
// src: PC_PDB_2019 0x1418d3000 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

enum hkbNodeType {};

class hkbTransitionEffect
{
public:
    hkbTransitionEffect(hkbNodeType);
    virtual ~hkbTransitionEffect();
    uint8_t pad08[0xa0];
};

struct hkRefPtr_hkbGenerator
{
    hkRefPtr_hkbGenerator() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbGeneratorTransitionEffect_ToGener_2832
{
    hkEnum_enum_hkbGeneratorTransitionEffect_ToGener_2832() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_CD
{
    hkBool_CD() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbTransitionEffect_SelfTransitionMo_c05c
{
    hkEnum_enum_hkbTransitionEffect_SelfTransitionMo_c05c() : unk00((uint8_t)0xff) {}

    uint8_t unk00;   // 00
};

struct hkBool_CF
{
    hkBool_CF() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkBool_D0
{
    hkBool_D0() : unk00(0) {}

    uint8_t unk00;   // 00
};

struct hkEnum_enum_hkbGeneratorTransitionEffect_Stage_s_8023
{
    hkEnum_enum_hkbGeneratorTransitionEffect_Stage_s_8023() : unk00(0) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x6];
};

class hkbGeneratorTransitionEffect : public hkbTransitionEffect
{
public:
    hkbGeneratorTransitionEffect();

    hkRefPtr_hkbGenerator m_transitionGenerator;   // A8 hkRefPtr<hkbGenerator>
    float m_blendInDuration;   // B0
    float m_blendOutDuration;   // B4
    hkBool m_syncToGeneratorStartTime;   // B8 hkBool
    uint8_t m_childState[0x3];   // B9 hkEnum<enum hkbGeneratorTransitionEffect::ChildState,signed char>[2B]
    float m_timeInTransition;   // BC
    float m_duration;   // C0
    float m_effectiveBlendInDuration;   // C4
    float m_effectiveBlendOutDuration;   // C8
    hkEnum_enum_hkbGeneratorTransitionEffect_ToGener_2832 m_toGeneratorState;   // CC hkEnum<enum hkbGeneratorTransitionEffect::ToGeneratorState,signed char>
    hkBool_CD m_echoTransitionGenerator;   // CD hkBool
    hkEnum_enum_hkbTransitionEffect_SelfTransitionMo_c05c m_toGeneratorSelfTransitionMode;   // CE hkEnum<enum hkbTransitionEffect::SelfTransitionMode,signed char>
    hkBool_CF m_justActivated;   // CF hkBool
    hkBool_D0 m_updateActiveNodes;   // D0 hkBool
    hkEnum_enum_hkbGeneratorTransitionEffect_Stage_s_8023 m_stage;   // D1 hkEnum<enum hkbGeneratorTransitionEffect::Stage,signed char>
};

hkbGeneratorTransitionEffect::hkbGeneratorTransitionEffect()
    : hkbTransitionEffect((hkbNodeType)0x31), m_transitionGenerator(), m_blendInDuration(0.0f), m_blendOutDuration(0.0f), m_syncToGeneratorStartTime(), m_timeInTransition(0.0f), m_duration(0.0f), m_effectiveBlendInDuration(0.0f), m_effectiveBlendOutDuration(0.0f), m_toGeneratorState(), m_echoTransitionGenerator(), m_toGeneratorSelfTransitionMode(), m_justActivated(), m_updateActiveNodes(), m_stage()
{
}
}   // namespace ns_hkbGeneratorTransitionEffect_ctor

// @f4 0x1418d3070  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:102
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbGeneratorTransitionEffect_ctor_2 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    hkbGeneratorSyncInfo* m_syncInfo;                           // +78
    uint64_t pad80;
};

// A generator that blends between two others during a transition.  src: PC_PDB_2019 (class name, field names and types)
class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode { SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0, SELF_TRANSITION_MODE_CONTINUE = 1, SELF_TRANSITION_MODE_RESET = 2, SELF_TRANSITION_MODE_BLEND = 3 };
    enum EventMode { EVENT_MODE_DEFAULT = 0, EVENT_MODE_PROCESS_ALL = 1, EVENT_MODE_IGNORE_FROM_GENERATOR = 2, EVENT_MODE_IGNORE_TO_GENERATOR = 3 };
protected:
    // src: PC_PDB_2019 (bound name)
    hkbTransitionEffect(const hkbTransitionEffect& te);
public:
    hkEnum<SelfTransitionMode, signed char> m_selfTransitionMode;  // +88
    hkEnum<EventMode, signed char> m_eventMode;                    // +89
    hkEnum<EventMode, signed char> m_defaultEventMode;             // +8A
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;             // +90
    hkbGenerator* m_fromGenerator;                                 // +98
    hkbGenerator* m_toGenerator;                                   // +A0
};

// Plays a generator during the transition.  src: PC_PDB_2019 (class name, field names and types of 0x1418d3070)
class hkbGeneratorTransitionEffect : public hkbTransitionEffect {
public:
    enum ChildState { CHILD_STATE_INACTIVE = 0, CHILD_STATE_ACTIVE = 1 };
    enum ToGeneratorState { STATE_INACTIVE = 0, STATE_READY_FOR_SET_LOCAL_TIME = 1, STATE_READY_FOR_APPLY_SELF_TRANSITION_MODE = 2, STATE_ACTIVE = 3 };
    enum Stage { STAGE_BLENDING_IN = 0, STAGE_PLAYING_TRANSITION_GENERATOR = 1, STAGE_BLENDING_OUT = 2 };

    // src: PC_PDB_2019 0x1418d3070
    hkbGeneratorTransitionEffect(const hkbGeneratorTransitionEffect& gte);

    hkRefPtr<hkbGenerator> m_transitionGenerator;                                // +A8
    float m_blendInDuration;                                                     // +B0
    float m_blendOutDuration;                                                    // +B4
    hkBool m_syncToGeneratorStartTime;                                           // +B8
    signed char m_childState[2];                                                 // +B9
    float m_timeInTransition;                                                    // +BC
    float m_duration;                                                            // +C0
    float m_effectiveBlendInDuration;                                            // +C4
    float m_effectiveBlendOutDuration;                                           // +C8
    hkEnum<ToGeneratorState, signed char> m_toGeneratorState;                    // +CC
    hkBool m_echoTransitionGenerator;                                            // +CD
    hkEnum<SelfTransitionMode, signed char> m_toGeneratorSelfTransitionMode;     // +CE
    hkBool m_justActivated;                                                      // +CF
    hkBool m_updateActiveNodes;                                                  // +D0
    hkEnum<Stage, signed char> m_stage;                                          // +D1
};

// src: PC_PDB_2019 0x1418d3070
hkbGeneratorTransitionEffect::hkbGeneratorTransitionEffect(const hkbGeneratorTransitionEffect& gte) :
    hkbTransitionEffect(gte), m_transitionGenerator(gte.m_transitionGenerator), m_blendInDuration(gte.m_blendInDuration),
    m_blendOutDuration(gte.m_blendOutDuration), m_syncToGeneratorStartTime(gte.m_syncToGeneratorStartTime),
    m_timeInTransition(0.0f), m_duration(0.0f), m_effectiveBlendInDuration(0.0f), m_effectiveBlendOutDuration(0.0f),
    m_toGeneratorState(STATE_INACTIVE), m_echoTransitionGenerator(false),
    m_toGeneratorSelfTransitionMode(static_cast<SelfTransitionMode>(-1)), m_justActivated(false),
    m_updateActiveNodes(false), m_stage(STAGE_BLENDING_IN)
{
}
}   // namespace ns_hkbGeneratorTransitionEffect_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1418d3130  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:117
namespace ns_hkbGeneratorTransitionEffect_dtor {
struct hkbGeneratorTransitionEffect;

struct hkbGeneratorTransitionEffect
{
    void* m0;
    uint8_t pad8[0x88];
    void* m90;
    uint8_t pad98[0x10];
    void* ma8;
};

extern unsigned char hkbGeneratorTransitionEffect_vftable[];
void hkbGenerator_dtor(void*);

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

void hkbGeneratorTransitionEffect_dtor(hkbGeneratorTransitionEffect* apArg1)
{
    apArg1->m0 = hkbGeneratorTransitionEffect_vftable;
    if ((&apArg1->ma8)[0] != 0)
    {
        HkRemoveReference((&apArg1->ma8)[0]);
    }
    apArg1->ma8 = 0;
    if ((&apArg1->m90)[0] != 0)
    {
        HkRemoveReference((&apArg1->m90)[0]);
    }
    apArg1->m90 = 0;
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbGeneratorTransitionEffect_dtor

// @f4 0x1418d3200  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:416
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkbGenerator : public hkReferencedObject
{
};

class hkbGeneratorTransitionEffect : public hkReferencedObject
{
public:
    void setTransitionGenerator(hkbGenerator* transitionGen);

    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk040;
    uint64_t m_nodeInfo;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_syncInfo;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t m_patchedBindingInfo_m_pntr;
    uint64_t m_fromGenerator;
    uint64_t m_toGenerator;
    hkRefPtr<hkbGenerator> m_transitionGenerator;
};

// src: PC_PDB_2019 0x1418d3200
void hkbGeneratorTransitionEffect::setTransitionGenerator(hkbGenerator* transitionGen)
{
    m_transitionGenerator = transitionGen;
}

// @f4 0x1418d34e0  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:285
namespace ns_hkbGeneratorTransitionEffect_deactivate {
struct hkbGeneratorTransitionEffect;

struct hkbGeneratorTransitionEffect
{
    uint8_t pad0[0xbc];
    int m_timeInTransition; // +0xbc
    int m_duration; // +0xc0
};


int hkbGeneratorTransitionEffect_deactivate(hkbGeneratorTransitionEffect* apArg1)
{
    apArg1->m_timeInTransition = apArg1->m_duration;
    return apArg1->m_duration;
}
}   // namespace ns_hkbGeneratorTransitionEffect_deactivate

// @f4 0x1418d3500  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:294
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hkbGeneratorTransitionEffect_getMaxNumChildren()
{
    return 3;
}

// @f4 0x1418d3510  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:300
namespace ns_hkbGeneratorTransitionEffect_getChildren {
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
class hkbTransitionEffect : public hkbGenerator {
protected:
    signed char m_selfTransitionMode, m_eventMode, m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator *m_fromGenerator, *m_toGenerator;
    int getEventMode();
};
class hkbGeneratorTransitionEffect : public hkbTransitionEffect {
    hkRefPtr<hkbGenerator> m_transitionGenerator;
    float m_blendInDuration, m_blendOutDuration;
    hkBool m_syncToGeneratorStartTime;
    signed char m_childState[2];
    float m_timeInTransition, m_duration, m_effectiveBlendInDuration, m_effectiveBlendOutDuration;
    signed char m_toGeneratorState;
    hkBool m_echoTransitionGenerator;
    signed char m_toGeneratorSelfTransitionMode;
    hkBool m_justActivated, m_updateActiveNodes;
    signed char m_stage;
public:
    virtual void getChildren(int, ChildrenInfo &);
};

// src: PC_PDB_2019 0x1418d3510
void hkbGeneratorTransitionEffect::getChildren(int flags, ChildrenInfo &childrenInfo) {
    if (m_stage != 1 && (flags & 1)) {
        childrenInfo.m_childInfos.setSize(2);
        bool ignoreFrom = getEventMode() == 2;
        if (m_stage == 0) {
            childrenInfo.m_childInfos[0].m_node = m_fromGenerator;
            childrenInfo.m_childInfos[1].m_node = m_transitionGenerator;
            m_childState[0] = 0;
            m_childState[1] = 1;
            childrenInfo.m_childInfos[0].m_ignoreEvents = ignoreFrom;
            childrenInfo.m_childInfos[1].m_ignoreEvents = false;
            childrenInfo.m_childInfos[0].m_stopped = false;
            childrenInfo.m_childInfos[1].m_stopped = false;
        } else {
            bool ignoreTo = getEventMode() == 3;
            bool reset = false;
            if (m_toGeneratorState == 2 && m_selfTransitionMode == 2) {
                reset = m_toGeneratorSelfTransitionMode != 1;
                m_toGeneratorState = 3;
            }
            childrenInfo.m_childInfos[0].m_node = m_toGenerator;
            childrenInfo.m_childInfos[1].m_node = m_transitionGenerator;
            m_childState[0] = 2;
            m_childState[1] = 1;
            childrenInfo.m_childInfos[0].m_reset = reset;
            childrenInfo.m_childInfos[1].m_reset = false;
            childrenInfo.m_childInfos[0].m_ignoreEvents = ignoreTo;
            childrenInfo.m_childInfos[1].m_ignoreEvents = ignoreFrom;
            return;
        }
    } else {
        childrenInfo.m_childInfos.setSize(1);
        childrenInfo.m_childInfos[0].m_node = m_transitionGenerator;
        m_childState[0] = 1;
        m_childState[1] = 3;
        if (!(flags & 1)) return;
        childrenInfo.m_childInfos[0].m_stopped = false;
    }
    int index = childrenInfo.m_childInfos.getSize();
    childrenInfo.m_childInfos.setSize(index + 1);
    childrenInfo.m_childInfos[index].m_node = m_toGenerator;
    childrenInfo.m_childInfos[index].m_stopped = true;
    childrenInfo.m_childInfos[index].m_ignoreEvents = false;
}
}   // namespace ns_hkbGeneratorTransitionEffect_getChildren

// @f4 0x1418d3840  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:396
extern void hkStringPtr_operator_assign_char(uint64_t, uint64_t);

uint8_t hkbGeneratorTransitionEffect_isValid(int64_t self,uint64_t character,uint64_t errorString)
{
  if (*(int64_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_transitionGenerator_m_pntr == 0) {
    hkStringPtr_operator_assign_char((uint64_t)(errorString), (uint64_t)("A child generator must be provided."));
    return 0;
  }
  return 1;
}

// @f4 0x1418d3880  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:426
namespace ns_hkbGeneratorTransitionEffect_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbGeneratorTransitionEffect_ctor(uint64_t, uint64_t);

void hkbGeneratorTransitionEffect_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd8));
  if (value1 == 0) {
    return;
  }
  hkbGeneratorTransitionEffect_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbGeneratorTransitionEffect_cloneNode

// @f4 0x1418d38d0  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:143
namespace ns_hkbGeneratorTransitionEffect_generate {
struct hkbContext;
struct hkbCharacter;
struct hkbCharacterSetup;

struct hkbContext
{
    hkbCharacter* m_character; // +0x0
};

struct hkbCharacter
{
    uint8_t pad0[0x78];
    hkbCharacterSetup* m_setup; // +0x78
};

class hkaSkeleton;
struct hkbCharacterSetup
{
    uint8_t pad0[0x20];
    hkaSkeleton* m_animationSkeleton; // +0x20
};

void hkbGeneratorTransitionEffectUtils_generateInternal(void*, void*);

void hkbGeneratorTransitionEffect_generate(void* apArg1, hkbContext* context)
{
    hkbGeneratorTransitionEffectUtils_generateInternal(apArg1, context->m_character->m_setup->m_animationSkeleton);
}
}   // namespace ns_hkbGeneratorTransitionEffect_generate

// @f4 0x1418d3b90  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:431
namespace ns_hkbGeneratorTransitionEffect_getFromGeneratorBlendOutTime {
struct hkbGeneratorTransitionEffect;

struct hkbGeneratorTransitionEffect
{
    uint8_t pad0[0xc4];
    float m_effectiveBlendInDuration; // +0xc4
};


float hkbGeneratorTransitionEffect_getFromGeneratorBlendOutTime(hkbGeneratorTransitionEffect* apArg1)
{
    return apArg1->m_effectiveBlendInDuration;
}
}   // namespace ns_hkbGeneratorTransitionEffect_getFromGeneratorBlendOutTime

// @f4 0x1418d3ba0  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:436
namespace ns_hkbGeneratorTransitionEffect_getToGeneratorBlendInTime {
struct hkbGeneratorTransitionEffect;

struct hkbGeneratorTransitionEffect
{
    uint8_t pad0[0xc8];
    float m_effectiveBlendOutDuration; // +0xc8
};


float hkbGeneratorTransitionEffect_getToGeneratorBlendInTime(hkbGeneratorTransitionEffect* apArg1)
{
    return apArg1->m_effectiveBlendOutDuration;
}
}   // namespace ns_hkbGeneratorTransitionEffect_getToGeneratorBlendInTime

// @f4 0x1418d3c60  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:441
// src: PC_PDB_2019 0x1418d3c60 (declaration types; members are read and written at byte offsets)

void hkbTransitionEffect_applySelfTransitionMode(uint8_t*, uint8_t*, uint8_t*, int32_t);
void hkbGeneratorTransitionEffectUtils_getCappedBlendInAndBlendOutDuration(uint8_t*, uint8_t*, uint8_t*);

void hkbGeneratorTransitionEffect_updateInternal(uint8_t* self, uint8_t* context)
{
    float h8;
    uint64_t h18[1];
    uint8_t t0;
    t0 = *(uint8_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_toGeneratorState_m_storage;
    if (((uint8_t)t0 == (uint8_t)0x0)) {
        hkbGeneratorTransitionEffectUtils_getCappedBlendInAndBlendOutDuration(self, ((uint8_t*)h18), (uint8_t*)&h8);
        if (!((((fields::hkbGeneratorTransitionEffect *)self)->m_duration - ((fields::hkbGeneratorTransitionEffect *)self)->m_timeInTransition) >= h8)) {
            *(uint8_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_toGeneratorState_m_storage = (uint8_t)0x1;
            *(uint8_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_updateActiveNodes_m_bool = (uint8_t)0x1;
            return;
        } else {
            return;
        }
    } else {
        if (((uint8_t)t0 == (uint8_t)0x2)) {
            if ((*(uint8_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_selfTransitionMode_m_storage != (uint8_t)t0)) {
                hkbTransitionEffect_applySelfTransitionMode(self, context, (uint8_t*)*(uint64_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_toGenerator, (int32_t)*(int8_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_toGeneratorSelfTransitionMode_m_storage);
                *(uint8_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_toGeneratorState_m_storage = (uint8_t)0x3;
                *(uint8_t *)&((fields::hkbGeneratorTransitionEffect *)self)->m_updateActiveNodes_m_bool = (uint8_t)0x1;
            }
        }
        return;
    }
}

// @f4 0x1418d3cf0  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.cpp:108
namespace ns_hkbGeneratorTransitionEffect_ctor_hkFinishLoadedObjectFlag {

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hkbNode();
    char pad08[0x3b];
    int8_t m_type;      // 0x43
    char pad44[0x0c];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo() throw();
    char pad00[0x40];
};
// Havok reference-counting pointer (default ctor nulls it).
template <class T> class hkRefPtr { public: hkRefPtr() throw() : m_pntr(0) {} T* m_pntr; };
class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag) throw() : hkbNode(flag) {}
    hkbGeneratorPartitionInfo m_partitionInfo;      // 0x50
};
class hkbTransitionEffect : public hkbGenerator
{
public:
    hkbTransitionEffect(hkFinishLoadedObjectFlag flag) throw() : hkbGenerator(flag) {}
    hkRefPtr<hkbGenerator> m_unk90;     // 0x90 (not serialized)
};

class hkbGeneratorTransitionEffect : public hkbTransitionEffect
{
public:
    hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag) throw();
    char pad98[0xd8 - 0x98];
};

// src: PC_PDB_2019 0x1418d3cf0
hkbGeneratorTransitionEffect::hkbGeneratorTransitionEffect(hkFinishLoadedObjectFlag flag) throw()
    : hkbTransitionEffect(flag)
{
    if (flag.m_finishing)
        m_type = 0x31;
}
}   // namespace ns_hkbGeneratorTransitionEffect_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418d3e00  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.h:176
struct HkbGeneratorSub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct HkbTransitionEffect
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    HkbGeneratorSub generatorSub;
    uint64_t unk90;
};

extern "C" {
    extern const void* const hkbGenerator_vftable[];
    extern const void* const hkbTransitionEffect_vftable[];
}

void hkbNode_ctor_hkFinishLoadedObjectFlag(HkbTransitionEffect* object);
void hkbGeneratorPartitionInfo_ctor(HkbGeneratorSub* sub);

HkbTransitionEffect* hkbTransitionEffect_ctor_hkFinishLoadedObjectFlag(HkbTransitionEffect* object)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(object);
    object->vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&object->generatorSub);
    const void*& vtableSlot = object->vtable;
    vtableSlot = hkbTransitionEffect_vftable;
    object->unk90 = 0;
    return object;
}

// @f4 0x1418d3e40
namespace ns_hkbTransitionEffect_dtor {
struct hkbTransitionEffect;

struct hkbTransitionEffect
{
    uint8_t pad0[0x90];
    void* m90; // +0x90
};

void hkbGenerator_dtor(void*);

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

void hkbTransitionEffect_dtor(hkbTransitionEffect* apArg1)
{
    if (apArg1->m90 != 0)
    {
        HkRemoveReference(apArg1->m90);
    }
    apArg1->m90 = 0;
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbTransitionEffect_dtor

// @f4 0x1418d3ea0  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.h:24
namespace ns_hkbGeneratorTransitionEffect_operator_new {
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

void hkbGeneratorTransitionEffect_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbGeneratorTransitionEffect_operator_new

// @f4 0x1418d3ed0  Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbGeneratorTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418d3f20  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.h:30
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418d3ff0
namespace ns_hkbGeneratorTransitionEffect_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbGeneratorTransitionEffect_dtor(void* self);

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
    hkbGeneratorTransitionEffect_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbGeneratorTransitionEffect_scalar_deleting_dtor

// @f4 0x1418d41a0  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.inl:277
namespace ns_hkbBehaviorGraph_getSyncInfoIsCloneIffIsTransitionEffect {
class hkbBehaviorGraph;
struct hkbGenerator;
struct Object2;

class hkbGeneratorSyncInfo;
struct hkbGenerator
{
    uint8_t pad0[0x43];
    unsigned char m_type; // +0x43
    uint8_t pad44[0x34];
    hkbGeneratorSyncInfo* m_syncInfo; // +0x78
};

struct Object2
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

Object2* hkbBehaviorGraph_getNodeClone(void*, hkbGenerator*);

void* hkbBehaviorGraph_getSyncInfoIsCloneIffIsTransitionEffect(void* apArg1, hkbGenerator* gen)
{
    if (((unsigned char)(gen->m_type - 0x30)) <= 0xf)
    {
        return gen->m_syncInfo;
    }
    return (hkbBehaviorGraph_getNodeClone(apArg1, gen))->m78;
}
}   // namespace ns_hkbBehaviorGraph_getSyncInfoIsCloneIffIsTransitionEffect

// @f4 0x1418d41d0  Havok/behavior/behavior/transitioneffect/hkbTransitionEffect.h:84
class hkbStateMachine;

// src: PC_PDB_2019 (hkbTransitionEffect), 168 bytes
class hkbTransitionEffect {
public:
    virtual void setParentStateMachine(const hkbContext& context, const hkbStateMachine& parentStateMachine);
};

// The base transition effect has no parent state machine to register with.
// src: PC_PDB_2019 0x1418d41d0
void hkbTransitionEffect::setParentStateMachine(const hkbContext& context, const hkbStateMachine& parentStateMachine)
{
}
