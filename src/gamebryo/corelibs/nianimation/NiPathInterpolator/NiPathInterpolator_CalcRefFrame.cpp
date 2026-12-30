#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NDEBUG
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <math.h>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "types/NiFloatData.h"
#include "types/NiKeyBasedInterpolator.h"

extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const float real_3fa2f983; // 4 / NI_PI
extern float s_fFourOverPi_NiPathInterpolator;       // s_fFourOverPi
extern unsigned int S2_NiPathInterpolator; // its init guard
extern const __m128 DirectX_g_XMInfinity;
extern const __m128 DirectX_g_XMQNaN;

// DirectXMath (Windows 8 SDK) XMVector3Normalize with explicit DAT_ globals (g_XMInfinity / g_XMQNaN are not in the symbol map).
static inline DirectX::XMVECTOR XMVector3NormalizeLocal(const DirectX::XMVECTOR &V) {
    DirectX::XMVECTOR vLengthSq = _mm_mul_ps(V, V);
    DirectX::XMVECTOR vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(2, 1, 2, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(0, 0, 0, 0));

    DirectX::XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);

    DirectX::XMVECTOR vZeroMask = _mm_setzero_ps();
    vZeroMask = _mm_cmpneq_ps(vResult, vZeroMask);
    vLengthSq = _mm_cmpneq_ps(DirectX_g_XMInfinity, vLengthSq);
    vResult = _mm_div_ps(V, vResult);
    vResult = _mm_and_ps(vResult, vZeroMask);

    DirectX::XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq, DirectX_g_XMQNaN);
    DirectX::XMVECTOR vTemp2 = _mm_and_ps(vResult, vLengthSq);
    vResult = _mm_or_ps(vTemp2, vTemp1);
    return vResult;
}

// NiMatrix3::MakeRotation(float, float, float, float): the out-of-line member the unit calls, with its body.
// @f4-second-body 0x14027f2b0
void NiMatrix3::MakeRotation(float fAngle, float x, float y, float z) {
    NiPoint4 va;
    va.v.x = x; va.v.y = y; va.v.z = z; va.v.w = 0.0f;
    DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationNormal(
        XMVector3NormalizeLocal(*reinterpret_cast<const DirectX::XMVECTOR *>(&va)), -fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, rotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, rotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, rotation.r[2]);
}

// Q14: stand-in inline body of the header's out-of-line product NiMatrix3::operator*(const NiMatrix3&) (SIMD rows), as
// the unit inlines it: each row of this matrix splatted over the rows of the other (the ordinary product)
inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3 &mat) const {
    using namespace DirectX;
    XMMATRIX m1, m2, prod, t0;
    m1.r[0] = _mm_load_ps(m_pEntry[0].m_pt);
    m1.r[1] = _mm_load_ps(m_pEntry[1].m_pt);
    m2.r[0] = _mm_load_ps(mat.m_pEntry[0].m_pt);
    m2.r[1] = _mm_load_ps(mat.m_pEntry[1].m_pt);
    m2.r[2] = _mm_load_ps(mat.m_pEntry[2].m_pt);
    // Q14: the products of row 0 are formed before they are summed
    t0.r[0] = _mm_mul_ps(_mm_shuffle_ps(m1.r[0], m1.r[0], 0x00), m2.r[0]);
    t0.r[1] = _mm_mul_ps(_mm_shuffle_ps(m1.r[0], m1.r[0], 0x55), m2.r[1]);
    t0.r[2] = _mm_mul_ps(_mm_shuffle_ps(m1.r[0], m1.r[0], 0xaa), m2.r[2]);
    prod.r[0] = _mm_add_ps(_mm_add_ps(t0.r[1], t0.r[0]), t0.r[2]);
    prod.r[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(m1.r[1], m1.r[1], 0x55), m2.r[1]),
                                      _mm_mul_ps(_mm_shuffle_ps(m1.r[1], m1.r[1], 0x00), m2.r[0])),
                           _mm_mul_ps(_mm_shuffle_ps(m1.r[1], m1.r[1], 0xaa), m2.r[2]));
    m1.r[2] = _mm_load_ps(m_pEntry[2].m_pt);
    prod.r[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(m1.r[2], m1.r[2], 0x55), m2.r[1]),
                                      _mm_mul_ps(_mm_shuffle_ps(m1.r[2], m1.r[2], 0x00), m2.r[0])),
                           _mm_mul_ps(_mm_shuffle_ps(m1.r[2], m1.r[2], 0xaa), m2.r[2]));
    NiMatrix3 kResult;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, prod.r[0]);
    _mm_store_ps(kResult.m_pEntry[1].m_pt, prod.r[1]);
    _mm_store_ps(kResult.m_pEntry[2].m_pt, prod.r[2]);
    return kResult;
}

