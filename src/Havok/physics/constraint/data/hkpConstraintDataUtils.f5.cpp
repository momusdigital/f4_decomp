// Functions of Havok/physics/constraint/data/hkpConstraintDataUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkpTwistLimitConstraintAtom.h"
#include "types/hkpConeLimitConstraintAtom.h"
#include "types/hkpAngLimitConstraintAtom.h"

// @f4 0x1417bfe30  Havok/physics/constraint/data/hkpConstraintDataUtils.cpp:232
// src: PC_PDB_2019 0x1417bfe30

class hkpConstraintData : public hkReferencedObject {
public:
    enum { LIMITED_HINGE = 2, RAGDOLL = 7 };
    virtual int getType() const = 0;
    hkUint64 m_userData;
};

struct hkpSetLocalTransformsConstraintAtom {
    hkUint16 m_type;
    hkTransformf m_transformA;
    hkTransformf m_transformB;
};
class hkpRagdollConstraintData : public hkpConstraintData {
public:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkUint8 stabilizationMotorAndFriction[128];
        hkpTwistLimitConstraintAtom m_twistLimit;
        hkpConeLimitConstraintAtom m_coneLimit, m_planesLimit;
        hkUint8 ballSocket[16];
    } m_atoms;
};
class hkpLimitedHingeConstraintData : public hkpConstraintData {
public:
    struct Atoms {
        hkpSetLocalTransformsConstraintAtom m_transforms;
        hkUint8 stabilizationMotorAndFriction[72];
        hkpAngLimitConstraintAtom m_angLimit;
        hkUint8 angularAndBallSocket[40];
    } m_atoms;
};
static_assert(sizeof(hkpRagdollConstraintData)==416 && sizeof(hkpLimitedHingeConstraintData)==304, "constraints");
extern "C" void hkInternalConstraintUtils_calcRelativeAngle(const hkVector4f&, const hkVector4f&, const hkVector4f&,
    const hkVector4f&, hkVector4f&, hkReal&);
extern const char str_This_type_of_constraint_is_not_supported[];
// hkError::messageAssert, pending a shared binding
int hkError_messageWarning(int, const char*, const char*, int);
extern const char str_Data_hkpConstraintDataUtils_cpp[]; // Data\\hkpConstraintDataUtils.cpp

static const hkReal angleTolerance = 0.01f;
namespace hkpConstraintDataUtils {
hkResult loosenConstraintLimits(hkpConstraintData* data, const hkTransformf& bodyATransform, const hkTransformf& bodyBTransform)
{
    const hkReal halfPi = 1.57079632679f;
    switch (data->getType()) {
    case hkpConstraintData::RAGDOLL:
    {
        hkpRagdollConstraintData::Atoms& atoms = static_cast<hkpRagdollConstraintData*>(data)->m_atoms;
        const hkRotationf& a = atoms.m_transforms.m_transformA.getRotation();
        const hkRotationf& b = atoms.m_transforms.m_transformB.getRotation();
        hkpConeLimitConstraintAtom& cone = atoms.m_coneLimit;
        hkpConeLimitConstraintAtom& planes = atoms.m_planesLimit;
        hkVector4f twistAxisInA_WS, twistAxisInB_WS, planeA, planeB;
        twistAxisInA_WS._setRotatedDir(bodyATransform.getRotation(),a.getColumn(cone.m_twistAxisInA));
        twistAxisInB_WS._setRotatedDir(bodyBTransform.getRotation(),b.getColumn(cone.m_refAxisInB));
        planeA._setRotatedDir(bodyATransform.getRotation(),a.getColumn(planes.m_twistAxisInA));
        planeB._setRotatedDir(bodyBTransform.getRotation(),b.getColumn(planes.m_refAxisInB));
        hkVector4f dots;
        dots.set(twistAxisInA_WS.dot<3>(twistAxisInB_WS),planeA.dot<3>(planeB),
            hkSimdFloat32::getConstant<HK_QUADREAL_0>(),hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        hkVector4fUtil::aCos(dots, dots);
        hkReal coneAngle = dots.getComponent<0>().getReal();
        hkReal planeAngle = dots.getComponent<1>().getReal();
        cone.m_maxAngle = hkMath::max2(cone.m_maxAngle, coneAngle + angleTolerance);
        if (planeAngle <= halfPi)
            planes.m_maxAngle = hkMath::max2(planes.m_maxAngle, halfPi - planeAngle + angleTolerance);
        else
            planes.m_minAngle = hkMath::min2(planes.m_minAngle, -(planeAngle - halfPi) - angleTolerance);

        hkpTwistLimitConstraintAtom& twist = atoms.m_twistLimit;
        hkVector4f planeAxisB_WS, planeAxisA_WS, currentTwistAxis_WS;
        twistAxisInA_WS._setRotatedDir(bodyATransform.getRotation(),a.getColumn(twist.m_twistAxis));
        twistAxisInB_WS._setRotatedDir(bodyBTransform.getRotation(),b.getColumn(twist.m_twistAxis));
        planeAxisA_WS._setRotatedDir(bodyATransform.getRotation(),a.getColumn(twist.m_refAxis));
        planeAxisB_WS._setRotatedDir(bodyBTransform.getRotation(),b.getColumn(twist.m_refAxis));
        hkReal currentTwistAngle;
        hkInternalConstraintUtils_calcRelativeAngle(twistAxisInA_WS,twistAxisInB_WS,planeAxisA_WS,
            planeAxisB_WS,currentTwistAxis_WS,currentTwistAngle);
        if (currentTwistAngle >= 0.0f)
            twist.m_maxAngle = hkMath::max2(twist.m_maxAngle, currentTwistAngle + 0.01f);
        else
            twist.m_minAngle = hkMath::min2(twist.m_minAngle, currentTwistAngle - 0.01f);
        break;
    }
    case hkpConstraintData::LIMITED_HINGE:
    {
        hkpLimitedHingeConstraintData::Atoms& atoms = static_cast<hkpLimitedHingeConstraintData*>(data)->m_atoms;
        const hkRotationf& a = atoms.m_transforms.m_transformA.getRotation();
        const hkRotationf& b = atoms.m_transforms.m_transformB.getRotation();
        hkVector4f refAxisInA_WS, refAxisInB_WS, planeAxisB_WS;
        refAxisInA_WS._setRotatedDir(bodyATransform.getRotation(),a.getColumn<1>());
        refAxisInB_WS._setRotatedDir(bodyBTransform.getRotation(),b.getColumn<1>());
        planeAxisB_WS._setRotatedDir(bodyBTransform.getRotation(),b.getColumn<2>());
        hkSimdFloat32 cosine;
        cosine.setClamped(refAxisInB_WS.dot<3>(refAxisInA_WS),hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(),
            hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 angle = hkVector4fUtil::aCos(cosine);
        angle.setFlipSign(angle, planeAxisB_WS.dot<3>(refAxisInA_WS).lessZero());
        hkReal currentTwistAngle = angle.getReal();
        hkpAngLimitConstraintAtom& limit = atoms.m_angLimit;
        if (currentTwistAngle >= 0.0f)
            limit.m_maxAngle = hkMath::max2(limit.m_maxAngle, currentTwistAngle + 0.01f);
        else
            limit.m_minAngle = hkMath::min2(limit.m_minAngle, currentTwistAngle - 0.01f);
        break;
    }
    default:
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf,sizeof(assertBuf));
            ostr << str_This_type_of_constraint_is_not_supported;
            hkError_messageWarning(0x7a501290,assertBuf,str_Data_hkpConstraintDataUtils_cpp,350);
        }
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}
