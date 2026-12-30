#define NDEBUG
#define NIPOINT4_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <new>

class ScrapHeap {
public:
    void *Allocate(unsigned __int64 aSize, unsigned __int64 aAlignment);
    void Deallocate(void *apMem);
};

template <class T> struct ScrapBuffer {
    T *pPtr;
    ScrapBuffer(unsigned __int64 aSize) {
        pPtr = static_cast<T *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(aSize, 16));
    }
    ~ScrapBuffer() {
        MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pPtr);
    }
    operator T *() const { return pPtr; }
};

class NiTexture : public NiRefObject {};

namespace BSResource {
enum ErrorCode { E_NONE = 0 };

template <class T> class EntryDB {};

template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs {};
};

template <class T, class Args> class Entry {
public:
    unsigned char pad00[0x0c];
    unsigned int uiFlags; // 0x0c
    unsigned char pad10[0x10];
    T spData;             // 0x20
};

template <class TEntry, class TDB> class RHandleType {
public:
    TEntry *pEntry;
};
} // namespace BSResource

namespace BSTextureDB {
struct DBTraits {};
typedef BSResource::RHandleType<
    BSResource::Entry<
        NiPointer<NiTexture>,
        BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
    BSResource::EntryDB<DBTraits> >
    TextureHandle;
BSResource::ErrorCode WaitFor(const TextureHandle &arHandle, bool abFlush);
} // namespace BSTextureDB

namespace BSSkin {
class Instance;
}

