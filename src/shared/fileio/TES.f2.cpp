// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <stdlib.h>
#include <float.h>
#include <math.h>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include "shared/GridArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTEventSource.h"
#include "types/BGSLocation.h"
#include "types/BGSSaveLoadGame.h"
#include "types/ExteriorCellLoader.h"
#include "types/tagRECT.h"
#include "types/TESLandTexture.h"
#include "types/TESObjectLAND.h"
#include "types/TESObjectCELL.h"
#include "types/BGSGrassManager.h"
#include "types/ImageSpaceModifierInstance.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/LoadedAreaBound.h"
#include "types/bhkWorldM.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"

// @f4 0x1400f5d60  shared/fileio/TES.cpp:2610
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
namespace ns_TES_HandleQueuedLoadedAreaShift {
#define NIPOINT2_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL: TESForm at 0, TESFullName at 0x20; the members used here)
class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x140008880 (kept copy)
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? 0 : pWorldSpace; }
    // src: reasoned name (cell states 6 to 8: attach queued, attaching, attached)
    bool IsAttached() const { int iState = cCellState; return iState >= 6 && iState <= 8; }
    void GetDataXandY(int& arX, int& arY) const;
    bool IsRefListLocked();

    char pad00[0x40];               // TESForm, TESFullName, GrassCreateLock, GrassTaskLock
    unsigned short sCellFlags;      // 0x40
    unsigned short sCellGameFlags;  // 0x42
    unsigned char cCellState;       // 0x44
    char pad45[0xc8 - 0x45];
    TESWorldSpace* pWorldSpace;     // 0xc8
};

// src: PC_PDB_2019 (GridArray: virtual table; slot 2 KillAll, slot 3 SetCenter from the map)
class GridArray {
public:
    virtual ~GridArray();
    virtual void DetachAll();
    virtual void KillAll();
    virtual bool SetCenter(int aiX, int aiY);
};

// src: PC_PDB_2019
class GridCellArray : public GridArray {
public:
    bool HasPendingAttachDetach() const;
    void PerformQueuedCellAttachDetach(bool abAll);
};

// src: PC_PDB_2019 (LoadedRectUpdateDelay at 0xd4)
class BGSTerrainManager {
public:
    enum UPDATE_TYPE {};
    void Update(const NiPoint3& aViewPos, const UPDATE_TYPE& aeUpdateType, bool abExteriorPreload);

    char pad00[0xd4];
    unsigned int LoadedRectUpdateDelay;   // 0xd4
};

class TESWorldSpace {
public:
    BGSTerrainManager* GetTerrainManager(bool abAllowCreate);
    BGSLocation* GetLocationForWorldCoord(const NiPoint3& arCoord) const;
};


namespace BSPrecomputedVisibility {
    // src: PC_PDB_2019 (bIsPaused at 0x104)
    class MultiCellVisibilityData {
    public:
        void Update(bool abImmediate);
        void Pause();
        void Resume();

        char pad00[0x104];
        bool bIsPaused;   // 0x104
    };
}

// src: PC_PDB_2019 (iIOManagerThreadID at 0x1420)
class IOManager {
public:
    void Pause();
    void Resume();

    char pad00[0x1420];
    unsigned int iIOManagerThreadID;   // 0x1420
};


class TESDataHandler {
public:
    TESForm* GetFormOfTypeAtIndex(unsigned char aeType, unsigned int auiIndex);
    void UnloadCell(TESObjectCELL* apCell);
};


class BGSDynamicPersistenceManager {
public:
    void Pause();
    void Resume();
};

class BGSGrassManager {
public:
    void RemoveCellGrass(TESObjectCELL& arCell);
};

// src: reasoned layout (the singleton's first member is tested before the grass pass)
class ExteriorCellSingleton {
public:
    bhkWorldM* pFirst;
};

namespace BSTextureDB {
    void PurgeUnusedTextures(bool abFullFlush);
}

enum MODEL_COUNT_TYPE {};


extern bool bPreemptivelyUnloadCells_uValue_str;
extern unsigned int iInteriorBufferSize_uValue_str;
extern unsigned int uGridsToLoad_uValue_str;
extern bool bMinimizeCachedExteriors_uValue_str;
extern unsigned int iExteriorBufferSize_uValue_str;
extern float QueuedGridShiftPosition_y;
extern float BSShaderManager_St_kOldGridArrayCenter_y;
extern float NiPoint2_ZERO_y;

extern const float real_3f800000;   // 1.0f, the floor's step of one (a shared float constant)

// Rounds down to a whole number.
inline float FloorFloat(float afValue)
{
    float fResult = (float)(int)afValue;
    if (afValue - fResult >= 0.0f)
        return fResult;
    return fResult - real_3f800000;
}

extern bool bQueuedGridShift;                                    // bQueuedGridShift
extern NiPoint3 QueuedGridShiftPosition;                                // QueuedGridShiftPosition
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;   // pinstanceS
extern BGSSaveLoadGame* pSaveLoadGame;                        // the save-load game singleton
extern bool TES_bLODFadeInProgress;
extern bool BSTaskThread_sDoUpdateSleep;
extern NiPoint2 BSShaderManager_St_kOldGridArrayCenter_x;
extern NiPoint2 BSShaderManager_St_kGridArrayCenter_x;
extern NiPoint2 NiPoint2_ZERO;
extern float BSShaderManager_St_fTimerValues_5;
extern float BSShaderManager_St_kfGriddArrayLerpStart;
extern bool BSShaderManager_St_bLODFadeInProgress;
extern ExteriorCellLoader* pExteriorCellLoader;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;                         // pinstanceS
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;           // pInstanceS
extern ExteriorCellSingleton* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;                  // pInstanceS
extern int BGSGrassManager_iGrassCellRadius;
extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;                        // pinstanceS
extern IOManager* pIOManager_2;
extern BSTArray<TESObjectCELL*, BSTArrayHeapAllocator> PreloadedExtCellA;   // PreloadedExtCellA

// src: PC_PDB_2019 0x140104a90 (kept copy)
template <class T, class Allocator, class Key>
bool RemoveFirstEqualFast(BSTArray<T, Allocator>& arArray, const Key& arItem)
{
    unsigned int uiFound = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size && uiFound == 0xFFFFFFFF; ++i) {
        // Q14: a sign-extended index gives the game's pointer walk in the inlined copy (an unsigned index keeps [base + i*8])
        if (static_cast<T*>(arArray.data)[(int)i] == arItem)
            uiFound = i;
    }
    if (uiFound != 0xFFFFFFFF) {
        unsigned int uiTail = arArray.size - uiFound - 1;
        unsigned int uiMove = uiTail < 1 ? uiTail : 1;
        arArray.MoveItems(arArray.data, uiFound, arArray.size - uiMove, uiMove, sizeof(T));
        --arArray.size;
    }
    return uiFound != 0xFFFFFFFF;
}

