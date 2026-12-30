// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "NiPointer.h"
#include "BSFixedString.h"
#include "shared/NiFrustum.h"
#include "types/ImageSpaceEffectDepthOfField.h"
#include "types/BGSWaterAudio.h"
#include "types/TESWaterReflections.h"
#include "types/TESWaterNormals.h"
#include "types/WaterShaderData.h"

// @f4 0x1407dd210  shared/water/TESWater.cpp:369
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class NiCamera;
class TESWaterForm;
class TESWorldSpace;
struct Sky;
class BSGeometry;
class NiAVObject;
class TESWaterObject;
class TESWaterDisplacement;
class BSCullingProcess;
class NiUpdateData;


class NiUpdateData
{
public:
    float fTime;
    uint32_t unknown004;
    uint64_t pCamera;
    uint64_t unknown010;
    uint32_t FadeNodeDepth;
    uint32_t unknown01c;
};

struct WaterGeometryData
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint32_t unk070;
    uint32_t unknown074;
};

class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();
    virtual void unknownVirtual010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void unknownVirtual078();
    virtual void IsNiTriShape();
    virtual void unknownVirtual088();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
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
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool appCulled);
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();

    void Update(NiUpdateData& updateData);
    // Q14: world axes read through by-value accessors
    NiPoint3 GetWorldDirection() const { NiPoint3 kVector; kVector.x = kWorldRow0.x; kVector.y = kWorldRow0.y; kVector.z = kWorldRow0.z; return kVector; }
    NiPoint3 GetWorldUpVector() const { NiPoint3 kVector; kVector.x = kWorldRow1.x; kVector.y = kWorldRow1.y; kVector.z = kWorldRow1.z; return kVector; }
    NiPoint3 GetWorldRightVector() const { NiPoint3 kVector; kVector.x = kWorldRow2.x; kVector.y = kWorldRow2.y; kVector.z = kWorldRow2.z; return kVector; }


    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    NiPoint3 kWorldRow0;
    float unknown07c;
    NiPoint3 kWorldRow1;
    float unknown08c;
    NiPoint3 kWorldRow2;
    float unknown09c;
    NiPoint3 unknown0a0;
    uint32_t m_kWorld_m_fScale;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
};

class BSGeometry : public NiAVObject
{
public:
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    WaterGeometryData* unknown138;
};

class NiCamera : public NiAVObject
{
public:
    const NiFrustum& GetViewFrustum() const { return m_kViewFrustum; }

    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    NiFrustum m_kViewFrustum;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
};

class BSCullingProcess
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t kRoomSharedMap_pTerminator;
    uint64_t unk140;
    uint64_t kRoomSharedMap_pTable;
    uint64_t pPortalGraphEntry;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t pCompoundFrustum;
    uint64_t spAccumulator_m_pObject;
    uint64_t unk198;
};

class TESWaterDisplacement : public NiRefObject
{
public:
    unsigned int SetStencilBit();

    uint64_t spWaterMaterial_pPtr;
    uint64_t pWaterType;
    uint64_t unk020;
    uint8_t ucFlags;
    uint8_t unk029;
    uint16_t unk02a;
    uint32_t unk02c;
    NiPointer<NiAVObject> spDisplacementGeometry;
};

struct WaterObjectWordFlag
{
    uint64_t unk000;
    uint64_t unk008;
    uint16_t unknown010;
};

struct WaterObjectByteFlag
{
    uint64_t unk000;
    uint64_t unk008;
    uint8_t unknown010;
};

class TESWaterObject : public NiRefObject
{
public:
    uint64_t unk010;
    uint64_t unk018;
    NiAVObject* spWaterObject_m_pObject;
    NiAVObject* spWaterRipplesObject_m_pObject;
    uint64_t pWaterType;
    WaterObjectWordFlag* spWaterReflections_m_pObject;
    WaterObjectByteFlag* spWaterNormals_m_pObject;
    TESWaterDisplacement* spWaterDisplacement_m_pObject;
    uint64_t MultiBoundShapeA_pBuffer;
    uint64_t unk058;
    uint64_t unk060;
    uint8_t ucFlags;
    uint8_t unk069;
    uint16_t unk06a;
    uint32_t unk06c;
};



