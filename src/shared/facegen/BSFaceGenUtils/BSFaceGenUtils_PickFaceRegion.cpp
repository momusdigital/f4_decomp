#define NIPOINT4_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "NiPointer.h"
#include <string.h>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "shared/NiColorA.h"

template <class T> __forceinline BSTArrayIterator<T> begin(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    T* first = 0;
    if (arArray.size)
        first = static_cast<T*>(arArray.data);
    return BSTArrayIterator<T>(first);
}
template <class T> __forceinline BSTArrayIterator<T> end(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    T* last;
    if (!arArray.size)
        last = 0;
    else
        last = static_cast<T*>(arArray.data) + arArray.size;
    return BSTArrayIterator<T>(last);
}

#define VPAD(n) virtual void VirtualPad##n();
#define VPAD10(t) VPAD(t##0) VPAD(t##1) VPAD(t##2) VPAD(t##3) VPAD(t##4) VPAD(t##5) VPAD(t##6) VPAD(t##7) VPAD(t##8) VPAD(t##9)


class NiBound {
public:
    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }
    NiBound& operator=(const NiBound& kBound)
    {
        SetCenterAndRadius(kBound.m_kCenter, kBound.m_fRadius);
        return *this;
    }
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    bool RemoveExtraData(const BSFixedString& kKey);
    BSFixedString m_kName;   // 0x10
    char netState[0x10];
};

class NiNode;
class NiAVObject : public NiObjectNET {
public:
    void SetLocalTransform(const NiTransform& arTrans);
    NiNode* m_pkParent;           // 0x28
    NiTransform m_kLocal;         // 0x30
    NiTransform m_kWorld;         // 0x70
    NiBound m_kWorldBound;        // 0xb0
    char avState[0x120 - 0xc0];
};

class NiNode : public NiAVObject {
public:
    explicit NiNode(unsigned int uiNumChildren);
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0x10, true); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, true); }
    VPAD(02) VPAD(03) VPAD(04) VPAD(05) VPAD(06) VPAD(07) VPAD(08) VPAD(09)
    VPAD10(1) VPAD10(2) VPAD10(3) VPAD10(4)
    VPAD(50) VPAD(51) VPAD(52) VPAD(53) VPAD(54) VPAD(55) VPAD(56) VPAD(57)
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);   // slot 58 (+0x1d0)
    char nodeState[0x140 - 0x120];
};

class NiProperty : public NiObjectNET {
};

class BSShaderProperty : public NiProperty {
public:
    float fAlpha;                    // 0x28
    int iLastRenderPassState;        // 0x2c
    unsigned __int64 ulFlags;        // 0x30
};

namespace BSSkin {
class Instance : public NiObject {
public:
    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;   // 0x10
};
}

class BSGeometry : public NiAVObject {
public:
    unsigned __int64 GetVertexDesc() const;
    NiBound kModelBound;                          // 0x120
    NiPointer<NiProperty> spProperties[2];        // 0x130
    NiPointer<BSSkin::Instance> spSkinInstance;   // 0x140
    void* pRendererData;                          // 0x148
    unsigned __int64 uiVertexDesc;                // 0x150
    unsigned char ucType;                         // 0x158
    bool Registered;                              // 0x159
};

class BSTriShape : public BSGeometry {
public:
    unsigned int uiTriangles;       // 0x160
    unsigned short usVertices;      // 0x164
};

