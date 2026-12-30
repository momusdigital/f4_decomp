// Functions of Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <atomic>
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"
#include <type_traits>

// @f4 0x141f65830  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:72
namespace ns_BSDirectAtModifier_ctor {
// src: PC_PDB_2019 0x141f65830
// BSDirectAtModifier::BSDirectAtModifier()
// Default state of the direct-at behaviour modifier: aiming limits, gains,
// bone indices and the identity reference transforms it works from.


// Identity rotation and unit scale of the Havok math library, and the local
// direction the modifier starts from.
extern const __m128 g_vectorfConstants_32_m128_f32_0;   // (0, 0, 0, 1)
extern const __m128 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)

enum hkbNodeType
{
    HKB_NODE_TYPE_DIRECT_AT_MODIFIER = 0x6a
};

class hkbNode
{
public:
    hkbNode(hkbNodeType type);
    virtual ~hkbNode();

    char m_nodeState[0x48];
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkbNodeType type) : hkbNode(type)
    {
        m_enable = true;
    }

    hkBool m_enable;   // 0x50
};

class BSDirectAtModifier : public hkbModifier
{
public:
    enum TARGET
    {
        TARGET_NONE = 0
    };

    enum CONTEXT
    {
        CONTEXT_NONE = 0
    };

    BSDirectAtModifier();

    hkBool m_directAtOn;                            // 0x058
    hkEnum<TARGET, signed char> m_target;           // 0x059
    hkEnum<CONTEXT, signed char> m_context;         // 0x05a
    short m_sourceBoneIndex;                        // 0x05c
    hkBool m_offsetsCharacterRelative;              // 0x05e
    short m_startBoneIndex;                         // 0x060
    short m_endBoneIndex;                           // 0x062
    float m_limitHeadingDegreesCCW;                 // 0x064
    float m_limitHeadingDegreesCW;                  // 0x068
    float m_limitPitchDegreesUp;                    // 0x06c
    float m_limitPitchDegreesDown;                  // 0x070
    float m_onGain;                                 // 0x074
    float m_offGain;                                // 0x078
    float m_onLeadIn;                               // 0x07c
    float m_offLeadIn;                              // 0x080
    float m_initialHeadingOffset;                   // 0x084
    float m_initialPitchOffset;                     // 0x088
    float m_initialGain;                            // 0x08c
    hkBool m_allowSourceBonePoseCapture;            // 0x090
    float m_sourceBonePoseCaptureBlendGain;         // 0x094
    int m_useCurrentSourceBonePoseEventId;          // 0x098
    hkBool m_counteractSourceBoneWorldSpaceDelta;   // 0x09c
    int m_snapToTargetEventId;                      // 0x0a0
    float m_directAtCameraX;                        // 0x0a4
    float m_directAtCameraY;                        // 0x0a8
    float m_directAtCameraZ;                        // 0x0ac
    hkBool m_drawDebugInfo;                         // 0x0b0
    hkBool m_active;                                // 0x0b1
    float m_currentHeadingOffset;                   // 0x0b4
    float m_currentPitchOffset;                     // 0x0b8
    float m_currentGain;                            // 0x0bc
    hkBool m_firstModify;                           // 0x0c0
    float m_headingOffset;                          // 0x0c4
    float m_pitchOffset;                            // 0x0c8
    hkBool m_buseSourceBonePoseCapture;             // 0x0cc
    float m_sourceBonePoseGain;                     // 0x0d0
    hkQsTransformf m_sourceBonePoseCapture;         // 0x0e0
    hkQsTransformf m_sourceBonePose;                // 0x110
    hkVector4f m_sourceBoneDirWS;                   // 0x140
    hkBool m_snapToTarget;                          // 0x150
    float m_timeStep;                               // 0x154
    hkBool m_directAtTarget;                        // 0x158
    hkVector4f m_targetLocation;                    // 0x160
    hkQsTransformf m_worldTransform;                // 0x170
    hkArray<short, hkContainerHeapAllocator> m_boneChainIndices;   // 0x1a0
};

static __forceinline hkQsTransformf IdentityTransform()
{
    hkQsTransformf transform;
    transform.m_translation.m_quad = _mm_setzero_ps();
    transform.m_rotation.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
    transform.m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
    return transform;
}

