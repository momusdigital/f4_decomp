// Functions of bsmain/BSLagBoneController in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include <DirectXMath.h>
#include "NiRefObject.h"
#include <intrin.h>
#include <math.h>
#include "shared/NiQuaternion.h"
#include "NiObject.h"
#include "types/NiTimeController.h"
#include "types/BSLagBoneController.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"

// @f4 0x141cfe910  bsmain/BSLagBoneController.cpp:61
extern __declspec(thread) int32_t etMemContextS;
struct PhysicsCloneContext;
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() const
    {
        etMemContextS = previous;
    }
};
struct PhysicsConstraintState
{
    uint8_t constraintData[0x28];
    float previousLimit;
    uint8_t solverData[0x1c];
    float orientation[4];
    float pivot[3];
    float lowerLimit;
    float upperLimit;
    float limitStrength;
};

extern __declspec(thread) int32_t etMemContextS;
void NiTimeController_CopyMembers(PhysicsConstraintState* source, PhysicsConstraintState* clone,
                   PhysicsCloneContext* context);

void BSLagBoneController_CopyMembers(PhysicsConstraintState* source, PhysicsConstraintState* clone,
                   PhysicsCloneContext* context)
{
    AllocationContext allocationContext;
    allocationContext.Enter(0x74);
    NiTimeController_CopyMembers(source, clone, context);

    clone->lowerLimit = source->lowerLimit;
    float upperLimit = source->upperLimit;
    if (!(upperLimit < 1.57f))
    {
        upperLimit = 1.57f;
    }
    clone->upperLimit = upperLimit;
    clone->limitStrength = source->limitStrength;
    clone->pivot[0] = source->pivot[0];
    clone->pivot[1] = source->pivot[1];
    clone->pivot[2] = source->pivot[2];
    clone->orientation[0] = source->orientation[0];
    clone->orientation[1] = source->orientation[1];
    clone->orientation[2] = source->orientation[2];
    clone->orientation[3] = source->orientation[3];
    source->previousLimit = -FLT_MAX;

    allocationContext.Leave();
}

// @f4 0x141cfeba0  bsmain/BSLagBoneController.cpp:139
// src: PC_PDB_2019 0x141cfeba0





bool BSLagBoneController::IsEqual(NiObject* apObject)
{
    BSLagBoneController* pObject = (BSLagBoneController*)apObject;

    bool bEqual = NiTimeController::IsEqual(apObject);
    if (bEqual)
        bEqual = fLinVelocity == pObject->fLinVelocity && fRotVelocity == pObject->fRotVelocity &&
                 fMaxDistance == pObject->fMaxDistance;
    return bEqual;
}

// @f4 0x141cfed40  bsmain/BSLagBoneController.cpp:222
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSLagBoneController_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPoint4 layout and its vector accessors; a private stand-in because the shared header has no accessors)
class __declspec(align(16)) NiPoint4
{
public:
    struct NiPoint4Struct { float x, y, z, w; };
    union
    {
        NiPoint4Struct v;
        float m_pt[4];
    };
    __m128 QXMVector() const { return _mm_load_ps(m_pt); }   // proven body, kept copy 0x14000b0a0
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }   // proven body, kept copy 0x14000b180
    // shared header NiPoint4.h opt-in members (NIPOINT4_SPECIAL_MEMBERS)
    void Set(float afX, float afY, float afZ, float afW) { v.x = afX; v.y = afY; v.z = afZ; v.w = afW; }
    const NiPoint4& operator=(const NiPoint4& arPt) { Set(arPt.v.x, arPt.v.y, arPt.v.z, arPt.v.w); return *this; }
};

