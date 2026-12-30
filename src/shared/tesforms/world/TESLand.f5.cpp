// Functions of shared/tesforms/world/TESLand in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include "TESForm.h"
#include <float.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <math.h>
#include "shared/TESChildCell.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "shared/NiColorA.h"
#include "types/CHAR_NORM.h"
#include "types/OBJ_LAND.h"
#include "types/BSGeometry.h"
#include "types/BSShaderData.h"
#include "types/BSShaderMaterial.h"
#include "NiBound.h"
#include "types/NiNode.h"

// @f4 0x1403a09e0  shared/tesforms/world/TESLand.cpp:1434
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace ns_TESObjectLAND_LoadVerticesIntoArrays {
#define NIPOINT2_SPECIAL_MEMBERS

// Our local typedef name for the BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> field.
typedef BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> ShapeArray;

extern __declspec(thread) unsigned int etMemContextS;

// Our local RAII guard name for the thread-local memory allocation context.
struct MemoryContext {
    unsigned int uiPrevious;
    explicit MemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContext() { etMemContextS = uiPrevious; }
};

// Our local enumerator name IO_TASK_PRIORITY_5 for priority 5.
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_5 = 5 };
class QueuedFile {
public:
    void IncRefCount();
    void DecRefCount();
    QueuedFile(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    char task[0x40];
    unsigned int eContext;
    NiPointer<QueuedFile> spParent;
    class QueuedChildren* pChildren;
    unsigned int uiState;
};

// Our local enum name for landscape subrecord chunk IDs.
enum LandChunk {
    CHUNK_ATXT = 0x54585441,
    CHUNK_BTXT = 0x54585442,
    CHUNK_DATA = 0x41544144,
    CHUNK_MPCD = 0x4443504d,
    CHUNK_VCLR = 0x524c4356,
    CHUNK_VHGT = 0x54474856,
    CHUNK_VNML = 0x4c4d4e56,
    CHUNK_VTXT = 0x54585456
};

class TESFile {
public:
    char pad_0000[0x2b8];
    unsigned int m_actualChunkSize; // 0x2b8
    char pad_02bc[0x2c0 - 0x2bc];
    unsigned int m_fileoffset; // 0x2c0

    unsigned int GetActualChunkSize() const { return m_actualChunkSize; }
    unsigned int GetFileOffset() const { return m_fileoffset; }
    TESFile* GetThreadSafeFile(unsigned int auiBufferSize);
    bool FindForm(TESForm* apForm);
    ENUM_FORM_ID GetTESForm();
    bool SetOffset(unsigned int newoffset);
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, unsigned int auiMaxSize);
    bool NextChunk();
};

class TESWorldSpace {
public:
    bool FindLandDataInFile(int aiX, int aiY, TESFile*& apOutFile, unsigned int& aiOutOffset);
};

class TESLandTexture : public TESForm {
public:
    // Our local inline helper name for the TESForm flag bit test.
    bool TestFormFlag(unsigned int auiBit) const { return (iFormFlags >> auiBit) & 1; }
    void QueueTexture(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);
};

class TESObjectCELL {
public:
    char pad_0000[0x40];
    unsigned short sCellFlags; // 0x40
    char pad_0042[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace; // 0xc8
    bool IsInteriorCell() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldspace() const { return IsInteriorCell() ? 0 : pWorldSpace; }
    int GetDataX() const;
    int GetDataY() const;
};

class CellHfCollision {
public:
    static void LoadChunkData(TESFile& arFile, ShapeArray& arLoadHfDataA);
};

extern TESFile* TESForm_GetFile(const TESForm* self, int aiIndex); // TESForm::GetFile
extern void TESForm_AddCompileIndex(unsigned int& aiID, TESFile* apFile); // TESForm::AddCompileIndex
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID); // TESForm::GetFormByNumericID
extern NiPointer<QueuedFile>& NiPointer_QueuedFile_operator_assign_ExtraDataObjects(NiPointer<QueuedFile>* self, QueuedFile* apObject);
extern void* ourMalloc(unsigned __int64 aSize);
extern void ourFree(void* apPtr);
extern TESLandTexture* pDefText; // the default land texture

