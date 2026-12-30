// Functions of Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "havok_base.h"

// @f4 0x141ecc500  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:34
namespace ns_hkbBlendingTransitionEffect_ctor {
// src: PC_PDB_2019 0x141ecc500
// hkbBlendingTransitionEffect::hkbBlendingTransitionEffect

enum hkbNodeType {
    HKB_NODE_TYPE_TRANSITION_EFFECT = 0x30
};

class hkbTransitionEffect {
public:
    virtual ~hkbTransitionEffect();
    hkbTransitionEffect(hkbNodeType type) throw();
    char m_pad[168 - 8];
};

__declspec(align(16)) struct hkVector4f {
    hkVector4f() {}
    float x, y, z, w;
};





class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    virtual ~hkbBlendingTransitionEffect();
    hkbBlendingTransitionEffect() throw();

    float m_duration;
    float m_toGeneratorStartTimeFraction;
    uint16_t m_flags;
    int8_t m_endMode;
    int8_t m_blendCurve;
    int16_t m_alignmentBone;

    hkVector4f m_fromPos;
    hkQuaternionf m_fromRot;
    hkVector4f m_toPos;
    hkQuaternionf m_toRot;
    hkVector4f m_lastPos;
    hkQuaternionf m_lastRot;

    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;

    float m_timeRemaining;
    float m_timeInTransition;
    int8_t m_toGeneratorSelfTranstitionMode;
    hkBool m_initializeCharacterPose;
    hkBool m_alignThisFrame;
    hkBool m_alignmentFinished;
};

// src: PC_PDB_2019 0x141ecc500
hkbBlendingTransitionEffect::hkbBlendingTransitionEffect() throw()
    : hkbTransitionEffect(static_cast<hkbNodeType>(0x30))
    , m_duration(0.0f)
    , m_toGeneratorStartTimeFraction(0.0f)
    , m_flags(0)
    , m_endMode(0)
    , m_blendCurve(0)
    , m_alignmentBone(-1)
    , m_characterPoseAtBeginningOfTransition()
    , m_timeRemaining(0.0f)
    , m_timeInTransition(0.0f)
    , m_toGeneratorSelfTranstitionMode(-1)
    , m_initializeCharacterPose(false)
    , m_alignThisFrame(false)
{
}
}   // namespace ns_hkbBlendingTransitionEffect_ctor

// @f4 0x141ecc580  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:76
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbBlendingTransitionEffect_ctor_2 {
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
// Blend curve shapes.  src: PC_PDB_2019 (class name)
class hkbBlendCurveUtils {
public:
    enum BlendCurve { BLEND_CURVE_SMOOTH = 0, BLEND_CURVE_LINEAR = 1, BLEND_CURVE_LINEAR_TO_SMOOTH = 2, BLEND_CURVE_SMOOTH_TO_LINEAR = 3 };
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

// Blends from one generator to the other over a time.  src: PC_PDB_2019 (class name, field names and types of 0x141ecc580)
class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    enum FlagBits { FLAG_NONE = 0, FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1, FLAG_SYNC = 2, FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4 };
    enum EndMode { END_MODE_NONE = 0, END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1, END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2 };

    // src: PC_PDB_2019 0x141ecc580
    hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte);

    float m_duration;                                                        // +A8
    float m_toGeneratorStartTimeFraction;                                    // +AC
    hkFlags<FlagBits, unsigned short> m_flags;                               // +B0
    hkEnum<EndMode, signed char> m_endMode;                                  // +B2
    hkEnum<hkbBlendCurveUtils::BlendCurve, signed char> m_blendCurve;        // +B3
    short m_alignmentBone;                                                   // +B4
    hkVector4f m_fromPos;                                                    // +C0
    hkQuaternionf m_fromRot;                                                 // +D0
    hkVector4f m_toPos;                                                      // +E0
    hkQuaternionf m_toRot;                                                   // +F0
    hkVector4f m_lastPos;                                                    // +100
    hkQuaternionf m_lastRot;                                                 // +110
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;  // +120
    float m_timeRemaining;                                                   // +130
    float m_timeInTransition;                                                // +134
    hkEnum<SelfTransitionMode, signed char> m_toGeneratorSelfTranstitionMode;  // +138
    hkBool m_initializeCharacterPose;                                        // +139
    hkBool m_alignThisFrame;                                                 // +13A
    hkBool m_alignmentFinished;                                              // +13B
};

