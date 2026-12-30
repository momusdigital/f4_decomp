// Functions of game/misc/SceneGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "types/SceneGraph.h"
#include "types/BGSTerrainNode.h"
#include "types/NiRTTI.h"
#include "types/Sky.h"

// @f4 0x140d55d60  game/misc/SceneGraph.cpp:44
namespace ns_SceneGraph_ctor {
uint64_t BSSceneGraph_ctor();
uint64_t BSShaderUtil_SetCameraFOV_BSSceneGraph(uint64_t, float, uint8_t, uint32_t, uint8_t);

extern unsigned char SceneGraph_vftable[];
extern float fDefaultFOV_uValue_str;

uint64_t SceneGraph_ctor(uint64_t self)
{
    BSSceneGraph_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(SceneGraph_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x160) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(self + 0x168) = static_cast<uint16_t>(0);
    const float value5 = fDefaultFOV_uValue_str;
    BSShaderUtil_SetCameraFOV_BSSceneGraph(self, value5, 1, 0, static_cast<uint8_t>(0));
    return self;
}
}   // namespace ns_SceneGraph_ctor

// @f4 0x140d55e40  game/misc/SceneGraph.cpp:71


// BSSceneGraph::GetNearDistance // src: PDB 1.10.155
float BSSceneGraph_GetNearDistance(SceneGraph* graph);

// SceneGraph::GetNearDistance // src: RTTI (SceneGraph, vtable slot 68)
// Returns the custom near distance while it is active, otherwise the base graph's near distance.
float SceneGraph::GetNearDistance()
{
    if (bCustomNearDistanceActive)
        return fCustomNearDistance;
    return BSSceneGraph_GetNearDistance(this);
}


// @f4 0x140d55e60  game/misc/SceneGraph.cpp:103
namespace ns_SceneGraph_GetFarDistance {
class TESObjectCELL
{
public:
    float GetDataClipDist();
};

class BGSTerrainManager
{
public:
    char cPad[0x10];
    BGSTerrainNode* pLoaded;
};

class TESWorldSpace
{
public:
    BGSTerrainManager* GetTerrainManager(bool abCreate);
};


class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
    char cPad[0x58];
    TESObjectCELL* pInteriorCell;
    char cPad60[0x38];
    Sky* pSky;
};

extern TES* tes_2;
// BSSceneGraph's fNoLODFarDistance INI settings (value members): Max, Min, Pct.
extern float BSSceneGraph_fNoLODFarDistanceMax_uValue_str;
extern float BSSceneGraph_fNoLODFarDistanceMin_uValue_str;
extern float BSSceneGraph_fNoLODFarDistancePct_uValue_str;

class BSSceneGraph
{
public:
    virtual float GetFarDistance();
    char cPad[0x150];
    bool bMenuMode;
    char cPad159[7];
};

class SceneGraph : public BSSceneGraph
{
public:
    virtual float GetFarDistance();
    float fCustomNearDistance;
    float fCustomFarDistance;
    bool bCustomNearDistanceActive;
    bool bCustomFarDistanceActive;
};

// src: PC_PDB_2019 0x140d55e60
float SceneGraph::GetFarDistance()
{
    float fFar; // Q14: one return (if/else chain) keeps the original register choice
    if (bCustomFarDistanceActive)
        fFar = fCustomFarDistance;
    else if (bMenuMode)
        fFar = 20480.0f;
    else
    {
        bool bNoScale;
        if (tes_2 && tes_2->GetWorldSpace() && !tes_2->GetWorldSpace()->GetTerrainManager(false)->pLoaded)
        {
            fFar = BSSceneGraph_fNoLODFarDistanceMax_uValue_str;
            bNoScale = false;
        }
        else
        {
            fFar = 353840.0f;
            bNoScale = true;
        }
        if (tes_2 && tes_2->pInteriorCell && tes_2->pSky->eMode == 1)
        {
            const float fClip = tes_2->pInteriorCell->GetDataClipDist();
            if (fClip > 0.0f && !(fClip >= fFar)) // Q14: negated test keeps the original compare order
                fFar = fClip;
        }
        if (!bNoScale)
            fFar = (fFar - BSSceneGraph_fNoLODFarDistanceMin_uValue_str) * BSSceneGraph_fNoLODFarDistancePct_uValue_str + BSSceneGraph_fNoLODFarDistanceMin_uValue_str;
    }
    return fFar;
}
}   // namespace ns_SceneGraph_GetFarDistance

