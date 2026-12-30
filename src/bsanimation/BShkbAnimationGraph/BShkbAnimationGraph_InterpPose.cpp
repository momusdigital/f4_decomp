// src: PC_PDB_2019 0x14161d9a0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"

#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <float.h>
#include "NiAVObject.h"
#include "types/ScrapHeap.h"
#include "types/BSFlattenedBoneRef.h"
#include "shared/NiQuaternion.h"


class hknpBSWorld
{
  public:
    void hknpBSWorld_markForWrite(); // hknpBSWorld::markForWrite
    void markForRead(); // hknpBSWorld::markForRead
    void unmarkForRead(); // hknpBSWorld::unmarkForRead
    void unmarkForWrite(); // hknpBSWorld::unmarkForWrite
};

class bhkWorld : public NiRefObject
{
  public:
    class hkTaskQueue *spTaskQueue;
    BSTArray<class bhkIWorldStepListener *, BSTArrayHeapAllocator> StepListenerA;
    class hkbPhysicsInterface *spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock, CharRigidBodyManagerLock, StepListenerALock;
    hkVector4f Origin;
    hknpBSWorld *spWorldNP;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Stand-in for the scoped physics-world access lock used around the foot IK update.
class bhkWorldLock
{
  public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(bhkWorld *apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->spWorldNP;
                if (pWorld)
                    Lock();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld *pWorld;
    LockType eType;
};

// The track accessors use byte offsets relative to the master header.
class hkbGeneratorOutput
{
  public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    enum TrackFlags
    {
        TRACK_FLAG_SPARSE = 0x10
    };

    struct TrackHeader
    {
        short m_capacity;         // 0x0
        short m_numData;          // 0x2
        short m_dataOffset;       // 0x4
        short m_elementSizeBytes; // 0x6
        float m_onFraction;       // 0x8
        int8_t m_flags;           // 0xc
        int8_t m_type;            // 0xd
    };

    struct TrackMasterHeader
    {
        int m_numBytes;     // 0x0
        int m_numTracks;    // 0x4
        int8_t m_unused[8]; // 0x8
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader; // 0x0
        TrackHeader m_trackHeaders[1];    // 0x10
    };

    hkbGeneratorOutput(Tracks *apTracks) : m_tracks(apTracks), m_deleteTracks(false) {}
    ~hkbGeneratorOutput()
    {
        if (m_deleteTracks)
            hkDeallocate<char>(reinterpret_cast<char *>(m_tracks));
    }

    bool isValid(StandardTracks aTrack) const
    {
        if (m_tracks->m_masterHeader.m_numTracks <= aTrack)
            return false;
        if (m_tracks->m_trackHeaders[aTrack].m_flags & TRACK_FLAG_SPARSE)
            return false;
        return true;
    }
    bool HasTracks() const
    {
        if (m_tracks->m_masterHeader.m_numTracks <= TRACK_POSE)
            return false;
        if (m_tracks->m_trackHeaders[TRACK_POSE].m_flags & TRACK_FLAG_SPARSE)
            return false;
        return 0.0f < m_tracks->m_trackHeaders[TRACK_POSE].m_onFraction;
    }
    int NumBones() const { return isValid(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData : 0; }

    const float *getTrackData(StandardTracks aTrack) const
    {
        return hkAddByteOffset(reinterpret_cast<const float *>(m_tracks),
                               m_tracks->m_trackHeaders[aTrack].m_dataOffset);
    }

    float *accessTrackData(StandardTracks aTrack)
    {
        return hkAddByteOffset(reinterpret_cast<float *>(m_tracks), m_tracks->m_trackHeaders[aTrack].m_dataOffset);
    }

    const hkQsTransformf &GetWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf *>(getTrackData(TRACK_WORLD_FROM_MODEL));
    }

    hkQsTransformf &AccessWorldFromModel()
    {
        return *reinterpret_cast<hkQsTransformf *>(accessTrackData(TRACK_WORLD_FROM_MODEL));
    }