struct HEIGHT_DATA {
    float fOffset;
    signed char cData[33 * 33];
    char pad[3];
};
// Q14: union with uint64_t gives 8-byte alignment so memset zeros with one qword store and lets tempdata share ilayer's slot.
union TEXTURE_DATA {
    uint64_t packed;
    struct {
        unsigned int iFormID;
        unsigned char cQuadrant;
        unsigned char unused;
        unsigned short sLayer;
    };
};
struct VERTEX_TEXTURE {
    unsigned short sPosition;
    unsigned short pad;
    float fOpacity;
};

class TESObjectLAND : public TESForm, public TESChildCell {
public:
    struct LoadedLandData {
        void* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        // Our local struct name for the 3-byte RGB vertex color element.
        struct LandColor { unsigned char r, g, b; } pColors[4][289];
        CHAR_NORM pNormals[4][289];
        ShapeArray SaveLoadHfDataA;
        void* spGeom[4];
        void* spBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX;
        int iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };
    OBJ_LAND Data;
    // Our local inline helper name for the OBJ_LAND flag bit test.
    bool TestDataFlag(unsigned int auiBit) const { return (Data.iFlags >> auiBit) & 1; }
    // Our local helper name (matches the inline texture-queue block in TESObjectLAND::Load).
    __forceinline void QueueLandTexture(TESLandTexture* apTexture) {
        if (!spQueuedTextures)
            NiPointer_QueuedFile_operator_assign_ExtraDataObjects(&spQueuedTextures, new QueuedFile(IO_TASK_PRIORITY_5, 0, true));
        apTexture->QueueTexture(IO_TASK_PRIORITY_5, spQueuedTextures);
    }
    TESObjectCELL* pParentCell; // 0x30
    NiPointer<QueuedFile> spQueuedTextures; // 0x38
    LoadedLandData* pLoadedData; // 0x40

    int GetCellX() const
    {
        if (pLoadedData)
            return pLoadedData->iCellX;
        if (pParentCell)
            return pParentCell->GetDataX();
        return 0;
    }
    int GetCellY() const
    {
        if (pLoadedData)
            return pLoadedData->iCellY;
        if (pParentCell)
            return pParentCell->GetDataY();
        return 0;
    }
    void SetTexturePercent(unsigned char acBlock, unsigned short asVertIndex, unsigned short asTexIndex, float afPercent);
    void AdjustTextureArrays();
    bool LoadVerticesIntoArrays();
};

