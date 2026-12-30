// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <float.h>
#include <math.h>
#include <new>
#include "shared/NiFrustum.h"
#include "types/BSEffectShaderData.h"
#include "types/BSMultiBound.h"

// @f4 0x1407de5a0  shared/water/TESWater.cpp:1097
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;
extern bool TESWaterSystem_bUseWater_uValue_str;
extern bool TESWaterSystem_bUseCubeMapReflections_uValue_str;
extern bool TESWaterSystem_bForceHighDetailReflections_uValue_str;
extern bool TESWaterSystem_bAutoWaterSilhouetteReflections_uValue_str;
extern bool TESWaterSystem_bUseWaterDisplacements_uValue_str;

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

extern const NiRTTI BSMultiBoundAABB_ms_RTTI;

class NiNode;
class BSGeometry;
class BSFadeNode;
class NiCamera;
class NiTexture : public NiRefObject
{
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int uiFlags;
    unsigned int uiRenderObjects;
    unsigned int uiFadeNodeDepth;
};


class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiAVObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void* IsTriStrips();
    virtual BSGeometry* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
    virtual void* CreateClone(void* arCloning);
    virtual void LoadBinary(void* arStream);
    virtual void LinkObject(void* arStream);
    virtual bool RegisterStreamables(void* arStream);
    virtual void SaveBinary(void* arStream);
    virtual bool IsEqual(NiAVObject* apObject);
    virtual void ProcessClone(void* arCloning);
    virtual void PostLinkObject(void* arStream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void* GetGroup() const;
    virtual void SetGroup(void* apGroup);
    virtual void SetSelectiveUpdateFlags(bool& abSelectiveUpdate, bool abSelectiveUpdateTransforms, bool& abRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int auiFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int auiFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int auiFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void SetAppCulled(bool abAppCulled);

    void Update(NiUpdateData& arData);
    bool GetFlag(uint64_t auiMask) const { return (m_uFlags & auiMask) != 0; }

    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_spExtraData;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    virtual void SetAppCulledNode(bool abAppCulled);
    virtual void UpdateUpwardPass(NiUpdateData& arData);
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void UpdateRigidDownwardPassNode(NiUpdateData& arData);
    virtual void UpdatePropertiesUpward(void* apState);
    virtual void UpdateSelectedNode(NiUpdateData& arData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* apEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(void* arCuller);
    virtual void SetChildAt(unsigned int auiIndex, NiAVObject* apChild, bool abFirstAvail);
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> m_kChildren;
    uint64_t uiChildMeshLODCount;
};

class NiPlane
{
public:
    NiPlane(const NiPoint3& arNormal, float afConstant);
    NiPlane(const NiPoint3& arNormal, const NiPoint3& arPoint);

    NiPoint3 m_kNormal;
    float m_fConstant;
};

class BSShaderMaterial
{
public:
    virtual ~BSShaderMaterial();
};

class BSWaterShaderMaterial;

class BSRenderPass;
class BSShaderProperty
{
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    void* vtable;
    unsigned int m_uiRefCount;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_spExtraData;
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    BSRenderPass* pRenderPassList;
    BSRenderPass* pDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
    unsigned int uiLastAccumTime;
    float fLODFade;
    uint64_t unk68;
};

class BSWaterShaderProperty : public BSShaderProperty
{
public:
    bool GetWaterFlag(unsigned int auiFlag) const { return (uiWaterFlags & auiFlag) > 0; }
    void SetWaterFlag(unsigned int auiFlag, bool abSet)
    {
        if (abSet)
            uiWaterFlags |= auiFlag;
        else
            uiWaterFlags &= ~auiFlag;
    }

    unsigned int uiWaterFlags;
    unsigned int iStencilMask;
    NiPlane kWaterPlane;
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    void* spEffectState;
    BSShaderProperty* spShaderProperty;
};

class BSFadeNode : public NiNode
{
public:
    uint64_t unk140;
    uint64_t unk148;
    uint64_t kLightData_lLightList_pBuffer;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t kGeomArray_pBuffer;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t MergedGeomBounds_pBuffer;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    float fCurrentFade;
};

class BSWaterShaderMaterial : public BSShaderMaterial
{
public:
    BSWaterShaderMaterial();
    virtual ~BSWaterShaderMaterial();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiPointer<NiTexture> spReflectionTexture;
    uint64_t spNormalMap01_m_pObject;
    uint64_t spNormalMap02_m_pObject;
    uint64_t spNormalMap03_m_pObject;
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
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
};

class SpellItem;
class TESObjectACTI;
class TESWaterForm
{
public:
    void UpdateWaterMaterial(BSWaterShaderMaterial* apMaterial) const;
    void SetWaterMaterial(BSWaterShaderMaterial* apMaterial);

    void* vtable;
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
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    SpellItem* pConsumeSpell;
    SpellItem* pContactSpell;
    NiPointer<NiTexture> spNoiseTexture0;
    NiPointer<NiTexture> spNoiseTexture1;
    NiPointer<NiTexture> spNoiseTexture2;
    TESObjectACTI* pPlaceableAutoWater;
    TESObjectACTI* pPlaceableLODWater;
    BSWaterShaderMaterial* pWaterShaderMaterial;
};

class TESWaterReflectionTarget
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    NiTexture* pTexture;
};

class TESWaterReflections : public NiRefObject
{
public:
    TESWaterReflections(const NiPlane& arPlane, BSWaterShaderMaterial* apMaterial, unsigned short ausFlags, const char* apCubeMapName);

    unsigned short usFlags;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spCubeMapCamera_m_pObject;
    uint64_t spSorter_m_pObject;
    uint64_t pCullingProcess;
    TESWaterReflectionTarget* pRenderTarget;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
};

class TESWaterNormals : public NiRefObject
{
public:
    TESWaterNormals(TESWaterForm* apWaterForm, BSWaterShaderMaterial* apMaterial);
    void Update();

    uint64_t unk10;
    TESWaterForm* pWaterForm;
    uint64_t unk020;
    uint64_t spWaterMaterial_pPtr;
    uint64_t hNormalMap01_pEntry;
    uint64_t hNormalMap02_pEntry;
    uint64_t hNormalMap03_pEntry;
};

class TESWaterDisplacement : public NiRefObject
{
public:
    TESWaterDisplacement(float afHeight, TESWaterForm* apWaterForm, BSWaterShaderMaterial* apMaterial);

    uint64_t spWaterMaterial_pPtr;
    uint64_t pWaterType;
    uint64_t unk20;
    uint64_t unk28;
    NiPointer<NiAVObject> spDisplacementGeometry;
};

class BSMultiBoundShape : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;

    unsigned int uiCullResult;
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
};


