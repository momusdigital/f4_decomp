// Functions of bsshader/BSLight in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "shared/NiFrustum.h"

// @f4 0x14285da50  bsshader/BSLight.cpp:1042
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// BSLight::FrustumFrustumIntersection
// src: PC_PDB_2019 0x14285da50
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiVisibleArray;

class NiPlane
{
public:
    enum { NO_SIDE, POSITIVE_SIDE, NEGATIVE_SIDE };

    NiPlane();
    float Distance(const NiPoint3& kPoint) const { return kPoint.Dot(m_kNormal) - m_fConstant; }
    int WhichSide(const NiPoint3& kPoint) const
    {
        float fDistance = Distance(kPoint);
        if (fDistance < 0.0f)
            return NEGATIVE_SIDE;
        else if (fDistance > 0.0f)
            return POSITIVE_SIDE;
        else
            return NO_SIDE;
    }

    NiPoint3 m_kNormal;   // 0x0
    float m_fConstant;    // 0xc
};

class NiFrustumPlanes
{
public:
    enum { NEAR_PLANE, FAR_PLANE, LEFT_PLANE, RIGHT_PLANE, TOP_PLANE, BOTTOM_PLANE, MAX_PLANES };

    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}

    NiPlane m_akCullingPlanes[MAX_PLANES];   // 0x0
    unsigned int m_uiActivePlanes;           // 0x60
    unsigned int m_uiBasePlaneStates;        // 0x64
    unsigned int m_Pad[2];                   // 0x68
};


class NiCamera : public NiRefObject
{
public:
    const NiPoint3& GetWorldLocation() const { return m_kWorld.m_Translate; }
    NiPoint3 GetWorldDirection() const { const NiPoint4& kRow = m_kWorld.m_Rotate.m_pEntry[0]; return NiPoint3(kRow.m_pt[0], kRow.m_pt[1], kRow.m_pt[2]); }
    NiPoint3 GetWorldUpVector() const { const NiPoint4& kRow = m_kWorld.m_Rotate.m_pEntry[1]; return NiPoint3(kRow.m_pt[0], kRow.m_pt[1], kRow.m_pt[2]); }
    NiPoint3 GetWorldRightVector() const { const NiPoint4& kRow = m_kWorld.m_Rotate.m_pEntry[2]; return NiPoint3(kRow.m_pt[0], kRow.m_pt[1], kRow.m_pt[2]); }
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }

    uint64_t m_kName_pData;                  // 0x10
    uint64_t m_spControllers_m_pObject;                  // 0x18
    uint64_t pExtra;                  // 0x20
    uint64_t m_pkParent;                  // 0x28
    uint64_t unk30;                  // 0x30
    uint64_t unk38;                  // 0x38
    uint64_t unk40;                  // 0x40
    uint64_t unk48;                  // 0x48
    uint64_t unk50;                  // 0x50
    uint64_t unk58;                  // 0x58
    uint64_t unk60;                  // 0x60
    uint64_t unk68;                  // 0x68
    NiTransform m_kWorld;            // 0x70
    NiTransform m_kPrevWorld;        // 0xb0
    NiPoint4 unkF0;                  // 0xf0
    NiPoint4 unk100;                 // 0x100
    NiPoint4 unk110;                 // 0x110
    NiPoint4 m_aafWorldToCam[4];     // 0x120
    NiFrustum m_kViewFrustum;        // 0x160
    float m_fMinNearPlaneDist;       // 0x17c
    float m_fMaxFarNearRatio;        // 0x180
    float m_kPortLeft;               // 0x184
    float m_kPortRight;              // 0x188
    float m_kPortTop;                // 0x18c
    float m_kPortBottom;             // 0x190
    float m_fLODAdjust;              // 0x194
};

