// Functions of Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "fields/hkbHoldFromBlendingTransitionEffect.h"

// @f4 0x141f51160  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:20
namespace ns_hkbHoldFromBlendingTransitionEffect_ctor {
struct hkbHoldFromBlendingTransitionEffect;

class hkQsTransformf;
class hkaSkeleton;
struct hkbHoldFromBlendingTransitionEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    hkQsTransformf* m_heldFromPose; // +0x140
    int m_heldFromPoseSize; // +0x148
    uint8_t pad14c[0x34];
    hkaSkeleton* m_heldFromSkeleton; // +0x180
};

extern unsigned char hkbHoldFromBlendingTransitionEffect_vftable[];
void hkbBlendingTransitionEffect_ctor(void*);

void* hkbHoldFromBlendingTransitionEffect_ctor(hkbHoldFromBlendingTransitionEffect* apArg1)
{
    hkbBlendingTransitionEffect_ctor(apArg1);
    apArg1->m0 = hkbHoldFromBlendingTransitionEffect_vftable;
    apArg1->m_heldFromPose = 0;
    apArg1->m_heldFromPoseSize = 0;
    apArg1->m_heldFromSkeleton = 0;
    return apArg1;
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_ctor

// @f4 0x141f511a0  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:28
namespace ns_hkbHoldFromBlendingTransitionEffect_ctor_2 {
struct hkbHoldFromBlendingTransitionEffect;

class hkQsTransformf;
class hkaSkeleton;
struct hkbHoldFromBlendingTransitionEffect
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    hkQsTransformf* m_heldFromPose; // +0x140
    int m_heldFromPoseSize; // +0x148
    uint8_t pad14c[0x34];
    hkaSkeleton* m_heldFromSkeleton; // +0x180
};

extern unsigned char hkbHoldFromBlendingTransitionEffect_vftable[];
void hkbBlendingTransitionEffect_ctor_2(void*);

void* hkbHoldFromBlendingTransitionEffect_ctor_2(hkbHoldFromBlendingTransitionEffect* apArg1)
{
    hkbBlendingTransitionEffect_ctor_2(apArg1);
    apArg1->m0 = hkbHoldFromBlendingTransitionEffect_vftable;
    apArg1->m_heldFromPose = 0;
    apArg1->m_heldFromPoseSize = 0;
    apArg1->m_heldFromSkeleton = 0;
    return apArg1;
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_ctor_2

// @f4 0x141f511e0  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:32
namespace ns_hkbHoldFromBlendingTransitionEffect_activate {
struct hkbHoldFromBlendingTransitionEffect;

class hkaSkeleton;
struct hkbHoldFromBlendingTransitionEffect
{
    uint8_t pad0[0x180];
    hkaSkeleton* m_heldFromSkeleton; // +0x180
};

void hkbBlendingTransitionEffect_activate(void*);

void hkbHoldFromBlendingTransitionEffect_activate(hkbHoldFromBlendingTransitionEffect* apArg1)
{
    hkbBlendingTransitionEffect_activate(apArg1);
    apArg1->m_heldFromSkeleton = 0;
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_activate

// @f4 0x141f51210  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:125
void hkbBlendingTransitionEffect_update();

void hkbHoldFromBlendingTransitionEffect_update(void)
{
    hkbBlendingTransitionEffect_update();
    return;
}

// @f4 0x141f51220  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:130
namespace ns_hkbHoldFromBlendingTransitionEffect_deactivate {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_easyFree(uint64_t, uint64_t);

void hkbHoldFromBlendingTransitionEffect_deactivate(int64_t self)
{
  uint64_t heldFromPose;
  int64_t value2;

  heldFromPose = *(uint64_t *)&((fields::hkbHoldFromBlendingTransitionEffect *)self)->m_heldFromPose;
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_easyFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(heldFromPose));
  *(uint64_t *)&((fields::hkbHoldFromBlendingTransitionEffect *)self)->m_heldFromPose = 0;
  *(uint32_t *)&((fields::hkbHoldFromBlendingTransitionEffect *)self)->m_heldFromPoseSize = 0;
  return;
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_deactivate

// @f4 0x141f51270  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:138
namespace ns_hkbHoldFromBlendingTransitionEffect_getChildren {
class hkbNode;
struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
  hkbNodeChildInfo()
      : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false),
        m_stopped(false) {}
};
struct ChildrenInfo {
  hkArray<hkbNodeChildInfo> &m_childInfos;
};
class hkbTransitionEffect;
extern int hkbTransitionEffect_getEventMode(hkbTransitionEffect *self);
struct hkbHoldFromBlendingTransitionEffect {
  char m_pad0[0x98];
  hkbNode *m_fromGenerator;
  hkbNode *m_toGenerator;
  char m_pad1[0xb0 - 0xa8];
  hkUint16 m_flags;
  char m_pad2[0x138 - 0xb2];
  hkInt8 m_endMode;
};
// src: PC_PDB_2019 0x141f51270
void hkbHoldFromBlendingTransitionEffect_getChildren(hkbHoldFromBlendingTransitionEffect *self, int flags, ChildrenInfo &childrenInfo) {
  if (flags & 1) {
    childrenInfo.m_childInfos.setSize(1);
    childrenInfo.m_childInfos[0].m_node = self->m_toGenerator;
    childrenInfo.m_childInfos[0].m_reset = self->m_endMode == 2;
  }
  if (self->m_fromGenerator != self->m_toGenerator && (self->m_flags & 2)) {
    childrenInfo.m_childInfos[0].m_syncToParent = true;
  }
  bool ignoreEvents = hkbTransitionEffect_getEventMode((hkbTransitionEffect *)self) == 3;
  if (ignoreEvents) {
    if (self->m_fromGenerator == self->m_toGenerator) {
      childrenInfo.m_childInfos[0].m_ignoreEvents = false;
    } else {
      childrenInfo.m_childInfos[0].m_ignoreEvents = ignoreEvents;
    }
  }
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_getChildren

// @f4 0x141f513b0  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:171
namespace ns_hkbHoldFromBlendingTransitionEffect_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbHoldFromBlendingTransitionEffect_ctor_2(uint64_t, uint64_t);

void hkbHoldFromBlendingTransitionEffect_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(400));
  if (value1 == 0) {
    return;
  }
  hkbHoldFromBlendingTransitionEffect_ctor_2((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_cloneNode

// @f4 0x141f51780  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:105
namespace ns_hkbHoldFromBlendingTransitionEffect_updateSync {
// src: PC_PDB_2019 0x141f51780

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern uint32_t hkMemoryRouter_s_memoryRouter;


struct hkThreadMemory {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heapAllocator;
};

struct hkbGeneratorSyncInfo {
    uint8_t pad00[0x8e];
    bool m_isCyclic;
    uint8_t pad8f[0x19];
};

struct hkbNode {
    uint8_t pad00[0x43];
    uint8_t m_type;
    uint8_t pad44[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
};

struct hkbBehaviorGraph {
    uint8_t pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

struct hkbContext {
    hkbBehaviorGraph* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

extern hkbGeneratorSyncInfo* hkbGeneratorSyncInfo_ctor(hkbGeneratorSyncInfo* info);
extern hkbNode* hkbBehaviorGraph_getNodeClone(const hkbBehaviorGraph* behavior, hkbNode* node);
extern void hkString_memCpy(void* dst, const void* src, int32_t size);

class hkbBlendingTransitionEffect {
public:
    virtual void updateSync(const hkbContext& context);
    uint8_t pad08[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;
    uint8_t pad80[0x20];
    hkbNode* m_toGenerator;
    float m_timeRemaining;
};

extern void hkbBlendingTransitionEffect_updateTimeRemaining(hkbBlendingTransitionEffect* self, float timeRemaining, const hkbGeneratorSyncInfo& syncInfo);

class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect {
public:
    virtual void updateSync(const hkbContext& context);
};

void hkbHoldFromBlendingTransitionEffect::updateSync(const hkbContext& context) {
    hkbBehaviorGraph* behavior = context.m_rootBehavior;
    if (!behavior) {
        behavior = context.m_character->m_behaviorGraph;
    }

    if (!m_syncInfo) {
        hkThreadMemory* tls = static_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* mem = tls->m_heapAllocator->blockAlloc(sizeof(hkbGeneratorSyncInfo));
        m_syncInfo = mem ? hkbGeneratorSyncInfo_ctor(static_cast<hkbGeneratorSyncInfo*>(mem)) : nullptr;
    }

    hkbNode* toGen = m_toGenerator;
    hkbGeneratorSyncInfo* dst = m_syncInfo;
    hkbGeneratorSyncInfo* src;
    if (static_cast<uint8_t>(toGen->m_type - 0x30) <= 0x0f) {
        src = toGen->m_syncInfo;
    } else {
        src = hkbBehaviorGraph_getNodeClone(behavior, toGen)->m_syncInfo;
    }

    hkString_memCpy(dst, src, sizeof(hkbGeneratorSyncInfo));
    dst->m_isCyclic = false;
    hkbBlendingTransitionEffect_updateTimeRemaining(this, m_timeRemaining, *dst);
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_updateSync

// @f4 0x141f51840  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.cpp:118
namespace ns_hkbHoldFromBlendingTransitionEffect_computePartitionInfo {
struct StackObj20
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
};

struct hkbHoldFromBlendingTransitionEffect;

struct hkbHoldFromBlendingTransitionEffect
{
    uint8_t pad0[0x50];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m_partitionInfo_m_partitionMask; // +0x70
    int m74; // +0x74
};

void hkbGeneratorPartitionInfo_ctor(void*);

int hkbHoldFromBlendingTransitionEffect_computePartitionInfo(hkbHoldFromBlendingTransitionEffect* apArg1)
{
    StackObj20 partitionInfo;
    hkbGeneratorPartitionInfo_ctor(&partitionInfo);
    apArg1->m50 = partitionInfo.m0;
    apArg1->m54 = partitionInfo.m4;
    apArg1->m58 = partitionInfo.m8;
    apArg1->m5c = partitionInfo.mc;
    apArg1->m60 = partitionInfo.m10;
    apArg1->m64 = partitionInfo.m14;
    apArg1->m68 = partitionInfo.m18;
    apArg1->m6c = partitionInfo.m1c;
    apArg1->m_partitionInfo_m_partitionMask = partitionInfo.m20;
    apArg1->m74 = partitionInfo.m24;
    return partitionInfo.m24;
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_computePartitionInfo

// @f4 0x141f518a0  Havok/behavior/utilities/transitioneffect/blending/holdfrom/hkbHoldFromBlendingTransitionEffect.h:24
namespace ns_hkbHoldFromBlendingTransitionEffect_operator_new {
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

void hkbHoldFromBlendingTransitionEffect_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbHoldFromBlendingTransitionEffect_operator_new
