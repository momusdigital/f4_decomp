// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/Alloc.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbEventProperty.h"

// @f4 0x141f6cc20  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:86
namespace ns_BSLookAtModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSLookAtModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag) and the bone data at +0x60
// (BSLookAtModifierBoneData_ctor_hkFinishLoadedObjectFlag), resets the runtime look-at state, clears the node flags (+0x30), and when the object is being
// finished, sets the node type 0x74 (+0x43).


class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x30 - 0x08];
    uint64_t flags;   // 30
    char unk38[0x43 - 0x38];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

struct BoneData
{
    BoneData(hkFinishLoadedObjectFlag flag) { BSLookAtModifierBoneData_ctor_hkFinishLoadedObjectFlag(flag); }
    void BSLookAtModifierBoneData_ctor_hkFinishLoadedObjectFlag(hkFinishLoadedObjectFlag flag) throw();

    char unk000[0x2fd - 0x60];
};

struct LookAtFlags
{
    LookAtFlags() : active(false), lookAtTarget(false), targetFound(false) {}

    bool active;          // 00
    bool lookAtTarget;    // 01
    bool targetFound;     // 02
};

struct LookAtWeight
{
    LookAtWeight() : weight(1.0f), started(false) {}

    float weight;         // 00
    bool started;         // 04
};

struct hkVector4f
{
    hkVector4f() : position(_mm_setzero_ps()) {}

    __m128 position;      // 00
};

// src: RTTI (BSLookAtModifier)
class BSLookAtModifier : public hkbModifier
{
public:
    BSLookAtModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSLookAtModifier();

    char unk58[0x60 - 0x58];
    BoneData bones;      // 060
    LookAtFlags state;   // 2fd
    LookAtWeight blend;  // 300
    int32_t eventCount;           // 308
    bool eventSent;               // 30c
    hkVector4f target; // 310
    bool hasTargetPosition;       // 320
};

BSLookAtModifier::BSLookAtModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), bones(flag), eventCount(0), eventSent(false), hasTargetPosition(false)
{
    flags = 0;
    if (flag.m_finishing)
        m_type = 0x74;
}
}   // namespace ns_BSLookAtModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f6d050  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:203
class BSLookAtModifier;

// src: RTTI (slot 10 of BSLookAtModifier's vtable); the function's name is not known. Clears the modifier's state flags
// at +0x2D0, +0x2FE, +0x2EC and +0x2ED.
void BSLookAtModifier_deactivate(BSLookAtModifier* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    bytes[0x2D0] = 0;
    bytes[0x2FE] = 0;
    bytes[0x2EC] = 0;
    bytes[0x2ED] = 0;
}

// @f4 0x141f6d070  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:377
namespace ns_BSLookAtModifier_isValid {
extern "C" const char str_The_BSLookAtModifier_requires_at_least_o[];
extern "C" const char str_The_BSLookAtModifier_requires_that_all_b[];
extern "C" const char str_The_BSLookAtModifier_requires_that_the_f[];
extern "C" const char str_The_BSLookAtModifier_requires_that_the_u[];
extern "C" const char str_The_BSLookAtModifier_requires_that_all_e[];
extern "C" const char str_The_BSLookAtModifier_requires_that_the_f_2[];
extern "C" const char str_The_BSLookAtModifier_requires_that_the_u_2[];

class hkbCharacter;

struct BSLookAtModifierBoneData
{
    hkInt16 m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkUint8 m_otherBoneData[0x1e0];
};

class BSLookAtModifier
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

private:
    hkUint8 m_otherModifierData[0x268];
    hkArray<BSLookAtModifierBoneData> m_bones;
    hkArray<BSLookAtModifierBoneData> m_eyeBones;
    hkBool m_useIndividualLimitAngles;
};

static const hkFloat32 AXIS_EPSILON = 0.001f;

