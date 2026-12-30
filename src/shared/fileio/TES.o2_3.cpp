// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "Setting.h"
#include "BSTEventSink.h"
#include <windows.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/ArrayCount.h"
#include "shared/OwnedRef.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/RefPtr.h"

// @f4 0x1400f70a0  shared/fileio/TES.cpp:3263
namespace ns_TES_PurgeBufferedCells {
class TES;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTSingletonImplicit_MemoryLevelManager_QInstance(void*);
void* TES_lambda_089a2d41_operator_call(void*);
void* MemoryLevelManager_FreeReleasedObjects(void*);
void* MemoryLevelManager_BeginMemoryFree(void*, void*, int, unsigned char);
void* MemoryLevelManager_EndMemoryFree(void*, void*);
void MemoryManager_CleanCompactingStore(void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void TES_PurgeBufferedCells(TES* apThis)
{
    {
        void* clearAndUnload;
        char tmp2;
        clearAndUnload = apThis;
        void* result = BSTSingletonImplicit_MemoryLevelManager_QInstance(apThis);
        MemoryLevelManager_BeginMemoryFree(result, &tmp2, 0, 1);
        TES_lambda_089a2d41_operator_call(&clearAndUnload);
        MemoryLevelManager_FreeReleasedObjects(result);
        MemoryLevelManager_EndMemoryFree(result, &tmp2);
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_CleanCompactingStore(MemoryManager_Instance_cbuffer, 0);
}
}   // namespace ns_TES_PurgeBufferedCells

// @f4 0x1400f7180  shared/fileio/TES.cpp:3565
extern "C" {
extern uint32_t iExteriorBufferSize_uValue_str;
void TES_RemoveCellFromExteriorBuffer(void* owner, void* entry, bool remove);
}

// src: reasoned name
void RemoveEntriesMatchingSource(void* owner, const void* source)
{
    uint32_t count = iExteriorBufferSize_uValue_str;
    for (uint32_t index = 0; index < count; ++index) {
        void** entries = *reinterpret_cast<void***>(
            static_cast<uint8_t*>(owner) + 0x68);
        uint8_t* entry = static_cast<uint8_t*>(entries[index]);
        if (entry) {
            const void* entrySource = (entry[0x40] & 1)
                ? 0
                : *reinterpret_cast<void* const*>(entry + 0xc8);
            if (entrySource == source) {
                TES_RemoveCellFromExteriorBuffer(owner, entry, true);
                count = iExteriorBufferSize_uValue_str;
                --index;
            }
        }
    }
}

// @f4 0x1400f7200  shared/fileio/TES.cpp:1612
namespace ns_TES_IsCoordInLoadedArea {
class TESObjectCELL;

extern unsigned int uGridsToLoad_uValue_str;   // uGridsToLoad: the loaded area is this many cells across

// Rounds toward negative infinity.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (!(afValue - fResult >= 0.0f))
        fResult -= 1.0f;
    return fResult;
}

// src: PC_PDB_2019 (TES, reduced)
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TES
{
public:
    bool IsCoordInLoadedArea(const NiPoint3& aCoord);

    void* pSinks[2];                // 00 BSTEventSink<StreamOpenedEvent>, BSTEventSink<PositionPlayerEvent>
    void* pGridDistantA;            // 10
    GridCellArray* pGridCellA;               // 18
    NiNode* pObjRoot;                 // 20
    NiNode* pLODLandRoot;             // 28
    NiNode* pObjLODWaterRoot;         // 30
    NiDirectionalLight* pObjLight;                // 38
    NiFogProperty* pObjFog;                  // 40
    int iCurrentGridX;              // 48
    int iCurrentGridY;              // 4c
    int iCurrentQueuedX;            // 50
    int iCurrentQueuedY;            // 54
    TESObjectCELL* pInteriorCell;   // 58
};

// src: PC_PDB_2019 0x1400f7200 (Shared/FileIO/TES.cpp): an interior counts as loaded everywhere; outside, the coordinate's
// cell (4096 units a side) must lie in the uGridsToLoad square around the current grid centre.
bool TES::IsCoordInLoadedArea(const NiPoint3& aCoord)
{
    if (pInteriorCell)
        return true;

    int iCellX = (int)FloorFloat(aCoord.x) >> 12;
    int iCellY = (int)FloorFloat(aCoord.y) >> 12;
    int iMinX = iCurrentGridX - (int)(uGridsToLoad_uValue_str >> 1);
    int iMinY = iCurrentGridY - (int)(uGridsToLoad_uValue_str >> 1);
    if (iCellX >= iMinX && iCellX < (int)(uGridsToLoad_uValue_str + iMinX) && iCellY >= iMinY && iCellY < (int)(uGridsToLoad_uValue_str + iMinY))
        return true;
    return false;
}
}   // namespace ns_TES_IsCoordInLoadedArea

// @f4 0x1400f72b0  shared/fileio/TES.cpp:1636
namespace ns_TES_IsCellInLoadedArea {
// src: PC_PDB_2019 0x1400f72b0

extern SettingT<INIPrefSettingCollection> uGridsToLoad;

struct TESObjectCELL
{
	uint8_t pad00[0x40];
	uint8_t flags;				// 0x40
	uint8_t pad41[0xC8 - 0x41];
	uintptr_t unkC8;			// 0xC8
	void GetDataXandY(int& outX, int& outY) const;
};

struct TES
{
	uint8_t pad00[0x48];
	int iCenterX;				// 0x48
	int iCenterY;				// 0x4C
	int iCenterX2;				// 0x50
	int iCenterY2;				// 0x54
	TESObjectCELL* pInteriorCell;	// 0x58
	uint8_t pad60[0xD8 - 0x60];
	uintptr_t unkD8;			// 0xD8
	bool IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued);
};

bool TES::IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued)
{
	if (!apCell)
		return false;
	if (this->pInteriorCell)
		return apCell == this->pInteriorCell ? true : false;
	TESObjectCELL* cellLand;
	if (apCell->flags & 1)
		cellLand = 0;
	else
		cellLand = (TESObjectCELL*)apCell->unkC8;
	if (this->unkD8 != (uintptr_t)cellLand)
		return false;
	int icellx;
	int icelly;
	apCell->GetDataXandY(icellx, icelly);
	int minx;
	int miny;
	minx = this->iCenterX - (int)(uGridsToLoad.uValue.u >> 1);
	miny = this->iCenterY - (int)(uGridsToLoad.uValue.u >> 1);
	if (icellx >= minx && icellx < minx + (int)uGridsToLoad.uValue.u && icelly >= miny && icelly < miny + (int)uGridsToLoad.uValue.u)
		return true;
	if (abIncludeQueued)
	{
		int minx2 = this->iCenterX2 - (int)(uGridsToLoad.uValue.u >> 1);
		int miny2 = this->iCenterY2 - (int)(uGridsToLoad.uValue.u >> 1);
		if (icellx >= minx2 && icellx < minx2 + (int)uGridsToLoad.uValue.u && icelly >= miny2 && icelly < miny2 + (int)uGridsToLoad.uValue.u)
			return true;
	}
	return false;
}
}   // namespace ns_TES_IsCellInLoadedArea

