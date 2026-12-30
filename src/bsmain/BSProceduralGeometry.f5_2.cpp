// Functions of bsmain/BSProceduralGeometry in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include <math.h>
#include <stdlib.h>
#include <float.h>
#include <new>
#include <DirectXMath.h>
#include "shared/NiColor.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/BSBezierCurve.h"

// @f4 0x141cd94a0  bsmain/BSProceduralGeometry.cpp:354
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSProceduralGeometry_BendableSpline_CreateInstance_BSBezierCurve {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (bases and inline array helpers)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (BSScrapArrayAllocator::QBuffer())
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(BSScrapArrayAllocator::QBuffer())[auiIndex]; }

    void SetAllocSize(uint32_t auiNewSize)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        BSTArrayBase::SetAllocSize(kFunctor, BSScrapArrayAllocator::QAllocSize(), auiNewSize, sizeof(T));
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, BSScrapArrayAllocator::QAllocSize(), sizeof(T));
    }

    template <class Arg0>
    void ConstructItems(uint32_t auiStart, uint32_t auiCount, Arg0 aArg0)
    {
        T* pItem = static_cast<T*>(BSScrapArrayAllocator::QBuffer()) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            new (pItem) T(static_cast<Arg0&&>(aArg0));
            ++pItem;
        }
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
        {
            ConstructItems<const T&>(uiIndex, 1, arItem);
        }
        return uiIndex;
    }
};


class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

    float r, g, b, a;
};

class NiTexture : public NiRefObject
{
};

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI(); virtual void unknown018(); virtual void unknown020(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void unknown140(); virtual void unknown148();
};

class BSTextureSet : public NiObject
{
};

class NiProperty : public NiObject
{
};


class BSGeometry : public NiAVObject
{
public:
    uint64_t unk120, unk128;
    NiPointer<NiProperty> spEffectProperty;   // 0x130
    NiPointer<NiProperty> spShaderProperty;   // 0x138
};

class BSDynamicTriShape : public BSGeometry
{
public:
    void UpdateDynamicPositions(NiPoint3* apPositions, bool abUpdateBound);
};


class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();

    uint32_t uiRefCount;
    NiPoint2 texCoordOffset[2];   // 0x0c
    NiPoint2 texCoordScale[2];    // 0x1c
    uint32_t uiHashKey;           // 0x2c
    uint32_t uiUniqueCode;        // 0x30
    uint32_t unk34;
};

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    uint64_t unk38, unk40;
    NiPointer<NiTexture> spDiffuseTexture;   // 0x48
    NiPointer<NiTexture> spNormalTexture;    // 0x50
    uint64_t unk58, unk60, unk68, unk70;
    NiPointer<BSTextureSet> spTextureSet;    // 0x78
};

class BSShaderProperty : public NiProperty
{
public:
    virtual bool SetupGeometry(BSGeometry* apGeometry);   // slot 0x150

    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);
    void SetFlag(unsigned int auiFlag, bool abSet);

    uint64_t unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050;
    BSShaderMaterial* pMaterial;   // 0x58
    uint64_t unk060, unk068, unk070;
};

class BSLightingShaderProperty : public BSShaderProperty
{
public:
    BSLightingShaderProperty();
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    void LoadTextureSet(unsigned int auiIndex);
    void MakeValidForRendering(BSGeometry* apGeometry);

    uint64_t unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0;
    uint64_t unk0d8, unk0e0;
};

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    BSGrassShaderProperty();

    uint64_t TextureFilename_pData;
    uint32_t TextureClampMode;
    float fWaveRate;   // 0xf4
    uint64_t unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130;
};

__declspec(align(16)) class NiBound
{
public:
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}
    NiBound& operator=(const NiBound& arBound)
    {
        m_kCenter = arBound.m_kCenter;
        m_fRadius = arBound.m_fRadius;
        return *this;
    }
    void ComputeFromData(int aiQuantity, const NiPoint3* apData);

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

