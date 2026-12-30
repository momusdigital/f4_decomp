// Functions of Havok/behavior/behavior/modifier/twist/hkbTwistModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkbVariableBindingSet.h"

// @f4 0x141ef68d0  Havok/behavior/behavior/modifier/twist/hkbTwistModifier.cpp:95
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;

class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& skeleton, short startBoneIndex,
        short endBoneIndex, hkArray<short>& output);
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    unsigned __int64 m_userData;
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

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

enum hkbNodeType : unsigned char;

class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    enum CloneState : signed char;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    class hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
};

class hkbTwistModifier : public hkbModifier
{
public:
    enum SetAngleMethod : signed char;
    enum RotationAxisCoordinates : signed char;

    hkVector4f m_axisOfRotation;
    float m_twistAngle;
    short m_startBoneIndex;
    short m_endBoneIndex;
    hkEnum<SetAngleMethod, signed char> m_setAngleMethod;
    hkEnum<RotationAxisCoordinates, signed char> m_rotationAxisCoordinates;
    hkBool m_isAdditive;
    hkArray<short> m_boneChainIndices;
    hkArray<short> m_parentBoneIndices;

    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

protected:
    void getBonesForChain(short& startBoneIndex, short& endBoneIndex) const;
};

// src: PC_PDB_2019 0x141ef6b10
// @f4-second-body 0x141ef6b10
void hkbTwistModifier::getBonesForChain(short& startBoneIndex, short& endBoneIndex) const
{
    startBoneIndex = m_startBoneIndex;
    endBoneIndex = m_endBoneIndex;
    if (startBoneIndex > endBoneIndex)
    {
        startBoneIndex = m_endBoneIndex;
        endBoneIndex = m_startBoneIndex;
    }
}

// src: PC_PDB_2019 0x141ef68d0
bool hkbTwistModifier::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    short startBoneIndex;
    short endBoneIndex;
    getBonesForChain(startBoneIndex, endBoneIndex);

    const hkbVariableBindingSet* bindings = m_variableBindingSet.val();
    const bool startValid = startBoneIndex >= 0 ||
        (bindings && bindings->findBindingByMemberPath("startBoneIndex"));
    const bool endValid = endBoneIndex >= 0 ||
        (bindings && bindings->findBindingByMemberPath("endBoneIndex"));

    if (!startValid || !endValid)
    {
        errorString = "You must specify the start and end bone indices.";
        return false;
    }

    // the unit's four-float 1e-3 constant (xmm_3a83126f3a83126f3a83126f3a83126f)
    if (m_axisOfRotation.allEqual<3>(hkVector4f::getZero(), hkSimdFloat32::convert(_mm_set1_ps(1e-3f))))
    {
        errorString = "The axis of rotation cannot be zero.";
        return false;
    }

    if (character)
    {
        const hkbCharacterSetup* setup = character->m_setup.val();
        if (setup)
        {
            const hkaSkeleton* skeleton = setup->m_animationSkeleton.val();
            if (skeleton)
            {
                hkArray<short> output;
                if (!hkaSkeletonUtils::getBoneChain(*skeleton, startBoneIndex, endBoneIndex, output))
                {
                    errorString = "The start and end bone indices must form a valid bone chain.";
                    return false;
                }
            }
        }
    }

    return true;
}