BSDirectAtModifier::BSDirectAtModifier()
    : hkbModifier(HKB_NODE_TYPE_DIRECT_AT_MODIFIER)
    , m_directAtOn(true)
    , m_target(TARGET_NONE)
    , m_context(CONTEXT_NONE)
    , m_sourceBoneIndex(-1)
    , m_offsetsCharacterRelative(true)
    , m_startBoneIndex(-1)
    , m_endBoneIndex(-1)
    , m_limitHeadingDegreesCCW(90.0f)
    , m_limitHeadingDegreesCW(90.0f)
    , m_limitPitchDegreesUp(90.0f)
    , m_limitPitchDegreesDown(90.0f)
    , m_onGain(0.05f)
    , m_offGain(0.05f)
    , m_onLeadIn(1.0f)
    , m_offLeadIn(1.0f)
    , m_initialHeadingOffset(0.0f)
    , m_initialPitchOffset(0.0f)
    , m_initialGain(0.0f)
    , m_allowSourceBonePoseCapture(true)
    , m_sourceBonePoseCaptureBlendGain(0.05f)
    , m_useCurrentSourceBonePoseEventId(-1)
    , m_counteractSourceBoneWorldSpaceDelta(false)
    , m_snapToTargetEventId(-1)
    , m_directAtCameraX(0.0f)
    , m_directAtCameraY(0.0f)
    , m_directAtCameraZ(0.0f)
    , m_drawDebugInfo(false)
    , m_active(false)
    , m_currentHeadingOffset(0.0f)
    , m_currentPitchOffset(0.0f)
    , m_currentGain(0.0f)
    , m_firstModify(true)
    , m_headingOffset(0.0f)
    , m_pitchOffset(0.0f)
    , m_buseSourceBonePoseCapture(false)
    , m_sourceBonePoseGain(1.0f)
    , m_sourceBonePoseCapture(IdentityTransform())
    , m_sourceBonePose(IdentityTransform())
    , m_sourceBoneDirWS(hkVector4f(0.0f, 1.0f, 0.0f, 0.0f))
    , m_snapToTarget(false)
    , m_timeStep(0.0f)
    , m_directAtTarget(false)
    , m_targetLocation(hkVector4f(0.0f, 0.0f, 0.0f, 0.0f))
    , m_worldTransform(IdentityTransform())
{
}
}   // namespace ns_BSDirectAtModifier_ctor

