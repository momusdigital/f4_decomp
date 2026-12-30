// Functions of bshavok/bhkCharacterStateOnGround in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateOnGround
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "shared/hknpQueryFilterData.h"
#include "types/bhkICharOrientationController.h"

// @f4 0x141e15890  bshavok/bhkCharacterStateOnGround.cpp:47
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateOnGround
#define HKMASKALIGN_SPECIAL_MEMBERS

extern const float fHk2BSScaleSC_bhkCharacterStateOnGround;   // the Havok-to-engine world scale
extern const float fBS2HkScaleSC_bhkCharacterStateOnGround;   // the engine-to-Havok world scale
// engine globals of the character controller (ground cast depth, ground snap limit, ray casts enabled)
extern float fUnsupportCastLengthS_uValue_str;
extern float fUnsupportedGravMultS_uValue_str;
extern bool bUseUnsupportedCastS_uValue_str;
// the world up direction in Havok space
extern hkVector4f bhkCharacterController_UpVecSC;

struct hkStepInfo
{
    float m_startTime;
    float m_endTime;
    float m_deltaTime;
    float m_invDeltaTime;
};

class CFilter
{
public:
    CFilter() {}
    hkUint32 m_filter;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
};

struct hknpMaterialIdTag {};
struct hknpBodyIdTag {};
struct hknpShapeKeyTag {};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdTag>
{
    __forceinline hknpMaterialId(hkUint16 v) : hkHandle<hkUint16, 0xffff, hknpMaterialIdTag>(v) {}
    __forceinline hknpMaterialId() {}
};
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdTag>
{
    __forceinline hknpBodyId(hkUint32 v) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdTag>(v) {}
    __forceinline hknpBodyId() {}
};
struct hknpShapeKey : hkHandle<hkUint32, 0xffffffff, hknpShapeKeyTag>
{
    __forceinline hknpShapeKey(hkUint32 v) : hkHandle<hkUint32, 0xffffffff, hknpShapeKeyTag>(v) {}
    __forceinline hknpShapeKey() {}
};
struct hkcdRayQueryFlags { enum Enum { ENABLE_INSIDE_HITS = 1 }; };
struct hknpCollisionQueryType { enum Enum { NONE = 0 }; };
class hknpCollisionFilter;
class hknpBSWorld;
class hknpCollisionQueryCollector;


