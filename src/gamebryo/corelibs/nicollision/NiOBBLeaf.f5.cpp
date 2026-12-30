// Functions of gamebryo/corelibs/nicollision/NiOBBLeaf in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiTransform.h"

// @f4 0x141c05430  gamebryo/corelibs/nicollision/NiOBBLeaf.cpp:30
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiOBBRoot;


class NiOBBox {
public:
    // src: Gamebryo 2.6 NiCollision/NiOBBox.inl
    NiPoint3& GetCenter() { return m_center; }
    NiPoint3* GetBasis() { return m_basis; }
    float* GetExtent() { return m_extent; }
    void SetRoot(NiOBBRoot* pRoot) { m_pRoot = pRoot; }
    void Transform(const NiTransform& kTransform);
    NiPoint3 m_center;
    NiPoint3 m_basis[3];
    float m_extent[3];
    NiPoint3 m_wCenter;
    NiPoint3 m_wBasis[3];
    float m_wExtent[3];
    NiOBBRoot* m_pRoot;
};

class NiOBBNode {
public:
    virtual ~NiOBBNode();
protected:
    NiOBBNode();
public:
    NiOBBox m_box;
    NiOBBNode* m_pLeft;
    NiOBBNode* m_pRight;
    unsigned int m_uiChangeStamp;
};

// src: PC_PDB_2019 0x141c05430, Gamebryo 3.2 NiOBBLeaf.cpp:25
class NiOBBLeaf : public NiOBBNode {
public:
    NiOBBLeaf(NiOBBRoot* pkRoot, const unsigned short* pusTriList, const NiPoint3* pkVertex,
        const NiPoint3* pkWorldVertex, unsigned short usTriangle);
    const NiPoint3* m_pWorldVertex[3];
};

// src: fnv_decomp (CC0) src\gamebryo2.2\corelibs\nicollision\niobbleaf.cpp:1184
NiOBBLeaf::NiOBBLeaf(NiOBBRoot* pRoot, const unsigned short* pTriList, const NiPoint3* pVertex,
    const NiPoint3* pWVertex, unsigned short usTriangle)
{
    m_pLeft = 0;
    m_pRight = 0;
    unsigned short usStart = 3 * usTriangle;
    unsigned short usIndex = pTriList[usStart];
    m_pWorldVertex[0] = &pWVertex[usIndex];
    const NiPoint3& kV0 = pVertex[usIndex];
    usStart++;
    usIndex = pTriList[usStart];
    m_pWorldVertex[1] = &pWVertex[usIndex];
    const NiPoint3& kV1 = pVertex[usIndex];
    usStart++;
    usIndex = pTriList[usStart];
    m_pWorldVertex[2] = &pWVertex[usIndex];
    const NiPoint3& kV2 = pVertex[usIndex];

    NiPoint3& kCenter = m_box.GetCenter();
    NiPoint3* akAxis = m_box.GetBasis();
    float* extent = m_box.GetExtent();
    kCenter = kV0;
    kCenter += kV1;
    kCenter += kV2;
    kCenter *= 1.0f / 3.0f;

    akAxis[0] = kV1;
    akAxis[0] -= kV0;
    akAxis[0].Unitize();
    akAxis[1] = kV2;
    akAxis[1] -= kV0;
    float fProj = akAxis[0] * akAxis[1];
    NiPoint3 kProj = akAxis[0];
    kProj *= fProj;
    akAxis[1] -= kProj;
    akAxis[1].Unitize();
    akAxis[2] = akAxis[0].Cross(akAxis[1]);

    NiPoint3 kMin(0.0f, 0.0f, 0.0f);
    NiPoint3 kMax(0.0f, 0.0f, 0.0f);
    NiPoint3 kDiff;
    {
        kDiff = kV0;
        kDiff -= kCenter;
        float fX = akAxis[0] * kDiff;
        float fY = akAxis[1] * kDiff;
        float fZ = akAxis[2] * kDiff;
        if (fX < kMin.x) kMin.x = fX; else if (fX > kMax.x) kMax.x = fX;
        if (fY < kMin.y) kMin.y = fY; else if (fY > kMax.y) kMax.y = fY;
        if (fZ < kMin.z) kMin.z = fZ; else if (fZ > kMax.z) kMax.z = fZ;
    }
    {
        kDiff = kV1;
        kDiff -= kCenter;
        float fX = akAxis[0] * kDiff;
        float fY = akAxis[1] * kDiff;
        float fZ = akAxis[2] * kDiff;
        if (fX < kMin.x) kMin.x = fX; else if (fX > kMax.x) kMax.x = fX;
        if (fY < kMin.y) kMin.y = fY; else if (fY > kMax.y) kMax.y = fY;
        if (fZ < kMin.z) kMin.z = fZ; else if (fZ > kMax.z) kMax.z = fZ;
    }
    {
        kDiff = kV2;
        kDiff -= kCenter;
        float fX = akAxis[0] * kDiff;
        float fY = akAxis[1] * kDiff;
        float fZ = akAxis[2] * kDiff;
        if (fX < kMin.x) kMin.x = fX; else if (fX > kMax.x) kMax.x = fX;
        if (fY < kMin.y) kMin.y = fY; else if (fY > kMax.y) kMax.y = fY;
        if (fZ < kMin.z) kMin.z = fZ; else if (fZ > kMax.z) kMax.z = fZ;
    }
    NiPoint3 kRadius = kMax;
    kRadius -= kMin;
    kRadius *= 0.5f;
    extent[0] = kRadius.x;
    extent[1] = kRadius.y;
    extent[2] = kRadius.z;
    NiPoint3 kMid = kMax;
    kMid += kMin;
    kMid *= 0.5f;
    kProj = akAxis[1];
    kProj *= kMid.y;
    kCenter = akAxis[0];
    kCenter *= kMid.x;
    kCenter += kProj;
    kProj = akAxis[2];
    kProj *= kMid.z;
    kCenter += kProj;

    NiTransform I;
    // Q14: NiTransform default constructor 0x14001f640, not declared by the shared header.
    I.m_fScale = 1.0f;
    I.MakeIdentity();
    m_box.Transform(I);
    m_box.SetRoot(pRoot);
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
