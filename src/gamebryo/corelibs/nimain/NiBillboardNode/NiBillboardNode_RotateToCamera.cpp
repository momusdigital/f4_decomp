#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <math.h>
#include <xmmintrin.h>
#include "NiObjectNET.h"

// src: PC_PDB_2019 0x141bb7da0 (function name, parameter and locals; the billboard and camera layouts)

inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    NiMatrix3 result;
    __m128 mEntry0 = _mm_load_ps(m_pEntry[0].m_pt);
    __m128 mEntry1 = _mm_load_ps(m_pEntry[1].m_pt);
    __m128 mEntry2 = _mm_load_ps(m_pEntry[2].m_pt);
    __m128 aEntry0 = _mm_load_ps(mat.m_pEntry[0].m_pt);
    __m128 aEntry1 = _mm_load_ps(mat.m_pEntry[1].m_pt);
    // Q14: the first row is built up in the result, the other two are written as one sum each; the order of the statements follows the game
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_mul_ps(_mm_shuffle_ps(aEntry0, aEntry0, 0), mEntry0));
    _mm_store_ps(result.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(_mm_load_ps(result.m_pEntry[0].m_pt), _mm_mul_ps(_mm_shuffle_ps(aEntry0, aEntry0, 0x55), mEntry1)), _mm_mul_ps(_mm_shuffle_ps(aEntry0, aEntry0, 0xaa), mEntry2)));
    _mm_store_ps(result.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(aEntry1, aEntry1, 0x55), mEntry1), _mm_mul_ps(_mm_shuffle_ps(aEntry1, aEntry1, 0), mEntry0)), _mm_mul_ps(_mm_shuffle_ps(aEntry1, aEntry1, 0xaa), mEntry2)));
    __m128 aEntry2 = _mm_load_ps(mat.m_pEntry[2].m_pt);
    _mm_store_ps(result.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(aEntry2, aEntry2, 0x55), mEntry1), _mm_mul_ps(_mm_shuffle_ps(aEntry2, aEntry2, 0), mEntry0)), _mm_mul_ps(_mm_shuffle_ps(aEntry2, aEntry2, 0xaa), mEntry2)));
    return result;
}

static inline const NiPoint4& GetCol(const NiMatrix3& mat, unsigned int uiCol)
{
    return mat.m_pEntry[uiCol];
}

static inline float GetEntry(const NiMatrix3& mat, unsigned int uiRow, unsigned int uiCol)
{
    return GetCol(mat, uiCol).m_pt[uiRow];
}

inline NiPoint3 operator*(const NiPoint3& pt, const NiMatrix3& mat)
{
    NiPoint3 kResult;
    // Q14: the components are written y, z, x
    kResult.y = pt.x * GetEntry(mat, 0, 1) + pt.y * GetEntry(mat, 1, 1) + pt.z * GetEntry(mat, 2, 1);
    kResult.z = pt.x * GetEntry(mat, 0, 2) + pt.y * GetEntry(mat, 1, 2) + pt.z * GetEntry(mat, 2, 2);
    kResult.x = pt.x * GetEntry(mat, 0, 0) + pt.y * GetEntry(mat, 1, 0) + pt.z * GetEntry(mat, 2, 0);
    return kResult;
}

static inline void GetAxis(const NiMatrix3& kRotate, unsigned int uiCol, NiPoint3& kAxis)
{
    kAxis.x = kRotate.m_pEntry[uiCol].v.x;
    kAxis.y = kRotate.m_pEntry[uiCol].v.y;
    kAxis.z = kRotate.m_pEntry[uiCol].v.z;
}

extern const NiMatrix3 NiMatrix3_IDENTITY;   // the identity rotation

class NiCamera;
class NiNode;

template <class TFlags, class TOwner>
class NiTFlags
{
public:
    TFlags m_uFlags;
};


class NiAVObject : public NiObjectNET
{
public:
    const NiTransform& GetWorldTransform() const { return m_kWorld; }
    float GetWorldScale() const { return m_kWorld.m_fScale; }

    NiNode* m_pkParent;     // 28
    NiTransform m_kLocal;   // 30
    NiTransform m_kWorld;   // 70
    NiPoint3 m_kWorldBoundCenter;   // b0
    float m_fWorldBoundRadius;      // bc
    NiMatrix3 m_kPreviousRotate;    // c0
    void* m_spCollisionObject;      // f0
    uint64_t uiUnkF8;               // f8
    uint64_t uiUnk100;              // 100
    uint64_t m_uFlags;              // 108
    uint64_t uiUnk110;              // 110
    uint64_t uiUnk118;              // 118
};

