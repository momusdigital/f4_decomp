// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <limits.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerEntry.h"
#include "shared/XMMATRIX.h"
#include "shared/Vector3.h"
#include "NiPointer.h"
#include "Setting.h"
#include "types/NiCamera.h"
#include "types/ExtraDataList.h"
#include "types/BGSTerrainNode.h"
#include "enums/BSContainer.h"
#include "types/BGSTerrainChunk.h"

// @f4 0x1407c0e20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainManager_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainManager_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainManager_lambda_3917b636_operator_call

// @f4 0x1407c0e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTerrainManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSTerrainManager_lambda_4b841932_operator_call

// @f4 0x1407c1f60  shared/distantterrain/BGSTerrainManager.cpp:186
namespace ns_BGSTerrainManager_GetLODLandRootForLevel {
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel;
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel_1_m_pObject;
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel_2_m_pObject;
extern uint64_t BGSTerrainManager_spLODLandRootPerLevel_3_m_pObject;

uint64_t BGSTerrainManager_GetLODLandRootForLevel(unsigned int auiLevel)
{
    switch (auiLevel)
    {
    case 4:
        return BGSTerrainManager_spLODLandRootPerLevel;
    case 8:
        return BGSTerrainManager_spLODLandRootPerLevel_1_m_pObject;
    case 0x10:
        return BGSTerrainManager_spLODLandRootPerLevel_2_m_pObject;
    case 0x20:
        return BGSTerrainManager_spLODLandRootPerLevel_3_m_pObject;
    default:
        return 0;
    }
}
}   // namespace ns_BGSTerrainManager_GetLODLandRootForLevel

// @f4 0x1407c1fa0  shared/distantterrain/BGSTerrainManager.cpp:198
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel;
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel_1_m_pObject;
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel_2_m_pObject;
extern uint64_t BGSTerrainManager_spLODObjectRootPerLevel_3_m_pObject;

uint64_t BGSTerrainManager_GetLODObjectRootForLevel(int size)
{
    switch (size)
    {
    case 4:
        return BGSTerrainManager_spLODObjectRootPerLevel;
    case 8:
        return BGSTerrainManager_spLODObjectRootPerLevel_1_m_pObject;
    case 0x10:
        return BGSTerrainManager_spLODObjectRootPerLevel_2_m_pObject;
    case 0x20:
        return BGSTerrainManager_spLODObjectRootPerLevel_3_m_pObject;
    default:
        return 0;
    }
}

// @f4 0x1407c1fe0  shared/distantterrain/BGSTerrainManager.cpp:797
namespace ns_BGSTerrainManager_SetNeedsImmediateUpdate {
extern const float CELL_WIDTH_FLOAT;
extern const float real_3f000000;

struct CellObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

struct BGSTerrainNode
{
    CellObject* BGSTerrainNode_GetNodeForPoint(const NiPoint3& point, uint32_t mode);
};

struct CellObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);

struct BGSTerrainManager
{
    uint64_t unk00;
    uint64_t pWorld;
    BGSTerrainNode* grid;
    uint32_t unk18;
    uint32_t mode;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t CullData_FrustNearLeft;
    uint64_t CullData_FrustFarLeft;
    uint64_t CullData_FrustNearRight;
    uint64_t CullData_FrustFarRight;
    uint64_t unk60;
    uint64_t UpdateNodes_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    CellObjectArray objects;
    BSSpinLock lock;

    void BGSTerrainManager_SetNeedsImmediateUpdate(const int32_t& cellX, const int32_t& cellY);
};

void BGSTerrainManager::BGSTerrainManager_SetNeedsImmediateUpdate(const int32_t& asCellX, const int32_t& asCellY)
{
    float half = real_3f000000 * CELL_WIDTH_FLOAT;
    NiPoint3 point;
    point.x = static_cast<float>(asCellX << 12) + half;
    point.y = static_cast<float>(asCellY << 12) + half;
    point.z = 0.0f;
    if (!grid)
        return;
    CellObject* object = grid->BGSTerrainNode_GetNodeForPoint(point, mode);
    if (!object)
        return;
    BSSpinLock* spinLock = &lock;
    BSSpinLock_Lock(spinLock, 0);
    bool found = false;
    for (uint32_t i = 0; i < objects.size; ++i)
    {
        if (static_cast<CellObject**>(objects.data)[i] == object)
            found = true;
    }
    if (!found)
    {
        CellObjectArray& array = objects;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array);
        uint32_t index = array.AddUninitialized(functor, array.capacity, sizeof(CellObject*));
        if (index != 0xFFFFFFFF)
            new (static_cast<CellObject**>(array.data) + index) CellObject*(object);
        object->flags |= 0x1000;
    }
    spinLock->Unlock();
}
}   // namespace ns_BGSTerrainManager_SetNeedsImmediateUpdate

// @f4 0x1407c2140  shared/distantterrain/BGSTerrainManager.cpp:591
namespace ns_BGSTerrainManager_GetDiffuseTextureForPoint {
// Opaque node type walked by the lookup helpers in this unit.
struct SearchNode;

// Lookup helpers bound to their addresses in the shared registry.
SearchNode* BGSTerrainNode_GetChunkForPoint(SearchNode* node, void* context, bool includeSecondary);
void* BGSTerrainChunk_GetTexture(SearchNode* node, bool alternate);

// Owner object whose primary node lives at offset 0x10.
class TESWorldSpace;
struct BGSTerrainManager {
    void* unk00;
    TESWorldSpace* pWorld;
    SearchNode* pRootNode;
    void* GetDiffuseTextureForPoint(void* context);
};

// Resolves the owner's primary node through the lookup helper and reads its payload.
void* BGSTerrainManager::GetDiffuseTextureForPoint(void* aPoint) {
    SearchNode* node = pRootNode;
    if (node) {
        SearchNode* found = BGSTerrainNode_GetChunkForPoint(node, aPoint, false);
        if (found) {
            return BGSTerrainChunk_GetTexture(found, false);
        }
    }
    return nullptr;
}
}   // namespace ns_BGSTerrainManager_GetDiffuseTextureForPoint

// @f4 0x1407c2180  shared/distantterrain/BGSTerrainManager.cpp:610
namespace ns_BGSTerrainManager_GetNormalTextureForPoint {
struct BGSTerrainManager;

struct BGSTerrainManager
{
	char pad00[0x10];
	unsigned __int64 pRootNode;
    unsigned int GetNormalTextureForPoint(unsigned __int64 auiArg1);
};

unsigned __int64 BGSTerrainNode_GetChunkForPoint(unsigned __int64, unsigned __int64, unsigned int);
unsigned int BGSTerrainChunk_GetTexture(unsigned __int64, unsigned int);

unsigned int BGSTerrainManager::GetNormalTextureForPoint(unsigned __int64 aPoint)
{
	unsigned __int64 u102 = pRootNode;
	if (u102)
	{
	unsigned __int64 chunkForPoint = BGSTerrainNode_GetChunkForPoint(u102, aPoint, 0);
	unsigned __int64 v1 = chunkForPoint;
	if (v1)
	{
	return BGSTerrainChunk_GetTexture(v1, BGSTerrainChunk::CHUNK_TEXTURE_NORMAL);

	}
	}
	return 0;
}
}   // namespace ns_BGSTerrainManager_GetNormalTextureForPoint

// @f4 0x1407c21c0  shared/distantterrain/BGSTerrainManager.cpp:628
namespace ns_BGSTerrainManager_GetChunkForPoint {
extern void* BGSTerrainNode_GetChunkForPoint(void* object);

class BGSTerrainNode;
struct BGSTerrainManager
{
    uint8_t unknown000[0x10];
    BGSTerrainNode* pRootNode;
    void* GetChunkForPoint();
};

void* BGSTerrainManager::GetChunkForPoint()
{
    void* field = pRootNode;
    if (field)
        return BGSTerrainNode_GetChunkForPoint(field);
    return nullptr;
}
}   // namespace ns_BGSTerrainManager_GetChunkForPoint

// @f4 0x1407c21e0  shared/distantterrain/BGSTerrainManager.cpp:638
namespace ns_BGSTerrainManager_GetNodeForPoint {
struct BGSTerrainManager;
struct Arg2;

struct BGSTerrainManager
{
	char pad00[0x10];
	unsigned __int64 pRootNode;
    unsigned int GetNodeForPoint(unsigned __int64 auiArg1, Arg2* apArg2);
};

struct Arg2
{
	unsigned int u0;
};

unsigned int BGSTerrainNode_GetNodeForPoint(unsigned __int64, unsigned __int64, unsigned int);

unsigned int BGSTerrainManager::GetNodeForPoint(unsigned __int64 aPoint, Arg2* auiLevel)
{
	unsigned __int64 u102 = pRootNode;
	if (u102)
	{
	return BGSTerrainNode_GetNodeForPoint(u102, aPoint, auiLevel->u0);

	}
	return 0;
}
}   // namespace ns_BGSTerrainManager_GetNodeForPoint