// src: PC_PDB_2019 (class NiMatrix3, 0x30)
class NiMatrix3
{
public:
    __m128 QXMCol(unsigned int auiIndex) const { return m_pEntry[auiIndex].QXMVector(); }   // proven body, kept copy 0x14000b080
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }   // proven body, kept copy 0x14000b170
    void XMStore(const DirectX::XMMATRIX& arSource)   // proven body, kept copy 0x14018a2e0
    {
        SetXMCol(0, arSource.r[0]);
        SetXMCol(1, arSource.r[1]);
        SetXMCol(2, arSource.r[2]);
    }

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 (class NiTransform, 0x40)
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }   // proven body, kept copy 0x14000b060
    void SetTranslateScale(const __m128& aXM) { _mm_store_ps(&m_Translate.x, aXM); }   // proven body, kept copy 0x14000b160
    NiTransform(const NiTransform& arOther) { m_Rotate.SetXMCol(0, arOther.m_Rotate.QXMCol(0)); m_Rotate.SetXMCol(1, arOther.m_Rotate.QXMCol(1)); m_Rotate.SetXMCol(2, arOther.m_Rotate.QXMCol(2)); m_fScale = 1.0f; SetTranslateScale(arOther.QTranslateScale()); }
    NiTransform operator*(const NiTransform& xform) const;   // 0x1401a0d00
    // proven body, kept copy 0x14000ae10
    void Invert(NiTransform& arDest) const
    {
    using namespace DirectX;
    XMMATRIX kM;
    kM.r[0] = m_Rotate.QXMCol(0);
    kM.r[1] = m_Rotate.QXMCol(1);
    kM.r[2] = m_Rotate.QXMCol(2);
    kM.r[3] = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(kM.r[0], kM.r[1], 0x44);
    __m128 kT2 = _mm_shuffle_ps(kM.r[0], kM.r[1], 0xEE);
    __m128 kT1 = _mm_shuffle_ps(kM.r[2], kM.r[3], 0x44);
    __m128 kTS = QTranslateScale();
    __m128 kT3 = _mm_shuffle_ps(kM.r[2], kM.r[3], 0xEE);
    kM.r[0] = _mm_shuffle_ps(kT0, kT1, 0x88);
    kM.r[1] = _mm_shuffle_ps(kT0, kT1, 0xDD);
    kM.r[2] = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = XMVectorReciprocal(XMVectorSplatW(kTS));
    __m128 kNeg = XMVectorNegate(kTS);
    __m128 kT = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(kNeg), kM.r[0]), _mm_mul_ps(XMVectorSplatY(kNeg), kM.r[1])), _mm_mul_ps(XMVectorSplatZ(kNeg), kM.r[2]));
    kT = _mm_mul_ps(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27); kT = _mm_move_ss(kT, kInvScale); kT = _mm_shuffle_ps(kT, kT, 0x27);
    arDest.m_Rotate.XMStore(kM);
    arDest.SetTranslateScale(kT);
    }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiQuaternion {
public:
    float w,x,y,z;
    void FromRotation(const NiMatrix3&);
    void ToRotation(NiMatrix3&) const;
    void Slerp(float,const NiQuaternion&,const NiQuaternion&);
    void Normalize() {
        float inv = 1.0f / sqrtf(w*w+x*x+y*y+z*z);
        w *= inv; x *= inv; y *= inv; z *= inv;
    }
};
class NiNode;


// src: PC_PDB_2019 (NiAVObject; only the parts used here)
class NiAVObject : public NiRefObject
{
public:
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    NiNode* m_pkParent;           // 0x28
    NiTransform m_kLocal;         // 0x30
    NiTransform m_kWorld;         // 0x70
};

class NiNode : public NiAVObject
{
};

// src: PC_PDB_2019 (NiTimeController; only the parts used here)
class NiTimeController : public NiRefObject
{
public:
    virtual void Update(NiUpdateData& arUpdateData);

    unsigned short m_uFlags;      // 0x10
    float m_fFrequency;           // 0x14
    float m_fPhase;               // 0x18
    float m_fLoKeyTime;           // 0x1c
    float m_fHiKeyTime;           // 0x20
    float m_fStartTime;           // 0x24
    float m_fLastTime;            // 0x28
    float m_fWeightedLastTime;    // 0x2c
    float m_fScaledTime;          // 0x30
    NiAVObject* m_pTarget;        // 0x38
    NiTimeController* m_spNext;   // 0x40
};

class BSLagBoneController : public NiTimeController {
public:
    virtual void Update(NiUpdateData&);
protected:
    void SetTargetLocalData();
    NiQuaternion LocalRotation;
    NiPoint3 LocalPosition;
    float fLinVelocity, fRotVelocity, fMaxDistance;
};