// src: PC_PDB_2019 0x1403a09e0
bool TESObjectLAND::LoadVerticesIntoArrays()
{
    MemoryContext context(0x69);
    if (Data.iFlags & 8)
        return true;
    TESFile* pfindfile = 0;
    int iquadrant = -1;
    int ilayer = -1;
    unsigned int ifindoffset = 0;
    if (!TestDataFlag(10)) {
        if (!(Data.iFlags & 0x27))
            return true;
        pfindfile = TESForm_GetFile(this, -1)->GetThreadSafeFile(0x4000);
        if (!pfindfile->FindForm(this) || static_cast<unsigned char>(pfindfile->GetTESForm()) != 0x4b)
            return false;
        ifindoffset = pfindfile->GetFileOffset();
    } else {
        if (!pParentCell)
            return true;
        TESWorldSpace* pworld = pParentCell->GetWorldspace();
        if (!pworld || !pworld->FindLandDataInFile(GetCellX(), GetCellY(), pfindfile, ifindoffset))
            return true;
    }
    // Q14: register-held copy of address-taken pfindfile for the chunk loop (the PDB omits all register-only locals here).
    TESFile* const pfile = pfindfile;
    if (!pfile->SetOffset(ifindoffset))
        return false;
    bool bfix = false;
    do {
        switch (pfile->GetTESChunk()) {
        case CHUNK_VCLR:
            if (Data.iFlags & 2) {
                LoadedLandData::LandColor clrarray[33 * 33];
                pfile->GetChunkData(clrarray, sizeof(clrarray));
                for (int q = 0; q < 4; ++q) {
                    // Q14: declare v before ioffset so v gets a lower symbol key than ioffset (same add order as TESObjectLAND::Load).
                    int v = 0;
                    int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
                    for (; v < 289; ++v) {
                        int i = ioffset + v / 17 * 33 + v % 17;
                        pLoadedData->pColors[q][v].r = clrarray[i].r;
                        pLoadedData->pColors[q][v].g = clrarray[i].g;
                        pLoadedData->pColors[q][v].b = clrarray[i].b;
                    }
                }
            }
            break;
        case CHUNK_VNML:
            if (Data.iFlags & 1) {
                CHAR_NORM norms[33 * 33];
                pfile->GetChunkData(norms, sizeof(norms));
                for (int q = 0; q < 4; ++q) {
                    // Q14: declare v before ioffset so v gets a lower symbol key than ioffset.
                    int v = 0;
                    int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
                    for (; v < 289; ++v)
                        pLoadedData->pNormals[q][v] = norms[ioffset + v / 17 * 33 + v % 17];
                }
            }
            break;
        case CHUNK_MPCD: {
            MemoryContext collisionContext(0x32);
            if (pLoadedData)
                CellHfCollision::LoadChunkData(*pfile, pLoadedData->SaveLoadHfDataA);
            break;
        }
        case CHUNK_DATA:
            if (TestDataFlag(10)) {
                OBJ_LAND tempdata;
                pfile->GetChunkData(&tempdata, sizeof(tempdata));
                Data.iFlags &= ~0x27;
                Data.iFlags |= tempdata.iFlags &= 0x27;
            }
            break;
        case CHUNK_VHGT:
            if (Data.iFlags & 1) {
                HEIGHT_DATA hgts;
                pfile->GetChunkData(&hgts, sizeof(hgts));
                pLoadedData->HeightExtents = NiPoint2(FLT_MAX, -FLT_MAX);
                float verts[33 * 33];
                float fcurrent = hgts.fOffset;
                for (int i = 0; i < 33 * 33; ++i) {
                    verts[i] = hgts.cData[i] + fcurrent;
                    fcurrent = verts[i];
                    if ((i + 1) % 33 == 0)
                        fcurrent = verts[i - 32];
                }
                for (int q = 0; q < 4; ++q) {
                    int ioffset = (((unsigned)q >> 1) * 33 + (q & 1)) * 16;
                    for (int v = 0; v < 289; ++v) {
                        // Q14: named index local (same idiom as VCLR) places the following base-height loop keys in the original SIB order.
                        int i = ioffset + v / 17 * 33 + v % 17;
                        float fheight = (float)((int)verts[i] * 8);
                        if (fheight < pLoadedData->HeightExtents.x)
                            pLoadedData->HeightExtents.x = fheight;
                        else if (fheight > pLoadedData->HeightExtents.y)
                            pLoadedData->HeightExtents.y = fheight;
                        pLoadedData->pfHeights[q][v] = fheight;
                    }
                }
                pLoadedData->fBaseHeight = (pLoadedData->HeightExtents.y + pLoadedData->HeightExtents.x) * 0.5f;
                for (int q = 0; q < 4; ++q) {
                    for (int v = 0; v < 289; ++v)
                        pLoadedData->pfHeights[q][v] -= pLoadedData->fBaseHeight;
                }
            }
            break;
        case CHUNK_BTXT:
            if (Data.iFlags & 4) {
                TEXTURE_DATA texdata;
                memset(&texdata, 0, sizeof(texdata));
                pfile->GetChunkData(&texdata, sizeof(texdata));
                TESForm_AddCompileIndex(texdata.iFormID, pfile);
                pLoadedData->pDefQuadTexture[texdata.cQuadrant] = dynamic_cast<TESLandTexture*>(TESForm_GetFormByNumericID(texdata.iFormID));
                TESLandTexture* ptexture = pLoadedData->pDefQuadTexture[texdata.cQuadrant];
                if (!ptexture) {
                    bfix = true;
                } else if (ptexture->TestFormFlag(3)) {
                    QueueLandTexture(ptexture);
                }
            }
            break;
        case CHUNK_ATXT:
            if (Data.iFlags & 4) {
                TEXTURE_DATA tempdata;
                memset(&tempdata, 0, sizeof(tempdata));
                pfile->GetChunkData(&tempdata, sizeof(tempdata));
                if (tempdata.sLayer > 11) {
                    tempdata.sLayer = 11;
                    bfix = true;
                }
                TESLandTexture* ptexture;
                if (tempdata.iFormID) {
                    TESForm_AddCompileIndex(tempdata.iFormID, pfile);
                    ptexture = dynamic_cast<TESLandTexture*>(TESForm_GetFormByNumericID(tempdata.iFormID));
                    if (!ptexture)
                        bfix = true;
                } else {
                    ptexture = pDefText;
                }
                pLoadedData->pQuadTextureArray[tempdata.cQuadrant][tempdata.sLayer] = ptexture;
                if (ptexture && ptexture->TestFormFlag(3)) {
                    QueueLandTexture(ptexture);
                }
                iquadrant = tempdata.cQuadrant;
                ilayer = tempdata.sLayer;
            }
            break;
        case CHUNK_VTXT:
            if (Data.iFlags & 4) {
                if (iquadrant >= 0 && ilayer >= 0) {
                    unsigned int uisize = pfile->GetActualChunkSize();
                    if (!(uisize & 7)) {
                        VERTEX_TEXTURE* pdata = (VERTEX_TEXTURE*)ourMalloc(uisize);
                        pfile->GetChunkData(pdata, uisize);
                        for (unsigned int i = 0; i < uisize / 8; ++i)
                            SetTexturePercent((unsigned char)iquadrant, pdata[i].sPosition, (unsigned short)ilayer, pdata[i].fOpacity);
                        ourFree(pdata);
                    } else {
                        bfix = true;
                    }
                }
                iquadrant = -1;
                ilayer = -1;
            }
            break;
        }
    } while (pfile->NextChunk());
    if (bfix)
        AdjustTextureArrays();
    return true;
}
}   // namespace ns_TESObjectLAND_LoadVerticesIntoArrays
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")

