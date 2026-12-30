#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "types/BSFlattenedBoneRef.h"

// src: PC_PDB_2019 0x1416286a0

class hkbFootIkDriver;


// src: PDB 1.10.155
class hkbRagdollInterface
{
public:
    struct VTable
    {
        void* m_destructor;                   // 0x0
        void* m_firstVirtualTableFunction;    // 0x8
        void* m_getClassType;                 // 0x10
        void* m_deleteThisReferencedObject;   // 0x18
        bool (*isInWorld)(hkbRagdollInterface* arThis);   // 0x20
    };

    VTable* m_vtable;   // 0x0
};

// Layout of hkbGeneratorOutput::Tracks, which the shared header only forward-declares.
// src: PDB 1.10.155
struct GeneratorTracks
{
    struct MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        char m_unused[8];
    };

    struct Header
    {
        __int16 m_capacity;
        __int16 m_numData;
        __int16 m_dataOffset;
        __int16 m_elementSizeBytes;
        float m_onFraction;
        signed char m_flags;
        signed char m_type;
    };

    MasterHeader m_masterHeader;   // 0x0
    Header m_trackHeaders[1];      // 0x10
};

// src: PDB 1.10.155
class hkaSkeleton
{
public:
    char m_base[0x38];
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;   // 0x38
};

// src: PDB 1.10.155
class hkbCharacterSetup
{
public:
    char m_base[0x20];
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;   // 0x20
};

// src: PDB 1.10.155
class hkbCharacter
{
public:
    char m_base[0x48];
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    char m_mid[0x28];
    hkRefPtr<hkbCharacterSetup> m_setup;                // 0x78
};

// src: PDB 1.10.155
void NI2HKNS(hkQsTransformf* arDst, const NiTransform* arSrc);   // NI2HKNS
hkbRagdollInterface* BSRagdollUtils_GetNPRagdollInterface(hkbRagdollInterface* arRagdoll);    // BSRagdollUtils::GetNPRagdollInterface
const NiTransform* BSFlattenedBoneRef_GetWorldTransform(const BSFlattenedBoneRef* arThis);    // BSFlattenedBoneRef::GetWorldTransform
float hkbFootIkDriver_getTimestep(hkbFootIkDriver* arDriver);                        // hkbFootIkDriver::getTimestep
void hkbFootIkDriver_doFootIk(hkbFootIkDriver* arDriver, const hkbContext* arContext, float timestep,
                   float baseTimestep, hkbGeneratorOutput* arOutput);    // hkbFootIkDriver::doFootIk

// src: PDB 1.10.155
extern float fBaseTimeStep;   // const float fBaseTimeStep

// src: PC_PDB_2019 0x1416286a0
void DoFootIK(hkbFootIkDriver* arDriver, const hkbContext* arContext, hkbGeneratorOutput* arOutput,
                   const BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>* arBoneMappingA,
                   const NiAVObject* arSkeletonRoot)
{
    if (arContext->m_character->m_ragdollInterface == NULL
        || (BSRagdollUtils_GetNPRagdollInterface(arContext->m_character->m_ragdollInterface) != NULL
            && !arContext->m_character->m_ragdollInterface->m_vtable->isInWorld(arContext->m_character->m_ragdollInterface)))
    {
        bool updated = false;
        hkQsTransformf generatorOutTransf;
        hkQsTransformf worldFromRoot;
        hkQsTransformf modelFromRoot;

        if (arBoneMappingA->size != 0
            && reinterpret_cast<BSFlattenedBoneRef*>(arBoneMappingA->data)->spBaseObj != NULL)
        {
            // The generated transform of track 0 lives behind the track headers.
            generatorOutTransf = *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(arOutput->m_tracks)
                + reinterpret_cast<GeneratorTracks*>(arOutput->m_tracks)->m_trackHeaders[0].m_dataOffset);
            NI2HKNS(&worldFromRoot,
                          BSFlattenedBoneRef_GetWorldTransform(reinterpret_cast<BSFlattenedBoneRef*>(arBoneMappingA->data)));
            modelFromRoot = *arContext->m_character->m_setup->m_animationSkeleton->m_referencePose.begin();
            hkQsTransformf worldFromModel;
            worldFromModel.setMulMulInverse(worldFromRoot, modelFromRoot);
            hkQsTransformf* pTrackTransform = reinterpret_cast<hkQsTransformf*>(
                reinterpret_cast<char*>(arOutput->m_tracks)
                + reinterpret_cast<GeneratorTracks*>(arOutput->m_tracks)->m_trackHeaders[0].m_dataOffset);
            pTrackTransform->m_translation = worldFromModel.m_translation;
            pTrackTransform->m_rotation = worldFromModel.m_rotation;
            pTrackTransform->m_scale = worldFromModel.m_scale;
            updated = true;
        }
        else
        {
            generatorOutTransf.m_scale = worldFromRoot.m_scale;
            generatorOutTransf.m_rotation = worldFromRoot.m_rotation;
            generatorOutTransf.m_translation = worldFromRoot.m_translation;
        }

        hkbFootIkDriver_doFootIk(arDriver, arContext, hkbFootIkDriver_getTimestep(arDriver), fBaseTimeStep, arOutput);

        if (updated)
            *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(arOutput->m_tracks)
                + reinterpret_cast<GeneratorTracks*>(arOutput->m_tracks)->m_trackHeaders[0].m_dataOffset) = generatorOutTransf;
    }
}
