// Functions of game/ai/camera/WorldCameraMode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/BGSDistantObjectBlock.h"
#include "types/BGSTerrainChunk.h"
#include "types/ImageSpaceBaseData.h"
#include "types/ImageSpaceManager.h"
#include "types/TESWaterReflections.h"
#include "types/BGSTerrainNode.h"
#include "types/BGSTerrainManager.h"
#include "types/TESWaterSystem.h"
#include "types/TESObjectCELL.h"
#include "shared/Visitor.h"
#include "types/WorldCameraMode.h"
#include "enums/BSContainer.h"
#include "types/Sky.h"

// @f4 0x140840b60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorldCameraMode_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool WorldCameraMode_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_WorldCameraMode_lambda_3917b636_operator_call

// @f4 0x140840bb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorldCameraMode_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool WorldCameraMode_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_WorldCameraMode_lambda_4b841932_operator_call

// @f4 0x140840c00  game/ai/camera/WorldCameraMode.cpp:248
namespace ns_WorldCameraMode_ReturnAllToNormal {
extern "C" void WorldCameraMode_UndoCameraMoveTransition();
extern "C" void WorldCameraMode_ReturnWorldToNormal();
extern "C" void* Main_GetCameraPortalGraphEntry(void* self);
extern "C" void* appMain;
extern "C" uint8_t WorldCameraMode_bSwitchLODImmediately;
extern "C" uint8_t WorldCameraMode_bUndidCameraMoveTransition;
extern "C" uint8_t WorldCameraMode_bInMapMode;
extern "C" uint8_t BGSTerrainManager_bLockedUpdates;

extern "C" void WorldCameraMode_ReturnAllToNormal()
{
    WorldCameraMode_UndoCameraMoveTransition();
    if (WorldCameraMode_bInMapMode != 0) {
        if (WorldCameraMode_bSwitchLODImmediately != 0) {
            WorldCameraMode_ReturnWorldToNormal();
        }
        if (WorldCameraMode_bUndidCameraMoveTransition == 0) {
            WorldCameraMode_UndoCameraMoveTransition();
        }
        BGSTerrainManager_bLockedUpdates = 0;
        void* obj = Main_GetCameraPortalGraphEntry(appMain);
        *(reinterpret_cast<uint8_t*>(obj) + 0x139) = 1;
        WorldCameraMode_bInMapMode = 0;
    }
}
}   // namespace ns_WorldCameraMode_ReturnAllToNormal

// @f4 0x140840c60  game/ai/camera/WorldCameraMode.cpp:255

extern void* pPlayer_2;
extern uint8_t WorldCameraMode_bInMapMode;
extern void* tes_2;
extern void* sWorldDefaultWorldSpace_G_uValue_str;
extern void* BGSTerrainManager_spLODLandRoot;
extern uint8_t WorldCameraMode_bUndidCameraMoveTransition;
extern uint8_t BGSTerrainManager_bEnablePrecompVis;
extern uint8_t WorldCameraMode_bLODCulled;
extern void* Main_spWorldRoot;
extern void* appMain;
extern uint8_t BGSTerrainManager_bLockedUpdates;
extern void* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern uint8_t WorldCameraMode_bPreviousUnderwater;
extern uint8_t BSShaderAccumulator_bSimpleWaterMode;
extern uint8_t WorldCameraMode_bSwitchLODImmediately;

struct Object;

struct GlobalRoot
{
    uint8_t unk00[0x8b0];
    Object* actor;
};

struct TES
{
    uint8_t unk00[0x58];
    uint64_t pInteriorCell;
};


struct Settings
{
    uint8_t unk00[0x108];
    uint8_t unk108;
};

struct Target
{
    uint8_t unk00[0xa0];
    uint8_t unkA0;
};

struct Holder
{
    uint8_t unk00[0x140];
    Target* unk140;
};

struct DialogState
{
    uint8_t unk00[0x139];
    uint8_t unk139;
};

struct Effect
{
    uint8_t unk00[0x10];
    uint16_t flags10;
};

struct PlayerState
{
    uint8_t unk00[0xa0];
    Object* currentActor;
    uint64_t unkA8;
    uint8_t unkB0;
};

Object* TES_GetWorldSpace(TES* controller);
Object* TESWorldSpace_GetParentWorldSimple(Object* actor);
Object* TESForm_GetFormByEditorID_char(void* source);
BGSTerrainManager* TESWorldSpace_GetTerrainManager(Object* actor, uint32_t index);
void BGSTerrainManager_Update(BGSTerrainManager* cell, void* data, int* mode, uint32_t flags);
DialogState* Main_GetCameraPortalGraphEntry(void* source);
Effect* TESWaterSystem_FindWaterReflectionCubeMap(PlayerState* player, uint32_t index);
void WorldCameraMode_Update();
void WorldCameraMode_SwitchWorldToLOD();

void WorldCameraMode::DoImmediateTransition()
{
    GlobalRoot* root = (GlobalRoot*)pPlayer_2;
    WorldCameraMode_bInMapMode = 1;
    Object* actor = root->actor;

    if (!actor)
        actor = TES_GetWorldSpace((TES*)tes_2);

    while (actor && TESWorldSpace_GetParentWorldSimple(actor))
        actor = TESWorldSpace_GetParentWorldSimple(actor);

    if (!actor)
        actor = TESForm_GetFormByEditorID_char(sWorldDefaultWorldSpace_G_uValue_str);

    if (actor && !TESWorldSpace_GetTerrainManager(actor, 0)->bHasLOD)
        actor = TESForm_GetFormByEditorID_char(sWorldDefaultWorldSpace_G_uValue_str);

    Settings* settings = (Settings*)BGSTerrainManager_spLODLandRoot;
    WorldCameraMode_bUndidCameraMoveTransition = 0;
    uint8_t enabled = settings->unk108 & 1;
    BGSTerrainManager_bEnablePrecompVis = 0;
    WorldCameraMode_bLODCulled = enabled;

    TES* controller = (TES*)tes_2;
    if (controller->pInteriorCell == 0 && actor == TES_GetWorldSpace(controller))
    {
        int mode = 2;
        Target* target = ((Holder*)Main_spWorldRoot)->unk140;
        BGSTerrainManager_Update(TESWorldSpace_GetTerrainManager(actor, 0), &target->unkA0, &mode, 0);
    }

    BGSTerrainManager_bLockedUpdates = 1;
    Main_GetCameraPortalGraphEntry(appMain)->unk139 = 0;

    PlayerState* player = (PlayerState*)BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
    WorldCameraMode_bPreviousUnderwater = player->unkB0;
    Effect* effect = TESWaterSystem_FindWaterReflectionCubeMap(player, 0);
    if (effect)
        effect->flags10 |= 0x1000;

    BSShaderAccumulator_bSimpleWaterMode = 1;
    ((PlayerState*)BSTSingletonSDMBase_pinstanceS_TESWaterSystem)->currentActor = actor;
    ((PlayerState*)BSTSingletonSDMBase_pinstanceS_TESWaterSystem)->unkB0 = 0;
    WorldCameraMode_Update();

    if (WorldCameraMode_bSwitchLODImmediately)
        WorldCameraMode_SwitchWorldToLOD();
}