// @f4 0x141f659e0  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:93
namespace ns_BSDirectAtModifier_ctor_hkFinishLoadedObjectFlag {
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable : public hkReferencedObject {
public:
 hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
 hkArray<hkbBindable*> m_cachedBindables;
 hkBool m_areBindablesCached,m_hasEnableChanged;
};
enum hkbNodeType { NODE_BS_LOOK_AT_MODIFIER=116 };
class hkbNodeInfo;
class hkbNode : public hkbBindable {
public:
 enum CloneState { CLONE_DEFAULT=0 };
 hkbNode(hkbNodeType);
 hkbNode(hkFinishLoadedObjectFlag);
 hkUlong m_userData;
 hkStringPtr m_name;
 hkUint16 m_id;
 hkEnum<CloneState,signed char> m_cloneState;
 hkEnum<hkbNodeType,unsigned char> m_type;
 hkbNodeInfo* m_nodeInfo;
};
class hkbModifier : public hkbNode {
public:
 hkbModifier(hkbNodeType type):hkbNode(type),m_enable(true) {}
 hkbModifier(hkFinishLoadedObjectFlag flag):hkbNode(flag) {}
 hkBool m_enable,m_padModifier[3];
};
class BSDirectAtModifier : public hkbModifier {
public:
 enum TARGET { TARGET_DEFAULT=0 }; enum CONTEXT { CONTEXT_DEFAULT=0 };
 BSDirectAtModifier(hkFinishLoadedObjectFlag);
 virtual ~BSDirectAtModifier();
 hkBool m_directAtOn;
 hkEnum<TARGET,signed char> m_target;
 hkEnum<CONTEXT,signed char> m_context;
 short m_sourceBoneIndex;
 hkBool m_offsetsCharacterRelative;
 short m_startBoneIndex;
 short m_endBoneIndex;
 float m_limitHeadingDegreesCCW;
 float m_limitHeadingDegreesCW;
 float m_limitPitchDegreesUp;
 float m_limitPitchDegreesDown;
 float m_onGain;
 float m_offGain;
 float m_onLeadIn;
 float m_offLeadIn;
 float m_initialHeadingOffset;
 float m_initialPitchOffset;
 float m_initialGain;
 hkBool m_allowSourceBonePoseCapture;
 float m_sourceBonePoseCaptureBlendGain;
 int m_useCurrentSourceBonePoseEventId;
 hkBool m_counteractSourceBoneWorldSpaceDelta;
 int m_snapToTargetEventId;
 float m_directAtCameraX;
 float m_directAtCameraY;
 float m_directAtCameraZ;
 hkBool m_drawDebugInfo;
 hkBool m_active;
 float m_currentHeadingOffset;
 float m_currentPitchOffset;
 float m_currentGain;
 hkBool m_firstModify;
 float m_headingOffset;
 float m_pitchOffset;
 hkBool m_buseSourceBonePoseCapture;
 float m_sourceBonePoseGain;
 hkQsTransformf m_sourceBonePoseCapture;
 hkQsTransformf m_sourceBonePose;
 hkVector4f m_sourceBoneDirWS;
 hkBool m_snapToTarget;
 float m_timeStep;
 hkBool m_directAtTarget;
 hkVector4f m_targetLocation;
 hkQsTransformf m_worldTransform;
 hkArray<short> m_boneChainIndices;
};
static_assert(sizeof(BSDirectAtModifier)==432,"modifier layout");
// src: PC_PDB_2019 0x141f659e0
BSDirectAtModifier::BSDirectAtModifier(hkFinishLoadedObjectFlag flag):hkbModifier(flag),
 m_firstModify(true),m_headingOffset(0),m_pitchOffset(0),m_buseSourceBonePoseCapture(false),
 m_sourceBonePoseGain(1),m_sourceBonePoseCapture(hkQsTransformf::IDENTITY),m_sourceBonePose(hkQsTransformf::IDENTITY),
 m_sourceBoneDirWS(0,1,0,0),m_snapToTarget(false),m_timeStep(0),m_directAtTarget(false),
 m_targetLocation(0,0,0,0),m_worldTransform(hkQsTransformf::IDENTITY),m_boneChainIndices(flag)
{
 if(flag.m_finishing) m_type=static_cast<hkbNodeType>(106);
}

}   // namespace ns_BSDirectAtModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f65ad0  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:154
float BSDirectAtModifier_activate(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x50);
    const float value2 = *reinterpret_cast<const float*>(self + 0x84);
    const float value3 = *reinterpret_cast<const float*>(self + 0x88);
    *reinterpret_cast<uint8_t*>(self + 0xb1) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(self + 0x8c);
    *reinterpret_cast<float*>(self + 0xc4) = value2;
    *reinterpret_cast<float*>(self + 0xc8) = value3;
    *reinterpret_cast<float*>(self + 0xb4) = value2;
    *reinterpret_cast<uint32_t*>(self + 0xbc) = value5;
    *reinterpret_cast<float*>(self + 0xb8) = value3;
    return value3;
}

// @f4 0x141f65b20  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:169
struct Cls {
    uint8_t unk00[0xb1];
    uint8_t unk_b1;
    uint8_t unk_b2[2];
    uint32_t unk_b4;
    uint64_t unk_b8;
    uint8_t unk_c0;
    uint8_t unk_c1[3];
    uint32_t unk_c4;
    uint32_t unk_c8;
    uint8_t unk_cc[0x88];
    uint32_t unk_154;
};

extern "C" void BSDirectAtModifier_deactivate(Cls* self)
{
    uint32_t zero = 0;
    self->unk_b1 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk_154 = zero;
    self->unk_b8 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk_c0 = 1;
    self->unk_c4 = zero;
    self->unk_c8 = zero;
    self->unk_b4 = zero;
}

// @f4 0x141f65b60  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:188
namespace ns_BSDirectAtModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSDirectAtModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x1b0);
    return mem ? BSDirectAtModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSDirectAtModifier_cloneNode

