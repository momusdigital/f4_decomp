// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include <cstdint>
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include "NiRefObject.h"
#include <new>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSScrapArray.h"
#include <emmintrin.h>
#include "shared/DispatchView.h"
#include "shared/FixedString.h"
#include "shared/ForEachReferenceFunc.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/ManagedObject.h"
#include "shared/QueryData.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/RefCounted.h"
#include "shared/TreeNode.h"
#include "fields/TES.h"
#include "fields/BSCullingProcess.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/ENUM_LOD_MULT.h"
#include "enums/IO_TASK_PRIORITY.h"

// @f4 0x1400f52e0  shared/fileio/TES.cpp:942
namespace ns_TES_InitVars {
struct TES
{
	char pad00[0x48];
	int iCurrentGridX;
	int iCurrentGridY;
	int iCurrentQueuedX;
	int iCurrentQueuedY;
	char pad58[0x20];
	int iSaveGridX;
	int iSaveGridY;
    void InitVars();
};

void TES::InitVars()
{
	iCurrentGridX = 0x7fffffff;
	iCurrentGridY = 0x7fffffff;
	iCurrentQueuedX = 0x7fffffff;
	iCurrentQueuedY = 0x7fffffff;
	iSaveGridX = 0x7fffffff;
	iSaveGridY = 0x7fffffff;
}
}   // namespace ns_TES_InitVars

// @f4 0x1400f5320  shared/fileio/TES.cpp:7191
namespace ns_TES_GetCurrentCell {
class TESObjectCELL;
struct TES {
    char pad00[0x48];
    int32_t iCurrentGridX;         // 48
    int32_t iCurrentGridY;         // 4c
    char pad50[8];
    TESObjectCELL* pInteriorCell;      // 58
    void* TES_GetCurrentCell();
};

void* TES_GetGridCellCell(TES* self, int32_t x, int32_t y);

void* TES::TES_GetCurrentCell()
{
    void* c = pInteriorCell;
    if (c)
        return c;
    if (iCurrentGridX != 0x7fffffff && iCurrentGridY != 0x7fffffff)
        return TES_GetGridCellCell(this, iCurrentGridX, iCurrentGridY);
    return 0;
}
}   // namespace ns_TES_GetCurrentCell

// @f4 0x1400f5350  shared/fileio/TES.cpp:906
namespace ns_TES_GetSkyCell {
struct Part;
#ifdef __clang__
void* TESWorldSpace_GetSkyCell(Part* part)
    __asm__("?TESWorldSpace_GetSkyCell@ns_TES_GetSkyCell@@YAHPEAUPart@1@@Z");
#else
int TESWorldSpace_GetSkyCell(Part* part);
#endif

// An object with an optional part at +0xd8.  src: reasoned name
struct TES {
    char unknown000[0xd8];
    Part* pWorldSpace;

#ifdef __clang__
    void* TES_GetSkyCell()
        __asm__("?TES_GetSkyCell@TES@ns_TES_GetSkyCell@@QEAAHXZ");
#else
    int TES_GetSkyCell();
#endif
};

// Hands the part on when there is one.
#ifdef __clang__
void* TES::TES_GetSkyCell()
{
    return pWorldSpace ? TESWorldSpace_GetSkyCell(pWorldSpace) : nullptr;
}
#else
int TES::TES_GetSkyCell()
{
    if (pWorldSpace)
        return TESWorldSpace_GetSkyCell(pWorldSpace);
    return 0;
}
#endif
}   // namespace ns_TES_GetSkyCell

// @f4 0x1400f53f0  shared/fileio/TES.cpp:928
namespace ns_TES_FreeWater {
// Releases the two global managers (BSTSingletonSDMBase_pinstanceS_TESWaterSystem via TESWaterSystem_dtor, BSTSingletonSDMBase_pinstanceS_BGSAutoWater via BGSAutoWater_dtor) inside the
// thread's memory context 0x22, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

struct FirstManager;
struct SecondManager;
extern FirstManager* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern SecondManager* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
void TESWaterSystem_dtor(FirstManager* manager) throw();
void BGSAutoWater_dtor(SecondManager* manager) throw();

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

void ReleaseManagers()
{
    MemoryContextScope scope(0x22);
    if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem) {
        TESWaterSystem_dtor(BSTSingletonSDMBase_pinstanceS_TESWaterSystem);
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_BGSAutoWater) {
        BGSAutoWater_dtor(BSTSingletonSDMBase_pinstanceS_BGSAutoWater);
        BSTSingletonSDMBase_pinstanceS_BGSAutoWater = 0;
    }
}
}   // namespace ns_TES_FreeWater

// @f4 0x1400f5470  shared/fileio/TES.cpp:1718
namespace ns_TES_LoadAndBufferExterior {
struct CellManager;
struct WorldSpace;
struct CellLandscape;

struct HeightRange
{
    float minimum;
    float maximum;
};

struct Cell
{
    uint16_t& Flags()
    {
        return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x40);
    }

    uint8_t& LoadState()
    {
        return reinterpret_cast<uint8_t*>(this)[0x44];
    }

    void UpdateChanges(uint32_t changes, bool enabled)
    {
        typedef void (*SetChanges)(Cell*, uint32_t, bool);
        SetChanges** table = reinterpret_cast<SetChanges**>(this);
        (*table)[0x208 / sizeof(SetChanges)](this, changes, enabled);
    }
};

Cell* TESWorldSpace_LoadCell(WorldSpace* world, int16_t x, int16_t y);
void TESObjectCELL_AttachModels(Cell* cell, bool load);
CellLandscape* TESObjectCELL_GetLand(Cell* cell);
bool TESObjectLAND_LoadVertices(CellLandscape* landscape, bool load, bool refresh);
HeightRange* TESObjectLAND_GetMinMaxLandHeight(CellLandscape* landscape, HeightRange* range);
float TESObjectCELL_GetExteriorWaterHeight(Cell* cell);
void TES_AddToInteriorBuffer(CellManager* manager, Cell* cell);
void TES_AddToExteriorBuffer(CellManager* manager, Cell* cell);

bool TES_LoadAndBufferExterior(CellManager* manager, int16_t aiCellX, int16_t aiCellY, WorldSpace* world, uint32_t aiFormID)
{
    if (world)
    {
        Cell* cell = TESWorldSpace_LoadCell(world, aiCellX, aiCellY);
        if (!cell)
            return false;
        const uint8_t state = cell->LoadState();
        if (state == 4 || state == 8)
            return false;

        if (aiFormID)
            cell->UpdateChanges(aiFormID, true);

        bool loaded = true;
        TESObjectCELL_AttachModels(cell, loaded);
        if (!TESObjectLAND_LoadVertices(TESObjectCELL_GetLand(cell), loaded, loaded))
            loaded = false;

        HeightRange range;
        TESObjectLAND_GetMinMaxLandHeight(TESObjectCELL_GetLand(cell), &range);
        if (!(range.minimum >= TESObjectCELL_GetExteriorWaterHeight(cell)))
        {
            cell->Flags() |= 2;
        }
        else
        {
            cell->Flags() &= static_cast<uint16_t>(~2);
        }

        if (cell->Flags() & 1)
            TES_AddToInteriorBuffer(manager, cell);
        else
            TES_AddToExteriorBuffer(manager, cell);
        cell->LoadState() = 4;
        return loaded;
    }
    return false;
}
}   // namespace ns_TES_LoadAndBufferExterior

// @f4 0x1400f5580  shared/fileio/TES.cpp:1757
namespace ns_TES_LoadAndBufferInterior {
extern "C" {
bool TESObjectCELL_LoadAllTempData(void* entry);
void TESObjectCELL_AttachModels(void* entry, bool enabled);
void TES_AddToInteriorBuffer(void* owner, void* entry);
void TES_AddToExteriorBuffer(void* owner, void* entry);
}

// src: reasoned name
bool TrySetEntryStateFour(void* owner, uint8_t* apInterior)
{
    if (!apInterior || (static_cast<uint8_t>(apInterior[0x44] - 4) & 0xFB) == 0 ||
        !TESObjectCELL_LoadAllTempData(apInterior))
    {
        return false;
    }

    TESObjectCELL_AttachModels(apInterior, true);
    if (apInterior[0x40] & 1)
    {
        TES_AddToInteriorBuffer(owner, apInterior);
        apInterior[0x44] = 4;
        return true;
    }

    TES_AddToExteriorBuffer(owner, apInterior);
    apInterior[0x44] = 4;
    return true;
}
}   // namespace ns_TES_LoadAndBufferInterior

// @f4 0x1400f5600  shared/fileio/TES.cpp:1864
namespace ns_TES_InitGridCells {
// src: PC_PDB_2019 0x1400f5600

class TESDataHandler;
class TESForm;
class TESWorldSpace;
class TESObjectCELL;
class NiNode;

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;
extern const float real_3f800000;
extern const float real_3f000000;
extern const float CELL_WIDTH_FLOAT;
extern float BSShaderManager_St_fTimerValues_5;
extern unsigned long long BSShaderManager_St_kOldGridArrayCenter_x;
extern unsigned long long BSShaderManager_St_kGridArrayCenter_x;
extern float BSShaderManager_St_kfGriddArrayLerpStart;

TESForm* TESDataHandler_GetFormOfTypeAtIndex(void* handler, unsigned char index, unsigned int type);
void TES_SetWorldSpace(void* self, TESForm* form, bool full);
void TES_ReloadGridCells(void* self, bool full);
TESObjectCELL* TESWorldSpace_GetSkyCell(TESWorldSpace* self);
void TESObjectCELL_AttachToWorld(TESObjectCELL* self, NiNode* node);
void TESObjectCELL_AttachModels(TESObjectCELL* self, bool full);

class TES
{
public:
    void InitGridCells(const NiPoint3& arPos, bool abFullreload);

    unsigned char pad00[0x20];
    NiNode* pObjRoot;                 // 0x20
    unsigned char pad28[0x20];
    volatile int iCurrentGridX;                // 0x48
    volatile int iCurrentGridY;                // 0x4c
    int iCurrentQueuedX;              // 0x50
    int iCurrentQueuedY;              // 0x54
    TESObjectCELL* pInteriorCell;     // 0x58
    unsigned char pad60[0x78];
    TESWorldSpace* pWorldSpace;       // 0xd8
};

void TES::InitGridCells(const NiPoint3& arPos, bool abFullreload)
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        return;
    if (pInteriorCell)
        return;
    if (TESDataHandler_bSaveLoad)
        return;

    if (!pWorldSpace)
    {
        TESForm* form = TESDataHandler_GetFormOfTypeAtIndex(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x4a, 0);
        TES_SetWorldSpace(this, form, true);
    }

    int gridY;
    TESWorldSpace* ws = pWorldSpace;
    if (ws && ((unsigned char*)ws)[0x88] & 0x40)
    {
        iCurrentGridX = *(short*)((char*)ws + 0x8e);
        gridY = *(short*)((char*)ws + 0x90);
    }
    else
    {
        const float one = real_3f800000;
        const float zero = 0.0f;
        float fx = arPos.x;
        float integral = (float)(int)fx;
        float frac = fx - integral;
        if (frac >= zero)
            goto keepX;
        integral -= one;
    keepX:
        iCurrentGridX = (int)integral >> 12;

        float fy = arPos.y;
        float integralY = (float)(int)fy;
        float fracY = fy - integralY;
        if (fracY >= zero)
            goto keepY;
        integralY -= one;
    keepY:
        gridY = (int)integralY >> 12;
    }

    iCurrentGridY = gridY;
    int queuedX = iCurrentGridX;
    int queuedY = iCurrentGridY;
    iCurrentQueuedX = queuedX;
    iCurrentQueuedY = queuedY;

    float coords[2];
    coords[0] = ((float)queuedX + real_3f000000) * CELL_WIDTH_FLOAT;
    coords[1] = ((float)queuedY + real_3f000000) * CELL_WIDTH_FLOAT;
    unsigned long long both = *(unsigned long long*)coords;
    BSShaderManager_St_kGridArrayCenter_x = both;
    BSShaderManager_St_kOldGridArrayCenter_x = both;
    BSShaderManager_St_kfGriddArrayLerpStart = BSShaderManager_St_fTimerValues_5;

    TES_ReloadGridCells(this, abFullreload);

    if (pWorldSpace)
    {
        TESObjectCELL* sky = TESWorldSpace_GetSkyCell(pWorldSpace);
        if (sky)
        {
            if (((unsigned char*)sky)[0x44] != 8)
            {
                TESObjectCELL_AttachToWorld(sky, pObjRoot);
                TESObjectCELL_AttachModels(sky, false);
            }
        }
    }
}
}   // namespace ns_TES_InitGridCells

// @f4 0x1400f57c0  shared/fileio/TES.cpp:2422
namespace ns_TES_UpdateCurrentGridCell {
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class GridCellArray;
class TESObjectCELL
{
  public:
    void GetDataXandY(int&, int&) const;
    bool IsRefListLocked();
};
class LoadedAreaBound
{
  public:
    void Clear();
    void Update(TESObjectCELL*, GridCellArray*);
};
class TESDataHandler
{
  public:
    void UnloadCell(TESObjectCELL*);
};
class TESWorldSpace;
class ExteriorCellLoader
{
  public:
    void QueueCellLoad(TESWorldSpace*, short, short, bool);
    unsigned QueuedCellCount() const;
};
class TESWorldSpace
{
  public:
    char worldData[0x88];
    unsigned char cFlags;
};
class BGSSaveLoadGame
{
  public:
    char saveData[0x360];
    unsigned int iGlobalFlags;
    bool IsLoading() const { return (iGlobalFlags >> 1) & 1; }
};
class PlayerCharacter
{
  public:
    char playerData[0xe00];
    bool bStaminaTutorialShown : 1, bGoToJailQueued : 1, bDoorAutosaveQueued : 1, bSprintToggled : 1,
        bUseHighSpeedLoading : 1;
};
class TES
{
  public:
    void *streamOpenedSink, *positionPlayerSink;
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    char cellData[0xca - 0x68];
    bool bAllowUnusedPurge;
    float fCell_delta_x, fCell_delta_y;
    TESWorldSpace* pWorldSpace;
    char loadedAreaData[0x130 - 0xe0];
    LoadedAreaBound* spLoadedAreaBound;
    TESObjectCELL* GetGridCellCell(int, int);

  protected:
    void HideUnneededLandPasses();

  public:
    void HandleQueuedLoadedAreaShift();
    void UpdateCurrentGridCell(const NiPoint3& arPos, bool abAllowQueue,
                               TESObjectCELL* apNextCurrentGridCell);
    void QueueLoadedAreaShift(const NiPoint3& arPos, bool abAllowQueue);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadGame* pSaveLoadGame;
extern PlayerCharacter* pPlayer_2;
extern ExteriorCellLoader* pExteriorCellLoader;
extern bool TES_bLODFadeInProgress, BSShaderManager_St_bLODFadeInProgress, bOnlyQueueCellsWhenRefsLoaded_uValue_str, bBackgroundCellLoads_uValue_str, bPreemptivelyUnloadCells_uValue_str, TES_bLoadingMenuOpen,
    bQueuedGridShift;
extern unsigned iInteriorBufferSize_uValue_str, uGridsToLoad_uValue_str;
extern NiPoint3 QueuedGridShiftPosition;
extern const float CELL_WIDTH_FLOAT, real_be4ccccd, real_3f800000;
extern int TESObjectCELL_GetQueuedRefCount(TESObjectCELL const* self);

namespace BSTextureDB
{
void PurgeUnusedTextures(bool abFullFlush);
}
inline void TES::QueueLoadedAreaShift(const NiPoint3& arPos, bool abAllowQueue)
{
    bQueuedGridShift = true;
    QueuedGridShiftPosition.x = arPos.x;
    QueuedGridShiftPosition.y = arPos.y;
    QueuedGridShiftPosition.z = arPos.z;
    if (!abAllowQueue)
        HandleQueuedLoadedAreaShift();
}
static inline int FloorCoordinate(float position)
{
    float truncated = static_cast<float>(static_cast<int>(position));
    truncated = position - truncated >= 0.0f ? truncated : truncated - real_3f800000;
    return static_cast<int>(truncated);
}
// src: PC_PDB_2019 0x1400f57c0
void TES::UpdateCurrentGridCell(const NiPoint3& arPos, bool abAllowQueue,
                                TESObjectCELL* apNextCurrentGridCell)
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        return;
    if (TES_bLODFadeInProgress && !BSShaderManager_St_bLODFadeInProgress && !pInteriorCell)
    {
        TES_bLODFadeInProgress = false;
        HideUnneededLandPasses();
    }
    if (pSaveLoadGame->IsLoading())
        spLoadedAreaBound->Clear();
    TESObjectCELL* current = pInteriorCell;
    if (!current)
        current = iCurrentGridX != 0x7fffffff && iCurrentGridY != 0x7fffffff
                      ? GetGridCellCell(iCurrentGridX, iCurrentGridY)
                      : 0;
    spLoadedAreaBound->Update(current, pGridCellA);
    if (iCurrentGridX == 0x7fffffff || iCurrentGridY == 0x7fffffff)
    {
        QueueLoadedAreaShift(arPos, abAllowQueue);
        return;
    }
    if (pWorldSpace && (pWorldSpace->cFlags & 64))
        return;
    int inextCellX = FloorCoordinate(arPos.x);
    int inextCellY = FloorCoordinate(arPos.y);
    float cellSize = CELL_WIDTH_FLOAT;
    fCell_delta_x = cellSize - abs(inextCellX - iCurrentGridX * 4096 - 2048);
    fCell_delta_y = cellSize - abs(inextCellY - iCurrentGridY * 4096 - 2048);
    if (fCell_delta_x > 0 && fCell_delta_y > 0 && !pSaveLoadGame->IsLoading() && abAllowQueue)
    {
        bool allowed = true;
        if (bOnlyQueueCellsWhenRefsLoaded_uValue_str && !pPlayer_2->bUseHighSpeedLoading)
        {
            int startX = iCurrentGridX - 1, startY = iCurrentGridY - 1;
            for (int x = startX; x < startX + 3 && allowed; ++x)
                for (int y = startY; y < startY + 3 && allowed; ++y)
                    if (TESObjectCELL* cell = GetGridCellCell(x, y))
                        allowed = TESObjectCELL_GetQueuedRefCount(cell) == 0;
        }
        if (bBackgroundCellLoads_uValue_str && allowed && !pInteriorCell)
        {
            int nextX = inextCellX >> 12, nextY = inextCellY >> 12;
            if (apNextCurrentGridCell)
            {
                int x, y;
                apNextCurrentGridCell->GetDataXandY(x, y);
                nextX = x;
                if (abs(nextX - iCurrentGridX) > 1 || abs((nextY = y) - iCurrentGridY) > 1)
                {
                    nextX = iCurrentQueuedX;
                    nextY = iCurrentQueuedY;
                }
            }
            if (iCurrentQueuedX != nextX || iCurrentQueuedY != nextY)
            {
                if (bPreemptivelyUnloadCells_uValue_str)
                {
                    unsigned purged = 0;
                    for (unsigned i = 0; i < iInteriorBufferSize_uValue_str; ++i)
                    {
                        TESObjectCELL* cell = pInteriorBuffer[i];
                        if (cell && (!pInteriorCell || cell != pInteriorCell) && !cell->IsRefListLocked())
                        {
                            BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pInteriorBuffer[i]);
                            ++purged;
                            pInteriorBuffer[i] = 0;
                        }
                    }
                    if (purged && bAllowUnusedPurge)
                        BSTextureDB::PurgeUnusedTextures(false);
                }
                short x = short(iCurrentQueuedX), y = short(iCurrentQueuedY);
                const int& queuedY = iCurrentQueuedY;
                short dx = static_cast<short>(nextX) - static_cast<short>(iCurrentQueuedX),
                      dy = static_cast<short>(nextY) - static_cast<short>(iCurrentQueuedY);
                short half = short(uGridsToLoad_uValue_str >> 1);
                if (dx)
                {
                    x += (half + 1) * dx;
                    for (short i = -half; i <= half; ++i)
                        pExteriorCellLoader->QueueCellLoad(pWorldSpace, x, short(queuedY + i), true);
                }
                if (dy)
                {
                    y += (half + 1) * dy;
                    for (short i = -half; i <= half; ++i)
                        pExteriorCellLoader->QueueCellLoad(pWorldSpace, short(iCurrentQueuedX + i), y, true);
                }
                if (dx && dy)
                    pExteriorCellLoader->QueueCellLoad(pWorldSpace, x, y, true);
            }
            iCurrentQueuedX = nextX;
            iCurrentQueuedY = nextY;
        }
    }
    else
    {
        if (pInteriorCell || TES_bLoadingMenuOpen || !pExteriorCellLoader->QueuedCellCount() ||
            pSaveLoadGame->IsLoading() || (cellSize *= real_be4ccccd) >= fCell_delta_x ||
            cellSize >= fCell_delta_y)
            QueueLoadedAreaShift(arPos, abAllowQueue);
    }
}
}   // namespace ns_TES_UpdateCurrentGridCell

// @f4 0x1400f6590  shared/fileio/TES.cpp:2877
namespace ns_TES_UpdateLoadedAreaBound {
struct TES;

class GridCellArray;
class TESObjectCELL;
class LoadedAreaBound;
struct TES
{
    void UpdateLoadedAreaBound(bool);

    uint8_t unknown000[0x18];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x28];
    int iCurrentGridX;
    int iCurrentGridY;
    uint8_t unknown050[0x8];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xd0];
    LoadedAreaBound* spLoadedAreaBound_m_pObject;
};

void* TES_GetGridCellCell(TES*, int, int);  // TES::GetGridCellCell (src: PDB 1.10.155)
void LoadedAreaBound_Update(void*, void*, void*);  // LoadedAreaBound::Update (src: PDB 1.10.155)
void LoadedAreaBound_Clear(void*);  // LoadedAreaBound::Clear (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names, member names)
void TES::UpdateLoadedAreaBound(bool abClearFirst)
{
    void* object;

    if (abClearFirst)
    {
        LoadedAreaBound_Clear(this->spLoadedAreaBound_m_pObject);
    }
    object = this->pInteriorCell;
    if (object == NULL)
    {
        if (this->iCurrentGridX == 0x7fffffff || this->iCurrentGridY == 0x7fffffff)
        {
            object = NULL;
        }
        else
        {
            object = TES_GetGridCellCell(this, this->iCurrentGridX, this->iCurrentGridY);
        }
    }
    LoadedAreaBound_Update(this->spLoadedAreaBound_m_pObject, object, this->pGridCellA);
}
}   // namespace ns_TES_UpdateLoadedAreaBound

// @f4 0x1400f6600  shared/fileio/TES.cpp:2900
namespace ns_TES_ResizeGrid {
// Grid cell stored in a GridCellArray; its first word is the cell reference.
class TESObjectCELL;
struct GridCell {
    TESObjectCELL* pCell;
};

// GridArray is the polymorphic base of GridCellArray.
struct GridArray {
    virtual ~GridArray();
    virtual bool SetCenter(int x, int y) = 0;
    int iCenterX;
    int iCenterY;
};

struct GridCellArray : public GridArray {
    GridCell* Get(unsigned int x, unsigned int y) const;
};

// Only the fields used by ResizeGrid are modelled.
struct TES {
    void* pBases[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;

    void ResizeGrid(unsigned int aiNewGridSize);
};

extern unsigned uGridsToLoad_uValue_str;
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

void SettingHandlerMap_SettingUpdated(const Setting* setting);
void MemoryManager_UpdateInitState(void* state, void* counter);
void* MemoryManager_Allocate(void* manager, size_t size, unsigned int alignment, bool zero);
GridCellArray* GridCellArray_ctor(GridCellArray* self);
bool GridArray_SetCenter(GridArray* self, int x, int y);

// Marks the thread as resizing a grid and restores the previous marker on exit.
struct ScopedContext {
    ScopedContext() throw() : saved(etMemContextS) { etMemContextS = 86; }
    ~ScopedContext() throw() { etMemContextS = saved; }
    unsigned int saved;
};

// src: PC_PDB_2019 0x1400f6600
void TES::ResizeGrid(unsigned int aiNewGridSize) throw()
{
    ScopedContext context;
    unsigned int u = uGridsToLoad_uValue_str;
    TES* tes = this;

    if (u != aiNewGridSize)
    {
        uGridsToLoad_uValue_str = aiNewGridSize;
        SettingHandlerMap_SettingUpdated(&uGridsToLoad);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x68, 0, false);
        GridCellArray* grid = memory ? GridCellArray_ctor(static_cast<GridCellArray*>(memory)) : nullptr;

        GridArray_SetCenter(grid, tes->pGridCellA->iCenterX, tes->pGridCellA->iCenterY);

        unsigned int v9;
        unsigned int v10;
        if (u < aiNewGridSize)
        {
            v9 = (aiNewGridSize - u) >> 1;
            v10 = 0;
        }
        else
        {
            v10 = (u - aiNewGridSize) >> 1;
            v9 = 0u - v10;
        }
        unsigned int v11 = u - v10;
        unsigned int v12 = v10;
        if (v10 < v11)
        {
            do
            {
                unsigned int v13 = v10;
                do
                {
                    GridCell* dst = grid->Get(v12 + v9, v13 + v9);
                    GridCell* src = tes->pGridCellA->Get(v12, v13++);
                    dst->pCell = src->pCell;
                    src->pCell = nullptr;
                } while (v13 < v11);
                ++v12;
            } while (v12 < v11);
            tes = this;
        }

        GridCellArray* oldGrid = tes->pGridCellA;
        if (oldGrid)
            delete oldGrid;
        tes->pGridCellA = grid;
    }
}
}   // namespace ns_TES_ResizeGrid

// @f4 0x1400f67a0  shared/fileio/TES.cpp:2399
namespace ns_TES_CleanUpUnusedTextures {
void BSTextureDB_PurgeUnusedTextures(void* object);

// Reasoned: runs BSTextureDB_PurgeUnusedTextures (with no object) when either flag is set.
struct TES
{
    void TES_CleanUpUnusedTextures(bool force);

    uint8_t unk00[0xca];
    bool    bAllowUnusedPurge; // 0xca
};

void TES::TES_CleanUpUnusedTextures(bool abWaitForCompletion)
{
    if (bAllowUnusedPurge || abWaitForCompletion)
        BSTextureDB_PurgeUnusedTextures(NULL);
}
}   // namespace ns_TES_CleanUpUnusedTextures

// @f4 0x1400f67c0  shared/fileio/TES.cpp:3138
namespace ns_TES_UpdateCellAnimations {
class MemoryManager;
class ScrapHeap;
class TaskQueue;

struct Sky
{
    uint8_t unk000[0x31c];
    float yaw;    // 31C
    float pitch;  // 320
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern float fCellAppTime;
extern void* BSTSingletonSDMBase_pinstanceS_FOCollisionListener;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_SetKeepPages(ScrapHeap* heap);
void ScrapHeap_ClearKeepPages(ScrapHeap* heap);
void BSWindModifier_SetWind(float yaw, float pitch);
void TESObjectCELL_UpdateManagedNodes(void* object, float delta);
void GridCellArray_UpdateManagedNodes(void* list, float delta, TaskQueue* queue);
void* TESWorldSpace_GetSkyCell(void* owner);
void BSJobs_JobList_AddJob(TaskQueue* queue, void (*callback)(), void* data, void* extra);
void UpdateManagedNodesJob();
void FOCollisionListener_DealObjectDamage(void* manager);

class GridCellArray;
class TESObjectCELL;
class TESWorldSpace;
struct TES
{
    uint8_t unk00[0x18];
    GridCellArray* pGridCellA;                // 18
    uint8_t unk20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;            // 58
    uint8_t unk60[0x98 - 0x60];
    Sky* camera;    // 98
    uint8_t unkA0[0xd8 - 0xa0];
    TESWorldSpace* pWorldSpace;                // D8

    void TES_UpdateCellAnimations(TaskQueue* queue);
};

void TES::TES_UpdateCellAnimations(TaskQueue* apJobList)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_SetKeepPages(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer));

    void* target = pInteriorCell;
    if (target)
    {
        BSWindModifier_SetWind(0.0f, 0.0f);
        TESObjectCELL_UpdateManagedNodes(target, fCellAppTime);
    }
    else
    {
        BSWindModifier_SetWind(camera->yaw, camera->pitch);
        GridCellArray_UpdateManagedNodes(pGridCellA, fCellAppTime, apJobList);
        if (pWorldSpace)
        {
            void* object = TESWorldSpace_GetSkyCell(pWorldSpace);
            if (object)
            {
                if (apJobList)
                    BSJobs_JobList_AddJob(apJobList, UpdateManagedNodesJob, object, 0);
                else
                    TESObjectCELL_UpdateManagedNodes(object, fCellAppTime);
            }
        }
    }

    FOCollisionListener_DealObjectDamage(BSTSingletonSDMBase_pinstanceS_FOCollisionListener);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap_ClearKeepPages(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer));
}
}   // namespace ns_TES_UpdateCellAnimations

// @f4 0x1400f68f0  shared/fileio/TES.cpp:3315
namespace ns_TES_ClearAllCells {
extern "C" void BGSWaterCollisionManager_SetAllEnabled(void* self);
extern "C" void TESWorldSpace_ClearPortalGraph(void* self);
extern "C" void GridCellArray_EnableQueuedCellAttachDetach(void* self, uint8_t flag);
extern "C" void TESObjectLAND_ClearLandShaderBuffers();
extern "C" void TES_FreeExteriorBuffer(void* self, uint8_t a, uint32_t b);
extern "C" bool TES_IsInteriorBuffered(void* self, void* cell);
extern "C" void TESDataHandler_UnloadCell_TESObjectCELL(void* self, void* cell);
extern "C" void TES_FreeInteriorBuffer(void* self, uint8_t a);
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class GridCellArray;
class TESObjectCELL;
class TESWorldSpace;
struct TES {
    uint8_t unk00[0x18];
    GridCellArray* pGridCellA;
    uint8_t unk20[0x38];
    TESObjectCELL* pInteriorCell;
    uint8_t unk60[0x62];
    uint8_t bFadeWhenLoading;
    uint8_t unk_c3[0x15];
    TESWorldSpace* pWorldSpace;
};

extern "C" void TES_ClearAllCells(TES* self, bool abBufferedonly, bool abDoNotSetInterior)
{
    if (abBufferedonly == 0) {
        BGSWaterCollisionManager_SetAllEnabled(nullptr);
    } else if (self->pInteriorCell == nullptr) {
        goto skip;
    }
    if (self->pWorldSpace != nullptr) {
        TESWorldSpace_ClearPortalGraph(self->pWorldSpace);
    }
skip:
    if (abBufferedonly == 0 || self->pInteriorCell != nullptr) {
        if (BSTSingletonSDMBase_pinstanceS_TESDataHandler != nullptr) {
            void* rbx = self->pGridCellA;
            GridCellArray_EnableQueuedCellAttachDetach(rbx, 0);
            void** vtbl = *reinterpret_cast<void***>(self->pGridCellA);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(self->pGridCellA);
            TESObjectLAND_ClearLandShaderBuffers();
            GridCellArray_EnableQueuedCellAttachDetach(rbx, 1);
        }
    }
    TES_FreeExteriorBuffer(self, abBufferedonly, 0);
    void* rbx = self->pInteriorCell;
    if (rbx != nullptr && abBufferedonly == 0) {
        if (!TES_IsInteriorBuffered(self, rbx)) {
            TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, rbx);
        }
    }
    TES_FreeInteriorBuffer(self, abBufferedonly);
    self->bFadeWhenLoading = 1;
    if (abBufferedonly == 0 && abDoNotSetInterior == 0) {
        self->pInteriorCell = nullptr;
    }
}
}   // namespace ns_TES_ClearAllCells

// @f4 0x1400f69f0  shared/fileio/TES.cpp:3368
namespace ns_TES_ClearOldestBufferedCell {
class TESObjectCELL {
public:
    char formAndComponents[64];
    unsigned short cellFlags;
    unsigned short gameFlags;
    unsigned char cellState;
    void GetDataXandY(int&, int&) const;
    enum { kLoading = 3, kDetaching = 5, kAttachQueued = 6, kAttached = 8 };
    bool isAttached() const { int state = cellState; return state >= kAttachQueued && state <= kAttached; }
    bool isInUse() const { int state = cellState;
        if (state >= kLoading && state <= kDetaching) return false;
        return state >= kLoading && state <= kAttached; }
};
struct GridCell { TESObjectCELL* pCell; };
class GridCellArray {
public:
    virtual ~GridCellArray();
    virtual void DetachAll();
    int centerX, centerY;
    unsigned int gridSize;
    GridCell* Get(unsigned, unsigned) const;
    void EnableQueuedCellAttachDetach(bool);
};
class TESWorldSpace { public: void FreeLoadedWorldData(); };
class TESDataHandler { public: void UnloadCell(TESObjectCELL*); };
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TESObjectCELL** PreloadedExtCellA;
extern BSTArrayBase PreloadedExtCellA_iSize;
extern int iInteriorBufferSize_uValue_str, iExteriorBufferSize_uValue_str;
extern unsigned uGridsToLoad_uValue_str;
extern void TESObjectLAND_ClearLandShaderBuffers();
class TES {
public:
    void* eventSinks[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    void *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot, *pObjLight, *pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL *pInteriorCell, **pInteriorBuffer, **pExteriorBuffer;
    unsigned iTempInteriorBufferSize, iTempExteriorBufferSize;
    int iSaveGridX, iSaveGridY;
    char loadingState[88];
    TESWorldSpace* pWorldSpace;
    void SortExteriorBuffer();
    bool ClearOldestBufferedCell();
};
extern TES* tes_2;

// src: PC_PDB_2019 0x1400f69f0
bool TES::ClearOldestBufferedCell()
{
    TESObjectCELL* cell = 0;
    if (!pInteriorCell) {
        for (int i = iInteriorBufferSize_uValue_str - 1; i >= 0; --i) {
            if (pInteriorBuffer[i]) {
                cell = pInteriorBuffer[i];
                pInteriorBuffer[i] = 0;
                break;
            }
        }
        if (!cell) {
            SortExteriorBuffer();
            unsigned nmin = pGridCellA->gridSize * pGridCellA->gridSize;
            for (int i = iExteriorBufferSize_uValue_str - 1; unsigned(i) >= nmin; --i) {
                if (pExteriorBuffer[i]) {
                    if (!pExteriorBuffer[i] || !pExteriorBuffer[i]->isAttached()) {
                        cell = pExteriorBuffer[i];
                        pExteriorBuffer[i] = 0;
                    }
                    break;
                }
            }
        }
    } else {
        unsigned nmin = pGridCellA->gridSize * pGridCellA->gridSize;
        for (int i = iExteriorBufferSize_uValue_str - 1; unsigned(i) >= nmin; --i) {
            if (pExteriorBuffer[i] && !pExteriorBuffer[i]->isInUse()) {
                cell = pExteriorBuffer[i];
                pExteriorBuffer[i] = 0;
                break;
            }
        }
        if (!cell) {
            for (int i = iInteriorBufferSize_uValue_str - 1; i >= 0; --i) {
                if (pInteriorBuffer[i] && pInteriorBuffer[i] != pInteriorCell) {
                    cell = pInteriorBuffer[i];
                    pInteriorBuffer[i] = 0;
                    break;
                }
            }
        }
        if (!cell) {
            for (unsigned i = 0; i < nmin; ++i) {
                if (pExteriorBuffer[i] && !pExteriorBuffer[i]->isInUse()) {
                    cell = pExteriorBuffer[i];
                    pExteriorBuffer[i] = 0;
                    break;
                }
            }
        }
        if (cell && !(cell->cellFlags & 1)) {
            TES* world = tes_2;
            int x, y;
            cell->GetDataXandY(x,y);
            int gridX = (uGridsToLoad_uValue_str >> 1) - (world->pInteriorCell ? world->iSaveGridX : world->iCurrentGridX) + x;
            int gridY = (uGridsToLoad_uValue_str >> 1) - (world->pInteriorCell ? world->iSaveGridY : world->iCurrentGridY) + y;
            if (gridX < int(uGridsToLoad_uValue_str) && gridY < int(uGridsToLoad_uValue_str) && gridX >= 0 && gridY >= 0) {
                GridCell* grid = world->pGridCellA->Get(gridX,gridY);
                if (grid && grid->pCell == cell && BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
                    GridCellArray* array = pGridCellA;
                    array->EnableQueuedCellAttachDetach(false);
                    pGridCellA->DetachAll();
                    TESObjectLAND_ClearLandShaderBuffers();
                    array->EnableQueuedCellAttachDetach(true);
                }
            }
        }
    }
    if (!cell) return false;
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(cell);
    unsigned found = ~0u;

    for (unsigned i = 0; i < PreloadedExtCellA_iSize.size && found == ~0u; ++i)
        if (PreloadedExtCellA[int(i)] == cell) found = i;
    if (found != ~0u) {
        unsigned tail = PreloadedExtCellA_iSize.size - found - 1;
        unsigned move = tail < 1 ? tail : 1;
        PreloadedExtCellA_iSize.MoveItems(PreloadedExtCellA, found, PreloadedExtCellA_iSize.size - move, move, sizeof(cell));
        --PreloadedExtCellA_iSize.size;
    }
    int count = 0;
    for (ptrdiff_t i = 0; i < iExteriorBufferSize_uValue_str; ++i)
        if (pExteriorBuffer[i]) ++count;
    if (!count && pWorldSpace) {
        pWorldSpace->FreeLoadedWorldData();
        pWorldSpace = 0;
    }
    return true;
}
}   // namespace ns_TES_ClearOldestBufferedCell

// @f4 0x1400f6d40  shared/fileio/TES.cpp:3485
namespace ns_TES_ClearOldestBufferedExterior {
class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t state;
};

class TES
{
public:
    void LoadCell(TESObjectCELL* cell);
};

struct GridCellArray
{
    char pad00[0x10];
    uint32_t iDimension;
};

struct Settings
{
    char pad000[0xe00];
    uint8_t flags;
};

struct CellLoader
{
    char pad00[0x18];
    GridCellArray* grid;
    char pad20[0x48];
    TESObjectCELL** cells;
};

extern bool bAllowClearOldestBufferedExterior_uValue_str;
extern Settings* pPlayer_2;
extern int iExteriorBufferSize_uValue_str;
extern TES* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TESObjectCELL** PreloadedExtCellA;
extern BSTArrayBase PreloadedExtCellA_iSize;

void TES_ClearOldestBufferedExterior(CellLoader* self, bool abDownToQueued)
{
    if (!bAllowClearOldestBufferedExterior_uValue_str || (pPlayer_2->flags & 0x10))
        return;
    uint32_t dimension = self->grid->iDimension;
    uint32_t limit = dimension * dimension;
    if (abDownToQueued)
        limit += dimension * 2 + 1;
    TESObjectCELL* cell = 0;
    for (int i = iExteriorBufferSize_uValue_str - 1; (uint32_t)i >= limit; --i)
    {
        if (cell)
            break;
        TESObjectCELL* candidate = self->cells[i];
        if (candidate)
        {
            int state = candidate->state;
            if (state < 6 || state > 8)
            {
                cell = candidate;
                self->cells[i] = 0;
            }
        }
    }
    if (cell)
    {
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->LoadCell(cell);
        uint32_t size = PreloadedExtCellA_iSize.size;
        uint32_t found = 0xffffffff;
        for (uint32_t j = 0; j < size && found == 0xffffffff; ++j)
        {
            if (PreloadedExtCellA[j] == cell)
                found = j;
        }
        if (found != 0xffffffff)
        {
            uint32_t remaining = size - found - 1;
            uint32_t count = remaining < 1 ? remaining : 1;
            PreloadedExtCellA_iSize.MoveItems(PreloadedExtCellA, found, size - count, count, 8);
            --PreloadedExtCellA_iSize.size;
        }
    }
}
}   // namespace ns_TES_ClearOldestBufferedExterior

// @f4 0x1400f6e80  shared/fileio/TES.cpp:3521
namespace ns_TES_HasCellToFree {
// Types this code only refers to through pointers. // src: PDB 1.10.155
class GridCell;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESObjectCELL;

// The exterior grid of cells around the player. // src: PDB 1.10.155
struct GridArray
{
	void* vftable;
	int iCenterX;
	int iCenterY;
	unsigned int iDimension;
};

// src: PDB 1.10.155
struct GridCellArray : GridArray
{
	GridCell* pGridCellA;
};

// Buffered-cell slot counts kept by the memory level manager.
extern int iInteriorBufferSize_uValue_str; // interior buffer slot count
extern int iExteriorBufferSize_uValue_str; // exterior buffer slot count

// The cell/terrain manager. // src: PDB 1.10.155
class TES
{
public:
	// Vtables of the BSTEventSink<BSResource::Archive2::StreamOpenedEvent> and
	// BSTEventSink<PositionPlayerEvent> base classes.
	void* vftableStreamOpenedSink;
	void* vftablePositionPlayerSink;
	GridDistantArray* pGridDistantA;
	GridCellArray* pGridCellA;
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
	TESObjectCELL** pInteriorBuffer;
	TESObjectCELL** pExteriorBuffer;

	char HasCellToFree();
};

// Reports whether the cell buffers hold a cell that is no longer needed and
// could be freed to reclaim memory. // src: PDB 1.10.155
char TES::HasCellToFree()
{
	__int64 index = 0;
	if (pInteriorCell == nullptr)
	{
		// No interior cell is active, so any buffered interior cell is spare.
		for (; index < iInteriorBufferSize_uValue_str; ++index)
		{
			if (pInteriorBuffer[index] != nullptr)
				return 1;
		}

		// Exterior cells outside the active grid extent are spare.
		unsigned int dim = pGridCellA->iDimension * pGridCellA->iDimension;
		__int64 start = dim;
		if (start < iExteriorBufferSize_uValue_str)
		{
			TESObjectCELL** pCell = &pExteriorBuffer[dim];
			do
			{
				if (*pCell != nullptr)
					return 1;
				++start;
				++pCell;
			} while (start < iExteriorBufferSize_uValue_str);
			return 0;
		}
	}
	else
	{
		// Any buffered exterior cell is spare.
		for (; index < iExteriorBufferSize_uValue_str; ++index)
		{
			if (pExteriorBuffer[index] != nullptr)
				return 1;
		}

		// The first interior slot stays reserved; the rest are spare.
		for (__int64 queued = 1; queued < iInteriorBufferSize_uValue_str; ++queued)
		{
			if (pInteriorBuffer[queued] != nullptr)
				return 1;
		}
	}
	return 0;
}
}   // namespace ns_TES_HasCellToFree

// @f4 0x1400f6f50  shared/fileio/TES.cpp:3582
namespace ns_TES_DetachAllCells {
// A reference-counted object with a vtable.  src: reasoned name
struct GridCellArray {
    virtual void Slot0();
    virtual void DetachAll();
    uint8_t pad008[0x18];
    uint32_t CellAttachDetachQueueDisabled;   // +0x20
};

// The object torn down here.  src: reasoned name
class TESObjectCELL;
struct TES {
    uint8_t    pad000[0x18];
    GridCellArray* pGridCellA;   // +0x18
    uint8_t    pad020[0x38];
    TESObjectCELL*      pInteriorCell;   // +0x58
    void DetachAllCells();
};

// The engine shutdown gate.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

extern "C" void GridCellArray_EnableQueuedCellAttachDetach(GridCellArray* object, bool release);
extern "C" void TESObjectLAND_ClearLandShaderBuffers();
extern "C" void TESObjectCELL_Detach(void* object, bool release, uint32_t flags);

// Releases the referenced object and the owned pointer, then shuts down.
// src: reasoned name
void TES::DetachAllCells()
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler != NULL)
    {
        GridCellArray* object = pGridCellA;
        GridCellArray_EnableQueuedCellAttachDetach(object, false);
        pGridCellA->DetachAll();
        TESObjectLAND_ClearLandShaderBuffers();
        GridCellArray_EnableQueuedCellAttachDetach(object, true);
    }

    if (pInteriorCell != NULL)
        TESObjectCELL_Detach(pInteriorCell, true, 0);
}
}   // namespace ns_TES_DetachAllCells

// @f4 0x1400f8810  shared/fileio/TES.cpp:1924
namespace ns_TES_FindFirstGridCellWithWater {
class TESObjectCELL {
public:
    char pad0[0x40];
    unsigned short cellFlags;
    bool HasWater() const { return ((cellFlags >> 1) & 1) != 0; }
};
struct GridCell { TESObjectCELL* pCell; };
class GridCellArray {};

extern GridCell* GridCellArray_Get(GridCellArray const* self, unsigned int aiX, unsigned int aiY);
extern unsigned uGridsToLoad_uValue_str;

class TES {
public:
    void* eventSinks[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    GridCell* FindFirstGridCellWithWater();
};

static inline bool CellHasWater(GridCell* cell)
{
    return cell && cell->pCell && cell->pCell->HasWater();
}

// src: PC_PDB_2019 0x1400f8810
GridCell* TES::FindFirstGridCellWithWater()
{
    GridCell* result = 0;
    unsigned half = uGridsToLoad_uValue_str / 2;
    for (unsigned i = 0; i < half; ++i) {
        if (i == 0) {
            GridCell* cell = GridCellArray_Get(pGridCellA, half, half);
            if (CellHasWater(cell))
                result = cell;
        } else {
            unsigned lo = half - i;
            unsigned hi = half + i;
            for (unsigned x = lo; x <= hi; ++x) {
                GridCell* cell = GridCellArray_Get(pGridCellA, x, hi);
                if (CellHasWater(cell)) {
                    result = cell;
                    break;
                }
                cell = GridCellArray_Get(pGridCellA, x, lo);
                if (CellHasWater(cell)) {
                    result = cell;
                    break;
                }
            }
            if (!result) {
                for (unsigned y = lo + 1; y < hi; ++y) {
                    GridCell* cell = GridCellArray_Get(pGridCellA, lo, y);
                    if (CellHasWater(cell)) {
                        result = cell;
                        break;
                    }
                    cell = GridCellArray_Get(pGridCellA, hi, y);
                    if (CellHasWater(cell)) {
                        result = cell;
                        break;
                    }
                }
            }
        }
        if (result)
            break;
    }
    return result;
}
}   // namespace ns_TES_FindFirstGridCellWithWater

// @f4 0x1400f89c0  shared/fileio/TES.cpp:2005
namespace ns_TES_GetGridCellCell {
struct Cell;

class GridCellArray;
class TESWorldSpace;
struct TES
{
    char pad00[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x28];
    int32_t iCurrentGridX;
    int32_t iCurrentGridY;
    char pad50[0x88];
    TESWorldSpace* pWorldSpace;
    Cell* GetGridCellCell(int32_t x, int32_t y);
};

extern int32_t uGridsToLoad_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

Cell** GridCellArray_Get(void* cells, int32_t x, int32_t y);
Cell* TESDataHandler_GetCellFromCellCoord(void* p, int x, int y, void* owner, bool flag);

Cell*TES::GetGridCellCell(int32_t aiCellX, int32_t aiCellY)
{
    int32_t size = uGridsToLoad_uValue_str;
    int32_t half = (uint32_t)size >> 1;
    int32_t cx = half - iCurrentGridX + aiCellX;
    int32_t cy = half - iCurrentGridY + aiCellY;
    Cell* result = 0;
    if (cx < size && cy < size && cx >= 0 && cy >= 0)
    {
        result = *GridCellArray_Get(pGridCellA, cx, cy);
        if (result)
            return result;
    }
    if (pWorldSpace)
        result = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, (short)aiCellX, (short)aiCellY, pWorldSpace, false);
    return result;
}
}   // namespace ns_TES_GetGridCellCell

// @f4 0x1400f8a60  shared/fileio/TES.cpp:2023
namespace ns_TES_GetGridCellForCell {
struct GridCell
{
    uint8_t formData[0x40];
    uint8_t cellFlags;
};

struct CellGrid;
struct WorldSpace;

struct TES
{
    uint8_t worldData[0x18];
    CellGrid* pGridCellA;
    uint8_t currentCellData[0x28];
    int32_t iCurrentGridX;
    int32_t iCurrentGridY;
    uint64_t centerState;
    WorldSpace* pInteriorCell;
    uint8_t displacedWorldData[0x18];
    int32_t iSaveGridX;
    int32_t iSaveGridY;
    GridCell** GetGridCellForCell(GridCell* cell);
};

extern int32_t uGridsToLoad_uValue_str;
void TESObjectCELL_GetDataXandY(GridCell* cell, int32_t* x, int32_t* y);
GridCell** GridCellArray_Get(CellGrid* grid, uint32_t x, uint32_t y);

GridCell** TES::GetGridCellForCell(GridCell* cell)
{
    if (cell && !(cell->cellFlags & 1))
    {
        int32_t cellX;
        int32_t iy;
        TESObjectCELL_GetDataXandY(cell, &cellX, &iy);

        const int32_t centerX = pInteriorCell ? iSaveGridX : iCurrentGridX;
        const int32_t width = uGridsToLoad_uValue_str;
        const int32_t radius = static_cast<uint32_t>(width) / 2;
        const int32_t x = radius - centerX + cellX;
        const int32_t centerY = pInteriorCell ? iSaveGridY : iCurrentGridY;
        const int32_t y = radius - centerY + iy;
        if (x < width && y < width && x >= 0 && y >= 0)
            return GridCellArray_Get(pGridCellA, x, y);
    }
    return 0;
}
}   // namespace ns_TES_GetGridCellForCell

// @f4 0x1400f8b00  shared/fileio/TES.cpp:7895
namespace ns_TES_GetCellPriority {
// src: reasoned names for the priority results
enum IO_TASK_PRIORITY
{
    kInteriorCellPriority = 1,
    kDefaultCellPriority = 5
};

class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class GridDistantArray;
class GridCellArray;
class TESFile;
class PositionPlayerEvent;

namespace BSResource
{
namespace Archive2
{
    class StreamOpenedEvent;
}
}

// src: RTTI and PC_PDB_2019 class layouts
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};


class TESForm : public BaseFormComponent
{
    TESFile** sourceFiles;  // src: modding community
    unsigned int formFlags;  // src: modding community
    unsigned int formID;  // src: modding community
    unsigned short inGameFormFlags;  // src: modding community
    unsigned char formType;  // src: modding community
};

class TESFullName : public BaseFormComponent
{
    const char* fullName;  // src: modding community
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void GetDataXandY(int& x, int& y) const;  // src: PC_PDB_2019 0x1403b1080

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
};

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos);

private:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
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
};

extern const IO_TASK_PRIORITY gridPrioityA[7];

// src: PC_PDB_2019 0x1400f8b00
IO_TASK_PRIORITY TES::GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos)
{
    const unsigned short kInteriorCell = 1;  // src: reasoned from the cell flags
    IO_TASK_PRIORITY priority = kDefaultCellPriority;
    if (apCell && (apPos || (pInteriorCell != nullptr) ==
                                (static_cast<unsigned char>(apCell->sCellFlags) & kInteriorCell)))
    {
        if (apCell->sCellFlags & kInteriorCell)
            priority = kInteriorCellPriority;
        else
        {
            int64_t gridX;
            int64_t gridY;
            if (apPos)
            {
                float x = static_cast<float>(static_cast<int>(apPos->x));
                if (!(apPos->x - x >= 0.0f))
                    x -= 1.0f;
                gridX = static_cast<int64_t>(static_cast<int>(x)) >> 12;

                float y = static_cast<float>(static_cast<int>(apPos->y));
                if (!(apPos->y - y >= 0.0f))
                    y -= 1.0f;
                gridY = static_cast<int64_t>(static_cast<int>(y)) >> 12;
            }
            else
            {
                gridX = iCurrentGridX;
                gridY = iCurrentGridY;
            }

            int iy;
            int ix;
            apCell->GetDataXandY(ix, iy);
            const int64_t dx = _abs64(ix - gridX);
            const int64_t dy = _abs64(iy - gridY);
            const int64_t diagonal = dx < dy ? dx : dy;
            priority = gridPrioityA[dy - (diagonal >> 1) + dx < 6
                                       ? dy - (diagonal >> 1) + dx
                                       : 6];
        }
    }
    return priority;
}
}   // namespace ns_TES_GetCellPriority

// @f4 0x1400f8c40  shared/fileio/TES.cpp:2046
namespace ns_TES_GetCellForPoint {
class TESObjectCELL;
// src: PC_PDB_2019 0x1400f8c40

extern "C" float real_3f800000;
extern "C" void* TES_GetGridCellCell(void* self, int32_t x, int32_t y);

struct Point { float x, y; };
struct TES { uint8_t pad[0x58]; void* cachedCell; };
struct Cell { uint8_t pad[0x44]; uint8_t flags; };

void* GetCellForPoint(TES* self, const Point* aLocation) {
    if (self->cachedCell) return self->cachedCell;
    float one = real_3f800000;
    float xv = aLocation->x;
    float xi = (float)(int32_t)xv;
    float xf = xv - xi;
    if (xf >= 0.0f) {} else xi -= one;
    int32_t gx = (int32_t)xi >> 12;
    float yv = aLocation->y;
    float yi = (float)(int32_t)yv;
    float yf = yv - yi;
    if (yf >= 0.0f) {} else yi -= one;
    int32_t gy = (int32_t)yi >> 12;
    Cell* cell = (Cell*)TES_GetGridCellCell(self, gx, gy);
    if (cell) {
        uint32_t f = (uint32_t)cell->flags;
        if (f >= 6 && f <= 8) return cell;
    }
    return nullptr;
}
}   // namespace ns_TES_GetCellForPoint

// @f4 0x1400f8cd0  shared/fileio/TES.cpp:4694
namespace ns_TES_RunReferenceMovement {
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();  // BSTArrayBase::BSTArrayBase
extern void BSTArrayBase_dtor(BSTArrayBase* self) throw();  // BSTArrayBase::~BSTArrayBase

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline BSScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
    }
    __forceinline ~BSScrapArray() {
        if (data) {
            DestroyRange(static_cast<T*>(data), size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    static __forceinline void DestroyRange(T* p, unsigned int n) {
        for (unsigned int i = 0; i < n; ++i)
            p[i].~T();
    }
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
};

class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw() {
        unsigned int remaining = _InterlockedDecrement(&refCount);
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer(T* p) throw() : ptr(p) {
        if (p)
            p->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) throw() {
        T* p = arPointer.ptr;
        ptr = p;
        if (p)
            p->IncRefCount();
    }
    ~NiPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
};

class TESWorldSpace;
class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESWorldSpace* GetWorldspace() throw();
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apInterior, TESWorldSpace* apWorld) throw();
};

class TESObjectCELL {
public:
    char cellData[0x44];
    unsigned char cCellState;
    enum CELL_STATE { CS_NOT_LOADED, CS_UNLOADING, CS_LOADING_DATA, CS_LOADING, CS_LOADED, CS_DETACHING, CS_ATTACH_QUEUED, CS_ATTACHING, CS_ATTACHED };
    CELL_STATE GetState() const { return static_cast<CELL_STATE>(cCellState); }
    void RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsToMoveToNewSpacesA) throw();
    static void QueueMovingRefOperation(TESObjectREFR* apRef, bool abAdd) throw();
    bool IsAttached() const {
        switch (GetState()) {
        case CS_ATTACH_QUEUED:
        case CS_ATTACHING:
        case CS_ATTACHED:
            return true;
        default:
            return false;
        }
    }
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell() throw();
};

class GridCellArray {
public:
    void RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsToMoveToNewSpacesA) throw();
};

class TES;
extern TES* tes_2;

class TES {
public:
    char tesData[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
    char pad60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;

    static TESObjectCELL* GetSkyCell() {
        TESWorldSpace* pWorld = tes_2->pWorldSpace;
        return pWorld ? pWorld->GetSkyCell() : 0;
    }
    void RunReferenceMovement();
};

// src: PC_PDB_2019 0x1400f8cd0
void TES::RunReferenceMovement()
{
    BSScrapArray<NiPointer<TESObjectREFR> > refsToMoveToNewSpacesA;
    if (pInteriorCell)
        pInteriorCell->RunReferenceMovement(refsToMoveToNewSpacesA);
    else
        pGridCellA->RunReferenceMovement(refsToMoveToNewSpacesA);
    if (GetSkyCell()) {
        TESObjectCELL* pSkyCell = GetSkyCell();
        if (pSkyCell && pSkyCell->IsAttached())
            GetSkyCell()->RunReferenceMovement(refsToMoveToNewSpacesA);
    }
    for (unsigned int i = 0; i < refsToMoveToNewSpacesA.size; ++i) {
        NiPointer<TESObjectREFR> spRef(refsToMoveToNewSpacesA[i]);
        if (spRef) {
            TESObjectREFR::MoveRefToNewSpace(spRef, 0, spRef->GetWorldspace());
            TESObjectCELL::QueueMovingRefOperation(spRef, true);
        }
    }
}
}   // namespace ns_TES_RunReferenceMovement

// @f4 0x1400f8e70  shared/fileio/TES.cpp:4730
namespace ns_TES_RunAnimations {
struct RunAnimationsParams {
    float fDeltaTime;
    float fElapsedTime;
};

struct Target;

class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class ImageSpaceModifierInstance;
class TESWorldSpace;
struct TES {
    void* unk00;
    void* unk08;
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    void* unk48;
    void* unk50;
    Target* pInteriorCell;
    void* pInteriorBuffer;
    void* pExteriorBuffer;
    void* unk70;
    void* unk78;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    ImageSpaceModifierInstance* listActiveImageSpaceModifiers_m_item;
    void* listActiveImageSpaceModifiers_m_pkNext;
    void* unkb0;
    void* CellCaptureStartTime;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    TESWorldSpace* pWorldSpace;
    void RunAnimations(RunAnimationsParams& data);
};

void TESObjectCELL_RunAnimations(Target* target, RunAnimationsParams* data);
void GridCellArray_RunAnimations(void* link);
void* TESWorldSpace_GetSkyCell(void* source);

extern uint8_t TES_bCollisionDisable;
extern float fCellAppTime;

void TES::RunAnimations(RunAnimationsParams& arParams)
{
    float t = fCellAppTime;
    if (!TES_bCollisionDisable) {
        t += arParams.fDeltaTime;
        fCellAppTime = t;
    }
    arParams.fElapsedTime = t;
    if (pInteriorCell)
        TESObjectCELL_RunAnimations(pInteriorCell, &arParams);
    else
        GridCellArray_RunAnimations(pGridCellA);
    if (pWorldSpace) {
        Target* t2 = (Target*)TESWorldSpace_GetSkyCell(pWorldSpace);
        if (t2)
            TESObjectCELL_RunAnimations(t2, &arParams);
    }
}
}   // namespace ns_TES_RunAnimations

// @f4 0x1400f8ef0  shared/fileio/TES.cpp:4596
namespace ns_TES_SetAtmosphere {
struct TESObjectCELL {
    bool IsEnabled() const { return (sCellFlags & 1) != 0; }
    bool IsConditional() const { return ((sCellFlags >> 7) & 1) != 0; }
    bool IsAlwaysOn() const { return ((sCellFlags >> 8) & 1) != 0; }

    uint8_t unk00[0x40];
    uint16_t sCellFlags;
};

class BGSLightingTemplate;
struct Sky {
    uint8_t unk00[0x28];
    void* target;
    uint8_t unk30[0x33c];
    uint32_t eMode;
    uint8_t unk370[0x24];
    uint32_t uiFlags;

    void SetFollowing(bool following) {
        if (following) {
            uiFlags |= 0x80;
        } else {
            uiFlags &= ~0x80;
        }
    }
};

struct TESWorldSpace {
    uint8_t unk00[0x190];
    void* target;
};

bool TESWorldSpace_GetNoSky(TESWorldSpace* holder);
void Sky_SetMode(Sky* process, uint32_t mode);

struct ActorPackage {
    void TES_SetAtmosphere(TESObjectCELL* data);

    uint8_t unk00[0x98];
    Sky* process;
    uint8_t unka0[0x38];
    TESWorldSpace* holder;
};

// Picks the process mode from the package flags (or the holder's target) and applies it.
void ActorPackage::TES_SetAtmosphere(TESObjectCELL* apCell) {
    if (!process->eMode) {
        return;
    }
    uint32_t mode = 3;
    if (apCell && apCell->IsEnabled()) {
        if (!apCell->IsConditional()) {
            mode = 1;
        } else if (!apCell->IsAlwaysOn()) {
            mode = 2;
        }
    }
    bool found = false;
    void* target = 0;
    if (mode == 3 && holder) {
        found = TESWorldSpace_GetNoSky(holder);
        target = holder->target;
        if (target) {
            mode = found ? 1 : 2;
        }
    }
    process->SetFollowing(found);
    process->target = target;
    Sky_SetMode(process, mode);
}
}   // namespace ns_TES_SetAtmosphere

// @f4 0x1400f8fd0  shared/fileio/TES.cpp:8502
namespace ns_TES_RunCellTest {
// addr: 0x1400f8fd0
// src: public PC_PDB_2019 0x1400f8fd0 TES::RunCellTest
//
// Runs the cell tests: god mode is enabled, every world space is handed to the
// cell-test functor, then all interior cells are sorted and tested in turn.

extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class TESObjectCELL;
class TESWorldSpace;

struct RunCellTestFunctor {
    unsigned __int64 m_uiTick;     // +0x00
    unsigned int m_uiOptions;      // +0x08
};

__declspec(noalias) int RunCellTestFunctor_operator_call(RunCellTestFunctor* apFunctor, TESWorldSpace* apWorld);

template <class T>
struct FormArray {
    T* data;              // +0x00
    unsigned int capacity;// +0x08
    unsigned int pad0C;   // +0x0C
    unsigned int size;    // +0x10

    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : data; }
    T* end() { return empty() ? 0 : data + size; }
};

class TESDataHandler {
public:
    unsigned char pad_0000[0x758];
    FormArray<TESWorldSpace*> WorldSpaces;   // +0x758

    void TESDataHandler_SortInteriorCells();
    unsigned int TESDataHandler_GetInteriorCellCount() const;
    TESObjectCELL* TESDataHandler_GetInteriorCellByIndex(unsigned int auiIndex);
};

class PlayerCharacter {
public:
    static void PlayerCharacter_SetGodMode(bool abEnable);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TES {
public:
    unsigned char pad_0000[0xC6];
    bool bRunningCellTests2;   // +0xC6

    void TES_TestCell(TESObjectCELL* apCell, unsigned int aiOptions, unsigned __int64 auiStart);
    void TES_RunCellTest(unsigned int aiOptions);
};

void TES::TES_RunCellTest(unsigned int aiOptions)
{
    bRunningCellTests2 = true;
    PlayerCharacter::PlayerCharacter_SetGodMode(true);

    unsigned __int64 uiStartTime = GetTickCount64();
    RunCellTestFunctor func;
    func.m_uiTick = GetTickCount64();
    func.m_uiOptions = aiOptions;

    FormArray<TESWorldSpace*>& kArray = BSTSingletonSDMBase_pinstanceS_TESDataHandler->WorldSpaces;
    TESWorldSpace** pIter = kArray.begin();
    TESWorldSpace** pEnd = kArray.end();
    for (; pIter != pEnd; ++pIter) {
        if (*pIter && !RunCellTestFunctor_operator_call(&func, *pIter))
            break;
    }

    BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_SortInteriorCells();
    unsigned int uiCellCount = BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_GetInteriorCellCount();
    for (unsigned int i = 0; i < uiCellCount; ++i)
        TES_TestCell(BSTSingletonSDMBase_pinstanceS_TESDataHandler->TESDataHandler_GetInteriorCellByIndex(i), aiOptions, uiStartTime);

    bRunningCellTests2 = false;
}
}   // namespace ns_TES_RunCellTest

// @f4 0x1400f90e0  shared/fileio/TES.cpp:8530
namespace ns_TES_TestCell {
extern unsigned __int64 pPlayer_2;
extern unsigned __int64 pIOManager_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
void PlayerCharacter_CenterOnCell(unsigned __int64, unsigned int, unsigned __int64);
void IOManager_LoadQueuedPriority(unsigned __int64, unsigned int);
void Calendar_Update(unsigned __int64, float);
void ProcessLists_ChangeProcessLevelTempList(unsigned __int64);
void ProcessLists_UpdateProcessLists(unsigned __int64);
void ProcessLists_ProcessInitPackageLocationsQueue(unsigned __int64);
void ProcessLists_ProcessInitAnimPositionQueue(unsigned __int64);
void ProcessLists_ProcessSyncPositionQueue(unsigned __int64);

void TES_TestCell(void*, unsigned __int64 apCell)
{
	if (apCell)
	{
	GetTickCount64();
	PlayerCharacter_CenterOnCell(pPlayer_2, 0, apCell);
	IOManager_LoadQueuedPriority(pIOManager_2, IO_TASK_PRIORITY_VERY_LOW);
	GetTickCount64();
	GetTickCount64();
	Calendar_Update(BSTSingletonSDMBase_pinstanceS_Calendar, 120.0f);
	ProcessLists_ChangeProcessLevelTempList(BSTSingletonSDMBase_pinstanceS_ProcessLists);
	ProcessLists_UpdateProcessLists(BSTSingletonSDMBase_pinstanceS_ProcessLists);
	ProcessLists_ChangeProcessLevelTempList(BSTSingletonSDMBase_pinstanceS_ProcessLists);
	ProcessLists_ProcessInitPackageLocationsQueue(BSTSingletonSDMBase_pinstanceS_ProcessLists);
	ProcessLists_ProcessInitAnimPositionQueue(BSTSingletonSDMBase_pinstanceS_ProcessLists);
	ProcessLists_ProcessSyncPositionQueue(BSTSingletonSDMBase_pinstanceS_ProcessLists);
	}
}
}   // namespace ns_TES_TestCell

// @f4 0x1400f9190  shared/fileio/TES.cpp:6683
namespace ns_TES_CreateTextureImage {
// addr: 0x1400f9190
// src: Fallout 4 PC 2019 public symbols 0x1400f9190
// void TES::CreateTextureImage(char const* apfilename, NiPointer<NiTexture>& aspSourceTexture, bool abNoFileOK,
// bool abArchiveOnly, bool abSRGB): loads a texture through the texture database.

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;     // 08
};

// src: PC_PDB_2019 (NiTexture, reduced)
class NiTexture final : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer final
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& aPtr) { return operator=(aPtr.m_pObject); }

    T* m_pObject;
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::ErrorCode)
    enum ErrorCode : int
    {
        RC_OK = 0
    };
}

// src: PC_PDB_2019 (BSTextureDB)
namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char* apName, NiPointer<NiTexture>& aspTexture, bool abLoose, bool abFlag2,
                                 unsigned int auiFlags, bool abFlag4, bool abSRGB, bool abFlag6);
}

// src: PC_PDB_2019 (TES, reduced)
class TES
{
public:
    void TES_CreateTextureImage(const char* apfilename, NiPointer<NiTexture>& aspSourceTexture, bool abNoFileOK,
                       bool abArchiveOnly, bool abSRGB) throw();
};

// src: PC_PDB_2019 (locals: the texture pointer and its adjacent reserved word)
struct LocalTexture
{
    NiPointer<NiTexture> tex;
    char reserved[8];
};

void TES::TES_CreateTextureImage(const char* apfilename, NiPointer<NiTexture>& aspSourceTexture, bool abNoFileOK,
                                  bool abArchiveOnly, bool abSRGB) throw()
{
    aspSourceTexture = 0;
    LocalTexture sptexture;
    if (BSTextureDB::Demand(apfilename, sptexture.tex, !abArchiveOnly, false, 0, false, abSRGB, true) == BSResource::RC_OK)
        aspSourceTexture = sptexture.tex;
}
}   // namespace ns_TES_CreateTextureImage

// @f4 0x1400f9270  shared/fileio/TES.cpp:2067
namespace ns_TES_LoadGridCell_TESObjectCELL {
struct TESObjectCELL
{
    uint8_t formData[0x40];
    uint8_t cellFlags;
};

struct TES
{
    uint8_t gridData[0x48];
    int32_t iCurrentGridX;
    int32_t iCurrentGridY;
    void LoadGridCell(TESObjectCELL* cell);
};

extern int32_t uGridsToLoad_uValue_str;
void TESObjectCELL_GetDataXandY(const TESObjectCELL* cell, int32_t* x, int32_t* y);
void TES_LoadGridCell_int(TES* grid, int32_t indexX, int32_t indexY, int32_t cellX, int32_t cellY);

void TES::LoadGridCell(TESObjectCELL* cell)
{
    if (cell->cellFlags & 1)
    {
        return;
    }

    int32_t cellX;
    int32_t icelly;
    TESObjectCELL_GetDataXandY(cell, &cellX, &icelly);
    const int32_t width = uGridsToLoad_uValue_str;
    const int32_t radius = static_cast<uint32_t>(width) / 2;
    const int32_t indexX = radius - iCurrentGridX + cellX;
    const int32_t indexY = radius - iCurrentGridY + icelly;
    if (indexX >= 0 && indexX < width && indexY >= 0 && indexY < width)
    {
        int32_t ix;
        int32_t iy;
        TESObjectCELL_GetDataXandY(cell, &ix, &iy);
        TES_LoadGridCell_int(this, indexX, indexY, ix, iy);
    }
}
}   // namespace ns_TES_LoadGridCell_TESObjectCELL

// @f4 0x1400f9310  shared/fileio/TES.cpp:2885
namespace ns_TES_CancelMasterFileLoads {
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern void* pExteriorCellLoader;
void BGSDynamicPersistenceManager_Pause(void*);
void ExteriorCellLoader_CancelAllCellLoads(void*);

void TES_CancelMasterFileLoads()
{
    ExteriorCellLoader_CancelAllCellLoads(pExteriorCellLoader);
    BGSDynamicPersistenceManager_Pause(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
}
}   // namespace ns_TES_CancelMasterFileLoads

// @f4 0x1400f9340  shared/fileio/TES.cpp:2892
namespace ns_TES_ResumeMasterFileLoads {
extern void* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

void BGSDynamicPersistenceManager_Resume(void* object);

void TES_ResumeMasterFileLoads()
{
    BGSDynamicPersistenceManager_Resume(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
}
}   // namespace ns_TES_ResumeMasterFileLoads

// @f4 0x1400f9360  shared/fileio/TES.cpp:10504
namespace ns_TES_LoadAllGrass {
// The grid the scan walks: it holds the centre cell (unk48 column, unk4C row),
// a lookup table at unk18 and an optional secondary grid at unkD8.
class GridCellArray;
class TESWorldSpace;
struct TES
{
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    void* pGridDistantA;      // 0x10
    GridCellArray* pGridCellA;      // 0x18
    uint64_t pObjRoot;   // 0x20
    uint64_t pLODLandRoot;   // 0x28
    uint64_t pObjLODWaterRoot;   // 0x30
    uint64_t pObjLight;   // 0x38
    uint64_t pObjFog;   // 0x40
    int32_t iCurrentGridX;    // 0x48
    int32_t iCurrentGridY;    // 0x4c
    uint64_t unk50;   // 0x50
    uint64_t pInteriorCell;   // 0x58
    uint64_t pInteriorBuffer;   // 0x60
    uint64_t pExteriorBuffer;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t pfnTACCallbackFunc;   // 0x80
    uint64_t pTACCallbackData;   // 0x88
    uint64_t pTACRegionFilter;   // 0x90
    uint64_t pSky;   // 0x98
    uint64_t listActiveImageSpaceModifiers_m_item;   // 0xa0
    uint64_t listActiveImageSpaceModifiers_m_pkNext;   // 0xa8
    uint64_t unkB0;   // 0xb0
    uint64_t CellCaptureStartTime;   // 0xb8
    uint64_t unkC0;   // 0xc0
    uint64_t unkC8;   // 0xc8
    uint64_t unkD0;   // 0xd0
    TESWorldSpace* pWorldSpace;      // 0xd8
    void LoadAllGrass();
};

// Scan radius in cells, and the side of the square lookup table.
extern int32_t BGSGrassManager_iGrassCellRadius;
extern int32_t uGridsToLoad_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void** GridCellArray_Get(void* table, int32_t x, int32_t y);
void* TESDataHandler_GetCellFromCellCoord(void* manager, int32_t x, int32_t y, void* grid, bool flag);
void AddCellGrassTask_CreateGrassLoadTaskForCell(void* item);

void TES::LoadAllGrass()
{
    int32_t radius = BGSGrassManager_iGrassCellRadius;
    for (int32_t row = iCurrentGridY - radius; row <= iCurrentGridY + radius; ++row)
    {
        for (int32_t col = iCurrentGridX - radius; col <= iCurrentGridX + radius; ++col)
        {
            int32_t size = uGridsToLoad_uValue_str;
            int32_t x = (int32_t)((uint32_t)size >> 1) - iCurrentGridX + col;
            int32_t y = (int32_t)((uint32_t)size >> 1) - iCurrentGridY + row;
            void* hit = 0;
            if (x < size && y < size && x >= 0 && y >= 0)
            {
                hit = *GridCellArray_Get(pGridCellA, x, y);
                if (hit != 0)
                    goto found;
            }
            if (pWorldSpace != 0)
                hit = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, (int16_t)col, (int16_t)row, pWorldSpace, false);
        found:
            if (hit != 0)
                AddCellGrassTask_CreateGrassLoadTaskForCell(hit);
        }
    }
}
}   // namespace ns_TES_LoadAllGrass

// @f4 0x1400f9460  shared/fileio/TES.cpp:10526
namespace ns_TES_RemoveAllGrass {
// The grid the scan walks: it holds the centre cell (unk48 column, unk4C row),
// a lookup table at unk18 and an optional secondary grid at unkD8.
class GridCellArray;
class TESWorldSpace;
struct TES
{
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    void* pGridDistantA;      // 0x10
    GridCellArray* pGridCellA;      // 0x18
    uint64_t pObjRoot;   // 0x20
    uint64_t pLODLandRoot;   // 0x28
    uint64_t pObjLODWaterRoot;   // 0x30
    uint64_t pObjLight;   // 0x38
    uint64_t pObjFog;   // 0x40
    int32_t iCurrentGridX;    // 0x48
    int32_t iCurrentGridY;    // 0x4c
    uint64_t unk50;   // 0x50
    uint64_t pInteriorCell;   // 0x58
    uint64_t pInteriorBuffer;   // 0x60
    uint64_t pExteriorBuffer;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t pfnTACCallbackFunc;   // 0x80
    uint64_t pTACCallbackData;   // 0x88
    uint64_t pTACRegionFilter;   // 0x90
    uint64_t pSky;   // 0x98
    uint64_t listActiveImageSpaceModifiers_m_item;   // 0xa0
    uint64_t listActiveImageSpaceModifiers_m_pkNext;   // 0xa8
    uint64_t unkB0;   // 0xb0
    uint64_t CellCaptureStartTime;   // 0xb8
    uint64_t unkC0;   // 0xc0
    uint64_t unkC8;   // 0xc8
    uint64_t unkD0;   // 0xd0
    TESWorldSpace* pWorldSpace;      // 0xd8
    void RemoveAllGrass();
};

// Scan radius in cells, and the side of the square lookup table.
extern int32_t BGSGrassManager_iGrassCellRadius;
extern int32_t uGridsToLoad_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;

void** GridCellArray_Get(void* table, int32_t x, int32_t y);
void* TESDataHandler_GetCellFromCellCoord(void* manager, int32_t x, int32_t y, void* grid, bool flag);
void BGSGrassManager_RemoveCellGrass(void* manager, void* item);

void TES::RemoveAllGrass()
{
    int32_t radius = BGSGrassManager_iGrassCellRadius;
    for (int32_t row = iCurrentGridY - radius; row <= iCurrentGridY + radius; ++row)
    {
        for (int32_t col = iCurrentGridX - radius; col <= iCurrentGridX + radius; ++col)
        {
            int32_t size = uGridsToLoad_uValue_str;
            int32_t x = (int32_t)((uint32_t)size >> 1) - iCurrentGridX + col;
            int32_t y = (int32_t)((uint32_t)size >> 1) - iCurrentGridY + row;
            void* hit = 0;
            if (x < size && y < size && x >= 0 && y >= 0)
            {
                hit = *GridCellArray_Get(pGridCellA, x, y);
                if (hit != 0)
                    goto found;
            }
            if (pWorldSpace != 0)
                hit = TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, (int16_t)col, (int16_t)row, pWorldSpace, false);
        found:
            if (hit != 0)
                BGSGrassManager_RemoveCellGrass(BSTSingletonSDMBase_pinstanceS_BGSGrassManager, hit);
        }
    }
}
}   // namespace ns_TES_RemoveAllGrass

// @f4 0x1400f95e0  shared/fileio/TES.cpp:8011
namespace ns_TES_GetDeadCount {
struct Item
{
    void* key;
    uint16_t value;

    bool operator==(const Item& other) const { return key == other.key; }
};

struct TES;

extern "C" {
uint16_t TES_GetDeadCount(TES* self, void* key);
}

struct Iterator
{
    Item* p;

    Iterator(Item* cur) : p(cur) {}
    bool operator!=(const Iterator& other) const { return p != other.p; }
    void operator++() { ++p; }
    Item& operator*() const { return *p; }
};

struct TES
{
    char pad[0xe0];
    Item* __restrict items;
    uint64_t capacity;
    uint32_t count;

    Iterator begin() { return Iterator(count == 0 ? 0 : items); }
    Iterator end() { return Iterator(count == 0 ? 0 : items + count); }

    uint16_t TES_GetDeadCount(void* key);
};

uint16_t TES::TES_GetDeadCount(void* apObject)
{
    Iterator it = begin();
    uint16_t result = 0;
    Iterator last = end();
    for (; it != last; ++it) {
        if ((*it).key == apObject) {
            return (*it).value;
        }
    }
    return result;
}
}   // namespace ns_TES_GetDeadCount

// @f4 0x1400f9840  shared/fileio/TES.cpp:6809
namespace ns_TES_SaveWorld {
class TES;
extern "C" void memset_2(void* dst, int value, size_t count);
extern "C" void* TESObjectCELL_GetbhkWorld(void* cell);
extern "C" void bhkWorld_SaveSnapshot(void* world, const char* name);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* dst, size_t size, const char* src);
extern "C" __declspec(dllimport) int __cdecl strcat_s(char* dst, size_t size, const char* src);
extern "C" void* tes_2;
extern "C" void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

extern "C" void TES_SaveWorld(TES* self, const char* apFileName)
{
    if (apFileName == nullptr) {
        return;
    }
    char pfileName[0x104];
    pfileName[0] = 0;
    memset_2(pfileName + 1, 0, 0x103);
    void* world;
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tes_2) + 0x58);
    if (cell != nullptr) {
        world = TESObjectCELL_GetbhkWorld(cell);
    } else {
        world = *reinterpret_cast<void**>(BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS);
    }
    if (world != nullptr) {
        strcpy_s(pfileName, 0x104, apFileName);
        strcat_s(pfileName, 0x104, ".hkx");
        bhkWorld_SaveSnapshot(world, pfileName);
    }
}
}   // namespace ns_TES_SaveWorld