// Q14: own helper standing for Gamebryo's inline overload NiMatrix3::MakeRotation(float, const NiPoint3&), which the
// shared header does not declare; it forwards the axis components to the four-float member
static inline void MakeRotation(NiMatrix3 &kMat, float fAngle, const NiPoint3 &kAxis) {
    kMat.MakeRotation(fAngle, kAxis.x, kAxis.y, kAxis.z);
}

// Q14: own helper matching Gamebryo's NiMatrix3::SetCol(unsigned int, const NiPoint3&).
static inline void SetCol(NiMatrix3 &kMat, unsigned int uiCol, const NiPoint3 &kPt) {
    kMat.m_pEntry[uiCol].Set(kPt.x, kPt.y, kPt.z, 0.0f);
}

// Q14: own helper matching Gamebryo's NiMatrix3::GetCol(unsigned int, NiPoint3&) const.
static inline void GetCol(const NiMatrix3 &kMat, unsigned int uiCol, NiPoint3 &kPt) {
    kPt.x = kMat.m_pEntry[uiCol].v.x;
    kPt.y = kMat.m_pEntry[uiCol].v.y;
    kPt.z = kMat.m_pEntry[uiCol].v.z;
}

class NiAnimationKey {
  public:
    enum KeyType {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
  public:
    NiPosKey *GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) {
        return reinterpret_cast<NiPosKey *>(reinterpret_cast<unsigned char *>(this) + uiIndex * ucKeySize);
    }
    static void CoordinateFrame(float fTime, NiPosKey *pKey0, NiPosKey *pKey1, NiAnimationKey::KeyType eType,
                                NiPoint3 &tangent, NiPoint3 &normal, NiPoint3 &binormal, float &curvature);
};

class NiPosData : public NiRefObject {
  public:
    unsigned int m_uiNumKeys;
    NiPosKey *m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;

    NiPosKey *GetAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }
};



class NiPathInterpolator : public NiKeyBasedInterpolator {
  public:
    enum BankDir { NEGATIVE = -1, POSITIVE = 1 };

    bool GetOpenCurve() const { return ((m_uFlags >> 1) & 1) != 0; }
    bool GetAllowFlip() const { return ((m_uFlags >> 2) & 1) != 0; }
    bool GetBank() const { return ((m_uFlags >> 3) & 1) != 0; }
    bool GetFlipFollowAxis() const { return ((m_uFlags >> 6) & 1) != 0; }

    NiPosKey *GetPathData(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
        if (m_spPathData)
            return m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = NiAnimationKey::NOINTERP;
        ucSize = 0;
        return 0;
    }

  private:
    void CalcRefFrame(unsigned int ui1, unsigned int ui2, float fNormTime, NiMatrix3 &kRefFrame);

    unsigned short m_uFlags;
    unsigned int m_uiLastPathIdx;
    unsigned int m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float *m_pfPartialLength;
    float m_fTotalLength;
    float m_fMaxBankAngle;
    float m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    BankDir m_eBankDir;
};