class BSMultiBoundNode : public NiNode
{
public:
    NiPointer<BSMultiBound> spMultiBound;
};

class TESWaterObject : public NiRefObject
{
public:
    TESWaterObject(NiAVObject* apWaterObj);

    // the class allocator: water objects live on the memory manager's heap
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    NiPlane kPlane;
    NiPointer<NiAVObject> spWaterObject;
    NiPointer<NiAVObject> spRipples;
    TESWaterForm* pWaterType;
    NiPointer<TESWaterReflections> spReflections;
    NiPointer<TESWaterNormals> spNormals;
    NiPointer<TESWaterDisplacement> spDisplacement;
    BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> MultiBoundShapes;
    unsigned char ucFlags;
};

class BGSAutoWater
{
public:
    NiAVObject* CloneWaterRipples();
};

class ExtraDataList
{
public:
    const char* GetWaterEnvMapName();
};

class TESObjectCELL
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
    ExtraDataList* pExtraList;
};

class TESWorldSpace
{
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t TextureName_pData;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t CellMap_pTerminator;
    uint64_t unk060;
    uint64_t CellMap_pTable;
    uint64_t pPersistentCell;
    uint64_t pTerrainManager;
    uint64_t pClimate;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t FixedPersistentRefMap_pTerminator;
    uint64_t unk0b8;
    uint64_t FixedPersistentRefMap_pTable;
    uint64_t MobilePersistentRefs_pBuffer;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t OverlappedMultiboundMap_pTerminator;
    uint64_t unk100;
    uint64_t OverlappedMultiboundMap_pTable;
    uint64_t pSkyCell;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t LocationMap_pTerminator;
    uint64_t unk138;
    uint64_t LocationMap_pTable;
    uint64_t TeleportDoorCache_pBuffer;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t spPortalGraph_m_pObject;
    uint64_t pMultiboundRefMap;
    uint64_t pRefMultiboundMap;
    uint64_t spMultiboundNode_m_pObject;
    uint64_t spPortalSharedNode_m_pObject;
    uint64_t pParentWorld;
    uint64_t pLightingTemplate;
    uint64_t pWorldWater;
    uint64_t pLODWater;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t pMusicType;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t OffsetDataMap_m_ppkHashTable;
    uint64_t unk200;
    uint64_t cEditorID_pString;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t pEncounterZone;
    uint64_t pLocation;
    uint64_t unk238;
    uint64_t CanopyShadowTexture_TextureName_pData;
    uint64_t unk248;
    BSFixedString WaterEnvMap;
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
};