// src: PC_PDB_2019 (TES, 0x138 bytes)
class NiDirectionalLight;
class TES {
public:
    void HandleQueuedLoadedAreaShift();
    bool IsCellInLoadedArea(TESObjectCELL* apCell, bool abIncludeQueued);
    void InitGridCells(const NiPoint3& arPos, bool abFullReload);
    void ClearOldestBufferedExterior(bool abDownToQueued);
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    void InitModelsToLoad(MODEL_COUNT_TYPE aeType);
    void ShowLoadingMenu(BGSLocation* apLoadLocation, bool abLoadingToInterior, bool abSimpleView);
    bool AllCellsInGridLoaded(TESWorldSpace* apWorldSpace, int aiX, int aiY);
    void SetWorldSpace(TESForm* apWorldSpace, bool abFlag);
protected:
    void GridArrayLoad();
    void UpdateEdgeCellVisibility();
    void HideUnneededLandPasses();
public:

    void* pEventSinks[2];               // BSTEventSink<StreamOpenedEvent>, BSTEventSink<PositionPlayerEvent>
    void* pGridDistantA;                // 0x10
    GridCellArray* pGridCellA;          // 0x18
    NiNode* pObjRoot;                     // 0x20
    NiNode* pLODLandRoot;                 // 0x28
    NiNode* pObjLODWaterRoot;             // 0x30
    NiDirectionalLight* pObjLight;                    // 0x38
    NiFogProperty* pObjFog;                      // 0x40
    int iCurrentGridX;                  // 0x48
    int iCurrentGridY;                  // 0x4c
    int iCurrentQueuedX;                // 0x50
    int iCurrentQueuedY;                // 0x54
    TESObjectCELL* pInteriorCell;       // 0x58
    TESObjectCELL** pInteriorBuffer;    // 0x60
    TESObjectCELL** pExteriorBuffer;    // 0x68
    unsigned int iTempInteriorBufferSize;   // 0x70
    unsigned int iTempExteriorBufferSize;   // 0x74
    int iSaveGridX;                     // 0x78
    int iSaveGridY;                     // 0x7c
    char pad80[0xca - 0x80];
    bool bAllowUnusedPurge;             // 0xca
    float fCell_delta_x;                // 0xcc
    float fCell_delta_y;                // 0xd0
    TESWorldSpace* pWorldSpace;         // 0xd8
    char padE0[0x130 - 0xe0];
    LoadedAreaBound* spLoadedAreaBound; // 0x130 NiPointer<LoadedAreaBound>
};
extern TES* tes_2;

 // Is a cell inside a square of cells.
static inline bool SquareContains(int aiMinX, int aiMinY, int aiSize, int aiX, int aiY)
{
    return aiX >= aiMinX && aiX < aiMinX + aiSize && aiY >= aiMinY && aiY < aiMinY + aiSize;
}

 // src: PC_PDB_2019 0x1400f5d60