// @f4 0x141f65bb0  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:195
namespace ns_BSDirectAtModifier_getActiveEvents {
struct BSDirectAtModifier;

struct BSDirectAtModifier
{
	char pad00[0x98];
	int m_useCurrentSourceBonePoseEventId;
	char pad9c[0x4];
	int m_snapToTargetEventId;
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(unsigned __int64, void*, unsigned __int64, unsigned int);

void BSDirectAtModifier_getActiveEvents(const BSDirectAtModifier* apThis, unsigned __int64 activeEvents)
{
	int u982 = apThis->m_useCurrentSourceBonePoseEventId;
	if ((int)((unsigned int)u982) >= 0)
	{
	hkMapBase_insert_uint64(activeEvents, hkContainerHeapAllocator_s_alloc, u982, 1);
	}
	int ua02 = apThis->m_snapToTargetEventId;
	if ((int)((unsigned int)ua02) >= 0)
	{
	hkMapBase_insert_uint64(activeEvents, hkContainerHeapAllocator_s_alloc, ua02, 1);
	}
}
}   // namespace ns_BSDirectAtModifier_getActiveEvents

// @f4 0x141f65c20  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:204
extern "C" uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;

extern "C" void BSDirectAtModifier_handleEvent(uint8_t* self, uint8_t* obj, uint32_t* id)
{
    uint32_t a = *reinterpret_cast<uint32_t*>(self + 0x98);
    if (a != 0xFFFFFFFF && a == *id) {
        self[0xCC] = 0;
        *reinterpret_cast<uint32_t*>(self + 0xD0) = 0;
        obj[0x40] |= hkbContextConstants_cEventChangedNodeStateFlagC;
        return;
    }
    uint32_t b = *reinterpret_cast<uint32_t*>(self + 0xA0);
    if (b != 0xFFFFFFFF && b == *id) {
        self[0x150] = 1;
    }
}

// @f4 0x141f65c70  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:221
namespace ns_BSDirectAtModifier_update {
class hkaSkeleton {
public:
    uint64_t m_unk00;           // meaning unknown
    uint64_t m_unk08;
    hkStringPtr m_name;
};

class hkaSkeletonUtils {
public:
    static hkBool getBoneChain(const hkaSkeleton& skeleton, hkInt16 startBone, hkInt16 endBone, hkArray<hkInt16, hkContainerHeapAllocator>& boneChain);
};

class hkbCharacterSetup {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter {
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    hkbCharacterSetup* m_setup;
};

class hkbContext {
public:
    hkbCharacter* m_character;
};

// Source of the direct-at target.  Name and slot meanings are guesses.
class BSIDirectAtModifierSingleton {
public:
    virtual void unusedSlot0();
    virtual void getTarget(const hkbContext& context, int targetContext, hkBool& directAtTarget, hkVector4f& targetLocation, hkQsTransformf& worldTransform);
    virtual void adjustTarget(const hkbContext& context, hkVector4f& targetLocation);
};

class hkbModifier {
public:
    virtual void update(const hkbContext& context, float timestep);
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    hkBool m_enable;
};

class BSDirectAtModifier : public hkbModifier {
public:
    hkBool m_directAtOn;   // 0x58
    int8_t m_target;   // 0x59
    int8_t m_context;   // 0x5A
    int16_t m_sourceBoneIndex;   // 0x5C
    hkBool m_offsetsCharacterRelative;   // 0x5E
    int16_t m_startBoneIndex;   // 0x60
    int16_t m_endBoneIndex;   // 0x62
    float m_limitHeadingDegreesCCW;   // 0x64
    float m_limitHeadingDegreesCW;   // 0x68
    float m_limitPitchDegreesUp;   // 0x6C
    float m_limitPitchDegreesDown;   // 0x70
    float m_onGain;   // 0x74
    float m_offGain;   // 0x78
    float m_onLeadIn;   // 0x7C
    float m_offLeadIn;   // 0x80
    float m_initialHeadingOffset;   // 0x84
    float m_initialPitchOffset;   // 0x88
    float m_initialGain;   // 0x8C
    hkBool m_allowSourceBonePoseCapture;   // 0x90
    float m_sourceBonePoseCaptureBlendGain;   // 0x94
    int m_useCurrentSourceBonePoseEventId;   // 0x98
    hkBool m_counteractSourceBoneWorldSpaceDelta;   // 0x9C
    int m_snapToTargetEventId;   // 0xA0
    float m_directAtCameraX;   // 0xA4
    float m_directAtCameraY;   // 0xA8
    float m_directAtCameraZ;   // 0xAC
    hkBool m_drawDebugInfo;   // 0xB0
    hkBool m_active;   // 0xB1
    float m_currentHeadingOffset;   // 0xB4
    float m_currentPitchOffset;   // 0xB8
    float m_currentGain;   // 0xBC
    hkBool m_firstModify;   // 0xC0
    float m_headingOffset;   // 0xC4
    float m_pitchOffset;   // 0xC8
    hkBool m_buseSourceBonePoseCapture;   // 0xCC
    float m_sourceBonePoseGain;   // 0xD0
    hkQsTransformf m_sourceBonePoseCapture;   // 0xE0
    hkQsTransformf m_sourceBonePose;   // 0x110
    hkVector4f m_sourceBoneDirWS;   // 0x140
    hkBool m_snapToTarget;   // 0x150
    float m_timeStep;   // 0x154
    hkBool m_directAtTarget;   // 0x158
    hkVector4f m_targetLocation;   // 0x160
    hkQsTransformf m_worldTransform;   // 0x170
    hkArray<hkInt16, hkContainerHeapAllocator> m_boneChainIndices;   // 0x1A0