// @f4 0x1407c2200  shared/distantterrain/BGSTerrainManager.cpp:717
extern void* BGSTerrainNode_GetTreeBlockForPoint(void* object);

struct BGSTerrainManager
{
    uint8_t unknown000[0x10];
    BGSTerrainNode* pRootNode;
    void* GetTreeBlockForPoint();
};

void* BGSTerrainManager::GetTreeBlockForPoint()
{
    void* field = pRootNode;
    if (field)
        return BGSTerrainNode_GetTreeBlockForPoint(field);
    return nullptr;
}

// @f4 0x1407c2220  shared/distantterrain/BGSTerrainManager.cpp:846
namespace ns_BGSTerrainManager_UpdateTreeLOD_TESObjectREFR {
struct TESObjectREFR;

struct TESObjectREFR
{
	char pad00[0xb8];
	unsigned __int64 pParentCell;
};

void BGSTerrainManager_UpdateTreeLOD_TESObjectCELL(unsigned __int64, unsigned __int64);

void BGSTerrainManager_UpdateTreeLOD_TESObjectREFR(unsigned __int64 auiArg0, TESObjectREFR* apTreeRef)
{
	BGSTerrainManager_UpdateTreeLOD_TESObjectCELL(auiArg0, apTreeRef->pParentCell);
}
}   // namespace ns_BGSTerrainManager_UpdateTreeLOD_TESObjectREFR

// @f4 0x1407c2240  shared/distantterrain/BGSTerrainManager.cpp:852
namespace ns_BGSTerrainManager_UpdateTreeLOD_TESObjectCELL {
class TESObjectCELL;
class BGSTerrainNode;
struct BGSTerrainManager {
    uint8_t unk00[0x10];
    BGSTerrainNode* pRootNode;
    uint8_t unk18[0x14];
    uint32_t iTreeLevel;
    void UpdateTreeLOD(TESObjectCELL* source);
};

struct Object2 {
    float x;
    float y;
    float z;
};

struct Local {
    uint32_t unk00;
    Object2 point;
};

struct Result {
    uint8_t unk00[0x40];
    uint32_t flags;
};

extern float HALF_CELL_WIDTH_FLOAT;

void TESObjectCELL_GetWorldXandY(void* source, float* outX, float* outY);
void* BGSTerrainNode_GetNodeForPoint(void* manager, Object2* point, uint32_t flags);
void TESObjectCELL_GetDataXandY(void* source, Local* local, uint32_t* b);
void BGSTerrainManager_SetNeedsImmediateUpdate(void* obj, Local* local, uint32_t* b);

void BGSTerrainManager::UpdateTreeLOD(TESObjectCELL* source)
{
    if (!source)
        return;

    float x;
    float fy;
    uint32_t iy;
    Local ix;

    TESObjectCELL_GetWorldXandY(source, &x, &fy);

    void* manager = pRootNode;

    x += HALF_CELL_WIDTH_FLOAT;
    fy += HALF_CELL_WIDTH_FLOAT;

    ix.point.x = x;
    ix.point.y = fy;
    ix.point.z = 0.0f;

    if (!manager)
        return;

    Result* result = (Result*)BGSTerrainNode_GetNodeForPoint(manager, &ix.point, iTreeLevel);
    if (!result)
        return;

    result->flags |= 0x2000;

    TESObjectCELL_GetDataXandY(source, &ix, &iy);
    BGSTerrainManager_SetNeedsImmediateUpdate(this, &ix, &iy);
}
}   // namespace ns_BGSTerrainManager_UpdateTreeLOD_TESObjectCELL

// @f4 0x1407c2310  shared/distantterrain/BGSTerrainManager.cpp:647
namespace ns_BGSTerrainManager_UpdateMultiBoundVisibility {
struct BGSTerrainManager;
struct Localm1a8;
struct NiCamera;

struct BGSTerrainManager
{
	char pad00[0x10];
	unsigned __int64 pRootNode;
    void UpdateMultiBoundVisibility(NiCamera* apArg1);
};

struct Localm1a8
{
	char pad00[0x18];
	NiCamera* p18;
	char pad20[0x180];
};

struct NiFrustum
{
	char data[0x8];
};

struct NiCamera
{
	char pad00[0x160];
	NiFrustum m_kViewFrustum;
};

unsigned char BSPreCulledObjects_QEnabled();
void BSCullingProcess_ctor(void*, unsigned int);
void NiCullingProcess_SetFrustum(void*, void*);
void BGSTerrainChunk_UpdateMultiBoundVisibility(NiCamera*, void*);
void BGSDistantObjectBlock_UpdateMultiBoundVisibility(NiCamera*, void*);
void BSCullingProcess_dtor(void*);

void BGSTerrainManager::UpdateMultiBoundVisibility(NiCamera* apCamera)
{
	Localm1a8 kcullproc;
	unsigned char enabled = BSPreCulledObjects_QEnabled();
	if (!(unsigned char)enabled)
	{
	if (pRootNode)
	{
	BSCullingProcess_ctor(&kcullproc, 0);
	kcullproc.p18 = apCamera;
	NiCullingProcess_SetFrustum(&kcullproc, &apCamera->m_kViewFrustum);
	BGSTerrainChunk_UpdateMultiBoundVisibility(apCamera, &kcullproc);
	BGSDistantObjectBlock_UpdateMultiBoundVisibility(apCamera, &kcullproc);
	BSCullingProcess_dtor(&kcullproc);
	}
	}
}
}   // namespace ns_BGSTerrainManager_UpdateMultiBoundVisibility

// @f4 0x1407c2690  shared/distantterrain/BGSTerrainManager.cpp:835
namespace ns_BGSTerrainManager_Show {
uint64_t BGSTerrainChunk_AttachWater(uint8_t);
uint64_t BSDistantObjectInstanceRenderer_QInstance();
uint64_t BGSTerrainManager_SetupActiveCullState(uint64_t);

extern uint64_t BGSTerrainManager_pActiveManager;
extern uint8_t BGSTerrainManager_bUpgradeLODTextures;

uint64_t BGSTerrainManager_Show()
{
    BGSTerrainChunk_AttachWater(1);
    const uint64_t callResult2 = BSDistantObjectInstanceRenderer_QInstance();
    *reinterpret_cast<uint8_t*>(callResult2 + 0x70) = 1;
    const uint64_t value4 = BGSTerrainManager_pActiveManager;
    if (value4 == 0) {
        BGSTerrainManager_bUpgradeLODTextures = 1;
        return callResult2;
    }
    const uint64_t callResult3 = BGSTerrainManager_SetupActiveCullState(value4);
    BGSTerrainManager_bUpgradeLODTextures = 1;
    return callResult3;
}
}   // namespace ns_BGSTerrainManager_Show

// @f4 0x1407c26d0  shared/distantterrain/BGSTerrainManager.cpp:820
namespace ns_BGSTerrainManager_Hide {
class NiAVObject;
class Type;
struct Result3;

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

class Type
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

struct Result3
{
	char pad00[0x70];
	unsigned char u70;
};

extern NiAVObject* BGSTerrainManager_spLODObjectRoot;
extern Type* BGSTerrainManager_spLODLandRoot;
extern unsigned char BGSTerrainManager_bDegradeLODTextures;
void BGSTerrainChunk_AttachWater(unsigned int);
Result3* BSDistantObjectInstanceRenderer_QInstance();

void BGSTerrainManager_Hide()
{
	NiAVObject* v0 = BGSTerrainManager_spLODObjectRoot;
	if (v0)
	{
	v0->SetAppCulled(1);
	}
	Type* v1 = BGSTerrainManager_spLODLandRoot;
	if (v1)
	{
	v1->SetAppCulled(1);
	}
	BGSTerrainChunk_AttachWater(0);
	Result3* instance = BSDistantObjectInstanceRenderer_QInstance();
	Result3* v2 = instance;
	instance->u70 = 0;
	BGSTerrainManager_bDegradeLODTextures = 1;
}
}   // namespace ns_BGSTerrainManager_Hide

// @f4 0x1407c2750  shared/distantterrain/BGSTerrainManager.cpp:727
namespace ns_BGSTerrainManager_QPendingLoads {
extern uint64_t BGSTerrainManager_pUpdateManager;

bool BGSTerrainManager_QPendingLoads()
{
    const uint64_t value1 = BGSTerrainManager_pUpdateManager;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    return value2 > 0;
}
}   // namespace ns_BGSTerrainManager_QPendingLoads