class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray* apVisibleArray);
    virtual ~NiCullingProcess();
    void SetFrustum(const NiFrustum& kFrustum);

    bool m_bUseVirtualAppend;              // 0x8
    NiVisibleArray* m_pkVisibleSet;        // 0x10
    const NiCamera* m_pkCamera;            // 0x18
    NiFrustum m_kFrustum;                  // 0x20
    NiFrustumPlanes m_kPlanes;             // 0x3c
    bool m_bCameraRelatedUpdates;          // 0xac
    bool bUpdateAccumulateFlag;            // 0xad
    bool bIgnorePreprocess;                // 0xae
    bool bCustomCullPlanes;                // 0xaf
    NiFrustumPlanes kCustomCullPlanes;     // 0xb0
};

static_assert(sizeof(NiFrustumPlanes) == 0x70, "planes");
static_assert(offsetof(NiCullingProcess, m_kPlanes) == 0x3c, "culling planes");
static_assert(sizeof(NiCullingProcess) == 0x120, "culling process");
static_assert(offsetof(NiCamera, m_kWorld) == 0x70, "camera world");
static_assert(offsetof(NiCamera, m_kViewFrustum) == 0x160, "camera frustum");

class BSLight : public NiRefObject
{
protected:
    bool FrustumFrustumIntersection(const NiCamera* apCamera1, NiCamera* apCamera2);
};