// @f4 0x1400f9900  shared/fileio/TES.cpp:6941
namespace ns_TES_ShowLandBorders {
struct StatefulNode;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void GridCellArray_ShowLandBorders(void* object);

// src: reasoned name; notifies the associated object when this node changes state.
void SetNodeStateAndNotify(StatefulNode* node, uint8_t abShow)
{
    uint8_t* fields = reinterpret_cast<uint8_t*>(node);
    if (fields[0xc1] != abShow) {
        fields[0xc1] = abShow;
        if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && !*reinterpret_cast<void**>(fields + 0x58))
            GridCellArray_ShowLandBorders(*reinterpret_cast<void**>(fields + 0x18));
    }
}
}   // namespace ns_TES_ShowLandBorders

// @f4 0x1400f9930  shared/fileio/TES.cpp:6957
namespace ns_TES_ShowCellNode {
struct NiNode;
struct NiDispatch {
    void* methods[45];
    void (*setAppCulled)(NiNode*, bool);
};
struct ChildArray {
    NiNode** data;
    unsigned short capacity, size, growBy;
};
struct NiNode {
    NiDispatch* methods;
    char pad0[0x8];
    const char* name;
    char pad1[0x110];
    ChildArray children;
    void SetAppCulled(bool culled) { methods->setAppCulled(this, culled); }
};

class TESObjectLAND;
class TESObjectCELL {
public:
    char pad0[0x40];
    unsigned short cellFlags;
    bool testFlag() const { return ((cellFlags >> 1) & 1) != 0; }
};
struct GridCell { TESObjectCELL* pCell; };
class GridCellArray {};
class TESWaterSystem;
class TESWorldSpace;

extern NiNode* TESWaterSystem_GetWaterRoot(TESWaterSystem* self);
extern TESObjectCELL* TESWorldSpace_GetSkyCell(TESWorldSpace* self);
extern NiNode* TESObjectCELL_Get3D(TESObjectCELL const* self);
extern void TESObjectCELL_CullChildrenOfMultibounds(TESObjectCELL* self, bool abCull, int aeAsProxyForNode);
extern TESObjectLAND* TESObjectCELL_GetLand(TESObjectCELL* self);
extern void TESObjectLAND_UpdateCullState(TESObjectLAND* self);
extern GridCell* GridCellArray_Get(GridCellArray const* self, unsigned int aiX, unsigned int aiY);
extern FixedString* BSFixedString_ctor_char(FixedString*, const char*);
extern void BSFixedString_dtor(FixedString*);

class TES {
public:
    void* eventSinks[2];
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    void *pObjRoot, *pLODLandRoot, *pObjLODWaterRoot, *pObjLight, *pObjFog;
    int iCurrentGridX, iCurrentGridY, iCurrentQueuedX, iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    char pad0[0x38];
    char pad1[0x30];
    TESWorldSpace* pWorldSpace;
    void ShowCellNode(int aiNode, bool abShow, bool abActiveCellsOnly);
};

extern TES* tes_2;
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern unsigned TESObjectCELL_iNodeCullFlags;
extern int iInteriorBufferSize_uValue_str, iExteriorBufferSize_uValue_str;
extern unsigned uGridsToLoad_uValue_str;

static __forceinline void ShowNode(TESObjectCELL* cell, int aiNode, bool abShow)
{
    switch (aiNode) {
    case 2:
        if (TESObjectCELL_GetLand(cell))
            TESObjectLAND_UpdateCullState(TESObjectCELL_GetLand(cell));
        break;
    case 0: case 1: case 3: case 4: case 5: case 7: case 8: {
        NiNode* root = TESObjectCELL_Get3D(cell);
        if (root && (unsigned)aiNode < root->children.size) {
            NiNode* node = root->children.data[(unsigned)aiNode];
            if (node)
                node->SetAppCulled(!abShow);
        }
        TESObjectCELL_CullChildrenOfMultibounds(cell, !abShow, aiNode);
        break;
    }
    case 6: {
        NiNode* root = TESObjectCELL_Get3D(cell);
        if (root && 6 < root->children.size) {
            NiNode* multi = root->children.data[6];
            if (multi) {
                multi->SetAppCulled(false);
                for (unsigned i = 0; i < multi->children.size; ++i) {
                    NiNode* child = multi->children.data[i];
                    if (child) {
                        FixedString name;
                        bool other = child->name != BSFixedString_ctor_char(&name, "Shared Portal Geometry")->data;
                        BSFixedString_dtor(&name);
                        if (other)
                            child->SetAppCulled(!abShow);
                    }
                }
            }
        }
        break;
    }
    }
}

// src: PC_PDB_2019 0x1400f9930
void TES::ShowCellNode(int aiNode, bool abShow, bool abActiveCellsOnly)
{
    if (!abShow)
        TESObjectCELL_iNodeCullFlags |= 1u << aiNode;
    else
        TESObjectCELL_iNodeCullFlags &= ~(1u << aiNode);

    if (aiNode == 11) {
        TESObjectCELL* interior = tes_2->pInteriorCell;
        if (interior && interior->testFlag())
            return;
        TESWaterSystem_GetWaterRoot(BSTSingletonSDMBase_pinstanceS_TESWaterSystem)->SetAppCulled(!abShow);
        return;
    }

    if (pWorldSpace) {
        TESObjectCELL* sky = TESWorldSpace_GetSkyCell(pWorldSpace);
        if (sky) {
            NiNode* root = TESObjectCELL_Get3D(sky);
            if (root && (unsigned)aiNode < root->children.size) {
                NiNode* node = root->children.data[(unsigned)aiNode];
                if (node)
                    node->SetAppCulled(!abShow);
            }
            TESObjectCELL_CullChildrenOfMultibounds(sky, !abShow, aiNode);
        }
    }

    int count = abActiveCellsOnly ? 0 : iInteriorBufferSize_uValue_str;
    for (int i = -1; i < count; ++i) {
        TESObjectCELL* cell = (i == -1) ? pInteriorCell : pInteriorBuffer[i];
        if (cell)
            ShowNode(cell, aiNode, abShow);
    }

    if (!abActiveCellsOnly) {
        for (int i = 0; i < iExteriorBufferSize_uValue_str; ++i) {
            TESObjectCELL* cell = pExteriorBuffer[i];
            if (cell)
                ShowNode(cell, aiNode, abShow);
        }
    } else {
        for (unsigned x = 0; x < uGridsToLoad_uValue_str; ++x) {
            for (unsigned y = 0; y < uGridsToLoad_uValue_str; ++y) {
                TESObjectCELL* cell = GridCellArray_Get(tes_2->pGridCellA, x, y)->pCell;
                if (cell)
                    ShowNode(cell, aiNode, abShow);
            }
        }
    }
}
}   // namespace ns_TES_ShowCellNode

// @f4 0x1400f9fe0  shared/fileio/TES.cpp:7207
namespace ns_TES_GetLandHeight {
class TESObjectLAND;

class TESObjectCELL
{
public:
	TESObjectLAND* GetLand(void);

	unsigned int unk00;
	unsigned int unk04;
	unsigned int unk08;
	unsigned int unk0C;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned int unk18;
	unsigned int unk1C;
	unsigned int unk20;
	unsigned int unk24;
	unsigned int unk28;
	unsigned int unk2C;
	unsigned int GrassCreateLock_OwningThread;
	unsigned int GrassCreateLock_uiLockCount;
	unsigned int GrassTaskLock_OwningThread;
	unsigned int GrassTaskLock_uiLockCount;
	unsigned int unk40;
	unsigned char cellState;
};

class TES
{
public:
	TESObjectCELL* GetGridCellCell(int iX, int iY);
	bool GetLandHeight(const NiPoint3& acoord, float& afHeight);
};

class TESObjectLAND
{
public:
	bool GetLandHeight(const NiPoint3& acoord, float& afHeight);
};

// src: PC_PDB_2019 0x1400f9fe0
bool TES::GetLandHeight(const NiPoint3& acoord, float& afHeight)
{
	float fX = (float)(int)acoord.x;
	float fFracX = acoord.x - fX;
	fX = (fFracX >= 0.0f) ? fX : fX - 1.0f;
	int iX = (int)fX >> 12;

	float fY = (float)(int)acoord.y;
	float fFracY = acoord.y - fY;
	fY = (fFracY >= 0.0f) ? fY : fY - 1.0f;
	int iY = (int)fY >> 12;

	afHeight = -2048.0f;

	TESObjectCELL* pCell = GetGridCellCell(iX, iY);
	if (pCell)
	{
		unsigned int state = pCell->cellState;
		if (state >= 3 && state <= 8)
			return pCell->GetLand()->GetLandHeight(acoord, afHeight);
	}
	return false;
}
}   // namespace ns_TES_GetLandHeight

// @f4 0x1400fb020  shared/fileio/TES.cpp:7465
namespace ns_TES_InitModelsToLoad {
class TESObjectCELL;
class TESWorldSpace;
struct GridCell;

// src: PC_PDB_2019 (GridCellArray)
class GridCellArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
    bool GetAttached(unsigned int auiX, unsigned int auiY) const;
};

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESObjectCELL* LoadCell(int aiX, int aiY);
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    TESObjectCELL* GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace* apWorldSpace, bool abLoad);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern SettingT<INIPrefSettingCollection> uGridsToLoad;

// src: PC_PDB_2019 (MODEL_COUNT_TYPE)
enum MODEL_COUNT_TYPE
{
    MODEL_COUNT_ATTACHED,
    MODEL_COUNT_GRID
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);

    char pad00[0x18];
    GridCellArray* pGridCellA;
    char pad20[0x28];
    int iCurrentGridX;
    int iCurrentGridY;
    char pad50[0x88];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 0x1400fb020
void TES::InitModelsToLoad(MODEL_COUNT_TYPE aeType)
{
    short sGridSize = static_cast<short>(uGridsToLoad.uValue.u);
    short sStartX = static_cast<short>(iCurrentGridX) - static_cast<short>(uGridsToLoad.uValue.u >> 1);
    short sStartY = static_cast<short>(iCurrentGridY) - static_cast<short>(uGridsToLoad.uValue.u >> 1);
    for (short sX = 0; sX < sGridSize; ++sX)
    {
        for (short sY = 0; sY < sGridSize; ++sY)
        {
            switch (aeType)
            {
            case MODEL_COUNT_ATTACHED:
                if (pGridCellA->GetAttached(sX, sY))
                    continue;
                break;
            case MODEL_COUNT_GRID:
                if (pGridCellA->Get(sX, sY))
                    continue;
                break;
            }
            if (pWorldSpace && !pWorldSpace->LoadCell(sStartX + sX, sStartY + sY))
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetCellFromCellCoord(sStartX + sX, sStartY + sY, pWorldSpace, true);
        }
    }
}
}   // namespace ns_TES_InitModelsToLoad

// @f4 0x1400fb180  shared/fileio/TES.cpp:7518
namespace ns_TES_ShowLoadingMenu {
extern __declspec(thread) unsigned int etMemContextS;

struct BGSLocation;
struct BSFixedString { char data[16]; };
enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_UPDATE = 0, UI_MESSAGE_TYPE_SHOW = 1 };
struct LoadingEvent { unsigned char flag; };

extern bool TES_bLoadingMenuOpen;                       // TES::bLoadingMenuOpen
extern bool TES_bLoadingMenuDisabled;                       // TES::bLoadingMenuDisabled
extern bool BGSTerrainManager_bLoadScreen;                       // BGSTerrainManager::bLoadScreen
extern bool BSGraphics_gState_ImmediateTextureLoads;                       // ImmediateTextureLoads
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                      // UI instance
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;                      // UIMessageQueue instance
extern void* BSTSingletonSDMBase_pinstanceS_SubtitleManager;                      // SubtitleManager instance
extern void* ImageSpaceManager_pInstance;                      // ImageSpaceManager instance

extern "C" void Sky_StopPlayingAllWeatherSounds(void* apSky);
extern "C" void Rumble_PauseRumble();
extern "C" void SubtitleManager_KillSubtitles(void* apManager);
extern "C" void UI_CloseAllMenus(void* apUI);
extern "C" void SendUIMessage_ShowFaderMenu(bool aFade, bool aImmediate, float aTime, bool aSkip, float aDelay, void* apDone, bool aHold, unsigned int aFlags);
extern "C" BSFixedString const& InterfaceStrings_QLoadingMenu();
extern "C" void UIMessageQueue_AddMessage(void* apQueue, BSFixedString const& arText, UI_MESSAGE_TYPE aType);
extern "C" void UI_ProcessMessages(void* apUI);
extern "C" void JobListManager_SetLoading(bool aLoading);
extern "C" void ImageSpaceManager_SetUnderwaterBaseData(void* apManager, void* apData);
extern "C" void AppResourceCaching_Pause();
extern "C" void* LoadingStatusChanged_QEventSource();
extern "C" void BSTEventSource_LoadingStatusChanged_Event_Notify(void* apSource, LoadingEvent const& arEvent);
extern "C" BSFixedString const& InterfaceStrings_QLoadingMenuNewLocation();
extern "C" void SendLoadingMenuMessage(UI_MESSAGE_TYPE aType, BSFixedString const& arText, BGSLocation* apLocation, bool aInterior);

class Sky;
class TES {
    unsigned char before[0x98];
public:
    Sky* pSky;                                  // 0x98
private:
    unsigned char between[0x25];
public:
    bool bRunningCellTests;                      // 0xc5
    bool bRunningCellTests2;                     // 0xc6
private:
    unsigned char after[0x139];
public:
    // src: PC_PDB_2019 0x1400fb180
    void ShowLoadingMenu(BGSLocation* apLoadLocation, bool aLoadingToInterior, bool aSimpleView);
};

extern TES* tes_2;                       // tes

struct TagScope {
    unsigned int saved;
    TagScope() : saved(etMemContextS) { etMemContextS = 0x42; }
    ~TagScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x1400fb180
void TES::ShowLoadingMenu(BGSLocation* apLoadLocation, bool aLoadingToInterior, bool aSimpleView)
{
    if (!TES_bLoadingMenuOpen) {
        if (!TES_bLoadingMenuDisabled) {
            TES* tes = tes_2;
            if (!tes || (!tes->bRunningCellTests && !tes->bRunningCellTests2)) {
                BGSTerrainManager_bLoadScreen = true;
                if (tes && tes->pSky)
                    Sky_StopPlayingAllWeatherSounds(tes->pSky);
                Rumble_PauseRumble();
                SubtitleManager_KillSubtitles(BSTSingletonSDMBase_pinstanceS_SubtitleManager);
                {
                    TagScope scope;
                    UI_CloseAllMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
                    SendUIMessage_ShowFaderMenu(false, true, 0.0f, true, 0.0f, nullptr, true, 0);
                    void* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                    BSFixedString const& loadingText = InterfaceStrings_QLoadingMenu();
                    UIMessageQueue_AddMessage(queue, loadingText, UI_MESSAGE_TYPE_SHOW);
                }
                UI_ProcessMessages(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
                JobListManager_SetLoading(true);
                TES_bLoadingMenuOpen = true;
                BSGraphics_gState_ImmediateTextureLoads = true;
                ImageSpaceManager_SetUnderwaterBaseData(ImageSpaceManager_pInstance, nullptr);
                AppResourceCaching_Pause();
            }
        } else {
            int savedTag = etMemContextS;
            etMemContextS = 0x42;
            UI_CloseAllMenus(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
            etMemContextS = savedTag;
        }
    }

    LoadingEvent event;
    event.flag = true;
    BSTEventSource_LoadingStatusChanged_Event_Notify(LoadingStatusChanged_QEventSource(), event);
    if (!aSimpleView) {
        BSFixedString const& text = InterfaceStrings_QLoadingMenuNewLocation();
        SendLoadingMenuMessage(UI_MESSAGE_TYPE_UPDATE, text, apLoadLocation, aLoadingToInterior);
    }
}
}   // namespace ns_TES_ShowLoadingMenu

// @f4 0x1400fb770  shared/fileio/TES.cpp:1110
namespace ns_TES_CullMarkers {
class TES;
class TESObjectCELL;
class TESWorldSpace;
class NiNode;
class NiAVObject;

struct GridCell {
    TESObjectCELL* pCell;  // 0x00
};

class GridCellArray {
public:
    GridCell* Get(unsigned int x, unsigned int y) const;
};

class TESFileArray;
class TESObjectCELL {
public:
    void* unk00;      // 0x00
    TESFileArray* SourceFiles_pArray;      // 0x08
    void* unk10;      // 0x10
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    void* strFullName_StringData_pData;      // 0x28
    void* unk30;      // 0x30
    void* unk38;      // 0x38
    uint32_t unk40;   // 0x40
    uint8_t cCellState;    // 0x44
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

class NiUpdateData {
public:
    float fTime;       // 0x00
    uint32_t unk04;    // 0x04
    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t Flags;    // 0x10
    uint32_t RenderObjects;    // 0x14
    uint32_t uiFlags;  // 0x18
};

class NiAVObject {
public:
    void Update(NiUpdateData& updateData);
};

class NiNode : public NiAVObject {
};

struct SetCullMarkersMultiBoundFunctor {
    TESObjectCELL* pCell;  // 0x00
    bool abDohide;         // 0x08
};

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern unsigned int uGridsToLoad_uValue_str;
extern class TES* tes_2;
extern TESObjectCELL* pBoundMarker;
extern void TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor(TESObjectCELL* pCell, SetCullMarkersMultiBoundFunctor* pFunctor);
extern void SetCullCellMarkers(TESObjectCELL* pCell, bool abDohide);
}

class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class TES {
public:
    void CullMarkers(bool abDohide);

    void* unk00;                             // 0x00
    void* unk08;                             // 0x08
    void* pGridDistantA;                     // 0x10
    GridCellArray* pGridCellA;               // 0x18
    NiNode* pObjRoot;                        // 0x20
    NiNode* pLODLandRoot;                      // 0x28
    NiNode* pObjLODWaterRoot;                  // 0x30
    NiDirectionalLight* pObjLight;                         // 0x38
    NiFogProperty* pObjFog;                           // 0x40
    int iCurrentGridX;                       // 0x48
    int iCurrentGridY;                       // 0x4C
    int iCurrentQueuedX;                     // 0x50
    int iCurrentQueuedY;                     // 0x54
    TESObjectCELL* pInteriorCell;            // 0x58
    TESObjectCELL** pInteriorBuffer;         // 0x60
    TESObjectCELL** pExteriorBuffer;         // 0x68
    unsigned int iTempInteriorBufferSize;    // 0x70
    unsigned int iTempExteriorBufferSize;    // 0x74
    int iSaveGridX;                          // 0x78
    int iSaveGridY;                          // 0x7C
    void* pfnTACCallbackFunc;                // 0x80
    void* pTACCallbackData;                  // 0x88
    TESRegion* pTACRegionFilter;                  // 0x90
    Sky* pSky;                              // 0x98
    uint64_t listActiveImageSpaceModifiers0; // 0xA0
    uint64_t listActiveImageSpaceModifiers1; // 0xA8
    unsigned int iTotalToLoad;               // 0xB0
    unsigned int iLoaded;                    // 0xB4
    uint64_t CellCaptureStartTime;           // 0xB8
    bool bDisablePercentageUpdate;           // 0xC0
    bool bShowLANDborders;                   // 0xC1
    bool bFadeWhenLoading;                   // 0xC2
    bool bForceUpdateMultiBoundExterior;     // 0xC3
    bool bCollisionBoxes;                    // 0xC4
    bool bRunningCellTests;                  // 0xC5
    bool bRunningCellTests2;                 // 0xC6
    bool bRunningGraphicsTests;              // 0xC7
    bool bRunningCellListGraphicsTests;      // 0xC8
    bool bRunningSubmergedObjectTest;        // 0xC9
    bool bAllowUnusedPurge;                  // 0xCA
    float fCell_delta_x;                     // 0xCC
    float fCell_delta_y;                     // 0xD0
    uint32_t unkD4;                          // 0xD4
    TESWorldSpace* pWorldSpace;              // 0xD8
};

// src: PC_PDB_2019 0x1400fb770
void TES::CullMarkers(bool abDohide)
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        return;

    for (unsigned int i = 0; i < uGridsToLoad_uValue_str; ++i) {
        for (unsigned int j = 0; j < uGridsToLoad_uValue_str; ++j) {
            TESObjectCELL* pCell = pGridCellA->Get(i, j)->pCell;
            if (pCell && pCell->cCellState == 8)
                SetCullCellMarkers(pCell, abDohide);
        }
    }

    if (tes_2->pInteriorCell)
        SetCullCellMarkers(tes_2->pInteriorCell, abDohide);

    if (tes_2->pWorldSpace) {
        TESObjectCELL* pSkyCell = tes_2->pWorldSpace->GetSkyCell();
        if (pSkyCell)
            SetCullCellMarkers(pSkyCell, abDohide);
    }

    NiUpdateData UpdateData;
    UpdateData.fTime = 0.0f;
    UpdateData.unk08 = 0;
    UpdateData.unk0c = 0;
    UpdateData.Flags = 0;
    UpdateData.RenderObjects = 0;
    UpdateData.uiFlags = 0;
    pObjRoot->Update(UpdateData);
}
}   // namespace ns_TES_CullMarkers

// @f4 0x1400fb880  shared/fileio/TES.cpp:1149
namespace ns_TES_CullMultibounds {
// src: PC_PDB_2019 0x1400fb880

class TES;
class TESObjectCELL;
class TESWorldSpace;
class NiNode;
class NiAVObject;

struct GridCell {
    TESObjectCELL* pCell;  // 0x00
};

class GridCellArray {
public:
    GridCell* Get(unsigned int x, unsigned int y) const;
};

class TESFileArray;
class TESObjectCELL {
public:
    void* unk00;      // 0x00
    TESFileArray* SourceFiles_pArray;      // 0x08
    void* unk10;      // 0x10
    void* unk18;      // 0x18
    void* unk20;      // 0x20
    void* strFullName_StringData_pData;      // 0x28
    void* unk30;      // 0x30
    void* unk38;      // 0x38
    uint32_t unk40;   // 0x40
    uint8_t cCellState;    // 0x44
};

class TESWorldSpace {
public:
    TESObjectCELL* GetSkyCell();
};

class NiUpdateData {
public:
    float fTime;       // 0x00
    uint32_t unk04;    // 0x04
    uint32_t unk08;    // 0x08
    uint32_t unk0c;    // 0x0C
    uint32_t Flags;    // 0x10
    uint32_t RenderObjects;    // 0x14
    uint32_t uiFlags;  // 0x18
};

class NiAVObject {
public:
    void Update(NiUpdateData& updateData);
};

class NiNode : public NiAVObject {
};

struct SetCullMarkersMultiBoundFunctor {
    TESObjectCELL* pCell;  // 0x00
    bool abDohide;         // 0x08
};

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern unsigned int uGridsToLoad_uValue_str;
extern class TES* tes_2;
extern TESObjectCELL* pBoundMarker;
extern void TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor(TESObjectCELL* pCell, SetCullMarkersMultiBoundFunctor* pFunctor);
}

class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class TES {
public:
    void CullMultibounds(bool abDohide);

    void* unk00;                             // 0x00
    void* unk08;                             // 0x08
    void* pGridDistantA;                     // 0x10
    GridCellArray* pGridCellA;               // 0x18
    NiNode* pObjRoot;                        // 0x20
    NiNode* pLODLandRoot;                      // 0x28
    NiNode* pObjLODWaterRoot;                  // 0x30
    NiDirectionalLight* pObjLight;                         // 0x38
    NiFogProperty* pObjFog;                           // 0x40
    int iCurrentGridX;                       // 0x48
    int iCurrentGridY;                       // 0x4C
    int iCurrentQueuedX;                     // 0x50
    int iCurrentQueuedY;                     // 0x54
    TESObjectCELL* pInteriorCell;            // 0x58
    TESObjectCELL** pInteriorBuffer;         // 0x60
    TESObjectCELL** pExteriorBuffer;         // 0x68
    unsigned int iTempInteriorBufferSize;    // 0x70
    unsigned int iTempExteriorBufferSize;    // 0x74
    int iSaveGridX;                          // 0x78
    int iSaveGridY;                          // 0x7C
    void* pfnTACCallbackFunc;                // 0x80
    void* pTACCallbackData;                  // 0x88
    TESRegion* pTACRegionFilter;                  // 0x90
    Sky* pSky;                              // 0x98
    uint64_t listActiveImageSpaceModifiers0; // 0xA0
    uint64_t listActiveImageSpaceModifiers1; // 0xA8
    unsigned int iTotalToLoad;               // 0xB0
    unsigned int iLoaded;                    // 0xB4
    uint64_t CellCaptureStartTime;           // 0xB8
    bool bDisablePercentageUpdate;           // 0xC0
    bool bShowLANDborders;                   // 0xC1
    bool bFadeWhenLoading;                   // 0xC2
    bool bForceUpdateMultiBoundExterior;     // 0xC3
    bool bCollisionBoxes;                    // 0xC4
    bool bRunningCellTests;                  // 0xC5
    bool bRunningCellTests2;                 // 0xC6
    bool bRunningGraphicsTests;              // 0xC7
    bool bRunningCellListGraphicsTests;      // 0xC8
    bool bRunningSubmergedObjectTest;        // 0xC9
    bool bAllowUnusedPurge;                  // 0xCA
    float fCell_delta_x;                     // 0xCC
    float fCell_delta_y;                     // 0xD0
    uint32_t unkD4;                          // 0xD4
    TESWorldSpace* pWorldSpace;              // 0xD8
};

// src: PC_PDB_2019 0x1400fb880
void TES::CullMultibounds(bool abDohide)
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        return;

    for (unsigned int i = 0; i < uGridsToLoad_uValue_str; ++i) {
        for (unsigned int j = 0; j < uGridsToLoad_uValue_str; ++j) {
            TESObjectCELL* pCell = pGridCellA->Get(i, j)->pCell;
            if (pCell && pCell->cCellState == 8) {
                SetCullMarkersMultiBoundFunctor kFunctor;
                kFunctor.pCell = pBoundMarker;
                kFunctor.abDohide = abDohide;
                TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor(pCell, &kFunctor);
            }
        }
    }

    if (tes_2->pInteriorCell) {
        SetCullMarkersMultiBoundFunctor kFunctor;
        kFunctor.pCell = pBoundMarker;
        kFunctor.abDohide = abDohide;
        TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor(tes_2->pInteriorCell, &kFunctor);
    }

    if (tes_2->pWorldSpace) {
        TESObjectCELL* pSkyCell = tes_2->pWorldSpace->GetSkyCell();
        if (pSkyCell) {
            SetCullMarkersMultiBoundFunctor kFunctor;
            kFunctor.pCell = pBoundMarker;
            kFunctor.abDohide = abDohide;
            TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor(pSkyCell, &kFunctor);
        }
    }

    NiUpdateData UpdateData;
    UpdateData.fTime = 0.0f;
    UpdateData.unk08 = 0;
    UpdateData.unk0c = 0;
    UpdateData.Flags = 0;
    UpdateData.RenderObjects = 0;
    UpdateData.uiFlags = 0;
    pObjRoot->Update(UpdateData);
}
}   // namespace ns_TES_CullMultibounds

// @f4 0x1400fb9d0  shared/fileio/TES.cpp:4382
namespace ns_TES_SortExteriorBuffer {
// src: PC_PDB_2019 0x1400fb9d0
// TES::SortExteriorBuffer: compacts the exterior cell buffer around the queued grid centre.

class TESObjectCELL {
public:
    void GetDataXandY(int& aiX, int& aiY) const;
};
extern "C" void TESObjectCELL_GetDataXandY(TESObjectCELL* apCell, int& aiX, int& aiY);

extern "C" int iExteriorBufferSize_uValue_str;
extern "C" int uGridsToLoad_uValue_str;

class TES {
    unsigned char pad0[0x48];
public:
    int iCurrentGridX;          // 0x48
    int iCurrentGridY;          // 0x4c
    int iCurrentQueuedX;        // 0x50
    int iCurrentQueuedY;        // 0x54
    unsigned char pad58[0x68 - 0x58];
    TESObjectCELL** pExteriorBuffer; // 0x68

    void SortExteriorBuffer();  // src: PC_PDB_2019 0x1400fb9d0
};

void TES::SortExteriorBuffer()
{
    if (iCurrentGridX == iCurrentQueuedX && iCurrentGridY == iCurrentQueuedY)
        return;

    unsigned int dest = 0;
    unsigned int i = (unsigned int)uGridsToLoad_uValue_str;
    int half = (int)(i >> 1);
    i = i * i;
    if (i >= (unsigned int)(iExteriorBufferSize_uValue_str - 1))
        return;

    for (; i < (unsigned int)(iExteriorBufferSize_uValue_str - 1); ++i) {
        TESObjectCELL* cell = pExteriorBuffer[i];
        if (!cell)
            break;
        int icellX, icellY;
        TESObjectCELL_GetDataXandY(cell, icellX, icellY);
        int dx = iCurrentQueuedX - icellX;
        int dy = iCurrentQueuedY - icellY;
        if (dx >= -half && dx <= half && dy >= -half && dy <= half && dest != 0) {
            memmove(&pExteriorBuffer[dest + 1], &pExteriorBuffer[dest], (i - dest) * sizeof(TESObjectCELL*));
            i = dest + 1;
            pExteriorBuffer[dest] = cell;
            dest = 0;
        } else {
            dest = i;
        }
    }
}
}   // namespace ns_TES_SortExteriorBuffer

// @f4 0x1400fbb00  shared/fileio/TES.cpp:4431
namespace ns_TES_MoveToEndOfExteriorBuffer {
extern int32_t iExteriorBufferSize_uValue_str;

class TESObjectCELL
{
public:
    uint8_t unk00[0x44];
    uint8_t cCellState; // 0x44
};

class TES
{
public:
    uint8_t unk00[0x68];
    TESObjectCELL** pExteriorBuffer; // 0x68

    void MoveToEndOfExteriorBuffer(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x1400fbb00
void TES::MoveToEndOfExteriorBuffer(TESObjectCELL* apCell)
{
    if (!apCell)
    {
        return;
    }

    int32_t limit = iExteriorBufferSize_uValue_str - 1;
    for (int32_t i = 0; i < limit; ++i)
    {
        TESObjectCELL* cell = pExteriorBuffer[i];
        if (apCell == cell)
        {
            while (i < limit)
            {
                TESObjectCELL* next = pExteriorBuffer[i + 1];
                if (!next || next->cCellState != 8)
                {
                    break;
                }
                pExteriorBuffer[i] = next;
                ++i;
            }
            pExteriorBuffer[i] = apCell;
            return;
        }
        if (!cell)
        {
            return;
        }
    }
}
}   // namespace ns_TES_MoveToEndOfExteriorBuffer

// @f4 0x1400fbba0  shared/fileio/TES.cpp:4513
namespace ns_TES_RemoveCellFromExteriorBuffer {
class TESObjectCELL;
class GridCellArray;
struct TES {
    char pad_00[0x18];
    GridCellArray* pGridCellA;
    char pad_20[0x48];
    void** pExteriorBuffer;
    void RemoveCellFromExteriorBuffer(TESObjectCELL* item, bool notify);
};

extern uint32_t iExteriorBufferSize_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BSTArrayHeapAllocator PreloadedExtCellA;
extern BSTArrayBase PreloadedExtCellA_iSize;

void GridCellArray_ClearItemForCell(void* handler);
void TESDataHandler_UnloadCell_TESObjectCELL(void* registry, void* item);

void TES::RemoveCellFromExteriorBuffer(TESObjectCELL* apCell, bool abUnload)
{
    bool removed = false;
    uint32_t index = 0;
    for (uint32_t count = iExteriorBufferSize_uValue_str; index < count; ++index) {
        if (apCell == pExteriorBuffer[index]) {
            GridCellArray_ClearItemForCell(pGridCellA);
            if (abUnload) {
                TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apCell);
            }
            pExteriorBuffer[index] = 0;
            removed = true;
            while (index < iExteriorBufferSize_uValue_str - 1) {
                pExteriorBuffer[index] = pExteriorBuffer[index + 1];
                ++index;
            }
            pExteriorBuffer[iExteriorBufferSize_uValue_str - 1] = 0;
            break;
        }
    }

    uint32_t found = 0xFFFFFFFF;
    if (PreloadedExtCellA_iSize.size != 0) {
        void** slot = static_cast<void**>(PreloadedExtCellA.data);
        for (uint32_t i = 0; i < PreloadedExtCellA_iSize.size && found == 0xFFFFFFFF; ++i, ++slot) {
            if (*slot == apCell) {
                found = i;
            }
        }
        if (found != 0xFFFFFFFF) {
            uint32_t count = 1;
            uint32_t tail = PreloadedExtCellA_iSize.size - found - 1;
            if (tail < count) {
                count = tail;
            }
            PreloadedExtCellA_iSize.MoveItems(PreloadedExtCellA.data, found, PreloadedExtCellA_iSize.size - count, count, sizeof(void*));
            --PreloadedExtCellA_iSize.size;
            if (!removed && abUnload) {
                TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apCell);
            }
        }
    }
}
}   // namespace ns_TES_RemoveCellFromExteriorBuffer

// @f4 0x1400fbd00  shared/fileio/TES.cpp:4557
namespace ns_TES_RemoveCellFromInteriorBuffer {
class TESObjectCELL {
public:
    uint8_t unk00[0x10];
    uint32_t bit0 : 1;
    uint32_t bit1 : 1;
    uint32_t bit2 : 1;
    uint32_t bit3 : 1;
    uint32_t bit4 : 1;

    bool IsInterior() const {
        return bit4 != 0;
    }
};

struct InteriorCellArray {
    TESObjectCELL** data;
    uint32_t capacity;
    uint32_t pad0C;
    BSTArrayBase base;
};

extern InteriorCellArray TransitionCellA;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint32_t iInteriorBufferSize_uValue_str;

extern "C" void TESDataHandler_UnloadCell_TESObjectCELL(void* mgr, TESObjectCELL* cell);

class TES {
public:
    uint8_t unk00[0x60];
    TESObjectCELL** exteriorCells;

    void RemoveCellFromInteriorBuffer(TESObjectCELL* pCell);
};

void TES::RemoveCellFromInteriorBuffer(TESObjectCELL* apCell) {
    if (apCell && apCell->IsInterior()) {
        uint32_t count = TransitionCellA.base.size;
        int idx = -1;
        for (uint32_t i = 0; i < count && idx == -1; ++i) {
            if (TransitionCellA.data[i] == apCell) {
                idx = static_cast<int>(i);
            }
        }
        if (idx != -1) {
            uint32_t c = 1;
            uint32_t rem = count - static_cast<uint32_t>(idx) - 1;
            if (rem < c) {
                c = rem;
            }
            TransitionCellA.base.MoveItems(TransitionCellA.data, static_cast<uint32_t>(idx), count - c, c, sizeof(TESObjectCELL*));
            --TransitionCellA.base.size;
            TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apCell);
        }
        return;
    }

    uint32_t extCount = iInteriorBufferSize_uValue_str;
    uint32_t i = 0;
    for (; i < extCount; ++i) {
        if (apCell == exteriorCells[i]) {
            TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apCell);
            exteriorCells[i] = nullptr;
            extCount = iInteriorBufferSize_uValue_str;
            break;
        }
    }

    for (; i < extCount - 1; ++i) {
        exteriorCells[i] = exteriorCells[i + 1];
        extCount = iInteriorBufferSize_uValue_str;
    }
    exteriorCells[extCount - 1] = nullptr;
}
}   // namespace ns_TES_RemoveCellFromInteriorBuffer

// @f4 0x1400fbe70  shared/fileio/TES.cpp:7844
namespace ns_TES_Pick {
class Entry;
class Arg;

class GridCellArray;
class TES
{
public:
    Entry* entry000;
    uint8_t unknown008[0x10];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x38];
    Entry* pInteriorCell;
public:
    Entry* Pick(Arg* context);
};

extern uint32_t uGridsToLoad_uValue_str;

Entry* TESObjectCELL_Pick(Entry* entry, Arg* context);
TES* GridCellArray_Get(void* source, uint32_t value, uint32_t value2);

Entry* TES::Pick(Arg* arResult)
{
    Entry* entry = pInteriorCell;
    if (!entry)
    {
        uint32_t value = uGridsToLoad_uValue_str >> 1;
        TES* found = GridCellArray_Get(pGridCellA, value, value);
        entry = found->entry000;
        if (!entry)
            return nullptr;
    }
    return TESObjectCELL_Pick(entry, arResult);
}
}   // namespace ns_TES_Pick

// @f4 0x1400fbec0  shared/fileio/TES.cpp:7855
namespace ns_TES_Pick_bool {
class Entry;
class Arg;

class GridCellArray;
class TES
{
public:
    Entry* entry000;
    uint8_t unknown008[0x10];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x38];
    Entry* pInteriorCell;
public:
    Entry* Pick(Arg* context);
};

extern uint32_t uGridsToLoad_uValue_str;

Entry* TESObjectCELL_Pick(Entry* entry, Arg* context);
TES* GridCellArray_Get(void* source, uint32_t value, uint32_t value2);

Entry* TES::Pick(Arg* arResult)
{
    Entry* entry = pInteriorCell;
    if (!entry)
    {
        uint32_t value = uGridsToLoad_uValue_str >> 1;
        TES* found = GridCellArray_Get(pGridCellA, value, value);
        entry = found->entry000;
        if (!entry)
            return nullptr;
    }
    return TESObjectCELL_Pick(entry, arResult);
}
}   // namespace ns_TES_Pick_bool

// @f4 0x1400fbf10  shared/fileio/TES.cpp:7876
namespace ns_TES_GetMapNameForLocation {
struct TESWorldSpace;

struct NiPoint3
{
    float x;
    float y;
    float z;
};

extern uint32_t BGSLocalizedString_QEmptyString_local_static_guard;
extern char str_empty[];
extern uint8_t BGSLocalizedString_QEmptyString_empty[];
extern uintptr_t atexit_BGSLocalizedString_QEmptyString_empty;
void BGSLocalizedString_ctor_char(void*, void*);
extern "C" int atexit(void (*)(void));
const void* TESWorldSpace_GetMapNameForLocation(const TESWorldSpace*, const NiPoint3&);

class TES
{
public:
    const void* TES_GetMapNameForLocation(const NiPoint3& arWorldLoc, TESWorldSpace* apWorldSpace) const;
    uint8_t pad0[0xd8];
    TESWorldSpace* pWorldSpace;
};

const void* TES::TES_GetMapNameForLocation(const NiPoint3& arWorldLoc, TESWorldSpace* apWorldSpace) const
{
    TESWorldSpace* space = apWorldSpace ? apWorldSpace : pWorldSpace;
    if (space != nullptr)
        return TESWorldSpace_GetMapNameForLocation(space, arWorldLoc);
    if (!(BGSLocalizedString_QEmptyString_local_static_guard & 1)) {
        BGSLocalizedString_QEmptyString_local_static_guard |= 1;
        BGSLocalizedString_ctor_char(BGSLocalizedString_QEmptyString_empty, str_empty);
        atexit((void (*)())&atexit_BGSLocalizedString_QEmptyString_empty);
    }
    return BGSLocalizedString_QEmptyString_empty;
}
}   // namespace ns_TES_GetMapNameForLocation

// @f4 0x1400fbf80  shared/fileio/TES.cpp:6826
namespace ns_TES_ToggleCollision {
extern "C" void* tes_2;
extern "C" void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
extern "C" uint8_t TES_bCollisionDisable;
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);