// @f4 0x1407c2770  shared/distantterrain/BGSTerrainManager.cpp:659
namespace ns_BGSTerrainManager_GetCurrentWorldHasLOD {
extern uint64_t tes_2;
uint64_t TES_GetWorldSpace(uint64_t);
uint64_t TESWorldSpace_GetTerrainManager(uint64_t, uint64_t);

uint8_t BGSTerrainManager_GetCurrentWorldHasLOD(void)

{
  int64_t terrainManager;
  int64_t value2;

  value2 = TES_GetWorldSpace((uint64_t)(tes_2));
  if (value2 != 0) {
    terrainManager = TESWorldSpace_GetTerrainManager((uint64_t)(value2),(uint64_t)(0));
    if (terrainManager != 0) {
      value2 = TESWorldSpace_GetTerrainManager((uint64_t)(value2),(uint64_t)(0));
      if (*(char *)(value2 + 0x3d) != '\0') {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace ns_BGSTerrainManager_GetCurrentWorldHasLOD

// @f4 0x1407c2970  shared/distantterrain/BGSTerrainManager.cpp:876
uint64_t BGSTerrainNode_LeaveMapMode(uint64_t);
uint64_t BGSTerrainNode_SetMapMode(uint64_t);

extern uint8_t BSSubIndexTriShape_bDisableSegmentedTriShapes;

void BGSTerrainManager_SetMapMode(uint64_t self, uint64_t abValue)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x3d);
    if (!(value1 == 0)) {
        *reinterpret_cast<uint8_t*>(self) = static_cast<uint8_t>(abValue);
        if (!(static_cast<uint8_t>(abValue) == 0)) {
            BSSubIndexTriShape_bDisableSegmentedTriShapes = 1;
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
            BGSTerrainNode_SetMapMode(value4);
            return;
        }
        BSSubIndexTriShape_bDisableSegmentedTriShapes = 0;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        BGSTerrainNode_LeaveMapMode(value4);
        return;
    }
    return;
}

// @f4 0x1407c29b0  shared/distantterrain/BGSTerrainManager.cpp:904
namespace ns_BGSTerrainManager_LoadMap {
struct BGSTerrainManager;

struct BGSTerrainManager
{
	char pad00[0x10];
	unsigned __int64 pRootNode;
    void LoadMap();
};

void BGSTerrainNode_RefreshSettings();
unsigned __int64 BGSTerrainChunk_AllocateStaticData();
void BGSTerrainNode_LoadMapData(unsigned __int64);

void BGSTerrainManager::LoadMap()
{
	BGSTerrainNode_RefreshSettings();
	unsigned __int64 allocateStaticData = BGSTerrainChunk_AllocateStaticData();
	unsigned __int64 u102 = pRootNode;
	if (u102)
	{
	unsigned __int64 v1 = allocateStaticData;
	BGSTerrainNode_LoadMapData(u102);
	return;
	}
}
}   // namespace ns_BGSTerrainManager_LoadMap

// @f4 0x1407c29f0  shared/distantterrain/BGSTerrainManager.cpp:733
namespace ns_BGSTerrainManager_FinishAllLoads {
// The manager objects reset here.  src: reasoned name
struct IEntryDB {
    virtual void s0();
    virtual void s1();
    virtual void Reset();   // +0x10
};

extern "C" IEntryDB* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern "C" IEntryDB* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern "C" IEntryDB* BSTSingletonSDMBase_pinstanceS_BGSBttDB;

extern "C" void BSResource_IEntryDB_FlushLoads(IEntryDB* manager, int32_t value, int32_t count);

// Resets three managers and then flushes each one.  src: reasoned name
void BGSTerrainManager_FinishAllLoads(void)
{
    BSResource_IEntryDB_FlushLoads(BSTSingletonSDMBase_pinstanceS_BGSBtrDB, 0, 7);
    BSResource_IEntryDB_FlushLoads(BSTSingletonSDMBase_pinstanceS_BGSBtoDB, 0, 7);
    BSResource_IEntryDB_FlushLoads(BSTSingletonSDMBase_pinstanceS_BGSBttDB, 0, 7);

    BSTSingletonSDMBase_pinstanceS_BGSBtrDB->Reset();
    BSTSingletonSDMBase_pinstanceS_BGSBttDB->Reset();
    BSTSingletonSDMBase_pinstanceS_BGSBtoDB->Reset();
}
}   // namespace ns_BGSTerrainManager_FinishAllLoads

// @f4 0x1407c2a60  shared/distantterrain/BGSTerrainManager.cpp:1134
namespace ns_BGSTerrainManager_RemoveFadeNode {
class BGSTerrainNode;

// The engine array of terrain nodes: block at 0x00, capacity at 0x08, the
// shared size bookkeeping at 0x10.
struct FadeNodeArray {
    BGSTerrainNode** data;  // 0x00
    uint32_t capacity;      // 0x08
    uint32_t data0c;        // 0x0c
    BSTArrayBase base;      // 0x10
};

// The terrain manager: only the fade-node array at 0xE8 is used here.
struct BGSTerrainManager {
    uint64_t data000;  // 0x000
    uint64_t data008;  // 0x008
    uint64_t data010;  // 0x010
    uint64_t data018;  // 0x018
    uint64_t data020;  // 0x020
    uint64_t data028;  // 0x028
    uint64_t data030;  // 0x030
    uint64_t data038;  // 0x038
    uint64_t data040;  // 0x040
    uint64_t data048;  // 0x048
    uint64_t data050;  // 0x050
    uint64_t data058;  // 0x058
    uint64_t data060;  // 0x060
    uint64_t data068;  // 0x068
    uint64_t data070;  // 0x070
    uint64_t data078;  // 0x078
    uint64_t data080;  // 0x080
    uint64_t data088;  // 0x088
    uint64_t data090;  // 0x090
    uint64_t data098;  // 0x098
    uint64_t data0a0;  // 0x0a0
    uint64_t data0a8;  // 0x0a8
    uint64_t data0b0;  // 0x0b0
    uint64_t data0b8;  // 0x0b8
    uint64_t data0c0;  // 0x0c0
    uint64_t data0c8;  // 0x0c8
    uint64_t data0d0;  // 0x0d0
    uint64_t data0d8;  // 0x0d8
    uint64_t data0e0;  // 0x0e0
    FadeNodeArray FadeNodeA;  // 0x0e8

    void RemoveFadeNode(BGSTerrainNode* apNode);
};

// Removes the given node from the fade-node array, if present.
// src: PC_PDB_2019 0x1407c2a60
void BGSTerrainManager::RemoveFadeNode(BGSTerrainNode* apNode)
{
    uint32_t size = FadeNodeA.base.size;
    int found = -1;

    for (uint32_t i = 0; i < size && found == -1; ++i) {
        if (FadeNodeA.data[i] == apNode) {
            found = (int)i;
        }
    }
    if (found == -1) {
        return;
    }

    uint32_t space = size - (uint32_t)found - 1;
    uint32_t moved = 1;
    if (space < moved) {
        moved = space;
    }
    uint32_t newSize = size - moved;
    FadeNodeA.base.MoveItems(FadeNodeA.data, (uint32_t)found, newSize, moved, sizeof(BGSTerrainNode*));
    FadeNodeA.base.size--;
}
}   // namespace ns_BGSTerrainManager_RemoveFadeNode

// @f4 0x1407c2b00  shared/distantterrain/BGSTerrainManager.cpp:243
namespace ns_BGSTerrainManager_RecomputeQuickCullData {
extern "C" float tanf(float);
struct CameraSettings {
    char cameraState[0x15c];
    float fieldOfView;
};
extern float DEG_TO_RAD_BGSTerrainManager;
extern CameraSettings* Main_spWorldRoot;
struct NiPoint2 {
    float x, y;
    explicit NiPoint2(const Vector3& v) : x(v.x), y(v.y) {}
    NiPoint2(float xValue, float yValue) : x(xValue), y(yValue) {}
    NiPoint2& operator+=(const NiPoint2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    NiPoint2& operator*=(float factor) {
        x *= factor;
        y *= factor;
        return *this;
    }
    NiPoint2 operator+(const NiPoint2& right) const {
        NiPoint2 result = *this;
        result += right;
        return result;
    }
    NiPoint2 operator*(float factor) const {
        NiPoint2 result = *this;
        result *= factor;
        return result;
    }
};
struct CameraRow {
    float x, y, z, w;
    Vector3 xyz() const {
        Vector3 v = {x, y, z};
        return v;
    }
};
struct NiCamera {
    char localTransform[0x70];
    CameraRow forward, up, right, position;
    char projection[0xc0];
    float nearDistance, farDistance;
};
struct BGSTerrainManager {
    char bounds[0x40];
    NiPoint2 nearRight, farLeft, nearLeft, farRight;
    void BGSTerrainManager_RecomputeQuickCullData(const NiCamera* camera);
};
void BGSTerrainManager::BGSTerrainManager_RecomputeQuickCullData(const NiCamera* camera) {
    float nearPlane = camera->nearDistance;
    float farPlane = camera->farDistance;
    float slope = tanf(Main_spWorldRoot->fieldOfView * DEG_TO_RAD_BGSTerrainManager * 0.5f);
    const Vector3 worldPosition = camera->position.xyz();
    const Vector3 worldDirection = camera->forward.xyz();
    float nearWidth = slope * nearPlane;
    float farWidth = slope * farPlane;
    NiPoint2 position(worldPosition);
    NiPoint2 right2d(camera->right.x, camera->right.y);
    NiPoint2 forward(worldDirection);
    NiPoint2 nearCenter = position + forward * nearPlane;
    NiPoint2 farCenter = position + forward * farPlane;
    nearRight = nearCenter + right2d * nearWidth;
    nearLeft = nearCenter + right2d * -nearWidth;
    farRight = farCenter + right2d * farWidth;
    farLeft = farCenter + right2d * -farWidth;
}
}   // namespace ns_BGSTerrainManager_RecomputeQuickCullData

// @f4 0x1407c2d50  shared/distantterrain/BGSTerrainManager.cpp:915
uint32_t BGSTerrainManager_SetCullState(uint64_t self, uint64_t arCullState)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x3a);
    if (value1 != 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arCullState);
        *reinterpret_cast<uint32_t*>(self + 0x35) = value2;
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arCullState + 0x4);
        *reinterpret_cast<uint8_t*>(self + 0x3a) = 1;
        *reinterpret_cast<uint8_t*>(self + 0x39) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
        return static_cast<uint32_t>(value4);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x35);
    *reinterpret_cast<uint32_t*>(self + 0x30) = value2;
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(self + 0x39);
    *reinterpret_cast<uint8_t*>(self + 0x34) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arCullState);
    *reinterpret_cast<uint32_t*>(self + 0x35) = value6;
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arCullState + 0x4);
    *reinterpret_cast<uint8_t*>(self + 0x3a) = 1;
    *reinterpret_cast<uint8_t*>(self + 0x39) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    return static_cast<uint32_t>(value8);
}

