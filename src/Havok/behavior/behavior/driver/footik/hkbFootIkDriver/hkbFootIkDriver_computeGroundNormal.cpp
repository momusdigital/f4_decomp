#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "f4_common.h"
#include "hkbContext.h"
#include "types/hkaMirroredSkeleton.h"

class hkaFootPlacementIkSolver;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbCharacterControllerDriver;
class hkbCharacterControllerInstance;
class hkbCharacterData;
class hkbDockingDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbRagdollDriver;
class hkbWorld;
class hkbVariableValueSet;
class hkbSymbolIdMap;
struct hkbVariableInfo;

// src: PDB 1.10.155
class hkbFootIkDriverInfo : public hkReferencedObject
{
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
    float m_sidewaysSampleWidth;
    hkBool m_lockFeetWhenPlanted;
    hkBool m_useCharacterUpVector;
    hkBool m_isQuadrupedNarrow;
};

// src: reasoned character controller setup layout
struct hkbCharacterControllerSetup
{
    hkVector4f m_capsuleStart;
    hkVector4f m_capsuleEnd;
    float m_capsuleRadius;
    unsigned int m_collisionFilterInfo;
    hkbCharacterControllerInstance* m_controller;
};

// src: PDB 1.10.155 and reasoned member layout
class hkbCharacterData : public hkReferencedObject
{
public:
    hkbCharacterControllerSetup m_characterControllerSetup;
    hkVector4f m_modelUpMS;
    hkVector4f m_modelForwardMS;
    hkVector4f m_modelRightMS;
    hkArray<hkbVariableInfo, hkContainerHeapAllocator> m_characterPropertyInfos;
    hkArray<hkInt16, hkContainerHeapAllocator> m_numBonesPerLod;
    hkbVariableValueSet* m_characterPropertyValues;
    hkbFootIkDriverInfo* m_footIkDriverInfo;
};

// src: PDB 1.10.155 and reasoned member layout
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkaSkeletonMapper*, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    const hkaSkeleton* m_skeleton;
    hkaMirroredSkeleton* m_mirroredSkeleton;
    hkbAnimationBindingSet* m_animationBindingSet;
    hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbCharacterData> m_data;
};

// src: PDB 1.10.155 and reasoned member layout
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkStringPtr m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkbCharacterControllerDriver* m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkbHandIkDriver* m_handIkDriver;
    hkbDockingDriver* m_dockingDriver;
    hkbWorld* m_world;
    hkbEventQueue* m_eventQueue;
    hkbBehaviorGraph* m_behaviorGraph;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkRefPtr<hkbCharacterSetup> m_setup;
};

// src: PC_PDB_2019 0x1417272e0
class hkbFootIkDriver : public hkReferencedObject
{
    // src: PDB 1.10.155
    class InternalLegData
    {
    public:
        hkVector4f m_groundPosition;
        hkVector4f m_groundNormal;
        hkaFootPlacementIkSolver* m_footIkSolver;
        float m_verticalError;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
    };

    hkArray<InternalLegData, hkContainerHeapAllocator> m_internalLegData;

    void computeGroundNormal(const hkbContext& context, const hkQsTransformf& worldFromModel,
                             const hkVector4f& raycastUp, hkVector4f& groundNormal);

    // src: PC_PDB_2019 0x1417274e0
    void computeGroundNormalForNarrowQuadrupeds(hkVector4f* groundPositions, int numLegs,
                                               const hkbContext& context, const hkQsTransformf& worldFromModel,
                                               const hkVector4f& raycastUp, hkVector4f& groundNormal);

    // src: PC_PDB_2019 0x141727d00
    void adjustGroundNormalUsingAlignFractions(const hkbContext& context, const hkQsTransformf& worldFromModel,
                                               hkVector4f& groundNormal);

    // src: PC_PDB_2019 0x141728380
    bool computePlaneNormal(const hkVector4f* const groundPositions, int numLegs, const hkVector4f& raycastUp,
                            hkVector4f& groundNormal);
};

// src: PC_PDB_2019 0x1417272e0
void hkbFootIkDriver::computeGroundNormal(const hkbContext& context, const hkQsTransformf& worldFromModel,
                                          const hkVector4f& raycastUp, hkVector4f& groundNormal)
{
    const int numLegs = m_internalLegData.getSize();
    const hkbFootIkDriverInfo* driverInfo = context.m_character->m_setup->m_data->m_footIkDriverInfo;

    if (numLegs == 2)
    {
        groundNormal.setAdd(m_internalLegData[1].m_groundNormal, m_internalLegData[0].m_groundNormal);
        groundNormal.normalize<3>();
        adjustGroundNormalUsingAlignFractions(context, worldFromModel, groundNormal);
    }
    else
    {
        hkVector4f* groundPositions = hkAllocateStack<hkVector4f>(numLegs);
        for (int legIndex = 0; legIndex < numLegs; ++legIndex)
        {
            groundPositions[legIndex] = m_internalLegData[legIndex].m_groundPosition;
        }

        if (driverInfo->m_isQuadrupedNarrow)
        {
            computeGroundNormalForNarrowQuadrupeds(groundPositions, numLegs, context, worldFromModel, raycastUp,
                                                   groundNormal);
            // Q14: Release the scratch positions before returning from the narrow quadruped path.
            hkDeallocateStack(groundPositions, numLegs);
            return;
        }

        if (!computePlaneNormal(groundPositions, numLegs, raycastUp, groundNormal))
        {
            groundNormal.setRotatedDir(worldFromModel.getRotation(),
                                       context.m_character->m_setup->m_data->m_modelUpMS);
        }
        else
        {
            adjustGroundNormalUsingAlignFractions(context, worldFromModel, groundNormal);
        }

        hkDeallocateStack(groundPositions, numLegs);
    }
}