void TES::HandleQueuedLoadedAreaShift()
{
    if (bQueuedGridShift || pGridCellA->HasPendingAttachDetach())
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->Pause();
    if (pGridCellA->HasPendingAttachDetach())
        pGridCellA->PerformQueuedCellAttachDetach(false);
    else
        ClearOldestBufferedExterior(true);
    if (bQueuedGridShift) {
        bool bLoading = static_cast<bool>((pSaveLoadGame->iGlobalFlags >> 1) & 1);
        pGridCellA->PerformQueuedCellAttachDetach(true);
        if (iCurrentGridX == 0x7fffffff || iCurrentGridY == 0x7fffffff) {
            float fOne = real_3f800000;
            {
                float fValue = QueuedGridShiftPosition.x;
                float fTrunc = (float)(int)fValue;
                if (!(fValue - fTrunc >= 0.0f))
                    fTrunc -= fOne;
                iCurrentGridX = (int)fTrunc >> 12;
            }
            {
                float fValue = QueuedGridShiftPosition_y;
                float fTrunc = (float)(int)fValue;
                if (!(fValue - fTrunc >= 0.0f))
                    fTrunc -= fOne;
                iCurrentGridY = (int)fTrunc >> 12;
            }
            iCurrentQueuedX = iCurrentGridX;
            iCurrentQueuedY = iCurrentGridY;
            BGSLocation* pLocation = 0;
            if (pWorldSpace)
                pLocation = pWorldSpace->GetLocationForWorldCoord(QueuedGridShiftPosition);
            ShowLoadingMenu(pLocation, false, false);
            BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->Pause();
            IOManager* pIOManager = pIOManager_2;
            bool bIOPaused;
            if (GetCurrentThreadId() != pIOManager->iIOManagerThreadID) {
                pIOManager->Pause();
                bIOPaused = true;
            } else {
                bIOPaused = false;
            }
            InitGridCells(QueuedGridShiftPosition, false);
            if (bIOPaused)
                pIOManager_2->Resume();
            BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->Resume();
        } else {
            BSTaskThread_sDoUpdateSleep = false;
            int iX = (int)FloorFloat(QueuedGridShiftPosition.x) >> 12;
            int iY = (int)FloorFloat(QueuedGridShiftPosition_y) >> 12;
            if (bLoading && static_cast<bool>((pSaveLoadGame->iGlobalFlags >> 5) & 1)) {
                iX = iCurrentGridX;
                iY = iCurrentGridY;
            }
            iCurrentQueuedX = iX;
            iCurrentQueuedY = iY;
            int iDeltaX = iX - iCurrentGridX;
            iCurrentGridX = iX;
            int iDeltaY = iY - iCurrentGridY;
            iCurrentGridY = iY;
            BSShaderManager_St_kOldGridArrayCenter_x = BSShaderManager_St_kGridArrayCenter_x;
            BSShaderManager_St_kGridArrayCenter_x = NiPoint2((float(iCurrentGridX) + 0.5f) * 4096.0f, (float(iCurrentGridY) + 0.5f) * 4096.0f);
            if ((BSShaderManager_St_kOldGridArrayCenter_x.x == NiPoint2_ZERO.x && BSShaderManager_St_kOldGridArrayCenter_y == NiPoint2_ZERO_y) || abs(iDeltaX) > 1 || abs(iDeltaY) > 1)
                BSShaderManager_St_kOldGridArrayCenter_x = BSShaderManager_St_kGridArrayCenter_x;
            TES_bLODFadeInProgress = true;
            BSShaderManager_St_kfGriddArrayLerpStart = BSShaderManager_St_fTimerValues_5;
            BSShaderManager_St_bLODFadeInProgress = true;
            HideUnneededLandPasses();
            if (!pInteriorCell) {
                pExteriorCellLoader->PostProcessCompletedTasks();
                if (pExteriorCellLoader->TryCancelTasks())
                    pExteriorCellLoader->WaitForTasks();
            }
            if (!pInteriorCell || bLoading) {
                if (bPreemptivelyUnloadCells_uValue_str) {
                    unsigned int uiUnloaded = 0;
                    for (unsigned int i = 0; i < iInteriorBufferSize_uValue_str; ++i) {
                        if (pInteriorBuffer[i] && (!pInteriorCell || pInteriorBuffer[i] != pInteriorCell) &&
                            !pInteriorBuffer[i]->IsRefListLocked()) {
                            BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pInteriorBuffer[i]);
                            ++uiUnloaded;
                            pInteriorBuffer[i] = 0;
                        }
                    }
                    if (uiUnloaded && bAllowUnusedPurge)
                        BSTextureDB::PurgeUnusedTextures(false);
                }
                if (!pWorldSpace)
                    SetWorldSpace(BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetFormOfTypeAtIndex(0x4a, 0), true);
                pGridCellA->SetCenter(iX, iY);
                bool bPersistencePaused = false;
                if (!AllCellsInGridLoaded(pWorldSpace, iCurrentGridX, iCurrentGridY)) {
                    bPersistencePaused = true;
                    BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->Pause();
                }
                if (abs(iDeltaX) > 1 || abs(iDeltaY) > 1)
                    InitModelsToLoad(MODEL_COUNT_TYPE(0));
                GridArrayLoad();
                if (BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS->pFirst) {
                    int iOldY = iCurrentGridY - iDeltaY;
                    int iOldX = iCurrentGridX - iDeltaX;
                    int iRadius = BGSGrassManager_iGrassCellRadius;
                    for (int iCellY = iOldY - iRadius; iCellY <= iRadius + iOldY; ++iCellY) {
                        for (int iCellX = iOldX - iRadius; iCellX <= iRadius + iOldX; ++iCellX) {
                            if (abs(iCellY - iCurrentGridY) > iRadius || abs(iCellX - iCurrentGridX) > iRadius) {
                                TESObjectCELL* pCell = GetGridCellCell(iCellX, iCellY);
                                if (pCell)
                                    BSTSingletonSDMBase_pinstanceS_BGSGrassManager->RemoveCellGrass(*pCell);
                            }
                        }
                    }
                }
                UpdateEdgeCellVisibility();
                if (bPersistencePaused)
                    BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->Resume();
            }
            if (bAllowUnusedPurge)
                BSTextureDB::PurgeUnusedTextures(false);
            if (!pInteriorCell && pWorldSpace && !bLoading) {
                pWorldSpace->GetTerrainManager(false)->LoadedRectUpdateDelay = 0xFFFFFFFF;
                pWorldSpace->GetTerrainManager(false)->Update(QueuedGridShiftPosition, BGSTerrainManager::UPDATE_TYPE(3), false);
            }
            BSTaskThread_sDoUpdateSleep = true;
        }
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->Update(bLoading);
        if (spLoadedAreaBound)
            spLoadedAreaBound->bRecomputeBounds = true;
        bQueuedGridShift = false;
    }
    // Q14: is the cell part of the current or the queued loaded area; the game has this test inline in the loop below
    auto IsCellInLoadedArea = [](TESObjectCELL* apCell) -> bool {
        TES* pTES = tes_2;
        if (pTES->pInteriorCell)
            return apCell == pTES->pInteriorCell;
        TESWorldSpace* pWorldSpace = tes_2->pWorldSpace;
        if (pWorldSpace == apCell->GetWorldSpace()) {
             int iX, iY;
            apCell->GetDataXandY(iX, iY);
            const int iHalf = uGridsToLoad_uValue_str >> 1;
            if (SquareContains(pTES->iCurrentGridX - iHalf, pTES->iCurrentGridY - iHalf, uGridsToLoad_uValue_str, iX, iY))
                return true;
            if (SquareContains(pTES->iCurrentQueuedX - iHalf, pTES->iCurrentQueuedY - iHalf, uGridsToLoad_uValue_str, iX, iY))
                return true;
         }
        return false;
    };
    if (bMinimizeCachedExteriors_uValue_str) {
        for (unsigned int i = 0; i < iExteriorBufferSize_uValue_str; ++i) {
            TESObjectCELL* pCell = pExteriorBuffer[i];
            if (pCell && !IsCellInLoadedArea(pCell) && !pCell->IsAttached()) {
                for (; i < iExteriorBufferSize_uValue_str - 1; ++i)
                    pExteriorBuffer[i] = pExteriorBuffer[i + 1];
                pExteriorBuffer[iExteriorBufferSize_uValue_str - 1] = 0;
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->UnloadCell(pCell);
                RemoveFirstEqualFast(PreloadedExtCellA, pCell);
                i = iExteriorBufferSize_uValue_str;
            }
        }
    }
    if (!bQueuedGridShift && BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->bIsPaused && !pGridCellA->HasPendingAttachDetach()) {
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->Resume();
        if (pWorldSpace)
            pWorldSpace->GetTerrainManager(false)->LoadedRectUpdateDelay = 3;
    }
}
}   // namespace ns_TES_HandleQueuedLoadedAreaShift
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")