// src: PC_PDB_2019 0x141f6d070
bool BSLookAtModifier::isValid(const hkbCharacter*, hkStringPtr& errorString) const
{
    bool valid = true;
    if (m_bones.getSize() == 0)
    {
        errorString.printf(str_The_BSLookAtModifier_requires_at_least_o);
        valid = false;
    }
    else
    {
        hkVector4f zero;
        zero.setZero();
        for (int index = 0; index < m_bones.getSize() && valid; ++index)
        {
            if (m_bones[index].m_index == -1)
            {
                errorString.printf(str_The_BSLookAtModifier_requires_that_all_b);
                valid = false;
            }
            else
            {
                if (!m_useIndividualLimitAngles && m_bones[index].m_fwdAxisLS.equals3(zero, AXIS_EPSILON))
                {
                    errorString.printf(str_The_BSLookAtModifier_requires_that_the_f);
                    valid = false;
                }
                if (!m_useIndividualLimitAngles && m_bones[index].m_upAxisLS.equals3(zero, AXIS_EPSILON))
                {
                    errorString.printf(str_The_BSLookAtModifier_requires_that_the_u);
                    valid = false;
                }
            }
        }

        for (int index = 0; index < m_eyeBones.getSize() && valid; ++index)
        {
            if (m_eyeBones[index].m_index == -1)
            {
                errorString.printf(str_The_BSLookAtModifier_requires_that_all_e);
                valid = false;
            }
            else
            {
                if (!m_useIndividualLimitAngles && m_eyeBones[index].m_fwdAxisLS.equals3(zero, AXIS_EPSILON))
                {
                    errorString.printf(str_The_BSLookAtModifier_requires_that_the_f_2);
                    valid = false;
                }
                if (!m_useIndividualLimitAngles && m_eyeBones[index].m_upAxisLS.equals3(zero, AXIS_EPSILON))
                {
                    errorString.printf(str_The_BSLookAtModifier_requires_that_the_u_2);
                    valid = false;
                }
            }
        }
    }
    return valid;
}
}   // namespace ns_BSLookAtModifier_isValid

// @f4 0x141f6d280  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:216
namespace ns_BSLookAtModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSLookAtModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0x330);
    return mem ? BSLookAtModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSLookAtModifier_cloneNode

