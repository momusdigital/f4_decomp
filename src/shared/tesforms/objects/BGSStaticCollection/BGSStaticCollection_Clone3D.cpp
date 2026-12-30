#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <math.h>
#include <new>
#include "types/BGSMaterialSwap.h"

class NiCloningProcess;
class NiObject : public NiRefObject {
public:
  virtual const void *GetRTTI() const;
  NiObject *Clone(NiCloningProcess &);
};
struct ModelEntry;
class NiAVObject : public NiObject {
public:
  char sceneTransform[0x5c];
  float m_fScale;
};
class BSFadeNode : public NiAVObject {
public:
  char fadeData[0x158];
  ModelEntry *modelEntry;
};
// This path only accesses the model through its scene object base.
struct ModelEntry {
  char resourceKey[12];
  long refCount;
  char state[16];
  NiPointer<NiAVObject> model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head;
  ModelEntry **tail;
};
// The queue receives the bucket as its object and the entry as its sole argument.
extern void BSResource_EntryQueue_Push_NiNode(ModelQueue *, ModelEntry *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Release takes the entry at its base address and returns a single flag.
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ModelHandle(ModelHandle &&other) {
    ModelEntry *current = other.entry;
    other.entry = 0;
    entry = current;
  }
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
};
enum ENUM_LOD_MULT : int;
struct ModelArgs {
  ENUM_LOD_MULT eLODFadeMult;
  unsigned uiLoadLevel;
  bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
      bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
  // The conditional request leaves a construction flag for the argument temporary.
  ~ModelArgs() {}
  ModelArgs(ENUM_LOD_MULT mult) : eLODFadeMult(mult), uiLoadLevel(0) {
    bPrepareAfterLoad = 1;
    bFaceGenModel = 0;
    bUseErrorMarker = 0;
    bPerformProcess = 1;
    bCreateFadeNode = 1;
    bLoadTextures = 1;
  }
};
// The request compares the 32-bit result with 1 and passes both records by address.
extern int BSModelDB_Demand_BSResource(const char *, ModelHandle &, const ModelArgs &);

extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern void BSTScatterTableBase_dtor_NiObject_bool_256(void *table);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void *table);

template <class Value> class CloneTable {
public:
  struct TableBase {
    unsigned flags, capacity, freeCount, lastFree;
    const void *sentinel;
    void *allocator, *entries;
    TableBase(const void *end)
        : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
    ~TableBase();
  };
  void *tablePolicy;
  TableBase base;
  explicit CloneTable(const void *end) : base(end) {}
};
template <> inline CloneTable<NiObject *>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this);
}
template <> inline CloneTable<bool>::TableBase::~TableBase() {
  BSTScatterTableBase_dtor_NiObject_bool_256(this);
}

class NiCloningProcess {
public:
  CloneTable<NiObject *> m_kCloneMap;
  CloneTable<bool> m_kProcessMap;
  unsigned m_eCopyType;
  char m_cAppendChar;
  NiPoint3 Scale;
  NiCloningProcess(float scaleFactor)
      : m_kCloneMap(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), m_kProcessMap(BSTScatterTableKernel_deadbeef_NiObject_bool_256),
        m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter) {
    Scale.z = scaleFactor;
    Scale.y = scaleFactor;
    Scale.x = scaleFactor;
  }
};

class TESObject {
public:
  virtual ~TESObject();
  char objectData[96];
};
class ExtraDataList;
struct BGSModelMaterialSwap {
  struct Methods {
    void *baseOperations[7];
    const char *(*GetModel)(const BGSModelMaterialSwap *);
  } *methods;
  const char *GetModel() const { return methods->GetModel(this); }
  char modelData[40];
  BGSMaterialSwap *pSwapForm;
  float fColorRemappingIndex;
};
namespace BSModelDB {
struct HandleListHead {
  struct HandleList {
    ModelHandle hHandle;
    HandleList *pNext;
    HandleList(ModelHandle &&handle)
        : hHandle(static_cast<ModelHandle &&>(handle)), pNext(0) {}
  };
  HandleList *pHead;
};
} // namespace BSModelDB
struct LOADED_REF_DATA {
  BSModelDB::HandleListHead HandleList;
};
// GetScale uses the requester as its only input.
extern float TESObjectREFR_GetScale(const TESObjectREFR *);
extern ENUM_LOD_MULT TES_GetLODMult(TESObject *);
class BGSStaticCollection : public TESObject, public BGSModelMaterialSwap {
public:
  void *pDataMap;
  virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
};
// GetOrCreateBaseModel receives the collection first and the handle by address.
extern bool BGSStaticCollection_GetOrCreateBaseModel(const BGSStaticCollection *, ModelHandle &, bool,
                          bool);
// GetMaterialSwap uses the extra list as its only input.
extern BGSMaterialSwap *ExtraDataList_GetMaterialSwap(const ExtraDataList *);
extern bool bUsePreCreatedSCOL_uValue_str, bCombineStaticCollectionArtOnClone_uValue_str;
extern const char BGSStaticCollection_RootFacade_ms_RTTI[];
// src: PC_PDB_2019 0x1402fd090
void BGSStaticCollection::Clone3D(TESObjectREFR *apRequester,
                                  NiPointer<NiAVObject> &arsp3d,
                                  bool aDeepCopy) {
  arsp3d = 0;
  ModelHandle hmodel;
  float scale = TESObjectREFR_GetScale(apRequester);
  if ((!bUsePreCreatedSCOL_uValue_str ||
       BSModelDB_Demand_BSResource(BGSModelMaterialSwap::GetModel(), hmodel,
                     ModelArgs(TES_GetLODMult(this))) == 1) &&
      BGSStaticCollection_GetOrCreateBaseModel(this, hmodel, bCombineStaticCollectionArtOnClone_uValue_str, false) && scale == 1.0f &&
      !pSwapForm && !ExtraDataList_GetMaterialSwap(apRequester->spExtraList.pPtr)) {
    arsp3d = hmodel.entry->model;
  } else {
    NiCloningProcess proc(scale);
    NiAVObject *clone =
        hmodel.entry->model
            ? static_cast<NiAVObject *>(hmodel.entry->model->Clone(proc))
            : 0;
    if (clone) {
      clone->m_fScale = fabsf(scale);
      if (clone->GetRTTI() == BGSStaticCollection_RootFacade_ms_RTTI) {
        BSFadeNode *node = static_cast<BSFadeNode *>(clone);
        ModelEntry *entry = hmodel.entry;
        _InterlockedIncrement(&entry->refCount);
        ModelEntry *old = node->modelEntry;
        if (entry != old) {
          node->modelEntry = entry;
          if (old) {
            ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old))
              db->queue.Push(old, 511);
          }
        } else {
          if (entry) {
            ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
              db->queue.Push(entry, 511);
          }
        }
      }
    }
    arsp3d = clone;
  }
  if (apRequester->pLoadedData) {
    BSModelDB::HandleListHead &list = apRequester->pLoadedData->HandleList;
    typedef BSModelDB::HandleListHead::HandleList Node;
    Node *head = list.pHead;
    Node *next =
        new (MemoryManager::Instance().Allocate(sizeof(Node), 0, false))
            Node(static_cast<ModelHandle &&>(hmodel));
    if (head) {
      Node *old = head->pNext;
      head->pNext = next;
      next->pNext = old;
    } else
      head = next;
    list.pHead = head;
  }
}