// @f4 0x1400f75a0  shared/fileio/TES.cpp:1426
namespace ns_TES_LineVsRect {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
  void Unitize();
};
class TES {
public:
  static bool LineVsRect(const tagRECT &, const NiPoint3 &, const NiPoint3 &,
                         NiPoint3 &);
};
// src: PC_PDB_2019 0x1400f75a0
bool TES::LineVsRect(const tagRECT &aTestRect, const NiPoint3 &aStartPt,
                     const NiPoint3 &aEndPt, NiPoint3 &aOutputIntersectPt) {
  bool intersects = false;
  if (aTestRect.left >= aTestRect.right)
    return false;
  if (aTestRect.bottom >= aTestRect.top)
    return false;
  if (aStartPt.x < static_cast<float>(aTestRect.left) &&
      aEndPt.x < static_cast<float>(aTestRect.left))
    return false;
  if (aStartPt.y < static_cast<float>(aTestRect.bottom) &&
      aEndPt.y < static_cast<float>(aTestRect.bottom))
    return false;
  if (aStartPt.x > static_cast<float>(aTestRect.right) &&
      aEndPt.x > static_cast<float>(aTestRect.right))
    return false;
  if (aStartPt.y > static_cast<float>(aTestRect.top) &&
      aEndPt.y > static_cast<float>(aTestRect.top))
    return false;
  if (aStartPt.x > static_cast<float>(aTestRect.left) &&
      aStartPt.x < static_cast<float>(aTestRect.right) &&
      aStartPt.y > static_cast<float>(aTestRect.bottom) &&
      aStartPt.y < static_cast<float>(aTestRect.top) &&
      aEndPt.x > static_cast<float>(aTestRect.left) &&
      aEndPt.x < static_cast<float>(aTestRect.right) &&
      aEndPt.y > static_cast<float>(aTestRect.bottom) &&
      aEndPt.y < static_cast<float>(aTestRect.top))
    return false;
  if (aEndPt.x != aStartPt.x && aEndPt.y != aStartPt.y) {
    NiPoint3 first(FLT_MAX, FLT_MAX, FLT_MAX),
        second(FLT_MAX, FLT_MAX, FLT_MAX);
    int count = 0;
    float dx = aEndPt.x - aStartPt.x, dy = aEndPt.y - aStartPt.y;
    float slope = dy / dx, intercept = aEndPt.y - aEndPt.x * slope;
    float y = static_cast<float>(aTestRect.left) * slope + intercept;
    if (y <= static_cast<float>(aTestRect.top) &&
        y >= static_cast<float>(aTestRect.bottom)) {
      first = NiPoint3(static_cast<float>(aTestRect.left), y, 0);
      ++count;
    }
    float inverseSlope = 1.0f / slope;
    float x = (static_cast<float>(aTestRect.top) - intercept) * inverseSlope;
    if (x <= static_cast<float>(aTestRect.right) &&
        x >= static_cast<float>(aTestRect.left)) {
      if (count == 0)
        first = NiPoint3(x, static_cast<float>(aTestRect.top), 0);
      else
        second = NiPoint3(x, static_cast<float>(aTestRect.top), 0);
      ++count;
    }
    if (count < 2) {
      y = static_cast<float>(aTestRect.right) * slope + intercept;
      if (y <= static_cast<float>(aTestRect.top) &&
          y >= static_cast<float>(aTestRect.bottom)) {
        if (count == 0)
          first = NiPoint3(static_cast<float>(aTestRect.right), y, 0);
        else
          second = NiPoint3(static_cast<float>(aTestRect.right), y, 0);
        ++count;
      }
    }
    if (count < 2) {
      x = (static_cast<float>(aTestRect.bottom) - intercept) * inverseSlope;
      if (x <= static_cast<float>(aTestRect.right) &&
          x >= static_cast<float>(aTestRect.left)) {
        if (count == 0)
          first = NiPoint3(x, static_cast<float>(aTestRect.bottom), 0);
        else
          second = NiPoint3(x, static_cast<float>(aTestRect.bottom), 0);
        ++count;
      }
    }
    if (count) {
      intersects = true;
      if (count == 2) {
        if (aStartPt.x > static_cast<float>(aTestRect.left) &&
            aStartPt.x < static_cast<float>(aTestRect.right) &&
            aStartPt.y > static_cast<float>(aTestRect.bottom) &&
            aStartPt.y < static_cast<float>(aTestRect.top)) {
          NiPoint3 linevect(aEndPt.x - aStartPt.x, aEndPt.y - aStartPt.y, 0);
          NiPoint3 intersect1vect(first.x - aStartPt.x, first.y - aStartPt.y,
                                  0);
          linevect.Unitize();
          intersect1vect.Unitize();
          if ((linevect + intersect1vect).Length() > 1.0f)
            aOutputIntersectPt = first;
          else
            aOutputIntersectPt = second;
        } else if ((first - aStartPt).Length() < (second - aStartPt).Length())
          aOutputIntersectPt = first;
        else
          aOutputIntersectPt = second;
      } else
        aOutputIntersectPt = first;
    }
  } else if (aEndPt.x == aStartPt.x && aStartPt.y == aEndPt.y) {
    if (aStartPt.x <= static_cast<float>(aTestRect.right) &&
        aStartPt.x >= static_cast<float>(aTestRect.left) &&
        aStartPt.y <= static_cast<float>(aTestRect.top) &&
        aStartPt.y >= static_cast<float>(aTestRect.bottom)) {
      intersects = true;
      aOutputIntersectPt = aStartPt;
    }
  } else if (aEndPt.x == aStartPt.x) {
    if (aStartPt.x <= static_cast<float>(aTestRect.right) &&
        aStartPt.x >= static_cast<float>(aTestRect.left)) {
      const float boundTop = float(aTestRect.top),
                  boundBottom = float(aTestRect.bottom);
      intersects = true;
      if (aStartPt.y > aEndPt.y) {
        aOutputIntersectPt.x = aStartPt.x;
        aOutputIntersectPt.y = boundTop;
        aOutputIntersectPt.z = 0;
      } else {
        aOutputIntersectPt.x = aStartPt.x;
        aOutputIntersectPt.y = boundBottom;
        aOutputIntersectPt.z = 0;
      }
    }
  } else if (aStartPt.y == aEndPt.y) {
    if (aStartPt.y <= static_cast<float>(aTestRect.top) &&
        aStartPt.y >= static_cast<float>(aTestRect.bottom)) {
      const float boundLeft = float(aTestRect.left),
                  boundRight = float(aTestRect.right);
      intersects = true;
      if (aStartPt.x > aEndPt.x) {
        aOutputIntersectPt.y = aStartPt.y;
        aOutputIntersectPt.x = boundRight;
        aOutputIntersectPt.z = 0;
      } else {
        aOutputIntersectPt.y = aStartPt.y;
        aOutputIntersectPt.x = boundLeft;
        aOutputIntersectPt.z = 0;
      }
    }
  }
  return intersects;
}
}   // namespace ns_TES_LineVsRect

// @f4 0x1400fa2e0  shared/fileio/TES.cpp:7298
namespace ns_TES_GetLandTexture {
// src: PC_PDB_2019 0x1400fa2e0


struct LandTextureCache {
    uint64_t unk00;
    TESLandTexture* tex; // +0x08
    int x; // +0x10
    int y; // +0x14
};

LandTextureCache* GetOptimizationData();



// src: PC_PDB_2019 0x1400fa2e0
class TES {
public:
    TESObjectCELL* GetGridCellCell(int aiX, int aiY);
    TESLandTexture* GetLandTexture(const NiPoint3& arPos);
};

static int FloorFloat(float afVal)
{
    int i = static_cast<int>(afVal);
    float f = static_cast<float>(i);
    float res = (afVal - f < 0.0f) ? (f - 1.0f) : f;
    return static_cast<int>(res);
}

// src: PC_PDB_2019 0x1400fa2e0
TESLandTexture* TES::GetLandTexture(const NiPoint3& aCoord)
{
    LandTextureCache* pCache = GetOptimizationData();
    int gridX = FloorFloat(aCoord.x);
    int gridY = FloorFloat(aCoord.y);
    int cacheX = gridX - (gridX % 128);
    int cacheY = gridY - (gridY % 128);
    if (cacheX == pCache->x && cacheY == pCache->y) {
        return pCache->tex;
    }
    TESObjectCELL* pCell = GetGridCellCell(gridX >> 12, gridY >> 12);
    if (!pCell) {
        return 0;
    }
    TESLandTexture* pTex = pCell->GetLand()->GetMainTexture(aCoord);
    if (pTex) {
        pCache->tex = pTex;
        pCache->x = cacheX;
        pCache->y = cacheY;
    }
    return pTex;
}
}   // namespace ns_TES_GetLandTexture