// @f4 0x1403a8040  shared/tesforms/world/TESLand.cpp:2352
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectLAND_CreateGeometry {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class BSTextureSet;
extern __declspec(thread) unsigned etMemContextS;

// Tags the allocations of one scope with a memory context.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
private:
    unsigned uiPrevious;
};
template <class T> class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& aOther)
    {
        T* const pold = pObject;
        T* const pnew = aOther.pObject;
        if (pold != pnew) {
            if (pnew)
                pnew->IncRefCount();
            pObject = pnew;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(T* apObject)
    {
        T* const pold = pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};
class NiTexture : public NiRefObject
{
public:
    static unsigned QLoadLevel();
    static void SetLoadLevel(unsigned auiLevel);
};
extern NiPointer<NiTexture> BSGraphics_gState_pDefaultHeightMap_m_pObject;     // the texture a landscape material starts with

// ---- graphics
namespace BSGraphics
{
class IndexBuffer;
class TriShape;
class Renderer
{
public:
    IndexBuffer* CreateIndexBuffer(unsigned auiSize, const unsigned short* apIndices);
    TriShape* CreateTriShape(unsigned& arSize, void* apVertices, unsigned __int64 aulDescription, IndexBuffer* apIndices);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::IndexBuffer* pRendererIndexBuffer;     // the index buffer every land block shares
extern const unsigned short* pDefTriListBLOCK;        // a land block's triangles
extern const NiPoint2* pDefTextureBLOCK;              // a land block's texture coordinates
extern const float pXOffsetBLOCK[4];               // the corner of each block
extern const float pYOffsetBLOCK[4];
extern bool bDisableLandTextureLoad_uValue_str;                         // bDisableLandTextureLoad:Display

class BSLightingShaderMaterialLandscape
{
public:
    BSLightingShaderMaterialLandscape();
    virtual ~BSLightingShaderMaterialLandscape();
    unsigned char unknown008[0x158];
    NiPointer<NiTexture> spTexture;
    unsigned char unknown168[0x28];
};
class BSShaderProperty : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry(BSGeometry* apGeometry);
    void SetFlag(unsigned auiFlag, bool abOn);
    void SetMaterial(BSShaderMaterial* apMaterial, bool abCopy);
    unsigned char unknown010[0xd8];
};
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    BSLightingShaderProperty();
    void SetLandscapeTextureSet(unsigned auiLayer, BSTextureSet* apSet, BSShaderData& arData);
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};
class BSTriShape : public NiRefObject
{
public:
    BSTriShape(void* apRendererData, unsigned __int64 aulDescription, unsigned auiVertices, unsigned auiTriangles);
    void BSGeometry_SetRendererData(BSGraphics::TriShape* apRendererData);
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 16, true); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, true); }
    unsigned char unknown010[0x110];
    NiBound ModelBound;
    unsigned char unknown130[8];
    NiPointer<BSLightingShaderProperty> spShaderProperty;
    unsigned char unknown140[0x30];
};

