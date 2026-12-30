// Functions of Havok/behavior/behavior/modifier/rotatecharacter/hkbRotateCharacterModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141fd36d0  Havok/behavior/behavior/modifier/rotatecharacter/hkbRotateCharacterModifierUtils.cpp:18
#pragma push_macro("NDEBUG")
#ifndef NDEBUG
#define NDEBUG
#endif

// src: PC_PDB_2019 hkbBindable and its actual primary base.
class hkbVariableBindingSet;
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 hkbNode.
enum hkbNodeType {};
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};
    hkUint64 m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PC_PDB_2019 hkbModifier; m_padModifier is a real PDB field.
class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkBool m_padModifier[3];
};

// src: PC_PDB_2019 hkbRotateCharacterModifier.
class hkbRotateCharacterModifier : public hkbModifier
{
public:
    hkReal m_degreesPerSecond;
    hkReal m_speedMultiplier;
    hkVector4f m_axisOfRotation;
    hkReal m_angle;
};

class hkbRotateCharacterModifierUtils
{
public:
    static void modifyInternal(hkbRotateCharacterModifier& mod,
        const hkQsTransformf& oldWorldFromModel, const hkVector4f& modelUpMS,
        hkQsTransformf& worldFromModelInOut, hkReal timeOffset);
};

static_assert(sizeof(hkbBindable) == 48 && sizeof(hkbNode) == 80
    && sizeof(hkbModifier) == 88 && sizeof(hkbRotateCharacterModifier) == 128,
    "PDB modifier inheritance and fields");

// src: PC_PDB_2019 0x141fd36d0
void hkbRotateCharacterModifierUtils::modifyInternal(
    hkbRotateCharacterModifier& mod, const hkQsTransformf& oldWorldFromModel,
    const hkVector4f& modelUpMS, hkQsTransformf& worldFromModelInOut,
    hkReal timeOffset)
{
    const hkReal angle = mod.m_degreesPerSecond * 0.017453292f
        * mod.m_speedMultiplier * timeOffset + mod.m_angle;
    if (angle == 0.0f)
        return;

    hkQsTransformf worldFromModel(oldWorldFromModel);
    hkQsTransformf relativeTransform;
    relativeTransform.setMulInverseMul(worldFromModel, worldFromModelInOut);

    hkQuaternionf quat;
    if (mod.m_axisOfRotation.equals3(hkVector4f::getZero(), 0.001f))
        quat.setAxisAngle(modelUpMS, angle);
    else
    {
        mod.m_axisOfRotation.normalize<3>();
        quat.setAxisAngle(mod.m_axisOfRotation, angle);
    }

    worldFromModel.m_rotation.mul(quat);
    worldFromModel.setMul(worldFromModel, relativeTransform);
    worldFromModel.m_rotation.normalize();
    worldFromModelInOut = worldFromModel;
}
#pragma pop_macro("NDEBUG")
