#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "Setting.h"
#include "shared/CFilter.h"
#include "types/LOADED_REF_DATA.h"
#include "types/NiNode.h"

class bhkWorld;
class BGSDecalGroup;
class TESObjectCELL;

class TESBoundObject : public TESForm
{
};

struct DecalData
{
    float Data_fDecalMinWidth;
    float Data_fDecalMaxWidth;
    float Data_fDecalMinHeight;
    float Data_fDecalMaxHeight;
    float depth;
    float shininess;
    float parallaxScale;
    uint8_t parallaxPasses;
    uint8_t Data_cFlags;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};

class BGSTextureSet : public TESBoundObject
{
public:
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t pnpCollector; uint64_t eCollectorType; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8;
    DecalData* decalParameters;
};

class BGSProjectile : public TESBoundObject
{
public:
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t pnpCollector; uint64_t eCollectorType; uint64_t unke0; uint64_t unke8; uint64_t unkf0; uint64_t unkf8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128;
    BGSTextureSet* decalTextureSet;
};

class BGSPrimitive
{
public:
    uint64_t unk00;
    uint32_t eType;
    NiPoint3 bounds;
};

class ExtraDataList
{
public:
    BGSPrimitive* GetPrimitive() const;
    float GetProjectedDecalWidthScale() const;
    float GetProjectedDecalHeightScale() const;
    void SetDecalGroup(BGSDecalGroup*);
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class BGSInventoryList;
class TESObjectREFR : public TESForm
{
public:
    virtual void VSlot74();  virtual void VSlot75();  virtual void VSlot76();  virtual void VSlot77();
    virtual void VSlot78();  virtual void VSlot79();  virtual void VSlot80();  virtual void VSlot81();
    virtual void VSlot82();  virtual void VSlot83();  virtual void VSlot84();  virtual void VSlot85();
    virtual void VSlot86();  virtual void VSlot87();  virtual void VSlot88();  virtual void VSlot89();
    virtual void VSlot90();  virtual void VSlot91();  virtual void VSlot92();  virtual void VSlot93();
    virtual void VSlot94();  virtual void VSlot95();  virtual void VSlot96();  virtual void VSlot97();
    virtual void VSlot98();  virtual void VSlot99();  virtual void VSlot100(); virtual void VSlot101();
    virtual void VSlot102(); virtual void VSlot103(); virtual void VSlot104(); virtual void VSlot105();
    virtual void VSlot106(); virtual void VSlot107(); virtual void VSlot108(); virtual void VSlot109();
    virtual void VSlot110(); virtual void VSlot111(); virtual void VSlot112(); virtual void VSlot113();
    virtual void VSlot114(); virtual void VSlot115(); virtual void VSlot116(); virtual void VSlot117();
    virtual void VSlot118(); virtual void VSlot119(); virtual void VSlot120(); virtual void VSlot121();
    virtual void VSlot122(); virtual void VSlot123(); virtual void VSlot124(); virtual void VSlot125();
    virtual void VSlot126(); virtual void VSlot127(); virtual void VSlot128(); virtual void VSlot129();
    virtual void VSlot130(); virtual void VSlot131(); virtual void VSlot132(); virtual void VSlot133();
    virtual void VSlot134(); virtual void VSlot135(); virtual void VSlot136(); virtual void VSlot137();
    virtual void VSlot138(); virtual void VSlot139(); virtual void VSlot140(); virtual void VSlot141();
    virtual void VSlot142(); virtual void VSlot143(); virtual void VSlot144(); virtual void VSlot145();
    virtual void VSlot146(); virtual void VSlot147(); virtual void VSlot148(); virtual void VSlot149();
    virtual void VSlot150(); virtual void VSlot151(); virtual void VSlot152(); virtual void VSlot153();
    virtual void VSlot154(); virtual void VSlot155(); virtual void VSlot156(); virtual void VSlot157();
    virtual void VSlot158(); virtual void VSlot159(); virtual void VSlot160(); virtual void VSlot161();
    virtual void VSlot162(); virtual void VSlot163(); virtual void VSlot164(); virtual void VSlot165();
    virtual void VSlot166(); virtual void VSlot167(); virtual void VSlot168(); virtual void VSlot169();
    virtual void VSlot170(); virtual void VSlot171(); virtual void VSlot172(); virtual void VSlot173();
    virtual void VSlot174(); virtual void VSlot175(); virtual void VSlot176(); virtual void VSlot177();
    virtual void VSlot178(); virtual void VSlot179(); virtual void VSlot180(); virtual void VSlot181();
    virtual void VSlot182(); virtual void VSlot183(); virtual void VSlot184(); virtual void VSlot185();
    virtual void VSlot186(); virtual void VSlot187(); virtual void VSlot188(); virtual void VSlot189();
    virtual void VSlot190(); virtual void VSlot191(); virtual void VSlot192(); virtual void VSlot193();
    virtual void VSlot194();
    virtual BGSDecalGroup* GetDecalGroup();