// ---- land
class BGSTextureSet
{
public:
    BSTextureSet* GetAsShaderTextureSet();
    BSShaderData& QShaderData() { return *reinterpret_cast<BSShaderData*>(cShaderData); }
    unsigned char unknown000[0x170];
    unsigned char cShaderData[0x40];
};
class TESLandTexture
{
public:
    unsigned char unknown000[0x20];
    BGSTextureSet* pTextureSet;
};
extern TESLandTexture* pDefText;              // the default land texture
class BGSTerrainManager
{
public:
    bool QHasNormals() const { return bHasNormals; }
    unsigned char unknown000[0x3d];
    bool bHasNormals;
};
class TESWorldSpace { public: BGSTerrainManager* GetTerrainManager(bool abCreate); };
class TES { public: TESWorldSpace* GetWorldSpace() const; };
extern TES* tes_2;

class TESObjectLAND
{
public:
    struct LoadedLandData
    {
        NiNode* ppMesh[4];
        float pfHeights[1156];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][867];
        signed char pNormals[4][867];
        unsigned char unknown6378[0x18];
        NiPointer<BSTriShape> spGeom[4];
        BSTriShape* pBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
    };
    static void CreateGeometry(LoadedLandData* apLoadedData, unsigned auiBlock);
    // Joins the layers that share a texture set, then makes layer 0 what the other layers leave of the default texture.
    static void MergeMatchingTextures(TESLandTexture* apDefault, TESLandTexture** appTextures, unsigned char (*const apWeights)[289])
    {
        const BGSTextureSet* const pdefaultSet = apDefault ? apDefault->pTextureSet : nullptr;
        for (short i = 0; i < 12; ++i) {
            const BGSTextureSet* const pset = appTextures[i] ? appTextures[i]->pTextureSet : nullptr;
            if (!pset)
                continue;
            for (short j = i + 1; j < 12; ++j) {
                const BGSTextureSet* const pother = appTextures[j] ? appTextures[j]->pTextureSet : nullptr;
                if (pother && pset == pother) {
                    for (int k = 0; k < 289; ++k) {
                        apWeights[i][k] += apWeights[j][k];
                        for (unsigned l = j + 1; l < 12; ++l)
                            apWeights[l - 1][k] = apWeights[l][k];
                        apWeights[11][k] = 0;
                    }
                    for (unsigned l = j + 1; l < 12; ++l)
                        appTextures[l - 1] = appTextures[l];
                    appTextures[11] = nullptr;
                    --j;
                }
            }
            if (pdefaultSet && pset == pdefaultSet) {
                for (int k = 0; k < 289; ++k) {
                    for (unsigned l = i + 1; l < 12; ++l)
                        apWeights[l - 1][k] = apWeights[l][k];
                    apWeights[11][k] = 0;
                }
                for (unsigned l = i + 1; l < 12; ++l)
                    appTextures[l - 1] = appTextures[l];
                appTextures[11] = nullptr;
                --i;
            }
        }
        for (unsigned k = 0; k < 289; ++k) {
            unsigned uisum = 0;
            for (unsigned l = 12; l > 0; --l) {
                const unsigned char ucweight = apWeights[l - 1][k];
                uisum += ucweight;
                apWeights[l][k] = ucweight;
            }
            int irest = 255 - static_cast<int>(uisum);
            if (irest < 0)
                irest = 0;
            if (irest > 255)
                irest = 255;
            apWeights[0][k] = static_cast<unsigned char>(irest);
        }
    }
    static void RemoveTextureFromArrays(unsigned char aucBlock, unsigned short ausLayer, LoadedLandData* apLoadedData, bool abShift);
};
// src: reasoned (the description of the vertices below is 0xBB00605430208)
struct LandVertex
{
    unsigned short usPosition[3];
    unsigned short usTangentX;
    unsigned short usTexCoord[2];
    unsigned char ucNormal[4];
    unsigned char ucBinormal[4];
    unsigned char ucColor[4];
    unsigned char ucWeight[6];
    unsigned short unknown01E;
};