// @f4 0x141f6d2d0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:223
namespace ns_BSLookAtModifier_getActiveEvents {
struct BSLookAtModifier;

struct BSLookAtModifier
{
	char pad00[0x2b4];
	int m_restoreDefaultRefPosEventId;
	char pad2b8[0x30];
	int m_snapToTargetEventId;
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(unsigned __int64, void*, unsigned __int64, unsigned int);

void BSLookAtModifier_getActiveEvents(const BSLookAtModifier* apThis, unsigned __int64 activeEvents)
{
	int u2b42 = apThis->m_restoreDefaultRefPosEventId;
	if ((int)((unsigned int)u2b42) >= 0)
	{
	hkMapBase_insert_uint64(activeEvents, hkContainerHeapAllocator_s_alloc, u2b42, 1);
	}
	int u2e82 = apThis->m_snapToTargetEventId;
	if ((int)((unsigned int)u2e82) >= 0)
	{
	hkMapBase_insert_uint64(activeEvents, hkContainerHeapAllocator_s_alloc, u2e82, 1);
	}
}
}   // namespace ns_BSLookAtModifier_getActiveEvents

// @f4 0x141f6d340  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:232
struct BSLookAtModifier_handleEvent_Modifier {
    uint8_t base[0x2b4];
    uint32_t firstId;
    uint8_t reserved1[0x2e8 - 0x2b8];
    uint32_t secondId;
    uint8_t reserved2[0x2ff - 0x2ec];
    uint8_t firstFlag;
    uint32_t firstValue;
    uint8_t secondFlag;
};

struct BSLookAtModifier_handleEvent_Output {
    uint8_t base[0x40];
    uint8_t flags;
};

extern const uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;

// Reacts to a matching event id: resets the first state and sets the output flag, or marks the second state.
void BSLookAtModifier_handleEvent(BSLookAtModifier_handleEvent_Modifier* modifier, BSLookAtModifier_handleEvent_Output* output, const uint32_t* eventId)
{
    if (modifier->firstId != 0xffffffff && modifier->firstId == *eventId) {
        modifier->firstFlag = 0;
        modifier->firstValue = 0;
        output->flags |= hkbContextConstants_cEventChangedNodeStateFlagC;
        return;
    }
    if (modifier->secondId != 0xffffffff && modifier->secondId == *eventId) {
        modifier->secondFlag = 1;
    }
}

// @f4 0x141f6d390  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:249
namespace ns_BSLookAtModifier_update {
class hkbContext;
struct BSLookAtModifierBoneData {
     __declspec(align(16)) char boneState[528];
    void Reset();
};
struct BSILookAtModifierSingleton {
    virtual ~BSILookAtModifierSingleton();
    virtual void GetTarget(const hkbContext&, hkBool&, hkVector4f&);
    virtual void UpdateTarget(const hkbContext&, hkVector4f&);
};
extern BSILookAtModifierSingleton* BSILookAtModifierSingleton_pInstanceS;
namespace BSCustomUtils { float CalcTimeDeltaAdjustedGain(float, float); }
class BSLookAtModifier {
public:
    char modifierState[80];
    hkBool m_additive, m_clampAdditive;
    signed char m_target;
    hkBool m_HeadTrackingOn1, m_HeadTrackingOn2;
    char m_characterType;
    BSLookAtModifierBoneData m_rootBone;
    hkArray<BSLookAtModifierBoneData> m_bones, m_eyeBones;
    char limitAndGainSettings[32];
    float m_refPoseBlendGain;
    int m_restoreDefaultRefPosEventId;
    hkVector4f m_targetLocation;
    hkBool m_targetOutsideLimits;
    char eventData[27];
    hkBool m_lookActive, m_modificationActive;
    float m_lookAtCameraX, m_lookAtCameraY, m_lookAtCameraZ;
    hkBool m_drawDebugInfo, m_prevLookAtTarget, m_targetOutsideLimitsPrev, m_buseCustomRefPose;
    float m_refPoseGain;
    hkBool m_snapToTarget;
    float m_timeStep;
    hkBool m_curLookAtTarget;
    hkVector4f m_curTargetLocation;
    virtual void update(const hkbContext&, float);
    void ResetGains();
    void BlendBoneRefPoseData(BSLookAtModifierBoneData&);
};
// src: PC_PDB_2019 0x141f6d390
void BSLookAtModifier::update(const hkbContext& context, float timestep) {
    m_timeStep = timestep;
    m_prevLookAtTarget = m_curLookAtTarget;
    m_targetOutsideLimitsPrev = m_targetOutsideLimits;
    switch (m_target) {
    case 0: m_curTargetLocation = m_targetLocation; m_curLookAtTarget = true; break;
    case 1:
        if (BSILookAtModifierSingleton_pInstanceS) BSILookAtModifierSingleton_pInstanceS->GetTarget(context, m_curLookAtTarget, m_curTargetLocation);
        break;
    case 2: m_curTargetLocation.set(m_lookAtCameraX, m_lookAtCameraY, m_lookAtCameraZ); m_curLookAtTarget = true; break;
    }
    m_curLookAtTarget = m_curLookAtTarget && m_HeadTrackingOn1 && m_HeadTrackingOn2;
    m_lookActive = m_curLookAtTarget;
    if (m_curLookAtTarget != m_prevLookAtTarget) ResetGains();
    if (m_curLookAtTarget) {
        if (BSILookAtModifierSingleton_pInstanceS) BSILookAtModifierSingleton_pInstanceS->UpdateTarget(context, m_curTargetLocation);
        if (!m_modificationActive) {
            m_modificationActive = true;
            for (int i=0; i<m_bones.getSize(); ++i) m_bones[i].Reset();
            for (int i=0; i<m_eyeBones.getSize(); ++i) m_eyeBones[i].Reset();
        }
    }
    if (m_additive && m_refPoseGain < 1.0f) {
        m_refPoseGain = hkMath::clamp(m_refPoseGain + BSCustomUtils::CalcTimeDeltaAdjustedGain(m_refPoseBlendGain,m_timeStep),0.0f,1.0f);
        BlendBoneRefPoseData(m_rootBone);
        for (int i=0; i<m_bones.getSize(); ++i) BlendBoneRefPoseData(m_bones[i]);
    }
}
}   // namespace ns_BSLookAtModifier_update

// @f4 0x141f6dae0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:442
struct Entry {
    uint8_t unk00[0xb0];
    uint32_t value;
    uint8_t unkB4[0x210 - 0xb4];
};

struct Container {
    uint8_t unk000[0x270];
    Entry* firstList;
    int firstCount;
    uint8_t unk27c[0x4];
    Entry* secondList;
    int secondCount;
};

void BSLookAtModifier_ResetGains(Container* container)
{
    for (int i = 0; i < container->firstCount; ++i)
        container->firstList[i].value = 0;

    for (int i = 0; i < container->secondCount; ++i)
        container->secondList[i].value = 0;
}

// @f4 0x141f6db60  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.cpp:452
namespace ns_BSLookAtModifier_BlendBoneRefPoseData {
class hkbNodeInternalStateInfo;

// Havok behavior base classes (layouts only; hkbModifier is 0x58 bytes in the PDB).
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_type;
    hkbNodeInternalStateInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
};

// src: PC_PDB_2019 (BSLookAtModifierBoneData, 0x210 bytes)
struct BSLookAtModifierBoneData
{
    short m_index;
    hkVector4f m_fwdAxisLS;                       // 0x10
    hkVector4f m_upAxisLS;                        // 0x20
    hkBool m_specifyAxesByColor;                  // 0x30
    hkInt8 m_forwardAxisColor;                    // 0x31
    hkInt8 m_upAxisColor;                         // 0x32
    float m_limitAngleDegrees;                    // 0x34
    float m_limitAngleDegreesLeft;                // 0x38
    float m_limitAngleDegreesRight;               // 0x3c
    float m_limitAngleDegreesUp;                  // 0x40
    float m_limitAngleDegreesDown;                // 0x44
    float m_onGain;                               // 0x48
    float m_offGain;                              // 0x4c
    float m_onLeadIn;                             // 0x50
    float m_offLeadIn;                            // 0x54
    hkBool m_rotateAboutAxes;                     // 0x58
    hkBool m_enabled;                             // 0x59
    hkBool m_drawDebugInfo;                       // 0x5a
    hkVector4f m_axisFwdLS;                       // 0x60
    hkVector4f m_axisUpLS;                        // 0x70
    hkVector4f m_axisSideLS;                      // 0x80
    hkVector4f m_currentFwdAxisLS;                // 0x90
    hkQuaternionf m_currentRotMS;                 // 0xa0
    float m_currentGain;                          // 0xb0
    hkQsTransformf m_defaultRefTransformMS;       // 0xc0
    hkQsTransformf m_defaultRefTransformLS;       // 0xf0
    float m_defaultOffsetFwd;                     // 0x120
    float m_defaultOffsetVert;                    // 0x124
    hkQsTransformf m_customRefTransformMS;        // 0x130
    hkQsTransformf m_customRefTransformLS;        // 0x160
    float m_customOffsetFwd;                      // 0x190
    float m_customOffsetVert;                     // 0x194
    hkQsTransformf m_currentRefTransformMS;       // 0x1a0
    hkQsTransformf m_currentRefTransformLS;       // 0x1d0
    float m_currentOffsetFwd;                     // 0x200
    float m_currentOffsetVert;                    // 0x204
};


// src: PC_PDB_2019 (BSLookAtModifier, 0x330 bytes)
class BSLookAtModifier : public hkbModifier
{
public:
    void BlendBoneRefPoseData(BSLookAtModifierBoneData& arBone);