    void ApplyDecal();
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    NiMatrix3& GetOrientation(NiMatrix3&) const;

    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
};


class bhkPickData
{
public:
    bhkPickData(CFilter, const NiPoint3&, const NiPoint3&, float);
    ~bhkPickData();
    bool HasHit() const;

    uint64_t npCastQuery_m_filter_m_storage; uint64_t unk8; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    __m128 hitPosition;
    __m128 hitNormal;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; uint64_t unkb8; uint64_t unkc0;
    uint64_t layerMask;
    uint64_t pnpCollector;
    uint32_t eCollectorType;
    bool collectAllHits;
    bool allowDuplicateHits;
};

class bhkWorld
{
public:
    bool PickObject(bhkPickData&);
};

class BGSDecalGroup
{
public:
    BGSDecalGroup(bool, bool);

private:
    uint64_t unk0; uint64_t unk8; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30;
};

class DECAL_CREATION_DATA
{
public:
    DECAL_CREATION_DATA();

    NiMatrix3 rotation;
    NiPoint3A origin;
    NiPoint3A direction;
    NiPoint3A kSurfaceNormal;
    TESObjectREFR* pObjRef;
    NiPointer<NiRefObject> target;
    NiNode* pClone;
    BGSTextureSet* textureSet;
    BGSTextureSet* pTexSet2;
    int iIndex;
    float width;
    float height;
    float depth;
    TESObjectCELL* cell;
    float parallaxScale;
    uint32_t unka4;
    NiNode* pSkinnedDecalNode;
    float shininess;
    float projectionScale;
    float fPlacementRadius;
    NiPoint3 color;
    unsigned int uiBodyParts;
    uint8_t subtexture;
    bool projected;
    bool parallax;
    bool alphaTest;
    bool alphaBlend;
    bool noSubtextures;
    uint8_t parallaxPasses;
    bool bModelSpace;
    bool bForceFade;
    bool bTwoSided;
    bool bPreprocessed;
    bool bManualSaveLoad;
    unsigned int uiSceneGraphIndex;
    float fLifetime;
    bool bDynamic;
    bool allowOnDynamic;
};

class BGSDecalManager
{
public:
    void AddDecal(DECAL_CREATION_DATA&, bool, BGSDecalGroup*);
};

namespace DecalCaster
{
    enum CUSTOM_PICK { kDefault };
    uint64_t GenerateDecalLayerCollisions(CUSTOM_PICK, bool);
}

namespace BSRandom
{
    int Int(int, int);
    float Float(float, float);
}

extern const float fHk2BSScaleSC_TESObjectREFR;
static inline NiPoint3 GetMatrixCol(const NiMatrix3& mat, int col)
{
    return NiPoint3(mat.m_pEntry[col].v.x, mat.m_pEntry[col].v.y, mat.m_pEntry[col].v.z);
}

extern "C" extern __declspec(align(16)) const int32_t hkVector4fComparison_maskToComparison_TESObjectREFR[16 * 4];
static inline float ExtractHavokComponent(const __m128& v, int i)
{
    __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(&hkVector4fComparison_maskToComparison_TESObjectREFR[(1 << i) * 4]));
    __m128 s = _mm_and_ps(v, mask);
    __m128 zw = _mm_shuffle_ps(s, s, 0x4e);
    s = _mm_or_ps(s, zw);
    __m128 yx = _mm_shuffle_ps(s, s, 0xb1);
    s = _mm_or_ps(s, yx);
    return _mm_cvtss_f32(s);
}

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
extern uint64_t customDecalLayerCollision_TESObjectREFR;
extern uint32_t S51_TESObjectREFR;

