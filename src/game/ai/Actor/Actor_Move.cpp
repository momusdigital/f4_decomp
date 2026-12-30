#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Actor.h"
#include <math.h>
#include <xmmintrin.h>

#include "hkPlanarPrelude.h"
#include "types/ActiveEffect.h"
#include "types/BGSFootIkRaycastInterfaceDB.h"
#include "enums/EffectArchetypes.h"
#include "enums/SIT_SLEEP_STATE.h"
class hknpBSWorld;
class hknpCharacterContext;
class BSFadeNode;
class NiCamera;
class VATSCommand;

class CFilter {
public:
    unsigned int filter;
    bool NeedsUpdate() const {
        if ((filter & 0x7f) == 0x1e)
            return GetBit15();
        return false;
    }
    bool GetBit15() const { return (filter >> 15) & 1; }
};

// The controller stores the entire delta in one aligned move.
__declspec(align(16)) struct MoveData {
    NiPoint3A angle;      // 0x00
    NiPoint3A delta;      // 0x10
    float fTime;          // 0x20
    float fSpeed;         // 0x24
    bool bUpdate;         // 0x28
    bool bDefer;          // 0x29
    MoveData(const NiPoint3& arAngle, const NiPoint3& arDelta, float afTime, bool abDefer) {
        angle.x = arAngle.x;
        angle.y = arAngle.y;
        angle.z = arAngle.z;
        delta.x = arDelta.x;
        delta.y = arDelta.y;
        delta.z = arDelta.z;
        fTime = afTime;
        fSpeed = 0.0f;
        bUpdate = true;
        bDefer = abDefer;
    }
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject {
public:
    void** vtbl;                 // 0x000
    char pad008[0x28];
    char moveFinishSource[0x270]; // 0x030 BSTEventSource<bhkCharacterMoveFinishEvent>
    char context[0x60];          // 0x2a0 hknpCharacterContext
    unsigned int flags;          // 0x300
    bool GetBit5() const { return (flags >> 5) & 1; }
    bool GetBit8() const { return (flags >> 8) & 1; }
    bool GetBit11() const { return (flags >> 11) & 1; }
    char pad304[0x38];
    float fUnk33c;               // 0x33c
    char pad340[4];
    float fUnk344;               // 0x344
};

class TESObjectCELL {
public:
    char pad[0x10];
    unsigned int flags;
    bool GetBit13() const { return (flags >> 13) & 1; }
};

class TESRace {
public:
    char pad[0x1a0];
    unsigned int flags;
    bool GetImmobile() const { return (flags >> 9) & 1; }
};

class NiAVObject {
public:
    void** vtbl;
    char pad[0x100];
    unsigned long long flags; // 0x108
    bool GetBit14() const { return (flags >> 14) & 1; }
};

class VATS {
public:
    char pad[0x40];
    int eMode;        // 0x40
    char pad44[0x4c];
    Actor* pTarget;   // 0x90
};

class TES {
public:
    char pad[0x58];
    TESObjectCELL* pUnk58;
};

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;
};

struct GraphManagerPtr {
    BSAnimationGraphManager* p;
    GraphManagerPtr() : p(0) {}
    ~GraphManagerPtr() {
        BSAnimationGraphManager* pOld = p;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
};

struct VATSCommandPtr {
    VATSCommand* p;
};

class bhkCharacterMoveFinishEvent {
public:
    NiPoint3 pos;
    bhkCharacterMoveFinishEvent(const NiPoint3& arPos) : pos(arPos) {}
};

extern bhkCharacterController* AIProcess_GetCharController(AIProcess* self);
extern void bhkCharacterController_SetPosition_NiPoint3A(bhkCharacterController* self, const NiPoint3A& arPos);
extern void TESObjectREFR_SetAngleOnReference(TESObjectREFR* self, const NiPoint3& arPoint);
extern void Actor_ProcessDamageImpacts(Actor* self);
extern bool ActorState_DoGetMoveModeBits(const ActorState* self, unsigned short asBits);
// The action query fills one command pointer through the second argument.
extern bool VATS_GetCurrentAction(const VATS* self, void* aspCommand);
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand* apPtr);
// The movement calls take the sitting state and return their result as 32-bit enum values.
extern int NavMeshMovement_Move(Actor& arActor, const NiPoint3& arPos, const NiPoint3& arDeltaMove, int aeSitState);
extern hknpBSWorld* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* self);
extern void hknpBSWorld_markForWrite(const hknpBSWorld* self);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld* self);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld* self);
extern bool Actor_ShouldBeRagdolled(const Actor* self);
// The state comparison uses the integer value returned by the context.
extern int hknpCharacterContext_getState(const hknpCharacterContext* self);
// The effect lookup passes the archetype in a 32-bit argument.
extern ActiveEffect* MagicTarget_FindEffect(MagicTarget* self, int aeID, bool abIncludeInactiveSpells);
extern NiCamera* Main_WorldRootCamera();
extern bool BSFadeNode_ShouldUpdate(BSFadeNode* self, NiCamera* apCamera, float afDistMult);
extern void DirectX_XMScalarSinCos(float* pSin, float* pCos, float Value);
extern float Actor_GetDesiredSpeed(const Actor* self);
// The caller compares the 32-bit movement result to 2 before subscribing.
extern int bhkCharacterController_MoveImmobile(bhkCharacterController* self, MoveData& arData, bool abAllowFalling);
extern void SubscribeControllerToWorld(bhkCharacterController& arCon);
// The common exit tests the 32-bit movement result for zero.
extern int bhkCharacterController_Move(bhkCharacterController* self, MoveData& arData);
extern float TESObjectREFR_GetRelevantWaterHeight(const TESObjectREFR* self);
extern void bhkCharacterController_GetPosition_NiPoint3(const bhkCharacterController* self, NiPoint3& arPos);
extern float bhkCharacterController_GetRadius(const bhkCharacterController* self);
extern void Actor_SetHeading_float(Actor* self, float afAngle);
extern bool BGSFootIkRaycastInterfaceDB_GetCastResults(const BGSFootIkRaycastInterfaceDB* self, TESObjectREFR& arRefr, bool& arbHit);
// The hide state is compared to 2 as a signed 32-bit value.
extern int TESObjectCELL_GetHideLand_NiPoint3A(const TESObjectCELL* self, const NiPoint3A& arPos);
extern bool TES_GetLandHeight(TES* self, const NiPoint3& acoord, float& afHeight);
extern float Actor_GetLooking(const Actor* self);
extern void AdjustPosition(NiPoint3* __restrict apPosition, float afHeading, NiPoint3* __restrict apDelta, float aPitch);
extern bool bhkCharacterController_IsRBController(const bhkCharacterController* self);
extern void bhkCharacterController_SetLinearVelocity(bhkCharacterController* self, const NiPoint3& arLinVel);

extern void bhkCharacterController_ApplyRotation(bhkCharacterController* self, const hkQuaternionf& arRotZ, bool abForceWarp);
extern void bhkCharacterController_SetPosition_hkVector4f(bhkCharacterController* self, const hkVector4f& arPosC, bool abApplyCenterOffset, bool abForceWarp);
extern void UnsubscribeControllerFromWorld(bhkCharacterController& arCon);
// The graph visitor receives the address of the captured physics flag pointer.
extern void BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(BSAnimationGraphManager* apManager, void* apFunctor);

extern Actor* TESObjectREFR_pPlayerRefr;                   // PlayerCharacter singleton
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern TES* tes_2;
extern BGSFootIkRaycastInterfaceDB* BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB;
extern __m128 vHk2BSScaleSC_Actor;                   // Havok to world scale
extern __m128 vBS2HkScaleSC_Actor;                   // world to Havok scale
extern __m128 GetUpDownwardVelocity;                   // zero vector
extern const __m128 DirectX_g_XMIdentityR2;             // (0,0,1,0)
extern const __m128 DirectX_g_XMNegateX;             // (-1,1,1,1)
extern const __m128 DirectX_g_XMIdentityR3;             // g_XMIdentityR3
extern const __m128 DirectX_g_XMMask3;             // g_XMMask3
extern float fQuadrupedPitchMult_uValue_str;
extern float fHk2BSScaleSC_Actor;
extern float appTimer_fDelta;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

#define P1(n) virtual void pad_##n();
#define P10(n) P1(n##0) P1(n##1) P1(n##2) P1(n##3) P1(n##4) P1(n##5) P1(n##6) P1(n##7) P1(n##8) P1(n##9)
struct ActorVirt {
    P10(ActorVirt_0) P10(ActorVirt_1) P10(ActorVirt_2) P10(ActorVirt_3) P10(ActorVirt_4) P10(ActorVirt_5) P10(ActorVirt_6) P10(ActorVirt_7) P10(ActorVirt_8)
    virtual bool IsInFaction90();   // +0x2d0
    P1(ActorVirt_s91) P1(ActorVirt_s92) P1(ActorVirt_s93) P1(ActorVirt_s94) P1(ActorVirt_s95) P1(ActorVirt_s96) P1(ActorVirt_s97) P1(ActorVirt_s98) P1(ActorVirt_s99) P10(ActorVirt_10) P10(ActorVirt_11) P10(ActorVirt_12) P10(ActorVirt_13)
    virtual NiAVObject* Get3D();   // +0x460
    P1(ActorVirt_s141) P1(ActorVirt_s142) P1(ActorVirt_s143) P1(ActorVirt_s144) P1(ActorVirt_s145) P1(ActorVirt_s146) P1(ActorVirt_s147) P1(ActorVirt_s148) P1(ActorVirt_s149) P10(ActorVirt_15) P10(ActorVirt_16) P10(ActorVirt_17) P10(ActorVirt_18) P1(ActorVirt_s190) P1(ActorVirt_s191)
    virtual bool IsDead(int);   // +0x600
    P1(ActorVirt_s193) P1(ActorVirt_s194) P1(ActorVirt_s195) P1(ActorVirt_s196) P1(ActorVirt_s197) P1(ActorVirt_s198)
    virtual float GetHeading();   // +0x638
    P1(ActorVirt_s200) P1(ActorVirt_s201)
    virtual void SetPosition(const NiPoint3& arPos, bool abUpdate);   // +0x650
};
struct ControllerVirt {
    P10(ControllerVirt_0) P10(ControllerVirt_1) P10(ControllerVirt_2) P10(ControllerVirt_3) P1(ControllerVirt_s40) P1(ControllerVirt_s41) P1(ControllerVirt_s42) P1(ControllerVirt_s43) P1(ControllerVirt_s44) P1(ControllerVirt_s45) P1(ControllerVirt_s46) P1(ControllerVirt_s47)
    virtual void SetCollisionFilter(unsigned int);   // +0x180
    P1(ControllerVirt_s49) P1(ControllerVirt_s50)
    virtual void GetPositionHk(__m128& arOut, bool abCenter);   // +0x198
    P1(ControllerVirt_s52) P1(ControllerVirt_s53) P1(ControllerVirt_s54) P1(ControllerVirt_s55) P1(ControllerVirt_s56) P1(ControllerVirt_s57)
    virtual void SetVelocityHk(const __m128& arVel);   // +0x1d0
    P1(ControllerVirt_s59) P1(ControllerVirt_s60) P1(ControllerVirt_s61) P1(ControllerVirt_s62) P1(ControllerVirt_s63)
    virtual void* GetBody();   // +0x200
};
struct NiObject {
    P1(AVObjectVirt_s0) P1(AVObjectVirt_s1) P1(AVObjectVirt_s2) P1(AVObjectVirt_s3) P1(AVObjectVirt_s4) P1(AVObjectVirt_s5)
    virtual BSFadeNode* IsFadeNode();   // +0x30
};
struct ActorStateVirt {
    P10(ActorStateVirt_0) P10(ActorStateVirt_1) P10(ActorStateVirt_2) P1(ActorStateVirt_s30) P1(ActorStateVirt_s31) P1(ActorStateVirt_s32) P1(ActorStateVirt_s33) P1(ActorStateVirt_s34) P1(ActorStateVirt_s35)
    virtual int GetSitSleepState();   // +0x120
};
// The holder calls use slots 4 and 14. The latter returns a byte for the movement test.
struct HolderVirt {
    P1(HolderVirt_s0) P1(HolderVirt_s1) P1(HolderVirt_s2) P1(HolderVirt_s3)
    virtual bool GetAnimationGraphManagerImpl(GraphManagerPtr& arOut) const;   // +0x20
    P1(HolderVirt_s5) P1(HolderVirt_s6) P1(HolderVirt_s7) P1(HolderVirt_s8) P1(HolderVirt_s9) P1(HolderVirt_s10) P1(HolderVirt_s11) P1(HolderVirt_s12) P1(HolderVirt_s13)
    virtual bool RemoveChange();   // +0x70
};
struct SinkVirt {
    P1(SinkVirt_s0)
    virtual void ProcessEvent(const bhkCharacterMoveFinishEvent& arEvent, BSTEventSource<bhkCharacterMoveFinishEvent>* apSource);   // +0x8
};
#define AV(p) reinterpret_cast<ActorVirt*>(p)
#define CV(p) reinterpret_cast<ControllerVirt*>(p)

// Skip the world mark when the thread already holds access.
struct bhkWorldLock {
    hknpBSWorld* pWorld;
    int eType;
    bhkWorldLock(hknpBSWorld* apWorld) : pWorld(apWorld), eType(1) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        } else {
            pWorld = 0;
            eType = 2;
        }
    }
    ~bhkWorldLock() {
        if (pWorld) {
            if (eType == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }
};

// These calls compute the sine and cosine separately and keep both results until the quaternion is built.
extern float sinf_2(float);
extern float cosf_2(float);
static __forceinline NiPoint3A WorldPosition(const hkVector4f& value) { return _mm_mul_ps(value.m_quad, vHk2BSScaleSC_Actor); }
static inline void GetHkPosition(bhkCharacterController* apController, __m128& arOut) {
    CV(apController)->GetPositionHk(arOut, true);
}

static __forceinline float LengthSquared(__m128 d) {
    __m128 sq = _mm_mul_ps(d, d);
    __m128 sh = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, sh);
    sh = _mm_shuffle_ps(sh, sh, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(sq, sh));
}

struct Rotation {
    __m128 r0, r1, r2;
    __forceinline __m128 Transform(__m128 d) const {
        __m128 axis0 = _mm_shuffle_ps(d, d, 0x00);
        __m128 axis1 = _mm_shuffle_ps(d, d, 0x55);
        __m128 axis2 = _mm_shuffle_ps(d, d, 0xaa);
        __m128 part0 = _mm_mul_ps(axis0, r0);
        __m128 part1 = _mm_mul_ps(axis1, r1);
        __m128 part2 = _mm_mul_ps(axis2, r2);
        return _mm_add_ps(_mm_add_ps(part0, part1), part2);
    }
    static __forceinline Rotation AboutZ(float angle) {
        float fCos, fSin;
        DirectX_XMScalarSinCos(&fSin, &fCos, angle);
        Rotation rot;
        const __m128 axis = _mm_unpacklo_ps(_mm_set_ss(fCos), _mm_set_ss(fSin));
        rot.r0 = axis;
        rot.r2 = DirectX_g_XMIdentityR2;
        rot.r1 = _mm_mul_ps(_mm_shuffle_ps(axis, axis, 0xe1), DirectX_g_XMNegateX);
        return rot;
    }
    __forceinline Rotation Transpose() const {
        __m128 t0 = _mm_shuffle_ps(r0, r1, 0x44);
        __m128 t2 = _mm_shuffle_ps(r0, r1, 0xee);
        __m128 t1 = _mm_shuffle_ps(r2, DirectX_g_XMIdentityR3, 0x44);
        __m128 t3 = _mm_shuffle_ps(r2, DirectX_g_XMIdentityR3, 0xee);
        Rotation result;
        result.r0 = _mm_shuffle_ps(t0, t1, 0x88);
        result.r1 = _mm_shuffle_ps(t0, t1, 0xdd);
        result.r2 = _mm_shuffle_ps(t2, t3, 0x88);
        return result;
    }
};

// Actor::Move takes the actor in the first argument. The shared Actor declaration lacks this member.
// src: PC_PDB_2019 0x140d8cd80
bhkCharacterController* Move(Actor* self, float afDeltaTime, const NiPoint3& arDeltaMove, bool abDefer) {
    __declspec(align(16)) NiPoint3A pos;
    pos = self->data.Location;
    bhkCharacterController* pController = self->pCurrentProcess ? AIProcess_GetCharController(self->pCurrentProcess) : 0;
    if (!self->pLoadedData) {
        if (pController)
            bhkCharacterController_SetPosition_NiPoint3A(pController, pos);
        return 0;
    }
    __declspec(align(16)) NiPoint3A deltaMove;
    deltaMove = arDeltaMove;
    if (!deltaMove.IsOk())
        deltaMove = NiPoint3::ZERO;
    ActorState& state = *self;
    IAnimationGraphManagerHolder& holder = *self;
    if (!self->data.Angle.IsOk())
        TESObjectREFR_SetAngleOnReference(self, NiPoint3::ZERO);
    bool bImmobile = self->pRace ? self->pRace->GetImmobile() : false;
    bool bPlayer = self == TESObjectREFR_pPlayerRefr;
    int eSitState = reinterpret_cast<ActorStateVirt*>(&state)->GetSitSleepState();
    Actor_ProcessDamageImpacts(self);
    int eResult = 1;
    BSTEventSource<bhkCharacterMoveFinishEvent>* pSource = 0;
    if (!bImmobile && reinterpret_cast<HolderVirt*>(&holder)->RemoveChange() &&
        self != TESObjectREFR_pPlayerRefr && !ActorState_DoGetMoveModeBits(&state, 0x400) &&
        !(self->pParentCell && self->pParentCell->GetBit13()) && eSitState == 0) {
        Actor* pTarget = 0;
        if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1) {
            VATSCommandPtr spcommand;
            spcommand.p = 0;
            if (VATS_GetCurrentAction(BSTSingletonSDMBase_pinstanceS_VATS, &spcommand))
                pTarget = BSTSingletonSDMBase_pinstanceS_VATS->pTarget;
            BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(spcommand.p);
        }
        if (pTarget != self) {
            eResult = NavMeshMovement_Move(*self, pos, deltaMove, SIT_SLEEP_NORMAL);
            if (eResult == 0) {
                if (!pController)
                    goto sendEvent; // The event still runs without a controller.
                hkVector4f hkpos;
                GetHkPosition(pController, hkpos.m_quad);
                pos = WorldPosition(hkpos);
                goto unsubscribe; // The successful move goes directly to cleanup.
            }
            if (eResult != 1)
                goto done; // shared tail at +0xb9d
        }
    }
    if (pController)
        pController->flags &= ~0x400000;
    if (eSitState == 0) {
        if (pController) {
            if (!(pController->flags & 0x20000)) {
                CFilter filter = pController->GetCollisionFilterInfo();
                if (filter.NeedsUpdate()) {
                    filter.filter &= ~0x8000;
                    bhkWorldLock lock(bhkNPCollisionObject_GetWorld(pController));
                    CV(pController)->SetCollisionFilter(filter.filter);
                }
            }
            if (bPlayer) {
                if (bImmobile)
                    pController->flags |= 0x8000000;
                else
                    pController->flags &= ~0x8000000;
            }
        }
        bool bisGraphPhysicsDriven = false;
        {
            bool* pFunctor = &bisGraphPhysicsDriven;
            GraphManagerPtr spManager;
            IAnimationGraphManagerHolder* pHolder = &holder;
            if (reinterpret_cast<HolderVirt*>(pHolder)->GetAnimationGraphManagerImpl(spManager))
                BSAnimationGraphManager_ForEachAnimationGraph_lambda_f6b56162(spManager.p, &pFunctor);
        }
        if (pController && !bisGraphPhysicsDriven &&
            (!Actor_ShouldBeRagdolled(self) || CV(pController)->GetBody())) {
            __declspec(align(16)) NiPoint3A refAngle;
            _mm_store_ps(&refAngle.x, _mm_load_ps(&self->data.Angle.x));
            if (hknpCharacterContext_getState(reinterpret_cast<hknpCharacterContext*>(pController->context)) == 6 && MagicTarget_FindEffect(self, EffectArchetypes::JETPACK, true))
                refAngle.x = 0.0f;
            MoveData md(refAngle, deltaMove, afDeltaTime, abDefer);
            if (!bPlayer) {
                NiAVObject* p3D = AV(self)->Get3D();
                BSFadeNode* pFade;
                if (p3D && p3D->GetBit14() &&
                    (pFade = reinterpret_cast<NiObject*>(p3D)->IsFadeNode()) != 0)
                    md.bUpdate = BSFadeNode_ShouldUpdate(pFade, Main_WorldRootCamera(), 0.8f);
                else
                    md.bUpdate = true;
            }
            if (pController->GetBit11()) {
                Rotation rot = Rotation::AboutZ(-AV(self)->GetHeading());
                deltaMove = rot.Transform(deltaMove);
                pos = _mm_add_ps(_mm_load_ps(&deltaMove.x), _mm_load_ps(&pos.x));
                hkVector4f hkpos;
                GetHkPosition(pController, hkpos.m_quad);
                deltaMove = pos - NiPoint3A(_mm_mul_ps(hkpos.m_quad, vHk2BSScaleSC_Actor));
                md.delta = rot.Transpose().Transform(deltaMove);
            }
            if (pController->flags & 0x6000000)
                pController->flags &= ~0x20;
            pController->fUnk33c = appTimer_fDelta * fQuadrupedPitchMult_uValue_str;
            if (LengthSquared(deltaMove) > 0.0f)
                md.fSpeed = Actor_GetDesiredSpeed(self);
            else
                md.fSpeed = 0.0f;
            if (bImmobile) {
                eResult = bhkCharacterController_MoveImmobile(pController, md, bPlayer);
                if (eResult == 2)
                    SubscribeControllerToWorld(*pController);
            } else {
                SubscribeControllerToWorld(*pController);
                eResult = bhkCharacterController_Move(pController, md);
                if (self == TESObjectREFR_pPlayerRefr && hknpCharacterContext_getState(reinterpret_cast<hknpCharacterContext*>(pController->context)) == 5 && pController->fUnk344 < 0.5f) {
                    NiPoint3 pos2 = self->data.Location;
                    float fWater = TESObjectREFR_GetRelevantWaterHeight(self) - 10.0f;
                    if (pos2.z < fWater) {
                        pos2.z = fWater;
                        AV(self)->SetPosition(pos2, true);
                    }
                }
            }
            if (pController->GetBit5()) {
                NiPoint3 temppos;
                bhkCharacterController_GetPosition_NiPoint3(pController, temppos);
                temppos.z += bhkCharacterController_GetRadius(pController) * fHk2BSScaleSC_Actor * 2.0f;
                AV(self)->SetPosition(temppos, true);
            }
            if (!(pController->GetBit11())) {
                hkVector4f hkpos;
                GetHkPosition(pController, hkpos.m_quad);
                _mm_store_ps(&pos.x, _mm_mul_ps(hkpos.m_quad, vHk2BSScaleSC_Actor));
                if ((state.nFlyState == 0 || state.nFlyState == 5) && !AV(self)->IsInFaction90()) {
                    if ((pController->flags & 1) && !bImmobile)
                        Actor_SetHeading_float(self, md.angle.z);
                    bool bhit = false;
                    BGSFootIkRaycastInterfaceDB_GetCastResults(BSTSingletonSDMBase_pinstanceS_BGSFootIkRaycastInterfaceDB, *self, bhit);
                    if (!tes_2->pUnk58 && !pController->GetBit8() && !bhit && self->pParentCell &&
                        TESObjectCELL_GetHideLand_NiPoint3A(self->pParentCell, pos) < 2) {
                        float fheight = 0.0f;
                        TES_GetLandHeight(tes_2, pos, fheight);
                        if (fheight - pos.z > 4096.0f) {
                            pos.z = fheight;
                            AV(self)->SetPosition(pos, true);
                        }
                    }
                }
            }
        } else {
            if (state.nFlyState != 0 && state.nFlyState != 5)
                AdjustPosition(&pos, AV(self)->GetHeading(), &deltaMove, Actor_GetLooking(self));
            else
                AdjustPosition(&pos, AV(self)->GetHeading(), &deltaMove, 0.0f);
            if (!pController)
                goto sendEvent; // null source, no unsubscribe (+0x93f -> +0xbb3)
            if (self->nKnockState == 6 && !(pController->flags & 0x100)) {
                if (!bhkCharacterController_IsRBController(pController)) {
                    __declspec(align(16)) NiPoint3A rot;
                    _mm_store_ps(&rot.x, _mm_load_ps(&self->data.Angle.x));
                    if (hknpCharacterContext_getState(reinterpret_cast<hknpCharacterContext*>(pController->context)) == 6 && MagicTarget_FindEffect(self, EffectArchetypes::JETPACK, true))
                        rot.x = 0.0f;
                    _mm_store_ps(&deltaMove.x, _mm_mul_ps(GetUpDownwardVelocity, vHk2BSScaleSC_Actor));
                    SubscribeControllerToWorld(*pController);
                    MoveData md(rot, deltaMove, afDeltaTime, false);
                    bhkCharacterController_Move(pController, md);
                } else {
                    CV(pController)->SetVelocityHk(GetUpDownwardVelocity);
                }
            } else {
                bhkCharacterController_SetLinearVelocity(pController, NiPoint3::ZERO);
            }
            goto unsubscribe; // these paths always send the event (+0xa22/+0xa3a/+0xa4e -> +0xba2)
        }
    } else {
        if (AV(self)->IsDead(0) && !bImmobile) {
            AdjustPosition(&pos, AV(self)->GetHeading(), &deltaMove, 0.0f);
            eResult = 0;
        }
        MoveData md(self->data.Angle, deltaMove, afDeltaTime, abDefer);
        AdjustPosition(&pos, AV(self)->GetHeading(), &deltaMove, 0.0f);
        if (pController) {
            eResult = bhkCharacterController_MoveImmobile(pController, md, false);
            float fAngle = -self->data.Angle.z;
            float fHalf = fAngle * 0.5f;
            float fSin = sinf_2(fHalf);
            float fCos = cosf_2(fHalf);
            hkQuaternionf rot;
            rot.m_vec.m_quad.m128_f32[0] = 0.0f;
            rot.m_vec.m_quad.m128_f32[1] = 0.0f;
            rot.m_vec.m_quad.m128_f32[2] = fSin;
            rot.m_vec.m_quad.m128_f32[3] = fCos;
            bhkCharacterController_ApplyRotation(pController, rot, true);
            hkVector4f hkp;
            hkp.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&pos.x), vBS2HkScaleSC_Actor), DirectX_g_XMMask3);
            bhkCharacterController_SetPosition_hkVector4f(pController, hkp, true, true);
        }
    }
done:
    if (eResult == 0) {
unsubscribe:
        if (pController) {
            UnsubscribeControllerFromWorld(*pController);
            pSource = reinterpret_cast<BSTEventSource<bhkCharacterMoveFinishEvent>*>(pController->moveFinishSource);
        }
sendEvent:
        bhkCharacterMoveFinishEvent evt(pos);
        BSTEventSink<bhkCharacterMoveFinishEvent>* pSink = static_cast<BSTEventSink<bhkCharacterMoveFinishEvent>*>(self);
        reinterpret_cast<SinkVirt*>(pSink)->ProcessEvent(evt, pSource);
    }
    return pController;
}