// @f4 0x1400fa480  shared/fileio/TES.cpp:7390
namespace ns_TES_LineVsLand {
extern const float real_c5000000;
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  void operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
  }
  void operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
  }
  void operator-=(const NiPoint3 &rhs) {
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
  }
  float normalize() {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    float length = sqrtf(sum);
    if (length > 1e-6f) {
      *this *= 1.0f / length;
    } else {
      x = 0;
      y = 0;
      z = 0;
      length = 0;
    }
    return length;
  }
};
struct TerrainLand;
struct WorldSpace;
enum CellState {
  NotLoaded,
  Unloading,
  LoadingData,
  Loading,
  Loaded,
  Detaching,
  AttachQueued,
  Attaching,
  Attached
};
struct Cell {
  char formData[0x44];
  unsigned char state;
};
static unsigned getState(const Cell *c) { return c->state; }
struct CellGrid;
struct DataHandler;
extern unsigned uGridsToLoad_uValue_str;
extern DataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern Cell **GridCellArray_Get(CellGrid *, int, int);
extern Cell *TESDataHandler_GetCellFromCellCoord(DataHandler *, int, int, WorldSpace *, bool);
extern TerrainLand *TESObjectCELL_GetLand(Cell *);
extern bool TESObjectLAND_GetLandHeight_NiPoint3(TerrainLand *, const NiPoint3 &, float &);
struct TES {
  char worldState[0x18];
  CellGrid *pGridCellA;
  char gridState[0x28];
  int centerX, centerY;
  char locationState[0x88];
  WorldSpace *pWorldSpace;
  static int coordinate(float value) {
    float n = float(int(value));
    return int(value - n < 0.0f ? n - 1.0f : n) >> 12;
  }
  Cell *cellAtGrid(int x, int y) const {
    unsigned size = uGridsToLoad_uValue_str;
    int ix = x + int(size / 2) - centerX;
    int iy = y + int(size / 2) - centerY;
    Cell *cell = 0;
    if (ix < int(size) && iy < int(size) && ix >= 0 && iy >= 0)
      cell = *GridCellArray_Get(pGridCellA, ix, iy);
    if (!cell && pWorldSpace)
      cell =
          TESDataHandler_GetCellFromCellCoord(BSTSingletonSDMBase_pinstanceS_TESDataHandler, short(x), short(y), pWorldSpace, false);
    return cell;
  }
};
bool TES_LineVsLand(const TES &world, const NiPoint3 &astart,
                   const NiPoint3 &astop, NiPoint3 &acollisionPoint, float stepSize) {
  NiPoint3 step = astop - astart;
  float length = step.normalize();
  acollisionPoint.x = astart.x;
  acollisionPoint.y = astart.y;
  acollisionPoint.z = astart.z;
  int count = int(length / stepSize);
  step *= stepSize;
  float elevation;
  for (int i = 0; i < count; ++i) {
    int x = TES::coordinate(acollisionPoint.x);
    int y = TES::coordinate(acollisionPoint.y);
    elevation = real_c5000000;
    Cell *cell = world.cellAtGrid(x, y);
    if (!cell)
      return false;
    bool found = false;
    switch (getState(cell)) {
    case Loading:
    case Loaded:
    case Detaching:
    case AttachQueued:
    case Attaching:
    case Attached:
      found = TESObjectLAND_GetLandHeight_NiPoint3(TESObjectCELL_GetLand(cell), acollisionPoint, elevation);
      break;
    }
    if (!found)
      return false;
    if (elevation >= acollisionPoint.z) {
      acollisionPoint -= step;
      return true;
    }
    acollisionPoint += step;
  }
  acollisionPoint -= step;
  int x = TES::coordinate(astop.x);
  int y = TES::coordinate(astop.y);
  elevation = real_c5000000;
  Cell *cell = world.cellAtGrid(x, y);
  bool found = false;
  if (cell) {
    switch (getState(cell)) {
    case Loading:
    case Loaded:
    case Detaching:
    case AttachQueued:
    case Attaching:
    case Attached:
      found = TESObjectLAND_GetLandHeight_NiPoint3(TESObjectCELL_GetLand(cell), astop, elevation);
      break;
    }
  }
  if (!found)
    return false;
  if (elevation >= astop.z)
    return true;
  return false;
}
}   // namespace ns_TES_LineVsLand

// @f4 0x1400fecc0  shared/fileio/TES.cpp:764
namespace ns_TES_InitFadeOutMultipliers {
extern float fLODFadeOutMultItems_uValue_str;
extern float fLODFadeOutMultActors_uValue_str;
extern float fLODFadeOutMultObjects_uValue_str;
extern float fLODFadeOutMultSkyCell_uValue_str;
extern float BSFadeNode_pfFadeOutMultiplierA;
extern float BSFadeNode_pfFadeOutMultiplierA_1;
extern float BSFadeNode_pfFadeOutMultiplierA_2;
extern float BSFadeNode_pfFadeOutMultiplierA_3;
extern float BSFadeNode_pfFadeOutMultiplierA_4;
extern float BSFadeNode_pfFadeOutMultiplierA_5;
extern float BSFadeNode_pfFadeOutMultiplierA_8;
extern float BSFadeNode_pfFadeOutMultiplierA_10;
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;


struct FadeOutMultiplierSource
{
    unsigned char pad00[0x78];
    float fadeOutMultiplier;
};

struct FadeOutMultiplierHolder
{
    unsigned char pad00[0xcc8];
    FadeOutMultiplierSource* source;
};

class TES
{
public:
    static void InitFadeOutMultipliers();
};

// src: PC_PDB_2019 0x1400fecc0
void TES::InitFadeOutMultipliers()
{
    FadeOutMultiplierHolder* holder = (FadeOutMultiplierHolder*)pPlayer_2;
    float fadeOut = fLODFadeOutMultActors_uValue_str;
    float distant = fLODFadeOutMultItems_uValue_str;
    BSFadeNode_pfFadeOutMultiplierA_2 = distant;
    if (holder)
    {
        FadeOutMultiplierSource* source = holder->source;
        if (source)
        {
            float multiplier = source->fadeOutMultiplier;
            if (multiplier != 0.0f)
                fadeOut *= multiplier;
        }
    }
    float common = fLODFadeOutMultObjects_uValue_str;
    BSFadeNode_pfFadeOutMultiplierA_3 = fadeOut;
    BSFadeNode_pfFadeOutMultiplierA = common;
    BSFadeNode_pfFadeOutMultiplierA_1 = common;
    BSFadeNode_pfFadeOutMultiplierA_4 = common;
    BSFadeNode_pfFadeOutMultiplierA_5 = common;
    BSFadeNode_pfFadeOutMultiplierA_8 = common;
    BSFadeNode_pfFadeOutMultiplierA_10 = fLODFadeOutMultSkyCell_uValue_str;
    ((BGSGrassManager*)BSTSingletonSDMBase_pinstanceS_BGSGrassManager)->UpdateGrassRadius();
}
}   // namespace ns_TES_InitFadeOutMultipliers

// @f4 0x140102f80  shared/fileio/TES.h:675
namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_CollectReferences {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class TESRegion;
class Sky;
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};



class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};