extern TES* tes;
extern BGSAutoWater* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;

namespace BSTextureDB
{
    bool ExistsIn(const char* apName);
}


class NiCamera : public NiAVObject
{
public:
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    NiFrustum m_kViewFrustum;
};

NiCamera* Main_WorldRootCamera();

class NiVisibleArray;

class NiCullingProcess
{
public:
    virtual ~NiCullingProcess();
    void SetFrustum(const NiFrustum& arFrustum);

    void* pVisibleArray;
    NiVisibleArray* pCullingStack;
    NiCamera* m_pkCamera;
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
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
};

class BSCullingProcess : public NiCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray* apVisibleSet);
    virtual ~BSCullingProcess();
};

class ShadowSceneNode
{
public:
    void UpdateMultiboundVisibility(BSMultiBoundNode* apNode, const NiPoint3& arViewPoint, BSCullingProcess& arCuller);
};

extern ShadowSceneNode* BSShaderManager_St;
extern BSFadeNode* BSFadeNode_spNullFadeNode;

unsigned int BSTArray_Add_TESWaterObject(BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator>* apArray, TESWaterObject* apItem);
bool BSTArray_AppendTo_BSMultiBoundAABB(const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>* apArray, BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>& arOther);

enum MEM_CONTEXT : int { MC_WATER_SYSTEM = 0x22 };

// Sets the calling thread's memory context id for a scope and restores the previous id when the scope ends.
// Q14: private stand-in for the engine's scoped memory context; the enumerator's real name is not known.
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT aeMemContext) : eOldMemContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = aeMemContext;
    }
    ~AutoMemContext() { etMemContextS = eOldMemContext; }

    MEM_CONTEXT eOldMemContext;
};

class TESWaterSystem : public BSTSingletonSDM<TESWaterSystem, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool AddWater(NiAVObject* apWaterObj, TESWaterForm* apWaterType, float afForcedHeight,
        const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>* apMultiBoundShapeA,
        bool abNoDisplacements, bool abProceduralWater);
    TESWaterReflections* FindWaterReflection(const NiPlane& arPlane);
    TESWaterReflections* FindWaterReflectionCubeMap(bool abUseCubeMap);
    TESWaterNormals* FindWaterNormals(const TESWaterForm* apWaterForm)
    {
        for (unsigned int n = 0; n < WaterNormals.size; ++n)
        {
            if (static_cast<NiPointer<TESWaterNormals>*>(WaterNormals.data)[n]->pWaterForm == apWaterForm)
                return static_cast<NiPointer<TESWaterNormals>*>(WaterNormals.data)[n];
        }
        return 0;
    }
    TESWaterDisplacement* FindWaterDisplacement(float afHeight, const TESWaterForm* apWaterForm);
    bool EnableWaterSystem();

    BSFixedString* pTag;
    int iAccumulationCount;
    int iGlobalGetWaterGeometryCount;
    BSTArray<NiPointer<TESWaterObject>, BSTArrayHeapAllocator> WaterObjects;
    BSTArray<NiPointer<TESWaterReflections>, BSTArrayHeapAllocator> WaterReflections;
    BSTArray<NiPointer<TESWaterNormals>, BSTArrayHeapAllocator> WaterNormals;
    BSTArray<NiPointer<TESWaterDisplacement>, BSTArrayHeapAllocator> WaterDisplacements;
    float fBlendTimer;
    NiPoint2 fLastDisplaceOffset;
    NiPointer<NiNode> spWaterRoot;
    TESWaterForm* pCurrentWaterType;
    unsigned int uiNumExteriorReflectionsAllowed;
    unsigned int uiNumInteriorReflectionsAllowed;
    TESWorldSpace* pCustomWorldSpace;
    bool bWaterEnabled;
    int iLODWaterObjects;
    bool bUnderWater;
    bool bPartiallyUnderWater;
    bool bWaterVisible;
    unsigned int iLastFrameCounter;
    float fCameraWaterHeight;
    bool bForceWaterUpdate;
    bool bDisplayWaterSoundPlacement;
    bool bForceWaterSettings;
    bool bWaterRipplesEnabled;
    bool bClearDisplacementSimulation;
    int iMaxActorDisplacement;
    int iActiveWaterGroups;
    float fTimeSinceLastRipplePlaced;
    uint64_t WadingWaterMap[4];
    uint64_t ActorsInWaterList[3];
    bool bSkipNextUpdate;
    TESObjectCELL* pLastWaterCell;
    BSSpinLock WaterLock;
    NiPointer<NiAVObject> spDefaultDisplacementWaterObject;
};