class NiGeometryData
{
public:
    template <class T>
    class TPtrAllocation
    {
    public:
        TPtrAllocation() : m_pData(0) {}

        T* m_pData;   // 0x0
    };

    static TPtrAllocation<NiPoint3> AllocateVertices(unsigned int uiCount, unsigned int uiAlign, bool bForce);
    static TPtrAllocation<NiPoint2> AllocateTextures(unsigned int uiCount, unsigned int uiAlign, bool bForce);
    static TPtrAllocation<NiPoint3> AllocateNormals(unsigned int uiCount, unsigned int uiAlign, bool bForce);
    static TPtrAllocation<NiColorA> AllocateColors(unsigned int uiCount, unsigned int uiAlign, bool bForce);
    static void DeallocateVertices(TPtrAllocation<NiPoint3>& kAlloc);
    static void DeallocateTextures(TPtrAllocation<NiPoint2>& kAlloc);
    static void DeallocateNormals(TPtrAllocation<NiPoint3>& kAlloc);
    static void DeallocateColors(TPtrAllocation<NiColorA>& kAlloc);
};


// Q14: stand-in for the object behind the global that builds tri shapes from raw arrays (slot 1)
class IRendererResourceManager
{
public:
    virtual void unknown000();
    virtual BSGeometry* CreateTriShape(unsigned int uiTriangles, unsigned short* pIndices, unsigned int uiVertices,
        NiPoint3* pVertices, NiPoint2* pTextures, void* pSkinData, NiPoint3* pNormals, NiPoint3* pBinormals,
        NiPoint3* pTangents, NiColorA* pColors, void* pBoneWeights, void* pBoneIndices, void* pLandData,
        void* pEyeData, void* pRemap, bool bDynamic);
};

extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern bool BSProceduralGeometry_BendableSpline_bCreateDynamic;
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultSplineMap_m_pObject;
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern const NiColorA NiColorA_WHITE;
extern const float NI_HALF_PI_BSProceduralGeometry;
extern float BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct_uValue_str;
extern __declspec(thread) int etMemContextS;
void MemoryManager_CompactCompactingStore(MemoryManager* apManager);

// Q14: the thread's memory context id, set for the scope and restored after it
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(int aiContext) : iPrevious(etMemContextS) { etMemContextS = aiContext; }
    ~ScopedMemoryContext() { etMemContextS = iPrevious; }

    int iPrevious;
};

// Q14: the engine's clamped arc sine
inline float NiASin(float afValue)
{
    if (afValue > -1.0f)
    {
        if (afValue < 1.0f)
            return asinf(afValue);
        return NI_HALF_PI_BSProceduralGeometry;
    }
    return -NI_HALF_PI_BSProceduralGeometry;
}

// Q14: a rotation about an axis given as a vector
inline void MakeRotation(NiMatrix3& arMatrix, float afAngle, const NiPoint3& arAxis)
{
    arMatrix.MakeRotation(afAngle, arAxis.x, arAxis.y, arAxis.z);
}

// Q14: two points equal within a small tolerance on each axis
static const float fTolerance = 0.0001f;
inline bool PointsClose(const NiPoint3& arA, const NiPoint3& arB)
{
    return fabsf(arA.x - arB.x) < fTolerance && fabsf(arA.y - arB.y) < fTolerance && fabsf(arA.z - arB.z) < fTolerance;
}