    hkBool m_additive;                                        // 0x58
    hkBool m_clampAdditive;                                   // 0x59
    hkInt8 m_target;                                          // 0x5a
    hkBool m_HeadTrackingOn1;                                 // 0x5b
    hkBool m_HeadTrackingOn2;                                 // 0x5c
    hkInt8 m_characterType;                                   // 0x5d
    BSLookAtModifierBoneData m_rootBone;                      // 0x60
    hkArray<BSLookAtModifierBoneData> m_bones;                // 0x270
    hkArray<BSLookAtModifierBoneData> m_eyeBones;             // 0x280
    hkBool m_useIndividualLimitAngles;                        // 0x290
    float m_limitAngleThresholdDegrees;                       // 0x294
    hkBool m_continueLookOutsideOfLimit;                      // 0x298
    float m_onGain;                                           // 0x29c
    float m_offGain;                                          // 0x2a0
    float m_onLeadIn;                                         // 0x2a4
    float m_offLeadIn;                                        // 0x2a8
    hkBool m_useBoneGains;                                    // 0x2ac
    float m_refPoseBlendGain;                                 // 0x2b0
    int m_restoreDefaultRefPosEventId;                        // 0x2b4
    hkVector4f m_targetLocation;                              // 0x2c0
    hkBool m_targetOutsideLimits;                             // 0x2d0
    hkbEventProperty m_targetOutOfLimitEvent;                 // 0x2d8
    int m_snapToTargetEventId;                                // 0x2e8
    hkBool m_lookActive;                                      // 0x2ec
    hkBool m_modificationActive;                              // 0x2ed
    float m_lookAtCameraX;                                    // 0x2f0
    float m_lookAtCameraY;                                    // 0x2f4
    float m_lookAtCameraZ;                                    // 0x2f8
    hkBool m_drawDebugInfo;                                   // 0x2fc
    hkBool m_prevLookAtTarget;                                // 0x2fd
    hkBool m_targetOutsideLimitsPrev;                         // 0x2fe
    hkBool m_buseCustomRefPose;                               // 0x2ff
    float m_refPoseGain;                                      // 0x300
    hkBool m_snapToTarget;                                    // 0x304
    float m_timeStep;                                         // 0x308
    hkBool m_curLookAtTarget;                                 // 0x30c
    hkVector4f m_curTargetLocation;                           // 0x310
    hkBool m_ballBonesValid;                                  // 0x320
};

// src: PC_PDB_2019 0x141f6db60
void BSLookAtModifier::BlendBoneRefPoseData(BSLookAtModifierBoneData& arBone)
{
    const hkQsTransformf& refTransformLS = m_buseCustomRefPose ? arBone.m_customRefTransformLS : arBone.m_defaultRefTransformLS;
    const hkQsTransformf& refTransformMS = m_buseCustomRefPose ? arBone.m_customRefTransformMS : arBone.m_defaultRefTransformMS;
    const float offsetFwd = m_buseCustomRefPose ? arBone.m_customOffsetFwd : arBone.m_defaultOffsetFwd;
    const float offsetVert = m_buseCustomRefPose ? arBone.m_customOffsetVert : arBone.m_defaultOffsetVert;

    // Q14: the current transforms are named through references; spelled as arBone.m_current... in the calls, the
    // first blend's polarity dot product takes its operands the other way round.
    hkQsTransformf& currentLS = arBone.m_currentRefTransformLS;
    currentLS.setInterpolate4(currentLS, refTransformLS, hkSimdFloat32::fromFloat(m_refPoseGain));
    hkQsTransformf& currentMS = arBone.m_currentRefTransformMS;
    currentMS.setInterpolate4(currentMS, refTransformMS, hkSimdFloat32::fromFloat(m_refPoseGain));
    arBone.m_currentOffsetFwd = (offsetFwd - arBone.m_currentOffsetFwd) * m_refPoseGain + arBone.m_currentOffsetFwd;
    arBone.m_currentOffsetVert = (offsetVert - arBone.m_currentOffsetVert) * m_refPoseGain + arBone.m_currentOffsetVert;
}
}   // namespace ns_BSLookAtModifier_BlendBoneRefPoseData