// Appends a copy of arItem: grows the array by one element, then copy-constructs it in place.
template <class T>
inline void ArrayAdd(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arItem)
{
    unsigned int uiIndex = arArray.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arArray), arArray.capacity, sizeof(T));
    if (uiIndex != UINT32_MAX)
        new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
}

// Run-time type test: walks the object's chain of type descriptors.
inline bool IsKindOfRTTI(const NiRTTI* apRTTI, const BSMultiBoundShape* apObject)
{
    const NiRTTI* pRTTI = apObject->GetRTTI();
    while (pRTTI)
    {
        if (pRTTI == apRTTI)
            return true;
        pRTTI = pRTTI->m_pkBaseRTTI;
    }
    return false;
}

// src: PC_PDB_2019 0x1407de5a0
bool TESWaterSystem::AddWater(NiAVObject* apWaterObj, TESWaterForm* apWaterType, float afForcedHeight,
    const BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>* apMultiBoundShapeA,
    bool abNoDisplacements, bool abProceduralWater)
{
    if (!TESWaterSystem_bUseWater_uValue_str)
        return false;

    AutoMemContext kMemContext(MC_WATER_SYSTEM);
    BSAutoLock<BSSpinLock> kLock(WaterLock);

    if (apWaterObj && apWaterObj->IsTriShape())
    {
        TESWaterObject* pWaterObj = new TESWaterObject(apWaterObj);

        if (abProceduralWater)
        {
            pWaterObj->ucFlags |= 8;
            pWaterObj->spRipples = BSTSingletonSDMBase_pinstanceS_BGSAutoWater->CloneWaterRipples();
            NiPoint3 kRipplePos = apWaterObj->m_kWorld.m_Translate;
            kRipplePos.z += 5.0f;
            pWaterObj->spRipples->m_kLocal.m_Translate = kRipplePos;
            pWaterObj->spRipples->SetAppCulled(!bWaterRipplesEnabled);
            if (pWaterObj->spRipples->GetFlag(0x4000))
            {
                BSFadeNode* pFadeNode = pWaterObj->spRipples->IsFadeNode();
                if (pFadeNode)
                {
                    pFadeNode->m_uFlags |= 0x8000;
                    pFadeNode->fCurrentFade = 1.0f;
                }
            }
            pWaterObj->spRipples->Update(NiUpdateData());
            spWaterRoot->AttachChild(pWaterObj->spRipples, true);
        }

        pWaterObj->pWaterType = apWaterType;
        // Q14: declared first and assigned after
        NiPoint3 n;
        n = apWaterObj->m_kWorld.m_Rotate * NiPoint3(0.0f, 0.0f, 1.0f);
        if (afForcedHeight != FLT_MAX)
            pWaterObj->kPlane = NiPlane(n, afForcedHeight);
        else
            pWaterObj->kPlane = NiPlane(n, apWaterObj->m_kWorld.m_Translate);

        const NiPlane& rkPlane = pWaterObj->kPlane;
        if (!abNoDisplacements)
        {
            if (fabsf(rkPlane.m_kNormal.x - NiPoint3::UNIT_Z.x) >= 0.01f
                || fabsf(rkPlane.m_kNormal.y - NiPoint3::UNIT_Z.y) >= 0.01f
                || fabsf(rkPlane.m_kNormal.z - NiPoint3::UNIT_Z.z) >= 0.01f)
                abNoDisplacements = true;
        }

        BSWaterShaderProperty* pProperty = static_cast<BSWaterShaderProperty*>(static_cast<BSGeometry*>(apWaterObj)->spShaderProperty);
        if (pProperty->GetWaterFlag(2))
            pWaterObj->ucFlags |= 2;
        else
            pWaterObj->ucFlags &= ~2;
        if (abNoDisplacements)
        {
            pWaterObj->ucFlags |= 4;
            pProperty->uiWaterFlags &= ~1u;
        }
        // Q14: copied from the member rather than through rkPlane
        pProperty->kWaterPlane = pWaterObj->kPlane;
        BSWaterShaderMaterial* pMaterial = apWaterType->pWaterShaderMaterial;

        if (!pMaterial)
        {
            BSWaterShaderMaterial kmat;
            apWaterType->UpdateWaterMaterial(&kmat);
            pProperty->SetMaterial(&kmat, false);
            pMaterial = static_cast<BSWaterShaderMaterial*>(pProperty->pMaterial);
            apWaterType->SetWaterMaterial(pMaterial);
        }
        else
        {
            pProperty->SetMaterial(pMaterial, false);
        }

        if (pProperty->GetWaterFlag(0x40))
        {
            bool bUseCubeMap = TESWaterSystem_bUseCubeMapReflections_uValue_str;
            bool bCubeMapExists = false;
            TESWorldSpace* pWorldSpace = pCustomWorldSpace;
            if (!pWorldSpace)
                pWorldSpace = tes->GetWorldSpace();
            TESObjectCELL* pInterior = pCustomWorldSpace ? 0 : tes->pInteriorCell;
            const char* pCubeMapName = "Data\\Textures\\Cubemaps\\QuickSky_e.dds";
            if (bUseCubeMap)
            {
                if (pInterior)
                    pCubeMapName = pInterior->pExtraList->GetWaterEnvMapName();
                else if (pWorldSpace)
                    pCubeMapName = pWorldSpace->WaterEnvMap.QString();
                if (pCubeMapName)
                {
                    if (BSTextureDB::ExistsIn(pCubeMapName))
                        bCubeMapExists = true;
                }
            }

            NiPointer<TESWaterReflections> spReflections;
            if (bUseCubeMap)
            {
                spReflections = FindWaterReflectionCubeMap(bCubeMapExists);
                pProperty->uiWaterFlags |= 0x2000;
            }
            else
            {
                spReflections = FindWaterReflection(rkPlane);
            }

            if (spReflections)
            {
                pWaterObj->spReflections = spReflections;
                if (pProperty->pMaterial)
                    static_cast<BSWaterShaderMaterial*>(pProperty->pMaterial)->spReflectionTexture = spReflections->pRenderTarget ? spReflections->pRenderTarget->pTexture : 0;
            }
            else
            {
                unsigned short usFlags = 0;
                if (pInterior)
                {
                    usFlags |= 8;
                    if (TESWaterSystem_bForceHighDetailReflections_uValue_str)
                        usFlags |= 0x40;
                    else if (bCubeMapExists)
                    {
                        pProperty->uiWaterFlags |= 0x2000;
                        usFlags |= 2;
                    }
                    else
                        usFlags |= 0x400;
                }
                else if (bUseCubeMap)
                {
                    if (bCubeMapExists)
                        usFlags |= 2;
                    else
                        usFlags |= 4;
                    pProperty->uiWaterFlags |= 0x2000;
                }
                else
                {
                    if (TESWaterSystem_bForceHighDetailReflections_uValue_str)
                        usFlags |= 0x40;
                    else
                        usFlags |= 0x520;
                }

                NiPointer<TESWaterReflections> spNewReflections = new TESWaterReflections(rkPlane, pMaterial, usFlags, pCubeMapName);
                if (!bUnderWater && !bCubeMapExists)
                    spNewReflections->usFlags |= 1;
                if ((pProperty->GetWaterFlag(0x400) || pProperty->GetWaterFlag(2)) && TESWaterSystem_bAutoWaterSilhouetteReflections_uValue_str)
                    spNewReflections->usFlags |= 0x10;
                ArrayAdd(WaterReflections, spNewReflections);
                pWaterObj->spReflections = spNewReflections;
            }
        }

        NiPointer<TESWaterNormals> spNormals = FindWaterNormals(pWaterObj->pWaterType);
        if (spNormals)
        {
            pWaterObj->spNormals = spNormals;
        }
        else
        {
            NiPointer<TESWaterNormals> spNewNormals = new TESWaterNormals(pWaterObj->pWaterType, pMaterial);
            ArrayAdd(WaterNormals, spNewNormals);
            pWaterObj->spNormals = spNewNormals;
            spNewNormals->Update();
        }

        if (TESWaterSystem_bUseWaterDisplacements_uValue_str && !pProperty->GetWaterFlag(2) && (pWaterObj->ucFlags & 4) == 0)
        {
            float fHeight = pWaterObj->kPlane.m_fConstant;
            NiPointer<TESWaterDisplacement> spDisplacement = FindWaterDisplacement(fHeight, apWaterType);
            if (spDisplacement)
            {
                pWaterObj->spDisplacement = spDisplacement;
            }
            else
            {
                NiPointer<TESWaterDisplacement> spNewDisplacement = new TESWaterDisplacement(fHeight, apWaterType, pMaterial);
                spNewDisplacement->spDisplacementGeometry->SetAppCulled(true);
                BSWaterShaderProperty* pDisplacementProperty =
                    static_cast<BSWaterShaderProperty*>(spNewDisplacement->spDisplacementGeometry->IsGeometry()->spShaderProperty);
                pDisplacementProperty->SetMaterial(pProperty->pMaterial, false);
                pDisplacementProperty->uiWaterFlags |= 4;
                pDisplacementProperty->SetWaterFlag(0x40, pProperty->GetWaterFlag(0x40));
                pDisplacementProperty->SetWaterFlag(0x80, pProperty->GetWaterFlag(0x80));
                pDisplacementProperty->SetWaterFlag(0x2000, pProperty->GetWaterFlag(0x2000));
                pDisplacementProperty->kWaterPlane = pProperty->kWaterPlane;
                ArrayAdd(WaterDisplacements, spNewDisplacement);
                pWaterObj->spDisplacement = spNewDisplacement;
            }
        }

        if (apMultiBoundShapeA)
            BSTArray_AppendTo_BSMultiBoundAABB(apMultiBoundShapeA, pWaterObj->MultiBoundShapes);

        BSFadeNode* pFadeNode = pProperty->pFadeNode;
        if (pFadeNode != BSFadeNode_spNullFadeNode && pFadeNode)
        {
            pFadeNode->m_uFlags |= 0x8000;
            pFadeNode->fCurrentFade = 1.0f;
        }

        BSTArray_Add_TESWaterObject(&WaterObjects, pWaterObj);

        BSCullingProcess kcullproc(0);
        kcullproc.m_pkCamera = Main_WorldRootCamera();
        kcullproc.SetFrustum(Main_WorldRootCamera()->m_kViewFrustum);
        NiCamera* pCamera = Main_WorldRootCamera();
        NiPoint3 kviewPoint = pCamera->m_kWorld.m_Translate;
        BSMultiBoundNode* pMultiBoundNode = static_cast<BSMultiBoundNode*>(pWaterObj->spWaterObject->m_pkParent);
        BSMultiBoundShape* pShape = pMultiBoundNode->spMultiBound->spShape;
        pShape->uiCullResult = 0;
        BSShaderManager_St->UpdateMultiboundVisibility(pMultiBoundNode, kviewPoint, kcullproc);
        if (IsKindOfRTTI(&BSMultiBoundAABB_ms_RTTI, pShape))
        {
            NiPointer<BSMultiBoundAABB> spAABB = static_cast<BSMultiBoundAABB*>(pShape);
            ArrayAdd(pWaterObj->MultiBoundShapes, spAABB);
        }
    }

    EnableWaterSystem();
    return true;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