    virtual void update(const hkbContext& context, float timestep);
};

extern BSIDirectAtModifierSingleton* BSIDirectAtModifierSingleton_pInstanceS;
extern const char str_s_BSDirectAtModifier_s_m_startBoneIndex[];

// src: PC_PDB_2019 0x141f65c70
void BSDirectAtModifier::update(const hkbContext& context, float timestep)
{
    m_active = m_enable;
    m_timeStep = timestep;

    switch (m_target) {
    case 0:
        if (BSIDirectAtModifierSingleton_pInstanceS) {
            BSIDirectAtModifierSingleton_pInstanceS->getTarget(context, m_context, m_directAtTarget, m_targetLocation, m_worldTransform);
        }
        break;
    case 1:
        m_directAtTarget = true;
        m_targetLocation.set(m_directAtCameraX, m_directAtCameraY, m_directAtCameraZ, 0.0f);
        m_worldTransform = hkQsTransformf(hkQsTransformf::IDENTITY);
        break;
    }

    if (m_directAtTarget && BSIDirectAtModifierSingleton_pInstanceS) {
        BSIDirectAtModifierSingleton_pInstanceS->adjustTarget(context, m_targetLocation);
    }

    const hkaSkeleton* skeleton = context.m_character->m_setup->m_animationSkeleton;
    if (skeleton) {
        m_boneChainIndices.clear();
        if (!hkaSkeletonUtils::getBoneChain(*skeleton, m_startBoneIndex, m_endBoneIndex, m_boneChainIndices)) {
            char pwarning[512];
            hkString::sprintf(pwarning, str_s_BSDirectAtModifier_s_m_startBoneIndex, skeleton->m_name.cString());
        }
    }
}
}   // namespace ns_BSDirectAtModifier_update

// @f4 0x141f65de0  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:262
namespace ns_BSDirectAtModifier_modify {
// src: PC_PDB_2019 0x141f65de0
// virtual void BSDirectAtModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
// (Havok/Behavior/Custom/Modifier/BSDirectAt/BSDirectAtModifier.cpp): captures the source bone's pose from the
// generator output when capture is allowed, then runs the shared direct-at update, inside a Havok timer.

class hkaSkeleton;
// src: Havok (hkMonitorStream, reduced: the timer list commands)
class hkMonitorStream;
// hkMonitorStream::m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_SPLIT_LIST / HK_TIMER_END_LIST
    void timerCommand(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: Havok (hkbGeneratorOutput, reduced)
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2,
        TRACK_FLOAT_SLOTS = 3,
        TRACK_SOURCE_BONE_POSE = 4,   // reasoned name: per-bone transforms read for the source bone capture
    };

    enum TrackFlags
    {
        TRACK_FLAG_INVALID = 0x10,    // reasoned name
    };

    struct TrackHeader
    {
        short m_capacity;           // 00
        short m_numData;            // 02
        short m_dataOffset;         // 04
        short m_elementSizeBytes;   // 06
        float m_onFraction;         // 08
        signed char m_flags;        // 0c
        signed char m_type;         // 0d
    };

    struct TrackMasterHeader
    {
        int m_numBytes;    // 00
        int m_numTracks;   // 04
        char m_unused[8];  // 08
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;   // 00
        TrackHeader m_trackHeaders[1];      // 10
    };

    bool isValid(int id) const
    {
        return (m_tracks->m_masterHeader.m_numTracks > id) && !(m_tracks->m_trackHeaders[id].m_flags & TRACK_FLAG_INVALID);
    }

    bool isActive(int id) const
    {
        if (isValid(id))
            return !(m_tracks->m_trackHeaders[id].m_onFraction <= 0.0f);
        return false;
    }

    const void* getTrackData(int id) const
    {
        return (const char*)m_tracks + m_tracks->m_trackHeaders[id].m_dataOffset;
    }