// @f4 0x141f6e5d0
namespace ns_BSLookAtModifierBoneData_ctor {
struct hkVector4
{
    __m128 quad;

    hkVector4& operator=(const hkVector4& other)
    {
        quad = other.quad;
        return *this;
    }
};

struct hkMatrix3
{
    hkVector4 col0;
    hkVector4 col1;
    hkVector4 col2;
};

struct LimitedTransform
{
    hkMatrix3 first;
    hkMatrix3 second;
    uint32_t unk60;
    uint32_t unk64;
};

struct BSLookAtModifierBoneData
{
    uint16_t m_index;
    hkVector4 m_fwdAxisLS;
    hkVector4 m_upAxisLS;
    uint8_t m_specifyAxesByColor;
    uint8_t m_forwardAxisColor;
    uint8_t m_upAxisColor;
    uint32_t m_limitAngleDegrees;
    uint32_t m_limitAngleDegreesLeft;
    uint32_t m_limitAngleDegreesRight;
    uint32_t m_limitAngleDegreesUp;
    uint32_t m_limitAngleDegreesDown;
    uint32_t m_onGain;
    uint32_t m_offGain;
    uint32_t m_onLeadIn;
    uint32_t m_offLeadIn;
    uint8_t m_rotateAboutAxes;
    uint8_t m_enabled;
    uint8_t m_drawDebugInfo;
    hkVector4 m_axisFwdLS;
    hkVector4 m_axisUpLS;
    hkVector4 m_axisSideLS;
    hkVector4 m_currentFwdAxisLS;
    hkVector4 m_currentRotMS;
    uint32_t m_currentGain;
    LimitedTransform transforms[3];

};

// Copies every member of one settings block into another.
BSLookAtModifierBoneData* BSLookAtModifierBoneData_ctor(BSLookAtModifierBoneData* target, const BSLookAtModifierBoneData& source)
{
    target->m_index = source.m_index;
    target->m_fwdAxisLS = source.m_fwdAxisLS;
    target->m_upAxisLS = source.m_upAxisLS;
    target->m_specifyAxesByColor = source.m_specifyAxesByColor;
    target->m_forwardAxisColor = source.m_forwardAxisColor;
    target->m_upAxisColor = source.m_upAxisColor;
    target->m_limitAngleDegrees = source.m_limitAngleDegrees;
    target->m_limitAngleDegreesLeft = source.m_limitAngleDegreesLeft;
    target->m_limitAngleDegreesRight = source.m_limitAngleDegreesRight;
    target->m_limitAngleDegreesUp = source.m_limitAngleDegreesUp;
    target->m_limitAngleDegreesDown = source.m_limitAngleDegreesDown;
    target->m_onGain = source.m_onGain;
    target->m_offGain = source.m_offGain;
    target->m_onLeadIn = source.m_onLeadIn;
    target->m_offLeadIn = source.m_offLeadIn;
    target->m_rotateAboutAxes = source.m_rotateAboutAxes;
    target->m_enabled = source.m_enabled;
    target->m_drawDebugInfo = source.m_drawDebugInfo;
    target->m_axisFwdLS = source.m_axisFwdLS;
    target->m_axisUpLS = source.m_axisUpLS;
    target->m_axisSideLS = source.m_axisSideLS;
    target->m_currentFwdAxisLS = source.m_currentFwdAxisLS;
    target->m_currentRotMS = source.m_currentRotMS;
    target->m_currentGain = source.m_currentGain;
    target->transforms[0] = source.transforms[0];
    target->transforms[1] = source.transforms[1];
    target->transforms[2] = source.transforms[2];
    return target;
}
}   // namespace ns_BSLookAtModifierBoneData_ctor