extern "C" void TES_ToggleCollision()
{
    uint8_t bl = (TES_bCollisionDisable == 0) ? 1 : 0;
    TES_bCollisionDisable = bl;
    void* rax = tes_2;
    void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x58);
    if (rcx != nullptr) {
        rcx = TESObjectCELL_GetbhkWorld(rcx);
    } else {
        void* p = BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
        rcx = *reinterpret_cast<void**>(p);
    }
    if (rcx != nullptr) {
        uint8_t al = (bl == 0) ? 1 : 0;
        *(reinterpret_cast<uint8_t*>(rcx) + 0x172) = al;
    }
}
}   // namespace ns_TES_ToggleCollision

// @f4 0x1400fbfe0  shared/fileio/TES.cpp:6897
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void* tes_2;
extern "C" void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;

extern "C" void TES_SetCollisionState(void* self, uint8_t flag)
{
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tes_2) + 0x58);
    void* world;
    if (cell != nullptr) {
        world = TESObjectCELL_GetbhkWorld(cell);
    } else {
        world = *reinterpret_cast<void**>(BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS);
    }
    if (world != nullptr) {
        *(reinterpret_cast<uint8_t*>(world) + 0x172) = (flag == 0);
    }
}

// @f4 0x1400fc030  shared/fileio/TES.cpp:8063
namespace ns_TES_ClearPersistentRef3DInLoadedCells {
struct SlotObject;

// Owner of two fixed-size pointer tables whose lengths are global counts.
struct TES
{
    uint8_t headerData[0x60];
    SlotObject** pInteriorBuffer;  // 0x60
    SlotObject** pExteriorBuffer;   // 0x68
    void ClearPersistentRef3DInLoadedCells();
};

extern uint32_t iExteriorBufferSize_uValue_str;
extern uint32_t iInteriorBufferSize_uValue_str;

void TESObjectCELL_ClearPersistentRef3D(SlotObject* object);

// Runs the per-object update over every filled slot of both tables.
void TES::ClearPersistentRef3DInLoadedCells()
{
    for (uint32_t i = 0; i < iExteriorBufferSize_uValue_str; ++i)
    {
        if (pExteriorBuffer[i])
            TESObjectCELL_ClearPersistentRef3D(pExteriorBuffer[i]);
    }
    for (uint32_t i = 0; i < iInteriorBufferSize_uValue_str; ++i)
    {
        if (pInteriorBuffer[i])
            TESObjectCELL_ClearPersistentRef3D(pInteriorBuffer[i]);
    }
}
}   // namespace ns_TES_ClearPersistentRef3DInLoadedCells

// @f4 0x1400fc0d0  shared/fileio/TES.cpp:8085
namespace ns_TES_PreloadWorld {
class BGSTerrainManager;
class GridDistantArray;
class ImageSpaceModifierInstance;
class NiDirectionalLight;
class NiFogProperty;
class NiNode;
class Sky;
class TESClimate;
class TESObjectCELL;
class TESRegion;
struct PositionPlayerEvent;

namespace BSResource {
namespace Archive2 {
struct StreamOpenedEvent;
}
}

// src: reasoned declarations for the event bases recorded in the TES layout
enum BSEventNotifyControl : int;
template <class T>
class BSTEventSource;
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};

template <class T>
class NiPointer {
    T* pointer;
};

// src: PC_PDB_2019 (form component names and world-space base classes)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
    struct SourceFiles;

    SourceFiles* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class TESFullName : public BaseFormComponent {
    const char* fullName;
};

class TESTexture : public BaseFormComponent {
    const char* textureName;
};

// src: reasoned scatter table layout for the world-space cell map
struct BSTDefaultScatterTable;
template <class Key, class Value, class Table>
class BSTHashMap {
    struct Entry;
    struct EntryStorage {
        void* allocationContext;
        Entry* entries;
    };

    void* tableContext;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    EntryStorage allocator;
};

// src: PC_PDB_2019 (world-space layout and member declarations)
class TESWorldSpace : public TESForm, public TESFullName, public TESTexture {
public:
    void ClearPortalGraph();
    TESObjectCELL* GetSkyCell();

    enum : unsigned char { kFixedCenter = 0x40 }; // src: reasoned name for the fixed center flag
    struct ShortPoint {
        short x;
        short y;
    };

    BSTHashMap<int, TESObjectCELL*, BSTDefaultScatterTable> CellMap;
    TESObjectCELL* pPersistentCell;
    BGSTerrainManager* pTerrainManager;
    TESClimate* pClimate;
    unsigned char cFlags;
    unsigned short sParentUseFlags;
    unsigned char cWorldFlags;
    ShortPoint FixedCenter;
};

// src: PC_PDB_2019 (virtual method names and grid interface)
class GridArray {
public:
    virtual ~GridArray();
    virtual void KillAll();
    virtual void Detach(unsigned int x, unsigned int y);
    virtual bool SetCenter(int x, int y);

    int centerX; // src: reasoned name for the grid center coordinate
    int centerY; // src: reasoned name for the grid center coordinate
};

class GridCellArray : public GridArray {
public:
    bool HasAllCellsLoaded() const;
    void EnableQueuedCellAttachDetach(bool enable);
};

// src: PC_PDB_2019 (member declarations)
class TESObjectCELL {
public:
    bool IsRefListLocked();
    void QueueReferences(bool immediate);
};

class TESDataHandler {
public:
    void UnloadCell(TESObjectCELL* cell);
};

// src: reasoned name for the task priority used when preloading cells
enum IO_TASK_PRIORITY { kCellPreloadPriority = 5 };

// src: PC_PDB_2019 (member declaration)
class ExteriorCellLoader {
public:
    void QueueCellLoad(TESObjectCELL* cell, TESWorldSpace* world, short x, short y,
        bool preload, IO_TASK_PRIORITY priority, bool singleCell);
};

// src: PC_PDB_2019 (TES layout and member declarations)
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent> {
public:
    void PreloadWorld(TESWorldSpace* apWorld, int aiCellX, int aiCellY, bool abBufferSingleCell);

protected:
    unsigned int FreeExteriorBuffer(bool freeAll, TESWorldSpace* world);

private:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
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
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void (*pfnTACCallbackFunc)();
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned __int64 CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;
};

extern SettingT<INISettingCollection> iInteriorBufferSize; // src: PC_PDB_2019
extern SettingT<INIPrefSettingCollection> uGridsToLoad; // src: PC_PDB_2019
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern ExteriorCellLoader* pExteriorCellLoader;
void TES_SetWorldSpace(TES* tes, TESWorldSpace* world, bool clear);
void TESObjectLAND_ClearLandShaderBuffers();

// src: PC_PDB_2019 0x1400fc0d0
void TES::PreloadWorld(TESWorldSpace* apWorld, int aiCellX, int aiCellY, bool abBufferSingleCell)
{
    if (!apWorld)
        return;

    if (abBufferSingleCell) {
        pExteriorCellLoader->QueueCellLoad(nullptr, apWorld, static_cast<short>(aiCellX),
            static_cast<short>(aiCellY), true, kCellPreloadPriority, true);
        return;
    }

    if (!pInteriorCell)
        return;

    bool changedWorld = false;
    if (pWorldSpace != apWorld) {
        if (pWorldSpace) {
            pWorldSpace->ClearPortalGraph();
            if (pInteriorCell && BSTSingletonSDMBase_pinstanceS_TESDataHandler) {
                GridCellArray* grid = pGridCellA;
                grid->EnableQueuedCellAttachDetach(false);
                pGridCellA->KillAll();
                TESObjectLAND_ClearLandShaderBuffers();
                grid->EnableQueuedCellAttachDetach(true);
            }
            FreeExteriorBuffer(true, nullptr);
            for (unsigned int index = 0; index < iInteriorBufferSize.uValue.u; ++index) {
                TESObjectCELL* cell = pInteriorBuffer[index];
                if (cell && (!pInteriorCell || cell != pInteriorCell) && !cell->IsRefListLocked()) {
                    BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pInteriorBuffer[index]);
                    pInteriorBuffer[index] = nullptr;
                }
            }
            bFadeWhenLoading = true;
        }

        TES_SetWorldSpace(this, apWorld, false);
        changedWorld = true;
        TESObjectCELL* skyCell = apWorld->GetSkyCell();
        if (skyCell)
            skyCell->QueueReferences(false);
    }

    if (apWorld->cFlags & TESWorldSpace::kFixedCenter) {
        aiCellX = apWorld->FixedCenter.x;
        aiCellY = apWorld->FixedCenter.y;
    }

    if (changedWorld || pGridCellA->centerX != aiCellX || pGridCellA->centerY != aiCellY ||
        !pGridCellA->HasAllCellsLoaded()) {
        pGridCellA->SetCenter(aiCellX, aiCellY);
        iSaveGridX = aiCellX;
        iSaveGridY = aiCellY;
        iCurrentQueuedX = aiCellX;
        iCurrentQueuedY = aiCellY;

        short radius = static_cast<short>(uGridsToLoad.uValue.u / 2);
        for (short x = static_cast<short>(-radius); x <= radius; ++x) {
            for (short y = static_cast<short>(-radius); y <= radius; ++y) {
                pExteriorCellLoader->QueueCellLoad(nullptr, apWorld, static_cast<short>(aiCellX + x),
                    static_cast<short>(aiCellY + y), true, kCellPreloadPriority, false);
            }
        }
    }
}
}   // namespace ns_TES_PreloadWorld

// @f4 0x1400fc340  shared/fileio/TES.cpp:8152
namespace ns_TES_PreloadInterior {
uint64_t ExteriorCellLoader_QueueCellLoad(uint64_t, uint64_t, uint32_t, uint32_t, uint16_t, uint8_t, uint32_t, uint8_t);

extern uint64_t pExteriorCellLoader;

void TES_PreloadInterior(uint64_t self, uint64_t apCell)
{
    if (apCell == 0) {
        return;
    }
    const uint64_t value1 = pExteriorCellLoader;
    ExteriorCellLoader_QueueCellLoad(value1, apCell, 0, 0, static_cast<uint16_t>(0), 1, IO_TASK_PRIORITY_VERY_LOW, static_cast<uint8_t>(0));
    return;
}
}   // namespace ns_TES_PreloadInterior

// @f4 0x1400fc5f0  shared/fileio/TES.cpp:8204
namespace ns_TES_LoadGame {
class BGSLoadGameBuffer;
// TES::LoadGame  // src: PDB 1.10.155

extern "C" {
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESObjectREFR_RTTI_Type_Descriptor[];
extern unsigned char TESActorBase_RTTI_Type_Descriptor[];
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern unsigned __int64 LoadedQueuedRefArray;
extern unsigned __int64 pSaveLoadGame;

unsigned int BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* result, void* reference);
void BSTArray_SetSize_BGSProcedureStayAway(void* array, unsigned int count);
void BSTArray_SetSize_TESActorBase(void* array, unsigned int count);
bool TESDataHandler_IsFormIDCreated(unsigned __int64 dataHandler, unsigned int formID);
unsigned __int64 TESForm_GetFormByNumericID(unsigned int formID);
void* GridCellArray_Get(void* grid, unsigned int x, unsigned int y);
void BGSSaveLoadGame_ClearFormID(unsigned __int64 saveLoadGame, unsigned int formID);
void BGSLoadGameBuffer_LoadFormID(void* buffer, unsigned int* formID);
unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(void* buffer);
void BGSLoadGameBuffer_LoadDataEndian(void* buffer, void* data, unsigned int size, unsigned int count);
void BSPreCulledObjects_ChangeVisibilityCallBackID(unsigned int oldID, unsigned int newID);
__int64 RTDynamicCast(__int64 object, int, __int64, __int64, int);
}

// TES object, only the fields LoadGame touches.  src: PDB 1.10.155
struct TES {
    char pad0[0x18];
    void* pGridCellA;           // 0x18
    char pad1[0xC0];
    void* DeadCount_pBuffer;            // 0xe0 (BSTArray data pointer)
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

class TESObjectCELL;
struct GridCell {
    TESObjectCELL* vtable;               // 0x0
    char pad2[0xC];
    unsigned int iFormID;       // 0x14
};

struct GridCellArray {
    char pad3[0x10];
    unsigned int iDimension;    // 0x10
};

void TES::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int deadCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_TESActorBase(&DeadCount_pBuffer, deadCount);

    if (deadCount != 0)
    {
        __int64 offset = 0;
        __int64 remaining = deadCount;
        do
        {
            char* pBuffer = (char*)DeadCount_pBuffer;
            unsigned int icellID = 0;
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &icellID);
            __int64 form = (__int64)TESForm_GetFormByNumericID(icellID);
            __int64 actorBase = RTDynamicCast(form, 0, (__int64)TESForm_RTTI_Type_Descriptor, (__int64)TESActorBase_RTTI_Type_Descriptor, 0);
            *(unsigned long long*)(pBuffer + offset) = actorBase;
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, pBuffer + offset + 8, 2, 2);
            offset += 16;
        } while (--remaining != 0);
    }

    unsigned int igridSize = 0;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &igridSize, 4, 4);
    for (unsigned int j = 0; j < igridSize; ++j)
    {
        for (unsigned int k = 0; k < igridSize; ++k)
        {
            unsigned int icellID = 0;
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &icellID);
            GridCellArray* pGridCellA = (GridCellArray*)this->pGridCellA;
            unsigned int iDimension = pGridCellA->iDimension;
            if (j < iDimension && k < iDimension)
            {
                GridCell* pCell = *(GridCell**)GridCellArray_Get(pGridCellA, j, k);
                if (pCell != nullptr && icellID != 0 &&
                    TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pCell->iFormID))
                {
                    BGSSaveLoadGame_ClearFormID(pSaveLoadGame, icellID);
                    BSPreCulledObjects_ChangeVisibilityCallBackID(pCell->iFormID, icellID);
                    void** vtable = (void**)pCell->vtable;
                    ((void(__fastcall*)(GridCell*, unsigned int, bool))vtable[0x208 / 8])(pCell, icellID, true);
                }
            }
        }
    }

    unsigned int queuedCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_BGSProcedureStayAway(&LoadedQueuedRefArray, queuedCount);
    if (queuedCount != 0)
    {
        __int64 offset = 0;
        __int64 remaining = queuedCount;
        do
        {
            char* pBuffer = *(char**)&LoadedQueuedRefArray;
            unsigned int icellID = 0;
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &icellID);
            __int64 form = (__int64)TESForm_GetFormByNumericID(icellID);
            __int64 refr = RTDynamicCast(form, 0, (__int64)TESForm_RTTI_Type_Descriptor, (__int64)TESObjectREFR_RTTI_Type_Descriptor, 0);
            unsigned int handleBits;
            if (refr == 0 || (*(unsigned int*)(refr + 0x28) & 0x3FF) != 0)
            {
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handleBits, (void*)refr);
            }
            else
            {
                handleBits = BSUntypedPointerHandle_21_5_hNull;
            }
            *(unsigned int*)(pBuffer + offset) = handleBits;
            offset += 4;
        } while (--remaining != 0);
    }
}
}   // namespace ns_TES_LoadGame

// @f4 0x1400fcd40  shared/fileio/TES.cpp:8347
namespace ns_TES_IsHandleInQueuedRefArray {
class TES;
extern uint32_t LoadedQueuedRefArray_iSize;
extern uint32_t* LoadedQueuedRefArray;

bool TES_IsHandleInQueuedRefArray(TES* unused, uint32_t* ahRef)
{
    uint32_t count = LoadedQueuedRefArray_iSize;
    uint32_t index = ~0u;
    uint32_t i = 0;

    if (count != 0) {
        uint32_t* entry = LoadedQueuedRefArray;
        do {
            if (index != ~0u)
                break;
            if (*entry == *ahRef)
                index = i;
            ++i;
            ++entry;
        } while (i < count);
    }

    return index != ~0u;
}
}   // namespace ns_TES_IsHandleInQueuedRefArray

// @f4 0x1400fcd90  shared/fileio/TES.cpp:8356
namespace ns_TES_InitGridCellArray {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class GridCellArray {
public:
    virtual ~GridCellArray();
};

GridCellArray* GridCellArray_ctor(void* memory);
void GridCellArray_Init(GridCellArray* controller, bool flag);

struct TES {
    void TES_InitGridCellArray(bool flag);

    uint8_t unk00[0x18];
    GridCellArray* controller;
};

// Replaces the controller with a fresh one.
void TES::TES_InitGridCellArray(bool abInitStatics) {
    if (controller) {
        delete controller;
    }
    void* memory = GetMemoryManager()->Allocate(0x68, 0, false);
    GridCellArray* created = memory ? GridCellArray_ctor(memory) : 0;
    controller = created;
    GridCellArray_Init(created, abInitStatics);
}
}   // namespace ns_TES_InitGridCellArray

// @f4 0x1400fcf00  shared/fileio/TES.cpp:3249
namespace ns_TES_GetExteriorBufferSize {
extern "C" int iExteriorBufferSize_uValue_str;

// src: reasoned - reads a global dword
int TES_GetExteriorBufferSize()
{
    return iExteriorBufferSize_uValue_str;
}
}   // namespace ns_TES_GetExteriorBufferSize

// @f4 0x1400fcf10  shared/fileio/TES.cpp:3256
namespace ns_TES_GetInteriorBufferSize {
// mov eax, dword ptr [rip -> iInteriorBufferSize_uValue_str]. // src: reasoned name

extern "C" { extern int iInteriorBufferSize_uValue_str; }

int TES_GetInteriorBufferSize(void)
{
    return iInteriorBufferSize_uValue_str;
}
}   // namespace ns_TES_GetInteriorBufferSize

// @f4 0x1400fcf20  shared/fileio/TES.cpp:4156
namespace ns_TES_QTransitionCellA {
// src: reasoned name

extern unsigned char TransitionCellA[];

void* TES_QTransitionCellA()
{
    return TransitionCellA;
}
}   // namespace ns_TES_QTransitionCellA

// @f4 0x1400fcf30  shared/fileio/TES.cpp:4186
namespace ns_TES_QPreloadedExtCellA {
// src: reasoned name

extern unsigned char PreloadedExtCellA[];

void* TES_QPreloadedExtCellA()
{
    return PreloadedExtCellA;
}
}   // namespace ns_TES_QPreloadedExtCellA

// @f4 0x1400fcf40  shared/fileio/TES.cpp:8380
namespace ns_TES_QueueReferencesForAttachedCells {
struct TESObjectCELL
{
    uint8_t unk00[0x44];
    uint8_t cCellState;  // 44
};

struct ObjectGrid;

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint32_t uGridsToLoad_uValue_str;

void TESObjectCELL_QueueReferences(TESObjectCELL* object, bool force);
TESObjectCELL** GridCellArray_Get(ObjectGrid* grid, uint32_t x, uint32_t y);
TESObjectCELL* TESWorldSpace_GetSkyCell(void* owner);

struct GridObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESObjectCELL** begin() { return size == 0 ? 0 : static_cast<TESObjectCELL**>(data); }
    TESObjectCELL** end()
    {
        TESObjectCELL** last = 0;
        if (size)
            last = static_cast<TESObjectCELL**>(data) + size;
        return last;
    }
};

extern GridObjectArray TransitionCellA;

inline void RefreshObject(TESObjectCELL* object)
{
    if (object && object->cCellState == 8)
        TESObjectCELL_QueueReferences(object, false);
}

class TESWorldSpace;
struct TES
{
    uint8_t unk00[0x18];
    ObjectGrid* pGridCellA;          // 18
    uint8_t unk20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;      // 58
    uint8_t unk60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;                // D8

    void TES_QueueReferencesForAttachedCells();
};

void TES::TES_QueueReferencesForAttachedCells()
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        return;

    RefreshObject(pInteriorCell);
    for (uint32_t x = 0; x < uGridsToLoad_uValue_str; ++x)
    {
        for (uint32_t y = 0; y < uGridsToLoad_uValue_str; ++y)
            RefreshObject(*GridCellArray_Get(pGridCellA, x, y));
    }
    if (pWorldSpace)
        RefreshObject(TESWorldSpace_GetSkyCell(pWorldSpace));
    for (TESObjectCELL* object : TransitionCellA)
        TESObjectCELL_QueueReferences(object, false);
}
}   // namespace ns_TES_QueueReferencesForAttachedCells

// @f4 0x1400fd050  shared/fileio/TES.cpp:8421
namespace ns_TES_UpdateFadeNodesForAttachedCells {
// src: PDB 1.10.155
struct TESObjectCELL {
    unsigned char pad0[0x44];
    unsigned char cCellState;
};

// src: PDB 1.10.155
struct GridCell {
    TESObjectCELL* pCell;
};

struct GridCellArray;
struct TESWorldSpace;

// src: PDB 1.10.155
struct TES {
    unsigned char pad0[0x18];
    GridCellArray* pGridCellA;
    unsigned char pad20[0x38];
    TESObjectCELL* pInteriorCell;
    unsigned char pad60[0x78];
    TESWorldSpace* pWorldSpace;

    void UpdateFadeNodesForAttachedCells();
};

extern unsigned uGridsToLoad_uValue_str;       // uGridsToLoad
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PDB 1.10.155 GridCellArray::Get
extern GridCell* GridCellArray_Get(GridCellArray* pGridCellArray, int iX, int iY);
// src: PDB 1.10.155 TESObjectCELL::UpdateFadeNodes
extern void TESObjectCELL_UpdateFadeNodes(TESObjectCELL* pCell);
// src: PDB 1.10.155 TESWorldSpace::GetSkyCell
extern TESObjectCELL* TESWorldSpace_GetSkyCell(TESWorldSpace* pWorldSpace);

// src: PDB 1.10.155
void TES::UpdateFadeNodesForAttachedCells() {
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler != 0) {
        TESObjectCELL* pCell = this->pInteriorCell;
        if (pCell != nullptr && pCell->cCellState == 8)
            TESObjectCELL_UpdateFadeNodes(pCell);

        unsigned int uGrids = uGridsToLoad_uValue_str;
        for (unsigned int i = 0; i < uGrids; ++i) {
            unsigned int j = 0;
            if (uGrids != 0) {
                do {
                    GridCell* pGridCell = GridCellArray_Get(this->pGridCellA, i, j);
                    TESObjectCELL* pGridCellRef = pGridCell->pCell;
                    if (pGridCellRef != nullptr && pGridCellRef->cCellState == 8)
                        TESObjectCELL_UpdateFadeNodes(pGridCellRef);
                    uGrids = uGridsToLoad_uValue_str;
                    ++j;
                } while (j < uGrids);
            }
        }

        TESWorldSpace* pWorldSpace = this->pWorldSpace;
        if (pWorldSpace != nullptr) {
            TESObjectCELL* pSkyCell = TESWorldSpace_GetSkyCell(pWorldSpace);
            if (pSkyCell != nullptr && pSkyCell->cCellState == 8)
                TESObjectCELL_UpdateFadeNodes(pSkyCell);
        }
    }
}
}   // namespace ns_TES_UpdateFadeNodesForAttachedCells

// @f4 0x1400fd350  shared/fileio/TES.cpp:8608
namespace ns_TES_UnloadAddonNodes {
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void TES_UnloadAddonNodes(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0xf8);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0xf8) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x30)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return;
    }
    reinterpret_cast<IOTask*>(value1)->Invoke(1);
    return;
}
}   // namespace ns_TES_UnloadAddonNodes

// @f4 0x1400fd740  shared/fileio/TES.cpp:8675
namespace ns_TES_UnloadDefaultModels {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void TES_UnloadDefaultModels(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x110);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x110) = 0;
        const uint32_t atomicValue361 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At30*>(value131)->value));
        if (!(atomicValue361 != 0)) {
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<IOTask*>(value131)->Invoke(1);
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(self + 0x100);
    if (!(value521 == 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x100) = 0;
        const uint32_t atomicValue751 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue751 != 0)) {
            const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<NiRefObject*>(value521)->DeleteThis();
        }
    }
}
}   // namespace ns_TES_UnloadDefaultModels

// @f4 0x1400fd940  shared/fileio/TES.cpp:8634
namespace ns_TES_UnPreloadForms {
class IOTask {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void TES_UnPreloadForms(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x108);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x108) = 0;
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x30)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return;
    }
    reinterpret_cast<IOTask*>(value1)->Invoke(1);
    return;
}
}   // namespace ns_TES_UnPreloadForms

// @f4 0x1400fd980  shared/fileio/TES.cpp:8686
namespace ns_TES_SetupTemporaryParticleCache {
// src: PC_PDB_2019 0x1400fd980

extern "C" __declspec(thread) unsigned int etMemContextS;
extern "C" unsigned int S34_TES;
extern "C" unsigned char bdoOnce;

extern "C" void* sDismemberParticleDefault_uValue_str;
extern "C" void* sDismemberRobotParticleDefault_uValue_str;
extern "C" void* sSplashParticles_uValue_str;
extern "C" void* sBloodParticleMeleeDefault_uValue_str;
extern "C" void* sImpactParticleWoodDefault_uValue_str;
extern "C" void* sImpactParticleMetalDefault_uValue_str;
extern "C" void* sBloodParticleDefault_uValue_str;

extern "C" void* pnamesA_TES_2;
extern "C" void* pnamesA_1;
extern "C" void* pnamesA_2;
extern "C" void* pnamesA_3;
extern "C" void* pnamesA_4;
extern "C" void* pnamesA_5;
extern "C" void* pnamesA_6;

struct NiAVObject;
struct NiNode;

template <class T>
struct NiPointerLocal
{
    T* ptr;
};

struct DBTraitsArgsType
{
    unsigned char flags;
};

enum BSResourceErrorCode
{
    BSRESOURCE_ERROR_OK = 0
};

struct RefObject
{
    void* vtable;
    volatile long refCount;
};

struct ArgsType
{
    NiPointerLocal<NiNode> spparticle;
    unsigned char flags;
};

extern "C" int BSModelDB_Demand(const char* path, RefObject*& out, const ArgsType& args);
extern "C" void TES_AddTemporaryParticleObjectToCache(void* self, NiAVObject* object);

class TES
{
public:
    void SetupTemporaryParticleCache();
};

// src: PC_PDB_2019 0x1400fd980
void TES::SetupTemporaryParticleCache()
{
    typedef struct { unsigned int v; } Saved;

    if (bdoOnce)
        return;

    Saved saved;
    saved.v = etMemContextS;
    etMemContextS = 0x5c;

    unsigned int flags = S34_TES;
    bdoOnce = 1;

    RefObject* found = 0;

    if (!(flags & 1))
    {
        flags |= 1;
        S34_TES = flags;
        pnamesA_TES_2 = sDismemberParticleDefault_uValue_str;
        pnamesA_1 = sDismemberRobotParticleDefault_uValue_str;
        pnamesA_2 = sSplashParticles_uValue_str;
        pnamesA_3 = sBloodParticleMeleeDefault_uValue_str;
        pnamesA_4 = sImpactParticleWoodDefault_uValue_str;
        pnamesA_5 = sImpactParticleMetalDefault_uValue_str;
        pnamesA_6 = sBloodParticleDefault_uValue_str;
    }

    ArgsType context;
    context.spparticle.ptr = 0;

    void** entries = &pnamesA_TES_2;
    for (long long i = 7; i != 0; --i)
    {
        context.spparticle.ptr = 0;
        context.flags = (context.flags & 0xed) | 0x2d;
        if (BSModelDB_Demand((const char*)*entries, found, context) == BSRESOURCE_ERROR_OK)
            TES_AddTemporaryParticleObjectToCache(this, (NiAVObject*)found);
        ++entries;
    }

    RefObject* particle = found;
    if (particle)
    {
        long r = _InterlockedDecrement(&particle->refCount);
        if (!r)
        {
            void** vt = (void**)particle->vtable;
            ((void (__fastcall*)(RefObject*))vt[1])(particle);
        }
    }

    etMemContextS = saved.v;
}
}   // namespace ns_TES_SetupTemporaryParticleCache

// @f4 0x1400fdcc0  shared/fileio/TES.cpp:8763
namespace ns_TES_GetUnusedCachedParticleObject {
int TES_GetUnusedCachedParticleObject(int64_t self, int64_t apModel, int64_t* arInstance)
{
    int64_t* cursor;
    int64_t step;
    int64_t* elemPtr;
    int index;
    int result;

    cursor = (int64_t*)*arInstance;
    if (cursor != (int64_t*)0) {
        *arInstance = 0;
        ((NiRefObject*)cursor)->DecRefCount();
    }
    result = 0;
    cursor = *(int64_t* *)&((fields::TES *)self)->pParticleCacheHead;
    while (cursor != (int64_t*)0) {
        if (*cursor == apModel) {
            result = 1;
            index = 0;
            cursor = (int64_t*)cursor[1];
            if (cursor != (int64_t*)0) {
                step = 0;
                elemPtr = cursor;
                do {
                    if ((*elemPtr != 0) && (*(int64_t*)(*elemPtr + 0x28) == 0)) {
                        elemPtr = (int64_t*)*arInstance;
                        cursor = (int64_t*)cursor[index];
                        if (elemPtr != cursor) {
                            if (cursor != (int64_t*)0) {
                                ((NiRefObject*)cursor)->IncRefCount();
                            }
                            *arInstance = (int64_t)cursor;
                            if (elemPtr != (int64_t*)0) {
                                ((NiRefObject*)elemPtr)->DecRefCount();
                            }
                        }
                        result = 2;
                        break;
                    }
                    step = step + 1;
                    index = index + 1;
                    elemPtr = elemPtr + 1;
                } while (step < 3);
            }
            break;
        }
        cursor = (int64_t*)cursor[2];
    }
    return result;
}
}   // namespace ns_TES_GetUnusedCachedParticleObject

// @f4 0x1400fdd90  shared/fileio/TES.cpp:8804
namespace ns_TES_CleanupTemporaryParticleCache {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

struct ParticleObjectCache
{
    char pad00[0x10];
    ParticleObjectCache* pNext;       // 0x10
};

struct TES
{
    char pad00[0x118];
    ParticleObjectCache* pParticleCacheHead;       // 0x118
    void CleanupTemporaryParticleCache();
};

void TES_ParticleObjectCache_dtor(ParticleObjectCache* node) throw();

void TES::CleanupTemporaryParticleCache()
{
    ScopedMemoryContext scope(0x5c);
    ParticleObjectCache* node = pParticleCacheHead;
    while (node)
    {
        ParticleObjectCache* next = node->pNext;
        TES_ParticleObjectCache_dtor(node);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(node, false);
        node = next;
    }
    pParticleCacheHead = 0;
}
}   // namespace ns_TES_CleanupTemporaryParticleCache

// @f4 0x1400fde60  shared/fileio/TES.cpp:8823
namespace ns_TES_SetAllowUnusedPurge {
struct TES {
    char m_pad[0xca];
    unsigned char bAllowUnusedPurge;
    void SetAllowUnusedPurge(bool v);
};

void TES::SetAllowUnusedPurge(bool abAllow) { bAllowUnusedPurge = abAllow; }
}   // namespace ns_TES_SetAllowUnusedPurge

// @f4 0x1400fde70  shared/fileio/TES.cpp:8828
namespace ns_TES_GetNavMeshInfoMap {
class NavMeshInfoMap;
struct TES {
    void* TES_GetNavMeshInfoMap();
    uint8_t pad0[0x128];
    void* pNavMeshInfoMap;
};

extern __declspec(thread) int etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*) throw();
void* MemoryManager_Allocate(void*, size_t, int, bool) throw();
void* NavMeshInfoMap_ctor(void*) throw();

struct ScopedTracker {
    int old;
    ScopedTracker(int val) {
        old = etMemContextS;
        etMemContextS = val;
    }
    ~ScopedTracker() {
        etMemContextS = old;
    }
};

void* TES::TES_GetNavMeshInfoMap()
{
    if (!pNavMeshInfoMap)
    {
        ScopedTracker tracker(0x49);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* p = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x108, 0, false);
        if (p)
        {
            p = NavMeshInfoMap_ctor(p);
        }
        pNavMeshInfoMap = p;
    }
    return pNavMeshInfoMap;
}
}   // namespace ns_TES_GetNavMeshInfoMap

// @f4 0x1400fe060  shared/fileio/TES.cpp:8886
namespace ns_TES_KillSDM {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (TESIdleManager)
class TESIdleManager
{
public:
    ~TESIdleManager() throw();
};

extern TESIdleManager* BSTSingletonSDMBase_pinstanceS_TESIdleManager;   // TESIdleManager::pinstanceS

// src: PC_PDB_2019 (namespaces BGSBttDB, BGSBtoDB, BGSBtrDB)
namespace BGSBttDB { void KillSDM() throw(); }
namespace BGSBtoDB { void KillSDM() throw(); }
namespace BGSBtrDB { void KillSDM() throw(); }

// src: PC_PDB_2019 (static KillSDM members)
class BSFaceGenAnimationData { public: static void KillSDM() throw(); };
class BSFaceGenModelExtraData { public: static void KillSDM() throw(); };
class BSFaceGenBaseMorphExtraData { public: static void KillSDM() throw(); };
class BGSAddonNodeSoundHandleExtra { public: static void KillSDM() throw(); };
class BSSplatterExtraData { public: static void KillSDM() throw(); };

// src: PC_PDB_2019 0x1400fe060
class TES
{
public:
    static void KillSDM();
};

// Tears down the small data managers the world keeps, inside memory context 0x56.
void TES::KillSDM()
{
    MemoryContextScope scope(0x56);
    BGSBttDB::KillSDM();
    BGSBtoDB::KillSDM();
    BGSBtrDB::KillSDM();
    BSFaceGenAnimationData::KillSDM();
    BSFaceGenModelExtraData::KillSDM();
    BSFaceGenBaseMorphExtraData::KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_TESIdleManager)
    {
        BSTSingletonSDMBase_pinstanceS_TESIdleManager->~TESIdleManager();
        BSTSingletonSDMBase_pinstanceS_TESIdleManager = 0;
    }
    BGSAddonNodeSoundHandleExtra::KillSDM();
    BSSplatterExtraData::KillSDM();
}
}   // namespace ns_TES_KillSDM

// @f4 0x1400fe0f0  shared/fileio/TES.cpp:8905
namespace ns_TES_ClearOptimizationData {
struct AllocatorNode {
    AllocatorNode* next;
    void* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern AllocatorNode* pAllOptimizationData;

void TES_ClearOptimizationData()
{
    AllocatorNode* node = pAllOptimizationData;
    while (node)
    {
        uint32_t zero = 0;
        node->data = reinterpret_cast<void*>(zero);
        node->unk10 = 0x7fffffff;
        node->unk14 = 0x7fffffff;
        node = node->next;
    }
}
}   // namespace ns_TES_ClearOptimizationData

// @f4 0x1400fe130  shared/fileio/TES.cpp:8920
namespace ns_TES_UpdateMultiBoundVisibility {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Point3 {
    float x, y, z;
    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
    Point3(const Point3& o) : x(o.x), y(o.y), z(o.z) {}
    Point3 operator*(float s) const { Point3 r(*this); r.x *= s; r.y *= s; r.z *= s; return r; }
    Point3 operator+(const Point3& o) const { return Point3(x + o.x, y + o.y, z + o.z); }
};

struct NiRefObject {
    virtual void Destroy();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CollisionFilter { uint8_t data[0x10]; uint32_t layer; };
struct CollisionData { uint8_t data[0x18]; CollisionFilter* filter; };

struct BSMultiBoundRoom : NiRefObject {
    virtual void GetRTTI();
    virtual void V003();
    virtual void V004();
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
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void Reset();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void V03c();
    virtual void V03d();
    virtual void V03e();
    virtual void V03f();
    virtual void V040();
    virtual void V041();
    virtual void UpdateUpwardPass();
    virtual void* GetController();
    virtual bool Contains(Point3* point);
    uint8_t data10[0x130];
    CollisionData* spMultiBound;
};

struct NodeArray {
    uint8_t data[0x128];
    BSMultiBoundRoom** children;
    uint16_t unk130;
    uint16_t count;
    NodeArray* GetAt(uint16_t index) const { return index < count ? (NodeArray*)children[index] : 0; }
};

struct BSPortalGraph : NiRefObject {
    uint8_t data10[0x30];
    BSMultiBoundRoom** lMultiBoundRoomList_pBuffer;
    uint8_t data48[8];
    uint32_t lMultiBoundRoomList_iSize;
    uint8_t data54[0x6c];
    uint32_t uiWorldID;
};

struct PhantomEntry { uint8_t data[0x68]; CollisionData* phantom; };

struct EntryIterator {
    PhantomEntry** p;
    EntryIterator(PhantomEntry** v) : p(v) {}
    bool operator!=(const EntryIterator& o) const { return p != o.p; }
    void operator++() { ++p; }
    PhantomEntry* operator*() const { return *p; }
};

struct EntryArray {
    PhantomEntry** entries;
    uint8_t data08[8];
    uint32_t entryCount;
    EntryIterator begin(uint32_t n) { return EntryIterator(n == 0 ? 0 : entries); }
    EntryIterator end(uint32_t n) { return EntryIterator(n == 0 ? 0 : entries + n); }
};

struct ShadowSceneNode {
    uint8_t data[0x1d8];
    EntryArray DecalList;
    long DecalListLock;
    uint8_t data1f4[0x44];
    BSPortalGraph* pBSPortalGraph;
};

struct BSPortalGraphEntry {
    uint8_t data[0x30];
    BSMultiBoundRoom* spMultiBoundRoomRoot;
    uint8_t data38[0x108];
    uint32_t uiWorldID;
};

struct BSCullingProcess {
    uint8_t data00[0x18];
    struct NiCamera* m_pkCamera;
    uint8_t data20[0x1c];
    Point3 position;
    uint8_t data48[0x108];
    BSPortalGraphEntry* pPortalGraphEntry;
};

struct NiCamera {
    uint8_t data00[0x70];
    Point3 velocity;
    uint8_t data7c[0x24];
    Point3 position;
    uint8_t dataac[0xc4];
    float scale;
};

class GridCellArray;
class TESObjectCELL;
class TESWorldSpace;
struct TES {
    uint8_t data00[0x18];
    GridCellArray* pGridCellA;
    uint8_t data20[0x38];
    TESObjectCELL* pInteriorCell;
    uint8_t data60[0x63];
    bool bForceUpdateMultiBoundExterior;
    uint8_t datac4[0x14];
    TESWorldSpace* pWorldSpace;
    void UpdateMultiBoundVisibility(BSCullingProcess* body);
};

extern ShadowSceneNode* BSShaderManager_St;
extern uint32_t uGridsToLoad_uValue_str;

void BSOcclusionShape_SetAdjustedViewPlanes(Point3* out, Point3* position);
void BSPortalGraphEntry_ClearVisibility(BSPortalGraphEntry* shape);
void BSPortalGraphEntry_ResetRoomAccumList(BSPortalGraphEntry* shape);
bool BSPortalGraph_IsCompatibleEntry(BSPortalGraph* list, BSPortalGraphEntry* shape);
void BSPortalGraphEntry_SetPortalGraph(BSPortalGraphEntry* shape, BSPortalGraph* list);
void ShadowSceneNode_UpdateRoomAndPortalVisibility(ShadowSceneNode* world, BSMultiBoundRoom* object, BSCullingProcess* body, Point3* out, bool first, bool force);
void BSPortalGraphEntry_SetRoomRoot(BSPortalGraphEntry* shape, BSMultiBoundRoom* object);
NodeArray* TESObjectCELL_Get3D(void* root);
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(ShadowSceneNode* world, BSMultiBoundRoom* object, Point3* position, BSCullingProcess* body);
void ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape(ShadowSceneNode* world, CollisionFilter* filter, Point3* position, BSCullingProcess* body);
void* TESWorldSpace_GetTerrainManager(void* water, int unk);
void BGSTerrainManager_RecomputeQuickCullData(void* water, NiCamera* mover);
void BGSTerrainManager_UpdateMultiBoundVisibility(void* water, NiCamera* mover);
void** GridCellArray_Get(void* grid, uint32_t x, uint32_t y);

static inline void* GetGridRoot(void* grid, const uint32_t& x, const uint32_t& y)
{
    return *GridCellArray_Get(grid, x, y);
}

static inline void ReleaseObject(NiRefObject* object)
{
    if (!_InterlockedDecrement(&object->m_uiRefCount))
        object->DeleteThis();
}

struct ObjectPtr {
    BSMultiBoundRoom* p;
    explicit ObjectPtr(BSMultiBoundRoom* object) : p(object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    ObjectPtr& operator=(BSMultiBoundRoom* object)
    {
        if (p != object) {
            if (object)
                _InterlockedIncrement(&object->m_uiRefCount);
            BSMultiBoundRoom* old = p;
            p = object;
            if (old)
                ReleaseObject(old);
        }
        return *this;
    }
    operator BSMultiBoundRoom*() const { return p; }
    BSMultiBoundRoom* operator->() const { return p; }
};

struct SpinGuard {
    long* lock;
    SpinGuard(long* l) : lock(l)
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else
                Sleep(1);
        }
        _mm_mfence();
    }
    void Release()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    }
};

static inline void UpdateChildren(ShadowSceneNode* world, NodeArray* node, Point3* position, BSCullingProcess* body)
{
    for (uint32_t i = 0; i < node->count; ++i) {
        BSMultiBoundRoom* child = node->children[i];
        if (child) {
            child->spMultiBound->filter->layer = 0;
            ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(world, child, position, body);
        }
    }
}

void TES::UpdateMultiBoundVisibility(BSCullingProcess* apCullingProcess)
{
    NiCamera* mover = apCullingProcess->m_pkCamera;
    Point3* bodyPos = &apCullingProcess->position;
    Point3* position = &mover->position;
    BSOcclusionShape_SetAdjustedViewPlanes(bodyPos, position);
    ShadowSceneNode* pssn = BSShaderManager_St;
    Point3 kviewPoint(*position);
    BSPortalGraph** phases = &pssn->pBSPortalGraph;
    if (*phases) {
        BSPortalGraphEntry** shape = &apCullingProcess->pPortalGraphEntry;
        BSPortalGraphEntry_ClearVisibility(*shape);
        BSPortalGraphEntry_ResetRoomAccumList(*shape);
        ObjectPtr found((*shape)->spMultiBoundRoomRoot);
        Point3 kcamerapos = mover->velocity * mover->scale + *position;
        BSPortalGraphEntry* current = *shape;
        BSPortalGraph* list = BSShaderManager_St->pBSPortalGraph;
        if (!BSPortalGraph_IsCompatibleEntry(list, current) || !BSShaderManager_St->pBSPortalGraph->lMultiBoundRoomList_iSize) {
            found = 0;
            BSPortalGraphEntry_SetPortalGraph(*shape, BSShaderManager_St->pBSPortalGraph);
            (*shape)->uiWorldID = BSShaderManager_St->pBSPortalGraph->uiWorldID;
        }
        if (found) {
            if (!found->Contains(&kcamerapos))
                found = 0;
            else
                ShadowSceneNode_UpdateRoomAndPortalVisibility(pssn, found, apCullingProcess, bodyPos, true, false);
        }
        bool first = true;
        if (!found) {
            BSPortalGraph* list = *phases;
            for (uint32_t i = 0; i < list->lMultiBoundRoomList_iSize; ++i) {
                BSMultiBoundRoom* item = list->lMultiBoundRoomList_pBuffer[i];
                if (item && item->Contains(&kcamerapos)) {
                    ShadowSceneNode_UpdateRoomAndPortalVisibility(pssn, item, apCullingProcess, bodyPos, first, false);
                    if (!found) {
                        found = item;
                        first = false;
                    }
                }
            }
            if (!found)
                ShadowSceneNode_UpdateRoomAndPortalVisibility(pssn, 0, apCullingProcess, bodyPos, first, false);
        }
        BSPortalGraphEntry_SetRoomRoot(*shape, found);
        if (found)
            ReleaseObject(found.p);
    }
    auto refresh = [&](BSMultiBoundRoom* child) {
        child->spMultiBound->filter->layer = 0;
        ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundNode(pssn, child, &kviewPoint, apCullingProcess);
    };
    if (pInteriorCell && !bForceUpdateMultiBoundExterior) {
        NodeArray* node = TESObjectCELL_Get3D(pInteriorCell);
        NodeArray* group;
        if (node && (group = node->GetAt(7)) != 0) {
            {
                for (uint32_t i = 0; i < group->count; ++i) {
                    BSMultiBoundRoom* child = group->children[i];
                    if (child && !child->GetController())
                        refresh(child);
                }
            }
        }
    } else {
        if (pWorldSpace) {
            void* water = TESWorldSpace_GetTerrainManager(pWorldSpace, 0);
            if (water) {
                BGSTerrainManager_RecomputeQuickCullData(water, mover);
                BGSTerrainManager_UpdateMultiBoundVisibility(water, mover);
            }
        }
        for (uint32_t x = 0; x < uGridsToLoad_uValue_str; ++x) {
            for (uint32_t y = 0; y < uGridsToLoad_uValue_str; ++y) {
                void* root = GetGridRoot(pGridCellA, x, y);
                if (root) {
                    NodeArray* node = TESObjectCELL_Get3D(root);
                    NodeArray* group;
                    if (node && (group = node->GetAt(7)) != 0) {
                        {
                            BSMultiBoundRoom* child;
                            for (uint32_t i = 0; i < group->count; ++i) {
                                child = group->children[i];
                                if (child) {
                                    child->Reset();
                                    refresh(child);
                                }
                            }
                        }
                    }
                    node = TESObjectCELL_Get3D(root);
                    if (node && (group = node->GetAt(2)) != 0) {
                        for (uint32_t i = 0; i < group->count; ++i) {
                            BSMultiBoundRoom* child = group->children[i];
                            if (child)
                                refresh(child);
                        }
                    }
                }
            }
        }
    }
    SpinGuard guard(&pssn->DecalListLock);
    uint32_t phantomCount = pssn->DecalList.entryCount;
    EntryIterator it = pssn->DecalList.begin(phantomCount);
    auto refreshPhantom = [&]() {
        PhantomEntry* entry = *it;
        if (entry->phantom) {
            entry->phantom->filter->layer = 0;
            ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape(pssn, entry->phantom->filter, &kviewPoint, apCullingProcess);
        }
    };
    for (EntryIterator end = pssn->DecalList.end(phantomCount); it != end; ++it)
        refreshPhantom();
    guard.Release();
}
}   // namespace ns_TES_UpdateMultiBoundVisibility

// @f4 0x1400fe760  shared/fileio/TES.cpp:9158
namespace ns_TES_ResetAllMultiBoundNodes {
class BSPortalGraphEntry;
void TES_ResetAllMultiBoundNodes(uint8_t *self,uint8_t *a1,bool a2,bool a3);
class BSPortalGraphEntry {
public:
    void ResetRoomAccumList();
};

extern int64_t BSShaderManager_St;

inline uint32_t decref_34(int64_t * v1, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v4 + 8))(v4);
    }
    return count;
}

void TES_ResetAllMultiBoundNodes(uint8_t *self,uint8_t *apCullingProcess,bool abLandscape,bool abRooms)
{
    int64_t *v1;
    uint64_t *v2;
    int64_t v3;
    int64_t *v4;
    uint32_t v5;

    ((BSPortalGraphEntry *)(*(uint8_t * *)&((fields::BSCullingProcess *)apCullingProcess)->pPortalGraphEntry))->ResetRoomAccumList();
    if (*(int64_t *)(BSShaderManager_St + 0x238) != 0) {
        v2 = *(uint64_t **)(*(int64_t *)(BSShaderManager_St + 0x238) + 0x10);
        while (v2 != (uint64_t *)0x0) {
            v4 = (int64_t *)(v2 + 2);
            v2 = (uint64_t *)*v2;
            if (*v4 != 0) {
                *(uint32_t *)(*v4 + 0x50) = 0;
            }
        }
        v3 = *(int64_t *)(BSShaderManager_St + 0x238);
        for (v5 = 0; v5 < *(uint32_t *)(v3 + 0x50); v5 = v5 + 1) {
            if (!abRooms) {
                return;
            }
            v4 = *(int64_t **)(*(int64_t *)(v3 + 0x40) + (uint64_t)v5 * 8);
            if (v4 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v4 + 1));
                (*(void (**)(int64_t *))(*v4 + 0x198))(v4);
                v2 = (uint64_t *)v4[0x2d];
                while (v2 != (uint64_t *)0x0) {
                    v1 = (int64_t *)(v2 + 2);
                    v2 = (uint64_t *)*v2;
                    if (*v1 != 0) {
                        *(uint32_t *)(*v1 + 0x50) = 0;
                    }
                }
                v1 = v4 + 1;
                decref_34(v1, v4);
            }
        }
    }
    return;
}
}   // namespace ns_TES_ResetAllMultiBoundNodes

// @f4 0x1400fe870  shared/fileio/TES.cpp:9221
namespace ns_TES_AddMultiBoundsToDebugLines {
class NiRTTI;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
class BSMultiBound;
class BSMultiBoundShape;
class BSOcclusionShape;
class BSMultiBoundRoom;
class ShadowSceneNode;
class BSCullingProcess;

// src: PDB 1.10.155
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PDB 1.10.155
template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// src: PDB 1.10.155
template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

// BSTArray<T, Allocator>: the allocator's block members first, the element count second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return ((T*)data)[index]; }
};

// src: PDB 1.10.155
class BSMultiBoundShape : public NiRefObject
{
public:
    // src: PDB 1.10.155
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED = 0x0,
        BS_CULL_VISIBLE = 0x1,
        BS_CULL_CULLED = 0x2,
        BS_CULL_OCCLUDED = 0x3
    };

    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        const NiRTTI* pRTTI = GetRTTI();
        while (pRTTI != nullptr)
        {
            if (pRTTI == apRTTI)
                return true;
            pRTTI = pRTTI->m_pkBaseRTTI;
        }
        return false;
    }
};

// src: PDB 1.10.155
class BSMultiBound : public NiRefObject
{
public:
    unsigned int uiBoundFrameCount;          // +0x10
    BSMultiBoundShape* spShape;              // +0x18
};

// src: PDB 1.10.155
class BSOcclusionShape : public NiRefObject
{
public:
    unsigned char unk0010[0x40];
    BSMultiBoundShape::BSMBCullResult kCullResult;   // +0x50
};

// src: PDB 1.10.155
class BSMultiBoundRoom
{
public:
    unsigned char unk0000[0x140];
    BSMultiBound* spMultiBound;                          // +0x140
    int CullingMode;                                     // +0x148
    float fLastAccumTime;                                // +0x14C
    NiTPointerList<BSPortal*> kPortalList;               // +0x150
    NiTPointerList<BSOcclusionShape*> lOccluderList;     // +0x168
    NiTPointerList<BSMultiBound*> kJoinedMultiBoundList; // +0x180
};

// src: PDB 1.10.155
class BSPortalGraph : public NiRefObject
{
public:
    NiTPointerList<BSOcclusionShape*> lOccluderList;                            // +0x10
    NiTPointerList<BSPortal*> lPortalList;                                      // +0x28
    BSTArray<BSMultiBoundRoom*, BSTArrayHeapAllocator> lMultiBoundRoomList;     // +0x40
};

// src: PDB 1.10.155
class BSPortalGraphEntry : public NiRefObject
{
public:
    void ResetRoomAccumList();
};

// src: PDB 1.10.155
class ShadowSceneNode
{
public:
    unsigned char unk0000[0x238];
    BSPortalGraph* pBSPortalGraph;           // +0x238
};

// src: PDB 1.10.155
class BSCullingProcess
{
public:
    unsigned char unk0000[0x150];
    BSPortalGraphEntry* pPortalGraphEntry;   // +0x150
};

// src: PDB 1.10.155
class TES
{
public:
    // src: PC_PDB_2019 0x1400fe870
    void AddMultiBoundsToDebugLines(BSCullingProcess* apCullingProcess);
};

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern ShadowSceneNode* BSShaderManager_St;     // BSShaderManager::St.pShadowSceneNode
extern const NiRTTI BSMultiBoundAABB_ms_RTTI;         // BSMultiBoundAABB::ms_RTTI
extern const char str_Room_p[];         // "Room : %p"
extern const char str_RoomT_p[];         // "RoomT : %p"

// src: PC_PDB_2019 0x1400fe870
void TES::AddMultiBoundsToDebugLines(BSCullingProcess* apCullingProcess)
{
    char pnodename[256];

    apCullingProcess->pPortalGraphEntry->ResetRoomAccumList();

    ShadowSceneNode* pNode = BSShaderManager_St;   // placeholder local
    if (pNode->pBSPortalGraph != nullptr)
    {
        NiTListItem<BSOcclusionShape*>* pItem = pNode->pBSPortalGraph->lOccluderList.m_pkHead;
        if (pItem != nullptr)
        {
            do
            {
                BSOcclusionShape*& rpShape = pItem->m_element;
                pItem = pItem->m_pkNext;
                if (rpShape != nullptr)
                    rpShape->kCullResult = BSMultiBoundShape::BS_CULL_UNTESTED;
            } while (pItem != nullptr);
            pNode = BSShaderManager_St;
            __nop();
        }
    }

    BSPortalGraph* pPortalGraph = pNode->pBSPortalGraph;
    for (unsigned int i = 0; i < pPortalGraph->lMultiBoundRoomList.size; i++)
    {
        BSMultiBoundRoom* pRoom = pPortalGraph->lMultiBoundRoomList[i];
        if (pRoom != nullptr)
        {
            BSsprintf(pnodename, 0xFF, str_Room_p, pRoom);

            BSMultiBoundShape* pShape = pRoom->spMultiBound->spShape;
            if (pShape != nullptr && pShape->IsKindOf(&BSMultiBoundAABB_ms_RTTI))
            {
                BSsprintf(pnodename, 0xFF, str_RoomT_p, pRoom);
                for (NiTListItem<BSPortal*>* pPortalItem = pRoom->kPortalList.m_pkHead; pPortalItem != nullptr; pPortalItem = pPortalItem->m_pkNext)
                {
                }
            }

            if (pRoom->kJoinedMultiBoundList.m_uiCount != 0)
            {
                for (NiTListItem<BSMultiBound*>* pBoundItem = pRoom->kJoinedMultiBoundList.m_pkHead; pBoundItem != nullptr; pBoundItem = pBoundItem->m_pkNext)
                {
                }
            }
        }
    }
}
}   // namespace ns_TES_AddMultiBoundsToDebugLines

// @f4 0x1400fe9e0  shared/fileio/TES.cpp:9589
namespace ns_TES_RangedNodeVisibilityChangedCB {
extern "C" void* BSFadeNode_FindParentFadeNode(void* self);
extern "C" void bhkNPCollisionObject_ResetSim(void* self, uint8_t flag);
extern "C" void NiAVObject_Update(void* self, void* req);
extern "C" void TESObjectREFR_AddMasterParticleAddonNodes(void* self, int flag);
extern "C" void TESObjectREFR_RemoveMasterParticleAddonNodes(void* self);

struct NiNode {
    uint8_t unk00[0x28];
    NiNode* m_pkParent;
};

struct Req {
    float f00;
    uint8_t unk04[4];
    void* unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" void TES_RangedNodeVisibilityChangedCB(NiNode* apNode, bool flag)
{
    void* rbx = BSFadeNode_FindParentFadeNode(apNode);
    if (rbx != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rbx)->refCount);
        do {
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(rbx) + 0x108) &= 0xffffffffbfffffffULL;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            void* next = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0x28);
            void* rax = BSFadeNode_FindParentFadeNode(next);
            if (rbx != rax) {
                void* rcx = rbx;
                if (rax != nullptr) {
                    _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
                }
                rbx = rax;
                if (rcx != nullptr) {
                    if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                        void** vtbl = *reinterpret_cast<void***>(rcx);
                        reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx);
                    }
                }
            }
        } while (rbx != nullptr);
    }

    if (flag != 0) {
        bhkNPCollisionObject_ResetSim(apNode, 1);
        Req kupdatedata;
        kupdatedata.f00 = 0.0f;
        kupdatedata.unk08 = nullptr;
        kupdatedata.unk10 = 1;
        kupdatedata.unk18 = 0;
        NiAVObject_Update(apNode, &kupdatedata);
        TESObjectREFR_AddMasterParticleAddonNodes(apNode, 0);
    } else {
        TESObjectREFR_RemoveMasterParticleAddonNodes(apNode);
    }

    if (rbx != nullptr) {
        long count66 = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rbx)->refCount);
        if (count66 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rbx);
        }
    }
}
}   // namespace ns_TES_RangedNodeVisibilityChangedCB

// @f4 0x1400fead0  shared/fileio/TES.cpp:9618
namespace ns_TES_GetLODMult {
struct Form
{
    bool IsBit1() const { return (flags >> 1) & 1; }

    char pad00[0x1a];
    uint8_t type;               // 0x1a
    char pad1b[0x154 - 0x1b];
    uint32_t flags;             // 0x154
};

int TES_GetLODMult(Form* apObj)
{
    switch (apObj->type)
    {
    case 0x2d:
        return LOD_MULT_ACTORS;
    case 0x1a:
    case 0x1d:
    case 0x1e:
    case 0x21:
    case 0x23:
    case 0x2b:
    case 0x2c:
    case 0x2f:
    case 0x30:
    case 0x34:
    case 0x36:
        return LOD_MULT_ITEMS;
    case 0x22:
        return apObj->IsBit1() ? 2 : 1;
    default:
        return LOD_MULT_OBJECTS;
    }
}
}   // namespace ns_TES_GetLODMult

// @f4 0x1400feb60  shared/fileio/TES.cpp:9733
namespace ns_TES_InitDistantTextureBlending {
extern uint32_t uGridsToLoad_uValue_str;

class GridCellArray;
struct TES {
    uint8_t pad0[0x18];
    GridCellArray* pGridCellA;
    void InitDistantTextureBlending();
};

void** GridCellArray_Get(void* grid, uint32_t x, uint32_t y);
void* TESObjectCELL_GetLand(void* obj);
void TESObjectLAND_InitDistantTextureBlending(void* obj);

struct Node {
    uint8_t pad[1];
};

struct Inner {
    uint8_t pad0[0x40];
    void* p;
};

void TES::InitDistantTextureBlending()
{
    uint32_t x = 0;
    if (uGridsToLoad_uValue_str != 0)
    {
        do
        {
            uint32_t y = 0;
            if (uGridsToLoad_uValue_str != 0)
            {
                do
                {
                    void* obj = *GridCellArray_Get(pGridCellA, x, y);
                    if (obj)
                    {
                        Inner* r = (Inner*)TESObjectCELL_GetLand(obj);
                        if (r && r->p)
                        {
                            TESObjectLAND_InitDistantTextureBlending(TESObjectCELL_GetLand(obj));
                        }
                    }
                    ++y;
                } while (y < uGridsToLoad_uValue_str);
            }
            ++x;
        } while (x < uGridsToLoad_uValue_str);
    }
}
}   // namespace ns_TES_InitDistantTextureBlending

// @f4 0x1400fec00  shared/fileio/TES.cpp:10222
extern "C" {
extern uint32_t uGridsToLoad_uValue_str;
void** GridCellArray_Get(void* grid, uint32_t row, uint32_t column);
void TESObjectCELL_ActivateAllSubmergedReferencesIslands(void* cell);
}

// src: reasoned name from the single-cell and grid traversal paths.
void ProcessLoadedCells(void* world)
{
    unsigned char* state = static_cast<unsigned char*>(world);
    void* cell = *reinterpret_cast<void**>(state + 0x58);
    if (cell) {
        return TESObjectCELL_ActivateAllSubmergedReferencesIslands(cell);
    }

    for (uint32_t row = 0; row < uGridsToLoad_uValue_str; ++row) {
        for (uint32_t column = 0; column < uGridsToLoad_uValue_str; ++column) {
            void* grid = *reinterpret_cast<void**>(state + 0x18);
            void* gridCell = *GridCellArray_Get(grid, row, column);
            if (gridCell) {
                TESObjectCELL_ActivateAllSubmergedReferencesIslands(gridCell);
            }
        }
    }
}

// @f4 0x1400fec90  shared/fileio/TES.cpp:10249
// inc dword ptr [rcx + 0x120]. // src: reasoned name

void TES_IncrementPlaceableWaterCount(void* self, void* a2)
{
    ++(*(int *)&((fields::TES *)self)->iPlaceableWaterCount);
}

// @f4 0x1400feca0  shared/fileio/TES.cpp:10254
namespace ns_TES_DecrementPlaceableWaterCount {
// dec dword ptr [rcx + 0x120]. // src: reasoned name

void TES_DecrementPlaceableWaterCount(void* self, void* a2)
{
    --(*(int *)&((fields::TES *)self)->iPlaceableWaterCount);
}
}   // namespace ns_TES_DecrementPlaceableWaterCount

// @f4 0x1400fecb0  shared/fileio/TES.cpp:10260
namespace ns_TES_QPlaceableWaterCount {
struct TES {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    unsigned int iPlaceableWaterCount;
    unsigned int QPlaceableWaterCount();
};

unsigned int TES::QPlaceableWaterCount()
{
    return iPlaceableWaterCount;
}
}   // namespace ns_TES_QPlaceableWaterCount

// @f4 0x1400fed60  shared/fileio/TES.cpp:10349
namespace ns_TES_ProcessEvent_PositionPlayerEvent {
struct RenderSystem;
struct SceneManager;
struct WorldStreaming;
struct WorldEffects;

extern bool bUseMenuLoadThreadPrefs_uValue_str;
extern RenderSystem* pIOManager_2;
extern SceneManager* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern WorldStreaming* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern WorldEffects* pExteriorCellLoader;

void BSSystemFileStreamer_SetThreadAffinityEnabled(bool enabled);
void BSTextureStreamer_SetThreadAffinityEnabled(bool enabled);
void BGSCombinedCellGeometryDB_SetThreadAffinityEnabled(bool enabled);
void IOManager_SetThreadAffinityEnabled(RenderSystem* renderer, bool enabled);
void ModelLoader_SetThreadAffinityEnabled(SceneManager* scene, bool enabled);
void BGSDynamicPersistenceManager_Resume(WorldStreaming* streaming);
void BGSDynamicPersistenceManager_Pause(WorldStreaming* streaming);
void ExteriorCellLoader_CancelAllCellLoads(WorldEffects* effects);

inline void SetWorldSystemsEnabled(bool enabled)
{
    if (bUseMenuLoadThreadPrefs_uValue_str)
    {
        BSSystemFileStreamer_SetThreadAffinityEnabled(enabled);
        BSTextureStreamer_SetThreadAffinityEnabled(enabled);
        BGSCombinedCellGeometryDB_SetThreadAffinityEnabled(enabled);
        IOManager_SetThreadAffinityEnabled(pIOManager_2, enabled);
        ModelLoader_SetThreadAffinityEnabled(BSTSingletonSDMBase_pinstanceS_ModelLoader, enabled);
    }
}

struct PositionPlayerEvent
{
    enum State
    {
        Suspend = 0,
        Resume = 3
    };

    State state;
};

struct TES
{
    uint32_t ProcessEvent(const PositionPlayerEvent& event);
};

uint32_t TES::ProcessEvent(const PositionPlayerEvent& arEvent)
{
    switch (arEvent.state)
    {
    case PositionPlayerEvent::Resume:
        SetWorldSystemsEnabled(true);
        BGSDynamicPersistenceManager_Resume(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
        break;
    case PositionPlayerEvent::Suspend:
        SetWorldSystemsEnabled(false);
        ExteriorCellLoader_CancelAllCellLoads(pExteriorCellLoader);
        BGSDynamicPersistenceManager_Pause(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager);
        break;
    }

    return Continue;
}
}   // namespace ns_TES_ProcessEvent_PositionPlayerEvent

// @f4 0x1400fee20  shared/fileio/TES.cpp:10766
namespace ns_TES_FindClosestReferenceOfBaseObjectWithinRadius {
// twin propagate: copied from matched 0x1400ff130 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400fee20 (bool TES::FindClosestReferenceOfBaseObjectWithinRadius(const TESBoundObject& arBaseObject)), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float real_7f7fffff;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_FindClosestReference(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool TES_FindClosestReferenceOfBaseObjectWithinRadius(const void* self, const void* arBaseObject, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = real_7f7fffff;

    FilterBaseObjectStub filterBaseObject;
    filterBaseObject.m_pBaseObjects = arBaseObject;
    filterBaseObject.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &filterBaseObject;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_FindClosestReference(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace ns_TES_FindClosestReferenceOfBaseObjectWithinRadius

// @f4 0x1400feec0  shared/fileio/TES.cpp:10781
namespace ns_TES_FindRandomReferenceOfBaseObjectWithinRadius {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR {
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject counted;

};

struct NodeRef {
    TESObjectREFR* node;
};

struct NodeList {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
    NodeRef* begin() { return static_cast<NodeRef*>(allocator.data); }
};

struct SearchOrigin {
    uint64_t origin;
    NodeList** list;
};

struct SearchFilter {
    SearchOrigin* origin;
    uint64_t target;
    float radius;
    float radiusSquared;
    bool exact;
    bool unused;
};

struct Visitor {
    SearchFilter* filter;
};

struct Space;

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
uint32_t BSRandom_UnsignedInt_uint(uint32_t limit);
void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_CollectReferences(Space* space, Visitor* visitor, uint64_t target, float radius);

// Collects candidates within a radius into a temporary list, picks one at random into the output.
bool TES_FindRandomReferenceOfBaseObjectWithinRadius(Space* space, uint64_t origin, uint64_t target, float afRadius, NodeRef* aspOutRef)
{
    NodeList refs;
    refs.allocator.heap = 0;
    refs.allocator.data = 0;
    refs.allocator.capacity = 0;
    BSTArrayBase_ctor(&refs.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&refs.allocator);
    BSTArrayBase_InitialReserve(&refs.base, &functor, 0x20, 8);
    NodeList* listPtr = &refs;
    SearchOrigin filterBaseObject = { origin, &listPtr };
    SearchFilter filter = { &filterBaseObject, target, afRadius, afRadius * afRadius, true, false };
    Visitor visitor = { &filter };
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_CollectReferences(space, &visitor, target, afRadius);
    if (refs.base.size != 0) {
        uint32_t index = BSRandom_UnsignedInt_uint(refs.base.size);
        TESObjectREFR* previous = aspOutRef->node;
        TESObjectREFR* chosen = refs.begin()[index].node;
        if (previous != chosen) {
            if (chosen)
                chosen->counted.IncRef();
            aspOutRef->node = chosen;
            if (previous)
                previous->counted.DecRef();
        }
    }
    bool found = aspOutRef->node != 0;
    if (refs.allocator.data) {
        NodeRef* it = refs.begin();
        if (refs.base.size) {
            size_t n = refs.base.size;
            do {
                if (it->node)
                    it->node->counted.DecRef();
                ++it;
                --n;
            } while (n);
        }
        BSScrapArrayAllocator_Deallocate(&refs.allocator);
        refs.base.size = 0;
    }
    BSTArrayBase_dtor(&refs.base);
    return found;
}
}   // namespace ns_TES_FindRandomReferenceOfBaseObjectWithinRadius

// @f4 0x1400ff050  shared/fileio/TES.cpp:10803
namespace ns_TES_CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius {
// TES_CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius: 101 bytes.
// Real name (PC_PDB_2019): TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius
// Declaration: bool TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(BSScrapArray<TESBoundObject*> const& arBaseObjectsA, NiPoint3 const& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
// Decorated: ?CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius@TES@@QEBA_NAEBV?$BSScrapArray@PEAVTESBoundObject@@@@AEBVNiPoint3@@MAEAV?$BSScrapArray@V?$NiPointer@VTESObjectREFR@@@@@@@Z
// Locals: filterBaseObject, collectRefs
// Original source file: Shared/FileIO/TES.cpp
// Tag it: // src: PC_PDB_2019 0x1400ff050   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1400ff050` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1400ff050
class TESBoundObject;
class TESObjectREFR;
template <class T> class NiPointer { public: T* m_pObject; };
template <class T> class BSScrapArray {
public:
    T* pBuffer;
    unsigned int uiBufferSize;
    void* pAllocator;
    unsigned int uiSize;
};

namespace {
struct FilterBaseObject {
    const BSScrapArray<TESBoundObject*>* pBaseObjects;
    BSScrapArray<NiPointer<TESObjectREFR> >** ppOutRefs;
};
struct CollectRefs {
    const FilterBaseObject* pFilter;
    const NiPoint3* pCenter;
    float fRadius;
    float fRadiusSquared;
    bool bFirst;
    bool bSecond;
};
}

void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(const class TES* pTES, CollectRefs* const& rCollect, const NiPoint3& arCenter, float afRadius);

class TES {
public:
    bool CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const;
};

bool TES::CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius(const BSScrapArray<TESBoundObject*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
{
    BSScrapArray<NiPointer<TESObjectREFR> >* pOutRefs = &arOutRefsA;
    FilterBaseObject filterBaseObject = { &arBaseObjectsA, &pOutRefs };
    CollectRefs collectRefs = { &filterBaseObject, &arCenter, afRadius, afRadius * afRadius, true, false };
    CollectRefs* pCollectRefs = &collectRefs;
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(this, pCollectRefs, arCenter, afRadius);
    return arOutRefsA.uiSize > 0;
}
}   // namespace ns_TES_CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius

// @f4 0x1400ff0c0  shared/fileio/TES.cpp:10833
namespace ns_TES_CollectAllReferencesWithKeywordsWithinRadius {
// TES_CollectAllReferencesOfAnyBaseObjectOfSetWithinRadius: 101 bytes.
// Real name (PC_PDB_2019): TES::CollectAllReferencesWithKeywordsWithinRadius
// Declaration: bool TES::CollectAllReferencesWithKeywordsWithinRadius(BSScrapArray<BGSKeyword*> const& arBaseObjectsA, NiPoint3 const& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
// Decorated: ?CollectAllReferencesWithKeywordsWithinRadius@TES@@QEBA_NAEBV?$BSScrapArray@PEAVBGSKeyword@@@@AEBVNiPoint3@@MAEAV?$BSScrapArray@V?$NiPointer@VTESObjectREFR@@@@@@@Z
// Locals: filterBaseObject, collectRefs
// Original source file: Shared/FileIO/TES.cpp
// Tag it: // src: PC_PDB_2019 0x1400ff050   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1400ff050` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1400ff050
class BGSKeyword;
class TESObjectREFR;
template <class T> class NiPointer { public: T* m_pObject; };
template <class T> class BSScrapArray {
public:
    T* pBuffer;
    unsigned int uiBufferSize;
    void* pAllocator;
    unsigned int uiSize;
};

namespace {
struct FilterBaseObject {
    const BSScrapArray<BGSKeyword*>* pBaseObjects;
    BSScrapArray<NiPointer<TESObjectREFR> >** ppOutRefs;
};
struct CollectRefs {
    const FilterBaseObject* pFilter;
    const NiPoint3* pCenter;
    float fRadius;
    float fRadiusSquared;
    bool bFirst;
    bool bSecond;
};
}

void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_CollectReferences(const class TES* pTES, CollectRefs* const& rCollect, const NiPoint3& arCenter, float afRadius);

class TES {
public:
    bool CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const;
};

bool TES::CollectAllReferencesWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arBaseObjectsA, const NiPoint3& arCenter, float afRadius, BSScrapArray<NiPointer<TESObjectREFR> >& arOutRefsA) const
{
    BSScrapArray<NiPointer<TESObjectREFR> >* pOutRefs = &arOutRefsA;
    FilterBaseObject filterBaseObject = { &arBaseObjectsA, &pOutRefs };
    CollectRefs collectRefs = { &filterBaseObject, &arCenter, afRadius, afRadius * afRadius, true, false };
    CollectRefs* pCollectRefs = &collectRefs;
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_CollectReferences(this, pCollectRefs, arCenter, afRadius);
    return arOutRefsA.uiSize > 0;
}
}   // namespace ns_TES_CollectAllReferencesWithKeywordsWithinRadius

// @f4 0x1400ff130  shared/fileio/TES.cpp:10819
namespace ns_TES_FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius {
// src: PC_PDB_2019 0x1400ff130 (TES::FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float real_7f7fffff;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool TES_FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius(const void* self, const void* arBaseObjectsA, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = real_7f7fffff;

    FilterBaseObjectStub filterBaseObject;
    filterBaseObject.m_pBaseObjects = arBaseObjectsA;
    filterBaseObject.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &filterBaseObject;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace ns_TES_FindClosestReferenceOfAnyBaseObjectOfSetWithinRadius

// @f4 0x1400ff1d0  shared/fileio/TES.cpp:10864
namespace ns_TES_FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR {
    uint64_t field_00;
    uint64_t SourceFiles;
    uint64_t field_10;
    uint64_t field_18;
    NiRefObject counted;

};

struct NodeRef {
    TESObjectREFR* node;
};

struct NodeList {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
    NodeRef* begin() { return static_cast<NodeRef*>(allocator.data); }
};

struct SearchOrigin {
    uint64_t origin;
    NodeList** list;
};

struct SearchFilter {
    SearchOrigin* origin;
    uint64_t target;
    float radius;
    float radiusSquared;
    bool exact;
    bool unused;
};

struct Visitor {
    SearchFilter* filter;
};

struct Space;

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);
uint32_t BSRandom_UnsignedInt_uint(uint32_t limit);
void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(Space* space, Visitor* visitor, uint64_t target, float radius);

// Collects candidates within a radius into a temporary list, picks one at random into the output.
bool TES_FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius(Space* space, uint64_t origin, uint64_t target, float afRadius, NodeRef* aspOutRef)
{
    NodeList refs;
    refs.allocator.heap = 0;
    refs.allocator.data = 0;
    refs.allocator.capacity = 0;
    BSTArrayBase_ctor(&refs.base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&refs.allocator);
    BSTArrayBase_InitialReserve(&refs.base, &functor, 0x20, 8);
    NodeList* listPtr = &refs;
    SearchOrigin filterBaseObject = { origin, &listPtr };
    SearchFilter filter = { &filterBaseObject, target, afRadius, afRadius * afRadius, true, false };
    Visitor visitor = { &filter };
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(space, &visitor, target, afRadius);
    if (refs.base.size != 0) {
        uint32_t index = BSRandom_UnsignedInt_uint(refs.base.size);
        TESObjectREFR* previous = aspOutRef->node;
        TESObjectREFR* chosen = refs.begin()[index].node;
        if (previous != chosen) {
            if (chosen)
                chosen->counted.IncRef();
            aspOutRef->node = chosen;
            if (previous)
                previous->counted.DecRef();
        }
    }
    bool found = aspOutRef->node != 0;
    if (refs.allocator.data) {
        NodeRef* it = refs.begin();
        if (refs.base.size) {
            size_t n = refs.base.size;
            do {
                if (it->node)
                    it->node->counted.DecRef();
                ++it;
                --n;
            } while (n);
        }
        BSScrapArrayAllocator_Deallocate(&refs.allocator);
        refs.base.size = 0;
    }
    BSTArrayBase_dtor(&refs.base);
    return found;
}
}   // namespace ns_TES_FindRandomReferenceOfAnyBaseObjectOfSetWithinRadius

// @f4 0x1400ff360  shared/fileio/TES.cpp:10849
namespace ns_TES_FindClosestReferenceWithKeywordsWithinRadius {
// twin propagate: copied from matched 0x1400ff130 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400ff360 (bool TES::FindClosestReferenceWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword *>& arKeywordA)), skeleton-driven port.
// Stand-ins: the closest-reference state, the base-object filter, the radius filter and the functor wrapper.

extern float real_7f7fffff;

struct NiPointerStub {
    void* m_pObject;
};

struct FindClosestRefStub {
    NiPoint3 m_center;
    float m_fBestDistSq;
    NiPointerStub* m_pOut;
};

struct FilterBaseObjectStub {
    const void* m_pBaseObjects;
    FindClosestRefStub* m_pClosest;
};

struct FilterRadiusStub {
    FilterBaseObjectStub* m_pInner;
    const NiPoint3* m_pCenter;
    float m_fRadius;
    float m_fRadiusSq;
    bool m_bFlag0;
    bool m_bFlag1;
};

struct ForEachFuncStub {
    FilterRadiusStub* m_pFilter;
};

extern int TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_FindClosestReference(const void* self, const ForEachFuncStub* func, const NiPoint3* center, float radius);

bool TES_FindClosestReferenceWithKeywordsWithinRadius(const void* self, const void* arKeywordA, const NiPoint3* arCenter, float afRadius,
                   NiPointerStub* aspOutRef)
{
    FindClosestRefStub closestRef;
    closestRef.m_center = *arCenter;
    closestRef.m_fBestDistSq = real_7f7fffff;

    FilterBaseObjectStub filterBaseObject;
    filterBaseObject.m_pBaseObjects = arKeywordA;
    filterBaseObject.m_pClosest = &closestRef;

    FilterRadiusStub filter;
    filter.m_pInner = &filterBaseObject;
    filter.m_pCenter = arCenter;
    filter.m_fRadius = afRadius;
    filter.m_fRadiusSq = afRadius * afRadius;
    filter.m_bFlag0 = true;
    filter.m_bFlag1 = false;

    closestRef.m_pOut = aspOutRef;

    ForEachFuncStub func;
    func.m_pFilter = &filter;

    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_FindClosestReference(self, &func, arCenter, afRadius);
    return aspOutRef->m_pObject != 0;
}
}   // namespace ns_TES_FindClosestReferenceWithKeywordsWithinRadius

// @f4 0x1400ff400  shared/fileio/TES.cpp:4825
namespace ns_TES_ProcessEvent_BSResource {
// Returns zero.
int TES_ProcessEvent_BSResource()
{
    return Continue;
}
}   // namespace ns_TES_ProcessEvent_BSResource

// @f4 0x1400ff410  shared/fileio/TES.cpp:2958
namespace ns_TES_AllCellsInGridLoaded {
class TESObjectCELL;

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

extern unsigned int uGridsToLoad_uValue_str;          // uGridsToLoad
extern unsigned int iExteriorBufferSize_uValue_str;          // exterior cell buffer size
extern TESObjectCELL** PreloadedExtCellA;       // PreloadedExtCellA data
extern unsigned int PreloadedExtCellA_iSize;          // PreloadedExtCellA size

class TES
{
public:
    bool AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiGridX, int aiGridY);

    char pad00[0x18];
    GridCellArray* pGridCellA;              // 0x18
    char pad20[0x68 - 0x20];
    TESObjectCELL** pExteriorBuffer;        // 0x68
};

// src: PC_PDB_2019 0x1400ff410
bool TES::AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiGridX, int aiGridY)
{
    if (!apWorldSpace)
        return false;

    unsigned int uiHalf = uGridsToLoad_uValue_str >> 1;
    int iStartX = aiGridX - uiHalf;
    int iStartY = aiGridY - uiHalf;
    for (unsigned int x = 0; x < uGridsToLoad_uValue_str; ++x)
    {
        for (unsigned int y = 0; y < uGridsToLoad_uValue_str; ++y)
        {
            GridCell* pGridCell = pGridCellA->Get(x, y);
            if (!pGridCell)
                continue;

            TESObjectCELL* pCell = pGridCell->pCell;
            if (!pCell)
            {
                pCell = apWorldSpace->GetCellFromKey(((short)(x + iStartX) << 16) | (unsigned short)(y + iStartY));
                if (!pCell)
                    return false;
            }

            bool bLoaded = false;
            for (unsigned int i = 0; i < iExteriorBufferSize_uValue_str && !bLoaded; ++i)
                bLoaded = pExteriorBuffer[i] == pCell;
            if (!bLoaded)
            {
                int iIndex = -1;
                for (unsigned int i = 0; i < PreloadedExtCellA_iSize && iIndex == -1; ++i)
                {
                    if (PreloadedExtCellA[i] == pCell)
                        iIndex = i;
                }
                bLoaded = iIndex != -1;
            }
            if (!bLoaded)
                return false;
        }
    }
    return true;
}
}   // namespace ns_TES_AllCellsInGridLoaded

// @f4 0x1400ff560  shared/fileio/TES.cpp:10918
namespace ns_TES_SetMenuLoadThreadPrefs {
extern "C" {
extern uint8_t bUseMenuLoadThreadPrefs_uValue_str;
extern void* pIOManager_2;
extern void* BSTSingletonSDMBase_pinstanceS_ModelLoader;

void BSSystemFileStreamer_SetThreadAffinityEnabled(bool enabled);
void BSTextureStreamer_SetThreadAffinityEnabled(bool enabled);
void BGSCombinedCellGeometryDB_SetThreadAffinityEnabled(bool enabled);
void IOManager_SetThreadAffinityEnabled(void* subsystem, bool enabled);
void ModelLoader_SetThreadAffinityEnabled(void* subsystem, bool enabled);
}

// src: reasoned name from the inverted disable flag passed to five subsystem routines.
void SetSubsystemsDisabled(void*, bool aMenuLoadThreadPrefs)
{
    if (bUseMenuLoadThreadPrefs_uValue_str) {
        const bool enabled = !aMenuLoadThreadPrefs;
        BSSystemFileStreamer_SetThreadAffinityEnabled(enabled);
        BSTextureStreamer_SetThreadAffinityEnabled(enabled);
        BGSCombinedCellGeometryDB_SetThreadAffinityEnabled(enabled);
        IOManager_SetThreadAffinityEnabled(pIOManager_2, enabled);
        ModelLoader_SetThreadAffinityEnabled(BSTSingletonSDMBase_pinstanceS_ModelLoader, enabled);
    }
}
}   // namespace ns_TES_SetMenuLoadThreadPrefs

// @f4 0x1400ff5d0  shared/fileio/TES.cpp:957
namespace ns_TES_CullGridCells {
class NiCamera;                 // src: PDB 1.10.155
class NiPoint3;                 // src: PDB 1.10.155
class NiNode;                   // src: PDB 1.10.155
class NiDirectionalLight;       // src: PDB 1.10.155
class NiFogProperty;            // src: PDB 1.10.155
class GridDistantArray;         // src: PDB 1.10.155
class TESDataHandler;           // src: PDB 1.10.155
class TESWorldSpace;            // src: PDB 1.10.155
class TESObjectCELL;
class GridCellArray;

// One entry of the loaded grid block.
struct GridCell                       // src: PDB 1.10.155
{
    TESObjectCELL* pCell;             // 0x00
};

class ExtraDataList                   // src: PDB 1.10.155
{
public:
    TESWorldSpace* GetInteriorLODWorldSpace() const;
};

class TESObjectCELL                   // src: PDB 1.10.155
{
public:
    void Detach(bool abRemove, bool abUpdate);
    void AttachModels(bool abAttach);
    void RegisterCombinedObjectVisibility();

    char pad00[0x44];
    unsigned char cCellState;         // 0x44
    char pad45[0x03];
    ExtraDataList* spExtraList;       // 0x48
};

class GridCellArray                   // src: PDB 1.10.155
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;
    void AttachToWorld(NiNode* apRoot, unsigned int auiX, unsigned int auiY);
};

class TESWorldSpace                   // src: PDB 1.10.155
{
public:
    void AttachPortalGraph();
    void DetachPortalGraph();
};

class BGSTerrainManager               // src: PDB 1.10.155
{
public:
    static void Show();
    static void Hide();
};

class NiUpdateData                    // src: PDB 1.10.155
{
public:
    float fTime;                      // 0x00
    NiCamera* pCamera;                // 0x08
    unsigned int Flags;               // 0x10
    unsigned int RenderObjects;       // 0x14
    unsigned int FadeNodeDepth;       // 0x18
};

class NiAVObject                      // src: PDB 1.10.155
{
public:
    void Update(NiUpdateData& akUpdateData);
};

class NiNode : public NiAVObject       // src: PDB 1.10.155
{
};

class TES                             // src: PDB 1.10.155
{
public:
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);

protected:
    void CullGridCells(bool abDisable, const NiPoint3* apPoint);

public:
    char pad00[0x10];                 // vtable, second event sink
    GridDistantArray* pGridDistantA;  // 0x10
    GridCellArray* pGridCellA;        // 0x18
    NiNode* pObjRoot;                 // 0x20
    NiNode* pLODLandRoot;             // 0x28
    NiNode* pObjLODWaterRoot;         // 0x30
    NiDirectionalLight* pObjLight;    // 0x38
    NiFogProperty* pObjFog;           // 0x40
    int iCurrentGridX;                // 0x48
    int iCurrentGridY;                // 0x4c
    int iCurrentQueuedX;              // 0x50
    int iCurrentQueuedY;              // 0x54
    TESObjectCELL* pInteriorCell;     // 0x58
    char pad60[0x78];
    TESWorldSpace* pWorldSpace;       // 0xd8
};

extern unsigned int uGridsToLoad_uValue_str;    // uGridsToLoad
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // TESDataHandler::pinstanceS

void TES::CullGridCells(bool abDisable, const NiPoint3* apPoint) // src: PC_PDB_2019 0x1400ff5d0
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler == nullptr)
        return;

    for (unsigned int uiX = 0; uiX < uGridsToLoad_uValue_str; ++uiX)
    {
        for (unsigned int uiY = 0; uiY < uGridsToLoad_uValue_str; ++uiY)
        {
            TESObjectCELL* pCell = pGridCellA->Get(uiX, uiY)->pCell;
            if (abDisable)
            {
                if (pCell != nullptr && pCell->cCellState == 8)
                    pCell->Detach(false, false);
            }
            else if (pCell != nullptr && pCell->cCellState == 4)
            {
                pGridCellA->AttachToWorld(pObjRoot, uiX, uiY);
                pCell->AttachModels(false);
                pCell->RegisterCombinedObjectVisibility();
            }
        }
    }

    if (abDisable)
    {
        TESObjectCELL* pInterior = pInteriorCell;
        if (pInterior == nullptr)
        {
            if (iCurrentGridX == 0x7FFFFFFF || iCurrentGridY == 0x7FFFFFFF)
                pInterior = nullptr;
            else
                pInterior = GetGridCellCell(iCurrentGridX, iCurrentGridY);
        }
        if (pInterior->spExtraList->GetInteriorLODWorldSpace() != nullptr)
            BGSTerrainManager::Show();
        else
            BGSTerrainManager::Hide();
    }
    else
    {
        BGSTerrainManager::Show();
    }

    if (pWorldSpace != nullptr)
    {
        if (abDisable)
            pWorldSpace->DetachPortalGraph();
        else
            pWorldSpace->AttachPortalGraph();
    }

    NiUpdateData UpdateData;
    UpdateData.pCamera = nullptr;
    UpdateData.Flags = 0;
    UpdateData.RenderObjects = 0;
    UpdateData.FadeNodeDepth = 0;
    UpdateData.fTime = 0.0f;
    pLODLandRoot->Update(UpdateData);
}
}   // namespace ns_TES_CullGridCells

// @f4 0x1400ff750  shared/fileio/TES.cpp:2094
namespace ns_TES_LoadGridCell_int {
struct UnkCellData;
struct UnkCellExtra;
struct UnkCellFactory;
struct UnkGridLoader;
struct UnkGridState;
struct UnkLoadQueue;

// A cell: only the fields this function reads or writes.
struct TESObjectCELL
{
    void* vtable;                      // 00
    uint64_t SourceFiles;                    // 08
    uint32_t iFormFlags;                    // 10
    uint32_t iFormID;                   // 14
    uint64_t unk18;                    // 18
    uint64_t unk20;                    // 20
    uint64_t strFullName;                    // 28
    uint64_t GrassCreateLock;                    // 30
    uint64_t GrassTaskLock;                    // 38
    uint16_t sCellFlags;                    // 40
    uint16_t sCellGameFlags;                    // 42
    uint8_t cCellState;                     // 44
    uint8_t bAutoWaterLoaded;                     // 45
};

// The world space the cell lives in: only the field this function reads.
struct TESWorldSpace
{
    void* vtable;                      // 00
};

// The object that loads cells into the loaded grid.
struct TES
{
    void* vtable;                        // 00
    uint64_t unk08;                      // 08
    uint64_t pGridDistantA;                      // 10
    UnkGridLoader* pGridCellA;       // 18
    UnkGridState* pObjRoot;   // 20
    uint64_t pLODLandRoot;                      // 28
    uint64_t pObjLODWaterRoot;                      // 30
    uint64_t pObjLight;                      // 38
    uint64_t pObjFog;                      // 40
    uint64_t unk48;                      // 48
    uint64_t unk50;                      // 50
    uint64_t pInteriorCell;                      // 58
    uint64_t pInteriorBuffer;                      // 60
    uint64_t pExteriorBuffer;                      // 68
    uint64_t unk70;                      // 70
    uint64_t unk78;                      // 78
    uint64_t pfnTACCallbackFunc;                      // 80
    uint64_t pTACCallbackData;                      // 88
    uint64_t pTACRegionFilter;                      // 90
    uint64_t pSky;                      // 98
    uint64_t listActiveImageSpaceModifiers_m_item;                      // A0
    uint64_t listActiveImageSpaceModifiers_m_pkNext;                      // A8
    uint64_t unkB0;                      // B0
    uint64_t CellCaptureStartTime;                      // B8
    uint8_t bDisablePercentageUpdate;                       // C0
    bool bShowLANDborders;                          // C1
    uint16_t unkC2;                      // C2
    uint32_t unkC4;                      // C4
    uint64_t unkC8;                      // C8
    uint64_t unkD0;                      // D0
    TESWorldSpace* pWorldSpace; // D8
    void LoadGridCell(int32_t gridX, int32_t gridY, int32_t cellX, int32_t cellY);
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern UnkLoadQueue* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
extern uint8_t TESWaterSystem_bUseWater_uValue_str;
extern const char str_empty[];

TESObjectCELL* TESWorldSpace_LoadCell(TESWorldSpace* worldSpace, int32_t cellX, int32_t cellY);
void* TESDataHandler_GetCellFromCellCoord(void* factory, int32_t cellX, int32_t cellY, void* worldSpace, bool create);
void TESWorldSpace_AssignPersistentRefsToCell(TESWorldSpace* worldSpace, TESObjectCELL* cell);
void TESObjectCELL_SetHasTempData(TESObjectCELL* cell, bool value);
UnkCellExtra* TESObjectCELL_GetLocation(TESObjectCELL* cell);
void BGSLocation_LoadLocation(UnkCellExtra* extra);
void BGSLargeRefData_PromoteLargeRefsForCell(void* cellList, TESObjectCELL* cell);
bool GridCellArray_GetAttached(UnkGridLoader* grid, int32_t gridX, int32_t gridY);
void TES_AddToInteriorBuffer(TES* loader, TESObjectCELL* cell);
void TES_AddToExteriorBuffer(TES* loader, TESObjectCELL* cell);
int32_t TESObjectCELL_GetDataY(TESObjectCELL* cell);
int32_t TESObjectCELL_GetDataX(TESObjectCELL* cell);
int BSsprintf_char_uint64(char* buffer, size_t bufferSize, const char* format, ...);
void GridCellArray_Set_TESObjectCELL(UnkGridLoader* grid, int32_t gridX, int32_t gridY, TESObjectCELL* cell);
void GridCellArray_AttachToWorld(UnkGridLoader* grid, UnkGridState* state, int32_t gridX, int32_t gridY);
UnkCellData* TESObjectCELL_GetLand(TESObjectCELL* cell);
void TESObjectLAND_LoadVertices(UnkCellData* data, bool first, bool second);
void TESObjectLAND_GetMinMaxLandHeight(UnkCellData* data, float* value);
float TESObjectCELL_GetExteriorWaterHeight(TESObjectCELL* cell);
void BGSAutoWater_GeneratePlaceableWaterForCell(UnkLoadQueue* queue, TESObjectCELL* cell);
void TESObjectLAND_DrawLandBorder(UnkCellData* data, bool value, bool other);

void TES::LoadGridCell(int32_t aiGridX, int32_t aiGridY, int32_t aiCellX, int32_t aiCellY)
{
    if (pWorldSpace == 0)
    {
        return;
    }

    TESObjectCELL* cell = TESWorldSpace_LoadCell(pWorldSpace, aiCellX, aiCellY);
    if (cell == 0)
    {
        cell = static_cast<TESObjectCELL*>(
            TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, static_cast<int16_t>(aiCellX), static_cast<int16_t>(aiCellY),
                          pWorldSpace, true));
        TESWorldSpace_AssignPersistentRefsToCell(pWorldSpace, cell);
        TESObjectCELL_SetHasTempData(cell, true);
        UnkCellExtra* extra = TESObjectCELL_GetLocation(cell);
        if (extra != 0)
        {
            BGSLocation_LoadLocation(extra);
        }
        BGSLargeRefData_PromoteLargeRefsForCell(reinterpret_cast<char*>(pWorldSpace) + 0x258, cell);
    }

    if (GridCellArray_GetAttached(pGridCellA, aiGridX, aiGridY))
    {
        if (cell != 0)
        {
            if (cell->sCellFlags & 1)
            {
                TES_AddToInteriorBuffer(this, cell);
            }
            else
            {
                TES_AddToExteriorBuffer(this, cell);
            }
        }
        return;
    }

    uint32_t formID = cell->iFormID;
    int32_t cellGridY = TESObjectCELL_GetDataY(cell);
    int32_t cellGridX = TESObjectCELL_GetDataX(cell);
    char pmessage[260];
    BSsprintf_char_uint64(pmessage, sizeof(pmessage), "Loading cell...%s (%i, %i) (%08X)", str_empty,
                  cellGridX, cellGridY, formID);
    GridCellArray_Set_TESObjectCELL(pGridCellA, aiGridX, aiGridY, cell);
    GridCellArray_AttachToWorld(pGridCellA, pObjRoot, aiGridX, aiGridY);

    UnkCellData* data = TESObjectCELL_GetLand(cell);
    TESObjectLAND_LoadVertices(data, true, true);
    float extents;
    TESObjectLAND_GetMinMaxLandHeight(TESObjectCELL_GetLand(cell), &extents);

    // The loader marks the cell as pending while its data is below the limit.
    if (!(extents >= TESObjectCELL_GetExteriorWaterHeight(cell)))
    {
        cell->sCellFlags |= 2;
    }
    else
    {
        cell->sCellFlags &= ~2;
    }

    if (TESWaterSystem_bUseWater_uValue_str != 0)
    {
        uint8_t shifted = static_cast<uint8_t>(cell->sCellFlags >> 1);
        if ((shifted & 1) && cell->bAutoWaterLoaded == 0)
        {
            BGSAutoWater_GeneratePlaceableWaterForCell(BSTSingletonSDMBase_pinstanceS_BGSAutoWater, cell);
        }
    }
    TESObjectLAND_DrawLandBorder(data, bShowLANDborders, false);
}
}   // namespace ns_TES_LoadGridCell_int

// @f4 0x140100140  shared/fileio/TES.cpp:3230
namespace ns_TES_DetachGridCells {
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void GridCellArray_EnableQueuedCellAttachDetach(void* self, uint8_t flag);
extern "C" void TESObjectLAND_ClearLandShaderBuffers();

class GridCellArray;
struct TES {
    uint8_t unk00[0x18];
    GridCellArray* pGridCellA;
};

extern "C" void TES_DetachGridCells(TES* self)
{
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler == nullptr) {
        return;
    }
    void* p = self->pGridCellA;
    GridCellArray_EnableQueuedCellAttachDetach(p, 0);
    void* obj = self->pGridCellA;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*)>(vtbl[1])(obj);
    TESObjectLAND_ClearLandShaderBuffers();
    GridCellArray_EnableQueuedCellAttachDetach(p, 1);
}
}   // namespace ns_TES_DetachGridCells

// @f4 0x1401001e0  shared/fileio/TES.cpp:4163
namespace ns_TES_AddToTransitionCellBuffer {
// src: PC_PDB_2019 0x1401001e0
// void TES::AddToTransitionCellBuffer(TESObjectCELL& arCell) (Shared/FileIO/TES.cpp): moves the cell to the front
// of the transition cell buffer, inserting it there if it is not in the buffer yet.

class TESObjectCELL;

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    int Find(const T& arItem) const
    {
        int iIndex = -1;
        unsigned int i = 0;
        if (size) {
            const T* pItems = (const T*)data;
            do {
                if (iIndex != -1)
                    break;
                if (*pItems == arItem)
                    iIndex = i;
                ++i;
                ++pItems;
            } while (i < size);
        }
        return iIndex;
    }

    void RemoveAt(unsigned int auiIndex)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    void Insert(unsigned int auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        if (BSTArrayBase_InsertUninitialized(this, functor, data, capacity, auiIndex, sizeof(T))) {
            T* pSlot = &((T*)data)[auiIndex];
            if (pSlot)
                *pSlot = arItem;
        }
    }
};

extern BSTArray<TESObjectCELL*> TransitionCellA;   // TES::TransitionCellA, the transition cell buffer

// src: PC_PDB_2019 (TES, reduced)
class TES
{
protected:
    void AddToTransitionCellBuffer(TESObjectCELL& arCell);
};

void TES::AddToTransitionCellBuffer(TESObjectCELL& arCell)
{
    TESObjectCELL* pCell = &arCell;
    int iIndex = TransitionCellA.Find(pCell);
    if (iIndex != 0) {
        if (iIndex != -1)
            TransitionCellA.RemoveAt(iIndex);
        TransitionCellA.Insert(0, pCell);
    }
}
}   // namespace ns_TES_AddToTransitionCellBuffer

// @f4 0x140100330  shared/fileio/TES.cpp:4201
namespace ns_TES_AddToPreloadedExtCellBuffer {
struct Item;

struct ItemArrayBase : BSTArrayBase {
    bool BSTArrayBase_InsertUninitialized(IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);
};

struct ItemArray : BSTArrayHeapAllocator, ItemArrayBase {
};

extern ItemArray PreloadedExtCellA;

// Moves the item to the front of the global list, adding it when it is not there yet.
void TES_AddToPreloadedExtCellBuffer(void*, Item* arCell)
{
    ItemArray& list = PreloadedExtCellA;
    int index = -1;
    for (int i = 0; static_cast<uint32_t>(i) < list.size && index == -1; ++i) {
        if (static_cast<Item**>(list.data)[i] == arCell) {
            index = i;
        }
    }
    if (index == 0) {
        return;
    }
    if (index != -1) {
        if (list.size == 1) {
            if (list.data) {
                list.size = 0;
            }
        } else {
            list.MoveItems(list.data, index, index + 1, list.size - index - 1, sizeof(Item*));
            --list.size;
        }
    }
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list);
    if (list.BSTArrayBase_InsertUninitialized(functor, list.data, list.capacity, 0, sizeof(Item*))) {
        new (list.data) Item*(arCell);
    }
}
}   // namespace ns_TES_AddToPreloadedExtCellBuffer

// @f4 0x140100430  shared/fileio/TES.cpp:4103
namespace ns_TES_IsBuffered {
// src: reasoned name
struct TESObjectCELL {
    uint64_t unknown00;
    uint64_t SourceFiles;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint8_t flags;
};

bool TES_IsInteriorBuffered(void* context, const TESObjectCELL* entry);
bool TES_IsExteriorBuffered(void* context, const TESObjectCELL* entry);

// src: reasoned name
bool DispatchFlaggedEntry(void* context, const TESObjectCELL* apCell)
{
    if (apCell) {
        if (apCell->flags & 1)
            return TES_IsInteriorBuffered(context, apCell);

        return TES_IsExteriorBuffered(context, apCell);
    }

    return false;
}
}   // namespace ns_TES_IsBuffered

// @f4 0x140100450  shared/fileio/TES.cpp:4110
namespace ns_TES_IsInteriorBuffered {
class TESObjectCELL
{
public:
    bool IsFormFlag4() const { return (formFlags >> 4) & 1; }

    char pad00[0x10];
    uint32_t formFlags;             // 0x10
};

extern TESObjectCELL** TransitionCellA;   // TransitionCellA data
extern uint32_t TransitionCellA_iSize;          // TransitionCellA size
extern uint32_t iInteriorBufferSize_uValue_str;          // interior buffer size

class TES
{
public:
    char pad00[0x60];
    TESObjectCELL** pInteriorBuffer;    // 0x60

    bool IsInteriorBuffered(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x140100450
bool TES::IsInteriorBuffered(TESObjectCELL* apCell)
{
    bool bFound = false;
    if (apCell && apCell->IsFormFlag4())
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < TransitionCellA_iSize && index == 0xffffffff; ++i)
        {
            if (TransitionCellA[i] == apCell)
                index = i;
        }
        bFound = index != 0xffffffff;
    }
    else
    {
        for (uint32_t i = 0; i < iInteriorBufferSize_uValue_str && !bFound; ++i)
        {
            if (pInteriorBuffer[i] == apCell)
                bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_TES_IsInteriorBuffered

// @f4 0x140100500  shared/fileio/TES.cpp:4085
namespace ns_TES_AddToBuffer {
class TES;
// A game object whose flags decide which dispatcher runs.  src: reasoned name
struct TESObjectCELL {
    uint8_t pad000[0x40];
    uint8_t m_bFlags;           // 0x40
};

extern "C" void TES_AddToInteriorBuffer(void* self, TESObjectCELL* node);
extern "C" void TES_AddToExteriorBuffer(void* self, TESObjectCELL* node);

// Dispatches the node to the flagged or the plain handler.  src: reasoned name
void TES_AddToBuffer(TES* self, TESObjectCELL* apCell)
{
    if (!apCell)
        return;

    if (apCell->m_bFlags & 1)
        TES_AddToInteriorBuffer(self, apCell);
    else
        TES_AddToExteriorBuffer(self, apCell);
}
}   // namespace ns_TES_AddToBuffer

// @f4 0x140100520  shared/fileio/TES.cpp:4221
namespace ns_TES_AddToInteriorBuffer {
class TESObjectCELL : public TESForm
{
public:
    enum CELL_STATE
    {
        CS_ATTACHED = 6,
        CS_LOADED = 7,
        CS_UNLOADING = 8
    };

    bool IsTransitionCell() const { return (iFormFlags & 0x10) != 0; }
    CELL_STATE GetCellState() const { return (CELL_STATE)cCellState; }

    unsigned char pad_20[0x24];
    unsigned char cCellState; // 0x44
};

class TESDataHandler
{
public:
    void UnloadCell(TESObjectCELL* apCell);
};

extern unsigned int iInteriorBufferSize_uValue_str;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TES
{
public:
    unsigned char pad_00[0x60];
    TESObjectCELL** pInteriorBuffer; // 0x60

protected:
    void AddToTransitionCellBuffer(TESObjectCELL& arCell);
    bool IsInteriorBuffered(TESObjectCELL* apCell);
    void AddToInteriorBuffer(TESObjectCELL* apCell);
};

// src: PC_PDB_2019 0x140100520
void TES::AddToInteriorBuffer(TESObjectCELL* apCell)
{
    if (apCell && apCell->IsTransitionCell())
    {
        AddToTransitionCellBuffer(*apCell);
        return;
    }

    if (IsInteriorBuffered(apCell))
    {
        for (unsigned int i = 0; i < iInteriorBufferSize_uValue_str; ++i)
        {
            if (pInteriorBuffer[i] == apCell)
            {
                for (unsigned int j = i; j > 0; )
                {
                    unsigned int uiPrev = j - 1;
                    pInteriorBuffer[j] = pInteriorBuffer[uiPrev];
                    j = uiPrev;
                }
                pInteriorBuffer[0] = apCell;
                return;
            }
        }
        return;
    }

    int iLast = (int)iInteriorBufferSize_uValue_str - 1;
    int i = iLast;
    if (i >= 0)
    {
        do
        {
            if (i == iLast && pInteriorBuffer[i])
            {
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pInteriorBuffer[i]);
            }
            if (i == 0)
            {
                pInteriorBuffer[i] = 0;
                break;
            }
            TESObjectCELL* pPrev = pInteriorBuffer[i - 1];
            if (pPrev)
            {
                TESObjectCELL::CELL_STATE eState = pPrev->GetCellState();
                if (eState == TESObjectCELL::CS_ATTACHED || eState == TESObjectCELL::CS_LOADED || eState == TESObjectCELL::CS_UNLOADING)
                {
                    pInteriorBuffer[i] = 0;
                    break;
                }
            }
            pInteriorBuffer[i] = pPrev;
            --i;
        } while (i >= 0);
    }
    pInteriorBuffer[i] = apCell;
}
}   // namespace ns_TES_AddToInteriorBuffer

// @f4 0x140100670  shared/fileio/TES.cpp:4291
namespace ns_TES_FreeInteriorBuffer {
struct Cell;

extern uint32_t iInteriorBufferSize_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool TESObjectCELL_IsRefListLocked(Cell* cell);
void TESDataHandler_UnloadCell_TESObjectCELL(void* manager, Cell* cell);

struct TES {
    uint8_t unk00[0x58];
    Cell* pInteriorCell;
    Cell** pInteriorBuffer;
    uint32_t FreeInteriorBuffer(bool flag);
};

uint32_t TES::FreeInteriorBuffer(bool abBufferedonly)
{
    uint32_t removed = 0;
    for (uint32_t i = 0; i < iInteriorBufferSize_uValue_str; ++i) {
        Cell* cell = pInteriorBuffer[i];
        if (!cell)
            continue;
        if (abBufferedonly && pInteriorCell && cell == pInteriorCell)
            continue;
        if (TESObjectCELL_IsRefListLocked(cell))
            continue;
        TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pInteriorBuffer[i]);
        ++removed;
        pInteriorBuffer[i] = 0;
    }
    return removed;
}
}   // namespace ns_TES_FreeInteriorBuffer

// @f4 0x140100720  shared/fileio/TES.cpp:4314
namespace ns_TES_IsExteriorBuffered {
class TESObjectCELL;
extern uint32_t iExteriorBufferSize_uValue_str;
extern uint32_t PreloadedExtCellA_iSize;
extern void** PreloadedExtCellA;

struct TES {
    uint8_t unk00[0x68];
    void** pExteriorBuffer;
    bool IsExteriorBuffered(TESObjectCELL* value);
};

bool TES::IsExteriorBuffered(TESObjectCELL* apCell)
{
    uint32_t count = iExteriorBufferSize_uValue_str;
    uint32_t i = 0;
    bool found = false;
    while (i < count && !found) {
        found = pExteriorBuffer[i] == apCell;
        ++i;
    }

    if (!found) {
        uint32_t globalCount = PreloadedExtCellA_iSize;
        uint32_t index = ~0u;
        uint32_t j = 0;
        while (j < globalCount && index == ~0u) {
            if (PreloadedExtCellA[j] == apCell)
                index = j;
            ++j;
        }
        found = index != ~0u;
    }

    return found;
}
}   // namespace ns_TES_IsExteriorBuffered

// @f4 0x1401007a0  shared/fileio/TES.cpp:4337
namespace ns_TES_AddToExteriorBuffer {
class TESWorldSpace;
class ImageSpaceModifierInstance;

// Layout from PC_PDB_2019; only the fields up to pWorldSpace are declared.
class ExtraDataList;
class INTERIOR_DATA;
class TESObjectLAND;
class NavMeshArray;
class TESObjectCELL {
public:
    // TESForm base (0x00-0x1F) and TESFullName base (0x20-0x2F): not used here.
    uint64_t uiUnknown00;           // meaning unknown (base class data)
    uint64_t uiUnknown08;           // meaning unknown (base class data)
    uint64_t uiUnknown10;           // meaning unknown (base class data)
    uint64_t uiUnknown18;           // meaning unknown (base class data)
    uint64_t uiUnknown20;           // meaning unknown (base class data)
    uint64_t uiUnknown28;           // meaning unknown (base class data)
    BSSpinLock GrassCreateLock;     // 0x30
    BSSpinLock GrassTaskLock;       // 0x38
    unsigned short sCellFlags;      // 0x40
    unsigned short sCellGameFlags;  // 0x42
    unsigned char cCellState;       // 0x44
    bool bAutoWaterLoaded;          // 0x45
    bool bCellDetached;             // 0x46
    ExtraDataList* spExtraList;              // 0x48 BSTSmartPointer<ExtraDataList>
    INTERIOR_DATA* pCellData;                // 0x50
    TESObjectLAND* pCellLand;                // 0x58
    float fWaterHeight;             // 0x60
    NavMeshArray* pNavMeshes;               // 0x68
    void* pReferencesData;          // 0x70 ReferencesA (BSTArray, not used here)
    uint32_t uiReferencesCapacity;  // 0x78
    uint32_t uiUnknown7C;           // meaning unknown (padding)
    uint32_t uiReferencesSize;      // 0x80
    uint32_t uiUnknown84;           // meaning unknown (padding)
    void* spAutoWater;              // 0x88
    uint64_t uiUnknown90;           // meaning unknown (WaterSet, a BSTSet)
    uint64_t uiUnknown98;           // meaning unknown (WaterSet)
    uint64_t uiUnknownA0;           // meaning unknown (WaterSet)
    uint64_t uiUnknownA8;           // meaning unknown (WaterSet)
    uint64_t uiUnknownB0;           // meaning unknown (WaterSet)
    uint64_t uiUnknownB8;           // meaning unknown (WaterSet)
    BSSpinLock kSpinLock;           // 0xC0
    TESWorldSpace* pWorldSpace;     // 0xC8 (union with iTempDataOffset)

    // Inline here; its out-of-line copy is 0x140008880.
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? 0 : pWorldSpace; }
    void GetDataXandY(int& aiX, int& aiY) const;
};

class TESDataHandler {
public:
    void UnloadCell(TESObjectCELL* apCell);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler::pinstanceS
extern unsigned int uGridsToLoad_uValue_str;      // grid size (cells per side)
extern unsigned int iExteriorBufferSize_uValue_str;      // exterior buffer size

class GridCellArray;
class NiNode;
class NiDirectionalLight;
class NiFogProperty;
class TESRegion;
class Sky;
class TES {
public:
    void* pEventSinkVtblA;              // 0x00 BSTEventSink<StreamOpenedEvent> base
    void* pEventSinkVtblB;              // 0x08 BSTEventSink<PositionPlayerEvent> base
    void* pGridDistantA;
    GridCellArray* pGridCellA;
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
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<ImageSpaceModifierInstance*> listActiveImageSpaceModifiers;
    unsigned int iTotalToLoad;
    unsigned int iLoaded;
    unsigned long long CellCaptureStartTime;
    bool bDisablePercentageUpdate;
    bool bShowLANDborders;
    bool bFadeWhenLoading;
    bool bForceUpdateMultiBoundExterior;
    bool bCollisionBoxes;
    bool bRunningCellTests;
    bool bRunningCellTests2;
    bool bRunningGraphicsTests;
    bool bRunningCellListGraphicsTests;
    bool bRunningSubmergedObjectTest;
    bool bAllowUnusedPurge;
    float fCell_delta_x;
    float fCell_delta_y;
    TESWorldSpace* pWorldSpace;

    void SortExteriorBuffer();
    bool IsCellInLoadedArea(TESObjectCELL* apCell, bool abCheckQueued);

protected:
    void AddToExteriorBuffer(TESObjectCELL* apCell);
};

// Inlined into the target; its out-of-line copy is 0x1400f72b0.
__forceinline bool TES::IsCellInLoadedArea(TESObjectCELL* apCell, bool abCheckQueued)
{
    if (!apCell)
        return false;
    if (pInteriorCell)
        return apCell == pInteriorCell;
    if (pWorldSpace != apCell->GetWorldSpace())
        return false;

    int iX, iY;
    apCell->GetDataXandY(iX, iY);
    int iHalfGrid = uGridsToLoad_uValue_str >> 1;
    int iMinX = iCurrentGridX - iHalfGrid;
    int iMinY = iCurrentGridY - iHalfGrid;
    if (iX >= iMinX && iX < iMinX + (int)uGridsToLoad_uValue_str
     && iY >= iMinY && iY < iMinY + (int)uGridsToLoad_uValue_str)
        return true;
    if (abCheckQueued) {
        iMinX = iCurrentQueuedX - iHalfGrid;
        iMinY = iCurrentQueuedY - iHalfGrid;
        if (iX >= iMinX && iX < iMinX + (int)uGridsToLoad_uValue_str
         && iY >= iMinY && iY < iMinY + (int)uGridsToLoad_uValue_str)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 0x1401007a0
void TES::AddToExteriorBuffer(TESObjectCELL* apCell)
{
    SortExteriorBuffer();

    bool bInGrid = pInteriorCell || IsCellInLoadedArea(apCell, false);

    TESObjectCELL* pCarry = apCell;
    unsigned int i;
    if (bInGrid || uGridsToLoad_uValue_str * uGridsToLoad_uValue_str >= iExteriorBufferSize_uValue_str)
        i = 0;
    else
        i = uGridsToLoad_uValue_str * uGridsToLoad_uValue_str;

    // Shift the buffer down from the first slot past the grid; stop when the cell is found.
    for (; i < iExteriorBufferSize_uValue_str; i++) {
        TESObjectCELL* pOld = pExteriorBuffer[i];
        pExteriorBuffer[i] = pCarry;
        if (pOld == apCell)
            return;
        pCarry = pOld;
    }
    // The cell pushed off the end of the buffer is unloaded.
    if (pCarry)
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pCarry);
}
}   // namespace ns_TES_AddToExteriorBuffer

// @f4 0x1401008b0  shared/fileio/TES.cpp:4465
namespace ns_TES_FreeExteriorBuffer {
class TESWorldSpace;
class TESObjectCELL {
public:
    char pad00[0x40];
    unsigned short sCellFlags;
    char pad42[2];
    unsigned char cCellState;
    char pad45[0x83];
    TESWorldSpace* pWorldSpace;
};
struct CellArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class TES {
public:
    char pad00[0x68];
    TESObjectCELL** pExteriorBuffer;
    char pad70[0x68];
    TESWorldSpace* pWorldSpace;
    unsigned int FreeExteriorBuffer(bool abBufferedonly, TESWorldSpace* apWorldSpace);
};
extern "C" {
extern int iExteriorBufferSize_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern CellArray PreloadedExtCellA;
bool TESObjectCELL_IsRefListLocked(TESObjectCELL*);
void TESDataHandler_UnloadCell_TESObjectCELL(void*, TESObjectCELL*);
void RemoveFirstEqualFast_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL(CellArray*, TESObjectCELL**);
void TESWorldSpace_FreeLoadedWorldData(TESWorldSpace*);
}
unsigned int TES::FreeExteriorBuffer(bool abBufferedonly, TESWorldSpace* apWorldSpace) // src: PC_PDB_2019 0x1401008b0
{
    unsigned int freed = 0;
    for (unsigned int index = 0; index < (unsigned int)iExteriorBufferSize_uValue_str; ++index) {
        TESObjectCELL* cell = pExteriorBuffer[index];
        if (!cell) continue;
        if (abBufferedonly) {
            unsigned int state = cell->cCellState;
            if (state == 6 || state == 7 || state == 8) continue;
        }
        if (!TESObjectCELL_IsRefListLocked(cell)) {
            if (!apWorldSpace || ((pExteriorBuffer[index]->sCellFlags & 1) ? 0 : pExteriorBuffer[index]->pWorldSpace) == apWorldSpace) {
                TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, pExteriorBuffer[index]);
                RemoveFirstEqualFast_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL(&PreloadedExtCellA, &pExteriorBuffer[index]);
                ++freed;
                pExteriorBuffer[index] = 0;
            }
        }
    }
    TESObjectCELL** data = (TESObjectCELL**)PreloadedExtCellA.allocator.data;
    unsigned int size = PreloadedExtCellA.base.size;
    TESObjectCELL** begin = !size ? 0 : data;
    TESObjectCELL** end = !size ? 0 : data + size;
    while (begin != end) {
        TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, *begin++);
    }
    if (PreloadedExtCellA.allocator.data) {
        PreloadedExtCellA.allocator.Deallocate();
        PreloadedExtCellA.base.size = 0;
    }
    int remaining = 0;
    for (__int64 index = 0; index < iExteriorBufferSize_uValue_str; ++index)
        if (pExteriorBuffer[index]) ++remaining;
    if (!remaining && pWorldSpace) {
        TESWorldSpace_FreeLoadedWorldData(pWorldSpace);
        pWorldSpace = 0;
    }
    return freed;
}
}   // namespace ns_TES_FreeExteriorBuffer

// @f4 0x140100a60  shared/fileio/TES.cpp:9657
namespace ns_TES_UpdateEdgeCellVisibility {
struct Cell;
struct GridCellArray
{
    uint32_t centerX;
    uint32_t centerY;
    uint32_t iCenterX;
    uint32_t iCenterY;
    uint32_t iDimension;
    Cell** pGridCellA;
};

struct CellNode;
typedef void (*SetBoundary)(CellNode* node, bool boundary);

struct CellNodeDispatch
{
    void* nodeMethods[45];
    SetBoundary setBoundary;
};

struct CellNode
{
    CellNodeDispatch* dispatch;
};

struct CellScene
{
    unsigned char sceneState[0x128];
    CellNode** children;
    uint16_t childCapacity;
    uint16_t childLimit;
};

class TESWorldSpace;
struct TES
{
    unsigned char gridState[0x18];
    GridCellArray* pGridCellA;
    unsigned char worldState[0xb8];
    TESWorldSpace* pWorldSpace;
    void UpdateEdgeCellVisibility();
};

extern uint32_t uGridsToLoad_uValue_str;

Cell** GridCellArray_Get(GridCellArray* grid, uint32_t row, uint32_t column);
CellScene* TESObjectCELL_Get3D(Cell* cell);

inline bool IsBoundary(uint32_t index)
{
    return index == 0 || index == uGridsToLoad_uValue_str - 1;
}

inline CellNode* GetChild(CellScene* scene, uint16_t index)
{
    if (scene && index < scene->childLimit)
    {
        return scene->children[index];
    }
    return 0;
}

void TES::UpdateEdgeCellVisibility()
{
    if (!pWorldSpace)
    {
        return;
    }

    uint32_t row = 0;
    GridCellArray* grid = pGridCellA;
    uint32_t width = grid->iDimension;
    if (width)
    {
        do
        {
            const bool boundaryRow = IsBoundary(row);
            uint32_t column = 0;
            if (width)
            {
                do
                {
                    Cell** slot = GridCellArray_Get(grid, row, column);
                    if (slot && *slot)
                    {
                        CellNode* node = GetChild(TESObjectCELL_Get3D(*slot), 9);
                        if (node)
                        {
                            if (boundaryRow || IsBoundary(column))
                            {
                                node->dispatch->setBoundary(node, true);
                            }
                            else
                            {
                                node->dispatch->setBoundary(node, false);
                            }
                        }
                    }

                    grid = pGridCellA;
                    ++column;
                }
                while (column < grid->iDimension);
            }
            grid = pGridCellA;
            ++row;
            width = grid->iDimension;
        }
        while (row < width);
    }
}
}   // namespace ns_TES_UpdateEdgeCellVisibility

// @f4 0x140100b60  shared/fileio/TES.cpp:9684
namespace ns_TES_HideUnneededLandPasses {
extern const unsigned char TES_pLandPassMaskA[];
extern unsigned uGridsToLoad_uValue_str;
extern unsigned char TES_bLODFadeInProgress;
__int64 GridCellArray_Get(__int64, int, int);
__int64 TESObjectLAND_GetGeometry_uint(__int64, int);
__int64 TESObjectCELL_GetLand(__int64);
__int64 TESWorldSpace_GetTerrainManager(__int64, int);
void BSShaderProperty_SetFlag(__int64, int, char);
typedef unsigned __int64 u64;

void TES_HideUnneededLandPasses(__int64 self)
{
    u64 v2 = *(u64*)(self + 0xd8);
    if (v2 != 0 && *(unsigned char*)(TESWorldSpace_GetTerrainManager((__int64)v2, 0) + 0x3d) != 0 && uGridsToLoad_uValue_str == 5)
    {
        u64 v3 = *(u64*)(self + 0x18);
        unsigned int v4 = 0;
        unsigned int v5 = *(unsigned int*)(v3 + 0x10);
        if (v5 != 0)
        {
            do
            {
                unsigned int v6 = 0;
                if (v5 != 0)
                {
                    do
                    {
                        unsigned char v7 = 0;
                        if (TES_bLODFadeInProgress != 0)
                        {
                            if (v4 == 2 && v6 == v4)
                                v7 = 1;
                        }
                        else
                        {
                            v7 = TES_pLandPassMaskA[5 * (unsigned __int64)v4 + v6];
                        }

                        u64 p = (u64)GridCellArray_Get((__int64)v3, (int)v4, (int)v6);
                        u64* q = (u64*)p;
                        if (p != 0 && *q != 0)
                        {
                            for (int i = 0; i < 4; ++i)
                            {
                                u64 x = (u64)TESObjectCELL_GetLand((__int64)*q);
                                u64 y = (u64)TESObjectLAND_GetGeometry_uint((__int64)x, i);
                                if (y != 0)
                                {
                                    BSShaderProperty_SetFlag((__int64)*(u64*)(y + 0x138), 0x2e, (char)(v7 == 0));
                                }
                            }
                        }
                        v3 = *(u64*)(self + 0x18);
                        ++v6;
                    }
                    while (v6 < *(unsigned int*)(v3 + 0x10));
                }
                v3 = *(u64*)(self + 0x18);
                ++v4;
                v5 = *(unsigned int*)(v3 + 0x10);
            }
            while (v4 < v5);
        }
    }
}
}   // namespace ns_TES_HideUnneededLandPasses

// @f4 0x140100cc0  shared/fileio/TES.cpp:9713
namespace ns_TES_SetHideLandBlendPassForGridCell {
extern "C" {
void** GridCellArray_Get(void* owner, void* context, void* argument);
void* TESObjectCELL_GetLand(void* object);
unsigned char* TESObjectLAND_GetGeometry_uint(void* collection, int index);
void BSShaderProperty_SetFlag(void* object, int flag, bool value);
}

// src: reasoned name
void UpdateFlagAcrossFourEntries(unsigned char* self, void* aiGridX, void* aiGridY, uint8_t abFlag)
{
    void** handle = GridCellArray_Get(*reinterpret_cast<void**>(self + 0x18), aiGridX, aiGridY);
    if (handle && *handle) {
        for (int index = 0; index < 4; ++index) {
            unsigned char* entry = TESObjectLAND_GetGeometry_uint(TESObjectCELL_GetLand(*handle), index);
            if (entry) {
                BSShaderProperty_SetFlag(*reinterpret_cast<void**>(entry + 0x138), 0x2e, abFlag == 0);
            }
        }
    }
}
}   // namespace ns_TES_SetHideLandBlendPassForGridCell

// @f4 0x140100d40  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_TES_lambda_e4dbd311_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TES_lambda_e4dbd311_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_e4dbd311_operator_call

// @f4 0x140100d70  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_TES_lambda_e4dbd311_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TES_lambda_e4dbd311_helper_func_cdecl(BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_e4dbd311_helper_func_cdecl

// @f4 0x140100da0  shared/fileio/TES.cpp:398
namespace ns_CellAttachDetachEventSource_RegisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance_CellAttachDetachEventSource(Object* object);
void BSTEventSource_CellAttachDetachEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CellAttachDetachEventSource_RegisterSink(Object* arSink)
{
    BSTEventSource_CellAttachDetachEvent_RegisterSink(BSTSingletonImplicit_QInstance_CellAttachDetachEventSource(arSink), arSink);
}
}   // namespace ns_CellAttachDetachEventSource_RegisterSink

// @f4 0x140100dd0  shared/fileio/TES.cpp:403
namespace ns_CellAttachDetachEventSource_UnregisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance_CellAttachDetachEventSource(Object* object);
void BSTEventSource_CellAttachDetachEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CellAttachDetachEventSource_UnregisterSink(Object* arSink)
{
    BSTEventSource_CellAttachDetachEvent_UnregisterSink(BSTSingletonImplicit_QInstance_CellAttachDetachEventSource(arSink), arSink);
}
}   // namespace ns_CellAttachDetachEventSource_UnregisterSink

// @f4 0x140100e00  shared/fileio/TES.cpp:408
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_QInstance_CellAttachDetachEventSource(Object* object);
void BSTEventSource_CellAttachDetachEvent_Notify(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void CellAttachDetachEventSource_NotifyCellAttachDetach(Object* object)
{
    BSTEventSource_CellAttachDetachEvent_Notify(BSTSingletonImplicit_QInstance_CellAttachDetachEventSource(object), object);
}

// @f4 0x140100e40  game/ai/AIProcess.h:1380
namespace ns_TES_lambda_8e888b0d_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TES_lambda_8e888b0d_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_8e888b0d_operator_call

// @f4 0x140100e70  game/ai/AIProcess.h:1395
namespace ns_TES_lambda_4537b2bd_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TES_lambda_4537b2bd_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_4537b2bd_operator_call

// @f4 0x140100e90  shared/fileio/TES.cpp:481
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_LoadingStatusChanged_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState src_TES;
extern uint32_t S20_TES;
extern void atexit_LoadingStatusChanged_QEventSource_src();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* LoadingStatusChanged_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S20_TES & initialized) == 0) {
        S20_TES |= initialized;
        src_TES.Initialize();
        atexit_atonexit(&atexit_LoadingStatusChanged_QEventSource_src);
    }
    return &src_TES;
}
}   // namespace ns_LoadingStatusChanged_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140100f30  shared/fileio/TES.cpp:498
namespace ns_LoadingStatusChanged_RaiseLoadingStatusChangedEvent {
uint64_t LoadingStatusChanged_QEventSource();
uint64_t BSTEventSource_LoadingStatusChanged_Event_Notify(uint64_t, uint64_t);

uint64_t LoadingStatusChanged_RaiseLoadingStatusChangedEvent(uint64_t abisLoading)
{
    uint8_t outputValue1;
    outputValue1 = static_cast<uint8_t>(abisLoading);
    const uint64_t callResult1 = LoadingStatusChanged_QEventSource();
    const uint64_t callResult2 = BSTEventSource_LoadingStatusChanged_Event_Notify(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_LoadingStatusChanged_RaiseLoadingStatusChangedEvent

// @f4 0x140100f60  shared/fileio/TES.cpp:536
namespace ns_GetOptimizationData {
namespace {
struct OptimizationData
{
    OptimizationData* pNext;
    void* pData;
    int iMin;
    int iMax;
    OptimizationData() : pNext(0), pData(0), iMin(0x7fffffff), iMax(0x7fffffff) {}
};
}

// Runtime-initialized globals: per-thread entry, its storage, and the list head.
extern __declspec(thread) OptimizationData* presult;
extern __declspec(thread) char optimizationDataBuffer[sizeof(OptimizationData)];
extern OptimizationData* pAllOptimizationData;

namespace {
inline OptimizationData* CompareExchange(OptimizationData** apDest, OptimizationData* apNew, OptimizationData* apComparand)
{
    return (OptimizationData*)_InterlockedCompareExchange64((__int64*)apDest, (__int64)apNew, (__int64)apComparand);
}

// src: PC_PDB_2019 0x140100f60
OptimizationData* GetOptimizationData()
{
    if (!presult) {
        presult = new (optimizationDataBuffer) OptimizationData;
        presult->pNext = pAllOptimizationData;
        OptimizationData* prev;
        while ((prev = CompareExchange(&pAllOptimizationData, presult, presult->pNext)) != presult->pNext)
            presult->pNext = prev;
    }
    return presult;
}
}
OptimizationData* (*keep)() = GetOptimizationData;
}   // namespace ns_GetOptimizationData

// @f4 0x1401010d0  shared/fileio/TES.cpp:1101
namespace ns_SetCullCellMultibounds {
extern void* pBoundMarker;
struct Request {
    void* target;   // 00
    bool flag;      // 08
};
void TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor(void* a, const Request* request);

void SetCullCellMultibounds(void* arCell, bool abCull)
{
    Request func;
    func.target = pBoundMarker;
    func.flag = abCull;
    TESObjectCELL_ForEachReference_SetCullMarkersMultiBoundFunctor(arCell, &func);
}
}   // namespace ns_SetCullCellMultibounds

// @f4 0x140101110  shared/fileio/TES.cpp:3264
namespace ns_TES_lambda_089a2d41_operator_call {
struct Cell;

struct GridCellArray {
    virtual void unk00() = 0;
    virtual void DetachAll() = 0;
};

class TESObjectCELL;
class TESWorldSpace;
struct TES {
    uint8_t unk00[0x18];
    GridCellArray* pGridCellA;
    uint8_t unk20[0x38];
    TESObjectCELL* pInteriorCell;
    void** pInteriorBuffer;
    uint8_t unk68[0x5a];
    uint8_t bFadeWhenLoading;
    uint8_t unkC3[0x15];
    TESWorldSpace* pWorldSpace;
};

struct Context {
    TES* object;
};

extern "C" {
extern void* BGSTerrainManager_pActiveManager;

void TESWorldSpace_ClearPortalGraph(void* arg);
void GridCellArray_EnableQueuedCellAttachDetach(GridCellArray* sub, bool flag);
void TESObjectLAND_ClearLandShaderBuffers();
void TES_FreeExteriorBuffer(TES* object, bool flag, int arg);
void BGSTerrainManager_UnloadAll(void* manager, bool flag, int arg);
}
extern uint32_t iInteriorBufferSize_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_UnloadCell_TESObjectCELL(void*,Cell*);
bool TESObjectCELL_IsRefListLocked(Cell*);

void TES_lambda_089a2d41_operator_call(Context* context)
{
    TES* object = context->object;
    if (object->pInteriorCell != 0)
    {
        if (object->pWorldSpace != 0)
            TESWorldSpace_ClearPortalGraph((&object->pWorldSpace)[0]);
        if (object->pInteriorCell != 0 && BSTSingletonSDMBase_pinstanceS_TESDataHandler != 0)
        {
            GridCellArray* sub = object->pGridCellA;
            GridCellArray_EnableQueuedCellAttachDetach(sub, false);
            object->pGridCellA->DetachAll();
            TESObjectLAND_ClearLandShaderBuffers();
            GridCellArray_EnableQueuedCellAttachDetach(sub, true);
        }
    }
    TES_FreeExteriorBuffer(object, true, 0);
    uint32_t i = 0;
    for (; i < iInteriorBufferSize_uValue_str; ++i)
    {
        if (object->pInteriorBuffer[i] == 0)
            continue;
        if (object->pInteriorCell != 0 && object->pInteriorBuffer[i] == object->pInteriorCell)
            continue;
        if (TESObjectCELL_IsRefListLocked((Cell*)(object->pInteriorBuffer[i])))
            continue;
        TESDataHandler_UnloadCell_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, (Cell*)(object->pInteriorBuffer[i]));
        object->pInteriorBuffer[i] = 0;
    }
    object->bFadeWhenLoading = 1;
    TES* current = context->object;
    void* manager = BGSTerrainManager_pActiveManager;
    if (current->pInteriorCell != 0 && manager != 0)
        return BGSTerrainManager_UnloadAll(manager, false, 0);
}
}   // namespace ns_TES_lambda_089a2d41_operator_call

// @f4 0x1401012b0  shared/fileio/TES.cpp:8266
namespace ns_TES_lambda_91663e76_operator_call {
struct ObjectReference;
struct ExtraDataList;
struct CellData;
struct Landscape;
struct NavMeshArray;
struct AutoWater;

struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct CellReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;
};

struct WaterUpdateSet
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    void* endOfChain;
    void* allocator;
    void* entries;
    void* allocatorState;
};

struct Cell
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    void* nameVtable;
    const char* name;
    SpinLock grassCreateLock;
    SpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool detached;
    ExtraDataList* extraData;
    CellData* cellData;
    Landscape* landscape;
    float waterHeight;
    NavMeshArray* navMeshes;
    CellReferenceArray references;
    AutoWater* autoWater;
    WaterUpdateSet waterUpdates;
    SpinLock referenceLock;
};

void BSSpinLock_Lock(SpinLock* lock, uint32_t spinCount);
void TESObjectREFR_Events_SendInitScript(ObjectReference** reference);

struct CellReferenceLock
{
    SpinLock* lock;

    void Enter(SpinLock* referenceLock)
    {
        lock = referenceLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

uint32_t TES_lambda_91663e76_operator_call(void* callbackContext, Cell* apCell)
{
    if (apCell)
    {
        CellReferenceLock scope;
        scope.Enter(&apCell->referenceLock);

        for (ptrdiff_t index = static_cast<int32_t>(apCell->references.size) - 1; index >= 0; --index)
        {
            ObjectReference** reference = &apCell->references.entries[index];
            if (*reference)
            {
                TESObjectREFR_Events_SendInitScript(reference);
            }
        }

        scope.Leave();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_91663e76_operator_call

// @f4 0x140101370  shared/fileio/TES.cpp:8318
namespace ns_TES_lambda_1476e22c_operator_call {
void TESObjectCELL_SetAllRefsLoaded(void*, void*);

int TES_lambda_1476e22c_operator_call(void* apArg1, void* arCell)
{
    TESObjectCELL_SetAllRefsLoaded(arCell, arCell);
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_1476e22c_operator_call

// @f4 0x140101390  shared/fileio/TES.cpp:8321
namespace ns_TES_lambda_1476e22c_helper_func_cdecl {
void TESObjectCELL_SetAllRefsLoaded();

int TES_lambda_1476e22c_helper_func_cdecl()
{
    TESObjectCELL_SetAllRefsLoaded();
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_1476e22c_helper_func_cdecl

// @f4 0x1401013c0  shared/fileio/TES.cpp:8270
namespace ns_TES_lambda_563a471e_operator_call {
struct Context;
struct Item;
void TESObjectREFR_Events_SendInitScript(Item** slot);

// Handles each filled slot; always continues.
int TES_lambda_563a471e_operator_call(Context* context, Item** aspRef)
{
    if (*aspRef)
        TESObjectREFR_Events_SendInitScript(aspRef);
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_563a471e_operator_call

// @f4 0x1401013f0  shared/fileio/TES.cpp:8270
// Reasoned: runs TESObjectREFR_Events_SendInitScript when the reference holds an object; returns 1.
struct TES_lambda_563a471e_helper_func_cdecl_Ref
{
    void* object;
    void TESObjectREFR_Events_SendInitScript();
    uint32_t TES_lambda_563a471e_helper_func_cdecl();
};

uint32_t TES_lambda_563a471e_helper_func_cdecl_Ref::TES_lambda_563a471e_helper_func_cdecl()
{
    if (object)
        TESObjectREFR_Events_SendInitScript();
    return 1;
}

// @f4 0x140101420  shared/fileio/TES.cpp:8412
namespace ns_TES_lambda_9f930c2e_operator_call {
void TESObjectCELL_QueueReferences(void*, int);

int TES_lambda_9f930c2e_operator_call(void* apArg1, void* apCell)
{
    TESObjectCELL_QueueReferences(apCell, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_9f930c2e_operator_call

// @f4 0x140101440  shared/fileio/TES.cpp:8415
void TESObjectCELL_QueueReferences(void*, int);

int TES_lambda_9f930c2e_helper_func_cdecl(void* apArg1)
{
    TESObjectCELL_QueueReferences(apArg1, 0);
    return 1;
}

// @f4 0x140101490  shared/fileio/TES.cpp:9139
namespace ns_TES_lambda_48b4e6ef_operator_call {
uint64_t ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape(uint64_t, uint64_t, uint64_t, uint64_t);

uint32_t TES_lambda_48b4e6ef_operator_call(uint64_t self, uint64_t apDecal)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apDecal + 0x68);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    *reinterpret_cast<uint32_t*>(value2 + 0x10) = 0;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(apDecal + 0x68);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value5);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value4);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(value6 + 0x18);
    ShadowSceneNode_UpdateMultiboundVisibility_BSMultiBoundShape(value8, value10, value7, value9);
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_48b4e6ef_operator_call

// @f4 0x1401014f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TES_lambda_458b8b88_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TES_lambda_458b8b88_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TES_lambda_458b8b88_operator_call

// @f4 0x140101570  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TES_lambda_d121dabf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TES_lambda_d121dabf_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TES_lambda_d121dabf_operator_call

// @f4 0x1401015f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TES_lambda_8256e960_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TES_lambda_8256e960_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TES_lambda_8256e960_operator_call

// @f4 0x140101670  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TES_lambda_282b41a9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TES_lambda_282b41a9_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TES_lambda_282b41a9_operator_call

// @f4 0x1401016f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TES_lambda_bf9ab319_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TES_lambda_bf9ab319_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TES_lambda_bf9ab319_operator_call

// @f4 0x140101770  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TES_lambda_cdfad3f4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TES_lambda_cdfad3f4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiTexture(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTextureDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TES_lambda_cdfad3f4_operator_call

// @f4 0x1401017f0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_Streamer_RescheduleEntry_BSShaderData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TES_lambda_b6ad9bf7_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSMaterialDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140101880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_9d02b10f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_9d02b10f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TES_lambda_9d02b10f_operator_call

// @f4 0x1401018d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_9d02b10f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_9d02b10f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TES_lambda_9d02b10f_helper_func_cdecl

// @f4 0x140101950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_57c55807_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TES_lambda_57c55807_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TES_lambda_57c55807_operator_call

// @f4 0x140101970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_57c55807_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TES_lambda_57c55807_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TES_lambda_57c55807_helper_func_cdecl

// @f4 0x1401019e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_430f395a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_430f395a_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TES_lambda_430f395a_operator_call

// @f4 0x140101a30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_430f395a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_430f395a_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TES_lambda_430f395a_helper_func_cdecl

// @f4 0x140101ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_382d49e5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_382d49e5_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TES_lambda_382d49e5_operator_call

// @f4 0x140101b20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_382d49e5_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140101be0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_7f75bf8a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_7f75bf8a_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TES_lambda_7f75bf8a_operator_call

// @f4 0x140101c30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_7f75bf8a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TES_lambda_7f75bf8a_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TES_lambda_7f75bf8a_helper_func_cdecl

// @f4 0x140101c90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_a566b5dc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TES_lambda_a566b5dc_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TES_lambda_a566b5dc_operator_call

// @f4 0x140101cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_a566b5dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TES_lambda_a566b5dc_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_TES_lambda_a566b5dc_helper_func_cdecl

// @f4 0x140101ce0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_1c0cdc63_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TES_lambda_1c0cdc63_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TES_lambda_1c0cdc63_operator_call

// @f4 0x140101d00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TES_lambda_1c0cdc63_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool TES_lambda_1c0cdc63_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_TES_lambda_1c0cdc63_helper_func_cdecl

// @f4 0x140101db0  game/ai/AIProcess.h:1441
namespace ns_TES_lambda_d53b3133_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_d53b3133_operator_call

// @f4 0x140101df0  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TES_lambda_0e8bf220_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x140101e30  game/ai/AIProcess.h:1441
namespace ns_TES_lambda_df65ca84_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TES_lambda_df65ca84_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TES_lambda_df65ca84_operator_call

// @f4 0x140101f90  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_TESActorBase {
struct TESActorBase;

// BSTTuple<TESActorBase *,unsigned short>  // src: PDB 1.10.155
struct ActorBaseTuple
{
    TESActorBase* actorBase;    // +0x00
    unsigned short slot;        // +0x08
};

// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ActorBaseTupleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    unsigned int BSTArray_Add_TESActorBase(TESActorBase* actorBase, unsigned short slot);
};

// BSTArray<BSTTuple<TESActorBase *,unsigned short>,BSTArrayHeapAllocator>::Add<TESActorBase *,unsigned short>  // src: PDB 1.10.155
unsigned int ActorBaseTupleArray::BSTArray_Add_TESActorBase(TESActorBase* aP0, unsigned short aP1)
{
    uint32_t allocSize = this->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, allocSize, sizeof(ActorBaseTuple));
    if (index != 0xFFFFFFFFu)
    {
        ActorBaseTuple* element =
            (ActorBaseTuple*)((char*)this->data + (uint64_t)index * sizeof(ActorBaseTuple));
        if (element != nullptr)
        {
            element->actorBase = aP0;
            element->slot = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESActorBase

// @f4 0x140102000  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESObjectCELL_BSScrapArrayAllocator {
class ScrapHeap;

struct BSScrapArrayOfPointers {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers::AddUnique(void* const& arValue)
{
    uint32_t index = Find(arValue);
    if (index == 0xFFFFFFFF) {
        index = Push(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_TESObjectCELL_BSScrapArrayAllocator

// @f4 0x140102390  bscore/bstarrayalg.h:197
namespace ns_Find_CellAttachDetachEvent_ArrayEqualFunctor {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent>*, BSTEventSink<CellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkCellAttachDetachEvent* a, const BSTEventSinkCellAttachDetachEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_CellAttachDetachEvent_ArrayEqualFunctor(BSTEventSinkCellAttachDetachEventPtrArray& arArray, BSTEventSinkCellAttachDetachEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkCellAttachDetachEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkCellAttachDetachEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CellAttachDetachEvent_ArrayEqualFunctor

// @f4 0x1401023e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CellAttachDetachEvent {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_CellAttachDetachEvent(BSTEventSinkCellAttachDetachEventPtrArray& arArray, BSTEventSinkCellAttachDetachEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCellAttachDetachEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CellAttachDetachEvent

// @f4 0x140102430  bscore/bstarrayalg.h:197
namespace ns_Find_LoadingStatusChanged_Event_ArrayEqualFunctor {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event>*, BSTEventSink<LoadingStatusChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkLoadingStatusChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkLoadingStatusChanged_Event* a, const BSTEventSinkLoadingStatusChanged_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_LoadingStatusChanged_Event_ArrayEqualFunctor(BSTEventSinkLoadingStatusChanged_EventPtrArray& arArray, BSTEventSinkLoadingStatusChanged_Event*& arValue, uint32_t aiStartIndex, BSTEventSinkLoadingStatusChanged_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLoadingStatusChanged_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_LoadingStatusChanged_Event_ArrayEqualFunctor

// @f4 0x140102480  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LoadingStatusChanged_Event {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_LoadingStatusChanged_Event(BSTEventSinkLoadingStatusChanged_EventPtrArray& arArray, BSTEventSinkLoadingStatusChanged_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLoadingStatusChanged_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_LoadingStatusChanged_Event

// @f4 0x1401024d0  bscore/bstarrayalg.h:197
namespace ns_Find_TESBoundObject_BSScrapArrayAllocator {
int32_t Find_TESBoundObject_BSScrapArrayAllocator(const void* arArray, const uint64_t* arValue, uint32_t aiStartIndex) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(arArray) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = aiStartIndex; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(arArray) + 8);
        if (data[i] == *arValue) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_TESBoundObject_BSScrapArrayAllocator

// @f4 0x140102520  bscore/bstarrayalg.h:220
namespace ns_Find_TESBoundObject_BSScrapArrayAllocator_TESBoundObject {
// Find_TESBoundObject_BSScrapArrayAllocator_TESBoundObject: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_TESBoundObject_BSScrapArrayAllocator_TESBoundObject(const ArrQword* arArray, const uint64_t* arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i)
        if (((const uint64_t*)arArray->data)[i] == *arValue) index = i;
    return index;
}
}   // namespace ns_Find_TESBoundObject_BSScrapArrayAllocator_TESBoundObject

// @f4 0x140102570  bscore/bstarrayalg.h:197
namespace ns_Find_TESObjectCELL_BSScrapArrayAllocator {
int32_t Find_TESObjectCELL_BSScrapArrayAllocator(const void* arArray, const uint64_t* arValue, uint32_t aiStartIndex) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(arArray) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = aiStartIndex; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(arArray) + 8);
        if (data[i] == *arValue) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_TESObjectCELL_BSScrapArrayAllocator

// @f4 0x1401025c0  bscore/bstarrayalg.h:197
namespace ns_Find_TESObjectCELL_ArrayEqualFunctor {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectCELL*, TESObjectCELL*>: tells whether two items are the same.
struct TESObjectCELLEqualFunctor {
    bool operator()(const TESObjectCELL* a, const TESObjectCELL* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectCELL_ArrayEqualFunctor(TESObjectCELLPtrArray& arArray, TESObjectCELL*& arValue, uint32_t aiStartIndex, TESObjectCELLEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESObjectCELL**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectCELL_ArrayEqualFunctor

// @f4 0x140102610  bscore/bstarrayalg.h:220
namespace ns_Find_TESObjectCELL_BSScrapArrayAllocator_TESObjectCELL {
// Find_TESObjectCELL_BSScrapArrayAllocator_TESObjectCELL: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_TESObjectCELL_BSScrapArrayAllocator_TESObjectCELL(const ArrQword* arArray, const uint64_t* arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i)
        if (((const uint64_t*)arArray->data)[i] == *arValue) index = i;
    return index;
}
}   // namespace ns_Find_TESObjectCELL_BSScrapArrayAllocator_TESObjectCELL

// @f4 0x140102660  bscore/bstarrayalg.h:220
namespace ns_Find_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL(TESObjectCELLPtrArray& arArray, TESObjectCELL*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectCELL**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL

// @f4 0x1401026b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_48b4e6ef {
class BSCullingProcess;

class BSMultiBoundShape {
public:
    void* vtable;
    uint64_t unk08;
    uint32_t uiCullResult;
};

class BSMultiBound {
public:
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    BSMultiBoundShape* spShape;
};

class ShadowSceneNode {
public:
    void UpdateMultiboundVisibility(BSMultiBoundShape* apShape, const NiPoint3& arPoint, BSCullingProcess& arCuller);
};

namespace BSDeferredDecal {
    class BSDFDecal {
    public:
        void* vtable;
        uint64_t unk08[12];
        BSMultiBound* pMultiBound;
    };
}

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// Updates the multibound visibility of every decal.
struct DecalVisibilityUpdate {
    ShadowSceneNode*& pSceneNode;
    const NiPoint3& kPoint;
    BSCullingProcess*& pCuller;

    BSContainer::ForEachResult operator()(NiPointer<BSDeferredDecal::BSDFDecal>& decal) const
    {
        BSDeferredDecal::BSDFDecal* pDecal = decal.m_pObject;
        if (pDecal->pMultiBound) {
            pDecal->pMultiBound->spShape->uiCullResult = 0;
            pSceneNode->UpdateMultiboundVisibility(pDecal->pMultiBound->spShape, kPoint, *pCuller);
        }
        return BSContainer::kContinue;
    }

private:
    DecalVisibilityUpdate& operator=(const DecalVisibilityUpdate&);
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* first = 0;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x1401026b0
template <>
template <>
BSContainer::ForEachResult BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>, BSTArrayHeapAllocator>::ForEach<DecalVisibilityUpdate>(const DecalVisibilityUpdate& functor)
{
    for (NiPointer<BSDeferredDecal::BSDFDecal>& element : *this) {
        if (functor(element) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_48b4e6ef

// @f4 0x140102740  bscore/BSTArray.h:700
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ForEach_lambda_91663e76 {
// Hands each item of an array of pointers to a visitor in order, until the visitor answers other than 1; returns
// that answer, or 1 when every item was visited.


class Item;

class ItemVisitor
{
public:
    uint32_t TES_lambda_91663e76_operator_call(Item* item);  // visits one item
};

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    bool empty() const { return items.size == 0; }
    Item** begin() const { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return empty() ? 0 : static_cast<Item**>(allocator.data) + items.size; }

    uint32_t BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ForEach_lambda_91663e76(ItemVisitor* visitor) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

uint32_t ItemArray::BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ForEach_lambda_91663e76(ItemVisitor* functor) const
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->TES_lambda_91663e76_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ForEach_lambda_91663e76

// @f4 0x1401027b0  bscore/BSTArray.h:700
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ForEach_lambda_9f930c2e {
class TESObjectCELL
{
public:
    void QueueReferences(bool abForce);
};

// The closure that queues the references of every cell it is given.
struct QueueCellReferencesFunctor
{
    void operator()(TESObjectCELL* pCell) const { pCell->QueueReferences(false); }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct CellPointerArray
{
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    TESObjectCELL** begin() const
    {
        TESObjectCELL** pBegin = nullptr;
        if (itemCount.size)
            pBegin = static_cast<TESObjectCELL**>(items.data);
        return pBegin;
    }
    TESObjectCELL** end() const
    {
        TESObjectCELL** pEnd = nullptr;
        if (itemCount.size)
            pEnd = static_cast<TESObjectCELL**>(items.data) + itemCount.size;
        return pEnd;
    }
};

// src: PC_PDB_2019 0x1401027b0
BSContainer::ForEachResult BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ForEach_lambda_9f930c2e(const CellPointerArray* pArray, const QueueCellReferencesFunctor& functor)
{
    TESObjectCELL** pIter = pArray->begin();
    TESObjectCELL** pEnd = pArray->end();
    for (; pIter != pEnd; ++pIter)
        functor(*pIter);
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ForEach_lambda_9f930c2e

// @f4 0x140102810  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesForAllKeywordsOfSet_CollectReferences {
// GridCellArray_ForEachAttachedCell_FilterReferencesForAllKeywordsOfSet_CollectReferences: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

class Visitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_FilterReferencesForAllKeywordsOfSet_CollectReferences(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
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
                result = TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesForAllKeywordsOfSet_CollectReferences

// @f4 0x1401028c0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesForAllKeywordsOfSet_FindClosestReference {
// GridCellArray_ForEachAttachedCell_FilterReferencesForAllKeywordsOfSet_FindClosestReference: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

class Visitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_FilterReferencesForAllKeywordsOfSet_FindClosestReference(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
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
                result = TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesForAllKeywordsOfSet_FindClosestReference

// @f4 0x140102970  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences {
struct TESObjectCELL {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint32_t unk40;
    uint8_t cCellState;
};

struct R {
    TESObjectCELL* d;
};

struct GridCellArray {
    uint64_t unk00, unk08;
    uint32_t iDimension;
    uint32_t ForEachAttachedCell(void* b, TESObjectCELL* c);
};

extern "C" {
    R* GridCellArray_Get(GridCellArray* a, uint32_t i, uint32_t j);
    uint32_t TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(void* b, TESObjectCELL* d);
}

uint32_t GridCellArray::ForEachAttachedCell(void* arFunctor, TESObjectCELL* apStartCell) {
    uint32_t result = 1;
    for (uint32_t i = 0; i < iDimension && result == 1; i++) {
        for (uint32_t j = 0; j < iDimension && result == 1; j++) {
            TESObjectCELL* d = GridCellArray_Get(this, i, j)->d;
            if (d && d->cCellState == 8) {
                bool doit = false;
                if (!apStartCell) {
                    doit = true;
                } else if (apStartCell == d) {
                    apStartCell = nullptr;
                    doit = true;
                }
                if (doit) result = TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(arFunctor, d);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences

// @f4 0x140102a20  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference {
// GridCellArray_ForEachAttachedCell_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

class Visitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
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
                result = TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference

// @f4 0x140102ad0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesOfBaseObject_CollectReferences {
// GridCellArray_ForEachAttachedCell_FilterReferencesOfBaseObject_CollectReferences: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_CollectReferences
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

class Visitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_CollectReferences(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_FilterReferencesOfBaseObject_CollectReferences(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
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
                result = TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_CollectReferences(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesOfBaseObject_CollectReferences

// @f4 0x140102b80  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesOfBaseObject_FindClosestReference {
// GridCellArray_ForEachAttachedCell_FilterReferencesOfBaseObject_FindClosestReference: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_FindClosestReference
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

class Visitor;

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_FindClosestReference(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_FilterReferencesOfBaseObject_FindClosestReference(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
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
                result = TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_FindClosestReference(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_FilterReferencesOfBaseObject_FindClosestReference

// @f4 0x140102c30  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_GatherQueuedRefFunctor {
class TESFileArray;
struct TESObjectCELL
{
    void* vtable_00;
    TESFileArray* SourceFiles;
    void* field_10;
    void* field_18;
    void* field_20;
    void* strFullName;
    void* GrassCreateLock;
    void* GrassTaskLock;
    unsigned int field_40;
    unsigned char cCellState;
};

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_GatherQueuedRefFunctor(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_GatherQueuedRefFunctor

// @f4 0x140102ce0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_1476e22c {
// GridCellArray_ForEachAttachedCell_lambda_1476e22c: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to
// TESObjectCELL_SetAllRefsLoaded. When a start occupant is given, the walk begins at it (the occupants before it are passed over).
// Always returns 1; the second argument is not used. The grid and its occupants are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
void TESObjectCELL_SetAllRefsLoaded(TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_lambda_1476e22c(GridCellArray* grid, void* arFunctor, TESObjectCELL* apStartCell)
{
    for (uint32_t column = 0; column < grid->iDimension; ++column)
    {
        for (uint32_t row = 0; row < grid->iDimension; ++row)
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
                TESObjectCELL_SetAllRefsLoaded(occupant);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_1476e22c

// @f4 0x140102d70  bsshader/ShadowSceneNode.h:244
namespace ns_ShadowSceneNode_ForEachDecal_lambda_48b4e6ef {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Spin
{
    uint32_t n;
    Spin() throw() : n(0) {}
    void Yield() throw() { if (n < 10000) { ++n; Sleep(0); } else Sleep(1); }
};
struct LocalG
{
    volatile long* l;
    explicit LocalG(volatile long* p) throw() : l(p)
    {
        Spin s;
        while (_InterlockedCompareExchange(l, 1, 0) != 0) s.Yield();
        _mm_mfence();
    }
    ~LocalG() throw() { if (l) { _mm_mfence(); _InterlockedExchange(l, 0); } }
};
struct Inner
{
    void BSTArray_ForEach_lambda_48b4e6ef(void* arg) throw();
};

struct ShadowSceneNode
{
    char pad00[0x1d8];
    Inner inner;
    char pad1d8[0x1f0 - 0x1d9];
    volatile long lock;

    void ShadowSceneNode_ForEachDecal_lambda_48b4e6ef(void* arg);
};
void ShadowSceneNode::ShadowSceneNode_ForEachDecal_lambda_48b4e6ef(void* arFunctor)
{
    LocalG g(&lock);
    inner.BSTArray_ForEach_lambda_48b4e6ef(arFunctor);
}
}   // namespace ns_ShadowSceneNode_ForEachDecal_lambda_48b4e6ef

// @f4 0x140102e00  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_RunCellTestFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int RunCellTestFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && RunCellTestFunctor_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_RunCellTestFunctor

// @f4 0x140102e70  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_GatherQueuedRefFunctor {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class GatherQueuedRefFunctor;
typedef GatherQueuedRefFunctor LoadedRefFunc;

class TESWorldSpace {
public:
    class TESObjectCELL* GetSkyCell();
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
template<class F> struct ForEachReferenceFunc {
    const F& arFunc;
    ForEachReferenceFunc(const F& f) : arFunc(f) {}
};
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_GatherQueuedRefFunctor(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

class TESFileArray;
struct TESForm {
    virtual ~TESForm();
    TESFileArray* pFormData;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sFormInfo;
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(const GatherQueuedRefFunctor& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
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
    char pad60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;

    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x140102e70
template<> ForEachResult TES::ForEachLoadedCell(const ForEachReferenceFunc<LoadedRefFunc>& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    if (interior) {
        result = interior->TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(arFunc.arFunc);
    } else {
        ForEachResult grid = pGridCellA->GridCellArray_ForEachAttachedCell_GatherQueuedRefFunctor(arFunc);
        result = grid;
        if (grid == BSContainer::kContinue) {
            TESObjectCELL* sky = pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
            if (sky && sky->cCellState == 8) {
                result = sky->TESObjectCELL_ForEachReference_GatherQueuedRefFunctor(arFunc.arFunc);
            }
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_GatherQueuedRefFunctor

// @f4 0x140102f00  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_1476e22c {
namespace BSContainer
{
    enum ForEachResult
    {
        ForEachResult_Continue = 0,
        ForEachResult_Stop = 1
    };
}

struct GridCellArray;
class TESObjectCELL;

struct TESFinishLoadGameLambda
{
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

class TES
{
public:
    uint8_t pad00[0x18];
    GridCellArray* gridCellArray;
    uint8_t pad20[0x38];
    TESObjectCELL* currentCell;
    uint8_t pad60[0x78];
    TESWorldSpace* worldSpace;
public:
    BSContainer::ForEachResult ForEachLoadedCell(const TESFinishLoadGameLambda& arFunc, TESObjectCELL* apStartCell) const;
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x44];
    uint8_t cellState;
};

extern "C" TES* tes_2;
void TESObjectCELL_SetAllRefsLoaded(TESObjectCELL* apCell);
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_lambda_1476e22c(
    GridCellArray* apGridCellArray,
    const TESFinishLoadGameLambda& arFunc,
    TESObjectCELL* apStartCell);


inline BSContainer::ForEachResult TESFinishLoadGameLambda::operator()(TESObjectCELL* apCell) const
{
    TESObjectCELL_SetAllRefsLoaded(apCell);
    return BSContainer::ForEachResult_Stop;
}

// src: PC_PDB_2019 0x140102f00
BSContainer::ForEachResult TES::ForEachLoadedCell(

    const TESFinishLoadGameLambda& arFunc,
    TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result = BSContainer::ForEachResult_Continue;
    if (tes_2->currentCell)
    {
        result = arFunc(tes_2->currentCell);
    }
    else
    {
        result = GridCellArray_ForEachAttachedCell_lambda_1476e22c(gridCellArray, arFunc, apStartCell);
        if (result == BSContainer::ForEachResult_Stop)
        {
            TESWorldSpace* worldSpace = this->worldSpace;
            TESObjectCELL* skyCell = worldSpace ? worldSpace->GetSkyCell() : 0;
            if (skyCell && skyCell->cellState == 8)
            {
                result = arFunc(skyCell);
            }
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_1476e22c

// @f4 0x140103b20  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_GatherQueuedRefFunctor {
struct GridDistantArray;
struct NiNode;
struct NiDirectionalLight;
struct NiFogProperty;
class GatherQueuedRefFunctor;
typedef GatherQueuedRefFunctor LoadedRefFunc;

class TESWorldSpace {
public:
    class TESObjectCELL* GetSkyCell();
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult ForEachAttachedCell(const ForEachReferenceFunc<LoadedRefFunc>& func);
};

class TESFileArray;
struct TESForm {
    virtual ~TESForm();
    TESFileArray* pFormData;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sFormInfo;
};

struct TESFullName {
    virtual ~TESFullName();
    const char* cFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult ForEachReference(const GatherQueuedRefFunctor& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }
class PositionPlayerEvent;
template<class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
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
    char pad60[0xd8 - 0x60];
    TESWorldSpace* pWorldSpace;

    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x140103b20
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        GridCellArray* pGrid = pGridCellA;
        result = pGrid->ForEachAttachedCell(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
        if (sky && sky->cCellState == 8)
            result = sky->ForEachReference(arFunc);
    }
    goto done;

visitInterior:
    result = interior->ForEachReference(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_GatherQueuedRefFunctor

// @f4 0x140103bc0  shared/fileio/TES.h:833
namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesForAllKeywordsOfSet_CollectReferences {
void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_CollectReferences(void* a_owner, QueryData** a_context);

void TES_ForEachLoadedReferenceWithinRadius_FilterReferencesForAllKeywordsOfSet_CollectReferences(void* a_owner, void* a_first, void* arCenter, float afRadius, bool abOriginOnly, bool abXYOnly)
{
    QueryData filterRef;
    filterRef.first = a_first;
    filterRef.second = arCenter;
    filterRef.radiusSquared = afRadius * afRadius;
    filterRef.radius = afRadius;
    filterRef.flagA = abOriginOnly;
    filterRef.flagB = abXYOnly;
    QueryData* context = &filterRef;
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_CollectReferences(a_owner, &context);
}
}   // namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesForAllKeywordsOfSet_CollectReferences

// @f4 0x140103c10  shared/fileio/TES.h:833
namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesForAllKeywordsOfSet_FindClosestReference {
void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_FindClosestReference(void* a_owner, QueryData** a_context);

void TES_ForEachLoadedReferenceWithinRadius_FilterReferencesForAllKeywordsOfSet_FindClosestReference(void* a_owner, void* a_first, void* arCenter, float afRadius, bool abOriginOnly, bool abXYOnly)
{
    QueryData filterRef;
    filterRef.first = a_first;
    filterRef.second = arCenter;
    filterRef.radiusSquared = afRadius * afRadius;
    filterRef.radius = afRadius;
    filterRef.flagA = abOriginOnly;
    filterRef.flagB = abXYOnly;
    QueryData* context = &filterRef;
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_FindClosestReference(a_owner, &context);
}
}   // namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesForAllKeywordsOfSet_FindClosestReference

// @f4 0x140103c60  shared/fileio/TES.h:833
namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences {
void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(void* a_owner, QueryData** a_context);

void TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(void* a_owner, void* a_first, void* arCenter, float afRadius, bool abOriginOnly, bool abXYOnly)
{
    QueryData filterRef;
    filterRef.first = a_first;
    filterRef.second = arCenter;
    filterRef.radiusSquared = afRadius * afRadius;
    filterRef.radius = afRadius;
    filterRef.flagA = abOriginOnly;
    filterRef.flagB = abXYOnly;
    QueryData* context = &filterRef;
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(a_owner, &context);
}
}   // namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences

// @f4 0x140103cb0  shared/fileio/TES.h:833
namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference {
// Forward declarations
struct NiPoint3; // src: PDB 1.10.155
class TES;       // src: PDB 1.10.155

// TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > // src: PDB 1.10.155
struct FilterRefsByRadius
{
    const void* rFunc;
    const NiPoint3* rCenter;
    float fRadius;
    float fRadiusSqr;
    bool bOriginOnly;
    bool bXYOnly;
};

// ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > > // src: PDB 1.10.155
struct ForEachReferenceFunc
{
    const FilterRefsByRadius* rFunc;
};

// TES::ForEachLoadedCellOverlappingAABB<ForEachReferenceFunc<TES::FilterRefsByRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > > > // src: PDB 1.10.155
uint32_t TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(TES* apThis, const ForEachReferenceFunc* apFunc, const NiPoint3* arCenter, float afRadius);

// TES::ForEachLoadedReferenceWithinRadius<`anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference> > // src: PDB 1.10.155
uint32_t TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(
    TES* apThis,
    const void* arFunc,
    const NiPoint3* arCenter,
    float afRadius,
    bool abOriginOnly,
    bool abXYOnly)
{
    FilterRefsByRadius filterRef;
    ForEachReferenceFunc func;

    filterRef.rFunc = arFunc;
    filterRef.bOriginOnly = abOriginOnly;
    filterRef.fRadius = afRadius;
    filterRef.fRadiusSqr = afRadius * afRadius;
    filterRef.bXYOnly = abXYOnly;
    filterRef.rCenter = arCenter;
    func.rFunc = &filterRef;
    return TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(apThis, &func, arCenter, afRadius);
}
}   // namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference

// @f4 0x140103d00  shared/fileio/TES.h:833
namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfBaseObject_CollectReferences {
void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_CollectReferences(void* a_owner, QueryData** a_context);

void TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfBaseObject_CollectReferences(void* a_owner, void* a_first, void* arCenter, float afRadius, bool abOriginOnly, bool abXYOnly)
{
    QueryData filterRef;
    filterRef.first = a_first;
    filterRef.second = arCenter;
    filterRef.radiusSquared = afRadius * afRadius;
    filterRef.radius = afRadius;
    filterRef.flagA = abOriginOnly;
    filterRef.flagB = abXYOnly;
    QueryData* context = &filterRef;
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_CollectReferences(a_owner, &context);
}
}   // namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfBaseObject_CollectReferences

// @f4 0x140103d50  shared/fileio/TES.h:833
namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfBaseObject_FindClosestReference {
void TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_FindClosestReference(void* a_owner, QueryData** a_context);

void TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfBaseObject_FindClosestReference(void* a_owner, void* a_first, void* arCenter, float afRadius, bool abOriginOnly, bool abXYOnly)
{
    QueryData filterRef;
    filterRef.first = a_first;
    filterRef.second = arCenter;
    filterRef.radiusSquared = afRadius * afRadius;
    filterRef.radius = afRadius;
    filterRef.flagA = abOriginOnly;
    filterRef.flagB = abXYOnly;
    QueryData* context = &filterRef;
    TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_FindClosestReference(a_owner, &context);
}
}   // namespace ns_TES_ForEachLoadedReferenceWithinRadius_FilterReferencesOfBaseObject_FindClosestReference

// @f4 0x140103ee0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences {
class TESObjectREFR;
struct SpatialReferenceVisitor;
struct TESFileArray;
struct ExtraDataList;
struct CellData;
struct CellLandscape;
struct NavMeshArray;
struct AutoWater;
struct WaterUpdateEntry;

enum class TraversalResult : uint32_t
{
    Stop = 0,
    Continue = 1
};

struct ReferencePointer
{
    TESObjectREFR* reference;

    TESObjectREFR* Get() const { return reference; }
};

struct ReferenceArray
{
    struct Allocator
    {
        ReferencePointer* entries;
        uint32_t capacity;
    };

    Allocator storage;
    uint32_t count;

    const ReferencePointer& At(ptrdiff_t index) const { return storage.entries[index]; }
};

struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long depth;

    void Release()
    {
        const long held = depth;
        const long remaining = held - 1;
        if (!remaining)
        {
            OwningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, held);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct WaterUpdateSet
{
    uint64_t hashPolicy;
    uint32_t allocatorFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    WaterUpdateEntry* chainEnd;
    void* allocator;
    WaterUpdateEntry* entries;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
TraversalResult TES_FilterRefsByRadius_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(SpatialReferenceVisitor* visitor, TESObjectREFR* reference);

struct ScopedReferenceLock
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* referencesLock)
    {
        lock = referencesLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

class TESObjectCELL
{
public:
    TraversalResult ForEachReference(SpatialReferenceVisitor* visitor);

private:
    void* formVtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    void* fullNameVtable;
    const char* fullName;
    BSSpinLock grassCreateLock;
    BSSpinLock grassTaskLock;
    uint16_t cellFlags;
    uint16_t cellGameFlags;
    uint8_t cellState;
    bool autoWaterLoaded;
    bool cellDetached;
    ExtraDataList* extraData;
    CellData* cellData;
    CellLandscape* landscape;
    float waterHeight;
    NavMeshArray* navMeshes;
    ReferenceArray references;
    AutoWater* autoWater;
    WaterUpdateSet waterUpdates;
    BSSpinLock referencesLock;
};

TraversalResult TESObjectCELL::ForEachReference(SpatialReferenceVisitor* aFunc)
{
    ScopedReferenceLock guard;
    guard.Enter(&referencesLock);

    TraversalResult result = TraversalResult::Continue;
    for (ptrdiff_t index = static_cast<int32_t>(references.count) - 1;
         index >= 0 && result == TraversalResult::Continue; --index)
    {
        result = TES_FilterRefsByRadius_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(aFunc, references.At(index).Get());
    }

    guard.Leave();
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences

// @f4 0x1401040c0  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_FindClosestReference {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw(); // lock

// Holds a spin lock for a scope.
struct Locker
{
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    ~Locker()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Item;
struct Visitor;

uint32_t TES_FilterRefsByRadius_operator_call_FilterReferencesOfBaseObject_FindClosestReference(Visitor* visitor, Item* item) throw(); // 1 to continue

struct TESObjectCELL
{
    uint32_t TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_FindClosestReference(Visitor* visitor);

    uint8_t          unk00[0x70];
    Item** ReferencesA_pBuffer; // 0x70
    uint64_t         unk78;
    uint32_t         ReferencesA_iSize; // 0x80
    uint8_t          unk84[0x3C];
    BSSpinLock       lock;  // 0xC0
};

// Visits the items from last to first under the lock until the visitor stops; returns its last answer.
uint32_t TESObjectCELL::TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_FindClosestReference(Visitor* aFunc)
{
    Locker locker(&lock);
    uint32_t result = 1;
    for (int64_t i = static_cast<int32_t>(ReferencesA_iSize - 1); i >= 0 && result == 1; --i)
    {
        Item* item = ReferencesA_pBuffer[i];
        result = TES_FilterRefsByRadius_operator_call_FilterReferencesOfBaseObject_FindClosestReference(aFunc, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_FindClosestReference

// @f4 0x140104270  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_SetCullMarkersFunctor {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int SetCullMarkersFunctor_operator_call(void* context, void* entry);

struct TESObjectCELL {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
    int ForEachReference(void* context);
};

int TESObjectCELL::ForEachReference(void* aFunc)
{
    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(this->entries.data);
        result = SetCullMarkersFunctor_operator_call(aFunc, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_SetCullMarkersFunctor

// @f4 0x140104470  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CellAttachDetachEvent_ArrayEqualFunctor {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<CellAttachDetachEvent>*, BSTEventSink<CellAttachDetachEvent>*>: tells whether two items are the same.
struct BSTEventSinkCellAttachDetachEventEqualFunctor {
    bool operator()(const BSTEventSinkCellAttachDetachEvent* a, const BSTEventSinkCellAttachDetachEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_CellAttachDetachEvent_ArrayEqualFunctor(BSTEventSinkCellAttachDetachEventPtrArray& arArray, BSTEventSinkCellAttachDetachEvent*& arValue, BSTEventSinkCellAttachDetachEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkCellAttachDetachEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_CellAttachDetachEvent_ArrayEqualFunctor

// @f4 0x1401044d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_CellAttachDetachEvent {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_CellAttachDetachEvent(BSTEventSinkCellAttachDetachEventPtrArray& arArray, BSTEventSinkCellAttachDetachEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkCellAttachDetachEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_CellAttachDetachEvent

// @f4 0x140104530  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LoadingStatusChanged_Event_ArrayEqualFunctor {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LoadingStatusChanged::Event>*, BSTEventSink<LoadingStatusChanged::Event>*>: tells whether two items are the same.
struct BSTEventSinkLoadingStatusChanged_EventEqualFunctor {
    bool operator()(const BSTEventSinkLoadingStatusChanged_Event* a, const BSTEventSinkLoadingStatusChanged_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_LoadingStatusChanged_Event_ArrayEqualFunctor(BSTEventSinkLoadingStatusChanged_EventPtrArray& arArray, BSTEventSinkLoadingStatusChanged_Event*& arValue, BSTEventSinkLoadingStatusChanged_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLoadingStatusChanged_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LoadingStatusChanged_Event_ArrayEqualFunctor

// @f4 0x140104590  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LoadingStatusChanged_Event {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_LoadingStatusChanged_Event(BSTEventSinkLoadingStatusChanged_EventPtrArray& arArray, BSTEventSinkLoadingStatusChanged_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLoadingStatusChanged_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LoadingStatusChanged_Event

// @f4 0x1401045f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESObjectCELL {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectCELL*, TESObjectCELL*>: tells whether two items are the same.
struct TESObjectCELLEqualFunctor {
    bool operator()(const TESObjectCELL* a, const TESObjectCELL* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectCELL(TESObjectCELLPtrArray& arArray, TESObjectCELL*& arValue, TESObjectCELLEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESObjectCELL**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectCELL

// @f4 0x140104650  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL(TESObjectCELLPtrArray& arArray, TESObjectCELL*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectCELL**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL

// @f4 0x1401046b0  bscore/bstintrusiverbtree.h:45
uint8_t* BSTIntrusiveRBTree_Iterate_BSShaderData(uint8_t* node)
{
    uint8_t* res = nullptr;
    if (node) {
        uint8_t* left = *reinterpret_cast<uint8_t**>(node + 0x18);
        if (left) {
            uint8_t* r = *reinterpret_cast<uint8_t**>(left + 0x10);
            if (r) {
                do {
                    node = r;
                    r = *reinterpret_cast<uint8_t**>(r + 0x10);
                } while (r);
                return node;
            }
            return left;
        }
        uint8_t* parent = reinterpret_cast<uint8_t*>(*reinterpret_cast<uintptr_t*>(node + 0x28) & ~static_cast<uintptr_t>(1));
        while (parent && !res) {
            if (*reinterpret_cast<uint8_t**>(parent + 0x10) == node) {
                res = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<uint8_t*>(*reinterpret_cast<uintptr_t*>(parent + 0x28) & ~static_cast<uintptr_t>(1));
            }
        }
    }
    return res;
}

// @f4 0x140104720  game/misc/MemoryLevelManager.h:35
namespace ns_MemoryLevelManager_OnMemoryFree_lambda_089a2d41 {
extern "C" {
void MemoryLevelManager_BeginMemoryFree(void* context, uint64_t* state, uint32_t index, bool enabled);
void TES_lambda_089a2d41_operator_call(void* object);
void MemoryLevelManager_FreeReleasedObjects(void* context);
void MemoryLevelManager_EndMemoryFree(void* context, uint64_t* state);
}

// src: reasoned name from the paired calls that save and restore context state.
void ProcessObjectWithSavedContext(void* context, void* arBeforeFreeFun)
{
    uint64_t freedata;
    MemoryLevelManager_BeginMemoryFree(context, &freedata, 0, true);
    TES_lambda_089a2d41_operator_call(arBeforeFreeFun);
    MemoryLevelManager_FreeReleasedObjects(context);
    MemoryLevelManager_EndMemoryFree(context, &freedata);
}
}   // namespace ns_MemoryLevelManager_OnMemoryFree_lambda_089a2d41

// @f4 0x140104770  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_LeftRight {
extern void BSTIntrusiveRBTree_Rotate_BSShaderData_BSMaterialDB_8192_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSShaderData_BSMaterialDB_8192_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_LeftRight(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSShaderData_BSMaterialDB_8192_RightLeft(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSShaderData_BSMaterialDB_8192_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_LeftRight

// @f4 0x1401048b0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_RightLeft {
extern void BSTIntrusiveRBTree_Rotate_BSShaderData_BSMaterialDB_8192_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSShaderData_BSMaterialDB_8192_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_RightLeft(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSShaderData_BSMaterialDB_8192_LeftRight(arpTreeRoot, sibling);
            sibling = (*arpParent)->left;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSShaderData_BSMaterialDB_8192_RightLeft(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSShaderData_BSMaterialDB_8192_RightLeft

// @f4 0x1401049f0  bscore/bstarrayalg.h:454
namespace ns_RemoveFirstEqualFast_TESObjectCELL {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_TESObjectCELL(ObjectArray* arArray, ListedObject** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = arArray->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        arArray->base.MoveItems(arArray->allocator.data, index, arArray->base.size - count, count, sizeof(ListedObject*));
        --arArray->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_TESObjectCELL

// @f4 0x140104a90  bscore/bstarrayalg.h:462
namespace ns_RemoveFirstEqualFast_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL {
struct ListedObject;

// A pointer array laid out as the engine's arrays are.
struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqualFast_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL(ObjectArray* arArray, ListedObject** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<ListedObject**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = arArray->base.size - index - 1;
        if (tail < count) {
            count = tail;
        }
        arArray->base.MoveItems(arArray->allocator.data, index, arArray->base.size - count, count, sizeof(ListedObject*));
        --arArray->base.size;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqualFast_TESObjectCELL_BSTArrayHeapAllocator_TESObjectCELL

// @f4 0x140104b30  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSShaderData_BSMaterialDB_8192_LeftRight {
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSShaderData_BSMaterialDB_8192_LeftRight(RbTree* arpTreeRoot, RbNode** apNode, RbNode** apParent, RbNode* apGrandparent) {
    RbNode* uncle = apGrandparent->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    RbNode* n = *apParent;
    if (*apNode == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *apNode;
        RbNode* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    RbNode* top = *apParent;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    RbNode* l = apGrandparent->m_left;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((RbNode*)parent2)->m_right == apGrandparent)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSShaderData_BSMaterialDB_8192_LeftRight

// @f4 0x140104c80  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSShaderData_BSMaterialDB_8192_RightLeft {
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSShaderData_BSMaterialDB_8192_RightLeft(RbTree* arpTreeRoot, RbNode** apNode, RbNode** apParent, RbNode* apGrandparent) {
    RbNode* uncle = apGrandparent->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    RbNode* n = *apParent;
    if (*apNode == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *apNode;
        RbNode* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    RbNode* top = *apParent;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    RbNode* l = apGrandparent->m_right;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((RbNode*)parent2)->m_left == apGrandparent)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSShaderData_BSMaterialDB_8192_RightLeft

// @f4 0x140104dd0  bscore/bstintrusiverbtree.h:436
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}

// @f4 0x140104e40  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt28(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[2]);
    const uintptr_t oldParentAndColor = node[5];
    const uintptr_t moved = pivot[3];
    pivot[3] = reinterpret_cast<uintptr_t>(node);
    node[5] = (node[5] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[2] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[5] = (child[5] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[3] == original) {
        parent[3] = replacement;
    } else {
        parent[2] = replacement;
    }
    pivot[5] = (pivot[5] & 1) | oldParent;
}

// @f4 0x140107000  shared/fileio/TES.h:645
namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences {
// addr: 0x140107120
// src: reasoned name

struct LocalA { float* min; float* max; void** out; };
struct LocalB { char pad[0x50]; };
struct Pair { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(LocalB*, float*, float*);
extern int TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences(LocalB*, void*);

int TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences(LocalA* a, LocalB* arCell)
{
    float x, fcellY;
    TESObjectCELL_GetWorldXandY(arCell, &x, &fcellY);
    float c = CELL_WIDTH_FLOAT;
    Pair p = { x, fcellY };
    Pair q = { c + x, c + fcellY };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return BSContainer::Continue;
    return TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences(arCell, *a->out);
}
}   // namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences

// @f4 0x140107090  shared/fileio/TES.h:645
namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference {
// addr: 0x140107120
// src: reasoned name

struct LocalA { float* min; float* max; void** out; };
struct LocalB { char pad[0x50]; };
struct Pair { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(LocalB*, float*, float*);
extern int TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_FindClosestReference(LocalB*, void*);

int TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference(LocalA* a, LocalB* arCell)
{
    float x, fcellY;
    TESObjectCELL_GetWorldXandY(arCell, &x, &fcellY);
    float c = CELL_WIDTH_FLOAT;
    Pair p = { x, fcellY };
    Pair q = { c + x, c + fcellY };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return BSContainer::Continue;
    return TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_FindClosestReference(arCell, *a->out);
}
}   // namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference

// @f4 0x140107120  shared/fileio/TES.h:645
namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences {
// addr: 0x140107120
// src: reasoned name

struct LocalA { float* min; float* max; void** out; };
struct LocalB { char pad[0x50]; };
struct Pair { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(LocalB*, float*, float*);
extern int TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(LocalB*, void*);

int TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(LocalA* a, LocalB* arCell)
{
    float x, fcellY;
    TESObjectCELL_GetWorldXandY(arCell, &x, &fcellY);
    float c = CELL_WIDTH_FLOAT;
    Pair p = { x, fcellY };
    Pair q = { c + x, c + fcellY };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return BSContainer::Continue;
    return TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(arCell, *a->out);
}
}   // namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences

// @f4 0x1401071b0  shared/fileio/TES.h:645
namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference {
// addr: 0x140107120
// src: reasoned name

struct LocalA { float* min; float* max; void** out; };
struct LocalB { char pad[0x50]; };
struct Pair { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(LocalB*, float*, float*);
extern int TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(LocalB*, void*);

int TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(LocalA* a, LocalB* arCell)
{
    float x, fcellY;
    TESObjectCELL_GetWorldXandY(arCell, &x, &fcellY);
    float c = CELL_WIDTH_FLOAT;
    Pair p = { x, fcellY };
    Pair q = { c + x, c + fcellY };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return BSContainer::Continue;
    return TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(arCell, *a->out);
}
}   // namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference

// @f4 0x140107240  shared/fileio/TES.h:645
namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_CollectReferences {
// addr: 0x140107120
// src: reasoned name

struct LocalA { float* min; float* max; void** out; };
struct LocalB { char pad[0x50]; };
struct Pair { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(LocalB*, float*, float*);
extern int TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_CollectReferences(LocalB*, void*);

int TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_CollectReferences(LocalA* a, LocalB* arCell)
{
    float x, fcellY;
    TESObjectCELL_GetWorldXandY(arCell, &x, &fcellY);
    float c = CELL_WIDTH_FLOAT;
    Pair p = { x, fcellY };
    Pair q = { c + x, c + fcellY };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return BSContainer::Continue;
    return TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_CollectReferences(arCell, *a->out);
}
}   // namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_CollectReferences

// @f4 0x1401072d0  shared/fileio/TES.h:645
namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_FindClosestReference {
// addr: 0x140107120
// src: reasoned name

struct LocalA { float* min; float* max; void** out; };
struct LocalB { char pad[0x50]; };
struct Pair { float a, b; };
extern float CELL_WIDTH_FLOAT;
extern void TESObjectCELL_GetWorldXandY(LocalB*, float*, float*);
extern int TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_FindClosestReference(LocalB*, void*);

int TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_FindClosestReference(LocalA* a, LocalB* arCell)
{
    float x, fcellY;
    TESObjectCELL_GetWorldXandY(arCell, &x, &fcellY);
    float c = CELL_WIDTH_FLOAT;
    Pair p = { x, fcellY };
    Pair q = { c + x, c + fcellY };
    if (p.a >= a->max[0] || !(a->min[0] < q.a) || p.b >= a->max[1] || !(a->min[1] < q.b))
        return BSContainer::Continue;
    return TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_FindClosestReference(arCell, *a->out);
}
}   // namespace ns_TES_FilterCellByAABB_operator_call_FilterReferencesOfBaseObject_FindClosestReference

// @f4 0x140107360  shared/fileio/TES.cpp:10659
namespace ns_FilterReferencesForAllKeywordsOfSet_CollectReferences_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    void* allocator;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* data;
    uint32_t capacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(this->data); }
};

class BGSKeyword;
class TBO_InstanceData;

class BGSKeywordForm {
public:
    virtual void Unknown00();
    virtual bool HasKeyword(const BGSKeyword* akKeyword, const TBO_InstanceData* akData) const;
};

class TESObjectREFR {
public:
    char pad00[0x28];
    volatile long refCount;
    char pad2c[0x24];
    BGSKeywordForm keywordForm;
};

template <class T>
class NiPointer {
public:
    __forceinline NiPointer(const NiPointer& other) : ptr(other.ptr) {
        T* object = other.ptr;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        ptr = object;
    }

    T* ptr;
};

namespace {

struct CollectReferences {
    BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>& references;

    __forceinline void operator()(NiPointer<TESObjectREFR>& aspRef) const
    {
        uint32_t capacity = references.capacity;
        BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>& array = references;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &array;
        uint32_t index = array.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&array.Data()[index]) NiPointer<TESObjectREFR>(aspRef);
        }
    }
};

template <class Collector>
struct FilterReferencesForAllKeywordsOfSet {
    const BSTArray<BGSKeyword*, BSScrapArrayAllocator>& keywords;
    Collector& collector;

    int operator()(NiPointer<TESObjectREFR>& aspRef) const;
};

// src: PC_PDB_2019 0x140107360
template <class Collector>
int FilterReferencesForAllKeywordsOfSet<Collector>::operator()(NiPointer<TESObjectREFR>& aspRef) const
{
    if (aspRef.ptr) {
        bool hasAll = true;
        for (uint32_t i = 0; i < keywords.size && hasAll; ++i) {
            BGSKeywordForm& form = aspRef.ptr->keywordForm;
            hasAll = form.HasKeyword(keywords.Data()[i], 0);
        }
        if (hasAll) {
            collector(aspRef);
        }
    }
    return 1;
}

template int FilterReferencesForAllKeywordsOfSet<CollectReferences>::operator()(NiPointer<TESObjectREFR>&) const;

} // namespace
}   // namespace ns_FilterReferencesForAllKeywordsOfSet_CollectReferences_operator_call

// @f4 0x140107570  shared/fileio/TES.cpp:10618
namespace ns_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences_operator_call {
extern "C" int BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add(__int64, __int64);

static __forceinline void Help_1(unsigned int& v1008, __int64& v1005, __int64& v1009, __int64& v1003)
{
    v1008 = (unsigned int)(*(int*)((char*)(v1005) + 24));
    v1009 = (__int64)(*(__int64*)((char*)(v1003) + 224));
}

static __forceinline void Help_2(__int64& v1011, __int64 v1005, unsigned int& v1006, __int64 v1010, __int64 v1009, unsigned int v1007)
{
    v1011 = (__int64)(*(__int64*)((char*)(v1005) + 8));
    v1006 = (unsigned int)(((__int64)*(__int64*)((char*)(v1010) + v1011) == v1009) ? v1007 : v1006);
}
static inline void Help_3(__int64& v1004, __int64 a0, __int64& v1003, __int64 a1)
{
    v1004 = (__int64)((__int64)(a0));
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
}

int FilterReferencesOfAnyBaseObjectOfSet_CollectReferences_operator_call(__int64 self, __int64 aspRef, int a2)
{

    __int64 v1004;
    __int64 v1005;

    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;


    __int64 v1012;
    __int64 v1013;
    unsigned int v1027;
    unsigned int v1030;
    __int64 v1003;
    v1004 = (__int64)((__int64)(self));
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(aspRef))));
    __int64 v1011;
    if (v1003 != (__int64)0) {
        __int64 v1010;
        unsigned int v1006;
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(self))));
        v1006 = (unsigned int)((int)(-1));
        v1007 = (unsigned int)((unsigned int)0);
        {
            unsigned int& v1008_in1 = v1008;
            __int64& v1005_in1 = v1005;
            __int64& v1009_in1 = v1009;
            __int64& v1003_in1 = v1003;
            v1008_in1 = (unsigned int)(*(int*)((char*)(v1005_in1) + 24));
            v1009_in1 = (__int64)(*(__int64*)((char*)(v1003_in1) + 224));
        }
        if (v1008 != (unsigned int)0) {
            v1010 = (unsigned int)(v1007);
            LocalL:;
            if (v1006 == (unsigned int)(-1)) {
                Help_2(v1011, v1005, v1006, v1010, v1009, v1007);
                v1007 = (unsigned int)(v1007 + (unsigned int)1);
                v1010 = (__int64)(v1010 + (__int64)8);
                if (v1007 < v1008) goto LocalL;
                if (v1006 == (unsigned int)(-1)) {
                  ;
          {
            v1027 = (unsigned int)((int)1);
          return (int)((int)(v1027));
          }
                }
            }
            v1012 = (__int64)(*(__int64*)((char*)(v1004) + 8));
            v1013 = (__int64)(*(__int64*)((char*)(v1012)));
            BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add((__int64)(v1013), (__int64)((__int64)(aspRef)));
        }
        ;
        v1027 = (unsigned int)((int)1);
        return (int)((int)(v1027));
    }
    else {
    v1030 = (unsigned int)((int)1);
    return (int)((int)(v1030));
}
}
}   // namespace ns_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences_operator_call

// @f4 0x1401075f0  shared/fileio/TES.cpp:10618
namespace ns_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_operator_call {
class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) const { return static_cast<T*>(this->data)[i]; }
    uint32_t GetItemIndex(const T& aItem) const {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i) {
            if ((*this)[i] == aItem) {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

template <class T>
class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1,
};
}

// Only the base object pointer at +0xE0 (OBJ_REFR::objectReference) is read here.
class TESFileArray;
class TESObjectCELL;
class TESObjectREFR {
public:
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    void* pUnknown00;
    TESFileArray* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    TESObjectCELL* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    TESBoundObject* pObjectReference;
};

// The set of base objects the filter accepts; its object array starts at +0x8.
struct BaseObjectSet {
    void* pUnknown00;
    BSTArray<TESBoundObject*, BSTArrayHeapAllocator> Objects;
};

// `anonymous namespace'::FindClosestReference (placeholder name).
struct LocalFindClosestReference;

// `anonymous namespace'::FindClosestReference::operator()
BSContainer::ForEachResult FindClosestReference_operator_call(LocalFindClosestReference* apThis, NiPointer<TESObjectREFR>& aspRef);

// `anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<`anonymous namespace'::FindClosestReference>
struct FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference {
    BSContainer::ForEachResult FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_operator_call(NiPointer<TESObjectREFR>& aspRef) const;

    const BaseObjectSet* pSet;
    LocalFindClosestReference* pFunctor;
};

// addr: 0x1401075f0
// src: public PC_PDB_2019 0x1401075f0
// `anonymous namespace'::FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference>::operator()
BSContainer::ForEachResult FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference::FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_operator_call(
    NiPointer<TESObjectREFR>& aspRef) const {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (aspRef) {
        if (pSet->Objects.GetItemIndex(aspRef->GetObjectReference()) != (uint32_t)-1) {
            eResult = FindClosestReference_operator_call(pFunctor, aspRef);
        }
    }
    return eResult;
}
}   // namespace ns_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_operator_call

// @f4 0x140107750  shared/fileio/TES.cpp:10561
namespace ns_FilterReferencesOfBaseObject_FindClosestReference_operator_call {
extern "C" uint32_t FindClosestReference_operator_call(void* visitor, void** reference);

// src: reasoned name from the owner check and reference-counted visit.
uint32_t VisitReferenceIfOwnerMatches(const uintptr_t* context, void* reference)
{
    uint32_t result = 1;
    void* heldReference = reference;

    if (reference) {
        unsigned char* object = static_cast<unsigned char*>(reference);
        _InterlockedIncrement(reinterpret_cast<long*>(object + 0x28));

        if (*reinterpret_cast<const uintptr_t*>(object + 0xE0) == context[0]) {
            result = FindClosestReference_operator_call(reinterpret_cast<void*>(context[1]), &heldReference);
        }

        unsigned char* handle = object + 0x20;
        uint32_t remaining = static_cast<uint32_t>(
            _InterlockedExchangeAdd(reinterpret_cast<long*>(handle + 8), -1)) - 1;
        if ((remaining & 0x3FF) == 0) {
            typedef void (*HandleMethod)(void*);
            (*reinterpret_cast<HandleMethod**>(handle))[1](handle);
        }
    }

    return result;
}
}   // namespace ns_FilterReferencesOfBaseObject_FindClosestReference_operator_call

// @f4 0x14010a000  shared/tesforms/world/TESObjectCELL.h:697
namespace ns_TESObjectCELL_GetUseSkyLighting {
struct TESObjectCELL {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; char f040;
    unsigned char value;
    bool GetUseSkyLighting();
};

// src: reasoned - low bit of the byte at 0x41
bool TESObjectCELL::GetUseSkyLighting()
{
    if (value & 1)
        return true;
    return false;
}
}   // namespace ns_TESObjectCELL_GetUseSkyLighting

// @f4 0x14010a010  gamebryo/corelibs/nimain/NiCamera.inl:65
void* NiCamera_GetViewFrustum(void* object)
{
    return static_cast<char*>(object) + 0x160;
}

// @f4 0x14010a020  shared/tesforms/world/TESWorldSpace.h:265
namespace ns_TESWorldSpace_GetWaterEnvMapName {
    struct TESWorldSpace { char m_pad[1];
    TESWorldSpace* GetWaterEnvMapName();
};
TESWorldSpace* TESWorldSpace::GetWaterEnvMapName() { return (TESWorldSpace*)(this + 0x250); }
}   // namespace ns_TESWorldSpace_GetWaterEnvMapName

// @f4 0x14010a030  shared/sky/Sky.h:492
namespace ns_Sky_GetWindAngle {
struct Sky {
    char m_pad_0x0[0x320];
    float fWindAngle;
    float GetWindAngle();
};

float Sky::GetWindAngle() { return fWindAngle; }
}   // namespace ns_Sky_GetWindAngle

// @f4 0x14010a040  shared/sky/Sky.h:491
namespace ns_Sky_GetWindSpeed {
struct Sky {
    char m_pad_0x0[0x31c];
    float fWindSpeed;
    float GetWindSpeed();
};

float Sky::GetWindSpeed() { return fWindSpeed; }
}   // namespace ns_Sky_GetWindSpeed

// @f4 0x14010a050  gamebryo/corelibs/nimain/NiCamera.inl:23
namespace ns_NiCamera_GetWorldDirection {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword70To0And74To4And78To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[28];
    dest[1] = src[29];
    dest[2] = src[30];
    return dest;
}
}   // namespace ns_NiCamera_GetWorldDirection

// @f4 0x14010a070  gamebryo/corelibs/nimain/NiCamera.inl:17
namespace ns_NiCamera_GetWorldLocation {
    struct NiCamera { char m_pad[1];
    NiCamera* GetWorldLocation();
};
NiCamera* NiCamera::GetWorldLocation() { return (NiCamera*)(this + 0xa0); }
}   // namespace ns_NiCamera_GetWorldLocation

// @f4 0x14010a080  shared/tesforms/world/TESLand.h:535
namespace ns_TESObjectLAND_HasVertices {
// TESObjectLAND_HasVertices: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct TESObjectLAND {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t pParentCell;  // 30
    uint64_t spQueuedTextures;  // 38
    void*    pLoadedData;  // 40

    bool TESObjectLAND_HasVertices();
};

bool TESObjectLAND::TESObjectLAND_HasVertices()
{
    return pLoadedData != 0;
}
}   // namespace ns_TESObjectLAND_HasVertices

// @f4 0x14010a090  shared/tesforms/world/TESObjectCELL.h:736
namespace ns_TESObjectCELL_HasWater {
struct TESObjectCELL
{
	char pad00[0x40];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool HasWater() const;
};

bool TESObjectCELL::HasWater() const
{
	return ucField;
}
}   // namespace ns_TESObjectCELL_HasWater

// @f4 0x14010a130  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BGSAutoWater_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSAutoWater_QBuffer_cBuffer;
Singleton* BGSAutoWater_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BGSAutoWater_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSAutoWater)
        BSTSingletonSDMBase_pinstanceS_BGSAutoWater = BGSAutoWater_ctor(&BSTSingletonSDMOpStaticBuffer_BGSAutoWater_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BGSAutoWater_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14010a160  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_ModelLoader_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ModelLoader_QBuffer_cBuffer;
Singleton* ModelLoader_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ModelLoader_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_ModelLoader)
        BSTSingletonSDMBase_pinstanceS_ModelLoader = ModelLoader_ctor(&BSTSingletonSDMOpStaticBuffer_ModelLoader_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ModelLoader_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14010a190  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_TESDataHandler_QBuffer_cBuffer;
Singleton* TESDataHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        BSTSingletonSDMBase_pinstanceS_TESDataHandler = TESDataHandler_ctor(&BSTSingletonSDMOpStaticBuffer_TESDataHandler_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14010a1c0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_TESIdleManager_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_TESIdleManager_QBuffer_cBuffer;
Singleton* TESIdleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_TESIdleManager_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_TESIdleManager)
        BSTSingletonSDMBase_pinstanceS_TESIdleManager = TESIdleManager_ctor(&BSTSingletonSDMOpStaticBuffer_TESIdleManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_TESIdleManager_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14010a1f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_TESWaterSystem_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_TESWaterSystem_QBuffer_cBuffer;
Singleton* TESWaterSystem_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_TESWaterSystem_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_TESWaterSystem)
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem = TESWaterSystem_ctor(&BSTSingletonSDMOpStaticBuffer_TESWaterSystem_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_TESWaterSystem_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x14010a220  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSAutoWater {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSAutoWater;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BGSAutoWater_QBuffer_cBuffer;
Singleton* BGSAutoWater_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSAutoWater()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSAutoWater)
        BSTSingletonSDMBase_pinstanceS_BGSAutoWater = BGSAutoWater_ctor(&BSTSingletonSDMOpStaticBuffer_BGSAutoWater_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSAutoWater

// @f4 0x14010a250  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ModelLoader_QBuffer_cBuffer;
Singleton* ModelLoader_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_ModelLoader()
{
    if (!BSTSingletonSDMBase_pinstanceS_ModelLoader)
        BSTSingletonSDMBase_pinstanceS_ModelLoader = ModelLoader_ctor(&BSTSingletonSDMOpStaticBuffer_ModelLoader_QBuffer_cBuffer);
}

// @f4 0x14010a280  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_TESDataHandler {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_TESDataHandler_QBuffer_cBuffer;
Singleton* TESDataHandler_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_TESDataHandler()
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler)
        BSTSingletonSDMBase_pinstanceS_TESDataHandler = TESDataHandler_ctor(&BSTSingletonSDMOpStaticBuffer_TESDataHandler_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TESDataHandler

// @f4 0x14010a2b0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_TESIdleManager {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_TESIdleManager_QBuffer_cBuffer;
Singleton* TESIdleManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_TESIdleManager()
{
    if (!BSTSingletonSDMBase_pinstanceS_TESIdleManager)
        BSTSingletonSDMBase_pinstanceS_TESIdleManager = TESIdleManager_ctor(&BSTSingletonSDMOpStaticBuffer_TESIdleManager_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TESIdleManager

// @f4 0x14010a2e0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_TESWaterSystem {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_TESWaterSystem_QBuffer_cBuffer;
Singleton* TESWaterSystem_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_TESWaterSystem()
{
    if (!BSTSingletonSDMBase_pinstanceS_TESWaterSystem)
        BSTSingletonSDMBase_pinstanceS_TESWaterSystem = TESWaterSystem_ctor(&BSTSingletonSDMOpStaticBuffer_TESWaterSystem_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TESWaterSystem

// @f4 0x14010a310  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_TESObjectCELL_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_InitialReserve

// @f4 0x14010a350  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_InitialReserve

// @f4 0x14010a390  bscore/BSTArray.inl:763
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *amValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Insert

// @f4 0x14010a400  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_BSShaderData {
class BSShaderData;
namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};
}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BSShaderData*,
            BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSMaterialDB::DBTraits> >,
    8192> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSShaderData;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSShaderData);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x14010a400
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BSShaderData
