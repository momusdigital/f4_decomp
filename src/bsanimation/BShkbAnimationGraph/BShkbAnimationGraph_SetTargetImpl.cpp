#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "hkbGeneratorOutput.h"
#include <float.h>
#include "types/BSBoneLODSetting.h"

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

class NiNode;
class NiObjectNET : public NiRefObject {};

class NiAVObject : public NiObjectNET
{
public:
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();
};

class NiNode : public NiAVObject
{
public:
    char pad10[0x118];
    NiPointer<NiAVObject>* m_pkChildren;   // 0x128
    unsigned short m_usMaxSize;       // 0x130
    unsigned short m_usChildCount;    // 0x132
};

class NiControllerSequence
{
public:
    virtual void V00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void V03(); virtual void V04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void Deactivate(float afTime, bool abFlag);
};

class NiControllerManager : public NiRefObject
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);

    unsigned short m_usFlags;               // 0x10
    char pad12[0x4E];
    NiControllerSequence** m_ppSequences;   // 0x60
    char pad68[0x4];
    unsigned int m_uiSequenceCount;         // 0x6C
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1,
        kSkip = 2
    };

    template <class F>
    inline BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, F& arFunctor)
    {
        BSVisitControl eResult = kContinue;
        if (apObject)
        {
            eResult = arFunctor(apObject);
            if (eResult != kSkip)
            {
                NiNode* pNode = apObject->IsNode();
                if (pNode)
                {
                    unsigned int uiCount = pNode->m_usChildCount;
                    for (unsigned int i = 0; i < uiCount; ++i)
                    {
                        if (eResult == kStop)
                            break;
                        eResult = TraverseScenegraphAVObjects(pNode->m_pkChildren[i], arFunctor);
                    }
                }
            }
        }
        return eResult;
    }
}

class hkaSkeleton : public hkReferencedObject {};

class hkbFootIkDriverInfo : public hkReferencedObject
{
public:
    struct Leg
    {
        char pad00[0x3C];
        hkInt16 m_hipIndex;     // 0x3C
        hkInt16 pad3e;
        hkInt16 m_kneeIndex;    // 0x40
        hkInt16 pad42;
        hkInt16 m_ankleIndex;   // 0x44
        hkInt16 pad46[5];
    };

    hkArray<Leg> m_legs;        // 0x10
};

class hkbCharacterData : public hkReferencedObject
{
public:
    char pad10[0x88];
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;   // 0x98
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    char pad10[0x10];
    hkRefPtr<hkaSkeleton> m_animationSkeleton;   // 0x20
    char pad28[0x18];
    hkRefPtr<hkbCharacterData> m_data;           // 0x40
};

class hkbCharacter
{
public:
    char pad00[0x78];
    hkbCharacterSetup* m_setup;   // 0x78
    char pad80[0x58];
};

class hkbGeneratorPartitionInfo
{
public:
    void initWithAllPartitions(const hkaSkeleton& arSkeleton);
};

struct hkbGeneratorOutput::Tracks
{
    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
        hkInt16 pad;
    };

    int m_numBytes;
    int m_numTracks;
    int m_unused[2];
    TrackHeader m_trackHeaders[1];
};

__forceinline void ResetOutput(hkbGeneratorOutput& arOutput, const hkaSkeleton& arSkeleton) // Q14: forced inline to get the bytes
{
    for (int i = 0; i < arOutput.m_tracks->m_numTracks; ++i)
    {
        arOutput.m_tracks->m_trackHeaders[i].m_onFraction = 0.0f;
        arOutput.m_tracks->m_trackHeaders[i].m_flags &= ~3;
        if (arOutput.m_tracks->m_trackHeaders[i].m_flags & 0xC)
            arOutput.m_tracks->m_trackHeaders[i].m_numData = 0;
    }
    // Q14: four unused locals (debug-only values in the original); they leave no code but shift the compiler's
    // temporary numbering so the second inlined copy gets the game's [base + index] operand order.
    const int iCheckTracks0 = arOutput.m_tracks->m_numTracks; (void)iCheckTracks0;
    const int iCheckTracks1 = arOutput.m_tracks->m_numTracks; (void)iCheckTracks1;
    const int iCheckTracks2 = arOutput.m_tracks->m_numTracks; (void)iCheckTracks2;
    const int iCheckTracks3 = arOutput.m_tracks->m_numTracks; (void)iCheckTracks3;
    arOutput.m_tracks->m_trackHeaders[2].m_numData = 0;

    hkbGeneratorOutput::Tracks* pTracks = arOutput.m_tracks;
    hkQsTransformf* pPose = reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(pTracks) + pTracks->m_trackHeaders[2].m_dataOffset);
    int iNumWeights = (pTracks->m_numTracks > 2 && !(pTracks->m_trackHeaders[2].m_flags & 0x10)) ? pTracks->m_trackHeaders[2].m_numData + 1 : 0;
    hkbGeneratorPartitionInfo* pInfo = reinterpret_cast<hkbGeneratorPartitionInfo*>(
        reinterpret_cast<hkReal*>(pPose + pTracks->m_trackHeaders[2].m_numData) + ((iNumWeights + 3) & ~static_cast<size_t>(3))); // Q14: size_t cast gives 64-bit math
    pInfo->initWithAllPartitions(arSkeleton);
}

class BSFlattenedBoneRef;