// @f4 0x141f6e7e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_BSLookAtModifierBoneData_hkContainerHeapAllocator_dtor {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x210);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_BSLookAtModifierBoneData_hkContainerHeapAllocator_dtor

// @f4 0x141f6e860
namespace ns_BSLookAtModifier_dtor {
// src: checked FO4 array-release reference; target packed reference release, 528-byte element stride, member offsets and base cleanup recovered independently.
struct hkMemoryAllocator{virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void Free(void*,unsigned);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkReferencedObject{virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct RefPtr{hkReferencedObject* value;void Reset(){if(value)value->RemoveReference();value=0;}~RefPtr(){Reset();}};
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(hkMemoryAllocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Record{void* unk000;void* unk008;void* unk010;void* unk018;void* unk020;void* unk028;void* unk030;void* unk038;void* unk040;void* unk048;void* unk050;void* unk058;void* unk060;void* unk068;void* unk070;void* unk078;void* unk080;void* unk088;void* unk090;void* unk098;void* unk0a0;void* unk0a8;void* unk0b0;void* unk0b8;void* unk0c0;void* unk0c8;void* unk0d0;void* unk0d8;void* unk0e0;void* unk0e8;void* unk0f0;void* unk0f8;void* unk100;void* unk108;void* unk110;void* unk118;void* unk120;void* unk128;void* unk130;void* unk138;void* unk140;void* unk148;void* unk150;void* unk158;void* unk160;void* unk168;void* unk170;void* unk178;void* unk180;void* unk188;void* unk190;void* unk198;void* unk1a0;void* unk1a8;void* unk1b0;void* unk1b8;void* unk1c0;void* unk1c8;void* unk1d0;void* unk1d8;void* unk1e0;void* unk1e8;void* unk1f0;void* unk1f8;void* unk200;void* unk208;};
struct BSLookAtModifier{void* unk000;void* unk008;void* unk010;void* unk018;void* unk020;void* unk028;void* unk030;void* unk038;void* unk040;void* unk048;void* unk050;void* unk058;void* unk060;void* unk068;void* unk070;void* unk078;void* unk080;void* unk088;void* unk090;void* unk098;void* unk0a0;void* unk0a8;void* unk0b0;void* unk0b8;void* unk0c0;void* unk0c8;void* unk0d0;void* unk0d8;void* unk0e0;void* unk0e8;void* unk0f0;void* unk0f8;void* unk100;void* unk108;void* unk110;void* unk118;void* unk120;void* unk128;void* unk130;void* unk138;void* unk140;void* unk148;void* unk150;void* unk158;void* unk160;void* unk168;void* unk170;void* unk178;void* unk180;void* unk188;void* unk190;void* unk198;void* unk1a0;void* unk1a8;void* unk1b0;void* unk1b8;void* unk1c0;void* unk1c8;void* unk1d0;void* unk1d8;void* unk1e0;void* unk1e8;void* unk1f0;void* unk1f8;void* unk200;void* unk208;void* unk210;void* unk218;void* unk220;void* unk228;void* unk230;void* unk238;void* unk240;void* unk248;void* unk250;void* unk258;void* unk260;void* unk268;Array<Record> array270,array280;void* unk290;void* unk298;void* unk2a0;void* unk2a8;void* unk2b0;void* unk2b8;void* unk2c0;void* unk2c8;void* unk2d0;void* unk2d8;RefPtr reference;void hkbNode_dtor();void BSLookAtModifier_dtor();};
void BSLookAtModifier::BSLookAtModifier_dtor(){reference.Reset();array280.Clear(hkContainerHeapAllocator_s_alloc);array270.Clear(hkContainerHeapAllocator_s_alloc);hkbNode_dtor();}
}   // namespace ns_BSLookAtModifier_dtor

// @f4 0x141f6e970  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.h:35
namespace ns_BSLookAtModifier_operator_new {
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
void* BSLookAtModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSLookAtModifier_operator_new

// @f4 0x141f6e9a0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifier.h:35
namespace ns_BSLookAtModifier_operator_delete {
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
void BSLookAtModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSLookAtModifier_operator_delete

// @f4 0x141f6eaf0
namespace constraint_detail {
struct hkVector4
{
    __m128 quad;