class BSGeometrySegmentData : public NiRefObject {
public:
    void CopyFrom(const BSGeometrySegmentData &arOther);
    void SetAllSegmentsEmpty(unsigned int auiSegmentIndex);
    void SetSegmentData(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex,
                        unsigned int auiStartIndex, unsigned int auiNumPrimitives);
    void SetSegmentEmpty(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex);
    void UpdateDrawData();
    void EnableAllSegments();
    bool GetSegmentEnabled(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;
    unsigned int GetSubSegmentCount(unsigned int auiSegmentIndex) const;
    bool GetSegmentEmpty(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    unsigned char pad10[0x1c];
    unsigned int uiNumSegments;   // 0x2c
    unsigned int uiPad30;         // 0x30
    unsigned int uiNumPrimitives; // 0x34
    unsigned char pad38[0x05];
    unsigned int GetNumSegmentsInline() const { return bSingleSegment ? 1u : uiNumSegments; }
    bool bSingleSegment;          // 0x3d
};

// @f4-second-body 0x140043820
unsigned int BSGeometrySegmentData_GetNumSegments(const BSGeometrySegmentData *self) { return self->bSingleSegment ? 1 : self->uiNumSegments; }

class NiObjectNET : public NiRefObject {
protected:
    NiObjectNET();
public:
    unsigned char pad10[0x18];
};

extern void NiObjectNET_SetName(NiObjectNET *self, const BSFixedString *amName);
extern BSFixedString FixedStrings_strDecal;

class NiProperty : public NiObjectNET {};

template <class T, class Owner> struct NiTFlags {
    T flags;
    NiTFlags() {}
    explicit NiTFlags(T v) : flags(v) {}
};

class NiAlphaProperty : public NiProperty {
public:
    virtual ~NiAlphaProperty();
    NiAlphaProperty() : flags(0xEC), ucThreshold(0) {}
    NiTFlags<unsigned short, NiProperty> flags; // 0x28
    unsigned char ucThreshold;                  // 0x2a
};

class BSShaderMaterial {
public:
    virtual ~BSShaderMaterial();
    unsigned char pad08[0x50];
};

class BSEffectShaderMaterial : public BSShaderMaterial {
public:
    BSEffectShaderMaterial();
    virtual ~BSEffectShaderMaterial();
    NiPointer<NiTexture> spBaseTexture; // 0x58
    unsigned char pad60[0x54];
    unsigned char ucEffectClampMode;    // 0xb4
    unsigned char padb5[0x03];
};

class BSGeometry;

class BSShaderProperty : public NiProperty {
public:
    virtual void GetRTTI(); virtual void Slot03(); virtual void Slot04(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void Type(); virtual void Update();
    virtual void SetupGeometry(BSGeometry *apGeometry);

    void SetFlag(unsigned int aiFlag, bool abSetFlag);
    void SetMaterial(BSShaderMaterial *apMaterial, bool abUnique);

    unsigned char pad28[0x30];
    BSEffectShaderMaterial *pMaterial; // 0x58
    unsigned char pad60[0x28];
};

class BSEffectShaderProperty : public BSShaderProperty {
public:
    BSEffectShaderProperty();
};

class NiCamera;
class NiUpdateData {
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
    float fTime;                  // 0x00
    NiCamera* pCamera;                // 0x08
    unsigned int uiFlags;         // 0x10
    unsigned int uiRenderObjects; // 0x14
    unsigned int uiFadeNodeDepth; // 0x18
};

class NiAVObject : public NiObjectNET {
public:
    void Update(NiUpdateData &arData);
    unsigned char pad28[0x48];
    NiTransform m_local; // 0x70
    unsigned char padb0[0x80];
};

class NiNode : public NiAVObject {};
class BSTriShape;
class BSSubIndexTriShape;

namespace BSGraphics {
class IndexBuffer;
class VertexBuffer;
class TriShape;
class StructuredBuffer;

class TriShapeDataAccess {
public:
    void *pBuffer;              // 0x00
    unsigned char pad08[0x18];
    unsigned int uiIndexOffset; // 0x20
    unsigned int uiPad24;       // 0x24
    void *pVertexData;          // 0x28
    unsigned short *pIndexData; // 0x30

    unsigned short *GetIndices() const {
        if (pBuffer)
            return reinterpret_cast<unsigned short *>(static_cast<char *>(pVertexData) + uiIndexOffset);
        return pIndexData;
    }
};

class Renderer {
public:
    TriShapeDataAccess *GetTriShapeDataAccess(IndexBuffer *apIB, bool abWaitUntilReady);
    VertexBuffer *CreateVertexBuffer(unsigned int &auiDataSize, void *apData,
                                     unsigned int auiStride, unsigned __int64 auiVertexDesc);
    TriShape *CreateTriShape(VertexBuffer *apVertexBuffer, unsigned __int64 auiVertexDesc,
                             unsigned short *apIndices, unsigned int auiIndexCount);
    void DecRef(VertexBuffer *apVB);
    void ReleaseTriShapeDataAccess(TriShapeDataAccess *apTSDA);
    void DecRef(StructuredBuffer *apBuffer);
};

extern Renderer gRenderer;

namespace Utility {
TriShapeDataAccess *GetTriShapeDataAccess(class BSTriShape *apTriShape, bool abWaitUntilReady);
void ApplySkinningToGeometry(class BSTriShape *apTriShape, __m128 *apVerticesOut,
                             __m128 *apNormalsOut, TriShapeDataAccess *apTriShapeDataAccess);
} // namespace Utility
} // namespace BSGraphics

class BSGeometry : public NiAVObject {
public:
    virtual void GetRTTI(); virtual void Slot03(); virtual void Slot04(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape(); // +0x68 (slot 13)
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp();
    virtual void AttachProperty(NiAlphaProperty *apProp); // +0x150 (slot 42)
    virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms();
    virtual void PreAttachUpdate(); virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void UpdatePropertyControllers();
    virtual BSGeometrySegmentData *GetSegmentData() const; // +0x1d8 (slot 59)
    virtual void SetSegmentData();
    virtual BSGraphics::IndexBuffer *GetCustomIndexBuffer() const; // +0x1e8 (slot 61)

    unsigned __int64 GetVertexDesc() const;
    void SetSkinInstance(BSSkin::Instance *apSkinInstance);

    unsigned char pad130[0x08];
    NiPointer<BSShaderProperty> spShaderProperty; // 0x138
    BSSkin::Instance *pSkinInstance;              // 0x140
    unsigned char pad148[0x08];
    unsigned __int64 uiVertexDesc;                // 0x150
    unsigned char pad158[0x08];
};

class BSTriShape : public BSGeometry {
public:
    unsigned int uiNumTriangles; // 0x160
    unsigned short usNumVertices; // 0x164
    unsigned char pad166[0x1a];
};

class BSSubIndexTriShape : public BSTriShape {
public:
    BSSubIndexTriShape(void *apTriShape, unsigned __int64 auiVertexDesc,
                       unsigned int auiNumTriangles, unsigned int auiNumVertices,
                       unsigned int auiNumSegments);
    void AdjustSegmentData(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex,
                           unsigned int auiNumPrimitives, bool abDisableAllOtherSegments);

    unsigned int uiCustomIndexCount; // 0x180
    unsigned char pad184[0x0c];
};

extern void _NiAlignedFree(void *pvMem);

struct SkinnedDecalCSData {
    ~SkinnedDecalCSData() {
        BSGraphics::gRenderer.DecRef(pBuf0);
        _NiAlignedFree(pMem0);
        BSGraphics::gRenderer.DecRef(pBuf1);
        _NiAlignedFree(pMem1);
        BSGraphics::gRenderer.DecRef(pBuf2);
        _NiAlignedFree(pMem2);
    }
    unsigned char pad00[0x18];
    void *pMem0;                             // 0x18
    void *pMem1;                             // 0x20
    void *pMem2;                             // 0x28
    BSGraphics::StructuredBuffer *pBuf0;     // 0x30
    BSGraphics::StructuredBuffer *pBuf1;     // 0x38
    BSGraphics::StructuredBuffer *pBuf2;     // 0x40
};


struct DecalSegmentEntry {
    unsigned char ucPad0;
    unsigned char ucSubSegment;
    unsigned char ucSegment;
    unsigned char ucPad3;
};

class BSTempEffect {
public:
    virtual ~BSTempEffect();
    unsigned char pad08[0x28];
};

class BSTempEffectGeometryDecal;

struct AddVertLambda {
    unsigned short **ppoldToNewIndexMapping;
    unsigned short **ppdecalIndices;
    unsigned int *puidecalindexcount;
    void **ppdecalVerts;
    unsigned short *puicurrindex;
    unsigned int *puipackedstride;
    void **ppvertices;
    unsigned int *puistride;
    unsigned int *puiuvoffset;
    BSTempEffectGeometryDecal *pThis;
    __m128 **ppprojverts;
};

class GeometryDecalLambda {
public:
    BSGeometrySegmentData **ppsegdata;
    unsigned short **ppindices;
    __m128 **ppskinnedverts;
    __m128 *pxmprojvec;
    __m128 **ppprojverts;
    AddVertLambda *paddvertfn;
    DecalSegmentEntry **ppdecalSegments;
    unsigned int *psegmentcount;

    void operator()(unsigned int auiSegment, unsigned int auiSubSegment) const;
};

class BSTempEffectGeometryDecal : public BSTempEffect {
public:
    void GetXMProjection(DirectX::XMMATRIX &aOutModelToProj, __m128 &aOutProjVec, __m128 &aOutProjVecNeg);
    void DecalProjection();

    SkinnedDecalCSData *pCSData;                // 0x30
    BSTextureDB::TextureHandle hBaseTexture;    // 0x38
    NiPointer<BSGeometry> spDecalGeometry;      // 0x40
    NiPointer<BSTriShape> spGeometry;           // 0x48
    unsigned short *pOldIndex;                  // 0x50
    NiPointer<NiNode> spParent;                 // 0x58
    NiPointer<NiNode> spDecalParent;            // 0x60
    unsigned char pad68[0x08];
    NiMatrix3 kProjection;                      // 0x70
    NiPoint3 pOrigin;                           // 0xa0
    NiPoint3 pVector;                           // 0xac
    float fScale;                               // 0xb8
    int iNumVerts;                              // 0xbc
    unsigned int iBodyParts;                    // 0xc0
    float fDecalRotation;                       // 0xc4
    unsigned char SubTex;                       // 0xc8
    bool bDecalLoaded;                          // 0xc9
    bool bFading;                               // 0xca
};

// src: PC_PDB_2019 0x140730de0
void BSTempEffectGeometryDecal::DecalProjection() {
    unsigned int uiNumVerts = spGeometry->usNumVertices;
    unsigned int uiNumTris = spGeometry->uiNumTriangles;
    unsigned __int64 uiVertexDesc = spGeometry->GetVertexDesc();

    unsigned int uistride = static_cast<unsigned int>((spGeometry->uiVertexDesc << 2) & 0x3C);
    unsigned int uipackedstride = uistride;
    unsigned int uiuvoffset = static_cast<unsigned int>((spGeometry->uiVertexDesc >> 6) & 0x3C);
    bool bHasNormals = (uiVertexDesc & 0x200800000000000ULL) != 0;

    ScrapBuffer<__m128> pskinnedverts(static_cast<unsigned __int64>(uiNumVerts) * 16);
    ScrapBuffer<__m128> pskinnednormals(static_cast<unsigned __int64>(uiNumVerts) * 16);

    BSGraphics::TriShapeDataAccess *pTSDA = BSGraphics::Utility::GetTriShapeDataAccess(spGeometry, true);
    BSGraphics::Utility::ApplySkinningToGeometry(spGeometry, pskinnedverts, pskinnednormals, pTSDA);

    DirectX::XMMATRIX xmmodelToProjMat;
    __m128 xmprojvecneg; // Q14: declared before xmprojvec to match [rbp+0xe0]/[rbp+0xd0] stack slot order
    __m128 xmprojvec;
    GetXMProjection(xmmodelToProjMat, xmprojvec, xmprojvecneg);

    ScrapBuffer<__m128> pprojverts(static_cast<unsigned __int64>(uiNumVerts) * 16);

    if (bHasNormals) {
        if (uiNumVerts) {
            // Q14: hoist matrix rows (as in DirectXMath XMVector3TransformStream), use byte-offset + countdown do-while for loop block layout and preheader schedule
            DirectX::XMVECTOR r3 = xmmodelToProjMat.r[3];
            DirectX::XMVECTOR r2 = xmmodelToProjMat.r[2];
            DirectX::XMVECTOR r1 = xmmodelToProjMat.r[1];
            DirectX::XMVECTOR r0 = xmmodelToProjMat.r[0];
            DirectX::XMVECTOR vn = xmprojvecneg;
            unsigned __int64 uiOff = 0;
            unsigned __int64 uiCount = uiNumVerts;
            do {
                DirectX::XMVECTOR v = *reinterpret_cast<const __m128 *>(reinterpret_cast<const char *>(pskinnedverts.pPtr) + uiOff);
                DirectX::XMVECTOR res = _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1,1,1,1)), r1);
                res = _mm_add_ps(res, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0,0,0,0)), r0));
                res = _mm_add_ps(res, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2,2,2,2)), r2));
                res = _mm_add_ps(res, r3);
                DirectX::XMVECTOR n = *reinterpret_cast<const __m128 *>(reinterpret_cast<const char *>(pskinnednormals.pPtr) + uiOff);
                float fDot = DirectX::XMVectorGetX(DirectX::XMVector3Dot(n, vn));
                *reinterpret_cast<__m128 *>(reinterpret_cast<char *>(pprojverts.pPtr) + uiOff) = DirectX::XMVectorSetZ(res, fDot);
                uiOff += 16;
            } while (--uiCount);
        }
    } else {
        if (uiNumVerts) {
            // Q14: hoist 1.0f before matrix rows and use explicit _mm_move_ss/byte-offset/countdown to match preheader schedule and r12/r14 coloring
            DirectX::XMVECTOR vOne = _mm_set_ss(1.0f);
            DirectX::XMVECTOR r3 = xmmodelToProjMat.r[3];
            DirectX::XMVECTOR r2 = xmmodelToProjMat.r[2];
            DirectX::XMVECTOR r1 = xmmodelToProjMat.r[1];
            DirectX::XMVECTOR r0 = xmmodelToProjMat.r[0];
            unsigned __int64 uiOff = 0;
            unsigned __int64 uiCount = uiNumVerts;
            do {
                DirectX::XMVECTOR v = *reinterpret_cast<const __m128 *>(reinterpret_cast<const char *>(pskinnedverts.pPtr) + uiOff);
                DirectX::XMVECTOR res = _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1,1,1,1)), r1);
                res = _mm_add_ps(res, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0,0,0,0)), r0));
                res = _mm_add_ps(res, _mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2,2,2,2)), r2));
                res = _mm_add_ps(res, r3);
                res = _mm_shuffle_ps(res, res, _MM_SHUFFLE(3, 0, 1, 2));
                res = _mm_move_ss(res, vOne);
                res = _mm_shuffle_ps(res, res, _MM_SHUFFLE(3, 0, 1, 2));
                *reinterpret_cast<__m128 *>(reinterpret_cast<char *>(pprojverts.pPtr) + uiOff) = res;
                uiOff += 16;
            } while (--uiCount);
        }
    }

    void *pvertices = pTSDA->pVertexData;
    unsigned short *pindices = 0;

    BSGraphics::IndexBuffer *pCustomIB = spGeometry->GetCustomIndexBuffer();
    BSSubIndexTriShape *pSubIndex = spGeometry->IsSubIndexTriShape();
    BSGraphics::TriShapeDataAccess *pIndexTSDA = 0;
    if (pSubIndex && pCustomIB) {
        uiNumTris = pSubIndex->uiCustomIndexCount / 3;
        pIndexTSDA = BSGraphics::gRenderer.GetTriShapeDataAccess(pCustomIB, true);
        pindices = pIndexTSDA->GetIndices();
    } else {
        pindices = pTSDA->GetIndices();
    }

    BSGeometrySegmentData *psegdata = spGeometry->GetSegmentData();

    unsigned int uiDecalVertSize = uistride * uiNumVerts; // Q14: local evaluates size before MemoryManager::Instance() fence
    ScrapBuffer<void> pdecalVerts(uiDecalVertSize);
    ScrapBuffer<unsigned short> pdecalIndices(static_cast<unsigned __int64>(uiNumTris * 3) * 2);
    ScrapBuffer<unsigned short> poldToNewIndexMapping(static_cast<unsigned __int64>(uiNumVerts) * 2);
    ScrapBuffer<DecalSegmentEntry> pdecalSegments(static_cast<unsigned __int64>(uiNumTris) * 4);

    for (unsigned int i = 0; i < uiNumVerts; ++i)
        poldToNewIndexMapping[i] = 0xFFFF;

    unsigned int uidecalindexcount = 0;
    unsigned int segmentcount = 0;
    unsigned short uicurrindex = 0;

    AddVertLambda addvertfn;
    addvertfn.ppoldToNewIndexMapping = &poldToNewIndexMapping.pPtr;
    addvertfn.ppdecalIndices = &pdecalIndices.pPtr;
    addvertfn.puidecalindexcount = &uidecalindexcount;
    addvertfn.ppdecalVerts = &pdecalVerts.pPtr;
    addvertfn.puicurrindex = &uicurrindex;
    addvertfn.puipackedstride = &uistride;
    addvertfn.ppvertices = &pvertices;
    addvertfn.puistride = &uipackedstride;
    addvertfn.puiuvoffset = &uiuvoffset;
    addvertfn.pThis = this;
    addvertfn.ppprojverts = &pprojverts.pPtr;

    GeometryDecalLambda processSegmentfn;
    processSegmentfn.ppsegdata = &psegdata;
    processSegmentfn.ppindices = &pindices;
    processSegmentfn.ppskinnedverts = &pskinnedverts.pPtr;
    processSegmentfn.pxmprojvec = &xmprojvec;
    processSegmentfn.ppprojverts = &pprojverts.pPtr;
    processSegmentfn.paddvertfn = &addvertfn;
    processSegmentfn.ppdecalSegments = &pdecalSegments.pPtr;
    processSegmentfn.psegmentcount = &segmentcount;

    for (unsigned int uiSeg = 0; uiSeg < BSGeometrySegmentData_GetNumSegments(psegdata); ++uiSeg) {
        if (psegdata->GetSegmentEnabled(uiSeg, 0xFF)) {
            unsigned int uiSubCount = psegdata->GetSubSegmentCount(uiSeg);
            if (uiSubCount) {
                for (unsigned int uiSub = 0; uiSub < uiSubCount; ++uiSub) {
                    if (!psegdata->GetSegmentEmpty(uiSeg, uiSub) &&
                        psegdata->GetSegmentEnabled(uiSeg, uiSub)) {
                        processSegmentfn(uiSeg, uiSub);
                    }
                }
            } else {
                processSegmentfn(uiSeg, 0xFF);
            }
        }
    }

    BSSubIndexTriShape *pDecalShape = 0;
    if (uicurrindex != 0) {
        unsigned int uitotalsize = uicurrindex * uistride;
        BSGraphics::VertexBuffer *pVB = BSGraphics::gRenderer.CreateVertexBuffer(
            uitotalsize, pdecalVerts, uistride, uiVertexDesc);
        BSGraphics::TriShape *pTri = BSGraphics::gRenderer.CreateTriShape(
            pVB, uiVertexDesc, pdecalIndices, uidecalindexcount);
        BSGraphics::gRenderer.DecRef(pVB);

        void *pMem = MemoryManager::Instance().Allocate(sizeof(BSSubIndexTriShape), 16, true);
        if (pMem) {
            pDecalShape = new (pMem) BSSubIndexTriShape(
                pTri, uiVertexDesc, uicurrindex, uidecalindexcount / 3,
                psegdata ? psegdata->GetNumSegmentsInline() : 1u);
        } else {
            pDecalShape = 0;
        }

        if (psegdata) {
            NiPointer<BSGeometrySegmentData> spDecalSegData(pDecalShape->GetSegmentData());
            spDecalSegData->CopyFrom(*psegdata);
            spDecalSegData->SetAllSegmentsEmpty(0xFFFFFFFF);

            unsigned int uiCurrSeg = pdecalSegments[0].ucSegment;
            unsigned int uiCurrSub = pdecalSegments[0].ucSubSegment;
            unsigned int uiSegPrimCount = 0;
            unsigned int uiSubPrimCount = 0;
            // Q14: guarded do-while keeps uiIdx/uiSubStart/uiSegStart in loop preheader so uiSubStart stays in r14d without splitting
            unsigned int i = 0;
            if (i < segmentcount) {
                unsigned int uiIdx = 0;
                unsigned int uiSubStart = 0;
                unsigned int uiSegStart = 0;
                do {
                unsigned int uiSeg = pdecalSegments[i].ucSegment;
                unsigned int uiSub = pdecalSegments[i].ucSubSegment;
                if (uiSeg != uiCurrSeg) {
                    spDecalSegData->SetSegmentData(uiCurrSeg, 0xFF, uiSegStart, uiSegPrimCount);
                    uiCurrSeg = uiSeg;
                    uiSegStart = uiIdx;
                    uiSegPrimCount = 0;
                    uiSubPrimCount = 0;
                    uiCurrSub = uiSub;
                    uiSubStart = uiIdx;
                } else if (uiSub != uiCurrSub) {
                    spDecalSegData->SetSegmentData(uiCurrSeg, uiCurrSub, uiSubStart, uiSubPrimCount);
                    uiSubPrimCount = 0;
                    uiCurrSub = uiSub;
                    uiSubStart = uiIdx;
                }

                if (i == segmentcount - 1) {
                    if (uiSegPrimCount)
                        spDecalSegData->SetSegmentData(uiCurrSeg, 0xFF, uiSegStart, uiSegPrimCount);
                    else
                        spDecalSegData->SetSegmentEmpty(uiCurrSeg, 0xFF);
                    if (uiSubPrimCount)
                        spDecalSegData->SetSegmentData(uiCurrSeg, uiCurrSub, uiSubStart, uiSubPrimCount);
                    else
                        spDecalSegData->SetSegmentEmpty(uiCurrSeg, uiCurrSub);
                } else {
                    ++uiSegPrimCount;
                    ++uiSubPrimCount;
                }
                uiIdx += 3;
                ++i;
                } while (i < segmentcount);
            }
            spDecalSegData->UpdateDrawData();
        } else {
            pDecalShape->AdjustSegmentData(0, 0xFF, pDecalShape->GetSegmentData()->uiNumPrimitives, false);
        }

        pDecalShape->GetSegmentData()->EnableAllSegments();
        pDecalShape->SetSkinInstance(spGeometry->pSkinInstance);
        NiObjectNET_SetName(pDecalShape, &FixedStrings_strDecal);
        iNumVerts = pDecalShape->usNumVertices;
    }

    BSGraphics::gRenderer.ReleaseTriShapeDataAccess(pTSDA);
    if (pIndexTSDA)
        BSGraphics::gRenderer.ReleaseTriShapeDataAccess(pIndexTSDA);

    if (pDecalShape) {
        void *pPropMem = MemoryManager::Instance().Allocate(sizeof(BSEffectShaderProperty), 0, false);
        BSEffectShaderProperty *pShaderProp = pPropMem ? new (pPropMem) BSEffectShaderProperty() : 0;
        pShaderProp->SetFlag(1, true);
        pShaderProp->SetFlag(0x1B, true);

        BSEffectShaderMaterial mat;
        pShaderProp->SetMaterial(&mat, true);
        pShaderProp->pMaterial->ucEffectClampMode = 0;

        if (hBaseTexture.pEntry) {
            BSEffectShaderMaterial *pMat = pShaderProp->pMaterial;
            if ((hBaseTexture.pEntry->uiFlags & 0x70000000) != 0x30000000)
                BSTextureDB::WaitFor(hBaseTexture, true);
            pMat->spBaseTexture = hBaseTexture.pEntry->spData;
        }

        pShaderProp->SetupGeometry(pDecalShape);
        pDecalShape->spShaderProperty = pShaderProp;

        void *pAlphaMem = MemoryManager::Instance().Allocate(sizeof(NiAlphaProperty), 0, false);
        NiAlphaProperty *pAlphaProp = pAlphaMem ? new (pAlphaMem) NiAlphaProperty() : 0;
        pAlphaProp->flags.flags |= 1;
        pAlphaProp->flags.flags = static_cast<unsigned short>((pAlphaProp->flags.flags & ~0x1E) | (1 << 1));
        pAlphaProp->flags.flags = static_cast<unsigned short>((pAlphaProp->flags.flags & ~0x1E0) | (2 << 5));
        pDecalShape->AttachProperty(pAlphaProp);

        pDecalShape->m_local.m_Translate = spGeometry->m_local.m_Translate;
        pDecalShape->m_local.m_Rotate = spGeometry->m_local.m_Rotate;
        pDecalShape->m_local.m_fScale = spGeometry->m_local.m_fScale;

        NiUpdateData tmp;
        pDecalShape->Update(tmp);
        spDecalGeometry = pDecalShape;
    }

    if (pCSData) {
        pCSData->~SkinnedDecalCSData();
        SkinnedDecalCSData *pFree = pCSData; // Q14: local reloads pCSData into rdi before MemoryManager::Instance() fence
        MemoryManager::Instance().Deallocate(pFree, false);
        pCSData = 0;
    }
}