// src: PC_PDB_2019 0x141ecc580
hkbBlendingTransitionEffect::hkbBlendingTransitionEffect(const hkbBlendingTransitionEffect& bte) :
    hkbTransitionEffect(bte), m_duration(bte.m_duration), m_toGeneratorStartTimeFraction(bte.m_toGeneratorStartTimeFraction),
    m_flags(bte.m_flags), m_endMode(bte.m_endMode), m_blendCurve(bte.m_blendCurve), m_alignmentBone(bte.m_alignmentBone),
    m_timeRemaining(0.0f), m_timeInTransition(0.0f), m_toGeneratorSelfTranstitionMode(static_cast<SelfTransitionMode>(-1)),
    m_initializeCharacterPose(false), m_alignThisFrame(false)
{
}
}   // namespace ns_hkbBlendingTransitionEffect_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ecc630  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:50
namespace ns_hkbBlendingTransitionEffect_ctor_float {
struct hkbBlendingTransitionEffect;

class hkQsTransformf;
struct hkbBlendingTransitionEffect
{
    void* m0; // +0x0
    char pad8[0xa0];
    float m_duration; // +0xa8
    int32_t m_toGeneratorStartTimeFraction; // +0xac
    short m_flags; // +0xb0
    uint8_t m_endMode; // +0xb2
    unsigned char m_blendCurve; // +0xb3
    int16_t m_alignmentBone; // +0xb4
    uint8_t padb6[0x6a];
    hkQsTransformf* m_characterPoseAtBeginningOfTransition_m_data; // +0x120
    int m_characterPoseAtBeginningOfTransition_m_size; // +0x128
    unsigned int m_characterPoseAtBeginningOfTransition_m_capacityAndFlags; // +0x12c
    void* m130; // +0x130
    uint8_t m_toGeneratorSelfTranstitionMode;
    uint8_t m_initializeCharacterPose; // +0x138
    unsigned char m_alignThisFrame; // +0x13a
};

extern uint8_t hkbBlendingTransitionEffect_vftable[];
void hkbTransitionEffect_ctor_hkbNodeType(void*, unsigned int, uint16_t, int) throw();
void* hkbBlendingTransitionEffect_ctor_float(hkbBlendingTransitionEffect* __restrict apArg1, float duration, unsigned short flags, int endMode)
{
    hkbTransitionEffect_ctor_hkbNodeType(apArg1, 0x30, flags, endMode);
    apArg1->m_duration = duration;
    apArg1->m0 = hkbBlendingTransitionEffect_vftable;
    (&apArg1->m_toGeneratorStartTimeFraction)[0] = 0;
    apArg1->m_flags = flags;
    (&apArg1->m_endMode)[0] = endMode;
    apArg1->m_blendCurve = 0;
    (&apArg1->m_alignmentBone)[0] = 0xffffu;
    apArg1->m_characterPoseAtBeginningOfTransition_m_data = 0;
    apArg1->m_characterPoseAtBeginningOfTransition_m_size = 0;
    apArg1->m_characterPoseAtBeginningOfTransition_m_capacityAndFlags = 0x80000000;
    (&apArg1->m130)[0] = 0;
    apArg1->m_toGeneratorSelfTranstitionMode = 0xff; (&apArg1->m_initializeCharacterPose)[0] = 0x0;
    (&apArg1->m_alignThisFrame)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbBlendingTransitionEffect_ctor_float

// @f4 0x141ecc6e0  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:80
namespace ns_hkbBlendingTransitionEffect_activate {
struct hkbBlendingTransitionEffect;
struct hkbContext;
struct hkbCharacter;
struct hkbProjectData;

class hkbGenerator;
struct hkbBlendingTransitionEffect
{
    uint8_t pad0[0x8a];
    unsigned char m_defaultEventMode; // +0x8a
    uint8_t pad8b[0x15];
    hkbGenerator* m_toGenerator; // +0xa0
    int m_duration; // +0xa8
    uint8_t padac[0x84];
    float m_timeRemaining; // +0x130
    int m_timeInTransition; // +0x134
    unsigned char m_toGeneratorSelfTranstitionMode; // +0x138
    uint8_t pad139[0x1];
    uint8_t m_alignThisFrame;
    uint8_t m_alignmentFinished; // +0x13a
};

struct hkbContext
{
    hkbCharacter* m_character; // +0x0
};

struct hkbCharacter
{
    uint8_t pad0[0x88];
    hkbProjectData* m_projectData; // +0x88
};

struct hkbProjectData
{
    uint8_t pad0[0x28];
    unsigned char m_defaultEventMode; // +0x28
};

unsigned char hkbTransitionEffect_computeSelfTransitionMode(float, void*, void*);

void hkbBlendingTransitionEffect_activate(hkbBlendingTransitionEffect* apArg1, hkbContext* context)
{
    apArg1->m_alignThisFrame = 0x1; apArg1->m_alignmentFinished = 0x0;
    if (1.1920929e-07f > (&apArg1->m_timeRemaining)[0])
    {
        int value = apArg1->m_duration;
        void* value2 = apArg1->m_toGenerator;
        apArg1->m_timeInTransition = 0;
        (*(int*)&apArg1->m_timeRemaining) = value;
        apArg1->m_toGeneratorSelfTranstitionMode = hkbTransitionEffect_computeSelfTransitionMode(1.1920929e-07f, context, value2);
    }
    apArg1->m_defaultEventMode = context->m_character->m_projectData->m_defaultEventMode;
}
}   // namespace ns_hkbBlendingTransitionEffect_activate

// @f4 0x141ecc760  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:338
void hkbBlendingTransitionEffect_update_hkbGenerator(void*, void*, void*, void*);

void hkbBlendingTransitionEffect_update(void* apArg1, void* apArg2, void* apArg3)
{
    hkbBlendingTransitionEffect_update_hkbGenerator(apArg1, apArg2, apArg3, apArg1);
}

// @f4 0x141ecc770  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:380
namespace ns_hkbBlendingTransitionEffect_deactivate {
struct hkbBlendingTransitionEffect;

struct hkbBlendingTransitionEffect
{
    uint8_t pad0[0x128];
    int m_characterPoseAtBeginningOfTransition_m_size; // +0x128
    uint8_t pad12c[0x4];
    int m_timeRemaining; // +0x130
    uint8_t pad134[0x5];
    unsigned char m_initializeCharacterPose; // +0x139
};


int hkbBlendingTransitionEffect_deactivate(hkbBlendingTransitionEffect* apArg1)
{
    apArg1->m_timeRemaining = 0;
    apArg1->m_characterPoseAtBeginningOfTransition_m_size = 0;
    apArg1->m_initializeCharacterPose = 0;
    return 0;
}
}   // namespace ns_hkbBlendingTransitionEffect_deactivate

// @f4 0x141ecc790  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:393
namespace ns_hkbBlendingTransitionEffect_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
    void* m_node;
    hkbNode* m_syncInfo;
    bool m_ignoreEvents;
    bool m_isSync;
    bool m_isEcho;
    hkUint8 m_flags;

    __forceinline hkbNodeChildInfo()
        : m_node(0)
        , m_syncInfo(0)
        , m_ignoreEvents(false)
        , m_isSync(false)
        , m_isEcho(false)
        , m_flags(0)
    {}
};

class hkbGenerator;
class hkbTransitionEffect {
protected:
    int getEventMode();
public:
    hkUint8 m_header[0x98];
    void* m_fromGenerator;
    void* m_toGenerator;
    hkUint8 m_mid[0x8];
    hkUint8 m_flags;
    hkUint8 m_tail[0x87];
    hkUint8 m_selfTransitionMode;

    void getChildren(int flags, hkArray<hkbNodeChildInfo>** outPtr);
};

struct hkChildArray : public hkArray<hkbNodeChildInfo> {
    __forceinline void setSizeExact(int n) {
        if (this->getCapacity() < n) {
            int cap2 = 2 * this->getCapacity();
            int newCap = (cap2 > n) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator().get(this), this, newCap, (int)sizeof(hkbNodeChildInfo));
        }
        int curSize = this->m_size;
        hkbNodeChildInfo* p = this->m_data + curSize;
        int count = n - curSize;
        for (int i = 0; i < count; ++i) {
            new (p + i) hkbNodeChildInfo();
        }
        this->m_size = n;
    }
};

void hkbTransitionEffect::getChildren(int flags, hkArray<hkbNodeChildInfo>** childrenInfo) {
    if ((flags & 1) == 0) {
        return;
    }

    static_cast<hkChildArray*>(*childrenInfo)->setSizeExact(1);
    (**childrenInfo)[0].m_node = m_toGenerator;
    (**childrenInfo)[0].m_isSync = (m_selfTransitionMode == 2);

    if (m_fromGenerator != m_toGenerator) {
        static_cast<hkChildArray*>(*childrenInfo)->setSizeExact(2);
        (**childrenInfo)[1].m_node = m_fromGenerator;
        (**childrenInfo)[1].m_isSync = false;
        if (m_flags & 2) {
            (**childrenInfo)[0].m_isEcho = true;
            (**childrenInfo)[1].m_isEcho = true;
        }
    }

    int eventMode = getEventMode();
    bool ignoreFrom = (eventMode == 2);
    bool ignoreTo = (eventMode == 3);
    if (ignoreFrom || ignoreTo) {
        if (m_fromGenerator != m_toGenerator) {
            (**childrenInfo)[0].m_ignoreEvents = ignoreTo;
            (**childrenInfo)[1].m_ignoreEvents = ignoreFrom;
        } else {
            (**childrenInfo)[0].m_ignoreEvents = false;
        }
    }
}
}   // namespace ns_hkbBlendingTransitionEffect_getChildren

