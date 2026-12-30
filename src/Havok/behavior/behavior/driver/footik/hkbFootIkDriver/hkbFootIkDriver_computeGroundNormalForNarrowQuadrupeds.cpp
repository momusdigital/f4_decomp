#include "f4_common.h"
#include "hkbContext.h"
#include "havok_base.h"

class hkbFootIkDriverInfo;
class hkbSpatialQueryInterface;

extern float MIN_DOT_PRODUCT;
extern float MAX_DOT_PRODUCT;

const hkVector4f& hkbContext_getWorldUpWS(const hkbContext* context) throw();

class hkbFootIkDriverInfo : public hkReferencedObject
{
public:
    hkArray<class hkbFootIkDriverInfoLeg> m_legs;
    float m_raycastDistanceUp;
    float m_raycastDistanceDown;
    float m_originalGroundHeightMS;
    float m_verticalOffset;
    hkUint32 m_collisionFilterInfo;
    float m_forwardAlignFraction;
    float m_sidewaysAlignFraction;
    float m_sidewaysSampleWidth;
};

class hkbCharacterData
{
public:
    char m_characterControllerSetup[0x40];
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    char m_characterProperties[0x28];
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
};

class hkbCharacterSetup
{
public:
    char m_setupData[0x40];
    hkRefPtr<hkbCharacterData> m_data;
};

class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();
    virtual hkBool castRay(const hkVector4f& fromWS, const hkVector4f& toWS, hkReal& hitFractionOut, hkVector4f& normalWSOut);
    virtual hkBool castRay(const hkVector4f& fromWS, const hkVector4f& toWS, hkUint32 collisionFilterInfo, hkReal& hitFractionOut, hkVector4f& normalWSOut);
};

class hkbSpatialQueryInterface : public hkaRaycastInterface
{
};

class hkbCharacter
{
public:
    hkbSpatialQueryInterface* getSpatialQueryInterface() const;

    char m_characterData[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;
};

class BSIFootIkRaycastInterfaceDB
{
public:
    virtual void unknown000();
    virtual hkbSpatialQueryInterface* getSpatialQueryInterface(const hkbCharacter* character);
};

extern BSIFootIkRaycastInterfaceDB* BSIFootIkRaycastInterfaceDB_pInstanceS;

class hkaFootPlacementIkSolver;

class hkbFootIkDriver : public hkReferencedObject
{
public:
    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        hkVector4f m_groundNormal;
        hkaFootPlacementIkSolver* m_footIkSolver;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
    };

    hkArray<InternalLegData, hkContainerHeapAllocator> m_internalLegData;
    hkVector4f m_errorOutTranslation;
    hkQuaternionf m_alignWithGroundRotation;
    hkArray<hkQuaternionf, hkContainerHeapAllocator> m_prevAnkleRotLSA;
    hkUint8 m_prevSetup[0x18]; // hkBitField
    float m_worldFromModelFeedback;
    float m_prevIsFootIkEnabled;
    hkBool m_isSetUp;
    hkBool m_isGroundPositionValid;
    hkBool m_isDisabled;
    float m_timeStep;
    float m_worldFromModelFeedbackGainGain;

private:
    bool computePlaneForward(const hkVector4f* const legPositions, const int numLegs, const hkVector4f& forwardWS, const hkVector4f& raycastUp, hkVector4f& desiredForwardWS);
    static void computeAxis(const float fraction, const hkVector4f& axisWS, hkVector4f& desiredAxisWS);

    void computeGroundNormalForNarrowQuadrupeds(hkVector4f* legPositions, int numLegs, const hkbContext& context, const hkQsTransformf& worldFromModel, const hkVector4f& raycastUp, hkVector4f& groundNormal);
};

static_assert(sizeof(hkbFootIkDriver) == 0x80, "driver layout");
static_assert(sizeof(hkbFootIkDriver::InternalLegData) == 0x30, "leg stride");