// @f4 0x140840e00  game/ai/camera/WorldCameraMode.cpp:351
namespace ns_WorldCameraMode_UndoImmediateTransition {
extern "C" void WorldCameraMode_ReturnWorldToNormal();
extern "C" void WorldCameraMode_UndoCameraMoveTransition();
extern "C" void* Main_GetCameraPortalGraphEntry(void* self);
extern "C" char WorldCameraMode_bInMapMode;
extern "C" char WorldCameraMode_bSwitchLODImmediately;
extern "C" char WorldCameraMode_bUndidCameraMoveTransition;
extern "C" char BGSTerrainManager_bLockedUpdates;
extern "C" void* appMain;

extern "C" void WorldCameraMode_UndoImmediateTransition()
{
    if (WorldCameraMode_bInMapMode == 0) {
        return;
    }
    if (WorldCameraMode_bSwitchLODImmediately != 0) {
        WorldCameraMode_ReturnWorldToNormal();
    }
    if (WorldCameraMode_bUndidCameraMoveTransition == 0) {
        WorldCameraMode_UndoCameraMoveTransition();
    }
    void* self = appMain;
    BGSTerrainManager_bLockedUpdates = 0;
    void* obj = Main_GetCameraPortalGraphEntry(self);
    *(reinterpret_cast<uint8_t*>(obj) + 0x139) = 1;
    WorldCameraMode_bInMapMode = 0;
}
}   // namespace ns_WorldCameraMode_UndoImmediateTransition

// @f4 0x140840e60  game/ai/camera/WorldCameraMode.cpp:295
namespace ns_WorldCameraMode_DoCameraMoveTransition {
struct LocalType;
struct Type;
struct Result4;
struct Result6;
struct Type4_98;
struct Type5_80;
class NiAVObject;
class Type7_18;

struct LocalType
{
	char pad00[0x98];
	Type4_98* p98;
};

struct Type
{
	char pad00[0x48];
	unsigned __int64 u48;
};

struct Result4
{
	char pad00[0x738];
	unsigned __int64 u738;
};

struct Result6
{
	char pad00[0x10];
	unsigned short u10;
};

struct Type4_98
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x50];
	Type5_80* p80;
};

struct Type5_80
{
	char pad00[0x10];
	NiAVObject* p10;
	Type7_18* p18;
};

class NiAVObject
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled(unsigned char);
};

class Type7_18
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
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
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled(unsigned char);
};

extern unsigned char WorldCameraMode_bSwitchLODImmediately;
extern unsigned char BGSTerrainManager_bLockedUpdates;
extern LocalType* tes_2;
extern unsigned char BSSegmentedTriShape_bDisableSegmentedTriShapes;
extern Type* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern unsigned __int64 WorldCameraMode_pPreviousRegion;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern unsigned __int64 WorldCameraMode_pPreviousLightingTemplate;
extern unsigned __int64 ImageSpaceManager_pInstance;
extern char TESWeather_kImageSpaceBaseData[];
extern char TESWeather_kImageSpaceLUTData[];
void WorldCameraMode_SwitchWorldToLOD();
void Sky_StoreCloudTextures(Type4_98*);
void Sky_PerformWeatherStateOp(Type4_98*, unsigned int);
void Sky_SetMode(Type4_98*, unsigned int);
Result4* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void Sky_ForceWeather(Type4_98*, unsigned __int64, unsigned char);
Result6* TESWaterSystem_FindWaterReflectionCubeMap(unsigned __int64, unsigned int);
void Sky_Update(Type4_98*, float);
void ImageSpaceManager_SetOverrideBaseData(unsigned __int64, void*);
void ImageSpaceManager_ResetToBaseData(unsigned __int64);
void ImageSpaceManager_FinishApplyModifiers(unsigned __int64);
void ImageSpaceManager_SetLUTData(unsigned __int64, void*);
void AppResourceCaching_Resume();

void WorldCameraMode_DoCameraMoveTransition()
{
	BGSTerrainManager_bLockedUpdates = 0;
	if (!WorldCameraMode_bSwitchLODImmediately)
	{
	WorldCameraMode_SwitchWorldToLOD();
	}
	LocalType* v0 = tes_2;
	BSSegmentedTriShape_bDisableSegmentedTriShapes = 1;
	Type4_98* p982 = v0->p98;
	if (p982)
	{
	WorldCameraMode_pPreviousRegion = BSTSingletonSDMBase_pinstanceS_PlayerRegionState->u48;
	Sky_StoreCloudTextures(p982);
	Sky_PerformWeatherStateOp(p982, Sky::WSO_SAVE);
	Sky_SetMode(p982, Sky::SM_FULL);
	Result4* instance = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
	unsigned __int64 u7382 = instance->u738;
	if (u7382)
	{
	Sky_ForceWeather(p982, u7382, 1);
	}
	Result6* waterReflectionCubeMap = TESWaterSystem_FindWaterReflectionCubeMap(BSTSingletonSDMBase_pinstanceS_TESWaterSystem, 0);
	if (waterReflectionCubeMap)
	{
	waterReflectionCubeMap->u10 = waterReflectionCubeMap->u10 | 0x1000;
	}
	WorldCameraMode_pPreviousLightingTemplate = p982->u28;
	p982->u28 = 0;
	Sky_Update(p982, 0.0f);
	ImageSpaceManager_SetOverrideBaseData(ImageSpaceManager_pInstance, TESWeather_kImageSpaceBaseData);
	ImageSpaceManager_ResetToBaseData(ImageSpaceManager_pInstance);
	ImageSpaceManager_FinishApplyModifiers(ImageSpaceManager_pInstance);
	ImageSpaceManager_SetLUTData(ImageSpaceManager_pInstance, TESWeather_kImageSpaceLUTData);
	p982->p80->p10->SetAppCulled(1);
	p982->p80->p18->SetAppCulled(1);
	}
	AppResourceCaching_Resume();
}
}   // namespace ns_WorldCameraMode_DoCameraMoveTransition