struct hknpCollisionQuery
{
    __forceinline hknpCollisionQuery()
    {

    }
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    __forceinline hknpRayCastQuery()
    {

    }
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline BodyInfo() {}
        __forceinline void Init()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = hknpShapeKey(0xffffffff);
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hknpShapeKey m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {

    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkEnum<hknpCollisionQueryType::Enum, hkUint32> m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
    __forceinline hknpRayCastQueryResult() {}
};

// src: PC_PDB_2019 (bhkPickData: a ray cast query, its closest hit and the collector)
inline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay& ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f invDir;
    invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_direction = dir;
    ray.m_invDirection = invDir;
}
inline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, ray);
    ray.m_origin = origin;
}
inline void hkcdRay_setEndPoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
    hkVector4f dir;
    dir.setSub(end, start);
    hkcdRay_setOriginDirection(ray, start, dir, fraction);
}
class bhkPickData
{
public:
    enum COLLECTOR_TYPE { CT_ALL = 0, CT_CLOSEST = 3 };
    __forceinline bhkPickData(CFilter arFilter)
    {
        npCastQuery.m_filterData.m_materialId = 0xffff;
        npCastQuery.m_filterData.m_collisionFilterInfo = arFilter.m_filter;
        npCastQuery.m_filterData.m_userData = 0;
        npCastQuery.m_filter = 0;
        npCastQuery.m_levelOfDetail = 0;
        npCastQuery.m_flags = 0;
        npResult.m_queryType = hknpCollisionQueryType::NONE;
        npResult.m_hitResult = 0;
        npResult.m_position.setZero();
        npResult.m_normal.setZero();
        npResult.m_fraction = 3.40282e+38f;
        npResult.m_queryBodyInfo.Init();
        npResult.m_hitBodyInfo.Init();
        spCastWorld.setAndDontIncrementRefCount(0);
        CustomCollideLayers = 0;
        pnpCollector = 0;
        eCollectorType = CT_CLOSEST;
        IncrementPickTime = true;
        AllowFailedPicks = true;
        bPickFailed = false;
    }
    __forceinline void SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd)
    {
        hkcdRay_setEndPoints(npCastQuery.m_ray, arStart, arEnd, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    ~bhkPickData() {}

    bool HasHit() const;
    const hknpBody* GetBody() const;
    float GetHitFraction() const;

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<hkReferencedObject> spCastWorld;
    hkUint64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    hkUint32 eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

class bhkWorld
{
public:
    const hkVector4f& GetGravity() const;
    bool PickObject(bhkPickData& arPickData);
};

class bhkCharacterController;

class hknpCharacterState : public hkReferencedObject
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2,
        HK_CHARACTER_CLIMBING = 3,
        HK_CHARACTER_FLYING = 4,
        HK_CHARACTER_USER_STATE_0 = 5,
        HK_CHARACTER_USER_STATE_1 = 6,
        HK_CHARACTER_USER_STATE_2 = 7,
        HK_CHARACTER_USER_STATE_3 = 8,
        HK_CHARACTER_USER_STATE_4 = 9,
        HK_CHARACTER_USER_STATE_5 = 10,
        HK_CHARACTER_USER_STATE_6 = 11
    };

    virtual hknpCharacterStateType getType() const;
    virtual void enterState(void* context, hknpCharacterStateType prevState, const void* input, void* output);
    virtual void leaveState(void* context, hknpCharacterStateType nextState, const void* input, void* output);
    virtual void update(void* context, const void* input, void* output);
    virtual void change(void* context, const void* input, void* output);
};

class hknpCharacterStateManager : public hkReferencedObject
{
public:
    hknpCharacterState* getState(hknpCharacterState::hknpCharacterStateType state) const;
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;
    hknpCharacterStateManager* getStateManager() const { return m_stateManager; }

    hkUint64 unk10;
    hknpCharacterStateManager* m_stateManager;
    hkUint64 unk20;
    hkUint64 unk28;
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    hkUint64 unk58;
};

struct hknpCharacterSurfaceInfo
{
    hkBool m_isSurfaceDynamic;
    hkUint8 m_supportedState;
    float m_surfaceDistanceExcess;
    hkVector4f m_surfaceNormal;
    hkVector4f m_surfaceVelocity;
};

class hknpCharacterMovementUtil
{
public:
    struct hknpMovementUtilInput
    {
        __forceinline hknpMovementUtilInput()
        {
            m_gain = 1.0f;
            m_useMaxVelocityDelta = false;
        }

        hkVector4f m_forward;
        hkVector4f m_up;
        hkVector4f m_surfaceNormal;
        hkVector4f m_currentVelocity;
        hkVector4f m_desiredVelocity;
        hkVector4f m_surfaceVelocity;
        float m_gain;
        float m_maxVelocityDelta;
        hkBool m_useMaxVelocityDelta;
    };

    static void __cdecl calculateMovement(const hknpMovementUtilInput& input, hkVector4f& velocityOut);
};