class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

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
    void (*pfnTACCallbackFunc)();   // signature unknown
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

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_CollectReferences(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140102f80
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}

template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_CollectReferences

// @f4 0x140103170  shared/fileio/TES.h:675
namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_FindClosestReference {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class TESRegion;
class Sky;
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};



class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};


class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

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
    void (*pfnTACCallbackFunc)();   // signature unknown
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

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_FindClosestReference(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_FilterReferencesForAllKeywordsOfSet_FindClosestReference(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103170
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}

template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesForAllKeywordsOfSet_FindClosestReference

// @f4 0x140103360  shared/fileio/TES.h:675
namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class TESRegion;
class Sky;
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};



class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};


class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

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
    void (*pfnTACCallbackFunc)();   // signature unknown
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

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103360
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}

template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences

// @f4 0x140103550  shared/fileio/TES.h:675
namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class TESRegion;
class Sky;
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};



class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};


class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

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
    void (*pfnTACCallbackFunc)();   // signature unknown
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

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class FindClosestReference;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> > ClosestByRadiusFilter;
typedef ForEachReferenceFunc<ClosestByRadiusFilter> ClosestByRadiusFunc;

// TESObjectCELL::ForEachReference<ClosestByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(TESObjectCELL* pCell, const ClosestByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult ClosestByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103550
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}

template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const ClosestByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference

// @f4 0x140103740  shared/fileio/TES.h:675
namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_CollectReferences {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class TESRegion;
class Sky;
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};



class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};


class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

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
    void (*pfnTACCallbackFunc)();   // signature unknown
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

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_CollectReferences(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_CollectReferences(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103740
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}

template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_CollectReferences

// @f4 0x140103930  shared/fileio/TES.h:675
namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_FindClosestReference {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESWorldSpace;
class GridDistantArray;
class NiNode;
class NiDirectionalLight;
class TESRegion;
class Sky;
struct PositionPlayerEvent;
namespace BSResource { namespace Archive2 { struct StreamOpenedEvent; } }

class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    NiPoint2 operator+(const NiPoint2& kPt) const { return NiPoint2(x + kPt.x, y + kPt.y); }
};



class TESFullName : public BaseFormComponent
{
public:
    const char* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName
{
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;

    void GetWorldXandY(float& afX, float& afY) const;
};

struct GridCell
{
    TESObjectCELL* pCell;
};

class GridCellArray : public GridArray
{
public:
    GridCell* Get(unsigned int auiX, unsigned int auiY) const;

    template <class F>
    BSContainer::ForEachResult ForEachAttachedCell(const F& arFunc, TESObjectCELL* apStartCell)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (unsigned int x = 0; x < uiDimension && result == BSContainer::kContinue; ++x) {
            for (unsigned int y = 0; y < uiDimension && result == BSContainer::kContinue; ++y) {
                TESObjectCELL* pCell = Get(x, y)->pCell;
                if (pCell && pCell->cCellState == 8) {
                    if (apStartCell) {
                        if (apStartCell != pCell)
                            continue;
                        apStartCell = 0;
                    }
                    result = arFunc(pCell);
                }
            }
        }
        return result;
    }
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetSkyCell();
};

template <class F> struct ForEachReferenceFunc
{
    const F& rFunc;

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const;
};


class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,
            public BSTEventSink<PositionPlayerEvent>
{
public:
    template <class T> class FilterRefsByRadius;

    TESObjectCELL* GetSkyCell() const
    {
        return pWorldSpace ? pWorldSpace->GetSkyCell() : 0;
    }

    template <class F>
    BSContainer::ForEachResult ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                float afHalfWidth) const;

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
    void (*pfnTACCallbackFunc)();   // signature unknown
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

// The TES singleton.
extern TES* tes_2;
// Width of one exterior cell in world units.
extern float CELL_WIDTH_FLOAT;

namespace {
class CollectReferences;
template <class T> class FilterReferencesOfAnyBaseObjectOfSet;
}

typedef TES::FilterRefsByRadius<FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> > CollectByRadiusFilter;
typedef ForEachReferenceFunc<CollectByRadiusFilter> CollectByRadiusFunc;

// TESObjectCELL::ForEachReference<CollectByRadiusFilter> (its name has an anonymous-namespace type, so the
// symbol map cannot bind it; called by its address name).
BSContainer::ForEachResult TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_FindClosestReference(TESObjectCELL* pCell, const CollectByRadiusFilter& arFunc);

template <>
inline BSContainer::ForEachResult CollectByRadiusFunc::operator()(TESObjectCELL* pCell) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pCell)
        result = TESObjectCELL_ForEachReference_FilterReferencesOfBaseObject_FindClosestReference(pCell, rFunc);
    return result;
}

// Calls the wrapped reference visitor for a cell whose square overlaps the bounds (name guessed).
template <class F> struct ForEachCellInBoundsFunctor
{
    const F& rFunc;
    float fMinX;
    float fMaxX;
    float fMinY;
    float fMaxY;

    ForEachCellInBoundsFunctor(const F& arFunc, float afMinX, float afMaxX, float afMinY, float afMaxY)
        : rFunc(arFunc), fMinX(afMinX), fMaxX(afMaxX), fMinY(afMinY), fMaxY(afMaxY)
    {
    }

    BSContainer::ForEachResult operator()(TESObjectCELL* pCell) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        float fCellX;
        float fCellY;
        pCell->GetWorldXandY(fCellX, fCellY);
        NiPoint2 kCellMin(fCellX, fCellY);
        NiPoint2 kCellMax = kCellMin + NiPoint2(CELL_WIDTH_FLOAT, CELL_WIDTH_FLOAT);
        if (kCellMin.x < fMaxX && kCellMax.x > fMinX && kCellMin.y < fMaxY && kCellMax.y > fMinY)
            result = rFunc(pCell);
        return result;
    }
};

// src: PC_PDB_2019 0x140103930
template <class F>
BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const F& arFunc, const NiPoint3& arAABBCenter,
                                                                 float afHalfWidth) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pInterior = tes_2->pInteriorCell;
    if (pInterior) {
        result = arFunc(pInterior);
    } else {
        float fMinX = arAABBCenter.x - afHalfWidth;
        float fMaxX = arAABBCenter.x + afHalfWidth;
        float fMinY = arAABBCenter.y - afHalfWidth;
        float fMaxY = arAABBCenter.y + afHalfWidth;
        result = pGridCellA->ForEachAttachedCell(ForEachCellInBoundsFunctor<F>(arFunc, fMinX, fMaxX, fMinY, fMaxY), 0);
        if (result == BSContainer::kContinue)
            result = arFunc(GetSkyCell());
    }
    return result;
}

template BSContainer::ForEachResult TES::ForEachLoadedCellOverlappingAABB(const CollectByRadiusFunc&, const NiPoint3&,
                                                                          float) const;
}   // namespace ns_TES_ForEachLoadedCellOverlappingAABB_FilterReferencesOfBaseObject_FindClosestReference