// @f4 0x140840fa0  game/ai/camera/WorldCameraMode.cpp:369
namespace ns_WorldCameraMode_UndoCameraMoveTransition {
class Sky;
class WorldCameraMode;
class Sky {
public:
    enum WeatherStateOperation {};
    friend class WorldCameraMode;
protected:
    void PerformWeatherStateOp(Sky::WeatherStateOperation);
public:
    void Update(float);
    void ClearStoredCloudTextures();
};
class WorldCameraMode {
public:
    static void UndoCameraMoveTransition();
private:
    static void ReturnWorldToNormal();
};

extern uint8_t BGSTerrainManager_bEnablePrecompVis;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern int64_t BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern uint8_t BGSTerrainManager_bLockedUpdates;
extern char WorldCameraMode_bLODCulled;
extern char WorldCameraMode_bSwitchLODImmediately;
extern uint8_t WorldCameraMode_bUndidCameraMoveTransition;
extern char WorldCameraMode_bInMapMode;
extern uint8_t WorldCameraMode_bPreviousUnderwater;
extern uint64_t WorldCameraMode_pPreviousRegion;
extern uint64_t WorldCameraMode_pPreviousLightingTemplate;
extern int64_t tes_2;
extern uint8_t BSSegmentedTriShape_bDisableSegmentedTriShapes;
extern uint8_t * ImageSpaceManager_pInstance;

// src: PC_PDB_2019 0x140840fa0
void WorldCameraMode::UndoCameraMoveTransition()
{
    uint8_t *self;
    uint8_t *v1;

    if (WorldCameraMode_bInMapMode != '\0') {
        BGSTerrainManager_bLockedUpdates = 1;
        if (WorldCameraMode_bSwitchLODImmediately == '\0') {
            WorldCameraMode::ReturnWorldToNormal();
        }
        BSSegmentedTriShape_bDisableSegmentedTriShapes = 0;
        BGSTerrainManager_bEnablePrecompVis = 1;
        if (WorldCameraMode_bLODCulled != '\0') {
            BGSTerrainChunk::AttachWater(false);
        }
        BGSTerrainChunk::SetMapMode(false);
        BGSDistantObjectBlock::SetMapMode(false);
        self = *(uint8_t **)(tes_2 + 0x98);
        if (self != (uint8_t *)0x0) {
            ((Sky *)(self))->PerformWeatherStateOp((Sky::WeatherStateOperation)(1));
            {
                uint64_t saved = WorldCameraMode_pPreviousRegion;
                *(uint64_t *)(BSTSingletonSDMBase_pinstanceS_PlayerRegionState + 0x48) = saved;
            }
            {
                uint8_t mode = WorldCameraMode_bPreviousUnderwater;
                BSTSingletonSDMBase_pinstanceS_TESWaterSystem[0xb0] = mode;
            }
            ((ImageSpaceManager *)(ImageSpaceManager_pInstance))->SetOverrideBaseData((ImageSpaceBaseData const *)((uint8_t *)0x0));
            ((ImageSpaceManager *)(ImageSpaceManager_pInstance))->ResetToBaseData();
            *(uint64_t *)(self + 0x28) = WorldCameraMode_pPreviousLightingTemplate;
            WorldCameraMode_pPreviousLightingTemplate = 0;
            *(uint8_t *)(*(int64_t *)(self + 0x88) + 0x512) = 1;
            ((Sky *)(self))->Update(0.0f);
            ((Sky *)(self))->ClearStoredCloudTextures();
        }
        WorldCameraMode_pPreviousRegion = 0;
        v1 = ((uint8_t *)(((TESWaterSystem *)(BSTSingletonSDMBase_pinstanceS_TESWaterSystem))->FindWaterReflectionCubeMap(false)));
        if (v1 != (uint8_t *)0x0) {
            *(uint16_t *)(v1 + 0x10) = *(uint16_t *)(v1 + 0x10) & 0xefff;
        }
        *(uint64_t *)(BSTSingletonSDMBase_pinstanceS_TESWaterSystem + 0xa0) = 0;
        WorldCameraMode_bUndidCameraMoveTransition = 1;
    }
    return;
}
}   // namespace ns_WorldCameraMode_UndoCameraMoveTransition

// @f4 0x1408410f0  game/ai/camera/WorldCameraMode.cpp:424
namespace ns_WorldCameraMode_Update {
// Reads the high-resolution performance counter.  src: reasoned name
extern "C" uint64_t BSTimer_GetHighPrecisionTime(void* timer);

// Updates the frame timer with the elapsed time.  src: reasoned name
extern "C" void BSTimer_Update_uint(void* timer, uint64_t elapsed);

// The per-frame parameters handed to the renderer.  src: reasoned name
struct NiUpdateData {
    float fTime;         // 0x00
    uint64_t pCamera;  // 0x08
    uint64_t unknown10;  // 0x10
    uint32_t FadeNodeDepth;  // 0x18
};

// Submits the frame parameters to the renderer object.  src: reasoned name
extern "C" void NiAVObject_Update(void* renderer, NiUpdateData* params);

// The timer baseline and its frequency.  src: reasoned name
extern "C" uint64_t WorldCameraMode_MapTimer;
extern "C" uint64_t BSTimer_uiFrequency;

// The renderer object and its frame-state gate.  src: reasoned name
extern "C" uint8_t* WorldCameraMode_spCloudLayer;
extern "C" uint32_t WorldCameraMode_MapTimer_uiDisableCounter;

// The frame counter and its scaling constants.  src: reasoned name
extern "C" uint64_t WorldCameraMode_MapTimer_uiLastTime;
extern "C" float real_3a83126f;

// The toggled frame-state flag.  src: reasoned name
extern "C" uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;

// Advances the frame timer and submits a frame to the renderer when its state allows it.  src: reasoned name
void UpdateFrameTimer()
{
    uint64_t now = BSTimer_GetHighPrecisionTime(&WorldCameraMode_MapTimer);
    uint64_t elapsed = (now - WorldCameraMode_MapTimer) * 1000 / BSTimer_uiFrequency;
    BSTimer_Update_uint(&WorldCameraMode_MapTimer, elapsed);

    if (WorldCameraMode_spCloudLayer != NULL && WorldCameraMode_MapTimer_uiDisableCounter == 0)
    {
        float value = (float)WorldCameraMode_MapTimer_uiLastTime;
        value *= real_3a83126f;

        NiUpdateData upd = { value, 0, 1, 0 };
        NiAVObject_Update(WorldCameraMode_spCloudLayer, &upd);

        BSShaderManager_St_uiTextureTransformCurrentBuffer ^= 1;
    }
}
}   // namespace ns_WorldCameraMode_Update

// @f4 0x1408411a0  game/ai/camera/WorldCameraMode.cpp:418

struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* WorldCameraMode_spCloudLayer;