// @f4 0x1407c2d80  shared/distantterrain/BGSTerrainManager.cpp:925
namespace ns_BGSTerrainManager_RestoreCullState {
struct BGSTerrainManager;

#pragma pack(push, 1)
struct BGSTerrainManager
{
	char pad00[0x30];
	unsigned int u30;
	unsigned char SavedCullState_bCullInstanced;
	unsigned int u35;
	unsigned char ActiveCullState_bCullInstanced;
	unsigned char bCullActive;
    void RestoreCullState();
};
#pragma pack(pop)

unsigned __int64 BGSTerrainManager_SetupActiveCullState();

void BGSTerrainManager::RestoreCullState()
{
	u35 = u30;
	ActiveCullState_bCullInstanced = (unsigned char)SavedCullState_bCullInstanced;
	unsigned char u342 = SavedCullState_bCullInstanced;
	unsigned __int64 setupActiveCullState = BGSTerrainManager_SetupActiveCullState();
	unsigned __int64 v1 = setupActiveCullState;
	bCullActive = 0;
}
}   // namespace ns_BGSTerrainManager_RestoreCullState

// @f4 0x1407c2db0  shared/distantterrain/BGSTerrainManager.cpp:944
namespace ns_BGSTerrainManager_AllotChildNodes {
// src: reasoned name; allocator state preceding a bounded allocation cursor.
struct BlockAllocatorState {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    void* AllocateFixedBlock();

    uintptr_t cursor;
    uintptr_t limit;
};

// src: reasoned name; reserves one fixed-size block within the allocator bounds.
void* BlockAllocatorState::AllocateFixedBlock()
{
    void* result = 0;
    uintptr_t next = cursor + 320;
    if (next <= limit) {
        result = reinterpret_cast<void*>(cursor);
        cursor = next;
    }
    return result;
}
}   // namespace ns_BGSTerrainManager_AllotChildNodes

// @f4 0x1407c2de0  shared/distantterrain/BGSTerrainManager.cpp:959
namespace ns_BGSTerrainManager_QNodeIsFromBuffer {
struct BGSTerrainManager
{
    uint8_t unknown000[0xb8];
    uint64_t pChildNodeBufferStart;
    uint8_t unknown0c0[0x8];
    uint64_t pChildNodeBufferEnd;
    bool QNodeIsFromBuffer(uint64_t value) const;
};

bool BGSTerrainManager::QNodeIsFromBuffer(uint64_t apNode) const
{
    if (apNode >= pChildNodeBufferStart && apNode < pChildNodeBufferEnd)
        return true;
    return false;
}
}   // namespace ns_BGSTerrainManager_QNodeIsFromBuffer

// @f4 0x1407c2e00  shared/distantterrain/BGSTerrainManager.cpp:1004
namespace ns_BGSTerrainManager_GetLODWorld {
extern void* tes_2;
extern void* TES_GetWorldSpace(void* context);
extern void* ExtraDataList_GetInteriorLODWorldSpace(void* context);
extern void* TESWorldSpace_GetParentWorld(void* object, unsigned int mode);
// src: reasoned name; selects an object's cached or fallback reference and follows its mode-1 reference.
void* ResolveEffectiveObjectReference(void* apCurrentCell)
{
    void* selected;
    if (!*reinterpret_cast<void**>(static_cast<char*>(tes_2) + 0x58)) {
        selected = TES_GetWorldSpace(tes_2);
    } else if (apCurrentCell) {
        char* state = static_cast<char*>(apCurrentCell);
        selected = 0;
        if (!(state[0x40] & 1))
            selected = *reinterpret_cast<void**>(state + 0xc8);
        if (!selected)
            selected = ExtraDataList_GetInteriorLODWorldSpace(*reinterpret_cast<void**>(state + 0x48));
    } else {
        return 0;
    }
    if (selected && TESWorldSpace_GetParentWorld(selected, 1))
        return TESWorldSpace_GetParentWorld(selected, 1);
    return selected;
}
}   // namespace ns_BGSTerrainManager_GetLODWorld