template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) const { return reinterpret_cast<T*>(this->data)[index]; }
    unsigned int QSize() const { return this->size; }
    void* QBuffer() { return this->data; }
    unsigned int& QSize() { return this->size; }
    // Q14: own helper that forwards to BSTArrayBase::MoveItems
    void MoveItemsCall(void* buffer, unsigned int index, unsigned int count, unsigned int moveCount, unsigned int itemSize) { MoveItems(buffer, index, count, moveCount, itemSize); }
    void RemoveFast(unsigned int index, unsigned int count);
    // Q14: inline fast-remove used for normals and displacements
    void RemoveFastInline(unsigned int index, unsigned int count)
    {
        unsigned int remaining = this->size - index - count;
        unsigned int moveCount = remaining < count ? remaining : count;
        for (unsigned int i = 0; i < count; ++i)
            reinterpret_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, this->size - moveCount, moveCount, sizeof(T));
        this->size -= count;
    }
};

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& object);
};

extern __declspec(thread) uint32_t etMemContextS;

struct AutoMemContext
{
    AutoMemContext(unsigned int context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previousContext; }

    unsigned int previousContext;
};


class TESWaterForm
{
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t NoiseTexture0_TextureName_pData;
    uint64_t unk078;
    uint64_t NoiseTexture1_TextureName_pData;
    uint64_t unk088;
    uint64_t NoiseTexture2_TextureName_pData;
    uint64_t unk098;
    uint64_t pMaterialType;
    uint64_t pWaterSound;
    WaterShaderData Data;
};

class TESWorldSpace
{
public:
    TESWaterForm* GetWaterType() const;
};

struct TESObjectCELL
{
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint16_t flags040;
    // Q14: sky-lighting cell flag bit (bit 7 of cell flags)
    bool UsesSkyLighting() const { return (flags040 & 0x80) != 0; }
    uint16_t sCellGameFlags;
    uint32_t unk044;
};

struct NiColor
{
    NiColor() {}
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor operator*(float scale) const { return NiColor(r * scale, g * scale, b * scale); }
    NiColor& operator*=(float scale) { r *= scale; g *= scale; b *= scale; return *this; }
    float r;
    float g;
    float b;
};

// Q14: gamma helper returning the converted colour by value
inline NiColor ToLinear(const NiColor& color)
{
    NiColor result;
    result.r = powf(color.r, 2.2f);
    result.g = powf(color.g, 2.2f);
    result.b = powf(color.b, 2.2f);
    return result;
}

struct Sky
{
    uint64_t unk000;
    uint64_t spRoot_m_pObject;
    uint64_t spMoonsRoot_m_pObject;
    uint64_t spAuroraRoot_m_pObject;
    uint64_t hAurora3d_pEntry;
    uint64_t pExtLightingOverride;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pCurrentClimate;
    uint64_t pCurrentWeather;
    uint64_t pLastWeather;
    uint64_t pDefaultWeather;
    uint64_t pOverrideWeather;
    uint64_t pCurrentRegion;
    uint64_t pAtmosphere;
    uint64_t pStars;
    uint64_t pSun;
    uint64_t pClouds;
    uint64_t pMasser;
    uint64_t pSecunda;
    uint64_t pPrecip;
    NiColor kSkyColorA8;
    uint32_t unk0b4;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint32_t unk0f8;
    NiColor kSkyColorFC;
    NiColor kSkyColor108;
    uint32_t unk114;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    float unknown150;
    float unknown154;
    float unknown158;
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;

    uint64_t unk000;
    uint64_t unk008;
    uint64_t pGridDistantA;
    uint64_t pGridCellA;
    uint64_t pObjRoot;
    uint64_t pLODLandRoot;
    uint64_t pObjLODWaterRoot;
    uint64_t pObjLight;
    uint64_t pObjFog;
    uint64_t unk048;
    uint64_t unk050;
    TESObjectCELL* pInteriorCell;
    uint64_t pInteriorBuffer;
    uint64_t pExteriorBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pfnTACCallbackFunc;
    uint64_t pTACCallbackData;
    uint64_t pTACRegionFilter;
    Sky* pSky;
};


struct DepthOfFieldHolder
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    ImageSpaceEffectDepthOfField* unknown030;
};

struct ImageSpaceManager
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    DepthOfFieldHolder* pEffectList_m_pBase;
    uint64_t unk020;
    uint64_t spScreenTriShape_m_pObject;
    uint64_t spScreenTriShapeColors_m_pObject;
    uint64_t spDynamicScreenTriShape_m_pObject;
    uint64_t spPartialScreenTriShape_m_pObject;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pBaseData;
    uint64_t pOverRideBaseData;
    uint64_t pUnderwaterBaseData;
    uint64_t pConsoleBaseData;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint32_t unk098;
    float unknown09c;
};