// @f4 0x141ecc990  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:463
namespace ns_hkbBlendingTransitionEffect_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbBlendingTransitionEffect_ctor_2(uint64_t, uint64_t);

void hkbBlendingTransitionEffect_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x140));
  if (value1 == 0) {
    return;
  }
  hkbBlendingTransitionEffect_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbBlendingTransitionEffect_cloneNode

// @f4 0x141ecca50  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:119
namespace ns_hkbBlendingTransitionEffect_canRecycleOutput {
struct hkbBlendingTransitionEffect;

class hkbGenerator;
struct hkbBlendingTransitionEffect
{
    uint8_t pad0[0x98];
    hkbGenerator* m_fromGenerator; // +0x98
    hkbGenerator* m_toGenerator; // +0xa0
};


bool hkbBlendingTransitionEffect_canRecycleOutput(const hkbBlendingTransitionEffect* apArg1)
{
    return (apArg1->m_fromGenerator == apArg1->m_toGenerator);
}
}   // namespace ns_hkbBlendingTransitionEffect_canRecycleOutput

// @f4 0x141ecca70  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:125
void hkbBlendingTransitionEffect_updateSync_hkbGenerator(void*, void*, void*);

void hkbBlendingTransitionEffect_updateSync(void* apArg1, void* apArg2)
{
    hkbBlendingTransitionEffect_updateSync_hkbGenerator(apArg1, apArg2, apArg1);
}

// @f4 0x141eccad0  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:468
namespace ns_hkbBlendingTransitionEffect_getFromGeneratorBlendOutTime {
struct hkbBlendingTransitionEffect;

struct hkbBlendingTransitionEffect
{
    uint8_t pad0[0xa8];
    float m_duration; // +0xa8
};


float hkbBlendingTransitionEffect_getFromGeneratorBlendOutTime(hkbBlendingTransitionEffect* apArg1)
{
    return apArg1->m_duration;
}
}   // namespace ns_hkbBlendingTransitionEffect_getFromGeneratorBlendOutTime

// @f4 0x141eccae0  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:473
namespace ns_hkbBlendingTransitionEffect_getToGeneratorBlendInTime {
struct hkbBlendingTransitionEffect;

struct hkbBlendingTransitionEffect
{
    uint8_t pad0[0xa8];
    float m_duration; // +0xa8
};


float hkbBlendingTransitionEffect_getToGeneratorBlendInTime(hkbBlendingTransitionEffect* apArg1)
{
    return apArg1->m_duration;
}
}   // namespace ns_hkbBlendingTransitionEffect_getToGeneratorBlendInTime

