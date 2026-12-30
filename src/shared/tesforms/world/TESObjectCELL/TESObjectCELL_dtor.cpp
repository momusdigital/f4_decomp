#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "shared/TESDataHandler.h"
#include "NiPointer.h"
#include "types/BGSLightingTemplate.h"

inline BaseFormComponent::~BaseFormComponent() {}
class BSFixedStringCS : public BSFixedString {
public:
  ~BSFixedStringCS();
};
class TESFullName : public BaseFormComponent {
public:
  BSFixedStringCS cFullName;
};
class TESObjectCELL;
class GridCellArray {
public:
  void ReleaseCell(TESObjectCELL *);
};
struct TES {
  char state[0x18];
  GridCellArray *pGridCellA;
};
struct CellGrassData;
class TESRegionList {
public:
  virtual ~TESRegionList();
  void Clear();
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
};
class ExtraDataList {
public:
  long refCount;
  BSTArray<CellGrassData *> *GetGrassHandleArray(bool);
  void ClearGrassHandleArray();
  TESRegionList *GetRegionList();
};
class BGSGrassManager {
public:
  void RemoveCellGrass(TESObjectCELL &);
};
class TESWorldSpace {
public:
  void ReleaseCell(TESObjectCELL *);
};
class TESObjectLAND : public TESForm {};
class NavMesh;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
  T *ptr;
};
class NavMeshArray : public BSTArray<BSTSmartPointer<NavMesh>> {
public:
  void ClearAllMeshes();
};
class AutoWater {
public:
  virtual ~AutoWater();
  long refCount;
};
struct WaterUpdateSet {
  void *allocator;
  char table[40];
};
struct EntryQueue {
  void Push(void *);
  void *links[3];
};
struct VisibilityDB {
  char database[0x2700];
  struct {
    EntryQueue Buckets[32];
    volatile unsigned uiStep;
    void Push(void *entry, unsigned delay) {
      delay += uiStep;
      delay &= 31;
      Buckets[delay].Push(entry);
    }
  } ReleaseQueueData;
};
struct TESWaterSystem {
  char state[0x110];
  TESObjectCELL *pCell;
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern TES *tes_2;
extern BGSGrassManager *BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern TESObjectCELL *pLastCheckedPointCell;
extern TESWaterSystem *BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern VisibilityDB *BSTSingletonSDMBase_pinstanceS_BSVisDB;
extern __declspec(thread) unsigned etMemContextS;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

extern void BSTScatterTableBase_dtor_BGSWaterCollisionManager(void *);
extern void ExtraDataList_dtor(ExtraDataList *);
struct CellExtraListPtr {
  ExtraDataList *ptr;
  ExtraDataList *operator->() const { return ptr; }
  ~CellExtraListPtr() {
    ExtraDataList *list = ptr;
    if (list && !_InterlockedDecrement(&list->refCount)) {
      ExtraDataList_dtor(list);
      MemoryManager::Instance().Deallocate(list, false);
    }
  }
};
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned category) : saved(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = saved; }
};
class INTERIOR_DATA;
class LOADED_CELL_DATA;
class TESObjectCELL : public TESForm, public TESFullName {
public:
  ~TESObjectCELL();
  void ClearData();
  void ClearPortalGraph();
  bool HasFormFlag(unsigned n) const { return (iFormFlags >> n) & 1; }
  void ClearRefList();

private:
  void FreeLoadedData();

public:
  BSSpinLock GrassCreateLock, GrassTaskLock;
  unsigned short sCellFlags, sCellGameFlags;
  unsigned char cCellState;
  bool bAutoWaterLoaded, bCellDetached;
  CellExtraListPtr spExtraList;
  INTERIOR_DATA* pCellData;
  TESObjectLAND *pCellLand;
  float fWaterHeight;
  NavMeshArray *pNavMeshes;
  BSTArray<NiPointer<TESObjectREFR>> ReferencesA;
  AutoWater *spAutoWater;
  WaterUpdateSet WaterSet;
  BSSpinLock kSpinLock;
  TESWorldSpace *pWorldSpace;
  LOADED_CELL_DATA* pLoadedData;
  BGSLightingTemplate* pLightingTemplate;
  void *hVisibilityData;
};

// src: PC_PDB_2019 0x1403acd40
TESObjectCELL::~TESObjectCELL() {
  {
    MemoryContext context(103);
    if (!(sCellFlags & 1) && !BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
      tes_2->pGridCellA->ReleaseCell(this);
    ClearPortalGraph();
    BSTArray<CellGrassData *> *grass = spExtraList->GetGrassHandleArray(false);
    if (grass && grass->size) {
      BSTSingletonSDMBase_pinstanceS_BGSGrassManager->RemoveCellGrass(*this);
      spExtraList->ClearGrassHandleArray();
    }
    if (!HasFormFlag(14)) {
      ClearRefList();
      if (pCellLand) {
        delete pCellLand;
        pCellLand = 0;
      }
      if (NavMeshArray *meshes = pNavMeshes) {
        meshes->ClearAllMeshes();
        meshes->~NavMeshArray();
        MemoryManager::Instance().Deallocate(meshes, false);
        pNavMeshes = 0;
      }
      if (TESRegionList *regions = spExtraList->GetRegionList()) {
        regions->Clear();
        delete regions;
      }
    }
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData && !(sCellFlags & 1) && pWorldSpace)
      pWorldSpace->ReleaseCell(this);
    FreeLoadedData();
    pLastCheckedPointCell = (this == pLastCheckedPointCell) ? 0 : pLastCheckedPointCell;
    if (BSTSingletonSDMBase_pinstanceS_TESWaterSystem->pCell == this)
      BSTSingletonSDMBase_pinstanceS_TESWaterSystem->pCell = 0;
    TESObjectCELL::ClearData();
  }
  if (void *entry = hVisibilityData) {
    VisibilityDB *db = BSTSingletonSDMBase_pinstanceS_BSVisDB;
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
      db->ReleaseQueueData.Push(entry, 31);
  }
  BSTScatterTableBase_dtor_BGSWaterCollisionManager(WaterSet.table);
  AutoWater *water = spAutoWater;
  if (water && !_InterlockedDecrement(&water->refCount))
    delete water;
}