// @f4 0x140107450  shared/fileio/TES.cpp:10659
namespace ns_FilterReferencesForAllKeywordsOfSet_FindClosestReference_operator_call {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        return _mm_sub_ps(*this, other);
    }
    float SqrLength() const {
        __m128 sum = _mm_mul_ps(*this, *this);
        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));
        sum = _mm_add_ss(sum, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, yz);
        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));
    }
};
static inline float SqrXYLength(const NiPoint3& point) {
    return point.x * point.x + point.y * point.y;
}
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const; };
// The engine array: the count lives in the base, the elements are read through the allocator buffer.
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};
template<class T> class NiPointer {
public:
    T* operator->() const { return m_pObject; }
    T* m_pObject;
    NiPointer& operator=(const NiPointer& rhs) {
        T* old = m_pObject;
        T* p = rhs.m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
namespace {
struct FindClosestReference {
    NiPoint3 Center;
    float fClosestDistSqr;
    NiPointer<TESObjectREFR>* pClosest;
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& aspRef) const {
        float distance = (aspRef.m_pObject->data.Location - Center).SqrLength();
        if (distance < fClosestDistSqr) {
            const_cast<FindClosestReference*>(this)->fClosestDistSqr = distance;
            *pClosest = aspRef;
        }
        return BSContainer::kContinue;
    }
};
template<class T> struct FilterReferencesForAllKeywordsOfSet {
    // every keyword of this set must be on a reference before the wrapped functor sees it
    BSTArray<BGSKeyword*, BSScrapArrayAllocator>& rKeywords;
    T& rFunc;
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& aspRef) const;
};
}
// src: PC_PDB_2019 0x140107450
template<> BSContainer::ForEachResult FilterReferencesForAllKeywordsOfSet<FindClosestReference>::operator()(NiPointer<TESObjectREFR>& aspRef) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (aspRef.m_pObject)
    {
        bool hasAll = true;
        for (unsigned int i = 0; i < rKeywords.QSize() && hasAll; ++i)
            hasAll = aspRef->HasKeyword(rKeywords[i], 0);
        if (hasAll)
            eResult = rFunc(aspRef);
    }
    return eResult;
}
}   // namespace ns_FilterReferencesForAllKeywordsOfSet_FindClosestReference_operator_call

// @f4 0x1401077c0  shared/fileio/TES.h:779
namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        return _mm_sub_ps(*this, other);
    }
    float SqrLength() const {
        __m128 sum = _mm_mul_ps(*this, *this);
        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));
        sum = _mm_add_ss(sum, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, yz);
        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));
    }
};

static inline float SqrXYLength(const NiPoint3& point) {
    return point.x * point.x + point.y * point.y;
}

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

template<class T> class NiPointer { public: T* m_pObject; };

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
namespace {
struct CollectReferences;
template<class T> struct FilterReferencesForAllKeywordsOfSet;
typedef FilterReferencesForAllKeywordsOfSet<CollectReferences> KeywordFilter;
}
class TES {
public:
    template<class T> struct FilterRefsByRadius {
        const T& rFunc;
        const NiPoint3& rCenter;
        float fRadius, fRadiusSqr;
        bool bOriginOnly, bXYOnly;
        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;
    };
};

extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);
extern BSContainer::ForEachResult FilterReferencesForAllKeywordsOfSet_CollectReferences_operator_call(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x1401077c0
template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    float distance = FLT_MAX;
    if (apRef)
        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)
                           : (apRef->data.Location - rCenter).SqrLength();

    if (bOriginOnly) {
        if (distance <= fRadiusSqr) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = FilterReferencesForAllKeywordsOfSet_CollectReferences_operator_call(&rFunc, spref);
            if (apRef) apRef->DecRefCount();
        }
    } else if (apRef) {
        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);
        radius *= radius;
        if (distance <= radius) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = FilterReferencesForAllKeywordsOfSet_CollectReferences_operator_call(&rFunc, spref);
            if (apRef) apRef->DecRefCount();
        }
    }
    return result;
}
}   // namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_CollectReferences

// @f4 0x140107970  shared/fileio/TES.h:779
namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {

public:

    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }

    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& other) const {

        return _mm_sub_ps(*this, other);

    }

    float SqrLength() const {

        __m128 sum = _mm_mul_ps(*this, *this);

        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));

        sum = _mm_add_ss(sum, yz);

        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));

        sum = _mm_add_ss(sum, yz);

        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));

    }

};

static inline float SqrXYLength(const NiPoint3& point) {

    return point.x * point.x + point.y * point.y;

}



struct BSActiveGraphIfInactiveEvent;


namespace BGSInventoryListEvent { struct Event; }

namespace ActorValueEvents { struct ActorValueChangedEvent; }






struct OBJ_REFR {

    NiPoint3A Angle, Location;

    TESBoundObject* pObjectReference;

};


class TESObjectREFR : public TESForm, public BSHandleRefObject,

    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,

    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,

    public IKeywordFormBase, public ActorValueOwner,

    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {

public:

    TESObjectCELL* pParentCell;

    OBJ_REFR data;

};

template<class T> class NiPointer { public: T* m_pObject; };

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {

struct FindClosestReference;

template<class T> struct FilterReferencesForAllKeywordsOfSet;

typedef FilterReferencesForAllKeywordsOfSet<FindClosestReference> KeywordFilter;

}

class TES {

public:

    template<class T> struct FilterRefsByRadius {

        const T& rFunc;

        const NiPoint3& rCenter;

        float fRadius, fRadiusSqr;

        bool bOriginOnly, bXYOnly;

        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;

    };

};

extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);

extern BSContainer::ForEachResult FilterReferencesForAllKeywordsOfSet_FindClosestReference_operator_call(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140107970

template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const

{

    BSContainer::ForEachResult result = BSContainer::kContinue;

    float distance = FLT_MAX;

    if (apRef)

        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)

                           : (apRef->data.Location - rCenter).SqrLength();

    if (bOriginOnly) {

        if (distance <= fRadiusSqr) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesForAllKeywordsOfSet_FindClosestReference_operator_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesForAllKeywordsOfSet_FindClosestReference_operator_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesForAllKeywordsOfSet_FindClosestReference

// @f4 0x140107da0  shared/fileio/TES.h:779
namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {

public:

    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }

    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& other) const {

        return _mm_sub_ps(*this, other);

    }

    float SqrLength() const {

        __m128 sum = _mm_mul_ps(*this, *this);

        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));

        sum = _mm_add_ss(sum, yz);

        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));

        sum = _mm_add_ss(sum, yz);

        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));

    }

};

static inline float SqrXYLength(const NiPoint3& point) {

    return point.x * point.x + point.y * point.y;

}



struct BSActiveGraphIfInactiveEvent;


namespace BGSInventoryListEvent { struct Event; }

namespace ActorValueEvents { struct ActorValueChangedEvent; }






struct OBJ_REFR {

    NiPoint3A Angle, Location;