class NiNode : public NiAVObject
{
public:
    void* m_kChildren;              // 120
    uint64_t uiUnk128;              // 128
    uint64_t uiUnk130;              // 130
    uint64_t uiUnk138;              // 138
};

class NiCamera : public NiAVObject
{
public:
    NiPoint3 GetWorldDirection() const { NiPoint3 kAxis; GetAxis(m_kWorld.m_Rotate, 0, kAxis); return kAxis; }
    NiPoint3 GetWorldUpVector() const { NiPoint3 kAxis; GetAxis(m_kWorld.m_Rotate, 1, kAxis); return kAxis; }
    NiPoint3 GetWorldRightVector() const { NiPoint3 kAxis; GetAxis(m_kWorld.m_Rotate, 2, kAxis); return kAxis; }
};

class NiBillboardNode : public NiNode
{
public:
    enum FaceMode
    {
        ALWAYS_FACE_CAMERA = 0,
        ROTATE_ABOUT_UP = 1,
        RIGID_FACE_CAMERA = 2,
        ALWAYS_FACE_CENTER = 3,
        RIGID_FACE_CENTER = 4,
        BSROTATE_ABOUT_UP = 5
    };

    FaceMode GetMode() const { return (FaceMode)(m_uFlags.m_uFlags & 7); }

protected:
    void RotateToCamera(const NiCamera* pkCamera);
    bool RotateToCenter(const NiCamera* pkCamera, const NiPoint3& kCenter, NiPoint3& kCamD, NiPoint3& kCamU, NiPoint3& kCamR);

public:
    NiTFlags<unsigned short, NiBillboardNode> m_uFlags;   // 140
};

static inline void SetCol(NiMatrix3& kRotate, unsigned int uiCol, float fX, float fY, float fZ)
{
    kRotate.m_pEntry[uiCol].Set(fX, fY, fZ, 0.0f);
}

static inline void SetCol(NiMatrix3& kRotate, unsigned int uiCol, const NiPoint3& kCol)
{
    SetCol(kRotate, uiCol, kCol.x, kCol.y, kCol.z);
}

static inline void MakeIdentity(NiMatrix3& kRotate)
{
    SetCol(kRotate, 0, NiPoint3(1.0f, 0.0f, 0.0f));
    SetCol(kRotate, 1, NiPoint3(0.0f, 1.0f, 0.0f));
    SetCol(kRotate, 2, NiPoint3(0.0f, 0.0f, 1.0f));
}