// @f4 0x1400f73a0  shared/fileio/TES.cpp:1681
struct Item
{
    uint8_t pad00[0x44];
    uint8_t type;               // 0x44
};

struct Checker
{
    bool TES_IsCellLoaded(Item* item, bool flag);
};
bool Checker::TES_IsCellLoaded(Item* item, bool flag)
{
    bool result = false;
    if (item)
    {
        int type = item->type;
        switch (type)
        {
        case 3:
        case 4:
        case 5:
            result = !flag;
            break;
        case 6:
        case 7:
        case 8:
            result = true;
            break;
        }
    }
    return result;
}

// @f4 0x1400f73d0  shared/fileio/TES.cpp:4134
namespace ns_TES_MoveInteriorCellToBufferPosition {
class TESObjectCELL;
extern uint32_t iInteriorBufferSize_uValue_str;

struct TES
{
    uint8_t unk00[0x60];
    void** pInteriorBuffer;
    void MoveInteriorCellToBufferPosition(TESObjectCELL* value, uint32_t index);
};

void TES::MoveInteriorCellToBufferPosition(TESObjectCELL* apCell, uint32_t auiIndex)
{
    uint32_t count = iInteriorBufferSize_uValue_str;
    if (auiIndex >= count)
        return;

    if (pInteriorBuffer[auiIndex] == apCell)
        return;

    for (uint32_t i = 0; i < count; ++i) {
        if (pInteriorBuffer[i] == apCell) {
            if (i != auiIndex) {
                pInteriorBuffer[i] = pInteriorBuffer[auiIndex];
                pInteriorBuffer[auiIndex] = apCell;
            }
            break;
        }
    }
}
}   // namespace ns_TES_MoveInteriorCellToBufferPosition

