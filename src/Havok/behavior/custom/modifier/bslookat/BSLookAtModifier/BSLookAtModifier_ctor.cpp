#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include "shared/hkbVariableBindingSet.h"
#include "types/hkbNodeInfo.h"
#include "types/hkbEventPayload.h"

class hkbBindable : public hkReferencedObject
{
  public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable *> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
    virtual ~hkbBindable();
};
enum hkbNodeType
{
};
class hkbNode : public hkbBindable
{
  public:
    enum CloneState
    {
    };
    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    hkbNodeInfo *m_nodeInfo;
    virtual ~hkbNode();

  protected:
    hkbNode(const hkbNode &);
};
class hkbModifier : public hkbNode
{
  public:
    hkBool m_enable;
    hkBool m_padModifier[3];
    virtual ~hkbModifier();

  protected:
    __forceinline hkbModifier(const hkbModifier &mod) : hkbNode(mod), m_enable(mod.m_enable)
    {
    }
};
class hkbEventBase
{
  public:
    int m_id;
    hkbEventPayload *m_payload;
    __forceinline explicit hkbEventBase(int id) : m_id(id), m_payload(0)
    {
    }
};
class hkbEventProperty : public hkbEventBase
{
  public:
    __forceinline hkbEventProperty(const hkbEventProperty &other) : hkbEventBase(other.m_id)
    {
        setPayload(other.m_payload);
    }
    __forceinline void setPayload(hkbEventPayload *payload)
    {
        if (payload)
            payload->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = payload;
    }
};

