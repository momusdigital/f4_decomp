// bhkCharacterController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/BSBound.h"
#include "types/bhkNPCollisionObjectUnlinked.h"
#include "types/hkStepInfo.h"
#include "types/hkVector4f.h"
#include "types/hknpCharacterContext.h"
#include "types/hknpCharacterSurfaceInfo.h"

class BSBound;
struct MoveData;
class NiAVObject;
class NiPoint3;
class NiPoint3A;
class bhkCharacterControllerCinfo;
class bhkCharacterMoveFinishEvent;
class bhkCharacterState;
class bhkCharacterStateChangeEvent;
class bhkICharOrientationController;
class bhkNPCollisionObject;
class bhkNonSupportContactEvent;
class bhkWorld;
class hkAabb;
class hkContactPoint;
class hkQuaternionf;
class hkTransformf;
class hkVector4f;
class hknpBSWorld;
class hknpBody;
struct hknpBodyId;
struct hknpCharacterObjectInteractionEvent;
struct hknpCharacterObjectInteractionResult;
class hknpMotion;
class hknpShape;

class bhkCharacterController : public bhkNPCollisionObjectUnlinked, public BSTEventSource<bhkCharacterMoveFinishEvent>, public BSTEventSource<bhkNonSupportContactEvent>, public BSTEventSource<bhkCharacterStateChangeEvent>
{
public:
    // src: PC_PDB_2019
    enum CHARACTER_SIZE
    {
        CS_NORMAL,
        CS_SIZED,
        CS_SIZING,
    };