// @f4 0x1407c2e90  shared/distantterrain/BGSTerrainManager.cpp:1065
namespace ns_BGSTerrainManager_SetClipVolume {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3 &o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 &operator=(const NiPoint3 &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
class NiPoint4 {
public:
    struct NiPoint4Struct {
        float x, y, z, w;
    };
    union {
        NiPoint4Struct v;
        float pt[4];
    };
    NiPoint4 &operator=(const NiPoint4 &o) {
        float d = o.v.w;
        float c = o.v.z;
        float b = o.v.y;
        float a = o.v.x;
        v.x = a;
        v.y = b;
        v.z = c;
        v.w = d;
        return *this;
    }
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
static inline void XMStoreFloat3x4A(NiMatrix3 *pDestination, const XMMATRIX &M) {
    _mm_store_ps(&pDestination->entry[0].v.x, M.r[0]);
    _mm_store_ps(&pDestination->entry[1].v.x, M.r[1]);
    _mm_store_ps(&pDestination->entry[2].v.x, M.r[2]);
}
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
    float fSinAngle, fCosAngle;
    DirectX_XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    XMMATRIX M;
    __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
    M.r[0] = vTemp;
    vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
    M.r[1] = _mm_mul_ps(vTemp, DirectX_g_XMNegateX);
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = DirectX_g_XMIdentityR2;
    return M;
}
class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    void *pReserved;
    unsigned int uiFlags;
    NiUpdateData() : fTime(0.0f), pCamera(0), pReserved(0), uiFlags(0) {}
};
class BSGeometry : public NiRefObject {
public:
    char pad[0x20];
    NiMatrix3 localRotate;    // 0x30
    NiPoint3 localTranslate;  // 0x60
    char pad1[0x34];
    NiPoint3 worldTranslate;  // 0xa0
};
class NiAVObject;
class NiDirectionalLight;
class ShadowSceneNode;
class TESObjectCELL;
class TESWorldSpace;
class TES;
class BSDistantObjectInstanceRenderer;

class NiAVObject : public NiRefObject {
public:
    char pad0[0x18];
    NiAVObject *parent;       // 0x28
    NiMatrix3 localRotate;    // 0x30
    NiPoint3 localTranslate;  // 0x60
    float localScale;
    char pad1[0x30];          // 0x70 world rotate
    NiPoint3 worldTranslate;  // 0xa0
};
class BSDistantObjectInstanceRenderer {
public:
    char pad[0x34];
    NiPoint3 offset;          // 0x34
    NiMatrix3 rotate;         // 0x40
};
class TESWorldSpace {
public:
    char pad[0x1c0];
    NiPoint3 lodOffset;       // 0x1c0
};
class TESObjectCELL {
public:
    char pad[0x48];
    ExtraDataList *extraList; // 0x48
};
class TES {
public:
    char pad[0x58];
    TESObjectCELL *interiorCell; // 0x58
};
class BGSPrimitive {
public:
    char pad[0xc];
    NiPoint3 vBounds;
};
class BGSTerrainManager {
public:
    char pad[0xd8];
    NiPoint3 InteriorAdjustedOffset;
    void SetClipVolume(BGSPrimitive *apVolume, const NiPoint3 &aCenter);
    static void UpdateLODLighting();
};

extern TES *tes_2;
extern NiAVObject *BGSTerrainManager_spLODRoot;
extern ShadowSceneNode *BSShaderManager_St;
extern NiPoint3 BSShaderManager_St_ClipVolume_0_x;
extern NiPoint3 BSShaderManager_St_ClipVolume_1_x;
extern NiPointer<BSGeometry> BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_IDENTITY;

extern TESObjectCELL *TES_GetCurrentCell(TES *self);
extern void BSShaderUtil_ClearRenderPasses(NiAVObject *apRoot);
extern float TESObjectCELL_GetNorthRotation(TESObjectCELL *self);
extern void DirectX_XMScalarSinCos(float *pSin, float *pCos, float Value);
extern void ExtraDataList_GetInteriorLODWorldSpaceOffset(ExtraDataList const *self, NiPoint3 &arkOffset);
extern TESWorldSpace *TES_GetWorldSpace(TES const *self);
extern BSDistantObjectInstanceRenderer &BSDistantObjectInstanceRenderer_QInstance();
extern BSGeometry *BSShaderUtil_GenerateEllipsoid(NiPoint3 const &aRadius);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
extern void ShadowSceneNode_SetLocalSunLight(ShadowSceneNode *self, NiDirectionalLight *apLight);

// src: PC_PDB_2019 0x1407c2e90
void BGSTerrainManager::SetClipVolume(BGSPrimitive *apVolume, const NiPoint3 &aCenter) {
    if (apVolume) {
        TESObjectCELL *cell = TES_GetCurrentCell(tes_2);
        BSShaderUtil_ClearRenderPasses(BGSTerrainManager_spLODRoot);
        NiMatrix3 rot;
        XMStoreFloat3x4A(&rot, XMMatrixRotationZ(TESObjectCELL_GetNorthRotation(cell)));
        NiPoint3 offset;
        TES *tes = tes_2;
        if (tes->interiorCell) {
            ExtraDataList_GetInteriorLODWorldSpaceOffset(tes->interiorCell->extraList, offset);
        } else {
            TESWorldSpace *world = TES_GetWorldSpace(tes);
            NiPoint3 w = world->lodOffset;
            offset = -w;
        }
        BGSTerrainManager_spLODRoot->parent->localRotate = rot;
        BGSTerrainManager_spLODRoot->parent->localTranslate = offset;
        BSDistantObjectInstanceRenderer &renderer = BSDistantObjectInstanceRenderer_QInstance();
        renderer.offset = offset;
        renderer.rotate = rot;
        InteriorAdjustedOffset.x = rot.entry[0].v.x * offset.x + rot.entry[0].v.y * offset.y + rot.entry[0].v.z * offset.z;
        InteriorAdjustedOffset.y = rot.entry[1].v.x * offset.x + rot.entry[1].v.y * offset.y + rot.entry[1].v.z * offset.z;
        InteriorAdjustedOffset.z = rot.entry[2].v.x * offset.x + rot.entry[2].v.y * offset.y + rot.entry[2].v.z * offset.z;
        NiPoint3 radius = apVolume->vBounds;
        BSShaderManager_St_ClipVolume_0_x = aCenter;
        BSShaderManager_St_ClipVolume_1_x = radius;
        BSGeometry *geom = BSShaderUtil_GenerateEllipsoid(radius);
        BSShaderManager_St_spClipVolumeGeom_m_pObject = geom;
        BSShaderManager_St_spClipVolumeGeom_m_pObject->localTranslate = aCenter;
        BSShaderManager_St_spClipVolumeGeom_m_pObject->worldTranslate = aCenter;
        NiUpdateData upd;
        NiAVObject_Update(BGSTerrainManager_spLODRoot->parent, upd);
    } else {
        BSShaderManager_St_ClipVolume_0_x = NiPoint3_ZERO;
        BSShaderManager_St_ClipVolume_1_x = NiPoint3_ZERO;
        BGSTerrainManager_spLODRoot->parent->localRotate = NiMatrix3_IDENTITY;
        BGSTerrainManager_spLODRoot->parent->localTranslate = NiPoint3_ZERO;
        BSDistantObjectInstanceRenderer &renderer = BSDistantObjectInstanceRenderer_QInstance();
        renderer.offset = NiPoint3_ZERO;
        renderer.rotate = NiMatrix3_IDENTITY;
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, 0);
        BSShaderManager_St_spClipVolumeGeom_m_pObject = 0;
        BSShaderUtil_ClearRenderPasses(BGSTerrainManager_spLODRoot);
        NiUpdateData upd;
        NiAVObject_Update(BGSTerrainManager_spLODRoot->parent, upd);
        InteriorAdjustedOffset = NiPoint3_ZERO;
    }
    UpdateLODLighting();
}
}   // namespace ns_BGSTerrainManager_SetClipVolume

// @f4 0x1407c3940  shared/distantterrain/BGSTerrainManager.cpp:965
namespace ns_BGSTerrainManager_InitChildNodeBuffer {
// src: PC_PDB_2019 0x1407c3940
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void* MemoryManager_Allocate(void*, uint64_t, uint32_t, bool);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;

struct BGSTerrainManager {
    uint8_t pad[0x20];
    uint32_t iMinLevel;   // +0x20
    uint32_t iRootLevel;       // +0x24
    uint8_t pad2[0x8c];
    uint32_t uiTotalChildNodes;    // +0xb4
    uint8_t* pChildNodeBufferStart;     // +0xb8
    uint8_t* pChildNodeBufferCurr;    // +0xc0
    uint8_t* pChildNodeBufferEnd;    // +0xc8
    uint8_t* InitChildNodeBuffer();
};

uint8_t* BGSTerrainManager::InitChildNodeBuffer()
{
    uint32_t size = iRootLevel;
    uint32_t cap = iMinLevel;
    uint32_t d = 4;
    uint32_t n = d - 3;
    if (size > cap) {
        do {
            n += d;
            size >>= 1;
            d <<= 2;
        } while (size > cap);
    }
    uiTotalChildNodes = n;
    uint32_t bytes = n * 5 * 16;
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    uint8_t* p = (uint8_t*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
    pChildNodeBufferStart = p;
    pChildNodeBufferCurr = p + 0x50;
    pChildNodeBufferEnd = p + bytes;
    return p;
}
}   // namespace ns_BGSTerrainManager_InitChildNodeBuffer

// @f4 0x1407c39e0  shared/distantterrain/BGSTerrainManager.cpp:986
namespace ns_BGSTerrainManager_KillChildNodeBuffer {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);   // MemoryManager::Deallocate
void BGSTerrainNode_dtor(void* entry);    // destructor of the 0x50-byte pool entry

// A 0x50-byte entry of the pool; its destructor is not bound yet.
struct PoolEntry {
    ~PoolEntry() { BGSTerrainNode_dtor(this); }
    char contents[0x50];
};

// The owner of the entry pool; only the pool fields are known.
struct PoolOwner {
    void FreeEntries();

    char unknown[0xb4];
    uint32_t entryCount;     // b4
    PoolEntry* entries;      // b8
    PoolEntry* entriesUsed;  // c0
    PoolEntry* entriesEnd;   // c8
};

// src: reasoned name. Destroys every entry of the block, gives the block back to the MemoryManager and clears the pool.
void PoolOwner::FreeEntries()
{
    if (entries) {
        PoolEntry* end = entriesEnd;
        PoolEntry* entry = entries;
        do {
            entry->~PoolEntry();
            ++entry;
        } while (entry < end);
        void* block = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        entriesUsed = 0;
        entriesEnd = 0;
        entries = 0;
        entryCount = 0;
    }
}
}   // namespace ns_BGSTerrainManager_KillChildNodeBuffer