struct NiColorA
{
    NiColorA() {}
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    NiColorA& operator=(const NiColor& color) { r = color.r; g = color.g; b = color.b; a = 0.0f; return *this; }
    float r;
    float g;
    float b;
    float a;
};

// Q14: gamma helper for NiColorA returning linear colour by value
inline NiColorA ToLinearA(const NiColorA& c)
{
    NiColorA r;
    r.r = powf(c.r, 2.2f);
    r.g = powf(c.g, 2.2f);
    r.b = powf(c.b, 2.2f);
    r.a = c.a;
    return r;
}

// Q14: unpack packed RGB colour and alpha into NiColorA
inline NiColorA MakeColor(unsigned int c, float a)
{
    NiColorA r;
    r.r = (unsigned char)c * (1.0f / 255.0f);
    r.g = (unsigned char)((unsigned short)c >> 8) * (1.0f / 255.0f);
    r.b = (unsigned char)(c >> 16) * (1.0f / 255.0f);
    r.a = a;
    return r;
}

class TESWaterSystem
{
public:
    void UpdateWaterSystem(BSCullingProcess* apCullingProcess);
    void HideAllDisplacementWater();
    void ResetAllStencilBits();
    void UpdateWaterDisplacementGeometry();
    void UpdateWaterDisplacementSimulation();
    bool ComputeWaterVisibility(TESWaterObject* waterObject, const NiPoint3& point, BSCullingProcess* cullingProcess);

    uint64_t unk000;
    BSFixedString* pTag;
    int iAccumulationCount;
    int iGlobalGetWaterGeometryCount;
    BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;
    BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator> WaterReflections;
    BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;
    BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator> WaterDisplacements;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t spWaterRoot_m_pObject;
    TESWaterForm* pCurrentWaterType;
    uint64_t unk098;
    TESWorldSpace* pCustomWorldSpace;
    bool bWaterEnabled;
    uint8_t unk0a9;
    uint16_t unk0aa;
    int iLODWaterObjects;
    bool bUnderWater;
    bool bPartiallyUnderWater;
    bool bWaterVisible;
    uint8_t unknown0b3;
    unsigned int iLastFrameCounter;
    float fCameraWaterHeight;
    bool bForceWaterUpdate;
    uint8_t bDisplayWaterSoundPlacement;
    uint16_t unk0be;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t WadingWaterMap_m_ppkHashTable;
    uint64_t unk0e8;
    uint64_t ActorsInWaterList_m_pkHead;
    uint64_t ActorsInWaterList_m_pkTail;
    uint64_t unk100;
    bool bSkipNextUpdate;
    uint8_t unk109;
    uint16_t unk10a;
    uint32_t unk10c;
    TESObjectCELL* pLastWaterCell;
    BSSpinLock WaterLock;
    NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
};

extern bool BSShaderManager_St_cSceneGraph;
extern BGSWaterAudio* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
extern bool BSWaterShader_bUnderWater;
extern unsigned int Main_iFrameCounter;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern TES* tes_2;
extern float BSShaderManager_St_fWaterIntersect;
extern unsigned int BSShaderManager_St_uiCameraInWaterState;
extern NiColorA BSWaterShader_HorizonSkyColor;
extern NiColorA BSWaterShader_LowerSkyColor;
extern NiColorA BSWaterShader_UpperSkyColor;
extern NiColorA BSWaterShader_WorldSpaceDeepWaterColor;
extern NiColorA BSWaterShader_kUnderwaterFogColor;
extern NiColorA BSWaterShader_kUnderwaterFogParams;
extern NiColorA BSWaterShaderProperty_WaterColorMult;
extern NiColorA NiColorA_WHITE;
extern NiColorA NiColorA_BLACK;
extern float BSShaderManager_St_fTimerValues_2;

namespace
{
    bool DoesNearFrustumCenterIntersectWaterPlane(const NiCamera& camera, TESWaterForm*& waterForm, float& waterHeight);
}