    hkVector4& operator=(const hkVector4& other)
    {
        quad = other.quad;
        return *this;
    }
};

struct hkMatrix3
{
    hkVector4 col0;
    hkVector4 col1;
    hkVector4 col2;
};

struct LimitedTransform
{
    hkMatrix3 first;
    hkMatrix3 second;
    uint32_t unk60;
    uint32_t unk64;
};

struct ConstraintSettings
{
    uint16_t unk00;
    hkVector4 unk10;
    hkVector4 unk20;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    uint8_t unk58;
    uint8_t unk59;
    uint8_t unk5A;
    hkVector4 unk60;
    hkVector4 unk70;
    hkVector4 unk80;
    hkVector4 unk90;
    hkVector4 unkA0;
    uint32_t unkB0;
    LimitedTransform transforms[3];

};

}

// src: reasoned name from the field-wise copy and destination return.
constraint_detail::ConstraintSettings* CopyConstraintSettings(constraint_detail::ConstraintSettings* target, const constraint_detail::ConstraintSettings* source)
{
    target->unk00 = source->unk00;
    target->unk10 = source->unk10;
    target->unk20 = source->unk20;
    target->unk30 = source->unk30;
    target->unk31 = source->unk31;
    target->unk32 = source->unk32;
    target->unk34 = source->unk34;
    target->unk38 = source->unk38;
    target->unk3C = source->unk3C;
    target->unk40 = source->unk40;
    target->unk44 = source->unk44;
    target->unk48 = source->unk48;
    target->unk4C = source->unk4C;
    target->unk50 = source->unk50;
    target->unk54 = source->unk54;
    target->unk58 = source->unk58;
    target->unk59 = source->unk59;
    target->unk5A = source->unk5A;
    target->unk60 = source->unk60;
    target->unk70 = source->unk70;
    target->unk80 = source->unk80;
    target->unk90 = source->unk90;
    target->unkA0 = source->unkA0;
    target->unkB0 = source->unkB0;
    target->transforms[0] = source->transforms[0];
    target->transforms[1] = source->transforms[1];
    target->transforms[2] = source->transforms[2];
    return target;
}

// @f4 0x141f6ed00  Havok/common/base/container/array/hkarray.inl:20
struct Item {
    char bytes[0x210];
};

// Returns the address of 0x210-byte item `index` of the array the object points to.
Item* hkArrayBase_BSLookAtModifierBoneData_operator_index(Item** array, int index)
{
    return *array + index;
}

// @f4 0x141f6ed10  Havok/common/base/types/hkBaseTypes.h:759
int hkEnum_operator_enum_BSLookAtModifier_TARGET(const signed char* value)
{
    return *value;
}

// @f4 0x141f6ed20
namespace ns_BSLookAtModifier_scalar_deleting_dtor {
void BSLookAtModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLookAtModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLookAtModifier(void* object, uint32_t flags) {
    BSLookAtModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 816 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSLookAtModifier_scalar_deleting_dtor

// @f4 0x141f6edd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_BSLookAtModifierBoneData_clearAndDeallocate {

struct Element
{
    char data[0x210];
};

template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate(hkMemoryAllocator& allocator)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hkArrayBase_BSLookAtModifierBoneData_clearAndDeallocate(hkArray<Element>* array, hkMemoryAllocator* alloc)
{
    array->clearAndDeallocate(*alloc);
}
}   // namespace ns_hkArrayBase_BSLookAtModifierBoneData_clearAndDeallocate

// @f4 0x141f6ee30  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_BSLookAtModifierBoneData_reserve {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)




// class key unknown (no RTTI)
struct BSLookAtModifierBoneData {
    uint8_t data[0x210];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<BSLookAtModifierBoneData>::_reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(BSLookAtModifierBoneData));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_BSLookAtModifierBoneData_reserve

// @f4 0x141f6ee90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BSLookAtModifierBoneData {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x210);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_BSLookAtModifierBoneData
