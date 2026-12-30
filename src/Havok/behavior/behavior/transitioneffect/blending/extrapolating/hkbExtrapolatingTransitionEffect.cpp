// Functions of Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "hkbContext.h"

// @f4 0x141ed55f0  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:48
namespace ns_hkbExtrapolatingTransitionEffect_activate {
class hkbContext;

class hkbBlendingTransitionEffect
{
public:
    virtual void activate(hkbContext const& context);
    unsigned char m_pad[0x2a0 - 8];
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    virtual void activate(hkbContext const& context);

    float m_toGeneratorDuration;
    bool m_isFromGeneratorActive;
    bool m_gotPose;
    bool m_gotAdditivePose;
};

// src: PC_PDB_2019 0x141ed55f0
void hkbExtrapolatingTransitionEffect::activate(hkbContext const& context)
{
    hkbBlendingTransitionEffect::activate(context);
    m_toGeneratorDuration = 0.0f;
    m_isFromGeneratorActive = true;
    m_gotPose = false;
    m_gotAdditivePose = false;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_activate

// @f4 0x141ed5630  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:262
namespace ns_hkbExtrapolatingTransitionEffect_update {
struct hkbExtrapolatingTransitionEffect
{
    uint8_t unk000[0x130];
    float unk130;
    uint8_t unk134[0x288 - 0x134];
    int unk288;
    uint8_t unk28c[0x2a4 - 0x28c];
    uint8_t unk2a4;
};

class hkbCharacter;
class hkbBehaviorGraph;

void hkbBlendingTransitionEffect_update(hkbExtrapolatingTransitionEffect* source, hkbContext* target);
void hkbBehaviorGraph_requestUpdateActiveNodes(void* context, hkbContext* target, hkbExtrapolatingTransitionEffect* source, bool flag);

static inline void* GetContext(hkbContext* target)
{
    void* context = target->m_rootBehavior;
    if (context == 0)
        context = *(void**)(*(uintptr_t*)target + 0x80);
    return context;
}

void hkbExtrapolatingTransitionEffect_update(hkbExtrapolatingTransitionEffect* source, hkbContext* context)
{
    hkbBlendingTransitionEffect_update(source, context);

    hkbBehaviorGraph_requestUpdateActiveNodes(GetContext(context), context, source,
                  source->unk2a4 != 0 && (source->unk288 > 0 || 0.0f > source->unk130));
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_update

// @f4 0x141ed56a0  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:330
namespace ns_hkbExtrapolatingTransitionEffect_deactivate {
struct hkQsTransformf {
    uint8_t data[0x30];
};

struct hkMemoryAllocator {
    virtual void f0() {}
    virtual void blockAlloc() {}
    virtual void blockFree() {}
    virtual void bufAlloc() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkbBlendingTransitionEffect_deactivate(void*, void*);

struct hkArray {
    hkQsTransformf* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(hkQsTransformf));
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct hkbExtrapolatingTransitionEffect {
    uint8_t pad0[0x270];
    hkArray arr1;
    hkArray arr2;

    void hkbExtrapolatingTransitionEffect_deactivate(void* ctx);
};

void hkbExtrapolatingTransitionEffect::hkbExtrapolatingTransitionEffect_deactivate(void* context)
{
    arr1.clear();
    arr2.clear();
    hkbBlendingTransitionEffect_deactivate(this, context);
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_deactivate

// @f4 0x141ed5950  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:415
namespace ns_hkbExtrapolatingTransitionEffect_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbExtrapolatingTransitionEffect_ctor(uint64_t, uint64_t);

void hkbExtrapolatingTransitionEffect_cloneNode(uint64_t self)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x2b0));
  if (value1 == 0) {
    return;
  }
  hkbExtrapolatingTransitionEffect_ctor((uint64_t)(value1), (uint64_t)(self));
  return;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_cloneNode

// @f4 0x141ed6af0  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:278
namespace ns_hkbExtrapolatingTransitionEffect_computePartitionInfo {
struct hkbExtrapolatingTransitionEffect;
struct hkbContext;
struct hkbCharacter;
struct hkbCharacterSetup;

struct hkbExtrapolatingTransitionEffect
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x47];
    void* m98; // +0x98
    void* ma0; // +0xa0
    uint8_t pada8[0x140];
    unsigned char m1e8; // +0x1e8
    uint8_t pad1e9[0x9f];
    int m288; // +0x288
};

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

void hkbGeneratorPartitionInfo_mergePartitionInfos(void*, void*, void*);
void hkbGenerator_computePartitionInfo(void*, void*, void*);

void hkbExtrapolatingTransitionEffect_computePartitionInfo(hkbExtrapolatingTransitionEffect* apArg1, void* activeChildren, hkbContext* context)
{
    hkbGenerator_computePartitionInfo(apArg1, activeChildren, context);
    if (apArg1->m98 != apArg1->ma0)
    {
        if (apArg1->m288 > 0)
        {
            hkbGeneratorPartitionInfo_mergePartitionInfos(&apArg1->m50, context->m_character->m_setup->m_animationSkeleton, &apArg1->m1e8);
        }
    }
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_computePartitionInfo

// @f4 0x141ed6b50  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:273
namespace ns_hkbExtrapolatingTransitionEffect_canRecycleOutput {
struct hkbExtrapolatingTransitionEffect;

struct hkbExtrapolatingTransitionEffect
{
    uint8_t pad0[0x2a4];
    unsigned char m2a4; // +0x2a4
};


bool hkbExtrapolatingTransitionEffect_canRecycleOutput(const hkbExtrapolatingTransitionEffect* apArg1)
{
    return (apArg1->m2a4 != 0);
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_canRecycleOutput

// @f4 0x141ed6b70  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:404
namespace ns_hkbExtrapolatingTransitionEffect_isDone {
// addr: 0x141ed6b70
// src: reasoned

struct hkbExtrapolatingTransitionEffect
{
    uint8_t unk000[0x98];
    void* boundObject98;
    void* boundObjectA0;
    uint8_t unkA8[0x130 - 0xA8];
    float unk130;
    float unk134;
    uint8_t unk138[0x2A4 - 0x138];
    uint8_t flag2A4;
};

bool hkbExtrapolatingTransitionEffect_isDone(hkbExtrapolatingTransitionEffect* effect)
{
    if (effect->unk134 <= 0.0f)
        goto LABEL_FALSE;
    if (effect->boundObject98 != effect->boundObjectA0)
    {
        if (!(effect->unk130 <= 0.0f))
            goto LABEL_FALSE;
        if (effect->flag2A4 != 0)
            goto LABEL_FALSE;
    }
    return true;

LABEL_FALSE:
    return false;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_isDone

// @f4 0x141ed6cc0  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:314
// src: PC_PDB_2019 0x141ed6cc0

namespace hkString {
void memCpy(void* dst, const void* value, int count);
}

struct hkbGeneratorSyncInfo {
    char m_storage[168];
};

class hkbNode;

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbNode {
    char m_pad[0x43];
public:
    char m_tag;
    char m_pad2[0x34];
    hkbGeneratorSyncInfo* m_syncInfo;
};

class hkbExtrapolatingTransitionEffect {
    char m_padBeforeFromGenerator[0x98 - 8];
    hkbNode* m_fromGenerator;
    char m_padBeforeSyncInfo[0x140 - 0xa0];
    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    char m_padBeforeActive[0x2a4 - 0x1e8];
    char m_isFromGeneratorActive;
    char m_padAfterActive[688 - 0x2a5];
protected:
    virtual hkbGeneratorSyncInfo const& getFromGeneratorSyncInfo(hkbBehaviorGraph& behaviorGraph);
};

// src: PC_PDB_2019 0x141ed6cc0
hkbGeneratorSyncInfo const& hkbExtrapolatingTransitionEffect::getFromGeneratorSyncInfo(hkbBehaviorGraph& behaviorGraph)
{
    if (m_isFromGeneratorActive != 0) {
        hkbNode* node = m_fromGenerator;
        unsigned char tag = static_cast<unsigned char>(node->m_tag - '0');
        hkbGeneratorSyncInfo* syncInfo;
        if (tag <= 15)
            syncInfo = node->m_syncInfo;
        else
            syncInfo = behaviorGraph.getNodeClone(node)->m_syncInfo;

        typedef void (*MemSetFn)(void*, const void*, int);
        ((MemSetFn)&hkString::memCpy)(&m_fromGeneratorSyncInfo, syncInfo, sizeof(m_fromGeneratorSyncInfo));
    }
    return m_fromGeneratorSyncInfo;
}

// @f4 0x141ed6d30  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.cpp:325
namespace ns_hkbExtrapolatingTransitionEffect_getTransitionDuration {
struct hkbExtrapolatingTransitionEffect;

struct hkbExtrapolatingTransitionEffect
{
    uint8_t pad0[0xa8];
    float m_duration; // +0xa8
    uint8_t padac[0x1f4];
    float m_toGeneratorDuration; // +0x2a0
    unsigned char m_isFromGeneratorActive; // +0x2a4
};


float hkbExtrapolatingTransitionEffect_getTransitionDuration(const hkbExtrapolatingTransitionEffect* apArg1)
{
    if (apArg1->m_isFromGeneratorActive != 0)
    {
        return apArg1->m_duration;
    }
    return apArg1->m_toGeneratorDuration;
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_getTransitionDuration

// @f4 0x141ed6d50  Havok/common/base/math/qstransform/hkQsTransformf.inl:73
namespace ns_hkQsTransformf_ctor {
// src: PC_PDB_2019 0x141ed6d50 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkVector4f
{
    hkVector4f() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

struct hkQuaternionf
{
    hkQuaternionf() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

struct hkVector4f_20
{
    hkVector4f_20() : unk00(_mm_setzero_ps()) {}

    __m128 unk00;   // 00
};

class hkQsTransformf
{
public:
    enum ZeroInitializer {};
    hkQsTransformf(hkQsTransformf::ZeroInitializer);

    hkVector4f m_translation;   // 00 hkVector4f
    hkQuaternionf m_rotation;   // 10 hkQuaternionf
    hkVector4f_20 m_scale;   // 20 hkVector4f
};

hkQsTransformf::hkQsTransformf(hkQsTransformf::ZeroInitializer __formal)
    : m_translation(), m_rotation(), m_scale()
{
}
}   // namespace ns_hkQsTransformf_ctor

// @f4 0x141ed6d70  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffect.h:29
namespace ns_hkbExtrapolatingTransitionEffect_operator_new {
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

void hkbExtrapolatingTransitionEffect_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbExtrapolatingTransitionEffect_operator_new
