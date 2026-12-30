#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "NiAVObject.h"
#include "NiTransform.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>
#include "types/NiUpdateData.h"
#include "types/NiCollisionObject.h"
#include "types/bhkNPCollisionObject.h"
#include "types/ExtraDataList.h"
#include "types/BGSProjectileData.h"

// Unnamed virtual slots: only the slot number matters for the calls below.
#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)

extern const __m128 DirectX_g_XMInfinity; // four times +infinity (DirectX::g_XMInfinity; not named in the map)
extern const __m128 DirectX_g_XMIdentityR2; // (0, 0, 1, 0)
extern const __m128 DirectX_g_XMNegateX; // (-1, 1, 1, 1)
namespace DirectX {
struct XMVECTORI32 {
    union {
        int i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORI32 g_XMMask3;
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

inline float NiACos(float fValue)
{
    if (-1.0f < fValue) {
        if (fValue < 1.0f)
            return acosf(fValue);
        return 0.0f;
    }
    return 3.14159274f;
}

struct VectorMath {
    static __forceinline __m128 Load(const float* p) { return _mm_load_ps(p); }
    static __forceinline void Store(float* p, __m128 v) { return _mm_store_ps(p, v); }
    static __forceinline __m128 Multiply(__m128 a, __m128 b) { return _mm_mul_ps(a, b); }
    static __forceinline __m128 Add(__m128 a, __m128 b) { return _mm_add_ps(a, b); }
    template<int lanes> static __forceinline __m128 Swizzle(__m128 v) { return _mm_shuffle_ps(v, v, lanes); }
    static __forceinline __m128 AddScalar(__m128 a, __m128 b) { return _mm_add_ss(a, b); }
    static __forceinline __m128 CompareNotEqual(__m128 a, __m128 b) { return _mm_cmpneq_ps(a, b); }
};
class __declspec(align(16)) AlignedPoint : public NiPoint3A {
public:
    AlignedPoint() {}
    AlignedPoint(__m128 v) { VectorMath::Store(&x, v); }
    AlignedPoint(const AlignedPoint& arPt) { VectorMath::Store(&x, VectorMath::Load(&arPt.x)); }
    AlignedPoint(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
    }
    AlignedPoint& operator=(const AlignedPoint& arPt)
    {
        VectorMath::Store(&x, VectorMath::Load(&arPt.x));
        return *this;
    }
    void Unitize()
    {
        __m128 v = VectorMath::Load(&x);
        __m128 vLengthSq = VectorMath::Multiply(v, v);
        __m128 vTemp = VectorMath::Swizzle<_MM_SHUFFLE(2, 1, 2, 1)>(vLengthSq);
        vLengthSq = VectorMath::AddScalar(vLengthSq, vTemp);
        vTemp = VectorMath::Swizzle<_MM_SHUFFLE(1, 1, 1, 1)>(vTemp);
        vLengthSq = VectorMath::AddScalar(vLengthSq, vTemp);
        vLengthSq = VectorMath::Swizzle<_MM_SHUFFLE(0, 0, 0, 0)>(vLengthSq);
        __m128 vLength = _mm_sqrt_ps(vLengthSq);
        __m128 vZeroMask = _mm_setzero_ps();
        vZeroMask = VectorMath::CompareNotEqual(vZeroMask, vLength);
        __m128 vResult = _mm_div_ps(v, vLength);
        vLength = VectorMath::CompareNotEqual(vLength, DirectX_g_XMInfinity);
        vResult = _mm_and_ps(vZeroMask, vResult);
        vResult = _mm_and_ps(vResult, vLength);
        VectorMath::Store(&x, vResult);
    }
    float Dot(const AlignedPoint& arPt) const
    {
        __m128 vDot = VectorMath::Multiply(VectorMath::Load(&x), VectorMath::Load(&arPt.x));
        __m128 vTemp = VectorMath::Swizzle<_MM_SHUFFLE(2, 1, 2, 1)>(vDot);
        vDot = VectorMath::AddScalar(vDot, vTemp);
        vTemp = VectorMath::Swizzle<_MM_SHUFFLE(1, 1, 1, 1)>(vTemp);
        vDot = VectorMath::AddScalar(vDot, vTemp);
        return _mm_cvtss_f32(vDot);
    }
    AlignedPoint Cross(const AlignedPoint& arPt) const
    {
        __m128 vTemp1 = VectorMath::Load(&x);
        __m128 vTemp2 = VectorMath::Load(&arPt.x);
        vTemp1 = VectorMath::Swizzle<_MM_SHUFFLE(3, 0, 2, 1)>(vTemp1);
        vTemp2 = VectorMath::Swizzle<_MM_SHUFFLE(3, 1, 0, 2)>(vTemp2);
        __m128 vResult = VectorMath::Multiply(vTemp1, vTemp2);
        vTemp1 = VectorMath::Swizzle<_MM_SHUFFLE(3, 0, 2, 1)>(vTemp1);
        vTemp2 = VectorMath::Swizzle<_MM_SHUFFLE(3, 1, 0, 2)>(vTemp2);
        vTemp1 = VectorMath::Multiply(vTemp1, vTemp2);
        vResult = _mm_sub_ps(vResult, vTemp1);
        return AlignedPoint(_mm_and_ps(vResult, DirectX::g_XMMask3));
    }
    void Store(NiPoint3& arPt) const
    {
        __m128 v = VectorMath::Load(&x);
        __m128 vY = VectorMath::Swizzle<_MM_SHUFFLE(1, 1, 1, 1)>(v);
        __m128 vZ = VectorMath::Swizzle<_MM_SHUFFLE(2, 2, 2, 2)>(v);
        arPt.x = _mm_cvtss_f32(v);
        arPt.y = _mm_cvtss_f32(vY);
        arPt.z = _mm_cvtss_f32(vZ);
    }
};

struct RotationMatrix {
    __m128 m_pEntry[4];
    static __forceinline RotationMatrix MakeZRotation(float afAngle)
    {
        RotationMatrix matrix;
        float fSin, fCos;
        DirectX::XMScalarSinCos(&fSin, &fCos, -afAngle);
        __m128 vCosSin = _mm_unpacklo_ps(_mm_set_ss(fCos), _mm_set_ss(fSin));
        matrix.m_pEntry[0] = vCosSin;
        matrix.m_pEntry[1] = VectorMath::Multiply(VectorMath::Swizzle<0xe1>(vCosSin), DirectX_g_XMNegateX);
        matrix.m_pEntry[2] = DirectX_g_XMIdentityR2;
        matrix.m_pEntry[3] = _mm_set_ps(1, 0, 0, 0);
        return matrix;
    }
};
static inline void SetRotation(NiMatrix3& dest, const RotationMatrix& arRot)
{
    VectorMath::Store(dest.m_pEntry[0].m_pt, arRot.m_pEntry[0]);
    VectorMath::Store(dest.m_pEntry[1].m_pt, arRot.m_pEntry[1]);
    VectorMath::Store(dest.m_pEntry[2].m_pt, arRot.m_pEntry[2]);
}
static inline void CopyRotation(NiMatrix3& dest, const NiMatrix3& src)
{
    for (int row = 0; row < 3; ++row) {
        dest.m_pEntry[row].v.x = src.m_pEntry[row].v.x;
        dest.m_pEntry[row].v.y = src.m_pEntry[row].v.y;
        dest.m_pEntry[row].v.z = src.m_pEntry[row].v.z;
        dest.m_pEntry[row].v.w = src.m_pEntry[row].v.w;
    }
}
inline AlignedPoint operator*(const NiMatrix3& arMat, const AlignedPoint& arPt)
{
    __m128 v = VectorMath::Load(&arPt.x);
    __m128 vY = VectorMath::Swizzle<_MM_SHUFFLE(1, 1, 1, 1)>(v);
    __m128 vX = VectorMath::Swizzle<_MM_SHUFFLE(0, 0, 0, 0)>(v);
    __m128 vZ = VectorMath::Swizzle<_MM_SHUFFLE(2, 2, 2, 2)>(v);
    vY = VectorMath::Multiply(vY, VectorMath::Load(arMat.m_pEntry[1].m_pt));
    vX = VectorMath::Multiply(vX, VectorMath::Load(arMat.m_pEntry[0].m_pt));
    vZ = VectorMath::Multiply(vZ, VectorMath::Load(arMat.m_pEntry[2].m_pt));
    return AlignedPoint(VectorMath::Add(VectorMath::Add(vY, vX), vZ));
}
class NiQuaternion {
public:
    NiQuaternion(float afAngle, const NiPoint3& arAxis);
    void ToRotation(NiMatrix3& rot) const;
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class ObjectRefSmartPointer : public NiPointer<TESObjectREFR> {
public:
    ObjectRefSmartPointer(const ObjectRefHandle& aHandle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, *this); }
};
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle
inline ObjectRefHandle GetNullObjectRefHandle()
{
    return BSUntypedPointerHandle_21_5_hNull;
}

class BGSProjectile {
public:
    bool GetFlag(unsigned int auiBit) const { return ((Data.iFlags >> auiBit) & 1) != 0; }
    unsigned char pad_0000[0xc0];
    BGSProjectileData Data;
};
class BGSCameraShot {
public:
    unsigned char pad_0000[0x88];
    float fMinTime;
};
class Projectile;
class VATS {
public:
    BGSCameraShot* GetCurrentCamera() const;
    unsigned char pad_0000[0x40];
    unsigned int eMode;
    unsigned char pad_0044[0x14];
    Projectile* pCameraProjectile;
    Projectile* pCameraProjectileAlt;
};
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
class Explosion;
namespace MovementUtils {
float ComputeHeadingFromVector(const NiPoint3& aVector);
float ComputePitchFromVector(const NiPoint3& aVector);
float ComputeHeadingOffsetBetweenVectors(const NiPoint3& aVectorFrom, const NiPoint3& aVectorTo);
}
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR* self, const NiPoint3& arPoint); // TESObjectREFR::SetLocationOnReference
extern bool TESObjectREFR_GetDismembered(TESObjectREFR* self, int aeLimb);              // TESObjectREFR::GetDismembered
extern NiAVObject* AIProcess_GetTorsoNode(AIProcess* self);                        // AIProcess::GetTorsoNode
extern bool Actor_IsOnMount(const Actor* self);                             // Actor::IsOnMount
extern const NiPoint3 NiPoint3_INFINITY_POINT3; // (FLT_MAX, FLT_MAX, FLT_MAX)
extern float DEG_45_MissileProjectile;          // aim angle limit, set at start-up

inline bool GetFormFlag(const TESForm* apForm, unsigned int auiBit)
{
    return ((apForm->iFormFlags >> auiBit) & 1) != 0;
}

class TESObjectREFRSlots : public TESObjectREFR {
public:
    VPAD(74) VPAD(75) VPAD(76) VPAD(77) VPAD(78) VPAD(79)
    VPAD10(8) VPAD10(9) VPAD10(10) VPAD10(11) VPAD10(12) VPAD10(13)
    virtual NiAVObject* Get3D() const;
    VPAD(141) VPAD(142) VPAD(143) VPAD(144) VPAD(145) VPAD(146) VPAD(147) VPAD(148) VPAD(149)
    VPAD10(15) VPAD10(16) VPAD10(17) VPAD10(18) VPAD10(19)
    VPAD(200) VPAD(201) VPAD(202) VPAD(203) VPAD(204) VPAD(205) VPAD(206)
};
inline NiAVObject* Get3D(const TESObjectREFR* apRef)
{
    return static_cast<const TESObjectREFRSlots*>(apRef)->Get3D();
}
// Slot 36 returns a 32-bit state even though ActorState declares it void.
class ActorStateSlots {
public:
    VPAD(0) VPAD(1) VPAD(2) VPAD(3) VPAD(4) VPAD(5) VPAD(6) VPAD(7) VPAD(8) VPAD(9)
    VPAD10(1) VPAD10(2)
    VPAD(30) VPAD(31) VPAD(32) VPAD(33) VPAD(34) VPAD(35)
    virtual int GetSitSleepState() const;
};
inline int GetSitSleepState(const ActorState& arState)
{
    return reinterpret_cast<const ActorStateSlots&>(arState).GetSitSleepState();
}

class Projectile : public TESObjectREFRSlots {
public:
    class ImpactData {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        unsigned __int64 hImpactDecalQuery;
        ObjectRefHandle hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        unsigned char pad_0030[0x28];
        bool bProcessed;
    };
    virtual void UpdateImpl(float afDelta);
    VPAD(208) VPAD(209) VPAD(210) VPAD(211) VPAD(212) VPAD(213) VPAD(214) VPAD(215) VPAD(216)
    virtual float GetGravity(); // Slot 217 supplies a float for the gravity check.
    VPAD(218)
    virtual bool RunTargetPick();
    VPAD10(22) VPAD(230) VPAD(231) VPAD(232)
    virtual bool ShouldUseDesiredTarget();
    virtual bool ShouldSyncRotation(); // Slot 234 supplies the first synchronization flag.

    bool HavokDetached() const;
    void Kill();
    void SetProjectileOrientation(const NiMatrix3& aRot);
    void GetDesiredTargetWorldLoc(Actor* apCaster, NiPoint3& arLocation);
    BGSProjectile* GetProjectileBase() const;
    void SetHeading(float afAngle);
    void SetLooking(float afAngle);
    void CalcVelocityVector();
    void AimAtPoint(const NiPoint3& arTargetLocation);
    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);
    void Move(float afDeltaTime);
    bool GetFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    ImpactData* GetImpacts() const { return static_cast<ImpactData*>(ImpactsA.data); }
    ObjectRefHandle GetShooter() const { return hShooter; }
    ObjectRefHandle GetDesiredTarget() const { return hDesiredTarget; }
    bool IsPastRange() const
    {
        return fDistanceMoved > fRange && (ImpactsA.size == 0 || GetFlag(22));
    }
    unsigned int FindImpact(const ObjectRefHandle& arCollidee) const
    {
        unsigned int iIndex = 0xffffffffu;
        for (int i = 0; static_cast<unsigned int>(i) < ImpactsA.size && iIndex == 0xffffffffu; ++i) {
            if (GetImpacts()[i].hCollidee.iBits == arCollidee.iBits)
                iIndex = i;
        }
        return iIndex;
    }

protected:
    void Sync3DWithReference(bool abSyncRotation, bool abDoArcReorientation, NiAVObject* ap3D);
    Explosion* CheckExplosion(float afDelta);

public:
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    unsigned char pad_0128[0x8];
    NiTransform kFollowOffset;
    unsigned char pad_0170[0x1c];
    NiPoint3 Velocity;
    unsigned char pad_0198[0x10];
    ObjectRefHandle hShooter;
    ObjectRefHandle hDesiredTarget;
    unsigned char pad_01b0[0x50];
    int eTargetLimb;
    NiPointer<NiAVObject> spTargetLimbObj;
    unsigned char pad_0210[0x10];
    float fRange;
    float fAge;
    unsigned char pad_0228[0x2c];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
};
class MissileProjectile : public Projectile {
protected:
    virtual void UpdateImpl(float afDelta);
    void Initialize3D();
    void ProcessImpale();
    void ProcessStick();

public:
    NiMatrix3 DismemberedLimbRotation;
    NiPoint3 DismemberedLimbOffset;
    NiPointer<bhkNPCollisionObject> spModelCollision;
    int eImpactResult;
    bool bWaitingToInitialize3D;
    bool bDeferProcessImpale;
};

static inline AIProcess* GetCurrentProcess(const Actor* actor)
{
    return actor->pCurrentProcess;
}
static inline float GetMinTime(const BGSCameraShot* camera)
{
    return camera->fMinTime;
}

// src: PC_PDB_2019 0x140fc3510
void MissileProjectile::UpdateImpl(float afDelta)
{
    if (bWaitingToInitialize3D && Get3D()) {
        Initialize3D();
        bWaitingToInitialize3D = false;
    }
    if (IsPastRange() || HavokDetached())
        Kill();
    if (GetFormFlag(this, 5) || GetFormFlag(this, 11))
        return;
    if (bDeferProcessImpale) {
        bDeferProcessImpale = false;
        ProcessImpale();
        if (ImpactsA.size > 1) {
            eImpactResult = 4;
            ProcessStick();
        }
    }
    if (GetFlag(22) && eImpactResult == 4) {
        if (ImpactsA.size != 0) {
            ImpactData* pImpact = GetImpacts();
            NiPointer<TESObjectREFR> spcollidee;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pImpact->hCollidee, spcollidee);
            if (spcollidee && (!::Get3D(spcollidee) || GetFormFlag(spcollidee, 11) || GetFormFlag(spcollidee, 5) ||
                               (GetFormFlag(spcollidee, 24) && spcollidee->spExtraList.pPtr->GetObjectHealth() <= 0.0f))) {
                Kill();
            } else if (GetFlag(7)) {
                NiAVObject* pCollideeNode = pImpact->spColObj ? pImpact->spColObj->m_pkSceneObject : 0;
                NiAVObject* p3D = Get3D();
                if (pCollideeNode && p3D) {
                    NiTransform newTrans = pCollideeNode->m_kWorld * kFollowOffset;
                    CopyRotation(p3D->m_kLocal.m_Rotate, newTrans.m_Rotate);
                    SetProjectileOrientation(newTrans.m_Rotate);
                    p3D->m_kLocal.m_Translate = newTrans.m_Translate;
                    TESObjectREFR_SetLocationOnReference(this, newTrans.m_Translate);
                }
                Sync3DWithReference(true, false, 0);
            }
        }
    } else if (ImpactsA.size == 0 || GetFlag(38) || eImpactResult == 3) {
        ObjectRefSmartPointer spshooter(GetShooter());
        Actor* pShooterActor = spshooter ? (spshooter->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spshooter)) : 0) : 0;
        NiPoint3 aimAtLocation = NiPoint3_INFINITY_POINT3;
        bool bFirstUpdate = fAge <= 0.0f;
        ObjectRefHandle hdesiredTarget = GetFlag(34) ? GetNullObjectRefHandle() : GetDesiredTarget();
        ObjectRefSmartPointer spdesiredTarget(hdesiredTarget);
        if (spdesiredTarget) {
            if (spTargetLimbObj && eTargetLimb != -1 && !TESObjectREFR_GetDismembered(spdesiredTarget, eTargetLimb)) {
                aimAtLocation = spTargetLimbObj->m_kWorld.m_Translate;
            } else {
                Actor* pTargetActor = spdesiredTarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spdesiredTarget)) : 0;
                AIProcess* pProcess = pTargetActor ? GetCurrentProcess(pTargetActor) : 0;
                NiAVObject* pTorso;
                if (pProcess && (pTorso = AIProcess_GetTorsoNode(pProcess)) != 0)
                    aimAtLocation = pTorso->m_kWorld.m_Translate;
                else
                    GetDesiredTargetWorldLoc(pShooterActor, aimAtLocation);
            }
            if (FindImpact(hdesiredTarget) == 0xffffffffu) {
                if (GetGravity() == 0.0f) {
                    AlignedPoint projDir(Velocity);
                    projDir.Unitize();
                    AlignedPoint targetDir;
                    targetDir.x = aimAtLocation.x - data.Location.x;
                    targetDir.y = aimAtLocation.y - data.Location.y;
                    targetDir.z = aimAtLocation.z - data.Location.z;
                    targetDir.Unitize();
                    float fAngle = NiACos(projDir.Dot(targetDir));
                    if (GetProjectileBase()->GetFlag(13)) {
                        AlignedPoint projTargetCross = projDir.Cross(targetDir);
                        projTargetCross.Unitize();
                        if (projTargetCross != NiPoint3::ZERO) {
                            float fMaxAngle = afDelta * GetProjectileBase()->Data.fSpeed * 0.00084f;
                            if (fAngle >= fMaxAngle)
                                fAngle = fMaxAngle;
                            NiQuaternion rotQuat(fAngle, projTargetCross);
                            NiMatrix3 rotMat;
                            rotQuat.ToRotation(rotMat);
                            projDir = rotMat * projDir;
                            SetHeading(MovementUtils::ComputeHeadingFromVector(projDir));
                            SetLooking(-MovementUtils::ComputePitchFromVector(projDir));
                        }
                    } else {
                        if (bFirstUpdate || fAngle < DEG_45_MissileProjectile)
                            AimAtPoint(aimAtLocation);
                    }
                    CalcVelocityVector();
                } else {
                    NiPoint3 toTarget = aimAtLocation - data.Location;
                    if (toTarget.x * toTarget.x + toTarget.y * toTarget.y > 2500.0f) {
                        float fHeadingOffset =
                            MovementUtils::ComputeHeadingOffsetBetweenVectors(Velocity, AlignedPoint(aimAtLocation - data.Location));
                        NiMatrix3 zrot;
                        AlignedPoint adjustedVelocity(Velocity);
                        SetRotation(zrot, RotationMatrix::MakeZRotation(fHeadingOffset));
                        adjustedVelocity = zrot * adjustedVelocity;
                        adjustedVelocity.Store(Velocity);
                    }
                }
            }
        }
        if (bFirstUpdate) {
            if (pShooterActor) {
                const ActorState& rState = *pShooterActor;
                if (!(GetSitSleepState(rState) != 0 || rState.nFlyState == 5 || (rState.nStance >= 2 && rState.nStance <= 5)) ||
                    Actor_IsOnMount(pShooterActor)) {
                    NiPoint3 ptfrom = spshooter->data.Location;
                    if (ptfrom.z < data.Location.z)
                        ptfrom.z = data.Location.z;
                    Move(ptfrom, data.Location);
                }
            }
        } else {
            if (hdesiredTarget.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && aimAtLocation != NiPoint3_INFINITY_POINT3) {
                NiPoint3 toTarget = aimAtLocation - data.Location;
                VATS* pVATS = BSTSingletonSDMBase_pinstanceS_VATS;
                if (pVATS->eMode == 1 && (this == pVATS->pCameraProjectile || this == pVATS->pCameraProjectileAlt)) {
                    BGSCameraShot* pCamera = pVATS->GetCurrentCamera();
                    if (!GetFlag(31)) {
                        float fMinTime = pCamera ? GetMinTime(pCamera) : 0.0f;
                        if (fMinTime > 0.0f && toTarget.Length() < fMinTime)
                            uiFlags |= 0x80000000ull;
                    }
                }
            }
            Move(afDelta);
        }
        if (ImpactsA.size != 0 && !GetImpacts()[0].bProcessed)
            TESObjectREFR_SetLocationOnReference(this, GetImpacts()[0].kLocation);
        Sync3DWithReference(ShouldSyncRotation(), !bFirstUpdate, 0);
        if (Get3D())
            Get3D()->UpdateWorldData(0);
    }
    CheckExplosion(afDelta);
    if (IsPastRange()) {
        if (Get3D())
            Get3D()->SetAppCulled(true);
        Kill();
    }
}