void WorldCameraMode::KillSDM()
{
	RefCounted* pObject = WorldCameraMode_spCloudLayer;
	if (pObject)
	{
		WorldCameraMode_spCloudLayer = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}


// @f4 0x1408411d0  game/ai/camera/WorldCameraMode.cpp:439
namespace ns_WorldCameraMode_QCloudsVisible {
// src: CommonLibF4, RE/N/NiAVObject.h
class NiAVObject
{
public:
    bool GetAppCulled() const { return (flags & 1) != 0; }

private:
    unsigned char unk00[0x108];
    uint64_t flags;
};


extern NiPointer<NiAVObject> WorldCameraMode_spCloudLayer;

class WorldCameraMode
{
public:
    static bool QCloudsVisible();
};

// src: PC_PDB_2019 0x1408411d0
bool WorldCameraMode::QCloudsVisible()
{
    return WorldCameraMode_spCloudLayer ? !WorldCameraMode_spCloudLayer->GetAppCulled() : false;
}
}   // namespace ns_WorldCameraMode_QCloudsVisible

// @f4 0x140841200  game/ai/camera/WorldCameraMode.cpp:440
namespace ns_WorldCameraMode_SetCloudsVisible {
// src: reasoned name. The settings object: virtual slot 45 switches it on or off, and its first flag bit at +0x108
// says it is off.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetEnabled(bool enabled);  // 2D (reasoned name)

    char unk008[0x100];
    uint8_t disabled : 1;  // 108
};

extern NiAVObject* WorldCameraMode_spCloudLayer;  // the settings object, when it exists

// src: reasoned name. Switches the setting on unless the flag says otherwise.
void WorldCameraMode_SetCloudsVisible(bool abVisible)
{
    if (WorldCameraMode_spCloudLayer) {
        WorldCameraMode_spCloudLayer->SetEnabled(!abVisible);
    }
}
}   // namespace ns_WorldCameraMode_SetCloudsVisible

// @f4 0x140841230  game/ai/camera/WorldCameraMode.cpp:215
namespace ns_WorldCameraMode_DetermineMapWorld {
// src: PC_PDB_2019 (BGSTerrainManager: whether its map terrain is ready at 0x3d, name assumed)
class BGSTerrainManager
{
public:
    char cData00[0x3d];
    bool bHasMapData;   // 0x3d
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

// src: PC_PDB_2019 (PlayerCharacter: the world the map is forced to at 0x8b0, name assumed)
class PlayerCharacter
{
public:
    char cData00[0x8b0];
    TESWorldSpace* pMapWorldOverride;   // 0x8b0
};

extern PlayerCharacter* pPlayer_2;   // the player
extern TES* tes_2;               // the world
extern const char* sWorldDefaultWorldSpace_G_uValue_str;        // the editor ID of the default map world

TESWorldSpace* TESForm_GetFormByEditorID_char(const char* apEditorID);   // the world space with that editor ID

// src: PC_PDB_2019 (WorldCameraMode)
class WorldCameraMode
{
public:
    static TESWorldSpace* DetermineMapWorld();
};

// The world the map shows: the player's forced map world or the current one, taken up to its root parent; the default
// world when there is none or its terrain has no map data.
// src: PC_PDB_2019 0x140841230
TESWorldSpace* WorldCameraMode::DetermineMapWorld()
{
    TESWorldSpace* pWorld = pPlayer_2->pMapWorldOverride;
    if (!pWorld)
        pWorld = tes_2->GetWorldSpace();
    while (pWorld && pWorld->GetParentWorldSimple())
        pWorld = pWorld->GetParentWorldSimple();
    if (!pWorld)
        pWorld = TESForm_GetFormByEditorID_char(sWorldDefaultWorldSpace_G_uValue_str);
    if (pWorld && !pWorld->GetTerrainManager(false)->bHasMapData)
        pWorld = TESForm_GetFormByEditorID_char(sWorldDefaultWorldSpace_G_uValue_str);
    return pWorld;
}
}   // namespace ns_WorldCameraMode_DetermineMapWorld

// @f4 0x1408412d0  game/ai/camera/WorldCameraMode.cpp:126
namespace ns_WorldCameraMode_SwitchWorldToLOD {
class TESWorldSpace;
class TESObjectCELL;

class BGSTerrainManager
{
public:
    struct CullState
    {
        bool bCullA;
        bool bCullB;
        bool bCullC;
        bool bCullD;
        bool bCullE;

        CullState() { bCullD = false; bCullE = false; bCullA = false; bCullB = false; bCullC = false; }
    };

    void SetMapMode(bool abMapMode);
    void SetCullState(const CullState& arState);

    uint8_t unk00[0x10];
    BGSTerrainNode* pRootNode;
};


class BGSTerrainChunk
{
public:
    static void AttachWater(bool abAttach);
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
    TESWorldSpace* GetParentWorldSimple() const;
};


class NiNode
{
public:
    uint8_t unk000[0x128];
    NiAVObject** ppChildren;
    uint16_t usCapacity;
    uint16_t usSize;
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;

    uint8_t unk00[0x44];
    uint8_t cCellState;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(uint32_t auiX, uint32_t auiY) const;

    uint8_t unk00[0x10];
    uint32_t uiLength;
};

class TES
{
public:
    TESObjectCELL* GetSkyCell() const;

