// BShkbAnimationGraph: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/BSIRagdollDriver.h"
#include "types/BShkNonTransformController.h"
#include "types/hkbCharacter.h"

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSAnimationUpdateData;
struct BSBoneLODSetting;
class BSFixedString;
class BSFlattenedBoneRef;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
struct BShkbAnimationGraphSwapData;
class IAnimationStreamRead;
class IAnimationStreamWrite;
class NiAVObject;
class NiPoint3;
class NiQuaternion;
class bhkWorld;
class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;
class hkbContext;
class hkbGeneratorOutput;
class hkbStateMachine;
class hkbVariableValue;

class NiTransform;
struct SubgraphIdentifier;
class BShkbAnimationGraph : public BSIntrusiveRefCounted, public BSIRagdollDriver, public BSTEventSource<BSActiveGraphIfInactiveEvent>, public BSTEventSource<BSAnimationGraphEvent>, public BSTEventSource<BSMovementDataChangedEvent>, public BSTEventSource<BSSubGraphActivationUpdate>, public BSTEventSource<BSTransformDeltaEvent>
{
public:
    virtual ~BShkbAnimationGraph();
    bool Init(const char *);
    NiAVObject *GetTarget() const;
    bool Deactivate(void *);
    hkbVariableValue *GetVariableSlot(const BSFixedString &) const;
    const BSTArray<BSFixedString,BSTArrayHeapAllocator> *QEventNameA() const;
    void PopiState(int, int, const hkbStateMachine &);
    void PushSpeedContour(const hkbContext &, const hkbStateMachine &);
    void AfterWholePhysicsUpdate(void *, void *);
    BShkbAnimationGraphSwapData *&QSwapData();
    void UpdateHavokState(float);
    void MoveCharacter(const hkQsTransformf &);
    void GenerateNonTransControllers();
    void KillNonTransControllers();
    void SyncNonTransControllers(hkbGeneratorOutput &);
    unsigned short GetBoneLOD(const NiPoint3 *, bool, bool &, unsigned short);
    void SetupGeneratorOutputs();
    void InterpPose(unsigned short, void *);
    unsigned short BlendPoses(float, hkbGeneratorOutput &, unsigned short) const;
    void UseContextEventQueue(const hkbContext &, void *);
    void ResetGeneratingInternals();
    bool InitImpl(const char *);
    bool ActivateImpl();
    const BSFixedString &GetProjectNameImpl() const;
    void UpdateImpl(const BSAnimationUpdateData &);
    void GenerateImpl(void *);
    bool ReceiveRequestImpl(const BSFixedString &, void *);
    bool ClearCachedEventImpl(const BSFixedString &);
    void SetTargetImpl(NiAVObject &, const bool);
    NiAVObject *GetTargetImpl() const;
    void SyncFromTargetImpl();
    bool SaveImpl(IAnimationStreamWrite &, bool) const;
    bool LoadImpl(IAnimationStreamRead &);
    bool DeactivateImpl(void *);
    const BSFixedString &GetGraphTypeImpl() const;
    bool SetVariableImpl(const BSFixedString &, const hkQuaternionf &);
    bool SetVariableImpl(const BSFixedString &, const hkVector4f &);
    bool SetVariableImpl(const BSFixedString &, const NiQuaternion &);
    bool SetVariableImpl(const BSFixedString &, const NiPoint3 &);
    bool SetVariableImpl(const BSFixedString &, int);
    bool SetVariableImpl(const BSFixedString &, float);
    bool SetVariableImpl(const BSFixedString &, bool);
    virtual bool GetWroteTransformToCharacterImpl() const;
    virtual bool AddRagdollToPhysicsWorldImpl();
    virtual bool RemoveRagdollFromPhysicsWorldImpl();
    virtual void InitRagdollImpl();
    virtual void ChangeMotionOnAttachmentsImpl(int);
    virtual void RestoreOriginalMassInRagdollImpl();
    virtual void EaseInConstraintsImpl(float);
    virtual bool IsPhysicsDrivenImpl() const;
    virtual void ReleaseRagdollImpl();