    int getNumPoseLocal() const
    {
        return isValid(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData : 0;
    }

    const hkQsTransformf& getWorldFromModel() const
    {
        return *(const hkQsTransformf*)getTrackData(TRACK_WORLD_FROM_MODEL);
    }

    // src: Havok (hkbGeneratorOutput::ConstTrack, reduced)
    class ConstTrack
    {
    public:
        ConstTrack(const TrackHeader* header, const void* data) : m_header(header), m_data(data) {}

        short getCapacity() const { return m_header->m_capacity; }
        const hkQsTransformf* getDataQsTransform() const { return (const hkQsTransformf*)m_data; }

        const TrackHeader* m_header;
        const void* m_data;
    };

    ConstTrack getTrack(int id) const { return ConstTrack(&m_tracks->m_trackHeaders[id], getTrackData(id)); }

    Tracks* m_tracks;       // 00
    hkBool m_deleteTracks;  // 08
};

// src: Havok (hkbCharacterSetup, reduced)
class hkbCharacterSetup : public hkReferencedObject
{
public:
    char m_unk10[0x20 - 0x10];
    hkaSkeleton* m_animationSkeleton;   // 20
};

// src: Havok (hkbCharacter, reduced)
class hkbCharacter : public hkReferencedObject
{
public:
    char m_unk10[0x30 - 0x10];
    hkbGeneratorOutput* m_generatorOutput;   // 30
    char m_unk38[0x78 - 0x38];
    hkbCharacterSetup* m_setup;              // 78
};

// src: Havok (hkbContext, reduced)
class hkbContext
{
public:
    const hkVector4f& getWorldUpWS() const;

    hkbCharacter* m_character;   // 00
};

// src: Havok (hkbModifier, reduced)
class hkbModifier : public hkReferencedObject
{
public:
    char m_unk10[0x58 - 0x10];
};

class BSDirectAtModifier;

// src: PC_PDB_2019 (BSDirectAtModifierUtils)
class BSDirectAtModifierUtils
{
public:
    static void modifyInternal(BSDirectAtModifier& modifier, const hkaSkeleton* skeleton, const hkQsTransformf& worldFromModel,
        const hkVector4f& worldUp, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 (BSDirectAtModifier, reduced)
class BSDirectAtModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

    char m_unk58[0x5c - 0x58];
    short m_sourceBoneIndex;                       // 5c
    char m_unk5e[0x90 - 0x5e];
    hkBool m_allowSourceBonePoseCapture;           // 90
    char m_unk91[0xcc - 0x91];
    hkBool m_buseSourceBonePoseCapture;            // cc
    float m_sourceBonePoseGain;                    // d0
    hkQsTransformf m_sourceBonePoseCapture;        // e0
};

void BSDirectAtModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkMonitorStream::getInstance().timerCommand("TtBSDirectAtModifier");

    if (m_allowSourceBonePoseCapture && m_sourceBoneIndex >= 0) {
        if (m_sourceBoneIndex < inOut.getNumPoseLocal() && inOut.isActive(hkbGeneratorOutput::TRACK_SOURCE_BONE_POSE)) {
            hkbGeneratorOutput::ConstTrack track = inOut.getTrack(hkbGeneratorOutput::TRACK_SOURCE_BONE_POSE);
                        if (m_sourceBoneIndex <= track.getCapacity()) {
                m_sourceBonePoseCapture = track.getDataQsTransform()[m_sourceBoneIndex];
                m_buseSourceBonePoseCapture = true;
                m_sourceBonePoseGain = 0.0f;
            }
        }
    }

    const hkQsTransformf& worldFromModel = context.m_character->m_generatorOutput->getWorldFromModel();
    const hkaSkeleton* pSkeleton = context.m_character->m_setup->m_animationSkeleton;
    BSDirectAtModifierUtils::modifyInternal(*this, pSkeleton, worldFromModel, context.getWorldUpWS(), inOut);

    hkMonitorStream::getInstance().timerCommand("Et");
}
}   // namespace ns_BSDirectAtModifier_modify

// @f4 0x141f65f80  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.cpp:148
namespace ns_BSDirectAtModifier_ctor_2 {
// src: RTTI, copy constructors in the modifier hierarchy.
class hkbNode_ctor_ {
public:
    hkbNode_ctor_(const hkbNode_ctor_&);
    virtual ~hkbNode_ctor_();
    char nodeState[0x48];
};

class hkbModifier : public hkbNode_ctor_ {
public:
    hkbModifier(const hkbModifier& other)
        : hkbNode_ctor_(other), enabled(other.enabled) {}
    virtual ~hkbModifier();
    uint8_t enabled;
};

struct DirectAtRuntimeChain {
    enum { NoOwnership = 0x80000000 };
    void* bones;
    uint32_t size;
    uint32_t capacityAndFlags;
    DirectAtRuntimeChain() : bones(0), size(0), capacityAndFlags(NoOwnership) {}
};

struct DirectAtVectorState {
    __m128 field110;
    __m128 field120;
    __m128 field130;
    __m128 field140;
    DirectAtVectorState(const DirectAtVectorState& other)
        : field110(other.field110), field120(other.field120), field130(other.field130), field140(other.field140) {}
};

struct hkQsTransformf {
    __m128 field170;
    __m128 field180;
    __m128 field190;
    hkQsTransformf(const hkQsTransformf& other)
        : field170(other.field170), field180(other.field180), field190(other.field190) {}
};

// src: RTTI and Havok behavior field documentation for the bone indices and angular settings.
// Unknown fields are named by their offsets.
class BSDirectAtModifier : public hkbModifier {
public:
    BSDirectAtModifier(const BSDirectAtModifier&);
    virtual ~BSDirectAtModifier();