// Converts a float to the 16-bit format of the vertex buffers.
inline unsigned short ConvertFloatToHalf(float afValue)
{
    unsigned uiresult;
    unsigned uivalue = reinterpret_cast<unsigned*>(&afValue)[0];
    const unsigned uisign = (uivalue & 0x80000000U) >> 16U;
    uivalue = uivalue & 0x7FFFFFFFU;
    if (uivalue > 0x47FFEFFFU)
        uiresult = 0x7FFFU;
    else {
        if (uivalue < 0x38800000U) {
            const unsigned uishift = 113U - (uivalue >> 23U);
            uivalue = (0x800000U | (uivalue & 0x7FFFFFU)) >> uishift;
        } else
            uivalue += 0xC8000000U;
        uiresult = ((uivalue + 0x0FFFU + ((uivalue >> 13U) & 1U)) >> 13U) & 0x7FFFU;
    }
    return static_cast<unsigned short>(uiresult | uisign);
}
inline float PackUnit(float afValue) { return (afValue + 1.0f) * 0.5f; }
inline unsigned char PackByte(float afValue) { return static_cast<unsigned char>(static_cast<unsigned>(PackUnit(afValue) * 255.0f)); }

const unsigned uiVertexCount = 289;
const unsigned uiTriangleCount = 512;
const unsigned __int64 ulLandVertexDescription = 0xBB00605430208ui64;