struct BSLookAtModifierBoneData
{
    enum AXIS_COLOR
    {
    };
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<AXIS_COLOR, signed char> m_forwardAxisColor;
    hkEnum<AXIS_COLOR, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    hkVector4f m_currentFwdAxisLS;
    hkQuaternionf m_currentRotMS;
    float m_currentGain;
    hkQsTransformf m_defaultRefTransformMS;
    hkQsTransformf m_defaultRefTransformLS;
    float m_defaultOffsetFwd;
    float m_defaultOffsetVert;
    hkQsTransformf m_customRefTransformMS;
    hkQsTransformf m_customRefTransformLS;
    float m_customOffsetFwd;
    float m_customOffsetVert;
    hkQsTransformf m_currentRefTransformMS;
    hkQsTransformf m_currentRefTransformLS;
    float m_currentOffsetFwd;
    float m_currentOffsetVert;
    BSLookAtModifierBoneData();
    BSLookAtModifierBoneData(const BSLookAtModifierBoneData &);
    BSLookAtModifierBoneData &operator=(const BSLookAtModifierBoneData &);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// Bind this array specialization to the shared heap instance using the SDK copy operation.
template <>
__forceinline hkArray<BSLookAtModifierBoneData> &hkArray<BSLookAtModifierBoneData>::operator=(
    const hkArray<BSLookAtModifierBoneData> &source)
{
    copyFromArray(hkContainerHeapAllocator_s_alloc, source, hkTrait::TypeIsClass());
    return *this;
}

class BSLookAtModifier : public hkbModifier
{
  public:
    enum TARGET
    {
    };
    enum CHARACTER_TYPE
    {
    };
    hkBool m_additive;
    hkBool m_clampAdditive;
    hkEnum<TARGET, signed char> m_target;
    hkBool m_HeadTrackingOn1;
    hkBool m_HeadTrackingOn2;
    hkEnum<CHARACTER_TYPE, signed char> m_characterType;
    BSLookAtModifierBoneData m_rootBone;
    hkArray<BSLookAtModifierBoneData> m_bones;
    hkArray<BSLookAtModifierBoneData> m_eyeBones;
    hkBool m_useIndividualLimitAngles;
    float m_limitAngleThresholdDegrees;
    hkBool m_continueLookOutsideOfLimit;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_useBoneGains;
    float m_refPoseBlendGain;
    int m_restoreDefaultRefPosEventId;
    hkVector4f m_targetLocation;
    hkBool m_targetOutsideLimits;
    hkbEventProperty m_targetOutOfLimitEvent;
    int m_snapToTargetEventId;
    hkBool m_lookActive;
    hkBool m_modificationActive;
    float m_lookAtCameraX;
    float m_lookAtCameraY;
    float m_lookAtCameraZ;
    hkBool m_drawDebugInfo;
    hkBool m_prevLookAtTarget;
    hkBool m_targetOutsideLimitsPrev;
    hkBool m_buseCustomRefPose;
    float m_refPoseGain;
    hkBool m_snapToTarget;
    float m_timeStep;
    hkBool m_curLookAtTarget;
    hkVector4f m_curTargetLocation;
    hkBool m_ballBonesValid;
    virtual ~BSLookAtModifier();
    BSLookAtModifier(const BSLookAtModifier &mod);
};

static_assert(sizeof(hkReferencedObject) == 16, "hkReferencedObject layout");
static_assert(sizeof(hkVector4f) == 16, "hkVector4f layout");
static_assert(sizeof(hkQuaternionf) == 16, "hkQuaternionf layout");
static_assert(sizeof(hkQsTransformf) == 48, "hkQsTransformf layout");
static_assert(sizeof(hkbBindable) == 48, "hkbBindable layout");
static_assert(sizeof(hkbNode) == 80, "hkbNode layout");
static_assert(sizeof(hkbModifier) == 88, "hkbModifier layout");
static_assert(sizeof(hkbEventPayload) == 16, "hkbEventPayload layout");
static_assert(sizeof(hkbEventBase) == 16, "hkbEventBase layout");
static_assert(sizeof(hkbEventProperty) == 16, "hkbEventProperty layout");
static_assert(sizeof(BSLookAtModifierBoneData) == 528, "BSLookAtModifierBoneData layout");
static_assert(sizeof(BSLookAtModifier) == 816, "BSLookAtModifier layout");
static_assert(sizeof(hkArray<BSLookAtModifierBoneData>) == 16, "hkArray<BSLookAtModifierBoneData> layout");
static_assert(offsetof(BSLookAtModifier, m_additive) == 88, "m_additive offset");
static_assert(offsetof(BSLookAtModifier, m_clampAdditive) == 89, "m_clampAdditive offset");
static_assert(offsetof(BSLookAtModifier, m_target) == 90, "m_target offset");
static_assert(offsetof(BSLookAtModifier, m_HeadTrackingOn1) == 91, "m_HeadTrackingOn1 offset");
static_assert(offsetof(BSLookAtModifier, m_HeadTrackingOn2) == 92, "m_HeadTrackingOn2 offset");
static_assert(offsetof(BSLookAtModifier, m_characterType) == 93, "m_characterType offset");
static_assert(offsetof(BSLookAtModifier, m_rootBone) == 96, "m_rootBone offset");
static_assert(offsetof(BSLookAtModifier, m_bones) == 624, "m_bones offset");
static_assert(offsetof(BSLookAtModifier, m_eyeBones) == 640, "m_eyeBones offset");
static_assert(offsetof(BSLookAtModifier, m_useIndividualLimitAngles) == 656, "m_useIndividualLimitAngles offset");
static_assert(offsetof(BSLookAtModifier, m_limitAngleThresholdDegrees) == 660, "m_limitAngleThresholdDegrees offset");
static_assert(offsetof(BSLookAtModifier, m_continueLookOutsideOfLimit) == 664, "m_continueLookOutsideOfLimit offset");
static_assert(offsetof(BSLookAtModifier, m_onGain) == 668, "m_onGain offset");
static_assert(offsetof(BSLookAtModifier, m_offGain) == 672, "m_offGain offset");
static_assert(offsetof(BSLookAtModifier, m_onLeadIn) == 676, "m_onLeadIn offset");
static_assert(offsetof(BSLookAtModifier, m_offLeadIn) == 680, "m_offLeadIn offset");
static_assert(offsetof(BSLookAtModifier, m_useBoneGains) == 684, "m_useBoneGains offset");
static_assert(offsetof(BSLookAtModifier, m_refPoseBlendGain) == 688, "m_refPoseBlendGain offset");
static_assert(offsetof(BSLookAtModifier, m_restoreDefaultRefPosEventId) == 692, "m_restoreDefaultRefPosEventId offset");
static_assert(offsetof(BSLookAtModifier, m_targetLocation) == 704, "m_targetLocation offset");
static_assert(offsetof(BSLookAtModifier, m_targetOutsideLimits) == 720, "m_targetOutsideLimits offset");
static_assert(offsetof(BSLookAtModifier, m_targetOutOfLimitEvent) == 728, "m_targetOutOfLimitEvent offset");
static_assert(offsetof(BSLookAtModifier, m_snapToTargetEventId) == 744, "m_snapToTargetEventId offset");
static_assert(offsetof(BSLookAtModifier, m_lookActive) == 748, "m_lookActive offset");
static_assert(offsetof(BSLookAtModifier, m_modificationActive) == 749, "m_modificationActive offset");
static_assert(offsetof(BSLookAtModifier, m_lookAtCameraX) == 752, "m_lookAtCameraX offset");
static_assert(offsetof(BSLookAtModifier, m_lookAtCameraY) == 756, "m_lookAtCameraY offset");
static_assert(offsetof(BSLookAtModifier, m_lookAtCameraZ) == 760, "m_lookAtCameraZ offset");
static_assert(offsetof(BSLookAtModifier, m_drawDebugInfo) == 764, "m_drawDebugInfo offset");
static_assert(offsetof(BSLookAtModifier, m_prevLookAtTarget) == 765, "m_prevLookAtTarget offset");
static_assert(offsetof(BSLookAtModifier, m_targetOutsideLimitsPrev) == 766, "m_targetOutsideLimitsPrev offset");
static_assert(offsetof(BSLookAtModifier, m_buseCustomRefPose) == 767, "m_buseCustomRefPose offset");
static_assert(offsetof(BSLookAtModifier, m_refPoseGain) == 768, "m_refPoseGain offset");
static_assert(offsetof(BSLookAtModifier, m_snapToTarget) == 772, "m_snapToTarget offset");
static_assert(offsetof(BSLookAtModifier, m_timeStep) == 776, "m_timeStep offset");
static_assert(offsetof(BSLookAtModifier, m_curLookAtTarget) == 780, "m_curLookAtTarget offset");
static_assert(offsetof(BSLookAtModifier, m_curTargetLocation) == 784, "m_curTargetLocation offset");
static_assert(offsetof(BSLookAtModifier, m_ballBonesValid) == 800, "m_ballBonesValid offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_index) == 0, "m_index offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_fwdAxisLS) == 16, "m_fwdAxisLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_upAxisLS) == 32, "m_upAxisLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_specifyAxesByColor) == 48, "m_specifyAxesByColor offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_forwardAxisColor) == 49, "m_forwardAxisColor offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_upAxisColor) == 50, "m_upAxisColor offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_limitAngleDegrees) == 52, "m_limitAngleDegrees offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_limitAngleDegreesLeft) == 56, "m_limitAngleDegreesLeft offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_limitAngleDegreesRight) == 60, "m_limitAngleDegreesRight offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_limitAngleDegreesUp) == 64, "m_limitAngleDegreesUp offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_limitAngleDegreesDown) == 68, "m_limitAngleDegreesDown offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_onGain) == 72, "m_onGain offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_offGain) == 76, "m_offGain offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_onLeadIn) == 80, "m_onLeadIn offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_offLeadIn) == 84, "m_offLeadIn offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_rotateAboutAxes) == 88, "m_rotateAboutAxes offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_enabled) == 89, "m_enabled offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_drawDebugInfo) == 90, "m_drawDebugInfo offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_axisFwdLS) == 96, "m_axisFwdLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_axisUpLS) == 112, "m_axisUpLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_axisSideLS) == 128, "m_axisSideLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_currentFwdAxisLS) == 144, "m_currentFwdAxisLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_currentRotMS) == 160, "m_currentRotMS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_currentGain) == 176, "m_currentGain offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_defaultRefTransformMS) == 192, "m_defaultRefTransformMS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_defaultRefTransformLS) == 240, "m_defaultRefTransformLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_defaultOffsetFwd) == 288, "m_defaultOffsetFwd offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_defaultOffsetVert) == 292, "m_defaultOffsetVert offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_customRefTransformMS) == 304, "m_customRefTransformMS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_customRefTransformLS) == 352, "m_customRefTransformLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_customOffsetFwd) == 400, "m_customOffsetFwd offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_customOffsetVert) == 404, "m_customOffsetVert offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_currentRefTransformMS) == 416, "m_currentRefTransformMS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_currentRefTransformLS) == 464, "m_currentRefTransformLS offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_currentOffsetFwd) == 512, "m_currentOffsetFwd offset");
static_assert(offsetof(BSLookAtModifierBoneData, m_currentOffsetVert) == 516, "m_currentOffsetVert offset");
static_assert(offsetof(hkbBindable, m_variableBindingSet) == 16, "m_variableBindingSet offset");
static_assert(offsetof(hkbBindable, m_cachedBindables) == 24, "m_cachedBindables offset");
static_assert(offsetof(hkbBindable, m_areBindablesCached) == 40, "m_areBindablesCached offset");
static_assert(offsetof(hkbBindable, m_hasEnableChanged) == 41, "m_hasEnableChanged offset");
static_assert(offsetof(hkbNode, m_userData) == 48, "m_userData offset");
static_assert(offsetof(hkbNode, m_name) == 56, "m_name offset");
static_assert(offsetof(hkbNode, m_id) == 64, "m_id offset");
static_assert(offsetof(hkbNode, m_cloneState) == 66, "m_cloneState offset");
static_assert(offsetof(hkbNode, m_type) == 67, "m_type offset");
static_assert(offsetof(hkbNode, m_nodeInfo) == 72, "m_nodeInfo offset");
static_assert(offsetof(hkbModifier, m_enable) == 80, "m_enable offset");
static_assert(offsetof(hkbModifier, m_padModifier) == 81, "m_padModifier offset");
static_assert(offsetof(hkbEventBase, m_id) == 0, "m_id offset");
static_assert(offsetof(hkbEventBase, m_payload) == 8, "m_payload offset");