class NiPick {
public:
    class Record {
    public:
        NiPointer<NiAVObject> m_spObject;   // 0x0
        NiPoint3 m_intersect;               // 0x8
        NiPoint3 m_normal;                  // 0x14
        float m_fDistance;                  // 0x20
        NiPoint2 m_texture;                 // 0x24
        NiPointer<NiNode> m_spProxyParent;  // 0x30
        unsigned short m_usTriangleIndex;   // 0x38
        unsigned short m_usVertexIndex[3];  // 0x3a
        float m_color[4];                   // 0x40
    };
    class Results {
    public:
        void* vtable;
        Record** m_pBase;
        unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
        unsigned int m_uiValidResults;   // 0x18
    };
    NiPick(unsigned int uiResultsInitialSize, unsigned int uiResultsGrowBy);
    ~NiPick();
    bool PickObjects(const NiPoint3& kOrigin, const NiPoint3& kDir, bool bAppend);
    int m_ePickType;               // 0x0
    int m_eSortType;               // 0x4
    int m_eIntersectType;          // 0x8
    int m_eCoordinateType;         // 0xc
    bool m_bFrontOnly;             // 0x10
    bool m_bObserveAppCullFlag;    // 0x11
    NiPointer<NiAVObject> m_spRoot;   // 0x18
    Results m_pickResults;         // 0x20
    Record* m_pLastAddedRecord;    // 0x40
    bool m_bReturnTexture;         // 0x48
    bool m_bReturnNormal;
    bool m_bReturnSmoothNormal;
    bool m_bReturnColor;
};

