#include "f4_common.h"
#include "hkbContext.h"
#include "havok_base.h"

// Behavior character types, only the members this function reads (layouts: src: PDB 1.10.155).
class hkbCharacterData
{
public:
    char m_referencedObjectAndControllerSetup[0x40];
    hkVector4f m_modelUpMS;        // 0x40
    hkVector4f m_modelForwardMS;   // 0x50
    hkVector4f m_modelRightMS;     // 0x60
};

class hkbCharacterSetup
{
public:
    char m_referencedObjectAndBindings[0x40];
    hkRefPtr<const hkbCharacterData> m_data;   // 0x40
};

class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();
    // VS2012 lays an overload group out in reverse: the filtered cast is slot 1.
    virtual hkBool castRay(const hkVector4f& fromWS, const hkVector4f& toWS, hkReal& hitFractionOut, hkVector4f& normalWSOut);
    virtual hkBool castRay(const hkVector4f& fromWS, const hkVector4f& toWS, hkUint32 collisionFilterInfo, hkReal& hitFractionOut, hkVector4f& normalWSOut);
};

class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
    virtual void getNearbyRigidBodies(const hkVector4f& point, hkReal radius, hkUint32 collisionFilterInfo, hkArray<hkReferencedObject*>& rigidBodies);
    virtual void lock();
    virtual void unlock();
};

class hkbCharacter
{
public:
    hkbSpatialQueryInterface* getSpatialQueryInterface() const;

    char m_referencedObjectToDrivers[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
};

const hkVector4f& hkbContext_getWorldUpWS(const hkbContext* context);   // hkbContext::getWorldUpWS

// Buffer on the thread's LIFO stack allocator (Havok's hkLocalBuffer).
template <typename T>
class hkLocalBuffer
{
public:
    __forceinline hkLocalBuffer(int n) : m_p(hkAllocateStack<T>(n)), m_n(n) {}
    __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(m_p, m_n); }
    __forceinline T& operator[](int i) { return m_p[i]; }
    __forceinline T* begin() { return m_p; }

private:
    T* m_p;
    int m_n;
};

// The shortest rotation that takes one unit direction onto another (Havok's hkQuaternionf::setShortestRotation).
__forceinline void setShortestRotation(hkQuaternionf& rotation, hkVector4fParameter from, hkVector4fParameter to)
{
    const hkSimdFloat32 dotProd = from.dot<3>(to);
    const hkSimdFloat32 nearlyOne = hkSimdFloat32::fromFloat(1.0f - 1e-5f);
    if (dotProd > nearlyOne)
    {
        rotation.setIdentity();
    }
    else if (dotProd < -nearlyOne)
    {
        rotation.setFlippedRotation(from);
    }
    else
    {
        const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        hkSimdFloat32 cosSqr;
        cosSqr.setAddMul(half, dotProd, half);
        const hkSimdFloat32 invCosT2 = cosSqr.sqrtInverse();

        hkVector4f cross;
        cross.setCross(from, to);

        hkSimdFloat32 rescaleSin;
        rescaleSin.setMul(invCosT2, half);
        if (dotProd < hkSimdFloat32::fromFloat(-1.0f + 1e-3f))
        {
            const hkSimdFloat32 sinSqr = cosSqr - dotProd;
            rescaleSin = sinSqr * sinSqr.sqrtInverse() * cross.lengthInverse<3>();
        }
        cross.mul(rescaleSin);
        hkSimdFloat32 cosT2;
        cosT2.setMul(cosSqr, invCosT2);
        cross.setComponent<3>(cosT2);
        rotation.m_vec = cross;
    }
}

class hkaFootPlacementIkSolver;

class hkbFootIkModifier
{
public:
    enum AlignMode
    {
        ALIGN_MODE_FORWARD_RIGHT = 0,
        ALIGN_MODE_FORWARD = 1,
    };

    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        hkaFootPlacementIkSolver* m_footIkSolver;
    };

private:
    void computeGroundNormal(const hkbContext& context, const hkQsTransformf& worldFromModel, const hkVector4f& raycastUp, hkVector4f& groundNormal);
    bool computePlaneNormal(const hkVector4f* const points, int numPoints, const hkVector4f& up, hkVector4f& planeNormal);
    bool computePlaneForward(const hkVector4f* const points, int numPoints, const hkVector4f& forward, const hkVector4f& up, hkVector4f& planeForward);

public:
    char m_modifierGainsAndLegs[0x98];
    hkReal m_raycastDistanceUp;        // 0x98
    hkReal m_raycastDistanceDown;      // 0x9c
    hkReal m_originalGroundHeightMS;   // 0xa0
    hkReal m_errorOut;                 // 0xa4
    hkReal m_verticalOffset;           // 0xa8
    hkUint32 m_collisionFilterInfo;    // 0xac
    hkReal m_forwardAlignFraction;     // 0xb0
    hkReal m_sidewaysAlignFraction;    // 0xb4
    hkReal m_sidewaysSampleWidth;      // 0xb8
    hkBool m_useTrackData;             // 0xbc
    hkBool m_lockFeetWhenPlanted;      // 0xbd
    hkBool m_useCharacterUpVector;     // 0xbe
    hkBool m_keepSourceFootEndAboveGround;   // 0xbf
    hkEnum<AlignMode, hkInt8> m_alignMode;   // 0xc0
    hkArray<InternalLegData> m_internalLegData;   // 0xc8
};

