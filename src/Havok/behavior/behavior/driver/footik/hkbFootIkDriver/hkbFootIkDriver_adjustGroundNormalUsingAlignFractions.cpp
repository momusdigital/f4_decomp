#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "f4_common.h"
#include "hkbContext.h"
#include "havok_base.h"

class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbGeneratorOutput;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbVariableInfo;
class hkbVariableValueSet;

// src: PDB 1.10.155
class hkbFootIkDriverInfo : public hkReferencedObject {
public:
    struct Leg;
    hkArray<Leg, hkContainerHeapAllocator> m_legs;
    float m_raycastDistanceUp;
    float m_raycastDistanceDown;
    float m_originalGroundHeightMS;
    float m_verticalOffset;
    unsigned int m_collisionFilterInfo;
    float m_forwardAlignFraction;
    float m_sidewaysAlignFraction;
};

class hkbCharacterData : public hkReferencedObject {
public:
    char m_characterControllerSetup[0x30];
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_characterPropertyInfos;
    hkArray<int, hkContainerHeapAllocator> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
};

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
};

class hkbCharacter : public hkReferencedObject {
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    hkUint64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};

class hkbFootIkDriver : public hkReferencedObject {
    void adjustGroundNormalUsingAlignFractions(const hkbContext& context,
        const hkQsTransformf& worldFromModel, hkVector4f& groundNormalInOut);
    static void computeAxis(float alignFraction, const hkVector4f& worldAxis,
        hkVector4f& desiredAxisInOut);
};

const hkVector4f& hkbContext_getWorldUpWS(const hkbContext& context);
extern const float MIN_DOT_PRODUCT;  // MIN_DOT_PRODUCT
extern const float MAX_DOT_PRODUCT;  // MAX_DOT_PRODUCT

// src: PC_PDB_2019 0x141727d00
void hkbFootIkDriver::adjustGroundNormalUsingAlignFractions(const hkbContext& context,
    const hkQsTransformf& worldFromModel, hkVector4f& groundNormalInOut)
{
    const hkbCharacterData* characterData = context.m_character->m_setup->m_data;
    const hkbFootIkDriverInfo* driverInfo = characterData->m_footIkDriverInfo;
    if (driverInfo->m_forwardAlignFraction < 1.0f || driverInfo->m_sidewaysAlignFraction < 1.0f) {
        hkVector4f worldForwardWS;
        hkVector4f desiredRightWS;
        hkVector4f worldRightWS;
        hkVector4f desiredForwardWS;
        hkQsTransformf newWorldFromModel;
        // Q14: currentUp and modelRightWS live in two sibling blocks so that they share one stack slot, as the game's
        // frame shows (both at the same offset; with one enclosing scope they get two slots)
        {
            hkVector4f currentUp;
            hkQuaternionf rotation;
            currentUp.setRotatedDir(worldFromModel.m_rotation, characterData->m_modelUpMS);
            const hkVector4f groundNormal = groundNormalInOut;
            currentUp.normalize<3>();
            newWorldFromModel = worldFromModel;
            const hkSimdFloat32 alignmentTolerance = hkSimdFloat32::convert(_mm_set1_ps(1e-3f));
            if (!groundNormal.allEqual<3>(currentUp, alignmentTolerance)) {
                hkQuaternionfUtil::_computeShortestRotation(currentUp, groundNormal, rotation);
                if (rotation.getAngle() > 0.0f) {
                    // Q14: the quaternion product rotation * worldFromModel.m_rotation written out: the kit's
                    // hkQuaternionf::setMul loads the two operands in the other order and broadcasts the real part
                    // from the source register (3 rows); the game takes it from the copied imaginary part
                    const hkVector4f modelImag = worldFromModel.m_rotation.getImag();
                    const hkVector4f adjustmentImag = rotation.getImag();
                    const hkSimdFloat32 adjustmentReal = rotation.getRealPart();
                    const hkSimdFloat32 modelReal = modelImag.getComponent<3>();
                    hkVector4f imag;
                    imag.setCross(adjustmentImag, modelImag);
                    imag.addMul(adjustmentReal, modelImag);
                    imag.addMul(modelReal, adjustmentImag);
                    const hkSimdFloat32 real = (modelReal * adjustmentReal) -
                        adjustmentImag.dot<3>(modelImag);
                    newWorldFromModel.m_rotation.m_vec.setXYZ_W(imag, real);
                }
            }
        }
        {
            desiredRightWS.setRotatedDir(newWorldFromModel.m_rotation,
                context.m_character->m_setup->m_data->m_modelRightMS);
            desiredForwardWS.setRotatedDir(newWorldFromModel.m_rotation,
                context.m_character->m_setup->m_data->m_modelForwardMS);

            hkVector4f modelRightWS;
            modelRightWS.setRotatedDir(worldFromModel.m_rotation,
                context.m_character->m_setup->m_data->m_modelRightMS);
            modelRightWS.normalize<3>();
            const hkVector4f worldUpWS = hkbContext_getWorldUpWS(context);
            const float rightUpDot = worldUpWS.dot<3>(modelRightWS).getReal();
            if (rightUpDot >= MIN_DOT_PRODUCT && rightUpDot <= MAX_DOT_PRODUCT) {
                worldForwardWS.setCross(worldUpWS, modelRightWS);
                worldForwardWS.normalize<3>();
                computeAxis(driverInfo->m_forwardAlignFraction, worldForwardWS, desiredForwardWS);

                worldRightWS.setCross(worldForwardWS, hkbContext_getWorldUpWS(context));
                computeAxis(driverInfo->m_sidewaysAlignFraction, worldRightWS, desiredRightWS);

                const float axesDot = desiredRightWS.dot<3>(desiredForwardWS).getReal();
                const float absAxesDot = hkMath::fabs(axesDot);
                if (hkMath::equal(absAxesDot, 1.0f, 1e-3f)) {
                    groundNormalInOut.setRotatedDir(worldFromModel.m_rotation,
                        context.m_character->m_setup->m_data->m_modelUpMS);
                } else {
                    groundNormalInOut.setCross(desiredRightWS, desiredForwardWS);
                }
                groundNormalInOut.normalize<3>();
            } else {
                groundNormalInOut.setRotatedDir(worldFromModel.m_rotation,
                    context.m_character->m_setup->m_data->m_modelUpMS);
            }
        }
    }
}