// Builds the geometry of one quarter of a land record from its heights, normals, colors and texture percents.
// src: PC_PDB_2019 0x1403a8040
void TESObjectLAND::CreateGeometry(LoadedLandData* apLoadedData, unsigned auiBlock)
{
    MemoryContextScope context(0x69);
    if (!pRendererIndexBuffer)
        pRendererIndexBuffer = BSGraphics_gRenderer.CreateIndexBuffer(uiTriangleCount * 3, pDefTriListBLOCK);
    MemoryManager::AutoScrapBuffer buf(0xa714, 8);
    LandVertex* const pvertices = static_cast<LandVertex*>(buf.pPtr);
    NiPoint3* const ppositions = reinterpret_cast<NiPoint3*>(pvertices + uiVertexCount);
    NiPoint3* const pnormals = ppositions + uiVertexCount;
    NiPoint3* const psums = pnormals + uiVertexCount;
    NiPoint3* const pbinormals = psums + uiVertexCount;
    NiPoint3* const ptangents = pbinormals + uiVertexCount;
    NiColorA* const pweights0 = reinterpret_cast<NiColorA*>(ptangents + uiVertexCount);
    NiColorA* const pweights1 = pweights0 + uiVertexCount;
    NiColorA* const pcolors = pweights1 + uiVertexCount;
    NiPoint2* const ptexCoords = reinterpret_cast<NiPoint2*>(pcolors + uiVertexCount);
    unsigned char ptexweight[14][uiVertexCount];
    const float fcornerX = pXOffsetBLOCK[auiBlock];
    const float fcornerY = pYOffsetBLOCK[auiBlock];
    for (unsigned i = 0; i < uiVertexCount; ++i) {
        ppositions[i].x = static_cast<float>((i % 17) * 128) + fcornerX;
        ppositions[i].y = static_cast<float>((i / 17) * 128) + fcornerY;
        ppositions[i].z = apLoadedData->pfHeights[auiBlock * uiVertexCount + i];
        ptexCoords[i].x = pDefTextureBLOCK[i].x;
        ptexCoords[i].y = pDefTextureBLOCK[i].y;
        pnormals[i].x = apLoadedData->pNormals[auiBlock][i * 3] * (1.0f / 127.0f);
        pnormals[i].y = apLoadedData->pNormals[auiBlock][i * 3 + 1] * (1.0f / 127.0f);
        pnormals[i].z = apLoadedData->pNormals[auiBlock][i * 3 + 2] * (1.0f / 127.0f);
        pnormals->Unitize();
        for (unsigned j = 0; j < 12; ++j)
            ptexweight[j][i] = apLoadedData->pPercentArrays[auiBlock][i][j];
        ptexweight[12][i] = 0;
        ptexweight[13][i] = 0;
        pcolors[i].r = apLoadedData->pColors[auiBlock][i * 3] * (1.0f / 255.0f);
        pcolors[i].g = apLoadedData->pColors[auiBlock][i * 3 + 1] * (1.0f / 255.0f);
        pcolors[i].b = apLoadedData->pColors[auiBlock][i * 3 + 2] * (1.0f / 255.0f);
        pcolors[i].a = 1.0f;
        pvertices[i].usPosition[0] = ConvertFloatToHalf(ppositions[i].x);
        pvertices[i].usPosition[1] = ConvertFloatToHalf(ppositions[i].y);
        pvertices[i].usPosition[2] = ConvertFloatToHalf(ppositions[i].z);
        pvertices[i].usTexCoord[0] = ConvertFloatToHalf(pDefTextureBLOCK[i].x);
        pvertices[i].usTexCoord[1] = ConvertFloatToHalf(pDefTextureBLOCK[i].y);
        pvertices[i].ucNormal[0] = apLoadedData->pNormals[auiBlock][i * 3] + 128;
        pvertices[i].ucNormal[1] = apLoadedData->pNormals[auiBlock][i * 3 + 1] + 128;
        pvertices[i].ucNormal[2] = apLoadedData->pNormals[auiBlock][i * 3 + 2] + 128;
        pvertices[i].ucColor[0] = apLoadedData->pColors[auiBlock][i * 3];
        pvertices[i].ucColor[1] = apLoadedData->pColors[auiBlock][i * 3 + 1];
        pvertices[i].ucColor[2] = apLoadedData->pColors[auiBlock][i * 3 + 2];
        pvertices[i].ucColor[3] = 255;
    }
    unsigned short uslayers = 12;
    for (unsigned short i = 0; i < uslayers; ++i) {
        while (!apLoadedData->pQuadTextureArray[auiBlock][i] && i < uslayers) {
            RemoveTextureFromArrays(static_cast<unsigned char>(auiBlock), i, apLoadedData, true);
            --uslayers;
        }
    }
    TESLandTexture* const pdefault = apLoadedData->pDefQuadTexture[auiBlock];
    TESLandTexture* ptexarray[12];
    memcpy_s(ptexarray, sizeof(ptexarray), apLoadedData->pQuadTextureArray[auiBlock], sizeof(ptexarray));
    MergeMatchingTextures(pdefault, ptexarray, ptexweight);

    memset(psums, 0, uiVertexCount * sizeof(NiPoint3));
    for (unsigned i = 0; i < uiTriangleCount; ++i) {
        const unsigned ui0 = pDefTriListBLOCK[i * 3];
        const unsigned ui1 = pDefTriListBLOCK[i * 3 + 1];
        const unsigned ui2 = pDefTriListBLOCK[i * 3 + 2];
        if (ui0 != ui1 && ui1 != ui2 && ui0 != ui2) {
            const NiPoint3& rp0 = ppositions[ui0];
            const NiPoint3& rp1 = ppositions[ui1];
            const NiPoint3& rp2 = ppositions[ui2];
            const NiPoint2& rt0 = ptexCoords[ui0];
            const NiPoint2& rt1 = ptexCoords[ui1];
            const NiPoint2& rt2 = ptexCoords[ui2];
            const float fx1 = rp1.x - rp0.x;
            const float fx2 = rp2.x - rp0.x;
            const float fy1 = rp1.y - rp0.y;
            const float fy2 = rp2.y - rp0.y;
            const float fz1 = rp1.z - rp0.z;
            const float fz2 = rp2.z - rp0.z;
            const float fs1 = rt1.x - rt0.x;
            const float fs2 = rt2.x - rt0.x;
            const float ft1 = rt1.y - rt0.y;
            const float ft2 = rt2.y - rt0.y;
            const float fr = 1.0f / (fs1 * ft2 - fs2 * ft1);
            const NiPoint3 sum((ft2 * fx1 - ft1 * fx2) * fr, (ft2 * fy1 - ft1 * fy2) * fr, (ft2 * fz1 - ft1 * fz2) * fr);
            psums[ui0] += sum;
            psums[ui1] += sum;
            psums[ui2] += sum;
        }
    }
    for (unsigned i = 0; i < uiVertexCount; ++i) {
        const NiPoint3& rnormal = pnormals[i];
        const NiPoint3& rsum = psums[i];
        NiPoint3 tangent = rnormal * -rnormal.Dot(rsum);
        tangent += rsum;
        NiPoint3 binormal = rnormal.Cross(tangent);
        tangent.Unitize();
        binormal.Unitize();
        ptangents[i] = tangent;
        pbinormals[i].x = binormal.x;
        pbinormals[i].y = binormal.y;
        pbinormals[i].z = binormal.z;
        pvertices[i].usTangentX = ConvertFloatToHalf(PackUnit(tangent.x));
        pvertices[i].ucNormal[3] = PackByte(tangent.y);
        pvertices[i].ucWeight[1] = ptexweight[1][i];
        pvertices[i].ucWeight[2] = ptexweight[2][i];
        pvertices[i].ucWeight[3] = ptexweight[3][i];
        pvertices[i].ucWeight[4] = ptexweight[4][i];
        pvertices[i].ucWeight[5] = ptexweight[5][i];
        pvertices[i].ucBinormal[3] = PackByte(tangent.z);
        pvertices[i].ucBinormal[0] = PackByte(binormal.x);
        pvertices[i].ucBinormal[1] = PackByte(binormal.y);
        pvertices[i].ucBinormal[2] = PackByte(binormal.z);
        pvertices[i].ucWeight[0] = ptexweight[0][i];
        pweights0[i].r = ptexweight[0][i] * (1.0f / 255.0f);
        pweights0[i].g = ptexweight[1][i] * (1.0f / 255.0f);
        pweights0[i].b = ptexweight[2][i] * (1.0f / 255.0f);
        pweights0[i].a = ptexweight[3][i] * (1.0f / 255.0f);
        pweights1[i].r = ptexweight[4][i] * (1.0f / 255.0f);
        pweights1[i].g = ptexweight[5][i] * (1.0f / 255.0f);
        pweights1[i].b = 0.0f;
        pweights1[i].a = 0.0f;
    }
    unsigned uitotalVertSize = uiVertexCount * sizeof(LandVertex);
    BSGraphics::TriShape* const prendererData = BSGraphics_gRenderer.CreateTriShape(uitotalVertSize, pvertices, ulLandVertexDescription, pRendererIndexBuffer);
    BSTriShape* pgeom;
    if (!apLoadedData->spGeom[auiBlock]) {
        pgeom = new BSTriShape(prendererData, ulLandVertexDescription, uiVertexCount, uiTriangleCount);
        apLoadedData->spGeom[auiBlock] = pgeom;
    } else {
        apLoadedData->spGeom[auiBlock]->BSGeometry_SetRendererData(prendererData);
        pgeom = apLoadedData->spGeom[auiBlock];
    }
    pgeom->ModelBound.ComputeFromData(uiVertexCount, ppositions);

    BSLightingShaderProperty* const pproperty = new BSLightingShaderProperty;
    BSLightingShaderMaterialLandscape mat;
    mat.spTexture = BSGraphics_gState_pDefaultHeightMap_m_pObject;
    pproperty->SetMaterial(reinterpret_cast<BSShaderMaterial*>(&mat), true);
    if (!bDisableLandTextureLoad_uValue_str) {
        const unsigned uilevel = NiTexture::QLoadLevel();
        NiTexture::SetLoadLevel(0);
        BGSTextureSet* const pset = pdefault && pdefault->pTextureSet ? pdefault->pTextureSet : pDefText->pTextureSet;
        pproperty->SetLandscapeTextureSet(0, pset->GetAsShaderTextureSet(), pset->QShaderData());
        for (int i = 1; i < 13; ++i) {
            if (ptexarray[i - 1]) {
                BGSTextureSet* const playerSet = ptexarray[i - 1]->pTextureSet;
                if (playerSet)
                    pproperty->SetLandscapeTextureSet(i, playerSet->GetAsShaderTextureSet(), playerSet->QShaderData());
            }
        }
        NiTexture::SetLoadLevel(uilevel);
    }
    const bool bnormals = tes_2->GetWorldSpace() && tes_2->GetWorldSpace()->GetTerrainManager(false) ? tes_2->GetWorldSpace()->GetTerrainManager(false)->QHasNormals() : false;
    pproperty->SetFlag(14, true);
    pproperty->SetFlag(9, false);
    pproperty->SetFlag(46, bnormals);
    pproperty->SetFlag(0, true);
    if (pproperty)
        pproperty->SetupGeometry(reinterpret_cast<BSGeometry*>(pgeom));
    pgeom->spShaderProperty = pproperty;
}
}   // namespace ns_TESObjectLAND_CreateGeometry
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