// @f4 0x1407c3a80  shared/distantterrain/BGSTerrainManager.cpp:932
namespace ns_BGSTerrainManager_SetupActiveCullState {
struct BGSTerrainManager {
    uint8_t unk00[0x35];
    uint8_t ActiveCullState_bCullRoot;
    uint8_t ActiveCullState_bCullLand;
    uint8_t ActiveCullState_bCullTrees;
    uint8_t ActiveCullState_bCullObjects;
    uint8_t ActiveCullState_bCullInstanced;
    void SetupActiveCullState();
};

struct NiAVObject {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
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
    virtual void SetAppCulled(uint8_t enabled);
    virtual void GetObjectByName();
};

struct State {
    uint8_t unk00[0x70];
    uint8_t flag70;
};

extern NiAVObject* BGSTerrainManager_spLODRoot;
extern NiAVObject* BGSTerrainManager_spLODLandRoot;
extern NiAVObject* BGSTerrainManager_spLODObjectRoot;

State* BSDistantObjectInstanceRenderer_QInstance();

void BGSTerrainManager::SetupActiveCullState()
{
    BGSTerrainManager_spLODRoot->SetAppCulled(ActiveCullState_bCullRoot);
    BGSTerrainManager_spLODLandRoot->SetAppCulled(ActiveCullState_bCullRoot || ActiveCullState_bCullLand);
    BGSTerrainManager_spLODObjectRoot->SetAppCulled(ActiveCullState_bCullRoot || ActiveCullState_bCullObjects);
    bool flag = ActiveCullState_bCullInstanced == 0;
    BSDistantObjectInstanceRenderer_QInstance()->flag70 = flag;
}
}   // namespace ns_BGSTerrainManager_SetupActiveCullState

// @f4 0x1407c3b00  shared/distantterrain/BGSTerrainManager.cpp:1116
namespace ns_BGSTerrainManager_GetActiveOffset {
// A point in space.  src: Gamebryo naming
struct NiPoint3 {
    NiPoint3() {}

    NiPoint3 operator-() const
    {
        NiPoint3 result;
        result.x = -x;
        result.y = -y;
        result.z = -z;
        return result;
    }

    float x;
    float y;
    float z;
};

// What gives the point while there is a holder.
struct PointSource {
    NiPoint3 ExtraDataList_GetInteriorLODWorldSpaceOffset() const;
};

// Holds the point source.
struct SourceHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    PointSource* source;
};

// What the fallback point is read from.
struct FallbackState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    NiPoint3 point;
};

// The object everything is reached through.
struct Owner {
    FallbackState* TES_GetWorldSpace();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    SourceHolder* holder;
};

extern Owner* tes_2;

// Something that asks for the point; nothing of it is used.
struct BGSTerrainManager {
    NiPoint3 BGSTerrainManager_GetActiveOffset() const;
};

// The point from the owner's source when there is a holder, else the fallback point turned around.
NiPoint3 BGSTerrainManager::BGSTerrainManager_GetActiveOffset() const
{
    Owner* owner = tes_2;
    if (owner->holder) {
        return owner->holder->source->ExtraDataList_GetInteriorLODWorldSpaceOffset();
    }
    NiPoint3 point = owner->TES_GetWorldSpace()->point;
    return -point;
}
}   // namespace ns_BGSTerrainManager_GetActiveOffset

// @f4 0x1407c3b80  shared/distantterrain/BGSTerrainManager.cpp:745
namespace ns_BGSTerrainManager_RunUpdate {
uint64_t BGSTerrainNode_Update(uint64_t, uint64_t, uint64_t, uint32_t);
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t FlushReleases() = 0;
};
class DispatchInterface_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t FlushReleases() = 0;
};
class DispatchInterface_5c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t FlushReleases() = 0;
};
uint64_t BGSTerrainManager_SetupActiveCullState(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSBttDB;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

uint64_t BGSTerrainManager_RunUpdate(uint64_t self, BGSTerrainNode* apNode, uint64_t aViewPos, uint64_t apCurrentCell, uint64_t abUpdateVisibility)
{
    BGSTerrainNode_Update(reinterpret_cast<uint64_t>(apNode), aViewPos, apCurrentCell, (static_cast<uint8_t>(abUpdateVisibility) != 0) ? 0xa7 : 0x87);
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    reinterpret_cast<DispatchInterface_42*>(value2)->FlushReleases();
    const uint64_t value5 = BSTSingletonSDMBase_pinstanceS_BGSBttDB;
    reinterpret_cast<DispatchInterface_4f*>(value5)->FlushReleases();
    const uint64_t value8 = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
    reinterpret_cast<DispatchInterface_5c*>(value8)->FlushReleases();
    const uint64_t callResult5 = BGSTerrainManager_SetupActiveCullState(self);
    apNode->uiNodeState = (apNode->uiNodeState & 0xffffefffu);
    return callResult5;
}
}   // namespace ns_BGSTerrainManager_RunUpdate

// @f4 0x1407c3c00  shared/distantterrain/BGSTerrainManager.cpp:774
namespace ns_BGSTerrainManager_RunUpdate_CellGridShift {
uint64_t BGSTerrainNode_Update(uint64_t, uint64_t, uint64_t, uint32_t);
uint64_t TES_InitDistantTextureBlending(uint64_t);

extern uint8_t BGSTerrainManager_bLoadScreen;
extern uint64_t tes_2;

uint64_t BGSTerrainManager_RunUpdate_CellGridShift(uint64_t self, uint64_t apNode, uint64_t aViewPos, uint64_t apCurrentCell)
{
    const uint8_t value1 = BGSTerrainManager_bLoadScreen;
    if (value1 != 0) {
        return apCurrentCell;
    }
    BGSTerrainNode_Update(apNode, aViewPos, apCurrentCell, 0xe2);
    const uint64_t value3 = tes_2;
    return TES_InitDistantTextureBlending(value3);
}
}   // namespace ns_BGSTerrainManager_RunUpdate_CellGridShift

// @f4 0x1407c3c50  shared/distantterrain/BGSTerrainManager.cpp:1151
uint64_t BGSTerrainNode_UpdateFade(uint64_t);

uint32_t BGSTerrainManager_lambda_03b557a2_operator_call(uint64_t self, uint64_t apNode, uint64_t arRemove)
{
    BGSTerrainNode_UpdateFade(apNode);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apNode + 0x40);
    *reinterpret_cast<uint8_t*>(arRemove) = static_cast<uint8_t>((value2 & 0x38000) == 0);
    return 1;
}

// @f4 0x1407c3c90  shared/distantterrain/BGSTerrainManager.cpp:1155
namespace ns_BGSTerrainManager_lambda_03b557a2_helper_func_cdecl {
uint64_t BGSTerrainNode_UpdateFade();

uint32_t BGSTerrainManager_lambda_03b557a2_helper_func_cdecl(uint64_t apNode, uint64_t arRemove)
{
    BGSTerrainNode_UpdateFade();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(apNode + 0x40);
    *reinterpret_cast<uint8_t*>(arRemove) = static_cast<uint8_t>((value2 & 0x38000) == 0);
    return BSContainer::Continue;
}
}   // namespace ns_BGSTerrainManager_lambda_03b557a2_helper_func_cdecl

// @f4 0x1407c3cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainManager_lambda_3d684896_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainManager_lambda_3d684896_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainManager_lambda_3d684896_operator_call

// @f4 0x1407c3d70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainManager_lambda_a79d7a53_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainManager_lambda_a79d7a53_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainManager_lambda_a79d7a53_operator_call

// @f4 0x1407c3e00  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTerrainManager_lambda_7dd96f9e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1407c3e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainManager_lambda_7dd96f9e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSTerrainManager_lambda_7dd96f9e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerrainManager_lambda_7dd96f9e_helper_func_cdecl

// @f4 0x1407c3eb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainManager_lambda_4308c4c3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTerrainManager_lambda_4308c4c3_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTerrainManager_lambda_4308c4c3_operator_call

// @f4 0x1407c3f00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainManager_lambda_4308c4c3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTerrainManager_lambda_4308c4c3_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSTerrainManager_lambda_4308c4c3_helper_func_cdecl