// @f4 0x1400f7450  shared/fileio/TES.cpp:1365
namespace ns_TES_GetLoadedAreaRect {
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

namespace BSResource {
namespace Archive2 {
struct StreamOpenedEvent;
}
}
struct PositionPlayerEvent;
class GridDistantArray;
class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;

class TES
    : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>
    , public BSTEventSink<PositionPlayerEvent>
{
public:
    void GetLoadedAreaRect(tagRECT& aOutRect, float afOffsetInside);

    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
};

// src: PC_PDB_2019 0x1400f7450
void TES::GetLoadedAreaRect(tagRECT& aOutRect, float afOffsetInside)
{
    int iHalfGrid = uGridsToLoad.uValue.u >> 1;
    int iMinX = iCurrentGridX - iHalfGrid;
    int iMinY = iCurrentGridY - iHalfGrid;
    int iMaxX = iCurrentGridX + iHalfGrid;
    int iMaxY = iCurrentGridY + iHalfGrid;
    int iOffset = (int)afOffsetInside;

    aOutRect.left = (iMinX << 12) + iOffset;
    aOutRect.bottom = (iMinY << 12) + iOffset;
    aOutRect.right = ((iMaxX + 1) << 12) - iOffset;
    aOutRect.top = ((iMaxY + 1) << 12) - iOffset;
}
}   // namespace ns_TES_GetLoadedAreaRect

// @f4 0x1400f74c0  shared/fileio/TES.cpp:1390
namespace ns_TES_LineIntersectsLoadedCells {
struct tagRECT { int a; int b; int c; int d; };
struct Flag { char pad[0x58]; void* active; };
    struct TES { char pad0[0x48]; int cellX; int cellY; char pad1[0x88]; void* extra;
    void* LineIntersectsLoadedCells(void* a, void* b, NiPoint3& pos, float margin);
};

extern Flag* tes_2;
extern int uGridsToLoad_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool TES_LineVsRect(tagRECT* r, void* a, void* b, NiPoint3* pos);
void* TESDataHandler_GetCellFromWorldCoord(void* world, float x, float y, void* extra, uint8_t flag);

void* TES::LineIntersectsLoadedCells(void* aStartPt, void* aEndPt, NiPoint3& aOutputIntersectPt, float afOffsetInside)
{
    if (tes_2->active)
        return 0;
    int m = (int)afOffsetInside;
    int half = (unsigned)uGridsToLoad_uValue_str >> 1;
    tagRECT loadedRect;
    loadedRect.a = ((cellX - half) << 12) + m;
    loadedRect.d = ((cellY - half) << 12) + m;
    loadedRect.c = ((half + 1 + cellX) << 12) - m;
    loadedRect.b = ((half + 1 + cellY) << 12) - m;
    void* result = 0;
    if (TES_LineVsRect(&loadedRect, aStartPt, aEndPt, &aOutputIntersectPt))
        result = TESDataHandler_GetCellFromWorldCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, aOutputIntersectPt.x, aOutputIntersectPt.y, extra, 0);
    return result;
}
}   // namespace ns_TES_LineIntersectsLoadedCells

// @f4 0x1400f7a80  shared/fileio/TES.cpp:7738
namespace ns_TES_GetWorldSpace {
class TESWorldSpace;
struct TES {
    uint8_t pad0[0xd8];
    TESWorldSpace* pWorldSpace;
    TESWorldSpace* GetWorldSpace();
};

TESWorldSpace* TES::GetWorldSpace()
{
    return pWorldSpace;
}
}   // namespace ns_TES_GetWorldSpace