    hkQsTransformf *AccessPoseLocal() { return reinterpret_cast<hkQsTransformf *>(accessTrackData(TRACK_POSE)); }
    Tracks *m_tracks;    // 0x0
    bool m_deleteTracks; // 0x8
};

class hkbFootIkDriver
{
  public:
    void reset();
};

class hkbHandIkDriver
{
  public:
    void reset();
    void doHandIk(const class hkbContext &, hkbGeneratorOutput &,
                  const hkPointerMap<class hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> &, float,
                  bool);
};

class hkbGeneratorOutputUtils
{
  public:
    static void copyTrackData(const hkbGeneratorOutput &, hkbGeneratorOutput &, bool);
};

class hkaSkeleton;

class hkbCharacterData : public hkReferencedObject
{
  public:
    struct ControllerSetup
    {
        struct RigidBodySetup
        {
            unsigned int m_collisionFilterInfo;
            signed char m_type;
            struct ShapeSetup
            {
                float m_capsuleHeight, m_capsuleRadius;
                const char *m_fileName;
                signed char m_type;
            } m_shapeSetup;
        } m_rigidBodySetup;
        hkReferencedObject *m_controllerCinfo;
    } m_characterControllerSetup;
    __declspec(align(16)) hkVector4f m_modelUpMS, m_modelForwardMS, m_modelRightMS;
    hkArray<struct hkbVariableInfo> m_characterPropertyInfos;
    hkArray<int> m_numBonesPerLod;
    class hkbVariableValueSet *m_characterPropertyValues;
    class hkbFootIkDriverInfo *m_footIkDriverInfo;
    class hkbHandIkDriverInfo *m_handIkDriverInfo;
};

class hkbCharacterSetup : public hkReferencedObject
{
  public:
    hkArray<class hkaSkeletonMapper *> m_retargetingSkeletonMappers;
    hkRefPtr<hkaSkeleton> m_animationSkeleton;
    hkaSkeletonMapper *m_ragdollToAnimationSkeletonMapper;
    hkaSkeletonMapper *m_animationToRagdollSkeletonMapper;
    class hkbAnimationBindingSet *m_animationBindingSet;
    hkbCharacterData *m_data;
};

class hkbCharacter : public hkReferencedObject
{
  public:
    hkArray<hkbCharacter *> m_nearbyCharacters;
    hkUint64 m_userData;
    short m_currentLod, m_numTracksInLod;
    hkbGeneratorOutput *m_generatorOutput;
    const char *m_name;
    class hkbRagdollDriver *m_ragdollDriver;
    class hkbRagdollInterface *m_ragdollInterface;
    class hkbCharacterControllerDriver *m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    class hkbDockingDriver *m_dockingDriver;
    hkReferencedObject *m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    class hkbBehaviorGraph *m_behaviorGraph;
    class hkbProjectData *m_projectData;
    class hkbAnimationBindingSet *m_animationBindingSet;
    class hkbSpatialQueryInterface *m_spatialQueryInterface;
    class hkbWorld *m_world;
    hkArray<class hkaBoneAttachment *> m_boneAttachments;
    class hkbEventQueue *m_eventQueue;
    void *m_characterLuaState;
    class hkbProjectAssetManager *m_assetManager;
    int m_capabilities, m_effectiveCapabilities;

    hkbGeneratorOutput *getGeneratorOutput() const { return m_generatorOutput; }
    hkbFootIkDriver *getFootIkDriver() const { return m_footIkDriver.val(); }
    hkbHandIkDriver *getHandIkDriver() const { return m_handIkDriver.val(); }
    hkbCharacterSetup *accessSetup() const { return m_setup.val(); }
};

class hkbBehaviorGraph;

class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbEventQueue;
class hkbGeneratorOutputListener;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbSharedEventQueue;
struct hkbSyncVariableSetup;

class hkbContext
{
  public:
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *);
    ~hkbContext();