    TESBoundObject* pObjectReference;

};


class TESObjectREFR : public TESForm, public BSHandleRefObject,

    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,

    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,

    public IKeywordFormBase, public ActorValueOwner,

    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {

public:

    TESObjectCELL* pParentCell;

    OBJ_REFR data;

};

template<class T> class NiPointer { public: T* m_pObject; };

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {

struct FindClosestReference;

template<class T> struct FilterReferencesOfAnyBaseObjectOfSet;

typedef FilterReferencesOfAnyBaseObjectOfSet<FindClosestReference> KeywordFilter;

}

class TES {

public:

    template<class T> struct FilterRefsByRadius {

        const T& rFunc;

        const NiPoint3& rCenter;

        float fRadius, fRadiusSqr;

        bool bOriginOnly, bXYOnly;

        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;

    };

};

extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);

extern BSContainer::ForEachResult FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_operator_call(const KeywordFilter*, NiPointer<TESObjectREFR>&);

// src: PC_PDB_2019 0x140107da0

template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const

{

    BSContainer::ForEachResult result = BSContainer::kContinue;

    float distance = FLT_MAX;

    if (apRef)

        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)

                           : (apRef->data.Location - rCenter).SqrLength();

    if (bOriginOnly) {

        if (distance <= fRadiusSqr) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_operator_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference_operator_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesOfAnyBaseObjectOfSet_FindClosestReference

// @f4 0x140107f50  shared/fileio/TES.h:779
namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesOfBaseObject_CollectReferences {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {

public:

    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }

    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& other) const {

        return _mm_sub_ps(*this, other);

    }

    float SqrLength() const {

        __m128 sum = _mm_mul_ps(*this, *this);

        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));

        sum = _mm_add_ss(sum, yz);

        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));

        sum = _mm_add_ss(sum, yz);

        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));

    }

};

static inline float SqrXYLength(const NiPoint3& point) {

    return point.x * point.x + point.y * point.y;

}



struct BSActiveGraphIfInactiveEvent;


namespace BGSInventoryListEvent { struct Event; }

namespace ActorValueEvents { struct ActorValueChangedEvent; }






struct OBJ_REFR {

    NiPoint3A Angle, Location;

    TESBoundObject* pObjectReference;

};


class TESObjectREFR : public TESForm, public BSHandleRefObject,

    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,

    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,

    public IKeywordFormBase, public ActorValueOwner,

    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {

public:

    TESObjectCELL* pParentCell;

    OBJ_REFR data;

};

template<class T> class NiPointer { public: T* m_pObject; };

namespace BSContainer { enum ForEachResult { kStop, kContinue }; }

namespace {

struct CollectReferences;

template<class T> struct FilterReferencesOfBaseObject;

typedef FilterReferencesOfBaseObject<CollectReferences> KeywordFilter;

}

class TES {

public:

    template<class T> struct FilterRefsByRadius {

        const T& rFunc;

        const NiPoint3& rCenter;

        float fRadius, fRadiusSqr;

        bool bOriginOnly, bXYOnly;

        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;

    };

};

extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);

extern BSContainer::ForEachResult FilterReferencesOfBaseObject_CollectReferences_operator_call(const KeywordFilter*, NiPointer<TESObjectREFR>);

// src: PC_PDB_2019 0x140107f50

template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const

{

    BSContainer::ForEachResult result = BSContainer::kContinue;

    float distance = FLT_MAX;

    if (apRef)

        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)

                           : (apRef->data.Location - rCenter).SqrLength();

    if (bOriginOnly) {

        if (distance <= fRadiusSqr) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesOfBaseObject_CollectReferences_operator_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    } else if (apRef) {

        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);

        radius *= radius;

        if (distance <= radius) {

            NiPointer<TESObjectREFR> spref = { apRef };

            if (apRef) apRef->IncRefCount();

            result = FilterReferencesOfBaseObject_CollectReferences_operator_call(&rFunc, spref);

            if (apRef) apRef->DecRefCount();

        }

    }

    return result;

}
}   // namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesOfBaseObject_CollectReferences

// @f4 0x1401080e0  shared/fileio/TES.h:779
namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesOfBaseObject_FindClosestReference {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        return _mm_sub_ps(*this, other);
    }
    float SqrLength() const {
        __m128 sum = _mm_mul_ps(*this, *this);
        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));
        sum = _mm_add_ss(sum, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, yz);
        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));
    }
};
static inline float SqrXYLength(const NiPoint3& point) {
    return point.x * point.x + point.y * point.y;
}
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};
template<class T> class NiPointer { public: T* m_pObject; };
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
namespace {
struct FindClosestReference;
template<class T> struct FilterReferencesOfBaseObject {
    const TESBoundObject* pBase;
    T& rFunc;
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR> spref) const;
};
typedef FilterReferencesOfBaseObject<FindClosestReference> KeywordFilter;
}
class TES {
public:
    template<class T> struct FilterRefsByRadius {
        const T& rFunc;
        const NiPoint3& rCenter;
        float fRadius, fRadiusSqr;
        bool bOriginOnly, bXYOnly;
        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;
    };
};
extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);
extern BSContainer::ForEachResult FindClosestReference_operator_call(const FindClosestReference*, NiPointer<TESObjectREFR>&);
template<> __forceinline BSContainer::ForEachResult KeywordFilter::operator()(NiPointer<TESObjectREFR> spref) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    TESObjectREFR* ref = spref.m_pObject;
    NiPointer<TESObjectREFR> copy = { ref };
    if (ref) ref->IncRefCount();
    if (ref && ref->data.pObjectReference == pBase)
        result = FindClosestReference_operator_call(&rFunc, copy);
    if (ref) ref->DecRefCount();
    return result;
}
// src: PC_PDB_2019 0x1401080e0
template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    float distance = FLT_MAX;
    if (apRef)
        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)
                           : (apRef->data.Location - rCenter).SqrLength();
    if (bOriginOnly) {
        if (distance <= fRadiusSqr) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = rFunc(spref);
            if (apRef) apRef->DecRefCount();
        }
    } else if (apRef) {
        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);
        radius *= radius;
        if (distance <= radius) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = rFunc(spref);
            if (apRef) apRef->DecRefCount();
        }
    }
    return result;
}
}   // namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesOfBaseObject_FindClosestReference

// @f4 0x14010d960  gamebryo/corelibs/nimain/NiPoint3.h:534
namespace ns_NiPoint3_UnitizeGetLength {
extern const float real_358637bd;
extern const float real_3f800000;

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    float UnitizeGetLength();
};

// src: PC_PDB_2019 0x14010d960
float NiPoint3::UnitizeGetLength()
{
    float length = sqrtf(x * x + y * y + z * z);
    if (length > real_358637bd)
    {
        float scale = real_3f800000 / length;
        x *= scale;
        y *= scale;
        z *= scale;
        return length;
    }
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    return 0.0f;
}
}   // namespace ns_NiPoint3_UnitizeGetLength