    uint8_t m_directAtOn_m_bool;
    uint8_t m_target_m_storage;
    uint8_t m_context_m_storage;
    uint16_t sourceBoneIndex;
    uint8_t m_offsetsCharacterRelative_m_bool;
    uint16_t startBoneIndex;
    uint16_t endBoneIndex;
    float limitHeadingDegrees;
    float limitPitchDegrees;
    float offsetHeadingDegrees;
    float offsetPitchDegrees;
    float onGain;
    float offGain;
    uint32_t m_onLeadIn;
    uint32_t m_offLeadIn;
    uint32_t m_initialHeadingOffset;
    uint32_t m_initialPitchOffset;
    uint32_t m_initialGain;
    uint8_t m_allowSourceBonePoseCapture_m_bool;
    uint32_t m_sourceBonePoseCaptureBlendGain;
    uint32_t m_useCurrentSourceBonePoseEventId;
    uint8_t m_counteractSourceBoneWorldSpaceDelta_m_bool;
    uint32_t m_snapToTargetEventId;
    uint32_t m_directAtCameraX;
    uint32_t m_directAtCameraY;
    uint32_t m_directAtCameraZ;
    uint8_t m_drawDebugInfo_m_bool;
    uint8_t m_active_m_bool;
    uint32_t m_currentHeadingOffset;
    uint32_t m_currentPitchOffset;
    uint32_t m_currentGain;
    uint8_t m_firstModify_m_bool;
    uint32_t m_headingOffset;
    uint32_t m_pitchOffset;
    uint8_t m_buseSourceBonePoseCapture_m_bool;
    uint32_t m_sourceBonePoseGain;
    __m128 fieldE0;
    __m128 fieldF0;
    __m128 field100;
    DirectAtVectorState tracking;
    uint8_t m_snapToTarget_m_bool;
    uint32_t m_timeStep;
    uint8_t m_directAtTarget_m_bool;
    __m128 field160;
    hkQsTransformf reference;
    DirectAtRuntimeChain runtimeChain;
};

BSDirectAtModifier::BSDirectAtModifier(const BSDirectAtModifier& mod)
    : hkbModifier(mod),
      m_directAtOn_m_bool(mod.m_directAtOn_m_bool),
      m_target_m_storage(mod.m_target_m_storage),
      m_context_m_storage(mod.m_context_m_storage),
      sourceBoneIndex(mod.sourceBoneIndex),
      m_offsetsCharacterRelative_m_bool(mod.m_offsetsCharacterRelative_m_bool),
      startBoneIndex(mod.startBoneIndex),
      endBoneIndex(mod.endBoneIndex),
      limitHeadingDegrees(mod.limitHeadingDegrees),
      limitPitchDegrees(mod.limitPitchDegrees),
      offsetHeadingDegrees(mod.offsetHeadingDegrees),
      offsetPitchDegrees(mod.offsetPitchDegrees),
      onGain(mod.onGain),
      offGain(mod.offGain),
      m_onLeadIn(mod.m_onLeadIn),
      m_offLeadIn(mod.m_offLeadIn),
      m_initialHeadingOffset(mod.m_initialHeadingOffset),
      m_initialPitchOffset(mod.m_initialPitchOffset),
      m_initialGain(mod.m_initialGain),
      m_allowSourceBonePoseCapture_m_bool(mod.m_allowSourceBonePoseCapture_m_bool),
      m_sourceBonePoseCaptureBlendGain(mod.m_sourceBonePoseCaptureBlendGain),
      m_useCurrentSourceBonePoseEventId(mod.m_useCurrentSourceBonePoseEventId),
      m_counteractSourceBoneWorldSpaceDelta_m_bool(mod.m_counteractSourceBoneWorldSpaceDelta_m_bool),
      m_snapToTargetEventId(mod.m_snapToTargetEventId),
      m_directAtCameraX(mod.m_directAtCameraX),
      m_directAtCameraY(mod.m_directAtCameraY),
      m_directAtCameraZ(mod.m_directAtCameraZ),
      m_drawDebugInfo_m_bool(mod.m_drawDebugInfo_m_bool),
      m_active_m_bool(mod.m_active_m_bool),
      m_currentHeadingOffset(mod.m_currentHeadingOffset),
      m_currentPitchOffset(mod.m_currentPitchOffset),
      m_currentGain(mod.m_currentGain),
      m_firstModify_m_bool(mod.m_firstModify_m_bool),
      m_headingOffset(mod.m_headingOffset),
      m_pitchOffset(mod.m_pitchOffset),
      m_buseSourceBonePoseCapture_m_bool(mod.m_buseSourceBonePoseCapture_m_bool),
      m_sourceBonePoseGain(mod.m_sourceBonePoseGain),
      fieldE0(mod.fieldE0),
      fieldF0(mod.fieldF0),
      field100(mod.field100),
      tracking(mod.tracking),
      m_snapToTarget_m_bool(mod.m_snapToTarget_m_bool),
      m_timeStep(mod.m_timeStep),
      m_directAtTarget_m_bool(mod.m_directAtTarget_m_bool),
      field160(mod.field160),
      reference(mod.reference)
{
}
}   // namespace ns_BSDirectAtModifier_ctor_2

// @f4 0x141f66250
namespace ns_BSDirectAtModifier_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkbNode_dtor(void* object);

struct BSDirectAtModifier {
    char unk000[0x1a0];
    void* m_boneChainIndices_m_data;
    uint32_t m_boneChainIndices_m_size;
    int32_t m_boneChainIndices_m_capacityAndFlags;
};

void BSDirectAtModifier_dtor(BSDirectAtModifier* object)
{
    int32_t count = object->m_boneChainIndices_m_capacityAndFlags;
    object->m_boneChainIndices_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(object->m_boneChainIndices_m_data, bytes);
    }
    object->m_boneChainIndices_m_data = 0;
    object->m_boneChainIndices_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    return hkbNode_dtor(object);
}
}   // namespace ns_BSDirectAtModifier_dtor