// src: PC_PDB_2019 0x1401a0d00
inline NiTransform NiTransform::operator*(const NiTransform& arxform) const
{
        using namespace DirectX;
        XMVECTOR a0 = m_Rotate.QXMCol(0);
        XMVECTOR a1 = m_Rotate.QXMCol(1);
        XMVECTOR b0 = arxform.m_Rotate.QXMCol(0);
        XMVECTOR a2 = m_Rotate.QXMCol(2);
        XMVECTOR b1 = arxform.m_Rotate.QXMCol(1);
        XMMATRIX kProd;
        kProd.r[0] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(b0), a0), _mm_mul_ps(XMVectorSplatY(b0), a1)), _mm_mul_ps(XMVectorSplatZ(b0), a2));
        XMVECTOR a3 = QTranslateScale();
        XMVECTOR b2 = arxform.m_Rotate.QXMCol(2);
        kProd.r[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(b1), a0), _mm_mul_ps(XMVectorSplatY(b1), a1)), _mm_mul_ps(XMVectorSplatZ(b1), a2));
        XMVECTOR b3 = arxform.QTranslateScale();
        kProd.r[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(b2), a0), _mm_mul_ps(XMVectorSplatY(b2), a1)), _mm_mul_ps(XMVectorSplatZ(b2), a2));
        kProd.r[3] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(b3), a0), _mm_mul_ps(XMVectorSplatY(b3), a1)), _mm_mul_ps(XMVectorSplatZ(b3), a2));
        XMVECTOR kTrans = kProd.r[3];
        kTrans = _mm_or_ps(_mm_and_ps(kTrans, g_XMMask3), _mm_and_ps(g_XMMaskW, b3));
        kTrans = _mm_add_ps(_mm_mul_ps(kTrans, XMVectorSplatW(a3)), _mm_and_ps(g_XMMask3, a3));
        NiTransform kResult;
        kResult.m_Rotate.XMStore(kProd);
        kResult.m_fScale = 1.0f;
        kResult.SetTranslateScale(kTrans);
        return kResult;
    }

// src: PC_PDB_2019 0x141cfed40
void BSLagBoneController::Update(NiUpdateData& arUpdateData)
{
    float fLastTime = m_fLastTime;
    float fTime = arUpdateData.fTime;
    m_fLastTime = fTime;
    if (fLastTime == -FLT_MAX)
    {
        SetTargetLocalData();
        return;
    }
    float fDelta = fTime - fLastTime;
    if (fDelta > 0.0f)
    {
        NiAVObject* pTarget = m_pTarget;
        if (pTarget && pTarget->m_pkParent)
        {
            NiTransform parentWorldT = pTarget->m_pkParent->m_kWorld;
            NiTransform targetWorldT = pTarget->m_kWorld;
            NiPoint3 kDiff;
            {
                NiTransform local = pTarget->m_kLocal;
                local.m_Translate = LocalPosition;
                NiTransform destTargetWorldT = parentWorldT * local;
                kDiff = destTargetWorldT.m_Translate - targetWorldT.m_Translate;
            }
            if (kDiff != NiPoint3::ZERO)
            {
                bool bMove = fLinVelocity > 0.0f;
                if (bMove)
                {
                    float fStep = fLinVelocity * fDelta;
                    float fSqrDist = kDiff * kDiff;
                    if (fStep * fStep <= fSqrDist)
                    {
                        float fMax = fMaxDistance;
                        if (fSqrDist > fMax * fMax)
                        {
                            float fDist = sqrtf(fSqrDist);
                            float fOver = fDist - fMax;
                            float fInv = 1.0f / fDist;
                            NiPoint3 kExcess = kDiff * fInv * fOver;
                            kDiff = kExcess + (kDiff - kExcess) * fStep;
                        }
                        else
                        {
                            kDiff *= fStep;
                        }
                    }
                    targetWorldT.m_Translate += kDiff;
                }
                NiTransform parentInvT;
                parentWorldT.Invert(parentInvT);
                NiTransform targetLocalT = parentInvT * targetWorldT;
                if (bMove)
                    pTarget->m_kLocal.m_Translate = targetLocalT.m_Translate;
                if (fRotVelocity > 0.0f)
                {
                    NiQuaternion localRot;
                    localRot.FromRotation(targetLocalT.m_Rotate);
                    localRot.Normalize();
                    float t = fDelta * fRotVelocity;
                    if (t > 1.0f)
                        t = 1.0f;
                    else if (t < 0.0f)
                        t = 0.0f;
                    NiQuaternion finalRot;
                    finalRot.Slerp(t, localRot, LocalRotation);
                    NiMatrix3 mat;
                    finalRot.ToRotation(mat);
                    pTarget->m_kLocal.m_Rotate = mat;
                }
            }
        }
    }
}
}   // namespace ns_BSLagBoneController_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
