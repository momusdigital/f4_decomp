// Functions of Havok/behavior/behavior/modifier/handik/hkbHandIkModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkLocalFrame.h"
#include "hkbContext.h"
#include "types/hkbNodeInfo.h"
#include "types/hkbHandle.h"

// @f4 0x141ee2150  Havok/behavior/behavior/modifier/handik/hkbHandIkModifier.cpp:305
class hkbCharacter;
class hkbVariableBindingSet;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    virtual void update(const hkbContext& context, hkReal timestep);

private:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
    hkBool m_enable;
};


class hkbHandIkModifier : public hkbModifier
{
public:
    virtual void update(const hkbContext& context, hkReal timestep);

private:
    struct Hand;
    struct InternalHandData
    {
        hkVector4f m_targetPositionMS;
        hkQuaternionf m_targetRotationMS;
        hkVector4f m_targetNormalMS;
        hkbHandle m_targetHandle;
        hkReal m_transformFraction;
        hkReal m_targetTransformFraction;
        hkReal m_normalFraction;
        hkReal m_targetNormalFraction;
        hkReal m_fadeInDuration;
        hkReal m_fadeOutDuration;
        hkReal m_previousOnFraction;
    };

    hkArray<Hand> m_hands;
    hkInt8 m_fadeCurve;
    hkArray<InternalHandData> m_internalHandData;
};

// src: PC_PDB_2019 0x141ee2150
void hkbHandIkModifier::update(const hkbContext&, hkReal timestep)
{
    const int numHands = m_internalHandData.getSize();
    for (int i = 0; i < numHands; ++i) {
        InternalHandData& hand = m_internalHandData[i];
        const hkReal targetTransformFraction = hand.m_targetTransformFraction;
        const hkReal transformFraction = hand.m_transformFraction;
        const hkReal fadeOutDuration = hand.m_fadeOutDuration;
        const hkReal fadeInDuration = hand.m_fadeInDuration;
        const hkReal transformDelta = targetTransformFraction - transformFraction;
        if (transformDelta > 0.0f) {
            if (fadeInDuration == 0.0f) {
                hand.m_transformFraction = targetTransformFraction;
            } else {
                hand.m_transformFraction =
                    hkMath::_min2(targetTransformFraction, transformFraction + timestep / fadeInDuration);
            }
        } else if (transformDelta < 0.0f) {
            if (fadeOutDuration == 0.0f) {
                hand.m_transformFraction = targetTransformFraction;
            } else {
                hand.m_transformFraction =
                    hkMath::_max2(targetTransformFraction, transformFraction - timestep / fadeOutDuration);
            }
        }

        const hkReal targetNormalFraction = hand.m_targetNormalFraction;
        const hkReal normalFraction = hand.m_normalFraction;
        const hkReal normalDelta = targetNormalFraction - normalFraction;
        if (normalDelta > 0.0f) {
            if (fadeInDuration == 0.0f) {
                hand.m_normalFraction = targetNormalFraction;
            } else {
                hand.m_normalFraction =
                    hkMath::_min2(targetNormalFraction, normalFraction + timestep / fadeInDuration);
            }
        } else if (normalDelta < 0.0f) {
            if (fadeOutDuration == 0.0f) {
                hand.m_normalFraction = targetNormalFraction;
            } else {
                hand.m_normalFraction =
                    hkMath::_max2(targetNormalFraction, normalFraction - timestep / fadeOutDuration);
            }
        }
    }
}