// @f4 0x1407c4140  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSTerrainNode(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1407c4190  bscore/bstarrayalg.h:220
namespace ns_Find_BGSTerrainNode_BSTArrayHeapAllocator_BGSTerrainNode {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSTerrainNode_BSTArrayHeapAllocator_BGSTerrainNode(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSTerrainNode_BSTArrayHeapAllocator_BGSTerrainNode

// @f4 0x1407c41e0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_bfd1e5af {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_bfd1e5af(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_bfd1e5af

// @f4 0x1407c42d0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_bfe0b102 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_bfe0b102(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_bfe0b102

// @f4 0x1407c43c0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_ea97aef0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_ea97aef0(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBtoDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_ea97aef0

// @f4 0x1407c44b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_ctor

// @f4 0x1407c44d0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1407c4530  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_BGSTerrainManager {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_BGSTerrainManager(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_ctor_BGSTerrainManager

// @f4 0x1407c4590
namespace ns_BGSTerrainUpdateManager_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct BGSTerrainUpdateManager { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
BGSTerrainUpdateManager* BGSTerrainUpdateManager_ctor(BGSTerrainUpdateManager* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BGSTerrainUpdateManager_ctor

// @f4 0x1407c45c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_dtor {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSQueuedTerrainUpdatePtrArray::BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_dtor

// @f4 0x1407c4600  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_dtor {
struct BGSTerrainNode;  // BGSTerrainNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTerrainNodePtrArray::BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_dtor

// @f4 0x1407c4660
namespace ns_BGSTerrainUpdateManager_dtor {
struct BGSTerrainUpdateManager : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BGSTerrainUpdateManager* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BGSTerrainUpdateManager_dtor(BGSTerrainUpdateManager* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BGSTerrainUpdateManager_dtor

// @f4 0x1407c4710
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSTerrainNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSTerrainNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSTerrainNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1407c4770
namespace ns_BGSTerrainUpdateManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct BGSTerrainUpdateManager {
    BSTArrayHeapAllocator allocator;
    uint32_t PendingUpdates_iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BGSTerrainUpdateManager_scalar_deleting_dtor(BGSTerrainUpdateManager* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->PendingUpdates_iSize = 0;
    }
    BSTArrayBase_dtor(&object->PendingUpdates_iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTerrainUpdateManager_scalar_deleting_dtor

// @f4 0x1407c47f0
namespace ns_BSDistantObjectInstanceRenderer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSDistantObjectInstanceRenderer_dtor(void*, int);

void* BSDistantObjectInstanceRenderer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSDistantObjectInstanceRenderer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSDistantObjectInstanceRenderer_scalar_deleting_dtor

// @f4 0x1407c4850  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Add

// @f4 0x1407c48b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_AddUninitialized {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerrainNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTerrainNode*));
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407c48f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_Clear {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSQueuedTerrainUpdatePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_Clear

// @f4 0x1407c4920  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Clear {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTerrainNodePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Clear

// @f4 0x1407c4a10  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve {
// BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1407c4a50  bsshader/BSDistantObjectInstanceRenderer.h:49
namespace ns_BSDistantObjectInstanceRenderer_KillSDM {
// Guards teardown of the global runtime against an uninitialized state.
// src: reasoned name — global guard object in the shutdown path.
extern "C" {
    extern void* BSDistantObjectInstanceRenderer_pInstance;
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];

    void BSDistantObjectInstanceRenderer_dtor(void* p);
    void MemoryManager_UpdateInitState(void* a, const int* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

void BSDistantObjectInstanceRenderer_KillSDM(void)
{
    void* p = BSDistantObjectInstanceRenderer_pInstance;
    if (!p) return;
    BSDistantObjectInstanceRenderer_dtor(p);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
}
}   // namespace ns_BSDistantObjectInstanceRenderer_KillSDM

// @f4 0x1407c4ab0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_MoveItems {
struct BGSTerrainNode;  // BGSTerrainNode

// BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>
struct BGSTerrainNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSTerrainNodePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSTerrainNode*));
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407c4b30  bscore/BSTArray.inl:1040
void BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1407c4b90  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveAt {

struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1407c4c30  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct ArrayEntry;

struct ArrayIterator
{
    ArrayEntry** position;

    ArrayIterator(ArrayEntry** entry) : position(entry) {}
    ArrayIterator(const ArrayIterator& other) : position(other.position) {}
};

void BSTArrayBase_MoveItems(uint32_t* size, ArrayEntry** entries, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t entrySize);

struct EntryArray
{
    ArrayEntry** entries;
    size_t capacity;
    uint32_t size;

    uint32_t IndexOf(ArrayIterator position) const
    {
        return static_cast<uint32_t>(position.position - entries);
    }

    ArrayIterator BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const ArrayIterator& position);
};

ArrayIterator EntryArray::BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const ArrayIterator& aWhere)
{
    const uint32_t index = IndexOf(aWhere);
    const uint32_t following = size - index - 1;
    const uint32_t replacementCount = following < 1 ? following : 1;
    BSTArrayBase_MoveItems(&size, entries, index, size - replacementCount, replacementCount, sizeof(*entries));
    if (!--size)
        return ArrayIterator(0);
    return ArrayIterator(entries + index);
}
}   // namespace ns_BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1407c4cc0  bscore/BSTArray.inl:1146
void BSTArray_BGSTerrainNode_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x142a67350  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTerrainManager

// @f4 0x142a67380  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSTerrainManager()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a67390  bscore/bstsingleton.h:138
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSTerrainManager {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_BGSTerrainManager

// @f4 0x142a673e0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainManager);
}

// @f4 0x142a673f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainManager

// @f4 0x142a67400  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainManager

// @f4 0x142a67410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainManager

// @f4 0x142a67420  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainManager);
}

// @f4 0x142a67430  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerrainManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerrainManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerrainManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerrainManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerrainManager

// @f4 0x142a67440  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainManager

// @f4 0x142a67450  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerrainManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerrainManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerrainManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerrainManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerrainManager

// @f4 0x142a67460  shared/distantterrain/BGSTerrainManager.cpp:64
extern uint8_t atexit_BGSTerrainManager_spLODLandRoot;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spLODLandRoot(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spLODLandRoot);
}

// @f4 0x142a67470  shared/distantterrain/BGSTerrainManager.cpp:67
namespace ns_init_BGSTerrainManager_spLODLandRootPerLevel {
extern void* BGSTerrainManager_spLODLandRootPerLevel;
extern void* BGSTerrainManager_spLODLandRootPerLevel_1_m_pObject;
extern void* BGSTerrainManager_spLODLandRootPerLevel_2_m_pObject;
extern void* BGSTerrainManager_spLODLandRootPerLevel_3_m_pObject;
void atexit_atonexit(void (*)());
void atexit_BGSTerrainManager_spLODLandRootPerLevel();

void init_BGSTerrainManager_spLODLandRootPerLevel()
{
    BGSTerrainManager_spLODLandRootPerLevel = 0;
    BGSTerrainManager_spLODLandRootPerLevel_1_m_pObject = 0;
    BGSTerrainManager_spLODLandRootPerLevel_2_m_pObject = 0;
    BGSTerrainManager_spLODLandRootPerLevel_3_m_pObject = 0;
    atexit_atonexit(atexit_BGSTerrainManager_spLODLandRootPerLevel);
}
}   // namespace ns_init_BGSTerrainManager_spLODLandRootPerLevel

// @f4 0x142a674a0  shared/distantterrain/BGSTerrainManager.cpp:65
namespace ns_init_BGSTerrainManager_spLODObjectRoot {
extern uint8_t atexit_BGSTerrainManager_spLODObjectRoot;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spLODObjectRoot(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spLODObjectRoot);
}
}   // namespace ns_init_BGSTerrainManager_spLODObjectRoot

// @f4 0x142a674b0  shared/distantterrain/BGSTerrainManager.cpp:68
namespace ns_init_BGSTerrainManager_spLODObjectRootPerLevel {
extern void* BGSTerrainManager_spLODObjectRootPerLevel;
extern void* BGSTerrainManager_spLODObjectRootPerLevel_1_m_pObject;
extern void* BGSTerrainManager_spLODObjectRootPerLevel_2_m_pObject;
extern void* BGSTerrainManager_spLODObjectRootPerLevel_3_m_pObject;
void atexit_atonexit(void (*)());
void atexit_BGSTerrainManager_spLODObjectRootPerLevel();

void init_BGSTerrainManager_spLODObjectRootPerLevel()
{
    BGSTerrainManager_spLODObjectRootPerLevel = 0;
    BGSTerrainManager_spLODObjectRootPerLevel_1_m_pObject = 0;
    BGSTerrainManager_spLODObjectRootPerLevel_2_m_pObject = 0;
    BGSTerrainManager_spLODObjectRootPerLevel_3_m_pObject = 0;
    atexit_atonexit(atexit_BGSTerrainManager_spLODObjectRootPerLevel);
}
}   // namespace ns_init_BGSTerrainManager_spLODObjectRootPerLevel

// @f4 0x142a674e0  shared/distantterrain/BGSTerrainManager.cpp:63
extern uint8_t atexit_BGSTerrainManager_spLODRoot;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spLODRoot(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spLODRoot);
}

// @f4 0x142a674f0  shared/distantterrain/BGSTerrainManager.cpp:61
namespace ns_init_BGSTerrainManager_spTreeNode {
extern uint8_t atexit_BGSTerrainManager_spTreeNode;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spTreeNode(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spTreeNode);
}
}   // namespace ns_init_BGSTerrainManager_spTreeNode

// @f4 0x142a67500  shared/distantterrain/BGSTerrainManager.cpp:62
namespace ns_init_BGSTerrainManager_spWaterNode {
extern uint8_t atexit_BGSTerrainManager_spWaterNode;
void* atexit_atonexit(void*);

void* init_BGSTerrainManager_spWaterNode(void) {
    return atexit_atonexit(&atexit_BGSTerrainManager_spWaterNode);
}
}   // namespace ns_init_BGSTerrainManager_spWaterNode

// @f4 0x142a67510  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSTerrainManager {
extern float DEG_1_BGSTerrainManager;
extern float DEG_15_BGSTerrainManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSTerrainManager()
{
    DEG_15_BGSTerrainManager = DEG_1_BGSTerrainManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSTerrainManager

// @f4 0x142a67530  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSTerrainManager;
extern float DEG_1_BGSTerrainManager;

void init_DEG_1_BGSTerrainManager()
{
    DEG_1_BGSTerrainManager = DEG_TO_RAD_BGSTerrainManager;
}

// @f4 0x142a67550  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSTerrainManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTerrainManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTerrainManager, 0);
}

// @f4 0x142a67560  shared/distantterrain/BGSTerrainManager.cpp:55
namespace ns_init_bDisplayCloudLOD {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDisplayCloudLOD;   // INISetting "bDisplayCloudLOD:TerrainManager"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDisplayCloudLOD();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisplayCloudLOD:TerrainManager": registers it with the INISettingCollection.
// src: STRING "bDisplayCloudLOD:TerrainManager" (the key of the setting at bDisplayCloudLOD)
void InitINISetting_bDisplayCloudLOD_TerrainManager()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDisplayCloudLOD);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDisplayCloudLOD);
}
}   // namespace ns_init_bDisplayCloudLOD