namespace BSProceduralGeometry
{
class Geometry
{
public:
    Geometry() : usVertices(0), usTriangles(0), pIndices(0), bOwnsData(true)
    {
    }
    // Q14: the engine's array delete, the counterpart of the array new that made the indices
    static void FreeIndices(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    void Clear()
    {
        if (bOwnsData)
        {
            NiGeometryData::DeallocateVertices(vertAlloc);
            NiGeometryData::DeallocateTextures(textAlloc);
            FreeIndices(pIndices);
            NiGeometryData::DeallocateColors(colorAlloc);
            NiGeometryData::DeallocateNormals(normAlloc);
        }
        vertAlloc.m_pData = 0;
        textAlloc.m_pData = 0;
        pIndices = 0;
        colorAlloc.m_pData = 0;
        normAlloc.m_pData = 0;
        usVertices = 0;
        usTriangles = 0;
        kBound.m_kCenter = NiPoint3::ZERO;
        kBound.m_fRadius = 0.0f;
        bOwnsData = true;
    }
    ~Geometry() { Clear(); }

    unsigned short usVertices;                          // 0x00
    unsigned short usTriangles;                         // 0x02
    NiGeometryData::TPtrAllocation<NiPoint3> vertAlloc;   // 0x08
    NiGeometryData::TPtrAllocation<NiPoint2> textAlloc;   // 0x10
    unsigned short* pIndices;                           // 0x18
    NiGeometryData::TPtrAllocation<NiColorA> colorAlloc;  // 0x20
    NiGeometryData::TPtrAllocation<NiPoint3> normAlloc;   // 0x28
    NiBound kBound;                                     // 0x30
    bool bOwnsData;                                     // 0x40
    bool bHasNormals;                                   // 0x41
};

BSDynamicTriShape* CreateDynamicTriShape(Geometry& arGeometry);

namespace BendableSpline
{
struct GenerationParams
{
    NiPoint3 StartPos;            // 0x00
    NiPoint3 EndPos;              // 0x0c
    float fThickness;             // 0x18
    float fSegmentLength;         // 0x1c
    float fSegmentLengthMult;     // 0x20
    float fSlack;                 // 0x24
    float fFlexibility;           // 0x28
    float fWindSensibility;       // 0x2c
    bool bEndDetached;            // 0x30
    float fNumTiles;              // 0x34
    NiColor Color;                // 0x38
    unsigned short usNumSlices;   // 0x44
    unsigned char ucBendAxis;     // 0x46
    bool bScaleTextureCoords;     // 0x47
};

extern const NiMatrix3 NiMatrix3_IDENTITY;   // the identity matrix
extern const float TWOPI_BSProceduralGeometry;       // two pi
extern unsigned int* NiPoint3_ms_pSqrtTable;   // Q14: table of square root mantissas, indexed by the top eight bits

// Q14: the engine's table-driven reciprocal square root, zero for zero
inline float NiFastInvSqrt(float fValue)
{
    unsigned int uiValue = *&fValue;
    if (uiValue == 0)
        return 0.0f;
    short sExponent = static_cast<short>((uiValue >> 23) - 127);
    uiValue &= 0x7fffff;
    if (sExponent & 1)
        uiValue |= 0x800000;
    sExponent >>= 1;
    uiValue = NiPoint3_ms_pSqrtTable[uiValue >> 16] | ((sExponent + 127) << 23);
    return 1.0f / *&uiValue;
}

// Appends one ring of the tube: its vertices around the segment's middle, the triangles that join it to the ring
// before it, and the normals that point away from the spline.
// @f4-second-body 0x141cdbdd0
void AddSegment(BSScrapArray<NiPoint3>& arVerts, BSScrapArray<NiPoint3>& arNorms, BSScrapArray<unsigned short>& arIndices,
                unsigned short ausNumSlices, float afRadius, float afLength, const NiPoint3& arPrevPos,
                const NiPoint3& arCurPos, const NiMatrix3& arOrientation)
{
    unsigned short usRingSize = ausNumSlices + 1;
    unsigned short usCurRing = usRingSize;   // the first segment adds two rings; the second one starts here
    NiPoint3 center = (arPrevPos + arCurPos) * 0.5f;
    unsigned short usFirstVert = static_cast<unsigned short>(arVerts.size);
    float fAngleStep = TWOPI_BSProceduralGeometry / static_cast<float>(ausNumSlices);
    float fHalfLength = afLength * 0.5f;
    unsigned short usPrevRing;
    if (arVerts.size == 0)
    {
        usPrevRing = 0;
        for (unsigned short i = 0; i < ausNumSlices; ++i)
        {
            float fAngle = static_cast<float>(i) * fAngleStep;
            NiPoint3 vert(sinf(fAngle) * afRadius, cosf(fAngle) * afRadius, fHalfLength);
            arVerts.Add(vert);
        }
        arVerts.Add(arVerts[0]);
    }
    else
    {
        usPrevRing = usFirstVert - usRingSize;
        usCurRing = usFirstVert;
    }

    NiPoint3 firstVert;
    for (unsigned short i = 0; i < ausNumSlices; ++i)
    {
        float fAngle = static_cast<float>(i) * fAngleStep;
        NiPoint3 vert(sinf(fAngle) * afRadius, cosf(fAngle) * afRadius, -fHalfLength);
        arVerts.Add(vert);
        if (i == 0)
            firstVert = vert;
    }
    arVerts.Add(firstVert);

    for (unsigned short i = 0; i < ausNumSlices; ++i)
    {
        unsigned short usCur = usCurRing + i;
        unsigned short usPrev = usPrevRing + i;
        unsigned short usNextCur = usCur + 1;
        unsigned short usNextPrev = usPrev + 1;
        arIndices.Add(usCur);
        arIndices.Add(usPrev);
        arIndices.Add(usNextCur);
        arIndices.Add(usNextPrev);
        arIndices.Add(usNextCur);
        arIndices.Add(usPrev);
    }

    if (&arOrientation != &NiMatrix3_IDENTITY)
    {
        for (unsigned short i = usFirstVert; i < arVerts.size; ++i)
            arVerts[i] = arOrientation * arVerts[i];
    }

    for (unsigned short i = usFirstVert; i < arVerts.size; ++i)
    {
        arVerts[i] += center;
        NiPoint3 normal = arVerts[i];
        if (i > ausNumSlices)
            normal -= arCurPos;
        else
            normal -= arPrevPos;
        normal *= NiFastInvSqrt(normal.Dot(normal));
        arNorms.Add(normal);
    }
}

// src: PC_PDB_2019 0x141cd94a0
void CreateInstance(NiNode* apParent, const GenerationParams& arParams, const BSBezierCurve& arCurve,
                    BSTextureSet* apTextureSet, bool aGeneratePositionData, bool aForceAnimatedSpline)
{
    ScopedMemoryContext memoryContext(45);
    if (arParams.StartPos == arParams.EndPos)
        return;

    NiPoint3 direction = NiPoint3::UNIT_Z;
    float fRadius = arParams.fThickness * 0.5f;
    bool bAnimated = arParams.fWindSensibility > 0.0f;
    float fLength = arCurve.QApproximateLength();
    float fSegmentLength = arParams.fSegmentLength > 0.0f ? arParams.fSegmentLength : BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct_uValue_str * fLength;
    float fSegments = fLength / fSegmentLength;
    unsigned short usSegments = static_cast<unsigned short>(fSegments);
    if (arParams.fSegmentLengthMult > 1.0f)
        usSegments = static_cast<unsigned short>(logf((fSegments + 1.0f) * arParams.fSegmentLengthMult - fSegments) /
                                                 logf(arParams.fSegmentLengthMult));
    NiPoint3 delta = arParams.EndPos - arParams.StartPos;
    // Q14: the squared length as its ground part plus the height
    float fSqrLength = delta.SqrXYLength() + delta.z * delta.z;
    float fDeltaLength = delta.Length();
    if (usSegments < 8)
    {
        usSegments = 8;
        fSegmentLength = fLength * 0.125f;
    }

    NiPoint3 curPos = arParams.StartPos;
    float fDistance = fSegmentLength;
    bool bDone = false;
    BSScrapArray<NiPoint3> pvertsA;
    BSScrapArray<float> pdistancesA;
    BSScrapArray<NiPoint3> pnormsA;
    BSScrapArray<unsigned short> ptriIndicesA;
    unsigned short usRingSize = arParams.usNumSlices + 1;
    unsigned short usNumVerts = static_cast<unsigned short>((usSegments + 1) * usRingSize);
    pvertsA.SetAllocSize(usNumVerts);
    pnormsA.SetAllocSize(usNumVerts);
    pdistancesA.SetAllocSize(usNumVerts);
    ptriIndicesA.SetAllocSize(usSegments * arParams.usNumSlices * 6);

    do
    {
        NiPoint3 prevPos = curPos;
        if (fDistance + 0.001f >= fLength)
        {
            curPos = arParams.EndPos;
            bDone = true;
        }
        else
        {
            arCurve.GetPositionAtDistance(fDistance, curPos);
            fDistance += fSegmentLength;
            fSegmentLength *= arParams.fSegmentLengthMult;
        }
        NiPoint3 curSegment = curPos - prevPos;
        if (arParams.ucBendAxis < 0xFF)
            (&curSegment.x)[arParams.ucBendAxis] = 0.0f;
        float fSegLength = curSegment.Length();
        curSegment.Unitize();

        NiMatrix3 curOrientation;
        if (!PointsClose(direction, curSegment) && !PointsClose(direction, -curSegment) && fSegLength > 0.0f)
        {
            NiPoint3 axis = direction.Cross(curSegment);
            float fAngle = axis.UnitizeGetLength();
            if (curSegment.z <= 0.0f)
                fAngle = NiASin(fAngle);
            else
                fAngle = 3.14159265f - NiASin(fAngle);
            MakeRotation(curOrientation, fAngle, axis);
        }
        else
        {
            _mm_store_ps(curOrientation.m_pEntry[0].m_pt, DirectX::g_XMIdentityR0);
            _mm_store_ps(curOrientation.m_pEntry[1].m_pt, DirectX::g_XMIdentityR1);
            _mm_store_ps(curOrientation.m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
        }
        AddSegment(pvertsA, pnormsA, ptriIndicesA, arParams.usNumSlices, fRadius, fSegLength, prevPos, curPos,
                   curOrientation);
    } while (!bDone);

    int iNumVerts = static_cast<unsigned short>(pvertsA.size);
    NiGeometryData::TPtrAllocation<NiPoint3> vertAlloc = NiGeometryData::AllocateVertices(iNumVerts, 4, false);
    NiGeometryData::TPtrAllocation<NiPoint2> textAlloc = NiGeometryData::AllocateTextures(iNumVerts, 4, false);
    NiGeometryData::TPtrAllocation<NiPoint3> normAlloc = NiGeometryData::AllocateNormals(iNumVerts * 3, 4, false);
    NiGeometryData::TPtrAllocation<NiColorA> colorAlloc = NiGeometryData::AllocateColors(iNumVerts, 4, false);
    if (!vertAlloc.m_pData || !colorAlloc.m_pData || !textAlloc.m_pData || !normAlloc.m_pData)
    {
        MemoryManager_CompactCompactingStore(&MemoryManager::Instance());
        if (!vertAlloc.m_pData)
            vertAlloc = NiGeometryData::AllocateVertices(iNumVerts, 4, false);
        if (!colorAlloc.m_pData)
            colorAlloc = NiGeometryData::AllocateColors(iNumVerts, 4, false);
        if (!textAlloc.m_pData)
            textAlloc = NiGeometryData::AllocateTextures(iNumVerts, 4, false);
        if (!normAlloc.m_pData)
            normAlloc = NiGeometryData::AllocateNormals(iNumVerts * 3, 4, false);
    }

    if (vertAlloc.m_pData && colorAlloc.m_pData && textAlloc.m_pData && normAlloc.m_pData)
    {
        Geometry resources;
        unsigned short* pIndices = new unsigned short[ptriIndicesA.size];
        resources.usVertices = static_cast<unsigned short>(pvertsA.size);
        resources.usTriangles = static_cast<unsigned short>(ptriIndicesA.size / 3);
        resources.vertAlloc = vertAlloc;
        resources.textAlloc = textAlloc;
        resources.pIndices = pIndices;
        resources.colorAlloc = colorAlloc;
        resources.normAlloc = normAlloc;
        // Q14: the loops below fill the arrays through their own copies of the handles
        NiGeometryData::TPtrAllocation<NiPoint3> verts = vertAlloc;
        NiGeometryData::TPtrAllocation<NiPoint2> texts = textAlloc;
        NiGeometryData::TPtrAllocation<NiColorA> colors = colorAlloc;
        NiGeometryData::TPtrAllocation<NiPoint3> norms = normAlloc;
        resources.bHasNormals = true;

        NiColorA vertexColor(arParams.Color.r, arParams.Color.g, arParams.Color.b, 1.0f);
        if (apTextureSet)
            vertexColor = NiColorA_WHITE;

        float fMinDistance = FLT_MAX;
        float fMaxDistance = -FLT_MAX;
        for (unsigned short i = 0; i < iNumVerts; ++i)
        {
            float fT = (pvertsA[i] - arParams.StartPos).Dot(delta) / fSqrLength;
            if (fT > 1.0f)
                fT = 1.0f;
            else if (fT < 0.0f)
                fT = 0.0f;
            if (!arParams.bEndDetached)
            {
                NiPoint3 curvePos = arCurve.GetPosition(fT);
                NiPoint3 offset = curvePos.Cross(delta);
                // Q14: the length is written out
                fT = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z) / fDeltaLength;
            }
            vertexColor.a = fT;
            colors.m_pData[i] = vertexColor;
            if (fT > fMaxDistance)
                fMaxDistance = fT;
            else if (fT < fMinDistance)
                fMinDistance = fT;
        }

        for (unsigned int i = 0; i < ptriIndicesA.size; ++i)
            pIndices[i] = ptriIndicesA[i];

        float fRange = fMaxDistance - fMinDistance;
        float fScale = arParams.fSlack * arParams.fWindSensibility / arParams.fThickness;
        for (unsigned short i = 0; i < iNumVerts; ++i)
        {
            verts.m_pData[i] = pvertsA[i];
            NiPoint2 texCoords;
            texCoords.x = 0.0f;
            if (i > arParams.usNumSlices)
            {
                div_t ring = div(i, usRingSize);
                if (arParams.bScaleTextureCoords)
                    texCoords.x = static_cast<float>(static_cast<unsigned short>(ring.quot)) / static_cast<float>(usSegments);
                else
                    texCoords.x = static_cast<float>(static_cast<unsigned short>(ring.quot));
                texCoords.y = static_cast<float>(ring.rem) / static_cast<float>(arParams.usNumSlices);
            }
            else
            {
                texCoords.y = static_cast<float>(i) / static_cast<float>(arParams.usNumSlices);
            }
            texts.m_pData[i] = texCoords;
            if (!bAnimated && !aForceAnimatedSpline)
            {
                colors.m_pData[i] = NiColorA(arParams.Color.r, arParams.Color.g, arParams.Color.b, 1.0f);
            }
            else
            {
                colors.m_pData[i].a = (colors.m_pData[i].a - fMinDistance) * fScale / fRange;
            }
            norms.m_pData[i] = pnormsA[i];
        }

        NiBound splineBound;
        splineBound.ComputeFromData(iNumVerts, verts.m_pData);
        resources.kBound = splineBound;

        NiPoint3* pBinormals = norms.m_pData + static_cast<unsigned short>(pvertsA.size);
        NiPoint3* pTangents = norms.m_pData + static_cast<unsigned short>(2 * pvertsA.size);
        for (unsigned short i = 0; i < iNumVerts; ++i)
        {
            NiPoint3& binormal = pBinormals[i];
            NiPoint3 nextPos;
            NiPoint3 lastPos;
            if (i >= usRingSize)
            {
                nextPos = verts.m_pData[i];
                lastPos = verts.m_pData[i - usRingSize];
            }
            else
            {
                lastPos = verts.m_pData[i];
                nextPos = verts.m_pData[i + usRingSize];
            }
            // Q14: the direction from the top of the function is used again for the edge
            direction = nextPos - lastPos;
            pTangents[i] = direction;
            binormal = norms.m_pData[i].Cross(direction);
            pTangents[i].Unitize();
            binormal.Unitize();
        }

        BSGeometry* pShape;
        if (BSProceduralGeometry_BendableSpline_bCreateDynamic)
        {
            pShape = CreateDynamicTriShape(resources);
            static_cast<BSDynamicTriShape*>(pShape)->UpdateDynamicPositions(verts.m_pData, true);
        }
        else
        {
            ScopedMemoryContext shapeContext(45);
            NiPoint3* pShapeNormals = 0;
            NiPoint3* pShapeBinormals = 0;
            NiPoint3* pShapeTangents = 0;
            if (resources.bHasNormals)
            {
                pShapeNormals = resources.normAlloc.m_pData;
                pShapeBinormals = pShapeNormals + resources.usVertices;
                pShapeTangents = pShapeNormals + 2 * resources.usVertices;
            }
            pShape = IRendererResourceManager_pInstance->CreateTriShape(resources.usTriangles, resources.pIndices, resources.usVertices,
                                                   resources.vertAlloc.m_pData, resources.textAlloc.m_pData, 0,
                                                   pShapeNormals, pShapeBinormals, pShapeTangents,
                                                   resources.colorAlloc.m_pData, 0, 0, 0, 0, 0, false);
        }
        apParent->AttachChild(pShape, true);

        BSLightingShaderProperty* pShader;
        if (!bAnimated && !aForceAnimatedSpline)
            pShader = new BSLightingShaderProperty;
        else
            pShader = new BSGrassShaderProperty;
        if (pShader)
        {
            if (!pShader->pMaterial->uiUniqueCode)
                pShader->SetMaterial(pShader->pMaterial, true);
            BSLightingShaderMaterialBase* pMaterial = static_cast<BSLightingShaderMaterialBase*>(pShader->pMaterial);
            if (apTextureSet)
            {
                pMaterial->spTextureSet = apTextureSet;
                pShader->LoadTextureSet(0);
            }
            else
            {
                pMaterial->spDiffuseTexture = BSGraphics_gState_pDefaultSplineMap_m_pObject;
                pMaterial->spNormalTexture = BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
            }
            NiPoint2 texCoordScaleC(arParams.fNumTiles, 1.0f);
            pShader->pMaterial->texCoordScale[0] = texCoordScaleC;
            pShader->pMaterial->texCoordScale[1] = texCoordScaleC;
            pShader->SetFlag(37, true);
            pShader->SetFlag(9, true);
            if (bAnimated || aForceAnimatedSpline)
            {
                pShader->SetFlag(60, true);
                pShader->SetFlag(61, true);
                static_cast<BSGrassShaderProperty*>(pShader)->fWaveRate = arParams.fFlexibility;
            }
            pShader->MakeValidForRendering(pShape);
            pShader->SetupGeometry(pShape);
            pShape->spShaderProperty = pShader;
        }
    }
    else
    {
        NiGeometryData::DeallocateVertices(vertAlloc);
        NiGeometryData::DeallocateColors(colorAlloc);
        NiGeometryData::DeallocateTextures(textAlloc);
        NiGeometryData::DeallocateNormals(normAlloc);
    }
}

} // namespace BendableSpline
} // namespace BSProceduralGeometry
}   // namespace ns_BSProceduralGeometry_BendableSpline_CreateInstance_BSBezierCurve
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