namespace BSGraphics {
class TriShapeDataAccess {
public:
    void* pQuery;
    void* pBuffer;
    void* pVB;
    void* pIB;
    unsigned int uiVBSize;       // 0x20
    void* pData;                 // 0x28
    unsigned short* pIndices;    // 0x30
};
class Renderer {
public:
    void ReleaseTriShapeDataAccess(TriShapeDataAccess* apTSDA);
};
namespace Utility {
TriShapeDataAccess* GetTriShapeDataAccess(BSTriShape* apTriShape, bool abWaitUntilReady);
void ApplySkinningToGeometry(BSTriShape* apTriShape, NiPoint3* apVerticesOut, NiPoint3* apNormalsOut, TriShapeDataAccess* apTriShapeDataAccess);
BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices, unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;   // renderer singleton

namespace DirectX {
namespace PackedVector {
float* XMConvertHalfToFloatStream(float* pOutputStream, size_t OutputStride, const unsigned short* pInputStream, size_t InputStride, size_t HalfCount);
}
}

extern float BSUtilities_ConvertHalfToFloat(unsigned short afValue);   // BSUtilities::ConvertHalfToFloat
// GetSex returns the sex enum in a 32-bit register for indexing the face data.
extern int Actor_GetSex(const Actor* self);

namespace BGSCharacterMorph {
class FacialBoneRegion;
}

class TESRace {
public:
    struct FaceRelatedData {
        void* faceData[8];
        BSTArray<BGSCharacterMorph::FacialBoneRegion*, BSTArrayHeapAllocator>* pFacialBoneRegionsA;   // 0x40
    };
    char raceData[0x698];
    FaceRelatedData* pFaceRelatedData[2];   // 0x698
};

// TESObjectREFR virtual slots 129 (0x408) GetFaceNodeSkinned and 145 (0x488) GetVisualsRace; the shared header
// omits the virtual table.
struct TESObjectREFRSlots {
    void* slots0to128[129];
    NiAVObject* (*GetFaceNodeSkinned)(TESObjectREFR*);
    void* slots130to144[15];
    TESRace* (*GetVisualsRace)(const TESObjectREFR*);
};

extern BSFixedString bted;   // the hair highlight extra data's name

namespace BSVisit {
enum BSVisitControl { BS_VISIT_CONTINUE = 0, BS_VISIT_STOP = 1 };
}

namespace BSFaceGenUtils {
enum PickFaceGeomType { PICK_NONE = 0, PICK_HAIR = 1, PICK_FACE = 2, PICK_EYES = 3 };

void HighlightHair(BSTriShape* phair);

struct BoneData {
    unsigned int uiBoneIndex;
    float fWeight;
    const BSFixedString* pBoneName;
};

struct SortFunctor {
    NiPoint3 kCameraLoc;
};

// The array releases its allocation and clears its size before both base
// destructors run. The derived type adds that cleanup to the array layout.
class BoneDataArray : public BSTArray<BoneData, BSTArrayHeapAllocator> {
public:
    ~BoneDataArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    BoneData& operator[](unsigned int i) { return static_cast<BoneData*>(data)[i]; }
};

// The visitors capture these references in the order shown.
class lambda_8689f2c3bb318757c6a23e05d3fdd2e8 {
public:
    BSTriShape*& pface;
    BSTriShape*& phairline;
    BSTriShape*& phair;
    BSTriShape*& peyes;
};
class lambda_d80d1d38b9e67943a26ac759aab160d6 {
public:
    BoneDataArray& bones;
    float& fmaxscore;
    PickFaceGeomType& kreturn;
    unsigned int& uibestregion;
};
}

// The traversal takes the first closure by reference. The region visitor takes the second as its object.
extern BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(NiAVObject* apObject, const BSFaceGenUtils::lambda_8689f2c3bb318757c6a23e05d3fdd2e8& arFunctor);
extern int BSFaceGenUtils_lambda_d80d1d38_operator_call(const BSFaceGenUtils::lambda_d80d1d38b9e67943a26ac759aab160d6* self, BGSCharacterMorph::FacialBoneRegion* apRegion);
extern bool BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_SetSize(BSFaceGenUtils::BoneDataArray* self, unsigned int aiNewSize);   // BSTArray<BoneData>::SetSize
extern unsigned int ArrayPartitionRecursive_BSFaceGenUtils(BSFaceGenUtils::BoneDataArray& arArray, const BSFaceGenUtils::SortFunctor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex);   // ArrayPartitionRecursive
extern void ArrayQuickSortRecursive_BSFaceGenUtils(BSFaceGenUtils::BoneDataArray& arArray, const BSFaceGenUtils::SortFunctor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex);   // ArrayQuickSortRecursive

static inline unsigned short* GetIndices(BSGraphics::TriShapeDataAccess* apTSDA)
{
    return apTSDA->pQuery ? reinterpret_cast<unsigned short*>(static_cast<char*>(apTSDA->pData) + apTSDA->uiVBSize) : apTSDA->pIndices;
}

static inline void QuickSort(BSFaceGenUtils::BoneDataArray& arArray, const BSFaceGenUtils::SortFunctor& arFunctor)
{
    if (arArray.size > 1) {
        unsigned int uiHigh = arArray.size - 1;
        if (0 < uiHigh) {
            unsigned int uiPivot = ArrayPartitionRecursive_BSFaceGenUtils(arArray, arFunctor, 0, uiHigh);
            if (uiPivot > 0)
                ArrayQuickSortRecursive_BSFaceGenUtils(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive_BSFaceGenUtils(arArray, arFunctor, uiPivot + 1, uiHigh);
        }
    }
}

static inline int FloorToInt(float afValue)
{
    float fWhole = static_cast<float>(static_cast<int>(afValue));
    return static_cast<int>(afValue - fWhole >= 0.0f ? fWhole : fWhole - 1.0f);
}

static inline void UnhighlightHair(BSTriShape* apHair)
{
    if (apHair) {
        NiProperty* property = apHair->spProperties[1];
        BSShaderProperty* pshader = static_cast<BSShaderProperty*>(property);
        if (pshader && (pshader->ulFlags & 2) > 0) {
            apHair->RemoveExtraData(bted);
            pshader->iLastRenderPassState = 0x7fffffff;
        }
    }
}

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x14068cf70
PickFaceGeomType PickFaceRegion(TESObjectREFR* apRefObject, const NiPoint3& aOrigin, const NiPoint3& aDir, unsigned int& auiRegionID, const BSTArray<unsigned char, BSTArrayHeapAllocator>& aMaskLookup, unsigned int auiMaskDimension, bool aPickHair)
{
    PickFaceGeomType kreturn = PICK_NONE;
    TESRace* prace = (*reinterpret_cast<TESObjectREFRSlots* const*>(apRefObject))->GetVisualsRace(apRefObject);
    if (prace) {
        BSTriShape* pface = 0;
        BSTriShape* phair = 0;
        BSTriShape* phairline = 0;
        BSTriShape* peyes = 0;
        NiAVObject* pfacenode = (*reinterpret_cast<TESObjectREFRSlots* const*>(apRefObject))->GetFaceNodeSkinned(apRefObject);
        lambda_8689f2c3bb318757c6a23e05d3fdd2e8 kfind = { pface, phairline, phair, peyes };
        BSVisit_TraverseScenegraphGeometries_lambda_8689f2c3(pfacenode, kfind);
        if (!aPickHair)
            phair = 0;
        bool bunhighlight = false;
        if (pface) {
            unsigned int uifacevertices = pface->usVertices;
            MemoryManager::AutoScrapBuffer ptbuffer(uifacevertices * sizeof(NiPoint3), 8);
            NiPoint3* ppoints = static_cast<NiPoint3*>(ptbuffer.pPtr);
            unsigned int uitriangles = pface->uiTriangles;
            MemoryManager::AutoScrapBuffer idxuffer(uitriangles * 3 * sizeof(unsigned short), 8);
            unsigned short* pindices = static_cast<unsigned short*>(idxuffer.pPtr);
            BSGraphics::TriShapeDataAccess* ptsda = BSGraphics::Utility::GetTriShapeDataAccess(pface, true);
            unsigned short* psrcindices = GetIndices(ptsda);
            memcpy_s(pindices, uitriangles * sizeof(unsigned short) * 3, psrcindices, uitriangles * sizeof(unsigned short) * 3);
            MemoryManager::AutoScrapBuffer txbuffer(uifacevertices * sizeof(NiPoint2), 8);
            NiPoint2* ptexcoords = static_cast<NiPoint2*>(txbuffer.pPtr);
            unsigned __int64 udesc = pface->GetVertexDesc();
            const unsigned short* puvs = static_cast<const unsigned short*>(ptsda->pData) + ((udesc >> 6) & 0x3c);
            unsigned int uistride = (unsigned int)(udesc << 2) & 0x3c;
            DirectX::PackedVector::XMConvertHalfToFloatStream(&ptexcoords->x, sizeof(NiPoint2), puvs, uistride, pface->usVertices);
            DirectX::PackedVector::XMConvertHalfToFloatStream(&ptexcoords->y, sizeof(NiPoint2), puvs + 1, uistride, pface->usVertices);
            BSGraphics::Utility::ApplySkinningToGeometry(pface, ppoints, 0, ptsda);
            BSGraphics_gRenderer.ReleaseTriShapeDataAccess(ptsda);
            NiPointer<BSTriShape> spface = BSGraphics::Utility::CreateTriShape(uitriangles, pindices, uifacevertices, ppoints, ptexcoords, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
            spface->kModelBound = pface->kModelBound;
            spface->m_kWorldBound = pface->m_kWorldBound;
            spface->m_kLocal = pface->m_kLocal;
            spface->m_kWorld.m_Translate = pface->m_kWorld.m_Translate;
            NiPick ktemppick(0, 8);
            NiPointer<BSTriShape> speyes;
            if (peyes) {
                unsigned int uieyevertices = peyes->usVertices;
                MemoryManager::AutoScrapBuffer ptbuffer2(uieyevertices * sizeof(NiPoint3), 8);
                NiPoint3* peyepoints = static_cast<NiPoint3*>(ptbuffer2.pPtr);
                unsigned int uieyetriangles = peyes->uiTriangles;
                MemoryManager::AutoScrapBuffer idxuffer2(uieyetriangles * 3 * sizeof(unsigned short), 8);
                unsigned short* peyeindices = static_cast<unsigned short*>(idxuffer2.pPtr);
                BSGraphics::TriShapeDataAccess* peyetsda = BSGraphics::Utility::GetTriShapeDataAccess(peyes, true);
                memcpy_s(peyeindices, uieyetriangles * sizeof(unsigned short) * 3, GetIndices(peyetsda), uieyetriangles * sizeof(unsigned short) * 3);
                BSGraphics::Utility::ApplySkinningToGeometry(peyes, peyepoints, 0, peyetsda);
                BSGraphics_gRenderer.ReleaseTriShapeDataAccess(peyetsda);
                speyes = BSGraphics::Utility::CreateTriShape(uieyetriangles, peyeindices, uieyevertices, peyepoints, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
                speyes->kModelBound = peyes->kModelBound;
                speyes->m_kWorldBound = peyes->m_kWorldBound;
                speyes->SetLocalTransform(peyes->m_kLocal);
                speyes->m_kWorld.m_Translate = peyes->m_kWorld.m_Translate;
                NiPointer<NiNode> spnode;
                spnode = new NiNode(0);
                spnode->AttachChild(spface, true);
                spnode->AttachChild(speyes, true);
                spnode->m_kWorldBound = spface->m_kWorldBound;
                ktemppick.m_spRoot = spnode;
                ktemppick.m_eIntersectType = 1;
                ktemppick.m_eSortType = 0;
                ktemppick.m_bReturnTexture = true;
                ktemppick.PickObjects(aOrigin, aDir, false);
            } else {
                ktemppick.m_spRoot = spface;
                ktemppick.m_eIntersectType = 1;
                ktemppick.m_eSortType = 0;
                ktemppick.m_bReturnTexture = true;
                ktemppick.PickObjects(aOrigin, aDir, false);
            }
            // A rejected hit still allows the separate hair pick below.
            do {
                if (ktemppick.m_pickResults.m_uiValidResults <= 0)
                    break;
                NiPick::Record* precord = ktemppick.m_pickResults.m_pBase[0];
                NiAVObject* pobject = precord->m_spObject;
                if (pobject == spface) {
                    unsigned int uitriangle = precord->m_usTriangleIndex;
                    if (uitriangle == 0xffffffff)
                        break;
                    if (aMaskLookup.size > 0) {
                        float fdimension = (float)auiMaskDimension;
                        int ix = FloorToInt(fdimension * precord->m_texture.x);
                        int iy = FloorToInt(fdimension * precord->m_texture.y);
                        unsigned int uiregion = static_cast<const unsigned char*>(aMaskLookup.data)[iy * auiMaskDimension + ix];
                        auiRegionID = uiregion;
                        kreturn = PICK_FACE;
                    } else {
                        BSGraphics::TriShapeDataAccess* pskintsda = BSGraphics::Utility::GetTriShapeDataAccess(pface, true);
                        unsigned int uifirst = uitriangle * 3;
                        unsigned short uivertices[3];
                        uivertices[0] = psrcindices[uifirst];
                        uivertices[1] = psrcindices[uifirst + 1];
                        uivertices[2] = psrcindices[uifirst + 2];
                        unsigned __int64 uskindesc = pface->GetVertexDesc();
                        const unsigned char* pskindata = static_cast<const unsigned char*>(pskintsda->pData) + ((uskindesc >> 26) & 0x3c);
                        unsigned int uiskinstride = (unsigned int)(uskindesc << 2) & 0x3c;
                        const unsigned char* pbonedata[3];
                        pbonedata[0] = pskindata + uivertices[0] * uiskinstride;
                        pbonedata[2] = pskindata + uivertices[1] * uiskinstride;
                        pbonedata[1] = pskindata + uivertices[2] * uiskinstride;
                        unsigned int uiboneindex[3][4];
                        float fboneweights[3][4];
                        for (unsigned int i = 0; i < 3; ++i) {
                            const unsigned char* pvertex = pbonedata[i];
                            const unsigned short* phalfweights = reinterpret_cast<const unsigned short*>(pvertex);
                            uiboneindex[i][0] = pvertex[8];
                            uiboneindex[i][1] = pvertex[9];
                            uiboneindex[i][2] = pvertex[10];
                            uiboneindex[i][3] = pvertex[11];
                            fboneweights[i][0] = BSUtilities_ConvertHalfToFloat(phalfweights[0]);
                            fboneweights[i][1] = BSUtilities_ConvertHalfToFloat(phalfweights[1]);
                            fboneweights[i][2] = BSUtilities_ConvertHalfToFloat(phalfweights[2]);
                            fboneweights[i][3] = BSUtilities_ConvertHalfToFloat(phalfweights[3]);
                        }
                        BSGraphics_gRenderer.ReleaseTriShapeDataAccess(pskintsda);
                        BSSkin::Instance* pskin = pface->spSkinInstance;
                        {
                            BoneDataArray bones;
                            BSTArray_BSFaceGenUtils_BoneData_BSTArrayHeapAllocator_SetSize(&bones, 12);
                            unsigned int uinumbones = 0;
                            for (unsigned int i = 0; i < 3; ++i) {
                                for (unsigned int j = 0; j < 4; ++j) {
                                    float fweight = fboneweights[i][j];
                                    if (fweight > 0.0f) {
                                        unsigned int uibone = uiboneindex[i][j];
                                        unsigned int k;
                                        for (k = 0; k < uinumbones; ++k) {
                                            if (bones[k].fWeight <= 0.0f)
                                                continue;
                                            if (bones[k].uiBoneIndex == uibone)
                                                break;
                                        }
                                        if (k >= uinumbones) {
                                            ++uinumbones;
                                            bones[k].uiBoneIndex = uibone;
                                            bones[k].fWeight = 0.0f;
                                            bones[k].pBoneName = &static_cast<const NiAVObject* const*>(pskin->BoneA.data)[uibone]->m_kName;
                                        }
                                        bones[k].fWeight += fweight;
                                    }
                                }
                            }
                            SortFunctor sf;
                            QuickSort(bones, sf);
                            float fmaxscore = 0.0f;
                            unsigned int uibestregion = 0;
                            int esex = Actor_GetSex(static_cast<Actor*>(apRefObject));
                            lambda_d80d1d38b9e67943a26ac759aab160d6 kscore = { bones, fmaxscore, kreturn, uibestregion };
                            TESRace::FaceRelatedData* pdata = prace->pFaceRelatedData[esex];
                            if (pdata && pdata->pFacialBoneRegionsA) {
                                for (BGSCharacterMorph::FacialBoneRegion* pregion : *pdata->pFacialBoneRegionsA) {
                                    if (BSFaceGenUtils_lambda_d80d1d38_operator_call(&kscore, pregion) != 1)
                                        break;
                                }
                            }
                            auiRegionID = uibestregion;
                        }
                        kreturn = PICK_FACE;
                    }
                } else {
                    if (pobject != speyes)
                        break;
                    kreturn = PICK_EYES;
                }
            } while (false);
        }
        if (kreturn == PICK_NONE && phair) {
            unsigned int uihairvertices = phair->usVertices;
            MemoryManager::AutoScrapBuffer ptbuffer(uihairvertices * sizeof(NiPoint3), 8);
            NiPoint3* phairpoints = static_cast<NiPoint3*>(ptbuffer.pPtr);
            unsigned int uihairtriangles = phair->uiTriangles;
            MemoryManager::AutoScrapBuffer idxuffer(uihairtriangles * 3 * sizeof(unsigned short), 8);
            unsigned short* phairindices = static_cast<unsigned short*>(idxuffer.pPtr);
            BSGraphics::TriShapeDataAccess* phairtsda = BSGraphics::Utility::GetTriShapeDataAccess(phair, true);
            memcpy_s(phairindices, uihairtriangles * sizeof(unsigned short) * 3, GetIndices(phairtsda), uihairtriangles * sizeof(unsigned short) * 3);
            BSGraphics::Utility::ApplySkinningToGeometry(phair, phairpoints, 0, phairtsda);
            BSGraphics_gRenderer.ReleaseTriShapeDataAccess(phairtsda);
            NiPointer<BSTriShape> sphair = BSGraphics::Utility::CreateTriShape(uihairtriangles, phairindices, uihairvertices, phairpoints, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
            sphair->kModelBound = phair->kModelBound;
            sphair->m_kWorldBound = phair->m_kWorldBound;
            sphair->m_kLocal = phair->m_kLocal;
            sphair->m_kWorld.m_Translate = phair->m_kWorld.m_Translate;
            NiPick ktemppick(0, 8);
            ktemppick.m_spRoot = sphair;
            ktemppick.m_eIntersectType = 1;
            ktemppick.PickObjects(aOrigin, aDir, false);
            if (ktemppick.m_pickResults.m_uiValidResults > 0) {
                kreturn = PICK_HAIR;
                HighlightHair(phair);
                HighlightHair(phairline);
            } else {
                bunhighlight = true;
            }
        } else {
            bunhighlight = true;
        }
        if (phair && bunhighlight) {
            UnhighlightHair(phair);
            UnhighlightHair(phairline);
        }
    }
    return kreturn;
}
}
