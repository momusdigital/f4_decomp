#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_2
#include "hkPlanarPrelude.h"

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};
struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS, m_upAxisLS;
    bool m_specifyAxesByColor;
    signed char m_forwardAxisColor, m_upAxisColor;
    float m_limitAngleDegrees, m_limitAngleDegreesLeft, m_limitAngleDegreesRight, m_limitAngleDegreesUp, m_limitAngleDegreesDown;
    float m_onGain, m_offGain, m_onLeadIn, m_offLeadIn;
    bool m_rotateAboutAxes, m_enabled, m_drawDebugInfo;
    hkVector4f m_axisFwdLS, m_axisUpLS, m_axisSideLS, m_currentFwdAxisLS;
    hkQuaternionf m_currentRotMS;
    float m_currentGain;
    hkQsTransformf m_defaultRefTransformMS, m_defaultRefTransformLS;
    float m_defaultOffsetFwd, m_defaultOffsetVert;
    hkQsTransformf m_customRefTransformMS, m_customRefTransformLS;
    float m_customOffsetFwd, m_customOffsetVert;
    hkQsTransformf m_currentRefTransformMS, m_currentRefTransformLS;
    float m_currentOffsetFwd, m_currentOffsetVert;
    void Init(const hkaSkeleton& arSkeletonC);
    void Reset();
};
extern void BSLookAtModifierUtils_ComputeRefPoseBoneModelSpaceTransform(const hkaSkeleton&, const BSLookAtModifierBoneData&, hkQsTransformf&);

// src: PC_PDB_2019 0x141f77aa0
void BSLookAtModifierBoneData::Init(const hkaSkeleton& arSkeletonC) {
    m_customRefTransformMS = hkQsTransformf::getIdentity();
    m_customRefTransformLS = m_customRefTransformMS;
    m_defaultRefTransformLS = arSkeletonC.m_referencePose[m_index];
    BSLookAtModifierUtils_ComputeRefPoseBoneModelSpaceTransform(arSkeletonC, *this, m_defaultRefTransformMS);
    m_currentRefTransformLS = m_defaultRefTransformLS;
    m_currentRefTransformMS = m_defaultRefTransformMS;
    if (m_specifyAxesByColor) {
        hkRotationf rot;
        rot.setIdentity();
        m_axisFwdLS = rot.getColumn(m_forwardAxisColor);
        m_axisUpLS = rot.getColumn(m_upAxisColor);
    } else {
        m_axisFwdLS = m_fwdAxisLS;
        m_axisUpLS = m_upAxisLS;
    }
    m_axisFwdLS.normalize<3>();
    m_axisUpLS.normalize<3>();
    m_axisSideLS.setCross(m_axisFwdLS, m_axisUpLS);
    m_axisSideLS.normalize<3>();
    Reset();
}