class bhkNPCollisionObject
{
public:
    virtual void v000(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v018(); virtual void v020();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip();
    virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(); virtual void UpdateWorldData(); virtual void Initialize(); virtual void Convert(); virtual void LockMotionImpl();
    virtual void CreateInstance(); virtual void AddToWorld(); virtual void RemoveFromWorld(); virtual void SetCollisionFilterInfo();

    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject
{
public:
    virtual float GetCenterHeight() const;                            // 188
    virtual void InitPhysicsSystemImpl();
    virtual void GetPosition(hkVector4f& arPos, bool abApplyCenterOffset) const;  // 198
    virtual void SetPositionImpl(); virtual void GetPredictedPositionImpl(); virtual void ClearPreviousStepCachedDataImpl(); virtual void GetTransformImpl(); virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl(); virtual void SetLinearVelocityImpl(); virtual void CheckPenetrationImpl(); virtual void IntegrateStepImpl(); virtual void FinishMoveImpl();
    virtual void CheckSupportImpl(); virtual void SetWorldImpl();
    virtual bhkWorld* GetbhkWorld() const;                             // 200

    void UpdateState();
    __forceinline hkVector4f GetVelocity() const { return OutVelocity; }
    void ApplyVelocityMod();

    // A flag bit read through an inline bit-number helper
    bool QFlag(unsigned int auiBit) const { return (iFlags >> auiBit) & 1; }
    hknpCharacterState::hknpCharacterStateType GetWantState() const { return eWantState; }

    hkUint64 unk008; hkUint64 unk010; hkUint64 unk018; hkUint64 unk020; hkUint64 unk028; hkUint64 unk030;
    hkUint64 unk038; hkUint64 unk040; hkUint64 unk048; hkUint64 unk050; hkUint64 unk058; hkUint64 unk060;
    hkUint64 unk068; hkUint64 unk070; hkUint64 unk078; hkUint64 unk080; hkUint64 unk088; hkUint64 unk090;
    hkUint64 unk098; hkUint64 unk0a0; hkUint64 unk0a8; hkUint64 unk0b0; hkUint64 unk0b8; hkUint64 unk0c0;
    hkUint64 unk0c8; hkUint64 unk0d0; hkUint64 unk0d8; hkUint64 unk0e0; hkUint64 unk0e8; hkUint64 unk0f0;
    hkUint64 unk0f8; hkUint64 unk100; hkUint64 unk108; hkUint64 unk110; hkUint64 unk118; hkUint64 unk120;
    hkUint64 unk128; hkUint64 unk130; hkUint64 unk138;
    hkVector4f ForwardVec;          // 140
    hkStepInfo StepInfo;            // 150
    hkVector4f OutVelocity;         // 160
    hkVector4f InitialVelocity;     // 170
    hkVector4f VelocityMod;         // 180
    hkVector4f Direction;           // 190
    hkVector4f RotCenter;           // 1a0
    hkVector4f PushDelta;           // 1b0
    hkVector4f FakeSupportStart;    // 1c0
    hkVector4f hkUp;                // 1d0
    hkVector4f hkSupportNorm;       // 1e0
    hkVector4f unk1f0; hkVector4f unk200; hkVector4f unk210;   // CollisionBound
    hkVector4f unk220; hkVector4f unk230; hkVector4f unk240;   // BumperCollisionBound
    float CachedLinearVelocity[3];  // 250
    float RemainderDeltaWS[3];      // 25c
    bhkICharOrientationController* pOrientationCtrl;         // 268
    hknpCharacterSurfaceInfo SurfaceInfo;   // 270
    hknpCharacterContext Context;           // 2a0
    hkUint32 iFlags;                        // 300
    hknpCharacterState::hknpCharacterStateType eWantState;   // 304
    float fVelocityTime;
    float fRotMod;
    float fRotModTime;
    float fCalculatePitchTimer;
    float fAcrobatics;
    float fCenter;
    float fWaterHeight;
    float fJumpHeight;
    float fFallStartHeight;         // 328
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
    float fScale;
    float fSwimFloatHeight;
    float fActorHeight;
    float fSpeedPct;
    hkUint32 iPushCount;
    hkUint32 eShapeType;
    hkUint32 eSizedShapeType;
    hkUint64 spShapes[2];           // 360
    float fRadius;
    float fHeight;
    float fDestRadius;
    float fLODDistance;
    hkUint32 eSize;
    hkUint32 iPriority;
    hkInt32 iSupportCount;
    bhkNPCollisionObject* spSupportBody;            // 390
    float fBumpedForce;
    bhkNPCollisionObject* spBumpedBody;             // 3a0
    bhkNPCollisionObject* spBumpedCharCollisionObject;
    hkUint64 unk3b0; hkUint64 unk3b8; hkUint64 unk3c0; hkUint64 unk3c8; hkUint64 unk3d0; hkUint64 unk3d8;
    void* pUserData;                // 3e0
    hkUint64 unk3e8; hkUint64 unk3f0; hkUint64 unk3f8; hkUint64 unk400; hkUint64 unk408; hkUint64 unk410;
    float fMaxSlope;                // 418
    hkUint32 eSupportMaterial;
    hkUint32 eSupportLayer;
    float fStepHeight;
    float StepHeightMod;
    float StepHeightModTimer;
    float fCastDepthC;              // 430
    hkUint32 iNumCollisions;
    hkUint32 uiStickyCollisionGroup;
    bool bAllSurfacesStopped;
    bool bStickyCollisions;
    bool bFakeSupport;              // 43e
    bool bCalculatePitch;
    bool bUseBumper;
    bool bHasBumper;
    bool bInAirPreMove;
};

class bhkCharacterState : public hknpCharacterState
{
public:
    virtual void Update(bhkCharacterController& arInput) = 0;
};

class bhkCharacterStateOnGround : public bhkCharacterState
{
public:
    virtual void Update(bhkCharacterController& arInput) throw();  // Q14: omits EH frame under /EHsc

    bool bKillVelocityOnLaunch;
};

// Q14: pass-by-value copy preserving operand order in normalizeWithLength<3>
__forceinline hkVector4f CopyVec4(hkVector4f v) { return v; }
// src: PC_PDB_2019 0x141e15890
void bhkCharacterStateOnGround::Update(bhkCharacterController& arInput) throw()  // Q14: omits EH frame under /EHsc
{
    hkVector4f surfaceVelocity = arInput.SurfaceInfo.m_surfaceVelocity;
    hkVector4f gravity = !arInput.QFlag(1) ? arInput.GetbhkWorld()->GetGravity() : hkVector4f::getZero();

    if (!arInput.QFlag(8) && !arInput.bFakeSupport &&
        (arInput.GetWantState() == arInput.Context.getState() ||
         arInput.GetWantState() == hknpCharacterState::HK_CHARACTER_USER_STATE_6 ||
         arInput.GetWantState() == hknpCharacterState::HK_CHARACTER_JUMPING))
    {
        hkVector4f ccpos;
        arInput.GetPosition(ccpos, true);
        ccpos(2) += arInput.GetCenterHeight();
        hkVector4f castEnd = ccpos;
        castEnd(2) -= fUnsupportCastLengthS_uValue_str;

        bhkPickData pickData(arInput.GetCollisionFilterInfo());
        pickData.SetStartEnd(ccpos, castEnd);
        if (bUseUnsupportedCastS_uValue_str)
            arInput.GetbhkWorld()->PickObject(pickData);

        if (!pickData.HasHit() || (pickData.GetBody()->m_flags & 4))
        {
            if (bKillVelocityOnLaunch)
                arInput.OutVelocity(2) = 0.0f;
            // Q14: avoids a false alias edge between the eWantState store and the scale load
            bhkCharacterController* __restrict pCC = &arInput;
            pCC->eWantState = hknpCharacterState::HK_CHARACTER_IN_AIR;
            pCC->fFallStartHeight = ccpos(2) * fHk2BSScaleSC_bhkCharacterStateOnGround;
            pCC->UpdateState();
            static_cast<bhkCharacterState*>(arInput.Context.getStateManager()->getState(arInput.Context.getState()))
                ->Update(arInput);
            return;
        }

        if (pickData.HasHit())
        {
            const float fCastDepth = fUnsupportCastLengthS_uValue_str;
            float fGravityScale = fUnsupportedGravMultS_uValue_str;
            const float fHeight = arInput.GetCenterHeight();
            const float fDistance = pickData.GetHitFraction() * (fHeight + fCastDepth);
            const hkSimdFloat32 gravityZ = gravity.getComponent<2>();
            if (fDistance >= 0.0f && arInput.StepInfo.m_deltaTime > 0.0f && !gravityZ.equalZero().anyIsSet())
            {
                const float fAcceleration =
                    -(fDistance / (arInput.StepInfo.m_deltaTime * arInput.StepInfo.m_deltaTime));
                const float fScale = fAcceleration / gravityZ;
                if (fGravityScale >= fScale)
                    fGravityScale = fScale;
            }
            gravity.mul(fGravityScale);
            if (pickData.npResult.m_normal(2) < arInput.fMaxSlope)
                arInput.iFlags |= 0x10;
            surfaceVelocity.setZero();
        }
    }

    if (arInput.bFakeSupport)
    {
        const hkVector4f fakeSupportStart = arInput.FakeSupportStart;
        hkVector4f curLoc;
        arInput.GetPosition(curLoc, true);
        hkVector4f delta;
        delta.setSub(curLoc, fakeSupportStart);
        if (delta.length<3>().getReal() > fBS2HkScaleSC_bhkCharacterStateOnGround * 64.0f ||
            arInput.eWantState != hknpCharacterState::HK_CHARACTER_USER_STATE_6)
            arInput.bFakeSupport = false;
    }

    hknpCharacterMovementUtil::hknpMovementUtilInput muInput;
    muInput.m_forward = arInput.ForwardVec;
    muInput.m_up = bhkCharacterController_UpVecSC;
    muInput.m_surfaceNormal = arInput.hkSupportNorm;
    muInput.m_currentVelocity = arInput.OutVelocity;
    const hkVector4f& direction = arInput.Direction;
    // Desired velocity built from scalar components
    if (arInput.QFlag(11))
        muInput.m_desiredVelocity.set(direction.getComponent(1).getReal(), direction.getComponent(0).getReal(),
                                      direction.getComponent(2).getReal(), 0.0f);
    else
        muInput.m_desiredVelocity.set(direction.getComponent(1).getReal(), direction.getComponent(0).getReal(), 0.0f,
                                      0.0f);
    muInput.m_surfaceVelocity = surfaceVelocity;
    muInput.m_maxVelocityDelta = 500.0f;
    hknpCharacterMovementUtil::calculateMovement(muInput, arInput.OutVelocity);

    if (!arInput.QFlag(11) && !arInput.QFlag(8))
    {
        arInput.OutVelocity(2) = muInput.m_currentVelocity(2);
        arInput.OutVelocity.addMul(gravity, arInput.StepInfo.m_deltaTime);
    }
    arInput.ApplyVelocityMod();

    if (arInput.SurfaceInfo.m_surfaceDistanceExcess > 0.0f)
    {
        // Take gravity's normal component in place (gravity is not used again)
        gravity.mul(arInput.SurfaceInfo.m_surfaceNormal);
        arInput.OutVelocity.addMul(gravity.horizontalAdd<3>() * hkSimdFloat32(arInput.StepInfo.m_deltaTime),
                                   arInput.SurfaceInfo.m_surfaceNormal);
    }

    arInput.OutVelocity.sub(arInput.SurfaceInfo.m_surfaceVelocity);
    if (muInput.m_up.dot<3>(arInput.GetVelocity()).getReal() > 0.001f)
    {
        const float fUpDot = muInput.m_surfaceNormal.dot<3>(muInput.m_up).getReal();
        if (fabsf(fUpDot) > FLT_EPSILON)
        {
            hkVector4f velocity = CopyVec4(arInput.OutVelocity);
            const float fLength = velocity.normalizeWithLength<3>().getReal();
            hkVector4f perp;
            perp.setCross(muInput.m_surfaceNormal, velocity);
            arInput.OutVelocity.setCross(perp, muInput.m_up);
            arInput.OutVelocity.mul(fLength / fUpDot);
        }
    }
    arInput.OutVelocity.add(arInput.SurfaceInfo.m_surfaceVelocity);

    const bool bLanded = arInput.eWantState == hknpCharacterState::HK_CHARACTER_JUMPING && !arInput.QFlag(10);
    if (arInput.eWantState != hknpCharacterState::HK_CHARACTER_USER_STATE_6)
        arInput.UpdateState();
    if (bLanded)
    {
        arInput.eWantState = hknpCharacterState::HK_CHARACTER_ON_GROUND;
        arInput.UpdateState();
    }
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