// src: PC_PDB_2019 0x141edb040
void hkbFootIkModifier::computeGroundNormal(const hkbContext& context, const hkQsTransformf& worldFromModel, const hkVector4f& raycastUp, hkVector4f& groundNormal)
{
    hkVector4f modelRightWS;
    modelRightWS.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelRightMS);
    modelRightWS.normalize<3>();

    const int numLegs = m_internalLegData.getSize();
    hkLocalBuffer<hkVector4f> groundPoints(numLegs);
    for (int i = 0; i < numLegs; i++)
    {
        groundPoints[i] = m_internalLegData[i].m_groundPosition;
        if (m_alignMode == ALIGN_MODE_FORWARD)
        {
            // project onto the plane through the model's right axis
            groundPoints[i].subMul(modelRightWS.dot<3>(groundPoints[i]), modelRightWS);
        }
    }

    if (m_alignMode == ALIGN_MODE_FORWARD)
    {
        hkVector4f worldForwardWS;
        hkVector4f desiredRightWS;
        hkVector4f desiredForwardWS;
        {
            hkVector4f forwardWS;
            forwardWS.setCross(raycastUp, modelRightWS);
            forwardWS.normalize<3>();
            if (!computePlaneForward(groundPoints.begin(), numLegs, forwardWS, raycastUp, desiredForwardWS))
            {
                desiredForwardWS.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelForwardMS);
            }
        }

        const hkVector4f worldUpWS = hkbContext_getWorldUpWS(&context);
        worldForwardWS.setCross(worldUpWS, modelRightWS);
        if (worldForwardWS.lengthSquared<3>().getReal() >= 1.192092896e-07f)
        {
            worldForwardWS.normalize<3>();

            if (m_forwardAlignFraction < 1.0f)
            {
                hkQuaternionf rotation;
                setShortestRotation(rotation, worldForwardWS, desiredForwardWS);
                const hkReal angle = rotation.getAngle() * m_forwardAlignFraction;
                if (rotation.getAngle() > 0.0f && angle > 0.0f)
                {
                    hkVector4f rotationAxis;
                    rotation.getAxis(rotationAxis);
                    rotation.setAxisAngle(rotationAxis, angle);
                    desiredForwardWS.setRotatedDir(rotation, worldForwardWS);
                    desiredForwardWS.normalize<3>();
                }
                else
                {
                    desiredForwardWS = worldForwardWS;
                }
            }

            hkVector4f worldRightWS;
            const hkVector4f upWS = hkbContext_getWorldUpWS(&context);
            worldRightWS.setCross(worldForwardWS, upWS);

            if (m_sidewaysSampleWidth == 0.0f)
            {
                desiredRightWS = worldRightWS;
            }
            else
            {
                hkVector4f upOffset = hkbContext_getWorldUpWS(&context);
                upOffset.mul(hkSimdFloat32(m_raycastDistanceUp));
                hkVector4f downOffset = hkbContext_getWorldUpWS(&context);
                downOffset.mul(hkSimdFloat32(-m_raycastDistanceDown));
                hkVector4f sideOffset = worldRightWS;
                sideOffset.mul(hkSimdFloat32(m_sidewaysSampleWidth));

                hkVector4f rayStartWS;
                hkVector4f rayEndWS;
                hkReal hitFraction;
                hkLocalBuffer<hkBool> isHit(2);
                hkLocalBuffer<hkVector4f> hitPoints(2);
                for (int i = 0; i < 2; i++)
                {
                    hkVector4f normal;

                    rayEndWS.setAdd(sideOffset, worldFromModel.m_translation);
                    rayStartWS.setAdd(rayEndWS, upOffset);
                    rayEndWS.add(downOffset);
                    hitFraction = 3.40282e+38f;
                    normal = hkVector4f::getConstant<HK_QUADREAL_0>();

                    hkbSpatialQueryInterface* spatialQuery = context.m_character->getSpatialQueryInterface();
                    spatialQuery->lock();
                    const bool hit = spatialQuery->castRay(rayStartWS, rayEndWS, m_collisionFilterInfo, hitFraction, normal);
                    spatialQuery->unlock();

                    if (hit)
                    {
                        hitPoints[i] = rayStartWS;
                        hitPoints[i].setInterpolate(rayStartWS, rayEndWS, hkSimdFloat32(hitFraction));
                        isHit[i] = true;
                    }

                    // the second ray is cast on the other side
                    sideOffset.mul(hkSimdFloat32(-1.0f));
                }

                if (isHit[0] || isHit[1])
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

                    if (m_sidewaysAlignFraction < 1.0f)
                    {
                        hkQuaternionf rotation;
                        setShortestRotation(rotation, worldRightWS, desiredRightWS);
                        const hkReal angle = rotation.getAngle() * m_sidewaysAlignFraction;
                        if (rotation.getAngle() > 0.0f && angle > 0.0f)
                        {
                            hkVector4f rotationAxis;
                            rotation.getAxis(rotationAxis);
                            rotation.setAxisAngle(rotationAxis, angle);
                            desiredRightWS.setRotatedDir(rotation, worldRightWS);
                            desiredRightWS.normalize<3>();
                        }
                        else
                        {
                            desiredRightWS = worldRightWS;
                        }
                    }
                }
                else
                {
                    desiredRightWS = modelRightWS;
                }
            }

            const hkReal cosAngle = hkMath::fabs(desiredRightWS.dot<3>(desiredForwardWS).getReal());
            if (hkMath::equal(cosAngle, 1.0f, 1e-3f))
            {
                groundNormal.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
            }
            else
            {
                groundNormal.setCross(desiredRightWS, desiredForwardWS);
            }
            groundNormal.normalize<3>();
        }
    }
    else
    {
        if (!computePlaneNormal(groundPoints.begin(), numLegs, raycastUp, groundNormal))
        {
            groundNormal.setRotatedDir(worldFromModel.m_rotation, context.m_character->m_setup->m_data->m_modelUpMS);
        }
    }
}