    hkbCharacter *m_character;                                                                                // 0x0
    hkbBehaviorGraph *m_rootBehavior;                                                                         // 0x8
    hkbBehaviorGraph *m_behavior;                                                                             // 0x10
    const hkPointerMap<const hkbNode *, int, hkContainerHeapAllocator> *m_nodeToIndexMap;                     // 0x18
    hkbEventQueue *m_eventQueue;                                                                              // 0x20
    hkbSharedEventQueue *m_sharedEventQueue;                                                                  // 0x28
    hkbGeneratorOutputListener *m_generatorOutputListener;                                                    // 0x30
    hkbSyncVariableSetup *m_syncVariableSetup;                                                                // 0x38
    hkBool m_eventTriggeredTransition;                                                                        // 0x40
    hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> *m_nodeIdToInternalState; // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;                                                         // 0x50
    hkbAttachmentManager *m_attachmentManager;                                                                // 0x58
};

namespace
{
void CopyCharacterPoseToGenerator(hkbGeneratorOutput &aOutput, hkbCharacter &aCharacter);
void SetNumData(hkbGeneratorOutput &aOutput, unsigned int aiNumData, const hkaSkeleton &aSkeleton);
void DoFootIK(hkbFootIkDriver &aDriver, const hkbContext &aContext, hkbGeneratorOutput &aOutput,
              const BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> &aBoneMapping, const NiAVObject &aSkeletonRoot);

// Q14: Cache the buffer across pose updates, but check ownership at scope exit.
struct ScopedTracks
{
    hkbGeneratorOutput::Tracks *buffer;
    const uint8_t &borrowed;
    ~ScopedTracks()
    {
        if (!borrowed)
            MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(buffer);
    }
};
class BShkbAutoScrapTracks
{
  public:
    BShkbAutoScrapTracks(const hkbCharacter &aCharacter, const hkbBehaviorGraph &aBehaviorGraph, void *apData);
    hkbGeneratorOutput::Tracks *pTracks;
    uint8_t bBorrowed;
};

}

extern bool bFootIKS_uValue_str;
extern bool bHandIKS_uValue_str;

#include "NiTransform.h"
#include "BSTEventSource.h"
#include "BSIntrusiveRefCounted.h"
#include <DirectXMath.h>


class BSTransformDeltaEvent
{
  public:
    NiTransform nimTransformC;
    hkQsTransformf StartTransformC;
    hkQsTransformf EndTransformC;
};

void BSTEventSource_BSTransformDeltaEvent_Notify(BSTEventSource<BSTransformDeltaEvent> *, const BSTransformDeltaEvent &);

#define VSLOT(n) virtual void VirtualSlot##n();

class BShkbAnimationGraph
{
  public:
    struct DeferredMove
    {
        hkQsTransformf WorldFromModel; // 0x0
    };

    VSLOT(00)
    VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09) VSLOT(10) VSLOT(11)
        VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17)
            VSLOT(18) virtual bool IsPhysicsDrivenImpl() const; // slot 19 (+0x98)

  private:
    void InterpPose(unsigned short auiNumBones, DeferredMove *apDeferredMove);
    unsigned short BlendPoses(float afWeight, hkbGeneratorOutput &aOutput, unsigned short auiNumBones) const;
    void MoveCharacter(const hkQsTransformf &aTransform);

  public:
    unsigned int uiRefCount;
    BSTEventSource<class BSActiveGraphIfInactiveEvent> activeEvents;
    BSTEventSource<class BSAnimationGraphEvent> animationEvents;
    BSTEventSource<class BSMovementDataChangedEvent> movementEvents;
    BSTEventSource<class BSSubGraphActivationUpdate> activationEvents;
    BSTEventSource<BSTransformDeltaEvent> transformEvents;
    hkbCharacter CharacterInstance;                                   // 0x1c8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA; // 0x2a0
    BSTArray<class BShkNonTransformController *, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<struct BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    BSTArray<class hkbEventPayload *, BSTSmallArrayHeapAllocator<8>> LoadedEventPayloadA;
    BSTArray<struct QueuedState, BSTSmallArrayHeapAllocator<24>> iStateQueueA;
    BSTArray<struct PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24>> SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2]; // 0x350
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void *ProjectHandle;
    void *pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph; // 0x378
    uint64_t uiHolderID;
    NiPointer<NiAVObject> spSkeletonRoot; // 0x388
    hkbGeneratorOutput *pOutput;          // 0x390
    hkbGeneratorOutput *pLastOutput;      // 0x398
    class BShkbAnimationGraphSwapData *pSwapData;
    float fTimestep;             // 0x3a8
    float fCurrentOutputWeight;  // 0x3ac
    float fPreviousOutputWeight; // 0x3b0
    bhkWorld *pPhysicsWorld;     // 0x3b8
    unsigned short usNumBones;   // 0x3c0
    bool bDirtyNonTransTargets;
    bool bIsInLoad;
    bool bIsInActivate;
    bool bUpdate;
    bool bGenerate;
    bool bUseBoneLOD;
    bool bControlsGamebryoAnimation;
    bool bFootIKEnabled; // 0x3c9
};