    virtual ~bhkCharacterController();
    virtual float GetKeepDistanceImpl() const;
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo &);
    virtual void GetPositionImpl(hkVector4f &, bool) const;
    virtual void SetPositionImpl(const hkVector4f &, bool, bool);
    virtual void GetPredictedPositionImpl(hkVector4f &, bool) const;
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl(hkTransformf &) const;
    virtual void SetTransformImpl(const hkTransformf &);
    virtual void GetLinearVelocityImpl(hkVector4f &) const;
    virtual void SetLinearVelocityImpl(const hkVector4f &);
    virtual bool CheckPenetrationImpl();
    virtual bool IntegrateStepImpl(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> *);
    virtual void FinishMoveImpl(const MoveData &);
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl(bhkWorld *);
    virtual bhkWorld *GetWorldImpl() const;
    virtual hknpBodyId GetBodyIdImpl() const;
    virtual const hknpBody *GetBodyImpl() const;
    virtual bool SetShapeImpl(hknpShape *, const hkVector4f &);
    virtual float GetVDBAlpha() const;
    virtual void GetCurrentCollisionsImpl();
    virtual bool HasPhysicsStepSubscriptionsImpl() const;
    virtual bool AddPhysicsStepSubscriptionsImpl();
    virtual bool RemovePhysicsStepSubscriptionsImpl();
    virtual void RotateImpl(const hkTransformf &, bool);
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent> &, bool);
    virtual void ApplyMoveImmediately();
    virtual void ClearCollectorDataImpl();
    static void InitSDM();
    static void KillSDM();
    void GetPosition(NiPoint3A &) const;
    void GetPosition(NiPoint3 &) const;
    void GetPosition(hkVector4f &, bool) const;
    void SetPosition(const NiPoint3A &);
    void SetPosition(const NiPoint3 &);
    void SetPosition(const hkVector4f &, bool, bool);
    void GetPredictedPosition(NiPoint3 &) const;
    void GetPredictedPosition(hkVector4f &, bool) const;
    void GetTransform(hkTransformf &) const;
    void SetTransform(const hkTransformf &);
    void GetLinearVelocity(NiPoint3 &) const;
    void GetLinearVelocity(NiPoint3A &) const;
    void GetLinearVelocity(hkVector4f &) const;
    void SetLinearVelocity(const NiPoint3 &);
    void SetLinearVelocity(const NiPoint3A &);
    void SetLinearVelocity(const hkVector4f &);
    void ClearPreviousStepCachedData();
    hknpBodyId GetBodyId() const;
    const hknpBody *GetBody() const;
    void SetWorld(bhkWorld *);
    bhkWorld *GetWorld() const;
    void Jump(float);
    void SetCollisionGroup(unsigned int);
    void ReleaseCachedCollisionObjects();
    void SetTrueState(int);
    int GetState() const;
    bool QUseZ() const;
    bool IsFlagSet(unsigned int) const;
    void MarkFlag(unsigned int);
    void ClearFlag(unsigned int);
    void SetFlag(unsigned int, bool);
    float GetRadius() const;
    hknpShape *GetShape() const;
    void SetBumperEnabled(bool);
    float GetFallDistance() const;
    void SetNiObject(NiAVObject *);
    bool IsRBController() const;
    void SetImmobile(bool);
    void SetBSReference();
    void SetBSReference(unsigned int, void *);
    int Move(MoveData &);
    int MoveImmobile(MoveData &, bool);
    void SetWaterHeight(float);
    void EnableStepHeightMod();
    unsigned int QSupportMaterial() const;
    int QSupportLayer() const;
    void ClearSupportMaterial();
    void Reset();
    void UpdateState();
    void UpdateFalling();
    bhkCharacterState *GetCurrentState();
    int QWantState() const;
    void SetPitchAngle(float);
    void SetRollAngle(float);
    void SetWantState(int);
    void SetVelocityModifier(const NiPoint3A &, float);
    void ApplyVelocityMod();
    void SetRotationModifier(float, float);
    float ApplyRotationModifier(float, float);
    void SetSupportBody(bhkNPCollisionObject *);
    bhkNPCollisionObject *GetSupportBody() const;
    void SetBumpedBody(bhkNPCollisionObject *);
    bhkNPCollisionObject *GetBumpedBody() const;
    bhkCharacterController *GetBumpedCharacterController() const;
    bool CalculatePitchAndRoll();
    void ApplyRotation(const hkQuaternionf &, bool);
    bool CheckInsideOfObject();
    void ClearHurtfulHits();
    void SetNoSim(bool);
    static void *FindBSReference(unsigned int, const hknpBSWorld *, const hknpBodyId &);
    static bool IsHurtfulBody(const hknpBody &, const hknpMotion &);
    static void RemoveCharConWorldObjFrom3D(NiAVObject &);
    void ProcessHurtfulBody(const hknpBodyId &, const hkContactPoint &);
    void HandleBumpedCharacter(bhkCharacterController &, const hkContactPoint &);
    void HandleBumpedObject(const hknpCharacterObjectInteractionEvent &, hknpCharacterObjectInteractionResult &);
    static bhkCharacterController *GetCharController(const hknpBSWorld *, const hknpBodyId &);
    void HoldCollisionObjectResources(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> *);
    void Init(const bhkCharacterControllerCinfo &);
    void InitShapes(NiPoint3 &, float, float);
    void InitShapes(const bhkCharacterControllerCinfo &);
    void CreateBoundFromAABB(const hkAabb &, BSBound &);
    bool SetShape(hknpShape *, const hkVector4f &);
    static bool IsShapeConsideredPenetrating(const hknpBSWorld *, const hknpShape *, bool, bool, unsigned int);
    static bool CheckLayerPenetration(int);
    bool IntegrateStep(BSTArray<NiPointer<bhkNPCollisionObject>,BSTArrayHeapAllocator> *);

    hkVector4f ForwardVec;   // 0x140
    hkStepInfo StepInfo;   // 0x150
    hkVector4f OutVelocity;   // 0x160
    hkVector4f InitialVelocity;   // 0x170
    hkVector4f VelocityMod;   // 0x180
    hkVector4f Direction;   // 0x190
    hkVector4f RotCenter;   // 0x1a0
    hkVector4f PushDelta;   // 0x1b0
    hkVector4f FakeSupportStart;   // 0x1c0
    hkVector4f hkUp;   // 0x1d0
    hkVector4f hkSupportNorm;   // 0x1e0
    BSBound CollisionBound;   // 0x1f0
    BSBound BumperCollisionBound;   // 0x220
    NiPoint3 CachedLinearVelocity;   // 0x250
    NiPoint3 RemainderDeltaWS;   // 0x25c
    bhkICharOrientationController *pOrientationCtrl;   // 0x268
    hknpCharacterSurfaceInfo SurfaceInfo;   // 0x270
    hknpCharacterContext Context;   // 0x2a0
    unsigned int iFlags;   // 0x300
    int eWantState;   // 0x304
    float fVelocityTime;   // 0x308
    float fRotMod;   // 0x30c
    float fRotModTime;   // 0x310
    float fCalculatePitchTimer;   // 0x314
    float fAcrobatics;   // 0x318
    float fCenter;   // 0x31c
    float fWaterHeight;   // 0x320
    float fJumpHeight;   // 0x324
    float fFallStartHeight;   // 0x328
    float fFallTime;   // 0x32c
    float fGravity;   // 0x330
    float fPitchAngle;   // 0x334
    float fRollAngle;   // 0x338
    float fPitchMult;   // 0x33c
    float fScale;   // 0x340
    float fSwimFloatHeight;   // 0x344
    float fActorHeight;   // 0x348
    float fSpeedPct;   // 0x34c
    unsigned int iPushCount;   // 0x350
    int eShapeType;   // 0x354
    int eSizedShapeType;   // 0x358
    __declspec(align(8)) uint8_t spShapes[0x10];   // hkRefPtr<hknpShape>[16], 0x360
    float fRadius;   // 0x370
    float fHeight;   // 0x374
    float fDestRadius;   // 0x378
    float fLODDistance;   // 0x37c
    int eSize;   // 0x380
    unsigned int iPriority;   // 0x384
    int iSupportCount;   // 0x388
    NiPointer<bhkNPCollisionObject> spSupportBody;   // 0x390
    float fBumpedForce;   // 0x398
    NiPointer<bhkNPCollisionObject> spBumpedBody;   // 0x3a0
    NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;   // 0x3a8
    __declspec(align(8)) uint8_t BumpedBodyIdExpirationM[0x30];   // BSTHashMap<unsigned int,float,BSTDefaultScatterTable>, 0x3b0
    void *pUserData;   // 0x3e0
    __declspec(align(8)) uint8_t DamageImpacts[0x30];   // BSTHashMap<bhkNPCollisionObject *,DamageImpactData *,BSTDefaultScatterTable>, 0x3e8
    float fMaxSlope;   // 0x418
    unsigned int eSupportMaterial;   // 0x41c
    int eSupportLayer;   // 0x420
    float fStepHeight;   // 0x424
    float StepHeightMod;   // 0x428
    float StepHeightModTimer;   // 0x42c
    const float fCastDepthC;   // 0x430
    unsigned int iNumCollisions;   // 0x434
    unsigned int uiStickyCollisionGroup;   // 0x438
    bool bAllSurfacesStopped;   // 0x43c
    bool bStickyCollisions;   // 0x43d
    bool bFakeSupport;   // 0x43e
    bool bCalculatePitch;   // 0x43f
    bool bUseBumper;   // 0x440
    bool bHasBumper;   // 0x441
    bool bInAirPreMove;   // 0x442

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetCollisionGroup() const;
    void SetOrientationController(bhkICharOrientationController &);
    const hkVector4f &QOutVelocity() const;
    void SetSize(float);
    bool QIsFlying() const;
    bool QIsSwimming() const;
    void SetShapeType(int);
    void *GetBSReference(unsigned int) const;
    const hkVector4f &GetUp() const;
    bool HasPhysicsStepSubscriptions() const;
    float QActorHeight() const;
    float QSwimFloatHeight() const;
    float QVelocityTime() const;
    int QShapeType() const;
    int QSupportCount() const;
    float QBumpedForce() const;
    void SetBumpedCharacterController(bhkNPCollisionObject *);
    static void SetMoveLimitMass(float);
    static void SetMultipleStepSpeed(float);
    static float GetMinHurtfulMass();
    static void SetMinHurtfulMass(float);
    static void SetGravFrictDampSpeed(float);
    static bool GetUseCharRB();
    static unsigned int QBumperMaterial();
};   // 0x450