// @f4 0x1400f7a90  shared/fileio/TES.cpp:7753
namespace ns_TES_SetWorldSpace {
struct TESWorldSpace;
struct TESObjectCELL;
struct NiNode;
struct GridCellArray;
struct Sky;
struct BSPortalGraph;
struct BGSEncounterZone;

struct GridCellArray
{
    virtual void vf0();
    virtual void DetachAll();
};

extern unsigned char bPreemptivelyUnloadCells_uValue_str;
extern unsigned int iInteriorBufferSize_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;

void BSFixedString_ctor(void*);
void BSFixedString_dtor(void* object);
void BSFixedString_operator_assign(void*, void*);
void TESWorldSpace_CreatePortalGraph(void*);
void TESWorldSpace_ReleaseLowResMaxHeightData(void*);
void TESWorldSpace_LoadLowResMaxHeightData(void*);
void TES_DetachGridCells(void*);
unsigned int TES_FreeExteriorBuffer(void*, uint8_t, TESWorldSpace*);
char TESObjectCELL_IsRefListLocked(void*);
void TESDataHandler_UnloadCell_TESObjectCELL(void*, void*);
void BSTextureDB_PurgeUnusedTextures(bool);
TESObjectCELL* TESWorldSpace_GetSkyCell(void*);
void TESObjectCELL_Detach(void*, bool, int);
bool TESObjectCELL_LoadAllTempData(void*);
void TESObjectCELL_ChangeWorldSpace(void*, TESWorldSpace*);
void TESObjectCELL_AttachToWorld(void*, NiNode*);
BSPortalGraph* TESWorldSpace_GetPortalGraph(void*);
void TESObjectCELL_SetPortalGraph(void*, BSPortalGraph*);
void TESObjectCELL_AttachToPortalGraph(void*);
void BGSGrassManager_Clear(void*);
void* TESWorldSpace_GetEncounterZone(void*);
void BGSEncounterZone_DetermineLevel(void*);
void GridCellArray_EnableQueuedCellAttachDetach(void*, bool);
void TESObjectLAND_ClearLandShaderBuffers();
void Sky_SetWetnessEnvMap(void*, const BSFixedString&);

class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class ImageSpaceModifierInstance;
struct TES
{
    void* __restrict base0;
    void* base8;
    void* pGridDistantA;
    GridCellArray* __restrict pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** __restrict pInteriorBuffer;
    TESObjectCELL** __restrict pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* __restrict pfnTACCallbackFunc;
    void* __restrict pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    ImageSpaceModifierInstance* listActiveImageSpaceModifiers0;
    void* listActiveImageSpaceModifiers1;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    uint8_t bShowLANDborders;
    char bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    char bRunningCellTests2;
    bool bRunningGraphicsTests;
    uint8_t bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;