static_assert(sizeof(hkbCharacter) == 0xd8 && sizeof(BShkbAnimationGraph) == 0x3d0, "Graph layout");
static_assert(sizeof(hkbContext) == 0x60 && sizeof(BSTransformDeltaEvent) == 0xa0, "Animation data layout");
// src: PC_PDB_2019 0x14161cd70
// @f4-second-body 0x14161cd70
void BShkbAnimationGraph::MoveCharacter(const hkQsTransformf &arWorldFromModel)
{
    hkQsTransformf prevHkTransf = CharacterInstance.getGeneratorOutput()->GetWorldFromModel();
    CharacterInstance.getGeneratorOutput()->AccessWorldFromModel() = arWorldFromModel;
    if (bIsInLoad)
        return;

    hkQsTransformf deltaTransf;
    if (prevHkTransf.isOk(1e-3f) && CharacterInstance.getGeneratorOutput()->GetWorldFromModel().isOk(1e-3f))
        deltaTransf.setMulInverseMul(prevHkTransf, CharacterInstance.getGeneratorOutput()->GetWorldFromModel());
    else
    {
        CharacterInstance.getGeneratorOutput()->AccessWorldFromModel() = prevHkTransf;
        deltaTransf.setIdentity();
    }

    __declspec(align(16)) NiTransform deltaNiTransform;
    deltaNiTransform.m_fScale = 1.0f;
    // Q14: Read the quaternion components in vector order before normalizing.
    const hkVector4f &q = deltaTransf.m_rotation.m_vec;
    float x = q(0), y = q(1), z = q(2), w = q(3);
    float inv = 1.0f / sqrtf(w * w + x * x + y * y + z * z);
    NiQuaternion rotation = {w * inv, x * inv, y * inv, z * inv};
    rotation.ToRotation(deltaNiTransform.m_Rotate);
    BSTransformDeltaEvent aEvent;
    aEvent.nimTransformC.m_fScale = 1.0f;
    aEvent.nimTransformC.m_Rotate = deltaNiTransform.m_Rotate;

    const __m128 position = _mm_and_ps(deltaTransf.m_translation.m_quad, _mm_castsi128_ps(DirectX::g_XMMask3));
    const __m128 scale = _mm_and_ps(_mm_shuffle_ps(deltaTransf.m_scale.m_quad, deltaTransf.m_scale.m_quad, 0),
                                    _mm_castsi128_ps(DirectX::g_XMMaskW));
    const __m128 result = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(position)));
    _mm_store_ps(&aEvent.nimTransformC.m_Translate.x, result);
    aEvent.StartTransformC = prevHkTransf;
    aEvent.EndTransformC = arWorldFromModel;
    BSTEventSource_BSTransformDeltaEvent_Notify(&transformEvents, aEvent);
}