// @f4 0x141f662c0  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.h:29
namespace ns_BSDirectAtModifier_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSDirectAtModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSDirectAtModifier_operator_new

// @f4 0x141f662f0  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifier.h:29
namespace ns_BSDirectAtModifier_operator_delete {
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
void BSDirectAtModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSDirectAtModifier_operator_delete

// @f4 0x141f66360
namespace ns_BSDirectAtModifier_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct hkMemoryAllocator{virtual void v0();virtual void blockAlloc();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;hkMemoryAllocator* callback;};struct BSDirectAtModifier{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void* field150;void* field158;void* field160;void* field168;void* field170;void* field178;void* field180;void* field188;void* field190;void* field198;ArrayStorage array;void hkbNode_dtor();BSDirectAtModifier* BSDirectAtModifier_scalar_deleting_dtor(unsigned);};
BSDirectAtModifier* BSDirectAtModifier::BSDirectAtModifier_scalar_deleting_dtor(unsigned flags){array.release(2);hkbNode_dtor();if(flags&1){unsigned bytes=size==0xffff?0x1b0:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_BSDirectAtModifier_scalar_deleting_dtor

// @f4 0x141f66410  Havok/behavior/custom/modifier/bsdirectat/BSIDirectAtModifierSingleton.h:33
namespace ns_BSIDirectAtModifierSingleton_GetTargetInfo {
struct BSIDirectAtModifierSingleton {
    virtual void Unused0();
    virtual void Handle(void* first, uint32_t second, void* third, void* fourth, void* fifth);
};

extern BSIDirectAtModifierSingleton* BSIDirectAtModifierSingleton_pInstanceS;  // the registered handler

// Forwards the call and its five arguments to the registered handler BSIDirectAtModifierSingleton_pInstanceS, when there is one.
void BSIDirectAtModifierSingleton_GetTargetInfo(void* arContext, uint32_t aContext, void* arHasTarget, void* arLocation, void* arWorldTransform)
{
    if (BSIDirectAtModifierSingleton_pInstanceS) {
        BSIDirectAtModifierSingleton_pInstanceS->Handle(arContext, aContext, arHasTarget, arLocation, arWorldTransform);
    }
}
}   // namespace ns_BSIDirectAtModifierSingleton_GetTargetInfo