// src: PC_PDB_2019 0x141f6ddd0
BSLookAtModifier::BSLookAtModifier(const BSLookAtModifier &mod)
    : hkbModifier(mod), m_additive(mod.m_additive), m_clampAdditive(mod.m_clampAdditive), m_target(mod.m_target),
      m_HeadTrackingOn1(mod.m_HeadTrackingOn1), m_HeadTrackingOn2(mod.m_HeadTrackingOn2),
      m_characterType(mod.m_characterType), m_useIndividualLimitAngles(mod.m_useIndividualLimitAngles),
      m_limitAngleThresholdDegrees(mod.m_limitAngleThresholdDegrees),
      m_continueLookOutsideOfLimit(mod.m_continueLookOutsideOfLimit), m_onGain(mod.m_onGain), m_offGain(mod.m_offGain),
      m_onLeadIn(mod.m_onLeadIn), m_offLeadIn(mod.m_offLeadIn), m_useBoneGains(mod.m_useBoneGains),
      m_refPoseBlendGain(mod.m_refPoseBlendGain), m_restoreDefaultRefPosEventId(mod.m_restoreDefaultRefPosEventId),
      m_targetLocation(mod.m_targetLocation), m_targetOutsideLimits(mod.m_targetOutsideLimits),
      m_targetOutOfLimitEvent(mod.m_targetOutOfLimitEvent), m_snapToTargetEventId(mod.m_snapToTargetEventId),
      m_lookActive(mod.m_lookActive), m_modificationActive(mod.m_modificationActive),
      m_lookAtCameraX(mod.m_lookAtCameraX), m_lookAtCameraY(mod.m_lookAtCameraY), m_lookAtCameraZ(mod.m_lookAtCameraZ),
      m_drawDebugInfo(mod.m_drawDebugInfo), m_prevLookAtTarget(mod.m_prevLookAtTarget),
      m_targetOutsideLimitsPrev(mod.m_targetOutsideLimitsPrev), m_buseCustomRefPose(mod.m_buseCustomRefPose),
      m_refPoseGain(mod.m_refPoseGain), m_snapToTarget(mod.m_snapToTarget), m_timeStep(mod.m_timeStep),
      m_curLookAtTarget(mod.m_curLookAtTarget), m_curTargetLocation(mod.m_curTargetLocation),
      m_ballBonesValid(mod.m_ballBonesValid)
{
    m_userData = 0;
    m_rootBone = mod.m_rootBone;
    m_bones = mod.m_bones;
    m_eyeBones = mod.m_eyeBones;
}