// src: PC_PDB_2019 0x141c22410
void NiPathInterpolator::CalcRefFrame(unsigned int ui1, unsigned int ui2, float fNormTime, NiMatrix3 &kRefFrame) {
    NiMatrix3 kTm = NiMatrix3_IDENTITY;

    unsigned int uiNumKeys;
    NiAnimationKey::KeyType eType;
    unsigned char ucSize;
    NiPosKey *pkKeys = GetPathData(uiNumKeys, eType, ucSize);
    if (uiNumKeys < 2) {
        kRefFrame = kTm;
        return;
    }

    NiPoint3 kNormal, kBinormal;
    float fCurvature;
    // Q14: the two blend weights declared ahead of fCurvature1
    float fW0, fW1;
    NiPoint3 kTangent, kNormal1, kTmpTan;
    float fCurvature1;

    if (GetAllowFlip()) {
        NiPosKey::CoordinateFrame(fNormTime, pkKeys->GetKeyAt(ui1, ucSize), pkKeys->GetKeyAt(ui2, ucSize), eType,
                                  kTangent, kNormal, kBinormal, fCurvature);

        if (m_fSmoothing != 0.0f) {
            if (fNormTime >= 1.0f - m_fSmoothing) {
                // Q14: the wrapped index assigned on both arms
                unsigned int uiNext;
                if (!GetOpenCurve() && ui2 == uiNumKeys - 1)
                    uiNext = 0;
                else
                    uiNext = ui2;
                if (uiNext < uiNumKeys - 1) {
                    fW0 = (1.0f - fNormTime + m_fSmoothing) / (2.0f * m_fSmoothing);
                    fW1 = 1.0f - fW0;
                    NiPosKey::CoordinateFrame(1.0f - m_fSmoothing, pkKeys->GetKeyAt(ui1, ucSize),
                                              pkKeys->GetKeyAt(ui2, ucSize), eType, kTmpTan, kNormal, kBinormal,
                                              fCurvature);
                    NiPosKey::CoordinateFrame(m_fSmoothing, pkKeys->GetKeyAt(uiNext, ucSize),
                                              pkKeys->GetKeyAt(uiNext + 1, ucSize), eType, kTmpTan, kNormal1, kBinormal,
                                              fCurvature1);
                    kNormal = kNormal * fW0 + kNormal1 * fW1;
                    kNormal.Unitize();
                    // Q14: the curvature blended before the binormal
                    fCurvature = fW0 * fCurvature + fW1 * fCurvature1;
                    kBinormal = kTangent.Cross(kNormal);
                }
            } else if (fNormTime <= m_fSmoothing) {
                unsigned int uiPrev = ui1;
                if (!GetOpenCurve() && uiPrev == 0)
                    uiPrev = uiNumKeys - 1;
                if (uiPrev >= 1) {
                    fW1 = (m_fSmoothing - fNormTime) / (2.0f * m_fSmoothing);
                    fW0 = 1.0f - fW1;
                    NiPosKey::CoordinateFrame(m_fSmoothing, pkKeys->GetKeyAt(ui1, ucSize),
                                              pkKeys->GetKeyAt(ui2, ucSize), eType, kTmpTan, kNormal, kBinormal,
                                              fCurvature);
                    NiPosKey::CoordinateFrame(1.0f - m_fSmoothing, pkKeys->GetKeyAt(uiPrev - 1, ucSize),
                                              pkKeys->GetKeyAt(uiPrev, ucSize), eType, kTmpTan, kNormal1, kBinormal,
                                              fCurvature1);
                    kNormal = kNormal * fW0 + kNormal1 * fW1;
                    kNormal.Unitize();
                    fCurvature = fW0 * fCurvature + fW1 * fCurvature1;
                    kBinormal = kTangent.Cross(kNormal);
                }
            }
        }

        SetCol(kTm, 0, kTangent);
        SetCol(kTm, 1, -kNormal);
        SetCol(kTm, 2, -kBinormal);
    } else {
        NiPosKey::CoordinateFrame(fNormTime, pkKeys->GetKeyAt(ui1, ucSize), pkKeys->GetKeyAt(ui2, ucSize), eType,
                                  kTangent, kNormal, kBinormal, fCurvature);
        SetCol(kTm, 0, kTangent);
        NiPoint3 kNorm = NiPoint3::UNIT_Z.UnitCross(kTangent);
        SetCol(kTm, 1, kNorm);
        SetCol(kTm, 2, kTangent.Cross(kNorm));
    }

    if (GetFlipFollowAxis()) {
        NiPoint3 kCol0, kCol1;
        GetCol(kTm, 0, kCol0);
        GetCol(kTm, 1, kCol1);
            SetCol(kTm, 0, -kCol0);
        SetCol(kTm, 1, -kCol1);
    }

    switch (m_sFollowAxis) {
    case 1: {
        NiPoint3 kCol0, kCol1;
        GetCol(kTm, 0, kCol0);
        GetCol(kTm, 1, kCol1);
        SetCol(kTm, 0, -kCol1);
        SetCol(kTm, 1, kCol0);
        break;
    }
    case 2: {
        NiPoint3 kCol0, kCol2;
        GetCol(kTm, 0, kCol0);
        GetCol(kTm, 2, kCol2);
        SetCol(kTm, 0, -kCol2);
        SetCol(kTm, 2, kCol0);
        break;
    }
    default:
        break;
    }

    if (GetBank()) {
        float s_fFourOverPi;
        // Q14: the init guard of the function-local static s_fFourOverPi written out: the symbol map has no name for
        // the static or its guard
        if (!(S2_NiPathInterpolator & 1)) {
            s_fFourOverPi = real_3fa2f983;
            S2_NiPathInterpolator |= 1;
            s_fFourOverPi_NiPathInterpolator = s_fFourOverPi;
        } else {
            s_fFourOverPi = s_fFourOverPi_NiPathInterpolator;
        }
        float fBankAngle = m_eBankDir * m_fMaxBankAngle;
        if (fCurvature < m_fMaxCurvature) {
            fBankAngle *= s_fFourOverPi * atanf(fCurvature / m_fMaxCurvature);
        }
        NiMatrix3 kBankMat;
        MakeRotation(kBankMat, fBankAngle, kTangent);
        kTm = kTm * kBankMat;
    }

    kRefFrame = kTm;
}