// src: PC_PDB_2019 0x1407dd210
void TESWaterSystem::UpdateWaterSystem(BSCullingProcess* apCullingProcess)
{
    AutoMemContext memContext(0x22);
    float kNearQuadZ[4];

    iAccumulationCount = 0;
    iGlobalGetWaterGeometryCount = 0;
    const NiPoint3& viewPoint = apCullingProcess->m_pkCamera->unknown0a0;
    if (bSkipNextUpdate)
    {
        bSkipNextUpdate = false;
        return;
    }

    BSShaderManager_St_cSceneGraph = false;
    if (!bWaterEnabled)
    {
        if (bUnderWater)
            BSTSingletonSDMBase_pinstanceS_BGSWaterAudio->SetUnderWater(false);
        bUnderWater = false;
        BSWaterShader_bUnderWater = false;
        return;
    }

    if (iLastFrameCounter == Main_iFrameCounter && !bForceWaterUpdate)
        return;
    iLastFrameCounter = Main_iFrameCounter;
    bForceWaterUpdate = false;

    // Q14: BSSpinLock::TryLock written out; the game inlined the try-acquire here
    unsigned long threadId = GetCurrentThreadId();
    bool locked;
    if (WaterLock.owningThread == threadId)
    {
        _InterlockedIncrement((long*)&WaterLock.lockCount);
        locked = true;
    }
    else
    {
        locked = _InterlockedCompareExchange((long*)&WaterLock.lockCount, 1, 0) == 0;
        if (locked)
        {
            WaterLock.owningThread = threadId;
            _mm_mfence();
        }
    }

    if (locked)
    {
        const NiCamera* pCamera = apCullingProcess->m_pkCamera;
        // Q14: frustum reference local, axis copies and in-place scaling order the loads like the game
        const NiFrustum& kFrustum = pCamera->GetViewFrustum();
        NiPoint3 kDir = pCamera->GetWorldDirection();
        NiPoint3 kUp = pCamera->GetWorldUpVector();
        kUp *= kFrustum.m_fTop;
        NiPoint3 kRight = pCamera->GetWorldRightVector();
        kRight *= kFrustum.m_fRight;
        kNearQuadZ[0] = ((kUp + kDir + kRight) * 15.0f + pCamera->unknown0a0).z;
        kNearQuadZ[1] = ((kUp + kDir - kRight) * 15.0f + pCamera->unknown0a0).z;
        kNearQuadZ[2] = ((kDir - kUp + kRight) * 15.0f + pCamera->unknown0a0).z;
        kNearQuadZ[3] = ((kDir - kUp - kRight) * 15.0f + pCamera->unknown0a0).z;

        // Q14: first pair compared before the loop, which keeps the game's compare order
        float minZ = kNearQuadZ[0] < kNearQuadZ[1] ? kNearQuadZ[0] : kNearQuadZ[1];
        for (int i = 2; i < 4; ++i)
            minZ = minZ < kNearQuadZ[i] ? minZ : kNearQuadZ[i];
        float maxZ = kNearQuadZ[0];
        for (int i = 1; i < 4; ++i)
            maxZ = maxZ > kNearQuadZ[i] ? maxZ : kNearQuadZ[i];

        // Q14: depth-of-field pointer read once before the branches
        ImageSpaceEffectDepthOfField* pDepthOfField = ImageSpaceManager_pInstance->pEffectList_m_pBase->unknown030;
        if (minZ == maxZ)
        {
            BSShaderManager_St_fWaterIntersect = bUnderWater ? 1.0f : 0.0f;
        }
        else if (bUnderWater || bPartiallyUnderWater)
        {
            float factor = (fCameraWaterHeight - minZ) / (maxZ - minZ);
            if (factor > 1.0f)
                factor = 1.0f;
            if (factor < 0.0f)
                BSShaderManager_St_fWaterIntersect = 0.0f;
            else
                BSShaderManager_St_fWaterIntersect = factor;
        }
        else
        {
            BSShaderManager_St_fWaterIntersect = 0.0f;
        }
        if (BSShaderManager_St_fWaterIntersect == 0.0f)
        {
            BSShaderManager_St_uiCameraInWaterState = 0;
            pDepthOfField->DoStandard();
        }
        else if (BSShaderManager_St_fWaterIntersect < 0.5f)
        {
            BSShaderManager_St_uiCameraInWaterState = 1;
        }
        else if (BSShaderManager_St_fWaterIntersect < 1.0f)
        {
            BSShaderManager_St_uiCameraInWaterState = 2;
        }
        else
        {
            BSShaderManager_St_uiCameraInWaterState = 3;
            pDepthOfField->DoFog();
        }

        // Q14: scope block and reused tmp for the sky colours
        {
            float fMult = ImageSpaceManager_pInstance->unknown09c;
            TES* pTES = tes_2;
            NiColor tmp;
            tmp = ToLinear(pTES->pSky->kSkyColor108);
            tmp *= fMult;
            BSWaterShader_HorizonSkyColor = tmp;
            tmp = ToLinear(pTES->pSky->kSkyColorFC);
            tmp *= fMult;
            BSWaterShader_LowerSkyColor = tmp;
            tmp = ToLinear(pTES->pSky->kSkyColorA8);
            tmp *= fMult;
            BSWaterShader_UpperSkyColor = tmp;
        }

        NiColorA color;
        if (tes_2->GetWorldSpace() && tes_2->GetWorldSpace()->GetWaterType())
        {
            unsigned int colour = tes_2->GetWorldSpace()->GetWaterType()->Data.DeepWaterColor;
            // Q14: water type fetched again after the colour read
            TESWaterForm* pWaterType = tes_2->GetWorldSpace()->GetWaterType();
            BSWaterShader_WorldSpaceDeepWaterColor = ToLinearA(MakeColor(colour, pWaterType->Data.ReflectionAmount));
        }
        else
        {
            BSWaterShader_WorldSpaceDeepWaterColor = NiColorA_BLACK;
        }

        HideAllDisplacementWater();
        ResetAllStencilBits();

        // Q14: scope block so these locals share the game's stack slot
        {
        float waterHeight = FLT_MAX;
        bPartiallyUnderWater = false;
        TESWaterForm* pwaterForm = 0;
        bool bNearFrustum = DoesNearFrustumCenterIntersectWaterPlane(*pCamera, pwaterForm, waterHeight);
        if (bNearFrustum)
        {
            bPartiallyUnderWater = true;
            fCameraWaterHeight = waterHeight;
        }

        if (WaterObjects.QSize() > 0)
        {
            for (int index = (int)WaterObjects.QSize() - 1; index >= 0; --index)
            {
                TESWaterObject* waterObject = WaterObjects[index];
                BSGeometry* geometry = waterObject->spWaterObject_m_pObject->IsGeometry();
                if (geometry)
                {
                    if (geometry->GetRefCount() == 1)
                    {
                        NiObjectGarbage::Add(NiPointer<NiRefObject>(WaterObjects[index]));
                        WaterObjects.RemoveFast(index, 1);
                    }
                    else
                    {
                        WaterGeometryData* geometryData = geometry->unknown138;
                        geometryData->unknown074 = 0;
                        if (!(waterObject->spWaterObject_m_pObject->m_uFlags_Flags & 1) && ComputeWaterVisibility(waterObject, viewPoint, apCullingProcess))
                        {
                            waterObject->ucFlags |= 1;
                            if (waterObject->spWaterReflections_m_pObject && !bUnderWater)
                                waterObject->spWaterReflections_m_pObject->unknown010 |= 1;
                            if (waterObject->spWaterNormals_m_pObject)
                                waterObject->spWaterNormals_m_pObject->unknown010 |= 1;
                            if (waterObject->spWaterDisplacement_m_pObject)
                            {
                                unsigned int stencilBit = waterObject->spWaterDisplacement_m_pObject->SetStencilBit();
                                if (stencilBit)
                                {
                                    waterObject->spWaterDisplacement_m_pObject->ucFlags |= 1;
                                    geometryData->unknown074 = 1 << stencilBit;
                                }
                            }
                            if (waterObject->spWaterRipplesObject_m_pObject && !(waterObject->spWaterRipplesObject_m_pObject->m_uFlags_Flags & 1))
                            {
                                NiUpdateData tmp;
                                tmp.fTime = BSShaderManager_St_fTimerValues_2;
                                tmp.pCamera = 0;
                                tmp.unknown010 = 1;
                                tmp.FadeNodeDepth = 0;
                                waterObject->spWaterRipplesObject_m_pObject->Update(tmp);
                            }
                        }
                        else
                        {
                            WaterObjects[index]->ucFlags &= ~1;
                        }
                    }
                }
            }
        }

        if (bNearFrustum && pwaterForm)
        {
            unsigned int colour = pwaterForm->Data.UnderwaterFogColor;
            unsigned char r = (unsigned char)colour;
            unsigned char g = (unsigned char)((unsigned short)colour >> 8);
            unsigned char b = (unsigned char)(colour >> 16);
            color.a = 1.0f;
            color.r = r * (1.0f / 255.0f);
            color.g = g * (1.0f / 255.0f);
            color.b = b * (1.0f / 255.0f);
            BSWaterShader_kUnderwaterFogColor = ToLinearA(color);
            color.r = pwaterForm->Data.UnderwaterFogDistFar;
            color.g = pwaterForm->Data.UnderwaterFogDistNear;
            color.b = pwaterForm->Data.UnderwaterFogAmount;
            color.a = 0.0f;
            BSWaterShader_kUnderwaterFogParams = color;
        }
        else if (bUnderWater && pCurrentWaterType)
        {
            unsigned int colour = pCurrentWaterType->Data.UnderwaterFogColor;
            unsigned char r = (unsigned char)colour;
            unsigned char g = (unsigned char)((unsigned short)colour >> 8);
            unsigned char b = (unsigned char)(colour >> 16);
            color.a = 1.0f;
            color.r = r * (1.0f / 255.0f);
            color.g = g * (1.0f / 255.0f);
            color.b = b * (1.0f / 255.0f);
            BSWaterShader_kUnderwaterFogColor = ToLinearA(color);
            color.r = pCurrentWaterType->Data.UnderwaterFogDistFar;
            color.g = pCurrentWaterType->Data.UnderwaterFogDistNear;
            color.b = pCurrentWaterType->Data.UnderwaterFogAmount;
            color.a = 0.0f;
            BSWaterShader_kUnderwaterFogParams = color;
        }
        }

        iAccumulationCount = 0;
        unsigned int updatedReflections = 0;
        if (WaterReflections.QSize() > 0)
        {
            for (int index = (int)WaterReflections.QSize() - 1; index >= 0; --index)
            {
                TESWaterReflections* reflection = WaterReflections[index];
                unsigned short flags = reflection->usFlags;
                bool stencil = (flags >> 1) & 1;
                if (reflection->GetRefCount() == 1)
                {
                    NiObjectGarbage::Add(NiPointer<NiRefObject>(WaterReflections[index]));
                    WaterReflections.RemoveFast(index, 1);
                }
                else if (stencil)
                {
                    reflection->usFlags = flags | 0x800;
                }
                else
                {
                    if (updatedReflections >= 7)
                        reflection->usFlags = flags | 0x800;
                    if (reflection->Update())
                        ++updatedReflections;
                }
            }
        }

        if (WaterNormals.QSize() > 0)
        {
            for (int index = (int)WaterNormals.QSize() - 1; index >= 0; --index)
            {
                TESWaterNormals* normals = WaterNormals[index];
                if (normals->GetRefCount() == 1)
                {
                    NiObjectGarbage::Add(NiPointer<NiRefObject>(WaterNormals[index]));
                    WaterNormals.RemoveFastInline(index, 1);
                }
                else
                {
                    normals->Update();
                }
            }
        }

        if (WaterDisplacements.QSize() > 0)
        {
            for (int index = (int)WaterDisplacements.QSize() - 1; index >= 0; --index)
            {
                TESWaterDisplacement* displacement = WaterDisplacements[index];
                if (displacement->GetRefCount() == 1)
                {
                    displacement->spDisplacementGeometry->SetAppCulled(true);
                    NiObjectGarbage::Add(NiPointer<NiRefObject>(WaterDisplacements[index]));
                    WaterDisplacements.RemoveFastInline(index, 1);
                }
            }
        }

        UpdateWaterDisplacementGeometry();
        UpdateWaterDisplacementSimulation();
        WaterLock.Unlock();
    }

    TES* tes = tes_2;
    if (tes->pInteriorCell && !tes->pInteriorCell->UsesSkyLighting())
    {
        BSWaterShaderProperty_WaterColorMult.r = NiColorA_WHITE.r;
        BSWaterShaderProperty_WaterColorMult.g = NiColorA_WHITE.g;
        BSWaterShaderProperty_WaterColorMult.b = NiColorA_WHITE.b;
        BSWaterShaderProperty_WaterColorMult.a = NiColorA_WHITE.a;
    }
    else
    {
        Sky* sky = tes_2->pSky;
        BSWaterShaderProperty_WaterColorMult.r = sky->unknown150;
        BSWaterShaderProperty_WaterColorMult.g = sky->unknown154;
        BSWaterShaderProperty_WaterColorMult.b = sky->unknown158;
        BSWaterShaderProperty_WaterColorMult.a = 1.0f;
    }
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