// src: PC_PDB_2019 0x1417274e0
void hkbFootIkDriver::computeGroundNormalForNarrowQuadrupeds(hkVector4f* legPositions, int numLegs, const hkbContext& context, const hkQsTransformf& worldFromModel, const hkVector4f& raycastUp, hkVector4f& groundNormal)
{
    hkbFootIkDriverInfo* info = context.m_character->m_setup->m_data->m_footIkDriverInfo;

    hkVector4f modelRightWS;
    modelRightWS.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelRightMS);
    modelRightWS.normalize<3>();

    for (int i = 0; i < numLegs; i++)
    {
        hkVector4f legPosition = legPositions[i];
        legPosition.subMul(legPosition.dot<3>(modelRightWS), modelRightWS);
        legPositions[i] = legPosition;
    }

    hkVector4f worldForwardWS;
    hkVector4f desiredRightWS;
    hkVector4f desiredForwardWS;
    {
        hkVector4f forwardWS;
        forwardWS.setCross(raycastUp, modelRightWS);
        forwardWS.normalize<3>();
        if (!computePlaneForward(legPositions, numLegs, forwardWS, raycastUp, desiredForwardWS))
        {
            desiredForwardWS.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelForwardMS);
        }
    }

    const hkVector4f worldUpWS = hkbContext_getWorldUpWS(&context);
    hkVector4f rightWS;
    rightWS.load<4>(modelRightWS.m_quad.m128_f32);
    const hkReal dotWithWorldUp = rightWS.dot<3>(worldUpWS).getReal();
    if (dotWithWorldUp >= MIN_DOT_PRODUCT && dotWithWorldUp <= MAX_DOT_PRODUCT)
    {
        worldForwardWS.setCross(worldUpWS, rightWS);
        worldForwardWS.normalize<3>();

        hkVector4f worldRightWS;
        const hkVector4f upWS = hkbContext_getWorldUpWS(&context);
        worldRightWS.setCross(worldForwardWS, upWS);

        if (info->m_sidewaysSampleWidth == 0.0f)
        {
            hkVector4f groundNormalSum = m_internalLegData[0].m_groundNormal;
            for (int i = 1; i < numLegs; i++)
            {
                groundNormalSum.add(m_internalLegData[i].m_groundNormal);
            }
            groundNormalSum.normalize<3>();

            const hkReal dotWithGroundNormal = desiredForwardWS.dot<3>(groundNormalSum).getReal();
            if (!(dotWithGroundNormal >= MIN_DOT_PRODUCT && dotWithGroundNormal <= MAX_DOT_PRODUCT))
            {
                groundNormal.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
                return;
            }
            else
            {
                desiredRightWS.setCross(desiredForwardWS, groundNormalSum);
                desiredRightWS.normalize<3>();
                computeAxis(info->m_sidewaysAlignFraction, worldRightWS, desiredRightWS);
            }
        }
        else
        {
            hkVector4f upOffset = hkbContext_getWorldUpWS(&context);
            upOffset.mul(hkSimdFloat32(info->m_raycastDistanceUp));
            hkVector4f downOffset = hkbContext_getWorldUpWS(&context);
            downOffset.mul(hkSimdFloat32(-info->m_raycastDistanceDown));
            hkVector4f sideOffset = worldRightWS;
            sideOffset.mul(hkSimdFloat32(info->m_sidewaysSampleWidth));

            hkVector4f rayStartWS;
            hkVector4f rayEndWS;
            hkBool* isHit = hkAllocateStack<hkBool>(2);
            hkVector4f* hitPoints = hkAllocateStack<hkVector4f>(2);

            BSIFootIkRaycastInterfaceDB* raycastInterfaceDB = BSIFootIkRaycastInterfaceDB_pInstanceS;
            hkbSpatialQueryInterface* __restrict spatialQuery = nullptr;
            if (raycastInterfaceDB != nullptr)
            {
                spatialQuery = raycastInterfaceDB->getSpatialQueryInterface(context.m_character);
            }
            hkbCharacter* character = context.m_character;
            if (spatialQuery == nullptr)
            {
                spatialQuery = character->getSpatialQueryInterface();
            }

            for (int i = 0; i < 2; i++)
            {
                rayEndWS.setAdd(sideOffset, worldFromModel.m_translation);
                rayStartWS.setAdd(rayEndWS, upOffset);
                rayEndWS.add(downOffset);
                hkVector4f normal = hkVector4f::getConstant<HK_QUADREAL_0>();
                hkReal hitFraction = 3.40282e+38f;

                if (spatialQuery->castRay(rayStartWS, rayEndWS, info->m_collisionFilterInfo, hitFraction, normal))
                {
                    hitPoints[i] = rayStartWS;
                    hitPoints[i].setInterpolate(rayStartWS, rayEndWS, hkSimdFloat32(hitFraction));
                    isHit[i] = true;
                }

                sideOffset.mul(hkSimdFloat32(-1.0f));
            }

            if (!(isHit[0] || isHit[1]))
            {
                desiredRightWS = modelRightWS;
            }
            else
            {
                hkVector4f leftPoint;
                hkVector4f rightPoint;
                if (isHit[1])
                {
                    leftPoint = hitPoints[1];
                    rightPoint = isHit[0] ? hitPoints[0] : worldFromModel.m_translation;
                }
                else
                {
                    leftPoint = worldFromModel.m_translation;
                    rightPoint = hitPoints[0];
                }
                desiredRightWS.setSub(rightPoint, leftPoint);
                desiredRightWS.normalize<3>();
                computeAxis(info->m_sidewaysAlignFraction, worldRightWS, desiredRightWS);
            }

            hkDeallocateStack<hkVector4f>(hitPoints, 2);
            hkDeallocateStack<hkBool>(isHit, 2);
        }

        computeAxis(info->m_forwardAlignFraction, worldForwardWS, desiredForwardWS);

        const hkReal cosAngle = desiredRightWS.dot<3>(desiredForwardWS).getReal();
        if (cosAngle >= MIN_DOT_PRODUCT && cosAngle <= MAX_DOT_PRODUCT)
        {
            groundNormal.setCross(desiredRightWS, desiredForwardWS);
        }
        else
        {
            groundNormal.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
        }
        groundNormal.normalize<3>();
    }
    else
    {
        groundNormal.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
    }
}