// @f4 0x142a67680  shared/distantterrain/BGSTerrainManager.cpp:302
namespace ns_init_cameraTerrainLock {
extern uint32_t cameraTerrainLock_uiLockCount;

void init_cameraTerrainLock()
{
    cameraTerrainLock_uiLockCount = 0;
}
}   // namespace ns_init_cameraTerrainLock

// @f4 0x142a67690  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BGSTerrainManager;
extern float fBS2HkScaleSC_BGSTerrainManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSTerrainManager()
{
    fBS2HkScaleSC_BGSTerrainManager = 1.0f / fHk2BSScaleSC_BGSTerrainManager;
}

// @f4 0x142a67720  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerrainManager {
extern float DEG_15_BGSTerrainManager;
extern float fMaxAngleToConsiderForwardC_BGSTerrainManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerrainManager()
{
    fMaxAngleToConsiderForwardC_BGSTerrainManager = DEG_15_BGSTerrainManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSTerrainManager

// @f4 0x142a67740  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSTerrainManager {
extern float DEG_1_BGSTerrainManager;
extern float fSmallAngleS_BGSTerrainManager;

void init_Movement_Constants_fSmallAngleS_BGSTerrainManager()
{
    fSmallAngleS_BGSTerrainManager = DEG_1_BGSTerrainManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSTerrainManager

// @f4 0x142a67760  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTerrainManager {
extern float DEG_1_BGSTerrainManager;
extern float fSmallAngleSpeedS_BGSTerrainManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSTerrainManager()
{
    fSmallAngleSpeedS_BGSTerrainManager = DEG_1_BGSTerrainManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSTerrainManager

// @f4 0x142a67780  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSTerrainManager;
extern float vBS2HkScaleSC_BGSTerrainManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSTerrainManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSTerrainManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSTerrainManager()
{
    vBS2HkScaleSC_BGSTerrainManager = fBS2HkScaleSC_BGSTerrainManager;
    vBS2HkScaleSC_m128_f32_1_BGSTerrainManager = fBS2HkScaleSC_BGSTerrainManager;
    vBS2HkScaleSC_m128_f32_2_BGSTerrainManager = fBS2HkScaleSC_BGSTerrainManager;
}

// @f4 0x142a677b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTerrainManager {
extern float fHk2BSScaleSC_BGSTerrainManager;
extern float vHk2BSScaleSC_BGSTerrainManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSTerrainManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSTerrainManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSTerrainManager()
{
    vHk2BSScaleSC_BGSTerrainManager = fHk2BSScaleSC_BGSTerrainManager;
    vHk2BSScaleSC_m128_f32_1_BGSTerrainManager = fHk2BSScaleSC_BGSTerrainManager;
    vHk2BSScaleSC_m128_f32_2_BGSTerrainManager = fHk2BSScaleSC_BGSTerrainManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSTerrainManager

// @f4 0x142bbeb70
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

// @f4 0x142bbebd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainManager

// @f4 0x142bbebe0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainManager()
{
}

// @f4 0x142bbebf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainManager

// @f4 0x142bbec00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainManager

// @f4 0x142bbec10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainManager

// @f4 0x142bbec20
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTerrainManager()
{
}

// @f4 0x142bbec30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainManager

// @f4 0x142bbec40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerrainManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerrainManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTerrainManager

// @f4 0x142bbec50
namespace ns_atexit_BGSTerrainManager_spLODLandRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BGSTerrainManager_spLODLandRoot;

void atexit_BGSTerrainManager_spLODLandRoot()
{
    NiRefObject* object = BGSTerrainManager_spLODLandRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spLODLandRoot

// @f4 0x142bbec70
namespace ns_atexit_BGSTerrainManager_spLODLandRootPerLevel {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 4 reference-counted pointers; atexit_BGSTerrainManager_spLODLandRootPerLevel is its atexit destructor.
extern NiPointer<NiRefObject> BGSTerrainManager_spLODLandRootPerLevel[4];

void atexit_BGSTerrainManager_spLODLandRootPerLevel()
{
	NiPointer<NiRefObject>* element = BGSTerrainManager_spLODLandRootPerLevel + 4;
	for (int count = 3; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_BGSTerrainManager_spLODLandRootPerLevel

// @f4 0x142bbecc0
namespace ns_atexit_BGSTerrainManager_spLODObjectRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BGSTerrainManager_spLODObjectRoot;

void atexit_BGSTerrainManager_spLODObjectRoot()
{
    NiRefObject* object = BGSTerrainManager_spLODObjectRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spLODObjectRoot

// @f4 0x142bbece0
namespace ns_atexit_BGSTerrainManager_spLODObjectRootPerLevel {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A static array of 4 reference-counted pointers; atexit_BGSTerrainManager_spLODObjectRootPerLevel is its atexit destructor.
extern NiPointer<NiRefObject> BGSTerrainManager_spLODObjectRootPerLevel[4];

void atexit_BGSTerrainManager_spLODObjectRootPerLevel()
{
	NiPointer<NiRefObject>* element = BGSTerrainManager_spLODObjectRootPerLevel + 4;
	for (int count = 3; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_BGSTerrainManager_spLODObjectRootPerLevel

// @f4 0x142bbed30
namespace ns_atexit_BGSTerrainManager_spLODRoot {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BGSTerrainManager_spLODRoot;

void atexit_BGSTerrainManager_spLODRoot()
{
    NiRefObject* object = BGSTerrainManager_spLODRoot;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spLODRoot

// @f4 0x142bbed50
namespace ns_atexit_BGSTerrainManager_spTreeNode {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BGSTerrainManager_spTreeNode;

void atexit_BGSTerrainManager_spTreeNode()
{
    NiRefObject* object = BGSTerrainManager_spTreeNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spTreeNode

// @f4 0x142bbed70
namespace ns_atexit_BGSTerrainManager_spWaterNode {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BGSTerrainManager_spWaterNode;

void atexit_BGSTerrainManager_spWaterNode()
{
    NiRefObject* object = BGSTerrainManager_spWaterNode;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BGSTerrainManager_spWaterNode

// @f4 0x142bbed90
namespace ns_atexit_bDisplayCloudLOD {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisplayCloudLOD:TerrainManager".
extern SettingT<INISettingCollection> bDisplayCloudLOD;

// Exit-time destructor of the INI setting "bDisplayCloudLOD:TerrainManager".  src: STRING "bDisplayCloudLOD:TerrainManager" (the setting's key)
void DestroyINISetting_bDisplayCloudLOD_TerrainManager()
{
    bDisplayCloudLOD.~SettingT();
}
}   // namespace ns_atexit_bDisplayCloudLOD