// @f4 0x140d55f70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SceneGraph_lambda_5c167222_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SceneGraph_lambda_5c167222_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SceneGraph_lambda_5c167222_operator_call

// @f4 0x140d55ff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SceneGraph_lambda_37f96fc0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool SceneGraph_lambda_37f96fc0_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SceneGraph_lambda_37f96fc0_operator_call

// @f4 0x140d56080  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SceneGraph_lambda_384c81f9_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SceneGraph_lambda_384c81f9_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_SceneGraph_lambda_384c81f9_operator_call

// @f4 0x140d560d0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SceneGraph_lambda_384c81f9_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140d56150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SceneGraph_lambda_e0ef25c5_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SceneGraph_lambda_e0ef25c5_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SceneGraph_lambda_e0ef25c5_operator_call

// @f4 0x140d56170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SceneGraph_lambda_e0ef25c5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool SceneGraph_lambda_e0ef25c5_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_SceneGraph_lambda_e0ef25c5_helper_func_cdecl

// @f4 0x140d561e0
namespace ns_SceneGraph_scalar_deleting_dtor {
struct SceneGraph;

struct SceneGraph
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char SceneGraph_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSSceneGraph_dtor(SceneGraph*, int);

void* SceneGraph_scalar_deleting_dtor(SceneGraph* apArg1, int apArg2)
{
    apArg1->m0 = SceneGraph_vftable;
    BSSceneGraph_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_SceneGraph_scalar_deleting_dtor

// @f4 0x140d56240  game/misc/SceneGraph.h:44
extern const NiRTTI SceneGraph_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* SceneGraph::GetRTTI() const
{
    return &SceneGraph_ms_RTTI;
}

// @f4 0x142aa38d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SceneGraph {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SceneGraph();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SceneGraph() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SceneGraph);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SceneGraph

// @f4 0x142aa3900  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SceneGraph()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa3910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SceneGraph {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SceneGraph();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SceneGraph()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SceneGraph);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SceneGraph

// @f4 0x142aa3920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SceneGraph {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SceneGraph();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SceneGraph()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SceneGraph);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SceneGraph

// @f4 0x142aa3930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SceneGraph {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SceneGraph();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SceneGraph()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SceneGraph);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SceneGraph

// @f4 0x142aa3940  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SceneGraph();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SceneGraph()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SceneGraph);
}

// @f4 0x142aa3950  game/misc/SceneGraph.cpp:31
namespace ns_init_SceneGraph_ms_RTTI {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t SceneGraph_ms_RTTI;
extern uint8_t BSSceneGraph_ms_RTTI;
}

// src: string SceneGraph; registers this Gamebryo type.
void RegisterType_SceneGraph()
{
    NiRTTI_ctor(&SceneGraph_ms_RTTI, "SceneGraph", &BSSceneGraph_ms_RTTI);
}
}   // namespace ns_init_SceneGraph_ms_RTTI

// @f4 0x142aa3970  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SceneGraph {
extern unsigned char EmptyIdentifierSC_SceneGraph[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SceneGraph()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SceneGraph, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SceneGraph

// @f4 0x142bdc460
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SceneGraph {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SceneGraph()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SceneGraph

// @f4 0x142bdc4c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SceneGraph()
{
}

// @f4 0x142bdc4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SceneGraph {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SceneGraph()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_SceneGraph

// @f4 0x142bdc4e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SceneGraph {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SceneGraph()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SceneGraph

// @f4 0x142bdc4f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SceneGraph {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SceneGraph()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_SceneGraph