// src: PC_PDB_2019 0x14161d9a0
void BShkbAnimationGraph::InterpPose(unsigned short auiNumBones, DeferredMove *apDeferredMove)
{
    hkQsTransformf interpTransf;
    bool bIsPhysicsDriven = IsPhysicsDrivenImpl(); // Q14: whether the graph is physics driven
    interpTransf.setIdentity();
    bool bInterpTransfUpdated = false; // Q14: whether the blended pose already supplied the root transform
    unsigned int iCurrent = fInterpolationTimeOffsetA[0] < fInterpolationTimeOffsetA[1];
    unsigned int iOther = iCurrent ^ 1;
    float fCurrentWeight =
        fInterpolationTimeOffsetA[iCurrent] / (fInterpolationTimeOffsetA[iCurrent] - fInterpolationTimeOffsetA[iOther]);

    if (auiNumBones != 0)
    {
        hkbContext footIKContext(&CharacterInstance, pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0, 0);
        if (pOutput->HasTracks() && pLastOutput->HasTracks() && fInterpolationTimeOffsetA[iCurrent] >= 0.0f &&
            fInterpolationTimeOffsetA[iOther] < 0.0f)
        {
            if (CharacterInstance.getGeneratorOutput()->NumBones() > 0)
            {
                if (pLastOutput->NumBones() == 0)
                    CopyCharacterPoseToGenerator(*pLastOutput, CharacterInstance);
                if (pOutput->NumBones() == 0)
                    CopyCharacterPoseToGenerator(*pOutput, CharacterInstance);
            }

            fPreviousOutputWeight = fCurrentOutputWeight;
            fCurrentOutputWeight = 1.0f - fCurrentWeight;
            if (!bIsPhysicsDriven)
            {
                BShkbAutoScrapTracks tracks(CharacterInstance, *sphkbBehaviorGraph, 0);
                hkbGeneratorOutput::Tracks *const buffer = tracks.pTracks;
                ScopedTracks owned = {buffer, tracks.bBorrowed};
                hkbGeneratorOutput temp(buffer);
                usNumBones = BlendPoses(fCurrentOutputWeight, temp, auiNumBones);
                bInterpTransfUpdated = true;
                interpTransf = temp.GetWorldFromModel();
                if (CharacterInstance.accessSetup()->m_data &&
                    CharacterInstance.accessSetup()->m_data->m_footIkDriverInfo && CharacterInstance.getFootIkDriver())
                {
                    temp.AccessWorldFromModel() = CharacterInstance.getGeneratorOutput()->GetWorldFromModel();
                    bhkWorldLock lock(pPhysicsWorld, bhkWorldLock::kRead);
                    if (usNumBones > 0 && bFootIKEnabled && bFootIKS_uValue_str && spSkeletonRoot)
                        DoFootIK(*CharacterInstance.getFootIkDriver(), footIKContext, temp, BoneMappingA,
                                 *spSkeletonRoot);
                    else
                        CharacterInstance.getFootIkDriver()->reset();
                }
                if (bHandIKS_uValue_str)
                {
                    if (CharacterInstance.accessSetup()->m_data &&
                        CharacterInstance.accessSetup()->m_data->m_handIkDriverInfo &&
                        CharacterInstance.getHandIkDriver())
                    {
                        hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> characterOutputs;
                        characterOutputs.insert(&CharacterInstance, &temp);
                        CharacterInstance.getHandIkDriver()->doHandIk(footIKContext, temp, characterOutputs, fTimestep,
                                                                      false);
                    }
                }
                hkString::memCpy(CharacterInstance.getGeneratorOutput()->AccessPoseLocal(), temp.AccessPoseLocal(),
                                 usNumBones * 48);
            }
        }
        else
        {
            fCurrentOutputWeight = 1.0f;
            fPreviousOutputWeight = 0.0f;
            bool bIkUpdated = false; // Q14: whether an IK update refreshed the blended pose
            if (spSkeletonRoot && CharacterInstance.accessSetup()->m_data &&
                CharacterInstance.accessSetup()->m_animationSkeleton)
            {
                BShkbAutoScrapTracks tracks(CharacterInstance, *sphkbBehaviorGraph, 0);
                hkbGeneratorOutput::Tracks *const buffer = tracks.pTracks;
                ScopedTracks owned = {buffer, tracks.bBorrowed};
                hkbGeneratorOutput temp(buffer);
                SetNumData(temp, pOutput->NumBones(), *CharacterInstance.accessSetup()->m_animationSkeleton.val());
                hkbGeneratorOutputUtils::copyTrackData(*pOutput, temp, pOutput->NumBones() != 0);
                if (CharacterInstance.accessSetup()->m_data->m_footIkDriverInfo &&
                    CharacterInstance.getFootIkDriver() && bFootIKEnabled && bFootIKS_uValue_str)
                {
                    DoFootIK(*CharacterInstance.getFootIkDriver(), footIKContext, temp, BoneMappingA, *spSkeletonRoot);
                    bIkUpdated = true;
                }
                else if (CharacterInstance.getFootIkDriver())
                    CharacterInstance.getFootIkDriver()->reset();
                if (bHandIKS_uValue_str && CharacterInstance.accessSetup()->m_data->m_handIkDriverInfo &&
                    CharacterInstance.getHandIkDriver())
                {
                    hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> characterOutputs;
                    characterOutputs.insert(&CharacterInstance, &temp);
                    CharacterInstance.getHandIkDriver()->doHandIk(footIKContext, temp, characterOutputs, fTimestep,
                                                                  false);
                    bIkUpdated = true;
                }
                if (bIkUpdated)
                    hkString::memCpy(CharacterInstance.getGeneratorOutput()->AccessPoseLocal(), temp.AccessPoseLocal(),
                                     static_cast<unsigned short>(temp.NumBones()) *
                                         48); // Q14: bone count narrowed as a bone index
            }
            if (!bIsPhysicsDriven && !bIkUpdated)
                hkString::memCpy(CharacterInstance.getGeneratorOutput()->AccessPoseLocal(), pOutput->AccessPoseLocal(),
                                 static_cast<unsigned short>(pOutput->NumBones()) *
                                     48); // Q14: bone count narrowed as a bone index
        }
    }
    else
    {
        if (CharacterInstance.getFootIkDriver())
            CharacterInstance.getFootIkDriver()->reset();
        if (CharacterInstance.getHandIkDriver())
            CharacterInstance.getHandIkDriver()->reset();
    }

    if (!bIsPhysicsDriven)
    {
        if (!bInterpTransfUpdated)
        {
            if (fInterpolationTimeOffsetA[iCurrent] == -FLT_MAX || fInterpolationTimeOffsetA[iOther] == -FLT_MAX ||
                fInterpolationTimeOffsetA[iCurrent] < 0.0f || fInterpolationTimeOffsetA[iOther] >= 0.0f)
                interpTransf = pOutput->GetWorldFromModel();
            else
            {
                interpTransf.setZero();
                // Q14: Bind the current transform before accumulating the weighted poses.
                const hkQsTransformf &current = pOutput->GetWorldFromModel();
                interpTransf.blendAddMul(current, 1.0f - fCurrentWeight);
                interpTransf.blendAddMul(pLastOutput->GetWorldFromModel(), fCurrentWeight);
                const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
                const hkSimdFloat32 quatNorm = interpTransf.m_rotation.m_vec.lengthSquared<4>();
                hkQuaternionf normRotation = interpTransf.m_rotation;
                normRotation.normalize();
                interpTransf.m_rotation.m_vec.setSelect(quatNorm.less(eps), hkVector4f::getConstant<HK_QUADREAL_0001>(),
                                                        normRotation.m_vec);

                // Q14: Keep the unit scale by reference and combine the two masked terms separately.
                const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
                const hkVector4fComparison smallScale = interpTransf.m_scale.lengthSquared<3>().less(eps);
                __m128 ones = _mm_and_ps(smallScale.m_mask, one.m_quad);
                __m128 scaled = _mm_andnot_ps(smallScale.m_mask, interpTransf.m_scale.m_quad);
                interpTransf.m_scale.m_quad = _mm_or_ps(scaled, ones);
            }
        }
        if (apDeferredMove)
            apDeferredMove->WorldFromModel = interpTransf;
        else
            MoveCharacter(interpTransf);
    }
}