    uint8_t unk00[0x18];
    GridCellArray* pGridCells;
    uint8_t unk20[0x38];
    TESObjectCELL* pInteriorCell;
};

class PlayerCharacter
{
public:
    uint8_t unk000[0x8b0];
    TESWorldSpace* pWorldSpace;
};

struct tagRECT
{
    int left;
    int top;
    int right;
    int bottom;
};

class BSShaderManager
{
public:
    static void SetLoadedRange(tagRECT* apRect);
};

struct CullCellNodeFunctor
{
    bool bCull;
};

struct MoveMapRefFunctor
{
    void* pData;
};

extern PlayerCharacter* pPlayer_2;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;
extern bool WorldCameraMode_bLODCulled;
extern TES* tes_2;
extern uint32_t WorldCameraMode_CulledCellNodes[6];
extern void* BGSTerrainManager_spLODLandRoot;

void CullCellNodeFunctor_operator_call(CullCellNodeFunctor* apFunctor, TESObjectCELL* apCell);
void TESObjectCELL_ForEachReference_MoveMapRefFunctor(TESObjectCELL* apCell, MoveMapRefFunctor* apFunctor);

class WorldCameraMode
{
public:
    static TESWorldSpace* DetermineMapWorld();
    static void SwitchWorldToLOD();
};

inline void CullCellNodes(TESObjectCELL* apCell)
{
    const uint32_t* pindex = WorldCameraMode_CulledCellNodes;
    for (size_t i = 0; i < 6; ++i, ++pindex)
    {
        uint32_t uiIndex = *pindex;
        NiNode* pnode = apCell->Get3D();
        if (pnode && uiIndex < pnode->usSize)
        {
            NiAVObject* pchild = pnode->ppChildren[uiIndex];
            if (pchild)
                pchild->SetAppCulled(true);
        }
    }
}

// src: PC_PDB_2019 0x1408412d0
void WorldCameraMode::SwitchWorldToLOD()
{
    TESWorldSpace* pmapWorld = DetermineMapWorld();
    for (TESWorldSpace* pworld = pPlayer_2->pWorldSpace;
         pworld && pworld != pmapWorld && pworld->GetTerrainManager(false);
         pworld = pworld->GetParentWorldSimple())
    {
        BGSTerrainNode* pnode = pworld->GetTerrainManager(false)->pRootNode;
        if (pnode)
            pnode->Show(false);
    }

    BGSTerrainManager* pcurrent = BGSTerrainManager_pActiveManager;
    if (pcurrent && pmapWorld && pcurrent != pmapWorld->GetTerrainManager(false))
    {
        BGSTerrainNode* pnode = pcurrent->pRootNode;
        if (pnode)
            pnode->Show(false);
    }

    if (pmapWorld && pmapWorld->GetTerrainManager(false))
    {
        BGSTerrainManager* pmanager = pmapWorld->GetTerrainManager(false);
        pmanager->SetMapMode(true);
        BGSTerrainManager::CullState kstate;
        kstate.bCullC = true;
        pmanager->SetCullState(kstate);
    }

    if (WorldCameraMode_bLODCulled)
        BGSTerrainChunk::AttachWater(true);

    TES* ptes = tes_2;
    {
    CullCellNodeFunctor kcullFunc;
    kcullFunc.bCull = true;
    TESObjectCELL* pinterior = ptes->pInteriorCell;
    if (pinterior)
    {
        CullCellNodes(pinterior);
    }
    else
    {
        GridCellArray* pgrid = ptes->pGridCells;
        for (uint32_t x = 0; x < pgrid->uiLength; ++x)
        {
            for (uint32_t y = 0; y < pgrid->uiLength; ++y)
            {
                TESObjectCELL* pcell = pgrid->Get(x, y)->pCell;
                if (pcell && pcell->cCellState == 8)
                    CullCellNodes(pcell);
            }
        }

        TESObjectCELL* psky = ptes->GetSkyCell();
        if (psky && psky->cCellState == 8)
            CullCellNodeFunctor_operator_call(&kcullFunc, psky);
    }
    }

    TESObjectCELL* psky2 = tes_2->GetSkyCell();
    if (psky2)
    {
        MoveMapRefFunctor kmoveFunc;
        kmoveFunc.pData = BGSTerrainManager_spLODLandRoot;
        TESObjectCELL_ForEachReference_MoveMapRefFunctor(psky2, &kmoveFunc);
    }

    tagRECT kemptyrect;
    kemptyrect.top = 0;
    kemptyrect.right = 0;
    kemptyrect.left = 0;
    kemptyrect.bottom = 0;
    BSShaderManager::SetLoadedRange(&kemptyrect);
}
}   // namespace ns_WorldCameraMode_SwitchWorldToLOD

// @f4 0x1408415c0  game/ai/camera/WorldCameraMode.cpp:181

struct TESWorldSpace;
struct BGSTerrainManager;

struct CullCellNodeFunctor
{
    bool bCull;
};

extern void* pPlayer_2;
extern void* tes_2;
extern void* BGSTerrainManager_pActiveManager;
extern uint32_t WorldCameraMode_CulledCellNodes;

void* WorldCameraMode_DetermineMapWorld();
BGSTerrainManager* TESWorldSpace_GetTerrainManager(TESWorldSpace*, bool);
TESWorldSpace* TESWorldSpace_GetParentWorldSimple(TESWorldSpace*);
void BGSTerrainNode_Show(void*, bool);
void** GridCellArray_Get(void*, uint32_t, uint32_t);
void* TESObjectCELL_Get3D(void*);
void* TES_GetSkyCell(void*);
__declspec(noalias) uint32_t CullCellNodeFunctor_operator_call(const CullCellNodeFunctor&, void*);
void BGSTerrainManager_SetMapMode(BGSTerrainManager*, bool);
void BGSTerrainManager_RestoreCullState(BGSTerrainManager*);

static inline void CullNode(void* node)
{
    (*(void (__fastcall **)(void*, int))(*(uintptr_t*)node + 0x168))(node, 0);
}

void WorldCameraMode::ReturnWorldToNormal()
{
    TESWorldSpace* mapWorld = (TESWorldSpace*)WorldCameraMode_DetermineMapWorld();
    TESWorldSpace* world = *(TESWorldSpace**)((uint8_t*)pPlayer_2 + 0x8b0);

    while (world != 0 && world != mapWorld &&
        TESWorldSpace_GetTerrainManager(world, false) != 0)
    {
        BGSTerrainManager* terrainManager = TESWorldSpace_GetTerrainManager(world, false);
        void* terrainNode = *(void**)((uint8_t*)terrainManager + 0x10);
        if (terrainNode != 0)
        {
            BGSTerrainNode_Show(terrainNode, true);
        }
        world = TESWorldSpace_GetParentWorldSimple(world);
    }

    BGSTerrainManager* mapTerrainManager = (BGSTerrainManager*)BGSTerrainManager_pActiveManager;
    if (mapTerrainManager != 0 && mapWorld != 0)
    {
        if (mapTerrainManager != TESWorldSpace_GetTerrainManager(mapWorld, false))
        {
            void* terrainNode = *(void**)((uint8_t*)mapTerrainManager + 0x10);
            if (terrainNode != 0)
            {
                BGSTerrainNode_Show(terrainNode, true);
            }
        }
    }
    void* tes = tes_2;

    CullCellNodeFunctor cullNodeFunc;
    (&cullNodeFunc.bCull)[0] = false;
    void* __restrict cell = *(void**)((uint8_t*)tes + 0x58);

    if (cell != 0)
    {
        uint32_t* indices = &WorldCameraMode_CulledCellNodes;
        uint64_t count = 6;
        do
        {
            uint32_t index = *indices;
            void* node3D = TESObjectCELL_Get3D(cell);
            if (node3D != 0 && index < *(uint16_t*)((uint8_t*)node3D + 0x132))
            {
                void* nodes = *(void**)((uint8_t*)node3D + 0x128);
                void* node = *(void**)((uint8_t*)nodes + (uintptr_t)index * 8);
                if (node != 0)
                {
                    CullNode(node);
                }
            }
            ++indices;
        } while (--count != 0);
    }
    else
    {
        uint32_t row = 0;
        void* grid = *(void**)((uint8_t*)tes + 0x18);

        uint64_t cullCount = (uint64_t)row + 6;
        if (*(uint32_t*)((uint8_t*)grid + 0x10) != 0)
        {
            do
            {
                uint32_t column = 0;
                if (*(uint32_t*)((uint8_t*)grid + 0x10) != 0)
                {
                    do
                    {
                        void** entry = GridCellArray_Get(grid, row, column);
                        void* gridCell = *entry;
                        if (gridCell != 0 && *(uint8_t*)((uint8_t*)gridCell + 0x44) == 8)
                        {
                            uint32_t* indices = &WorldCameraMode_CulledCellNodes;
                            uint64_t count = cullCount;
                            do
                            {
                                uint32_t index = *indices;
                                void* node3D = TESObjectCELL_Get3D(gridCell);
                                if (node3D != 0 && index < *(uint16_t*)((uint8_t*)node3D + 0x132))
                                {
                                    void* nodes = *(void**)((uint8_t*)node3D + 0x128);
                                    void* node = *(void**)((uint8_t*)nodes + (uintptr_t)index * 8);
                                    if (node != 0)
                                    {
                                        CullNode(node);
                                    }
                                }
                                ++indices;
                            } while (--count != 0);
                        }
                        ++column;
                    } while (column < *(uint32_t*)((uint8_t*)grid + 0x10));
                }
                ++row;
            } while (row < *(uint32_t*)((uint8_t*)grid + 0x10));
        }

        void* skyCell = TES_GetSkyCell(tes);
        if (skyCell != 0 && *(uint8_t*)((uint8_t*)skyCell + 0x44) == 8)
        {
            CullCellNodeFunctor_operator_call(cullNodeFunc, skyCell);
        }
    }

    if (mapWorld != 0 && TESWorldSpace_GetTerrainManager(mapWorld, false) != 0)
    {
        BGSTerrainManager* terrainManager = TESWorldSpace_GetTerrainManager(mapWorld, false);
        BGSTerrainManager_SetMapMode(terrainManager, false);
        BGSTerrainManager_RestoreCullState(terrainManager);
    }
}


// @f4 0x140841850  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorldCameraMode_lambda_70ccfebf_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool WorldCameraMode_lambda_70ccfebf_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_WorldCameraMode_lambda_70ccfebf_operator_call

// @f4 0x1408418d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_WorldCameraMode_lambda_9fe1b1a3_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool WorldCameraMode_lambda_9fe1b1a3_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_WorldCameraMode_lambda_9fe1b1a3_operator_call

// @f4 0x140841960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorldCameraMode_lambda_f148fc29_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool WorldCameraMode_lambda_f148fc29_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_WorldCameraMode_lambda_f148fc29_operator_call

// @f4 0x140841980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorldCameraMode_lambda_f148fc29_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool WorldCameraMode_lambda_f148fc29_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_WorldCameraMode_lambda_f148fc29_helper_func_cdecl

// @f4 0x1408419d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorldCameraMode_lambda_14fd76e7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorldCameraMode_lambda_14fd76e7_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_WorldCameraMode_lambda_14fd76e7_operator_call

// @f4 0x140841a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_WorldCameraMode_lambda_14fd76e7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool WorldCameraMode_lambda_14fd76e7_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_WorldCameraMode_lambda_14fd76e7_helper_func_cdecl

// @f4 0x140841b20  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_CullCellNodeFunctor {
// GridCellArray_ForEachAttachedCell_CullCellNodeFunctor: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to CullCellNodeFunctor_operator_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.


struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};


TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t CullCellNodeFunctor_operator_call(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_CullCellNodeFunctor(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->iDimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->iDimension && result == 1; ++row)
        {
            TESObjectCELL* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != occupant)
                        continue;
                    apStartCell = 0;
                }
                result = CullCellNodeFunctor_operator_call(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_CullCellNodeFunctor

// @f4 0x140841bd0  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_CullCellNodeFunctor {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct CullCellNodeFunctor
{
    char data[8];
};

class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_CullCellNodeFunctor(LocalGridCellArray* apGrid, const CullCellNodeFunctor& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult CullCellNodeFunctor_operator_call(const CullCellNodeFunctor& arFunc, TESObjectCELL* apCell);   // lambda operator()

class TES
{
public:
    BSContainer::ForEachResult TES_ForEachLoadedCell_CullCellNodeFunctor(const CullCellNodeFunctor& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;
TESObjectCELL* TES_GetSkyCell(const TES* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_CullCellNodeFunctor(const CullCellNodeFunctor& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
        result = CullCellNodeFunctor_operator_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_CullCellNodeFunctor(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = CullCellNodeFunctor_operator_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_CullCellNodeFunctor

// @f4 0x140841d40  bscore/BSTimer.h:48
namespace ns_BSTimer_ctor {
class BSTimer;
void BSTimer_Init(void*, int);

void* BSTimer_ctor(BSTimer* apArg1)
{
    BSTimer_Init(apArg1, 0);
    return apArg1;
}
}   // namespace ns_BSTimer_ctor

// @f4 0x140841d80  game/ai/camera/WorldCameraMode.cpp:109
namespace ns_CullCellNodeFunctor_operator_call {
extern "C" void* TESObjectCELL_Get3D(void* handle);
extern "C" uint32_t WorldCameraMode_CulledCellNodes;

struct Cls_ctx {
    uint8_t unk00[0x128];
    void** unk128;
    uint8_t unk130[2];
    uint16_t unk132;
};

extern "C" int CullCellNodeFunctor_operator_call(uint8_t* self, void* arCell)
{
    uint32_t* table = &WorldCameraMode_CulledCellNodes;
    uint64_t count = 6;
    do {
        uint32_t idx = *table;
        Cls_ctx* ctx = static_cast<Cls_ctx*>(TESObjectCELL_Get3D(arCell));
        if (ctx != nullptr && idx < ctx->unk132) {
            void* obj = ctx->unk128[idx];
            if (obj != nullptr) {
                void** vtbl = *static_cast<void***>(obj);
                reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[0x2d])(obj, *self);
            }
        }
        ++table;
        --count;
    } while (count != 0);
    return static_cast<int>(count + 1);
}
}   // namespace ns_CullCellNodeFunctor_operator_call

// @f4 0x140841e10  game/ai/camera/WorldCameraMode.cpp:89
namespace ns_MoveMapRefFunctor_operator_call {
struct TESBoundObject { uint8_t pad[0x10]; uint32_t flags; bool IsSet() const { return (flags >> 28) & 1; } };
struct Inner;
struct NiNode { virtual void p0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20(); virtual void a21(); virtual void a22(); virtual void a23(); virtual void a24(); virtual void a25(); virtual void a26(); virtual void a27(); virtual void a28(); virtual void a29(); virtual void a30(); virtual void a31(); virtual void a32(); virtual void a33(); virtual void a34(); virtual void a35(); virtual void a36(); virtual void a37(); virtual void a38(); virtual void a39(); virtual void a40(); virtual void a41(); virtual void a42(); virtual void a43(); virtual void a44(); virtual void a45(); virtual void a46(); virtual void a47(); virtual void a48(); virtual void a49(); virtual void a50(); virtual void a51(); virtual void a52(); virtual void a53(); virtual void a54(); virtual void a55(); virtual void a56(); virtual void a57(); virtual void a58(); virtual void a59(); virtual void a60(); virtual void Notify(Inner* obj); };
struct Inner { uint8_t pad[0x28]; NiNode* link; };
struct TESObjectREFR {
    virtual void q0();
    virtual void q1();
    virtual void q2();
    virtual void q3();
    virtual void q4();
    virtual void q5();
    virtual void q6();
    virtual void q7();
    virtual void q8();
    virtual void q9();
    virtual void q10();
    virtual void q11();
    virtual void q12();
    virtual void q13();
    virtual void q14();
    virtual void q15();
    virtual void q16();
    virtual void q17();
    virtual void q18();
    virtual void q19();
    virtual void q20();
    virtual void q21();
    virtual void q22();
    virtual void q23();
    virtual void q24();
    virtual void q25();
    virtual void q26();
    virtual void q27();
    virtual void q28();
    virtual void q29();
    virtual void q30();
    virtual void q31();
    virtual void q32();
    virtual void q33();
    virtual void q34();
    virtual void q35();
    virtual void q36();
    virtual void q37();
    virtual void q38();
    virtual void q39();
    virtual void q40();
    virtual void q41();
    virtual void q42();
    virtual void q43();
    virtual void q44();
    virtual void q45();
    virtual void q46();
    virtual void q47();
    virtual void q48();
    virtual void q49();
    virtual void q50();
    virtual void q51();
    virtual void q52();
    virtual void q53();
    virtual void q54();
    virtual void q55();
    virtual void q56();
    virtual void q57();
    virtual void q58();
    virtual void q59();
    virtual void q60();
    virtual void q61();
    virtual void q62();
    virtual void q63();
    virtual void q64();
    virtual void q65();
    virtual void q66();
    virtual void q67();
    virtual void q68();
    virtual void q69();
    virtual void q70();
    virtual void q71();
    virtual void q72();
    virtual void q73();
    virtual void q74();
    virtual void q75();
    virtual void q76();
    virtual void q77();
    virtual void q78();
    virtual void q79();
    virtual void q80();
    virtual void q81();
    virtual void q82();
    virtual void q83();
    virtual void q84();
    virtual void q85();
    virtual void q86();
    virtual void q87();
    virtual void q88();
    virtual void q89();
    virtual void q90();
    virtual void q91();
    virtual void q92();
    virtual void q93();
    virtual void q94();
    virtual void q95();
    virtual void q96();
    virtual void q97();
    virtual void q98();
    virtual void q99();
    virtual void q100();
    virtual void q101();
    virtual void q102();
    virtual void q103();
    virtual void q104();
    virtual void q105();
    virtual void q106();
    virtual void q107();
    virtual void q108();
    virtual void q109();
    virtual void q110();
    virtual void q111();
    virtual void q112();
    virtual void q113();
    virtual void q114();
    virtual void q115();
    virtual void q116();
    virtual void q117();
    virtual void q118();
    virtual void q119();
    virtual void q120();
    virtual void q121();
    virtual void q122();
    virtual void q123();
    virtual void q124();
    virtual void q125();
    virtual void q126();
    virtual void q127();
    virtual void q128();
    virtual void q129();
    virtual void q130();
    virtual void q131();
    virtual void q132();
    virtual void q133();
    virtual void q134();
    virtual void q135();
    virtual void q136();
    virtual void q137();
    virtual void q138();
    virtual void q139();
    virtual Inner* GetInner();
    uint8_t pad[0xe0 - 8];
    TESBoundObject* data_pObjectReference;
};
struct Owner { virtual void p0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5(); virtual void b6(); virtual void b7(); virtual void b8(); virtual void b9(); virtual void b10(); virtual void b11(); virtual void b12(); virtual void b13(); virtual void b14(); virtual void b15(); virtual void b16(); virtual void b17(); virtual void b18(); virtual void b19(); virtual void b20(); virtual void b21(); virtual void b22(); virtual void b23(); virtual void b24(); virtual void b25(); virtual void b26(); virtual void b27(); virtual void b28(); virtual void b29(); virtual void b30(); virtual void b31(); virtual void b32(); virtual void b33(); virtual void b34(); virtual void b35(); virtual void b36(); virtual void b37(); virtual void b38(); virtual void b39(); virtual void b40(); virtual void b41(); virtual void b42(); virtual void b43(); virtual void b44(); virtual void b45(); virtual void b46(); virtual void b47(); virtual void b48(); virtual void b49(); virtual void b50(); virtual void b51(); virtual void b52(); virtual void b53(); virtual void b54(); virtual void b55(); virtual void b56(); virtual void b57(); virtual void Attach(Inner* obj, bool flag); };
struct Mgr { Owner* owner; };

int MoveMapRefFunctor_operator_call(Mgr* self, TESObjectREFR* apRef)
{
    if (apRef && apRef->data_pObjectReference->IsSet())
    {
        Inner* inner = apRef->GetInner();
        inner->link->Notify(inner);
        self->owner->Attach(inner, true);
    }
    return BSContainer::Continue;
}
}   // namespace ns_MoveMapRefFunctor_operator_call

// @f4 0x140841ea0  bscore/BSTimer.h:96
namespace ns_BSTimer_GetHighPrecisionTickCount {
extern uint64_t BSTimer_uiFrequency;  // the tick frequency

// src: reasoned name. A timer holding its 64-bit start tick at +0.
class BSTimer {
public:
    uint64_t BSTimer_GetHighPrecisionTime();  // the current tick
    uint64_t BSTimer_GetHighPrecisionTickCount();

    uint64_t iHighPrecisionInitTime;  // 00
};

// Returns the milliseconds elapsed since the start tick.
uint64_t BSTimer::BSTimer_GetHighPrecisionTickCount()
{
    return (BSTimer_GetHighPrecisionTime() - iHighPrecisionInitTime) * 1000 / BSTimer_uiFrequency;
}
}   // namespace ns_BSTimer_GetHighPrecisionTickCount

// @f4 0x140841f50  bscore/BSTimer.h:58
namespace ns_BSTimer_Update_WorldCameraMode {
extern uint64_t BSTimer_uiFrequency; // the timer frequency (ticks per second)

uint64_t BSTimer_GetHighPrecisionTime(); // the current tick count

// src: reasoned
struct BSTimer
{
    void BSTimer_Update_WorldCameraMode();
    void BSTimer_Update_uint(uint64_t milliseconds);

    uint64_t iHighPrecisionInitTime; // 0x00
};

// Reports the milliseconds elapsed since the start.
void BSTimer::BSTimer_Update_WorldCameraMode()
{
    BSTimer_Update_uint((BSTimer_GetHighPrecisionTime() - iHighPrecisionInitTime) * 1000 / BSTimer_uiFrequency);
}
}   // namespace ns_BSTimer_Update_WorldCameraMode

// @f4 0x142a6fb90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorldCameraMode {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorldCameraMode();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorldCameraMode() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorldCameraMode);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_WorldCameraMode

// @f4 0x142a6fbc0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_WorldCameraMode()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6fbd0  game/ai/camera/WorldCameraMode.cpp:70
namespace ns_init_WorldCameraMode_MapTimer {
extern unsigned char WorldCameraMode_MapTimer[];
void BSTimer_Init(void* apData, int aiValue);

void init_WorldCameraMode_MapTimer()
{
	BSTimer_Init(WorldCameraMode_MapTimer, 0);
}
}   // namespace ns_init_WorldCameraMode_MapTimer

// @f4 0x142a6fbe0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorldCameraMode {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorldCameraMode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorldCameraMode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorldCameraMode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorldCameraMode

// @f4 0x142a6fbf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_WorldCameraMode {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_WorldCameraMode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_WorldCameraMode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_WorldCameraMode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_WorldCameraMode

// @f4 0x142a6fc00  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_WorldCameraMode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_WorldCameraMode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_WorldCameraMode);
}

// @f4 0x142a6fc10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_WorldCameraMode {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_WorldCameraMode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_WorldCameraMode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_WorldCameraMode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_WorldCameraMode

// @f4 0x142a6fc20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_WorldCameraMode {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_WorldCameraMode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_WorldCameraMode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_WorldCameraMode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_WorldCameraMode

// @f4 0x142a6fc30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorldCameraMode {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorldCameraMode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorldCameraMode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorldCameraMode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorldCameraMode

// @f4 0x142a6fc40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_WorldCameraMode {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_WorldCameraMode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_WorldCameraMode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_WorldCameraMode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_WorldCameraMode

// @f4 0x142a6fc50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_WorldCameraMode {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_WorldCameraMode();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_WorldCameraMode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_WorldCameraMode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_WorldCameraMode

// @f4 0x142a6fc60  game/ai/camera/WorldCameraMode.cpp:59
namespace ns_init_WorldCameraMode_spCloudLayer {
extern char atexit_WorldCameraMode_spCloudLayer;
void atexit_atonexit(void *object);

void init_WorldCameraMode_spCloudLayer() { atexit_atonexit(&atexit_WorldCameraMode_spCloudLayer); }
}   // namespace ns_init_WorldCameraMode_spCloudLayer

// @f4 0x142a6fc70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_WorldCameraMode {
extern float DEG_1_WorldCameraMode;
extern float DEG_15_WorldCameraMode;

// Derives one global setting from another at startup.
void init_DEG_15_WorldCameraMode()
{
    DEG_15_WorldCameraMode = DEG_1_WorldCameraMode * 15.0f;
}
}   // namespace ns_init_DEG_15_WorldCameraMode

// @f4 0x142a6fc90  bscore/bscoremath.h:44
extern float DEG_TO_RAD_WorldCameraMode;
extern float DEG_1_WorldCameraMode;

void init_DEG_1_WorldCameraMode()
{
    DEG_1_WorldCameraMode = DEG_TO_RAD_WorldCameraMode;
}

// @f4 0x142a6fcb0  bsanimation/BSSubGraphDataTypes.h:71
extern char EmptyIdentifierSC_WorldCameraMode;
void SubgraphIdentifier_ctor_uint64(void *object, int value);

void init_SubgraphDataUtils_EmptyIdentifierSC_WorldCameraMode() { SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_WorldCameraMode, 0); }

// @f4 0x142a6fcc0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_WorldCameraMode {
extern float fHk2BSScaleSC_WorldCameraMode;
extern float fBS2HkScaleSC_WorldCameraMode;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_WorldCameraMode()
{
    fBS2HkScaleSC_WorldCameraMode = 1.0f / fHk2BSScaleSC_WorldCameraMode;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_WorldCameraMode

// @f4 0x142a6fce0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_WorldCameraMode {
extern float DEG_15_WorldCameraMode;
extern float fMaxAngleToConsiderForwardC_WorldCameraMode;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_WorldCameraMode()
{
    fMaxAngleToConsiderForwardC_WorldCameraMode = DEG_15_WorldCameraMode;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_WorldCameraMode

// @f4 0x142a6fec0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_WorldCameraMode {
extern float DEG_1_WorldCameraMode;
extern float fSmallAngleS_WorldCameraMode;

void init_Movement_Constants_fSmallAngleS_WorldCameraMode()
{
    fSmallAngleS_WorldCameraMode = DEG_1_WorldCameraMode;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_WorldCameraMode

// @f4 0x142a6fee0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_WorldCameraMode {
extern float DEG_1_WorldCameraMode;
extern float fSmallAngleSpeedS_WorldCameraMode;

void init_Movement_Constants_fSmallAngleSpeedS_WorldCameraMode()
{
    fSmallAngleSpeedS_WorldCameraMode = DEG_1_WorldCameraMode;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_WorldCameraMode

// @f4 0x142a702b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_WorldCameraMode {
// Dynamic initializer for vBS2HkScaleSC // src: PDB 1.10.155

extern float fBS2HkScaleSC_WorldCameraMode; // fBS2HkScaleSC // src: PDB 1.10.155

struct __m128 // src: reasoned
{
    float m128_f32[4];
};

extern __m128 vBS2HkScaleSC_WorldCameraMode; // vBS2HkScaleSC // src: PDB 1.10.155

void init_bhkConvert_vBS2HkScaleSC_WorldCameraMode(void)
{
    vBS2HkScaleSC_WorldCameraMode.m128_f32[0] = fBS2HkScaleSC_WorldCameraMode;
    vBS2HkScaleSC_WorldCameraMode.m128_f32[1] = fBS2HkScaleSC_WorldCameraMode;
    vBS2HkScaleSC_WorldCameraMode.m128_f32[2] = fBS2HkScaleSC_WorldCameraMode;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_WorldCameraMode

// @f4 0x142a702e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_WorldCameraMode {
extern float fHk2BSScaleSC_WorldCameraMode;
extern float vHk2BSScaleSC_WorldCameraMode;
extern float vHk2BSScaleSC_m128_f32_1_WorldCameraMode;
extern float vHk2BSScaleSC_m128_f32_2_WorldCameraMode;

void init_bhkConvert_vHk2BSScaleSC_WorldCameraMode()
{
	vHk2BSScaleSC_WorldCameraMode = fHk2BSScaleSC_WorldCameraMode;
	vHk2BSScaleSC_m128_f32_1_WorldCameraMode = fHk2BSScaleSC_WorldCameraMode;
	vHk2BSScaleSC_m128_f32_2_WorldCameraMode = fHk2BSScaleSC_WorldCameraMode;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_WorldCameraMode

// @f4 0x142bc42b0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc4310
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_WorldCameraMode()
{
}

// @f4 0x142bc4320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_WorldCameraMode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_WorldCameraMode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_WorldCameraMode

// @f4 0x142bc4330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_WorldCameraMode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_WorldCameraMode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_WorldCameraMode

// @f4 0x142bc4340
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_WorldCameraMode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_WorldCameraMode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_WorldCameraMode

// @f4 0x142bc4350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_WorldCameraMode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_WorldCameraMode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_WorldCameraMode

// @f4 0x142bc4360
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorldCameraMode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorldCameraMode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_WorldCameraMode

// @f4 0x142bc4370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_WorldCameraMode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_WorldCameraMode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_WorldCameraMode

// @f4 0x142bc4380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_WorldCameraMode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_WorldCameraMode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_WorldCameraMode

// @f4 0x142bc4390
namespace ns_atexit_WorldCameraMode_spCloudLayer {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* WorldCameraMode_spCloudLayer;

void atexit_WorldCameraMode_spCloudLayer()
{
    NiRefObject* object = WorldCameraMode_spCloudLayer;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_WorldCameraMode_spCloudLayer