    void SetWorldSpace(TESWorldSpace* apWorldSpace, bool abInitPositionVars);
};

void TES::SetWorldSpace(TESWorldSpace* apWorldSpace, bool abInitPositionVars)
{
    BSFixedString WetnessEnvMapName;
    BSFixedString_ctor(&WetnessEnvMapName);
    if (apWorldSpace != 0 && this->pWorldSpace != apWorldSpace)
    {
        TESWorldSpace_CreatePortalGraph(apWorldSpace);
        if (this->pWorldSpace)
        {
            TESWorldSpace_ReleaseLowResMaxHeightData(this->pWorldSpace);
        }
        TESWorldSpace_LoadLowResMaxHeightData(apWorldSpace);
        int result = 0;
        if (bPreemptivelyUnloadCells_uValue_str != 0)
        {
            if (this->pInteriorCell != 0)
            {
                TES_DetachGridCells(this);
            }
            unsigned int freed = TES_FreeExteriorBuffer(this, true, this->pWorldSpace);
            if (this->pInteriorCell == 0)
            {
                int loaded = 0;
                unsigned int index = 0;
                if (index < iInteriorBufferSize_uValue_str)
                {
                    do
                    {
                        TESObjectCELL* cell = *(this->pInteriorBuffer + index);
                        if (0 != cell)
                        {
                            if (this->pInteriorCell == 0 || cell != this->pInteriorCell)
                            {
                                if (!TESObjectCELL_IsRefListLocked(cell))
                                {
                                    TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, this->pInteriorBuffer[index]);
                                    this->pInteriorBuffer[index] = 0;
                                    loaded = loaded + 1;
                                }
                            }
                        }
                        index = index + 1;
                    } while (index < iInteriorBufferSize_uValue_str);
                }
                freed = loaded + freed;
            }
            if (freed != 0 && this->bAllowUnusedPurge)
            {
                BSTextureDB_PurgeUnusedTextures(false);
            }
        }
        TESObjectCELL* oldSkyCell = 0;
        if (this->pWorldSpace != 0)
        {
            oldSkyCell = TESWorldSpace_GetSkyCell((this->pWorldSpace));
        }
        TESObjectCELL* newSkyCell = TESWorldSpace_GetSkyCell(apWorldSpace);
        if (oldSkyCell != newSkyCell)
        {
            if (0 != oldSkyCell)
            {
                TESObjectCELL_Detach(oldSkyCell, true, 0);
                TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, oldSkyCell);
            }
            if (0 != newSkyCell)
            {
                TESObjectCELL_LoadAllTempData(newSkyCell);
                TESObjectCELL_ChangeWorldSpace(newSkyCell, apWorldSpace);
                auto t3 = this->pObjRoot;
                TESObjectCELL_AttachToWorld(newSkyCell, t3);
            }
        }
        else if (newSkyCell != 0)
        {
            TESObjectCELL_ChangeWorldSpace(newSkyCell, apWorldSpace);
            TESObjectCELL_SetPortalGraph(newSkyCell, (TESWorldSpace_GetPortalGraph(apWorldSpace)));
            TESObjectCELL_AttachToPortalGraph(newSkyCell);
        }
        BGSGrassManager_Clear(BSTSingletonSDMBase_pinstanceS_BGSGrassManager);
        this->pWorldSpace = apWorldSpace;
        BGSEncounterZone* zone;
        zone = (BGSEncounterZone*)TESWorldSpace_GetEncounterZone(apWorldSpace);
        if (0 != zone)
        {
            BGSEncounterZone_DetermineLevel(zone);
        }
        if (BSTSingletonSDMBase_pinstanceS_TESDataHandler != 0)
        {
            GridCellArray* grid = this->pGridCellA;
            GridCellArray_EnableQueuedCellAttachDetach(grid, false);
            this->pGridCellA->DetachAll();
            TESObjectLAND_ClearLandShaderBuffers();
            GridCellArray_EnableQueuedCellAttachDetach(grid, true);
        }
        if (abInitPositionVars != 0)
        {
            this->iCurrentGridX = 0x7fffffff;
            this->iCurrentGridY = 0x7fffffff;
            this->iCurrentQueuedX = 0x7fffffff;
            this->iCurrentQueuedY = 0x7fffffff;
            this->iSaveGridX = 0x7fffffff;
            this->iSaveGridY = 0x7fffffff;
        }
        BSFixedString_operator_assign(&WetnessEnvMapName, (uint8_t*)apWorldSpace + 0x250u);
    }
    if (0 != this->pSky)
    {
        auto t2 = this->pSky;
        Sky_SetWetnessEnvMap(t2, (const BSFixedString&)WetnessEnvMapName);
    }
    BSFixedString_dtor(&WetnessEnvMapName);
}
}   // namespace ns_TES_SetWorldSpace

// @f4 0x1401060e0  bsmain/BSQueuedResourceCollection.h:310
namespace ns_BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_dtor {
extern "C" void QueuedFile_QueueMe(void* ptr);
extern "C" void* BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_vftable;

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct TESQueuedHandles {
    void** vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    volatile long refCount;
};

struct Object {
    void** vtable;
    TESQueuedHandles* ptr;
};

extern "C" void BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_dtor(Object* self)
{
    self->vtable = &BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_vftable;
    TESQueuedHandles* p = self->ptr;
    if (p != nullptr) {
        QueuedFile_QueueMe(p);
    }
    TESQueuedHandles* q = self->ptr;
    if (q != nullptr) {
        if (_InterlockedDecrement(&q->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(q->vtable[0]);
            dtor(q, 1);
        }
    }
}
}   // namespace ns_BSAutoQueuedResourceCollection_TESModelDB_TESQueuedHandles_dtor

// @f4 0x140106130
namespace ns_BSScrapArray_TESObjectCELL_dtor {
struct TESObjectCELL;  // TESObjectCELL
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectCELL*, BSScrapArrayAllocator>
struct TESObjectCELLPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESObjectCELL_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectCELLPtrArrayScrap::BSScrapArray_TESObjectCELL_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESObjectCELL_dtor

// @f4 0x140106170  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* memoryManager, int32_t* state);

// A reference-counted object whose second virtual slot releases it.  src: reasoned name
struct ImageSpaceModifierInstance {
    virtual void slot0();
    virtual void DeleteThis();   // +0x08
    int32_t m_uiRefCount;            // +0x08
};

// A node of the intrusive list.  src: reasoned name
struct Node {
    char pad00[8];
    Node* next;      // +0x08
};

// The owner destroyed here.  src: reasoned name
struct Owner {
    ImageSpaceModifierInstance* object;   // +0x00
    Node* head;           // +0x08
};

// Frees one node block through the memory manager.  src: reasoned name
static __forceinline void FreeNode(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(block, false);
}

// Destroys the node list and releases the reference-counted object.  src: reasoned name
void BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor(Owner* self)
{
    while (self->head != NULL) {
        Node* next = self->head->next;
        self->head->next = NULL;

        Node* node = self->head;
        if (node != NULL) {
            BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor((Owner*)node);
            FreeNode(node);
        }

        self->head = next;
    }

    if (self->object != NULL) {
        ImageSpaceModifierInstance* object = self->object;
        self->object = NULL;
        long count = _InterlockedDecrement((long*)&object->m_uiRefCount);
        if (count == 0)
            object->DeleteThis();
    }

    ImageSpaceModifierInstance* remaining = self->object;
    if (remaining != NULL && _InterlockedDecrement((long*)&remaining->m_uiRefCount) == 0)
        remaining->DeleteThis();
}
}   // namespace ns_BSSimpleList_NiPointer_ImageSpaceModifierInstance_dtor

// @f4 0x140106230  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCellAttachDetachEventPtrArray::BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140106270  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_LoadingStatusChanged();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::BSTArray_dtor_LoadingStatusChanged()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_LoadingStatusChanged

// @f4 0x1401062b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_dtor {
struct BGSDefaultObject;  // BGSDefaultObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSDefaultObjectPtrArray::BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_dtor

// @f4 0x1401062f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESObjectCELL_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESObjectCELL_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_dtor

// @f4 0x140106320  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_dtor {
struct TESObjectCELL;  // TESObjectCELL
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectCELLPtrArray::BSTArray_TESObjectCELL_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_dtor

// @f4 0x140106360  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_dtor {
struct TESObjectREFR;  // TESObjectREFR
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectREFRPtrArray::BSTArray_TESObjectREFR_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_dtor

// @f4 0x1401063a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_dtor {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESActorBaseUshortArray::BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_dtor

// @f4 0x1401063e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_dtor {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        const long remaining = _InterlockedDecrement(&m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    NiRefObject& Handle()
    {
        return *reinterpret_cast<NiRefObject*>(reinterpret_cast<uint8_t*>(this) + 0x20);
    }
};

struct ReferenceArray
{
    void* allocator;
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

void BSTArrayBase_dtor(uint32_t* count);
void BSScrapArrayAllocator_Deallocate(ReferenceArray* array);

void BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_dtor(ReferenceArray* array)
{
    ObjectReference** entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            for (size_t remaining = count; remaining; --remaining, ++entry)
            {
                ObjectReference* reference = *entry;
                if (reference)
                    reference->Handle().Release();
            }
        }
        BSScrapArrayAllocator_Deallocate(array);
        array->count = 0;
    }

    BSTArrayBase_dtor(&array->count);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_dtor

// @f4 0x140106520
namespace ns_BSTEventSource_CellAttachDetachEvent_dtor {
struct CellAttachDetachEventSink;  // BSTEventSink<CellAttachDetachEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct CellAttachDetachEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<CellAttachDetachEvent>
struct CellAttachDetachEventSource {
    BSSpinLock lock;
    CellAttachDetachEventSinkPtrArray sinks;
    CellAttachDetachEventSinkPtrArray pendingRegisters;
    CellAttachDetachEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_CellAttachDetachEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void CellAttachDetachEventSource::BSTEventSource_CellAttachDetachEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_CellAttachDetachEvent_dtor

// @f4 0x1401065c0
namespace ns_BSTEventSource_LoadingStatusChanged_Event_dtor {
struct LoadingStatusChanged_EventSink;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct LoadingStatusChanged_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<LoadingStatusChanged::Event>
struct LoadingStatusChanged_EventSource {
    BSSpinLock lock;
    LoadingStatusChanged_EventSinkPtrArray sinks;
    LoadingStatusChanged_EventSinkPtrArray pendingRegisters;
    LoadingStatusChanged_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_LoadingStatusChanged_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void LoadingStatusChanged_EventSource::BSTEventSource_LoadingStatusChanged_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_LoadingStatusChanged_Event_dtor

// @f4 0x1401066e0  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_ImageSpaceModifierInstance_dtor {
// A reference-counted object that deletes itself through its second virtual function.
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

// A counted reference; dropping the last one deletes the object.
struct RefPointer {
    ~RefPointer();

    NiRefObject* object;
};

RefPointer::~RefPointer()
{
    NiRefObject* released = object;
    if (released && _InterlockedDecrement(&released->m_uiRefCount) == 0)
        released->DeleteThis();
}
}   // namespace ns_NiPointer_ImageSpaceModifierInstance_dtor

// @f4 0x140106700  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_LoadedAreaBound_dtor {
struct LoadedAreaBound { virtual void slot0();virtual void DeleteThis();long count; }; struct Handle { LoadedAreaBound* object;void NiPointer_LoadedAreaBound_dtor(); };void Handle::NiPointer_LoadedAreaBound_dtor(){ LoadedAreaBound* current=object; if(current && _InterlockedDecrement(&current->count)==0) current->DeleteThis(); }
}   // namespace ns_NiPointer_LoadedAreaBound_dtor

// @f4 0x140106720  gamebryo/corelibs/nimain/nismartpointer.h:119
// Release a reference and delete the object when its count reaches zero.
struct RefObject271 {
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Pointer271 {
    RefObject271* ptr;
    void NiPointer_NiDirectionalLight_dtor();
};

void Pointer271::NiPointer_NiDirectionalLight_dtor()
{
    RefObject271* object = ptr;
    if (object && !InterlockedDecrement(&object->refCount))
        object->DeleteThis();
}

// @f4 0x140106740  gamebryo/corelibs/nimain/nismartpointer.h:119
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_NiTexture_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}

// @f4 0x140106760  bsmain/Setting.h:1033
namespace ns_SettingT_INIPrefSettingCollection_dtor {
struct Object;
class Type;

struct Object
{
	void** pVtable;
};

class Type
{

public:
	virtual void V0();
	virtual void Add();
	virtual void Remove(Object*);
};

extern Type* SettingT_INIPrefSettingCollection_pCollection;
extern void* SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(Object*);

void SettingT_INIPrefSettingCollection_dtor(Object* apThis)
{
	apThis->pVtable = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(apThis);
	Setting_dtor(apThis);
}
}   // namespace ns_SettingT_INIPrefSettingCollection_dtor

// @f4 0x1401067e0
namespace ns_GatherQueuedRefFunctor_dtor {
struct GatherQueuedRefFunctor : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(GatherQueuedRefFunctor* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void GatherQueuedRefFunctor_dtor(GatherQueuedRefFunctor* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_GatherQueuedRefFunctor_dtor

// @f4 0x140106830  shared/fileio/TES.h:1126
namespace ns_TES_ParticleObjectCache_dtor {


// src: PC_PDB_2019 0x141b0f2e0, 0x141b0f450
class MemoryManager {
public:
    static MemoryManager* GetSingleton();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// src: reasoned name for access to the lazily initialized memory manager
inline MemoryManager* MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}


// src: PC_PDB_2019 0x140106830
class TES {
public:
    class ParticleObjectCache {
    public:
        ~ParticleObjectCache() throw();

    private:
        NiPointer<NiAVObject> spModel;
        NiPointer<NiAVObject>* pspClones;
        ParticleObjectCache* pNext;
    };
};

// src: reasoned name for the count stored before a dynamically allocated clone array
struct __declspec(align(8)) CloneArrayHeader {
    int count;
};

// src: PC_PDB_2019 0x140106830
TES::ParticleObjectCache::~ParticleObjectCache() throw()
{
    spModel = 0;
    if (pspClones) {
        CloneArrayHeader* allocation = reinterpret_cast<CloneArrayHeader*>(pspClones) - 1;
        int remaining = allocation->count;
        NiPointer<NiAVObject>* end = pspClones + remaining;
        while (--remaining >= 0) {
            (--end)->~NiPointer();
        }
        MemoryManager::GetSingleton()->Deallocate(allocation, false);
    }
}
}   // namespace ns_TES_ParticleObjectCache_dtor

// @f4 0x140106940  shared/havok/LoadedAreaBound.h:55
namespace ns_LoadedAreaBound_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* LoadedAreaBound_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_LoadedAreaBound_operator_new

// @f4 0x1401069a0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_TESModelDB {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct IOTask {
    virtual ~IOTask();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    IOTask* object;

    RefPtr* BSTSmartPointer_operator_assign_TESModelDB(IOTask* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_TESModelDB(IOTask* apRhs)
{
    IOTask* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESModelDB

// @f4 0x1401069e0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSFadeNode_operator_assign_TES {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSFadeNode_operator_assign_TES(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSFadeNode_operator_assign_TES

// @f4 0x140106a20  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_ImageSpaceModifierInstance_operator_assign_TES(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140106a60  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_LoadedAreaBound_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_LoadedAreaBound_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_LoadedAreaBound_operator_assign

// @f4 0x140106aa0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiAVObject_operator_assign_TES(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140106ae0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_NiTexture_operator_assign_TES {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NiTexture_operator_assign_TES(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NiTexture_operator_assign_TES

// @f4 0x140106b20  bsmain/Setting.h:1055
namespace ns_SettingT_INIPrefSettingCollection_operator_assign_uint {
void SettingHandlerMap_SettingUpdated(void* object);

struct Object
{
    uint8_t unknown000[8];
    uint32_t value;
};

Object* SettingT_INIPrefSettingCollection_operator_assign_uint(Object* object, uint32_t aiValue)
{
    object->value = aiValue;
    SettingHandlerMap_SettingUpdated(object);
    return object;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_operator_assign_uint

// @f4 0x140106b40  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSMaterialDB {

void BSFixedString_operator_assign(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* BSResource_EntryDBTraits_CArgs_operator_assign_BSMaterialDB(FlaggedHolder* self, const FlaggedHolder* arRhs)
{
    self->flag = arRhs->flag;
    BSFixedString_operator_assign(&self->ref, &arRhs->ref);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BSMaterialDB

// @f4 0x140106b70  bsmain/Setting.h:207
void SettingHandlerMap_SettingUpdated(void*, int);

void* Setting_operator_assign_uint(void* apArg1, int aArg2)
{
    ((int*)((uint8_t*)apArg1 + 8))[0] = aArg2;
    SettingHandlerMap_SettingUpdated(apArg1, aArg2);
    return apArg1;
}

// @f4 0x140106db0  bsmain/BSQueuedResourceCollection.h:291
namespace ns_BSAutoQueuedResourceCollection_operator_arrow_TESModelDB {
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

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
IOTask* TESModelDB_TESQueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner106db0
{
	void*                         unk00;     // 00
	NiPointer<IOTask> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<IOTask>& BSAutoQueuedResourceCollection_operator_arrow_TESModelDB();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<IOTask>& LazyObjectOwner106db0::BSAutoQueuedResourceCollection_operator_arrow_TESModelDB()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd0, 0, false);
		IOTask* object = memory ? TESModelDB_TESQueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		IOTask* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_operator_arrow_TESModelDB