bool BSLight::FrustumFrustumIntersection(const NiCamera* apCamera1, NiCamera* apCamera2)
{
    // The edges of a view pyramid as pairs of point indices: the apex to each far corner, then the far rectangle.
    unsigned char kconnection[8][2] = { {0, 1}, {0, 2}, {0, 3}, {0, 4}, {1, 2}, {1, 3}, {2, 4}, {3, 4} };
    NiPoint3 kFrust1Points[5];
    NiPoint3 kFrust2Points[5];
    NiFrustumPlanes kcamera1Planes;
    NiFrustumPlanes kcamera2Planes;

    // Point 0 is the camera's position, points 1 to 4 are the corners of its far plane.
    {
        NiPoint3 kDir = apCamera1->GetWorldDirection();
        const NiPoint3& kLoc = apCamera1->GetWorldLocation();
        NiPoint3 kUp = apCamera1->GetViewFrustum().m_fTop * apCamera1->GetWorldUpVector();
        NiPoint3 kRight = apCamera1->GetViewFrustum().m_fRight * apCamera1->GetWorldRightVector();
        kFrust1Points[0] = kLoc;
        float fFar = apCamera1->GetViewFrustum().m_fFar;
        kUp = kUp * fFar;
        kRight = kRight * fFar;
        NiPoint3 kPoint1 = fFar * kDir + kLoc;
        kPoint1 += kUp;
        kFrust1Points[1] = kPoint1;
        kFrust1Points[1] += kRight;
        NiPoint3 kPoint2 = fFar * kDir + kLoc;
        kPoint2 += kUp;
        kFrust1Points[2] = kPoint2;
        kFrust1Points[2] -= kRight;
        NiPoint3 kPoint3 = fFar * kDir + kLoc;
        kPoint3 -= kUp;
        kFrust1Points[3] = kPoint3;
        kFrust1Points[3] += kRight;
        NiPoint3 kPoint4 = fFar * kDir + kLoc;
        kPoint4 -= kUp;
        kFrust1Points[4] = kPoint4;
        kFrust1Points[4] -= kRight;
    }
    {
        NiPoint3 kDir = apCamera2->GetWorldDirection();
        const NiPoint3& kLoc = apCamera2->GetWorldLocation();
        NiPoint3 kUp = apCamera2->GetViewFrustum().m_fTop * apCamera2->GetWorldUpVector();
        NiPoint3 kRight = apCamera2->GetViewFrustum().m_fRight * apCamera2->GetWorldRightVector();
        kFrust2Points[0] = kLoc;
        float fFar = apCamera2->GetViewFrustum().m_fFar;
        kUp = kUp * fFar;
        kRight = kRight * fFar;
        NiPoint3 kPoint1 = fFar * kDir + kLoc;
        kPoint1 += kUp;
        kFrust2Points[1] = kPoint1;
        kFrust2Points[1] += kRight;
        NiPoint3 kPoint2 = fFar * kDir + kLoc;
        kPoint2 += kUp;
        kFrust2Points[2] = kPoint2;
        kFrust2Points[2] -= kRight;
        NiPoint3 kPoint3 = fFar * kDir + kLoc;
        kPoint3 -= kUp;
        kFrust2Points[3] = kPoint3;
        kFrust2Points[3] += kRight;
        NiPoint3 kPoint4 = fFar * kDir + kLoc;
        kPoint4 -= kUp;
        kFrust2Points[4] = kPoint4;
        kFrust2Points[4] -= kRight;
    }

    NiCullingProcess kcullproc(0);
    kcullproc.m_pkCamera = apCamera1;
    kcullproc.SetFrustum(apCamera1->GetViewFrustum());
    kcamera1Planes = kcullproc.m_kPlanes;
    kcullproc.m_pkCamera = apCamera2;
    kcullproc.SetFrustum(apCamera2->GetViewFrustum());
    kcamera2Planes = kcullproc.m_kPlanes;

    // A point of one frustum inside all planes of the other.
    NiFrustumPlanes pfrustplanes;
    NiPoint3* pkPoints = 0;

    for (int i = 0; i < 2; i++)
    {
        switch (i)
        {
        case 0:
            pkPoints = kFrust1Points;
            pfrustplanes = kcamera2Planes;
            break;
        case 1:
            pkPoints = kFrust2Points;
            pfrustplanes = kcamera1Planes;
            break;
        }
        for (int p = 0; p < 5; p++)
        {
            bool bInside = true;
            for (int q = 0; q < NiFrustumPlanes::MAX_PLANES; q++)
            {
                if (pfrustplanes.m_akCullingPlanes[q].WhichSide(pkPoints[p]) != NiPlane::POSITIVE_SIDE)
                {
                    bInside = false;
                    break;
                }
            }
            if (bInside)
                return true;
        }
    }

    // An edge of one frustum that crosses a plane of the other within the bounds of the remaining planes.
    for (int i = 0; i < 2; i++)
    {
        switch (i)
        {
        case 0:
            pkPoints = kFrust1Points;
            pfrustplanes = kcamera2Planes;
            break;
        case 1:
            pkPoints = kFrust2Points;
            pfrustplanes = kcamera1Planes;
            break;
        }
        for (int e = 0; e < 8; e++)
        {
            const NiPoint3& kPtA = pkPoints[kconnection[e][0]];
            const NiPoint3& kPtB = pkPoints[kconnection[e][1]];
            for (int q = 0; q < NiFrustumPlanes::MAX_PLANES; q++)
            {
                const NiPlane& kPlane = pfrustplanes.m_akCullingPlanes[q];
                int iSideA = kPlane.WhichSide(kPtA);
                int iSideB = kPlane.WhichSide(kPtB);
                if (iSideA != iSideB)
                {
                    float fT = (kPlane.m_kNormal * kPlane.m_fConstant - kPtA).Dot(kPlane.m_kNormal) /
                        (kPtB - kPtA).Dot(kPlane.m_kNormal);
                    NiPoint3 kIntersect = (kPtB - kPtA) * fT + kPtA;
                    if (fT < 0.0f || fT > 1.0f)
                        continue;
                    bool bInside = true;
                    for (int j = 0; j < NiFrustumPlanes::MAX_PLANES; j++)
                    {
                        if (j == q)
                            continue;
                        if (pfrustplanes.m_akCullingPlanes[j].WhichSide(kIntersect) == NiPlane::NEGATIVE_SIDE)
                        {
                            bInside = false;
                            break;
                        }
                    }
                    if (bInside)
                        return true;
                }
                else if (iSideA == NiPlane::NO_SIDE && iSideB == NiPlane::NO_SIDE)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