struct BSAutoMemContext
{
    explicit BSAutoMemContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~BSAutoMemContext() { etMemContextS = uiPrevious; }
    unsigned int uiPrevious;
};

// src: PC_PDB_2019 0x1403f4250
void TESObjectREFR::ApplyDecal()
{
    BSAutoMemContext kMemContext(0x21);

    BGSTextureSet* textureSet = (GetObjectReference() && GetObjectReference()->cFormType == 9)
        ? static_cast<BGSTextureSet*>(GetObjectReference())
        : (GetObjectReference() && GetObjectReference()->cFormType == 0x33)
            ? static_cast<BGSProjectile*>(GetObjectReference())->decalTextureSet
            : 0;
    if (textureSet)
    {
        const DecalData* parameters = textureSet->decalParameters;
        if (parameters)
        {
            const BGSPrimitive* primitive = spExtraList.pPtr->GetPrimitive();
            NiPoint3 origin = data.Location;
            NiPoint3 result_origin = origin;
            NiMatrix3 rot;
            GetOrientation(rot);
            NiPoint3A direction;
            if (data.pObjectReference)
            {
                if (data.pObjectReference->cFormType == 9)
                {
                    direction.x = rot.m_pEntry[1].v.x;
                    direction.y = rot.m_pEntry[1].v.y;
                    direction.z = rot.m_pEntry[1].v.z;
                    rot.m_pEntry[0].v.w = 0.0f;
                    rot.m_pEntry[1].v.w = 0.0f;
                    rot.m_pEntry[2].v.w = 0.0f;
                    rot.m_pEntry[1].v.y = -rot.m_pEntry[2].v.y;
                    rot.m_pEntry[1].v.x = -rot.m_pEntry[2].v.x;
                    rot.m_pEntry[1].v.z = -rot.m_pEntry[2].v.z;
                    rot.m_pEntry[2].v.x = direction.x;
                    rot.m_pEntry[2].v.y = direction.y;
                    rot.m_pEntry[2].v.z = direction.z;
                }
                else if (data.pObjectReference->cFormType == 0x33)
                {
                    // Rows 1 and 0 are negated in place; this statement order reproduces the game's code.
                    rot.m_pEntry[1].v.y = -rot.m_pEntry[1].v.y;
                    rot.m_pEntry[1].v.x = -rot.m_pEntry[1].v.x;
                    rot.m_pEntry[1].v.z = -rot.m_pEntry[1].v.z;
                    rot.m_pEntry[0].v.x = -rot.m_pEntry[0].v.x;
                    rot.m_pEntry[0].v.y = -rot.m_pEntry[0].v.y;
                    rot.m_pEntry[1].v.w = 0.0f;
                    rot.m_pEntry[0].v.w = 0.0f;
                    rot.m_pEntry[0].v.z = -rot.m_pEntry[0].v.z;
                    NiPoint3 step = -GetMatrixCol(rot, 2) * 10.0f;
                    direction = -GetMatrixCol(rot, 2);
                    result_origin -= step;
                    origin = result_origin;
                }
            }

            NiPoint3 result_dir = direction;

            uint8_t subtexture = (parameters->Data_cFlags & 8) != 0
                ? static_cast<uint8_t>(0xff)
                : static_cast<uint8_t>(BSRandom::Int(0, 4));

            float width = 0.0f;
            float height = 0.0f;
            float depth = 0.0f;
            bool hit = false;

            if (primitive)
            {
                width = primitive->bounds.x * 2.0f;
                height = primitive->bounds.z * 2.0f;
                depth = primitive->bounds.y * 2.0f;
            }
            else if (pParentCell)
            {
                bhkWorld* world = pParentCell->GetHavokWorld();
                if (world)
                {
                    if (!(S51_TESObjectREFR & 1))
                    {
                        S51_TESObjectREFR |= 1;
                        customDecalLayerCollision_TESObjectREFR = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::kDefault, true);
                    }

                    CFilter filter = { 0x60000 };
                    bhkPickData pd(filter, origin, direction, 1000.0f);
                    pd.layerMask = customDecalLayerCollision_TESObjectREFR;
                    pd.collectAllHits = false;
                    pd.allowDuplicateHits = false;
                    world->PickObject(pd);

                    NiPoint3 hitPos;
                    NiPoint3 hitNorm;
                    if (pd.HasHit())
                    {
                        hitPos.x = ExtractHavokComponent(pd.hitPosition, 0) * fHk2BSScaleSC_TESObjectREFR;
                        hitPos.y = ExtractHavokComponent(pd.hitPosition, 1) * fHk2BSScaleSC_TESObjectREFR;
                        hitPos.z = ExtractHavokComponent(pd.hitPosition, 2) * fHk2BSScaleSC_TESObjectREFR;
                        __m128 vNorm = pd.hitNormal;
                        hitNorm.x = ExtractHavokComponent(vNorm, 0);
                        hitNorm.y = ExtractHavokComponent(vNorm, 1);
                        hitNorm.z = ExtractHavokComponent(vNorm, 2);

                        float randW = BSRandom::Float(parameters->Data_fDecalMinWidth, parameters->Data_fDecalMaxWidth);
                        width = spExtraList.pPtr->GetProjectedDecalWidthScale() * randW;
                        float randH = BSRandom::Float(parameters->Data_fDecalMinHeight, parameters->Data_fDecalMaxHeight);
                        height = spExtraList.pPtr->GetProjectedDecalHeightScale() * randH;
                        depth = parameters->depth;
                        hit = true;
                    }
                    result_origin = hitPos;
                    result_dir = hitNorm;
                }
            }

            if (primitive || hit)
            {
                BGSDecalGroup* group = GetDecalGroup();
                if (!group)
                {
                    group = new BGSDecalGroup(true, false);
                    spExtraList.pPtr->SetDecalGroup(group);
                }

                DECAL_CREATION_DATA decalData;
                decalData.origin = result_origin;
                decalData.direction = -result_dir;
                decalData.projected = true;
                decalData.cell = pParentCell;
                decalData.target = 0;

                decalData.rotation = rot;
                decalData.width = width;
                decalData.height = height;
                decalData.depth = depth;
                decalData.alphaBlend = (parameters->Data_cFlags & 2) != 0;
                decalData.textureSet = textureSet;
                decalData.subtexture = subtexture;
                decalData.parallaxScale = parameters->parallaxScale;
                decalData.alphaTest = (parameters->Data_cFlags & 4) != 0;
                decalData.shininess = parameters->shininess;
                decalData.projectionScale = 90.0f;
                decalData.noSubtextures = (parameters->Data_cFlags & 0x10) != 0;
                decalData.parallax = (parameters->Data_cFlags & 1) != 0;
                decalData.parallaxPasses = parameters->parallaxPasses;
                decalData.allowOnDynamic = (parameters->Data_cFlags & 0x20) == 0;
                decalData.color = NiPoint3(
                    static_cast<float>(parameters->red),
                    static_cast<float>(parameters->green),
                    static_cast<float>(parameters->blue)) * (1.0f / 255.0f);
                BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(decalData, true, group);
            }
        }
    }
}