    hkbCharacter CharacterInstance;   // 0x1c8
    BSTArray<BSFlattenedBoneRef,BSTArrayHeapAllocator> BoneMappingA;   // 0x2a0
    BSTArray<BShkNonTransformController *,BSTArrayHeapAllocator> NonTransControllerA;   // 0x2b8
    BSTArray<BSBoneLODSetting,BSTArrayHeapAllocator> BoneLODA;   // 0x2d0
    __declspec(align(8)) uint8_t LoadedEventPayloadA[0x18];   // BSTSmallArray<hkRefPtr<hkbEventPayload>,1>, 0x2e8
    __declspec(align(8)) uint8_t iStateQueueA[0x28];   // BSTSmallArray<BSTTuple<int,BShkbAnimationGraph::PushediStateInfo>,1>, 0x300
    __declspec(align(8)) uint8_t SpeedContourQueueA[0x28];   // BSTSmallArray<BShkbAnimationGraph::PushedSpeedContourInfo,1>, 0x328
    float fInterpolationTimeOffsetA[2];   // 0x350
    BSSpinLock SwapDataLock;   // 0x358
    BSFixedString ProjectName;   // 0x360
    __declspec(align(8)) uint8_t ProjectHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS, 0x368
    void *pProjectDBData;   // BShkbHkxDB::ProjectDBData *, 0x370
    __declspec(align(8)) uint8_t sphkbBehaviorGraph[0x8];   // hkRefPtr<hkbBehaviorGraph>, 0x378
    unsigned __int64 uiHolderID;   // 0x380
    NiPointer<NiAVObject> spSkeletonRoot;   // 0x388
    hkbGeneratorOutput *pOutput;   // 0x390
    hkbGeneratorOutput *pLastOutput;   // 0x398
    BShkbAnimationGraphSwapData *pSwapData;   // 0x3a0
    float fTimestep;   // 0x3a8
    float fCurrentOutputWeight;   // 0x3ac
    float fPreviousOutputWeight;   // 0x3b0
    bhkWorld *pPhysicsWorld;   // 0x3b8
    unsigned short usNumBones;   // 0x3c0
    bool bDirtyNonTransTargets;   // 0x3c2
    bool bIsInLoad;   // 0x3c3
    bool bIsInActivate;   // 0x3c4
    bool bUpdate;   // 0x3c5
    bool bGenerate;   // 0x3c6
    bool bUseBoneLOD;   // 0x3c7
    bool bControlsGamebryoAnimation;   // 0x3c8
    bool bFootIKEnabled;   // 0x3c9
    bool bQueuedRelinkGlobalTransitions;   // 0x3ca

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void PushiState(int, int, const hkbStateMachine &);
    void PopSpeedContour(const hkbContext &, const hkbStateMachine &);
    bool GetCurrentSpeedContourData(SubgraphIdentifier &, BSFixedString &) const;
    void BeforeWholePhysicsUpdate(void *);
    bool QFootIKEnabled() const;
    void GenerateHavokBones();
    void PostGenerate(const hkbContext *);
    unsigned short OutputToGamebryo(unsigned short, const hkQsTransformf *);
    void RescanNonTransTargets();
    bool GetStateImpl(BSFixedString &) const;
    bool GetRootTransformImpl(NiTransform &) const;
    bool GetVariableImpl(const BSFixedString &, hkQuaternionf &) const;
    bool GetVariableImpl(const BSFixedString &, hkVector4f &) const;
    bool GetVariableImpl(const BSFixedString &, NiQuaternion &) const;
    bool GetVariableImpl(const BSFixedString &, NiPoint3 &) const;
    bool GetVariableImpl(const BSFixedString &, int &) const;
    bool GetVariableImpl(const BSFixedString &, float &) const;
    bool GetVariableImpl(const BSFixedString &, bool &) const;
};   // 0x3d0