// @f4 0x141ecd830  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:282
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hkbBlendingTransitionEffect_useFromGeneratorToSyncOnly()
{
    return false;
}

// @f4 0x141ecd840  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:287
// addr: 0x141ecd840
// src: reasoned

struct Item
{
    uint8_t pad00[0x43];
    uint8_t kind;
    uint8_t pad44[0x34];
    void* result;
};

struct Context
{
    uint8_t pad00[0x98];
    Item* item;
};

extern "C" void* hkbBehaviorGraph_getNodeClone(void* graph, void* node);

void* hkbBlendingTransitionEffect_getFromGeneratorSyncInfo(Context* context, void* graph)
{
    Item* item = context->item;
    uint8_t d = item->kind - 0x30;
    return d <= 0xf ? item->result : ((Item*)hkbBehaviorGraph_getNodeClone(graph, item))->result;
}

// @f4 0x141ecd880  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:293
namespace ns_hkbBlendingTransitionEffect_getTransitionDuration {
struct hkbBlendingTransitionEffect;

struct hkbBlendingTransitionEffect
{
    uint8_t pad0[0xa8];
    float m_duration; // +0xa8
};


float hkbBlendingTransitionEffect_getTransitionDuration(const hkbBlendingTransitionEffect* apArg1)
{
    return apArg1->m_duration;
}
}   // namespace ns_hkbBlendingTransitionEffect_getTransitionDuration

// @f4 0x141ecd890  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.cpp:55
namespace ns_hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag {
struct hkbBlendingTransitionEffect
{
    void* vtable;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t m_cloneState;
    uint8_t m_type;
    uint32_t unk44;
    uint64_t m_nodeInfo;
    uint64_t partitionInfo;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t m_patchedBindingInfo;
    uint64_t m_fromGenerator;
    uint64_t m_toGenerator;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t m_characterPoseAtBeginningOfTransition_m_data;
    uint32_t m_characterPoseAtBeginningOfTransition_m_size;
    uint32_t m_characterPoseAtBeginningOfTransition_m_capacityAndFlags;
    uint64_t unk130;
    uint64_t unk138;
};

struct hkFinishLoadedObjectFlag
{
    uint32_t m_finishing;
};

extern uint8_t hkbGenerator_vftable[];
extern uint8_t hkbBlendingTransitionEffect_vftable[];

extern "C" void hkbNode_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t flag);
extern "C" void hkbGeneratorPartitionInfo_ctor(void* partitionInfo);

// src: PC_PDB_2019 0x141ecd890
hkbBlendingTransitionEffect* hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(hkbBlendingTransitionEffect* self, hkFinishLoadedObjectFlag flag)
{
    hkbNode_ctor_hkFinishLoadedObjectFlag(self, flag.m_finishing);

    self->vtable = hkbGenerator_vftable;
    hkbGeneratorPartitionInfo_ctor(&self->partitionInfo);

    self->m_patchedBindingInfo = 0;
    (&self->vtable)[0] = hkbBlendingTransitionEffect_vftable;
    self->m_characterPoseAtBeginningOfTransition_m_data = 0;
    self->m_characterPoseAtBeginningOfTransition_m_size = 0;
    self->m_characterPoseAtBeginningOfTransition_m_capacityAndFlags = 0x80000000;

    if (flag.m_finishing != 0)
        self->m_type = 0x30;

    return self;
}
}   // namespace ns_hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ecd950  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.h:25
namespace ns_hkbBlendingTransitionEffect_operator_new {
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

void hkbBlendingTransitionEffect_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBlendingTransitionEffect_operator_new

// @f4 0x141ecd980  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffect.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBlendingTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ecd9e0
namespace ns_hkbBlendingTransitionEffect_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlendingTransitionEffect_dtor(void* self);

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
    hkbBlendingTransitionEffect_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x140 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBlendingTransitionEffect_scalar_deleting_dtor