// src: PC_PDB_2019 0x141bb7da0
void NiBillboardNode::RotateToCamera(const NiCamera* pkCamera)
{
    NiTransform kParentXform;
    kParentXform.m_fScale = 1.0f;
    if (m_pkParent)
        kParentXform = m_pkParent->GetWorldTransform();
    else
        kParentXform.MakeIdentity();

    m_kWorld = kParentXform * m_kLocal;

    NiMatrix3 kFaceMat = NiMatrix3_IDENTITY;

    FaceMode eMode = GetMode();
    switch (eMode)
    {
    case ALWAYS_FACE_CAMERA:
    case ALWAYS_FACE_CENTER:
    {
        NiPoint3 kCamD;
        NiPoint3 kCamU;
        NiPoint3 kCamR;
        if (eMode == ALWAYS_FACE_CENTER)
        {
            if (!RotateToCenter(pkCamera, m_kWorld.m_Translate, kCamD, kCamU, kCamR))
                break;
        }
        else
        {
            kCamD = -pkCamera->GetWorldDirection();
            kCamU = pkCamera->GetWorldUpVector();
            kCamR = pkCamera->GetWorldRightVector();
        }

        kCamD = kCamD * m_kWorld.m_Rotate;
        kCamU = kCamU * m_kWorld.m_Rotate;
        kCamR = kCamR * m_kWorld.m_Rotate;

        float fLength = sqrtf(kCamU.y * kCamU.y + kCamR.y * kCamR.y);
        if (fLength > 1e-06f)
        {
            fLength = 1.0f / fLength;
            float fCos = kCamU.y * fLength;
            float fSin = -(kCamR.y * fLength);
            kFaceMat.m_pEntry[0].v.x = fCos * kCamR.x + fSin * kCamU.x;
            kFaceMat.m_pEntry[0].v.y = fCos * kCamR.y + fSin * kCamU.y;
            kFaceMat.m_pEntry[0].v.z = fCos * kCamR.z + fSin * kCamU.z;
            kFaceMat.m_pEntry[0].v.w = 0.0f;
            kFaceMat.m_pEntry[1].v.x = fCos * kCamU.x - fSin * kCamR.x;
            kFaceMat.m_pEntry[1].v.y = fCos * kCamU.y - fSin * kCamR.y;
            kFaceMat.m_pEntry[1].v.z = fCos * kCamU.z - fSin * kCamR.z;
            kFaceMat.m_pEntry[1].v.w = 0.0f;
            SetCol(kFaceMat, 2, kCamD);
        }
        else
        {
            SetCol(kFaceMat, 0, NiPoint3(-kCamR.x, -kCamR.y, -kCamR.z));
            SetCol(kFaceMat, 1, NiPoint3(-kCamU.x, -kCamU.y, -kCamU.z));
            SetCol(kFaceMat, 2, kCamD);
        }
        break;
    }
    case ROTATE_ABOUT_UP:
    {
        NiPoint3 kCamLoc = (pkCamera->m_kWorld.m_Translate - m_kWorld.m_Translate) * m_kWorld.m_Rotate;
        float fInvScale = 1.0f / GetWorldScale();
        kCamLoc = kCamLoc * fInvScale;
        float fLength = sqrtf(kCamLoc.x * kCamLoc.x + kCamLoc.z * kCamLoc.z);
        if (fLength < 1e-12f)
            break;
        fLength = 1.0f / fLength;
        kCamLoc.x *= fLength;
        kCamLoc.z *= fLength;
        SetCol(kFaceMat, 0, kCamLoc.z, 0.0f, -kCamLoc.x);
        SetCol(kFaceMat, 1, 0.0f, 1.0f, 0.0f);
        SetCol(kFaceMat, 2, kCamLoc.x, 0.0f, kCamLoc.z);
        break;
    }
    case RIGID_FACE_CAMERA:
    case RIGID_FACE_CENTER:
    {
        NiPoint3 kCamD;
        NiPoint3 kCamU;
        NiPoint3 kCamR;
        if (eMode == RIGID_FACE_CENTER)
        {
            if (!RotateToCenter(pkCamera, m_kWorld.m_Translate, kCamD, kCamU, kCamR))
                break;
        }
        else
        {
            kCamD = pkCamera->GetWorldDirection() * -1.0f;
            kCamU = pkCamera->GetWorldUpVector();
            kCamR = pkCamera->GetWorldRightVector();
        }

        NiPoint3 kFaceD = kCamD * m_kWorld.m_Rotate;
        kCamU = kCamU * m_kWorld.m_Rotate;
        kCamR = kCamR * m_kWorld.m_Rotate;

        SetCol(kFaceMat, 0, kCamR);
        SetCol(kFaceMat, 1, kCamU);
        SetCol(kFaceMat, 2, kFaceD);
        break;
    }
    case BSROTATE_ABOUT_UP:
    {
        MakeIdentity(m_kWorld.m_Rotate);

        NiPoint3 kCamLoc = (pkCamera->m_kWorld.m_Translate - m_kWorld.m_Translate) * m_kWorld.m_Rotate;
        float fInvScale = 1.0f / GetWorldScale();
        kCamLoc = kCamLoc * fInvScale;
        float fLength = sqrtf(kCamLoc.x * kCamLoc.x + kCamLoc.y * kCamLoc.y);
        if (fLength < 1e-12f)
            break;
        fLength = 1.0f / fLength;
        kCamLoc.x *= fLength;
        kCamLoc.y *= fLength;
        SetCol(kFaceMat, 0, -kCamLoc.y, kCamLoc.x, 0.0f);
        SetCol(kFaceMat, 1, kCamLoc.x, kCamLoc.y, 0.0f);
        SetCol(kFaceMat, 2, 0.0f, 0.0f, 1.0f);
        break;
    }
    }

    m_kWorld.m_Rotate = m_kWorld.m_Rotate * kFaceMat;
}