namespace BShkbUtils
{
    class RemoveControllersFunctor
    {
    public:
        BSVisit::BSVisitControl operator()(NiAVObject* apObject);
    };

    void CreateBoneMapping(const BSFixedString& arName, const hkaSkeleton& arSkeleton, NiAVObject& arRoot,
        BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>& arMapping);
    void SetupBoneLODArray(const hkaSkeleton& arSkeleton, NiAVObject& arRoot, unsigned short ausMaxLOD,
        BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>& arLODArray);
}

namespace
{
    bool ReplaceRagdoll(hkbCharacter& arCharacter, NiAVObject& arRoot,
        const BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>& arMapping);
}

class BShkbAnimationGraph
{
public:
    virtual void V00(); virtual void HasRagdollImpl(); virtual void GetWroteTransformToCharacterImpl(); virtual void AddRagdollToPhysicsWorldImpl(); virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl(); virtual void ResetRagdollImpl(); virtual void InitRagdollImpl(); virtual void UpdateRagdollConstraintsImpl(); virtual void ChangeMotionOnAttachmentsImpl();
    virtual void RemoveAttachmentsFromWorldImpl(); virtual void RestoreOriginalMassInRagdollImpl(); virtual void SetRagdollTargetSyncImpl(); virtual void EaseInConstraintsImpl();
    virtual void SetConstraintsEnabledForUnlockedBonesImpl(bool abFlag);

    char pad008[0x1C0];
    hkbCharacter CharacterInstance;                                        // 0x1C8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;      // 0x2A0
    char pad2b8[0x18];
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;            // 0x2D0
    char pad2e8[0x68];
    float fInterpolationTimeOffsetA[2];                                   // 0x350
    char pad358[0x8];
    BSFixedString ProjectName;                                             // 0x360
    char pad368[0x20];
    NiPointer<NiAVObject> spSkeletonRoot;                                  // 0x388
    hkbGeneratorOutput* pOutput;                                           // 0x390
    hkbGeneratorOutput* pLastOutput;                                       // 0x398
    char pad3a0[0x27];
    bool bUseBoneLOD;                                                      // 0x3C7

private:
    void SetTargetImpl(NiAVObject& arRoot, bool abMapBonesC);
    void GenerateNonTransControllers();
    void SetupGeneratorOutputs();
    void SyncFromTargetImpl();
};

// src: PC_PDB_2019 0x141621bb0
void BShkbAnimationGraph::SetTargetImpl(NiAVObject& arRoot, bool abMapBonesC)
{
    bool bRootChanged = spSkeletonRoot != &arRoot;
    spSkeletonRoot = &arRoot;

    BoneLODA.clear();
    for (int i = 0; i < 2; ++i)
        fInterpolationTimeOffsetA[i] = -FLT_MAX; // Q14: 2-element loop gives the single 8-byte store

    BShkbUtils::RemoveControllersFunctor rtFunctor;
    BSVisit::TraverseScenegraphAVObjects(&arRoot, rtFunctor);

    if (bRootChanged)
    {
        NiControllerManager* pManager = NiControllerManager::GetNiControllerManager(spSkeletonRoot);
        if (pManager)
        {
            pManager->m_usFlags &= ~8;
            for (unsigned int i = 0; i < pManager->m_uiSequenceCount; ++i)
                pManager->m_ppSequences[i]->Deactivate(0.0f, false);
        }
    }

    hkaSkeleton* pSkeleton = (CharacterInstance.m_setup ? CharacterInstance.m_setup->m_animationSkeleton : hkRefPtr<hkaSkeleton>()).val();
    if (pSkeleton)
    {
        if (abMapBonesC)
            BShkbUtils::CreateBoneMapping(ProjectName, *pSkeleton, arRoot, BoneMappingA);

        if (bUseBoneLOD)
        {
            unsigned short usMaxLOD = 0;
            hkbFootIkDriverInfo* pInfo =
                (CharacterInstance.m_setup && CharacterInstance.m_setup->m_animationSkeleton && CharacterInstance.m_setup->m_data
                    ? CharacterInstance.m_setup->m_data->m_footIkDriverInfo
                    : hkRefPtr<hkbFootIkDriverInfo>()).val();
            for (int i = 0; pInfo && i < pInfo->m_legs.getSize(); ++i) // Q14: pInfo tested in the loop condition
            {
                usMaxLOD = hkMath::max2<unsigned short>(usMaxLOD, hkMath::max2( // Q14: max2 argument order sets load order
                    hkMath::max2(pInfo->m_legs[i].m_ankleIndex, pInfo->m_legs[i].m_kneeIndex), pInfo->m_legs[i].m_hipIndex));
            }
            BShkbUtils::SetupBoneLODArray(*pSkeleton, arRoot, usMaxLOD, BoneLODA);
        }

        GenerateNonTransControllers();
        if (!ReplaceRagdoll(CharacterInstance, arRoot, BoneMappingA)) // Q14: branch order
        {
            SetupGeneratorOutputs();
        }
        else
        {
            SetConstraintsEnabledForUnlockedBonesImpl(true);
            if (pOutput)
                ResetOutput(*pOutput, *CharacterInstance.m_setup->m_animationSkeleton);
            if (pLastOutput)
                ResetOutput(*pLastOutput, *CharacterInstance.m_setup->m_animationSkeleton);
        }
        SyncFromTargetImpl();
    }
}
